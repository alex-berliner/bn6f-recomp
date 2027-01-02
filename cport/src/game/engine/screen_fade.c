/*
 * engine/screen_fade.c
 * Fades the screen in and out.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── SetScreenFade ── */
u32 stop_and_free_fade_palettes(u32 fadeOffset);

/* One screen-fade slot; layout as this function uses it. */
typedef struct {
    u8 Active;
    u8 FadeIndex;
    u8 State;
    u8 ActiveFlag;
    u16 Timer;
    u8 pad_06[2];
    u16 Unk_08;
    u16 Unk_0A;
    u8 pad_0C[4];
    u32 FirstPalette;
    u32 SecondPalette;
    u16 Unk_18;
    u8 pad_1A[2];
    u16 Unk_1C;
} ScreenFadeStart;

enum {
    FIRST_FADE_SLOT_START = 0,
    SECOND_FADE_SLOT_START = 0x20, /* where the second slot starts in eScreenFade */
    FADE_TIMER_LONGEST = 0xFF,     /* stored as 0x100 */
    UNK_0F_SHIFT = 4
};

/* Start screen fade `fadeIndex` in the fade slot at `slotOffset` within eScreenFade.
 * Fade index 0xFF means "no fade" and changes nothing. A timer of 0xFF is stored as 0x100.
 */
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset) {
    ScreenFadeResult result = {fadeIndex, timer, 0, slotOffset, fadeIndex, SCREEN_FADE_NONE, -1};

    if (fadeIndex == SCREEN_FADE_NONE) {
        return result;
    }

    ScreenFadeStart *fade = (ScreenFadeStart *)((u8 *)&eScreenFade + slotOffset);

    /* release whatever the previous fade in this slot was using */
    stop_and_free_fade_palettes(slotOffset);

    fade->FadeIndex = fadeIndex;

    /* the fade index counts the words of the table, four to an entry */
    const FadeParams *params = (const FadeParams *)(fade_params_words + fadeIndex);
    fade->FirstPalette = params->FirstPalette;
    fade->SecondPalette = params->SecondPalette;
    fade->Unk_18 = params->Unk_0c;
    fade->Unk_1C = params->Unk_0d;
    fade->Unk_08 = params->Unk_0e;
    fade->Unk_0A = params->Unk_0f << UNK_0F_SHIFT;

    fade->Active = 1;
    fade->ActiveFlag = 1;
    fade->State = 0;

    result.cmpLhs = timer;
    if (timer == FADE_TIMER_LONGEST) {
        timer += 1;
        /* 0xFF - (-1) sets the same flags as the original's 0xFF + 1 */
        result.cmpRhs = -1;
    }
    fade->Timer = timer;

    result.fade_index = 0;
    result.timer = timer;
    result.fade_params = (uintptr_t)params;
    return result;
}

/* SetScreenFade(r0 = fade index, r1 = timer): first fade slot */
Next SetScreenFade(void) {
    bool starts_fade = R0 != SCREEN_FADE_NONE;
    ScreenFadeResult fade = set_screen_fade(R0, R1, FIRST_FADE_SLOT_START);
    R0 = fade.fade_index;
    R1 = fade.timer;
    R2 = set_or_kept(starts_fade, fade.fade_params, R2);
    R3 = fade.slot_offset;
    SET_FLAGS_CMP(fade.cmpLhs, fade.cmpRhs);
    RETURN_TO_CALLER();
}

/* loc_8006274(r0 = fade index, r1 = timer): second fade slot */
Next loc_8006274(void) {
    bool starts_fade = R0 != SCREEN_FADE_NONE;
    ScreenFadeResult fade = set_screen_fade(R0, R1, SECOND_FADE_SLOT_START);
    R0 = fade.fade_index;
    R1 = fade.timer;
    R2 = set_or_kept(starts_fade, fade.fade_params, R2);
    R3 = fade.slot_offset;
    SET_FLAGS_CMP(fade.cmpLhs, fade.cmpRhs);
    RETURN_TO_CALLER();
}

/* ── screenFade_80062C8 ── */
/* eScreenFade holds the fade state bytes: byte +1 is the fade mode, byte +3 is the active flag. */

/* Reads the two fade state bytes (zero-extended). */
ScreenFadeBytes read_screen_fade_bytes(void) {
    ScreenFadeBytes bytes;
    bytes.fade_mode = eScreenFade.pad_00[1]; /* byte +1: fade mode, not yet a named member */
    bytes.active_flag = eScreenFade.ActiveFlag;
    return bytes;
}

/* screenFade_80062C8: returns the fade mode in r0 and the active flag in r1. */
Next screenFade_80062C8(void) {
    ScreenFadeBytes bytes = read_screen_fade_bytes();
    R0 = bytes.fade_mode;
    R1 = bytes.active_flag;
    RETURN_TO_CALLER();
}

/* ── screenFade_enterSub80062DAWithZero_80062D0 ── */
void clear_screen_fade_block(u32 offset);

enum { FIRST_FADE_BLOCK_OFFSET = 0 /* where the first screen-fade slot starts in eScreenFade */ };

