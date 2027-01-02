/*
 * menu/area_scene.c
 * UNSURE: A scene with background, slots and digits that the link menu opens.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── initAreaScene ── */
void zero_fill_bg_tile_id_blocks(void);
void reset_entity_records(void);
CopyListResult process_copy_list(const CopyListEntry *entry);
u32 spawn_emotion_records(EmotionRecord *record);
void queue_navi_icon(u32 visible, u32 slot);
void setup_sprite_animation_slots(void);
void store_result_to_word_2023BA0(void);
u32 load_background_sprite_tiles(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum { NAVI_SCREEN_FADE = 8, NAVI_SCREEN_FADE_FRAMES = 0x10 };

/* Open the screen that shows two navis: load its pictures, draw the first navi's icon and fade in. */
static void init_navi_screen(SubMenu *menu) {
    zero_fill_bg_tile_id_blocks();
    reset_entity_records();
    process_copy_list((const CopyListEntry *)(uintptr_t)A_dword_8132718);
    spawn_emotion_records((EmotionRecord *)(uintptr_t)A_byte_81326C8);
    queue_navi_icon(1, 0);
    setup_sprite_animation_slots();
    store_result_to_word_2023BA0();
    load_background_sprite_tiles();
    menu->FolderSlotB = 0;
    set_screen_fade(NAVI_SCREEN_FADE, NAVI_SCREEN_FADE_FRAMES, 0);
}

/* initAreaScene(r5 = menu) */
Next initAreaScene(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_navi_screen(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_dispatchByStateByte48_8132764 ── */
/* the handlers of jt_8132778 (typed functions, called directly) */
void set_state_byte_after_call(SubMenu *menu);
FadeMarkOutcome mark_fade_pending_if_idle(SubMenu *submenu);
void cursor_setup_if_state8(Rec_cursor_setup_if_state8_object *object);
void step_object_and_refresh(Rec_step_object_and_refresh_obj *obj);
CustomCursorRegs setup_custom_chip_cursor(void);

/* Selectors of jt_8132778 (a byte offset; the ROM words, in order: 0x0813278d, 0x081327a1, 0x081327b1, 0x081327e9, 0x08132811). */
enum {
    RUN_MENU_QUEUE_SLOT_ICON_THEN_SET_STATE4_813278C = 0,
    RUN_OBJECT_SET_BYTE48_TO8_IF_FADE_FLAG_NOT1_81327A0 = 4,
    RUN_BATTLE_SETUP_AND_SET_STATE12_81327B0 = 8,
    RUN_BATTLE_CUSTOM_SCREEN_SLIDE_SPRITE_STEP_81327E8 = 12,
    RUN_CUSTOM_CALL_CHIP_CURSOR_WITH_DA2_8132810 = 16,
};

/* Look up the handler selected by the object's slot and call it. */
static void dispatch_object_handler(Rec_dispatch_object_handler_object_2 *object) {
    u32 slot_offset = object->unk_48;
    switch (slot_offset) {
    case RUN_MENU_QUEUE_SLOT_ICON_THEN_SET_STATE4_813278C:
        set_state_byte_after_call((SubMenu *)object);
        break;
    case RUN_OBJECT_SET_BYTE48_TO8_IF_FADE_FLAG_NOT1_81327A0:
        mark_fade_pending_if_idle((SubMenu *)object);
        break;
    case RUN_BATTLE_SETUP_AND_SET_STATE12_81327B0:
        cursor_setup_if_state8((Rec_cursor_setup_if_state8_object *)object);
        break;
    case RUN_BATTLE_CUSTOM_SCREEN_SLIDE_SPRITE_STEP_81327E8:
        step_object_and_refresh((Rec_step_object_and_refresh_obj *)object);
        break;
    case RUN_CUSTOM_CALL_CHIP_CURSOR_WITH_DA2_8132810:
        setup_custom_chip_cursor();
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2000b500) */
        break;
    }
}

/* object_dispatchByStateByte48_8132764(r5 = object) -> handler's results; flags come from the handler. */
Next object_dispatchByStateByte48_8132764(void) {
    dispatch_object_handler(G(Rec_dispatch_object_handler_object_2, R5));
    RETURN_TO_CALLER();
}

/* ── menu_queueSlotIconThenSetState4_813278C ── */
void queue_navi_icon(u32 visible, u32 slot);

enum { RESULT_STEP_ICON_QUEUED = 4 };

/* First step of the result screen: take away the second navi icon. */
void set_state_byte_after_call(SubMenu *menu) {
    queue_navi_icon(0, 1);
    menu->FolderSlotB = RESULT_STEP_ICON_QUEUED;
}

/* menu_queueSlotIconThenSetState4_813278C(r5 = menu) */
Next menu_queueSlotIconThenSetState4_813278C(void) {
    set_state_byte_after_call(G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── object_setByte48To8IfFadeFlagNot1_81327A0 ── */
u32 screen_fade_active_flag(void);

enum {
    FADE_SLOT_RUNNING = 1,     /* active flag value the fade check compares with */
    FIRST_FADE_SLOT = 0,       /* the fade slot that is checked */
    STATE_AFTER_FADE_CHECK = 8 /* state byte stored in the submenu */
};

/* Unless the first screen fade slot's flag says it is running, store the new
 * state in the submenu's state byte. Otherwise leave the submenu alone. */
FadeMarkOutcome mark_fade_pending_if_idle(SubMenu *submenu) {
    u32 active = screen_fade_active_flag();
    FadeMarkOutcome outcome;

    outcome.fade_slot = FIRST_FADE_SLOT;
    /* Carry and overflow of the fade check's compare hold on both paths. */
    outcome.carry = active >= FADE_SLOT_RUNNING;
    outcome.overflow = (((active ^ FADE_SLOT_RUNNING) & (active ^ (active - FADE_SLOT_RUNNING))) >> 31) != 0;

    if (active == FADE_SLOT_RUNNING) {
        outcome.value = active;
        outcome.operand = FADE_SLOT_RUNNING;
        outcome.nz_value = 0; /* the compare was equal */
        return outcome;
    }

    submenu->FolderSlotB = STATE_AFTER_FADE_CHECK;
    outcome.value = offsetof(SubMenu, FolderSlotB);
    outcome.operand = STATE_AFTER_FADE_CHECK;
    outcome.nz_value = offsetof(SubMenu, FolderSlotB);
    return outcome;
}

Next object_setByte48To8IfFadeFlagNot1_81327A0(void) {
    FadeMarkOutcome outcome = mark_fade_pending_if_idle(G(SubMenu, R5));
    cpu.c = outcome.carry;
    cpu.v = outcome.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_setupAndSetState12_81327B0 ── */
void draw_two_fixed_texts(void);
void queue_navi_icon(u32 visible, u32 slot);
void set_entry_coordinates_if_used(u32 x, u32 y, u32 entry_index);
CustomCursorRegs update_custom_chip_cursor(u32 x, u32 y);

enum {
    SECOND_NAVI_CHOSEN = 8, /* the value of the sub state once both navis are chosen */
    SECOND_NAVI_START_X = 0x100,
    SECOND_NAVI_Y = 0x48,
    SECOND_NAVI_SLIDES_IN = 12,
    CHOICE_CURSOR_X = 0xDA,
    CHOICE_CURSOR_Y = 2
};

/* Wait until the second navi is chosen, then put its icon past the right edge of the screen, from where it slides in. */
void cursor_setup_if_state8(Rec_cursor_setup_if_state8_object *object) {
    if (object->unk_0C != SECOND_NAVI_CHOSEN) {
        return;
    }
    draw_two_fixed_texts();
    queue_navi_icon(1, 1);
    object->unk_2E = SECOND_NAVI_START_X;
    set_entry_coordinates_if_used(SECOND_NAVI_START_X, SECOND_NAVI_Y, 1);
    object->unk_48 = SECOND_NAVI_SLIDES_IN;
    update_custom_chip_cursor(CHOICE_CURSOR_X, CHOICE_CURSOR_Y);
}

/* battle_setupAndSetState12_81327B0(r5 = menu) */
Next battle_setupAndSetState12_81327B0(void) {
    cursor_setup_if_state8(G(Rec_cursor_setup_if_state8_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_customScreenSlideSpriteStep_81327E8 ── */
void set_entry_coordinates_if_used(u32 x, u32 y, u32 entry_index);
CustomCursorRegs update_custom_chip_cursor(u32 x, u32 y);

enum {
    NAVI_SLIDE_SPEED = 0x10,
    NAVI_SLIDE_END_X = 0x7E,
    NAVI_SLIDE_Y = 0x48,
    NAVI_SLIDE_DONE = 0x10,
    SLIDE_CURSOR_X = 0xDA,
    SLIDE_CURSOR_Y = 2
};

/* One frame of the second navi icon sliding in from the right. */
void step_object_and_refresh(Rec_step_object_and_refresh_obj *obj) {
    s32 x = obj->unk_2E - NAVI_SLIDE_SPEED;

    if (x <= NAVI_SLIDE_END_X) {
        x = NAVI_SLIDE_END_X;
        obj->unk_48 = NAVI_SLIDE_DONE;
    }
    obj->unk_2E = x;
    set_entry_coordinates_if_used(x, NAVI_SLIDE_Y, 1);
    update_custom_chip_cursor(SLIDE_CURSOR_X, SLIDE_CURSOR_Y);
}

/* battle_customScreenSlideSpriteStep_81327E8(r5 = menu) */
Next battle_customScreenSlideSpriteStep_81327E8(void) {
    step_object_and_refresh(G(Rec_step_object_and_refresh_obj, R5));
    RETURN_TO_CALLER();
}

/* ── custom_callChipCursorWithDa2_8132810 ── */
CustomCursorRegs update_custom_chip_cursor(u32 x, u32 y);

enum {
    CHIP_CURSOR_X = 0xDA,
    CHIP_CURSOR_Y = 2,
};

/* Draw and animate the custom screen's chip cursor at its fixed position.
 * Returns the cursor update's result values. */
CustomCursorRegs setup_custom_chip_cursor(void) {
    return update_custom_chip_cursor(CHIP_CURSOR_X, CHIP_CURSOR_Y);
}

/* custom_callChipCursorWithDa2_8132810: no arguments; returns to the caller with the cursor update's results. */
Next custom_callChipCursorWithDa2_8132810(void) {
    CustomCursorRegs regs = setup_custom_chip_cursor();
    RETURN_TO_CALLER();
}

/* ── copyTwoWorkBufEntriesAndRunEntry0_813281C ── */
WorkBufTriplePtrs get_work_buf_triple_ptrs(void);
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

enum {
    WORK_TEXT_SLOTS = 2,
    WORK_TEXT_OFFSET = 2 /* the one text starts behind its offset */
};

/* A text archive with room for one text. */
typedef struct {
    u16 offset;
    u8 commands[0x20];
} WorkText;

/* Draw the first two work buffers as texts: put each behind a one-entry archive table, then draw it. */
void setup_sprite_animation_slots(void) {
    WorkBufTriplePtrs buffers = get_work_buf_triple_ptrs();
    const u32 sources[WORK_TEXT_SLOTS] = {buffers.buf_a, buffers.buf_b};

    for (u32 slot = 0; slot < WORK_TEXT_SLOTS; slot++) {
        WorkText *work = (WorkText *)(uintptr_t)off_81328B8[slot];
        work->offset = WORK_TEXT_OFFSET;
        copy_bytes_backward((const u8 *)(uintptr_t)sources[slot], work->commands, sizeof(work->commands));

        TextDrawing text = {
            .archive = &work->offset,
            .entry = 0,
            .bitmap = (u8 *)(uintptr_t)off_81328A0[slot],
            .vram_dest = byte_813287C[slot],
            .columns = byte_8132888[slot],
            .rows = byte_8132894[slot],
            .glyphs = chatboxFontGlyphTiles_86ACD60,
            .tiles = (Rec_copy_tile_dest *)(uintptr_t)off_81328AC[slot],
        };
        draw_default_text(&text);
    }
}

Next copyTwoWorkBufEntriesAndRunEntry0_813281C(void) {
    setup_sprite_animation_slots();
    RETURN_TO_CALLER();
}

/* ── copyHalfword2001800To2023BA0_81328C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 read_word_2001800_halfword(void);
/* generated wrapper: getHalfword2001800_8049D7C calls its typed function read_word_2001800_halfword directly (C values, no guest registers) */
static inline u32 call_sub_8049D7C(void) {
    return read_word_2001800_halfword();
}

/* Stores the 16-bit result of getHalfword2001800_8049D7C into word_2023BA0. */
void store_result_to_word_2023BA0(void) {
    u32 result = call_sub_8049D7C();
    word_2023BA0 = result;
}

/* copyHalfword2001800To2023BA0_81328C0: no inputs used; clobbers r0 r1 lr. */
Next copyHalfword2001800To2023BA0_81328C0(void) {
    store_result_to_word_2023BA0();
    RETURN_TO_CALLER();
}

/* ── copyTwoFixedEntriesAndRunEntry0_81328D0 ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

/* A text script of one entry. */
typedef struct {
    u16 ScriptOffset;
    u8 Script[0x20];
} SlotText;

enum {
    FIXED_TEXT_SLOTS = 2,
    FIXED_TEXT_SCRIPT = 0,
    SLOT_TEXT_SCRIPT_OFFSET = 2 /* the one script starts behind its offset */
};

#define FIRST_FIXED_TEXT     ((const u8 *)(uintptr_t)A_unk_201FD60)
#define SECOND_FIXED_TEXT    ((const u8 *)(uintptr_t)A_unk_201FD80)
#define FIXED_SLOT_TEXTS     ((SlotText *const *)(uintptr_t)A_off_8132978)
#define FIXED_SLOT_GLYPHS    ((const u32 *)(uintptr_t)A_off_8132960)
#define FIXED_SLOT_BUFFERS   ((const u32 *)(uintptr_t)A_off_813296C)
#define FIXED_SLOT_POSITIONS ((const u32 *)(uintptr_t)A_byte_813293C)
#define FIXED_SLOT_WIDTHS    ((const u32 *)(uintptr_t)A_byte_8132948)
#define FIXED_SLOT_HEIGHTS   ((const u32 *)(uintptr_t)A_byte_8132954)

/* Draw the two fixed texts: put each behind a one-entry script table, then run it as a script. */
void draw_two_fixed_texts(void) {
    const u8 *const texts[FIXED_TEXT_SLOTS] = {FIRST_FIXED_TEXT, SECOND_FIXED_TEXT};

    for (u32 slot = 0; slot < FIXED_TEXT_SLOTS; slot++) {
        SlotText *text = FIXED_SLOT_TEXTS[slot];

        text->ScriptOffset = SLOT_TEXT_SCRIPT_OFFSET;
        copy_bytes_backward(texts[slot], text->Script, sizeof(text->Script));
        TextDrawing drawing = {
            .archive = &text->ScriptOffset,
            .entry = FIXED_TEXT_SCRIPT,
            .bitmap = (u8 *)(uintptr_t)FIXED_SLOT_GLYPHS[slot],
            .vram_dest = FIXED_SLOT_POSITIONS[slot],
            .columns = FIXED_SLOT_WIDTHS[slot],
            .rows = FIXED_SLOT_HEIGHTS[slot],
            .glyphs = chatboxFontGlyphTiles_86ACD60,
            .tiles = (Rec_copy_tile_dest *)(uintptr_t)FIXED_SLOT_BUFFERS[slot],
        };
        draw_default_text(&drawing);
    }
}

Next copyTwoFixedEntriesAndRunEntry0_81328D0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_two_fixed_texts();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── gui_loadBackgroundSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline u32 call_CopyBackgroundTiles_gui_loadBackgroundSprite(u32 start_col, u32 start_row, u32 block_index,
                                                                    u32 tile_ids_addr, u32 width, u32 height) {
    return copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height).offset;
}

/* gui_loadBackgroundSprite: 08132980-081329C8 THUMB, bn6f asm36.s:5622 */

#define BG_TILE_BLOCK_32X32_gui_loadBackgroundSprite 1    /* 32x32 tile block index that receives the sprite tiles */
#define BG_TILE_J_SIZE                               0x1E /* tiles copied along j */
#define BG_TILE_I_SIZE                               0x14 /* tiles copied along i */

/* Copies the background sprite tile grid from eGuiSprite2022AA0 into the 32x32 tile block, starting at
 * the top-left corner (j = 0, i = 0). */
u32 load_background_sprite_tiles(void) {
    return call_CopyBackgroundTiles_gui_loadBackgroundSprite(0, 0, BG_TILE_BLOCK_32X32_gui_loadBackgroundSprite,
                                                             A_eGuiSprite2022AA0, BG_TILE_J_SIZE, BG_TILE_I_SIZE);
}

Next gui_loadBackgroundSprite(void) {
    /* The tile-copy call uses r4 and r5 as arguments, but the original
     * pops the caller's values back before returning. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    load_background_sprite_tiles();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamRow16x16_81329C8 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Sprite-queue entry flags the OAM thunk expects in attr01 (16x16 size and mosaic). */
#define OAM_QUEUE_FLAGS 0x40001000u

enum {
    SPRITES_PER_16_COUNT = 12, /* the row gets (12 * count) / 16, plus one, sprites */
    SPRITE_WIDTH = 16,         /* horizontal step between sprites of the row */
    ROW_LAYER = 2,
    ROW_ORDER = 7
};

/* Queue a horizontal row of 16x16 sprites starting at (x, y). Each sprite is
 * 16 pixels right of the previous one and uses the tile 4 further on. The
 * palette is ORed with the base tile/attribute value. */
static void queue_oam_row(u32 x, u32 y, u32 palette, u32 base_tile, u32 count) {
    u32 base_attr2 = (palette << 12) | base_tile;
    s32 sprite_total = ((SPRITES_PER_16_COUNT * count) >> 4) + 1;
    u32 sprite_x = x;

    for (s32 index = 0; index < sprite_total; index++) {
        u32 attr01 = (sprite_x << 16) | y | OAM_QUEUE_FLAGS;
        u32 attr2 = base_attr2 + (index << 2);

        queue_sprite_oam_entry(attr01, attr2, ROW_LAYER, ROW_ORDER);

        sprite_x += SPRITE_WIDTH;
    }
}

/* sprite_queueOamRow16x16_81329C8(r0 = x, r1 = y, r2 = palette, r4 = count, r5 = base tile) -> (none) */
Next sprite_queueOamRow16x16_81329C8(void) {
    queue_oam_row(R0, R1, R2, R5, R4);
    RETURN_TO_CALLER();
}

/* ── sprite_drawBcdNumber ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_memory_bcdConvert(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_sprite_drawBcdNumber(u32 attr01, u32 attr2, u32 layer,
                                                                               u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

enum {
    DIGIT_ATTR0_MOSAIC = 0x1000,                /* OAM attribute 0 mosaic bit, set on every digit */
    BCD_DIGIT_MASK_sprite_drawBcdNumber = 0xF,  /* one BCD digit */
    DIGIT_SPACING = 7,                          /* pixels between digit columns */
    RIGHTMOST_DIGIT_COLUMN = 4 * DIGIT_SPACING, /* five digits: columns 4 down to 0 */
    DIGIT_OAM_LAYER = 2,
    DIGIT_OAM_LIST_POSITION = 7
};

/* Draws a BCD-encoded value as a row of five 8x8 sprite digits, most significant
 * digit leftmost. Digit columns sit 7 px apart, at 28, 21, 14, 7 and 0.
 * Each digit is queued with the caller's attr bits plus the palette bank. */
static void draw_bcd_digit_row(u32 x, u32 y, u32 palette, u32 value, u32 attr) {
    u32 base = DIGIT_ATTR0_MOSAIC + ((x << 16) | y);
    u32 tile_attr = attr | (palette << 12);
    u32 digits = call_memory_bcdConvert(value); /* BCD digits, one nibble each, least significant first */
    s32 column = RIGHTMOST_DIGIT_COLUMN;

    do {
        call_sprite_queueOamEntryThunk_802FE28_sprite_drawBcdNumber(
            base + (column << 16), tile_attr + (digits & BCD_DIGIT_MASK_sprite_drawBcdNumber), DIGIT_OAM_LAYER,
            DIGIT_OAM_LIST_POSITION);
        digits >>= 4;            /* move to the next digit */
        column -= DIGIT_SPACING; /* next column to the left */
    } while (column >= 0);
}

/* sprite_drawBcdNumber(r0 = x, r1 = y, r2 = palette, r3 = value, r5 = attr) */
Next sprite_drawBcdNumber(void) {
    draw_bcd_digit_row(R0, R1, R2, R3, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamPair32x16_8132A50 ── */
/* Prototype of the game function called here. */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* The original loads this constant with a 32-bit `ldr` of a halfword holding
 * 0x0400 (priority 1). The upper half is the 0xB5F0 opcode of the following
 * code, so the effective value is 0xB5F00400. */
#define OAM_PAIR_FLAG_MASK 0xB5F00400u

/* OAM attributes 0 and 1 of each entry: horizontal shape, size 32x16, mosaic on. */
#define OAM_ATTR01_32X16_MOSAIC 0x80005000u

enum {
    OAM_PAIR_ENTRIES = 2,
    OAM_PAIR_ENTRY_WIDTH = 32, /* pixels between the two entries */
    OAM_PAIR_ENTRY_TILES = 8,  /* tiles used by one 32x16 entry */
    OAM_PAIR_QUEUE_LAYER = 2,
    OAM_PAIR_QUEUE_ORDER = 7
};

/* What the pair leaves behind: the x past the second entry, and the attribute 2
 * word, layer and order passed for the last entry. */

/* Queue two side-by-side 32x16 sprite OAM entries at (x, y). The second one is
 * 32 pixels to the right and starts 8 tiles later. */
OamPairResult_sub_8132A50 queue_oam_pair_sub_8132A50(u32 x, u32 y, u32 palette, u32 tile) {
    OamPairResult_sub_8132A50 result;
    result.next_x = x;
    result.layer = OAM_PAIR_QUEUE_LAYER;
    result.order = OAM_PAIR_QUEUE_ORDER;
    for (u32 i = 0; i < OAM_PAIR_ENTRIES; i++) {
        u32 attr01 = OAM_ATTR01_32X16_MOSAIC + ((result.next_x << 16) | y);
        result.last_attr2 = (tile | (palette << 12)) | OAM_PAIR_FLAG_MASK;
        queue_sprite_oam_entry(attr01, result.last_attr2, result.layer, result.order);
        result.next_x += OAM_PAIR_ENTRY_WIDTH;
        tile += OAM_PAIR_ENTRY_TILES;
    }
    return result;
}

Next sprite_queueOamPair32x16_8132A50(void) {
    OamPairResult_sub_8132A50 result = queue_oam_pair_sub_8132A50(R0, R1, R2, R3);
    R2 = result.layer;
    R3 = result.order;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntryFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_sprite_queueOamEntryFromTable(u32 attr01, u32 attr2,
                                                                                        u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

/* Table-driven sprite queue: packs x (high half) and y (low half) onto the
 * fixed attr0/attr1 bits, puts the palette number into bits 12+ of the attr2
 * base, then queues the entry through the thunk at a fixed layer and order. */
#define SPRITE_QUEUE_TABLE_BASE 0x40001000u /* literal-pool word at byte_8132ABC */

enum { TABLE_SPRITE_LAYER = 2, TABLE_SPRITE_ORDER = 7 };

static void queue_table_sprite_entry(u32 x, u32 y, u32 palette, u32 attr2_base) {
    u32 attr01 = SPRITE_QUEUE_TABLE_BASE + ((x << 16) | y);
    u32 attr2 = attr2_base | (palette << 12);
    call_sprite_queueOamEntryThunk_802FE28_sprite_queueOamEntryFromTable(attr01, attr2, TABLE_SPRITE_LAYER,
                                                                         TABLE_SPRITE_ORDER);
}

/* sprite_queueOamEntryFromTable(r0 = x, r1 = y, r2 = palette, r5 = attr2_base) -> - */
Next sprite_queueOamEntryFromTable(void) {
    queue_table_sprite_entry(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}
