/*
 * engine/palette_transforms.c
 * Colour arithmetic on whole palettes, from internal RAM.
 * The software palettes and the timed transforms on them, with the armed event callback beside them.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── palette_combineColorsCarryMask_3005F34 ── */
/* Mixes two values with a bit-sliced sum, masks and shifts the result down to
 * an 11-bit index, offsets it by k, and returns the combined value.
 * The bit meaning of the inputs is not known from this function alone. */
static u32 mix_values(u32 a, u32 b, u32 m, u32 mask, u32 k) {
    /* Bit-sliced sum of a and b, with the carry bits shifted up by one */
    u32 sum = ((a & b) << 1) + ((a ^ b) & m);

    /* Keep the masked low 16 bits, then take bits 5..15 as an 11-bit index */
    u32 index = ((sum & mask) & 0xFFFF) >> 5;

    /* Offset by k and scramble with k again */
    index = (index + k) ^ k;

    /* Subtract the index from the plain sum of a and b, then OR the index in */
    return ((a + b) - index) | index;
}

/* palette_combineColorsCarryMask_3005F34(r0 = a, r1 = b, r2 = m, r3 = mask, r8 = k) -> r0 */
Next palette_combineColorsCarryMask_3005F34(void) {
    R0 = mix_values(R0, R1, R2, R3, R8);
    RETURN_TO_CALLER();
}

/* ── palette_subtractColorsWithCarryMask_3005F56 ── */
/* palette_subtractColorsWithCarryMask_3005F56: 03005F56-03005F78 THUMB, bn6f asm38.s:628
 * r0 = a, r1 = b, r2 = c, r3 = mask, r8 = offset.
 * Returns (b | t) - (a | t), where t is an 11-bit value built from a, b, c, mask and offset.
 * The flags from the final SUBS are not read by callers, so the adapter does not set them. */
static u32 masked_mix_difference(u32 a, u32 b, u32 c, u32 mask, u32 offset) {
    u32 not_b = ~b;

    /* Bits where a is set and b is clear, shifted up one place. */
    u32 shifted = (a & not_b) << 1;

    /* Bits where a and b differ, restricted to c. */
    u32 differ_in_c = (not_b ^ a) & c;

    /* Keep the masked sum's low 16 bits, then take bits 5..15 as an 11-bit index. */
    u32 index = ((shifted + differ_in_c) & mask);
    index = (index << 16) >> 21;

    /* Offset and fold the index into a single value t. */
    u32 t = (index + offset) ^ offset;

    /* OR t into both operands, then return their difference. */
    u32 b_with_t = b | t;
    u32 a_with_t = a | t;
    return b_with_t - a_with_t;
}

/* palette_subtractColorsWithCarryMask_3005F56(r0 = a, r1 = b, r2 = c, r3 = mask, r8 = offset) -> r0 */
Next palette_subtractColorsWithCarryMask_3005F56(void) {
    R0 = masked_mix_difference(R0, R1, R2, R3, R8);
    RETURN_TO_CALLER();
}

/* ── color_lerpTowardWhite ── */
/* BGR555 colours hold three 5-bit channels: red in bits 0-4, green in 5-9, blue in 10-14. */
enum {
    BGR555_CHANNEL_MAX = 31,    /* largest value of one 5-bit channel */
    BGR555_CHANNEL_MASK = 0x1F, /* isolates one 5-bit channel */
};

/* One colour channel of the fade: (31 - c) * factor / 16, computed in 32 bits
 * as the original does (channel shifted up by 12, then multiplied, then >> 16). */
static u32 fade_channel_toward_white(u32 channel5, u32 factor) {
    u32 inverted = BGR555_CHANNEL_MAX - channel5;
    return ((inverted << 12) * factor) >> 16;
}

/* Blend a BGR555 colour toward white. Each 5-bit channel is scaled by its own
 * factor, the scaled channels are repacked into BGR555 positions, and the
 * original colour value is added to the result. */