/* screenFade_enterSub80062DAWithZero_80062D0: stops and clears the first screen-fade slot */
Next screenFade_enterSub80062DAWithZero_80062D0(void) {
    clear_screen_fade_block(FIRST_FADE_BLOCK_OFFSET);
    R0 = FIRST_FADE_BLOCK_OFFSET;
    RETURN_TO_CALLER();
}

/* ── screenFade_clearSecondSlot_80062D6 ── */
u32 stop_and_free_fade_palettes(u32 fadeOffset);
void zero_fill_by_word(u32 dest, u32 size);

enum {
    SCREEN_FADE_BLOCK_BYTES = 0x20,
    SECOND_FADE_SLOT_OFFSET_screenFade_clearSecondSlot_80062D6 =
        0x20, /* second fade slot, from the start of eScreenFade */
};

/* Stops the screen fade at the given offset, then clears the fade block
 * at eScreenFade + offset. Shared by screenFade_clearSecondSlot_80062D6 and loc_80062DA. */
void clear_screen_fade_block(u32 offset) {
    u32 block = A_eScreenFade + offset;

    stop_and_free_fade_palettes(offset);
    zero_fill_by_word(block, SCREEN_FADE_BLOCK_BYTES);
}

/* screenFade_clearSecondSlot_80062D6: stops and clears the second screen-fade slot. */
Next screenFade_clearSecondSlot_80062D6(void) {
    clear_screen_fade_block(SECOND_FADE_SLOT_OFFSET_screenFade_clearSecondSlot_80062D6);
    RETURN_TO_CALLER();
}

/* loc_80062DA: entered with the offset in r0 and {r5,lr} already pushed by the jumper,
 * so the frame pop restores r5 and returns. */
Next loc_80062DA(void) {
    clear_screen_fade_block(R0);
    RETURN_POP_FRAME(1u << 5);
}

/* ── screenFade_resetSecondSlot_80062EC ── */
void clear_screen_fade_block(u32 offset);

enum {
    SECOND_FADE_SLOT_OFFSET = 0x20 /* where the second screen-fade slot starts in eScreenFade */
};

/* screenFade_resetSecondSlot_80062EC: run the shared fade reset for the first slot, then stop and
 * zero-fill the second screen-fade slot. Returns the caller's slot value as the first step
 * leaves it. The reset status is scratch and is returned as 0. */

sub_80062EC_result run_sub_80062EC(u32 slot) {
    sub_80062EC_result out;

    clear_screen_fade_block(0);
    clear_screen_fade_block(SECOND_FADE_SLOT_OFFSET);
    out.reset_status = 0;
    out.slot = slot;
    return out;
}

/* screenFade_resetSecondSlot_80062EC(slot = input, lr = return address) -> reset status, slot */
Next screenFade_resetSecondSlot_80062EC(void) {
    sub_80062EC_result out = run_sub_80062EC(R5);
    R5 = out.slot;
    RETURN_TO_CALLER();
}

/* ── IsScreenFadeActive ── */
/* Read the ActiveFlag byte of the first screen-fade slot. */
u32 screen_fade_active_flag(void) {
    return eScreenFade.ActiveFlag;
}

/* IsScreenFadeActive (080062F8): checks the first fade slot.
 * Outputs: r0 = active flag, r1 = 1, r3 = 0, flags set by comparing the flag with 1.
 * The second entry at 080062FC uses offset oScreenFade_Size and is not part of this adapter. */
Next IsScreenFadeActive(void) {
    R3 = 0;
    R0 = screen_fade_active_flag();
    R1 = 1;
    SET_FLAGS_CMP(R0, R1);
    RETURN_TO_CALLER();
}

/* ── isScreenFadeActive_80062FC ── */
/* Result of checking one screen fade slot: its ActiveFlag byte, and the slot offset that was used. */

enum {
    SECOND_FADE_SLOT_isScreenFadeActive_80062FC = 1 /* index of the screen fade slot checked by default */
};

/* Reads the ActiveFlag byte of a screen fade slot; fade_offset is that slot's byte offset from eScreenFade.
 * The caller compares the result with 1 to test whether the fade is active. */
static ScreenFadeCheck check_screen_fade_active(const ScreenFade *fade, u32 fade_offset) {
    ScreenFadeCheck check;
    check.fade_offset = fade_offset;
    check.active_flag = fade->ActiveFlag;
    return check;
}

/* Entry from isScreenFadeActive_80062FC: checks the default (second) screen fade slot. */
ScreenFadeCheck check_default_screen_fade_active(void) {
    return check_screen_fade_active(&eScreenFade + SECOND_FADE_SLOT_isScreenFadeActive_80062FC,
                                    SECOND_FADE_SLOT_isScreenFadeActive_80062FC * sizeof(ScreenFade));
}

/* isScreenFadeActive_80062FC(): r0 = active flag, r1 = 1, r3 = fade offset; flags from CMP r0, r1. */
Next isScreenFadeActive_80062FC(void) {
    ScreenFadeCheck check = check_default_screen_fade_active();
    R0 = check.active_flag;
    R1 = 1;
    R3 = check.fade_offset;
    SET_FLAGS_CMP(R0, R1);
    RETURN_TO_CALLER();
}

