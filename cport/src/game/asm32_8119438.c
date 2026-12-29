/*
 * asm32_8119438.c: readable functions of bn6f asm32.s, 0x08119438-0x0811CAEC, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── chipPanel_renderChipGfxAndText_8119438 ── */
/* Chip graphics & description rendering for the menu/selection panel.
 * Reads the chip ID from the panel object, blits the chip's tile graphic and
 * palettes into VRAM, queues DMA, fills the special-effect region, and renders
 * the text description. */

/* Chip panel object field offsets */
#define oChipPanel_VisualSet 0x05
#define oChipPanel_PowerFlag 0x0A
#define oChipPanel_AttrIndex 0x0C
#define oChipPanel_ChipId    0x0E

/* ChipData struct field offsets */
#define oChipData_AttrByte     0x06
#define oChipData_GfxFlags     0x09
#define oChipData_AttackPower  0x1A
#define oChipData_CustomGfxPtr 0x24
#define oChipData_CustomPalPtr 0x28

/* VRAM / palette constants */
#define TILE_VRAM_BASE            A_vObjectTiles /* 0x6010000 */
#define TILESET_BYTE_SIZE         0x800
#define GFX_SRC_ROW_BYTES         0xE0
#define GFX_VRAM_ROW_STRIDE       0x100
#define GFX_NUM_ROWS              6
#define PAL_SET_BYTES             0x20
#define ATTR_PAL_BYTES            0x40
#define CUSTOM_PAL_BYTES          0x80
#define FX_REGION_OFFSET          0x8C0
#define FX_REGION_SIZE            0x100
#define FX_FILL_PATTERN           0xAAAA
#define CHIP_FX_HIGH_POWER_THRESH 1000 /* 0x3E8 */

/* Text rendering constants */
#define TEXT_LINE_LEN 0x0A
#define TEXT_MODE     3

/* Submenu state check values */
#define SUBMENU_PAGE_CHIPS 0x18
#define SUBMENU_SUB_CHIPS  0x1C

/* register form: calls getChip8021DA8 outside this file, which has no typed C interface yet */
static u32 fetch_chip_data(u16 chip_id) {
    R0 = chip_id;
    GUEST_CALL(getChip8021DA8);
    return R0;
}

/* register form: calls clearObjectTileBlocks_81195E4 outside this file, which has no typed C interface yet */
static void draw_chip_placeholder(void) {
    R0 = 0;
    GUEST_CALL(clearObjectTileBlocks_81195E4);
}

/* register form: calls ZeroFillByEightWords outside this file, which has no typed C interface yet */
static void zero_fill_vram(u32 dest, u32 size) {
    R0 = dest;
    R1 = size;
    GUEST_CALL(ZeroFillByEightWords);
}

/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_tile_dma(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void copy_palette_data(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(CopyWords);
}

/* register form: calls getChipField1AOrTableLookup outside this file, which has no typed C interface yet */
static u32 get_chip_filler_high_power(u16 chip_id) {
    R0 = chip_id;
    GUEST_CALL(getChipField1AOrTableLookup);
    return R0;
}

/* register form: calls getChipScaleOrRaw outside this file, which has no typed C interface yet */
static u32 get_chip_filler_low_power(u16 chip_id) {
    R0 = chip_id;
    GUEST_CALL(getChipScaleOrRaw);
    return R0;
}

/* register form: calls chipPanel_drawNumberDigits_8119594 outside this file, which has no typed C interface yet */
static void fill_chip_fx_region(u32 pattern, u32 vram_dest) {
    R0 = pattern;
    R1 = vram_dest;
    GUEST_CALL(chipPanel_drawNumberDigits_8119594);
}

/* register form: calls renderTextGfx_8045F8C outside this file, which has no typed C interface yet */
static void render_chip_description(u32 script, u32 chip_num, u32 desc_ptr, u32 text_vram, u32 line_len, u32 mode,
                                    u32 color) {
    R0 = script;
    R1 = chip_num;
    R2 = desc_ptr;
    R3 = text_vram;
    R4 = line_len;
    R5 = mode;
    R6 = color;
    R7 = 0;
    GUEST_CALL(renderTextGfx_8045F8C);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void render_chip_gfx_and_text_inner(S2008450 *panel) {
    u16 chip_id = panel->ChipIndex;
    u8 vis_set = panel->Param2;

    /* No chip selected or custom graphic missing: draw placeholder and stop. */
    if (chip_id == 0) {
        draw_chip_placeholder();
        return;
    }

    u32 chip_data = fetch_chip_data(chip_id);
    u32 custom_gfx_src = LD32(chip_data + oChipData_CustomGfxPtr);
    if (custom_gfx_src == 0) {
        draw_chip_placeholder();
        return;
    }

    /* Determine VRAM destination from the visual-set pointer table. */
    u32 tile_entry = (u32)(uintptr_t)off_8119128[vis_set];
    u32 vram_dest = (LD32(tile_entry) << 5) + TILE_VRAM_BASE;

    /* Zero-fill the entire tileset area, then DMA the 6 rows of chip art. */
    zero_fill_vram(vram_dest, TILESET_BYTE_SIZE);

    u32 src_row = custom_gfx_src;
    u32 dst_row = vram_dest;
    for (u32 row = 0; row < GFX_NUM_ROWS; row++) {
        queue_tile_dma(src_row, dst_row, GFX_SRC_ROW_BYTES);
        src_row += GFX_SRC_ROW_BYTES;
        dst_row += GFX_VRAM_ROW_STRIDE;
    }

    /* Copy the chip's custom palette into work-RAM then DMA it to VRAM. */
    u8 *pal_entry = off_8119170[vis_set];
    u32 pal_dst = A_byte_3001550 + ((u32)*pal_entry << 5);
    copy_palette_data(LD32(chip_data + oChipData_CustomPalPtr), pal_dst, PAL_SET_BYTES);

    u8 attr_idx = panel->Animation;
    u32 attr_pal_src = A_chipPanelGfxTable_86E2E98 + attr_idx * ATTR_PAL_BYTES;
    queue_tile_dma(attr_pal_src, vram_dest + TILESET_BYTE_SIZE, ATTR_PAL_BYTES);

    /* Copy and DMA the secondary palette set (from off_8119304). */
    u8 *pal2_entry = off_8119304[vis_set];
    u32 pal2_dst = A_byte_3001550 + ((u32)*pal2_entry << 5);
    copy_palette_data(A_chipPanelGfxRows_86E587C, pal2_dst, PAL_SET_BYTES);

    /* Copy and DMA the attribute-indexed palette (0x80 bytes). */
    u8 attr_byte = LD8(chip_data + oChipData_AttrByte);
    u32 attr_pfx_src = A_dword_86E3B9C + attr_byte * CUSTOM_PAL_BYTES;
    queue_tile_dma(attr_pfx_src, vram_dest + 0x840, CUSTOM_PAL_BYTES);

    /* Copy and DMA the third palette set (from off_8119330). */
    u8 *pal3_entry = off_8119330[vis_set];
    u32 pal3_dst = A_byte_3001550 + ((u32)*pal3_entry << 5);
    copy_palette_data(A_dword_86E43DC, pal3_dst, PAL_SET_BYTES);

    /* Fill the special-effects region based on chip graphics flags. */
    u8 gfx_flags = LD8(chip_data + oChipData_GfxFlags);
    u16 attack_power = LD16(chip_data + oChipData_AttackPower);

    if (gfx_flags & 0x10) {
        /* Bit 4: fill with 0xAAAA pattern. */
        fill_chip_fx_region(FX_FILL_PATTERN, vram_dest);
    } else if (gfx_flags & 0x02) {
        /* Bit 1: power-dependent fill. */
        u32 fill_val;
        if (attack_power <= CHIP_FX_HIGH_POWER_THRESH) {
            fill_val = attack_power;
        } else {
            /* High power: consult submenu context for the fill value. */
            u8 power_flag = panel->CurPhase;
            if (power_flag != 0 && sSubmenu.idx_00 == SUBMENU_PAGE_CHIPS &&
                sSubmenu.JumpOffset01 == SUBMENU_SUB_CHIPS) {
                fill_val = get_chip_filler_high_power(chip_id);
            } else {
                fill_val = get_chip_filler_low_power(chip_id);
            }
        }
        fill_chip_fx_region(fill_val, vram_dest);
    } else {
        /* Neither flag: clear the FX region. */
        zero_fill_vram(vram_dest + FX_REGION_OFFSET, FX_REGION_SIZE);
    }

    /* Render the chip description text into the tileset VRAM. */
    u32 text_script = A_TextScriptChipDesc1;
    if (chip_id <= 0xFF) {
        text_script = A_TextScriptChipDescriptions0;
    }

    u32 desc_data = dword_811919C[vis_set];
    u32 text_entry = (u32)(uintptr_t)off_8119128[vis_set];
    u32 text_bg = (LD32(text_entry + 8) << 5) + TILE_VRAM_BASE;

    render_chip_description(text_script, chip_id & 0xFF, desc_data, text_bg, TEXT_LINE_LEN, TEXT_MODE,
                            A_textFontGlyphTiles_86A5D60);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void render_chip_gfx_and_text(S2008450 *panel) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)panel;
    render_chip_gfx_and_text_inner(panel);
    R5 = kept_r5;
}

/* chipPanel_renderChipGfxAndText_8119438(r5 = chip_panel_ptr) -> outputs r1 r2 r3 + flags from callees;
 * r4-r7 are preserved (original restores them via push/pop). */
Next chipPanel_renderChipGfxAndText_8119438(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_chip_gfx_and_text(G(S2008450, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipPanel_drawNumberDigits_8119594 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_sub_8119594(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_memory_bcdConvert(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline void call_CopyByEightWords(u32 src, u32 dest, u32 size) {
    copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
}

#define NUM_BUF_OFFSET    0x8C0 /* no struct: chip panel number buffer */
#define NUM_BUF_SIZE      0xC0
#define GLYPH_SIZE        0x40
#define NUM_SPECIAL_VALUE 0xAAAA
#define NUM_DIGIT_SLOTS   3
#define BCD_DIGIT_MASK    0xF

/* Clear the number buffer and draw right-aligned digit glyphs. */
u32 draw_number_digits(u32 value, u32 panel_base, u32 saved_context) {
    u32 buffer = panel_base + NUM_BUF_OFFSET;
    u32 dest = buffer + NUM_BUF_SIZE;
    u32 packed_digits;
    s32 digit_count;

    call_ZeroFillByEightWords_sub_8119594(buffer, NUM_BUF_SIZE);

    if (value == NUM_SPECIAL_VALUE) {
        /* Draw the special glyph in all three slots. */
        packed_digits = value;
        digit_count = NUM_DIGIT_SLOTS;
    } else {
        packed_digits = call_memory_bcdConvert(value);
        digit_count = call_countHexDigits_8000C5C(packed_digits);
    }

    /* Start with the least significant digit and work left. */
    do {
        u32 digit = packed_digits & BCD_DIGIT_MASK;
        packed_digits >>= 4;

        u32 glyph = A_battleNumberDigitTiles_86E411C + digit * GLYPH_SIZE;
        call_CopyByEightWords(glyph, dest, GLYPH_SIZE);
        dest -= GLYPH_SIZE;
    } while (--digit_count > 0);

    return saved_context;
}

/* chipPanel_drawNumberDigits_8119594(r0 = value, r1 = panel base) -> r5 unchanged */
Next chipPanel_drawNumberDigits_8119594(void) {
    R5 = draw_number_digits(R0, R1, R5);
    RETURN_TO_CALLER();
}

/* ── clearObjectTileBlocks_81195E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

enum { HEADER_TILES_BYTES = 0xA00, BODY_TILES_BYTES = 0x780 };

/* The tile record of the object, selected by its second parameter byte. */
static ObjectTileRecord *object_tile_record(S2008450 *object) {

    return off_8119128[object->Param2];
}

/* Address of a tile (32 bytes each) in vObjectTiles. */
static u32 object_tile_address(u32 tile_index) {
    return (tile_index << 5) + A_vObjectTiles;
}

/* Clear the object's header tile block, then its body tile block. The record
 * is looked up again after the first clear, as the original does. */
void clear_object_tile_sheets(S2008450 *object) {
    call_ZeroFillByEightWords(object_tile_address(object_tile_record(object)->HeaderTile), HEADER_TILES_BYTES);
    call_ZeroFillByEightWords(object_tile_address(object_tile_record(object)->BodyTile), BODY_TILES_BYTES);
}

/* clearObjectTileBlocks_81195E4(r5 = object) -> none. Clears the object's tile sheets.
 * The fill wrappers overwrite r0 with their address argument, but the original
 * saves and restores r0 around each call, so r0 is put back on exit. */
Next clearObjectTileBlocks_81195E4(void) {
    u32 entry_r0 = R0;
    clear_object_tile_sheets(G(S2008450, R5));
    R0 = entry_r0;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchSpriteAction_81196A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5;
    bool z, n, c, v;
} call_sprite_update_result_battle_dispatchSpriteAction_81196A0;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_dispatchSpriteAction_81196A0
call_sprite_update_battle_dispatchSpriteAction_81196A0(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_dispatchSpriteAction_81196A0){
        R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: The action handler can change the sprite pointer in r5. */
static S2008450 *call_sprite_action_handler(u32 handler, u32 actionOffset, u32 sprite) {
    R0 = handler;
    R1 = actionOffset;
    R5 = sprite;
    SET_FLAGS_NZ(actionOffset); /* the original's lsl: a handler below branches on this Z */
    GUEST_CALL_ADDR(handler);
    return G(S2008450, R5);
}

void dispatch_sprite_action(S2008450 *sprite) {
    u32 actionOffset = sprite->Param1 * 4;
    u32 handler = off_81196B8[actionOffset / sizeof(*off_81196B8)];

    /* Update the sprite selected by the action handler. */
    sprite = call_sprite_action_handler(handler, actionOffset, (uintptr_t)sprite);
    call_sprite_update_battle_dispatchSpriteAction_81196A0(sprite);
}

Next battle_dispatchSpriteAction_81196A0(void) {
    dispatch_sprite_action(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchByCurAction_81196C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setUnk0x2cFromLoader_81198E8 has no typed C interface yet */
static inline void call_sprite_setUnk0x2cFromLoader_81198E8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2cFromLoader_81198E8);
}

/* Calls the handler selected by the byte at r5+9 (table at off_81196DC), then
 * runs sprite_setUnk0x2cFromLoader. The handler may change r5, so its result is
 * carried back. */

/* register form: the handler is reached through a code address (mov lr, pc; bx rN),
 * and it takes r1 (action index) and r5 as inputs and leaves r5 as an output. */
static S2008450 *call_action_handler(u32 handler, u32 action, u32 r5_in) {
    R1 = action;
    R5 = r5_in;
    GUEST_CALL_ADDR(handler);
    return G(S2008450, R5);
}

static void submenu_dispatchByCurAction(S2008450 *r5) {
    /* Byte at r5+9 is the current submenu action; it indexes the handler table. */
    u8 action = r5->CurAction;
    u32 handler = off_81196DC[action / sizeof(*off_81196DC)];

    r5 = call_action_handler(handler, action, (uintptr_t)r5);
    call_sprite_setUnk0x2cFromLoader_81198E8((uintptr_t)r5);
}

/* submenu_dispatchByCurAction_81196C4: inputs nz r5 r10 lr; outputs r5 r10 r11 */
Next submenu_dispatchByCurAction_81196C4(void) {
    /* The handler clobbers lr, so save the return address before the calls. */
    u32 return_addr = LR;
    submenu_dispatchByCurAction(G(S2008450, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── submenu_updatePanelChipInfoIfDirty_81196F0 ── */
/* register form: path-dependent condition flag propagation — gate-pass inherits flags
 * from chipPanel_renderChipGfxAndText_8119438 (opaque callee result) while gate-fail sets them from local CMP;
 * a no-branch thin adapter cannot express both without overwriting callee flags. */
static void sync_battle_state_regs(void) {
    S2008450 *obj = G(S2008450, R5); /* r5 = battle object pointer (preserved by push/pop) */
    u32 save_r4 = R4, save_r6 = R6;  /* r4-r7 saved/restored by push/pop originally */

    GUEST_CALL(battleObject_checkPwrAtkTargetSwitch_8119880); /* gate check: Z=1 means "backup stale" */

    if (ZERO_FLAG()) {
        /* Gate-fail: compare primary fields vs their backups. */
        u16 cur_hp = (u16)LD16((u32)(uintptr_t)obj + 0x0E);
        u8 cur_id = (u8)LD8((u32)(uintptr_t)obj + 0x0C);
        u16 cur_pos = (u16)LD16((u32)(uintptr_t)obj + 0x18);
        u16 bk_pos = (u16)LD16((u32)(uintptr_t)obj + 0x1A);

        R3 = cur_pos;
        R1 = bk_pos;

        SET_FLAGS_CMP(cur_pos, bk_pos);
        if (cur_pos != bk_pos) {
            goto do_writes;
        }

        u16 bk_hp = (u16)LD16((u32)(uintptr_t)obj + 0x10);
        SET_FLAGS_CMP(cur_hp, bk_hp);
        if (cur_hp != bk_hp) {
            goto do_writes;
        }

        u8 bk_id = (u8)LD8((u32)(uintptr_t)obj + 0x0D);
        SET_FLAGS_CMP((u32)cur_id, (u32)bk_id);
        if (cur_id == bk_id) {
            R0 = (u32)bk_id; /* all match: r0 = backup ID, Z=1 flags kept */
            goto restore;
        }

    do_writes:
        ST16((u32)(uintptr_t)obj + 0x1A, cur_pos);
        ST16((u32)(uintptr_t)obj + 0x10, cur_hp);
        ST8((u32)(uintptr_t)obj + 0x0D, cur_id);
        R0 = 4;
        ST8((u32)(uintptr_t)obj + 0x09, 4); /* state = 4 signals backup was stale */

    restore:
        R4 = save_r4;
        R5 = (u32)(uintptr_t)obj;
        R6 = save_r6;
        /* r7, r8, r9 never touched by this path; r10-r12 untouched */
        return;
    }

    /* Gate-pass: call frame update, then unconditional primary→backup copy. */
    GUEST_CALL(chipPanel_renderChipGfxAndText_8119438); /* flags now from callee */

    /* ldrh/strh/ldrb/strb do not modify CPSR — callee flags survive. */
    u16 hp = (u16)LD16((u32)(uintptr_t)obj + 0x0E);
    ST16((u32)(uintptr_t)obj + 0x10, hp);
    u8 id = (u8)LD8((u32)(uintptr_t)obj + 0x0C);
    ST8((u32)(uintptr_t)obj + 0x0D, id);
    u16 pos = (u16)LD16((u32)(uintptr_t)obj + 0x18);
    ST16((u32)(uintptr_t)obj + 0x1A, pos);
    R0 = pos; /* r1, r2, r3 and flags remain from chipPanel_renderChipGfxAndText_8119438 */

    R4 = save_r4;
    R5 = (u32)(uintptr_t)obj;
    R6 = save_r6;
}

/* submenu_updatePanelChipInfoIfDirty_81196F0(r5 = battle object) -> r0, r1, r3, flags */
Next submenu_updatePanelChipInfoIfDirty_81196F0(void) {
    sync_battle_state_regs();
    RETURN_TO_CALLER();
}

/* ── sprite_setupScaledSprite_8119730 ── */
void sprite_make_scalable(ObjectHeader *obj, u32 obj_addr);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);

enum {
    INITIAL_SPRITE_SCALE = 0x90, /* stored in the object's Scale field */
    SCALE_PARAM_X = 0x90,        /* horizontal scale parameter */
    SCALE_PARAM_Y = 0x40,        /* vertical scale parameter */
    ACTION_AFTER_SCALE_SETUP = 8 /* CurAction once scaling is set up; not known to be a battle object's delay wait */
};

/* Set up a scalable sprite: record its initial scale, make it scalable,
 * apply the scale parameters, then advance the object's action. */
static void init_scaled_sprite(S2008450 *sprite, u32 sprite_addr) {
    sprite->Scale = INITIAL_SPRITE_SCALE;
    sprite_make_scalable((ObjectHeader *)sprite, sprite_addr);
    apply_scale_parameters(0, SCALE_PARAM_X, SCALE_PARAM_Y, (ObjectHeader *)sprite);
    sprite->CurAction = ACTION_AFTER_SCALE_SETUP;
}

/* sprite_setupScaledSprite_8119730(r5 = sprite) -> r5 */
Next sprite_setupScaledSprite_8119730(void) {
    init_scaled_sprite(G(S2008450, R5), R5);
    RETURN_TO_CALLER();
}

/* ── submenu_clearBusyFlagAndSetMode_811974C ── */
enum {
    SUBMENU_FLAG_BUSY = 1 << 1,
    /* Submenu mode, distinct from battle actions and NPC movement states. */
    SUBMENU_MODE_AFTER_BUSY = 0x0C
};

static void clear_busy_flag_and_set_mode(S2008450 *submenu) {
    submenu->Flags &= ~SUBMENU_FLAG_BUSY;
    submenu->CurAction = SUBMENU_MODE_AFTER_BUSY;
}

Next submenu_clearBusyFlagAndSetMode_811974C(void) {
    clear_busy_flag_and_set_mode(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── npc_stepChainSetState0x10_811975C ── */
void render_chip_gfx_and_text(S2008450 *panel);
void sprite_zoom_shrink_step(S2008450 *sprite);

/* State byte value set before the zoom-shrink step runs. */
enum { PANEL_STATE_AFTER_RENDER = 0x10 };

/* Draw the selected chip's graphics and text into the panel, set the object's
 * state byte, then advance its zoom-shrink animation. */
static void npc_stepChainSetState0x10(S2008450 *panel) {
    render_chip_gfx_and_text(panel);
    /* the state byte is accessed through the overworld NPC layout */
    (panel)->CurAction = PANEL_STATE_AFTER_RENDER;
    sprite_zoom_shrink_step(panel);
}

/* npc_stepChainSetState0x10_811975C: r5 = object */
Next npc_stepChainSetState0x10_811975C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    npc_stepChainSetState0x10(G(S2008450, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_stepZoomShrinkOut_811976C ── */
u32 set_scale_parameters(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2, ObjectHeader *object);
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);

enum {
    ZOOM_SCALE_STEP = 0x30,       /* subtracted from the scale each frame */
    ZOOM_SCALE_LIMIT = 0x40,      /* the zoom ends at or below this scale */
    ZOOM_FIXED_AFFINE_ARG = 0x40, /* third affine argument, the same on every frame */
    ZOOM_FINISHED_SCALE = 0xC0    /* scale left behind once the zoom ends */
};

/* sprite_stepZoomShrinkOut_811976C: one frame of the shrink-out zoom.
 * Marks the sprite visible and steps its scale down.
 * While the scale is still above the limit, the sprite is scaled with the new value.
 * Once it reaches the limit, the scale is set to its finished value, the action is
 * cleared and the sprite becomes unscalable. */
void sprite_zoom_shrink_step(S2008450 *sprite) {
    sprite->Flags |= OBJECT_FLAG_VISIBLE;

    /* The comparison is signed on the full difference, which is negative for small scales. */
    s32 scale = sprite->Scale - ZOOM_SCALE_STEP;
    sprite->Scale = scale;

    if (scale > ZOOM_SCALE_LIMIT) {
        set_scale_parameters(0, scale, ZOOM_FIXED_AFFINE_ARG, (ObjectHeader *)sprite);
        return;
    }

    sprite->Scale = ZOOM_FINISHED_SCALE;
    sprite->CurAction = 0;
    /* The pass-through value only comes back in the result, which is not used here. */
    sprite_makeUnscalable_body((ObjectHeader *)sprite, 0);
}

/* sprite_stepZoomShrinkOut_811976C: inputs r5 (sprite), outputs r5 (unchanged). */
Next sprite_stepZoomShrinkOut_811976C(void) {
    sprite_zoom_shrink_step(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── npc_dispatchStateHandler_811979C ── */
u32 update_chip_palette(ObjectHeader *sprite);

/* The action state is a byte offset into the handler table. */
enum { STATE_UPDATE_CHIP_PALETTE = 0 };

/* Runs the handler for the NPC's current action state and returns the object
 * address the handler leaves behind. */
static u32 npc_dispatch_state_handler(OverworldNPCObject *npc, u32 object_address) {
    switch (npc->CurAction) {
    case STATE_UPDATE_CHIP_PALETTE:
        object_address = update_chip_palette((ObjectHeader *)npc);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return object_address;
}

/* npc_dispatchStateHandler_811979C(r5 = NPC object) -> r5 = object left by the handler */
Next npc_dispatchStateHandler_811979C(void) {
    R5 = npc_dispatch_state_handler(G(OverworldNPCObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── submenu_updateChipPalette_81197B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SubmenuCheckResult check_submenu_state(S2008450 *submenu);
/* generated wrapper: submenu_isStateChanged_81198B0 calls its typed function check_submenu_state directly (C values, no guest registers) */
static inline bool call_submenu_isStateChanged_81198B0(u32 submenu) {
    SubmenuCheckResult result = check_submenu_state(G(S2008450, submenu));
    return (u32)result.palette_step == (u32)result.frame_counter;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_update_chip_palette_chip *call_getChip8021DA8_submenu_updateChipPalette_81197B4(u32 which_chip) {
    return G(Rec_update_chip_palette_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_submenu_updateChipPalette_81197B4(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

u32 update_chip_palette(ObjectHeader *sprite) {
    if (call_submenu_isStateChanged_81198B0((uintptr_t)sprite) && (LD8(LD32((uintptr_t)sprite + 0x14)) & 0x02)) {
        return (uintptr_t)sprite;
    }

    u16 chipId = LD16((uintptr_t)sprite + 0x0E);
    u8 state = LD8((uintptr_t)sprite + 0x0C);
    u8 palette = LD8((uintptr_t)sprite + 0x13);

    /* Use the palette override when set, otherwise derive it from the chip. */
    if (palette == 0) {
        Rec_update_chip_palette_chip *chip = call_getChip8021DA8_submenu_updateChipPalette_81197B4(chipId);
        if (chip->unk_09 & 0x20) {
            palette = 3;
        } else {
            palette = byte_81197F8[chip->unk_07];
        }
    }

    call_sprite_setPalette_submenu_updateChipPalette_81197B4(palette, sprite);

    /* Remember the chip and state used for this palette. */
    ST16((uintptr_t)sprite + 0x10, chipId);
    ST8((uintptr_t)sprite + 0x0D, state);
    return (uintptr_t)sprite;
}

Next submenu_updateChipPalette_81197B4(void) {
    u32 savedR6 = R6;
    R5 = update_chip_palette(G(ObjectHeader, R5));
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── nullStub_8119800 ── */
/* nullStub_8119800 (0x08119800): does nothing. The original pushes LR and pops it
 * straight into PC, which is just a return to the caller with the stack balanced. */
static void null_stub_8119800(void) {
}

/* nullStub_8119800: no inputs, no outputs; returns to the caller. */
Next nullStub_8119800(void) {
    null_stub_8119800();
    RETURN_TO_CALLER();
}

/* ── npc_clearSpriteScaleCounter_8119804 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_npc_clearSpriteScaleCounter_8119804(
    S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Tail-forwarder: the original saves lr, calls sprite_clearScaleCounterAndMakeUnscalable_804668A
 * with r5 = the sprite, then returns. The callee's r0-r7 and flags are left as the call
 * produced them, so nothing is copied back here. */
void clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_npc_clearSpriteScaleCounter_8119804(sprite);
}

/* npc_clearSpriteScaleCounter_8119804(r5 = sprite) -> returns to caller */
Next npc_clearSpriteScaleCounter_8119804(void) {
    clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── setFieldsInThreeTableEntries_811980C ── */
/* entry of eStructArr2008450, layout as this function uses it */
typedef struct {
    u8 pad_00[0x0C];
    u8 unk_0C;
    u8 pad_0D[1];
    u16 unk_0E;
    u8 pad_10[8];
    u16 unk_18;
    u8 pad_1A[0x3E];
} Struct2008450Entry_setFieldsInThreeTableEntries_811980C;

enum { FILLED_ENTRY_COUNT = 3 };

StructEntryLookup lookup_struct_entry(u32 index);

/* Writes three fields into the table entries at first_index, first_index+1 and first_index+2.
 * Entries whose first byte is zero (absent) are skipped.
 * Returns the last value looked up or stored (the entry's first byte when skipped, field_c when
 * filled), and the operands of the loop's final compare (index after the last increment, and the
 * loop bound), which set the flags. */
SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b, u32 first_index, u32 field_c) {
    u32 index = first_index;
    u32 end_index = first_index + FILLED_ENTRY_COUNT;
    u32 last_value;

    do {
        StructEntryLookup lookup = lookup_struct_entry(index);
        last_value = lookup.flagByte;

        /* Only fill entries the lookup found. */
        if (lookup.flagByte != 0) {
            Struct2008450Entry_setFieldsInThreeTableEntries_811980C *entry =
                (Struct2008450Entry_setFieldsInThreeTableEntries_811980C *)lookup.address;

            entry->unk_0E = field_a;
            entry->unk_0C = field_b;
            entry->unk_18 = field_c;
            last_value = field_c;
        }

        index++;
    } while ((s32)index < (s32)end_index);

    return (SetFieldsResult){last_value, index, end_index};
}

/* setFieldsInThreeTableEntries_811980C(r0, r1 = field values, r2 = first index, r3 = field value) */
Next setFieldsInThreeTableEntries_811980C(void) {
    set_fields_in_three_entries(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── e_setField13 ── */
/* Entry of the 0x58-byte struct array at eStructArr2008450, layout as this function uses it. */
typedef struct {
    u8 flagByte;
    u8 pad_01[0x12];
    u8 unk_13;
    u8 pad_14[0x44];
} StructArr2008450Entry_e_setField13;

StructEntryLookup lookup_struct_entry(u32 index);

/* e_setField13: look up the entry for id in the array at 2008450. If it is in
 * use (first byte nonzero), store the low byte of value in its byte 0x13.
 * Returns the entry's byte offset from the array base. */
u32 set_field13_with_result(u32 value, u32 id) {
    StructEntryLookup found = lookup_struct_entry(id);
    if (found.flagByte != 0) {
        StructArr2008450Entry_e_setField13 *entry = (StructArr2008450Entry_e_setField13 *)found.address;
        entry->unk_13 = value;
    }
    return found.offset;
}

/* The same for callers that need no result. */
void set_field13(u32 value, u32 id) {
    set_field13_with_result(value, id);
}

/* e_setField13(r0 = value, r1 = id) -> r2 = byte offset of the entry */
Next e_setField13(void) {
    R2 = set_field13_with_result(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sprite_setPositionForIdRange3_8119854 ── */
StructEntryLookup lookup_struct_entry(u32 index);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Number of consecutive sprite-table entries moved by one call. */
enum { SPRITES_PER_GROUP = 3 };

/* The loop's end state and the values the last lookups and moves leave behind. */

/* Sets the position of the three sprites with ids firstId, firstId+1, firstId+2.
 * Ids whose entry is not in use are skipped. The preserved value is handed back unchanged. */
IdRangePlacement place_id_range(u32 x, u32 y, u32 firstId, u32 preservedValue, u32 spriteBlock) {
    IdRangePlacement placement;
    u32 id = firstId;
    u32 end = firstId + SPRITES_PER_GROUP;

    placement.spriteBlock = spriteBlock;
    do {
        StructEntryLookup entry = lookup_struct_entry(id);

        placement.entryOffset = entry.offset;
        if (entry.flagByte != 0) {
            /* the lookup gives the entry's address as a number */
            placement.spriteBlock = set_sprite_coordinates(x, y, entry.address).block;
            placement.xOrFlagByte = x;
            placement.yOrEntryAddress = y;
        } else {
            placement.xOrFlagByte = entry.flagByte;
            placement.yOrEntryAddress = (uintptr_t)entry.address;
        }
        id++;
    } while ((s32)id < (s32)end);

    placement.loop = (IdRangeLoopEnd){id, end, preservedValue};
    return placement;
}

IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue) {
    return place_id_range(x, y, firstId, preservedValue, 0).loop;
}

/* sprite_setPositionForIdRange3_8119854(r0 = x, r1 = y, r2 = firstId, r5 preserved) */
Next sprite_setPositionForIdRange3_8119854(void) {
    IdRangePlacement placement = place_id_range(R0, R1, R2, R5, R3);
    R2 = placement.entryOffset;
    RETURN_TO_CALLER();
}

/* ── battleObject_checkPwrAtkTargetSwitch_8119880 ── */
u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_is_open_sub_8119880(void) {
    u32 result = submenu_state_not_0x20();
    return !(result == 0);
}

Rec_unk_2037700 *submenu_get_state_block_ptr(void);
/* generated wrapper: submenu_getStateBlockPtr_81312F4 calls its typed function submenu_get_state_block_ptr directly (C values, no guest registers) */
static inline SubMenu *call_get_active_submenu(void) {
    return G(SubMenu, submenu_get_state_block_ptr());
}

/* Compare the target selection slots unless the caller's comparison was equal. */
static u32 check_submenu_diff(S2008450 *context, u32 previous_submenu, bool incoming_z, u32 *out_submenu) {
    u32 press_index = context->Param2;
    (void)byte_811935C[press_index];

    if (incoming_z) {
        *out_submenu = previous_submenu;
        return 0;
    }

    SubMenu *submenu = &sSubmenu;
    if (call_submenu_is_open_sub_8119880()) {
        submenu = call_get_active_submenu();
    }

    *out_submenu = (uintptr_t)submenu;

    u32 selection = submenu->PaletteStep;
    u32 switch_target = submenu->FrameCounter;
    return selection - switch_target;
}

Next battleObject_checkPwrAtkTargetSwitch_8119880(void) {
    u32 submenu;
    u32 result = check_submenu_diff(G(S2008450, R5), R6, ZERO_FLAG(), &submenu);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── submenu_isStateChanged_81198B0 ── */
u32 submenu_state_not_0x20(void);
/* generated wrapper: submenu_isOpen_81355D8 calls its typed function submenu_state_not_0x20 directly (C values, no guest registers) */
static inline bool call_submenu_is_open_sub_81198B0(void) {
    u32 result = submenu_state_not_0x20();
    return !(result == 0);
}

Rec_unk_2037700 *submenu_get_state_block_ptr(void);
/* generated wrapper: submenu_getStateBlockPtr_81312F4 calls its typed function submenu_get_state_block_ptr directly (C values, no guest registers) */
static inline SubMenu *call_get_active_submenu_ptr(void) {
    return G(SubMenu, submenu_get_state_block_ptr());
}

enum { ALWAYS_CHANGED_STATE_COUNT = 5 };

SubmenuCheckResult check_submenu_state(S2008450 *submenu) {
    u32 state = submenu->Param2;

    /* The first five nonzero states always count as changed. */
    if (state >= 1 && state <= ALWAYS_CHANGED_STATE_COUNT) {
        return (SubmenuCheckResult){1, 0};
    }

    SubMenu *target;
    if (call_submenu_is_open_sub_81198B0()) {
        target = call_get_active_submenu_ptr();
    } else {
        target = &sSubmenu;
    }

    u32 palette_step = target->PaletteStep;
    u32 frame_counter = target->FrameCounter;
    return (SubmenuCheckResult){palette_step, frame_counter};
}

Next submenu_isStateChanged_81198B0(void) {
    SubmenuCheckResult result = check_submenu_state(G(S2008450, R5));
    SET_FLAGS_CMP(result.palette_step, result.frame_counter);
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk0x2cFromLoader_81198E8 ── */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

enum {
    ANIMATION_UNSET = 0xFF,
    UNK2C_ANIMATION_UNSET = 0x40000000,
};

/* Set the sprite's unk0x2c field according to the object's animation byte:
 * a special value when the animation is unset (0xFF), otherwise 0. */
static void set_sprite_unk0x2c_from_loader(S2008450 *sprite) {
    u32 value = (sprite->Animation == ANIMATION_UNSET) ? UNK2C_ANIMATION_UNSET : 0;
    store_script_param((ObjectHeader *)sprite, value);
}

Next sprite_setUnk0x2cFromLoader_81198E8(void) {
    set_sprite_unk0x2c_from_loader(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchState ── */
void init_beast_sp_charge(S2008450 *obj, SubMenu *src);
void beast_sp_charge_tick(S2008450 *battleObject, SubMenu *chargeState);
void clear_sprite_scale_state(S2008450 *sprite);

/* Values of the state byte: byte offsets into the submenu state handler table. */
enum {
    SUBMENU_STATE_INIT_CHARGE = 0,
    SUBMENU_STATE_CHARGE_TICK = 4,
    SUBMENU_STATE_CLEAR_SPRITE_SCALE = 8,
};

/* Reads the current state from the object and dispatches to the matching handler. */
static void submenu_dispatch_state(S2008450 *object) {
    /* The state byte is where a battle object keeps CurState. */
    switch ((object)->CurState) {
    case SUBMENU_STATE_INIT_CHARGE:
        init_beast_sp_charge(object, &sSubmenu);
        break;
    case SUBMENU_STATE_CHARGE_TICK:
        beast_sp_charge_tick(object, &sSubmenu);
        break;
    case SUBMENU_STATE_CLEAR_SPRITE_SCALE:
        clear_sprite_scale_state(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* submenu_dispatchState: 0811997C-081199A0 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r2 r3 r5 r10 r11 (written by the handler, not here)
 *   clobbers: nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr */
Next submenu_dispatchState(void) {
    submenu_dispatch_state(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastSpChargeFromRecord_81199A0 ── */
void beast_sp_charge_tick(S2008450 *battleObject, SubMenu *chargeState);

/* Reset a battle object's beast SP-charge state from the source record, then run one charge tick.
 * The complement of the source's saved halfword becomes the object's animation word. */
void init_beast_sp_charge(S2008450 *obj, SubMenu *src) {
    u32 saved_index;

    obj->Flags = OBJECT_FLAG_ACTIVE;
    obj->AnimationWord = 0; /* clear charge fields */
    obj->FrameTimer = 0;
    obj->FlagsPtr = 0;
    obj->TickCount = 0;
    obj->CurState = CUR_STATE_UPDATE;

    saved_index = src->SavedIndex;
    obj->AnimationWord = ~saved_index;

    beast_sp_charge_tick(obj, src);
}

/* battleObject_initBeastSpChargeFromRecord_81199A0: r5 = battle object, r6 = source record. Outputs are left by the tick call. */
Next battleObject_initBeastSpChargeFromRecord_81199A0(void) {
    u32 kept_r4 = R4;
    init_beast_sp_charge(G(S2008450, R5), G(SubMenu, R6));
    R4 = kept_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpChargeTick ── */
void render_text_pair(S2008450 *textBlock, SubMenu *submenu);
s32 beast_sp_advance_and_draw(S2008450 *obj);

enum {
    SAVED_INDEX_NONE = 0xFF, /* no index saved: the text pair needs no redraw */
};

void beast_sp_charge_tick(S2008450 *battleObject, SubMenu *chargeState) {
    /* Refresh the text pair unless the charge display is already clear. */
    if (chargeState->RowIndexPrev != 0 || chargeState->SavedIndex != SAVED_INDEX_NONE) {
        render_text_pair(battleObject, chargeState);
    }

    chargeState->SavedIndex = SAVED_INDEX_NONE;
    beast_sp_advance_and_draw(battleObject);
}

Next battleObject_beastSpChargeTick(void) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    beast_sp_charge_tick(G(S2008450, R5), G(SubMenu, R6));
    R4 = s4;
    R5 = s5;
    R6 = s6;
    R7 = s7;
    RETURN_TO_CALLER();
}

/* ── submenu_clearSpriteScaleState_81199DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_clearSpriteScaleState_81199DC(
    S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Clear the scale state of the sprite passed in r5. The callee's results
 * (r0-r7 and the flags) are left in the guest registers by the call itself. */
void clear_sprite_scale_state(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_clearSpriteScaleState_81199DC(sprite);
}

/* submenu_clearSpriteScaleState_81199DC(r5 = sprite) -> returns to lr */
Next submenu_clearSpriteScaleState_81199DC(void) {
    u32 return_address = LR; /* the original pops the saved lr back into pc */
    clear_sprite_scale_state(G(S2008450, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── renderTextPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline u32 call_renderTextGfx_8045F8C_renderTextPair(u32 text_base, u32 entry_index, u32 work_buffer,
                                                            u32 vram_dest, u32 width, u32 lines, u32 glyph_tiles,
                                                            u32 palette_offset) {
    return render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                             palette_offset)
        .glyph_count;
}

/* renderTextPair: 081199E4-08119A48 THUMB, bn6f asm32.s:24817
 * Clears the frame timer of the text block, renders one entry from each of two
 * text scripts, then stores the second render's glyph count at +0x14 and zero
 * at +0x18. */

enum {
    FIRST_TEXT_DEFAULT_ENTRY = 10,    /* first script's entry when the block's parameter is 0 */
    TEXT_WIDTH = 10,                  /* width passed to both renders */
    FIRST_TEXT_VRAM_DEST = 0x600B800, /* VRAM tiles of the first text */
    SECOND_TEXT_VRAM_DEST = 0x600BA80 /* VRAM tiles of the second text */
};

void render_text_pair(S2008450 *textBlock, SubMenu *submenu) {
    textBlock->FrameTimer = 0;

    /* The first text is a fixed entry unless the block asks for the submenu's saved one. */
    u32 firstEntry = FIRST_TEXT_DEFAULT_ENTRY;
    if (textBlock->Param1 != 0) {
        firstEntry = submenu->SavedIndex;
    }

    call_renderTextGfx_8045F8C_renderTextPair(A_eTextScript201D280, firstEntry, A_byte_201B200, FIRST_TEXT_VRAM_DEST,
                                              TEXT_WIDTH, 1, A_textFontGlyphTiles_86A5D60, 0);

    /* The second text is always the submenu's saved entry. */
    u32 secondEntry = submenu->SavedIndex;
    u32 secondGlyphCount = call_renderTextGfx_8045F8C_renderTextPair(A_TextScript873EA50, secondEntry, A_byte_201B480,
                                                                     SECOND_TEXT_VRAM_DEST, TEXT_WIDTH, 1,
                                                                     A_textFontGlyphTiles_86A5D60, 0);

    textBlock->FlagsPtr = secondGlyphCount;
    textBlock->TickCount = 0;
}

/* renderTextPair(r5 = text block, r6 = submenu). */
Next renderTextPair(void) {
    render_text_pair(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpAdvanceAndDrawTiles_8119A48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct {
    u32 r2, r5, r6, r7, r10;
} call_PlaySoundEffect_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48
call_PlaySoundEffect_battleObject_beastSpAdvanceAndDrawTiles_8119A48(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48){R2, R5, R6, R7, R10};
}

typedef struct {
    u32 r1, r3, r4, r6, r7;
    bool c, v;
} call_CopyBackgroundTiles_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48
call_CopyBackgroundTiles_battleObject_beastSpAdvanceAndDrawTiles_8119A48(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                         u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48){
        R1, R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r3;
} call_copyBgTilesFromTable_result;
/* register form: generated wrapper: copyBgTilesFromTable has no typed C interface yet */
static inline call_copyBgTilesFromTable_result call_copyBgTilesFromTable(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(copyBgTilesFromTable);
    return (call_copyBgTilesFromTable_result){R2, R3};
}

/* battleObject_beastSpAdvanceAndDrawTiles_8119A48:
 * Advance the chatbox scroll counter; every 4th advance (when flag 0x80 is clear)
 * play a tick sound. Redraw the chatbox background tile block, then optionally
 * draw a cursor row from a tile table if the gate byte at [obj+4] is zero.
 *
 * Outputs r2 = scroll offset used for drawing (shifted), r3 = last callee's r3. */

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static s32 beast_sp_advance_and_draw_inner(S2008450 *obj) {
    /* Advance the scroll position stored at obj+0x10 by 2 per call. */
    u32 new_advance = LD32((u32)(uintptr_t)obj + 0x10) + 2;
    ST32((u32)(uintptr_t)obj + 0x10, new_advance);

    /* Maximum scroll = field at obj+0x14 shifted left 2. */
    u32 cap = LD32((u32)(uintptr_t)obj + 0x14) << 2;

    /* scroll_target: default 0x28 (out-of-range), set to actual advance while in range. */
    u32 scroll_target = 0x28;

    if ((s32)new_advance < (s32)cap) {
        scroll_target = new_advance;

        /* Increment the per-object tick counter at obj+0x18. */
        u32 ticks = LD32((u32)(uintptr_t)obj + 0x18) + 1;
        ST32((u32)(uintptr_t)obj + 0x18, ticks);

        /* Every 4th tick: check chatbox mask flag 0x80, play sound if clear. */
        if ((ticks & 3) == 0) {
            bool mask = call_chatbox_mask_eFlags2009F38(0x80);
            if (mask) {
                call_PlaySoundEffect_battleObject_beastSpAdvanceAndDrawTiles_8119A48(SOUND_UNK_7E, scroll_target);
            }
        }
    }

    /* Redraw the 2-row × 10-col tile block for the chatbox area.
     * The original pushes r2/r5, overwrites r5 with 2, calls the
     * routine, then pops to restore r2 and r5. */
    u32 saved_r2 = R2; /* register form: original push {r2,r5} before CopyBackgroundTiles */
    /* CopyBackgroundTiles args: j=0x12, i=0xD, block=0, tile_ids, j_size=0xA, i_size=2 */
    call_CopyBackgroundTiles_battleObject_beastSpAdvanceAndDrawTiles_8119A48(0x12, 0xD, 0, A_hword_8119904, 0xA, 2);
    R2 = saved_r2; /* register form: original pop {r2,r5} restores r2 */

    /* r3 now holds CopyBackgroundTiles' output r3 (from wrapper). */

    /* If the gate byte at obj+4 is set, the cursor row is managed elsewhere. */
    if (LD8((u32)(uintptr_t)obj + 4) != 0) {
        /* r2 = scroll_target (or PlaySoundEffect's modification, restored by pop). */
        R2 = scroll_target; /* register form: original pop {r2,r5} leaves r2 = pre-push value */
        return 0;
    }

    /* Draw the cursor row via tile table: pass scroll_target >> 2 as r2. */
    u32 shifted = scroll_target >> 2;
    call_copyBgTilesFromTable(0x12, 0xF, shifted);
    /* Wrapper leaves R2 = copyBgTilesFromTable's r2, R3 = its r3. */
    return 1;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
s32 beast_sp_advance_and_draw(S2008450 *obj) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)obj;
    s32 closed_result = beast_sp_advance_and_draw_inner(obj);
    R5 = kept_r5;
    return closed_result;
}

/* battleObject_beastSpAdvanceAndDrawTiles_8119A48(r5 = object ptr, r10 = bg ptr) -> r2 r3 r5 r10 */
Next battleObject_beastSpAdvanceAndDrawTiles_8119A48(void) {
    /* register form: wrappers clobber preserved R4-R7,R10; outer push/pop
     * in the original restores them. Save here, restore before return. */
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7, s10 = R10;
    beast_sp_advance_and_draw(G(S2008450, R5));
    R4 = s4;
    R5 = s5;
    R6 = s6;
    R7 = s7;
    R10 = s10;
    RETURN_TO_CALLER();
}

/* ── copyBgTilesFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles(u32 start_col, u32 start_row, u32 block_index, u32 tile_ids_addr, u32 width,
                                            u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, G(u16, tile_ids_addr), width, height);
}

/* Each call copies one rectangle of tile IDs, TILE_RECT_WIDTH tiles wide and
 * TILE_RECT_HEIGHT tiles high. The table rows are halfword pairs, so the table
 * pointer steps TABLE_ROW_BYTES per row. */
enum {
    TILE_RECT_WIDTH = 1,  /* tiles per row of the copied rectangle */
    TILE_RECT_HEIGHT = 2, /* tile rows of the copied rectangle */
    TABLE_ROW_BYTES = 4,  /* byte stride between table rows */
    TABLE_ROW_COUNT = 10, /* most rows copied in one run */
};

/* copyBgTilesFromTable: 08119AA0-08119ACC THUMB, bn6f asm32.s:24929
 * Calls CopyBackgroundTiles once per row of a 10-row tile-ID table, starting at
 * column j and stepping the table pointer by 4 bytes per row. Runs `count` calls
 * (at least one), stopping early after 10 rows.
 * Returns the final count and table pointer. */
typedef struct {
    u32 remainingCount;
    u32 tablePtr;
} CopyBgTilesResult;

static CopyBgTilesResult copy_bg_tiles_from_table(u32 column, u32 row, u32 count, u32 tileIds) {
    u32 remaining = count;
    u32 tablePtr = tileIds;
    u32 rowIndex = 0;

    for (;;) {
        call_CopyBackgroundTiles(column, row, 0, tablePtr, TILE_RECT_WIDTH, TILE_RECT_HEIGHT);

        /* The original tests the count after decrementing it, with a signed
         * "greater than zero" check: continue only if the old count is > 1. */
        bool moreRows = (s32)remaining > 1;
        remaining -= 1;
        if (!moreRows) {
            break;
        }

        column += 1;
        tablePtr += TABLE_ROW_BYTES;
        rowIndex += 1;
        if (rowIndex >= TABLE_ROW_COUNT) {
            break;
        }
    }

    CopyBgTilesResult result;
    result.remainingCount = remaining;
    result.tablePtr = tablePtr;
    return result;
}

/* copyBgTilesFromTable(r0 = j, r1 = i, r2 = count) -> r2, r3.
 * The wrapper call overwrites r1, r4 and r5 (its argument registers), but the
 * original restores them from the stack, so they are saved here and written back. */
Next copyBgTilesFromTable(void) {
    u32 entryR1 = R1, entryR4 = R4, entryR5 = R5;
    CopyBgTilesResult res = copy_bg_tiles_from_table(R0, R1, R2, A_hword_811992C);
    R1 = entryR1;
    R4 = entryR4;
    R5 = entryR5;
    R2 = res.remainingCount;
    R3 = res.tablePtr;
    RETURN_TO_CALLER();
}

/* ── sub_8119ACC ── */
/* Calls the sprite handler at `handler`. R1 carries the table index, as the original
 * leaves it at the indirect call. R5 and R10 pass through to the handler untouched. */
void call_sprite_handler(u32 handler,
                         u32 index) { /* register form: calls through a guest code address (noted by the tool) */
    R1 = index;
    GUEST_CALL_ADDR(handler);
}

/* Picks a handler from the table by the object's current state byte and runs it.
 * The table is indexed by the raw state value, not scaled by 4. */
static void run_pet_status_handler(BattleObject *obj) {
    u32 state = obj->CurState;
    u32 handler = off_8119AE0[state / sizeof(*off_8119AE0)]; /* Handler table indexed by raw state byte */
    call_sprite_handler(handler, state);
}

Next sub_8119ACC(void) {
    run_pet_status_handler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── buildPetStatusIconSprite_8119AEC ── */
/* buildPetStatusIconSprite_8119AEC: build the PET-status icon sprite.
 *
 * The original takes the object pointer in R5 and runs through a small state
 * machine: pick which sprite form to display, initialise the sprite, load its
 * animation, hide the shadow, lay out companion sprites, then apply palette /
 * priority / sub-record settings. */

/* Register-form helpers for game functions that have no typed C interface yet.
 * Each sets the input registers, performs GUEST_CALL, and returns whatever the
 * original leaves behind (R0, or a condition flag read with ZERO_FLAG()). */

/* register form: calls GetCurPETNavi outside this file, which has no typed C interface yet */
static u8 get_cur_pet_navi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (u8)R0;
}

/* register form: calls GetCurPETNaviStatsByte outside this file, which has no typed C interface yet */
static u8 get_cur_pet_navi_stats_byte(u32 a1, u32 a2) {
    R0 = a1;
    R1 = a2;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (u8)R0;
}

/* register form: calls notZero_eByte200AD04 outside this file, which has no typed C interface yet */
static bool byte_200ad04_nonzero(void) {
    GUEST_CALL(notZero_eByte200AD04);
    return !ZERO_FLAG();
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool test_event_flag_163(void) {
    R0 = 1;
    R1 = 0x63; /* EVENT_163 */
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();
}

/* register form: calls pet_getStatusIconIndex outside this file, which has no typed C interface yet.
 * Returns the R0 the callee leaves behind (passed straight to sprite_setPalette). */
static u32 setup_companion_sprites(void) {
    GUEST_CALL(pet_getStatusIconIndex);
    return R0;
}

/* register form: calls initGuiSprite_8002770 outside this file, which has no typed C interface yet */
static void init_gui_sprite_sub_8119AEC(s32 a1, s32 a2) {
    R0 = (u32)a1;
    R1 = (u32)a2;
    GUEST_CALL(initGuiSprite_8002770);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_set_anim_sub_8119AEC(u8 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_load_anim_data_sub_8119AEC(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_no_shadow_sub_8119AEC(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void sprite_set_palette_sub_8119AEC(s32 palette) {
    R0 = (u32)palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void sprite_set_priority_sub_8119AEC(s32 priority) {
    R0 = (u32)priority;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void slot_store_halfword(u32 value) {
    R0 = value;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void sprite_set_sub_palette_bank(s32 bank) {
    R0 = (u32)bank;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void sprite_set_sub_record_field_a_sub_8119AEC(s32 value) {
    R0 = (u32)value;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls sprite_applyComputedPaletteAndUpdate_8119BD0 outside this file, which has no typed C interface yet */
static void sprite_apply_palette(void) {
    GUEST_CALL(sprite_applyComputedPaletteAndUpdate_8119BD0);
}

/* Static table mirroring the 32-bit words at byte_8119B74 in the original ROM.
 * Each entry is a sprite-form ID; index by the chosen form index. */
static const u32 kSpriteFormTable[] = {0x1B, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x62,
                                       0x5F, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D};

/* Pick the sprite-form ID the icon should display.
 *
 *  - If a real PET Navi is currently out, use its ID directly as the table index.
 *  - Otherwise read stats byte 0x17. When the "style" flag at 0x200AD04 is set
 *    AND event 163 is clear, offset the index by 0x0C; in every other case the
 *    base index is 0. */
static u32 pick_sprite_form_id(void) {
    u8 navi = get_cur_pet_navi();
    if (navi != 0) {
        return kSpriteFormTable[navi];
    }

    u8 stats = get_cur_pet_navi_stats_byte(0, 0x17);
    u32 index;
    if (byte_200ad04_nonzero() && !test_event_flag_163()) {
        index = 0x0Cu + stats;
    } else {
        index = 0;
    }
    return kSpriteFormTable[index];
}

/* Build the PET-status icon sprite at the object pointed to by `obj` (R5 in
 * the original). Sets up the chosen sprite form, animation, palette and
 * priority, then applies the computed palette. */
static void build_pet_status_icon(S2008450 *obj) {
    u32 form_id = pick_sprite_form_id();

    /* The original stores 0x23 to [R5] before any sprite work, tagging the
     * object so the sprite system knows what it is dealing with. */
    obj->Flags = 0x23;

    init_gui_sprite_sub_8119AEC(form_id, 0);
    sprite_set_anim_sub_8119AEC(0);
    sprite_load_anim_data_sub_8119AEC();
    sprite_no_shadow_sub_8119AEC();
    /* pet_getStatusIconIndex returns an R0 that the original passes unchanged to
     * sprite_setPalette. */
    u32 palette = setup_companion_sprites();
    sprite_set_palette_sub_8119AEC(palette);
    sprite_set_priority_sub_8119AEC(2);
    slot_store_halfword(0); /* dword_8119B6C == 0 */
    sprite_set_sub_palette_bank(0);
    sprite_set_sub_record_field_a_sub_8119AEC(3);
    obj->CurState = 4;
    sprite_apply_palette();
}

Next buildPetStatusIconSprite_8119AEC(void) {
    build_pet_status_icon(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_applyComputedPaletteAndUpdate_8119BD0 ── */
u32 pet_status_icon_index(void);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* sprite_applyComputedPaletteAndUpdate_8119BD0: fetch the pet's status icon palette index,
 * apply it to the sprite object, then refresh that sprite.
 * Returns what the sprite update leaves behind. */
SpriteUpdateResult apply_computed_palette_and_update(ObjectHeader *header) {
    u32 paletteIndex = pet_status_icon_index();
    set_sprite_palette(paletteIndex, header);
    return sprite_update_frame(header);
}

/* sprite_applyComputedPaletteAndUpdate_8119BD0 (0x08119BD0) */
Next sprite_applyComputedPaletteAndUpdate_8119BD0(void) {
    SpriteUpdateResult update = apply_computed_palette_and_update(G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleCounterAndMakeUnscalableThunk_8119BE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8119BE0(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Tail-forwards r5 to sprite_clearScaleCounterAndMakeUnscalable_804668A.
 * The original's push {lr} / pop {pc} returns to the caller once the callee
 * finishes, so the caller's lr is restored before returning. */
static void forward_clear_scale_counter(S2008450 *sprite_r5) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8119BE0(sprite_r5);
}

/* sprite_clearScaleCounterAndMakeUnscalableThunk_8119BE0(r5 = sprite, lr = return address): forwards to the callee and returns. */
Next sprite_clearScaleCounterAndMakeUnscalableThunk_8119BE0(void) {
    u32 caller_lr = LR;
    forward_clear_scale_counter(G(S2008450, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_setSpritePosition_8119BE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *sprite_struct;
    bool z;
} call_getStructFrom2008450_result_object_setSpritePosition_8119BE8;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_object_setSpritePosition_8119BE8
call_getStructFrom2008450_object_setSpritePosition_8119BE8(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_object_setSpritePosition_8119BE8){result.address, result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_object_setSpritePosition_8119BE8(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Move the sprite of the object slot `slot` to (x, y), if that slot has one.
 * Returns current_value unchanged: the original reuses that value's register to
 * hold the sprite struct for sprite_setCoordinates, then restores it. */
static u32 set_object_sprite_position(u32 x, u32 y, u32 slot, u32 current_value) {
    call_getStructFrom2008450_result_object_setSpritePosition_8119BE8 sprite =
        call_getStructFrom2008450_object_setSpritePosition_8119BE8(slot);

    if (!sprite.z) {
        call_sprite_setCoordinates_object_setSpritePosition_8119BE8(x, y, sprite.sprite_struct);
    }

    return current_value;
}

/* object_setSpritePosition_8119BE8(r0 = x, r1 = y, r2 = slot); r5 is preserved */
Next object_setSpritePosition_8119BE8(void) {
    R5 = set_object_sprite_position(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── pet_getStatusIconIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_getStatusIconIndex(void) {
    return read_cur_pet_navi().navi;
}

u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04_pet_getStatusIconIndex(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_getStatusIconIndex(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

u32 pet_navi_stats_base_or_empty(u32 base);
/* generated wrapper: pet_GetNaviStatsBaseOrEmpty_8119C58 calls its typed function pet_navi_stats_base_or_empty directly (C values, no guest registers) */
static inline u32 call_pet_GetNaviStatsBaseOrEmpty_8119C58(u32 base) {
    return pet_navi_stats_base_or_empty(base);
}

/* pet_getStatusIconIndex: 08119C08-08119C58
 * Returns the status-icon index for the active PET navi.
 *
 * The stats-byte path is used only for navi 0 while the event byte at
 * 0x200AD04 is zero; every other case starts from index 0. */

enum {
    NAVI_STATS_STATUS_ICON_BYTE = 0x10, /* NaviStats byte that picks the icon */
    STATUS_ICONS_PER_STAT_STEP = 5,
    STATUS_ICON_STAT_BASE = 0x12
};

/* Index derived from the navi's status-icon stats byte.
 * A nonzero value selects its own group of icons. Zero falls back to
 * the first entry of the navi palette index table. */
static u32 status_index_from_stats(void) {
    u32 icon_stat = call_GetCurPETNaviStatsByte_pet_getStatusIconIndex(0, NAVI_STATS_STATUS_ICON_BYTE);

    if (icon_stat != 0) {
        return icon_stat * STATUS_ICONS_PER_STAT_STEP + STATUS_ICON_STAT_BASE;
    }

    return naviPaletteIndexTable_80203EA[0];
}

u32 pet_status_icon_index(void) {
    u32 index = 0;

    /* the event byte is only checked when navi 0 is selected */
    if (call_GetCurPETNavi_pet_getStatusIconIndex() == 0 && call_notZero_eByte200AD04_pet_getStatusIconIndex()) {
        index = status_index_from_stats();
    }

    return call_pet_GetNaviStatsBaseOrEmpty_8119C58(index);
}

Next pet_getStatusIconIndex(void) {
    R0 = pet_status_icon_index();
    RETURN_TO_CALLER();
}

/* ── pet_GetNaviStatsBaseOrEmpty_8119C58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_GetNaviStatsBaseOrEmpty_8119C58(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_GetNaviStatsBaseOrEmpty_8119C58(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

/* Field id passed to GetCurPETNaviStatsByte to read the current navi's stats byte. */
#define NAVI_STATS_FIELD_ID 0x0E
/* Stats byte value meaning the navi has no stats entry. */
#define NAVI_STATS_EMPTY 0xFF

/* Distance from the stats block base to the empty entry that follows it. */
enum { NAVI_STATS_EMPTY_ENTRY_STEP = 4 };

/* Returns the stats block base, or the empty entry that follows it when the
 * current navi's stats byte is NAVI_STATS_EMPTY. */
u32 pet_navi_stats_base_or_empty(u32 base) {
    u32 navi = call_GetCurPETNavi_pet_GetNaviStatsBaseOrEmpty_8119C58();
    u32 stats_byte = call_GetCurPETNaviStatsByte_pet_GetNaviStatsBaseOrEmpty_8119C58(navi, NAVI_STATS_FIELD_ID);
    if (stats_byte == NAVI_STATS_EMPTY) {
        return base + NAVI_STATS_EMPTY_ENTRY_STEP;
    }
    return base;
}

/* pet_GetNaviStatsBaseOrEmpty_8119C58(r0 = base) -> r0 */
Next pet_GetNaviStatsBaseOrEmpty_8119C58(void) {
    R0 = pet_navi_stats_base_or_empty(R0);
    RETURN_TO_CALLER();
}

/* ── registry_setEntryStatusByKey_8119C74 ── */
/* Status bytes this function stores into a registry entry. */
enum { ENTRY_STATUS_FLAG_CLEAR = 1, ENTRY_STATUS_FLAG_SET = 0x23 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u8 *address;
    bool z;
} call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74
call_getStructFrom2008450_registry_setEntryStatusByKey_8119C74(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74){G(u8, result.address),
                                                                                   result.flagByte == 0};
}

/* Store a status byte into the registry entry found by key. If the lookup
 * finds nothing (the entry's first byte is zero), nothing is written. The
 * status stored depends on whether the flag is set. */
void registry_set_entry_status(u32 key, u32 flag) {
    call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74 entry =
        call_getStructFrom2008450_registry_setEntryStatusByKey_8119C74(key);
    if (entry.z) {
        return;
    }
    u8 status = (flag == 0) ? ENTRY_STATUS_FLAG_CLEAR : ENTRY_STATUS_FLAG_SET;
    *entry.address = status;
}

/* registry_setEntryStatusByKey_8119C74(r0 = flag, r1 = key) */
Next registry_setEntryStatusByKey_8119C74(void) {
    registry_set_entry_status(R1, R0);
    RETURN_TO_CALLER();
}

/* ── battle_petNaviGetOffsetPair_8119C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_sub_8119C94(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_sub_8119C94(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_8119C94(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

enum { PET_NAVI_ROW_BASE = 0xB, NAVI_STATS_ROW_SELECTOR = 0x17, ALTERNATE_ROW_SET_OFFSET = 0x17, OFFSETS_PER_ROW = 2 };

/* Navi zero selects a row from one of two sets using its stats byte. */
static u32 navi_stats_row(void) {
    u32 navi = call_GetCurPETNavi_sub_8119C94();
    if (navi != 0) {
        return PET_NAVI_ROW_BASE + navi;
    }

    u32 row = call_GetCurPETNaviStatsByte_sub_8119C94(0, NAVI_STATS_ROW_SELECTOR);
    if (!call_TestEventFlagFromImmediate_sub_8119C94(EVENT_163 >> 8, EVENT_163 & 0xFF)) {
        row += ALTERNATE_ROW_SET_OFFSET;
    }

    return row;
}

/* Each row contains signed horizontal and vertical offsets. */
navi_stats_pair navi_stats_lookup(void) {
    u32 index = navi_stats_row() * OFFSETS_PER_ROW;
    navi_stats_pair pair;
    pair.x = byte_8119CCC[index];
    pair.y = byte_8119CCC[index + 1];
    return pair;
}

Next battle_petNaviGetOffsetPair_8119C94(void) {
    navi_stats_pair pair = navi_stats_lookup();
    R0 = pair.x;
    R1 = pair.y;
    RETURN_TO_CALLER();
}

/* ── ow_dispatchEventObjectState_8119D54 ── */
/*
 * ow_dispatchEventObjectState_8119D54: Proposed name: ow_dispatchEventObjectState_8119D54. Calls the per-state
 * handler of an overworld event object, chosen from a three-entry table by the object's state byte at offset
 * +8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08119D54-08119D74 THUMB, bn6f asm32.s:25904). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_dispatchEventObjectState_8119D54_typed) */
static Next L_ow_dispatchEventObjectState_8119D54(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_08119D54:;
    /* 08119D54: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08119D56: ldr r0, off_8119D64 // =off_8119D68 */
    r0 = A_off_8119D68;
    /* 08119D58: ldrb r1, [r5,#8] */
    r1 = LD8(r5 + 8);
    /* 08119D5A: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 08119D5C: mov lr, pc */
    lr = 0x8119D60;
    /* 08119D5E: bx r0 */
    {
        u32 x_ = r0;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x8119D60, 0)) {
            RET_MISMATCH(0x8119D60);
        }
    }
    /* 08119D60: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 ow_dispatchEventObjectState_8119D54_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9,
                                                     u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_ow_dispatchEventObjectState_8119D54);
    LR = return_address;
    return R0;
}

/*
 * ow_dispatchEventObjectState_8119D54(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9,
 * r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ow_dispatchEventObjectState_8119D54(void) {
    R0 = ow_dispatchEventObjectState_8119D54_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── ow_initEventObjectSprite_8119D74 ── */
/*
 * ow_initEventObjectSprite_8119D74: Proposed name: ow_initEventObjectSprite_8119D74. Initialises the sprite and
 * display state of an overworld event object, sets its state to 4, then calls the per-frame update once.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08119D74-08119DE8 THUMB, bn6f asm32.s:25924). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_initEventObjectSprite_8119D74_typed) */
static Next L_ow_initEventObjectSprite_8119D74(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR;
L_08119D74:;
    /* 08119D74: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08119D76: mov r4, #0xa3 */
    r4 = 0xA3;
    /* 08119D78: strb r4, [r5] */
    ST8(r5, r4);
    /* 08119D7A: mov r0, #0x2d */
    r0 = 0x2D;
    /* 08119D7C: ldr r1, off_8119DC0 // =unk_201D774 */
    r1 = A_unk_201D774;
    /* 08119D7E: ldrb r2, [r5,#4] */
    r2 = LD8(r5 + 4);
    /* 08119D80: tst r2, r2 */
    if ((r2 & r2) == 0) {
        goto L_08119D86;
    }
    /* 08119D82: beq loc_8119D86 */
    /* 08119D84: ldr r1, off_8119DC4 // =unk_2024A00 */
    r1 = A_unk_2024A00;
L_08119D86:;
    /* 08119D86: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x8119D8A | 1u;
        CALL_LEAF(initGuiSprite_8002770, 0x8119D8A);
        SYNC_CHECK(0x8119D8A, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x8119D8A);
    }
    /* 08119D8A: mov r0, #0 */
    r0 = 0;
    /* 08119D8C: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119D90 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x8119D90);
        SYNC_CHECK(0x8119D90, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x8119D90);
    }
    /* 08119D90: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x8119D94 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x8119D94);
        SYNC_CHECK(0x8119D94, R4, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x8119D94);
    }
    /* 08119D94: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R4, R5) LR = (u32)0x8119D98 | 1u;
        CALL_LEAF(sprite_noShadow, 0x8119D98);
        SYNC_CHECK(0x8119D98, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x8119D98);
    }
    /* 08119D98: ldr r0, byte_8119DC8 // =0x0 */
    r0 = 0;
    /* 08119D9A: bl object_writeSubstructField30_8002FEC */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119D9E | 1u;
        CALL_LEAF(object_writeSubstructField30_8002FEC, 0x8119D9E);
        SYNC_CHECK(0x8119D9E, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x8119D9E);
    }
    /* 08119D9E: mov r0, #2 */
    r0 = 2;
    /* 08119DA0: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x8119DA4 | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x8119DA4);
        SYNC_CHECK(0x8119DA4, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x8119DA4);
    }
    /* 08119DA4: ldr r0, dword_8119DBC // =0x20 */
    r0 = 0x20;
    /* 08119DA6: bl slotList_storeHalfwordAndClearField_800306C */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119DAA | 1u;
        CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x8119DAA);
        SYNC_CHECK(0x8119DAA, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x8119DAA);
    }
    /* 08119DAA: mov r0, #3 */
    r0 = 3;
    /* 08119DAC: bl sprite_setSubRecordFieldA_8003060 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119DB0 | 1u;
        CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x8119DB0);
        SYNC_CHECK(0x8119DB0, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x8119DB0);
    }
    /* 08119DB0: mov r0, #4 */
    r0 = 4;
    /* 08119DB2: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 08119DB4: bl ow_updateEventObjectSprite */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x8119DB8 | 1u;
        CALL_LEAF(ow_updateEventObjectSprite, 0x8119DB8);
        SYNC_CHECK(0x8119DB8, R4, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x8119DB8);
    }
    /* 08119DB8: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ow_initEventObjectSprite_8119D74_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_ow_initEventObjectSprite_8119D74);
    LR = return_address;
    return R0;
}

/*
 * ow_initEventObjectSprite_8119D74(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next ow_initEventObjectSprite_8119D74(void) {
    R0 = ow_initEventObjectSprite_8119D74_typed(R5);
    return DONE;
}

/* ── ow_updateEventObjectSprite ── */
/*
 * ow_updateEventObjectSprite: Per-frame update for overworld event object at entry 0 of eStructArr2008450:
 * repositions it from struct+0x2C/+0x2E via sprite_setCoordinates, sets bit 0x80 on the status byte kept only
 * when EVENT_1720 or EVENT_1723 is set (otherwise stores 1 to hide it), sets sprite alpha from mosaic params,
 * runs obj_getSpriteFlag10AndRenderInfoHigh_8002F3E and the loc_8002F02 render-info helper, then calls
 * sprite_update.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08119DE8-08119E38 THUMB, bn6f asm32.s:25970). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_updateEventObjectSprite_typed) */
static Next L_ow_updateEventObjectSprite(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08119DE8:;
    /* 08119DE8: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08119DEA: mov r0, #0 */
    r0 = 0;
    /* 08119DEC: bl getStructFrom2008450 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119DF0 | 1u;
        CALL_LEAF(getStructFrom2008450, 0x8119DF0);
        SYNC_CHECK(0x8119DF0, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8119DF0);
    }
    /* 08119DF0: mov r6, r1 */
    r6 = r1;
    /* 08119DF2: add r1, #0x20 */
    r1 = r1 + 0x20;
    /* 08119DF4: ldrh r0, [r1,#0xc] */
    r0 = LD16(r1 + 0xC);
    /* 08119DF6: ldrh r1, [r1,#0xe] */
    r1 = LD16(r1 + 0xE);
    /* 08119DF8: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119DFC | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x8119DFC);
        SYNC_CHECK(0x8119DFC, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8119DFC);
    }
    /* 08119DFC: ldrb r4, [r6] */
    r4 = LD8(r6);
    /* 08119DFE: mov r1, #0x80 */
    r1 = 0x80;
    /* 08119E00: orr r4, r1 */
    r4 = r4 | r1;
    /* 08119E02: movflag EVENT_1720 */
    r0 = 0x17;
    /* 08119E04: movs r1, #32 */
    r1 = 0x20;
    /* 08119E06: bl TestEventFlagFromImmediate // (flag: u16) -> !zf */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E0A | 1u;
        CALL_DIRECT(TestEventFlagFromImmediate);
        SYNC_CHECK(0x8119E0A, R4, R5, R6, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x8119E0A);
    }
    /* 08119E0A: bne loc_8119E1A */
    if (COND_NE) {
        goto L_08119E1A;
    }
    /* 08119E0C: b loc_8119E18 */
    goto L_08119E18;
L_08119E18:;
    /* 08119E18: mov r4, #1 */
    r4 = 1;
L_08119E1A:;
    /* 08119E1A: strb r4, [r5] */
    ST8(r5, r4);
    /* 08119E1C: mov r0, r6 */
    r0 = r6;
    /* 08119E1E: bl sprite_getMosaicScalingParameters */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E22 | 1u;
        CALL_LEAF(sprite_getMosaicScalingParameters, 0x8119E22);
        SYNC_CHECK(0x8119E22, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8119E22);
    }
    /* 08119E22: bl sprite_setAlpha */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E26 | 1u;
        CALL_LEAF(sprite_setAlpha, 0x8119E26);
        SYNC_CHECK(0x8119E26, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8119E26);
    }
    /* 08119E26: mov r0, r6 */
    r0 = r6;
    /* 08119E28: bl obj_getSpriteFlag10AndRenderInfoHigh_8002F3E */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E2C | 1u;
        CALL_LEAF(obj_getSpriteFlag10AndRenderInfoHigh_8002F3E, 0x8119E2C);
        SYNC_CHECK(0x8119E2C, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8119E2C);
    }
    /* 08119E2C: bl loc_8002F02 */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E30 | 1u;
        CALL_DIRECT(loc_8002F02);
        SYNC_CHECK(0x8119E30, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8119E30);
    }
    /* 08119E30: bl sprite_update */
    {
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x8119E34 | 1u;
        CALL_LEAF(sprite_update, 0x8119E34);
        SYNC_CHECK(0x8119E34, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8119E34);
    }
    /* 08119E34: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ow_updateEventObjectSprite_typed(u32 pointer_receiving) {
    R5 = pointer_receiving;
    u32 return_address = LR;
    run(L_ow_updateEventObjectSprite);
    LR = return_address;
    return R0;
}

/*
 * ow_updateEventObjectSprite(r5 = pointer_receiving) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ow_updateEventObjectSprite(void) {
    R0 = ow_updateEventObjectSprite_typed(R5);
    return DONE;
}

/* ── sprite_resetScaleToUnscalable_8119E38 ── */
/*
 * sprite_resetScaleToUnscalable_8119E38: Proposed name: sprite_resetScaleToUnscalable_8119E38. Wrapper that
 * tail-calls sprite_clearScaleCounterAndMakeUnscalable_804668A, making a sprite unscalable by clearing its
 * scale counter.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08119E38-08119E40 THUMB, bn6f asm32.s:26007). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_resetScaleToUnscalable_8119E38_typed) */
static Next L_sprite_resetScaleToUnscalable_8119E38(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_08119E38:;
    /* 08119E38: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08119E3A: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x8119E3E | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x8119E3E);
        lr = LR;
        RET_ASSERT(0x8119E3E);
    }
    /* 08119E3E: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sprite_resetScaleToUnscalable_8119E38_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_resetScaleToUnscalable_8119E38);
    LR = return_address;
    return R0;
}

/*
 * sprite_resetScaleToUnscalable_8119E38(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sprite_resetScaleToUnscalable_8119E38(void) {
    R0 = sprite_resetScaleToUnscalable_8119E38_typed(R5);
    return DONE;
}

/* ── entity_RunStateHandler_8119E40 ── */
void setup_object_sprite_sub_8119E60(S2008450 *obj);
void object_run_type_update_then_sprite(S2008450 *object);
void reset_scale_to_unscalable(S2008450 *sprite);

/* CurState is a byte offset into the handler table, so the states step by 4. */
enum { STATE_INIT_SPRITE = 0, STATE_UPDATE = 4, STATE_RESET_SCALE = 8 };

/* Runs the handler for the entity's current state. */
static void entity_run_state_handler(S2008450 *entity) {
    switch (entity->CurState) {
    case STATE_INIT_SPRITE:
        setup_object_sprite_sub_8119E60(entity);
        break;
    case STATE_UPDATE:
        object_run_type_update_then_sprite(entity);
        break;
    case STATE_RESET_SCALE:
        reset_scale_to_unscalable(entity);
        break;
    default:
        /* no such state in the handler table */
        break;
    }
}

/* entity_RunStateHandler_8119E40: 08119E40-08119E60 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r2 r3 r5 r10 r11
 *   clobbers: nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr */
Next entity_RunStateHandler_8119E40(void) {
    entity_run_state_handler(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── entity_initSpriteForState_8119E60 ── */
void clear_object_tiles(S2008450 *object);
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
void object_run_type_update_then_sprite(S2008450 *object);

enum {
    OBJECT_FLAGS_VARIANT_1 = 0x23, /* object flags of variant 1 */
    OBJECT_FLAGS_OTHER = 0x83,     /* object flags of every other variant */
    GUI_SPRITE_BYTE3 = 0x84,       /* byte 3 of a newly set up GUI sprite */
    RUNTIME_FIELD_UNSET = 0xFF     /* starting value of runtime fields that hold nothing yet */
};

/* Sets up one battle object's sprite from its variant (Param1) and layout (Param2) bytes.
 * Variant 0 also clears the object's VRAM tile blocks first. The object's type update runs last. */
void setup_object_sprite_sub_8119E60(S2008450 *obj) {
    u32 variant = obj->Param1;
    u32 layout = obj->Param2;
    ObjectHeader *header = (ObjectHeader *)obj;
    u32 flags;
    u32 spriteId;
    u32 animId;
    u32 fallbackSprite;
    u32 slotValue;

    if (variant == 1) {
        flags = OBJECT_FLAGS_VARIANT_1;
    } else {
        flags = OBJECT_FLAGS_OTHER;
    }
    obj->Flags = flags;

    if (variant == 0) {
        clear_object_tiles(obj);
    }

    /* Base sprite and its graphics. */
    spriteId = dword_8119FC8[variant];
    fallbackSprite = off_8119FF8[layout][variant];
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, (uintptr_t)obj, GUI_SPRITE_BYTE3);

    animId = dword_811A01C[variant];
    set_sprite_animation_sprite_setAnimation(header, animId);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(0, header);

    /* Priority, slot list entry and palette settings from the layout tables. */
    set_sprite_priority_sprite_setPriority_8002E14(dword_811A024[layout << 2], header);

    slotValue = ((const u32 *)off_8119FD0[layout])[variant];
    slot_store_halfword_and_clear_field(slotValue, obj);

    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(off_811A010[layout][variant], header,
                                                                     (uintptr_t)obj);

    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, off_811A02C[layout][variant]);

    /* Mark the object initialized and reset its runtime fields. */
    obj->CurState = CUR_STATE_UPDATE;
    obj->Unk_10 = RUNTIME_FIELD_UNSET;
    obj->AnimationLoaded = RUNTIME_FIELD_UNSET;
    obj->Radius = RUNTIME_FIELD_UNSET;

    object_run_type_update_then_sprite(obj);
}

/* entity_initSpriteForState_8119E60(r5 = object) -> r2 r3 r5 r10 r11 (left by the final callee) */
Next entity_initSpriteForState_8119E60(void) {
    setup_object_sprite_sub_8119E60(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── menu_drawChipDescription ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MenuTableEntry read_state_table_entry(void);
typedef struct {
    u32 second_byte;
    u32 third_byte;
} call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription;
/* generated wrapper: menu_getTableEntryForStateIndex_811A268 calls its typed function read_state_table_entry directly (C values, no guest registers) */
static inline call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription
call_menu_getTableEntryForStateIndex_811A268_menu_drawChipDescription(void) {
    MenuTableEntry result = read_state_table_entry();
    return (call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription){result.second_byte,
                                                                                          result.third_byte};
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_draw_chip_description_chipData *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_draw_chip_description_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

void clear_object_tiles(S2008450 *object);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    CLEAR_ENTRY_FIRST_CHIP = 0x140, /* chip index that the clear entries are counted from */
    CLEAR_ENTRIES_PER_CHIP = 5,
    LAST_CHIP_OF_FIRST_SCRIPT = 0xFF, /* higher chips are described by the second script */
    DESC_WIDTH = 9,
    CLEAR_LINES = 5,
    DESC_LINES = 4,
};

/* Object tile numbers of the description area; layout as this function uses it. */
typedef struct {
    u32 clear_tile;
    u32 unk_04;
    u32 text_tile;
} ChipDescTiles;

/* Draw the selected chip's description in the chip-info menu.
 * Blanks the object's tiles instead when there is no chip, the menu table entry
 * rejects it, or the chip has no description pointer. */
void draw_chip_description(S2008450 *menu, u16 *clear_script, u16 *first_desc_script, u16 *second_desc_script) {
    u32 chip = menu->ChipIndex;
    bool show_empty = false;

    if (chip == 0) {
        show_empty = true;
    } else {
        call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription entry =
            call_menu_getTableEntryForStateIndex_811A268_menu_drawChipDescription();
        if (entry.third_byte == 0 && entry.second_byte != 0) {
            show_empty = true;
        } else {
            Rec_draw_chip_description_chipData *chip_data = call_getChip8021DA8(chip);
            if (chip_data->unk_24 == 0) {
                show_empty = true;
            }
        }
    }

    if (show_empty) {
        clear_object_tiles(menu);
        return;
    }

    /* Clear the chip description tile area */
    {
        u32 entry_index = (menu->ChipIndex - CLEAR_ENTRY_FIRST_CHIP) * CLEAR_ENTRIES_PER_CHIP + menu->Animation;
        u32 work_buffer = off_8119FF0[menu->Param2];
        const ChipDescTiles *tiles = (const ChipDescTiles *)off_8119FD0[menu->Param2];
        u32 vram_dest = (tiles->clear_tile << 5) + A_vObjectTiles;

        render_text_entry(clear_script, entry_index, work_buffer, vram_dest, DESC_WIDTH, CLEAR_LINES, A_dword_86B7AE0,
                          0);
    }

    /* Render the description text */
    {
        u32 text_chip = menu->ChipIndex;
        u16 *script = (text_chip > LAST_CHIP_OF_FIRST_SCRIPT) ? second_desc_script : first_desc_script;
        u32 work_buffer = off_8119FE8[menu->Param2];
        const ChipDescTiles *tiles = (const ChipDescTiles *)off_8119FD0[menu->Param2];
        u32 vram_dest = (tiles->text_tile << 5) + A_vObjectTiles;

        render_text_entry(script, text_chip & 0xFF, work_buffer, vram_dest, DESC_WIDTH, DESC_LINES,
                          A_textFontGlyphTiles_86A5D60, 0);
    }
}

/* menu_drawChipDescription(r5 = menu struct, r10) -> r5, r10, r11; r4-r7 preserved */
Next menu_drawChipDescription(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    draw_chip_description(G(S2008450, R5), G(u16, A_chipDescClearTileBuffer), G(u16, A_TextScriptChipDescriptions0),
                          G(u16, A_TextScriptChipDesc1));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_clearVramTileBlocks_8119F88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_sub_8119F88(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

enum { FIRST_TILE_BLOCK_BYTES = 0xA00, SECOND_TILE_BLOCK_BYTES = 0x780 };

/* The tile block record of this object: its Param2 selects the entry of the table at off_8119FD0. */
static ObjectTileBlocks *object_tile_blocks_sub_8119F88(S2008450 *object) {

    return off_8119FD0[object->Param2];
}

/* Address of a tile in object VRAM (32 bytes per tile). */
static u32 object_tile_address_sub_8119F88(u32 tile) {
    return (tile << 5) + A_vObjectTiles;
}

/* Zero the object's two tile blocks in object VRAM. The second block is looked up after the first clear. */
void clear_object_tiles(S2008450 *object) {
    u32 first_block = object_tile_address_sub_8119F88(object_tile_blocks_sub_8119F88(object)->FirstTile);
    call_ZeroFillByEightWords_sub_8119F88(first_block, FIRST_TILE_BLOCK_BYTES);

    u32 second_block = object_tile_address_sub_8119F88(object_tile_blocks_sub_8119F88(object)->SecondTile);
    call_ZeroFillByEightWords_sub_8119F88(second_block, SECOND_TILE_BLOCK_BYTES);
}

/* object_clearVramTileBlocks_8119F88(r5 = object, r0 preserved) -> no results */
Next object_clearVramTileBlocks_8119F88(void) {
    clear_object_tiles(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_runTypeUpdateThenSpriteUpdate_811A0A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5;
    bool z, n, c, v;
} call_sprite_update_result_object_runTypeUpdateThenSpriteUpdate_811A0A4;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_runTypeUpdateThenSpriteUpdate_811A0A4
call_sprite_update_object_runTypeUpdateThenSpriteUpdate_811A0A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_runTypeUpdateThenSpriteUpdate_811A0A4){
        R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Byte at +4 of the object selects one of four update handlers in the table at off_811A0BC.
 * Entry 0 and entry 3 are the same handler. */
#define OBJECT_TYPE_OFFSET        4
#define OBJECT_TYPE_HANDLER_TABLE off_811A0BC

/* register form: the handler takes the object pointer in r5 and is reached through its
 * code address (mov lr, pc; bx rN), so r5 is set here and read back afterwards. The handler
 * may change r5, and the sprite update that follows uses the value it leaves there.
 * Returns r5 as the handler left it. */
static u32 run_type_handler(u32 handler, u32 object) {
    R5 = object;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Runs the handler for the object's type, then the shared sprite update. */
void object_run_type_update_then_sprite(S2008450 *object) {
    u32 type_index = object->Param1;
    u32 handler = OBJECT_TYPE_HANDLER_TABLE[type_index];
    u32 object_after_handler = run_type_handler(handler, (uintptr_t)object);

    call_sprite_update_object_runTypeUpdateThenSpriteUpdate_811A0A4(object_after_handler);
}

/* object_runTypeUpdateThenSpriteUpdate_811A0A4: 0811A0A4-0811A0CC THUMB
 * inputs: r5 r10 lr; outputs: r2 r3 r5 r10 r11
 * The outputs written by sprite_update are left in place by its wrapper call. */
Next object_runTypeUpdateThenSpriteUpdate_811A0A4(void) {
    object_run_type_update_then_sprite(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── stateObj_dispatchByStateByte_811A0CC ── */
/* Jump table base at 0x0811A0E0; entries are 4-byte-aligned, so the state byte
 * at object offset 9 is pre-multiplied (0, 4, 8, 12, 16). */

/* register form: dispatches to the handler chosen by the state byte at obj+9.
 * The target is one of five game functions selected at runtime from a jump table;
 * none has a typed C interface. All registers and flags pass through to/from the
 * callee unchanged. */
static void dispatch_state_handler(S2008450 *obj) {
    switch (LD8((u32)(uintptr_t)obj + 9)) {
    case 0:
        GUEST_CALL(stateObj_cachePendingStateIfChanged_811A0F4);
        break;
    case 4:
        GUEST_CALL(battle_initScalableSpriteObject_811A11C);
        break;
    case 8:
        GUEST_CALL(npc_ClearBusyFlagAndResetState_811A138);
        break;
    case 12:
        GUEST_CALL(stateObj_advanceToState0x10_811A148);
        break;
    case 16:
        GUEST_CALL(sprite_scaleShrinkStep_811A160);
        break;
    }
}

/* stateObj_dispatchByStateByte_811A0CC(r5 = state-object ptr) -> everything the chosen handler returns */
Next stateObj_dispatchByStateByte_811A0CC(void) {
    dispatch_state_handler(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── stateObj_cachePendingStateIfChanged_811A0F4 ── */
/* Value written to the state byte (+0x09) after the cache is refreshed, so the
 * state machine notices the change and reprocesses the object. */
enum { STATE_CACHE_CHANGED = 4 };

/* Caches the object's pending state: when the pending id (+0x18) differs from the
 * cached id (+0x1A), or the pending halfword (+0x0E) differs from +0x10, or the pending
 * byte (+0x0C) differs from +0x0D, copy all three into their cached fields and set the
 * byte at +0x09 to STATE_CACHE_CHANGED. Nothing is written when the cache already matches. */
static void update_cached_state(Rec_update_cached_state_obj *obj) {
    u16 pending_hw = obj->unk_0E;
    u8 pending_b = obj->unk_0C;
    u16 pending_id = obj->unk_18;
    u16 cached_id = obj->unk_1A;

    if (pending_id == cached_id && pending_hw == obj->unk_10 && pending_b == obj->unk_0D) {
        return;
    }

    obj->unk_1A = pending_id;
    obj->unk_10 = pending_hw;
    obj->unk_0D = pending_b;
    obj->unk_09 = STATE_CACHE_CHANGED;
}

/* stateObj_cachePendingStateIfChanged_811A0F4(object in R5) -> R5 unchanged; R0, R1, R3 and the flags are clobbered */
Next stateObj_cachePendingStateIfChanged_811A0F4(void) {
    update_cached_state(G(Rec_update_cached_state_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initScalableSpriteObject_811A11C ── */
void sprite_make_scalable(ObjectHeader *obj, u32 obj_addr);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);

enum {
    INITIAL_SCALE_X = 0x90, /* also kept in the object's Scale byte */
    INITIAL_SCALE_Y = 0x40,
    /* this object's action after setup; not a BattleObject, so CUR_ACTION_DELAY_WAIT is not used */
    ACTION_AFTER_SPRITE_SETUP = 8
};

/* Set up a battle object's scalable sprite: record the starting scale, make the
 * sprite scalable, apply the X/Y scale parameters and set the object's action.
 * Returns the object. */
static S2008450 *battle_initScalableSpriteObject(S2008450 *object) {
    object->Scale = INITIAL_SCALE_X;
    sprite_make_scalable((ObjectHeader *)object, (uintptr_t)object);
    apply_scale_parameters(0, INITIAL_SCALE_X, INITIAL_SCALE_Y, (ObjectHeader *)object);
    object->CurAction = ACTION_AFTER_SPRITE_SETUP;
    return object;
}

/* battle_initScalableSpriteObject_811A11C(r5 = object) -> r5 */
Next battle_initScalableSpriteObject_811A11C(void) {
    R5 = (u32)(uintptr_t)battle_initScalableSpriteObject(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── npc_ClearBusyFlagAndResetState_811A138 ── */
/* Busy flag in the NPC object's flags byte (bit 1). */
#define NPC_FLAG_BUSY   0x02
#define NPC_STATE_RESET 0x0C

/* Clear the busy flag and reset the NPC's state byte (CurAction), which restarts its state timer.
 * Nothing is returned: callers do not read any scratch values left by this work. */
static void npc_clear_busy_and_reset_state(BattleObject *npc) {
    npc->Flags &= ~NPC_FLAG_BUSY;
    npc->CurAction = NPC_STATE_RESET;
}

/* npc_ClearBusyFlagAndResetState_811A138(r5 = npc) -> (none); returns via lr */
Next npc_ClearBusyFlagAndResetState_811A138(void) {
    npc_clear_busy_and_reset_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── stateObj_advanceToState0x10_811A148 ── */
void draw_chip_description(S2008450 *menu, u16 *clear_script, u16 *first_desc_script, u16 *second_desc_script);

typedef struct {
    ObjectHeader *sprite;
} call_sprite_scaleShrinkStep_811A160_result;
ObjectHeader *sprite_scaleShrinkStep(S2008450 *sprite);
/* generated wrapper: sprite_scaleShrinkStep_811A160 calls its typed function sprite_scaleShrinkStep directly (C values, no guest registers) */
static inline call_sprite_scaleShrinkStep_811A160_result call_sprite_scaleShrinkStep_811A160(S2008450 *r5) {
    ObjectHeader *result = sprite_scaleShrinkStep(r5);
    return (call_sprite_scaleShrinkStep_811A160_result){result};
}

/* The shared state-0x10 names belong to battle and overworld NPC objects, not to this menu object. */
enum { STATE_SHRINK_STEP = 0x10 };

/* Advance the state object to the shrink-step state and step it once.
 * If its first parameter byte is zero, the chip description is drawn first. */
static void stateObj_advanceToState0x10(S2008450 *obj, u16 *clear_script, u16 *first_desc_script,
                                        u16 *second_desc_script) {
    if (obj->Param1 == 0) {
        draw_chip_description(obj, clear_script, first_desc_script, second_desc_script);
    }

    obj->CurAction = STATE_SHRINK_STEP;
    call_sprite_scaleShrinkStep_811A160(obj);
}

/* stateObj_advanceToState0x10_811A148: r5 = state object, kept across the call. */
Next stateObj_advanceToState0x10_811A148(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    stateObj_advanceToState0x10(G(S2008450, R5), G(u16, A_chipDescClearTileBuffer),
                                G(u16, A_TextScriptChipDescriptions0), G(u16, A_TextScriptChipDesc1));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_scaleShrinkStep_811A160 ── */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);

enum {
    SHRINK_SCALE_STEP = 0x20,   /* scale lost per call */
    SHRINK_SCALE_END = 0x40,    /* the shrink ends at or below this; also the second scale value while it runs */
    SHRINK_SCALE_RESTART = 0xC0 /* scale left in the object when the shrink ends */
};

/* Shrink step of a sprite's scale-out animation. Makes the object visible,
 * lowers its scale by one step, and applies it while it stays above the end
 * value. Once it reaches the end value, it resets the scale and the current
 * action, and makes the sprite unscalable. Returns the sprite pointer. */
ObjectHeader *sprite_scaleShrinkStep(S2008450 *sprite) {
    ObjectHeader *object = (ObjectHeader *)sprite;
    s32 scale;

    sprite->Flags |= OBJECT_FLAG_VISIBLE;
    scale = sprite->Scale - SHRINK_SCALE_STEP;
    sprite->Scale = scale;

    if (scale > SHRINK_SCALE_END) {
        apply_scale_parameters(0, scale, SHRINK_SCALE_END, object);
    } else {
        sprite->Scale = SHRINK_SCALE_RESTART;
        sprite->CurAction = 0;
        /* the pass-through value only comes back in a result that is not used */
        sprite_makeUnscalable_body(object, 0);
    }
    return object;
}

/* sprite_scaleShrinkStep_811A160: r5 = sprite -> r5 */
Next sprite_scaleShrinkStep_811A160(void) {
    R5 = (u32)(uintptr_t)sprite_scaleShrinkStep(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_runUpdateDispatch_811A190 ── */
/* object_runUpdateDispatch_811A190: 0811A190-0811A1B0 THUMB
 *
 * Per-frame update of a submenu object: runs the handler selected by the
 * object's CurAction byte, then the two shared sprite attribute updates on
 * the same object. Returns the object as the last update hands it back.
 */

void update_chip_preview_sprite(S2008450 *menu, ObjectHeader *sprite);
void update_sprite_flags_from_menu_state(ObjectHeader *header);
ObjectHeader *update_sprite_state_bits(ObjectHeader *sprite);

/* Byte offsets into the handler table (off_811A1AC). */
enum { HANDLER_CHIP_PREVIEW = 0 };

static ObjectHeader *object_runUpdateDispatch(S2008450 *menu) {
    /* The same object, seen through its sprite header. */
    ObjectHeader *sprite = (ObjectHeader *)menu;

    switch (menu->CurAction) {
    case HANDLER_CHIP_PREVIEW:
        update_chip_preview_sprite(menu, sprite);
        break;
    default:
        /* past the end of the one-entry table: out of domain */
        break;
    }

    update_sprite_flags_from_menu_state(sprite);
    return update_sprite_state_bits(sprite);
}

Next object_runUpdateDispatch_811A190(void) {
    R5 = (u32)(uintptr_t)object_runUpdateDispatch(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_updateChipPreviewSprite_811A1B0 ── */
/* layout as this function uses it: the palette selector inside a chip data record */
typedef struct {
    u8 pad_00[7];
    u8 paletteIndex;
} ChipPreviewRecord;

enum {
    PREVIEW_HOLD_FLAG = 1 << 1 /* gate flag: keep the current preview while the cursor is unchanged */
};

CursorCompare compare_cursor_bytes(S2008450 *cursorBlock);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);

/*
 * Update the chip-preview sprite palette of a submenu line.
 *
 * Nothing happens when the cursor bytes match and the hold flag is set.
 * Otherwise the selected chip's palette is looked up, remapped through
 * byte_811A1E0 and applied to the sprite, and the current selection is
 * saved as the previous one.
 */
void update_chip_preview_sprite(S2008450 *menu, ObjectHeader *sprite) {
    CursorCompare cursor = compare_cursor_bytes(menu);

    if (cursor.paletteStep == cursor.frameCounter) {
        if ((*menu->FlagBytes & PREVIEW_HOLD_FLAG) != 0) {
            return;
        }
    }

    u16 chip_index = menu->ChipIndex;
    u8 cursor_byte = menu->Animation;

    ChipDataPtr chip = chip_data_ptr_getChip8021DA8(chip_index);
    const ChipPreviewRecord *record = (const ChipPreviewRecord *)chip.addr;
    set_sprite_palette(byte_811A1E0[record->paletteIndex], sprite);

    /* Remember what is shown now. */
    menu->Unk_10 = chip_index;
    menu->AnimationLoaded = cursor_byte;
}

Next submenu_updateChipPreviewSprite_811A1B0(void) {
    update_chip_preview_sprite(G(S2008450, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_noOp_811A1E8 ── */
/* object_noOp_811A1E8: "push {lr}; pop {pc}" is a bare return to the caller.
 * Nothing is computed and no register is written, so the typed part is empty. */
static void return_to_caller_only(void) {
}

/* Thin adapter: the original only returns, leaving every register as it was. */
Next object_noOp_811A1E8(void) {
    return_to_caller_only();
    RETURN_TO_CALLER();
}

/* ── sprite_resetScaleToUnscalable_811A1EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_resetScaleToUnscalable_811A1EC(
    S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Clear the sprite's scale counter and make it unscalable. Pure pass-through:
 * the callee's results (r0-r7 and flags) are left in place for the caller. */
void reset_scale_to_unscalable(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_resetScaleToUnscalable_811A1EC(sprite);
}

/* sprite_resetScaleToUnscalable_811A1EC(r5 = sprite) -> r0..r7, flags, lr as left by the callee */
Next sprite_resetScaleToUnscalable_811A1EC(void) {
    reset_scale_to_unscalable(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── setSlotFieldsFromStartTo3_811A1F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_set_slot_fields_from_start_to_3_entry *address;
    bool z;
} call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4
call_getStructFrom2008450_setSlotFieldsFromStartTo3_811A1F4(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4){
        G(Rec_set_slot_fields_from_start_to_3_entry, result.address), result.flagByte == 0};
}

enum { ENTITY_SLOT_COUNT = 4 };

/* Writes three fields into each entry of the slot table from start_index up to the last entity slot.
 * Entries whose in-use byte is zero are skipped.
 * The loop body runs at least once, even when start_index is already past the last slot. */
void set_slot_fields_from_start_to_3(u16 slot_id, u8 slot_kind, s32 start_index, u16 slot_flag) {
    s32 index = start_index;
    do {
        call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4 found =
            call_getStructFrom2008450_setSlotFieldsFromStartTo3_811A1F4(index);
        if (!found.z) {
            Rec_set_slot_fields_from_start_to_3_entry *entry = found.address;
            entry->unk_0E = slot_id;
            entry->unk_0C = slot_kind;
            entry->unk_18 = slot_flag;
        }
        index++;
    } while (index < ENTITY_SLOT_COUNT);
}

/* setSlotFieldsFromStartTo3_811A1F4(r0 = slot_id, r1 = slot_kind, r2 = start_index, r3 = slot_flag) */
Next setSlotFieldsFromStartTo3_811A1F4(void) {
    set_slot_fields_from_start_to_3((u16)R0, (u8)R1, (s32)R2, (u16)R3);
    RETURN_TO_CALLER();
}

/* ── sprite_moveSlotGroupXY_811A220 ── */
StructEntryLookup lookup_struct_entry(u32 index);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Number of consecutive sprite slots in one group. */
#define SPRITE_GROUP_SLOT_COUNT 4

/* Move every in-use slot of the group starting at first_slot to (x, y); empty slots are skipped. */
static void move_live_slots(u32 x, u32 y, u32 first_slot) {
    s32 slot = first_slot;
    s32 end = (s32)first_slot + SPRITE_GROUP_SLOT_COUNT;

    do {
        StructEntryLookup found = lookup_struct_entry(slot);
        if (found.flagByte != 0) {
            set_sprite_coordinates(x, y, found.address);
        }
        slot++;
    } while (slot < end);
}

/* sprite_moveSlotGroupXY_811A220(x, y, first slot) -> sprite sub-block of the last slot moved */
Next sprite_moveSlotGroupXY_811A220(void) {
    move_live_slots(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── submenu_compareCursorBytes_811A24C ── */
enum { CURSOR_COMPARE_SKIP_FIRST = 2, CURSOR_COMPARE_SKIP_LAST = 3 };

/* The two skip states leave the cursor comparison equal. */
CursorCompare compare_cursor_bytes(S2008450 *cursorBlock) {
    CursorCompare result;
    u32 mode = cursorBlock->Param2;

    if (mode == CURSOR_COMPARE_SKIP_FIRST || mode == CURSOR_COMPARE_SKIP_LAST) {
        result.paletteStep = mode;
        result.frameCounter = mode;
        return result;
    }

    result.paletteStep = sSubmenu.PaletteStep;
    result.frameCounter = sSubmenu.FrameCounter;
    return result;
}

/* submenu_compareCursorBytes_811A24C: r5 = cursor block -> nz */
Next submenu_compareCursorBytes_811A24C(void) {
    CursorCompare cmp = compare_cursor_bytes(G(S2008450, R5));
    SET_FLAGS_CMP(cmp.paletteStep, cmp.frameCounter);
    RETURN_TO_CALLER();
}

/* ── menu_getTableEntryForStateIndex_811A268 ── */
/* menu_getTableEntryForStateIndex_811A268 (0811A268): reads a 4-byte entry from the state table.
 * The entry's index in the table at dword_201FC20 is the sum of the halfwords at +0x40 and +0x3C
 * of the menu block. The block is sSubmenu when the byte at sSubmenu is 8, otherwise unk_2037780.
 * Returns the entry's first halfword, its byte at +2 and its byte at +3. */

enum {
    /* value of sSubmenu's first byte for which sSubmenu itself holds the state index */
    SUBMENU_STATE_OWN_INDEX = 8
};

/* The menu block that holds the state index: sSubmenu in its own-index state, else unk_2037780.
 * Both are viewed through the layout of the two index halfwords. */
static Rec_read_state_table_entry_block *state_table_block(void) {
    if (sSubmenu.idx_00 == SUBMENU_STATE_OWN_INDEX) {
        return (Rec_read_state_table_entry_block *)&sSubmenu;
    }
    return (Rec_read_state_table_entry_block *)&unk_2037780;
}

MenuTableEntry read_state_table_entry(void) {
    Rec_read_state_table_entry_block *block = state_table_block();
    u32 index = block->unk_40 + block->unk_3C;
    Rec_dword_201FC20 *entry = &dword_201FC20[index];

    MenuTableEntry result;
    result.first_half = entry->unk_00_u16;
    result.second_byte = entry->unk_02;
    result.third_byte = entry->unk_03;
    return result;
}

Next menu_getTableEntryForStateIndex_811A268(void) {
    MenuTableEntry entry = read_state_table_entry();
    R0 = entry.first_half;
    R1 = entry.second_byte;
    R2 = entry.third_byte;
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteUnk0x2cFromMenuState_811A29C ── */
SpriteScriptParam get_sprite_script_param(ObjectHeader *header);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
MenuTableEntry read_state_table_entry(void);

enum {
    FIRST_FLAGGED_ENTRY_ID = 0x140, /* table entry id that maps to byte_8124B1C[0] */
    PARAM_FLAG_BITS = 0x7E,         /* the flag bits of the script parameter set here */
    DEFAULT_PARAM_FLAGS = 0x3E,     /* flag bits used when the entry does not apply */
    TOP_PARAM_FLAG = 0x40,          /* flag bit cleared for a table byte of 0 */
    SHIFT_LIMIT = 32                /* a shift this large or larger leaves no bit */
};

/* Update the flag bits of the object's sprite script parameter from the menu state's table entry.
 * When the entry applies, all the flag bits are set except the one its byte_8124B1C byte selects
 * (counted down from the top flag); otherwise the default flags replace them. */
void update_sprite_flags_from_menu_state(ObjectHeader *header) {
    MenuTableEntry entry = read_state_table_entry();
    u32 entry_id = entry.first_half;

    if (entry_id != 0 && (entry.third_byte != 0 || entry.second_byte == 0)) {
        u32 flag_shift = byte_8124B1C[entry_id - FIRST_FLAGGED_ENTRY_ID];
        u32 cleared_flag = (flag_shift < SHIFT_LIMIT) ? ((u32)TOP_PARAM_FLAG >> flag_shift) : 0;
        u32 script_param = get_sprite_script_param(header).scriptParam | PARAM_FLAG_BITS;
        store_script_param(header, script_param & ~cleared_flag);
    } else {
        u32 script_param = get_sprite_script_param(header).scriptParam;
        store_script_param(header, (script_param & ~PARAM_FLAG_BITS) | DEFAULT_PARAM_FLAGS);
    }
}

Next object_updateSpriteUnk0x2cFromMenuState_811A29C(void) {
    update_sprite_flags_from_menu_state(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── menu_setStateSpriteAttrField_811A2EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MenuTableEntry read_state_table_entry(void);
typedef struct {
    u32 first_half;
    u32 second_byte;
    u32 third_byte;
} call_menu_getTableEntryForStateIndex_811A268_result;
/* generated wrapper: menu_getTableEntryForStateIndex_811A268 calls its typed function read_state_table_entry directly (C values, no guest registers) */
static inline call_menu_getTableEntryForStateIndex_811A268_result call_menu_getTableEntryForStateIndex_811A268(void) {
    MenuTableEntry result = read_state_table_entry();
    return (call_menu_getTableEntryForStateIndex_811A268_result){result.first_half, result.second_byte,
                                                                 result.third_byte};
}

SpriteScriptParam get_sprite_script_param(ObjectHeader *header);
/* generated wrapper: sprite_getUnk0x2c calls its typed function get_sprite_script_param directly (C values, no guest registers) */
static inline u32 call_sprite_getUnk0x2c(ObjectHeader *header) {
    return get_sprite_script_param(header).scriptParam;
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

#define SPRITE_STATE_FIELD_MASK  0x1FC0u
#define SPRITE_STATE_DEFAULT     0x0F80u
#define SPRITE_STATE_TOP_BIT     0x1000u
#define SPRITE_SCRIPT_PARAM_BITS 32u

/* Fill the sprite state field and clear the selected bit, or restore its default. */
ObjectHeader *update_sprite_state_bits(ObjectHeader *sprite) {
    call_menu_getTableEntryForStateIndex_811A268_result menu = call_menu_getTableEntryForStateIndex_811A268();
    u32 script_param;

    if (menu.first_half != 0 && (menu.third_byte != 0 || menu.second_byte == 0)) {
        /* Only the low byte of the shift count is used. */
        u32 shift = (menu.third_byte + 1) & 0xFF;
        u32 selected_bit = shift < SPRITE_SCRIPT_PARAM_BITS ? SPRITE_STATE_TOP_BIT >> shift : 0;

        script_param = call_sprite_getUnk0x2c(sprite);
        script_param = (script_param | SPRITE_STATE_FIELD_MASK) & ~selected_bit;
    } else {
        script_param = call_sprite_getUnk0x2c(sprite);
        script_param = (script_param & ~SPRITE_STATE_FIELD_MASK) | SPRITE_STATE_DEFAULT;
    }

    call_sprite_setUnk0x2c(script_param, sprite);
    return sprite;
}

/* menu_setStateSpriteAttrField_811A2EC: r5 = sprite -> r5 (unchanged). */
Next menu_setStateSpriteAttrField_811A2EC(void) {
    R5 = (u32)(uintptr_t)update_sprite_state_bits(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchGuiStateHandler_811A338 ── */
/*
 * sprite_dispatchGuiStateHandler_811A338: Proposed name: sprite_dispatchGuiStateHandler_811A338. Calls the GUI
 * sprite state handler selected by the byte at offset 8 of the object in r5. The byte value is used directly as
 * a byte offset into the handler table, so values 0, 4 and 8 pick the three entries.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811A338-0811A358 THUMB, bn6f asm32.s:26800). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_dispatchGuiStateHandler_811A338_typed) */
static Next L_sprite_dispatchGuiStateHandler_811A338(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811A338:;
    /* 0811A338: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811A33A: ldr r0, off_811A348 // =off_811A34C */
    r0 = A_off_811A34C;
    /* 0811A33C: ldrb r1, [r5,#8] */
    r1 = LD8(r5 + 8);
    /* 0811A33E: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811A340: mov lr, pc */
    lr = 0x811A344;
    /* 0811A342: bx r0 */
    {
        u32 x_ = r0;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x811A344, 0)) {
            RET_MISMATCH(0x811A344);
        }
    }
    /* 0811A344: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 sprite_dispatchGuiStateHandler_811A338_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9,
                                                        u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_sprite_dispatchGuiStateHandler_811A338);
    LR = return_address;
    return R0;
}

/*
 * sprite_dispatchGuiStateHandler_811A338(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_dispatchGuiStateHandler_811A338(void) {
    R0 = sprite_dispatchGuiStateHandler_811A338_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── sprite_initGuiSubEntryState_811A358 ── */
/*
 * sprite_initGuiSubEntryState_811A358: Proposed name: sprite_initGuiSubEntryState_811A358. Sets the object
 * state byte at offset 8 to 4, initialises its GUI sub entry, clears the bytes at offsets 0xC and 0xD, then
 * runs one palette cycle tick.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811A358-0811A370 THUMB, bn6f asm32.s:26820). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_initGuiSubEntryState_811A358_typed) */
static Next L_sprite_initGuiSubEntryState_811A358(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
L_0811A358:;
    /* 0811A358: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811A35A: mov r0, #4 */
    r0 = 4;
    /* 0811A35C: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811A35E: bl initGuiSprite_subEntry */
    {
        SYNC_SNAP(R5) LR = (u32)0x811A362 | 1u;
        CALL_LEAF(initGuiSprite_subEntry, 0x811A362);
        SYNC_CHECK(0x811A362, R5);
        lr = LR;
        RET_ASSERT(0x811A362);
    }
    /* 0811A362: mov r0, #0 */
    r0 = 0;
    /* 0811A364: strb r0, [r5,#0xc] */
    ST8(r5 + 0xC, r0);
    /* 0811A366: strb r0, [r5,#0xd] */
    ST8(r5 + 0xD, r0);
    /* 0811A368: bl sprite_cyclePaletteAnim */
    {
        SYNC_SNAP(R5) LR = (u32)0x811A36C | 1u;
        CALL_LEAF(sprite_cyclePaletteAnim, 0x811A36C);
        SYNC_CHECK(0x811A36C, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x811A36C);
    }
    /* 0811A36C: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sprite_initGuiSubEntryState_811A358_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_initGuiSubEntryState_811A358);
    LR = return_address;
    return R0;
}

/*
 * sprite_initGuiSubEntryState_811A358(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4
 * r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next sprite_initGuiSubEntryState_811A358(void) {
    R0 = sprite_initGuiSubEntryState_811A358_typed(R5);
    return DONE;
}

/* ── sprite_cyclePaletteAnim ── */
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Sprite palette cycle animation. The animation frame counter counts 0..4. When it
 * wraps, the palette step advances through 0..2 and that step's palette is applied.
 * The sprite is then updated on every call. */
enum { ANIM_FRAMES_PER_STEP = 5, ANIM_PALETTE_COUNT = 3 };

static SpriteUpdateResult sprite_advancePaletteAnim(S2008450 *sprite) {
    /* Step the frame counter. The comparison uses the unwrapped value, as the original does. */
    u32 frame = sprite->Animation + 1;
    sprite->Animation = frame;

    if (frame >= ANIM_FRAMES_PER_STEP) {
        /* Frame wrapped: restart the counter and move to the next palette step. */
        sprite->Animation = 0;

        u32 paletteStep = sprite->AnimationLoaded + 1;
        if (paletteStep >= ANIM_PALETTE_COUNT) {
            paletteStep = 0;
        }
        sprite->AnimationLoaded = paletteStep;

        /* Look up the palette ID for this step and apply it. */
        set_sprite_palette(dword_811A3A0[paletteStep], (ObjectHeader *)sprite);
    }

    return sprite_update_frame((ObjectHeader *)sprite);
}

/* sprite_cyclePaletteAnim: r5 = sprite. Returns through the caller's lr. */
Next sprite_cyclePaletteAnim(void) {
    SpriteUpdateResult update = sprite_advancePaletteAnim(G(S2008450, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_rebuildUnscalable ── */
/*
 * sprite_rebuildUnscalable: Tail-call wrapper that rebuilds the given sprite as unscalable via
 * sprite_clearScaleCounterAndMakeUnscalable_804668A, forwarding r0 unchanged.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811A3A4-0811A3AC THUMB, bn6f asm32.s:26872). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_rebuildUnscalable_typed) */
static Next L_sprite_rebuildUnscalable(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0811A3A4:;
    /* 0811A3A4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811A3A6: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x811A3AA | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811A3AA);
        lr = LR;
        RET_ASSERT(0x811A3AA);
    }
    /* 0811A3AA: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sprite_rebuildUnscalable_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_rebuildUnscalable);
    LR = return_address;
    return R0;
}

/*
 * sprite_rebuildUnscalable(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next sprite_rebuildUnscalable(void) {
    R0 = sprite_rebuildUnscalable_typed(R5);
    return DONE;
}

/* ── initGuiSprite_subEntry ── */
/*
 * initGuiSprite_subEntry: Initializes a fixed GUI sprite at unk_201D700 for the caller-supplied object: sets
 * object state byte 0x23, attaches the sprite via initGuiSprite_8002770, then sets animation 0 (plus
 * loadAnimationData), no shadow, palette 0, OAM priority 2, and via slotList_storeHalfwordAndClearField_800306C
 * writes 0 to dword_811A3E8, then sub-entry palette bank 8 and sub-record field A 3.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811A3AC-0811A414 THUMB, bn6f asm32.s:26882). Contract: inputs r5 lr; outputs r4 r5 r6.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is initGuiSprite_subEntry_typed) */
static Next L_initGuiSprite_subEntry(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR;
    /* 0811A3AC: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0811A3AE: mov r0, #0x23 */
    r0 = 0x23;
    /* 0811A3B0: strb r0, [r5] */
    ST8(r5, r0);
    /* 0811A3B2: mov r0, #0x28 */
    r0 = 0x28;
    /* 0811A3B4: ldr r1, off_811A3EC // =unk_201D700 */
    r1 = A_unk_201D700;
    /* 0811A3B6: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5) LR = (u32)0x811A3BA | 1u;
        CALL_LEAF(initGuiSprite_8002770, 0x811A3BA);
        SYNC_CHECK(0x811A3BA, R4, R5);
        lr = LR;
        RET_ASSERT(0x811A3BA);
    }
    /* 0811A3BA: mov r0, #0 */
    r0 = 0;
    /* 0811A3BC: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811A3C0 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x811A3C0);
        SYNC_CHECK(0x811A3C0, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811A3C0);
    }
    /* 0811A3C0: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x811A3C4 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x811A3C4);
        SYNC_CHECK(0x811A3C4, R4, R5);
        lr = LR;
        RET_ASSERT(0x811A3C4);
    }
    /* 0811A3C4: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x811A3C8 | 1u;
        CALL_LEAF(sprite_noShadow, 0x811A3C8);
        SYNC_CHECK(0x811A3C8, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811A3C8);
    }
    /* 0811A3C8: mov r0, #0 */
    r0 = 0;
    /* 0811A3CA: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811A3CE | 1u;
        CALL_LEAF(sprite_setPalette, 0x811A3CE);
        SYNC_CHECK(0x811A3CE, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811A3CE);
    }
    /* 0811A3CE: mov r0, #2 */
    r0 = 2;
    /* 0811A3D0: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811A3D4 | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x811A3D4);
        SYNC_CHECK(0x811A3D4, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811A3D4);
    }
    /* 0811A3D4: ldr r0, dword_811A3E8 // =0x0 */
    r0 = 0;
    /* 0811A3D6: bl slotList_storeHalfwordAndClearField_800306C */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811A3DA | 1u;
        CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811A3DA);
        SYNC_CHECK(0x811A3DA, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811A3DA);
    }
    /* 0811A3DA: mov r0, #8 */
    r0 = 8;
    /* 0811A3DC: bl sprite_setSubEntryPaletteBank_800304A */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811A3E0 | 1u;
        CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811A3E0);
        SYNC_CHECK(0x811A3E0, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811A3E0);
    }
    /* 0811A3E0: mov r0, #3 */
    r0 = 3;
    /* 0811A3E2: bl sprite_setSubRecordFieldA_8003060 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811A3E6 | 1u;
        CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811A3E6);
        SYNC_CHECK(0x811A3E6, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811A3E6);
    }
    /* 0811A3E6: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void initGuiSprite_subEntry_typed(u32 object_base_pointer) {
    R5 = object_base_pointer;
    u32 return_address = LR;
    run(L_initGuiSprite_subEntry);
    LR = return_address;
}

/*
 * initGuiSprite_subEntry(r5 = object_base_pointer) -> nothing. The other results its contract lists (r4 r5 r6)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next initGuiSprite_subEntry(void) {
    initGuiSprite_subEntry_typed(R5);
    return DONE;
}

/* ── battle_objDispatchStateHandler_811A414 ── */
/* battle_objDispatchStateHandler_811A414: run the per-frame state handler of a submenu
 * slot-icon object. The state byte is a byte offset into the handler table
 * (stored pre-multiplied by 4). */

u32 setup_submenu_sprite(S2008450 *entry_sprite);
void update_object_by_state_sub_811A4DC(u32 object);
void clear_sprite_scale_and_unscalable(ObjectHeader *scale_counter_addr);

enum {
    STATE_INIT_SPRITE_battle_objDispatchStateHandler_811A414 = 0,
    STATE_UPDATE_SPRITE = 4,
    STATE_CLEAR_SPRITE_SCALE = 8
};

/* Run the handler for the object's state. Returns the object address the
 * handler leaves for the caller: only sprite initialisation gives a new one. */
static u32 dispatch_object_state(S2008450 *icon, ObjectHeader *icon_addr) {
    switch (icon->CurState) {
    case STATE_INIT_SPRITE_battle_objDispatchStateHandler_811A414:
        return setup_submenu_sprite(icon);
    case STATE_UPDATE_SPRITE:
        update_object_by_state_sub_811A4DC((uintptr_t)icon_addr);
        break;
    case STATE_CLEAR_SPRITE_SCALE:
        clear_sprite_scale_and_unscalable(icon_addr);
        break;
    default:
        break; /* past the end of the handler table: not a valid state */
    }
    return (uintptr_t)icon_addr;
}

Next battle_objDispatchStateHandler_811A414(void) {
    R5 = dispatch_object_state(G(S2008450, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── submenuSlotIcon_initSprite_811A434 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline u32 call_initGuiSprite_8002770_sub_811A434(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
void sprite_setPositionByFlags(S2008450 *sprite);
void dispatch_submenu_input_action(u32 caller);
void update_object_by_state_sub_811A4DC(u32 object);

enum {
    SLOT_ICON_OBJECT_FLAGS = 0x23,  /* object header flags of a new slot icon */
    SLOT_ICON_SPRITE_ID = 0x24,     /* GUI sprite used when Param1 is zero */
    SLOT_ICON_ALT_SPRITE_ID = 0x23, /* GUI sprite used when Param1 is non-zero */
    SLOT_ICON_OAM_PRIORITY = 2,
    SLOT_ICON_SUB_RECORD_FIELD_A = 3, /* value for field +0xA of the sprite's sub-record */
    SLOT_ICON_STATE_AFTER_INIT = 4
};

/* Set up a slot-list icon sprite in the submenu. The object's Param1 selects the
 * sprite, its graphics buffer, palette and the value stored in its slot. The
 * submenu mode checks of the original pick the same address either way, so they
 * are dropped. Ends by running the object's state update.
 * Returns the object's address unchanged. */
u32 setup_submenu_sprite(S2008450 *sprite) {
    ObjectHeader *header = (ObjectHeader *)sprite;
    u32 sprite_id = SLOT_ICON_SPRITE_ID;
    u32 gfx_table = A_byte_20231A0;
    u8 animation;

    sprite->Flags = SLOT_ICON_OBJECT_FLAGS;

    if (sprite->Param1 != 0) {
        sprite_id = SLOT_ICON_ALT_SPRITE_ID;
        gfx_table = A_eGuiSprite2022AA0;
    }
    call_initGuiSprite_8002770_sub_811A434(sprite_id, gfx_table, (uintptr_t)sprite);

    animation = sprite->Param2;
    sprite->Animation = animation;
    set_sprite_animation_sprite_setAnimation(header, animation);

    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(0, header);
    set_sprite_priority_sprite_setPriority_8002E14(SLOT_ICON_OAM_PRIORITY, header);

    /* Table lookups re-read Param1, since the calls above may change it. */
    slot_store_halfword_and_clear_field(byte_811A4BC[sprite->Param1], sprite);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(off_811A4D8[sprite->Param1], header,
                                                                     (uintptr_t)sprite);

    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, SLOT_ICON_SUB_RECORD_FIELD_A);
    sprite_setPositionByFlags(sprite);

    if (sprite->Param1 != 0) {
        dispatch_submenu_input_action((uintptr_t)sprite);
    }

    sprite->CurState = SLOT_ICON_STATE_AFTER_INIT;
    update_object_by_state_sub_811A4DC((uintptr_t)sprite);

    return (uintptr_t)sprite;
}

/* submenuSlotIcon_initSprite_811A434(r5 = sprite object) -> r5 unchanged, r2 r3 r10 r11 from sub_811A4DC */
Next submenuSlotIcon_initSprite_811A434(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = setup_submenu_sprite(G(S2008450, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_811A4DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5;
    bool z, n, c, v;
} call_sprite_update_result_sub_811A4DC;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_811A4DC call_sprite_update_sub_811A4DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_811A4DC){
        R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Offset of the current-state byte in the object pointed to by r5. */
enum { STATE_OBJECT_CUR_STATE = 4 };

/* Call a state handler through its Thumb address. r0 and r1 hold the handler
 * address and table offset, as the original leaves them on entry to it. */
static void call_state_handler_sub_811A4DC(
    u32 handler, u32 table_offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler);
}

/* Run the object's handler for its current state (table off_811A4F4:
 * submenu_noOp_811A4FC, object_dispatchUpdate_811A500), then update its sprite. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void update_object_by_state_sub_811A4DC(u32 object) {
    /* the guest calls below take these registers from here */
    R5 = object;
    u32 table_offset = LD8(object + STATE_OBJECT_CUR_STATE) * 4;
    u32 handler = LD32(A_off_811A4F4 + table_offset);

    call_state_handler_sub_811A4DC(handler, table_offset);
    call_sprite_update_sub_811A4DC(object);
}

/* sub_811A4DC(r5 = object) */
Next sub_811A4DC(void) {
    /* every handler of the table puts r4-r7 back, as its callers rely on */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_object_by_state_sub_811A4DC(R5);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_noOp_811A4FC ── */
/* submenu_noOp_811A4FC: a bare return stub. The original pushes LR and pops it straight
 * into PC, so it does no work and returns to the caller with SP unchanged. */
static void return_to_caller_stub(void) {
    /* Nothing to do: the saved return address is passed through unchanged. */
}

/* submenu_noOp_811A4FC (inputs: lr, outputs: none) */
Next submenu_noOp_811A4FC(void) {
    return_to_caller_stub();
    RETURN_TO_CALLER();
}

/* ── object_dispatchUpdate_811A500 ── */
/* the handlers of off_811A514 (typed functions, called directly) */
u32 queue_sprite_oam_row(BattleObject *sprite);
void sprite_updatePositionAndClamp(BattleObject *sprite);
/* object_dispatchUpdate_811A500: dispatch to the update routine of the object in r5.
 *
 * The object's type byte (offset 7) indexes a small jump table at
 * off_811A514 (0 -> sprite_queueOamRow_811A51C, 1 -> sprite_updatePositionAndClamp_811A57C).
 * The original performs `mov lr, pc; bx r0`, so the selected handler runs
 * with every register intact and returns straight to our caller; its
 * r5/r10/r11 are therefore this function's outputs. */

/* Selectors of off_811A514 (a byte offset; the ROM words, in order: 0x0811a51d, 0x0811a57d). */
enum {
    RUN_SPRITE_QUEUE_OAM_ROW_811A51C = 0,
    RUN_SPRITE_UPDATE_POSITION_AND_CLAMP_811A57C = 4,
};

static u32 update_object_dispatchUpdate_811A500(Rec_sub_811A4DC_5 *object_ptr) {
    u32 index = LD8((u32)(uintptr_t)object_ptr + 7) << 2;
    switch (index) {
    case RUN_SPRITE_QUEUE_OAM_ROW_811A51C:
        return queue_sprite_oam_row((BattleObject *)object_ptr);
    case RUN_SPRITE_UPDATE_POSITION_AND_CLAMP_811A57C:
        sprite_updatePositionAndClamp((BattleObject *)object_ptr);
        return (u32)(uintptr_t)object_ptr;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2700b5f0) */
        return (u32)(uintptr_t)object_ptr;
    }
}

Next object_dispatchUpdate_811A500(void) {
    R5 = update_object_dispatchUpdate_811A500(G(Rec_sub_811A4DC_5, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamRow_811A51C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteCoords sprite_get_coordinates(BattleObject *sprite);
typedef struct {
    u32 value;
    u32 value2;
} call_sprite_getCoordinates_result_sub_811A51C;
/* generated wrapper: sprite_getCoordinates calls its typed function sprite_get_coordinates directly (C values, no guest registers) */
static inline call_sprite_getCoordinates_result_sub_811A51C call_sprite_getCoordinates_sub_811A51C(
    BattleObject *sprite) {
    SpriteCoords result = sprite_get_coordinates(sprite);
    return (call_sprite_getCoordinates_result_sub_811A51C){(u32)result.x, (u32)result.y};
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

enum {
    OAM_ROW_SLOTS = 8,               /* entries in one row */
    OAM_ROW_SLOT_WIDTH = 8,          /* pixels between neighbouring entries */
    OAM_ROW_ANCHOR_X = 0x20,         /* pixels from the sprite's position left to the first slot */
    OAM_ROW_ANCHOR_Y = 9,            /* pixels from the sprite's position up to the row */
    OAM_ROW_TILES_PER_SLOT = 2,      /* tile number step between neighbouring entries */
    OAM_ROW_SHAPE_VERTICAL = 0x8000, /* attribute 0 shape bit */
    OAM_ROW_PRIORITY_BITS = 0x800,   /* attribute 2 priority field */
    OAM_ROW_LAYER = 0,
    OAM_ROW_ORDER = 4 /* list position given to the OAM queue */
};

/* Queue up to eight OAM entries for one sprite, spaced 8 pixels apart in x,
 * skipping any slot that would start left of the screen edge. The sprite
 * pointer is returned unchanged. */
u32 queue_sprite_oam_row(BattleObject *sprite) {
    for (u32 slot = 0; slot < OAM_ROW_SLOTS; slot++) {
        call_sprite_getCoordinates_result_sub_811A51C pos = call_sprite_getCoordinates_sub_811A51C(sprite);

        /* Screen position: offset by the sprite's anchor and this slot's spacing. */
        u32 x = pos.value - OAM_ROW_ANCHOR_X + slot * OAM_ROW_SLOT_WIDTH;
        u32 y = pos.value2 - OAM_ROW_ANCHOR_Y;
        if ((s32)x < 0) {
            continue;
        }

        /* Attributes 0 and 1: y in the low half with the shape bit, x in the high half. */
        u32 attr01 = (x << 16) | y | OAM_ROW_SHAPE_VERTICAL;

        /* Attribute 2: tile word chosen by the sprite's table index,
         * plus the priority bits and a per-slot tile offset. */
        u32 table_index = sprite->Param3 << 2;
        u32 attr2 = byte_811A56C[table_index / sizeof(*byte_811A56C)] | OAM_ROW_PRIORITY_BITS;
        attr2 += slot * OAM_ROW_TILES_PER_SLOT;

        call_sprite_queueOamEntryThunk_802FE28(attr01, attr2, OAM_ROW_LAYER, OAM_ROW_ORDER);
    }
    return (uintptr_t)sprite;
}

/* sprite_queueOamRow_811A51C: r5 = sprite pointer. Returns r5 unchanged. */
Next sprite_queueOamRow_811A51C(void) {
    R5 = queue_sprite_oam_row(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_updatePositionAndClamp_811A57C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_add_coordinates(u32 dx, u32 dy, BattleObject *obj);
/* generated wrapper: sprite_addCoordinates calls its typed function sprite_add_coordinates directly (C values, no guest registers) */
static inline void call_sprite_addCoordinates(u32 dx, u32 dy, BattleObject *obj) {
    sprite_add_coordinates(dx, dy, obj);
}

SpriteCoords sprite_get_coordinates(BattleObject *sprite);
/* generated wrapper: sprite_getCoordinates calls its typed function sprite_get_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_getCoordinates(BattleObject *sprite) {
    SpriteCoords result = sprite_get_coordinates(sprite);
    return (u32)result.x;
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_updatePositionAndClamp_811A57C(u32 x, u32 y,
                                                                                    BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

u32 queue_sprite_oam_row(BattleObject *sprite);

enum {
    SPRITE_STEP_X = 0x10, /* added to the X position on each update */
    SPRITE_STOP_X = 0x3C  /* X position at which the sprite is held */
};

/* Advance the sprite's X position by one step and, once it reaches the stop position,
 * hold it there and take Y from the table entry selected by Param3. Param4 is cleared
 * on that snap. Finally queue the sprite's OAM row. */
void sprite_updatePositionAndClamp(BattleObject *sprite) {
    call_sprite_addCoordinates(SPRITE_STEP_X, 0, sprite);

    s32 x = call_sprite_getCoordinates(sprite);
    if (x >= SPRITE_STOP_X) {
        u32 y = byte_811A5AC[sprite->Param3];

        call_sprite_setCoordinates_sprite_updatePositionAndClamp_811A57C(SPRITE_STOP_X, y, sprite);
        sprite->Param4 = 0;
    }

    queue_sprite_oam_row(sprite);
}

Next sprite_updatePositionAndClamp_811A57C(void) {
    u32 object = R5;
    sprite_updatePositionAndClamp(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleAndUnscalable_811A5B4 ── */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);

/* Clear the sprite's scale counter and make the sprite unscalable. */
void clear_sprite_scale_and_unscalable(ObjectHeader *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable(scale_counter_addr);
}

/* sprite_clearScaleAndUnscalable_811A5B4(r5 = scale counter address); r5 is unchanged,
 * r2 and r3 stay as the callee leaves them. */
Next sprite_clearScaleAndUnscalable_811A5B4(void) {
    clear_sprite_scale_and_unscalable(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setPositionByFlags_811A5BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_setPositionByFlags_811A5BC(u32 x, u32 y, u32 sprite) {
    set_sprite_coordinates(x, y, G(BattleObject, sprite));
}

/* sprite_setPositionByFlags_811A5BC: 0811A5BC-0811A610 THUMB
 * Moves a sprite to an (x, y) pair taken from one of three position tables.
 * Param1 selects the first alternate table; if it is set, Param4 selects the
 * second. Param3 picks the pair within the table.
 * No result; calls sprite_setCoordinates(x, y, sprite). */

/* Picks the position table. Param4 is read only when Param1 is set. */
static SpritePosition *position_table_for(S2008450 *sprite) {
    if (sprite->Param1 == 0) {
        return dword_811A5FC;
    }
    if (sprite->Param4 == 0) {
        return byte_811A5EC;
    }
    return byte_811A600;
}

void sprite_setPositionByFlags(S2008450 *sprite) {
    SpritePosition *table = position_table_for(sprite);
    const SpritePosition *position = &table[sprite->Param3];
    s16 x = position->x;
    s16 y = position->y;
    call_sprite_setCoordinates_sprite_setPositionByFlags_811A5BC(x, y, (uintptr_t)((sprite)));
}

Next sprite_setPositionByFlags_811A5BC(void) {
    sprite_setPositionByFlags(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setEntityAnimation ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    ObjectHeader *address;
    u32 offset;
    bool z;
    bool v;
} call_getStructFrom2008450_result_sprite_setEntityAnimation;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setEntityAnimation
call_getStructFrom2008450_sprite_setEntityAnimation(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setEntityAnimation){
        ((ObjectHeader *)result.address), result.offset, result.flagByte == 0,
        ((~((u32)((u32)A_eStructArr2008450) ^ (u32)result.offset) &
          ((u32)((u32)A_eStructArr2008450) ^ ((u32)((u32)A_eStructArr2008450) + (u32)result.offset))) >>
         31) != 0};
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_setEntityAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sprite_setEntityAnimation(ObjectHeader *object) {
    return load_sprite_animation_data_sprite_loadAnimationData(object).sum;
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline bool call_sprite_noShadow_sprite_setEntityAnimation(ObjectHeader *object) {
    SpriteNoShadowResult result = set_sprite_no_shadow(object);
    return ((~((u32)result.spriteBlockOffset ^ (u32)(u32)(uintptr_t)object) &
             ((u32)result.spriteBlockOffset ^ ((u32)result.spriteBlockOffset + (u32)(u32)(uintptr_t)object))) >>
            31) != 0;
}

enum {
    ENTITY_FLAG_KEEP_ANIMATION = 0x08 /* an entity with this flag does not change animation */
};

/* Entry of the entity array, layout as this function uses it. */
typedef struct {
    u8 Flags;
    u8 pad_01[0xB];
    u8 Animation; /* index of the animation the entity is showing */
} EntityAnimationRecord;

/* sprite_setEntityAnimation (0811A610): switch an entity's animation when the entity
 * is present, not flagged to keep its animation, and not already on the requested one. */

static SetEntityAnimResult result_keep_v(bool overflow, u32 leftover) {
    u32 overflow_bit = overflow;
    SetEntityAnimResult out = {overflow_bit << 31, overflow_bit};
    return out;
}

SetEntityAnimResult set_entity_animation(u32 animation, u32 entity_index) {
    call_getStructFrom2008450_result_sprite_setEntityAnimation found =
        call_getStructFrom2008450_sprite_setEntityAnimation(entity_index);
    EntityAnimationRecord *entity;
    u32 current;

    /* No matching entity: keep the lookup's overflow flag and offset. */
    if (found.z) {
        return result_keep_v(found.v, found.offset);
    }

    entity = (EntityAnimationRecord *)found.address;
    if (entity->Flags & ENTITY_FLAG_KEEP_ANIMATION) {
        return result_keep_v(found.v, ENTITY_FLAG_KEEP_ANIMATION);
    }

    /* Already on this animation: the flags come from the comparison. */
    current = entity->Animation;
    if (animation == current) {
        SetEntityAnimResult unchanged = {animation, current};
        return unchanged;
    }

    /* Change the animation and reload its data. The shadow update's flags are the last ones set. */
    entity->Animation = animation;
    call_sprite_setAnimation_sprite_setEntityAnimation(animation, found.address);
    {
        u32 loaded = call_sprite_loadAnimationData_sprite_setEntityAnimation(found.address);
        bool overflow = call_sprite_noShadow_sprite_setEntityAnimation(found.address);
        return result_keep_v(overflow, loaded);
    }
}

Next sprite_setEntityAnimation(void) {
    u32 saved_r4 = R4; /* the original pops r4/r5 back to the caller's values */
    u32 saved_r5 = R5;
    SetEntityAnimResult res = set_entity_animation(R0, R1);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchInputAction_811A640 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r10, r11;
} call_submenu_showChapterBlurbEntry_result;
/* register form: generated wrapper: submenu_showChapterBlurbEntry has no typed C interface yet */
static inline call_submenu_showChapterBlurbEntry_result call_submenu_showChapterBlurbEntry(u32 r1) {
    R1 = r1;
    GUEST_CALL(submenu_showChapterBlurbEntry);
    return (call_submenu_showChapterBlurbEntry_result){R10, R11};
}

/* sSubmenu.jo_01 value that shows the chapter blurb instead of using the handler table */
#define SUBMENU_JO_CHAPTER_BLURB 0x1C

/* Run one handler from the dword_811A66C table. The handlers get their own address in r0,
 * the argument byte in r1 and &sSubmenu in r7. The dispatcher preserves r4-r7 around them. */
static void call_submenu_handler_submenu_dispatchInputAction_811A640(
    u32 handler, u32 arg) { /* register form: calls through a guest code address (noted by the tool) */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;

    R0 = handler;
    R1 = arg;
    R7 = A_sSubmenu;
    GUEST_CALL_ADDR(handler);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the current submenu's input action. `caller` is the object in r5; its byte at +6
 * is the argument passed to the action. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void dispatch_submenu_input_action_inner(u32 caller) {
    if (LD8(A_sSubmenu + 1) == SUBMENU_JO_CHAPTER_BLURB) { /* sSubmenu.jo_01 */
        call_submenu_showChapterBlurbEntry(LD8(caller + 6));
        return;
    }

    u32 tableOffset = LD8(A_sSubmenu + 2); /* sSubmenu.unk_02 */
    u32 handler = LD32(A_dword_811A66C + tableOffset);
    if (handler != 0) { /* entry 0: no action */
        call_submenu_handler_submenu_dispatchInputAction_811A640(handler, LD8(caller + 6));
    }
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void dispatch_submenu_input_action(u32 caller) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = caller;
    dispatch_submenu_input_action_inner(caller);
    R5 = kept_r5;
}

Next submenu_dispatchInputAction_811A640(void) {
    u32 saved_r4 = R4; /* the original pushes and pops r4 */
    dispatch_submenu_input_action(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── submenu_renderTextByIndex_811A68C ── */
void render_text_bank(u16 *script, u32 entry_index, u32 bank);

/* Look up the chapter blurb's text script entry by blurb index in the small ROM byte table,
 * then render that entry of the script into the text bank chosen by the same index. */
static void render_blurb_by_index(u16 *script, u32 index) {
    u8 blurb_id = dword_811A69C[index]; /* table of blurb IDs */
    render_text_bank(script, blurb_id, index);
}

/* submenu_renderTextByIndex_811A68C(r1 = index) */
Next submenu_renderTextByIndex_811A68C(void) {
    u32 kept5 = R5, kept6 = R6, kept7 = R7;
    render_blurb_by_index(G(u16, A_eTextScript201BA20), R1);
    R5 = kept5;
    R6 = kept6;
    R7 = kept7;
    RETURN_TO_CALLER();
}

/* ── sub_811A6A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void render_text_bank(u16 *script, u32 entry_index, u32 bank);
/* generated wrapper: sub_811A718 calls its typed function render_text_bank directly (C values, no guest registers) */
static inline void call_sub_811A718_sub_811A6A0(u32 entry_index, u32 bank) {
    render_text_bank(G(u16, A_eTextScript201BA20), entry_index, bank);
}

/* Show a chapter blurb: look up the byte for `entryIndex` in the ROM table and
 * pass it, along with the index, to the chapter blurb text renderer. */
static void lookup_and_call_sub_811A718(u32 entryIndex) {
    u32 blurbEntry = dword_811A6B0[entryIndex];
    call_sub_811A718_sub_811A6A0(blurbEntry, entryIndex);
}

/* sub_811A6A0(r1 = index) -> r10 r11 (set by sub_811A718) */
Next sub_811A6A0(void) {
    lookup_and_call_sub_811A718(R1);
    RETURN_TO_CALLER();
}

/* ── submenu_renderTextByIndex_811A6B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r10, r11;
} call_sub_811A718_result_sub_811A6B4;
/* register form: generated wrapper: sub_811A718 has no typed C interface yet */
static inline call_sub_811A718_result_sub_811A6B4 call_sub_811A718_sub_811A6B4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A718);
    return (call_sub_811A718_result_sub_811A6B4){R10, R11};
}

/* Table lookup, then hand off to sub_811A718.
 * Reads one byte from the table at dword_811A6C4, indexed by r1, and passes that byte
 * and the index on to sub_811A718. The returned r10 and r11 are the results. */
static call_sub_811A718_result_sub_811A6B4 call_with_table_byte(u32 index) {
    u8 tableByte = LD8(A_dword_811A6C4 + index);
    return call_sub_811A718_sub_811A6B4(tableByte, index);
}

/* submenu_renderTextByIndex_811A6B4(r1 = index, r10 preserved into the callee) -> r10, r11 */
Next submenu_renderTextByIndex_811A6B4(void) {
    call_sub_811A718_result_sub_811A6B4 result = call_with_table_byte(R1);
    R10 = result.r10;
    R11 = result.r11;
    RETURN_TO_CALLER();
}

/* ── submenu_call811A718WithTableByte_811A6C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r10, r11;
} call_sub_811A718_result_sub_811A6C8;
/* register form: generated wrapper: sub_811A718 has no typed C interface yet */
static inline call_sub_811A718_result_sub_811A6C8 call_sub_811A718_sub_811A6C8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A718);
    return (call_sub_811A718_result_sub_811A6C8){R10, R11};
}

/* Table of 8-bit codes at dword_811A6D8, indexed by r1. The code is passed to
 * sub_811A718 as its first argument, and the index itself is passed through as
 * its second. r10 is forwarded by the generated wrapper. */
static call_sub_811A718_result_sub_811A6C8 call_table_entry(u32 index) {
    u8 code = LD8(A_dword_811A6D8 + index);
    return call_sub_811A718_sub_811A6C8(code, index);
}

/* submenu_call811A718WithTableByte_811A6C8(r1 = index) -> r10, r11 (from sub_811A718) */
Next submenu_call811A718WithTableByte_811A6C8(void) {
    call_sub_811A718_result_sub_811A6C8 res = call_table_entry(R1);
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── submenu_call811A718WithTableByte_811A6DC ── */
void render_text_bank(u16 *script, u32 entry_index, u32 bank);

enum {
    ALTERNATE_ENTRY_INDEX = 2,      /* chapter blurb that has two table bytes */
    MENU_FLAG_KEEP_OWN_ENTRY = 0x02 /* menu flag: use that blurb's own byte */
};

/* Table of entries at A_dword_811A700 (bytes 19 1A 2F 30). */

/* Returns the table byte for index. ALTERNATE_ENTRY_INDEX is special: unless
 * the menu flag MENU_FLAG_KEEP_OWN_ENTRY is set, the byte after it is used
 * instead. */
static u8 pick_table_entry(u32 index, SubMenu *menu) {
    if (index == ALTERNATE_ENTRY_INDEX && (menu->MenuFlags & MENU_FLAG_KEEP_OWN_ENTRY) == 0) {
        return dword_811A700[index + 1];
    }
    return dword_811A700[index];
}

/* Looks up the entry for index and renders it from the script template, with
 * index itself choosing the destination bank. */
static void render_table_entry(u16 *script, u32 index, SubMenu *menu) {
    u8 entry = pick_table_entry(index, menu);
    render_text_bank(script, entry, index);
}

/* submenu_call811A718WithTableByte_811A6DC(r1 = index, r7 = submenu) -> r10, r11 (as the text rendering leaves them) */
Next submenu_call811A718WithTableByte_811A6DC(void) {
    u32 kept5 = R5, kept6 = R6, kept7 = R7;
    render_table_entry(G(u16, A_eTextScript201BA20), R1, G(SubMenu, R7));
    R5 = kept5;
    R6 = kept6;
    R7 = kept7;
    RETURN_TO_CALLER();
}

/* ── submenu_showChapterBlurbEntry ── */
void render_text_bank(u16 *script, u32 entry_index, u32 bank);

/* submenu_showChapterBlurbEntry: 0811A704-0811A718 THUMB, bn6f asm32.s:27418
 * Looks up the one-byte blurb ID for the chapter index in the table at
 * dword_811A714, then renders that blurb from the given text script, using the
 * chapter index to pick the destination bank. */
static void show_chapter_blurb_entry(u16 *blurb_script, u32 chapter_index) {
    u32 blurb_id = dword_811A714[chapter_index];
    render_text_bank(blurb_script, blurb_id, chapter_index);
}

/* submenu_showChapterBlurbEntry(r1 = chapter index) -> r10, r11 as the text rendering leaves them */
Next submenu_showChapterBlurbEntry(void) {
    u32 kept5 = R5, kept6 = R6, kept7 = R7;
    show_chapter_blurb_entry(G(u16, A_eTextScript201BA20), R1);
    R5 = kept5;
    R6 = kept6;
    R7 = kept7;
    RETURN_TO_CALLER();
}

/* ── sub_811A718 ── */
/* Size of a chapter blurb as handed to the text renderer. */
enum { BLURB_WIDTH = 8, BLURB_LINES = 1 };

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

/* Render one chapter blurb from the script into the work buffer and VRAM
 * destination of the chosen bank (0..3). */
void render_text_bank(u16 *script, u32 entry_index, u32 bank) {
    u32 work_buffer = off_811A740[bank];
    u32 vram_dest = byte_811A754[bank];

    render_text_entry(script, entry_index, work_buffer, vram_dest, BLURB_WIDTH, BLURB_LINES, A_dword_86B7AE0, 0);
}

/* sub_811A718(r0 = script entry, r1 = bank index); r4-r7 are kept, r11 is left as the renderer leaves it */
Next sub_811A718(void) {
    u32 kept4 = R4, kept5 = R5, kept6 = R6, kept7 = R7;
    render_text_bank(G(u16, A_eTextScript201BA20), R0, R1);
    R4 = kept4;
    R5 = kept5;
    R6 = kept6;
    R7 = kept7;
    RETURN_TO_CALLER();
}

/* ── sub_811A768 ── */
u32 sprite_add_coordinates(u32 dx, u32 dy, BattleObject *obj);
SpriteCoords sprite_get_coordinates(BattleObject *sprite);

/* Shift the object's sprite sideways, then check whether it has crossed the
 * left screen limit. If it has, set the object's state to the off-screen one. */
enum {
    OFFSCREEN_LIMIT_X = -48, /* sprite X below this is off screen */
    STATE_OFFSCREEN = 8
};

SpriteStepLeftResult step_sprite_left_and_check_offscreen(u32 dx, BattleObject *object) {
    SpriteStepLeftResult result;

    sprite_add_coordinates(dx, 0, object);
    SpriteCoords coords = sprite_get_coordinates(object);

    result.on_screen = 1;
    result.coords_base = coords.base;
    if (coords.x < OFFSCREEN_LIMIT_X) {
        object->CurState = STATE_OFFSCREEN;
        result.on_screen = 0;
    }
    return result;
}

Next sub_811A768(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    SpriteStepLeftResult res = step_sprite_left_and_check_offscreen(R0, G(BattleObject, R1));
    R0 = res.on_screen;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── spriteDispatchState ── */
/*
 * spriteDispatchState: Thumb dispatch stub that jumps to one of three functions in a 3-entry table at
 * off_811A7A0, selected by the state byte [r5,#8], using a tail call (pop {pc}) so the handler's return passes
 * through.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811A78C-0811A7AC THUMB, bn6f asm32.s:27505). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is spriteDispatchState_typed) */
static Next L_spriteDispatchState(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811A78C:;
    /* 0811A78C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811A78E: ldr r0, off_811A79C // =off_811A7A0 */
    r0 = A_off_811A7A0;
    /* 0811A790: ldrb r1, [r5,#8] */
    r1 = LD8(r5 + 8);
    /* 0811A792: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811A794: mov lr, pc */
    lr = 0x811A798;
    /* 0811A796: bx r0 */
    {
        u32 x_ = r0;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x811A798, 0)) {
            RET_MISMATCH(0x811A798);
        }
    }
    /* 0811A798: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 spriteDispatchState_typed(u32 a2, u32 a3, u32 a4, u32 gui_sprite_object, u32 a6, u32 a7, u32 a8, u32 a9,
                                     u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = gui_sprite_object;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_spriteDispatchState);
    LR = return_address;
    return R0;
}

/*
 * spriteDispatchState(r2 = a2, r3 = a3, r4 = a4, r5 = gui_sprite_object, r6 = a6, r7 = a7, r8 = a8, r9 = a9,
 * r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next spriteDispatchState(void) {
    R0 = spriteDispatchState_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── initGuiSpriteObject ── */
/*
 * initGuiSpriteObject: Initializes a GUI sprite object (resource 0x2A) with fixed anim/palette/priority and
 * places it at one of three preset positions chosen by a variant byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811A7AC-0811A818 THUMB, bn6f asm32.s:27526). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is initGuiSpriteObject_typed) */
static Next L_initGuiSpriteObject(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR;
L_0811A7AC:;
    /* 0811A7AC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811A7AE: mov r4, #0x23 */
    r4 = 0x23;
    /* 0811A7B0: strb r4, [r5] */
    ST8(r5, r4);
    /* 0811A7B2: ldr r1, off_811A804 // =eGuiSprite2022AA0 */
    r1 = A_eGuiSprite2022AA0;
    /* 0811A7B4: mov r0, #0x2a */
    r0 = 0x2A;
    /* 0811A7B6: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x811A7BA | 1u;
        CALL_LEAF(initGuiSprite_8002770, 0x811A7BA);
        SYNC_CHECK(0x811A7BA, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x811A7BA);
    }
    /* 0811A7BA: mov r0, #0 */
    r0 = 0;
    /* 0811A7BC: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x811A7C0 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x811A7C0);
        SYNC_CHECK(0x811A7C0, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x811A7C0);
    }
    /* 0811A7C0: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x811A7C4 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x811A7C4);
        SYNC_CHECK(0x811A7C4, R4, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x811A7C4);
    }
    /* 0811A7C4: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R4, R5) LR = (u32)0x811A7C8 | 1u;
        CALL_LEAF(sprite_noShadow, 0x811A7C8);
        SYNC_CHECK(0x811A7C8, R2, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811A7C8);
    }
    /* 0811A7C8: mov r0, #0 */
    r0 = 0;
    /* 0811A7CA: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x811A7CE | 1u;
        CALL_LEAF(sprite_setPalette, 0x811A7CE);
        SYNC_CHECK(0x811A7CE, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x811A7CE);
    }
    /* 0811A7CE: mov r0, #2 */
    r0 = 2;
    /* 0811A7D0: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811A7D4 | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x811A7D4);
        SYNC_CHECK(0x811A7D4, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x811A7D4);
    }
    /* 0811A7D4: ldr r0, off_811A800 // =0x1d0 */
    r0 = 0x1D0;
    /* 0811A7D6: bl slotList_storeHalfwordAndClearField_800306C */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x811A7DA | 1u;
        CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811A7DA);
        SYNC_CHECK(0x811A7DA, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x811A7DA);
    }
    /* 0811A7DA: mov r0, #0xa */
    r0 = 0xA;
    /* 0811A7DC: bl sprite_setSubEntryPaletteBank_800304A */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811A7E0 | 1u;
        CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811A7E0);
        SYNC_CHECK(0x811A7E0, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x811A7E0);
    }
    /* 0811A7E0: mov r0, #3 */
    r0 = 3;
    /* 0811A7E2: bl sprite_setSubRecordFieldA_8003060 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x811A7E6 | 1u;
        CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811A7E6);
        SYNC_CHECK(0x811A7E6, R1, R2, R4, R5);
        lr = LR;
        RET_ASSERT(0x811A7E6);
    }
    /* 0811A7E6: ldrb r2, [r5,#4] */
    r2 = LD8(r5 + 4);
    /* 0811A7E8: ldr r1, off_811A808 // =byte_811A810 */
    r1 = A_byte_811A810;
    /* 0811A7EA: ldrb r0, [r1,r2] */
    r0 = LD8(r1 + r2);
    /* 0811A7EC: ldr r1, off_811A80C // =byte_811A813 */
    r1 = A_byte_811A813;
    /* 0811A7EE: ldrb r1, [r1,r2] */
    r1 = LD8(r1 + r2);
    /* 0811A7F0: mov r2, #6 */
    r2 = 6;
    /* 0811A7F2: bl guiSprite_setPosIfSlotActive_811A838 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5) LR = (u32)0x811A7F6 | 1u;
        CALL_LEAF(guiSprite_setPosIfSlotActive_811A838, 0x811A7F6);
        SYNC_CHECK(0x811A7F6, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x811A7F6);
    }
    /* 0811A7F6: mov r0, #4 */
    r0 = 4;
    /* 0811A7F8: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811A7FA: bl sprite_pickStateFromEventFlag_811A818 */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x811A7FE | 1u;
        CALL_LEAF(sprite_pickStateFromEventFlag_811A818, 0x811A7FE);
        SYNC_CHECK(0x811A7FE, R4, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x811A7FE);
    }
    /* 0811A7FE: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 initGuiSpriteObject_typed(u32 object_struct) {
    R5 = object_struct;
    u32 return_address = LR;
    run(L_initGuiSpriteObject);
    LR = return_address;
    return R0;
}

/*
 * initGuiSpriteObject(r5 = object_struct) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6
 * r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next initGuiSpriteObject(void) {
    R0 = initGuiSpriteObject_typed(R5);
    return DONE;
}

/* ── sprite_pickStateFromEventFlag_811A818 ── */
/*
 * sprite_pickStateFromEventFlag_811A818: Proposed name: sprite_pickStateFromEventFlag_811A818. Tests bit 0x80
 * of the chatbox event flags. If the bit is set it stores state 1 to the object's byte at offset 0, otherwise
 * it stores 0x23. Then it runs sprite_update.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811A818-0811A830 THUMB, bn6f asm32.s:27576). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_pickStateFromEventFlag_811A818_typed) */
static Next L_sprite_pickStateFromEventFlag_811A818(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0811A818:;
    /* 0811A818: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0811A81A: mov r4, #0x23 */
    r4 = 0x23;
    /* 0811A81C: mov r0, #0x80 */
    r0 = 0x80;
    /* 0811A81E: bl chatbox_mask_eFlags2009F38 // (int flag) -> int */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811A822 | 1u;
        CALL_LEAF(chatbox_mask_eFlags2009F38, 0x811A822);
        SYNC_CHECK(0x811A822, R4, R5);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x811A822);
    }
    /* 0811A822: beq loc_811A826 */
    if (COND_EQ) {
        goto L_0811A826;
    }
    /* 0811A824: mov r4, #1 */
    r4 = 1;
L_0811A826:;
    /* 0811A826: strb r4, [r5] */
    ST8(r5, r4);
    /* 0811A828: bl sprite_update */
    {
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x811A82C | 1u;
        CALL_LEAF(sprite_update, 0x811A82C);
        SYNC_CHECK(0x811A82C, R5);
        r0 = R0;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x811A82C);
    }
    /* 0811A82C: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sprite_pickStateFromEventFlag_811A818_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_pickStateFromEventFlag_811A818);
    LR = return_address;
    return R0;
}

/*
 * sprite_pickStateFromEventFlag_811A818(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next sprite_pickStateFromEventFlag_811A818(void) {
    R0 = sprite_pickStateFromEventFlag_811A818_typed(R5);
    return DONE;
}

/* ── sprite_clearScaleCounterState_811A830 ── */
/*
 * sprite_clearScaleCounterState_811A830: Proposed name: sprite_clearScaleCounterState_811A830. Forwards to
 * sprite_clearScaleCounterAndMakeUnscalable_804668A, which zeros the sprite's scale counter and makes it
 * unscalable.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811A830-0811A838 THUMB, bn6f asm32.s:27593). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_clearScaleCounterState_811A830_typed) */
static Next L_sprite_clearScaleCounterState_811A830(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0811A830:;
    /* 0811A830: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811A832: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x811A836 | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811A836);
        lr = LR;
        RET_ASSERT(0x811A836);
    }
    /* 0811A836: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sprite_clearScaleCounterState_811A830_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_clearScaleCounterState_811A830);
    LR = return_address;
    return R0;
}

/*
 * sprite_clearScaleCounterState_811A830(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sprite_clearScaleCounterState_811A830(void) {
    R0 = sprite_clearScaleCounterState_811A830_typed(R5);
    return DONE;
}

/* ── guiSprite_setPosIfSlotActive_811A838 ── */
/*
 * guiSprite_setPosIfSlotActive_811A838: Proposed name: guiSprite_setPosIfSlotActive_811A838. Moves a GUI sprite
 * to the given x and y only when the in-use flag of the struct entry at index r2 is nonzero.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811A838-0811A858 THUMB, bn6f asm32.s:27602). Contract: inputs r0 r1 r2 lr; outputs r4 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is guiSprite_setPosIfSlotActive_811A838_typed) */
static Next L_guiSprite_setPosIfSlotActive_811A838(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811A838: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0811A83A: sub sp, sp, #8 */
    SP = SP - 8;
    /* 0811A83C: str r0, [sp] */
    ST32(SP, r0);
    /* 0811A83E: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 0811A840: mov r0, r2 */
    r0 = r2;
    /* 0811A842: bl getStructFrom2008450 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x811A846 | 1u;
        CALL_LEAF(getStructFrom2008450, 0x811A846);
        SYNC_CHECK(0x811A846, R4, R5, R6, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x811A846);
    }
    /* 0811A846: beq loc_811A852 */
    if (COND_EQ) {
        goto L_0811A852;
    }
    /* 0811A848: mov r5, r1 */
    r5 = r1;
    /* 0811A84A: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0811A84C: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
    /* 0811A84E: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        R5 = r5;
        SYNC_SNAP(R2, R4, R6, R7) LR = (u32)0x811A852 | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x811A852);
        SYNC_CHECK(0x811A852, R2, R4, R6, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x811A852);
    }
L_0811A852:;
    /* 0811A852: add sp, sp, #8 */
    SP = SP + 8;
    /* 0811A854: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, and LR is kept as GUEST_CALL keeps it
 */
static void guiSprite_setPosIfSlotActive_811A838_typed(u32 a0, u32 a1, u32 a2) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    u32 return_address = LR;
    run(L_guiSprite_setPosIfSlotActive_811A838);
    LR = return_address;
}

/*
 * guiSprite_setPosIfSlotActive_811A838(r0 = a0, r1 = a1, r2 = a2) -> nothing. The other results its contract
 * lists (r4 r5 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next guiSprite_setPosIfSlotActive_811A838(void) {
    guiSprite_setPosIfSlotActive_811A838_typed(R0, R1, R2);
    return DONE;
}

/* ── sprite_runStateHandler_811A858 ── */
/* sprite_runStateHandler_811A858: 0811A858-0811A878 THUMB, bn6f asm32.s:27623.
 * Calls the handler selected by the byte at object+8. The table at
 * A_off_811A86C holds thumb addresses (with the +1 already applied), and the
 * index is a raw byte offset, not scaled by 4, as in the original ldr. */

/* Calls the guest routine at `target`. R0 = target (as the original bx r0)
 * and R1 = index are set from the parameters. The routine's results and the
 * remaining guest registers stay as the routine leaves them. */
static void call_handler_sub_811A858(
    u32 target, u32 index) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(target);
}

/* object = r5, the object whose byte at +8 selects the handler. */
static void dispatch_object_handler(S2008450 *object) {
    u32 index = object->CurState;
    u32 target = off_811A86C[index / sizeof(*off_811A86C)];
    call_handler_sub_811A858(target, index);
}

Next sprite_runStateHandler_811A858(void) {
    dispatch_object_handler(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── initSpriteObj23 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6;
} call_initGuiSprite_8002770_result_initSpriteObj23;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_initSpriteObj23 call_initGuiSprite_8002770_initSpriteObj23(
    u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_initSpriteObj23){R4, R5, R6};
}

typedef struct {
    u32 r1, r2, r4, r5, r6, r7;
} call_sub_811A940_result;
/* register form: generated wrapper: sprite_startAnimationNoShadow_811A940 has no typed C interface yet */
static inline call_sub_811A940_result call_sub_811A940(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_startAnimationNoShadow_811A940);
    return (call_sub_811A940_result){R1, R2, R4, R5, R6, R7};
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_initSpriteObj23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct {
    u32 r1, r2;
} call_sprite_setPriority_8002E14_result_initSpriteObj23;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_initSpriteObj23 call_sprite_setPriority_8002E14_initSpriteObj23(
    u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_initSpriteObj23){R1, R2};
}

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_initSpriteObj23(u32 r0, S2008450 *r5) {
    slot_store_halfword_and_clear_field(r0, r5);
}

PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_initSpriteObj23(u32 bank, ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

typedef struct {
    u32 r3;
} call_sprite_setSubRecordFieldA_8003060_result_initSpriteObj23;
/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline call_sprite_setSubRecordFieldA_8003060_result_initSpriteObj23
call_sprite_setSubRecordFieldA_8003060_initSpriteObj23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
    return (call_sprite_setSubRecordFieldA_8003060_result_initSpriteObj23){R3};
}

void set_position_if_active(u32 x, u32 y, u32 objectIndex);
/* generated wrapper: object_setPositionIfActive calls its typed function set_position_if_active directly (C values, no guest registers) */
static inline void call_object_setPositionIfActive(u32 x, u32 y, u32 objectIndex) {
    set_position_if_active(x, y, objectIndex);
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7;
    bool c, v;
} call_battle_applyObjOamAttrByIndex_result;
/* register form: generated wrapper: battle_applyObjOamAttrByIndex has no typed C interface yet */
static inline call_battle_applyObjOamAttrByIndex_result call_battle_applyObjOamAttrByIndex(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_applyObjOamAttrByIndex);
    return (call_battle_applyObjOamAttrByIndex_result){R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r7;
    bool z, n, c, v;
} call_gui_syncFlagBitFromEvent_811A8D0_result;
/* register form: generated wrapper: gui_syncFlagBitFromEvent_811A8D0 has no typed C interface yet */
static inline call_gui_syncFlagBitFromEvent_811A8D0_result call_gui_syncFlagBitFromEvent_811A8D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(gui_syncFlagBitFromEvent_811A8D0);
    return (call_gui_syncFlagBitFromEvent_811A8D0_result){
        R0, R1, R2, R3, R4, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

#define SPRITE_OBJ23_TYPE  0x23 /* type byte written at +0 */
#define SPRITE_OBJ23_STATE 4    /* state byte written at +8 */

/* Sets up the sprite object at obj (r5).
 * Returns the type byte, which the original leaves in r4 on return. */
static u32 init_sprite_obj23(S2008450 *obj) {
    obj->Flags = SPRITE_OBJ23_TYPE; /* object type */
    call_initGuiSprite_8002770_initSpriteObj23(0x2B, A_eGuiSprite2022FA0, obj);
    call_sub_811A940(0, 6);
    call_sprite_setPalette_initSpriteObj23(0, (uintptr_t)obj);
    call_sprite_setPriority_8002E14_initSpriteObj23(2, obj);
    call_slotList_storeHalfwordAndClearField_800306C_initSpriteObj23(0x1D0, obj);
    call_sprite_setSubEntryPaletteBank_800304A_initSpriteObj23(0xA, (ObjectHeader *)obj);
    call_sprite_setSubRecordFieldA_8003060_initSpriteObj23(4, (uintptr_t)obj);
    call_object_setPositionIfActive(0x78, 0x50, 6);
    call_battle_applyObjOamAttrByIndex(0, 6);
    obj->CurState = SPRITE_OBJ23_STATE; /* state byte */
    call_gui_syncFlagBitFromEvent_811A8D0((uintptr_t)obj);
    return SPRITE_OBJ23_TYPE;
}

/* Entry point: r5 = object pointer. r4 ends as the type byte; r0-r3 and the
 * flags are left by the last callee and are not touched here. */
Next initSpriteObj23(void) {
    R4 = init_sprite_obj23(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── gui_syncFlagBitFromEvent_811A8D0 ── */
u32 chatbox_mask_eFlags(u32 flag_mask);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    CHATBOX_FLAG_HIDE_SPRITE = 0x80 /* chatbox event flag that hides this sprite */
};

/* Show the sprite while the chatbox event flag is clear and hide it while the
 * flag is set, then run the sprite's update and return what the update leaves. */
SpriteUpdateResult sync_flag_bit_from_event(ObjectHeader *header) {
    u8 flags = header->Flags;

    if (chatbox_mask_eFlags(CHATBOX_FLAG_HIDE_SPRITE) == 0) {
        flags |= OBJECT_FLAG_VISIBLE;
    } else {
        flags &= ~OBJECT_FLAG_VISIBLE;
    }

    header->Flags = flags;
    return sprite_update_frame(header);
}

Next gui_syncFlagBitFromEvent_811A8D0(void) {
    SpriteUpdateResult update = sync_flag_bit_from_event(G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_makeUnscalableState_811A8EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811A8EC(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Clears the sprite's scale counter and makes it unscalable. The original saves LR,
 * calls the worker, then returns to the saved LR, so the caller's return address
 * is passed through and returned. */
static u32 clear_sprite_scale_and_forward_return(S2008450 *sprite, u32 return_addr) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811A8EC(sprite);
    return return_addr;
}

/* sprite_makeUnscalableState_811A8EC(r5 = sprite, lr = return address) */
Next sprite_makeUnscalableState_811A8EC(void) {
    LR = clear_sprite_scale_and_forward_return(G(S2008450, R5), LR);
    RETURN_TO_CALLER();
}

/* ── object_setPositionIfActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *sprite; /* sprite object at the looked-up entry address */
    bool inactive;        /* set when the entry's in-use byte is 0 */
} call_getStructFrom2008450_result_object_setPositionIfActive;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_object_setPositionIfActive
call_getStructFrom2008450_object_setPositionIfActive(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_object_setPositionIfActive){(BattleObject *)result.address,
                                                                         result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_object_setPositionIfActive(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* object_setPositionIfActive(x, y, objectIndex): looks up the object. If the entry
 * is inactive, nothing changes. Otherwise its sprite is moved to (x, y). */
void set_position_if_active(u32 x, u32 y, u32 objectIndex) {
    call_getStructFrom2008450_result_object_setPositionIfActive lookup =
        call_getStructFrom2008450_object_setPositionIfActive(objectIndex);
    if (lookup.inactive) { /* inactive entry: skip */
        return;
    }
    call_sprite_setCoordinates_object_setPositionIfActive(x, y, lookup.sprite);
}

/* sub_811A8F4: arguments are x, y and the object index. No outputs.
 * The original pushes and pops the saved registers, so the scratch value
 * used by the sprite call is restored to its entry value on return. */
Next object_setPositionIfActive(void) {
    u32 entryR5 = R5;
    set_position_if_active(R0, R1, R2);
    R5 = entryR5;
    RETURN_TO_CALLER();
}

/* ── battle_applyObjOamAttrByIndex ── */
StructEntryLookup lookup_struct_entry(u32 index);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

#define OAM_TEST_BIT 0x8u

/* Look up the OAM attribute for attrIndex in the table at byte_811A938, apply it to
 * the object selected by structIndex, then return that object's flag byte. */
static u32 apply_obj_oam_attr(u32 attrIndex, u32 structIndex) {
    StructEntryLookup entry = lookup_struct_entry(structIndex);
    store_script_param((ObjectHeader *)&eStructArr2008450[structIndex], byte_811A938[attrIndex]);
    return entry.offset;
}

Next battle_applyObjOamAttrByIndex(void) {
    u32 result = apply_obj_oam_attr(R0, R1);
    R2 = result;
    RETURN_TO_CALLER();
}

/* ── sprite_startAnimationNoShadow_811A940 ── */
StructEntryLookup lookup_struct_entry(u32 index);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

enum {
    ANIM_RESETS_UNK2C = 1, /* the animation that also gets the sprite's unk0x2c value reset */
    UNK2C_CLEARED = 0,
    STRUCT_2008450_ENTRY_SIZE = 0x58
};

/* One entry of the array at 0x2008450; layout as this function uses it: it starts with an object header. */
typedef struct {
    ObjectHeader header;
    u8 pad_after_header[STRUCT_2008450_ENTRY_SIZE - sizeof(ObjectHeader)];
} Struct2008450Entry;

/* What starting the animation leaves behind for the caller. */

/* Start an animation on the sprite of the given entry in the 0x2008450 structs,
 * load its data and turn off its shadow. Animation 1 also clears unk0x2c. */
static u32 start_sprite_animation(Struct2008450Entry *entries, u32 animation, u32 index) {
    lookup_struct_entry(index);
    ObjectHeader *object = &entries[index].header;

    set_sprite_animation_sprite_setAnimation(object, animation);
    AnimLoadResult loaded = load_sprite_animation_data_sprite_loadAnimationData(object);
    set_sprite_no_shadow(object);

    u32 result;
    result = loaded.sum;

    if (animation == ANIM_RESETS_UNK2C) {
        store_script_param(object, UNK2C_CLEARED);
    }
    return result;
}

Next sprite_startAnimationNoShadow_811A940(void) {
    u32 started = start_sprite_animation(G(Struct2008450Entry, A_eStructArr2008450), R0, R1);
    R2 = started;
    RETURN_TO_CALLER();
}

/* ── sprite_makeUnscalableByIndex ── */
StructEntryLookup lookup_struct_entry(u32 index);
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);

/* Look up the sprite struct for `index`, then clear its scale counter and make it unscalable. */
void make_sprite_unscalable_by_index(u32 index) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)lookup_struct_entry(index).address);
}

/* sprite_makeUnscalableByIndex(r0 = index); r3 is left as the callees leave it, r4 and r5 are
 * restored to their entry values. */
Next sprite_makeUnscalableByIndex(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    make_sprite_unscalable_by_index(R0);
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_runStateHandler_811A978 ── */
/* the handlers of off_811A98C (typed functions, called directly) */
void entity_initSpriteAtSpawnPoint(S2008450 *entity, u32 ctx_r6, u32 ctx_r7, u32 ctx_r8, u32 ctx_r9, u32 ctx_r11,
                                   u32 ctx_r12);
void tick_entity_state_and_sprite(S2008450 *entity);
void sprite_make_unscalable(S2008450 *sprite);
/* Byte offset of the state index inside the entity struct. */
#define oEntity_StateOffset 8

/* Selectors of off_811A98C (a byte offset; the ROM words, in order: 0x0811a999, 0x0811aa15, 0x0811ab0d). */
enum {
    RUN_ENTITY_INIT_SPRITE_AT_SPAWN_POINT_811A998 = 0,
    RUN_ENTITY_TICK_STATE_HANDLER_AND_SPRITE_811AA14 = 4,
    RUN_SPRITE_CALL_CLEAR_SCALE_AND_MAKE_UNSCALABLE_811AB0C = 8,
};

/* Look up the entity's current state in the handler table and run that handler.
 * The state byte is used directly as a byte offset into the table. */
static void run_entity_state_handler(S2008450 *entity, u32 ctx_r6, u32 ctx_r8, u32 ctx_r9, u32 ctx_r11) {
    u32 state = entity->CurState;
    switch (state) {
    case RUN_ENTITY_INIT_SPRITE_AT_SPAWN_POINT_811A998:
        entity_initSpriteAtSpawnPoint(entity, ctx_r6, 0, ctx_r8, ctx_r9, ctx_r11, 0);
        break;
    case RUN_ENTITY_TICK_STATE_HANDLER_AND_SPRITE_811AA14:
        tick_entity_state_and_sprite(entity);
        break;
    case RUN_SPRITE_CALL_CLEAR_SCALE_AND_MAKE_UNSCALABLE_811AB0C:
        sprite_make_unscalable(entity);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2023b500) */
        break;
    }
}

/* sprite_runStateHandler_811A978: runs the handler for the entity in r5 (state index at +8). */
Next sprite_runStateHandler_811A978(void) {
    run_entity_state_handler(G(S2008450, R5), R6, R8, R9, R11);
    RETURN_TO_CALLER();
}

/* ── entity_initSpriteAtSpawnPoint_811A998 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_entity_initSpriteAtSpawnPoint_811A998(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct {
    u32 r2, r4, r5;
} call_sprite_loadAnimationData_result_entity_initSpriteAtSpawnPoint_811A998;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_entity_initSpriteAtSpawnPoint_811A998
call_sprite_loadAnimationData_entity_initSpriteAtSpawnPoint_811A998(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_entity_initSpriteAtSpawnPoint_811A998){R2, R4, R5};
}

typedef struct {
    u32 r1;
} call_sprite_noShadow_result_entity_initSpriteAtSpawnPoint_811A998;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_entity_initSpriteAtSpawnPoint_811A998
call_sprite_noShadow_entity_initSpriteAtSpawnPoint_811A998(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_entity_initSpriteAtSpawnPoint_811A998){R1};
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_entity_initSpriteAtSpawnPoint_811A998(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct {
    u32 r1, r2;
} call_sprite_setPriority_8002E14_result_entity_initSpriteAtSpawnPoint_811A998;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_entity_initSpriteAtSpawnPoint_811A998
call_sprite_setPriority_8002E14_entity_initSpriteAtSpawnPoint_811A998(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_entity_initSpriteAtSpawnPoint_811A998){R1, R2};
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_entity_initSpriteAtSpawnPoint_811A998(
    u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubEntryPaletteBankFromTable has no typed C interface yet */
static inline void call_sprite_setSubEntryPaletteBankFromTable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBankFromTable);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_entity_initSpriteAtSpawnPoint_811A998(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct {
    u32 r3;
    bool c, v;
} call_sprite_setCoordinates_result_entity_initSpriteAtSpawnPoint_811A998;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_entity_initSpriteAtSpawnPoint_811A998
call_sprite_setCoordinates_entity_initSpriteAtSpawnPoint_811A998(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_entity_initSpriteAtSpawnPoint_811A998){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_entity_tickStateHandlerAndSprite_811AA14_result;
/* register form: generated wrapper: entity_tickStateHandlerAndSprite_811AA14 has no typed C interface yet */
static inline call_entity_tickStateHandlerAndSprite_811AA14_result call_entity_tickStateHandlerAndSprite_811AA14(
    u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(entity_tickStateHandlerAndSprite_811AA14);
    return (call_entity_tickStateHandlerAndSprite_811AA14_result){R0,
                                                                  R1,
                                                                  R2,
                                                                  R3,
                                                                  R4,
                                                                  R5,
                                                                  R6,
                                                                  R7,
                                                                  R8,
                                                                  R9,
                                                                  R10,
                                                                  R11,
                                                                  R12,
                                                                  ZERO_FLAG(),
                                                                  NEGATIVE_FLAG(),
                                                                  CARRY_FLAG(),
                                                                  OVERFLOW_FLAG()};
}

/* loc_8002774(a1 = r0, a2 = r1) has no typed C interface yet; it returns nothing. */
static void call_loc_8002774(u32 a1, u32 a2) { /* register form: sets the registers of a guest call */
    R0 = a1;
    R1 = a2;
    GUEST_CALL(loc_8002774);
}

/* Sets up the sprite for an entity at its spawn point. The ctx_r* arguments are the
 * caller's values; they are passed unchanged to the state handler, which runs last. */
void entity_initSpriteAtSpawnPoint(S2008450 *entity, u32 ctx_r6, u32 ctx_r7, u32 ctx_r8, u32 ctx_r9, u32 ctx_r11,
                                   u32 ctx_r12) {
    u32 animation;
    u32 slot_offset;
    u32 x;
    u32 y;
    call_sprite_loadAnimationData_result_entity_initSpriteAtSpawnPoint_811A998 anim;
    call_sprite_setCoordinates_result_entity_initSpriteAtSpawnPoint_811A998 coords;

    entity->Flags = 0x23; /* entity state = 0x23 */
    call_loc_8002774(0x26, A_unk_202488C);

    /* Copy the animation index from +4 to +0xC, then start that animation. */
    animation = entity->Param1;
    entity->Animation = animation;
    call_sprite_setAnimation_entity_initSpriteAtSpawnPoint_811A998(animation, (u32)(uintptr_t)entity);

    /* This call changes the sprite pointer (r5), so later calls use the returned value. */
    anim = call_sprite_loadAnimationData_entity_initSpriteAtSpawnPoint_811A998((u32)(uintptr_t)entity);
    entity = G(S2008450, anim.r5);

    call_sprite_noShadow_entity_initSpriteAtSpawnPoint_811A998((u32)(uintptr_t)entity);
    call_sprite_setPalette_entity_initSpriteAtSpawnPoint_811A998(0, (u32)(uintptr_t)entity);
    call_sprite_setPriority_8002E14_entity_initSpriteAtSpawnPoint_811A998(2, entity);
    call_slotList_storeHalfwordAndClearField_800306C_entity_initSpriteAtSpawnPoint_811A998(0, entity);
    call_sprite_setSubEntryPaletteBankFromTable((u32)(uintptr_t)entity);
    call_sprite_setSubRecordFieldA_8003060_entity_initSpriteAtSpawnPoint_811A998(4, (u32)(uintptr_t)entity);

    /* Spawn position: a table of (u16 x, u16 y) pairs, indexed by the spawn slot at +5. */
    slot_offset = (u32)entity->Param2 << 2;
    x = byte_811A9F8[slot_offset / sizeof(*byte_811A9F8)];
    y = byte_811A9F8[slot_offset / sizeof(*byte_811A9F8) + 1];
    coords = call_sprite_setCoordinates_entity_initSpriteAtSpawnPoint_811A998(x, y, (u32)(uintptr_t)entity);

    entity->CurState = 4;

    /* The original sets NZ from `mov r0, #4` just before this call. The state handler
     * sets its own flags before reading them, so that NZ value is not reproduced. */
    call_entity_tickStateHandlerAndSprite_811AA14(A_byte_811A9F8, coords.r3, anim.r4, (u32)(uintptr_t)entity, ctx_r6,
                                                  ctx_r7, ctx_r8, ctx_r9, ctx_r11, ctx_r12);
}

Next entity_initSpriteAtSpawnPoint_811A998(void) {
    entity_initSpriteAtSpawnPoint(G(S2008450, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── entity_tickStateHandlerAndSprite_811AA14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_entity_tickStateHandlerAndSprite_811AA14(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct {
    u32 r2, r4, r5;
} call_sprite_loadAnimationData_result_entity_tickStateHandlerAndSprite_811AA14;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_entity_tickStateHandlerAndSprite_811AA14
call_sprite_loadAnimationData_entity_tickStateHandlerAndSprite_811AA14(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_entity_tickStateHandlerAndSprite_811AA14){R2, R4, R5};
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_entity_tickStateHandlerAndSprite_811AA14(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setSubEntryPaletteBankFromTable has no typed C interface yet */
static inline void call_sprite_setSubEntryPaletteBankFromTable_entity_tickStateHandlerAndSprite_811AA14(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBankFromTable);
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5;
    bool z, n, c, v;
} call_sprite_update_result_entity_tickStateHandlerAndSprite_811AA14;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_entity_tickStateHandlerAndSprite_811AA14
call_sprite_update_entity_tickStateHandlerAndSprite_811AA14(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_entity_tickStateHandlerAndSprite_811AA14){
        R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Calls one entry of the state-handler table. The original sets r0 = handler
 * address and r1 = table address before `bx r0`. */
static void call_state_handler_entity_tickStateHandlerAndSprite_811AA14(
    u32 handler, u32 table) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table;
    GUEST_CALL_ADDR(handler);
}

/* Runs the entity's state handler (selected by the byte at +9, used as a raw
 * byte offset into the table). If the current state differs from the state
 * the sprite is showing (byte at +0xC), switches the sprite's animation and
 * palette bank. Always finishes by updating the sprite. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void tick_entity_state_and_sprite(S2008450 *entity) {
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)entity;
    u32 table = A_off_811AA44;
    u32 handler = LD32(table + entity->CurAction);
    call_state_handler_entity_tickStateHandlerAndSprite_811AA14(handler, table);

    u8 state = entity->Param1;
    u8 shown_state = entity->Animation;
    if (state != shown_state) {
        entity->Animation = state;
        call_sprite_setAnimation_entity_tickStateHandlerAndSprite_811AA14(state, (uintptr_t)entity);
        call_sprite_loadAnimationData_entity_tickStateHandlerAndSprite_811AA14((uintptr_t)entity);
        call_sprite_noShadow_entity_tickStateHandlerAndSprite_811AA14((uintptr_t)entity);
        call_sprite_setSubEntryPaletteBankFromTable_entity_tickStateHandlerAndSprite_811AA14((uintptr_t)entity);
    }
    call_sprite_update_entity_tickStateHandlerAndSprite_811AA14(entity);
}

Next entity_tickStateHandlerAndSprite_811AA14(void) {
    tick_entity_state_and_sprite(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_renderPlayerStateText_811AA4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_getPlayerCurState_8137884 has no typed C interface yet */
static inline u32 call_battle_getPlayerCurState_8137884(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getPlayerCurState_8137884);
    return R0;
}

typedef struct {
    u32 r0;
} call_chatbox_getTextScriptPointerByIndex_804A24C_result;
/* register form: generated wrapper: chatbox_getTextScriptPointerByIndex_804A24C has no typed C interface yet */
static inline call_chatbox_getTextScriptPointerByIndex_804A24C_result call_chatbox_getTextScriptPointerByIndex_804A24C(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getTextScriptPointerByIndex_804A24C);
    return (call_chatbox_getTextScriptPointerByIndex_804A24C_result){R0};
}

/* battle_renderPlayerStateText_811AA4C: shows the player's text for one battle slot.
 * Sets the slot's text state to 4, looks up the slot's text buffer and render mode,
 * then renders the script for the player's current state into that buffer.
 * The original pops r4-r7 and lr on exit, so the adapter restores them. */

/* Entry registers that the adapter restores before returning. */
typedef struct {
    u32 r4, r5, r6, r7, lr;
} SavedRegs_sub_811AA4C;

/* Loads the slot's table entries into r2 and r3. These stay in guest registers on purpose:
 * the original keeps them across the battle and chatbox calls and passes whatever those calls
 * leave in r2/r3 to the renderer, so C cannot carry them through the calls. */
/* register form: r2/r3 must survive the wrapper calls as the guest registers, see above */
static void load_text_table_regs(u32 slot) {
    u32 tableOffset = slot << 2;
    R2 = LD32(A_off_811AA90 + tableOffset);  /* text buffer pointer */
    R3 = LD32(A_byte_811AAA0 + tableOffset); /* render mode */
}

/* textGfx_renderScriptToBuffer, entered through its thumb address.
 * Sets the arguments the original sets (r4=8, r5=1, r6=dword address, r7=0) and r0 = script.
 * r2/r3 are not set here: they keep the values left by the chatbox call, as in the original. */
/* register form: r2/r3 are passed as the previous calls left them, see load_text_table_regs */
static void call_renderScriptToBuffer(u32 scriptPtr) {
    R0 = scriptPtr;
    R1 = A_textGfx_renderScriptToBuffer_3006B94 + 1;
    R4 = 8;
    R5 = 1;
    R6 = A_dword_86B7AE0;
    R7 = 0;
    GUEST_CALL(textGfx_renderScriptToBuffer_3006B94);
}

/* Shows the player's text for one battle slot. */
static void show_player_text(S2008450 *battleObj) {
    /* Text state byte at +9 becomes 4 before the slot is read. */
    battleObj->CurAction = 4;

    /* Slot index byte at +3. */
    u32 slot = battleObj->ListIndex;
    load_text_table_regs(slot);

    /* The slot's player state picks the script (high nibble). */
    u32 playerState = call_battle_getPlayerCurState_8137884(slot);
    u32 scriptIndex = playerState >> 4;
    u32 scriptPtr = call_chatbox_getTextScriptPointerByIndex_804A24C(scriptIndex).r0;

    call_renderScriptToBuffer(scriptPtr);
}

/* Thin adapter: runs show_player_text on the battle object in r5, then restores the
 * preserved registers and lr so that the return goes to the caller. Flags and r0-r3 are
 * left as the renderer call left them. */
Next battle_renderPlayerStateText_811AA4C(void) {
    SavedRegs_sub_811AA4C saved = {R4, R5, R6, R7, LR};
    show_player_text(G(S2008450, R5));
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    LR = saved.lr;
    RETURN_TO_CALLER();
}

/* ── sprite_queuePlayerTextStrip_811AAB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_sub_811AAB8(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

enum {
    ROW_SPRITE_COUNT = 8,
    ROW_SPRITE_X_STEP = 8 << 16, /* 8 pixels in the X field of attr0/attr1 */
    ROW_SPRITE_TILE_STEP = 2,
    ROW_SPRITE_LIST_POSITION = 5,
    OBJECT_ROW_INDEX = 3 /* byte of the object that selects the row */
};

/* Queue the 8 sprites of one horizontal strip; the object chooses which of the three strips (screen
 * position and first tile) is drawn. */
static void queue_sprite_strip(Rec_queue_sprite_strip_object *object) {
    u32 row = object->unk_03;
    u32 attr2 = byte_811AB00[row];
    u32 attr01 = byte_811AAEC[row];

    for (s32 i = 0; i < ROW_SPRITE_COUNT; i++) {
        call_sprite_queueOamEntryThunk_802FE28_sub_811AAB8(attr01, attr2, 0, ROW_SPRITE_LIST_POSITION);
        attr01 += ROW_SPRITE_X_STEP;
        attr2 += ROW_SPRITE_TILE_STEP;
    }
}

Next sprite_queuePlayerTextStrip_811AAB8(void) {
    queue_sprite_strip(G(Rec_queue_sprite_strip_object, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_callClearScaleAndMakeUnscalable_811AB0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811AB0C(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Clears the sprite's scale counter and makes it unscalable.
 * The wrapper call leaves r0-r7 and the flags as the callee sets them. */
void sprite_make_unscalable(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811AB0C(sprite);
}

/* sprite_callClearScaleAndMakeUnscalable_811AB0C(r5 = sprite) -> returns to the caller, as the original's push/pop pc does.
 * The caller's return address is saved before the call and restored before returning. */
Next sprite_callClearScaleAndMakeUnscalable_811AB0C(void) {
    u32 return_address = LR;
    sprite_make_unscalable(G(S2008450, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── sprite_setSubEntryPaletteBankFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_sprite_setSubEntryPaletteBankFromTable(u32 bank,
                                                                                                     ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

/* sprite_setSubEntryPaletteBankFromTable: 0811AB14-0811AB20 THUMB
 * Sets the palette bank of one of the object's sprite sub-entries. The
 * object's first parameter byte picks the bank word from the table at
 * off_811AB28. */
static void sprite_apply_palette_bank_from_table(S2008450 *entry) {
    /* Param1 is a byte offset into the word table. This assumes it is always
     * word-aligned, as the original loads a whole word from that offset. */
    u32 palette_bank = off_811AB28[entry->Param1 / sizeof(u32)];
    call_sprite_setSubEntryPaletteBank_800304A_sprite_setSubEntryPaletteBankFromTable(palette_bank,
                                                                                      (ObjectHeader *)entry);
}

Next sprite_setSubEntryPaletteBankFromTable(void) {
    sprite_apply_palette_bank_from_table(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_runSpriteResource8StateHandler_811AB5C ── */
/* Sprite resource handler table at off_811AB70. The object's byte at +8 selects
 * the entry as a raw byte offset from the table, as the original does. */

/* Calls the handler through its code address with the resource index in r1.
 * r5 and the other input registers pass through untouched. */
static void call_sprite_resource_handler(
    u32 handler, u32 index) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = index;
    GUEST_CALL_ADDR(handler);
}

/* Dispatches to the init/step/alternate handler chosen by the object's resource index.
 * The handler's own results in r0/r1 are left in place for the caller. */
static void dispatch_sprite_resource(S2008450 *object) {
    u32 index = object->CurState;
    u32 handler = off_811AB70[index / sizeof(*off_811AB70)];
    call_sprite_resource_handler(handler, index);
}

/* object_runSpriteResource8StateHandler_811AB5C: dispatches through the object's resource handler table.
 * Input r5 is the object; the handler's return values are passed through unchanged. */
Next object_runSpriteResource8StateHandler_811AB5C(void) {
    dispatch_sprite_resource(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_initSpriteResource8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_initSpriteResource8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct {
    u32 r2, r4;
    S2008450 *r5;
} call_sprite_loadAnimationData_result_object_initSpriteResource8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initSpriteResource8
call_sprite_loadAnimationData_object_initSpriteResource8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initSpriteResource8){R2, R4, G(S2008450, R5)};
}

typedef struct {
    u32 r1;
} call_sprite_noShadow_result_object_initSpriteResource8;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_object_initSpriteResource8 call_sprite_noShadow_object_initSpriteResource8(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_object_initSpriteResource8){R1};
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_object_initSpriteResource8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct {
    u32 r1, r2;
} call_sprite_setPriority_8002E14_result_object_initSpriteResource8;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initSpriteResource8
call_sprite_setPriority_8002E14_object_initSpriteResource8(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initSpriteResource8){R1, R2};
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initSpriteResource8(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct {
    u32 r2;
} call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteResource8;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteResource8
call_sprite_setSubEntryPaletteBank_800304A_object_initSpriteResource8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteResource8){R2};
}

typedef struct {
    u32 r3;
} call_sprite_setSubRecordFieldA_8003060_result_object_initSpriteResource8;
/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline call_sprite_setSubRecordFieldA_8003060_result_object_initSpriteResource8
call_sprite_setSubRecordFieldA_8003060_object_initSpriteResource8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
    return (call_sprite_setSubRecordFieldA_8003060_result_object_initSpriteResource8){R3};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_object_stepSpriteResource8_result;
/* register form: generated wrapper: object_stepSpriteResource8 has no typed C interface yet */
static inline call_object_stepSpriteResource8_result call_object_stepSpriteResource8(u32 r2, u32 r3, u32 r4, u32 r5,
                                                                                     u32 r6, u32 r7, u32 r8, u32 r9,
                                                                                     u32 r11, u32 r12) {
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
    GUEST_CALL(object_stepSpriteResource8);
    return (call_object_stepSpriteResource8_result){R0,
                                                    R1,
                                                    R2,
                                                    R3,
                                                    R4,
                                                    R5,
                                                    R6,
                                                    R7,
                                                    R8,
                                                    R9,
                                                    R10,
                                                    R11,
                                                    R12,
                                                    ZERO_FLAG(),
                                                    NEGATIVE_FLAG(),
                                                    CARRY_FLAG(),
                                                    OVERFLOW_FLAG()};
}

/* loc_8002774(r0 = a1, r1 = a2) -> r0. No typed wrapper exists, so call the code address directly.
 * register form: the arguments go in R0/R1 and the result comes back in R0. */
static u32 guest_loc_8002774(u32 a1, u32 a2) {
    R0 = a1;
    R1 = a2;
    GUEST_CALL_ADDR(0x8002774);
    return R0;
}

/* Sets up the sprite resource of the object at obj. The caller's r6..r12 are passed in
 * unchanged because none of the calls below change them. */
static void init_sprite_resource8(S2008450 *obj, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    obj->Flags = 0x23; /* object type tag */
    guest_loc_8002774(8, A_unk_2024E8C);

    call_sprite_setAnimation_object_initSpriteResource8(0, (uintptr_t)obj);
    call_sprite_loadAnimationData_result_object_initSpriteResource8 anim =
        call_sprite_loadAnimationData_object_initSpriteResource8((uintptr_t)obj);
    obj = anim.r5;

    call_sprite_noShadow_object_initSpriteResource8((uintptr_t)obj);
    call_sprite_setPalette_object_initSpriteResource8(0, (uintptr_t)obj);
    call_sprite_setPriority_8002E14_object_initSpriteResource8(2, obj);
    call_slotList_storeHalfwordAndClearField_800306C_object_initSpriteResource8(0, obj);

    call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteResource8 bank =
        call_sprite_setSubEntryPaletteBank_800304A_object_initSpriteResource8(0, (uintptr_t)obj);
    call_sprite_setSubRecordFieldA_8003060_result_object_initSpriteResource8 field =
        call_sprite_setSubRecordFieldA_8003060_object_initSpriteResource8(2, (uintptr_t)obj);

    obj->CurState = 4; /* set the resource's status field */

    call_object_stepSpriteResource8(bank.r2, field.r3, anim.r4, (uintptr_t)obj, r6, r7, r8, r9, r11, r12);
}

/* The last callee's registers and flags are left in place by its wrapper. */
Next object_initSpriteResource8(void) {
    init_sprite_resource8(G(S2008450, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── object_stepSpriteResource8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5;
    bool z, n, c, v;
} call_sprite_update_result_object_stepSpriteResource8;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_stepSpriteResource8 call_sprite_update_object_stepSpriteResource8(
    S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_stepSpriteResource8){
        R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Object state byte at +0: 1 when the 16-bit field at +0xC equals 0x80, else 0x23. */
#define SPRITE_STATE_DONE   1
#define SPRITE_STATE_ACTIVE 0x23

/* Calls the guest handler at code address `handler`. R5 (the object) is left
 * unchanged, so the handler sees the same object. */
static void call_sprite_handler_object_stepSpriteResource8(
    u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Updates the sprite-resource object: sets its state byte, runs the handler
 * selected by the byte at +9 unless the state is DONE, then steps the sprite. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void step_sprite_resource8(S2008450 *object) {
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)object;
    u8 state = (object->ItemCount == 0x80) ? SPRITE_STATE_DONE : SPRITE_STATE_ACTIVE;
    object->Flags = state;

    if (state != SPRITE_STATE_DONE) {
        /* The index is a byte offset into the table, not a word index. */
        u8 handler_offset = object->CurAction;
        call_sprite_handler_object_stepSpriteResource8(off_811ABF0[handler_offset / sizeof(*off_811ABF0)]);
    }

    call_sprite_update_object_stepSpriteResource8(object);
}

/* object_stepSpriteResource8(r5 = object) */
Next object_stepSpriteResource8(void) {
    step_sprite_resource8(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_renderFolderName ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60(void) {
    return check_mode_or_link_state().is_set;
}

u32 battle_getPlayerCurState(u32 playerIndex);
/* generated wrapper: battle_getPlayerCurState_8137884 calls its typed function battle_getPlayerCurState directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerCurState_8137884_submenu_renderFolderName(u32 playerIndex) {
    return battle_getPlayerCurState(playerIndex);
}

typedef struct {
    u32 r0, r5;
} call_chatbox_getTextScriptPointerByIndex_804A24C_result_submenu_renderFolderName;
/* register form: generated wrapper: chatbox_getTextScriptPointerByIndex_804A24C has no typed C interface yet */
static inline call_chatbox_getTextScriptPointerByIndex_804A24C_result_submenu_renderFolderName
call_chatbox_getTextScriptPointerByIndex_804A24C_submenu_renderFolderName(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getTextScriptPointerByIndex_804A24C);
    return (call_chatbox_getTextScriptPointerByIndex_804A24C_result_submenu_renderFolderName){R0, R5};
}

/* submenu_renderFolderName: draws the folder-name row of the folder submenu.
 * Picks a text script from the menu state, then renders it into the buffer
 * selected by the folder index. r4 and r5 are restored by the adapter. */

#define MENU_FOLDER_INDEX_OFS 0x3 /* byte: folder index (0..2) */
#define MENU_STATE_OFS        0x9 /* byte: set to 4 when this row draws */
#define MENU_ITEM_COUNT_OFS   0xC /* halfword: low 15 bits = item count */
#define ITEM_COUNT_MASK       0x7FFF

/* Calls textGfx_renderScriptToBuffer. Its arguments are r0 = script, r2 and
 * r3 = the two row tables, r4 = 8 (width), r5 = 1, r6 = palette, r7 = 0.
 * Returns the callee's r0; r1-r3 and the flags are left as the callee sets them. */
static u32 render_script_to_buffer(
    u32 script, u32 row_a, u32 row_b) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = script;
    R2 = row_a;
    R3 = row_b;
    R4 = 8;
    R5 = 1;
    R6 = A_dword_86B7AE0;
    R7 = 0;
    GUEST_CALL(textGfx_renderScriptToBuffer_3006B94);
    return R0;
}

/* menu = the menu object pointer (r5 on entry). Returns the render result (r0). */
static u32 render_folder_name(S2008450 *menu) {
    u32 script;
    u32 count;
    u32 folder;
    u32 offset;
    u32 index;
    u32 state;
    call_chatbox_getTextScriptPointerByIndex_804A24C_result_submenu_renderFolderName chat;

    menu->CurAction = 4;

    /* Normal name text, or the alternate text when the folder is flagged */
    script = A_unk_202714C;
    if (call_sub_803DD60() != 0) {
        script = A_unk_20270EC;
    }

    count = menu->ItemCount & ITEM_COUNT_MASK;
    if (count == 0) {
        /* Empty folder: fixed placeholder text */
        script = A_byte_811AC9C;
    } else if (menu->ListIndex == 0) {
        /* First folder: text comes from the chatbox for the current player state.
         * The chatbox call may change r5 (menu), so take it from the result. */
        index = count - 1;
        state = call_battle_getPlayerCurState_8137884_submenu_renderFolderName(index);
        if ((s32)state >= 0x22) {
            index = 2;
        }
        chat = call_chatbox_getTextScriptPointerByIndex_804A24C_submenu_renderFolderName(index);
        script = chat.r0;
        menu = G(S2008450, chat.r5);
    }

    /* Reread the folder index: the calls above may have changed it */
    folder = menu->ListIndex;
    offset = folder << 2;
    return render_script_to_buffer(script, off_811AC6C[offset / sizeof(*off_811AC6C)],
                                   byte_811AC7C[offset / sizeof(*byte_811AC7C)]);
}

/* Thin adapter. The original pops r4-r7 on return, so restore them here. */
Next submenu_renderFolderName(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = render_folder_name(G(S2008450, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_queueHorizontalStrip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteCoords sprite_get_coordinates(BattleObject *sprite);
typedef struct {
    u32 value;
    u32 value2;
} call_sprite_getCoordinates_result_sprite_queueHorizontalStrip;
/* generated wrapper: sprite_getCoordinates calls its typed function sprite_get_coordinates directly (C values, no guest registers) */
static inline call_sprite_getCoordinates_result_sprite_queueHorizontalStrip
call_sprite_getCoordinates_sprite_queueHorizontalStrip(u32 sprite) {
    SpriteCoords result = sprite_get_coordinates(G(BattleObject, sprite));
    return (call_sprite_getCoordinates_result_sprite_queueHorizontalStrip){(u32)result.x, (u32)result.y};
}

void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28_sprite_queueHorizontalStrip(u32 attr01, u32 attr2, u32 layer,
                                                                                      u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

enum {
    STRIP_SPRITE_COUNT = 8,
    STRIP_X_OFFSET = 0x20,    /* strip starts this far left of the object */
    STRIP_Y_OFFSET = 8,       /* and this far above it */
    STRIP_X_STEP = 8,         /* pixels between neighbouring entries */
    STRIP_TILE_STEP = 2,      /* tile number advance per entry */
    STRIP_LIST_POSITION = 3,  /* OAM list position of every entry in the strip */
    STRIP_ATTR0_WIDE = 0x8000 /* OAM attr0 shape: horizontal */
};

/* Queue a horizontal row of eight sprites around the object's screen position.
 * The object's ListIndex selects the row's first attr2 (tile/palette) word. */
static void queue_horizontal_strip(S2008450 *object) {
    call_sprite_getCoordinates_result_sprite_queueHorizontalStrip pos =
        call_sprite_getCoordinates_sprite_queueHorizontalStrip((uintptr_t)object);
    u32 x = pos.value - STRIP_X_OFFSET;
    u32 y = pos.value2 - STRIP_Y_OFFSET;
    u32 attr01 = STRIP_ATTR0_WIDE | (x << 16) | y;

    u32 variant = object->ListIndex;
    u32 attr2 = byte_811ACF0[variant];

    for (s32 i = 0; i < STRIP_SPRITE_COUNT; i++) {
        call_sprite_queueOamEntryThunk_802FE28_sprite_queueHorizontalStrip(attr01, attr2, 0, STRIP_LIST_POSITION);
        attr01 += STRIP_X_STEP << 16; /* x lives in the upper halfword */
        attr2 += STRIP_TILE_STEP;
    }
}

/* sprite_queueHorizontalStrip(r5 = object) */
Next sprite_queueHorizontalStrip(void) {
    queue_horizontal_strip(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_callClearScaleAndMakeUnscalable_811ACFC ── */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);

/* Clear the sprite's scale counter and rebuild the sprite as unscalable. */
static void sprite_clear_scale_and_return(ObjectHeader *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable(scale_counter_addr);
}

/* sprite_callClearScaleAndMakeUnscalable_811ACFC(r5 = sprite, lr = return address) */
Next sprite_callClearScaleAndMakeUnscalable_811ACFC(void) {
    /* The callee may overwrite LR, so save the return address first. */
    u32 return_addr = LR;
    sprite_clear_scale_and_return(G(ObjectHeader, R5));
    /* Note: the original leaves LR at the bl's return address (0x811AD03) and pops
     * the saved value into pc. Restoring LR here only matches the return target,
     * not the final LR value. */
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── e_setEntryValue0C ── */
/* Entry of the 0x58-byte struct array at eStructArr2008450; layout as this function uses it. */
typedef struct {
    u8 InUse;
    u8 pad_01[8];
    u8 unk_09;
    u8 pad_0A[2];
    u16 unk_0C;
} StructArr2008450Entry;

StructEntryLookup lookup_struct_entry(u32 index);

/* Look up the array entry for `index`. If it is in use, store `value` in the
 * entry's halfword at 0x0C and clear its byte at 0x09.
 * Returns the entry's address, its offset in the array and the Z/N state of its
 * in-use byte. */
call_getStructFrom2008450_result_e_setEntryValue0C set_entry_value_0C(u32 value, u32 index) {
    StructEntryLookup lookup = lookup_struct_entry(index);
    bool unused = lookup.flagByte == 0;

    if (!unused) {
        StructArr2008450Entry *entry = (StructArr2008450Entry *)lookup.address;

        entry->unk_0C = value;
        entry->unk_09 = 0;
    }
    return (call_getStructFrom2008450_result_e_setEntryValue0C){(uintptr_t)lookup.address, lookup.offset, unused,
                                                                (s32)lookup.flagByte < 0};
}

Next e_setEntryValue0C(void) {
    call_getStructFrom2008450_result_e_setEntryValue0C found = set_entry_value_0C(R0, R2);
    R2 = found.r2;
    RETURN_TO_CALLER();
}

/* ── object_setPositionIfEntryActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *address;
    bool z;
} call_getStructFrom2008450_result_object_setPositionIfEntryActive;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_object_setPositionIfEntryActive
call_getStructFrom2008450_object_setPositionIfEntryActive(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_object_setPositionIfEntryActive){result.address, result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_setCoordinates_object_setPositionIfEntryActive(u32 x, u32 y, BattleObject *sprite) {
    return set_sprite_coordinates(x, y, sprite).block;
}

/* Set the sprite coordinates for an active entry.
 * Inactive entries leave the previous sprite block value unchanged. */
static void set_position_if_entry_active(u32 x, u32 y, u32 entry_index) {
    call_getStructFrom2008450_result_object_setPositionIfEntryActive entry =
        call_getStructFrom2008450_object_setPositionIfEntryActive(entry_index);

    if (entry.z) {
        return;
    }

    call_sprite_setCoordinates_object_setPositionIfEntryActive(x, y, entry.address);
}

Next object_setPositionIfEntryActive(void) {
    u32 caller_r5 = R5;
    set_position_if_entry_active(R0, R1, R2);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_shrinkStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_scale_parameters(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2, ObjectHeader *object);
/* generated wrapper: sprite_setScaleParameters calls its typed function set_scale_parameters directly (C values, no guest registers) */
static inline void call_sprite_setScaleParameters_sprite_shrinkStep(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2,
                                                                    ObjectHeader *object) {
    set_scale_parameters(affine_arg0, affine_arg1, affine_arg2, object);
}

UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through);
typedef struct {
    bool c;
    bool v;
} call_sprite_makeUnscalable_result_sprite_shrinkStep;
/* generated wrapper: sprite_makeUnscalable calls its typed function sprite_makeUnscalable_body directly (C values, no guest registers) */
static inline call_sprite_makeUnscalable_result_sprite_shrinkStep call_sprite_makeUnscalable_sprite_shrinkStep(
    ObjectHeader *object) {
    UnscalableResult result = sprite_makeUnscalable_body(object, 0);
    return (call_sprite_makeUnscalable_result_sprite_shrinkStep){
        (u32)result.flags_a + (u32)result.flags_b < (u32)result.flags_a,
        ((~((u32)result.flags_a ^ (u32)result.flags_b) &
          ((u32)result.flags_a ^ ((u32)result.flags_a + (u32)result.flags_b))) >>
         31) != 0};
}

/* sprite_shrinkStep: 0811AE04-0811AE2C. Shrinks a sprite's scale by one step per call, stopping at the normal scale.
 * Once it gets there it makes the sprite unscalable and resets the object's action. */

enum {
    SPRITE_SHRINK_STEP = 0x30, /* amount subtracted from the scale per step */
    SPRITE_NORMAL_SCALE = 0x40 /* scale at which shrinking stops */
};

static void sprite_shrink_step(S2008450 *sprite) {
    /* The scale is the low byte of the field at Unk_10. */
    u8 *scale = (u8 *)&sprite->Unk_10;

    /* Shrink the scale by one step, never going below the normal scale. */
    s32 shrunk = *scale - SPRITE_SHRINK_STEP;
    if (shrunk <= SPRITE_NORMAL_SCALE) {
        shrunk = SPRITE_NORMAL_SCALE;
    }
    *scale = shrunk;

    call_sprite_setScaleParameters_sprite_shrinkStep(0, SPRITE_NORMAL_SCALE, shrunk, (ObjectHeader *)sprite);

    /* Reload the scale, since the callee may have changed it. */
    if (*scale == SPRITE_NORMAL_SCALE) {
        /* Fully shrunk: make it unscalable and reset the action. */
        call_sprite_makeUnscalable_sprite_shrinkStep((ObjectHeader *)sprite);
        sprite->CurAction = 0;
    }
}

Next sprite_shrinkStep(void) {
    sprite_shrink_step(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runObjectStateHandler_811B1EC ── */
/* battle_runObjectStateHandler_811B1EC: 0811B1EC-0811B20C THUMB, bn6f asm32.s:28170
 * Calls the object's state handler. The byte at object+8 is a byte offset into
 * the 32-bit handler table at off_811B200, not an index, so the entry is read
 * as LD32(table + offset). That code address is called with the object in r5. */

/* Calls guest code at a code address (the original's mov lr, pc; bx rN). */
static void call_code_address(
    u32 code_address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(code_address);
}

/* Looks up the handler for the object's current state and runs it. */
static void run_object_state_handler(Rec_run_object_state_handler_object *object) {
    u32 state_offset = object->unk_08;
    u32 handler = off_811B200[state_offset / sizeof(*off_811B200)];
    call_code_address(handler);
}

Next battle_runObjectStateHandler_811B1EC(void) {
    run_object_state_handler(G(Rec_run_object_state_handler_object, R5));
    RETURN_TO_CALLER();
}

/* ── setupGuiObjectSprite_811B20C ── */
/* register form: calls initGuiSprite_8002770 outside this file, which has no typed C interface yet */
static void init_gui_sprite_sub_811B20C(u32 gfxId, u32 resourceAddr) {
    R0 = gfxId;
    R1 = resourceAddr;
    GUEST_CALL(initGuiSprite_8002770);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_set_animation_sub_811B20C(u32 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_load_animation_data_sub_811B20C(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_no_shadow_sub_811B20C(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void sprite_set_palette_sub_811B20C(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void sprite_set_priority_sub_811B20C(u32 priority) {
    R0 = priority;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void slot_list_store_halfword_and_clear_field_sub_811B20C(u32 value) {
    R0 = value;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void sprite_set_sub_entry_palette_bank_sub_811B20C(u32 bank) {
    R0 = bank;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void sprite_set_sub_record_field_a_sub_811B20C(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls sprite_submenuUpdateAnimAndPos_811B298 outside this file, which has no typed C interface yet */
static void call_sub_811B298(void) {
    GUEST_CALL(sprite_submenuUpdateAnimAndPos_811B298);
}

/* register form: calls sprite_objectUpdateAnimation_811B284 outside this file, which has no typed C interface yet */
static void sprite_object_update_animation(void) {
    GUEST_CALL(sprite_objectUpdateAnimation_811B284);
}

/* Initialise the sprite of a GUI object: mark it state 0x23, bind the GUI
 * sprite resource selected by the object's kind byte, pick the animation,
 * apply the standard palette/priority/slot settings, then run the first
 * animation update. Leaves r0-r3 holding whatever the last callee left. */
static void setup_object_sprite(S2008450 *obj) {
    obj->Flags = 0x23; /* obj->state = 0x23 */

    u32 kind = obj->Param1;
    init_gui_sprite_sub_811B20C(9, off_811B278[kind]); /* unk_2020484 / unk_202458C */

    /* Animation: 0 when the kind byte is clear; otherwise 2 once byte_203778C
     * is set, else 1. The kind byte is re-read after the sprite init call,
     * exactly as the original does. */
    kind = obj->Param1;
    u32 anim;
    if (kind == 0) {
        anim = 0;
    } else if (unk_2037780.unk_0C != 0) { /* byte_203778C */
        anim = 2;
    } else {
        anim = 1;
    }

    sprite_set_animation_sub_811B20C(anim);
    sprite_load_animation_data_sub_811B20C();
    sprite_no_shadow_sub_811B20C();
    sprite_set_palette_sub_811B20C(0);
    sprite_set_priority_sub_811B20C(2);
    slot_list_store_halfword_and_clear_field_sub_811B20C(0x130);
    sprite_set_sub_entry_palette_bank_sub_811B20C(2);
    sprite_set_sub_record_field_a_sub_811B20C(5);
    call_sub_811B298();
    obj->CurState = 4;  /* obj->field08 = 4 */
    obj->Animation = 0; /* obj->field0C = 0 */
    sprite_object_update_animation();
}

/* setupGuiObjectSprite_811B20C(r4, r5 = object, r6, r7, lr): no result of its own; flags and
 * r0-r3 are left exactly as the final callee leaves them. */
Next setupGuiObjectSprite_811B20C(void) {
    setup_object_sprite(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_objectUpdateAnimation_811B284 ── */
u32 sprite_update_animation(S2008450 *sprite_ptr);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Animate the sprite, then run its per-frame update. */
SpriteUpdateResult sprite_object_update_animation_sprite_objectUpdateAnimation_811B284(S2008450 *sprite, u32 entry_r5) {
    sprite_update_animation(sprite);
    /* the sprite record starts with the object header that the frame update reads */
    return sprite_update_frame((ObjectHeader *)sprite);
}

/* Entry point: the sprite pointer comes in the object register and the values
 * left by the frame update are written back. The object register is restored to
 * its entry value, as the original leaves it. */
Next sprite_objectUpdateAnimation_811B284(void) {
    u32 entrySprite = R5;
    SpriteUpdateResult result =
        sprite_object_update_animation_sprite_objectUpdateAnimation_811B284(G(S2008450, entrySprite), R5);
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    R5 = entrySprite;
    RETURN_TO_CALLER();
}

/* ── battle_objectStateClearSpriteScale_811B290 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_objectStateClearSpriteScale_811B290(
    S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* battle_objectStateClearSpriteScale_811B290 (0x0811B290): clears the sprite's scale
 * counter and makes it unscalable. Nothing else happens here, so this forwards r5 to
 * the callee; the wrapper call leaves r0-r7, nz/c/v and lr as the callee sets them. */
static void clear_sprite_scale_counter(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_objectStateClearSpriteScale_811B290(sprite);
}

/* battle_objectStateClearSpriteScale_811B290(r5 = sprite) -> (callee's registers and flags) */
Next battle_objectStateClearSpriteScale_811B290(void) {
    clear_sprite_scale_counter(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_submenuUpdateAnimAndPos_811B298 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

enum {
    /* Sprite animation chosen when the type's target index is 0, and for any other target */
    SPRITE_ANIM_FOR_ZERO_TARGET = 1,
    SPRITE_ANIM_FOR_NONZERO_TARGET = 2,
    /* Screen y position of the submenu sprite */
    SUBMENU_SPRITE_Y = 0x20
};

/* Update a submenu sprite's animation and position.
 * sprite_ptr: the sprite object.
 *   Param1    – sprite type (index into the per-type data and coordinate tables)
 *   Animation – current animation index
 * Returns the address of the coordinate table for this type. */
u32 sprite_update_animation(S2008450 *sprite_ptr) {
    u8 type = sprite_ptr->Param1;
    Rec_sprite_update_animation_data_ptr *data_ptr = off_811B2E4[type];

    /* Types other than the default may need their animation swapped */
    if (type != 0) {
        u8 target = data_ptr->unk_0C;
        if (sprite_ptr->Animation != target) {
            sprite_ptr->Animation = target;
            set_sprite_animation_sprite_setAnimation(
                (ObjectHeader *)sprite_ptr, target == 0 ? SPRITE_ANIM_FOR_ZERO_TARGET : SPRITE_ANIM_FOR_NONZERO_TARGET);
            load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite_ptr);
            set_sprite_no_shadow((ObjectHeader *)sprite_ptr);
        }
    }

    /* Pick the x-coordinate from the type's table, indexed by the data struct's animation */
    u32 *coord_table = off_811B2F0[type];
    u32 x = coord_table[data_ptr->unk_0C];
    set_sprite_coordinates(x, SUBMENU_SPRITE_Y, (BattleObject *)sprite_ptr);

    return (uintptr_t)coord_table;
}

Next sprite_submenuUpdateAnimAndPos_811B298(void) {
    sprite_update_animation(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_startAnimNoShadow_811B314 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    ObjectHeader *address;
    u32 offset;
    bool z;
} call_getStructFrom2008450_result;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result){((ObjectHeader *)result.address), result.offset, result.flagByte == 0};
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_811B314(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
typedef struct {
    u32 sum;
    ObjectHeader *object;
} call_sprite_loadAnimationData_result_sub_811B314;
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline call_sprite_loadAnimationData_result_sub_811B314 call_sprite_loadAnimationData_sub_811B314(
    ObjectHeader *object) {
    AnimLoadResult result = load_sprite_animation_data_sprite_loadAnimationData(object);
    return (call_sprite_loadAnimationData_result_sub_811B314){result.sum, object};
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_811B314(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Flag bit in the struct's first byte that marks an entry to skip. */
#define STRUCT_FLAG_SKIP 0x08u

/* Starts the requested animation on the sprite of the struct found under
 * structKey and hides its shadow. Returns the value the caller gets back:
 * the lookup offset if nothing was found, the skip flag if the entry is
 * marked to skip, else the sum from loading the animation data. */
u32 setup_sprite_animation(u32 structKey, u32 animationIndex) {
    call_getStructFrom2008450_result found = call_getStructFrom2008450(structKey);

    /* Nothing found: leave the sprite alone. */
    if (found.z) {
        return found.offset;
    }

    /* Entries with the skip flag set get no animation. */
    if (found.address->Flags & STRUCT_FLAG_SKIP) {
        return STRUCT_FLAG_SKIP;
    }

    call_sprite_setAnimation_sub_811B314(animationIndex, found.address);
    call_sprite_loadAnimationData_result_sub_811B314 anim = call_sprite_loadAnimationData_sub_811B314(found.address);
    call_sprite_noShadow_sub_811B314(anim.object);

    return anim.sum;
}

/* sprite_startAnimNoShadow_811B314(r0 = struct key, r1 = animation index) -> r2; r4 and r5 preserved */
Next sprite_startAnimNoShadow_811B314(void) {
    R2 = setup_sprite_animation(R0, R1);
    RETURN_TO_CALLER();
}

/* ── submenuDispatchTypeUpdate ── */
/*
 * submenuDispatchTypeUpdate: Dispatches to a per-type update handler for a submenu object, tail-calling one of
 * three handlers from off_811B34C based on the type byte at [r5,#8].
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811B338-0811B35C THUMB, bn6f asm32.s:29127). Contract: inputs nz c v r2 r3 r4 r5 r7 r8 r9 r10 r11 r12 lr;
 * outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is submenuDispatchTypeUpdate_typed) */
static Next L_submenuDispatchTypeUpdate(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R6 = r6;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r6 = R6, lr = LR;
L_0811B338:;
    /* 0811B338: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811B33A: ldr r6, off_811B358 // =sSubmenu */
    r6 = A_sSubmenu;
    /* 0811B33C: ldr r0, off_811B348 // =off_811B34C */
    r0 = A_off_811B34C;
    /* 0811B33E: ldrb r1, [r5,#8] */
    r1 = LD8(r5 + 8);
    /* 0811B340: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811B342: mov lr, pc */
    lr = 0x811B346;
    /* 0811B344: bx r0 */
    {
        u32 x_ = r0;
        R0 = r0;
        R1 = r1;
        R6 = r6;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        r6 = R6;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x811B346, 0)) {
            RET_MISMATCH(0x811B346);
        }
    }
    /* 0811B346: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 submenuDispatchTypeUpdate_typed(u32 a2, u32 a3, u32 a4, u32 object_struct, u32 a7, u32 a8, u32 a9, u32 a11,
                                           u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = object_struct;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_submenuDispatchTypeUpdate);
    LR = return_address;
    return R0;
}

/*
 * submenuDispatchTypeUpdate(r2 = a2, r3 = a3, r4 = a4, r5 = object_struct, r7 = a7, r8 = a8, r9 = a9, r11 =
 * a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body
 * leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next submenuDispatchTypeUpdate(void) {
    R0 = submenuDispatchTypeUpdate_typed(R2, R3, R4, R5, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_initType23Sprite ── */
/*
 * object_initType23Sprite: Initializer for an object of type 0x23: loads sprite resource 0x14 from unk_2026A00
 * via initGuiSprite_8002770, sets animation 0 with no shadow and priority 0, claims slot 0x210, writes
 * sub-record field A=2 and sub-entry palette bank 0xA with palette 0, then sets coordinates to (0x20, 0x50) and
 * tail-calls sub_811B3B0. Finally stores state byte 4 at [r5,#8].
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811B35C-0811B3B0 THUMB, bn6f asm32.s:29151). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_initType23Sprite_typed) */
static Next L_object_initType23Sprite(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811B35C:;
    /* 0811B35C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811B35E: mov r0, #0x23 */
    r0 = 0x23;
    /* 0811B360: strb r0, [r5] */
    ST8(r5, r0);
    /* 0811B362: mov r0, #0x14 */
    r0 = 0x14;
    /* 0811B364: ldr r1, off_811B3AC // =eCharCodeBuffer */
    r1 = A_eCharCodeBuffer;
    /* 0811B366: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x811B36A | 1u;
        CALL_LEAF(initGuiSprite_8002770, 0x811B36A);
        SYNC_CHECK(0x811B36A, R5);
        lr = LR;
        RET_ASSERT(0x811B36A);
    }
    /* 0811B36A: mov r0, #0 */
    r0 = 0;
    /* 0811B36C: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811B370 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x811B370);
        SYNC_CHECK(0x811B370, R1, R5);
        lr = LR;
        RET_ASSERT(0x811B370);
    }
    /* 0811B370: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x811B374 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x811B374);
        SYNC_CHECK(0x811B374, R5);
        lr = LR;
        RET_ASSERT(0x811B374);
    }
    /* 0811B374: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x811B378 | 1u;
        CALL_LEAF(sprite_noShadow, 0x811B378);
        SYNC_CHECK(0x811B378, R5);
        lr = LR;
        RET_ASSERT(0x811B378);
    }
    /* 0811B378: mov r0, #0 */
    r0 = 0;
    /* 0811B37A: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x811B37E | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x811B37E);
        SYNC_CHECK(0x811B37E, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811B37E);
    }
    /* 0811B37E: ldr r0, off_811B3A8 // =0x210 */
    r0 = 0x210;
    /* 0811B380: bl slotList_storeHalfwordAndClearField_800306C */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811B384 | 1u;
        CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811B384);
        SYNC_CHECK(0x811B384, R1, R5);
        lr = LR;
        RET_ASSERT(0x811B384);
    }
    /* 0811B384: mov r0, #2 */
    r0 = 2;
    /* 0811B386: bl sprite_setSubRecordFieldA_8003060 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811B38A | 1u;
        CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811B38A);
        SYNC_CHECK(0x811B38A, R1, R5);
        lr = LR;
        RET_ASSERT(0x811B38A);
    }
    /* 0811B38A: mov r0, #0xa */
    r0 = 0xA;
    /* 0811B38C: bl sprite_setSubEntryPaletteBank_800304A */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x811B390 | 1u;
        CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811B390);
        SYNC_CHECK(0x811B390, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811B390);
    }
    /* 0811B390: mov r0, #0 */
    r0 = 0;
    /* 0811B392: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811B396 | 1u;
        CALL_LEAF(sprite_setPalette, 0x811B396);
        SYNC_CHECK(0x811B396, R1, R5);
        lr = LR;
        RET_ASSERT(0x811B396);
    }
    /* 0811B396: mov r0, #4 */
    r0 = 4;
    /* 0811B398: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811B39A: mov r0, #0x20 */
    r0 = 0x20;
    /* 0811B39C: mov r1, #0x50 */
    r1 = 0x50;
    /* 0811B39E: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x811B3A2 | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x811B3A2);
        SYNC_CHECK(0x811B3A2, R5);
        lr = LR;
        RET_ASSERT(0x811B3A2);
    }
    /* 0811B3A2: bl object_dispatchTypeUpdate */
    {
        LR = (u32)0x811B3A6 | 1u;
        CALL_LEAF(object_dispatchTypeUpdate, 0x811B3A6);
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x811B3A6);
    }
    /* 0811B3A6: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_initType23Sprite_typed(u32 a4, u32 object_state_struct, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11,
                                         u32 a12) {
    R4 = a4;
    R5 = object_state_struct;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_object_initType23Sprite);
    LR = return_address;
    return R0;
}

/*
 * object_initType23Sprite(r4 = a4, r5 = object_state_struct, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12
 * = a12) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next object_initType23Sprite(void) {
    R0 = object_initType23Sprite_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── object_dispatchTypeUpdate ── */
/*
 * object_dispatchTypeUpdate: Object update step: dispatches the object's per-type behavior handler from a jump
 * table, then refreshes its sprite.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811B3B0-0811B3CC THUMB, bn6f asm32.s:29191). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_dispatchTypeUpdate_typed) */
static Next L_object_dispatchTypeUpdate(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811B3B0:;
    /* 0811B3B0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811B3B2: ldr r0, off_811B3C4 // =off_811B3C8 */
    r0 = A_off_811B3C8;
    /* 0811B3B4: ldrb r1, [r5,#9] */
    r1 = LD8(r5 + 9);
    /* 0811B3B6: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811B3B8: mov lr, pc */
    lr = 0x811B3BC;
    /* 0811B3BA: bx r0 */
    {
        u32 x_ = r0;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x811B3BC, 0)) {
            RET_MISMATCH(0x811B3BC);
        }
    }
    /* 0811B3BC: bl sprite_update */
    {
        SYNC_SNAP(R5) LR = (u32)0x811B3C0 | 1u;
        CALL_LEAF(sprite_update, 0x811B3C0);
        SYNC_CHECK(0x811B3C0, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811B3C0);
    }
    /* 0811B3C0: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 object_dispatchTypeUpdate_typed(u32 a2, u32 a3, u32 a4, u32 object_struct, u32 a6, u32 a7, u32 a8, u32 a9,
                                           u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = object_struct;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_object_dispatchTypeUpdate);
    LR = return_address;
    return R0;
}

/*
 * object_dispatchTypeUpdate(r2 = a2, r3 = a3, r4 = a4, r5 = object_struct, r6 = a6, r7 = a7, r8 = a8, r9 = a9,
 * r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_dispatchTypeUpdate(void) {
    R0 = object_dispatchTypeUpdate_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── sprite_setUnk0x2cByR6Index_811B3CC ── */
/*
 * sprite_setUnk0x2cByR6Index_811B3CC: Proposed name: object_refreshSpriteFieldByType_811B3CC. Writes a per-type value from a small
 * table into the object's sprite field 0x2c to refresh its sprite
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811B3CC-0811B3EC THUMB, bn6f asm32.s:29210). Contract: inputs r5 r6 lr; outputs nz c v r0 r1 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811B3CC_typed) */
static Next L_sprite_setUnk0x2cByR6Index_811B3CC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, lr = LR;
L_0811B3CC:;
    /* 0811B3CC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811B3CE: ldr r0, off_811B3DC // =byte_811B3E0 */
    r0 = A_byte_811B3E0;
    /* 0811B3D0: ldrh r1, [r6,#0x26] */
    r1 = LD16(r6 + 0x26);
    /* 0811B3D2: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 0811B3D4: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811B3D6: bl sprite_setUnk0x2c */
    {
        R0 = r0;
        SYNC_SNAP(R1, R6) LR = (u32)0x811B3DA | 1u;
        CALL_LEAF(sprite_setUnk0x2c, 0x811B3DA);
        SYNC_CHECK(0x811B3DA, R1, R6);
        lr = LR;
        RET_ASSERT(0x811B3DA);
    }
    /* 0811B3DA: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r6, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_811B3CC_typed(u32 a5, u32 a6) {
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_sprite_setUnk0x2cByR6Index_811B3CC);
    LR = return_address;
    return R0;
}

/*
 * sprite_setUnk0x2cByR6Index_811B3CC(r5 = a5, r6 = a6) -> r0. The other results its contract lists (nz c v r1 r3 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_setUnk0x2cByR6Index_811B3CC(void) {
    R0 = sub_811B3CC_typed(R5, R6);
    return DONE;
}

/* ── submenu_resetSpriteScale_811B3EC ── */
/*
 * submenu_resetSpriteScale_811B3EC: Proposed name: submenu_resetSpriteScale_811B3EC. Clears the scale counter
 * of a submenu object's sprite and makes it unscalable, so it is drawn unscaled.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811B3EC-0811B3F4 THUMB, bn6f asm32.s:29228). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is submenu_resetSpriteScale_811B3EC_typed) */
static Next L_submenu_resetSpriteScale_811B3EC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0811B3EC:;
    /* 0811B3EC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811B3EE: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x811B3F2 | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811B3F2);
        lr = LR;
        RET_ASSERT(0x811B3F2);
    }
    /* 0811B3F2: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 submenu_resetSpriteScale_811B3EC_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_submenu_resetSpriteScale_811B3EC);
    LR = return_address;
    return R0;
}

/*
 * submenu_resetSpriteScale_811B3EC(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next submenu_resetSpriteScale_811B3EC(void) {
    R0 = submenu_resetSpriteScale_811B3EC_typed(R5);
    return DONE;
}

/* ── object_dispatchFrameUpdate_811B3F4 ── */
/* Dispatch one object's per-frame update handler through the jump table
 * jt_811B408. The selector byte at [object+8] picks one of three handlers;
 * each handler is entered with its own entry address in r0 and the selector
 * byte in r1, exactly as the original's `bx r0` sets things up.
 *
 * register form: the call goes through a code address taken from the jump
 * table (mov lr, pc; bx r0), so there is no typed wrapper for the handlers.
 * The callee leaves r2, r3, r5, r10 and r11 behind for the caller. */
static void run_object_update(S2008450 *object) {
    u32 selector = LD8((u32)(uintptr_t)object + 8);
    u32 handler = LD32(A_jt_811B408 + selector);

    R0 = handler; /* handlers expect their own entry address in r0 */
    R1 = selector;
    GUEST_CALL_ADDR(handler);
}

/* object_dispatchFrameUpdate_811B3F4: jump-table dispatch to an object's update handler.
 * Outputs r2/r3/r5/r10/r11 are simply whatever the handler leaves behind;
 * the flags are clobbers and are not propagated. */
Next object_dispatchFrameUpdate_811B3F4(void) {
    run_object_update(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── gui_initSprite0x2C_811B414 ── */
/* Register-form helpers for external game functions called during GUI sprite setup. */

/* register form: calls initGuiSprite_8002770 outside this file, which has no typed C interface yet */
static void call_initGuiSprite_sub_811B414(u32 sprite_id, u32 a2) {
    R0 = sprite_id;
    R1 = a2;
    GUEST_CALL(initGuiSprite_8002770);
}

/* register form: calls getPetNaviStatus_80101F8 outside this file, which has no typed C interface yet */
static u32 call_getAnimationId(void) {
    GUEST_CALL(getPetNaviStatus_80101F8);
    return R0;
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_setAnimation_sub_811B414(u32 anim_id) {
    R0 = anim_id;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_loadAnimationData_sub_811B414(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void call_noShadow_sub_811B414(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void call_setPalette_sub_811B414(u32 pal) {
    R0 = pal;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void call_setPriority_sub_811B414(u32 pri) {
    R0 = pri;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void call_slotList_storeHalfword_sub_811B414(u32 value) {
    R0 = value;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void call_setSubEntryPaletteBank(u32 bank) {
    R0 = bank;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void call_setSubRecordFieldA_sub_811B414(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls sprite_updateWrapper_811B45C outside this file, which has no typed C interface yet */
static void call_updateWrapper(void) {
    GUEST_CALL(sprite_updateWrapper_811B45C);
}

/* Initialize GUI sprite #0x2c (Navi panel element):
 * set active flag, create sprite, load animation, configure palette/priority,
 * write slot-list halfword, set sub-entry attributes, then update the wrapper. */
static void init_guisprite_2c(u32 gui_arg, S2008450 *state_ptr) {
    /* Mark the slot active */
    state_ptr->Flags = 1;

    /* Create and configure the sprite */
    call_initGuiSprite_sub_811B414(0x2c, gui_arg);
    u32 anim = call_getAnimationId();
    call_setAnimation_sub_811B414(anim);
    call_loadAnimationData_sub_811B414();
    call_noShadow_sub_811B414();
    call_setPalette_sub_811B414(0);
    call_setPriority_sub_811B414(2);

    /* Store 0xc0 halfword in the OAM slot list */
    call_slotList_storeHalfword_sub_811B414(0xc0);

    /* Sub-entry palette bank = 6, record field = 4 */
    call_setSubEntryPaletteBank(6);
    call_setSubRecordFieldA_sub_811B414(4);

    /* Mark sub-slot type in the state structure */
    state_ptr->CurState = 4;

    /* Final sprite wrapper update (leaves r0 and flags in emulated regs) */
    call_updateWrapper();
}

/* gui_initSprite0x2C_811B414(r1 = gui_arg, r5 = state_ptr, r4/r6 preserved) -> r0 (from wrapper update), nzcv from callee */
Next gui_initSprite0x2C_811B414(void) {
    init_guisprite_2c(R1, G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_updateWrapper_811B45C ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Advances the sprite of the given object by running the sprite frame update on it,
 * and hands the update's results back to the caller. */
SpriteUpdateResult sprite_update_wrapper(ObjectHeader *header) {
    return sprite_update_frame(header);
}

/* Sprite update wrapper: runs the sprite frame update on the current object and
 * passes its results straight back to the caller. */
Next sprite_updateWrapper_811B45C(void) {
    SpriteUpdateResult result = sprite_update_wrapper(G(ObjectHeader, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_clearSpriteScaleState_811B464 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_clearSpriteScaleState_811B464(
    S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Clear the scale counter of the object's sprite and make it unscalable.
 * The original is a tail-style wrapper: it calls the sprite routine and then returns
 * to its saved caller. The sprite routine leaves all results in the registers. */
static void object_clearSpriteScaleState(S2008450 *object) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_clearSpriteScaleState_811B464(object);
}

/* object_clearSpriteScaleState_811B464(r5 = object) -> r0..r7, flags, lr as left by the sprite routine.
 * Return goes to the entry LR. The original leaves LR as the callee set it;
 * this port restores the entry LR for the return, so the final LR value needs checking. */
Next object_clearSpriteScaleState_811B464(void) {
    u32 return_address = LR;
    object_clearSpriteScaleState(G(S2008450, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordsIfExists_811B46C ── */
StructEntryLookup lookup_struct_entry(u32 index);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Look up the sprite by id; if its entry is in use, set its screen coordinates. */
void set_sprite_coords_if_found(u32 x, u32 y, u32 sprite_id) {
    StructEntryLookup entry = lookup_struct_entry(sprite_id);
    if (entry.flagByte == 0) {
        return;
    }

    set_sprite_coordinates(x, y, entry.address);
}

/* sprite_setCoordsIfExists_811B46C(r0 = x, r1 = y, r2 = sprite id):
 * move a sprite only if the id resolves to a live entry. */
Next sprite_setCoordsIfExists_811B46C(void) {
    u32 saved_r5 = R5;
    set_sprite_coords_if_found(R0, R1, R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplaySetEntryStatus_811B48C ── */
/* Status bytes this function writes to an entry of eStructArr2008450. */
enum { ENTRY_STATUS_IN_USE = 1, ENTRY_STATUS_IN_USE_FLAGGED = 0x23 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u8 *address;
    bool z;
} call_getStructFrom2008450_result_sub_811B48C;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811B48C call_getStructFrom2008450_sub_811B48C(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811B48C){G(u8, result.address), result.flagByte == 0};
}

/* Set the status byte of entry `target`: flagged in-use if flag is nonzero, else plain in-use.
 * Does nothing when the entry's current status byte is zero. */
void store_status_byte(u32 flag, u32 target) {
    call_getStructFrom2008450_result_sub_811B48C found = call_getStructFrom2008450_sub_811B48C(target);
    if (found.z) {
        return;
    }
    u8 status = (flag != 0) ? ENTRY_STATUS_IN_USE_FLAGGED : ENTRY_STATUS_IN_USE;
    *found.address = status;
}

/* Adapter: set the status of one entry from the caller's flag and entry index. */
Next battle_petNaviDisplaySetEntryStatus_811B48C(void) {
    store_status_byte(R0, R1);
    RETURN_TO_CALLER();
}

/* ── object_runCurStateHandler_811B4AC ── */
/* the handlers of jt_811B4C0 (typed functions, called directly) */
void init_variant_row_sprite(S2008450 *obj, u32 r7_in, u32 r8_in, u32 r9_in, u32 r11_in, u32 r12_in);
void sprite_run_state(S2008450 *sprite);
void forward_to_sprite_clear(S2008450 *sprite);
/* Selectors of jt_811B4C0 (a byte offset; the ROM words, in order: 0x0811b4cd, 0x0811b571, 0x0811b6d9). */
enum {
    RUN_OBJECT_INIT_VARIANT_ROW_SPRITE = 0,
    RUN_SPRITE_UPDATE_STATE_DISPATCH = 4,
    RUN_SPRITE_MAKE_OBJECT_UNSCALABLE_811B6D8 = 8,
};

/* Picks the handler from A_jt_811B4C0 using the byte at +8 of the object, then calls it.
 * The handler returns straight to our caller, so nothing is done afterwards. */
static void dispatch_object_handler_sub_811B4AC(S2008450 *object, u32 r8_in, u32 r9_in, u32 r11_in) {
    u32 index = object->CurState;
    switch (index) {
    case RUN_OBJECT_INIT_VARIANT_ROW_SPRITE:
        init_variant_row_sprite(object, 0, r8_in, r9_in, r11_in, 0);
        break;
    case RUN_SPRITE_UPDATE_STATE_DISPATCH:
        sprite_run_state(object);
        break;
    case RUN_SPRITE_MAKE_OBJECT_UNSCALABLE_811B6D8:
        forward_to_sprite_clear(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2023b500) */
        break;
    }
}

/* object_runCurStateHandler_811B4AC: 0811B4AC-0811B4CC THUMB, bn6f asm32.s:29362
 * Dispatches on the object in r5. Results and flags come from the handler's own return. */
Next object_runCurStateHandler_811B4AC(void) {
    dispatch_object_handler_sub_811B4AC(G(S2008450, R5), R8, R9, R11);
    RETURN_TO_CALLER();
}

/* ── object_initVariantRowSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6;
} call_initGuiSprite_8002770_result_object_initVariantRowSprite;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_object_initVariantRowSprite
call_initGuiSprite_8002770_object_initVariantRowSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_object_initVariantRowSprite){R4, R5, R6};
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_initVariantRowSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct {
    u32 r2, r4, r5;
} call_sprite_loadAnimationData_result_object_initVariantRowSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initVariantRowSprite
call_sprite_loadAnimationData_object_initVariantRowSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initVariantRowSprite){R2, R4, R5};
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_object_initVariantRowSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct {
    u32 r2;
} call_sprite_setPriority_8002E14_result_object_initVariantRowSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initVariantRowSprite
call_sprite_setPriority_8002E14_object_initVariantRowSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initVariantRowSprite){R2};
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initVariantRowSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct {
    u32 r2;
} call_sprite_setSubEntryPaletteBank_800304A_result_object_initVariantRowSprite;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initVariantRowSprite
call_sprite_setSubEntryPaletteBank_800304A_object_initVariantRowSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initVariantRowSprite){R2};
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_object_initVariantRowSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct {
    u32 r3;
    bool z, n, c, v;
} call_sprite_setCoordinates_result_object_initVariantRowSprite;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_object_initVariantRowSprite
call_sprite_setCoordinates_object_initVariantRowSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_object_initVariantRowSprite){R3, ZERO_FLAG(), NEGATIVE_FLAG(),
                                                                           CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_sprite_updateStateDispatch_result;
/* register form: generated wrapper: sprite_updateStateDispatch has no typed C interface yet */
static inline call_sprite_updateStateDispatch_result call_sprite_updateStateDispatch(u32 r2, u32 r3, u32 r4, u32 r5,
                                                                                     u32 r6, u32 r7, u32 r8, u32 r9,
                                                                                     u32 r11, u32 r12) {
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
    GUEST_CALL(sprite_updateStateDispatch);
    return (call_sprite_updateStateDispatch_result){R0,
                                                    R1,
                                                    R2,
                                                    R3,
                                                    R4,
                                                    R5,
                                                    R6,
                                                    R7,
                                                    R8,
                                                    R9,
                                                    R10,
                                                    R11,
                                                    R12,
                                                    ZERO_FLAG(),
                                                    NEGATIVE_FLAG(),
                                                    CARRY_FLAG(),
                                                    OVERFLOW_FLAG()};
}

/* Initialises a variant row sprite object at r5. The row index at +4 selects
 * the slot list entry, the palette bank, and the X offset for the sprite.
 * The original leaves r7..r12 untouched, so the adapter passes them through
 * to sprite_updateStateDispatch. */
void init_variant_row_sprite(S2008450 *obj, u32 r7_in, u32 r8_in, u32 r9_in, u32 r11_in, u32 r12_in) {
    call_initGuiSprite_8002770_result_object_initVariantRowSprite gui;
    call_sprite_loadAnimationData_result_object_initVariantRowSprite anim;
    call_sprite_setCoordinates_result_object_initVariantRowSprite coords;
    u32 row_index, halfword_offset, slot_list_entry, r4, r6, r3;
    u16 x_offset;

    /* Mark the object as a variant row sprite. */
    obj->Flags = 0x23;

    gui = call_initGuiSprite_8002770_object_initVariantRowSprite(0x25, A_unk_2024290, (uintptr_t)obj);
    obj = G(S2008450, gui.r5);
    r6 = gui.r6;

    call_sprite_setAnimation_object_initVariantRowSprite(1, (uintptr_t)obj);

    anim = call_sprite_loadAnimationData_object_initVariantRowSprite((uintptr_t)obj);
    obj = G(S2008450, anim.r5);
    r4 = anim.r4;

    call_sprite_noShadow_object_initVariantRowSprite((uintptr_t)obj);
    call_sprite_setPriority_8002E14_object_initVariantRowSprite(3, (uintptr_t)obj);

    /* Slot list entry chosen by the row index at +4 (word table, 4 bytes each). */
    row_index = obj->Param1;
    slot_list_entry = off_811B530[row_index];
    call_slotList_storeHalfwordAndClearField_800306C_object_initVariantRowSprite(slot_list_entry, (uintptr_t)obj);

    /* Palette bank for this row. */
    row_index = obj->Param1;
    call_sprite_setSubEntryPaletteBank_800304A_object_initVariantRowSprite(row_index, (uintptr_t)obj);
    call_sprite_setSubRecordFieldA_8003060_object_initVariantRowSprite(3, (uintptr_t)obj);

    /* Reset the animation/state bytes. */
    obj->CurState = 4;
    obj->CurAction = 0;
    obj->CurPhase = 0;

    /* X offset for this row (halfword table, 2 bytes each), stored at +0x14. */
    row_index = obj->Param1;
    halfword_offset = row_index << 1;
    x_offset = byte_811B55C[halfword_offset / sizeof(*byte_811B55C)];
    obj->PosY = x_offset;

    coords = call_sprite_setCoordinates_object_initVariantRowSprite(0xB0, x_offset, (uintptr_t)obj);
    r3 = coords.r3;

    /* Final state update. r2 is the halfword offset, r3 the coordinate result,
     * r4 and r6 are the values the earlier calls returned. */
    call_sprite_updateStateDispatch(halfword_offset, r3, r4, (uintptr_t)obj, r6, r7_in, r8_in, r9_in, r11_in, r12_in);
}

Next object_initVariantRowSprite(void) {
    init_variant_row_sprite(G(S2008450, R5), R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sprite_updateStateDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6, r7;
} call_sprite_updateFlashShader_result;
/* register form: generated wrapper: sprite_updateFlashShader has no typed C interface yet */
static inline call_sprite_updateFlashShader_result call_sprite_updateFlashShader(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_updateFlashShader);
    return (call_sprite_updateFlashShader_result){R4, R5, R6, R7};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5;
    bool z, n, c, v;
} call_sprite_update_result_sprite_updateStateDispatch;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_updateStateDispatch call_sprite_update_sprite_updateStateDispatch(
    S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_updateStateDispatch){
        R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Byte offset of the sprite's state index within the sprite object. */
#define SPRITE_STATE_INDEX_OFFSET 9

/* Call the state handler at a code address (Thumb bit included, passed through
 * unchanged). The sprite stays in r5 for the handler. */
static void call_state_handler_sprite_updateStateDispatch(
    u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Run the state handler selected by the sprite's state index, then the flash
 * shader update and the generic sprite update. The index is a byte offset into
 * the jump table, not a scaled entry number. The results come from
 * sprite_update, which its wrapper leaves in the output registers. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void sprite_run_state(S2008450 *sprite) {
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)sprite;
    u32 state_index = sprite->CurAction;
    u32 handler = jt_811B58C[state_index / sizeof(*jt_811B58C)];

    call_state_handler_sprite_updateStateDispatch(handler);
    call_sprite_updateFlashShader((uintptr_t)sprite);
    call_sprite_update_sprite_updateStateDispatch(sprite);
}

/* sprite_updateStateDispatch(r5 = sprite) -> results left by sprite_update */
Next sprite_updateStateDispatch(void) {
    sprite_run_state(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateSpriteSetupHandler ── */
u32 update_object_state_sub_811B6E0(S2008450 *obj);
void load_queued_text_glyph(Rec_load_queued_text_glyph_glyphObj *glyphObj);
text_entry_regs text_render_list_entry(u32 r4, S2008450 *list_entry, u32 r6, u32 r7);
SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite);
SpriteTransformResult apply_state_sprite_transform(S2008450 *sprite, u32 entryR1, u32 entryR2, u32 entryR4, u32 entryR6,
                                                   u32 entryR7);

/* Values this handler stores in the object's phase and action bytes. */
enum {
    SPRITE_SETUP_PHASE_RUN = 4,  /* first visit done: the next visit runs the setup */
    SPRITE_SETUP_ACTION_DONE = 4 /* action the object moves to once its sprite is set up */
};

/* The first visit only arms the phase; the next one loads the text glyph, draws the list entry,
 * configures and transforms the sprite, then advances the object's action. */
static void run_state_sprite_setup(S2008450 *obj, u32 carried_a, u32 carried_b, u32 carried_c) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = SPRITE_SETUP_PHASE_RUN;
        return;
    }

    update_object_state_sub_811B6E0(obj);
    load_queued_text_glyph((Rec_load_queued_text_glyph_glyphObj *)obj);

    /* Every step keeps the object and the carried values, so they are reused as they are. */
    text_render_list_entry(carried_a, obj, carried_b, carried_c);
    setup_object_sprite_from_entry(obj);
    /* The two zeros stand for leftovers of the earlier steps, which this handler does not use. */
    apply_state_sprite_transform(obj, 0, 0, carried_a, carried_b, carried_c);

    obj->CurAction = SPRITE_SETUP_ACTION_DONE;
    obj->CurPhase = 0;
}

Next battle_stateSpriteSetupHandler(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    run_state_sprite_setup(G(S2008450, savedR5), savedR4, savedR6, savedR7);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sprite_runPhaseHandlerAndCopyHalf14_811B5C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    Rec_copy_field_to_record_record *r0;
    bool c, v;
} call_sub_811B984_result_sub_811B5C0;
/* register form: generated wrapper: object_getSubRecordFromByte2_811B984 has no typed C interface yet */
static inline call_sub_811B984_result_sub_811B5C0 call_sub_811B984_sub_811B5C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getSubRecordFromByte2_811B984);
    return (call_sub_811B984_result_sub_811B5C0){G(Rec_copy_field_to_record_record, R0), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Calls the slot handler whose address is `handler`. The original passes the handler
 * address in r0, the slot index in r1, and the object in r5, then calls through
 * `mov lr, pc; bx r0`. The return value is unused (the record call overwrites r0).
 * Register form: the handler's arguments live in r0, r1 and r5 and the call goes
 * through a code address, so the helper sets those registers before GUEST_CALL_ADDR. */
static void call_slot_handler(u32 handler, u32 slot, u32 obj) {
    R0 = handler;
    R1 = slot;
    R5 = obj;
    GUEST_CALL_ADDR(handler);
}

/* Two results of the copy: the record that object_getSubRecordFromByte2_811B984 returned, and the value copied into it. */

/* Runs the handler selected by the object's slot byte, builds the record for the object,
 * and stores the object's signed halfword at +0x14 into the record at +0xE. */
static void copy_field_to_record(S2008450 *obj) {
    u32 slot = obj->CurPhase;                             /* per-object slot byte */
    u32 handler = jt_811B5DC[slot / sizeof(*jt_811B5DC)]; /* handler address from the jump table */

    call_slot_handler(handler, slot, (uintptr_t)obj);

    Rec_copy_field_to_record_record *record =
        call_sub_811B984_sub_811B5C0((uintptr_t)obj).r0; /* record returned by object_getSubRecordFromByte2_811B984 */
    u32 value = obj->PosY;                               /* signed halfword, sign-extended */
    record->unk_0E = value;
}

Next sprite_runPhaseHandlerAndCopyHalf14_811B5C0(void) {
    copy_field_to_record(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_applyStateSpriteTransformThunk ── */
SpriteTransformResult apply_state_sprite_transform(S2008450 *sprite, u32 entryR1, u32 entryR2, u32 entryR4, u32 entryR6,
                                                   u32 entryR7);

/* Thunk for the sprite's state-driven transform (position offset or scale-in):
 * it only forwards the sprite and the incoming values to the per-frame update.
 * Nothing the update returns is needed by this function's callers. */
static void sprite_applyStateSpriteTransform_forward(S2008450 *sprite, u32 secondValue, u32 thirdValue, u32 keptFirst,
                                                     u32 keptSecond, u32 keptThird) {
    apply_state_sprite_transform(sprite, secondValue, thirdValue, keptFirst, keptSecond, keptThird);
}

/* sprite_applyStateSpriteTransformThunk: forward to sprite_applyStateSpriteTransform, then return to caller. */
Next sprite_applyStateSpriteTransformThunk(void) {
    sprite_applyStateSpriteTransform_forward(G(S2008450, R5), R1, R2, R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_easeObjectField14Toward16_811B5FC ── */
u32 ease_toward(u32 current, u32 target);

enum {
    PHASE_ARRIVED = 8,     /* actor phase once the value has reached its target */
    ARRIVED_STEP_TIMER = 2 /* step timer set together with that phase */
};

/* Move the actor's current value one step toward its target.
 * On arrival, also set the arrived phase and step timer. */
static void ease_actor_toward_target(S2008450 *actor) {
    /* The target goes in as the first argument, the current value as the second. */
    actor->PosY = ease_toward(actor->TargetPos, actor->PosY);

    /* Both values are read again after the call. */
    if (actor->TargetPos != actor->PosY) {
        return;
    }

    /* Arrived: mark the actor. */
    actor->CurPhase = PHASE_ARRIVED;
    actor->StepTimer = ARRIVED_STEP_TIMER;
}

Next battle_easeObjectField14Toward16_811B5FC(void) {
    ease_actor_toward_target(G(S2008450, R5));
    /* The original leaves the offsets of the target and current values behind. */
    R4 = 0x16;
    R6 = 0x14;
    RETURN_TO_CALLER();
}

/* ── battle_updatePopupDelay ── */
u32 update_object_state_sub_811B6E0(S2008450 *obj);
void load_queued_text_glyph(Rec_load_queued_text_glyph_glyphObj *glyphObj);
text_entry_regs text_render_list_entry(u32 carried_a, S2008450 *list_entry, u32 carried_b, u32 carried_c);
SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite);

/* Count down the popup's display delay. While time remains, nothing else happens.
 * When it runs out, show the popup at its saved position, clear its phase and
 * rebuild its row sprite, text glyphs, list row and object sprite.
 * The carried values are only handed on to the list-row renderer. */
static void popup_delay_step(S2008450 *popup, u32 carried_a, u32 carried_b, u32 carried_c) {
    u16 timer = popup->StepTimer;

    popup->StepTimer = timer - 1;
    if (timer > 1) {
        return;
    }

    popup->PosY = popup->PosX;
    popup->CurPhase = 0;

    update_object_state_sub_811B6E0(popup);
    load_queued_text_glyph((Rec_load_queued_text_glyph_glyphObj *)popup);
    text_render_list_entry(carried_a, popup, carried_b, carried_c);
    setup_object_sprite_from_entry(popup);
}

/* battle_updatePopupDelay: r5 = popup object */
Next battle_updatePopupDelay(void) {
    popup_delay_step(G(S2008450, R5), R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── object_scaleGrowStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7;
} call_sprite_setScaleParameters_result_object_scaleGrowStep;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result_object_scaleGrowStep
call_sprite_setScaleParameters_object_scaleGrowStep(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result_object_scaleGrowStep){R1, R2, R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r1, r2, r5;
} call_sprite_makeUnscalable_result_object_scaleGrowStep;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result_object_scaleGrowStep call_sprite_makeUnscalable_object_scaleGrowStep(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result_object_scaleGrowStep){R1, R2, R5};
}

typedef struct {
    u32 r3;
} call_sprite_setUnk0x2c_result_object_scaleGrowStep;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_object_scaleGrowStep call_sprite_setUnk0x2c_object_scaleGrowStep(u32 r0,
                                                                                                             u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_object_scaleGrowStep){R3};
}

typedef struct {
    u32 r2;
} call_sub_811B6E0_result_object_scaleGrowStep;
/* register form: generated wrapper: battle_setObjectByte0ByCountAndPos_811B6E0 has no typed C interface yet */
static inline call_sub_811B6E0_result_object_scaleGrowStep call_sub_811B6E0_object_scaleGrowStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_setObjectByte0ByCountAndPos_811B6E0);
    return (call_sub_811B6E0_result_object_scaleGrowStep){R2};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_loadQueuedTextGlyph_result_object_scaleGrowStep;
/* register form: generated wrapper: battle_loadQueuedTextGlyph has no typed C interface yet */
static inline call_battle_loadQueuedTextGlyph_result_object_scaleGrowStep
call_battle_loadQueuedTextGlyph_object_scaleGrowStep(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_loadQueuedTextGlyph);
    return (call_battle_loadQueuedTextGlyph_result_object_scaleGrowStep){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_text_renderListEntry_result_object_scaleGrowStep;
/* register form: generated wrapper: text_renderListEntry has no typed C interface yet */
static inline call_text_renderListEntry_result_object_scaleGrowStep call_text_renderListEntry_object_scaleGrowStep(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(text_renderListEntry);
    return (call_text_renderListEntry_result_object_scaleGrowStep){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
    bool z, n, c, v;
} call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep;
/* register form: generated wrapper: battle_setupObjectSpriteFromEntry has no typed C interface yet */
static inline call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep
call_battle_setupObjectSpriteFromEntry_object_scaleGrowStep(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_setupObjectSpriteFromEntry);
    return (call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep){
        R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* object_scaleGrowStep: 0811B648-0811B6B8 THUMB (bn6f). Entries: object_scaleGrowStep (grow, head at
 * 0811B648) and loc_811B66C (shrink). */

typedef struct {
    u32 r0;
    u32 cmp_a, cmp_b;
    u32 nz_value;
} ScaleStepResult;

typedef struct {
    u32 a, b;
} CmpOperands_object_scaleGrowStep;

static CmpOperands_object_scaleGrowStep cmp_operands_for_cv_object_scaleGrowStep(bool c, bool v) {
    CmpOperands_object_scaleGrowStep o;
    if (c) {
        if (v) {
            o.a = 0x80000000u;
            o.b = 1;
        } /* C=1, V=1 */
        else {
            o.a = 0;
            o.b = 0;
        } /* C=1, V=0 */
    } else {
        if (v) {
            o.a = 0x7FFFFFFFu;
            o.b = 0x80000000u;
        } /* C=0, V=1 */
        else {
            o.a = 0;
            o.b = 1;
        } /* C=0, V=0 */
    }
    return o;
}

/* Result r0 plus flags taken from a callee's wrapper. */
static ScaleStepResult result_with_callee_flags(u32 r0, bool z, bool n, bool c, bool v) {
    ScaleStepResult res;
    CmpOperands_object_scaleGrowStep cv = cmp_operands_for_cv_object_scaleGrowStep(c, v);
    res.r0 = r0;
    res.cmp_a = cv.a;
    res.cmp_b = cv.b;
    /* N is bit 31 of the value and Z is value == 0, so pick a value with those bits. */
    res.nz_value = n ? 0x80000000u : (z ? 0u : 1u);
    return res;
}

/* Stores the new scale byte at obj+0x12, applies it to the sprite, and returns
 * the byte the game reads back. */
static u32 apply_object_scale(S2008450 *obj, u32 scale) {
    obj->Scale = scale;
    call_sprite_setScaleParameters_object_scaleGrowStep(0, 0x40, scale, (u32)(uintptr_t)obj);
    return obj->Scale;
}

/* Grow step: the scale rises by 0x30 per frame, capped at 0xFF. At full size
 * the timer at obj+0x0A is set to 0x10. */
static ScaleStepResult scale_grow_step(S2008450 *obj) {
    ScaleStepResult res;
    u32 scale = (u32)obj->Scale + 0x30;
    if (scale >= 0xFF) {
        scale = 0xFF;
    }

    u32 now = apply_object_scale(obj, scale);
    res.r0 = now;
    if (now != 0xFF) {
        res.cmp_a = now;
        res.cmp_b = 0xFF;
        res.nz_value = now - 0xFF;
        return res;
    }

    obj->CurPhase = 0x10;
    res.r0 = 0x10;
    res.cmp_a = 0xFF;
    res.cmp_b = 0xFF;
    res.nz_value = 0x10;
    return res;
}

/* Shrink step: the scale falls by 0x30 per frame, floored at 0x40. When it
 * reaches 0x40 the object is finished and its sprite is made unscalable. */
static ScaleStepResult scale_shrink_step(S2008450 *obj) {
    ScaleStepResult res;
    s32 scale = (s32)obj->Scale - 0x30;
    if (scale <= 0x40) {
        scale = 0x40;
    }

    u32 now = apply_object_scale(obj, (u32)scale);
    res.r0 = now;
    if (now != 0x40) {
        res.cmp_a = now;
        res.cmp_b = 0x40;
        res.nz_value = now - 0x40;
        return res;
    }

    /* Finished: copy obj+0x10 to obj+0x14, clear the timer and the global flag byte. */
    obj->PosY = LDS16((u32)(uintptr_t)obj + 0x10);
    obj->CurPhase = 0;
    unk_2037780.unk_0C = 0;

    call_sprite_makeUnscalable_object_scaleGrowStep((u32)(uintptr_t)obj);
    call_sprite_setUnk0x2c_object_scaleGrowStep(0, (u32)(uintptr_t)obj);
    call_sub_811B6E0_object_scaleGrowStep((u32)(uintptr_t)obj);
    call_battle_loadQueuedTextGlyph_object_scaleGrowStep(obj);
    call_text_renderListEntry_object_scaleGrowStep((u32)(uintptr_t)obj);

    /* The last callee sets the r0 and flags this function returns. */
    call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep done =
        call_battle_setupObjectSpriteFromEntry_object_scaleGrowStep(obj);
    return result_with_callee_flags(done.r0, done.z, done.n, done.c, done.v);
}

/* Entry at object_scaleGrowStep: grow step. Its push/pop of lr is balanced
 * within the function, so RETURN_TO_CALLER is correct. */
Next object_scaleGrowStep(void) {
    ScaleStepResult res = scale_grow_step(G(S2008450, R5));
    R0 = res.r0;
    RETURN_TO_CALLER();
}

/* Entry at loc_811B66C: shrink step. This code pushes and pops its own lr,
 * so it pops nothing from the caller's frame and RETURN_TO_CALLER is correct. */
Next loc_811B66C(void) {
    ScaleStepResult res = scale_shrink_step(G(S2008450, R5));
    R0 = res.r0;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    SET_FLAGS_NZ(res.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_initQueuedTextObject_811B6B8 ── */
u32 update_object_state_sub_811B6E0(S2008450 *obj);
void load_queued_text_glyph(Rec_load_queued_text_glyph_glyphObj *glyphObj);
text_entry_regs text_render_list_entry(u32 carried_a, S2008450 *list_entry, u32 carried_b, u32 carried_c);
SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite);

/* Initialises a queued text entry: resets its phase, updates its shown state, loads its text glyph,
 * draws its list row and sets up its sprite, then clears a byte of the shared block unk_2037780.
 * The carried values are only handed on to the list-row renderer. */
static void finish_text_entry_setup(u32 carried_a, S2008450 *entry, u32 carried_b, u32 carried_c) {
    entry->CurPhase = 0;
    update_object_state_sub_811B6E0(entry);
    load_queued_text_glyph((Rec_load_queued_text_glyph_glyphObj *)entry);
    text_render_list_entry(carried_a, entry, carried_b, carried_c);
    setup_object_sprite_from_entry(entry);
    unk_2037780.unk_0C = 0;
}

Next battle_initQueuedTextObject_811B6B8(void) {
    finish_text_entry_setup(R4, G(S2008450, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── sprite_makeObjectUnscalable_811B6D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811B6D8(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Make a sprite object unscalable: its scale counter is zeroed and the sprite
 * is rebuilt as unscalable. A pure pass-through to the sprite routine. */
void forward_to_sprite_clear(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811B6D8(sprite);
}

/* sprite_makeObjectUnscalable_811B6D8(r5 = sprite object, lr = return address) -> r0-r7, flags as left by the callee */
Next sprite_makeObjectUnscalable_811B6D8(void) {
    u32 caller_return = LR; /* saved like the original's push {lr} */
    forward_to_sprite_clear(G(S2008450, R5));
    LR = caller_return; /* pop {pc}: return to the caller */
    RETURN_TO_CALLER();
}

/* ── battle_setObjectByte0ByCountAndPos_811B6E0 ── */
enum { MIN_BATTLE_COUNT = 2, VISIBLE_Y_MIN_EXCLUSIVE = 0x14, VISIBLE_Y_MAX = 0x80 };

/* Show the object only when the battle counters and vertical position allow it. */
u32 update_object_state_sub_811B6E0(S2008450 *obj) {
    const u16 counter = word_20377A4;
    const bool active = counter != 0;
    const s32 side = obj->Param1;

    if (active + side < MIN_BATTLE_COUNT) {
        obj->Flags = OBJECT_FLAG_ACTIVE;
        return A_unk_2037780;
    }

    if (counter + side - MIN_BATTLE_COUNT >= word_203779E) {
        obj->Flags = OBJECT_FLAG_ACTIVE;
        return A_unk_2037780;
    }

    const s32 y = obj->PosY;
    if (y > VISIBLE_Y_MIN_EXCLUSIVE && y <= VISIBLE_Y_MAX) {
        obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    } else {
        obj->Flags = OBJECT_FLAG_ACTIVE;
    }

    return VISIBLE_Y_MIN_EXCLUSIVE;
}

Next battle_setObjectByte0ByCountAndPos_811B6E0(void) {
    update_object_state_sub_811B6E0(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_loadQueuedTextGlyph ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

/* Glyph queue: word_20377A4 is the running index, word_203779E the queue end.
 * word_2023FA0 holds one 4-byte entry per queued glyph:
 *   +0 halfword: glyph id (0x14C is special), +2 halfword: second word. */
#define GLYPH_ID_SPECIAL 0x14C
#define GLYPH_ID_BASE    0x90

enum {
    QUEUE_SLOT_BIAS = 2,        /* subtracted from running index + slot to get the queue index */
    GLYPH_KIND_SECOND_WORD = 0, /* ordinary glyph with a nonzero second word */
    GLYPH_KIND_NO_SECOND_WORD = 2,
    GLYPH_KIND_SPECIAL = 4,
    GLYPH_RENDER_WIDTH = 8,
    GLYPH_RENDER_LINES = 1
};

/* Queue the glyph at glyphObj if its slot is inside the queue. */
void load_queued_text_glyph(Rec_load_queued_text_glyph_glyphObj *glyphObj) {
    u32 pageIndex = glyphObj->unk_04;
    u32 sum = word_20377A4 + pageIndex;
    if (sum < QUEUE_SLOT_BIAS) {
        return; /* nothing queued at this slot */
    }
    u32 index = sum - QUEUE_SLOT_BIAS;
    if (index >= word_203779E) {
        return; /* past the end of the queue */
    }

    Rec_word_2023FA0 *entry = &word_2023FA0[index];
    u32 glyphId = entry->unk_00;
    u32 glyphKind = GLYPH_KIND_SPECIAL;
    u32 glyphArg = glyphId;
    if (glyphId != GLYPH_ID_SPECIAL) {
        glyphArg = entry->unk_02;
        glyphKind = (glyphArg != 0) ? GLYPH_KIND_SECOND_WORD : GLYPH_KIND_NO_SECOND_WORD;
    }
    glyphObj->unk_0E = glyphKind;

    S200A220 *statePtr = eToolkit.Unk200a220_Ptr;
    statePtr->Unk_08 = glyphArg;

    /* Reload after the stores above, which may alias these bytes. */
    pageIndex = glyphObj->unk_04;
    u32 cell = ((u32)entry->unk_00 - GLYPH_ID_BASE) >> 2;
    u32 workBuffer = off_811B784[pageIndex];
    u32 vramDest = byte_811B7B0[pageIndex];

    render_text_entry(TextScript873EA50, cell, workBuffer, vramDest, GLYPH_RENDER_WIDTH, GLYPH_RENDER_LINES,
                      A_dword_86B7AE0, 0);
}

Next battle_loadQueuedTextGlyph(void) {
    /* The original pops r4-r7 on return, so restore them after the draw call. */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    load_queued_text_glyph(G(Rec_load_queued_text_glyph_glyphObj, savedR5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── text_renderListEntry ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

enum {
    LIST_ROW_BIAS = 2,            /* subtracted from scroll + row byte to get the list index */
    LIST_ENTRY_TEXT_INDEX = 0x46, /* entry of the text script drawn for a list row */
    LIST_ENTRY_TEXT_WIDTH = 1,
    LIST_ENTRY_TEXT_LINES = 1
};

/* Draw one text list entry if its index is in range.
 * `list_entry` is the list row; its Param1 byte selects the row's position and graphics table entry.
 * The three carried values and the row pointer are handed back unchanged. */
text_entry_regs text_render_list_entry(u32 carried_a, S2008450 *list_entry, u32 carried_b, u32 carried_c) {
    text_entry_regs kept = {carried_a, list_entry, carried_b, carried_c};

    /* List index = list scroll offset + row byte - bias; skip if it is negative or past the end. */
    u32 row = word_20377A4 + list_entry->Param1;
    if (row < LIST_ROW_BIAS) {
        return kept;
    }
    u32 index = row - LIST_ROW_BIAS;
    if (index >= word_203779E) {
        return kept;
    }

    /* Store the slot's halfword into the toolkit's text state. */
    u16 slot_value = word_2023FA0[index].unk_02;
    eToolkit.Unk200a220_Ptr->Unk_08 = slot_value;

    /* Pick the graphics table entries for this row's kind, then render the text. */
    u32 kind_offset = list_entry->Param1 << 2;
    /* the text script has no typed global, only its address label */
    render_text_entry(eTextScript201BA20, LIST_ENTRY_TEXT_INDEX, off_811B878[kind_offset / sizeof(*off_811B878)],
                      byte_811B8A4[kind_offset / sizeof(*byte_811B8A4)], LIST_ENTRY_TEXT_WIDTH, LIST_ENTRY_TEXT_LINES,
                      A_dword_86B7AE0, 0);
    return kept;
}

/* text_renderListEntry: r5 = list row, r4/r6/r7 preserved. */
Next text_renderListEntry(void) {
    text_entry_regs kept = text_render_list_entry(R4, G(S2008450, R5), R6, R7);
    R4 = kept.r4;
    R5 = (u32)(uintptr_t)kept.r5;
    R6 = kept.r6;
    R7 = kept.r7;
    RETURN_TO_CALLER();
}

/* ── battle_setupObjectSpriteFromEntry ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
u8 *battle_object_slot_address(u32 index);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

enum {
    ENTRY_POSITION_BASE = 2,             /* subtracted from list start + slot to get the list position */
    FIRST_OBJECT_ENTRY_ID = 0x90,        /* entry ids of battle objects start here; id minus this is the index */
    FIRST_OBJECT_SCRIPT_PARAM = 0x100000 /* sprite script parameter of the first battle object */
};

/* operands whose addition produces a wanted combination of condition flags */
#define FLAG_SIGN_BIT          0x80000000u
#define FLAG_ALL_ONES          0xFFFFFFFFu
#define FLAG_LARGEST_POSITIVE  (FLAG_SIGN_BIT - 1)
#define FLAG_SIGN_BIT_PLUS_ONE (FLAG_SIGN_BIT | 1)
#define FLAG_WRAP_PAST_ZERO    (1u << 1)

/* The setup result, plus the palette table address and sprite block address it leaves behind. */

/* Build the result, choosing two addends whose sum produces the given N, Z, C and V. */
static SpriteSetupResult_battle_setupObjectSpriteFromEntry sprite_setup_result(u32 value, u32 detail, bool negative,
                                                                               bool zero, bool carry, bool overflow) {
    u32 flag_lhs;
    u32 flag_rhs;
    if (zero) {
        flag_lhs = overflow ? FLAG_SIGN_BIT : (carry ? 1 : 0);
        flag_rhs = overflow ? FLAG_SIGN_BIT : (carry ? FLAG_ALL_ONES : 0);
    } else if (overflow) {
        flag_lhs = carry ? FLAG_SIGN_BIT : FLAG_LARGEST_POSITIVE;
        flag_rhs = carry ? FLAG_SIGN_BIT_PLUS_ONE : 1;
    } else if (carry) {
        flag_lhs = FLAG_ALL_ONES;
        flag_rhs = negative ? FLAG_ALL_ONES : FLAG_WRAP_PAST_ZERO;
    } else {
        flag_lhs = negative ? FLAG_ALL_ONES : 1;
        flag_rhs = 0;
    }
    return (SpriteSetupResult_battle_setupObjectSpriteFromEntry){value, detail, flag_lhs, flag_rhs};
}

/* Set up the sprite of the battle object named by this object's entry in the entry list.
 * If the entry position falls outside the list, nothing is done and the two addresses are returned as passed in. */
EntrySpriteOutcome set_up_entry_sprite(S2008450 *sprite, u32 palette_table, u32 sprite_block) {
    u32 slot = sprite->Param1;
    s32 position = word_20377A4 + slot - ENTRY_POSITION_BASE;
    if (position < 0) {
        return (EntrySpriteOutcome){sprite_setup_result(position, slot, true, false, false, false), palette_table,
                                    sprite_block};
    }

    s32 entry_count = word_203779E;
    if (position >= entry_count) {
        return (EntrySpriteOutcome){
            sprite_setup_result(position, entry_count, false, position == entry_count, true, false), palette_table,
            sprite_block};
    }

    u32 entry_id = word_2023FA0[position].unk_00;
    u32 object_index = entry_id - FIRST_OBJECT_ENTRY_ID;
    ObjectHeader *header = (ObjectHeader *)sprite;

    /* the first battle object gets its own script parameter */
    store_script_param(header, object_index == 0 ? FIRST_OBJECT_SCRIPT_PARAM : 0);

    /* the slot lookup gives the descriptor's address as a number */
    Rec_setup_object_sprite_from_entry_object *object =
        (Rec_setup_object_sprite_from_entry_object *)battle_object_slot_address(object_index);
    set_sprite_animation_sprite_setAnimation(header, object->unk_03);
    AnimLoadResult animation = load_sprite_animation_data_sprite_loadAnimationData(header);
    SpriteNoShadowResult shadow = set_sprite_no_shadow(header);

    /* N and Z follow the new sprite flags; C and V come from adding the block offset to the sprite address */
    u32 sprite_address = (uintptr_t)sprite;
    u32 block_address = shadow.spriteBlockOffset + sprite_address;
    bool carry = block_address < sprite_address;
    bool overflow = ((~(shadow.spriteBlockOffset ^ sprite_address) & (shadow.spriteBlockOffset ^ block_address)) &
                     FLAG_SIGN_BIT) != 0;

    return (EntrySpriteOutcome){
        sprite_setup_result(shadow.flags, shadow.resultFlag, (s32)shadow.flags < 0, shadow.flags == 0, carry, overflow),
        animation.sum, (uintptr_t)shadow.sprite};
}

SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite) {
    return set_up_entry_sprite(sprite, 0, 0).setup;
}

/* battle_setupObjectSpriteFromEntry(r5 = sprite object) -> r0, r1, r2, r3, flags */
Next battle_setupObjectSpriteFromEntry(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    EntrySpriteOutcome outcome = set_up_entry_sprite(G(S2008450, R5), R2, R3);
    R0 = outcome.setup.r0, R1 = outcome.setup.r1;
    R2 = outcome.palette_table, R3 = outcome.sprite_block;
    R4 = saved_r4, R5 = saved_r5;
    SET_FLAGS_ADD(outcome.setup.flag_lhs, outcome.setup.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── sprite_updateFlashShader ── */
enum {
    FLASH_COUNTER_LEAD = 2,       /* added to the shared flash counter before the comparison */
    FLASH_CYCLE_FRAME_MASK = 0xF, /* the colour sequence repeats every 16 frames */
    FIXED_COLOR_SHADER = 0xA108   /* shader used when the sprite's value does not match */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
/* generated wrapper: sprite_zeroColorShader calls its typed function zero_color_shader_slot directly (C values, no guest registers) */
static inline void call_sprite_zeroColorShader(ObjectHeader *r5) {
    zero_color_shader_slot(r5, (u32)(uintptr_t)r5);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* sprite_updateFlashShader: 0811B8C8-0811B914.
 * Clears the sprite's colour shader, then sets a new one. If the sprite's Param1
 * equals the flash counter + 2, the colour is looked up in a table by the low bits of
 * the current frame count (one entry per two frames). Otherwise a fixed colour is used. */
static void update_flash_shader(S2008450 *sprite) {
    u32 flash_counter;
    u16 *frame_ptr;
    u16 frame_count;
    u32 table_offset;
    u32 color;

    call_sprite_zeroColorShader((ObjectHeader *)sprite);

    flash_counter = word_20377A0 + FLASH_COUNTER_LEAD;
    if (flash_counter == sprite->Param1) {
        frame_ptr = eToolkit.CurFramePtr;
        frame_count = *frame_ptr;
        table_offset = ((frame_count & FLASH_CYCLE_FRAME_MASK) >> 1) << 1;
        color = byte_811B904[table_offset / sizeof(*byte_811B904)];
        call_sprite_setColorShader(color, (ObjectHeader *)sprite);
    } else {
        call_sprite_setColorShader(FIXED_COLOR_SHADER, (ObjectHeader *)sprite);
    }
}

/* sprite_updateFlashShader(r5 = sprite) -> nothing (r4-r7 are preserved) */
Next sprite_updateFlashShader(void) {
    update_flash_shader(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_applyStateSpriteTransform ── */
NibbleAddress nibble_address(const ObjectHeader *obj, u32 obj_address);
void sprite_make_scalable(ObjectHeader *obj, u32 obj_addr);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

/* sprite_applyStateSpriteTransform (0811B914).
 *
 * Picks a transform from the current transform kind and applies it to the sprite,
 * then stores the next phase in the sprite.
 *
 * Flags: each path's last flag-setting instruction fixes carry and overflow:
 *   idle        copy of the record address        carry clear, overflow clear
 *   copy        compare of equal values           carry set, overflow clear
 *   offset      the position addition             from the addition
 *   scaled      sprite_setUnk0x2c's address sum
 * N and Z come from the final phase value. */

enum {
    XFORM_KIND_IDLE = 0x00,
    XFORM_KIND_SCALED = 0x0C, /* scale the sprite */
    XFORM_KIND_COPY = 0x10,   /* copy the record's position into the sprite */
    XFORM_KIND_STEP = 4,      /* the other kinds are byte offsets into the offset table */

    PHASE_NONE = 0,
    PHASE_OFFSET_APPLIED = 0x04,
    PHASE_SCALED = 0x0C,
    PHASE_COPIED = 0x14,

    RECORD_MARK = 0xB0, /* written to the record when its position is taken */
    SPRITE_SCALE = 0x40
};

#define SCALED_SPRITE_PARAM (~(0xFCu << 24)) /* stored by sprite_setUnk0x2c */
#define SIGN_BIT            0x80000000u
#define LARGEST_POSITIVE    0x7FFFFFFFu
#define ALL_BITS_SET        0xFFFFFFFFu

/* Compare operands that produce the given carry and overflow. */
static void cv_operands(bool c, bool v, u32 *a, u32 *b) {
    if (!v) {
        *a = 0;
        *b = c ? 0u : 1u;
    } else {
        *a = c ? SIGN_BIT : LARGEST_POSITIVE;
        *b = c ? 1u : ALL_BITS_SET;
    }
}

/* Marks the record, copies its signed position into the sprite's two position fields,
 * and returns the position. */
static s32 copy_record_position(Rec_copy_record_position_record *record, S2008450 *sprite) {
    s32 pos = record->unk_0E;
    record->unk_0C = RECORD_MARK;
    sprite->PosX = pos;
    sprite->PosY = pos;
    return pos;
}

SpriteTransformResult apply_state_sprite_transform(S2008450 *sprite, u32 second_value, u32 third_value, u32 kept_first,
                                                   u32 kept_second, u32 kept_third) {
    /* this sprite's record */
    Rec_copy_record_position_record *record = nibble_address((ObjectHeader *)sprite, (uintptr_t)sprite).sum;
    u32 kind = unk_2037780.unk_0C;

    u32 phase = PHASE_NONE;
    bool carry = false;
    bool overflow = false;

    /* Values a path does not change are handed back as they are. */
    u32 value = A_unk_2037780;
    u32 extra = second_value;
    u32 spare = third_value;
    u32 address = (uintptr_t)record;

    if (kind == XFORM_KIND_IDLE) {
        /* Nothing to apply. */
    } else if (kind == XFORM_KIND_COPY) {
        value = (u16)record->unk_0E;
        sprite->PosY = value;
        phase = PHASE_COPIED;
        carry = true; /* the kind compared equal */
        overflow = false;
    } else {
        s32 pos = copy_record_position(record, sprite);
        value = pos;

        if (kind == XFORM_KIND_SCALED) {
            sprite_make_scalable((ObjectHeader *)sprite, (uintptr_t)sprite);
            sprite->StepTimer = SPRITE_SCALE; /* holds the scale value on this path */

            ScaleParameters scale = apply_scale_parameters(0, SPRITE_SCALE, SPRITE_SCALE, (ObjectHeader *)sprite);
            extra = scale.x_after;
            spare = scale.y_after;

            value = SCALED_SPRITE_PARAM;
            SpriteSlot slot = store_script_param((ObjectHeader *)sprite, value);
            address = slot.sprite_addr;

            u32 offset = slot.sprite_offset;
            u32 base = (uintptr_t)sprite;
            u32 end = offset + base;
            carry = end < offset;
            overflow = ((~(offset ^ base) & (offset ^ end)) >> 31) != 0;
            phase = PHASE_SCALED;
        } else {
            /* Add the table entry for this kind to the position. */
            u32 addend = byte_811B974[kind / XFORM_KIND_STEP];
            u32 sum = pos + addend;
            sprite->TargetPos = sum;

            value = sum;
            extra = addend;
            carry = sum < pos;
            overflow = (((pos ^ sum) & (addend ^ sum)) >> 31) != 0;
            phase = PHASE_OFFSET_APPLIED;
        }
    }

    sprite->CurPhase = phase;

    SpriteTransformResult t = {value, extra, spare, address, kept_first, sprite, kept_second, kept_third, phase};
    cv_operands(carry, overflow, &t.cmpA, &t.cmpB);
    return t;
}

Next sprite_applyStateSpriteTransform(void) {
    SpriteTransformResult t = apply_state_sprite_transform(G(S2008450, R5), R1, R2, R4, R6, R7);
    R0 = t.r0, R1 = t.r1, R2 = t.r2, R3 = t.r3, R4 = t.r4, R5 = (u32)(uintptr_t)t.r5, R6 = t.r6, R7 = t.r7;
    SET_FLAGS_CMP(t.cmpA, t.cmpB);
    SET_FLAGS_NZ(t.state);
    RETURN_TO_CALLER();
}

/* ── object_getSubRecordFromByte2_811B984 ── */
/* The high nibble of the object header's sprite offset byte is the sub-record's
 * offset from the object base, already in 16-byte steps. */
enum { SPRITE_OFFSET_HIGH_NIBBLE = 0xF0 };

/* Result of locating the sub-record: its offset within the object, and its address. */

/* Locate the object's sub-record from the high nibble of its sprite offset byte. */
NibbleAddress nibble_address(const ObjectHeader *obj, u32 obj_address) {
    NibbleAddress result;
    result.offset = obj->SpriteOffset & SPRITE_OFFSET_HIGH_NIBBLE;
    result.sum = (Rec_copy_record_position_record *)((u8 *)obj + result.offset);
    return result;
}

/* object_getSubRecordFromByte2_811B984(r5 = object) -> r0 = object + sub-record offset */
Next object_getSubRecordFromByte2_811B984(void) {
    NibbleAddress na = nibble_address(G(ObjectHeader, R5), R5);
    R0 = (u32)(uintptr_t)na.sum;
    RETURN_TO_CALLER();
}

/* ── eEaseToward ── */
/* Move a value toward a target by a quarter-ish step: half the distance, but only
 * when that step is more than 1. Positive and negative distances round differently,
 * as in the original. Returns the new value. */
u32 ease_toward(u32 current, u32 target) {
    s32 distance = target - current;

    if (distance >= 0) {
        s32 step = (u32)distance >> 1;
        if (step <= 1) {
            return current;
        }
        return current + step;
    }

    /* Target is below current: the threshold uses the magnitude, but the step
     * is the arithmetic (round-toward-negative) half of the signed distance. */
    s32 magnitude_step = (0u - distance) >> 1;
    if (magnitude_step <= 1) {
        return current;
    }
    return current + (distance >> 1);
}

Next eEaseToward(void) {
    u32 eased = ease_toward(R0, R1);
    R0 = eased;
    RETURN_TO_CALLER();
}

/* ── object_runGuiSpriteStateHandler_811B9B4 ── */
SpriteUpdateResult init_gui_sprite_object_initGuiSprite(S2008450 *obj, Rec_counter_with_target_bonus_entity *entity);
SpriteUpdateResult update_object_sprite_object_updateStateAndSprite(S2008450 *obj,
                                                                    Rec_counter_with_target_bonus_entity *entity);
void tail_clear_scale_counter_and_make_unscalable(ObjectHeader *sprite_addr);

/* The object's state byte is a byte offset into the handler table. */
enum { STATE_INIT = 0, STATE_UPDATE_object_runGuiSpriteStateHandler_811B9B4 = 4, STATE_MAKE_UNSCALABLE = 8 };

/* Run the GUI sprite handler selected by the object's state byte.
 * The sprite outputs are written by the two states that update the sprite; otherwise they stay as they are. */
static void run_state_handler_sub_811B9B4(S2008450 *object, u32 *resource_offset, u32 *palette_record,
                                          u32 *last_value) {
    Rec_counter_with_target_bonus_entity *entity = (Rec_counter_with_target_bonus_entity *)&unk_2037780;
    SpriteUpdateResult update;

    switch (object->CurState) {
    case STATE_INIT:
        update = init_gui_sprite_object_initGuiSprite(object, entity);
        break;
    case STATE_UPDATE_object_runGuiSpriteStateHandler_811B9B4:
        update = update_object_sprite_object_updateStateAndSprite(object, entity);
        break;
    case STATE_MAKE_UNSCALABLE:
        tail_clear_scale_counter_and_make_unscalable((ObjectHeader *)object);
        return;
    default:
        return; /* past the handler table: out of domain */
    }
    *resource_offset = update.sub_frame_offset;
    *palette_record = update.palette_record;
    *last_value = update.last_sub_frame;
}

/* object_runGuiSpriteStateHandler_811B9B4(r5 = object) -> returns to the original caller's lr */
Next object_runGuiSpriteStateHandler_811B9B4(void) {
    u32 return_address = LR;
    R6 = A_unk_2037780;
    run_state_handler_sub_811B9B4(G(S2008450, R5), &R0, &R2, &R3);
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── object_initGuiSprite ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
SpriteUpdateResult update_object_sprite_object_updateStateAndSprite(S2008450 *obj,
                                                                    Rec_counter_with_target_bonus_entity *entity);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);

enum {
    GUI_SPRITE_ID = 0x12,    /* entry of the GUI sprite table */
    GUI_SPRITE_FLAGS = 0x80, /* second flag byte of a GUI sprite */
    GUI_SPRITE_ANIMATION = 6,
    GUI_SPRITE_PRIORITY = 3,
    GUI_SPRITE_SUB_RECORD_A = 1, /* value for field +0xA of the sprite's sub-record */
    GUI_PALETTE_BANK_BASE = 0xB, /* the list index is added to this in the slot-list case */
    GUI_ACTION_SINGLE = 0,
    GUI_ACTION_SLOT_LIST = 4
};

/* object_initGuiSprite (0811B9D8): sets up the object's GUI sprite and runs its first update. */
SpriteUpdateResult init_gui_sprite_object_initGuiSprite(S2008450 *obj, Rec_counter_with_target_bonus_entity *entity) {
    u32 slot_index;
    u32 palette_bank;
    u32 action;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_ID, A_unk_2025AE8, (uintptr_t)obj, GUI_SPRITE_FLAGS);

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, GUI_SPRITE_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    set_sprite_priority_sprite_setPriority_8002E14(GUI_SPRITE_PRIORITY, (ObjectHeader *)obj);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)obj, GUI_SPRITE_SUB_RECORD_A);

    /* Param1 selects the slot-list case, where ListIndex picks the slot value and palette bank. */
    if (obj->Param1 != 0) {
        slot_index = obj->ListIndex;
        slot_store_halfword_and_clear_field(off_811BA4C[slot_index], obj);
        palette_bank = slot_index + GUI_PALETTE_BANK_BASE;
    } else {
        slot_store_halfword_and_clear_field(off_811BA4C[0], obj);
        palette_bank = GUI_PALETTE_BANK_BASE;
    }
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(palette_bank, (ObjectHeader *)obj, (uintptr_t)obj);

    obj->CurState = CUR_STATE_UPDATE;
    action = (obj->Param1 != 0) ? GUI_ACTION_SLOT_LIST : GUI_ACTION_SINGLE;
    obj->CurAction = action;
    obj->Animation = GUI_SPRITE_ANIMATION;

    return update_object_sprite_object_updateStateAndSprite(obj, entity);
}

/* object_initGuiSprite: r5 = object pointer; r4 is preserved. */
Next object_initGuiSprite(void) {
    SpriteUpdateResult update =
        init_gui_sprite_object_initGuiSprite(G(S2008450, R5), G(Rec_counter_with_target_bonus_entity, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_updateStateAndSprite ── */
u32 counter_with_target_bonus(S2008450 *owner, Rec_counter_with_target_bonus_entity *entity);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void setup_sprite_from_object(S2008450 *sprite, Rec_clear_flagged_bits_object *object);
void select_state_and_load_animation(S2008450 *battleObject);

/* object_updateStateAndSprite (0811BA58): run the object's state handler, then,
 * unless its state is 4, pick an animation and load it. Always refresh the sprite. */

enum {
    /* state handlers, keyed by the state byte as a byte offset into the handler table */
    STATE_HANDLER_SETUP_SPRITE = 0,
    STATE_HANDLER_SELECT_STATE = 4,
    /* state whose animation reload is skipped */
    STATE_SKIP_ANIMATION = 4
};

/* obj: the object being updated. entity: the record its setup handler and
 * animation choice look at. Returns what the sprite update leaves behind. */
SpriteUpdateResult update_object_sprite_object_updateStateAndSprite(S2008450 *obj,
                                                                    Rec_counter_with_target_bonus_entity *entity) {
    /* Run the handler for the object's current state. */
    switch (obj->CurAction) {
    case STATE_HANDLER_SETUP_SPRITE:
        setup_sprite_from_object(obj, (Rec_clear_flagged_bits_object *)entity);
        break;
    case STATE_HANDLER_SELECT_STATE:
        select_state_and_load_animation(obj);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    /* The handler may change the state, so read it again. */
    if (obj->CurAction != STATE_SKIP_ANIMATION) {
        u32 animation = counter_with_target_bonus(obj, entity);
        set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, animation);
        load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    }

    return sprite_update_frame((ObjectHeader *)obj);
}

Next object_updateStateAndSprite(void) {
    SpriteUpdateResult update =
        update_object_sprite_object_updateStateAndSprite(G(S2008450, R5), G(Rec_counter_with_target_bonus_entity, R6));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sub_811BA88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_811BA88(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr);
/* generated wrapper: sprite_disableAlpha calls its typed function disable_sprite_alpha directly (C values, no guest registers) */
static inline void call_sprite_disableAlpha(ObjectHeader *r5) {
    disable_sprite_alpha(r5, (u32)(uintptr_t)r5);
}

ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
/* generated wrapper: sprite_zeroColorShader calls its typed function zero_color_shader_slot directly (C values, no guest registers) */
static inline void call_sprite_zeroColorShader_sub_811BA88(ObjectHeader *r5) {
    zero_color_shader_slot(r5, (u32)(uintptr_t)r5);
}

void sprite_set_palette_from_object(Rec_clear_flagged_bits_object *battle_obj, ObjectHeader *sprite_arg);
/* generated wrapper: sprite_setPaletteFromObject calls its typed function sprite_set_palette_from_object directly (C values, no guest registers) */
static inline void call_sprite_setPaletteFromObject(ObjectHeader *sprite_arg,
                                                    Rec_clear_flagged_bits_object *battle_obj) {
    sprite_set_palette_from_object(battle_obj, sprite_arg);
}

u32 clear_flagged_bits(Rec_clear_flagged_bits_object *object);

enum {
    CHATBOX_SPRITE_STATE_GATE_FLAG = 0x80, /* while set, the sprite keeps the default state */
    INACTIVE_OBJECT_KIND = 0xC,            /* object kind that keeps the default state */
    SPRITE_STATE_ACTIVE_sub_811BA88 = 0x23,
    SETUP_SPRITE_ANIMATION = 6
};

/* Sets up a sprite from its owning object: picks the sprite's state byte from the
 * object's fields (unless the chatbox gate flag is set), stores it along with a
 * fixed animation byte, then resets the sprite's alpha, color shader and palette
 * and runs the object's follow-up update. */
void setup_sprite_from_object(S2008450 *sprite, Rec_clear_flagged_bits_object *object) {
    u32 sprite_state = 1; /* default state */

    /* The state only changes while the chatbox gate flag is clear. */
    if (call_chatbox_mask_eFlags2009F38_sub_811BA88(CHATBOX_SPRITE_STATE_GATE_FLAG)) {
        u32 kind = object->unk_0C;
        u32 total = object->unk_20 + object->unk_24;
        u32 limit = object->unk_1E;

        /* Active unless the kind is the inactive one, the total is zero, or the total equals the limit. */
        bool active = (kind != INACTIVE_OBJECT_KIND) && (total != 0) && (total != limit);
        if (active) {
            sprite_state = SPRITE_STATE_ACTIVE_sub_811BA88;
        }
    }

    sprite->Flags = sprite_state;
    sprite->Animation = SETUP_SPRITE_ANIMATION;

    call_sprite_disableAlpha((ObjectHeader *)sprite);
    call_sprite_zeroColorShader_sub_811BA88((ObjectHeader *)sprite);
    call_sprite_setPaletteFromObject((ObjectHeader *)sprite, object);
    clear_flagged_bits(object);
}

/* sub_811BA88(r5 = sprite, r6 = object) */
Next sub_811BA88(void) {
    setup_sprite_from_object(G(S2008450, R5), G(Rec_clear_flagged_bits_object, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_selectStateAndLoadAnimation_811BAC4 ── */
void set_palette_from_battle_object(S2008450 *entity);
void refresh_sprite_flags(S2008450 *battle_object);
u32 adjusted_count_from_object(S2008450 *obj);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

enum {
    FIRST_TABLE_CHIP_INDEX = 0x90, /* the chip index that gets the plain state */
    FIRST_CHIP_STATE_FLAGS = 1,    /* state byte for that chip */
    OTHER_CHIP_STATE_FLAGS = 0x23  /* state byte for every other chip */
};

/* battleObject_selectStateAndLoadAnimation_811BAC4 (0811BAC4-0811BAEC, THUMB)
 * Picks the object's state byte from its chip index, then refreshes its palette,
 * sprite flags and animation. */
void select_state_and_load_animation(S2008450 *battleObject) {
    u8 state = OTHER_CHIP_STATE_FLAGS;
    if (battleObject->ChipIndex == FIRST_TABLE_CHIP_INDEX) {
        state = FIRST_CHIP_STATE_FLAGS;
    }
    battleObject->Flags = state;

    set_palette_from_battle_object(battleObject);
    refresh_sprite_flags(battleObject);

    /* The adjusted count is the animation to play. */
    u32 animation = adjusted_count_from_object(battleObject);
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)battleObject, animation);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)battleObject);
}

/* battleObject_selectStateAndLoadAnimation_811BAC4: r5 = battle object */
Next battleObject_selectStateAndLoadAnimation_811BAC4(void) {
    select_state_and_load_animation(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_callClearScaleAndMakeUnscalable_811BAEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811BAEC(
    ObjectHeader *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable(scale_counter_addr);
}

/* Clear the sprite's scale counter and rebuild the sprite as unscalable.
 * Does nothing else: all the work, and the results left behind, are the callee's. */
void tail_clear_scale_counter_and_make_unscalable(ObjectHeader *sprite_addr) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811BAEC(sprite_addr);
}

/* sprite_callClearScaleAndMakeUnscalable_811BAEC(r5) -> r0-r7, nz, c, v (all left by the callee); lr = caller's return address */
Next sprite_callClearScaleAndMakeUnscalable_811BAEC(void) {
    u32 return_lr = LR; /* caller's return address (push {lr}) */
    tail_clear_scale_counter_and_make_unscalable(G(ObjectHeader, R5));
    LR = return_lr; /* the callee's bl overwrote LR (pop {pc}) */
    RETURN_TO_CALLER();
}

/* ── battleObject_getByte0cPlusSlotFlag_811BAF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_sub_811BAF4(u32 index) {
    return battle_object_slot_address(index);
}

/* 0x10-byte battle object slot, layout as this function uses it */
typedef struct BattleObjectSlot_battleObject_getByte0cPlusSlotFlag_811BAF4 {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[14];
} BattleObjectSlot_battleObject_getByte0cPlusSlotFlag_811BAF4;

enum {
    /* table entry value that stands for battle object slot 0 */
    SLOT_TABLE_ENTRY_BASE = 0x90
};

/* Returns the owner's counter byte, plus 1 when the battle object slot
 * found from the table cell for `entity` has its second byte set.
 * The cell index is the sum of two u16 fields of entity, and the cell's
 * u16 gives the slot index. */
u32 counter_with_target_bonus(S2008450 *owner, Rec_counter_with_target_bonus_entity *entity) {
    u32 cellIndex = entity->unk_3C + entity->unk_3E;
    u32 slotIndex = word_2023FA0[cellIndex].unk_00 - SLOT_TABLE_ENTRY_BASE;

    /* The slot lookup returns its address as a u32, not yet as a typed pointer. */
    BattleObjectSlot_battleObject_getByte0cPlusSlotFlag_811BAF4 *slotAddress =
        (BattleObjectSlot_battleObject_getByte0cPlusSlotFlag_811BAF4 *)call_battleObject_getByIndex_813B780_sub_811BAF4(
            slotIndex);

    /* The counter is read after the call. */
    u32 counter = owner->Animation;
    if (slotAddress->unk_01 != 0) {
        counter++;
    }
    return counter;
}

/* battleObject_getByte0cPlusSlotFlag_811BAF4(r5 = owner, r6 = entity) -> r0 */
Next battleObject_getByte0cPlusSlotFlag_811BAF4(void) {
    R0 = counter_with_target_bonus(G(S2008450, R5), G(Rec_counter_with_target_bonus_entity, R6));
    RETURN_TO_CALLER();
}

/* ── battle_getAdjustedCountFromObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780(u32 index) {
    return battle_object_slot_address(index);
}

enum {
    FIRST_SLOT_CHIP_INDEX = 0x90 /* chip index that maps to descriptor slot 0 */
};

/* 0x10-byte battle object descriptor slot, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 CountBonusFlag; /* nonzero adds 1 to the count */
    u8 pad_02[14];
} BattleObjectSlot;

/* battle_getAdjustedCountFromObject: adds 1 to the object's count byte
 * when the battle object looked up from its index has its flag byte set.
 * Returns the adjusted count. */
u32 adjusted_count_from_object(S2008450 *obj) {
    /* The slot index is the chip index relative to the first slot (wraps as in the original). */
    u32 index = obj->ChipIndex - FIRST_SLOT_CHIP_INDEX;

    BattleObjectSlot *slot = (BattleObjectSlot *)call_battleObject_getByIndex_813B780(index);
    /* Read the count only after the lookup, as the original does. */
    u32 count = obj->Animation;
    if (slot->CountBonusFlag != 0) {
        count++;
    }
    return count;
}

/* battle_getAdjustedCountFromObject(r5 = object) -> r0 */
Next battle_getAdjustedCountFromObject(void) {
    R0 = adjusted_count_from_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setPaletteFromObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_sprite_setPaletteFromObject(u32 index) {
    return battle_object_slot_address(index);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_setPaletteFromObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

enum {
    OBJECT_INDEX_BIAS = 0x90, /* subtracted from the table entry to get the slot index */
    PALETTE_ENTRY_STRIDE = 4  /* bytes between the entries looked up in word_2023FA0 */
};

/* 0x10-byte battle object slot, layout as this function uses it */
typedef struct BattleObjectSlot_sprite_setPaletteFromObject {
    u8 pad_00[3];
    u8 PaletteNumber; /* one more than the sprite palette index */
    u8 pad_04[12];
} BattleObjectSlot_sprite_setPaletteFromObject;

/* sprite_setPaletteFromObject: 0811BB30-0811BB50 THUMB
 * Picks the word_2023FA0 entry numbered by the sum of the object's two fields at
 * 0x3E and 0x3C, looks up the battle object slot it names, and gives the sprite
 * that slot's palette number minus one. */
void sprite_set_palette_from_object(Rec_clear_flagged_bits_object *battle_obj, ObjectHeader *sprite_arg) {
    u32 table_offset = (battle_obj->unk_3E + battle_obj->unk_3C) * PALETTE_ENTRY_STRIDE;
    u32 object_index = word_2023FA0[table_offset / sizeof(word_2023FA0[0])].unk_00 - OBJECT_INDEX_BIAS;

    /* the slot lookup returns the slot's address as a number */
    BattleObjectSlot_sprite_setPaletteFromObject *slot_address = (BattleObjectSlot_sprite_setPaletteFromObject *)
        call_battleObject_getByIndex_813B780_sprite_setPaletteFromObject(object_index);
    u32 palette = slot_address->PaletteNumber - 1;
    call_sprite_setPalette_sprite_setPaletteFromObject(palette, sprite_arg);
}

/* sprite_setPaletteFromObject: no results and no flags to set */
Next sprite_setPaletteFromObject(void) {
    sprite_set_palette_from_object(G(Rec_clear_flagged_bits_object, R6), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setPaletteFromBattleObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u8 *call_battleObject_getByIndex_813B780_sprite_setPaletteFromBattleObject(u32 index) {
    return battle_object_slot_address(index);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_setPaletteFromBattleObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

/* 0x10-byte battle object descriptor slot, layout as this function uses it */
typedef struct {
    u8 pad_00[3];
    u8 PaletteNumber; /* one-based */
    u8 pad_04[12];
} BattleObjectSlot_sprite_setPaletteFromBattleObject;

enum {
    FIRST_BATTLE_OBJECT_ID = 0x90 /* entity's stored id of the descriptor in slot 0 */
};

/* sprite_setPaletteFromBattleObject: 0811BB50-0811BB64 THUMB
 * Looks up the battle object whose index is stored in the entity and
 * applies its palette (stored one-based) to the sprite. */
void set_palette_from_battle_object(S2008450 *entity) {
    u32 slotIndex = entity->ChipIndex - FIRST_BATTLE_OBJECT_ID;
    /* the lookup returns the slot's address as a number */
    BattleObjectSlot_sprite_setPaletteFromBattleObject *slot = (BattleObjectSlot_sprite_setPaletteFromBattleObject *)
        call_battleObject_getByIndex_813B780_sprite_setPaletteFromBattleObject(slotIndex);

    u32 paletteIndex = slot->PaletteNumber - 1;
    call_sprite_setPalette_sprite_setPaletteFromBattleObject(paletteIndex, (ObjectHeader *)entity);
}

/* sprite_setPaletteFromBattleObject(r5 = entity); no results, flags not used by callers */
Next sprite_setPaletteFromBattleObject(void) {
    set_palette_from_battle_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk2cMaskFromIndexedTable_811BB64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r5, r8, r9, r10, r11, r12;
} call_battleObject_runAIDispatchTable_813B7A0_result;
/* register form: generated wrapper: battleObject_runAIDispatchTable_813B7A0 has no typed C interface yet */
static inline call_battleObject_runAIDispatchTable_813B7A0_result call_battleObject_runAIDispatchTable_813B7A0(u32 r0,
                                                                                                               u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_runAIDispatchTable_813B7A0);
    return (call_battleObject_runAIDispatchTable_813B7A0_result){R0, R1, R5, R8, R9, R10, R11, R12};
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sub_811BB64(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Clears the mask bit for each nonzero flag byte in a 35-byte window of the table that
 * battleObject_runAIDispatchTable returns, then calls sprite_setUnk0x2c with the mask.
 * Returns the bit left after the loop, which is always 0 (the original's final r2). */
u32 clear_flagged_bits(Rec_clear_flagged_bits_object *object) {
    /* Index a halfword table from the object's two counters. */
    u32 table_index = object->unk_3E + object->unk_3C;
    u32 lookup = word_2023FA0[table_index].unk_00 - 0x90;

    call_battleObject_runAIDispatchTable_813B7A0_result table = call_battleObject_runAIDispatchTable_813B7A0(lookup, 0);

    u8 *flags = G(u8, table.r0 + 8); /* first flag byte */
    u32 mask = 0xFFFFFFFF;
    u32 bit = 0x08000000; /* 0x80 << 20: one bit per flag byte, moving down */
    u32 offset = 0;       /* byte offset from flags; also the loop counter */
    u32 in_group = 0;     /* position within the group of 5 */

    while (offset < 0x31) {
        if (flags[offset] != 0) {
            mask &= ~bit;
        }
        bit >>= 1;
        in_group++;
        if (in_group == 5) {
            in_group = 0;
            offset += 2; /* gap after each group of 5 */
        }
        offset += 1;
    }

    call_sprite_setUnk0x2c_sub_811BB64(mask, G(ObjectHeader, table.r5));
    return bit;
}

/* Adapter. r6 = object, r5 = preserved. The battleObject and sprite wrappers overwrite r5,
 * and the original restores it with its final pop, which a typed function cannot do.
 * register form: restore the entry r5 after the wrapper calls. */
Next sprite_setUnk2cMaskFromIndexedTable_811BB64(void) {
    u32 entry_r5 = R5;
    R2 = clear_flagged_bits(G(Rec_clear_flagged_bits_object, R6));
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk2cMaskFromObjectTable_811BBB8 ── */
u8 *run_object_ai_action(u32 object_index, u32 action, u8 *buffer);
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);

enum {
    FIRST_TABLE_CHIP_INDEX_sprite_setUnk2cMaskFromObjectTable_811BBB8 = 0x90, /* chip index that maps to AI record 0 */
    AI_ACTION_GET_TABLE = 0, /* dispatcher action whose result is the record's table */
    TABLE_HEADER_SIZE = 8,
    FLAG_ROWS = 7,
    FLAGS_PER_ROW = 5,
    ROW_PADDING_SIZE = 2,
    FIRST_FLAG_BIT = 27
};

/* layout as this function uses it: a header, then rows of flag bytes with padding after each row */
typedef struct {
    u8 pad_00[TABLE_HEADER_SIZE];
    struct {
        u8 Flags[FLAGS_PER_ROW];
        u8 pad_05[ROW_PADDING_SIZE];
    } Rows[FLAG_ROWS];
} AiFlagTable;

/* Build the 32-bit flag mask from one AI table. The mask starts as all ones;
 * each flag in order, from bit 27 down, clears its mask bit when its byte is nonzero.
 * Flags past bit 0 are still read but change nothing. */
static u32 build_flag_mask(const AiFlagTable *table) {
    u32 mask = ~0u;
    u32 bit = 1u << FIRST_FLAG_BIT;
    for (u32 row = 0; row < FLAG_ROWS; row++) {
        for (u32 col = 0; col < FLAGS_PER_ROW; col++) {
            if (table->Rows[row].Flags[col] != 0) {
                mask &= ~bit;
            }
            bit >>= 1;
        }
    }
    return mask;
}

/* Look up the battle object's AI table, build its flag mask, and hand the mask to the sprite code. */
void refresh_sprite_flags(S2008450 *battle_object) {
    u32 table_index = battle_object->ChipIndex - FIRST_TABLE_CHIP_INDEX_sprite_setUnk2cMaskFromObjectTable_811BBB8;
    /* the dispatcher returns the table's address as a number */
    const AiFlagTable *table = (const AiFlagTable *)run_object_ai_action(table_index, AI_ACTION_GET_TABLE, unk_2009F00);
    u32 mask = build_flag_mask(table);
    store_script_param((ObjectHeader *)battle_object, mask);
}

/* sprite_setUnk2cMaskFromObjectTable_811BBB8: input r5 = battle object. Nothing is returned in r0-r3. */
Next sprite_setUnk2cMaskFromObjectTable_811BBB8(void) {
    refresh_sprite_flags(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setWindowStateIfInUse_811BC00 ── */
/* An entry of the 0x58-byte struct array at eStructArr2008450, layout as this function uses it. */
typedef struct {
    u8 InUse;
    u8 pad_01[8];
    u8 State;
    u8 pad_0A[4];
    u16 unk_0E;
    u8 pad_10[8];
    u16 unk_18;
} WindowRecord;

/* What the window update leaves behind: the result value and what the entry lookup found. */

StructEntryLookup lookup_struct_entry(u32 index);

/* Look up the window entry for lookupKey and, if it is in use, store its state values. */
WindowStateUpdate update_window_state(u32 stateWord, u32 stateByte, u32 lookupKey, u32 extraWord) {
    StructEntryLookup found = lookup_struct_entry(lookupKey);
    WindowStateUpdate update = {found.flagByte, found.address, found.offset, found.flagByte};

    if (found.flagByte != 0) {
        WindowRecord *window = (WindowRecord *)found.address;
        window->unk_0E = stateWord;
        window->unk_18 = extraWord;
        window->State = stateByte;
        update.value = stateByte;
    }
    return update;
}

/* Set the state of the window entry for lookupKey if it is in use.
 * Returns stateByte if the entry was written, otherwise its in-use byte. */
u32 set_window_state_if_in_use(u32 stateWord, u32 stateByte, u32 lookupKey, u32 extraWord) {
    return update_window_state(stateWord, stateByte, lookupKey, extraWord).value;
}

Next battle_setWindowStateIfInUse_811BC00(void) {
    WindowStateUpdate update = update_window_state(R0, R1, R2, R3);
    R2 = update.entryOffset;
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordinatesIfEntityExists ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *sprite;
    bool notFound;
} call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists
call_getStructFrom2008450_sprite_setCoordinatesIfEntityExists(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists){result.address, result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_setCoordinates_sprite_setCoordinatesIfEntityExists(u32 x, u32 y, BattleObject *sprite) {
    return set_sprite_coordinates(x, y, sprite).block;
}

/* Sets the x/y position of the sprite of the given entity, if the entity is in use.
 * If the entity does not exist, nothing is written and entryValue is returned unchanged.
 * Otherwise returns the value produced by the coordinate setter. */
u32 set_sprite_coords_if_entity_exists(u32 x, u32 y, u32 entityId, u32 entryValue) {
    call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists lookup =
        call_getStructFrom2008450_sprite_setCoordinatesIfEntityExists(entityId);
    if (lookup.notFound) { /* entity not in use */
        return entryValue;
    }
    return call_sprite_setCoordinates_sprite_setCoordinatesIfEntityExists(x, y, lookup.sprite);
}

/* Adapter: x = R0, y = R1, entity id = R2, entry value = R3.
 * The original saves and restores the fifth register around its calls, so it is written back. */
Next sprite_setCoordinatesIfEntityExists(void) {
    u32 savedR5 = R5;
    set_sprite_coords_if_entity_exists(R0, R1, R2, R3);
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── object_runStateHandler_811BC44 ── */
/*
 * object_runStateHandler_811BC44: Proposed name: entity_dispatchStateTableHandler_811BC44. Reads the entity's state byte at offset
 * 8 and calls the matching handler from a four-entry table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BC44-0811BC68 THUMB, bn6f asm32.s:30439). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811BC44_typed) */
static Next L_object_runStateHandler_811BC44(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811BC44:;
    /* 0811BC44: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811BC46: ldr r0, off_811BC54 // =off_811BC58 */
    r0 = A_off_811BC58;
    /* 0811BC48: ldrb r1, [r5,#8] */
    r1 = LD8(r5 + 8);
    /* 0811BC4A: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811BC4C: mov lr, pc */
    lr = 0x811BC50;
    /* 0811BC4E: bx r0 */
    {
        u32 x_ = r0;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x811BC50, 0)) {
            RET_MISMATCH(0x811BC50);
        }
    }
    /* 0811BC50: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 sub_811BC44_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                             u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_object_runStateHandler_811BC44);
    LR = return_address;
    return R0;
}

/*
 * object_runStateHandler_811BC44(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_runStateHandler_811BC44(void) {
    R0 = sub_811BC44_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battle_initWindowGuiSprite_811BC68 ── */
/*
 * battle_initWindowGuiSprite_811BC68: Proposed name: battle_initWindowGuiSprite_811BC68. Sets up a GUI sprite
 * for a window object (type byte 0x23, sprite 0x29, animation 3, palette 0, priority 2, sub-record fields),
 * sets the state byte to 4, then runs one sprite update step.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BC68-0811BCD8 THUMB, bn6f asm32.s:30460). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initWindowGuiSprite_811BC68_typed) */
static Next L_battle_initWindowGuiSprite_811BC68(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811BC68:;
    /* 0811BC68: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811BC6A: mov r0, #0x23 */
    r0 = 0x23;
    /* 0811BC6C: strb r0, [r5] */
    ST8(r5, r0);
    /* 0811BC6E: ldrb r0, [r5,#4] */
    r0 = LD8(r5 + 4);
    /* 0811BC70: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0811BC72: ldr r1, off_811BCC8 // =off_811BCCC */
    r1 = A_off_811BCCC;
    /* 0811BC74: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 0811BC76: mov r0, #0x29 */
    r0 = 0x29;
    /* 0811BC78: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x811BC7C | 1u;
        CALL_LEAF(initGuiSprite_8002770, 0x811BC7C);
        SYNC_CHECK(0x811BC7C, R5);
        lr = LR;
        RET_ASSERT(0x811BC7C);
    }
    /* 0811BC7C: mov r0, #3 */
    r0 = 3;
    /* 0811BC7E: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811BC82 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x811BC82);
        SYNC_CHECK(0x811BC82, R1, R5);
        lr = LR;
        RET_ASSERT(0x811BC82);
    }
    /* 0811BC82: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x811BC86 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x811BC86);
        SYNC_CHECK(0x811BC86, R5);
        lr = LR;
        RET_ASSERT(0x811BC86);
    }
    /* 0811BC86: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x811BC8A | 1u;
        CALL_LEAF(sprite_noShadow, 0x811BC8A);
        SYNC_CHECK(0x811BC8A, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811BC8A);
    }
    /* 0811BC8A: mov r0, #0 */
    r0 = 0;
    /* 0811BC8C: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811BC90 | 1u;
        CALL_LEAF(sprite_setPalette, 0x811BC90);
        SYNC_CHECK(0x811BC90, R1, R5);
        lr = LR;
        RET_ASSERT(0x811BC90);
    }
    /* 0811BC90: mov r0, #2 */
    r0 = 2;
    /* 0811BC92: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x811BC96 | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x811BC96);
        SYNC_CHECK(0x811BC96, R5);
        lr = LR;
        RET_ASSERT(0x811BC96);
    }
    /* 0811BC96: ldr r0, off_811BCB8 // =off_811BCBC */
    r0 = A_off_811BCBC;
    /* 0811BC98: ldrb r1, [r5,#5] */
    r1 = LD8(r5 + 5);
    /* 0811BC9A: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 0811BC9C: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811BC9E: bl slotList_storeHalfwordAndClearField_800306C */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811BCA2 | 1u;
        CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811BCA2);
        SYNC_CHECK(0x811BCA2, R1, R5);
        lr = LR;
        RET_ASSERT(0x811BCA2);
    }
    /* 0811BCA2: mov r0, #8 */
    r0 = 8;
    /* 0811BCA4: bl sprite_setSubEntryPaletteBank_800304A */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x811BCA8 | 1u;
        CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811BCA8);
        SYNC_CHECK(0x811BCA8, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811BCA8);
    }
    /* 0811BCA8: mov r0, #3 */
    r0 = 3;
    /* 0811BCAA: bl sprite_setSubRecordFieldA_8003060 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5) LR = (u32)0x811BCAE | 1u;
        CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811BCAE);
        SYNC_CHECK(0x811BCAE, R1, R5);
        lr = LR;
        RET_ASSERT(0x811BCAE);
    }
    /* 0811BCAE: mov r0, #4 */
    r0 = 4;
    /* 0811BCB0: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811BCB2: bl sprite_runUpdateStep_811BD34 */
    {
        SYNC_SNAP(R5) LR = (u32)0x811BCB6 | 1u;
        CALL_LEAF(sprite_runUpdateStep_811BD34, 0x811BCB6);
        SYNC_CHECK(0x811BCB6, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811BCB6);
    }
    /* 0811BCB6: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_initWindowGuiSprite_811BC68_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_initWindowGuiSprite_811BC68);
    LR = return_address;
    return R0;
}

/*
 * battle_initWindowGuiSprite_811BC68(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4
 * r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_initWindowGuiSprite_811BC68(void) {
    R0 = battle_initWindowGuiSprite_811BC68_typed(R5);
    return DONE;
}

/* ── text_loadWindowGlyphs ── */
/*
 * text_loadWindowGlyphs: Selects one of the text engine's three glyph buffers by a window-id byte and has the
 * text-gfx renderer copy that window's glyphs into its VRAM tile slot, then marks the window loaded.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BCD8-0811BD34 THUMB, bn6f asm32.s:30510). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is text_loadWindowGlyphs_typed) */
static Next L_text_loadWindowGlyphs(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz;
L_0811BCD8:;
    /* 0811BCD8: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0811BCDA: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 0811BCDC: ldrb r7, [r5,#5] */
    r7 = LD8(r5 + 5);
    /* 0811BCDE: ldr r4, off_811BD04 // =dword_811BD30 */
    r4 = A_dword_811BD30;
    /* 0811BCE0: ldrb r1, [r4,r7] */
    r1 = LD8(r4 + r7);
    /* 0811BCE2: ldr r0, off_811BD08 // =eTextScript201BF20 */
    r0 = A_eTextScript201BF20;
    /* 0811BCE4: ldr r2, off_811BD0C // =off_811BD10 */
    r2 = A_off_811BD10;
    /* 0811BCE6: lsl r7, r7, #2 */
    r7 = (r7 << 2);
    /* 0811BCE8: ldr r2, [r2,r7] */
    r2 = LD32(r2 + r7);
    /* 0811BCEA: ldr r3, off_811BD1C // =byte_811BD20 */
    r3 = A_byte_811BD20;
    /* 0811BCEC: ldr r3, [r3,r7] */
    r3 = LD32(r3 + r7);
    /* 0811BCEE: mov r4, #9 */
    r4 = 9;
    /* 0811BCF0: mov r5, #1 */
    r5 = 1;
    /* 0811BCF2: ldr r6, off_811BD2C // =textFontGlyphTiles_86A5D60 */
    r6 = A_textFontGlyphTiles_86A5D60;
    /* 0811BCF4: mov r7, #0 */
    r7 = 0;
    /* 0811BCF6: bl renderTextGfx_8045F8C */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        R6 = r6;
        R7 = r7;
        LR = (u32)0x811BCFA | 1u;
        CALL_LEAF(renderTextGfx_8045F8C, 0x811BCFA);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x811BCFA);
    }
    /* 0811BCFA: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 0811BCFC: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 0811BCFE: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811BD00: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 text_loadWindowGlyphs_typed(u32 text_window_struct) {
    R5 = text_window_struct;
    u32 return_address = LR;
    run(L_text_loadWindowGlyphs);
    LR = return_address;
    return R0;
}

/*
 * text_loadWindowGlyphs(r5 = text_window_struct) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next text_loadWindowGlyphs(void) {
    R0 = text_loadWindowGlyphs_typed(R5);
    return DONE;
}

/* ── sprite_runUpdateStep_811BD34 ── */
/*
 * sprite_runUpdateStep_811BD34: Proposed name: sprite_runUpdateStep_811BD34. Wrapper that runs one sprite
 * update step by calling sprite_update.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BD34-0811BD3C THUMB, bn6f asm32.s:30555). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_runUpdateStep_811BD34_typed) */
static Next L_sprite_runUpdateStep_811BD34(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0811BD34:;
    /* 0811BD34: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811BD36: bl sprite_update */
    {
        LR = (u32)0x811BD3A | 1u;
        CALL_LEAF(sprite_update, 0x811BD3A);
        lr = LR;
        RET_ASSERT(0x811BD3A);
    }
    /* 0811BD3A: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sprite_runUpdateStep_811BD34_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_runUpdateStep_811BD34);
    LR = return_address;
    return R0;
}

/*
 * sprite_runUpdateStep_811BD34(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sprite_runUpdateStep_811BD34(void) {
    R0 = sprite_runUpdateStep_811BD34_typed(R5);
    return DONE;
}

/* ── sprite_makeUnscalableWrapper ── */
/*
 * sprite_makeUnscalableWrapper: Thin wrapper that calls sprite_clearScaleCounterAndMakeUnscalable on the sprite
 * passed in r0, likely an alternate entry point (e.g. for a callback table).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BD3C-0811BD64 THUMB, bn6f asm32.s:30566). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_makeUnscalableWrapper_typed) */
static Next L_sprite_makeUnscalableWrapper(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0811BD3C:;
    /* 0811BD3C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811BD3E: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x811BD42 | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811BD42);
        lr = LR;
        RET_ASSERT(0x811BD42);
    }
    /* 0811BD42: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sprite_makeUnscalableWrapper_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_makeUnscalableWrapper);
    LR = return_address;
    return R0;
}

/*
 * sprite_makeUnscalableWrapper(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6
 * r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next sprite_makeUnscalableWrapper(void) {
    R0 = sprite_makeUnscalableWrapper_typed(R5);
    return DONE;
}

/* ── submenu_runModeHandler_811BD64 ── */
/* Run the submenu's current mode handler.
 * The mode byte of the object (its current state) is a byte offset into the three-entry
 * mode handler table. */

enum { MODE_SELECTED_NAVI_SPRITE = 0, MODE_OBJECT_UPDATE = 4, MODE_UNSCALABLE_SPRITE = 8 };

void setup_navi_sprite(S2008450 *sprite);
u32 dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(BattleObject *object);
void sprite_make_unscalable_mode(S2008450 *sprite);

/* current_object receives the object the object-update handler ends on; the other
 * modes do not write it. */
static void run_submenu_mode(S2008450 *sprite, u32 *current_object) {
    /* The mode byte and the object update use the battle object layout of the same memory. */
    BattleObject *object = (BattleObject *)sprite;

    switch (object->CurState) {
    case MODE_SELECTED_NAVI_SPRITE:
        setup_navi_sprite(sprite);
        break;
    case MODE_OBJECT_UPDATE:
        *current_object = dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(object);
        break;
    case MODE_UNSCALABLE_SPRITE:
        sprite_make_unscalable_mode(sprite);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* submenu_runModeHandler_811BD64(r5 = object) -> r5 as the mode handler leaves it */
Next submenu_runModeHandler_811BD64(void) {
    u32 saved_r6 = R6;
    run_submenu_mode(G(S2008450, R5), &R5);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── petSprite_setupSelectedNaviSprite_811BD88 ── */
CurPETNaviInfo read_cur_pet_navi(void);
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
u32 read_event_byte_200AD04(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 init_pet_navi_sprite(u32 slot_index, S2008450 *sprite_record, u32 r3_in);
u32 dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(BattleObject *object);

enum {
    SELECTED_NAVI_FRAME_BASE = 0x0B,   /* added to a nonzero selected navi to get its frame */
    NAVI_STATS_FRAME_OFFSET = 0x17,    /* NaviStats byte used as the frame when no navi is selected */
    ALTERNATE_FRAME_SHIFT = 0x17,      /* moves a stats frame to its alternate set */
    ALTERNATE_FRAME_BLOCK_FLAG = 0x163 /* story flag that keeps the normal set */
};

/* Sets up the PET navi sprite: marks it active, picks its frame from the navi data,
 * stores the frame, refreshes the visual and dispatches it.
 * Returns the object pointer the dispatch leaves behind. */
static u32 setup_selected_navi_sprite(S2008450 *sprite) {
    sprite->Flags = OBJECT_FLAG_ACTIVE;

    CurPETNaviInfo selected = read_cur_pet_navi();
    u32 lookup_address = selected.game_state; /* handed on to the visual setup */
    u32 frame;

    if (selected.navi != 0) {
        frame = selected.navi + SELECTED_NAVI_FRAME_BASE;
    } else {
        NaviStatsByteResult stat = find_curpet_navi_stats_byte(selected.navi, NAVI_STATS_FRAME_OFFSET);
        frame = stat.value;
        lookup_address = stat.entry;

        /* Use the alternate set only when the event byte is nonzero and the flag is clear. */
        if (read_event_byte_200AD04() != 0) {
            EventFlagByte flag =
                story_flag_test_from_immediate(ALTERNATE_FRAME_BLOCK_FLAG >> 8, ALTERNATE_FRAME_BLOCK_FLAG & 0xFF);
            lookup_address = flag.address;
            if ((flag.value & flag.mask) == 0) {
                frame += ALTERNATE_FRAME_SHIFT;
            }
        }
    }

    sprite->AnimationWord = frame;
    init_pet_navi_sprite(frame, sprite, lookup_address);
    sprite->CurState = CUR_STATE_UPDATE;
    return dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC((BattleObject *)sprite);
}

void setup_navi_sprite(S2008450 *sprite) {
    setup_selected_navi_sprite(sprite);
}

/* petSprite_setupSelectedNaviSprite_811BD88: r5 = sprite state pointer. */
Next petSprite_setupSelectedNaviSprite_811BD88(void) {
    u32 kept = R4;
    R5 = setup_selected_navi_sprite(G(S2008450, R5));
    R4 = kept;
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchObjectUpdate_811BDCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 status_value;
    bool z, n;
} call_object_checkStatusFlag_811BE90_result;
/* register form: generated wrapper: object_checkStatusFlag_811BE90 has no typed C interface yet */
static inline call_object_checkStatusFlag_811BE90_result call_object_checkStatusFlag_811BE90(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_checkStatusFlag_811BE90);
    return (call_object_checkStatusFlag_811BE90_result){R2, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 scratch0, scratch1, scratch2, scratch3, scratch4, object;
    bool z, n, c, v;
} call_sprite_update_result_sprite_dispatchObjectUpdate_811BDCC;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_dispatchObjectUpdate_811BDCC
call_sprite_update_sprite_dispatchObjectUpdate_811BDCC(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_dispatchObjectUpdate_811BDCC){
        R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Call the per-state handler for this object. The handler is read from the jump
 * table at A_off_811BDE8 using the object's state byte. It takes the object in r5
 * and the table index in r1, and may change r5, so return the (possibly updated)
 * object. */
/* register form: the handler is reached through a code address (mov lr, pc; bx rN)
 * and reads its object from r5 and its table index from r1 */
static u32 call_status_handler(u32 handler, u32 index, u32 object) {
    R0 = handler;
    R1 = index;
    R5 = object;
    GUEST_CALL_ADDR(handler);
    return R5;
}

/* Run the object's state handler, then update the sprite only if its status
 * check passes (Z set means the check failed, so skip the update).
 * Returns the (possibly updated) object address. */
u32 dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(BattleObject *object) {
    u32 state_index = object->CurAction;
    u32 handler = off_811BDE8[state_index / sizeof(*off_811BDE8)]; /* Per-state handler jump table */
    u32 object_addr = (uintptr_t)object;

    object_addr = call_status_handler(handler, state_index, object_addr);

    if (call_object_checkStatusFlag_811BE90(object_addr).z) {
        return object_addr; /* check failed: leave the sprite alone */
    }
    return call_sprite_update_sprite_dispatchObjectUpdate_811BDCC(G(BattleObject, object_addr)).object;
}

/* sprite_dispatchObjectUpdate_811BDCC(r5 = object) -> r5 */
Next sprite_dispatchObjectUpdate_811BDCC(void) {
    R5 = dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_callAdjustByOffset_811BDEC ── */
u32 adjust_sprite_offset(S2008450 *obj);

/* Repositions the object's sprite by its per-type offset and returns the callee's result. */
u32 forward_adjust_sprite_offset(S2008450 *obj) {
    return adjust_sprite_offset(obj);
}

/* sprite_callAdjustByOffset_811BDEC(r5) -> r3 */
Next sprite_callAdjustByOffset_811BDEC(void) {
    R3 = forward_adjust_sprite_offset(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_makeSpriteUnscalableMode_811BDF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_makeSpriteUnscalableMode_811BDF4(
    S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Clears the sprite's scale counter and makes it unscalable. The original is a pure
 * tail-forward: it calls the sprite routine and returns straight to its caller, so the
 * callee's registers and flags are left as they are. */
void sprite_make_unscalable_mode(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_makeSpriteUnscalableMode_811BDF4(sprite);
}

/* submenu_makeSpriteUnscalableMode_811BDF4(r5 = sprite) -> callee's r0-r7, flags, lr */
Next submenu_makeSpriteUnscalableMode_811BDF4(void) {
    sprite_make_unscalable_mode(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setPositionByStructIndex_811BDFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *entry;
    bool z;
} call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC
call_getStructFrom2008450_sprite_setPositionByStructIndex_811BDFC(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC){result.address,
                                                                                      result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_setPositionByStructIndex_811BDFC(u32 x, u32 y,
                                                                                      BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Sets a sprite's coordinates from the struct at the given index, if that struct exists.
 * x, y: the two coordinate values, passed through to sprite_setCoordinates.
 * structIndex: index looked up by getStructFrom2008450.
 * callerValue: the caller's value of this argument. The original's pop restores it on every path,
 * so it is returned unchanged. */
u32 set_position_by_struct_index(u32 x, u32 y, u32 structIndex, u32 callerValue) {
    call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC found =
        call_getStructFrom2008450_sprite_setPositionByStructIndex_811BDFC(structIndex);
    if (found.z) {
        return callerValue; /* no struct at that index: nothing to do */
    }
    call_sprite_setCoordinates_sprite_setPositionByStructIndex_811BDFC(x, y, found.entry);
    return callerValue;
}

/* sprite_setPositionByStructIndex_811BDFC(r0 = x, r1 = y, r2 = struct index, r5 preserved) */
Next sprite_setPositionByStructIndex_811BDFC(void) {
    R5 = set_position_by_struct_index(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── petSprite_setVisualForSelectedNavi_811BE1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6;
} call_initGuiSprite_8002770_result;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result call_initGuiSprite_8002770(u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result){R4, R5, R6};
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C(u32 r0, S2008450 *r5) {
    slot_store_halfword_and_clear_field((u16)r0, r5);
}

typedef struct {
    u32 r2;
} call_sprite_setPriority_8002E14_result;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result call_sprite_setPriority_8002E14(u32 r0, S2008450 *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, (ObjectHeader *)r5);
    return (call_sprite_setPriority_8002E14_result){result.priorityMask};
}

u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
/* generated wrapper: sprite_setSubRecordFieldA_8003060 calls its typed function set_sub_record_field_a_sprite_setSubRecordFieldA_8003060 directly (C values, no guest registers) */
static inline void call_sprite_setSubRecordFieldA_8003060(u32 value, ObjectHeader *obj) {
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(obj, (u8)value);
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_setCoordinates(u32 x, u32 y, u32 sprite) {
    return set_sprite_coordinates(x, y, G(BattleObject, sprite)).block;
}

/* Initialize (or stamp) the GUI sprite for the given slot. */
u32 init_pet_navi_sprite(u32 slot_index, S2008450 *sprite_record, u32 r3_in) {
    /* Mark the sprite record as "entered" (state 1). */
    sprite_record->Flags = 1;

    /* Look up the sprite-type table for this slot. If zero, the slot has no entry. */
    u32 table_val = byte_811BF94[slot_index];
    if (table_val == 0) {
        return r3_in;
    }

    /* Bring up the GUI sprite shell. The sprite type comes from the table, the flag is 1. */
    call_initGuiSprite_8002770(table_val, 1, sprite_record);

    /* Mark the sprite record as fully initialized (state 0x23). */
    sprite_record->Flags = 0x23;

    /* Set animation 0, pull in the frame data, disable the shadow, set palette bank 4. */
    call_sprite_setAnimation(0, (ObjectHeader *)sprite_record);
    call_sprite_loadAnimationData((ObjectHeader *)sprite_record);
    call_sprite_noShadow((ObjectHeader *)sprite_record);
    call_sprite_setSubEntryPaletteBank_800304A(4, (ObjectHeader *)sprite_record);

    /* Pick the palette index from the kind byte at sprite_record+0xC.
     *   - kind 0x17 is the current PET Navi: ask the live Navi for stats byte 0x0E. If the
     *     Navi has no data (0xFF), use the "no data" palette (0x0C); otherwise look the
     *     palette up in the table at index 0x17.
     *   - any other kind: look the palette up directly at offset = kind. */
    u8 kind = sprite_record->Animation;
    u8 palette_index;
    if (kind == 0x17) {
        u8 navi = call_GetCurPETNavi();
        u8 stat_byte = call_GetCurPETNaviStatsByte(navi, 0xE);
        if (stat_byte == 0xFF) {
            palette_index = 0x0C;
        } else {
            palette_index = byte_811BFD8[23];
        }
    } else {
        palette_index = byte_811BFD8[kind];
    }
    call_sprite_setPalette(palette_index, (ObjectHeader *)sprite_record);

    /* Stash a magic halfword (0x120) in the slot list, then set BG priority to 2. */
    call_slotList_storeHalfwordAndClearField_800306C(0x120, sprite_record);
    call_sprite_setPriority_8002E14(2, sprite_record);

    /* Sub-record field A holds a per-kind visual variant. Re-read kind — intervening
     * sprite helpers may have modified sprite_record+0xC. */
    u8 kind2 = sprite_record->Animation;
    call_sprite_setSubRecordFieldA_8003060(byte_811BFB6[kind2], (ObjectHeader *)sprite_record);

    /* Coordinates come from a packed (x, y) s16 table indexed by kind. Re-read kind. */
    u8 kind3 = sprite_record->Animation;
    const Rec_byte_811BF0C *xy_base = &byte_811BF0C[kind3];
    s16 x = xy_base->unk_00;
    s16 y = xy_base->unk_02;
    /* ldrsh sign-extends, so cast through s32 to u32. */
    return call_sprite_setCoordinates(x, y, (u32)(uintptr_t)sprite_record);
}

Next petSprite_setVisualForSelectedNavi_811BE1C(void) {
    init_pet_navi_sprite(R0, G(S2008450, R5), R3);
    RETURN_TO_CALLER();
}

/* ── object_checkStatusFlag_811BE90 ── */
/* Reads the status byte of the object in r5: the byte at table[obj->field_0xC].
 * Returns the byte; the caller only needs its zero/nonzero state. */
u8 read_object_status_flag(Rec_read_object_status_flag_obj *obj) {
    u32 index = obj->unk_0C;
    return byte_811BF94[index];
}

/* object_checkStatusFlag_811BE90(r5 = object) -> flags (N/Z from the byte), r2 = table base */
Next object_checkStatusFlag_811BE90(void) {
    u8 flag = read_object_status_flag(G(Rec_read_object_status_flag_obj, R5));
    R2 = A_byte_811BF94;
    SET_FLAGS_NZ(flag);
    RETURN_TO_CALLER();
}

/* ── adjustSpriteByOffset_811BE9C ── */
/* Sprite position offset table (signed 16-bit dx,dy pairs indexed by sprite ID). */
#define SPRITE_OFFSET_TABLE byte_811BF0C

/* Sprite attribute flag table (one byte per sprite ID). */
#define SPRITE_FLAG_TABLE byte_811BF94

/* Values written to the sprite object's first byte after repositioning. */
#define SPRITE_ATTR_NORMAL  0x01
#define SPRITE_ATTR_SPECIAL 0x23

SpriteCoords sprite_get_coordinates(BattleObject *sprite);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Reposition a sprite by its per-type offset, then tag it normal or special.
 * Returns the address of the sprite position block that was written.
 * The sprite ID is re-read for the tag after the position has been set. */
u32 adjust_sprite_offset(S2008450 *obj) {
    SpriteCoords pos = sprite_get_coordinates((BattleObject *)obj);

    const Rec_byte_811BF0C *offset = &(SPRITE_OFFSET_TABLE)[obj->Animation];
    u32 new_x = pos.x + offset->unk_00;
    u32 new_y = pos.y + offset->unk_02;
    SpriteBlock block = set_sprite_coordinates(new_x, new_y, (BattleObject *)obj);

    u8 *flag_table = SPRITE_FLAG_TABLE;
    obj->Flags = flag_table[obj->Animation] != 0 ? SPRITE_ATTR_SPECIAL : SPRITE_ATTR_NORMAL;

    return block.block;
}

/* adjustSpriteByOffset_811BE9C(r5 = sprite object ptr) -> r3 = sprite position block */
Next adjustSpriteByOffset_811BE9C(void) {
    R3 = adjust_sprite_offset(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── struct_setRecordStatusByKind_811BED4 ── */
/* Status byte stamped on a record whose kind is marked (non-zero) in byte_811BF94. */
enum { RECORD_STATUS_MARKED_KIND = 0x23 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_getStructFrom2008450_result_sub_811BED4_address *address;
    bool z;
} call_getStructFrom2008450_result_sub_811BED4;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811BED4 call_getStructFrom2008450_sub_811BED4(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811BED4){
        G(Rec_getStructFrom2008450_result_sub_811BED4_address, result.address), result.flagByte == 0};
}

/* Set the status byte of a record in the shared structure pool according to its kind.
 * Does nothing if the record's status byte is zero (not in use).
 * enable_flag == 0 stores 1 unconditionally; otherwise a marked kind gets RECORD_STATUS_MARKED_KIND
 * and any other kind gets 1. */
void set_object_state_byte(u32 enable_flag, u32 object_id) {
    call_getStructFrom2008450_result_sub_811BED4 found = call_getStructFrom2008450_sub_811BED4(object_id);
    if (found.z) {
        return;
    }

    u32 status = 1;
    if (enable_flag != 0) {
        u8 kind = found.address->unk_0C;
        u8 kind_is_marked = byte_811BF94[kind];
        if (kind_is_marked != 0) {
            status = RECORD_STATUS_MARKED_KIND;
        }
    }
    found.address->unk_00 = status;
}

/* struct_setRecordStatusByKind_811BED4(r0 = enable flag, r1 = object id) -> no results; r5 and r7 preserved */
Next struct_setRecordStatusByKind_811BED4(void) {
    set_object_state_byte(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sprite_spawnObjectType23 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sprite_spawnObjectType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct {
    u32 r2, r4, r5;
} call_sprite_loadAnimationData_result_sprite_spawnObjectType23;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_spawnObjectType23
call_sprite_loadAnimationData_sprite_spawnObjectType23(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_spawnObjectType23){R2, R4, R5};
}

typedef struct {
    u32 r1;
} call_sprite_noShadow_result_sprite_spawnObjectType23;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_sprite_spawnObjectType23 call_sprite_noShadow_sprite_spawnObjectType23(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_sprite_spawnObjectType23){R1};
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sprite_spawnObjectType23(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct {
    u32 r2;
} call_sprite_setSubEntryPaletteBank_800304A_result_sprite_spawnObjectType23;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sprite_spawnObjectType23
call_sprite_setSubEntryPaletteBank_800304A_sprite_spawnObjectType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sprite_spawnObjectType23){R2};
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sprite_spawnObjectType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_sprite_spawnObjectType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct {
    u32 r2;
} call_sprite_setPriority_8002E14_result_sprite_spawnObjectType23;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sprite_spawnObjectType23
call_sprite_setPriority_8002E14_sprite_spawnObjectType23(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sprite_spawnObjectType23){R2};
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_sprite_spawnObjectType23(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5;
    bool z, n, c, v;
} call_sub_811C07C_result;
/* register form: generated wrapper: sprite_callUpdate_811C07C has no typed C interface yet */
static inline call_sub_811C07C_result call_sub_811C07C(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_callUpdate_811C07C);
    return (call_sub_811C07C_result){
        R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* loc_8002774(a1 = r0, a2 = r1), called through its address. The callee may clobber
 * registers, but the original keeps r4 and r6-r12 across this call, so they are saved
 * on entry and written back before returning. */
/* register form: raw code-address call; callee-saved guest registers are restored by hand */
static void guest_loc_8002774_sprite_spawnObjectType23(u32 a1, u32 a2) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    u32 saved_r9 = R9, saved_r10 = R10, saved_r11 = R11, saved_r12 = R12;

    R0 = a1;
    R1 = a2;
    GUEST_CALL(loc_8002774);

    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R10 = saved_r10;
    R11 = saved_r11;
    R12 = saved_r12;
}

/* Spawn a type-0x23 object at `object`. `a2` is r1 on entry and is passed through to
 * loc_8002774. The last wrapper call (sprite_callUpdate_811C07C) leaves r0-r5 and the flags as the
 * original does, so nothing is written after it. */
static void spawn_object_type23(S2008450 *object, u32 a2) {
    object->Flags = 0x23;
    guest_loc_8002774_sprite_spawnObjectType23(0x34, a2);

    call_sprite_setAnimation_sprite_spawnObjectType23((u32)object->Param1 + 8, (u32)(uintptr_t)object);
    call_sprite_loadAnimationData_sprite_spawnObjectType23((u32)(uintptr_t)object);
    call_sprite_noShadow_sprite_spawnObjectType23((u32)(uintptr_t)object);
    call_slotList_storeHalfwordAndClearField_800306C_sprite_spawnObjectType23(0x1F8, object);
    call_sprite_setSubEntryPaletteBank_800304A_sprite_spawnObjectType23(0xB, (u32)(uintptr_t)object);
    call_sprite_setPalette_sprite_spawnObjectType23(0, (u32)(uintptr_t)object);
    call_sprite_setSubRecordFieldA_8003060_sprite_spawnObjectType23(0, (u32)(uintptr_t)object);
    call_sprite_setPriority_8002E14_sprite_spawnObjectType23(0, object);

    /* Position comes from a table of (x, y) byte pairs, indexed by the object's slot. */
    {
        u32 slot = object->Param1;
        Rec_dword_811C078 *entry = G(Rec_dword_811C078, A_dword_811C078 + slot * 2);
        call_sprite_setCoordinates_sprite_spawnObjectType23(entry->unk_00, entry->unk_01, (u32)(uintptr_t)object);
    }

    object->CurState = 4;
    call_sub_811C07C(object);
}

/* sprite_spawnObjectType23: r5 = object, r1 = second argument, passed through to loc_8002774. */
Next sprite_spawnObjectType23(void) {
    spawn_object_type23(G(S2008450, R5), R1);
    RETURN_TO_CALLER();
}

/* ── sprite_callUpdate_811C07C ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Advance the object's sprite by calling sprite_update, and hand its results
 * back to the caller unchanged. */
SpriteUpdateResult update_sprite_and_pass_results(ObjectHeader *sprite) {
    return sprite_update_frame(sprite);
}

Next sprite_callUpdate_811C07C(void) {
    SpriteUpdateResult result = update_sprite_and_pass_results(G(ObjectHeader, R5));
    R0 = result.sub_frame_offset;
    R1 = result.palette_row;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_callClearScaleCounter_811C084 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C084(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Forwards to sprite_clearScaleCounterAndMakeUnscalable_804668A with r5 as its argument.
 * The callee's results (r0-r7, flags, lr) stay in the registers, so nothing is returned here. */
static void forward_clear_scale_counter_sub_811C084(S2008450 *r5_value) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C084(r5_value);
}

/* sprite_callClearScaleCounter_811C084: push {lr}; bl sprite_clearScaleCounterAndMakeUnscalable_804668A; pop {pc}
 * Calls the sprite routine, then returns to the caller's saved lr. The pop restores the
 * entry lr, so it is saved before the call and put back before returning. */
Next sprite_callClearScaleCounter_811C084(void) {
    u32 caller_lr = LR;
    forward_clear_scale_counter_sub_811C084(G(S2008450, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_dispatchStateHandler ── */
/* the handlers of off_811C0A0 (typed functions, called directly) */
SpriteUpdateResult init_centered_sprite(S2008450 *object, u32 spriteParam);
SpriteUpdateResult update_sprite_timer_state8(BattleObject *obj);
void copy_tiles_and_disable_scaling(ObjectHeader *scale_counter_addr);
/* Selectors of off_811C0A0 (a byte offset; the ROM words, in order: 0x0811c0ad, 0x0811c0f9, 0x0811c10f). */
enum {
    RUN_OBJECT_INIT_CENTERED_SPRITE = 0,
    RUN_OBJECT_UPDATE_SPRITE_TIMER_STATE8 = 4,
    RUN_SUB_811C10E = 8,
};

/* Run the handler for the object's current state: initialise the centred sprite,
 * update the sprite timer, or copy the tiles and make the sprite unscalable.
 * The sprite handlers replace the caller's sprite result; the other paths leave it as it was. */
static void dispatch_object_state_object_dispatchStateHandler(BattleObject *object, S2008450 *centeredObject,
                                                              ObjectHeader *scale_counter_addr,
                                                              SpriteUpdateResult *sprite) {
    u32 stateOffset = object->CurState;
    /* State handler table, indexed by the state byte offset */

    switch (stateOffset) {
    case RUN_OBJECT_INIT_CENTERED_SPRITE:
        *sprite = init_centered_sprite(centeredObject, stateOffset);
        break;
    case RUN_OBJECT_UPDATE_SPRITE_TIMER_STATE8:
        *sprite = update_sprite_timer_state8(object);
        break;
    case RUN_SUB_811C10E:
        copy_tiles_and_disable_scaling(scale_counter_addr);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2023b500) */
        break;
    }
}

/* object_dispatchStateHandler(object in the object register); the remaining outputs are left as the handler leaves them */
Next object_dispatchStateHandler(void) {
    u32 entryR1 = R1;
    SpriteUpdateResult sprite = {.palette_record = R2, .last_sub_frame = R3};
    dispatch_object_state_object_dispatchStateHandler(G(BattleObject, R5), G(S2008450, R5), G(ObjectHeader, R5),
                                                      &sprite);
    R1 = entryR1, R2 = sprite.palette_record, R3 = sprite.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_initCenteredSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5, r6;
} call_initGuiSprite_8002770_result_object_initCenteredSprite;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_object_initCenteredSprite
call_initGuiSprite_8002770_object_initCenteredSprite(u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_object_initCenteredSprite){R4, R5, R6};
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initCenteredSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_object_initCenteredSprite(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_initCenteredSprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initCenteredSprite(u32 r0, S2008450 *r5) {
    slot_store_halfword_and_clear_field((u16)r0, r5);
}

PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_object_initCenteredSprite(u32 bank, ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
/* generated wrapper: sprite_setSubRecordFieldA_8003060 calls its typed function set_sub_record_field_a_sprite_setSubRecordFieldA_8003060 directly (C values, no guest registers) */
static inline void call_sprite_setSubRecordFieldA_8003060_object_initCenteredSprite(u32 value, ObjectHeader *obj) {
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(obj, (u8)value);
}

typedef struct {
    u32 r2;
} call_sprite_setPriority_8002E14_result_object_initCenteredSprite;
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline call_sprite_setPriority_8002E14_result_object_initCenteredSprite
call_sprite_setPriority_8002E14_object_initCenteredSprite(u32 r0, S2008450 *r5) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(r0, (ObjectHeader *)r5);
    return (call_sprite_setPriority_8002E14_result_object_initCenteredSprite){result.priorityMask};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_object_initCenteredSprite(u32 x, u32 y, u32 sprite) {
    set_sprite_coordinates(x, y, G(BattleObject, sprite));
}

SpriteUpdateResult update_sprite_timer_state8(BattleObject *obj);
/* generated wrapper: object_updateSpriteTimerState8 calls its typed function update_sprite_timer_state8 directly (C values, no guest registers) */
static inline SpriteUpdateResult call_object_updateSpriteTimerState8(u32 obj) {
    return update_sprite_timer_state8(G(BattleObject, obj));
}

SpriteUpdateResult init_centered_sprite(S2008450 *object, u32 spriteParam) {
    object->Flags = 0x23;
    call_initGuiSprite_8002770_object_initCenteredSprite(0x3D, spriteParam, object);
    call_sprite_setAnimation_object_initCenteredSprite(4, (ObjectHeader *)object);
    call_sprite_loadAnimationData_object_initCenteredSprite((ObjectHeader *)object);
    call_sprite_noShadow_object_initCenteredSprite((ObjectHeader *)object);

    call_slotList_storeHalfwordAndClearField_800306C_object_initCenteredSprite(0x3C0, object);
    call_sprite_setSubEntryPaletteBank_800304A_object_initCenteredSprite(15, (ObjectHeader *)object);
    call_sprite_setSubRecordFieldA_8003060_object_initCenteredSprite(0, (ObjectHeader *)object);
    call_sprite_setPriority_8002E14_object_initCenteredSprite(1, object);

    /* Center horizontally before reusing the Y coordinate field as a timer. */
    call_sprite_setCoordinates_object_initCenteredSprite(120, object->Params, (uintptr_t)object);
    object->CurState = 4;
    object->Param1 = 16;
    return call_object_updateSpriteTimerState8((uintptr_t)object);
}

Next object_initCenteredSprite(void) {
    SpriteUpdateResult result = init_centered_sprite(G(S2008450, R5), R1);
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteTimerState8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline SpriteUpdateResult call_sprite_update_object_updateSpriteTimerState8(BattleObject *object_addr) {
    return sprite_update_frame(((ObjectHeader *)object_addr));
}

#define OBJ_STATE_TIMER_EXPIRED 8

/* Advance the object's sprite animation and count down its timer;
 * when the timer runs out, move the object to state 8. */
SpriteUpdateResult update_sprite_timer_state8(BattleObject *obj) {
    /* the sprite routine works on the object by address; its results are not needed here */
    SpriteUpdateResult result = call_sprite_update_object_updateSpriteTimerState8(obj);

    s32 remaining = obj->Param1 - 1;
    obj->Param1 = remaining;
    /* a timer that was already 0 goes negative here and also counts as expired */
    if (remaining <= 0) {
        obj->CurState = OBJ_STATE_TIMER_EXPIRED;
    }
    return result;
}

/* object_updateSpriteTimerState8(r5 = object) */
Next object_updateSpriteTimerState8(void) {
    SpriteUpdateResult result = update_sprite_timer_state8(G(BattleObject, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_call8002676ThenMakeUnscalable_811C10E ── */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
void copy_chatbox_tiles(void);

/* Run the chatbox tile copy, then clear the sprite's scale counter and make the
 * sprite unscalable. */
void copy_tiles_and_disable_scaling(ObjectHeader *scale_counter_addr) {
    copy_chatbox_tiles();
    clear_scale_counter_and_make_unscalable(scale_counter_addr);
}

/* sprite_call8002676ThenMakeUnscalable_811C10E(r5 = sprite's scale counter); r2, r3 and r5 are left as the callees set them */
Next sprite_call8002676ThenMakeUnscalable_811C10E(void) {
    copy_tiles_and_disable_scaling(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBeastOutGuiState_811C11C ── */
/* BeastOut GUI dispatcher: the object's state byte (a byte offset into the
 * handler table) selects set-up, per-frame update or clearing the sprite scale. */

enum {
    STATE_INIT_GUI = 0,
    STATE_UPDATE_FRAME = 4,
    STATE_CLEAR_SPRITE_SCALE_battle_dispatchBeastOutGuiState_811C11C = 8
};

SpriteUpdateResult init_beast_out_overworld_gui(u32 fallback_sprite, BattleObject *object);
SpriteUpdateResult update_request_bbs_frame(ObjectHeader *sprite_object);
void clear_beast_out_sprite_scale(S2008450 *sprite);

/* Run the handler for the object's current state. The set-up and update handlers
 * hand back the palette record and last sub-frame index of their sprite update;
 * clearing the scale leaves both outputs to its callee. */
static void run_state_handler(S2008450 *object, u32 *palette_record, u32 *last_sub_frame) {
    u32 state = object->CurState; /* raw table byte offset, not scaled */
    SpriteUpdateResult frame;

    switch (state) {
    case STATE_INIT_GUI:
        /* the set-up handler's fallback sprite is the state value itself */
        frame = init_beast_out_overworld_gui(state, (BattleObject *)object);
        *palette_record = frame.palette_record;
        *last_sub_frame = frame.last_sub_frame;
        break;
    case STATE_UPDATE_FRAME:
        frame = update_request_bbs_frame((ObjectHeader *)object);
        *palette_record = frame.palette_record;
        *last_sub_frame = frame.last_sub_frame;
        break;
    case STATE_CLEAR_SPRITE_SCALE_battle_dispatchBeastOutGuiState_811C11C:
        clear_beast_out_sprite_scale(object);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* battle_dispatchBeastOutGuiState_811C11C(r5 = object, lr = return address) -> r2 r3 r5 r10 r11 */
Next battle_dispatchBeastOutGuiState_811C11C(void) {
    u32 object = R5;
    run_state_handler(G(S2008450, R5), &R2, &R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastOutOverworldGui_811C13C ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult update_request_bbs_frame(ObjectHeader *sprite_object);

enum {
    BEAST_OUT_GUI_SPRITE_ID = 0x3E,
    BEAST_OUT_GUI_SPRITE_BYTE3 = 0x80,
    BEAST_OUT_GUI_PRIORITY = 3,
    BEAST_OUT_GUI_SLOT_HALFWORD = 0x390,
    BEAST_OUT_GUI_X = 0xD8,
    BEAST_OUT_GUI_Y = 7
};

/* Sets up the beast-out overworld GUI sprite for a battle object: marks the
 * object's flags, loads the GUI sprite, configures animation, shadow, palette,
 * priority and position, then runs one frame update.
 * Returns what that frame update leaves behind. */
SpriteUpdateResult init_beast_out_overworld_gui(u32 fallback_sprite, BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    ObjectHeader *object_addr = (ObjectHeader *)object;

    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);
    init_gui_sprite_initGuiSprite_8002770(BEAST_OUT_GUI_SPRITE_ID, fallback_sprite, (uintptr_t)object_addr,
                                          BEAST_OUT_GUI_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(0, header, (uintptr_t)object_addr);
    set_sprite_palette(0, header);
    set_sprite_priority_sprite_setPriority_8002E14(BEAST_OUT_GUI_PRIORITY, object_addr);
    slot_store_halfword_and_clear_field(BEAST_OUT_GUI_SLOT_HALFWORD, ((S2008450 *)object_addr));
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);
    object->CurState = CUR_STATE_UPDATE;
    set_sprite_coordinates(BEAST_OUT_GUI_X, BEAST_OUT_GUI_Y, object);
    return update_request_bbs_frame(header);
}

/* battleObject_initBeastOutOverworldGui_811C13C: inputs r1 (fallback sprite), r5 (battle object) -> r2, r3, r5 */
Next battleObject_initBeastOutOverworldGui_811C13C(void) {
    u32 object = R5;
    SpriteUpdateResult frame = init_beast_out_overworld_gui(R1, G(BattleObject, object));
    R2 = frame.palette_record;
    R3 = frame.last_sub_frame;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── reqBBS_updateFrame_811C18C ── */
void show_request_counts(ReqBBSGui *gui);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* reqBBS_updateFrame_811C18C — per-frame update of the request BBS screen.
 *
 * Refreshes the request counts shown by the request BBS GUI (eReqBBSGui), then
 * runs the sprite update for the object passed in by the caller. Returns what
 * the sprite update leaves behind.
 */
SpriteUpdateResult update_request_bbs_frame(ObjectHeader *sprite_object) {
    show_request_counts(&eReqBBSGui);

    return sprite_update_frame(sprite_object);
}

Next reqBBS_updateFrame_811C18C(void) {
    SpriteUpdateResult update = update_request_bbs_frame(G(ObjectHeader, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── battle_beastOutGuiClearSpriteScale_811C1A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_beastOutGuiClearSpriteScale_811C1A4(
    S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Beast-out GUI helper: clears the sprite's scale counter and makes it unscalable.
 * The original is a pure tail call (push lr; bl; pop pc), so the callee's
 * results in r0-r7 and the flags are what the caller receives. */
void clear_beast_out_sprite_scale(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_beastOutGuiClearSpriteScale_811C1A4(sprite);
}

/* battle_beastOutGuiClearSpriteScale_811C1A4(r5 = sprite) -> r0-r7, flags (set by the callee) */
Next battle_beastOutGuiClearSpriteScale_811C1A4(void) {
    clear_beast_out_sprite_scale(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchByClass_811C1AC ── */
void setup_gui_sprite_object(S2008450 *work);
SpriteUpdatePassResult sprite_update_passthrough(S2008450 *sprite);
void object_clear_sprite_scale(S2008450 *object_ptr);

/* Byte offsets into the handler table, as stored in the object's CurState */
enum {
    HANDLER_SETUP_GUI_SPRITE = 0,
    HANDLER_UPDATE_SPRITE_ANIM = 4,
    HANDLER_CLEAR_SPRITE_SCALE = 8,
};

/* Run the handler selected by the object's state: set up its GUI sprite, advance the sprite
 * animation, or clear the sprite's scaling. Only the animation update hands values on to the
 * caller; on the other paths the three outputs are not written. */
static void dispatch_battle_object(S2008450 *obj, u32 *third, u32 *fourth, u32 *sixth) {
    switch (obj->CurState) {
    case HANDLER_SETUP_GUI_SPRITE:
        setup_gui_sprite_object(obj);
        break;
    case HANDLER_UPDATE_SPRITE_ANIM: {
        SpriteUpdatePassResult update = sprite_update_passthrough(obj);
        *third = update.third;
        *fourth = update.fourth;
        *sixth = update.sixth;
        break;
    }
    case HANDLER_CLEAR_SPRITE_SCALE:
        object_clear_sprite_scale(obj);
        break;
    default:
        break; /* not in the handler table */
    }
}

/* battle_dispatchByClass_811C1AC(r5 = battle object) -> r2, r3, r5 */
Next battle_dispatchByClass_811C1AC(void) {
    dispatch_battle_object(G(S2008450, R5), &R2, &R3, &R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setupGuiResourceObject_811C1CC ── */
/* ------------------------------------------------------------------ *
 * Register-form helpers for the sprite/GUI routines this function
 * drives. None of them has a typed C interface yet, so each one just
 * loads the guest argument registers and calls through.
 * ------------------------------------------------------------------ */

/* register form: calls initGuiSprite_8002770 outside this file, which has no typed C interface yet */
static void init_gui_sprite_sub_811C1CC(u32 spriteId, u32 template) {
    R0 = spriteId;
    R1 = template;
    GUEST_CALL(initGuiSprite_8002770);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_set_animation_sub_811C1CC(u32 animation) {
    R0 = animation;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_load_animation_data_sub_811C1CC(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_no_shadow_sub_811C1CC(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setPalette outside this file, which has no typed C interface yet */
static void sprite_set_palette_sub_811C1CC(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void sprite_set_priority_sub_811C1CC(u32 priority) {
    R0 = priority;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void slot_list_store_halfword_and_clear_field_sub_811C1CC(u32 value) {
    R0 = value;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void sprite_set_sub_entry_palette_bank_sub_811C1CC(u32 bank) {
    R0 = bank;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void sprite_set_sub_record_field_a_sub_811C1CC(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls sprite_setPositionById_811C23C outside this file, which has no typed C interface yet */
static void sprite_set_position_by_id(u32 x, u32 y, u32 id) {
    R0 = x;
    R1 = y;
    R2 = id;
    GUEST_CALL(sprite_setPositionById_811C23C);
}

/* register form: calls sprite_updateAnimPassthrough_811C22C outside this file, which has no typed C interface yet */
static void sprite_update_anim_passthrough(void) {
    /* Called last with nothing after it: like the original, this call is
     * what decides the final r0-r3 and the nz/c/v flags the caller sees. */
    GUEST_CALL(sprite_updateAnimPassthrough_811C22C);
}

/* ------------------------------------------------------------------ *
 * Create and configure the on-screen GUI sprite (resource 0x69) for
 * the object at `work`:
 *   - tag the object and remember its position slot (offset 3),
 *   - give it animation 0, no shadow, palette 0, priority 2,
 *   - store 0xF0 (240) through the slot list,
 *   - set sub-entry/sub-record attributes and field at offset 8 to 4,
 *   - place it at (120, 40) using the id from offset 3,
 *   - run one animation passthrough update.
 * r4/r6/r7 are preserved; r0-r3 and the flags end up exactly as
 * sprite_updateAnimPassthrough_811C22C leaves them.
 * ------------------------------------------------------------------ */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void setup_gui_sprite_object(S2008450 *work) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)work;
    work->Flags = 0x23; /* object type / handler id */

    init_gui_sprite_sub_811C1CC(0x69, A_unk_20222A0); /* spawn the GUI sprite resource */
    sprite_set_animation_sub_811C1CC(0);
    sprite_load_animation_data_sub_811C1CC();
    sprite_no_shadow_sub_811C1CC();
    sprite_set_palette_sub_811C1CC(0);
    sprite_set_priority_sub_811C1CC(2);
    slot_list_store_halfword_and_clear_field_sub_811C1CC(0xF0);
    sprite_set_sub_entry_palette_bank_sub_811C1CC(5);
    sprite_set_sub_record_field_a_sub_811C1CC(3);

    work->CurState = 4; /* sub-state for later updates */

    sprite_set_position_by_id(0x78, 0x28, work->ListIndex);
    sprite_update_anim_passthrough();
    R5 = kept_r5;
}

/* sprite_setupGuiResourceObject_811C1CC(r4, r5 = object work area, r6, r7) -> r0-r3, nz, c, v from
 * the final sprite_updateAnimPassthrough call; r4-r7 preserved. */
Next sprite_setupGuiResourceObject_811C1CC(void) {
    setup_gui_sprite_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_updateAnimPassthrough_811C22C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 third;
    u32 fourth;
    u32 sixth;
} call_sprite_update_result_sprite_updateAnimPassthrough_811C22C;
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
/* generated wrapper: sprite_update calls its typed function sprite_update_frame directly (C values, no guest registers) */
static inline call_sprite_update_result_sprite_updateAnimPassthrough_811C22C
call_sprite_update_sprite_updateAnimPassthrough_811C22C(S2008450 *sprite) {
    SpriteUpdateResult result = sprite_update_frame(((ObjectHeader *)sprite));
    return (call_sprite_update_result_sprite_updateAnimPassthrough_811C22C){
        result.palette_record, result.last_sub_frame, (u32)(uintptr_t)sprite};
}

/* sprite_updateAnimPassthrough_811C22C: calls sprite_update with the object's sprite and
 * returns its third, fourth and sixth results. The original saves and restores the link
 * register around the call, so RETURN_TO_CALLER() returns to the original caller. */

SpriteUpdatePassResult sprite_update_passthrough(S2008450 *sprite) {
    call_sprite_update_result_sprite_updateAnimPassthrough_811C22C sprite_update_result =
        call_sprite_update_sprite_updateAnimPassthrough_811C22C(sprite);
    SpriteUpdatePassResult pass_result = {sprite_update_result.third, sprite_update_result.fourth,
                                          sprite_update_result.sixth};
    return pass_result;
}

/* sprite_updateAnimPassthrough_811C22C(sprite = the object's sprite) -> third, fourth, sixth */
Next sprite_updateAnimPassthrough_811C22C(void) {
    SpriteUpdatePassResult result = sprite_update_passthrough(G(S2008450, R5));
    R2 = result.third;
    R3 = result.fourth;
    R5 = result.sixth;
    RETURN_TO_CALLER();
}

/* ── battle_objectClearSpriteScale_811C234 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_objectClearSpriteScale_811C234(
    S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Clear the sprite scale counter and make the sprite unscalable.
 * The original is a bare tail-style call: bl into the callee, then pop {pc}
 * returns to the caller. The callee's results and flags are left as they are. */
void object_clear_sprite_scale(S2008450 *object_ptr) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_objectClearSpriteScale_811C234(object_ptr);
}

/* battle_objectClearSpriteScale_811C234(r5 = object) -> r0..r7, nz, c, v (left by the callee) */
Next battle_objectClearSpriteScale_811C234(void) {
    object_clear_sprite_scale(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setPositionById_811C23C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *spriteStruct;
    bool z;
} call_getStructFrom2008450_result_sprite_setPositionById_811C23C;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setPositionById_811C23C
call_getStructFrom2008450_sprite_setPositionById_811C23C(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setPositionById_811C23C){result.address, result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_setPositionById_811C23C(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Move the sprite of the object with the given id to (x, y); do nothing if
 * there is no such object.
 * callerSprite is the sprite value the caller had. sprite_setCoordinates takes
 * its sprite in the same place, so the caller's value is returned to be put back afterwards. */
u32 set_sprite_position_by_id(u32 x, u32 y, u32 id, u32 callerSprite) {
    call_getStructFrom2008450_result_sprite_setPositionById_811C23C found =
        call_getStructFrom2008450_sprite_setPositionById_811C23C(id);

    if (!found.z) {
        call_sprite_setCoordinates_sprite_setPositionById_811C23C(
            x, y, found.spriteStruct); /* spriteStruct = the object's sprite struct */
    }

    return callerSprite;
}

/* sprite_setPositionById_811C23C(x, y, id); the caller's sprite value is preserved */
Next sprite_setPositionById_811C23C(void) {
    R5 = set_sprite_position_by_id(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── object_runCurStateHandler_811C25C ── */
/* Call a state handler through its code address. The handler address and the
 * state index are left in the first two argument registers, as the original does at the call. */
static void call_state_handler_sub_811C25C(
    u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current state:
 * sprite_setCoordsAndUpdate_811C27C, sprite_updateCurrentObject_811C298 or sprite_makeUnscalable_811C2A0.
 * The state is stored pre-scaled (0, 4, 8), so it indexes the handler table directly in bytes. */
static void run_state_handler_sub_811C25C(BattleObject *object) {
    u32 state = object->CurState;
    u32 handler = off_811C270[state / sizeof(*off_811C270)]; /* Three-entry state handler jump table in ROM */

    call_state_handler_sub_811C25C(handler, state);
}

/* object_runCurStateHandler_811C25C(r5 = object); registers and flags are whatever the handler leaves */
Next object_runCurStateHandler_811C25C(void) {
    run_state_handler_sub_811C25C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordsAndUpdate_811C27C ── */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteUpdateResult update_object_sprite_sprite_updateCurrentObject_811C298(ObjectHeader *object);

enum { SPRITE_OBJ_START_STATE = 4, SPRITE_OBJ_START_X = 0xB0, SPRITE_OBJ_START_Y = 0x40 };

/* Activate the sprite object, place it at its starting position and run its
 * first update. Returns what the update produces. */
static SpriteUpdateResult init_sprite_object(S2008450 *object) {
    object->Flags = OBJECT_FLAG_ACTIVE;
    object->CurState = SPRITE_OBJ_START_STATE;
    set_sprite_coordinates(SPRITE_OBJ_START_X, SPRITE_OBJ_START_Y, (BattleObject *)object);

    /* the state is written again after positioning, as in the original */
    object->CurState = SPRITE_OBJ_START_STATE;

    return update_object_sprite_sprite_updateCurrentObject_811C298((ObjectHeader *)object);
}

Next sprite_setCoordsAndUpdate_811C27C(void) {
    SpriteUpdateResult result = init_sprite_object(G(S2008450, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_updateCurrentObject_811C298 ── */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* Advance the sprite of the current object by one step.
 * What the callers read afterwards is what the sprite update leaves behind. */
SpriteUpdateResult update_object_sprite_sprite_updateCurrentObject_811C298(ObjectHeader *object) {
    return sprite_update_frame(object);
}

Next sprite_updateCurrentObject_811C298(void) {
    SpriteUpdateResult result = update_object_sprite_sprite_updateCurrentObject_811C298(G(ObjectHeader, R5));
    R2 = result.palette_record;
    R3 = result.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_makeUnscalable_811C2A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C2A0(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Zeros the sprite's scale counter and rebuilds it as unscalable, then hands
 * back the caller's return address unchanged. */
static u32 clear_scale_counter_and_return(S2008450 *sprite, u32 return_address) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C2A0(sprite);
    return return_address;
}

/* sprite_makeUnscalable_811C2A0: make the given sprite unscalable, then return to the caller. */
Next sprite_makeUnscalable_811C2A0(void) {
    LR = clear_scale_counter_and_return(G(S2008450, R5), LR);
    RETURN_TO_CALLER();
}

/* ── sprite_initGuiSpriteByIndex_811C2A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u32 address;
    bool z;
} call_getStructFrom2008450_result_sub_811C2A8;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811C2A8 call_getStructFrom2008450_sub_811C2A8(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811C2A8){(u32)(uintptr_t)result.address, result.flagByte == 0};
}

typedef struct {
    u32 r4, r5, r6;
} call_initGuiSprite_8002770_result_sub_811C2A8;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_sub_811C2A8 call_initGuiSprite_8002770_sub_811C2A8(u32 r0, u32 r1,
                                                                                                   u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_sub_811C2A8){R4, R5, R6};
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_811C2A8(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sub_811C2A8(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_811C2A8(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_811C2A8(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
/* generated wrapper: sprite_setPriority_8002E14 calls its typed function set_sprite_priority_sprite_setPriority_8002E14 directly (C values, no guest registers) */
static inline void call_sprite_setPriority_8002E14_sub_811C2A8(u32 priority, ObjectHeader *object) {
    set_sprite_priority_sprite_setPriority_8002E14(priority, object);
}

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_811C2A8(u32 value, u32 slot) {
    slot_store_halfword_and_clear_field((u16)value, G(S2008450, slot));
}

PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_sub_811C2A8(u32 bank, ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
/* generated wrapper: sprite_setSubRecordFieldA_8003060 calls its typed function set_sub_record_field_a_sprite_setSubRecordFieldA_8003060 directly (C values, no guest registers) */
static inline void call_sprite_setSubRecordFieldA_8003060_sub_811C2A8(u32 value, ObjectHeader *obj) {
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(obj, (u8)value);
}

void set_sprite_coordinates_from_table(u32 index, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinatesFromTable calls its typed function set_sprite_coordinates_from_table directly (C values, no guest registers) */
static inline void call_sprite_setCoordinatesFromTable(u32 index, BattleObject *sprite) {
    set_sprite_coordinates_from_table(index, sprite);
}

/* Sprite pointer-table entries: bit 31 set means the graphics are LZ77-compressed. */
#define SPRITE_GFX_COMPRESSED 0x80000000u
#define SPRITE_GFX_ADDR_MASK  0x7FFFFFFFu

/* Sets up one battle sprite. Looks up the struct for struct_key, loads the sprite's
 * graphics (decompressing them when the table entry is flagged), then configures
 * animation, palette, priority and position from slot_index.
 * Returns r6 as the original leaves it: initGuiSprite's r6 on the normal path,
 * r6_in when the struct lookup fails. */
u32 setup_battle_sprite_sub_811C2A8(u32 slot_index, u32 struct_key, u32 r6_in) {
    call_getStructFrom2008450_result_sub_811C2A8 lookup = call_getStructFrom2008450_sub_811C2A8(struct_key);
    if (lookup.z) {
        return r6_in; /* lookup failed: nothing to set up */
    }

    BattleObject *sprite = G(BattleObject, lookup.address);
    sprite->Flags = 0x23; /* mark the struct as in use */

    u32 table_offset = slot_index << 2; /* 4-byte table entries */
    u32 entry = SpritePointerArr811C3A4[table_offset / sizeof(*SpritePointerArr811C3A4)];

    /* The graphics argument is the table address unless the graphics were
     * decompressed into the scratch buffer. */
    u32 gfx_arg = A_SpritePointerArr811C3A4;
    if (entry & SPRITE_GFX_COMPRESSED) {
        bios_lz77_unpack((const void *)(uintptr_t)(entry & SPRITE_GFX_ADDR_MASK), A_unk_201D2F8);
        gfx_arg = A_unk_201D2F8 + 4;
    }

    call_initGuiSprite_8002770_result_sub_811C2A8 gui = call_initGuiSprite_8002770_sub_811C2A8(
        byte_811C324[table_offset / sizeof(*byte_811C324)], gfx_arg, (uintptr_t)sprite);

    call_sprite_setAnimation_sub_811C2A8(off_811C420[slot_index], (ObjectHeader *)sprite);
    call_sprite_loadAnimationData_sub_811C2A8((ObjectHeader *)sprite);
    call_sprite_noShadow_sub_811C2A8((ObjectHeader *)sprite);
    call_sprite_setPalette_sub_811C2A8(0, (ObjectHeader *)sprite);
    call_sprite_setPriority_8002E14_sub_811C2A8(0, (ObjectHeader *)sprite);
    call_slotList_storeHalfwordAndClearField_800306C_sub_811C2A8(0, (uintptr_t)sprite);
    call_sprite_setSubEntryPaletteBank_800304A_sub_811C2A8(0, (ObjectHeader *)sprite);
    call_sprite_setSubRecordFieldA_8003060_sub_811C2A8(3, (ObjectHeader *)sprite);
    call_sprite_setCoordinatesFromTable(slot_index, sprite);

    return gui.r6;
}

/* sprite_initGuiSpriteByIndex_811C2A8(r0 = slot index, r1 = struct key) -> r4 r5 r6 */
Next sprite_initGuiSpriteByIndex_811C2A8(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    R6 = setup_battle_sprite_sub_811C2A8(R0, R1, R6);
    R4 = entry_r4; /* pop {r4,r5} restores the caller's values */
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordinatesFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_setCoordinatesFromTable(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Screen position that the table's offset pairs are relative to. */
enum { SPRITE_BASE_X = 176, SPRITE_BASE_Y = 64 };

/* Position the sprite at the base position plus the offset pair selected by index. */
void set_sprite_coordinates_from_table(u32 index, BattleObject *sprite) {
    const Rec_byte_811C460 *offset = &byte_811C460[index];
    s32 x = offset->unk_00 + SPRITE_BASE_X;
    s32 y = offset->unk_02 + SPRITE_BASE_Y;

    call_sprite_setCoordinates_sprite_setCoordinatesFromTable(x, y, sprite);
}

Next sprite_setCoordinatesFromTable(void) {
    set_sprite_coordinates_from_table(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_resetEntryStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u8 *address;
    bool z;
} call_getStructFrom2008450_result_e_resetEntryStatus;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_e_resetEntryStatus call_getStructFrom2008450_e_resetEntryStatus(
    u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_e_resetEntryStatus){G(u8, result.address), result.flagByte == 0};
}

/* e_resetEntryStatus: 0811C4D8-0811C4E8 THUMB, bn6f asm32.s:31455
 *
 * Looks up the entry record for the given key. If the lookup finds one
 * (Z clear), marks its status byte as 1 ("reset"). Otherwise does nothing.
 */
void reset_entry_status(u32 entry_key) {
    call_getStructFrom2008450_result_e_resetEntryStatus found = call_getStructFrom2008450_e_resetEntryStatus(entry_key);
    if (found.z) {
        return; /* lookup failed: nothing to reset */
    }
    *found.address = 1; /* r1 points at the entry's status byte */
}

/* e_resetEntryStatus(r0 = entry key); no outputs. */
Next e_resetEntryStatus(void) {
    reset_entry_status(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_runStateHandler_811C4E8 ── */
/*
 * sprite_runStateHandler_811C4E8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C4E8-0811C508 THUMB, bn6f asm32.s:31469). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C4E8_typed) */
static Next L_sprite_runStateHandler_811C4E8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811C4E8:;
    /* 0811C4E8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C4EA: ldr r0, off_811C4F8 // =off_811C4FC */
    r0 = A_off_811C4FC;
    /* 0811C4EC: ldrb r1, [r5,#8] */
    r1 = LD8(r5 + 8);
    /* 0811C4EE: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811C4F0: mov lr, pc */
    lr = 0x811C4F4;
    /* 0811C4F2: bx r0 */
    {
        u32 x_ = r0;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x811C4F4, 0)) {
            RET_MISMATCH(0x811C4F4);
        }
    }
    /* 0811C4F4: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 sub_811C4E8_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                             u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_sprite_runStateHandler_811C4E8);
    LR = return_address;
    return R0;
}

/*
 * sprite_runStateHandler_811C4E8(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_runStateHandler_811C4E8(void) {
    R0 = sub_811C4E8_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── sprite_initToCenter ── */
/*
 * sprite_initToCenter: Initializes/resets a sprite-bearing object: sets byte [r5] to 1 and [r5+8] to 4, calls
 * sprite_setCoordinates with (0x80, 0x80) to recenter the sprite, re-asserts 4 at [r5+8], clears two counter
 * bytes at [r5+0x12]/[r5+0x13], and tails into sprite_updateIfFlag02_811C52C.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C508-0811C52C THUMB, bn6f asm32.s:31491). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_initToCenter_typed) */
static Next L_sprite_initToCenter(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR;
L_0811C508:;
    /* 0811C508: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0811C50A: mov r4, #1 */
    r4 = 1;
    /* 0811C50C: strb r4, [r5] */
    ST8(r5, r4);
    /* 0811C50E: mov r0, #4 */
    r0 = 4;
    /* 0811C510: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811C512: mov r0, #0x80 */
    r0 = 0x80;
    /* 0811C514: mov r1, #0x80 */
    r1 = 0x80;
    /* 0811C516: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C51A | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x811C51A);
        SYNC_CHECK(0x811C51A, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C51A);
    }
    /* 0811C51A: mov r0, #4 */
    r0 = 4;
    /* 0811C51C: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811C51E: mov r0, #0 */
    r0 = 0;
    /* 0811C520: strb r0, [r5,#0x12] */
    ST8(r5 + 0x12, r0);
    /* 0811C522: strb r0, [r5,#0x13] */
    ST8(r5 + 0x13, r0);
    /* 0811C524: bl sprite_updateIfFlag02_811C52C */
    {
        R4 = r4;
        SYNC_SNAP(R5) LR = (u32)0x811C528 | 1u;
        CALL_LEAF(sprite_updateIfFlag02_811C52C, 0x811C528);
        SYNC_CHECK(0x811C528, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811C528);
    }
    /* 0811C528: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sprite_initToCenter_typed(u32 object_sprite_struct) {
    R5 = object_sprite_struct;
    u32 return_address = LR;
    run(L_sprite_initToCenter);
    LR = return_address;
    return R0;
}

/*
 * sprite_initToCenter(r5 = object_sprite_struct) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next sprite_initToCenter(void) {
    R0 = sprite_initToCenter_typed(R5);
    return DONE;
}

/* ── sprite_updateIfFlag02_811C52C ── */
/*
 * sprite_updateIfFlag02_811C52C: Proposed name: sprite_tickWhenFlag2Set_811C52C. Runs the sub-handler only when bit 2 of the
 * sprite flag byte is set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C52C-0811C53C THUMB, bn6f asm32.s:31513). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C52C_typed) */
static Next L_sprite_updateIfFlag02_811C52C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0811C52C:;
    /* 0811C52C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C52E: ldrb r1, [r5] */
    r1 = LD8(r5);
    /* 0811C530: mov r0, #2 */
    r0 = 2;
    /* 0811C532: tst r0, r1 */
    nz = r0 & r1;
    /* 0811C534: beq locret_811C53A */
    if (COND_EQ) {
        goto L_0811C53A;
    }
    /* 0811C536: bl sprite_updateTableDrivenScreenMover_811C654 */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C53A | 1u;
        CALL_LEAF(sprite_updateTableDrivenScreenMover_811C654, 0x811C53A);
        SYNC_CHECK(0x811C53A, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x811C53A);
    }
L_0811C53A:;
    /* 0811C53A: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_811C52C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_updateIfFlag02_811C52C);
    LR = return_address;
    return R0;
}

/*
 * sprite_updateIfFlag02_811C52C(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_updateIfFlag02_811C52C(void) {
    R0 = sub_811C52C_typed(R5);
    return DONE;
}

/* ── sprite_clearScaleAndMakeUnscalable_811C53C ── */
/*
 * sprite_clearScaleAndMakeUnscalable_811C53C: Proposed name: sprite_makeUnscalableStep_811C53C. Clears the sprite scale counter and makes it
 * unscalable.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C53C-0811C544 THUMB, bn6f asm32.s:31527). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C53C_typed) */
static Next L_sprite_clearScaleAndMakeUnscalable_811C53C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0811C53C:;
    /* 0811C53C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C53E: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        LR = (u32)0x811C542 | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811C542);
        lr = LR;
        RET_ASSERT(0x811C542);
    }
    /* 0811C542: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_811C53C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_clearScaleAndMakeUnscalable_811C53C);
    LR = return_address;
    return R0;
}

/*
 * sprite_clearScaleAndMakeUnscalable_811C53C(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_clearScaleAndMakeUnscalable_811C53C(void) {
    R0 = sub_811C53C_typed(R5);
    return DONE;
}

/* ── e_setField12IfActive ── */
/*
 * e_setField12IfActive: If the eStructArr2008450 entry for the given index is in use, sets its byte at offset
 * 0x12 to 1; otherwise does nothing.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811C544-0811C554
 * THUMB, bn6f asm32.s:31539). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is e_setField12IfActive_typed) */
static Next L_e_setField12IfActive(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811C544: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 0811C546: bl getStructFrom2008450 */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C54A | 1u;
        CALL_LEAF(getStructFrom2008450, 0x811C54A);
        SYNC_CHECK(0x811C54A, R5);
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x811C54A);
    }
    /* 0811C54A: beq locret_811C550 */
    if (COND_EQ) {
        goto L_0811C550;
    }
    /* 0811C54C: mov r0, #1 */
    r0 = 1;
    /* 0811C54E: strb r0, [r1,#0x12] */
    ST8(r1 + 0x12, r0);
L_0811C550:;
    /* 0811C550: pop {r5,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void e_setField12IfActive_typed(u32 index) {
    R0 = index;
    u32 return_address = LR;
    run(L_e_setField12IfActive);
    LR = return_address;
}

/*
 * e_setField12IfActive(r0 = index) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next e_setField12IfActive(void) {
    e_setField12IfActive_typed(R0);
    return DONE;
}

/* ── sprite_initLanOrMegaManInStructEntry_811C554 ── */
/*
 * sprite_initLanOrMegaManInStructEntry_811C554: Proposed name: sprite_initCharacterSpriteForSlot_811C554. Checks that a slot is in use, marks it
 * as a sprite object, loads its graphics and sets up animation, palette, priority and slot fields from small
 * tables.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811C554-0811C620
 * THUMB, bn6f asm32.s:31553). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C554_typed) */
static Next L_sprite_initLanOrMegaManInStructEntry_811C554(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811C554: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0811C556: sub sp, sp, #4 */
    SP = SP - 4;
    /* 0811C558: str r0, [sp] */
    ST32(SP, r0);
    /* 0811C55A: mov r0, r1 */
    r0 = r1;
    /* 0811C55C: bl getStructFrom2008450 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C560 | 1u;
        CALL_LEAF(getStructFrom2008450, 0x811C560);
        SYNC_CHECK(0x811C560, R4, R5);
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x811C560);
    }
    /* 0811C560: beq loc_811C5C8 */
    if (COND_EQ) {
        goto L_0811C5C8;
    }
    /* 0811C562: mov r5, r1 */
    r5 = ADDS(r1, 0);
    /* 0811C564: mov r1, #0x23 */
    r1 = 0x23;
    /* 0811C566: strb r1, [r5] */
    ST8(r5, r1);
    /* 0811C568: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0811C56A: lsl r4, r0, #2 */
    r4 = (r0 << 2);
    /* 0811C56C: ldr r1, off_811C5F8 // =dword_811C5FC */
    r1 = A_dword_811C5FC;
    /* 0811C56E: ldr r0, [r1,r4] */
    r0 = LD32(r1 + r4);
    /* 0811C570: lsl r0, r0, #1 */
    {
        u32 t = (r0 << 1);
        c = ((r0 >> 31) & 1);
        r0 = t;
    }
    /* 0811C572: bcs loc_811C578 */
    if (COND_CS) {
        goto L_0811C578;
    }
    /* 0811C574: lsr r0, r0, #1 */
    r0 = (r0 >> 1);
    /* 0811C576: b loc_811C584 */
    goto L_0811C584;
L_0811C578:;
    /* 0811C578: lsr r0, r0, #1 */
    {
        u32 t = (r0 >> 1);
        c = ((r0 >> 0) & 1);
        r0 = t;
    }
    nz = r0;
    /* 0811C57A: ldr r1, off_811C5F4 // =unk_2018A00 */
    r1 = A_unk_2018A00;
    /* 0811C57C: bl SWI_LZ77UnCompReadNormalWrite8bit // (src: *const LZ77Compressed<T>, mut_dest: *mut T -> () */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C580 | 1u;
        CALL_LEAF(SWI_LZ77UnCompReadNormalWrite8bit, 0x811C580);
        SYNC_CHECK(0x811C580, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C580);
    }
    /* 0811C580: ldr r1, off_811C5F4 // =unk_2018A00 */
    r1 = A_unk_2018A00;
    /* 0811C582: add r1, #4 */
    r1 = r1 + 4;
L_0811C584:;
    /* 0811C584: ldr r0, off_811C5DC // =byte_811C5E0 */
    r0 = A_byte_811C5E0;
    /* 0811C586: ldr r0, [r0,r4] */
    r0 = LD32(r0 + r4);
    /* 0811C588: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x811C58C | 1u;
        CALL_LEAF(initGuiSprite_8002770, 0x811C58C);
        lr = LR;
        RET_ASSERT(0x811C58C);
    }
    /* 0811C58C: lsr r1, r4, #2 */
    r1 = (r4 >> 2);
    /* 0811C58E: ldr r0, off_811C610 // =byte_811C618 */
    r0 = A_byte_811C618;
    /* 0811C590: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 0811C592: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C596 | 1u;
        CALL_LEAF(sprite_setAnimation, 0x811C596);
        SYNC_CHECK(0x811C596, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C596);
    }
    /* 0811C596: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x811C59A | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x811C59A);
        SYNC_CHECK(0x811C59A, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C59A);
    }
    /* 0811C59A: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R4, R5) LR = (u32)0x811C59E | 1u;
        CALL_LEAF(sprite_noShadow, 0x811C59E);
        SYNC_CHECK(0x811C59E, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811C59E);
    }
    /* 0811C59E: mov r0, #0 */
    r0 = 0;
    /* 0811C5A0: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C5A4 | 1u;
        CALL_LEAF(sprite_setPalette, 0x811C5A4);
        SYNC_CHECK(0x811C5A4, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C5A4);
    }
    /* 0811C5A4: mov r0, #2 */
    r0 = 2;
    /* 0811C5A6: bl sprite_setPriority_8002E14 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C5AA | 1u;
        CALL_LEAF(sprite_setPriority_8002E14, 0x811C5AA);
        SYNC_CHECK(0x811C5AA, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811C5AA);
    }
    /* 0811C5AA: ldr r0, off_811C5CC // =byte_811C5D0 */
    r0 = A_byte_811C5D0;
    /* 0811C5AC: ldr r0, [r0,r4] */
    r0 = LD32(r0 + r4);
    /* 0811C5AE: bl slotList_storeHalfwordAndClearField_800306C */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C5B2 | 1u;
        CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811C5B2);
        SYNC_CHECK(0x811C5B2, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C5B2);
    }
    /* 0811C5B2: ldr r0, off_811C614 // =byte_811C61B */
    r0 = A_byte_811C61B;
    /* 0811C5B4: lsr r1, r4, #2 */
    r1 = (r4 >> 2);
    /* 0811C5B6: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 0811C5B8: bl sprite_setSubEntryPaletteBank_800304A */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C5BC | 1u;
        CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811C5BC);
        SYNC_CHECK(0x811C5BC, R4, R5);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811C5BC);
    }
    /* 0811C5BC: mov r0, #3 */
    r0 = 3;
    /* 0811C5BE: bl sprite_setSubRecordFieldA_8003060 */
    {
        R0 = r0;
        SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C5C2 | 1u;
        CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811C5C2);
        SYNC_CHECK(0x811C5C2, R1, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C5C2);
    }
    /* 0811C5C2: lsr r0, r4, #2 */
    r0 = (r4 >> 2);
    /* 0811C5C4: bl sprite_setCoordinatesFromTable_811C620 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x811C5C8 | 1u;
        CALL_LEAF(sprite_setCoordinatesFromTable_811C620, 0x811C5C8);
        SYNC_CHECK(0x811C5C8, R4, R5);
        lr = LR;
        RET_ASSERT(0x811C5C8);
    }
L_0811C5C8:;
    /* 0811C5C8: add sp, sp, #4 */
    SP = SP + 4;
    /* 0811C5CA: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_811C554_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_sprite_initLanOrMegaManInStructEntry_811C554);
    LR = return_address;
}

/*
 * sprite_initLanOrMegaManInStructEntry_811C554(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_initLanOrMegaManInStructEntry_811C554(void) {
    sub_811C554_typed(R0, R1);
    return DONE;
}

/* ── sprite_setCoordinatesFromTable_811C620 ── */
/*
 * sprite_setCoordinatesFromTable_811C620: Proposed name: sprite_setCoordsFromOffsetTable_811C620. Moves a sprite to a preset screen
 * position picked from a small coordinate table by index, with a fixed 0x80 offset added to both axes.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811C620-0811C654
 * THUMB, bn6f asm32.s:31639). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C620_typed) */
static Next L_sprite_setCoordinatesFromTable_811C620(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 0811C620: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C622: lsl r2, r0, #2 */
    r2 = (r0 << 2);
    /* 0811C624: ldr r1, off_811C63C // =byte_811C640 */
    r1 = A_byte_811C640;
    /* 0811C626: ldrsh r0, [r1,r2] */
    r0 = LDS16(r1 + r2);
    /* 0811C628: add r2, #2 */
    r2 = r2 + 2;
    /* 0811C62A: ldrsh r1, [r1,r2] */
    r1 = LDS16(r1 + r2);
    /* 0811C62C: mov r2, #0x80 */
    r2 = 0x80;
    /* 0811C62E: mov r3, #0x80 */
    r3 = 0x80;
    /* 0811C630: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 0811C632: add r1, r1, r3 */
    r1 = r1 + r3;
    /* 0811C634: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2) LR = (u32)0x811C638 | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x811C638);
        SYNC_CHECK(0x811C638, R2);
        lr = LR;
        RET_ASSERT(0x811C638);
    }
    /* 0811C638: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_811C620_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_setCoordinatesFromTable_811C620);
    LR = return_address;
}

/*
 * sprite_setCoordinatesFromTable_811C620(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_setCoordinatesFromTable_811C620(void) {
    sub_811C620_typed(R0, R5);
    return DONE;
}

/* ── sprite_updateTableDrivenScreenMover_811C654 ── */
/*
 * sprite_updateTableDrivenScreenMover_811C654: Proposed name: sprite_tickMoveAndScreenCull_811C654. Per-frame update for a moving sprite that
 * loads its motion data, advances it by velocity, and changes state or hides it when it leaves the screen.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C654-0811C754 THUMB, bn6f asm32.s:31663). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C654_typed) */
static Next L_sprite_updateTableDrivenScreenMover_811C654(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811C654: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C656: ldrb r0, [r5,#0xb] */
    r0 = LD8(r5 + 0xB);
    /* 0811C658: cmp r0, #0 */
    if (r0 != 0) {
        goto L_0811C698;
    }
    /* 0811C65A: bne loc_811C698 */
    /* 0811C65C: ldrb r0, [r5,#0x13] */
    r0 = LD8(r5 + 0x13);
    /* 0811C65E: add r0, #1 */
    r0 = r0 + 1;
    /* 0811C660: cmp r0, #6 */
    if ((s32)r0 < (s32)6) {
        goto L_0811C666;
    }
    /* 0811C662: blt loc_811C666 */
    /* 0811C664: mov r0, #0 */
    r0 = 0;
L_0811C666:;
    /* 0811C666: strb r0, [r5,#0x13] */
    ST8(r5 + 0x13, r0);
    /* 0811C668: ldr r3, off_811C6D0 // =off_811C6D4 */
    r3 = A_off_811C6D4;
    /* 0811C66A: ldrb r1, [r5,#3] */
    r1 = LD8(r5 + 3);
    /* 0811C66C: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 0811C66E: ldr r3, [r3,r1] */
    r3 = LD32(r3 + r1);
    /* 0811C670: mov r2, #0xa */
    r2 = 0xA;
    /* 0811C672: mul r0, r2 */
    r0 = r0 * r2;
    /* 0811C674: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 0811C676: ldrh r0, [r3] */
    r0 = LD16(r3);
    /* 0811C678: strh r0, [r5,#0x1a] */
    ST16(r5 + 0x1A, r0);
    /* 0811C67A: ldrh r0, [r3,#2] */
    r0 = LD16(r3 + 2);
    /* 0811C67C: strh r0, [r5,#0x1e] */
    ST16(r5 + 0x1E, r0);
    /* 0811C67E: ldrh r0, [r3,#4] */
    r0 = LD16(r3 + 4);
    /* 0811C680: strh r0, [r5,#0x14] */
    ST16(r5 + 0x14, r0);
    /* 0811C682: ldrh r0, [r3,#6] */
    r0 = LD16(r3 + 6);
    /* 0811C684: strh r0, [r5,#0x16] */
    ST16(r5 + 0x16, r0);
    /* 0811C686: ldrh r0, [r3,#8] */
    r0 = LD16(r3 + 8);
    /* 0811C688: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5) LR = (u32)0x811C68C | 1u;
        CALL_LEAF(sprite_setAnimation, 0x811C68C);
        SYNC_CHECK(0x811C68C, R1, R2, R5);
        lr = LR;
        RET_ASSERT(0x811C68C);
    }
    /* 0811C68C: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C690 | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x811C690);
        SYNC_CHECK(0x811C690, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x811C690);
    }
    /* 0811C690: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x811C694 | 1u;
        CALL_LEAF(sprite_noShadow, 0x811C694);
        SYNC_CHECK(0x811C694, R2, R5);
        lr = LR;
        RET_ASSERT(0x811C694);
    }
    /* 0811C694: mov r0, #1 */
    r0 = 1;
    /* 0811C696: strb r0, [r5,#0xb] */
    ST8(r5 + 0xB, r0);
L_0811C698:;
    /* 0811C698: ldrb r0, [r5,#0xb] */
    r0 = LD8(r5 + 0xB);
    /* 0811C69A: cmp r0, #1 */
    if (r0 != 1) {
        goto L_0811C6B6;
    }
    /* 0811C69C: bne loc_811C6B6 */
    /* 0811C69E: bl sprite_isWithinScreenBounds */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C6A2 | 1u;
        CALL_LEAF(sprite_isWithinScreenBounds, 0x811C6A2);
        SYNC_CHECK(0x811C6A2, R5);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x811C6A2);
    }
    /* 0811C6A2: beq loc_811C6C2 */
    if (COND_EQ) {
        goto L_0811C6C2;
    }
    /* 0811C6A4: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 0811C6A6: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0811C6B0;
    }
    /* 0811C6A8: beq loc_811C6B0 */
    /* 0811C6AA: mov r0, #8 */
    r0 = 8;
    /* 0811C6AC: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811C6AE: b loc_811C6C2 */
    goto L_0811C6C2;
L_0811C6B0:;
    /* 0811C6B0: mov r0, #2 */
    r0 = 2;
    /* 0811C6B2: strb r0, [r5,#0xb] */
    ST8(r5 + 0xB, r0);
    /* 0811C6B4: b loc_811C6C2 */
    goto L_0811C6C2;
L_0811C6B6:;
    /* 0811C6B6: bl sprite_isWithinScreenBounds */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C6BA | 1u;
        CALL_LEAF(sprite_isWithinScreenBounds, 0x811C6BA);
        SYNC_CHECK(0x811C6BA, R5);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x811C6BA);
    }
    /* 0811C6BA: bne loc_811C6C2 */
    if (COND_NE) {
        goto L_0811C6C2;
    }
    /* 0811C6BC: mov r0, #0 */
    r0 = 0;
    /* 0811C6BE: strb r0, [r5,#9] */
    ST8(r5 + 9, r0);
    /* 0811C6C0: strh r0, [r5,#0xa] */
    ST16(r5 + 0xA, r0);
L_0811C6C2:;
    /* 0811C6C2: bl sprite_advancePointersByVelocity */
    {
        SYNC_SNAP(R3, R5) LR = (u32)0x811C6C6 | 1u;
        CALL_LEAF(sprite_advancePointersByVelocity, 0x811C6C6);
        SYNC_CHECK(0x811C6C6, R3, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x811C6C6);
    }
    /* 0811C6C6: bl sprite_setCoordinatesFromObjectPosition_811C7A0 */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x811C6CA | 1u;
        CALL_LEAF(sprite_setCoordinatesFromObjectPosition_811C7A0, 0x811C6CA);
        SYNC_CHECK(0x811C6CA, R2, R5);
        lr = LR;
        RET_ASSERT(0x811C6CA);
    }
    /* 0811C6CA: bl sprite_update */
    {
        SYNC_SNAP(R5) LR = (u32)0x811C6CE | 1u;
        CALL_LEAF(sprite_update, 0x811C6CE);
        SYNC_CHECK(0x811C6CE, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x811C6CE);
    }
    /* 0811C6CE: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_811C654_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_updateTableDrivenScreenMover_811C654);
    LR = return_address;
    return R0;
}

/*
 * sprite_updateTableDrivenScreenMover_811C654(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_updateTableDrivenScreenMover_811C654(void) {
    R0 = sub_811C654_typed(R5);
    return DONE;
}

/* ── sprite_isWithinScreenBounds ── */
/*
 * sprite_isWithinScreenBounds: Returns whether a sprite's position lies inside the screen area padded by 32 px
 * on every side.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C754-0811C784 THUMB, bn6f asm32.s:31748). Contract: inputs r5 lr; outputs nz.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_isWithinScreenBounds_typed) */
static Next L_sprite_isWithinScreenBounds(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR, nz = cpu.nz;
    /* 0811C754: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C756: bl sprite_getCoordinates */
    {
        SYNC_SNAP(R2) LR = (u32)0x811C75A | 1u;
        CALL_LEAF(sprite_getCoordinates, 0x811C75A);
        SYNC_CHECK(0x811C75A, R2);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x811C75A);
    }
    /* 0811C75A: ldr r2, dword_811C778 // =0xffffffe0 */
    r2 = 0xFFFFFFE0;
    /* 0811C75C: cmp r0, r2 */
    if ((s32)r0 < (s32)r2) {
        goto L_0811C774;
    }
    /* 0811C75E: blt loc_811C774 */
    /* 0811C760: cmp r1, r2 */
    if ((s32)r1 < (s32)r2) {
        goto L_0811C774;
    }
    /* 0811C762: blt loc_811C774 */
    /* 0811C764: ldr r3, off_811C77C // =0x110 */
    r3 = 0x110;
    /* 0811C766: cmp r0, r3 */
    if ((s32)r0 > (s32)r3) {
        goto L_0811C774;
    }
    /* 0811C768: bgt loc_811C774 */
    /* 0811C76A: ldr r3, off_811C780 // =0xc0 */
    r3 = 0xC0;
    /* 0811C76C: cmp r1, r3 */
    if ((s32)r1 > (s32)r3) {
        goto L_0811C774;
    }
    /* 0811C76E: bgt loc_811C774 */
    /* 0811C770: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 0811C772: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_0811C774:;
    /* 0811C774: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 0811C776: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sprite_isWithinScreenBounds_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_isWithinScreenBounds);
    LR = return_address;
}

/*
 * sprite_isWithinScreenBounds(r5 = a5) -> nothing. The other results its contract lists (nz) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_isWithinScreenBounds(void) {
    sprite_isWithinScreenBounds_typed(R5);
    return DONE;
}

/* ── sprite_advancePointersByVelocity ── */
/*
 * sprite_advancePointersByVelocity: Per-frame step that advances the two 32-bit pointer fields at r5+0x18 and
 * r5+0x1c by the sprite's signed x/y velocity from r5+0x14/r5+0x16, each scaled by 16.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C784-0811C7A0 THUMB, bn6f asm32.s:31780). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_advancePointersByVelocity_typed) */
static Next L_sprite_advancePointersByVelocity(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR;
    /* 0811C784: ldr r0, [r5,#0x18] */
    r0 = LD32(r5 + 0x18);
    /* 0811C786: mov r2, #0x14 */
    r2 = 0x14;
    /* 0811C788: ldrsh r1, [r5,r2] */
    r1 = LDS16(r5 + r2);
    /* 0811C78A: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 0811C78C: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0811C78E: str r0, [r5,#0x18] */
    ST32(r5 + 0x18, r0);
    /* 0811C790: ldr r0, [r5,#0x1c] */
    r0 = LD32(r5 + 0x1C);
    /* 0811C792: mov r2, #0x16 */
    r2 = 0x16;
    /* 0811C794: ldrsh r1, [r5,r2] */
    r1 = LDS16(r5 + r2);
    /* 0811C796: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 0811C798: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0811C79A: str r0, [r5,#0x1c] */
    ST32(r5 + 0x1C, r0);
    /* 0811C79C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sprite_advancePointersByVelocity_typed(u32 sprite_object) {
    R5 = sprite_object;
    u32 return_address = LR;
    run(L_sprite_advancePointersByVelocity);
    LR = return_address;
}

/*
 * sprite_advancePointersByVelocity(r5 = sprite_object) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next sprite_advancePointersByVelocity(void) {
    sprite_advancePointersByVelocity_typed(R5);
    return DONE;
}

/* ── sprite_setCoordinatesFromObjectPosition_811C7A0 ── */
/*
 * sprite_setCoordinatesFromObjectPosition_811C7A0: Proposed name: battleObject_syncSpritePosition_811C7A0. Copies the object's stored X and Y
 * position fields into its sprite's coordinates.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C7A0-0811C9FC THUMB, bn6f asm32.s:31800). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C7A0_typed) */
static Next L_sprite_setCoordinatesFromObjectPosition_811C7A0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 0811C7A0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0811C7A2: ldrh r0, [r5,#0x1a] */
    r0 = LD16(r5 + 0x1A);
    /* 0811C7A4: ldrh r1, [r5,#0x1e] */
    r1 = LD16(r5 + 0x1E);
    /* 0811C7A6: bl sprite_setCoordinates */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x811C7AA | 1u;
        CALL_LEAF(sprite_setCoordinates, 0x811C7AA);
        SYNC_CHECK(0x811C7AA, R5);
        lr = LR;
        RET_ASSERT(0x811C7AA);
    }
    /* 0811C7AA: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_811C7A0_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sprite_setCoordinatesFromObjectPosition_811C7A0);
    LR = return_address;
}

/*
 * sprite_setCoordinatesFromObjectPosition_811C7A0(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_setCoordinatesFromObjectPosition_811C7A0(void) {
    sub_811C7A0_typed(R5);
    return DONE;
}

/* ── battleObject_dispatchModeHandler_811C9FC ── */
/* battleObject_dispatchModeHandler_811C9FC: dispatches to one of three mode handlers through the jump
 * table at off_811CA10.  The mode selector is the byte at [r5+8]; the
 * byte is used as an index (0, 4, or 8) into the table of handler
 * addresses.  The loaded value still has bit 0 set (the original's
 * "sub_XXX+1" Thumb bit), and `bx r0` transfers to that Thumb target. */

#define MODE_BYTE_OFFSET 8

/* register form: computed branch through a jump table – the target
 * address is read from memory and the original's "bx r0" is preserved
 * exactly via GUEST_CALL_ADDR.  Only R0 (target address) and R1 (the
 * mode byte that the original placed in r1) are written here. */
static u32 dispatch_mode_handler(S2008450 *ctx) {
    u32 mode = LD8((u32)(uintptr_t)ctx + MODE_BYTE_OFFSET);
    u32 handler = LD32(A_off_811CA10 + mode);
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* battleObject_dispatchModeHandler_811C9FC(r5 = context whose +8 byte selects the handler) */
Next battleObject_dispatchModeHandler_811C9FC(void) {
    R0 = dispatch_mode_handler(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── install_object_state_handler_811CA1C ── */
/* Set up the sprite of a generic object and install its state handler. */

void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void sprite_make_scalable(ObjectHeader *obj, u32 obj_addr);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
u32 object_set_state_handler(BattleObject *object);
void update_battle_object_state_battleObject_runStateMachineTick_811CA94(S2008450 *obj);
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);

enum {
    OBJECT_SPRITE_ID = 0x89,
    /* Assumed value of sprite byte 3 for this setup entry point; the callee's interface does not give it. */
    OBJECT_SPRITE_BYTE3 = 0,
    SPRITE_INITIAL_SCALE = 0x80,
    /* The sprite slot halfword is SLOT_VALUE_BASE plus one stride per palette index. */
    SLOT_VALUE_BASE = 0x80,
    SLOT_VALUE_PALETTE_STRIDE = 0x30
};

/* Marks the object active and visible, builds its scalable sprite (palette chosen by Param1),
 * moves it to the update state and installs the state handler. If a handler was installed the
 * state machine runs one tick, else the scalable sprite setup is undone. */
static void install_object_state_handler(S2008450 *obj, ObjectHeader *obj_addr) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    init_gui_sprite_initGuiSprite_8002770(OBJECT_SPRITE_ID, A_unk_201BA04, (uintptr_t)obj_addr, OBJECT_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    sprite_make_scalable(header, (uintptr_t)obj_addr);
    apply_scale_parameters(0, SPRITE_INITIAL_SCALE, SPRITE_INITIAL_SCALE, header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(obj->Param1, header, (uintptr_t)obj_addr);
    slot_store_halfword_and_clear_field(obj->Param1 * SLOT_VALUE_PALETTE_STRIDE + SLOT_VALUE_BASE, obj);
    set_sprite_priority_sprite_setPriority_8002E14(0, header);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);
    set_sprite_coordinates(0, 0, (BattleObject *)obj);

    obj->CurState = CUR_STATE_UPDATE;

    if (object_set_state_handler((BattleObject *)obj) != 0) {
        update_battle_object_state_battleObject_runStateMachineTick_811CA94(obj);
    } else {
        clear_scale_counter_and_make_unscalable(obj_addr);
    }
}

Next install_object_state_handler_811CA1C(void) {
    install_object_state_handler(G(S2008450, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runStateMachineTick_811CA94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_getUnk_0cPtr_811CC68 has no typed C interface yet */
static inline Rec_update_battle_object_state_record *call_battleObject_getUnk_0cPtr_811CC68(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_getUnk_0cPtr_811CC68);
    return G(Rec_update_battle_object_state_record, R0);
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5;
    bool z, n, c, v;
} call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){
        R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battleObject_runStateMachineTick_811CA94 (0811CA94): run the object's state handler until it returns nonzero,
 * then set or clear bit 1 of the object flags from the timer at +0x1A, and refresh its sprite.
 *   inputs:  nz r5 lr
 *   outputs: r2 r3 r5 r10 r11
 *   clobbers (unused by callers): nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr
 *   preserved: - */

#define OBJ_FLAGS           0x00   /* u8 flags; bit 1 is the "timer past limit" bit */
#define OBJ_TIMER           0x1A   /* u16 timer compared against the limit */
#define OBJ_TIMER_LIMIT     0x1150 /* at or above this, bit 1 is set */
#define OBJ_FLAG_OVER_LIMIT 0x02

/* Calls the handler at address `handler` with r5 = obj; returns Z after it returns. */
static bool call_object_handler(u32 handler,
                                u32 obj) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = A_off_811CAC4; /* handler table base, as the original leaves it */
    R5 = obj;
    GUEST_CALL_ADDR(handler);
    return ZERO_FLAG();
}

/* Loops over the handler chosen by the object's record until a handler returns nonzero,
 * then updates the over-limit flag and refreshes the sprite. */
void update_battle_object_state_battleObject_runStateMachineTick_811CA94(S2008450 *obj) {
    bool zero;

    do {
        Rec_update_battle_object_state_record *record = call_battleObject_getUnk_0cPtr_811CC68((u32)(uintptr_t)obj);
        u16 handler_offset = record->unk_00;
        u32 handler = off_811CAC4[handler_offset / sizeof(*off_811CAC4)];
        zero = call_object_handler(handler, (u32)(uintptr_t)obj);
    } while (!zero);

    /* Clear the flag bit, then set it again if the timer has reached the limit. */
    u8 flags = obj->Flags;
    flags &= ~OBJ_FLAG_OVER_LIMIT;
    if ((u32)obj->Radius >= OBJ_TIMER_LIMIT) {
        flags |= OBJ_FLAG_OVER_LIMIT;
    }
    obj->Flags = flags;

    (void)call_sprite_update(obj);
}

Next battleObject_runStateMachineTick_811CA94(void) {
    update_battle_object_state_battleObject_runStateMachineTick_811CA94(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_clearScalingHandler_811CAE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(ObjectHeader *scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811CAE4(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((ObjectHeader *)scale_counter_addr);
}

/* Tail-call trampoline: sprite_clearScalingHandler_811CAE4 forwards its arguments to
 * sprite_clearScaleCounterAndMakeUnscalable_804668A and returns from there.
 * The callee's results (r0-r7 and the flags) are left in place by the call. */
static void forward_to_clear_scale_counter(S2008450 *r5_arg) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811CAE4(r5_arg);
}

/* sprite_clearScalingHandler_811CAE4(r5 = arg, lr = return address) -> callee results */
Next sprite_clearScalingHandler_811CAE4(void) {
    u32 return_addr = LR; /* caller's return address, saved before the bl overwrites LR */
    forward_to_clear_scale_counter(G(S2008450, R5));
    LR = return_addr; /* return straight to the caller, as push {lr} / pop {pc} does */
    RETURN_TO_CALLER();
}