static u32 color_lerp_toward_white(u32 color, u32 factorR, u32 factorG, u32 factorB) {
    u32 red = color & BGR555_CHANNEL_MASK;
    u32 green = (color >> 5) & BGR555_CHANNEL_MASK;
    u32 blue = (color >> 10) & BGR555_CHANNEL_MASK;

    u32 red_out = fade_channel_toward_white(red, factorR);
    u32 green_out = fade_channel_toward_white(green, factorG);
    u32 blue_out = fade_channel_toward_white(blue, factorB);

    u32 packed = red_out | (green_out << 5) | (blue_out << 10);
    return color + packed;
}

/* color_lerpTowardWhite(r1 = factor, r2 = green factor, r3 = blue factor, r5 = colour) -> r0
 * Also leaves r8 = colour and r12 = red factor (the original's copy of r1). */
Next color_lerpTowardWhite(void) {
    R0 = color_lerp_toward_white(R5, R1, R2, R3);
    R8 = R5;
    R12 = R1;
    RETURN_TO_CALLER();
}

/* ── palette_subtractScaledColor_3005FFA ── */
/* One 5-bit colour channel: red at bit 0, green at bit 5, blue at bit 10 of a BGR555 colour. */
enum {
    CHANNEL_MASK = 0x1F,
    GREEN_SHIFT = 5,
    BLUE_SHIFT = 10,
};

/* Subtract a colour-scaled copy of a 15-bit BGR colour from the colour itself.
 * Each 5-bit channel (red bits 0-4, green 5-9, blue 10-14) is multiplied by its
 * 16.16 fixed-point scale factor and shifted back into place. */
static u32 subtract_scaled_color(u32 color, u32 red_scale, u32 green_scale, u32 blue_scale) {
    u32 red = color & CHANNEL_MASK;
    u32 green = (color >> GREEN_SHIFT) & CHANNEL_MASK;
    u32 blue = (color >> BLUE_SHIFT) & CHANNEL_MASK;

    u32 scaled_red = ((red << 12) * red_scale) >> 16;
    u32 scaled_green = (((green << 12) * green_scale) >> 16) << GREEN_SHIFT;
    u32 scaled_blue = (((blue << 12) * blue_scale) >> 16) << BLUE_SHIFT;

    u32 scaled = scaled_red | scaled_green | scaled_blue;
    return color - scaled;
}

/* palette_subtractScaledColor_3005FFA(r1, r2, r3 = channel scales, r5 = colour) -> r0 = colour - scaled colour, r8 = colour */
Next palette_subtractScaledColor_3005FFA(void) {
    R0 = subtract_scaled_color(R5, R1, R2, R3);
    R8 = R5;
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
        slot->EffectRoutineOffset = priority;
        slot->SourceAddress = source;
        slot->PaletteCount = color_count;
        active = 1;
        slot->PalettePointerOrIndex = palette_ptr;
    }
    slot->ActiveFlag = active;
    return active;
}

Next palette_fillSoftwareSlot_8002378(void) {
    R3 = set_palette_slot(G(Palette20097a0, A_ePalette20097a0 + R3 * oPalette20097a0_Size), R0, R1, R2, R4);
    RETURN_TO_CALLER();
}

/* ── Terminate_ePalette20097a0_Transform ── */
/* Mark the palette slot inactive and return its size and address. */
PaletteSlot terminate_palette_slot(u32 slotIndex) {
    Palette20097a0 *pool = (Palette20097a0 *)ePalette20097a0;
    PaletteSlot slot;

    slot.size = sizeof(Palette20097a0);
    slot.slotAddress = &pool[slotIndex];
    slot.slotAddress->ActiveFlag = 0;
    return slot;
}

/* Terminate_ePalette20097a0_Transform(r0 = slot index) -> r1 = slot size, r2 = slot address */
Next Terminate_ePalette20097a0_Transform(void) {
    PaletteSlot slot = terminate_palette_slot(R0);
    R1 = slot.size;
    R2 = (u32)(uintptr_t)slot.slotAddress;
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
    const Palette20097a0 *slots = (const Palette20097a0 *)ePalette20097a0;
    return slots[index].ActiveFlag;
}

/* sprite_isPaletteActive(r0 = palette index) */
Next sprite_isPaletteActive(void) {
    sprite_is_palette_active(R0);
    RETURN_TO_CALLER();
}