/* IsScreenFadeActive_common(): same check, but the fade offset comes in r3. */
Next IsScreenFadeActive_common(void) {
    ScreenFadeCheck check = check_screen_fade_active(G(ScreenFade, A_eScreenFade + R3), R3);
    R0 = check.active_flag;
    R1 = 1;
    R3 = check.fade_offset;
    SET_FLAGS_CMP(R0, R1);
    RETURN_TO_CALLER();
}

/* ── subsystem_triggerTransition_800630A ── */
/* One of the two screen-fade slots; layout as this function uses it. */
typedef struct {
    u8 Active;
    u8 StateOffset; /* byte offset of the fade's handler in the state table */
    u8 pad_02[0x1E];
} ScreenFadeSlot;

/* kept-bits mask meaning the handler's own leftover value stands unchanged */
#define KEEP_WHOLE_SLOT 0xFFFFFFFF

enum {
    SCREEN_FADE_SLOTS = 2,
    SCREEN_FADE_ACTIVE = 1,

    /* fade states, as byte offsets into the handler table */
    STATE_REPAINT_1 = 0x00,
    STATE_GRAY_STEP_1 = 0x04,
    STATE_REPAINT_2 = 0x08,
    STATE_GRAY_STEP_2 = 0x0C,
    STATE_REPAINT_3 = 0x10,
    STATE_GRAY_STEP_3 = 0x14,
    STATE_REPAINT_4 = 0x18,
    STATE_GRAY_STEP_4 = 0x1C,
    STATE_REPAINT_5 = 0x20,
    STATE_GRAY_STEP_5 = 0x24,
    STATE_REPAINT_6 = 0x28,
    STATE_PALETTE_TICK = 0x2C,
    STATE_REPAINT_7 = 0x30,
    STATE_GRAY_STEP_6 = 0x34,
    STATE_REPAINT_8 = 0x38,
    STATE_GRAY_STEP_7 = 0x3C,
    STATE_REPAINT_9 = 0x40,
    STATE_GRAY_STEP_8 = 0x44,
    STATE_REPAINT_10 = 0x48,
    STATE_GRAY_STEP_9 = 0x4C,
    STATE_REPAINT_11 = 0x50,
    STATE_GRAY_STEP_10 = 0x54,
    STATE_REPAINT_12 = 0x58,
    STATE_GRAY_STEP_11 = 0x5C,
    STATE_REPAINT_13 = 0x60,
    STATE_GRAY_STEP_12 = 0x64,
    STATE_GRAY_COUNTDOWN = 0x68,
    STATE_REPAINT_14 = 0x6C,
    STATE_GRAY_STEP_13 = 0x70,
    STATE_REPAINT_15 = 0x74,
    STATE_GRAY_STEP_14 = 0x78,
    STATE_REPAINT_16 = 0x7C,
    STATE_GRAY_STEP_15 = 0x80,
    STATE_REPAINT_17 = 0x84,
    STATE_GRAY_STEP_16 = 0x88
};

u32 advance_and_repaint_fade(Rec_screen_fade_update_fade *fade);
u32 advance_gray_fade(Rec_step_gray_fade_fade *fade);
FadeTickResult fade_tick(Rec_fade_tick_state *state);
void update_fade_down(ScreenFade *fade);

/* Advance every active screen fade/transition by running the handler for its
 * current state. The result describes what the last handler run leaves as the
 * palette-fill leftover: either its own, or the palette tick's replacement.
 * slot_kept_mask_value is set by the last of these calls: step_gray_fade, fade_tick; it stays as it is when there is none. */
static FadeTickResult update_screen_fades(u32 *slot_kept_mask_value) {
    FadeTickResult result = {0, KEEP_WHOLE_SLOT, 0};

    for (u32 i = 0; i < SCREEN_FADE_SLOTS; i++) {
        ScreenFadeSlot *slot = (ScreenFadeSlot *)&eScreenFade + i;

        if (slot->Active != SCREEN_FADE_ACTIVE) {
            continue;
        }

        /* a later handler's repaint supersedes an earlier tick's replacement */
        result.slot_kept_mask = KEEP_WHOLE_SLOT;
        result.slot_value = 0;

        switch (slot->StateOffset) {
        case STATE_REPAINT_1:
        case STATE_REPAINT_2:
        case STATE_REPAINT_3:
        case STATE_REPAINT_4:
        case STATE_REPAINT_5:
        case STATE_REPAINT_6:
        case STATE_REPAINT_7:
        case STATE_REPAINT_8:
        case STATE_REPAINT_9:
        case STATE_REPAINT_10:
        case STATE_REPAINT_11:
        case STATE_REPAINT_12:
        case STATE_REPAINT_13:
        case STATE_REPAINT_14:
        case STATE_REPAINT_15:
        case STATE_REPAINT_16:
        case STATE_REPAINT_17:
            *slot_kept_mask_value = advance_and_repaint_fade((Rec_screen_fade_update_fade *)slot);
            break;
        case STATE_GRAY_STEP_1:
        case STATE_GRAY_STEP_2:
        case STATE_GRAY_STEP_3:
        case STATE_GRAY_STEP_4:
        case STATE_GRAY_STEP_5:
        case STATE_GRAY_STEP_6:
        case STATE_GRAY_STEP_7:
        case STATE_GRAY_STEP_8:
        case STATE_GRAY_STEP_9:
        case STATE_GRAY_STEP_10:
        case STATE_GRAY_STEP_11:
        case STATE_GRAY_STEP_12:
        case STATE_GRAY_STEP_13:
        case STATE_GRAY_STEP_14:
        case STATE_GRAY_STEP_15:
        case STATE_GRAY_STEP_16:
            *slot_kept_mask_value = advance_gray_fade((Rec_step_gray_fade_fade *)slot);
            break;
        case STATE_PALETTE_TICK:
            FadeTickResult tick_result = fade_tick((Rec_fade_tick_state *)slot);
            *slot_kept_mask_value = ((*slot_kept_mask_value) & tick_result.slot_kept_mask) | tick_result.slot_value;
            result = tick_result;
            break;
        case STATE_GRAY_COUNTDOWN:
            update_fade_down(&eScreenFade + i);
            break;
        default: /* not a fade state: outside the handler table */
            break;
        }
    }
    return result;
}

/* subsystem_triggerTransition_800630A() */
Next subsystem_triggerTransition_800630A(void) {
    u32 r4 = R4, r6 = R6, r7 = R7;
    FadeTickResult result = update_screen_fades(&R3);
    R3 = (R3 & result.slot_kept_mask) | result.slot_value;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── screenFade_StopAndFreePalettes_8006330 ── */
PaletteSlot terminate_palette_slot(u32 slotIndex);
/* generated wrapper: Terminate_ePalette20097a0_Transform calls its typed function terminate_palette_slot directly (C values, no guest registers) */
static inline u32 call_Terminate_ePalette20097a0_Transform(u32 slotIndex) {
    return (u32)(uintptr_t)terminate_palette_slot(slotIndex).slotAddress;
}

ScreenFade *init_screen_fade_block(u32 fadeOffset, ScreenFade *callerFade);

/* One eScreenFade entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u8 PaletteBase;
    u8 pad_0D[0x13];
} ScreenFadePaletteRecord;

/* The fade's two palette pool slots, counted from its palette base. */
enum { FADE_FIRST_PALETTE_SLOT = 0x12, FADE_SECOND_PALETTE_SLOT = 0x13 };

/* Stop one screen fade and free the two palette slots it was using.
 * fadeOffset is the byte offset of the fade's entry in eScreenFade.
 * Returns the address of the second freed slot. */
u32 stop_and_free_fade_palettes(u32 fadeOffset) {
    ScreenFade *entry = (ScreenFade *)((u8 *)&eScreenFade + fadeOffset);
    ScreenFadePaletteRecord *fade = (ScreenFadePaletteRecord *)init_screen_fade_block(fadeOffset, entry);

    /* The palette base is read again before each call. */
    call_Terminate_ePalette20097a0_Transform(fade->PaletteBase + FADE_FIRST_PALETTE_SLOT);
    return call_Terminate_ePalette20097a0_Transform(fade->PaletteBase + FADE_SECOND_PALETTE_SLOT);
}

Next screenFade_StopAndFreePalettes_8006330(void) {
    stop_and_free_fade_palettes(R0);
    RETURN_TO_CALLER();
}

/* ── screenFade_InitFadeBlock_800634C ── */
/* screenFade_InitFadeBlock_800634C: resets one fade block, found at a byte offset into eScreenFade.
 * The block offset >> 4 is stored as the fade's step count; the other fields written are cleared.
 * callerFade is handed back unchanged. */
ScreenFade *init_screen_fade_block(u32 fadeOffset, ScreenFade *callerFade) {
    ScreenFade *fade = (ScreenFade *)((u8 *)&eScreenFade + fadeOffset);
    /* layout of the bytes that ScreenFade leaves as padding */
    Rec_init_screen_fade_block_block *block = (Rec_init_screen_fade_block_block *)fade;

    block->unk_0C = fadeOffset >> 4; /* step count from the block offset */
    fade->ActiveFlag = 0;
    block->unk_00 = 0;
    block->unk_02 = 0;
    block->unk_0D = 0;

    return callerFade;
}

/* screenFade_InitFadeBlock_800634C(r0 = fade block offset) -> r5 (unchanged) */
Next screenFade_InitFadeBlock_800634C(void) {
    R5 = (u32)(uintptr_t)init_screen_fade_block(R0, G(ScreenFade, R5));
    RETURN_TO_CALLER();
}

/* ── screenFade_advanceAndRepaint_8006366 ── */
/* One screen fade, as this function uses it:
 *   unk_02  started flag, latched on the first update; the countdown starts the frame after
 *   unk_04  step taken off the fade time on each update
 *   unk_06  fade time left
 *   unk_08  priority handed to both palette repaints
 *   unk_0A  fade time at which the fade is finished
 *   unk_0C  base palette slot
 *   unk_10, unk_14  the two palettes to repaint
 *   unk_18, unk_1C  their color counts */

u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);
u32 stop_and_free_fade_palettes(u32 fadeOffset);

enum {
    FADE_PALETTE1_SLOT_OFFSET = 0x12, /* first palette's slot, from the base slot */
    FADE_PALETTE2_SLOT_OFFSET = 0x13, /* second palette's slot, from the base slot */
};