/* ── e_anyPaletteFlagSet ── */
enum {
    /* the scan goes on only while the next slot's address, read as signed, is below this */
    PALETTE_FLAG_SCAN_LIMIT = 0x108
};

/* Scan palette flag slots, starting at ePalette20097a0.
 * Returns the first nonzero flag byte found, or 0 if the scan ends without one.
 * The limit is compared with the slot's address, not with an offset into the table.
 * The slot is checked before the limit, so the first slot is always read. */
static u32 find_set_palette_flag(void) {
    u8 *slot = ePalette20097a0;
    do {
        u8 flag = *slot;
        if (flag != 0) {
            return flag;
        }
        slot += sizeof(Palette20097a0);
    } while (slot < PALETTE_FLAG_SCAN_LIMIT);
    return 0;
}

/* e_anyPaletteFlagSet: 080023C6-080023E0 THUMB, bn6f asm00_0.s:5361
 *   outputs: none listed; the result is the flag byte or 0 */
Next e_anyPaletteFlagSet(void) {
    R0 = find_set_palette_flag();
    RETURN_TO_CALLER();
}

/* ── getPalleteAndTransition_80023E0 ── */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
void tint_colors(u32 color, bool subtract, u16 *colors, s32 byte_count);
void fade_colors(u32 factors, bool darken, u16 *colors, s32 byte_count);

enum {
    COLORS_PER_ROW = 16,
    PALETTE_ROW_BYTES = COLORS_PER_ROW * 2,
    PALETTE_BYTES = 0x200,
    PALETTE_SLOTS = 22,
    PALETTE_BLOCKS = 6 /* a smaller value in PalettePointerOrIndex names a block of the sprites' palette */
};

/* What a slot does to its colours (byte offsets into byte_8002450). */
enum { PALETTE_ADD_COLOR = 0, PALETTE_SUBTRACT_COLOR = 4, PALETTE_FADE_TO_WHITE = 8, PALETTE_FADE_TO_BLACK = 12 };