/* Advance one screen fade by a frame.
 *
 * The first update only latches the started flag.  From then on the fade time ticks down
 * by the step, clamped at zero; while it is still above the end value the fade's two
 * palettes are repainted with a plain grey whose brightness follows the countdown, and
 * once the end value is reached the fade is stopped and its palettes freed.
 *
 * Returns the old started flag when the fade is stopped, else the result of the second
 * palette repaint. */
u32 advance_and_repaint_fade(Rec_screen_fade_update_fade *fade) {
    u16 counter = fade->unk_06;
    u16 step = fade->unk_04;
    u8 started = fade->unk_02;

    fade->unk_02 = 1;

    /* The frame the fade appears on does not tick down yet. */
    if (started) {
        if (counter >= step) {
            counter -= step;
        } else {
            counter = 0;
        }
    }
    fade->unk_06 = counter;

    u16 end_counter = fade->unk_0A;
    if (counter <= end_counter) {
        stop_and_free_fade_palettes((uintptr_t)fade - A_eScreenFade);
        return started;
    }

    /* One grey for both palettes, with B = G = R = fade time >> 4. */
    u32 level = counter >> 4;
    u32 color = level | (level << 5) | (level << 10);

    set_palette_slot((Palette20097a0 *)ePalette20097a0 + fade->unk_0C + FADE_PALETTE1_SLOT_OFFSET, fade->unk_08, color,
                     fade->unk_18, fade->unk_10);
    return set_palette_slot((Palette20097a0 *)ePalette20097a0 + fade->unk_0C + FADE_PALETTE2_SLOT_OFFSET, fade->unk_08,
                            color, fade->unk_1C, fade->unk_14);
}

/* The fade step for callers that do not need the palette slot's result. */
void screen_fade_update(Rec_screen_fade_update_fade *fade) {
    advance_and_repaint_fade(fade);
}

/* screenFade_advanceAndRepaint_8006366(r5 = fade entry) -> r3: per-frame update of one screen fade. */
Next screenFade_advanceAndRepaint_8006366(void) {
    R3 = advance_and_repaint_fade(G(Rec_screen_fade_update_fade, R5));
    RETURN_TO_CALLER();
}

/* ── screenFade_tickGreyCountdown_80063C0 ── */
u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);
void load_sprite_palettes(ScreenFade *sprite, u32 paletteArg);
void screenFade_startOrLoadPalettes_with_advance_gray_fade_value(u32 paletteIndex, ScreenFade *fadeAddr,
                                                                 u32 callerValue, u32 *advance_gray_fade_value);

/* start of the fade state block, layout as this function uses it */
typedef struct {
    u8 pad_00[2];
    u8 Started; /* 0 until the first update */
} GreyCountdownHeader;

/* rest of the fade state block after the active flag, layout as this function uses it */
typedef struct {
    u16 Step;         /* amount subtracted from the level each update */
    u16 Level;        /* current fade level */
    u16 FillPriority; /* priority of both palette fills */
    u16 EndLevel;     /* filling stops at or below this level */
    u8 PaletteSlot;
    u8 pad_09[3];
    u32 PaletteA;
    u32 PaletteB;
    u16 ColorCountA;
    u8 pad_16[2];
    u16 ColorCountB;
    u8 pad_1A[2];
} GreyCountdownState;

enum {
    FILL_A_SLOT_OFFSET = 0x12, /* software palette slots, counted from the fade's slot */
    FILL_B_SLOT_OFFSET = 0x13
};

/* Advance a downward fade by one update. While the level is above the end level,
 * fill the two software palette slots with a gray of that brightness and reload
 * the sprite palettes; otherwise hand off to the screen fade routine.
 * advance_gray_fade_value is set by the last of these calls: screenFade_startOrLoadPalettes, set_palette_slot; it stays as it is when there is none. */
void update_fade_down_with_advance_gray_fade_value(ScreenFade *fade, u32 *advance_gray_fade_value) {
    GreyCountdownHeader *header = (GreyCountdownHeader *)fade->pad_00;
    GreyCountdownState *state = (GreyCountdownState *)fade->pad_04;
    s32 level = state->Level;
    s32 step = state->Step;
    u8 started = header->Started;

    header->Started = 1;

    /* the first update shows the starting level unchanged */
    if (started != 0) {
        level -= step;
        if (level < 0) {
            level = 0;
        }
    }
    state->Level = level;

    if (level <= state->EndLevel) {
        screenFade_startOrLoadPalettes_with_advance_gray_fade_value(level, fade, 1, advance_gray_fade_value);
        return;
    }

    /* same intensity in all three 5-bit color channels */
    u32 intensity = level >> 4;
    u32 gray = intensity | (intensity << 5) | (intensity << 10);

    Palette20097a0 *slots = (Palette20097a0 *)ePalette20097a0;

    set_palette_slot(&slots[state->PaletteSlot + FILL_A_SLOT_OFFSET], state->FillPriority, gray, state->ColorCountA,
                     state->PaletteA);
    *advance_gray_fade_value = set_palette_slot(&slots[state->PaletteSlot + FILL_B_SLOT_OFFSET], state->FillPriority,
                                                gray, state->ColorCountB, state->PaletteB);
    load_sprite_palettes(fade, gray);
}

/* The same for callers that do not need advance_gray_fade_value. */
void update_fade_down(ScreenFade *fade) {
    u32 advance_gray_fade_value = 0;
    update_fade_down_with_advance_gray_fade_value(fade, &advance_gray_fade_value);
}

/* screenFade_tickGreyCountdown_80063C0(r5 = fade state); r0-r3 and flags are left as the last callee set them */
Next screenFade_tickGreyCountdown_80063C0(void) {
    u32 saved_r4 = R4, saved_r6 = R6; /* the callees can leave these changed */
    update_fade_down_with_advance_gray_fade_value(G(ScreenFade, R5), &R3);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── sprite_loadPalettes ── */
u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);

/* Palette data of a sprite record, layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u16 PaletteId;
    u8 pad_0A[2];
    u8 SlotBase;
    u8 pad_0D[3];
    u32 FirstBlocks;
    u32 SecondBlocks;
    u16 FirstBlockIndex;
    u8 pad_1A[2];
    u16 SecondBlockIndex;
    u8 pad_1E[2];
} SpritePaletteRecord;

enum {
    FIRST_SLOT_OFFSET = 0x14,
    SECOND_SLOT_OFFSET = 0x15,
    FIRST_COLOR_COUNT = 2,
    SECOND_COLOR_COUNT = 4,
};

/* One palette fill for a sprite. The fill source is the block at blocks,
 * offset by blockIndex (32 bytes per entry). The palette ID and the slot base
 * come from the sprite record. */
static u32 load_sprite_palette_block(const SpritePaletteRecord *record, u32 paletteArg, u32 blocks, u16 blockIndex,
                                     u32 colorCount, u32 slotOffset) {
    u32 block = blocks + (blockIndex << 5);
    u32 paletteId = record->PaletteId;
    u32 slot = record->SlotBase + slotOffset;
    return set_palette_slot((Palette20097a0 *)ePalette20097a0 + slot, paletteId, paletteArg, colorCount, block);
}

/* Load the two palette blocks (slots 0x14 and 0x15 past the base) for a sprite. */
PaletteLoadResult load_palette_pair(ScreenFade *sprite, u32 paletteArg) {
    const SpritePaletteRecord *record = (const SpritePaletteRecord *)sprite;

    load_sprite_palette_block(record, paletteArg, record->FirstBlocks, record->FirstBlockIndex, FIRST_COLOR_COUNT,
                              FIRST_SLOT_OFFSET);
    u32 fillResult = load_sprite_palette_block(record, paletteArg, record->SecondBlocks, record->SecondBlockIndex,
                                               SECOND_COLOR_COUNT, SECOND_SLOT_OFFSET);
    return (PaletteLoadResult){SECOND_COLOR_COUNT, fillResult};
}

void load_sprite_palettes(ScreenFade *sprite, u32 paletteArg) {
    load_palette_pair(sprite, paletteArg);
}

/* sprite_loadPalettes(r5 = sprite, r6 = palette argument). r2 and r3 are left
 * as the second fill has them; r4 keeps its entry value. */
Next sprite_loadPalettes(void) {
    u32 savedR4 = R4;
    PaletteLoadResult result = load_palette_pair(G(ScreenFade, R5), R6);
    R4 = savedR4;
    R2 = result.colorCount;
    R3 = result.fillResult;
    RETURN_TO_CALLER();
}

/* ── screenFade_startOrLoadPalettes_8006444 ── */
enum {
    FIRST_PALETTE_LOAD_INDEX = 0x10, /* indices below this start a screen fade instead */
    GRAY_FADE_ID = 0x64,             /* screen fade started by those low indices */
    GRAY_FADE_TIMER = 0xFF
};

PaletteLoadResult load_palette_pair(ScreenFade *sprite, u32 paletteArg);
ScreenFade *init_screen_fade_block(u32 fadeOffset, ScreenFade *callerFade);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 advance_gray_fade(Rec_step_gray_fade_fade *fade);

/* Palette/fade dispatcher.
 * A palette index below the limit (signed compare) starts a screen fade: reset the
 * caller's fade block, start the gray fade, then step its two-slot gray shade.
 * Otherwise pack index/16 into all three 5-bit channels of a grey colour and load
 * the palettes with it.
 * advance_gray_fade_value is set from the last step_gray_fade call; it stays as it is when there is none. */
void screenFade_startOrLoadPalettes_with_advance_gray_fade_value(u32 paletteIndex, ScreenFade *fadeAddr,
                                                                 u32 callerValue, u32 *advance_gray_fade_value) {
    if ((s32)paletteIndex < FIRST_PALETTE_LOAD_INDEX) {
        ScreenFade *fade = init_screen_fade_block((uintptr_t)fadeAddr - A_eScreenFade, fadeAddr);
        /* The last two arguments are only handed back when no fade is started. */
        set_screen_fade(GRAY_FADE_ID, GRAY_FADE_TIMER, 0);
        *advance_gray_fade_value = advance_gray_fade((Rec_step_gray_fade_fade *)fade);
        return;
    }

    u32 shade = paletteIndex >> 4;
    u32 greyColor = shade | (shade << 5) | (shade << 10);
    *advance_gray_fade_value = load_palette_pair(fadeAddr, greyColor).fillResult;
}