/* Copy the two palettes to the buffers that are shown, then apply the effect of every active slot to the copy. */
static void get_palette_and_transition(void) {
    copy_by_eight_words_CopyByEightWords(A_palette_3001960, A_iPalette3001B60, PALETTE_BYTES, 0);
    copy_by_eight_words_CopyByEightWords(A_byte_3001550, A_iPallete3001750, PALETTE_BYTES, 0);

    const Palette20097a0 *slots = (const Palette20097a0 *)ePalette20097a0;

    for (u32 i = 0; i < PALETTE_SLOTS; i++) {
        const Palette20097a0 *slot = &slots[i];
        if (slot->ActiveFlag == 0) {
            continue;
        }

        u16 *colors = (u16 *)(uintptr_t)slot->PalettePointerOrIndex;
        s32 rows = slot->PaletteCount;
        if ((s32)slot->PalettePointerOrIndex < PALETTE_BLOCKS) {
            /* the blocks' first rows follow each other: a block ends where the next one starts */
            const u8 *first_row = &unk_200F388[slot->PalettePointerOrIndex];
            colors = (u16 *)(uintptr_t)A_iPallete3001750 + first_row[0] * COLORS_PER_ROW;
            rows = first_row[1] - first_row[0];
        }

        switch (slot->EffectRoutineOffset) {
        case PALETTE_ADD_COLOR:
            tint_colors(slot->SourceAddress, false, colors, rows * PALETTE_ROW_BYTES);
            break;
        case PALETTE_SUBTRACT_COLOR:
            tint_colors(slot->SourceAddress, true, colors, rows * PALETTE_ROW_BYTES);
            break;
        case PALETTE_FADE_TO_WHITE:
            fade_colors(slot->SourceAddress, false, colors, rows * PALETTE_ROW_BYTES);
            break;
        case PALETTE_FADE_TO_BLACK:
            fade_colors(slot->SourceAddress, true, colors, rows * PALETTE_ROW_BYTES);
            break;
        default: /* past the table */
            break;
        }
    }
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

InitEStructResult init_eStruct200a6a0(u32 first_word, u32 second_word, u32 third_word) {
    Rec_eStruct200a6a0 *s = &eStruct200a6a0;

    call_ZeroFillByWord((uintptr_t)s, ZERO_FILL_STATE_RECORD); /* clear the whole struct first */

    s->unk_04 = first_word;  /* dword_200A6A4 */
    s->unk_08 = second_word; /* dword_200A6A8 */
    s->unk_0C = third_word;  /* dword_200A6AC */
    s->unk_00 = 1;           /* mark the struct as initialized */

    return (InitEStructResult){second_word, third_word};
}

/* Initialize_eStruct200a6a0: r0, r1, r2 are the three words. */
Next Initialize_eStruct200a6a0(void) {
    InitEStructResult res = init_eStruct200a6a0(R0, R1, R2);
    R1 = res.second_word;
    R2 = res.struct_word_0C;
    RETURN_TO_CALLER();
}

/* ── run_eStruct200a6a0_Callback_8002484 ── */
void zero_fill_by_word(u32 dest, u32 size);
ClearedRenderFlag clear_render_info_flag(void);
void reset_render_info_and_state(void);
u32 clear_render_flags(void);
void clear_render_flag_0800(void);
RenderInfoClearResult clear_render_info_flag11(void);
void load_current_map(void);
u32 clear_blend_effect(void);
u32 hide_bg3_and_set_state(void);

enum { SCREEN_EFFECT_RECORD_BYTES = 0x50 };

/* End the screen effect that a script started: run its end function, then clear its record. */
void run_eStruct_callback_and_clear(void) {
    if (eStruct200a6a0.unk_00 != 0) {
        switch (eStruct200a6a0.unk_08) {
        case A_chatbox_clearEventAndRenderFlag_804C074 + 1:
            clear_render_info_flag();
            break;
        case A_sub_804C328_clearRenderBit800SetByte8_804C328 + 1:
            reset_render_info_and_state();
            break;
        case A_clearRenderFlags + 1:
            clear_render_flags();
            break;
        case A_render_clearLcdControlBit800_804C52C + 1:
            clear_render_flag_0800();
            break;
        case A_renderInfoClearFlag11 + 1:
            clear_render_info_flag11();
            break;
        case A_ow_loadCurrentMap + 1:
            load_current_map();
            break;
        case A_clear_renderBlendEffect + 1:
            clear_blend_effect();
            break;
        case A_render_hideBg3AndSetUnk2009740State8_804CD3C + 1:
            hide_bg3_and_set_state();
            break;
        default: /* no end function */
            break;
        }
    }

    zero_fill_by_word(A_eStruct200a6a0, SCREEN_EFFECT_RECORD_BYTES);
}

Next run_eStruct200a6a0_Callback_8002484(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_eStruct_callback_and_clear();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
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
void tick_flash_screen_effect(SubMenu *object, u32 caller_value_a, FlashScreenRecord *object_address,
                              u32 caller_value_b, u32 caller_value_c, u32 *tile_offset, u32 *tile_address);
u32 chatbox_run_state_handler(Chatbox *chatbox, u32 lastValue);
void dispatch_actor_jump(Rec_dispatch_actor_jump_actorPtr *sprite);
BackgroundStepFlags step_fullscreen_background(const Rec_run_object_handler_object_2 *object,
                                               Rec_draw_fullscreen_background_tiles_ctx *draw_ctx,
                                               FullscreenBgState *object_address, u32 *status, u32 *row, u32 *offset,
                                               u32 *tile_ptr);
void battle_step_dispatch(const Rec_battle_step_dispatch_battleObj *battleObj, Rec_sub_804C844_impl_obj *objectAddress);
void update_full_screen_background(Rec_update_full_screen_background_object *object);
void battleObject_dispatchBeastOutAction(Rec_battleObject_dispatchBeastOutAction_battleObj *battleObj);
void run_cur_anim_handler(Rec_run_cur_anim_handler_object *object);

/* Run the tick function of the screen effect that a script started, if there is one. The effect's state is the
 * record itself; each effect has its own view of it. */
void run_armed_event_callback(void) {
    Rec_eStruct200a6a0 *effect = &eStruct200a6a0;
    u32 status, row, tile_offset, tile_address; /* what the tile copies leave: nobody needs it here */

    if (effect->unk_00 == 0) {
        return;
    }

    switch (effect->unk_04) {
    case A_chatbox_dispatchTable_804C058 + 1:
        chatbox_run_state_handler((Chatbox *)effect, 0);
        break;
    case A_chatbox_dispatchByStateByte_804C30C + 1:
        tick_flash_screen_effect((SubMenu *)effect, 0, (FlashScreenRecord *)effect, 0, 0, &tile_offset, &tile_address);
        break;
    case A_battle_dispatchJumpByActorSlotAndAction_804C404 + 1:
        dispatch_actor_jump((Rec_dispatch_actor_jump_actorPtr *)effect);
        break;
    case A_cutscene_dispatchFullscreenBackgroundStep_804C510 + 1:
        step_fullscreen_background((const Rec_run_object_handler_object_2 *)effect,
                                   (Rec_draw_fullscreen_background_tiles_ctx *)effect, (FullscreenBgState *)effect,
                                   &status, &row, &tile_offset, &tile_address);
        break;
    case A_battle_dispatchStepHandler_804C700 + 1:
        battle_step_dispatch((const Rec_battle_step_dispatch_battleObj *)effect, (Rec_sub_804C844_impl_obj *)effect);
        break;
    case A_bgEffect_tickFullScreenBackground_804CA90 + 1:
        update_full_screen_background((Rec_update_full_screen_background_object *)effect);
        break;
    case A_battleObject_dispatchBeastOutAction_804CBA4 + 1:
        battleObject_dispatchBeastOutAction((Rec_battleObject_dispatchBeastOutAction_battleObj *)effect);
        break;
    case A_battleObject_runCurAnimHandler_804CD20 + 1:
        run_cur_anim_handler((Rec_run_cur_anim_handler_object *)effect);
        break;
    default: /* no script starts anything else */
        break;
    }
}

Next event_runArmedCallback_80024AE(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_armed_event_callback();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── Is_eStruct200a6a0_Initialized ── */
/* Reads the init flag byte of eStruct200a6a0. Returns the byte;
 * the caller tests it for zero. */
u32 read_eStruct200a6a0_init_flag(void) {
    return eStruct200a6a0.unk_00;
}

/* Is_eStruct200a6a0_Initialized: 080024C0-080024CC THUMB, bn6f asm00_0.s:5538 inputs: lr; outputs: nz
 * r1; preserved: - */
Next Is_eStruct200a6a0_Initialized(void) {
    u32 init_flag = read_eStruct200a6a0_init_flag();
    R1 = A_eStruct200a6a0;
    SET_FLAGS_NZ(init_flag);
    RETURN_TO_CALLER();
}

/* ── bg_scrollToProjectedPos ── */
ProjectionResult project_object_to_screen_sub_8003694(Rec_project_object_to_screen_sub_8003694_obj_ptr *obj_ptr);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    VIEW_WIDTH = 240,
    VIEW_HEIGHT = 160,
    VIEW_CENTER_X = VIEW_WIDTH / 2,
    VIEW_CENTER_Y = VIEW_HEIGHT / 2,

    /* Byte positions inside one layer's record of the layer table. */
    LAYER_SCROLL_X_FIELD = 0, /* byte offset of the scroll X value in RenderInfo */
    LAYER_SCROLL_Y_FIELD = 1, /* byte offset of the scroll Y value in RenderInfo */
    LAYER_TILE_BLOCK = 2,     /* 32x32 tile block the background is drawn into */

    /* Start of each layer's record in the layer table. */
    FIRST_LAYER_RECORD = 0,
    SECOND_LAYER_RECORD = 4
};

/* Clip an edge of the projected background to the visible screen. */
static u32 clip_background_edge(s32 center, u32 offset, u32 limit) {
    if (center < (s32)offset) {
        return 0;
    }
    if (center > (s32)(limit + offset)) {
        return limit;
    }
    return center - offset;
}

/* Scroll a background so it is centred on the object's on-screen position,
 * redraw its tiles and set the window around it. Returns the window's bottom edge. */
static u32 scroll_to_projected_pos(Rec_project_object_to_screen_sub_8003694_obj_ptr *object, u16 *tile_ids, u32 width,
                                   u32 height, u32 layer_record) {
    const u32 half_width = (width + 1u) >> 1;
    const u32 half_height = (height + 1u) >> 1;

    ProjectionResult projected = project_object_to_screen_sub_8003694(object);
    s32 x = projected.screen_x;
    s32 y = projected.screen_y;

    /* Center the background on the object's projected position. */
    u32 scroll_x = VIEW_CENTER_X - projected.screen_x - ((VIEW_WIDTH - width) >> 1);
    u32 scroll_y = VIEW_CENTER_Y - projected.screen_y - ((VIEW_HEIGHT - height) >> 1);
    /* The layer table picks which halfwords of the render info hold this layer's scroll. */
    u16 *scroll_values = (u16 *)eToolkit.RenderInfoPtr;
    scroll_values[dword_80025C4[layer_record + LAYER_SCROLL_X_FIELD] / sizeof(u16)] = scroll_x;
    scroll_values[dword_80025C4[layer_record + LAYER_SCROLL_Y_FIELD] / sizeof(u16)] = scroll_y;

    copy_background_tile_block(0, 0, dword_80025C4[layer_record + LAYER_TILE_BLOCK], tile_ids, width >> 3, height >> 3);

    /* Set the visible window bounds, rounding half-sizes up. */
    S200F3A0 *window = eToolkit.Unk200f3a0_Ptr;
    window->Unk_03 = clip_background_edge(x, half_width, VIEW_WIDTH);
    window->Unk_02 = clip_background_edge(x, 0u - half_width, VIEW_WIDTH);
    window->Win1Top = clip_background_edge(y, half_height, VIEW_HEIGHT);

    u32 bottom = clip_background_edge(y, 0u - half_height, VIEW_HEIGHT);
    window->Win1Bottom = bottom;
    return bottom;
}

Next bg_scrollToProjectedPos(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 saved8 = R8, saved9 = R9;
    R2 = scroll_to_projected_pos(G(Rec_project_object_to_screen_sub_8003694_obj_ptr, R0), G(u16, R1), R2, R3,
                                 SECOND_LAYER_RECORD);
    R4 = saved4, R5 = saved5;
    R6 = saved6, R7 = saved7;
    R8 = saved8, R9 = saved9;
    RETURN_TO_CALLER();
}

/* The same for the other layer. */
u32 scroll_first_layer_to_projected_pos(Rec_project_object_to_screen_sub_8003694_obj_ptr *object, u16 *tile_ids,
                                        u32 width, u32 height) {
    return scroll_to_projected_pos(object, tile_ids, width, height, FIRST_LAYER_RECORD);
}

Next loc_80024D8(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 saved8 = R8, saved9 = R9;
    R2 = scroll_to_projected_pos(G(Rec_project_object_to_screen_sub_8003694_obj_ptr, R0), G(u16, R1), R2, R3,
                                 FIRST_LAYER_RECORD);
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

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill_byte(u8 *addr, u32 size) {
    zero_fill_bytes_ZeroFillByByte(addr, size);
}

void copy_chatbox_blocks(void);

InitStructsResult init_ow_player_object_struct(void);
/* generated wrapper: InitializeOWPlayerObjectStruct calls its typed function init_ow_player_object_struct directly (C values, no guest registers) */
static inline void call_init_ow_player_obj(void) {
    init_ow_player_object_struct();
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

enum {
    OAM_ADDR = 0x07000000, /* sprite attribute memory */
    OAM_BYTES = 0x400,
    SPRITE_TILE_VRAM_ADDR = 0x06010000, /* sprite tile graphics in VRAM */
    SPRITE_TILE_VRAM_BYTES = 0x8000,
    UNK_200F388_BYTES = 7
};

/* Reset overworld state on a new scene load.
 *   - Zeros OAM and the sprite tile VRAM.
 *   - Copies the two fixed ROM blocks of copy_8002668 into RAM.
 *   - Initializes player, NPC, and map object structs.
 *   - Resets sprite variables.
 *   - Clears the small unk_200F388 RAM buffer. */
void copy_800260C_impl(void) {
    call_zero_fill_eight_words(OAM_ADDR, OAM_BYTES);
    call_zero_fill_eight_words(SPRITE_TILE_VRAM_ADDR, SPRITE_TILE_VRAM_BYTES);

    copy_chatbox_blocks();
    call_init_ow_player_obj();
    call_init_ow_npc_objs();
    call_init_ow_map_objs();
    call_sprite_reset_obj_vars();

    call_zero_fill_byte(unk_200F388, UNK_200F388_BYTES);
}

/* Thin adapter: the function takes no arguments and produces only memory side effects. */
Next resetOverworldScene_800260C(void) {
    copy_800260C_impl();
    RETURN_TO_CALLER();
}

/* ── copyPalletesToIWRAM_8002650 ── */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

/* copyPalletesToIWRAM_8002650: copies the 0x200-byte palette block at
 * iPallete3001750 into the OBJ palette area at 0x05000200.
 * The name says IWRAM, but the destination is palette RAM. */
#define OBJ_PALETTE_DEST 0x05000200u
#define OBJ_PALETTE_SIZE (0x20u << 4) /* 0x200 bytes */

/* The block copy also takes the caller's value that it keeps across the copy. */
static void copy_palettes_to_obj_ram(u32 preserved) {
    copy_by_eight_words_CopyByEightWords(A_iPallete3001750, OBJ_PALETTE_DEST, OBJ_PALETTE_SIZE, preserved);
}

Next copyPalletesToIWRAM_8002650(void) {
    u32 preserved = R3;
    copy_palettes_to_obj_ram(preserved);
    R3 = preserved;
    RETURN_TO_CALLER();
}

/* ── copy_8002668 ── */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

enum {
    CHATBOX_BLOCK_BYTES = 0x20,
};

/* Copy the chatbox tile-row source into its scratch buffer. */
static void copy_chatbox_scratch(void) {
    copy_by_eight_words_CopyByEightWords(A_copiedData_86A5500, A_chatboxTileRowScratchBuf, CHATBOX_BLOCK_BYTES, 0);
}

/* Copy the second source block into its work buffer. Returns the size the block copy reports. */
u32 copy_tile_block_copy_8002668(void) {
    return copy_by_eight_words_CopyByEightWords(A_byte_80025CC, A_byte_3001730, CHATBOX_BLOCK_BYTES, 0).size;
}

/* Copy only the second block. */
void copy_chatbox_tiles(void) {
    copy_tile_block_copy_8002668();
}

/* Copy both blocks. Returns the size the last block copy reports. */
static u32 copy_both_blocks(void) {
    copy_chatbox_scratch();
    return copy_tile_block_copy_8002668();
}

/* Copy both blocks. */
void copy_chatbox_blocks(void) {
    copy_both_blocks();
}

/* copy_8002668() -> r2 as the block copy leaves it */
Next copy_8002668(void) {
    R2 = copy_both_blocks();
    RETURN_TO_CALLER();
}

/* call_8002676: copies only the second block. Its own push {lr} is balanced by the
 * final pop {pc} in the original, so it returns to the entry lr and leaves sp unchanged. */
/* inputs: lr; outputs: r2; preserved: r3 */
Next call_8002676(void) {
    R2 = copy_tile_block_copy_8002668();
    RETURN_TO_CALLER();
}

/* ── sprite_queueFramePiecesViaSub_8002694 ── */
void queue_sprite_frame_pieces(u32 layer, u32 list_bias, ObjectSprite *sprite);

/* The long call into sprite_queueFramePieces, which runs from IWRAM. */
void queue_sprite_pieces(u32 layer, u32 list_bias, ObjectSprite *sprite) {
    queue_sprite_frame_pieces(layer, list_bias, sprite);
}

/* sprite_queueFramePiecesViaSub_8002694(r0 = layer, r1 = list position bias, r5 = sprite) */
Next sprite_queueFramePiecesViaSub_8002694(void) {
    queue_sprite_pieces(R0, R1, G(ObjectSprite, R5));
    RETURN_TO_CALLER();
}