/* The same for callers that do not need advance_gray_fade_value. */
void screenFade_startOrLoadPalettes(u32 paletteIndex, ScreenFade *fadeAddr, u32 callerValue) {
    u32 advance_gray_fade_value = 0;
    screenFade_startOrLoadPalettes_with_advance_gray_fade_value(paletteIndex, fadeAddr, callerValue,
                                                                &advance_gray_fade_value);
}

/* screenFade_startOrLoadPalettes_8006444: r1 = palette index, r5 = fade address.
 * r4 and r6 are preserved across the callees. */
Next screenFade_startOrLoadPalettes_8006444(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    screenFade_startOrLoadPalettes_with_advance_gray_fade_value(R1, G(ScreenFade, R5), R4, &R3);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── screenFade_stepGrayTwoSlots_800647C ── */
u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);

enum {
    FIRST_FADE_PALETTE_SLOT = 0x12, /* added to the fade's slot base */
    SECOND_FADE_PALETTE_SLOT = 0x13
};

/* Advance the fade by one step (stopping at its limit, which ends it), then fill two
 * software palette slots with the matching gray color.
 * Returns what the second slot fill returns. */
u32 advance_gray_fade(Rec_step_gray_fade_fade *fade) {
    u32 level = fade->unk_06 + fade->unk_04;
    u32 limit = fade->unk_0A;

    if (level >= limit) {
        fade->unk_03 = 0;
        level = limit;
    }
    fade->unk_06 = level;

    /* same intensity in the red, green and blue fields of a 15-bit color */
    u32 intensity = level >> 4;
    u32 gray = intensity | (intensity << 5) | (intensity << 10);

    Palette20097a0 *slots = (Palette20097a0 *)ePalette20097a0;

    set_palette_slot(&slots[fade->unk_0C + FIRST_FADE_PALETTE_SLOT], fade->unk_08, gray, fade->unk_18, fade->unk_10);
    return set_palette_slot(&slots[fade->unk_0C + SECOND_FADE_PALETTE_SLOT], fade->unk_08, gray, fade->unk_1C,
                            fade->unk_14);
}

/* One gray fade step for callers in C; hands their value back unchanged. */
u32 step_gray_fade(Rec_step_gray_fade_fade *fade, u32 saved_r4) {
    advance_gray_fade(fade);
    return saved_r4;
}

/* screenFade_stepGrayTwoSlots_800647C(r5 = fade state) -> r3 = result of the second slot fill */
Next screenFade_stepGrayTwoSlots_800647C(void) {
    R3 = advance_gray_fade(G(Rec_step_gray_fade_fade, R5));
    RETURN_TO_CALLER();
}

/* ── fade_tick_80064BE ── */
#define KEEP_ALL_BITS 0xFFFFFFFF

/*
 * Color-fade stepper (fade_tick_80064BE).
 *
 * The fade state block describes a fade that repaints two palette slots a
 * little further every tick:
 *   +0x03 u8   running flag, cleared once the fade has finished
 *   +0x04 u16  step added to the position every tick
 *   +0x06 u16  current fade position
 *   +0x08 u16  first argument for the palette update call
 *   +0x0A u16  end position; reaching it ends the fade
 *   +0x0C u8   base palette slot number
 *   +0x10 u32 / +0x18 u16  description of the first palette slot to repaint
 *   +0x14 u32 / +0x1C u16  description of the second palette slot to repaint
 *
 * After the position is updated and the two palette slots are repainted, the
 * color cycle is stepped while the fade is still running, or the transform
 * effect is torn down once it has finished.
 */

u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);
ColorCycleResult advance_color_cycle(Rec_step_color_cycle_object *object);
u32 teardown_transform_effect(Rec_teardown_transform_effect_effect *effect);

enum {
    /* byte offsets of the handlers in the original's jump table */
    FADE_HANDLER_STEP = 0,
    FADE_HANDLER_END = 4,

    /* palette slots repainted by the fade, counted from the base slot */
    FIRST_FADE_SLOT_fade_tick_80064BE = 0x12,
    SECOND_FADE_SLOT = 0x13
};

/* slot_result is set by the last of these calls: set_palette_slot, step_color_cycle. */
FadeTickResult fade_tick_with_slot_result(Rec_fade_tick_state *state, u32 *slot_result) {
    FadeTickResult result = {0, 0, 0};
    u32 end = state->unk_0A;
    u32 pos = state->unk_06 + (u32)state->unk_04;
    u32 handler = FADE_HANDLER_STEP;

    if ((s32)pos >= (s32)end) {
        state->unk_03 = 0; /* fade finished: clear the running flag ... */
        pos = end;         /* ... and clamp the position at the end value */
        handler = FADE_HANDLER_END;
    }
    state->unk_06 = pos;

    /* Broadcast the position's top bits as one gray level to the R, G and B
     * parts of an RGB555 color. */
    u32 level = pos >> 4;
    u32 color = level | (level << 5) | (level << 10);

    set_palette_slot((Palette20097a0 *)ePalette20097a0 + state->unk_0C + FIRST_FADE_SLOT_fade_tick_80064BE,
                     state->unk_08, color, state->unk_18, state->unk_10);
    u32 second_fill = set_palette_slot((Palette20097a0 *)ePalette20097a0 + state->unk_0C + SECOND_FADE_SLOT,
                                       state->unk_08, color, state->unk_1C, state->unk_14);
    *slot_result = second_fill;

    switch (handler) {
    case FADE_HANDLER_STEP:
        ColorCycleResult cycle_result = advance_color_cycle((Rec_step_color_cycle_object *)state);
        *slot_result = cycle_result.slot_result;
        result.handler_value = cycle_result.mosaic_high;
        result.slot_kept_mask = KEEP_ALL_BITS; /* the step repaints its own slots */
        break;
    case FADE_HANDLER_END:
        result.handler_value = teardown_transform_effect((Rec_teardown_transform_effect_effect *)state);
        result.slot_value = second_fill; /* the teardown fills no slot */
        break;
    default: /* no other table entry is selected */
        break;
    }
    return result;
}

/* The same for callers that do not need slot_result. */
FadeTickResult fade_tick(Rec_fade_tick_state *state) {
    u32 slot_result = 0;
    return fade_tick_with_slot_result(state, &slot_result);
}

/* fade_tick_80064BE(r5 = fade state block) */
Next fade_tick_80064BE(void) {
    /* The original body runs between push {r4-r7,lr} / pop {r4-r7,pc}, so the
     * caller's r4, r6 and r7 must survive the calls inside. */
    u32 r4 = R4, r6 = R6, r7 = R7;
    FadeTickResult result = fade_tick_with_slot_result(G(Rec_fade_tick_state, R5), &R3);
    R3 = (R3 & result.slot_kept_mask) | result.slot_value;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── e_stepColorCycle ── */
u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);

enum {
    COLOR_CYCLE_STEPS = 0x10, /* the step counter stops advancing at the last step */
    FIRST_CYCLE_SLOT = 0x14,  /* software palette slot filled from the first palette */
    SECOND_CYCLE_SLOT = 0x15, /* software palette slot filled from the second palette */
    CYCLE_SLOT_PRIORITY = 0,
    CYCLE_COLOR_COUNT = 0x10,
    RENDER_DIRTY_PALETTE = 0x40, /* render dirty bit that requests a palette refresh */
    RENDER_LAYER_FLAG = 0x40     /* bit set in each of the three render layer control words */
};

/* layout as this function uses it: the two layer control words of RenderInfo before BG3Control */
typedef struct {
    u8 pad_00[6];
    u16 BG1Control;
    u16 BG2Control;
} RenderInfoLayerControls;

/* Advance one step of an object's palette color cycle.
 * Fills two software palette slots from the object's two palettes using the
 * current step's table value, marks the palettes dirty, and advances the step
 * counter until the last step.
 * It also flags three render layers and sets the mosaic size from the object's
 * halfword at unk_06. */
ColorCycleResult advance_color_cycle(Rec_step_color_cycle_object *object) {
    ColorCycleResult result;

    set_palette_slot((Palette20097a0 *)ePalette20097a0 + FIRST_CYCLE_SLOT, CYCLE_SLOT_PRIORITY,
                     byte_80065BC[object->unk_0D], CYCLE_COLOR_COUNT, object->unk_10);
    result.slot_result = set_palette_slot((Palette20097a0 *)ePalette20097a0 + SECOND_CYCLE_SLOT, CYCLE_SLOT_PRIORITY,
                                          byte_80065BC[object->unk_0D], CYCLE_COLOR_COUNT, object->unk_14);

    eRenderDirtyFlags = RENDER_DIRTY_PALETTE;

    /* Advance the cycle, holding at the last step */
    u32 next_step = object->unk_0D + 1;
    if (next_step < COLOR_CYCLE_STEPS) {
        object->unk_0D = next_step;
    }

    /* Flag the three render layer controls */
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    RenderInfoLayerControls *layer_controls = (RenderInfoLayerControls *)render_info;
    layer_controls->BG1Control |= RENDER_LAYER_FLAG;
    layer_controls->BG2Control |= RENDER_LAYER_FLAG;
    render_info->BG3Control |= RENDER_LAYER_FLAG;

    /* Replicate the object's nibble into the mosaic size */
    u32 nibble = object->unk_06 >> 4;
    result.mosaic_high = nibble << 12;
    render_info->MosaicSize = nibble | (nibble << 8) | result.mosaic_high;

    return result;
}

/* Step the color cycle and return the top nibble part of the mosaic size. */
u32 step_color_cycle(Rec_step_color_cycle_object *object) {
    return advance_color_cycle(object).mosaic_high;
}

/* e_stepColorCycle(r5 = object, r10 = toolkit) -> r3 (from the second palette fill) */
Next e_stepColorCycle(void) {
    ColorCycleResult result = advance_color_cycle(G(Rec_step_color_cycle_object, R5));
    R2 = result.mosaic_high;
    R3 = result.slot_result;
    RETURN_TO_CALLER();
}
