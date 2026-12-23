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
#define oChipPanel_VisualSet      0x05
#define oChipPanel_PowerFlag      0x0A
#define oChipPanel_AttrIndex      0x0C
#define oChipPanel_ChipId         0x0E

/* ChipData struct field offsets */
#define oChipData_AttrByte        0x06
#define oChipData_GfxFlags        0x09
#define oChipData_AttackPower     0x1A
#define oChipData_CustomGfxPtr    0x24
#define oChipData_CustomPalPtr    0x28

/* VRAM / palette constants */
#define TILE_VRAM_BASE            A_vObjectTiles          /* 0x6010000 */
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
#define CHIP_FX_HIGH_POWER_THRESH 1000  /* 0x3E8 */

/* Text rendering constants */
#define TEXT_LINE_LEN             0x0A
#define TEXT_MODE                 3

/* Submenu state check values */
#define SUBMENU_PAGE_CHIPS        0x18
#define SUBMENU_SUB_CHIPS         0x1C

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
static void render_chip_description(u32 script, u32 chip_num, u32 desc_ptr,
                                    u32 text_vram, u32 line_len, u32 mode, u32 color) {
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

static void render_chip_gfx_and_text(S2008450 *panel) {
    u16 chip_id = panel->ChipIndex;
    u8  vis_set = panel->Param2;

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
    u32 tile_entry = off_8119128[vis_set];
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
            if (power_flag != 0 &&
                sSubmenu.idx_00 == SUBMENU_PAGE_CHIPS &&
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
    if (chip_id <= 0xFF)
        text_script = A_TextScriptChipDescriptions0;

    u32 desc_data = dword_811919C[vis_set];
    u32 text_entry = off_8119128[vis_set];
    u32 text_bg = (LD32(text_entry + 8) << 5) + TILE_VRAM_BASE;

    render_chip_description(text_script, chip_id & 0xFF, desc_data,
                            text_bg, TEXT_LINE_LEN, TEXT_MODE, A_textFontGlyphTiles_86A5D60);
}

/* chipPanel_renderChipGfxAndText_8119438(r5 = chip_panel_ptr) -> outputs r1 r2 r3 + flags from callees;
 * r4-r7 are preserved (original restores them via push/pop). */
Next chipPanel_renderChipGfxAndText_8119438(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_chip_gfx_and_text(G(S2008450, R5));
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipPanel_drawNumberDigits_8119594 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_sub_8119594(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

typedef struct { u32 r0, r2, r3, r7; } call_memory_bcdConvert_result;
/* register form: generated wrapper: memory_bcdConvert has no typed C interface yet */
static inline call_memory_bcdConvert_result call_memory_bcdConvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcdConvert);
    return (call_memory_bcdConvert_result){ R0, R2, R3, R7 };
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

typedef struct { u32 r3; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R3 };
}

/* Number buffer layout: a 0xC0-byte buffer at base + 0x8C0 holds three 0x40-byte glyphs.
 * The value 0xAAAA is special-cased to always draw three digit slots. */
#define NUM_BUF_OFFSET     0x8C0
#define NUM_BUF_SIZE       0xC0
#define GLYPH_SIZE         0x40
#define NUM_SPECIAL_VALUE  0xAAAA

/* Clears the number buffer, then draws the digits of `value` right to left,
 * one glyph per nibble. Other values are BCD-converted first. The original
 * never changes r5 (it only pushes and pops it), so r5 is passed in and returned. */
static u32 draw_number_digits(u32 value, u32 base, u32 r5) {
    u32 buf = base + NUM_BUF_OFFSET;
    u32 dest = buf + NUM_BUF_SIZE;      /* glyphs are written from the right end, moving left */
    u32 packed;
    s32 digit_count;

    call_ZeroFillByEightWords_sub_8119594(buf, NUM_BUF_SIZE);

    if (value == NUM_SPECIAL_VALUE) {
        packed = value;
        digit_count = 3;
    } else {
        /* The original passes r7 = buf + 0xC0 into the BCD helper, and the helper leaves
         * it there, so the destination stays `dest`. */
        packed = call_memory_bcdConvert(value).r0;
        digit_count = call_countHexDigits_8000C5C(packed);
    }

    /* Draws one glyph per iteration; always runs at least once, as the original's loop does. */
    do {
        u32 nibble = packed & 0xF;
        packed >>= 4;
        u32 glyph = A_battleNumberDigitTiles_86E411C + nibble * GLYPH_SIZE;
        call_CopyByEightWords(glyph, dest, GLYPH_SIZE);
        dest -= GLYPH_SIZE;
        digit_count--;
    } while (digit_count > 0);

    return r5;
}

/* chipPanel_drawNumberDigits_8119594(r0 = value, r1 = base) -> nothing (r5 unchanged). */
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

/* Tile-data address for one of the object's sprite sheets. Byte +5 of the object
 * selects a 4-byte entry in the table at off_8119128. That entry points to a
 * record whose word at field_offset is a tile index, scaled by 32 bytes and
 * offset from vObjectTiles. */
static u32 object_tile_address(S2008450 *object, u32 field_offset) {
    u32 table_index = (u32)object->Param2 << 2;
    u32 record = off_8119128[table_index / sizeof(*off_8119128)];
    u32 tile_index = LD32(record + field_offset);
    return (tile_index << 5) + A_vObjectTiles;
}

/* Clear the object's two tile sheets: 0xA00 bytes at record offset 0,
 * then 0x780 bytes at record offset 8. The second address is looked up
 * after the first clear, as the original does. */
static void clear_object_tile_sheets(S2008450 *object) {
    call_ZeroFillByEightWords(object_tile_address(object, 0), 0xA00);
    call_ZeroFillByEightWords(object_tile_address(object, 8), 0x780);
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
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_battle_dispatchSpriteAction_81196A0;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battle_dispatchSpriteAction_81196A0 call_sprite_update_battle_dispatchSpriteAction_81196A0(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battle_dispatchSpriteAction_81196A0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: The action handler can change the sprite pointer in r5. */
static S2008450 *call_sprite_action_handler(u32 handler, u32 actionOffset, u32 sprite) {
    R0 = handler;
    R1 = actionOffset;
    R5 = sprite;
    SET_FLAGS_NZ(actionOffset);     /* the original's lsl: a handler below branches on this Z */
    GUEST_CALL_ADDR(handler);
    return G(S2008450, R5);
}

static void dispatch_sprite_action(S2008450 *sprite) {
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
    S2008450 *obj = G(S2008450, R5);                    /* r5 = battle object pointer (preserved by push/pop) */
    u32 save_r4 = R4, save_r6 = R6;  /* r4-r7 saved/restored by push/pop originally */

    GUEST_CALL(battleObject_checkPwrAtkTargetSwitch_8119880);         /* gate check: Z=1 means "backup stale" */

    if (ZERO_FLAG()) {
        /* Gate-fail: compare primary fields vs their backups. */
        u16 cur_hp  = (u16)LD16((u32)(uintptr_t)obj + 0x0E);
        u8  cur_id  = (u8)LD8((u32)(uintptr_t)obj + 0x0C);
        u16 cur_pos = (u16)LD16((u32)(uintptr_t)obj + 0x18);
        u16 bk_pos  = (u16)LD16((u32)(uintptr_t)obj + 0x1A);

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
            R0 = (u32)bk_id;         /* all match: r0 = backup ID, Z=1 flags kept */
            goto restore;
        }

    do_writes:
        ST16((u32)(uintptr_t)obj + 0x1A, cur_pos);
        ST16((u32)(uintptr_t)obj + 0x10, cur_hp);
        ST8((u32)(uintptr_t)obj + 0x0D, cur_id);
        R0 = 4;
        ST8((u32)(uintptr_t)obj + 0x09, 4);          /* state = 4 signals backup was stale */

    restore:
        R4 = save_r4;
        R5 = (u32)(uintptr_t)obj;
        R6 = save_r6;
        /* r7, r8, r9 never touched by this path; r10-r12 untouched */
        return;
    }

    /* Gate-pass: call frame update, then unconditional primary→backup copy. */
    GUEST_CALL(chipPanel_renderChipGfxAndText_8119438);         /* flags now from callee */

    /* ldrh/strh/ldrb/strb do not modify CPSR — callee flags survive. */
    u16 hp = (u16)LD16((u32)(uintptr_t)obj + 0x0E);
    ST16((u32)(uintptr_t)obj + 0x10, hp);
    u8 id = (u8)LD8((u32)(uintptr_t)obj + 0x0C);
    ST8((u32)(uintptr_t)obj + 0x0D, id);
    u16 pos = (u16)LD16((u32)(uintptr_t)obj + 0x18);
    ST16((u32)(uintptr_t)obj + 0x1A, pos);
    R0 = pos;                        /* r1, r2, r3 and flags remain from chipPanel_renderChipGfxAndText_8119438 */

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { ObjectHeader *r5; u32 r7; } call_sprite_makeScalable_result_sub_8119730;
/* register form: generated wrapper: sprite_makeScalable has no typed C interface yet */
static inline call_sprite_makeScalable_result_sub_8119730 call_sprite_makeScalable_sub_8119730(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeScalable);
    return (call_sprite_makeScalable_result_sub_8119730){ G(ObjectHeader, R5), R7 };
}

typedef struct { u32 r1, r2, r3, r4; ObjectHeader *r5; u32 r6, r7; } call_sprite_setScaleParameters_result_sub_8119730;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result_sub_8119730 call_sprite_setScaleParameters_sub_8119730(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result_sub_8119730){ R1, R2, R3, R4, G(ObjectHeader, R5), R6, R7 };
}

/* Set up a scalable sprite: mark it with 0x90 at +0x12, make it scalable,
 * apply the 0x90/0x40 scale parameters, then store 8 at +9.
 * Returns the sprite pointer as the last callee left it. */
static u32 init_scaled_sprite(S2008450 *sprite) {
    sprite->Scale = 0x90;
    sprite = (S2008450 *)call_sprite_makeScalable_sub_8119730((u32)(uintptr_t)sprite).r5;
    sprite = (S2008450 *)call_sprite_setScaleParameters_sub_8119730(0, 0x90, 0x40, (u32)(uintptr_t)sprite).r5;
    sprite->CurAction = 8;
    return (u32)(uintptr_t)sprite;
}

/* sprite_setupScaledSprite_8119730(r5 = sprite) -> r5 */
Next sprite_setupScaledSprite_8119730(void) {
    R5 = init_scaled_sprite(G(S2008450, R5));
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 obj, toolkit, scratch; } call_chipPanel_renderChipGfxAndText_8119438_result;
/* register form: generated wrapper: chipPanel_renderChipGfxAndText_8119438 has no typed C interface yet */
static inline call_chipPanel_renderChipGfxAndText_8119438_result call_chipPanel_renderChipGfxAndText_8119438(u32 obj) {
    R5 = obj;
    GUEST_CALL(chipPanel_renderChipGfxAndText_8119438);
    return (call_chipPanel_renderChipGfxAndText_8119438_result){ R5, R10, R11 };
}

typedef struct { u32 obj; } call_sprite_stepZoomShrinkOut_811976C_result;
/* register form: generated wrapper: sprite_stepZoomShrinkOut_811976C has no typed C interface yet */
static inline call_sprite_stepZoomShrinkOut_811976C_result call_sprite_stepZoomShrinkOut_811976C(u32 obj) {
    R5 = obj;
    GUEST_CALL(sprite_stepZoomShrinkOut_811976C);
    return (call_sprite_stepZoomShrinkOut_811976C_result){ R5 };
}

/* Action ID the chain step writes into the NPC's CurAction. */
enum { NPC_CHAIN_STEP_ACTION = 0x10 };

/* Render the chip panel for the NPC, set its current action to the chain
 * step, then advance its zoom-shrink animation. Returns the NPC's address. */
static u32 npc_stepChainSetState0x10(OverworldNPCObject *npc) {
    u32 npc_addr;

    npc_addr = call_chipPanel_renderChipGfxAndText_8119438((uintptr_t)npc).obj;
    npc->CurAction = NPC_CHAIN_STEP_ACTION;
    npc_addr = call_sprite_stepZoomShrinkOut_811976C(npc_addr).obj;

    return npc_addr;
}

/* npc_stepChainSetState0x10_811975C: r5 -> r5 */
Next npc_stepChainSetState0x10_811975C(void) {
    R5 = npc_stepChainSetState0x10(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_stepZoomShrinkOut_811976C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sprite_makeUnscalable_result_sprite_stepZoomShrinkOut_811976C;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result_sprite_stepZoomShrinkOut_811976C call_sprite_makeUnscalable_sprite_stepZoomShrinkOut_811976C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result_sprite_stepZoomShrinkOut_811976C){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 set_scale_parameters(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2, ObjectHeader *object);
/* generated wrapper: sprite_setScaleParameters calls its typed function set_scale_parameters directly (C values, no guest registers) */
static inline void call_sprite_setScaleParameters_sprite_stepZoomShrinkOut_811976C(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2, ObjectHeader *object) {
    set_scale_parameters(affine_arg0, affine_arg1, affine_arg2, object);
}

/* sprite_stepZoomShrinkOut_811976C: one frame of the shrink-out zoom.
 * Sets bit 1 of the sprite's flags byte and steps its scale byte (+0x12) down by 0x30.
 * While the scale is still above 0x40, the sprite is scaled with the new value.
 * Once it reaches 0x40 or below, the scale is pinned to 0xC0 and the sprite becomes unscalable.
 * The offsets 0x00, 0x09 and 0x12 are not named in the disassembly. */
static void sprite_zoom_shrink_step(S2008450 *sprite) {
    sprite->Flags = sprite->Flags | 2;

    /* The scale is computed as a full 32-bit value, so it can go negative for small bytes. */
    u32 scale = (u32)sprite->Scale - 0x30u;
    sprite->Scale = scale;

    if ((s32)scale > 0x40) {
        call_sprite_setScaleParameters_sprite_stepZoomShrinkOut_811976C(0, scale, 0x40, (ObjectHeader *)sprite);
        return;
    }

    sprite->Scale = 0xC0;
    sprite->CurAction = 0;
    call_sprite_makeUnscalable_sprite_stepZoomShrinkOut_811976C((u32)(uintptr_t)sprite);
}

/* sprite_stepZoomShrinkOut_811976C: inputs r5 (sprite), outputs r5 (left by the callee). */
Next sprite_stepZoomShrinkOut_811976C(void) {
    sprite_zoom_shrink_step(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── npc_dispatchStateHandler_811979C ── */
/* Calls the state handler whose address is in the handler table at
 * off_81197B0. Entered with R0 = handler address, R1 = state index;
 * the handler sees R5 (the object) unchanged. */
static void call_state_handler_npc_dispatchStateHandler_811979C(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Runs the handler for the NPC's current action state.
 * The state value is a byte offset into a table of Thumb code addresses. */
static void npc_dispatch_state_handler(OverworldNPCObject *npc) {
    u32 state = npc->CurAction;
    u32 handler = off_81197B0[state / sizeof(*off_81197B0)];
    call_state_handler_npc_dispatchStateHandler_811979C(handler, state);
}

/* npc_dispatchStateHandler_811979C: inputs r5, no results of its own.
 * The handler may change r5, r10 and r11; those are left as the handler set them. */
Next npc_dispatchStateHandler_811979C(void) {
    npc_dispatch_state_handler(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_updateChipPalette_81197B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_submenu_isStateChanged_81198B0_result;
/* register form: generated wrapper: submenu_isStateChanged_81198B0 has no typed C interface yet */
static inline call_submenu_isStateChanged_81198B0_result call_submenu_isStateChanged_81198B0(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_isStateChanged_81198B0);
    return (call_submenu_isStateChanged_81198B0_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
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

static u32 update_chip_palette(ObjectHeader *sprite) {
    if (call_submenu_isStateChanged_81198B0((uintptr_t)sprite).z &&
        (LD8(LD32((uintptr_t)sprite + 0x14)) & 0x02))
        return (uintptr_t)sprite;

    u16 chipId = LD16((uintptr_t)sprite + 0x0E);
    u8 state = LD8((uintptr_t)sprite + 0x0C);
    u8 palette = LD8((uintptr_t)sprite + 0x13);

    /* Use the palette override when set, otherwise derive it from the chip. */
    if (palette == 0) {
        Rec_update_chip_palette_chip *chip = call_getChip8021DA8_submenu_updateChipPalette_81197B4(chipId);
        if (chip->unk_09 & 0x20)
            palette = 3;
        else
            palette = byte_81197F8[chip->unk_07];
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
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_npc_clearSpriteScaleCounter_8119804(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Tail-forwarder: the original saves lr, calls sprite_clearScaleCounterAndMakeUnscalable_804668A
 * with r5 = the sprite, then returns. The callee's r0-r7 and flags are left as the call
 * produced them, so nothing is copied back here. */
static void clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_npc_clearSpriteScaleCounter_8119804(sprite);
}

/* npc_clearSpriteScaleCounter_8119804(r5 = sprite) -> returns to caller */
Next npc_clearSpriteScaleCounter_8119804(void) {
    clear_sprite_scale_counter_npc_clearSpriteScaleCounter_8119804(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── setFieldsInThreeTableEntries_811980C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n; } call_getStructFrom2008450_result_setFieldsInThreeTableEntries_811980C;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_setFieldsInThreeTableEntries_811980C call_getStructFrom2008450_setFieldsInThreeTableEntries_811980C(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_setFieldsInThreeTableEntries_811980C){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Writes three fields into the table entries at first_index, first_index+1 and first_index+2.
 * Entries that getStructFrom2008450 reports as absent (Z set) are skipped.
 * Returns r0 (the last value loaded into r0), and the operands of the final
 * compare (index after the last increment, and the loop bound), which set the flags. */

SetFieldsResult set_fields_in_three_entries(u32 field_a, u32 field_b,
                                                   u32 first_index, u32 field_c) {
    u32 index = first_index;
    u32 end_index = first_index + 3;
    u32 r0_out;

    do {
        call_getStructFrom2008450_result_setFieldsInThreeTableEntries_811980C entry = call_getStructFrom2008450_setFieldsInThreeTableEntries_811980C(index);
        r0_out = entry.r0;

        /* Only fill entries the lookup found. */
        if (!entry.z) {
            ST16(entry.r1 + 0x0E, field_a);
            ST8(entry.r1 + 0x0C, field_b);
            ST16(entry.r1 + 0x18, field_c);
            r0_out = field_c;
        }

        index = index + 1;
    } while ((s32)index < (s32)end_index);

    {
        SetFieldsResult result;
        result.r0 = r0_out;
        result.cmp_lhs = index;
        result.cmp_rhs = end_index;
        return result;
    }
}

/* setFieldsInThreeTableEntries_811980C(r0 = field_a, r1 = field_b, r2 = first index, r3 = field_c)
 * -> r0; flags from the loop's final compare. r1 and r2 are left by the lookup call. */
Next setFieldsInThreeTableEntries_811980C(void) {
    SetFieldsResult res = set_fields_in_three_entries(R0, R1, R2, R3);
    R0 = res.r0;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── e_setField13 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_getStructFrom2008450_result_e_setField13;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_e_setField13 call_getStructFrom2008450_e_setField13(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_e_setField13){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* e_setField13: look up the entry for id with getStructFrom2008450. If it is
 * found (Z clear), store the low byte of value at entry+0x13. */
static void set_field13(u32 value, u32 id) {
    call_getStructFrom2008450_result_e_setField13 found = call_getStructFrom2008450_e_setField13(id);
    if (found.z)
        return;
    ST8(found.r1 + 0x13, value);
}

/* e_setField13(r0 = value, r1 = id). The callee leaves r2 set, and r5/r6 are
 * preserved, so the adapter writes no outputs. */
Next e_setField13(void) {
    set_field13(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sprite_setPositionForIdRange3_8119854 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 inUseFlag, entryAddr, entryAux; bool z, n; } call_getStructFrom2008450_result_sprite_setPositionForIdRange3_8119854;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_sprite_setPositionForIdRange3_8119854 call_getStructFrom2008450_sprite_setPositionForIdRange3_8119854(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_sprite_setPositionForIdRange3_8119854){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 subEntry; } call_sprite_setCoordinates_result_sprite_setPositionForIdRange3_8119854;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_sprite_setPositionForIdRange3_8119854 call_sprite_setCoordinates_sprite_setPositionForIdRange3_8119854(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_sprite_setPositionForIdRange3_8119854){ R3 };
}

/* Number of consecutive sprite-table entries moved by one call. */
enum { SPRITES_PER_GROUP = 3 };

/* sprite_setPositionForIdRange3_8119854: sets the position of the three sprites
 * with ids firstId, firstId+1, firstId+2. Entities that do not exist are skipped.
 * Flags come from the final loop comparison (counter vs. end).
 * The caller's preserved value is saved on entry and restored on return,
 * so it is passed in and returned unchanged. */
typedef struct {
    u32 counter;         /* loop counter after the last iteration */
    u32 end;             /* exclusive end id */
    u32 preservedValue;  /* the caller's value, returned unchanged */
} IdRangeLoopEnd;

static IdRangeLoopEnd setPositionForIdRange3(u32 x, u32 y, u32 firstId, u32 preservedValue) {
    u32 id = firstId;
    u32 end = firstId + SPRITES_PER_GROUP;

    do {
        call_getStructFrom2008450_result_sprite_setPositionForIdRange3_8119854 found = call_getStructFrom2008450_sprite_setPositionForIdRange3_8119854(id);
        /* Skip ids whose entity does not exist (Z set by getStructFrom2008450). */
        if (!found.z) {
            call_sprite_setCoordinates_sprite_setPositionForIdRange3_8119854(x, y, found.entryAddr);
        }
        id += 1;
    } while ((s32)id < (s32)end);

    IdRangeLoopEnd loop = { id, end, preservedValue };
    return loop;
}

/* sprite_setPositionForIdRange3_8119854(r0 = x, r1 = y, r2 = firstId, r5 preserved) */
Next sprite_setPositionForIdRange3_8119854(void) {
    IdRangeLoopEnd loop = setPositionForIdRange3(R0, R1, R2, R5);
    R5 = loop.preservedValue;
    SET_FLAGS_CMP(loop.counter, loop.end);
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
static u32 check_submenu_diff(S2008450 *context, u32 previous_submenu,
                              bool incoming_z, u32 *out_submenu) {
    u32 press_index = context->Param2;
    (void)byte_811935C[press_index];

    if (incoming_z) {
        *out_submenu = previous_submenu;
        return 0;
    }

    SubMenu *submenu = &sSubmenu;
    if (call_submenu_is_open_sub_8119880())
        submenu = call_get_active_submenu();

    *out_submenu = (uintptr_t)submenu;

    u32 selection = submenu->PaletteStep;
    u32 switch_target = submenu->FrameCounter;
    return selection - switch_target;
}

Next battleObject_checkPwrAtkTargetSwitch_8119880(void) {
    u32 submenu;
    u32 result = check_submenu_diff(G(S2008450, R5), R6, ZERO_FLAG(), &submenu);
    R6 = submenu;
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

enum {
    ALWAYS_CHANGED_STATE_COUNT = 5
};

typedef struct {
    u32 frame_counter_out;
    u32 palette_step;
    u32 frame_counter;
} SubmenuCheckResult;

static SubmenuCheckResult check_submenu_state(S2008450 *submenu, u32 previous_frame_counter) {
    u32 state = submenu->Param2;

    /* The first five nonzero states always count as changed. */
    if (state >= 1 && state <= ALWAYS_CHANGED_STATE_COUNT)
        return (SubmenuCheckResult){previous_frame_counter, 1, 0};

    SubMenu *target;
    if (call_submenu_is_open_sub_81198B0())
        target = call_get_active_submenu_ptr();
    else
        target = &sSubmenu;

    u32 palette_step = target->PaletteStep;
    u32 frame_counter = target->FrameCounter;
    return (SubmenuCheckResult){frame_counter, palette_step, frame_counter};
}

Next submenu_isStateChanged_81198B0(void) {
    SubmenuCheckResult result = check_submenu_state(G(S2008450, R5), R1);
    R1 = result.frame_counter_out;
    SET_FLAGS_CMP(result.palette_step, result.frame_counter);
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk0x2cFromLoader_81198E8 ── */
/* register form: calls sprite_setUnk0x2c outside this file, which has no typed C interface yet */
static void sprite_set_unk0x2c(u32 base, u8 loader_byte) {
    R0 = base;
    R1 = loader_byte;
    GUEST_CALL(sprite_setUnk0x2c);
}

/* Set the sprite's unk0x2c field from the byte at oSprite+0xC.
 * If that byte is 0xFF, the base argument is 0x40000000; otherwise it is 0.
 * The original reads a byte from the game struct via the pointer in r5 (oSprite). */
static void set_sprite_unk0x2c_from_loader(S2008450 *sprite_ptr) {
    u8 loader_byte = sprite_ptr->Animation;
    u32 base = (loader_byte == 0xFF) ? 0x40000000u : 0u;
    sprite_set_unk0x2c(base, loader_byte);
}

Next sprite_setUnk0x2cFromLoader_81198E8(void) {
    set_sprite_unk0x2c_from_loader(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchState ── */
/* submenu_dispatchState: calls the handler for the current submenu state.
 * The state byte of the object indexes a table of handler addresses. The handler
 * runs with r0 = handler, r1 = state, r6 = sSubmenu (the original sets these before the call).
 * Register form: the target is a code address read from a table, so no wrapper covers it. */
static void call_submenu_state_handler(u32 handler, u32 state) {
    R0 = handler;
    R1 = state;
    R6 = A_sSubmenu;
    GUEST_CALL_ADDR(handler);
}

/* Reads the current state from the object and dispatches to the matching handler. */
static void submenu_dispatch_state(BattleObject *object) {
    u32 state = object->CurState;
    u32 handler = off_8119990[state / sizeof(*off_8119990)]; /* Submenu state handler table */
    call_submenu_state_handler(handler, state);
}

/* submenu_dispatchState: 0811997C-081199A0 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r2 r3 r5 r10 r11 (written by the handler, not here)
 *   clobbers: nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr */
Next submenu_dispatchState(void) {
    submenu_dispatch_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastSpChargeFromRecord_81199A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5, r10, r11; } call_battleObject_beastSpChargeTick_result;
/* register form: generated wrapper: battleObject_beastSpChargeTick has no typed C interface yet */
static inline call_battleObject_beastSpChargeTick_result call_battleObject_beastSpChargeTick(S2008450 *r5, SubMenu *r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = (u32)(uintptr_t)r6;
    GUEST_CALL(battleObject_beastSpChargeTick);
    return (call_battleObject_beastSpChargeTick_result){ R2, R3, R5, R10, R11 };
}

/* Reset a battle object's beast SP-charge state from the source record, then run one charge tick.
 * The source's 16-bit field at +0x1C is stored inverted into the object's +0x0C slot. */
static void init_beast_sp_charge(S2008450 *obj, SubMenu *src) {
    u32 src_field;

    obj->Flags = 1;                    /* mark object active */
    obj->AnimationWord = 0;            /* clear charge fields */
    obj->FrameTimer = 0;
    obj->FlagsPtr = 0;
    obj->TickCount = 0;
    obj->CurState = 4;             /* state code 4 */

    src_field = src->SavedIndex;   /* zero-extended halfword */
    obj->AnimationWord = ~src_field;   /* overwrite charge with its complement */

    call_battleObject_beastSpChargeTick(obj, src);
}

/* battleObject_initBeastSpChargeFromRecord_81199A0: r5 = battle object, r6 = source record. Outputs are left by the tick call. */
Next battleObject_initBeastSpChargeFromRecord_81199A0(void) {
    init_beast_sp_charge(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpChargeTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { S2008450 *r5; SubMenu *r6; u32 r10, r11; } call_renderTextPair_result;
/* register form: generated wrapper: renderTextPair has no typed C interface yet */
static inline call_renderTextPair_result call_renderTextPair(S2008450 *r5, SubMenu *r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = (u32)(uintptr_t)r6;
    GUEST_CALL(renderTextPair);
    return (call_renderTextPair_result){ G(S2008450, R5), G(SubMenu, R6), R10, R11 };
}

typedef struct { u32 r2, r3, r5, r10; } call_battleObject_beastSpAdvanceAndDrawTiles_8119A48_result;
/* register form: generated wrapper: battleObject_beastSpAdvanceAndDrawTiles_8119A48 has no typed C interface yet */
static inline call_battleObject_beastSpAdvanceAndDrawTiles_8119A48_result call_battleObject_beastSpAdvanceAndDrawTiles_8119A48(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_beastSpAdvanceAndDrawTiles_8119A48);
    return (call_battleObject_beastSpAdvanceAndDrawTiles_8119A48_result){ R2, R3, R5, R10 };
}

static void beast_sp_charge_tick(S2008450 *battleObject, SubMenu *chargeState) {
    /* Refresh the text pair unless the charge display is already clear. */
    if (chargeState->RowIndexPrev != 0 || chargeState->SavedIndex != 0xFF) {
        call_renderTextPair_result rendered = call_renderTextPair(battleObject, chargeState);
        battleObject = rendered.r5;
        chargeState = rendered.r6;
    }

    chargeState->SavedIndex = 0xFF;
    call_battleObject_beastSpAdvanceAndDrawTiles_8119A48(battleObject);
}

Next battleObject_beastSpChargeTick(void) {
    beast_sp_charge_tick(G(S2008450, R5), G(SubMenu, R6));
    RETURN_TO_CALLER();
}

/* ── submenu_clearSpriteScaleState_81199DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_clearSpriteScaleState_81199DC(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Clear the scale state of the sprite passed in r5. The callee's results
 * (r0-r7 and the flags) are left in the guest registers by the call itself. */
static void clear_sprite_scale_state(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_clearSpriteScaleState_81199DC(sprite);
}

/* submenu_clearSpriteScaleState_81199DC(r5 = sprite) -> returns to lr */
Next submenu_clearSpriteScaleState_81199DC(void) {
    u32 return_address = LR;   /* the original pops the saved lr back into pc */
    clear_sprite_scale_state(G(S2008450, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── renderTextPair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_renderTextPair;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_renderTextPair call_renderTextGfx_8045F8C_renderTextPair(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_renderTextPair){ R0, R8, R9, R10, R11, R12 };
}

/* renderTextPair: 081199E4-08119A48 THUMB, bn6f asm32.s:24817
 * Clears the result slot of the text block (r5), renders two text scripts,
 * and stores the second render's result at +0x14 and zero at +0x18.
 * The original pushes and pops r4-r7, so the adapter restores them. */

/* Registers the original saves and restores around the renders. */
typedef struct {
    u32 r4; S2008450 *r5; SubMenu *r6; u32 r7;
} TextPairRegs;

/* Takes the entry registers, returns them with the same contract.
 * r5 is the text block and r6 is the font data. r4 and r7 are not
 * touched here; the adapter puts the entry values back. */
static TextPairRegs render_text_pair(TextPairRegs entry) {
    S2008450 *textBlock = entry.r5;
    SubMenu *fontData = entry.r6;

    textBlock->FrameTimer = 0;

    /* First line width: 10 by default, or the halfword at +0x1C of the
     * font data when the flag byte at +4 of the text block is nonzero. */
    u32 firstWidth = 0xA;
    if (textBlock->Param1 != 0)
        firstWidth = fontData->SavedIndex;

    call_renderTextGfx_8045F8C_renderTextPair(A_eTextScript201D280, firstWidth, A_byte_201B200, 0x600B800,
                               0xA, 1, A_textFontGlyphTiles_86A5D60, 0);

    /* Second line always uses the halfword at +0x1C of the font data. */
    u32 secondWidth = fontData->SavedIndex;
    call_renderTextGfx_8045F8C_result_renderTextPair second =
        call_renderTextGfx_8045F8C_renderTextPair(A_TextScript873EA50, secondWidth, A_byte_201B480,
                                   0x600BA80, 0xA, 1, A_textFontGlyphTiles_86A5D60, 0);

    textBlock->FlagsPtr = second.r0;
    textBlock->TickCount = 0;

    return entry;
}

/* renderTextPair(r4-r7 preserved, r5 = text block, r6 = font data).
 * The render calls overwrite r4-r7, so the entry values are written back. */
Next renderTextPair(void) {
    TextPairRegs entry = { R4, G(S2008450, R5), G(SubMenu, R6), R7 };
    TextPairRegs out = render_text_pair(entry);
    R4 = out.r4;
    R5 = (u32)(uintptr_t)out.r5;
    R6 = (u32)(uintptr_t)out.r6;
    R7 = out.r7;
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

typedef struct { u32 r2, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48 call_PlaySoundEffect_battleObject_beastSpAdvanceAndDrawTiles_8119A48(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48){ R2, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r3, r4, r6, r7; bool c, v; } call_CopyBackgroundTiles_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48 call_CopyBackgroundTiles_battleObject_beastSpAdvanceAndDrawTiles_8119A48(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battleObject_beastSpAdvanceAndDrawTiles_8119A48){ R1, R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; } call_copyBgTilesFromTable_result;
/* register form: generated wrapper: copyBgTilesFromTable has no typed C interface yet */
static inline call_copyBgTilesFromTable_result call_copyBgTilesFromTable(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(copyBgTilesFromTable);
    return (call_copyBgTilesFromTable_result){ R2, R3 };
}

/* battleObject_beastSpAdvanceAndDrawTiles_8119A48:
 * Advance the chatbox scroll counter; every 4th advance (when flag 0x80 is clear)
 * play a tick sound. Redraw the chatbox background tile block, then optionally
 * draw a cursor row from a tile table if the gate byte at [obj+4] is zero.
 *
 * Outputs r2 = scroll offset used for drawing (shifted), r3 = last callee's r3. */

static s32 beast_sp_advance_and_draw(S2008450 *obj) {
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
            bool mask =
                call_chatbox_mask_eFlags2009F38(0x80);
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
    R2 = saved_r2;     /* register form: original pop {r2,r5} restores r2 */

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

/* battleObject_beastSpAdvanceAndDrawTiles_8119A48(r5 = object ptr, r10 = bg ptr) -> r2 r3 r5 r10 */
Next battleObject_beastSpAdvanceAndDrawTiles_8119A48(void) {
    /* register form: wrappers clobber preserved R4-R7,R10; outer push/pop
     * in the original restores them. Save here, restore before return. */
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7, s10 = R10;
    beast_sp_advance_and_draw(G(S2008450, R5));
    R4 = s4; R5 = s5; R6 = s6; R7 = s7; R10 = s10;
    RETURN_TO_CALLER();
}

/* ── copyBgTilesFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 keptA, keptB; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R6, R7 };
}

/* Each call copies one rectangle of tile IDs, TILE_RECT_WIDTH tiles wide and
 * TILE_RECT_HEIGHT tiles high. The table rows are halfword pairs, so the table
 * pointer steps TABLE_ROW_BYTES per row. */
enum {
    TILE_RECT_WIDTH = 1,      /* tiles per row of the copied rectangle */
    TILE_RECT_HEIGHT = 2,     /* tile rows of the copied rectangle */
    TABLE_ROW_BYTES = 4,      /* byte stride between table rows */
    TABLE_ROW_COUNT = 10,     /* most rows copied in one run */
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
        if (!moreRows)
            break;

        column += 1;
        tablePtr += TABLE_ROW_BYTES;
        rowIndex += 1;
        if (rowIndex >= TABLE_ROW_COUNT)
            break;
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
void call_sprite_handler(u32 handler, u32 index) { /* register form: calls through a guest code address (noted by the tool) */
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
    R1 = 0x63;                          /* EVENT_163 */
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
static const u32 kSpriteFormTable[] = {
    0x1B, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45,
    0x46, 0x47, 0x48, 0x62, 0x5F, 0x54, 0x55, 0x56,
    0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D
};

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
    slot_store_halfword(0);              /* dword_8119B6C == 0 */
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 paletteIndex; ObjectHeader *spriteObject; } call_pet_getStatusIconIndex_result;
/* register form: generated wrapper: pet_getStatusIconIndex has no typed C interface yet */
static inline call_pet_getStatusIconIndex_result call_pet_getStatusIconIndex(void) {
    GUEST_CALL(pet_getStatusIconIndex);
    return (call_pet_getStatusIconIndex_result){ R0, G(ObjectHeader, R5) };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sprite_applyComputedPaletteAndUpdate_8119BD0(u32 paletteIndex, u32 spriteObject) {
    R0 = paletteIndex;
    R5 = spriteObject;
    GUEST_CALL(sprite_setPalette);
}

/* Fields the caller does not read: the original leaves them as the callee set them. */
typedef struct { u32 result, scratchA, scratchB, scratchC, scratchD, spriteObject; bool z, n, c, v; } call_sprite_update_result_sprite_applyComputedPaletteAndUpdate_8119BD0;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_applyComputedPaletteAndUpdate_8119BD0 call_sprite_update_sprite_applyComputedPaletteAndUpdate_8119BD0(u32 spriteObject) {
    R5 = spriteObject;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_applyComputedPaletteAndUpdate_8119BD0){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_applyComputedPaletteAndUpdate_8119BD0: fetch the pet's status icon palette index,
 * apply it to the sprite object, then refresh that sprite.
 * The sprite_update wrapper leaves the output registers as the original does, so nothing is returned. */
static void apply_computed_palette_and_update(void) {
    call_pet_getStatusIconIndex_result icon = call_pet_getStatusIconIndex();
    call_sprite_setPalette_sprite_applyComputedPaletteAndUpdate_8119BD0(icon.paletteIndex, (u32)(uintptr_t)icon.spriteObject);
    call_sprite_update_sprite_applyComputedPaletteAndUpdate_8119BD0((u32)(uintptr_t)icon.spriteObject);
}

/* sprite_applyComputedPaletteAndUpdate_8119BD0 (0x08119BD0): no register results to write */
Next sprite_applyComputedPaletteAndUpdate_8119BD0(void) {
    apply_computed_palette_and_update();
    RETURN_TO_CALLER();
}

/* ── sub_8119BE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8119BE0(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Tail-forwards r5 to sprite_clearScaleCounterAndMakeUnscalable_804668A.
 * The original's push {lr} / pop {pc} returns to the caller once the callee
 * finishes, so the caller's lr is restored before returning. */
static void forward_clear_scale_counter(S2008450 *sprite_r5) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_8119BE0(sprite_r5);
}

/* sub_8119BE0(r5 = sprite, lr = return address): forwards to the callee and returns. */
Next sub_8119BE0(void) {
    u32 caller_lr = LR;
    forward_clear_scale_counter(G(S2008450, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_setSpritePosition_8119BE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { BattleObject *sprite_struct; bool z; } call_getStructFrom2008450_result_object_setSpritePosition_8119BE8;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_object_setSpritePosition_8119BE8 call_getStructFrom2008450_object_setSpritePosition_8119BE8(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_object_setSpritePosition_8119BE8){ G(BattleObject, result.address), result.flagByte == 0 };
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
    call_getStructFrom2008450_result_object_setSpritePosition_8119BE8 sprite = call_getStructFrom2008450_object_setSpritePosition_8119BE8(slot);

    if (!sprite.z)
        call_sprite_setCoordinates_object_setSpritePosition_8119BE8(x, y, sprite.sprite_struct);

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

    if (icon_stat != 0)
        return icon_stat * STATUS_ICONS_PER_STAT_STEP + STATUS_ICON_STAT_BASE;

    return naviPaletteIndexTable_80203EA[0];
}

static u32 pet_status_icon_index(void) {
    u32 index = 0;

    /* the event byte is only checked when navi 0 is selected */
    if (call_GetCurPETNavi_pet_getStatusIconIndex() == 0
        && call_notZero_eByte200AD04_pet_getStatusIconIndex())
        index = status_index_from_stats();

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
#define NAVI_STATS_EMPTY    0xFF

/* Distance from the stats block base to the empty entry that follows it. */
enum { NAVI_STATS_EMPTY_ENTRY_STEP = 4 };

/* Returns the stats block base, or the empty entry that follows it when the
 * current navi's stats byte is NAVI_STATS_EMPTY. */
u32 pet_navi_stats_base_or_empty(u32 base) {
    u32 navi = call_GetCurPETNavi_pet_GetNaviStatsBaseOrEmpty_8119C58();
    u32 stats_byte = call_GetCurPETNaviStatsByte_pet_GetNaviStatsBaseOrEmpty_8119C58(navi, NAVI_STATS_FIELD_ID);
    if (stats_byte == NAVI_STATS_EMPTY)
        return base + NAVI_STATS_EMPTY_ENTRY_STEP;
    return base;
}

/* pet_GetNaviStatsBaseOrEmpty_8119C58(r0 = base) -> r0 */
Next pet_GetNaviStatsBaseOrEmpty_8119C58(void) {
    R0 = pet_navi_stats_base_or_empty(R0);
    RETURN_TO_CALLER();
}

/* ── registry_setEntryStatusByKey_8119C74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { u8 *address; bool z; } call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74 call_getStructFrom2008450_registry_setEntryStatusByKey_8119C74(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74){ G(u8, result.address), result.flagByte == 0 };
}

/* Store a status byte into the registry entry found by key. If the lookup
 * finds nothing (Z set), nothing is written. Otherwise the status is 1 when
 * the flag is zero and 0x23 when it is nonzero. */
void registry_set_entry_status(u32 key, u32 flag) {
    call_getStructFrom2008450_result_registry_setEntryStatusByKey_8119C74 entry = call_getStructFrom2008450_registry_setEntryStatusByKey_8119C74(key);
    if (entry.z)
        return;
    u8 status = (flag == 0) ? 1 : 0x23;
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

enum {
    PET_NAVI_ROW_BASE = 0xB,
    NAVI_STATS_ROW_SELECTOR = 0x17,
    ALTERNATE_ROW_SET_OFFSET = 0x17,
    OFFSETS_PER_ROW = 2
};

typedef struct {
    u32 x;
    u32 y;
} navi_stats_pair;

/* Navi zero selects a row from one of two sets using its stats byte. */
static u32 navi_stats_row(void) {
    u32 navi = call_GetCurPETNavi_sub_8119C94();
    if (navi != 0)
        return PET_NAVI_ROW_BASE + navi;

    u32 row = call_GetCurPETNaviStatsByte_sub_8119C94(0, NAVI_STATS_ROW_SELECTOR);
    if (!call_TestEventFlagFromImmediate_sub_8119C94(EVENT_163 >> 8, EVENT_163 & 0xFF))
        row += ALTERNATE_ROW_SET_OFFSET;

    return row;
}

/* Each row contains signed horizontal and vertical offsets. */
static navi_stats_pair navi_stats_lookup(void) {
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
#define SAVE do { R0 = r0; R1 = r1; LR = lr; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_08119D54:;
    /* 08119D54: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { u32 x_ = r0; R0 = r0; R1 = r1; LR = lr;  GuestFn f_ = dispatch_fast(x_); if (f_) CALL_DIRECT(f_); else dispatch(x_);  r0 = R0; r1 = R1; r5 = R5; lr = LR; if (__builtin_expect(cpu.ret != (u32)0x8119D60, 0)) {  RET_MISMATCH(0x8119D60); } }
    /* 08119D60: pop {pc} */
    { u32 a = SP;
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
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR;
L_08119D74:;
    /* 08119D74: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    if ((r2 & r2) == 0) goto L_08119D86;
    /* 08119D82: beq loc_8119D86 */
    /* 08119D84: ldr r1, off_8119DC4 // =unk_2024A00 */
    r1 = A_unk_2024A00;
L_08119D86:;
    /* 08119D86: bl initGuiSprite_8002770 // (int a1, int a2) -> void */
    { R0 = r0; R1 = r1; R4 = r4; SYNC_SNAP(R5) LR = (u32)0x8119D8A | 1u; CALL_LEAF(initGuiSprite_8002770, 0x8119D8A); SYNC_CHECK(0x8119D8A, R5); r2 = R2; lr = LR; RET_ASSERT(0x8119D8A); }
    /* 08119D8A: mov r0, #0 */
    r0 = 0;
    /* 08119D8C: bl sprite_setAnimation // (u8 a1) -> void */
    { R0 = r0; SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119D90 | 1u; CALL_LEAF(sprite_setAnimation, 0x8119D90); SYNC_CHECK(0x8119D90, R1, R2, R4, R5); lr = LR; RET_ASSERT(0x8119D90); }
    /* 08119D90: bl sprite_loadAnimationData // () -> void */
    {  SYNC_SNAP(R4, R5) LR = (u32)0x8119D94 | 1u; CALL_LEAF(sprite_loadAnimationData, 0x8119D94); SYNC_CHECK(0x8119D94, R4, R5); r2 = R2; lr = LR; RET_ASSERT(0x8119D94); }
    /* 08119D94: bl sprite_noShadow // () -> void */
    {  SYNC_SNAP(R2, R4, R5) LR = (u32)0x8119D98 | 1u; CALL_LEAF(sprite_noShadow, 0x8119D98); SYNC_CHECK(0x8119D98, R2, R4, R5); lr = LR; RET_ASSERT(0x8119D98); }
    /* 08119D98: ldr r0, byte_8119DC8 // =0x0 */
    r0 = 0;
    /* 08119D9A: bl object_writeSubstructField30_8002FEC */
    { R0 = r0; SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119D9E | 1u; CALL_LEAF(object_writeSubstructField30_8002FEC, 0x8119D9E); SYNC_CHECK(0x8119D9E, R1, R2, R4, R5); lr = LR; RET_ASSERT(0x8119D9E); }
    /* 08119D9E: mov r0, #2 */
    r0 = 2;
    /* 08119DA0: bl sprite_setPriority_8002E14 */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x8119DA4 | 1u; CALL_LEAF(sprite_setPriority_8002E14, 0x8119DA4); SYNC_CHECK(0x8119DA4, R4, R5); r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x8119DA4); }
    /* 08119DA4: ldr r0, dword_8119DBC // =0x20 */
    r0 = 0x20;
    /* 08119DA6: bl slotList_storeHalfwordAndClearField_800306C */
    { R0 = r0; SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119DAA | 1u; CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x8119DAA); SYNC_CHECK(0x8119DAA, R1, R2, R4, R5); lr = LR; RET_ASSERT(0x8119DAA); }
    /* 08119DAA: mov r0, #3 */
    r0 = 3;
    /* 08119DAC: bl sprite_setSubRecordFieldA_8003060 */
    { R0 = r0; SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x8119DB0 | 1u; CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x8119DB0); SYNC_CHECK(0x8119DB0, R1, R2, R4, R5); lr = LR; RET_ASSERT(0x8119DB0); }
    /* 08119DB0: mov r0, #4 */
    r0 = 4;
    /* 08119DB2: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 08119DB4: bl ow_updateEventObjectSprite */
    {  SYNC_SNAP(R4, R5) LR = (u32)0x8119DB8 | 1u; CALL_LEAF(ow_updateEventObjectSprite, 0x8119DB8); SYNC_CHECK(0x8119DB8, R4, R5); r0 = R0; r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x8119DB8); }
    /* 08119DB8: pop {pc} */
    { u32 a = SP;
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
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08119DE8:;
    /* 08119DE8: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 08119DEA: mov r0, #0 */
    r0 = 0;
    /* 08119DEC: bl getStructFrom2008450 */
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119DF0 | 1u; CALL_LEAF(getStructFrom2008450, 0x8119DF0); SYNC_CHECK(0x8119DF0, R4, R5, R6, R7); r1 = R1; lr = LR; RET_ASSERT(0x8119DF0); }
    /* 08119DF0: mov r6, r1 */
    r6 = r1;
    /* 08119DF2: add r1, #0x20 */
    r1 = r1 + 0x20;
    /* 08119DF4: ldrh r0, [r1,#0xc] */
    r0 = LD16(r1 + 0xC);
    /* 08119DF6: ldrh r1, [r1,#0xe] */
    r1 = LD16(r1 + 0xE);
    /* 08119DF8: bl sprite_setCoordinates */
    { R0 = r0; R1 = r1; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119DFC | 1u; CALL_LEAF(sprite_setCoordinates, 0x8119DFC); SYNC_CHECK(0x8119DFC, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x8119DFC); }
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
    { R0 = r0; R1 = r1; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E0A | 1u; CALL_DIRECT(TestEventFlagFromImmediate); SYNC_CHECK(0x8119E0A, R4, R5, R6, R7); lr = LR; nz = cpu.nz; RET_ASSERT(0x8119E0A); }
    /* 08119E0A: bne loc_8119E1A */
    if (COND_NE) goto L_08119E1A;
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
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E22 | 1u; CALL_LEAF(sprite_getMosaicScalingParameters, 0x8119E22); SYNC_CHECK(0x8119E22, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x8119E22); }
    /* 08119E22: bl sprite_setAlpha */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E26 | 1u; CALL_LEAF(sprite_setAlpha, 0x8119E26); SYNC_CHECK(0x8119E26, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x8119E26); }
    /* 08119E26: mov r0, r6 */
    r0 = r6;
    /* 08119E28: bl obj_getSpriteFlag10AndRenderInfoHigh_8002F3E */
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E2C | 1u; CALL_LEAF(obj_getSpriteFlag10AndRenderInfoHigh_8002F3E, 0x8119E2C); SYNC_CHECK(0x8119E2C, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x8119E2C); }
    /* 08119E2C: bl loc_8002F02 */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8119E30 | 1u; CALL_DIRECT(loc_8002F02); SYNC_CHECK(0x8119E30, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x8119E30); }
    /* 08119E30: bl sprite_update */
    { R4 = r4; SYNC_SNAP(R5, R6, R7) LR = (u32)0x8119E34 | 1u; CALL_LEAF(sprite_update, 0x8119E34); SYNC_CHECK(0x8119E34, R5, R6, R7); r0 = R0; r1 = R1; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x8119E34); }
    /* 08119E34: pop {r4-r7,pc} */
    { u32 a = SP;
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
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_08119E38:;
    /* 08119E38: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08119E3A: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {   LR = (u32)0x8119E3E | 1u; CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x8119E3E);  lr = LR; RET_ASSERT(0x8119E3E); }
    /* 08119E3E: pop {pc} */
    { u32 a = SP;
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
/* Calls a handler through its code address from the jump table.
 * register form: the target is a guest code address, reached with mov lr, pc; bx rN. */
static u32 call_state_handler_entity_RunStateHandler_8119E40(u32 handler, u32 state_index) {
    R0 = handler;
    R1 = state_index;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Byte at +8 of the entity selects a handler. The index is a byte offset into
 * the table of code pointers at A_off_8119E54 (not scaled by 4). */
#define oEntity_StateIndex 8

static void entity_run_state_handler(S2008450 *entity) {
    u32 state_index = entity->CurState;
    u32 handler = off_8119E54[state_index / sizeof(*off_8119E54)];
    call_state_handler_entity_RunStateHandler_8119E40(handler, state_index);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearVramTileBlocks_8119F88 has no typed C interface yet */
static inline void call_sub_8119F88_sub_8119E60(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearVramTileBlocks_8119F88);
}

typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_sub_8119E60;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_sub_8119E60 call_initGuiSprite_8002770_sub_8119E60(u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_sub_8119E60){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_8119E60(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_8119E60;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_8119E60 call_sprite_loadAnimationData_sub_8119E60(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_8119E60){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_sub_8119E60;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_sub_8119E60 call_sprite_noShadow_sub_8119E60(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_sub_8119E60){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_8119E60(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_sub_8119E60;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_8119E60 call_sprite_setPriority_8002E14_sub_8119E60(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_8119E60){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_8119E60(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_8119E60;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_8119E60 call_sprite_setSubEntryPaletteBank_800304A_sub_8119E60(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_8119E60){ R2 };
}

typedef struct { u32 r3; bool v; } call_sprite_setSubRecordFieldA_8003060_result;
/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline call_sprite_setSubRecordFieldA_8003060_result call_sprite_setSubRecordFieldA_8003060_sub_8119E60(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
    return (call_sprite_setSubRecordFieldA_8003060_result){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5, r10, r11; } call_object_runTypeUpdateThenSpriteUpdate_811A0A4_result;
/* register form: generated wrapper: object_runTypeUpdateThenSpriteUpdate_811A0A4 has no typed C interface yet */
static inline call_object_runTypeUpdateThenSpriteUpdate_811A0A4_result call_object_runTypeUpdateThenSpriteUpdate_811A0A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_runTypeUpdateThenSpriteUpdate_811A0A4);
    return (call_object_runTypeUpdateThenSpriteUpdate_811A0A4_result){ R2, R3, R5, R10, R11 };
}

/* Sets up one battle object's sprite from its variant (+4) and layout (+5) bytes.
 * Variant 0 also runs object_clearVramTileBlocks_8119F88 first. The object's type update runs last, and
 * r2 r3 r5 r10 r11 are left as that callee leaves them. */
static void setup_object_sprite_sub_8119E60(S2008450 *obj) {
    u32 variant = obj->Param1;
    u32 layout = obj->Param2;
    u32 state;
    u32 spriteId;
    u32 animId;
    u32 bankTable;
    u32 slotValue;

    /* Byte +0 is the object state: 0x23 for variant 1, else 0x83. */
    if (variant == 1)
        state = 0x23;
    else
        state = 0x83;
    obj->Flags = state;

    if (variant == 0)
        call_sub_8119F88_sub_8119E60((u32)(uintptr_t)obj);

    /* Base sprite and its initial position/gfx setup. */
    spriteId = dword_8119FC8[variant];
    bankTable = off_8119FF8[layout][variant];
    call_initGuiSprite_8002770_sub_8119E60(spriteId, bankTable, obj);

    animId = dword_811A01C[variant];
    call_sprite_setAnimation_sub_8119E60(animId, (u32)(uintptr_t)obj);
    call_sprite_loadAnimationData_sub_8119E60((u32)(uintptr_t)obj);
    call_sprite_noShadow_sub_8119E60((u32)(uintptr_t)obj);
    call_sprite_setPalette_sub_8119E60(0, (u32)(uintptr_t)obj);

    /* Priority, slot list entry, and palette settings from the layout tables. */
    call_sprite_setPriority_8002E14_sub_8119E60(dword_811A024[layout * 4], obj);

    slotValue = LD32(off_8119FD0[layout] + variant * 4);
    call_slotList_storeHalfwordAndClearField_800306C_sub_8119E60(slotValue, obj);

    call_sprite_setSubEntryPaletteBank_800304A_sub_8119E60(
        off_811A010[layout][variant], (u32)(uintptr_t)obj);

    call_sprite_setSubRecordFieldA_8003060_sub_8119E60(
        off_811A02C[layout][variant], (u32)(uintptr_t)obj);

    /* Reset the object's runtime fields. */
    obj->CurState = 4;
    ST16((u32)(uintptr_t)obj + 0x10, 0xFF);
    obj->AnimationLoaded = 0xFF;
    obj->Radius = 0xFF;

    call_object_runTypeUpdateThenSpriteUpdate_811A0A4((u32)(uintptr_t)obj);
}

/* entity_initSpriteForState_8119E60(r5 = object) -> r2 r3 r5 r10 r11 (left by the final callee) */
Next entity_initSpriteForState_8119E60(void) {
    setup_object_sprite_sub_8119E60(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── menu_drawChipDescription ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MenuTableEntry read_state_table_entry(void);
typedef struct { u32 second_byte; u32 third_byte; } call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription;
/* generated wrapper: menu_getTableEntryForStateIndex_811A268 calls its typed function read_state_table_entry directly (C values, no guest registers) */
static inline call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription call_menu_getTableEntryForStateIndex_811A268_menu_drawChipDescription(void) {
    MenuTableEntry result = read_state_table_entry();
    return (call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription){ result.second_byte, result.third_byte };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_draw_chip_description_chipData *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_draw_chip_description_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* register form: generated wrapper: object_clearVramTileBlocks_8119F88 has no typed C interface yet */
static inline void call_sub_8119F88(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearVramTileBlocks_8119F88);
}

typedef struct { u32 r2, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_menu_drawChipDescription;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_menu_drawChipDescription call_renderTextGfx_8045F8C_menu_drawChipDescription(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_menu_drawChipDescription){ R2, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 r4;
    S2008450 *r5;
    u32 r6;
    u32 r7;
    u32 r10;
    u32 r11;
} ChipDescRegs;

/* Draw the chip description in the chip-info menu.
 * Falls back to object_clearVramTileBlocks_8119F88 (the "no chip" case) when there is no chip,
 * the table entry rejects it, or the chip has no description pointer.
 * r10/r11 come from the last text render and stay unchanged otherwise.
 * r4-r7 are passed through unchanged: the original saves and restores them,
 * but the call wrappers load them as arguments, so the adapter writes them back. */
static ChipDescRegs draw_chip_description(u32 r4, S2008450 *menu, u32 r6, u32 r7, u32 r10, u32 r11) {
    ChipDescRegs out;
    u32 chipId, slot; Rec_draw_chip_description_chipData *chipData; u32 tileBase, textScript;
    bool showEmpty = false;

    out.r4 = r4;
    out.r5 = menu;
    out.r6 = r6;
    out.r7 = r7;
    out.r10 = r10;
    out.r11 = r11;

    chipId = menu->ChipIndex;
    if (chipId == 0) {
        showEmpty = true;
    } else {
        call_menu_getTableEntryForStateIndex_811A268_result_menu_drawChipDescription entry =
            call_menu_getTableEntryForStateIndex_811A268_menu_drawChipDescription();
        if (entry.third_byte == 0 && entry.second_byte != 0) {
            showEmpty = true;
        } else {
            chipData = call_getChip8021DA8(chipId);
            if (chipData->unk_24 == 0)
                showEmpty = true;
        }
    }

    if (showEmpty) {
        call_sub_8119F88((u32)(uintptr_t)menu);
        return out;
    }

    slot = (u32)menu->Param2 << 2;

    /* Clear the chip description tile area */
    {
        u32 offset = (chipId - 0x140) * 5 + (u32)menu->Animation;
        u32 dest = off_8119FF0[slot / sizeof(*off_8119FF0)];
        tileBase = (LD32(off_8119FD0[slot / sizeof(*off_8119FD0)]) << 5) + A_vObjectTiles;
        call_renderTextGfx_8045F8C_menu_drawChipDescription(A_chipDescClearTileBuffer, offset, dest, tileBase,
                                   9, 5, A_dword_86B7AE0, 0);
    }

    /* Render the description text */
    textScript = (chipId > 0xFF) ? A_TextScriptChipDesc1
                                      : A_TextScriptChipDescriptions0;
    {
        u32 dest = off_8119FE8[slot / sizeof(*off_8119FE8)];
        tileBase = (LD32(off_8119FD0[slot / sizeof(*off_8119FD0)] + 8) << 5) + A_vObjectTiles;
        call_renderTextGfx_8045F8C_result_menu_drawChipDescription res =
            call_renderTextGfx_8045F8C_menu_drawChipDescription(textScript, chipId & 0xFF, dest, tileBase,
                                       9, 4, A_textFontGlyphTiles_86A5D60, 0);
        out.r10 = res.r10;
        out.r11 = res.r11;
    }
    return out;
}

/* menu_drawChipDescription(r5 = menu struct, r10) -> r5, r10, r11; r4-r7 preserved */
Next menu_drawChipDescription(void) {
    ChipDescRegs res = draw_chip_description(R4, G(S2008450, R5), R6, R7, R10, R11);
    R4 = res.r4;
    R5 = (u32)(uintptr_t)res.r5;
    R6 = res.r6;
    R7 = res.r7;
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── object_clearVramTileBlocks_8119F88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_sub_8119F88(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* Address of one VRAM tile block for this object. The object's byte at +5 selects
 * an entry in the table at off_8119FD0; the word at that entry's target + entry_offset
 * gives the block index, which is scaled by 32 bytes and offset from vObjectTiles. */
static u32 object_tile_address_sub_8119F88(S2008450 *object, u32 entry_offset) {
    u32 table_index = object->Param2 << 2;
    u32 table_entry = off_8119FD0[table_index / sizeof(*off_8119FD0)];
    u32 block_index = LD32(table_entry + entry_offset);
    return (block_index << 5) + A_vObjectTiles;
}

/* Zero the object's two tile blocks: 0xA00 bytes at the first block, then
 * 0x780 bytes at the second. The second address is read after the first clear.
 * The ZeroFill calls clobber r0, so the caller's r0 is passed in and returned
 * unchanged (the original saves and restores it with push/pop). */
static u32 clear_object_tiles(S2008450 *object, u32 saved_r0) {
    u32 first_block = object_tile_address_sub_8119F88(object, 0);
    call_ZeroFillByEightWords_sub_8119F88(first_block, 0xA00);

    u32 second_block = object_tile_address_sub_8119F88(object, 8);
    call_ZeroFillByEightWords_sub_8119F88(second_block, 0x780);

    return saved_r0;
}

/* object_clearVramTileBlocks_8119F88(r5 = object, r0 preserved) -> no results */
Next object_clearVramTileBlocks_8119F88(void) {
    R0 = clear_object_tiles(G(S2008450, R5), R0);
    RETURN_TO_CALLER();
}

/* ── object_runTypeUpdateThenSpriteUpdate_811A0A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_object_runTypeUpdateThenSpriteUpdate_811A0A4;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_runTypeUpdateThenSpriteUpdate_811A0A4 call_sprite_update_object_runTypeUpdateThenSpriteUpdate_811A0A4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_runTypeUpdateThenSpriteUpdate_811A0A4){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte at +4 of the object selects one of four update handlers in the table at off_811A0BC.
 * Entry 0 and entry 3 are the same handler. */
#define OBJECT_TYPE_OFFSET 4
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
static void object_run_type_update_then_sprite(S2008450 *object) {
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
    case 0:  GUEST_CALL(stateObj_cachePendingStateIfChanged_811A0F4);                              break;
    case 4:  GUEST_CALL(battle_initScalableSpriteObject_811A11C);   break;
    case 8:  GUEST_CALL(npc_ClearBusyFlagAndResetState_811A138);    break;
    case 12: GUEST_CALL(stateObj_advanceToState0x10_811A148);       break;
    case 16: GUEST_CALL(sprite_scaleShrinkStep_811A160);            break;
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
    u8  pending_b  = obj->unk_0C;
    u16 pending_id = obj->unk_18;
    u16 cached_id  = obj->unk_1A;

    if (pending_id == cached_id &&
        pending_hw == obj->unk_10 &&
        pending_b == obj->unk_0D)
        return;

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { ObjectHeader *r5; u32 r7; } call_sprite_makeScalable_result;
/* register form: generated wrapper: sprite_makeScalable has no typed C interface yet */
static inline call_sprite_makeScalable_result call_sprite_makeScalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeScalable);
    return (call_sprite_makeScalable_result){ G(ObjectHeader, R5), R7 };
}

typedef struct { u32 r1, r2, r3, r4; ObjectHeader *r5; u32 r6, r7; } call_sprite_setScaleParameters_result;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result call_sprite_setScaleParameters(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result){ R1, R2, R3, R4, G(ObjectHeader, R5), R6, R7 };
}

/* Set up a battle object's scalable sprite: store 0x90 at +0x12, make the sprite
 * scalable, set its scale parameters (0x40 at 0x90 scale in the original call),
 * then store 8 at +9. Returns the object pointer in r5. */
static S2008450 *battle_initScalableSpriteObject(S2008450 *object) {
    object->Scale = 0x90;
    object = (S2008450 *)call_sprite_makeScalable((u32)(uintptr_t)object).r5;
    object = (S2008450 *)call_sprite_setScaleParameters(0, 0x90, 0x40, (u32)(uintptr_t)object).r5;
    object->CurAction = 8;
    return object;
}

/* battle_initScalableSpriteObject_811A11C(r5 = object) -> r5 */
Next battle_initScalableSpriteObject_811A11C(void) {
    R5 = (u32)(uintptr_t)battle_initScalableSpriteObject(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── npc_ClearBusyFlagAndResetState_811A138 ── */
/* Busy flag in the NPC object's flags byte (bit 1). */
#define NPC_FLAG_BUSY         0x02
#define NPC_STATE_RESET       0x0C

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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { S2008450 *r5; u32 r10, r11; } call_menu_drawChipDescription_result;
/* register form: generated wrapper: menu_drawChipDescription has no typed C interface yet */
static inline call_menu_drawChipDescription_result call_menu_drawChipDescription(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_drawChipDescription);
    return (call_menu_drawChipDescription_result){ G(S2008450, R5), R10, R11 };
}

typedef struct { ObjectHeader *r5; } call_sprite_scaleShrinkStep_811A160_result;
/* register form: generated wrapper: sprite_scaleShrinkStep_811A160 has no typed C interface yet */
static inline call_sprite_scaleShrinkStep_811A160_result call_sprite_scaleShrinkStep_811A160(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_scaleShrinkStep_811A160);
    return (call_sprite_scaleShrinkStep_811A160_result){ G(ObjectHeader, R5) };
}

/* Results of stateObj_advanceToState0x10: the object pointer and the two registers
 * the menu draw call may change. */
typedef struct {
    ObjectHeader *r5;
    u32 r10;
    u32 r11;
} StateAdvanceResult;

/* Advance the state object to state 0x10. If its byte at +4 is zero, first draw the
 * chip description. Then set the state byte at +9 to 0x10 and run the scale/shrink step. */
static StateAdvanceResult stateObj_advanceToState0x10(S2008450 *obj, u32 r10, u32 r11) {
    StateAdvanceResult out;
    out.r10 = r10;
    out.r11 = r11;

    if (obj->Param1 == 0) {
        call_menu_drawChipDescription_result desc = call_menu_drawChipDescription((u32)(uintptr_t)obj);
        obj = desc.r5;
        out.r10 = desc.r10;
        out.r11 = desc.r11;
    }

    obj->CurAction = 0x10;
    out.r5 = call_sprite_scaleShrinkStep_811A160(obj).r5;
    return out;
}

/* stateObj_advanceToState0x10_811A148: r5 = state object, r10/r11 passed through. */
Next stateObj_advanceToState0x10_811A148(void) {
    StateAdvanceResult res = stateObj_advanceToState0x10(G(S2008450, R5), R10, R11);
    R5 = (u32)(uintptr_t)res.r5;
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── sprite_scaleShrinkStep_811A160 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sprite_makeUnscalable_result;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result call_sprite_makeUnscalable(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sprite_setScaleParameters_result_sprite_scaleShrinkStep_811A160;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result_sprite_scaleShrinkStep_811A160 call_sprite_setScaleParameters_sprite_scaleShrinkStep_811A160(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result_sprite_scaleShrinkStep_811A160){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Shrink step of a sprite's scale-out animation. Sets the flag bit 0x02 in the
 * byte at +0, lowers the scale at +0x12 by 0x20 per step, and applies it while
 * it stays above 0x40. At 0x40 or below, it pins the scale at 0xC0, clears the
 * byte at +9, and makes the sprite unscalable. Returns the sprite pointer. */
static ObjectHeader *sprite_scaleShrinkStep(S2008450 *sprite) {
    u32 scale;

    sprite->Flags = sprite->Flags | 2;
    scale = (u32)sprite->Scale - 0x20;
    sprite->Scale = scale;

    if ((s32)scale > 0x40)
        return G(ObjectHeader, call_sprite_setScaleParameters_sprite_scaleShrinkStep_811A160(0, scale, 0x40, (u32)(uintptr_t)sprite).r5);

    sprite->Scale = 0xC0;
    sprite->CurAction = 0;
    return G(ObjectHeader, call_sprite_makeUnscalable((u32)(uintptr_t)sprite).r5);
}

/* sprite_scaleShrinkStep_811A160: r5 = sprite -> r5 */
Next sprite_scaleShrinkStep_811A160(void) {
    R5 = (u32)(uintptr_t)sprite_scaleShrinkStep(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_runUpdateDispatch_811A190 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { ObjectHeader *r5; } call_object_updateSpriteUnk0x2cFromMenuState_811A29C_result;
/* register form: generated wrapper: object_updateSpriteUnk0x2cFromMenuState_811A29C has no typed C interface yet */
static inline call_object_updateSpriteUnk0x2cFromMenuState_811A29C_result call_object_updateSpriteUnk0x2cFromMenuState_811A29C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpriteUnk0x2cFromMenuState_811A29C);
    return (call_object_updateSpriteUnk0x2cFromMenuState_811A29C_result){ G(ObjectHeader, R5) };
}

typedef struct { ObjectHeader *r5; } call_sub_811A2EC_result;
/* register form: generated wrapper: menu_setStateSpriteAttrField_811A2EC has no typed C interface yet */
static inline call_sub_811A2EC_result call_sub_811A2EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(menu_setStateSpriteAttrField_811A2EC);
    return (call_sub_811A2EC_result){ G(ObjectHeader, R5) };
}

/* object_runUpdateDispatch_811A190: 0811A190-0811A1B0 THUMB
 *
 * Runs the submenu update handler selected by the byte at obj+9 (an
 * index into the handler table at A_off_811A1AC, scaled by 1 as in the
 * original), then runs the sprite update and the follow-up update on the
 * same object. Returns the object pointer as the last callee left it.
 *
 * Register contract: inputs r5 lr; outputs r5 r10 r11; r10/r11 are left
 * as the callees leave them.
 */

/* Calls one handler through its code address with the object in r5.
 * Returns r5 as the handler left it (the handler may update the object).
 * register form: the handler's object pointer and its updated object
 * pointer both travel in r5, which no typed parameter can carry. */
static ObjectHeader *call_submenu_handler(u32 handler, u32 obj) {
    R5 = obj;
    GUEST_CALL_ADDR(handler);
    return G(ObjectHeader, R5);
}

static u32 object_runUpdateDispatch(S2008450 *obj) {
    /* The handler index is a byte at object offset 9, used as a raw
     * byte offset into the table (not scaled by 4). */
    u32 handler_index = obj->CurAction;
    u32 handler = off_811A1AC[handler_index / sizeof(*off_811A1AC)];

    obj = (S2008450 *)call_submenu_handler(handler, (u32)(uintptr_t)obj);
    obj = (S2008450 *)call_object_updateSpriteUnk0x2cFromMenuState_811A29C((u32)(uintptr_t)obj).r5;
    obj = (S2008450 *)call_sub_811A2EC((u32)(uintptr_t)obj).r5;
    return (u32)(uintptr_t)obj;
}

Next object_runUpdateDispatch_811A190(void) {
    R5 = object_runUpdateDispatch(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_updateChipPreviewSprite_811A1B0 ── */
#define oCursorByte         0x0C   /* u8  current cursor byte */
#define oCursorByteBak      0x0D   /* u8  backup cursor byte */
#define oChipIndex          0x0E   /* u16 selected chip id */
#define oChipIndexBak       0x10   /* u16 backup chip id */
#define oFlagsPtr           0x14   /* u32 ptr to gate-flags byte */
#define oChipData_Palette   0x07   /* u8  palette field inside ChipData */

/* register form: calls submenu_compareCursorBytes_811A24C outside this file,
 * which has no typed C interface yet. Z is set when the two byte sequences match. */
static bool cursor_bytes_match(void) {
    GUEST_CALL(submenu_compareCursorBytes_811A24C);
    return ZERO_FLAG();
}

/* register form: calls getChip8021DA8 outside this file, which has no typed C
 * interface yet. Preserves r4, r5, r6 across the call. */
static u32 get_chip_ptr(u32 chip_index) {
    R0 = chip_index;
    GUEST_CALL(getChip8021DA8);
    return R0;
}

/* register form: calls sprite_setPalette outside this file, which has no typed
 * C interface yet. Preserves r1, r4, r5, r6; clobbers r0, r2, r3, lr.
 * After the call cpu.nz/c/v hold the callee's flags. */
static u32 sprite_set_palette(u32 palette) {
    R0 = palette;
    GUEST_CALL(sprite_setPalette);
    return R0;
}

/* Result struct for the chip-preview handler. */
struct ChipPreviewResult {
    u32 r0;
    u32 r1;
    u32 r4;
    u32 r6;
    u32 nz_val;   /* passed to SET_FLAGS_NZ in the adapter */
};

/*
 * One per-line chip-preview routine.
 *
 * If the two cursor byte sequences match AND gate-bit-1 of the flags byte
 * is set, we bail early: r0/r1 hold the loaded values, r4/r6 pass through
 * from the callee, and the adapter sets N,Z from the TST result (C,V
 * stay from submenu_compareCursorBytes).
 *
 * Otherwise we load the selected chip index and cursor byte, look up the
 * chip's palette, remap it through the ROM constant table at
 * byte_811A1E0, call sprite_setPalette, and save the current selection
 * as the new backup.
 */
static struct ChipPreviewResult chip_preview(Rec_chip_preview_menu *menu, u32 r4_in, u32 r6_in) {
    struct ChipPreviewResult res;
    res.r4 = r4_in;
    res.r6 = r6_in;

    if (cursor_bytes_match()) {
        u32 flags_byte = *menu->unk_14;
        u32 tst = flags_byte & 2;
        if (tst != 0) {
            /* Gate bit set – skip preview, return early. */
            res.r0  = flags_byte;
            res.r1  = 2;
            res.nz_val = tst;
            return res;
        }
    }

    /* Normal preview path. */
    u16 chip_idx = menu->unk_0E;
    u8  cur_byte = menu->unk_0C;
    res.r4 = chip_idx;
    res.r6 = cur_byte;

    u32 chip_ptr = get_chip_ptr(chip_idx);
    u8  raw_pal  = LD8(chip_ptr + oChipData_Palette);
    u8  mapped   = byte_811A1E0[raw_pal];

    /* Load remap table address into r1 (preserved by sprite_setPalette). */
    res.r1 = A_byte_811A1E0;

    u32 r0 = sprite_set_palette(mapped);
    res.r0     = r0;
    res.nz_val = r0;   /* sprite_setPalette flags approximate sign/zero of r0 */

    /* Stash current values so the next comparison detects changes. */
    menu->unk_10 = chip_idx;
    menu->unk_0D = cur_byte;

    return res;
}

/* submenu_updateChipPreviewSprite_811A1B0(r5 = cursor-line struct ptr, lr = return addr)
 * outputs: nz c v r0 r1 r2 r3 r4 r6 lr
 * r2, r3, lr are only ever left behind by callees (GUEST_CALLs);
 * the adapter writes only what chip_preview computes. */
Next submenu_updateChipPreviewSprite_811A1B0(void) {
    struct ChipPreviewResult res = chip_preview(G(Rec_chip_preview_menu, R5), R4, R6);
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R6 = res.r6;
    SET_FLAGS_NZ(res.nz_val);
    RETURN_TO_CALLER();
}

/* ── sub_811A1E8 ── */
/* sub_811A1E8: "push {lr}; pop {pc}" is a bare return to the caller.
 * Nothing is computed and no register is written, so the typed part is empty. */
static void return_to_caller_only(void) {
}

/* Thin adapter: the original only returns, leaving every register as it was. */
Next sub_811A1E8(void) {
    return_to_caller_only();
    RETURN_TO_CALLER();
}

/* ── sprite_resetScaleToUnscalable_811A1EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_resetScaleToUnscalable_811A1EC(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Clear the sprite's scale counter and make it unscalable. Pure pass-through:
 * the callee's results (r0-r7 and flags) are left in place for the caller. */
static void reset_scale_to_unscalable(S2008450 *sprite) {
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
typedef struct { Rec_set_slot_fields_from_start_to_3_entry *address; bool z; } call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4 call_getStructFrom2008450_setSlotFieldsFromStartTo3_811A1F4(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4){ G(Rec_set_slot_fields_from_start_to_3_entry, result.address), result.flagByte == 0 };
}

/* Writes three fields into each entry of the slot table from start_index up to 3.
 * Entries that getStructFrom2008450 does not find (Z set) are skipped.
 * The loop body runs at least once, even when start_index is already 4 or more. */
static void set_slot_fields_from_start_to_3(u16 slot_id, u8 slot_kind, s32 start_index, u16 slot_flag) {
    s32 index = start_index;
    do {
        call_getStructFrom2008450_result_setSlotFieldsFromStartTo3_811A1F4 found = call_getStructFrom2008450_setSlotFieldsFromStartTo3_811A1F4(index);
        if (!found.z) {
            Rec_set_slot_fields_from_start_to_3_entry *entry = found.address;
            entry->unk_0E = slot_id;
            entry->unk_0C = slot_kind;
            entry->unk_18 = slot_flag;
        }
        index++;
    } while (index < 4);
}

/* setSlotFieldsFromStartTo3_811A1F4(r0 = slot_id, r1 = slot_kind, r2 = start_index, r3 = slot_flag) */
Next setSlotFieldsFromStartTo3_811A1F4(void) {
    set_slot_fields_from_start_to_3((u16)R0, (u8)R1, (s32)R2, (u16)R3);
    RETURN_TO_CALLER();
}

/* ── sprite_moveSlotGroupXY_811A220 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { u32 entry; bool z; } call_getStructFrom2008450_result_sprite_moveSlotGroupXY_811A220;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_moveSlotGroupXY_811A220 call_getStructFrom2008450_sprite_moveSlotGroupXY_811A220(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_moveSlotGroupXY_811A220){ result.address, result.flagByte == 0 };
}

typedef struct { u32 result; } call_sprite_setCoordinates_result_sprite_moveSlotGroupXY_811A220;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_sprite_moveSlotGroupXY_811A220 call_sprite_setCoordinates_sprite_moveSlotGroupXY_811A220(u32 x, u32 y, u32 slot_entry) {
    R0 = x;
    R1 = y;
    R5 = slot_entry;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_sprite_moveSlotGroupXY_811A220){ R3 };
}

/* Number of consecutive sprite slots in one group. */
#define SPRITE_GROUP_SLOT_COUNT 4

/* Move every live slot in a group of SPRITE_GROUP_SLOT_COUNT slots, starting at
 * first_slot, to (x, y). Slots that getStructFrom2008450 reports as empty (Z set)
 * are skipped. The slot loop's inputs are plain parameters, so no spill is needed. */
static void move_slot_group_xy(u32 x, u32 y, u32 first_slot) {
    s32 slot = first_slot;
    s32 end = (s32)first_slot + SPRITE_GROUP_SLOT_COUNT;

    do {
        call_getStructFrom2008450_result_sprite_moveSlotGroupXY_811A220 found = call_getStructFrom2008450_sprite_moveSlotGroupXY_811A220(slot);
        if (!found.z) {
            call_sprite_setCoordinates_sprite_moveSlotGroupXY_811A220(x, y, found.entry);
        }
        slot++;
    } while (slot < end);
}

/* sprite_moveSlotGroupXY_811A220(x, y, first slot); the callees leave the second result unused.
 * The callees overwrite the object pointer register, so its entry value is saved here
 * and restored before returning, as the original's pop does. */
Next sprite_moveSlotGroupXY_811A220(void) {
    u32 saved_object_ptr = R5;
    move_slot_group_xy(R0, R1, R2);
    R5 = saved_object_ptr;
    RETURN_TO_CALLER();
}

/* ── submenu_compareCursorBytes_811A24C ── */
enum {
    CURSOR_COMPARE_SKIP_FIRST = 2,
    CURSOR_COMPARE_SKIP_LAST = 3
};

typedef struct {
    u32 paletteStep;
    u32 frameCounter;
} CursorCompare;

/* The two skip states leave the cursor comparison equal. */
static CursorCompare compare_cursor_bytes(S2008450 *cursorBlock) {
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
 * The entry is at dword_201FC20 + ((a + b) << 2), where a = halfword at +0x40 and
 * b = halfword at +0x3C of the menu block. The block is sSubmenu when the byte at sSubmenu
 * is 8, otherwise unk_2037780.
 * Returns r0 = halfword at entry+0, r1 = byte at entry+2, r2 = byte at entry+3.
 * r3, nz, c and v are clobbers. r5 and r4-r7 are restored by the original, so they are untouched. */


/* The menu block that holds the state index: sSubmenu in state 8, else unk_2037780. */
static u32 state_table_block(void) {
    if (sSubmenu.idx_00 == 8)
        return A_sSubmenu;
    return A_unk_2037780;
}

MenuTableEntry read_state_table_entry(void) {
    Rec_read_state_table_entry_block *block = G(Rec_read_state_table_entry_block, state_table_block());
    u32 index = (u32)block->unk_40 + (u32)block->unk_3C;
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
/* register form: calls sprite_getUnk0x2c outside this file, which has no typed C interface yet */
static u32 sprite_get_unk2c(void) {
    GUEST_CALL(sprite_getUnk0x2c);
    return R0;
}

/* register form: calls sprite_setUnk0x2c outside this file, which has no typed C interface yet */
static void sprite_set_unk2c(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setUnk0x2c);
}

/* register form: calls menu_getTableEntryForStateIndex_811A268 outside this file,
 * which has no typed C interface yet (returns three values in r0/r1/r2) */
static void menu_get_table_entry(u32 *out_r0, u32 *out_r1, u32 *out_r2) {
    GUEST_CALL(menu_getTableEntryForStateIndex_811A268);
    *out_r0 = R0;
    *out_r1 = R1;
    *out_r2 = R2;
}

/* Tweaks a sprite's unk0x2c based on a menu-state table entry.
 *
 * Active path (taken when r0 != 0 AND (r2 != 0 OR r1 == 0)):
 *   OR in 0x7E, then clear the bit at position (6 - state_byte) of that low byte.
 * Inactive path: clear the 0x7E bits and OR in 0x3E.
 *
 * Inputs/Outputs from the original register contract are r4-r7/lr, preserved across. */
static u32 apply_sprite_tweak(void) {
    u32 r0, r1, r2;

    menu_get_table_entry(&r0, &r1, &r2);

    /* Original: tst r0,r0 (beq CA); tst r2,r2 (bne AE); tst r1,r1 (bne CA); -> AE
     * Active (AE) iff r0 != 0 AND (r2 != 0 OR r1 == 0). */
    if (r0 != 0 && (r2 != 0 || r1 == 0)) {
        u32 state_byte = byte_8124B1C[(r0 - 0x140)];
        /* ARM `lsr r2, r4` with r4 as a 32-bit register: shift by >= 32 yields 0. */
        u32 mask = (state_byte < 32) ? (0x40u >> state_byte) : 0;
        u32 unk2c = sprite_get_unk2c() | 0x7E;
        sprite_set_unk2c(unk2c & ~mask);
    } else {
        sprite_set_unk2c((sprite_get_unk2c() & ~0x7E) | 0x3E);
    }
    return 0;
}

Next object_updateSpriteUnk0x2cFromMenuState_811A29C(void) {
    apply_sprite_tweak();
    RETURN_TO_CALLER();
}

/* ── menu_setStateSpriteAttrField_811A2EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MenuTableEntry read_state_table_entry(void);
typedef struct { u32 first_half; u32 second_byte; u32 third_byte; } call_menu_getTableEntryForStateIndex_811A268_result;
/* generated wrapper: menu_getTableEntryForStateIndex_811A268 calls its typed function read_state_table_entry directly (C values, no guest registers) */
static inline call_menu_getTableEntryForStateIndex_811A268_result call_menu_getTableEntryForStateIndex_811A268(void) {
    MenuTableEntry result = read_state_table_entry();
    return (call_menu_getTableEntryForStateIndex_811A268_result){ result.first_half, result.second_byte, result.third_byte };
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
static ObjectHeader *update_sprite_state_bits(ObjectHeader *sprite) {
    call_menu_getTableEntryForStateIndex_811A268_result menu =
        call_menu_getTableEntryForStateIndex_811A268();
    u32 script_param;

    if (menu.first_half != 0 && (menu.third_byte != 0 || menu.second_byte == 0)) {
        /* Only the low byte of the shift count is used. */
        u32 shift = (menu.third_byte + 1) & 0xFF;
        u32 selected_bit = shift < SPRITE_SCRIPT_PARAM_BITS
            ? SPRITE_STATE_TOP_BIT >> shift
            : 0;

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
#define SAVE do { R0 = r0; R1 = r1; LR = lr; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811A338:;
    /* 0811A338: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { u32 x_ = r0; R0 = r0; R1 = r1; LR = lr;  GuestFn f_ = dispatch_fast(x_); if (f_) CALL_DIRECT(f_); else dispatch(x_);  r0 = R0; r1 = R1; r5 = R5; lr = LR; if (__builtin_expect(cpu.ret != (u32)0x811A344, 0)) {  RET_MISMATCH(0x811A344); } }
    /* 0811A344: pop {pc} */
    { u32 a = SP;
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
static u32 sprite_dispatchGuiStateHandler_811A338_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                                                        u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c,
                                                        u32 flag_v) {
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
    R0 = sprite_dispatchGuiStateHandler_811A338_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c,
                                                      cpu.v);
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
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
L_0811A358:;
    /* 0811A358: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811A35A: mov r0, #4 */
    r0 = 4;
    /* 0811A35C: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811A35E: bl initGuiSprite_subEntry */
    {  SYNC_SNAP(R5) LR = (u32)0x811A362 | 1u; CALL_LEAF(initGuiSprite_subEntry, 0x811A362); SYNC_CHECK(0x811A362, R5); lr = LR; RET_ASSERT(0x811A362); }
    /* 0811A362: mov r0, #0 */
    r0 = 0;
    /* 0811A364: strb r0, [r5,#0xc] */
    ST8(r5 + 0xC, r0);
    /* 0811A366: strb r0, [r5,#0xd] */
    ST8(r5 + 0xD, r0);
    /* 0811A368: bl sprite_cyclePaletteAnim */
    {  SYNC_SNAP(R5) LR = (u32)0x811A36C | 1u; CALL_LEAF(sprite_cyclePaletteAnim, 0x811A36C); SYNC_CHECK(0x811A36C, R5); r0 = R0; lr = LR; RET_ASSERT(0x811A36C); }
    /* 0811A36C: pop {pc} */
    { u32 a = SP;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sprite_cyclePaletteAnim(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_cyclePaletteAnim;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_cyclePaletteAnim call_sprite_update_sprite_cyclePaletteAnim(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_cyclePaletteAnim){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sprite palette cycle animation. The frame counter at +0xC counts 0..4. When it
 * wraps, the palette step at +0xD advances through 0..2 and that palette is applied.
 * The sprite is then updated on every call.
 * Inputs: r5 = sprite object. Preserves r4 and r5. */
#define SPRITE_ANIM_FRAME_OFS    0xC
#define SPRITE_ANIM_PALETTE_OFS  0xD
#define ANIM_FRAMES_PER_STEP     5
#define ANIM_PALETTE_COUNT       3

static void sprite_advancePaletteAnim(S2008450 *sprite) {
    /* Step the frame counter. The comparison uses the unwrapped value, as the original does. */
    u32 frame = (u32)sprite->Animation + 1;
    sprite->Animation = frame;

    if ((s32)frame >= ANIM_FRAMES_PER_STEP) {
        /* Frame wrapped: restart the counter and move to the next palette step. */
        sprite->Animation = 0;

        u32 paletteStep = (u32)sprite->AnimationLoaded + 1;
        if ((s32)paletteStep >= ANIM_PALETTE_COUNT)
            paletteStep = 0;
        sprite->AnimationLoaded = paletteStep;

        /* Look up the palette ID for this step and apply it. */
        u32 palette = dword_811A3A0[paletteStep];
        call_sprite_setPalette_sprite_cyclePaletteAnim(palette, (u32)(uintptr_t)sprite);
    }

    call_sprite_update_sprite_cyclePaletteAnim(sprite);
}

/* sprite_cyclePaletteAnim: r5 = sprite. Returns through the caller's lr. */
Next sprite_cyclePaletteAnim(void) {
    sprite_advancePaletteAnim(G(S2008450, R5));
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
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0811A3A4:;
    /* 0811A3A4: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811A3A6: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {   LR = (u32)0x811A3AA | 1u; CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811A3AA);  lr = LR; RET_ASSERT(0x811A3AA); }
    /* 0811A3AA: pop {pc} */
    { u32 a = SP;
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
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R5 = r5; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR;
    /* 0811A3AC: push {r4,r5,lr} */
    { u32 a = SP - 12; SP = a;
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
    { R0 = r0; R1 = r1; SYNC_SNAP(R4, R5) LR = (u32)0x811A3BA | 1u; CALL_LEAF(initGuiSprite_8002770, 0x811A3BA); SYNC_CHECK(0x811A3BA, R4, R5); lr = LR; RET_ASSERT(0x811A3BA); }
    /* 0811A3BA: mov r0, #0 */
    r0 = 0;
    /* 0811A3BC: bl sprite_setAnimation // (u8 a1) -> void */
    { R0 = r0; SYNC_SNAP(R1, R4, R5) LR = (u32)0x811A3C0 | 1u; CALL_LEAF(sprite_setAnimation, 0x811A3C0); SYNC_CHECK(0x811A3C0, R1, R4, R5); lr = LR; RET_ASSERT(0x811A3C0); }
    /* 0811A3C0: bl sprite_loadAnimationData // () -> void */
    {  SYNC_SNAP(R4, R5) LR = (u32)0x811A3C4 | 1u; CALL_LEAF(sprite_loadAnimationData, 0x811A3C4); SYNC_CHECK(0x811A3C4, R4, R5); lr = LR; RET_ASSERT(0x811A3C4); }
    /* 0811A3C4: bl sprite_noShadow // () -> void */
    {  SYNC_SNAP(R4, R5) LR = (u32)0x811A3C8 | 1u; CALL_LEAF(sprite_noShadow, 0x811A3C8); SYNC_CHECK(0x811A3C8, R4, R5); r1 = R1; lr = LR; RET_ASSERT(0x811A3C8); }
    /* 0811A3C8: mov r0, #0 */
    r0 = 0;
    /* 0811A3CA: bl sprite_setPalette // (int pallete) -> void */
    { R0 = r0; SYNC_SNAP(R1, R4, R5) LR = (u32)0x811A3CE | 1u; CALL_LEAF(sprite_setPalette, 0x811A3CE); SYNC_CHECK(0x811A3CE, R1, R4, R5); lr = LR; RET_ASSERT(0x811A3CE); }
    /* 0811A3CE: mov r0, #2 */
    r0 = 2;
    /* 0811A3D0: bl sprite_setPriority_8002E14 */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x811A3D4 | 1u; CALL_LEAF(sprite_setPriority_8002E14, 0x811A3D4); SYNC_CHECK(0x811A3D4, R4, R5); r1 = R1; lr = LR; RET_ASSERT(0x811A3D4); }
    /* 0811A3D4: ldr r0, dword_811A3E8 // =0x0 */
    r0 = 0;
    /* 0811A3D6: bl slotList_storeHalfwordAndClearField_800306C */
    { R0 = r0; SYNC_SNAP(R1, R4, R5) LR = (u32)0x811A3DA | 1u; CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811A3DA); SYNC_CHECK(0x811A3DA, R1, R4, R5); lr = LR; RET_ASSERT(0x811A3DA); }
    /* 0811A3DA: mov r0, #8 */
    r0 = 8;
    /* 0811A3DC: bl sprite_setSubEntryPaletteBank_800304A */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x811A3E0 | 1u; CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811A3E0); SYNC_CHECK(0x811A3E0, R4, R5); r1 = R1; lr = LR; RET_ASSERT(0x811A3E0); }
    /* 0811A3E0: mov r0, #3 */
    r0 = 3;
    /* 0811A3E2: bl sprite_setSubRecordFieldA_8003060 */
    { R0 = r0; SYNC_SNAP(R1, R4, R5) LR = (u32)0x811A3E6 | 1u; CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811A3E6); SYNC_CHECK(0x811A3E6, R1, R4, R5); lr = LR; RET_ASSERT(0x811A3E6); }
    /* 0811A3E6: pop {r4,r5,pc} */
    { u32 a = SP;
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
/* battle_objDispatchStateHandler_811A414: state dispatcher for the battle object in r5.
 *
 * Reads the object's state byte at (r5 + 8) and uses it as a raw byte
 * offset into the jump table at off_811A428 (states are stored
 * pre-multiplied by 4: 0 -> submenuSlotIcon_initSprite_811A434, 4 -> sub_811A4DC, 8 -> sprite_clearScaleAndUnscalable_811A5B4).
 * The chosen handler is entered with r0 = its own table entry (handler
 * address | Thumb bit) and r1 = the raw state byte; every other register
 * passes through untouched. `mov lr, pc; bx r0` makes the handler return to
 * the `pop {pc}` right after the branch, which returns to this function's
 * caller — so the handler's registers (r2, r3, r5, r10, r11) become this
 * function's results.
 */

/* Register results left by a state handler; these are battle_objDispatchStateHandler_811A414's outputs. */
struct StateHandlerResult {
    u32 r2;
    u32 r3;
    u32 r5;
    u32 r10;
    u32 r11;
};

/* register form: the state handlers are reached through the jump table at
 * off_811A428 (ldr r0,[table]; mov lr,pc; bx r0), i.e. a call through an
 * address that no generated wrapper covers. The table entry is loaded here
 * (it has no struct), then the handler is entered with r0 = its table entry
 * and r1 = the raw state byte. The handler sees every other register exactly
 * as the dispatcher's caller left it; the five output registers are read back
 * after the call (a handler that leaves one of them alone passes its incoming
 * value through, as in the original). */
static struct StateHandlerResult call_state_handler(u32 state) {
    u32 handler = LD32(A_off_811A428 + state); /* no struct: jump table indexed by the pre-multiplied state byte */

    R0 = handler; /* table entry as loaded from off_811A428 */
    R1 = state;   /* raw state byte of the object */

    GUEST_CALL_ADDR(handler);

    struct StateHandlerResult out;
    out.r2 = R2;
    out.r3 = R3;
    out.r5 = R5;
    out.r10 = R10;
    out.r11 = R11;
    return out;
}

/* Look up and run the state handler of the battle object. */
static struct StateHandlerResult dispatch_object_state(BattleObject *obj) {
    u32 state = obj->CurState;
    return call_state_handler(state);
}

Next battle_objDispatchStateHandler_811A414(void) {
    struct StateHandlerResult out = dispatch_object_state(G(BattleObject, R5));
    R2 = out.r2;
    R3 = out.r3;
    R5 = out.r5;
    R10 = out.r10;
    R11 = out.r11;
    RETURN_TO_CALLER();
}

/* ── submenuSlotIcon_initSprite_811A434 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_sub_811A434;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_sub_811A434 call_initGuiSprite_8002770_sub_811A434(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_sub_811A434){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_811A434(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_811A434;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811A434 call_sprite_loadAnimationData_sub_811A434(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811A434){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result call_sprite_noShadow_sub_811A434(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_811A434(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_sub_811A434;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_811A434 call_sprite_setPriority_8002E14_sub_811A434(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_811A434){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_811A434(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_811A434;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_811A434 call_sprite_setSubEntryPaletteBank_800304A_sub_811A434(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_811A434){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_sub_811A434(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

void sprite_setPositionByFlags(S2008450 *sprite);
/* generated wrapper: sprite_setPositionByFlags_811A5BC calls its typed function sprite_setPositionByFlags directly (C values, no guest registers) */
static inline void call_sprite_setPositionByFlags_811A5BC(S2008450 *sprite) {
    sprite_setPositionByFlags(sprite);
}

typedef struct { u32 r5, r10, r11; } call_sub_811A640_result;
/* register form: generated wrapper: submenu_dispatchInputAction_811A640 has no typed C interface yet */
static inline call_sub_811A640_result call_sub_811A640(u32 r5) {
    R5 = r5;
    GUEST_CALL(submenu_dispatchInputAction_811A640);
    return (call_sub_811A640_result){ R5, R10, R11 };
}

typedef struct { u32 r2, r3, r10, r11; } call_sub_811A4DC_result;
/* register form: generated wrapper: sub_811A4DC has no typed C interface yet */
static inline call_sub_811A4DC_result call_sub_811A4DC(Rec_sub_811A4DC_5 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sub_811A4DC);
    return (call_sub_811A4DC_result){ R2, R3, R10, R11 };
}

/* submenuSlotIcon_initSprite_811A434 (0811A434): set up the submenu sprite object at r5.
 * The object's byte +4 selects the init slot and graphics table. The
 * sSubmenu == 0x1C checks in the original pick the same address either
 * way, so they are dropped. The chain ends with sub_811A4DC, whose results
 * (r2, r3, r10, r11) the wrapper call leaves in the registers.
 * Returns the object pointer unchanged (the original pops r5). */
static u32 setup_submenu_sprite(S2008450 *entry_sprite) {
    u32 sprite = (u32)(uintptr_t)entry_sprite;
    u32 init_slot = 0x24;
    u32 gfx_table = A_byte_20231A0;
    u32 anim;

    ST8(sprite, 0x23);

    if (LD8(sprite + 4) != 0) {
        init_slot = 0x23;
        gfx_table = A_eGuiSprite2022AA0;
    }
    sprite = call_initGuiSprite_8002770_sub_811A434(init_slot, gfx_table, sprite).r5;

    anim = LD8(sprite + 5);
    ST8(sprite + 0xC, anim);
    call_sprite_setAnimation_sub_811A434(anim, sprite);

    sprite = call_sprite_loadAnimationData_sub_811A434(sprite).r5;
    call_sprite_noShadow_sub_811A434(sprite);
    call_sprite_setPalette_sub_811A434(0, sprite);
    call_sprite_setPriority_8002E14_sub_811A434(2, sprite);

    /* Table lookups re-read byte +4, since the calls above may change it. */
    call_slotList_storeHalfwordAndClearField_800306C_sub_811A434(
        byte_811A4BC[LD8(sprite + 4)], sprite);
    call_sprite_setSubEntryPaletteBank_800304A_sub_811A434(
        off_811A4D8[LD8(sprite + 4)], sprite);

    call_sprite_setSubRecordFieldA_8003060_sub_811A434(3, sprite);
    call_sprite_setPositionByFlags_811A5BC(G(S2008450, sprite));

    if (LD8(sprite + 4) != 0)
        sprite = call_sub_811A640(sprite).r5;

    ST8(sprite + 8, 4);
    call_sub_811A4DC(G(Rec_sub_811A4DC_5, sprite));   /* leaves r2, r3, r10, r11 as the original does */

    return (u32)(uintptr_t)entry_sprite;
}

/* submenuSlotIcon_initSprite_811A434(r5 = sprite object) -> r5 unchanged, r2 r3 r10 r11 from sub_811A4DC */
Next submenuSlotIcon_initSprite_811A434(void) {
    R5 = setup_submenu_sprite(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811A4DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sub_811A4DC;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_811A4DC call_sprite_update_sub_811A4DC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_811A4DC){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offset of the current-state byte in the object pointed to by r5. */
enum { STATE_OBJECT_CUR_STATE = 4 };

/* Call a state handler through its Thumb address. r0 and r1 hold the handler
 * address and table offset, as the original leaves them on entry to it. */
static void call_state_handler_sub_811A4DC(u32 handler, u32 table_offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table_offset;
    GUEST_CALL_ADDR(handler);
}

/* Run the object's handler for its current state (table off_811A4F4:
 * sub_811A4FC, object_dispatchUpdate_811A500), then update its sprite. */
static void update_object_by_state(u32 object) {
    u32 table_offset = LD8(object + STATE_OBJECT_CUR_STATE) * 4;
    u32 handler = LD32(A_off_811A4F4 + table_offset);

    call_state_handler_sub_811A4DC(handler, table_offset);
    call_sprite_update_sub_811A4DC(object);
}

/* sub_811A4DC(r5 = object) */
Next sub_811A4DC(void) {
    /* every handler of the table puts r4-r7 back, as its callers rely on */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_object_by_state(R5);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_811A4FC ── */
/* sub_811A4FC: a bare return stub. The original pushes LR and pops it straight
 * into PC, so it does no work and returns to the caller with SP unchanged. */
static void return_to_caller_stub(void) {
    /* Nothing to do: the saved return address is passed through unchanged. */
}

/* sub_811A4FC (inputs: lr, outputs: none) */
Next sub_811A4FC(void) {
    return_to_caller_stub();
    RETURN_TO_CALLER();
}

/* ── object_dispatchUpdate_811A500 ── */
/* object_dispatchUpdate_811A500: dispatch to the update routine of the object in r5.
 *
 * The object's type byte (offset 7) indexes a small jump table at
 * off_811A514 (0 -> sprite_queueOamRow_811A51C, 1 -> sprite_updatePositionAndClamp_811A57C).
 * The original performs `mov lr, pc; bx r0`, so the selected handler runs
 * with every register intact and returns straight to our caller; its
 * r5/r10/r11 are therefore this function's outputs. */

/* register form: the call goes through an address read from the jump table
 * (mov lr, pc; bx rN), and the handlers receive the object in r5, so r5
 * must be live when the call is made */
static void dispatch_object_update(Rec_sub_811A4DC_5 *object_ptr) {
    u32 index = LD8((u32)(uintptr_t)object_ptr + 7) << 2;
    u32 handler = LD32(A_off_811A514 + index);
    R5 = (u32)(uintptr_t)object_ptr;
    GUEST_CALL_ADDR(handler);
}

Next object_dispatchUpdate_811A500(void) {
    dispatch_object_update(G(Rec_sub_811A4DC_5, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamRow_811A51C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteCoords sprite_get_coordinates(BattleObject *sprite);
typedef struct { u32 value; u32 value2; } call_sprite_getCoordinates_result_sub_811A51C;
/* generated wrapper: sprite_getCoordinates calls its typed function sprite_get_coordinates directly (C values, no guest registers) */
static inline call_sprite_getCoordinates_result_sub_811A51C call_sprite_getCoordinates_sub_811A51C(BattleObject *sprite) {
    SpriteCoords result = sprite_get_coordinates(sprite);
    return (call_sprite_getCoordinates_result_sub_811A51C){ (u32)result.x, (u32)result.y };
}

typedef struct { u32 r0, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ R0, R5, R6, R7 };
}

/* Queue up to eight OAM entries for one sprite, spaced 8 pixels apart in x,
 * skipping any slot that would start left of the screen edge. The sprite
 * pointer is returned unchanged. */
static u32 queue_sprite_oam_row(BattleObject *sprite) {
    for (u32 slot = 0; slot < 8; slot++) {
        call_sprite_getCoordinates_result_sub_811A51C pos = call_sprite_getCoordinates_sub_811A51C(sprite);

        /* Screen position: offset by the sprite's anchor and this slot's spacing. */
        u32 x = pos.value - 0x20 + slot * 8;
        u32 y = pos.value2 - 9;
        if ((s32)x < 0)
            continue;

        /* Attribute 0: y in the low byte, x in the high half, plus the 0x8000 flag bit. */
        u32 attr0 = (x << 16) | y | 0x8000;

        /* Attribute 1: tile/size word chosen by the sprite's table index,
         * plus the 0x800 size bit and a per-slot offset. */
        u32 table_index = (u32)sprite->Param3 << 2;
        u32 attr1 = byte_811A56C[table_index / sizeof(*byte_811A56C)] | 0x800;
        attr1 += slot * 2;

        call_sprite_queueOamEntryThunk_802FE28(attr0, attr1, 0, 4);
    }
    return (u32)(uintptr_t)sprite;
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
static inline void call_sprite_setCoordinates_sprite_updatePositionAndClamp_811A57C(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

typedef struct { u32 r5; } call_sub_811A51C_result;
/* register form: generated wrapper: sprite_queueOamRow_811A51C has no typed C interface yet */
static inline call_sub_811A51C_result call_sub_811A51C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_queueOamRow_811A51C);
    return (call_sub_811A51C_result){ R5 };
}

/* Table of 16-bit values (A_byte_811A5AC), indexed by the byte at sprite+6 (doubled). */

/* Advance the sprite's coordinate by 0x10 and, once it reaches 0x3C, snap it to 0x3C
 * and set the coordinate from the table entry for the sprite's current index. The
 * sprite's +7 byte is cleared on snap. Finally run the per-sprite update (sprite_queueOamRow_811A51C).
 * Returns the sprite address, which the original leaves in r5. */
static u32 sprite_updatePositionAndClamp(BattleObject *sprite) {
    call_sprite_addCoordinates(0x10, 0, sprite);

    s32 coordinate = call_sprite_getCoordinates(sprite);
    if (coordinate >= 0x3C) {
        u32 table_offset = (u32)sprite->Param3 * 2;
        u32 target = byte_811A5AC[table_offset / sizeof(*byte_811A5AC)];

        call_sprite_setCoordinates_sprite_updatePositionAndClamp_811A57C(0x3C, target, sprite);
        sprite->Param4 = 0;
    }

    return call_sub_811A51C((u32)(uintptr_t)sprite).r5;
}

Next sprite_updatePositionAndClamp_811A57C(void) {
    R5 = sprite_updatePositionAndClamp(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleAndUnscalable_811A5B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch0, scratch1, out2, out3, kept4, scale_counter_addr, kept6, kept7; bool z, n, c, v; } call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result;
/* register form: generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A has no typed C interface yet */
static inline call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result call_sprite_clearScaleCounterAndMakeUnscalable_804668A(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
    return (call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clear the sprite's scale counter and make it unscalable
 * (sprite_clearScaleCounterAndMakeUnscalable_804668A).
 * Returns the scale counter address as the callee leaves it. */
static u32 clear_sprite_scale_and_unscalable(S2008450 *scale_counter_addr) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result result =
        call_sprite_clearScaleCounterAndMakeUnscalable_804668A(scale_counter_addr);
    return result.scale_counter_addr;
}

/* sprite_clearScaleAndUnscalable_811A5B4(r5 = scale counter address) -> r5 (r2 and r3 stay as the callee leaves them).
 * Original: push {lr}; bl ...; pop {pc}. */
Next sprite_clearScaleAndUnscalable_811A5B4(void) {
    R5 = clear_sprite_scale_and_unscalable(G(S2008450, R5));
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
 * Flag byte [+4] selects the first alternate table; if it is set, flag byte
 * [+7] selects the second. Index byte [+6] picks the pair (4 bytes per pair).
 * No result; calls sprite_setCoordinates(x, y, sprite). */

/* Picks the position table. The original checks [+4] first and reads [+7]
 * only when [+4] is set. */
static u32 position_table_for(S2008450 *sprite) {
    if (sprite->Param1 == 0)
        return A_dword_811A5FC;
    if (sprite->Param4 == 0)
        return A_byte_811A5EC;
    return A_byte_811A600;
}

void sprite_setPositionByFlags(S2008450 *sprite) {
    u32 table = position_table_for(sprite);
    u32 pairOffset = (u32)sprite->Param3 << 2;
    u32 x = LDS16(table + pairOffset);
    u32 y = LDS16(table + pairOffset + 2);
    call_sprite_setCoordinates_sprite_setPositionByFlags_811A5BC(x, y, (u32)(uintptr_t)sprite);
}

Next sprite_setPositionByFlags_811A5BC(void) {
    sprite_setPositionByFlags(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setEntityAnimation ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { ObjectHeader *address; u32 offset; bool z; bool v; } call_getStructFrom2008450_result_sprite_setEntityAnimation;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setEntityAnimation call_getStructFrom2008450_sprite_setEntityAnimation(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setEntityAnimation){ G(ObjectHeader, result.address), result.offset, result.flagByte == 0, ((~((u32)((u32)A_eStructArr2008450) ^ (u32)result.offset) & ((u32)((u32)A_eStructArr2008450) ^ ((u32)((u32)A_eStructArr2008450) + (u32)result.offset))) >> 31) != 0 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_setEntityAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sprite_setEntityAnimation;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_setEntityAnimation call_sprite_loadAnimationData_sprite_setEntityAnimation(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_setEntityAnimation){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline bool call_sprite_noShadow_sprite_setEntityAnimation(ObjectHeader *object) {
    SpriteNoShadowResult result = set_sprite_no_shadow(object);
    return ((~((u32)result.spriteBlockOffset ^ (u32)(u32)(uintptr_t)object) & ((u32)result.spriteBlockOffset ^ ((u32)result.spriteBlockOffset + (u32)(u32)(uintptr_t)object))) >> 31) != 0;
}

/* sprite_setEntityAnimation (0811A610): switch an entity's animation when the entity
 * is present, not flagged 0x08, and not already on the requested animation.
 * The original leaves r4/r5 as they were on entry, r2 = 8 on the early-return paths
 * that follow the tst, and V from whichever instruction set it last. */

/* What the adapter writes after the typed call:
 *   SET_FLAGS_CMP(flag_a, flag_b) leaves V as the original does (N, Z, C are clobbered).
 *   r2 is 8 where the original sets it, and otherwise the value the last callee
 *   that writes r2 left in it. */
typedef struct {
    u32 flag_a;
    u32 flag_b;
    u32 r2;
} SetEntityAnimResult;

/* A result whose SET_FLAGS_CMP leaves V equal to v: 0x80000000 - 1 overflows, 0 - 0 does not. */
static SetEntityAnimResult result_keep_v(bool v, u32 r2) {
    SetEntityAnimResult out;
    out.flag_a = v << 31;
    out.flag_b = v;
    out.r2 = r2;
    return out;
}

static SetEntityAnimResult set_entity_animation(u32 animation, u32 entity) {
    call_getStructFrom2008450_result_sprite_setEntityAnimation found = call_getStructFrom2008450_sprite_setEntityAnimation(entity);
    u32 entity_ptr;
    u32 current;
    SetEntityAnimResult out;

    /* No matching entity: return with the lookup's flags and r2. */
    if (found.z)
        return result_keep_v(found.v, found.offset);

    /* From here on the original has set r2 = 8. The tst does not change V. */
    entity_ptr = (u32)(uintptr_t)found.address;
    if (LD8(entity_ptr) & 8)
        return result_keep_v(found.v, 8);

    /* Already on this animation: V comes from the compare. */
    current = LD8(entity_ptr + 0xC);
    if (animation == current) {
        out.flag_a = animation;
        out.flag_b = current;
        out.r2 = 8;
        return out;
    }

    /* Change the animation and reload its data. noShadow's flags are the last ones set. */
    ST8(entity_ptr + 0xC, animation);
    call_sprite_setAnimation_sprite_setEntityAnimation(animation, G(ObjectHeader, entity_ptr));
    {
        call_sprite_loadAnimationData_result_sprite_setEntityAnimation loaded = call_sprite_loadAnimationData_sprite_setEntityAnimation(entity_ptr);
        bool shadow = call_sprite_noShadow_sprite_setEntityAnimation(G(ObjectHeader, entity_ptr));
        return result_keep_v(shadow, loaded.r2);
    }
}

Next sprite_setEntityAnimation(void) {
    u32 saved_r4 = R4;   /* the original pops r4/r5 back to the caller's values */
    u32 saved_r5 = R5;
    SetEntityAnimResult res = set_entity_animation(R0, R1);
    R4 = saved_r4;
    R5 = saved_r5;
    R2 = res.r2;
    SET_FLAGS_CMP(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchInputAction_811A640 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r10, r11; } call_submenu_showChapterBlurbEntry_result;
/* register form: generated wrapper: submenu_showChapterBlurbEntry has no typed C interface yet */
static inline call_submenu_showChapterBlurbEntry_result call_submenu_showChapterBlurbEntry(u32 r1) {
    R1 = r1;
    GUEST_CALL(submenu_showChapterBlurbEntry);
    return (call_submenu_showChapterBlurbEntry_result){ R10, R11 };
}

/* sSubmenu.jo_01 value that shows the chapter blurb instead of using the handler table */
#define SUBMENU_JO_CHAPTER_BLURB 0x1C

/* Run one handler from the dword_811A66C table. The handlers get their own address in r0,
 * the argument byte in r1 and &sSubmenu in r7. The dispatcher preserves r4-r7 around them. */
static void call_submenu_handler_submenu_dispatchInputAction_811A640(u32 handler, u32 arg) { /* register form: calls through a guest code address (noted by the tool) */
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
static void dispatch_submenu_input_action(u32 caller) {
    if (LD8(A_sSubmenu + 1) == SUBMENU_JO_CHAPTER_BLURB) {   /* sSubmenu.jo_01 */
        call_submenu_showChapterBlurbEntry(LD8(caller + 6));
        return;
    }

    u32 tableOffset = LD8(A_sSubmenu + 2);                   /* sSubmenu.unk_02 */
    u32 handler = LD32(A_dword_811A66C + tableOffset);
    if (handler != 0)                                        /* entry 0: no action */
        call_submenu_handler_submenu_dispatchInputAction_811A640(handler, LD8(caller + 6));
}

Next submenu_dispatchInputAction_811A640(void) {
    u32 saved_r4 = R4;   /* the original pushes and pops r4 */
    dispatch_submenu_input_action(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sub_811A68C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 toolkit, text_state; } call_sub_811A718_result_sub_811A68C;
/* register form: generated wrapper: sub_811A718 has no typed C interface yet */
static inline call_sub_811A718_result_sub_811A68C call_sub_811A718_sub_811A68C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A718);
    return (call_sub_811A718_result_sub_811A68C){ R10, R11 };
}

/* Sub_811A68C: 0811A68C-0811A6A0 THUMB, bn6f asm32.s:26597. Looks up a chapter blurb ID in the small
 * byte table at dword_811A69C (0x13, 0x14, 0x15, 0x00) by index, then passes that ID and the index to
 * sub_811A718, which renders the matching text. Typing dword_811A69C as a byte array there would let
 * it be indexed directly. */
static void render_blurb_by_index(u32 index) {
    u8 blurb_id = dword_811A69C[index];   /* Table of blurb IDs */
    call_sub_811A718_sub_811A68C(blurb_id, index);
}

/* sub_811A68C(r1 = index) */
Next sub_811A68C(void) {
    render_blurb_by_index(R1);
    RETURN_TO_CALLER();
}

/* ── sub_811A6A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 toolkit, calleeValue; } call_sub_811A718_result_sub_811A6A0;
/* register form: generated wrapper: sub_811A718 has no typed C interface yet */
static inline call_sub_811A718_result_sub_811A6A0 call_sub_811A718_sub_811A6A0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A718);
    return (call_sub_811A718_result_sub_811A6A0){ R10, R11 };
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

/* ── sub_811A6B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r10, r11; } call_sub_811A718_result_sub_811A6B4;
/* register form: generated wrapper: sub_811A718 has no typed C interface yet */
static inline call_sub_811A718_result_sub_811A6B4 call_sub_811A718_sub_811A6B4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A718);
    return (call_sub_811A718_result_sub_811A6B4){ R10, R11 };
}

/* Table lookup, then hand off to sub_811A718.
 * Reads one byte from the table at dword_811A6C4, indexed by r1, and passes that byte
 * and the index on to sub_811A718. The returned r10 and r11 are the results. */
static call_sub_811A718_result_sub_811A6B4 call_with_table_byte(u32 index) {
    u8 tableByte = LD8(A_dword_811A6C4 + index);
    return call_sub_811A718_sub_811A6B4(tableByte, index);
}

/* sub_811A6B4(r1 = index, r10 preserved into the callee) -> r10, r11 */
Next sub_811A6B4(void) {
    call_sub_811A718_result_sub_811A6B4 result = call_with_table_byte(R1);
    R10 = result.r10;
    R11 = result.r11;
    RETURN_TO_CALLER();
}

/* ── sub_811A6C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r10, r11; } call_sub_811A718_result_sub_811A6C8;
/* register form: generated wrapper: sub_811A718 has no typed C interface yet */
static inline call_sub_811A718_result_sub_811A6C8 call_sub_811A718_sub_811A6C8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A718);
    return (call_sub_811A718_result_sub_811A6C8){ R10, R11 };
}

/* Table of 8-bit codes at dword_811A6D8, indexed by r1. The code is passed to
 * sub_811A718 as its first argument, and the index itself is passed through as
 * its second. r10 is forwarded by the generated wrapper. */
static call_sub_811A718_result_sub_811A6C8 call_table_entry(u32 index) {
    u8 code = LD8(A_dword_811A6D8 + index);
    return call_sub_811A718_sub_811A6C8(code, index);
}

/* sub_811A6C8(r1 = index) -> r10, r11 (from sub_811A718) */
Next sub_811A6C8(void) {
    call_sub_811A718_result_sub_811A6C8 res = call_table_entry(R1);
    R10 = res.r10;
    R11 = res.r11;
    RETURN_TO_CALLER();
}

/* ── sub_811A6DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r10, r11; } call_sub_811A718_result;
/* register form: generated wrapper: sub_811A718 has no typed C interface yet */
static inline call_sub_811A718_result call_sub_811A718(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A718);
    return (call_sub_811A718_result){ R10, R11 };
}

/* Table of entries at A_dword_811A700 (bytes 19 1A 2F 30). */

/* Returns the table byte for index. Index 2 is special: unless the flag bit
 * 0x02 at object+0x1B is set, the byte after it is used instead. */
static u8 pick_table_entry(u32 index, SubMenu *object) {
    if (index == 2 && (object->MenuFlags & 0x02) == 0)
        return dword_811A700[index + 1];
    return dword_811A700[index];
}

/* Looks up the entry for index and passes it, with index itself, to the
 * handler sub_811A718. The handler's r10/r11 results stay in place. */
static void dispatch_table_entry(u32 index, SubMenu *object) {
    u8 entry = pick_table_entry(index, object);
    call_sub_811A718(entry, index);
}

/* sub_811A6DC(r1 = index, r7 = object) -> r10, r11 (set by sub_811A718) */
Next sub_811A6DC(void) {
    dispatch_table_entry(R1, G(SubMenu, R7));
    RETURN_TO_CALLER();
}

/* ── submenu_showChapterBlurbEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r10, r11; } call_sub_811A718_result_submenu_showChapterBlurbEntry;
/* register form: generated wrapper: sub_811A718 has no typed C interface yet */
static inline call_sub_811A718_result_submenu_showChapterBlurbEntry call_sub_811A718_submenu_showChapterBlurbEntry(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A718);
    return (call_sub_811A718_result_submenu_showChapterBlurbEntry){ R10, R11 };
}

/* submenu_showChapterBlurbEntry: 0811A704-0811A718 THUMB, bn6f asm32.s:27418
 * Looks up the one-byte blurb ID for the chapter index in r1 from the table at
 * dword_811A714, then shows that blurb through sub_811A718.
 * Returns the r10 and r11 that sub_811A718 leaves behind. */
typedef struct {
    u32 r10;
    u32 r11;
} blurb_entry_result;

static blurb_entry_result show_chapter_blurb_entry(u32 chapter_index) {
    u32 blurb_id = dword_811A714[chapter_index];
    call_sub_811A718_result_submenu_showChapterBlurbEntry shown = call_sub_811A718_submenu_showChapterBlurbEntry(blurb_id, chapter_index);
    blurb_entry_result result = { shown.r10, shown.r11 };
    return result;
}

/* submenu_showChapterBlurbEntry(r1 = chapter index) -> r10, r11 */
Next submenu_showChapterBlurbEntry(void) {
    blurb_entry_result result = show_chapter_blurb_entry(R1);
    R10 = result.r10;
    R11 = result.r11;
    RETURN_TO_CALLER();
}

/* ── sub_811A718 ── */
/* Fixed size argument of the chapter blurb renderer. */
#define TEXT_BANK_RENDER_SIZE 8

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result0, result1, result2, result3, result8, result9, toolkit, result11, result12; bool c, v; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of the text-render bank call: the output the caller reads back,
 * plus the preserved values passed through so the adapter can restore them. */
typedef struct {
    u32 renderOutput;
    u32 savedA;
    u32 savedB;
    u32 savedC;
    u32 savedD;
} TextBankRegs;

/* Render one text block into the buffer selected by bankIndex (0..3).
 * The renderer overwrites the four preserved values with its own arguments,
 * so the caller's values are returned unchanged for the adapter to restore. */
static TextBankRegs render_text_bank(u32 textArg, u32 bankIndex,
                                     u32 savedA, u32 savedB,
                                     u32 savedC, u32 savedD) {
    /* Per-bank buffer address and packed setup word. */
    u32 bankBuffer = off_811A740[bankIndex];
    u32 bankSetup = byte_811A754[bankIndex];

    call_renderTextGfx_8045F8C_result res = call_renderTextGfx_8045F8C(
        A_eTextScript201BA20,   /* text script state */
        textArg,                /* caller's text argument */
        bankBuffer,             /* bank buffer address */
        bankSetup,              /* bank setup word */
        TEXT_BANK_RENDER_SIZE,  /* fixed size */
        1,                      /* fixed flag */
        A_dword_86B7AE0,        /* shared table */
        0);                     /* zero */

    TextBankRegs out;
    out.renderOutput = res.result11;
    out.savedA = savedA;
    out.savedB = savedB;
    out.savedC = savedC;
    out.savedD = savedD;
    return out;
}

/* sub_811A718(r0 = text arg, r1 = bank index, r4-r7 = preserved) -> r11 (r10 is the toolkit, untouched) */
Next sub_811A718(void) {
    TextBankRegs regs = render_text_bank(R0, R1, R4, R5, R6, R7);
    /* register form: the renderer's wrapper overwrites r4-r7 with its own
     * arguments; the original restores them from the stack, so they are
     * written back here from the values passed in. */
    R11 = regs.renderOutput;
    R4 = regs.savedA;
    R5 = regs.savedB;
    R6 = regs.savedC;
    R7 = regs.savedD;
    RETURN_TO_CALLER();
}

/* ── sub_811A768 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_add_coordinates(u32 dx, u32 dy, BattleObject *obj);
/* generated wrapper: sprite_addCoordinates calls its typed function sprite_add_coordinates directly (C values, no guest registers) */
static inline void call_sprite_addCoordinates_sub_811A768(u32 dx, u32 dy, BattleObject *obj) {
    sprite_add_coordinates(dx, dy, obj);
}

typedef struct { u32 r0, r3; } call_sprite_getCoordinates_result_sub_811A768;
/* register form: generated wrapper: sprite_getCoordinates has no typed C interface yet */
static inline call_sprite_getCoordinates_result_sub_811A768 call_sprite_getCoordinates_sub_811A768(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getCoordinates);
    return (call_sprite_getCoordinates_result_sub_811A768){ R0, R3 };
}

/* sub_811A768: advance a sprite's coordinates, then check whether it has
 * dropped below the screen limit. If so, mark the object (byte at +8) with
 * 8 and report that it is no longer on screen.
 *
 * The original pops r4 and r5 back to their entry values before returning,
 * so this function passes them through unchanged. Returns the r0 result
 * (1 while the sprite is still in range, else 0). */
#define OFFSCREEN_LIMIT       (-48)   /* 0xFFFFFFD0, compared as signed */
#define OBJECT_FLAG_OFFSET    8       /* byte offset in the object */
#define OFFSCREEN_FLAG_VALUE  8

typedef struct {
    u32 result;   /* r0: 1 if still on screen, else 0 */
    u32 saved_r4; /* r4 as on entry (restored by the original's pop) */
    u32 saved_r5; /* r5 as on entry (restored by the original's pop) */
} offscreen_result;

static offscreen_result step_sprite_and_check_offscreen(u32 sprite, BattleObject *object,
                                                        u32 entry_r4, u32 entry_r5) {
    offscreen_result res;
    u32 still_on_screen = 1;

    call_sprite_addCoordinates_sub_811A768(sprite, 0, object);

    u32 coord = call_sprite_getCoordinates_sub_811A768((u32)(uintptr_t)object).r0;
    if ((s32)coord < OFFSCREEN_LIMIT) {
        object->CurState = OFFSCREEN_FLAG_VALUE;
        still_on_screen = 0;
    }

    res.result = still_on_screen;
    res.saved_r4 = entry_r4;
    res.saved_r5 = entry_r5;
    return res;
}

/* sub_811A768(r0 = sprite, r1 = object, r4/r5 preserved) -> r0 */
Next sub_811A768(void) {
    offscreen_result res = step_sprite_and_check_offscreen(R0, G(BattleObject, R1), R4, R5);
    R0 = res.result;
    R4 = res.saved_r4;
    R5 = res.saved_r5;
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
#define SAVE do { R0 = r0; R1 = r1; LR = lr; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811A78C:;
    /* 0811A78C: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { u32 x_ = r0; R0 = r0; R1 = r1; LR = lr;  GuestFn f_ = dispatch_fast(x_); if (f_) CALL_DIRECT(f_); else dispatch(x_);  r0 = R0; r1 = R1; r5 = R5; lr = LR; if (__builtin_expect(cpu.ret != (u32)0x811A798, 0)) {  RET_MISMATCH(0x811A798); } }
    /* 0811A798: pop {pc} */
    { u32 a = SP;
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
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR;
L_0811A7AC:;
    /* 0811A7AC: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { R0 = r0; R1 = r1; R4 = r4; SYNC_SNAP(R5) LR = (u32)0x811A7BA | 1u; CALL_LEAF(initGuiSprite_8002770, 0x811A7BA); SYNC_CHECK(0x811A7BA, R5); r2 = R2; lr = LR; RET_ASSERT(0x811A7BA); }
    /* 0811A7BA: mov r0, #0 */
    r0 = 0;
    /* 0811A7BC: bl sprite_setAnimation // (u8 a1) -> void */
    { R0 = r0; SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x811A7C0 | 1u; CALL_LEAF(sprite_setAnimation, 0x811A7C0); SYNC_CHECK(0x811A7C0, R1, R2, R4, R5); lr = LR; RET_ASSERT(0x811A7C0); }
    /* 0811A7C0: bl sprite_loadAnimationData // () -> void */
    {  SYNC_SNAP(R4, R5) LR = (u32)0x811A7C4 | 1u; CALL_LEAF(sprite_loadAnimationData, 0x811A7C4); SYNC_CHECK(0x811A7C4, R4, R5); r2 = R2; lr = LR; RET_ASSERT(0x811A7C4); }
    /* 0811A7C4: bl sprite_noShadow // () -> void */
    {  SYNC_SNAP(R2, R4, R5) LR = (u32)0x811A7C8 | 1u; CALL_LEAF(sprite_noShadow, 0x811A7C8); SYNC_CHECK(0x811A7C8, R2, R4, R5); r1 = R1; lr = LR; RET_ASSERT(0x811A7C8); }
    /* 0811A7C8: mov r0, #0 */
    r0 = 0;
    /* 0811A7CA: bl sprite_setPalette // (int pallete) -> void */
    { R0 = r0; SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x811A7CE | 1u; CALL_LEAF(sprite_setPalette, 0x811A7CE); SYNC_CHECK(0x811A7CE, R1, R2, R4, R5); lr = LR; RET_ASSERT(0x811A7CE); }
    /* 0811A7CE: mov r0, #2 */
    r0 = 2;
    /* 0811A7D0: bl sprite_setPriority_8002E14 */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x811A7D4 | 1u; CALL_LEAF(sprite_setPriority_8002E14, 0x811A7D4); SYNC_CHECK(0x811A7D4, R4, R5); r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x811A7D4); }
    /* 0811A7D4: ldr r0, off_811A800 // =0x1d0 */
    r0 = 0x1D0;
    /* 0811A7D6: bl slotList_storeHalfwordAndClearField_800306C */
    { R0 = r0; SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x811A7DA | 1u; CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811A7DA); SYNC_CHECK(0x811A7DA, R1, R2, R4, R5); lr = LR; RET_ASSERT(0x811A7DA); }
    /* 0811A7DA: mov r0, #0xa */
    r0 = 0xA;
    /* 0811A7DC: bl sprite_setSubEntryPaletteBank_800304A */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x811A7E0 | 1u; CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811A7E0); SYNC_CHECK(0x811A7E0, R4, R5); r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x811A7E0); }
    /* 0811A7E0: mov r0, #3 */
    r0 = 3;
    /* 0811A7E2: bl sprite_setSubRecordFieldA_8003060 */
    { R0 = r0; SYNC_SNAP(R1, R2, R4, R5) LR = (u32)0x811A7E6 | 1u; CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811A7E6); SYNC_CHECK(0x811A7E6, R1, R2, R4, R5); lr = LR; RET_ASSERT(0x811A7E6); }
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
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4, R5) LR = (u32)0x811A7F6 | 1u; CALL_LEAF(guiSprite_setPosIfSlotActive_811A838, 0x811A7F6); SYNC_CHECK(0x811A7F6, R4, R5); r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x811A7F6); }
    /* 0811A7F6: mov r0, #4 */
    r0 = 4;
    /* 0811A7F8: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811A7FA: bl sprite_pickStateFromEventFlag_811A818 */
    {  SYNC_SNAP(R4, R5) LR = (u32)0x811A7FE | 1u; CALL_LEAF(sprite_pickStateFromEventFlag_811A818, 0x811A7FE); SYNC_CHECK(0x811A7FE, R4, R5); r0 = R0; r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x811A7FE); }
    /* 0811A7FE: pop {pc} */
    { u32 a = SP;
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
#define SAVE do { R0 = r0; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r4 = R4; r5 = R5; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0811A818:;
    /* 0811A818: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0811A81A: mov r4, #0x23 */
    r4 = 0x23;
    /* 0811A81C: mov r0, #0x80 */
    r0 = 0x80;
    /* 0811A81E: bl chatbox_mask_eFlags2009F38 // (int flag) -> int */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x811A822 | 1u; CALL_LEAF(chatbox_mask_eFlags2009F38, 0x811A822); SYNC_CHECK(0x811A822, R4, R5); lr = LR; nz = cpu.nz; RET_ASSERT(0x811A822); }
    /* 0811A822: beq loc_811A826 */
    if (COND_EQ) goto L_0811A826;
    /* 0811A824: mov r4, #1 */
    r4 = 1;
L_0811A826:;
    /* 0811A826: strb r4, [r5] */
    ST8(r5, r4);
    /* 0811A828: bl sprite_update */
    { R4 = r4; SYNC_SNAP(R5) LR = (u32)0x811A82C | 1u; CALL_LEAF(sprite_update, 0x811A82C); SYNC_CHECK(0x811A82C, R5); r0 = R0; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x811A82C); }
    /* 0811A82C: pop {r4,pc} */
    { u32 a = SP;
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
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0811A830:;
    /* 0811A830: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811A832: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {   LR = (u32)0x811A836 | 1u; CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811A836);  lr = LR; RET_ASSERT(0x811A836); }
    /* 0811A836: pop {pc} */
    { u32 a = SP;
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
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R5 = r5; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811A838: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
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
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x811A846 | 1u; CALL_LEAF(getStructFrom2008450, 0x811A846); SYNC_CHECK(0x811A846, R4, R5, R6, R7); r1 = R1; r2 = R2; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x811A846); }
    /* 0811A846: beq loc_811A852 */
    if (COND_EQ) goto L_0811A852;
    /* 0811A848: mov r5, r1 */
    r5 = r1;
    /* 0811A84A: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0811A84C: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
    /* 0811A84E: bl sprite_setCoordinates */
    { R0 = r0; R1 = r1; R5 = r5; SYNC_SNAP(R2, R4, R6, R7) LR = (u32)0x811A852 | 1u; CALL_LEAF(sprite_setCoordinates, 0x811A852); SYNC_CHECK(0x811A852, R2, R4, R6, R7); lr = LR; c = cpu.c; v = cpu.v; RET_ASSERT(0x811A852); }
L_0811A852:;
    /* 0811A852: add sp, sp, #8 */
    SP = SP + 8;
    /* 0811A854: pop {r4-r7,pc} */
    { u32 a = SP;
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

/* ── sub_811A858 ── */
/* sub_811A858: 0811A858-0811A878 THUMB, bn6f asm32.s:27623.
 * Calls the handler selected by the byte at object+8. The table at
 * A_off_811A86C holds thumb addresses (with the +1 already applied), and the
 * index is a raw byte offset, not scaled by 4, as in the original ldr. */

/* Calls the guest routine at `target`. R0 = target (as the original bx r0)
 * and R1 = index are set from the parameters. The routine's results and the
 * remaining guest registers stay as the routine leaves them. */
static void call_handler_sub_811A858(u32 target, u32 index) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(target);
}

/* object = r5, the object whose byte at +8 selects the handler. */
static void dispatch_object_handler(S2008450 *object) {
    u32 index = object->CurState;
    u32 target = off_811A86C[index / sizeof(*off_811A86C)];
    call_handler_sub_811A858(target, index);
}

Next sub_811A858(void) {
    dispatch_object_handler(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── initSpriteObj23 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_initSpriteObj23;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_initSpriteObj23 call_initGuiSprite_8002770_initSpriteObj23(u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_initSpriteObj23){ R4, R5, R6 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_sub_811A940_result;
/* register form: generated wrapper: sub_811A940 has no typed C interface yet */
static inline call_sub_811A940_result call_sub_811A940(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_811A940);
    return (call_sub_811A940_result){ R1, R2, R4, R5, R6, R7 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_initSpriteObj23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_initSpriteObj23;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_initSpriteObj23 call_sprite_setPriority_8002E14_initSpriteObj23(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_initSpriteObj23){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_initSpriteObj23(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_initSpriteObj23;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_initSpriteObj23 call_sprite_setSubEntryPaletteBank_800304A_initSpriteObj23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_initSpriteObj23){ R2 };
}

typedef struct { u32 r3; } call_sprite_setSubRecordFieldA_8003060_result_initSpriteObj23;
/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline call_sprite_setSubRecordFieldA_8003060_result_initSpriteObj23 call_sprite_setSubRecordFieldA_8003060_initSpriteObj23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
    return (call_sprite_setSubRecordFieldA_8003060_result_initSpriteObj23){ R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_object_setPositionIfActive_result;
/* register form: generated wrapper: object_setPositionIfActive has no typed C interface yet */
static inline call_object_setPositionIfActive_result call_object_setPositionIfActive(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(object_setPositionIfActive);
    return (call_object_setPositionIfActive_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_applyObjOamAttrByIndex_result;
/* register form: generated wrapper: battle_applyObjOamAttrByIndex has no typed C interface yet */
static inline call_battle_applyObjOamAttrByIndex_result call_battle_applyObjOamAttrByIndex(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_applyObjOamAttrByIndex);
    return (call_battle_applyObjOamAttrByIndex_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r7; bool z, n, c, v; } call_gui_syncFlagBitFromEvent_811A8D0_result;
/* register form: generated wrapper: gui_syncFlagBitFromEvent_811A8D0 has no typed C interface yet */
static inline call_gui_syncFlagBitFromEvent_811A8D0_result call_gui_syncFlagBitFromEvent_811A8D0(u32 r5) {
    R5 = r5;
    GUEST_CALL(gui_syncFlagBitFromEvent_811A8D0);
    return (call_gui_syncFlagBitFromEvent_811A8D0_result){ R0, R1, R2, R3, R4, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SPRITE_OBJ23_TYPE 0x23   /* type byte written at +0 */
#define SPRITE_OBJ23_STATE 4     /* state byte written at +8 */

/* Sets up the sprite object at obj (r5).
 * Returns the type byte, which the original leaves in r4 on return. */
static u32 init_sprite_obj23(S2008450 *obj) {
    obj->Flags = SPRITE_OBJ23_TYPE;                                        /* object type */
    call_initGuiSprite_8002770_initSpriteObj23(0x2B, A_eGuiSprite2022FA0, obj);
    call_sub_811A940(0, 6);
    call_sprite_setPalette_initSpriteObj23(0, (uintptr_t)obj);
    call_sprite_setPriority_8002E14_initSpriteObj23(2, obj);
    call_slotList_storeHalfwordAndClearField_800306C_initSpriteObj23(0x1D0, obj);
    call_sprite_setSubEntryPaletteBank_800304A_initSpriteObj23(0xA, (uintptr_t)obj);
    call_sprite_setSubRecordFieldA_8003060_initSpriteObj23(4, (uintptr_t)obj);
    call_object_setPositionIfActive(0x78, 0x50, 6);
    call_battle_applyObjOamAttrByIndex(0, 6);
    obj->CurState = SPRITE_OBJ23_STATE;                                   /* state byte */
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result_gui_syncFlagBitFromEvent_811A8D0;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_gui_syncFlagBitFromEvent_811A8D0 call_chatbox_mask_eFlags2009F38_gui_syncFlagBitFromEvent_811A8D0(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_gui_syncFlagBitFromEvent_811A8D0){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sprite_update_result_gui_syncFlagBitFromEvent_811A8D0;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_gui_syncFlagBitFromEvent_811A8D0 call_sprite_update_gui_syncFlagBitFromEvent_811A8D0(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_gui_syncFlagBitFromEvent_811A8D0){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Mirror an event flag into bit 1 of the byte at flagByte: set the bit if
 * event flag 0x80 is set, clear it otherwise, store the byte back, then
 * refresh the sprite. sprite_update leaves its own registers and flags. */
static void sync_flag_bit_from_event(S2008450 *flagByte) {
    const u8 FLAG_BIT = 0x02;
    const u32 EVENT_FLAG = 0x80;
    u8 flags = flagByte->Flags;

    if (call_chatbox_mask_eFlags2009F38_gui_syncFlagBitFromEvent_811A8D0(EVENT_FLAG).z)
        flags |= FLAG_BIT;
    else
        flags &= ~FLAG_BIT;

    flagByte->Flags = flags;
    call_sprite_update_gui_syncFlagBitFromEvent_811A8D0(flagByte);
}

/* gui_syncFlagBitFromEvent_811A8D0: r5 = address of the flag byte. */
Next gui_syncFlagBitFromEvent_811A8D0(void) {
    sync_flag_bit_from_event(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811A8EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811A8EC(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Clears the sprite's scale counter and makes it unscalable. The original saves LR,
 * calls the worker, then returns to the saved LR, so the caller's return address
 * is passed through and returned. */
static u32 clear_sprite_scale_and_forward_return(S2008450 *sprite, u32 return_addr) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811A8EC(sprite);
    return return_addr;
}

/* sub_811A8EC(r5 = sprite, lr = return address) */
Next sub_811A8EC(void) {
    LR = clear_sprite_scale_and_forward_return(G(S2008450, R5), LR);
    RETURN_TO_CALLER();
}

/* ── object_setPositionIfActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *sprite;   /* sprite object at the looked-up entry address */
    bool inactive;          /* set when the entry's in-use byte is 0 */
} call_getStructFrom2008450_result_object_setPositionIfActive;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_object_setPositionIfActive call_getStructFrom2008450_object_setPositionIfActive(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_object_setPositionIfActive){ (BattleObject *)result.address, result.flagByte == 0 };
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_object_setPositionIfActive(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* object_setPositionIfActive(x, y, objectIndex): looks up the object. If the entry
 * is inactive, nothing changes. Otherwise its sprite is moved to (x, y). */
static void set_position_if_active(u32 x, u32 y, u32 objectIndex) {
    call_getStructFrom2008450_result_object_setPositionIfActive lookup = call_getStructFrom2008450_object_setPositionIfActive(objectIndex);
    if (lookup.inactive)                /* inactive entry: skip */
        return;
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { ObjectHeader *r1; u32 r2; } call_getStructFrom2008450_result_battle_applyObjOamAttrByIndex;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_battle_applyObjOamAttrByIndex call_getStructFrom2008450_battle_applyObjOamAttrByIndex(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_battle_applyObjOamAttrByIndex){ G(ObjectHeader, R1), R2 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setUnk0x2c_result_battle_applyObjOamAttrByIndex;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_battle_applyObjOamAttrByIndex call_sprite_setUnk0x2c_battle_applyObjOamAttrByIndex(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_battle_applyObjOamAttrByIndex){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define OAM_TEST_BIT 0x8u

/* Look up the OAM attribute for attrIndex in the table at byte_811A938, apply it to
 * the object selected by structIndex, then return that object's flag byte. */
static u32 apply_obj_oam_attr(u32 attrIndex, u32 structIndex) {
    ObjectHeader *object = call_getStructFrom2008450_battle_applyObjOamAttrByIndex(structIndex).r1;
    u32 attr = byte_811A938[attrIndex];
    call_sprite_setUnk0x2c_battle_applyObjOamAttrByIndex(attr, (u32)(uintptr_t)object);
    return object->Flags;
}

/* battle_applyObjOamAttrByIndex(r0 = attrIndex, r1 = structIndex) -> r0 = flag byte, r1 = OAM_TEST_BIT */
Next battle_applyObjOamAttrByIndex(void) {
    /* The original pushes and pops r5, so the caller sees its entry value. */
    u32 entry_r5 = R5;
    R0 = apply_obj_oam_attr(R0, R1);
    R5 = entry_r5;
    R1 = OAM_TEST_BIT;
    SET_FLAGS_NZ(R0 & R1);
    RETURN_TO_CALLER();
}

/* ── sub_811A940 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_getStructFrom2008450_result_sub_811A940;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_sub_811A940 call_getStructFrom2008450_sub_811A940(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_sub_811A940){ R1, R2 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_811A940(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_811A940;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811A940 call_sprite_loadAnimationData_sub_811A940(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811A940){ R2, R4, R5 };
}

typedef struct { u32 r0, r1, r3; } call_sprite_noShadow_result_sub_811A940;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_sub_811A940 call_sprite_noShadow_sub_811A940(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_sub_811A940){ R0, R1, R3 };
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setUnk0x2c_result_sub_811A940;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_sub_811A940 call_sprite_setUnk0x2c_sub_811A940(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_sub_811A940){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* The animation that also gets the sprite's unk0x2c value reset. */
#define ANIM_RESETS_UNK2C 1

/* How the adapter reproduces the final flags: C and V come from comparing
 * cmpLhs with cmpRhs, then N and Z come from nzValue. */
typedef struct {
    u32 cmpLhs;
    u32 cmpRhs;
    u32 nzValue;
} ExitFlags;

/* Express the flags left by a callee as a compare and an N/Z value. */
static ExitFlags exit_flags_from_callee(bool z, bool n, bool c, bool v) {
    ExitFlags flags;

    if (v) {
        flags.cmpLhs = c ? 0x80000000u : 0x7FFFFFFFu;
        flags.cmpRhs = c ? 1u : 0xFFFFFFFFu;
    } else {
        flags.cmpLhs = 0;
        flags.cmpRhs = c ? 0u : 1u;
    }

    if (z)
        flags.nzValue = 0;
    else if (n)
        flags.nzValue = 0x80000000u;
    else
        flags.nzValue = 1;

    return flags;
}

/* Start an animation on the sprite of the given entry in the 0x2008450 structs,
 * load its data and turn off its shadow. Animation 1 also clears unk0x2c. */
static ExitFlags start_sprite_animation(u32 animation, u32 index) {
    u32 sprite = call_getStructFrom2008450_sub_811A940(index).r1;

    call_sprite_setAnimation_sub_811A940(animation, sprite);
    call_sprite_loadAnimationData_sub_811A940(sprite);
    call_sprite_noShadow_sub_811A940(sprite);

    if (animation == ANIM_RESETS_UNK2C) {
        call_sprite_setUnk0x2c_result_sub_811A940 result = call_sprite_setUnk0x2c_sub_811A940(0, sprite);
        return exit_flags_from_callee(result.z, result.n, result.c, result.v);
    }

    ExitFlags flags = { animation, ANIM_RESETS_UNK2C, animation - ANIM_RESETS_UNK2C };
    return flags;
}

/* sub_811A940(r0 = animation, r1 = struct index) -> flags; r4 and r5 are preserved */
Next sub_811A940(void) {
    u32 savedR4 = R4, savedR5 = R5;
    ExitFlags flags = start_sprite_animation(R0, R1);
    R4 = savedR4;
    R5 = savedR5;
    SET_FLAGS_CMP(flags.cmpLhs, flags.cmpRhs);
    SET_FLAGS_NZ(flags.nzValue);
    RETURN_TO_CALLER();
}

/* ── sprite_makeUnscalableByIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline ObjectHeader *call_getStructFrom2008450_sprite_makeUnscalableByIndex(u32 index) {
    return G(ObjectHeader, lookup_struct_entry(index).address);
}

typedef struct { u32 r2, r3; bool c, v; } call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sprite_makeUnscalableByIndex;
/* register form: generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A has no typed C interface yet */
static inline call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sprite_makeUnscalableByIndex call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_makeUnscalableByIndex(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
    return (call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sprite_makeUnscalableByIndex){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Look up the sprite struct for `index`, then clear its scale counter and make it unscalable.
 * Returns r3 from the second call. The second call's wrapper overwrites r5, so the adapter
 * restores the entry values of r4 and r5 after this returns, as the original's pop does. */
static u32 make_sprite_unscalable_by_index(u32 index) {
    ObjectHeader *found = call_getStructFrom2008450_sprite_makeUnscalableByIndex(index);
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sprite_makeUnscalableByIndex cleared =
        call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sprite_makeUnscalableByIndex(found);
    return cleared.r3;
}

/* sprite_makeUnscalableByIndex(r0 = index) -> r3; r4 and r5 are restored to their entry values. */
Next sprite_makeUnscalableByIndex(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    R3 = make_sprite_unscalable_by_index(R0);
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── sub_811A978 ── */
/* Byte offset of the state index inside the entity struct. */
#define oEntity_StateOffset 8

/* Enter the state handler at handler_addr (a thumb code address from the table).
 * The handler takes the state index in r1 and the entity in r5. */
static void call_state_handler_sub_811A978(u32 handler_addr, u32 state, u32 entity) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler_addr;
    R1 = state;
    R5 = entity;
    GUEST_CALL_ADDR(handler_addr);
}

/* Look up the entity's current state in the handler table and run that handler.
 * The state byte is used directly as a byte offset into the table. */
static void run_entity_state_handler(S2008450 *entity) {
    u32 state = entity->CurState;
    u32 handler = off_811A98C[state / sizeof(*off_811A98C)];
    call_state_handler_sub_811A978(handler, state, (u32)(uintptr_t)entity);
}

/* sub_811A978: runs the handler for the entity in r5 (state index at +8). */
Next sub_811A978(void) {
    run_entity_state_handler(G(S2008450, R5));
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

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_entity_initSpriteAtSpawnPoint_811A998;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_entity_initSpriteAtSpawnPoint_811A998 call_sprite_loadAnimationData_entity_initSpriteAtSpawnPoint_811A998(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_entity_initSpriteAtSpawnPoint_811A998){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_entity_initSpriteAtSpawnPoint_811A998;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_entity_initSpriteAtSpawnPoint_811A998 call_sprite_noShadow_entity_initSpriteAtSpawnPoint_811A998(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_entity_initSpriteAtSpawnPoint_811A998){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_entity_initSpriteAtSpawnPoint_811A998(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_entity_initSpriteAtSpawnPoint_811A998;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_entity_initSpriteAtSpawnPoint_811A998 call_sprite_setPriority_8002E14_entity_initSpriteAtSpawnPoint_811A998(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_entity_initSpriteAtSpawnPoint_811A998){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_entity_initSpriteAtSpawnPoint_811A998(u32 r0, S2008450 *r5) {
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

typedef struct { u32 r3; bool c, v; } call_sprite_setCoordinates_result_entity_initSpriteAtSpawnPoint_811A998;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_entity_initSpriteAtSpawnPoint_811A998 call_sprite_setCoordinates_entity_initSpriteAtSpawnPoint_811A998(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_entity_initSpriteAtSpawnPoint_811A998){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_entity_tickStateHandlerAndSprite_811AA14_result;
/* register form: generated wrapper: entity_tickStateHandlerAndSprite_811AA14 has no typed C interface yet */
static inline call_entity_tickStateHandlerAndSprite_811AA14_result call_entity_tickStateHandlerAndSprite_811AA14(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_entity_tickStateHandlerAndSprite_811AA14_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* loc_8002774(a1 = r0, a2 = r1) has no generated wrapper, so it is called through its code address. */
static u32 call_loc_8002774(u32 a1, u32 a2) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = a1;
    R1 = a2;
    GUEST_CALL_ADDR(0x08002774u);
    return R0;
}

/* Sets up the sprite for an entity at its spawn point. The ctx_r* arguments are the
 * caller's values; they are passed unchanged to the state handler, which runs last. */
static void entity_initSpriteAtSpawnPoint(S2008450 *entity, u32 ctx_r6, u32 ctx_r7, u32 ctx_r8,
                                          u32 ctx_r9, u32 ctx_r11, u32 ctx_r12) {
    u32 animation;
    u32 slot_offset;
    u32 x;
    u32 y;
    call_sprite_loadAnimationData_result_entity_initSpriteAtSpawnPoint_811A998 anim;
    call_sprite_setCoordinates_result_entity_initSpriteAtSpawnPoint_811A998 coords;

    entity->Flags = 0x23;                              /* entity state = 0x23 */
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
    call_entity_tickStateHandlerAndSprite_811AA14(A_byte_811A9F8, coords.r3, anim.r4, (u32)(uintptr_t)entity,
                                                  ctx_r6, ctx_r7, ctx_r8, ctx_r9, ctx_r11, ctx_r12);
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

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_entity_tickStateHandlerAndSprite_811AA14;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_entity_tickStateHandlerAndSprite_811AA14 call_sprite_loadAnimationData_entity_tickStateHandlerAndSprite_811AA14(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_entity_tickStateHandlerAndSprite_811AA14){ R2, R4, R5 };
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

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_entity_tickStateHandlerAndSprite_811AA14;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_entity_tickStateHandlerAndSprite_811AA14 call_sprite_update_entity_tickStateHandlerAndSprite_811AA14(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_entity_tickStateHandlerAndSprite_811AA14){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls one entry of the state-handler table. The original sets r0 = handler
 * address and r1 = table address before `bx r0`. */
static void call_state_handler_entity_tickStateHandlerAndSprite_811AA14(u32 handler, u32 table) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table;
    GUEST_CALL_ADDR(handler);
}

/* Runs the entity's state handler (selected by the byte at +9, used as a raw
 * byte offset into the table). If the current state differs from the state
 * the sprite is showing (byte at +0xC), switches the sprite's animation and
 * palette bank. Always finishes by updating the sprite. */
static void tick_entity_state_and_sprite(S2008450 *entity) {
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

/* ── sub_811AA4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_getPlayerCurState_8137884 has no typed C interface yet */
static inline u32 call_battle_getPlayerCurState_8137884(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getPlayerCurState_8137884);
    return R0;
}

typedef struct { u32 r0; } call_chatbox_getTextScriptPointerByIndex_804A24C_result;
/* register form: generated wrapper: chatbox_getTextScriptPointerByIndex_804A24C has no typed C interface yet */
static inline call_chatbox_getTextScriptPointerByIndex_804A24C_result call_chatbox_getTextScriptPointerByIndex_804A24C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getTextScriptPointerByIndex_804A24C);
    return (call_chatbox_getTextScriptPointerByIndex_804A24C_result){ R0 };
}

/* sub_811AA4C: shows the player's text for one battle slot.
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
    R2 = LD32(A_off_811AA90 + tableOffset);     /* text buffer pointer */
    R3 = LD32(A_byte_811AAA0 + tableOffset);    /* render mode */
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
    GUEST_CALL_ADDR(A_textGfx_renderScriptToBuffer_3006B94 + 1);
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
Next sub_811AA4C(void) {
    SavedRegs_sub_811AA4C saved = {R4, R5, R6, R7, LR};
    show_player_text(G(S2008450, R5));
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    LR = saved.lr;
    RETURN_TO_CALLER();
}

/* ── sub_811AAB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_sub_811AAB8;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_sub_811AAB8 call_sprite_queueOamEntryThunk_802FE28_sub_811AAB8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_sub_811AAB8){ R4, R5, R6, R7 };
}

enum {
    ROW_SPRITE_COUNT = 8,
    ROW_SPRITE_X_STEP = 8 << 16,   /* 8 pixels in the X field of attr0/attr1 */
    ROW_SPRITE_TILE_STEP = 2,
    ROW_SPRITE_LIST_POSITION = 5,
    OBJECT_ROW_INDEX = 3           /* byte of the object that selects the row */
};

/* Queue the 8 sprites of one horizontal strip; the object chooses which of the
 * three strips (screen position and first tile) is drawn.
 * Returns the tile step, which the original leaves in r0. */
static u32 queue_sprite_strip(Rec_queue_sprite_strip_object *object) {
    u32 row = object->unk_03;
    u32 attr2 = byte_811AB00[row];
    u32 attr01 = byte_811AAEC[row];

    for (s32 i = 0; i < ROW_SPRITE_COUNT; i++) {
        call_sprite_queueOamEntryThunk_802FE28_sub_811AAB8(attr01, attr2, 0, ROW_SPRITE_LIST_POSITION);
        attr01 += ROW_SPRITE_X_STEP;
        attr2 += ROW_SPRITE_TILE_STEP;
    }
    return ROW_SPRITE_TILE_STEP;
}

/* sub_811AAB8(r5 = object) -> r0; flags as left by the loop counter reaching 0 */
Next sub_811AAB8(void) {
    R0 = queue_sprite_strip(G(Rec_queue_sprite_strip_object, R5));
    SET_FLAGS_CMP(1, 1);
    RETURN_TO_CALLER();
}

/* ── sub_811AB0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811AB0C(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Clears the sprite's scale counter and makes it unscalable.
 * The wrapper call leaves r0-r7 and the flags as the callee sets them. */
static void sprite_make_unscalable(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811AB0C(sprite);
}

/* sub_811AB0C(r5 = sprite) -> returns to the caller, as the original's push/pop pc does.
 * The caller's return address is saved before the call and restored before returning. */
Next sub_811AB0C(void) {
    u32 return_address = LR;
    sprite_make_unscalable(G(S2008450, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── sprite_setSubEntryPaletteBankFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object, u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_sprite_setSubEntryPaletteBankFromTable(u32 bank, ObjectHeader *r5) {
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
    call_sprite_setSubEntryPaletteBank_800304A_sprite_setSubEntryPaletteBankFromTable(palette_bank, (ObjectHeader *)entry);
}

Next sprite_setSubEntryPaletteBankFromTable(void) {
    sprite_apply_palette_bank_from_table(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811AB5C ── */
/* Sprite resource handler table at off_811AB70. The object's byte at +8 selects
 * the entry as a raw byte offset from the table, as the original does. */

/* Calls the handler through its code address with the resource index in r1.
 * r5 and the other input registers pass through untouched. */
static void call_sprite_resource_handler(u32 handler, u32 index) { /* register form: calls through a guest code address (noted by the tool) */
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

/* sub_811AB5C: dispatches through the object's resource handler table.
 * Input r5 is the object; the handler's return values are passed through unchanged. */
Next sub_811AB5C(void) {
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

typedef struct { u32 r2, r4; S2008450 *r5; } call_sprite_loadAnimationData_result_object_initSpriteResource8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initSpriteResource8 call_sprite_loadAnimationData_object_initSpriteResource8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initSpriteResource8){ R2, R4, G(S2008450, R5) };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_object_initSpriteResource8;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_object_initSpriteResource8 call_sprite_noShadow_object_initSpriteResource8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_object_initSpriteResource8){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_object_initSpriteResource8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_object_initSpriteResource8;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initSpriteResource8 call_sprite_setPriority_8002E14_object_initSpriteResource8(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initSpriteResource8){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initSpriteResource8(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteResource8;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteResource8 call_sprite_setSubEntryPaletteBank_800304A_object_initSpriteResource8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteResource8){ R2 };
}

typedef struct { u32 r3; } call_sprite_setSubRecordFieldA_8003060_result_object_initSpriteResource8;
/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline call_sprite_setSubRecordFieldA_8003060_result_object_initSpriteResource8 call_sprite_setSubRecordFieldA_8003060_object_initSpriteResource8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
    return (call_sprite_setSubRecordFieldA_8003060_result_object_initSpriteResource8){ R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_object_stepSpriteResource8_result;
/* register form: generated wrapper: object_stepSpriteResource8 has no typed C interface yet */
static inline call_object_stepSpriteResource8_result call_object_stepSpriteResource8(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_object_stepSpriteResource8_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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
    obj->Flags = 0x23;                                   /* object type tag */
    guest_loc_8002774(8, A_unk_2024E8C);

    call_sprite_setAnimation_object_initSpriteResource8(0, (u32)(uintptr_t)obj);
    call_sprite_loadAnimationData_result_object_initSpriteResource8 anim = call_sprite_loadAnimationData_object_initSpriteResource8((u32)(uintptr_t)obj);
    obj = anim.r5;

    call_sprite_noShadow_object_initSpriteResource8((u32)(uintptr_t)obj);
    call_sprite_setPalette_object_initSpriteResource8(0, (u32)(uintptr_t)obj);
    call_sprite_setPriority_8002E14_object_initSpriteResource8(2, obj);
    call_slotList_storeHalfwordAndClearField_800306C_object_initSpriteResource8(0, obj);

    call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteResource8 bank =
        call_sprite_setSubEntryPaletteBank_800304A_object_initSpriteResource8(0, (u32)(uintptr_t)obj);
    call_sprite_setSubRecordFieldA_8003060_result_object_initSpriteResource8 field =
        call_sprite_setSubRecordFieldA_8003060_object_initSpriteResource8(2, (u32)(uintptr_t)obj);

    obj->CurState = 4;                                  /* set the resource's status field */

    call_object_stepSpriteResource8(bank.r2, field.r3, anim.r4, (u32)(uintptr_t)obj,
                                    r6, r7, r8, r9, r11, r12);
}

/* The last callee's registers and flags are left in place by its wrapper. */
Next object_initSpriteResource8(void) {
    init_sprite_resource8(G(S2008450, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── object_stepSpriteResource8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_object_stepSpriteResource8;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_stepSpriteResource8 call_sprite_update_object_stepSpriteResource8(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_stepSpriteResource8){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object state byte at +0: 1 when the 16-bit field at +0xC equals 0x80, else 0x23. */
#define SPRITE_STATE_DONE   1
#define SPRITE_STATE_ACTIVE 0x23

/* Calls the guest handler at code address `handler`. R5 (the object) is left
 * unchanged, so the handler sees the same object. */
static void call_sprite_handler_object_stepSpriteResource8(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Updates the sprite-resource object: sets its state byte, runs the handler
 * selected by the byte at +9 unless the state is DONE, then steps the sprite. */
static void step_sprite_resource8(S2008450 *object) {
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
typedef struct { u32 r0, r7; } call_sub_803DD60_result;
/* register form: generated wrapper: sub_803DD60 has no typed C interface yet */
static inline call_sub_803DD60_result call_sub_803DD60(void) {
    GUEST_CALL(sub_803DD60);
    return (call_sub_803DD60_result){ R0, R7 };
}

u32 battle_getPlayerCurState(u32 playerIndex);
/* generated wrapper: battle_getPlayerCurState_8137884 calls its typed function battle_getPlayerCurState directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerCurState_8137884_submenu_renderFolderName(u32 playerIndex) {
    return battle_getPlayerCurState(playerIndex);
}

typedef struct { u32 r0, r5; } call_chatbox_getTextScriptPointerByIndex_804A24C_result_submenu_renderFolderName;
/* register form: generated wrapper: chatbox_getTextScriptPointerByIndex_804A24C has no typed C interface yet */
static inline call_chatbox_getTextScriptPointerByIndex_804A24C_result_submenu_renderFolderName call_chatbox_getTextScriptPointerByIndex_804A24C_submenu_renderFolderName(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getTextScriptPointerByIndex_804A24C);
    return (call_chatbox_getTextScriptPointerByIndex_804A24C_result_submenu_renderFolderName){ R0, R5 };
}

/* submenu_renderFolderName: draws the folder-name row of the folder submenu.
 * Picks a text script from the menu state, then renders it into the buffer
 * selected by the folder index. r4 and r5 are restored by the adapter. */

#define MENU_FOLDER_INDEX_OFS  0x3    /* byte: folder index (0..2) */
#define MENU_STATE_OFS         0x9    /* byte: set to 4 when this row draws */
#define MENU_ITEM_COUNT_OFS    0xC    /* halfword: low 15 bits = item count */
#define ITEM_COUNT_MASK        0x7FFF

/* Calls textGfx_renderScriptToBuffer. Its arguments are r0 = script, r2 and
 * r3 = the two row tables, r4 = 8 (width), r5 = 1, r6 = palette, r7 = 0.
 * Returns the callee's r0; r1-r3 and the flags are left as the callee sets them. */
static u32 render_script_to_buffer(u32 script, u32 row_a, u32 row_b) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = script;
    R2 = row_a;
    R3 = row_b;
    R4 = 8;
    R5 = 1;
    R6 = A_dword_86B7AE0;
    R7 = 0;
    GUEST_CALL_ADDR(A_textGfx_renderScriptToBuffer_3006B94 + 1);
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
    if (call_sub_803DD60().r0 != 0)
        script = A_unk_20270EC;

    count = menu->ItemCount & ITEM_COUNT_MASK;
    if (count == 0) {
        /* Empty folder: fixed placeholder text */
        script = A_byte_811AC9C;
    } else if (menu->ListIndex == 0) {
        /* First folder: text comes from the chatbox for the current player state.
         * The chatbox call may change r5 (menu), so take it from the result. */
        index = count - 1;
        state = call_battle_getPlayerCurState_8137884_submenu_renderFolderName(index);
        if ((s32)state >= 0x22)
            index = 2;
        chat = call_chatbox_getTextScriptPointerByIndex_804A24C_submenu_renderFolderName(index);
        script = chat.r0;
        menu = G(S2008450, chat.r5);
    }

    /* Reread the folder index: the calls above may have changed it */
    folder = menu->ListIndex;
    offset = folder << 2;
    return render_script_to_buffer(script,
                                   off_811AC6C[offset / sizeof(*off_811AC6C)],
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
typedef struct { u32 r0, r1; } call_sprite_getCoordinates_result_sprite_queueHorizontalStrip;
/* register form: generated wrapper: sprite_getCoordinates has no typed C interface yet */
static inline call_sprite_getCoordinates_result_sprite_queueHorizontalStrip call_sprite_getCoordinates_sprite_queueHorizontalStrip(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getCoordinates);
    return (call_sprite_getCoordinates_result_sprite_queueHorizontalStrip){ R0, R1 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueHorizontalStrip;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueHorizontalStrip call_sprite_queueOamEntryThunk_802FE28_sprite_queueHorizontalStrip(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueHorizontalStrip){ R4, R5, R6, R7 };
}

enum {
    STRIP_SPRITE_COUNT = 8,
    STRIP_X_OFFSET = 0x20,          /* strip starts this far left of the object */
    STRIP_Y_OFFSET = 8,             /* and this far above it */
    STRIP_X_STEP = 8,               /* pixels between neighbouring entries */
    STRIP_TILE_STEP = 2,            /* tile number advance per entry */
    STRIP_ATTR0_WIDE = 0x8000       /* OAM attr0 shape: horizontal */
};

/* Queue a horizontal row of eight sprites around the object's screen position.
 * The byte at object + 3 selects the row's first attr2 (tile/palette) word. */
static void queue_horizontal_strip(S2008450 *object) {
    call_sprite_getCoordinates_result_sprite_queueHorizontalStrip pos = call_sprite_getCoordinates_sprite_queueHorizontalStrip((u32)(uintptr_t)object);
    u32 x = pos.r0 - STRIP_X_OFFSET;
    u32 y = pos.r1 - STRIP_Y_OFFSET;
    u32 attr01 = STRIP_ATTR0_WIDE | (x << 16) | y;

    u32 variant = object->ListIndex;
    u32 attr2 = byte_811ACF0[variant];

    for (s32 i = 0; i < STRIP_SPRITE_COUNT; i++) {
        call_sprite_queueOamEntryThunk_802FE28_sprite_queueHorizontalStrip(attr01, attr2, 0, 3);
        attr01 += STRIP_X_STEP << 16;   /* x lives in the upper halfword */
        attr2 += STRIP_TILE_STEP;
    }
}

/* sprite_queueHorizontalStrip(r5 = object) */
Next sprite_queueHorizontalStrip(void) {
    queue_horizontal_strip(G(S2008450, R5));
    R0 = STRIP_TILE_STEP;       /* left in r0 by the last loop iteration */
    SET_FLAGS_CMP(1, 1);        /* final loop-counter decrement: 1 - 1 */
    RETURN_TO_CALLER();
}

/* ── sub_811ACFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_811ACFC;
/* register form: generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A has no typed C interface yet */
static inline call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_811ACFC call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811ACFC(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
    return (call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_811ACFC){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_811ACFC: push {lr}; bl sprite_clearScaleCounterAndMakeUnscalable_804668A; pop {pc}.
 * The callee does the work with r5 as its argument and leaves r0-r7 and the flags
 * as they are. Afterwards this function returns to the address it was called from. */
static void sprite_clear_scale_and_return(S2008450 *r5) {
    /* Callee's results (r0-r7, flags) are already in the guest registers. */
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811ACFC(r5);
}

/* sub_811ACFC(r5 = sprite, lr = return address) */
Next sub_811ACFC(void) {
    /* The bl inside the wrapper overwrites LR, so save the return address first. */
    u32 return_addr = LR;
    sprite_clear_scale_and_return(G(S2008450, R5));
    /* Note: the original leaves LR at the bl's return address (0x811AD03) and pops
     * the saved value into pc. Restoring LR here only matches the return target,
     * not the final LR value. */
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── e_setEntryValue0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_getStructFrom2008450_result_e_setEntryValue0C;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_e_setEntryValue0C call_getStructFrom2008450_e_setEntryValue0C(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_e_setEntryValue0C){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Look up the struct for `index` via getStructFrom2008450. If the lookup succeeded
 * (Z clear), store `value` as a halfword at +0xC and clear the byte at +9.
 * Returns the lookup result so the adapter can hand back r1 and r2. */
static call_getStructFrom2008450_result_e_setEntryValue0C set_entry_value_0C(u32 value, u32 index) {
    call_getStructFrom2008450_result_e_setEntryValue0C found = call_getStructFrom2008450_e_setEntryValue0C(index);
    if (!found.z) {
        ST16(found.r1 + 0xC, value);
        ST8(found.r1 + 9, 0);
    }
    return found;
}

/* e_setEntryValue0C(r0 = value, r2 = index) -> r1 = entry pointer, r2 = lookup result */
Next e_setEntryValue0C(void) {
    call_getStructFrom2008450_result_e_setEntryValue0C found = set_entry_value_0C(R0, R2);
    R1 = found.r1;
    R2 = found.r2;
    RETURN_TO_CALLER();
}

/* ── object_setPositionIfEntryActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { BattleObject *address; bool z; } call_getStructFrom2008450_result_object_setPositionIfEntryActive;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_object_setPositionIfEntryActive call_getStructFrom2008450_object_setPositionIfEntryActive(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_object_setPositionIfEntryActive){ G(BattleObject, result.address), result.flagByte == 0 };
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_setCoordinates_object_setPositionIfEntryActive(u32 x, u32 y, BattleObject *sprite) {
    return set_sprite_coordinates(x, y, sprite).block;
}

/* Set the sprite coordinates for an active entry.
 * Inactive entries leave the previous sprite block value unchanged. */
static u32 set_position_if_entry_active(u32 x, u32 y, u32 entry_index, u32 previous_block) {
    call_getStructFrom2008450_result_object_setPositionIfEntryActive entry =
        call_getStructFrom2008450_object_setPositionIfEntryActive(entry_index);

    if (entry.z)
        return previous_block;

    return call_sprite_setCoordinates_object_setPositionIfEntryActive(x, y, entry.address);
}

/* object_setPositionIfEntryActive(r0 = x, r1 = y, r2 = entry index) -> r3 */
Next object_setPositionIfEntryActive(void) {
    u32 caller_r5 = R5;
    R3 = set_position_if_entry_active(R0, R1, R2, R3);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_shrinkStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sprite_setScaleParameters_result_sprite_shrinkStep;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result_sprite_shrinkStep call_sprite_setScaleParameters_sprite_shrinkStep(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result_sprite_shrinkStep){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_sprite_makeUnscalable_result_sprite_shrinkStep;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result_sprite_shrinkStep call_sprite_makeUnscalable_sprite_shrinkStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result_sprite_shrinkStep){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_shrinkStep: 0811AE04-0811AE2C. Shrinks a sprite's scale by 0x30 per step,
 * stopping at 0x40. Once it reaches 0x40 it makes the sprite unscalable and clears
 * the byte at +9. Returns r0 (the scale, or 0 if unscalable) plus the flags the original
 * leaves behind: CMP operands for C/V and a value for N/Z. */

#define SPRITE_SCALE_OFFSET   0x10  /* scale byte shrunk each step */
#define SPRITE_UNSCALE_OFFSET 0x09  /* cleared once the sprite becomes unscalable */
#define SPRITE_SHRINK_STEP    0x30  /* amount subtracted from the scale per step */
#define SPRITE_NORMAL_SCALE   0x40  /* scale at which shrinking stops */

typedef struct {
    u32 left;   /* SET_FLAGS_CMP(left, right) */
    u32 right;
} CmpOperands_sprite_shrinkStep;

typedef struct {
    u32 r0;
    CmpOperands_sprite_shrinkStep cmp;  /* sets C and V (and N/Z, which nzValue then overrides) */
    u32 nzValue;      /* SET_FLAGS_NZ value, applied after the compare */
} ShrinkStepResult;

/* CMP operands that produce carry c and overflow v when the result is zero is not
 * needed here: the compare only fixes C and V, and nzValue fixes N and Z after. */
static CmpOperands_sprite_shrinkStep carry_overflow_operands(bool carry, bool overflow) {
    CmpOperands_sprite_shrinkStep ops;
    if (carry && overflow) {
        ops.left = 0x80000000u; ops.right = 1;
    } else if (carry) {
        ops.left = 0; ops.right = 0;
    } else if (overflow) {
        ops.left = 0x7FFFFFFFu; ops.right = 0x80000000u;
    } else {
        ops.left = 0; ops.right = 1;
    }
    return ops;
}

static ShrinkStepResult sprite_shrink_step(u32 sprite) {
    ShrinkStepResult out;

    /* Shrink the scale by one step, never going below the normal scale. */
    s32 scale = (s32)LD8(sprite + SPRITE_SCALE_OFFSET) - SPRITE_SHRINK_STEP;
    if (scale <= SPRITE_NORMAL_SCALE)
        scale = SPRITE_NORMAL_SCALE;
    ST8(sprite + SPRITE_SCALE_OFFSET, (u8)scale);

    call_sprite_setScaleParameters_sprite_shrinkStep(0, SPRITE_NORMAL_SCALE, (u32)scale, sprite);

    /* Reload the scale, since the callee may have changed it. */
    u32 scaleNow = LD8(sprite + SPRITE_SCALE_OFFSET);
    if (scaleNow != SPRITE_NORMAL_SCALE) {
        /* Still shrinking: flags come from comparing the scale with 0x40. */
        out.r0 = scaleNow;
        out.cmp.left = scaleNow;
        out.cmp.right = SPRITE_NORMAL_SCALE;
        out.nzValue = scaleNow - SPRITE_NORMAL_SCALE;
        return out;
    }

    /* Fully shrunk: make it unscalable and clear the flag byte. The original then
     * runs MOVS r0,#0, which sets N/Z but keeps the C/V left by the callee. */
    struct {
        bool c;
        bool v;
    } unscalable = { 0, 0 };
    {
        call_sprite_makeUnscalable_result_sprite_shrinkStep made = call_sprite_makeUnscalable_sprite_shrinkStep(sprite);
        unscalable.c = made.c;
        unscalable.v = made.v;
    }
    ST8(sprite + SPRITE_UNSCALE_OFFSET, 0);

    out.r0 = 0;
    out.cmp = carry_overflow_operands(unscalable.c, unscalable.v);
    out.nzValue = 0;
    return out;
}

/* sprite_shrinkStep(r5 = sprite) -> r0, flags */
Next sprite_shrinkStep(void) {
    S2008450 *sprite = G(S2008450, R5);
    ShrinkStepResult res = sprite_shrink_step((u32)(uintptr_t)sprite);
    R0 = res.r0;
    SET_FLAGS_CMP(res.cmp.left, res.cmp.right);
    SET_FLAGS_NZ(res.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_runObjectStateHandler_811B1EC ── */
/* battle_runObjectStateHandler_811B1EC: 0811B1EC-0811B20C THUMB, bn6f asm32.s:28170
 * Calls the object's state handler. The byte at object+8 is a byte offset into
 * the 32-bit handler table at off_811B200, not an index, so the entry is read
 * as LD32(table + offset). That code address is called with the object in r5. */

/* Calls guest code at a code address (the original's mov lr, pc; bx rN). */
static void call_code_address(u32 code_address) { /* register form: calls through a guest code address (noted by the tool) */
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
    obj->Flags = 0x23;                                  /* obj->state = 0x23 */

    u32 kind = obj->Param1;
    init_gui_sprite_sub_811B20C(9, off_811B278[kind]); /* unk_2020484 / unk_202458C */

    /* Animation: 0 when the kind byte is clear; otherwise 2 once byte_203778C
     * is set, else 1. The kind byte is re-read after the sprite init call,
     * exactly as the original does. */
    kind = obj->Param1;
    u32 anim;
    if (kind == 0) {
        anim = 0;
    } else if (unk_2037780.unk_0C != 0) {      /* byte_203778C */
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
    obj->CurState = 4;                                 /* obj->field08 = 4 */
    obj->Animation = 0;                               /* obj->field0C = 0 */
    sprite_object_update_animation();
}

/* setupGuiObjectSprite_811B20C(r4, r5 = object, r6, r7, lr): no result of its own; flags and
 * r0-r3 are left exactly as the final callee leaves them. */
Next setupGuiObjectSprite_811B20C(void) {
    setup_object_sprite(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_objectUpdateAnimation_811B284 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 sprite_update_animation(S2008450 *sprite_ptr);
/* generated wrapper: sprite_submenuUpdateAnimAndPos_811B298 calls its typed function sprite_update_animation directly (C values, no guest registers) */
static inline S2008450 *call_sprite_submenuUpdateAnimAndPos_811B298(S2008450 *sprite_ptr) {
    sprite_update_animation(sprite_ptr);
    return sprite_ptr;
}

typedef struct {
    u32 result0, result1, result2, result3, result4;
    u32 sprite;
    bool zero, negative, carry, overflow;
} call_sprite_update_result_sprite_objectUpdateAnimation_811B284;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_objectUpdateAnimation_811B284 call_sprite_update_sprite_objectUpdateAnimation_811B284(S2008450 *sprite) {
    R5 = (u32)(uintptr_t)sprite;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_objectUpdateAnimation_811B284){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Values the entry point hands back: the sprite pointer after the update,
 * and the two values the update leaves behind in r2 and r3. */
typedef struct {
    u32 sprite;
    u32 updateResult2;
    u32 updateResult3;
} ObjectAnimationResult;

/* Animate the sprite, then run its per-frame update. */
static ObjectAnimationResult sprite_object_update_animation_sprite_objectUpdateAnimation_811B284(S2008450 *sprite) {
    S2008450 *animatedSprite = call_sprite_submenuUpdateAnimAndPos_811B298(sprite);
    call_sprite_update_result_sprite_objectUpdateAnimation_811B284 update =
        call_sprite_update_sprite_objectUpdateAnimation_811B284(animatedSprite);
    return (ObjectAnimationResult){ update.sprite, update.result2, update.result3 };
}

/* Entry point: the sprite pointer comes in the object register and the update's
 * r2/r3 results are written back. The object register is restored to its entry
 * value, as the original leaves it. */
Next sprite_objectUpdateAnimation_811B284(void) {
    u32 entrySprite = R5;
    ObjectAnimationResult result = sprite_object_update_animation_sprite_objectUpdateAnimation_811B284(G(S2008450, entrySprite));
    R2 = result.updateResult2;
    R3 = result.updateResult3;
    R5 = entrySprite;
    RETURN_TO_CALLER();
}

/* ── battle_objectStateClearSpriteScale_811B290 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_objectStateClearSpriteScale_811B290(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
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
/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_set_animation(u8 mode) {
    R0 = mode;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_load_animation_data(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void call_no_shadow(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_setCoordinates outside this file, which has no typed C interface yet */
static void call_set_coordinates(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(sprite_setCoordinates);
}

/* Update a sprite's animation and position.
 * sprite_ptr: address of the sprite object (R5 from caller).
 *   offset 4  – sprite type (index into per-type data/coordinate tables)
 *   offset 0xC – current animation index
 * Returns the coordinate-table base for this type (left in R2 for the caller). */
u32 sprite_update_animation(S2008450 *sprite_ptr) {
    u8 type = sprite_ptr->Param1;
    Rec_sprite_update_animation_data_ptr *data_ptr = off_811B2E4[type];

    /* Types other than the default may need their animation swapped */
    if (type != 0) {
        u8 target = data_ptr->unk_0C;
        if (sprite_ptr->Animation != target) {
            sprite_ptr->Animation = target;
            /* Mode 2 = normal switch; mode 1 = reset (used when target index is 0) */
            call_set_animation(target == 0 ? 1 : 2);
            call_load_animation_data();
            call_no_shadow();
        }
    }

    /* Pick the x-coordinate from the type's table, indexed by the data struct's animation */
    u32 *coord_table = off_811B2F0[type];
    u32 x = coord_table[(u32)data_ptr->unk_0C];
    call_set_coordinates(x, 0x20);

    return (u32)(uintptr_t)coord_table;
}

/* sprite_submenuUpdateAnimAndPos_811B298(r5 = sprite ptr) -> r2 = coord table base */
Next sprite_submenuUpdateAnimAndPos_811B298(void) {
    R2 = sprite_update_animation(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_startAnimNoShadow_811B314 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { ObjectHeader *address; u32 offset; bool z; } call_getStructFrom2008450_result;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result){ G(ObjectHeader, result.address), result.offset, result.flagByte == 0 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_811B314(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4; ObjectHeader *r5; } call_sprite_loadAnimationData_result_sub_811B314;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811B314 call_sprite_loadAnimationData_sub_811B314(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811B314){ R2, R4, G(ObjectHeader, R5) };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_811B314(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Registers the original leaves behind for the caller: r2 (result) plus
 * r4/r5, which the original restores from its stack on every path. */
typedef struct {
    u32 r2;
    u32 r4;
    u32 r5;
} SpriteSetupRegs;

/* Flag bit in the struct's first byte that marks an entry to skip. */
#define STRUCT_FLAG_SKIP 0x08u

/* Sets up the sprite animation for the struct found under structKey.
 * spriteArg is the original's r1 on entry; savedR4 and savedR5 are the
 * entry values of r4 and r5, which the original restores on return. */
static SpriteSetupRegs setup_sprite_animation(u32 structKey, u32 spriteArg,
                                              u32 savedR4, u32 savedR5) {
    SpriteSetupRegs out;
    call_getStructFrom2008450_result found = call_getStructFrom2008450(structKey);

    out.r2 = found.offset;
    out.r4 = savedR4;
    out.r5 = savedR5;

    /* Nothing found: leave the sprite alone. */
    if (found.z)
        return out;

    /* Entries with the skip flag set get no animation. */
    if (found.address->Flags & STRUCT_FLAG_SKIP) {
        out.r2 = 8;
        return out;
    }

    call_sprite_setAnimation_sub_811B314(spriteArg, found.address);
    call_sprite_loadAnimationData_result_sub_811B314 anim = call_sprite_loadAnimationData_sub_811B314((u32)(uintptr_t)found.address);
    call_sprite_noShadow_sub_811B314(anim.r5);

    out.r2 = anim.r2;
    return out;
}

/* sprite_startAnimNoShadow_811B314(r0 = struct key, r1 = sprite arg) -> r2; r4 and r5 preserved */
Next sprite_startAnimNoShadow_811B314(void) {
    SpriteSetupRegs regs = setup_sprite_animation(R0, R1, R4, R5);
    R2 = regs.r2;
    R4 = regs.r4;
    R5 = regs.r5;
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
#define SAVE do { R0 = r0; R1 = r1; R6 = r6; LR = lr; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; r6 = R6; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r6 = R6, lr = LR;
L_0811B338:;
    /* 0811B338: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { u32 x_ = r0; R0 = r0; R1 = r1; R6 = r6; LR = lr;  GuestFn f_ = dispatch_fast(x_); if (f_) CALL_DIRECT(f_); else dispatch(x_);  r0 = R0; r1 = R1; r5 = R5; r6 = R6; lr = LR; if (__builtin_expect(cpu.ret != (u32)0x811B346, 0)) {  RET_MISMATCH(0x811B346); } }
    /* 0811B346: pop {pc} */
    { u32 a = SP;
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
static u32 submenuDispatchTypeUpdate_typed(u32 a2, u32 a3, u32 a4, u32 object_struct, u32 a7, u32 a8, u32 a9,
                                           u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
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
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811B35C:;
    /* 0811B35C: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { R0 = r0; R1 = r1; SYNC_SNAP(R5) LR = (u32)0x811B36A | 1u; CALL_LEAF(initGuiSprite_8002770, 0x811B36A); SYNC_CHECK(0x811B36A, R5); lr = LR; RET_ASSERT(0x811B36A); }
    /* 0811B36A: mov r0, #0 */
    r0 = 0;
    /* 0811B36C: bl sprite_setAnimation // (u8 a1) -> void */
    { R0 = r0; SYNC_SNAP(R1, R5) LR = (u32)0x811B370 | 1u; CALL_LEAF(sprite_setAnimation, 0x811B370); SYNC_CHECK(0x811B370, R1, R5); lr = LR; RET_ASSERT(0x811B370); }
    /* 0811B370: bl sprite_loadAnimationData // () -> void */
    {  SYNC_SNAP(R5) LR = (u32)0x811B374 | 1u; CALL_LEAF(sprite_loadAnimationData, 0x811B374); SYNC_CHECK(0x811B374, R5); lr = LR; RET_ASSERT(0x811B374); }
    /* 0811B374: bl sprite_noShadow // () -> void */
    {  SYNC_SNAP(R5) LR = (u32)0x811B378 | 1u; CALL_LEAF(sprite_noShadow, 0x811B378); SYNC_CHECK(0x811B378, R5); lr = LR; RET_ASSERT(0x811B378); }
    /* 0811B378: mov r0, #0 */
    r0 = 0;
    /* 0811B37A: bl sprite_setPriority_8002E14 */
    { R0 = r0; SYNC_SNAP(R5) LR = (u32)0x811B37E | 1u; CALL_LEAF(sprite_setPriority_8002E14, 0x811B37E); SYNC_CHECK(0x811B37E, R5); r1 = R1; lr = LR; RET_ASSERT(0x811B37E); }
    /* 0811B37E: ldr r0, off_811B3A8 // =0x210 */
    r0 = 0x210;
    /* 0811B380: bl slotList_storeHalfwordAndClearField_800306C */
    { R0 = r0; SYNC_SNAP(R1, R5) LR = (u32)0x811B384 | 1u; CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811B384); SYNC_CHECK(0x811B384, R1, R5); lr = LR; RET_ASSERT(0x811B384); }
    /* 0811B384: mov r0, #2 */
    r0 = 2;
    /* 0811B386: bl sprite_setSubRecordFieldA_8003060 */
    { R0 = r0; SYNC_SNAP(R1, R5) LR = (u32)0x811B38A | 1u; CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811B38A); SYNC_CHECK(0x811B38A, R1, R5); lr = LR; RET_ASSERT(0x811B38A); }
    /* 0811B38A: mov r0, #0xa */
    r0 = 0xA;
    /* 0811B38C: bl sprite_setSubEntryPaletteBank_800304A */
    { R0 = r0; SYNC_SNAP(R5) LR = (u32)0x811B390 | 1u; CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811B390); SYNC_CHECK(0x811B390, R5); r1 = R1; lr = LR; RET_ASSERT(0x811B390); }
    /* 0811B390: mov r0, #0 */
    r0 = 0;
    /* 0811B392: bl sprite_setPalette // (int pallete) -> void */
    { R0 = r0; SYNC_SNAP(R1, R5) LR = (u32)0x811B396 | 1u; CALL_LEAF(sprite_setPalette, 0x811B396); SYNC_CHECK(0x811B396, R1, R5); lr = LR; RET_ASSERT(0x811B396); }
    /* 0811B396: mov r0, #4 */
    r0 = 4;
    /* 0811B398: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811B39A: mov r0, #0x20 */
    r0 = 0x20;
    /* 0811B39C: mov r1, #0x50 */
    r1 = 0x50;
    /* 0811B39E: bl sprite_setCoordinates */
    { R0 = r0; R1 = r1; SYNC_SNAP(R5) LR = (u32)0x811B3A2 | 1u; CALL_LEAF(sprite_setCoordinates, 0x811B3A2); SYNC_CHECK(0x811B3A2, R5); lr = LR; RET_ASSERT(0x811B3A2); }
    /* 0811B3A2: bl object_dispatchTypeUpdate */
    {   LR = (u32)0x811B3A6 | 1u; CALL_LEAF(object_dispatchTypeUpdate, 0x811B3A6);  r0 = R0; r1 = R1; r5 = R5; lr = LR; RET_ASSERT(0x811B3A6); }
    /* 0811B3A6: pop {pc} */
    { u32 a = SP;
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
#define SAVE do { R0 = r0; R1 = r1; LR = lr; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811B3B0:;
    /* 0811B3B0: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { u32 x_ = r0; R0 = r0; R1 = r1; LR = lr;  GuestFn f_ = dispatch_fast(x_); if (f_) CALL_DIRECT(f_); else dispatch(x_);  r0 = R0; r1 = R1; r5 = R5; lr = LR; if (__builtin_expect(cpu.ret != (u32)0x811B3BC, 0)) {  RET_MISMATCH(0x811B3BC); } }
    /* 0811B3BC: bl sprite_update */
    {  SYNC_SNAP(R5) LR = (u32)0x811B3C0 | 1u; CALL_LEAF(sprite_update, 0x811B3C0); SYNC_CHECK(0x811B3C0, R5); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x811B3C0); }
    /* 0811B3C0: pop {pc} */
    { u32 a = SP;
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
static u32 object_dispatchTypeUpdate_typed(u32 a2, u32 a3, u32 a4, u32 object_struct, u32 a6, u32 a7, u32 a8,
                                           u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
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

/* ── sub_811B3CC ── */
/*
 * sub_811B3CC: Proposed name: object_refreshSpriteFieldByType_811B3CC. Writes a per-type value from a small
 * table into the object's sprite field 0x2c to refresh its sprite
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811B3CC-0811B3EC THUMB, bn6f asm32.s:29210). Contract: inputs r5 r6 lr; outputs nz c v r0 r1 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811B3CC_typed) */
static Next L_sub_811B3CC(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r6 = R6; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, lr = LR;
L_0811B3CC:;
    /* 0811B3CC: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { R0 = r0; SYNC_SNAP(R1, R6) LR = (u32)0x811B3DA | 1u; CALL_LEAF(sprite_setUnk0x2c, 0x811B3DA); SYNC_CHECK(0x811B3DA, R1, R6); lr = LR; RET_ASSERT(0x811B3DA); }
    /* 0811B3DA: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_811B3CC);
    LR = return_address;
    return R0;
}

/*
 * sub_811B3CC(r5 = a5, r6 = a6) -> r0. The other results its contract lists (nz c v r1 r3 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_811B3CC(void) {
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
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0811B3EC:;
    /* 0811B3EC: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811B3EE: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {   LR = (u32)0x811B3F2 | 1u; CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811B3F2);  lr = LR; RET_ASSERT(0x811B3F2); }
    /* 0811B3F2: pop {pc} */
    { u32 a = SP;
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

    R0 = handler;        /* handlers expect their own entry address in r0 */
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 Result0, Result1, Result2, Result3, Result4, ObjectAddr; bool z, n, c, v; } call_sprite_update_result_sprite_updateWrapper_811B45C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_updateWrapper_811B45C call_sprite_update_sprite_updateWrapper_811B45C(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_updateWrapper_811B45C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tail-call wrapper: sprite_update runs on the object at object_addr, and its results
 * are left in the output registers for the caller. */
static void sprite_update_wrapper(S2008450 *object_addr) {
    call_sprite_update_sprite_updateWrapper_811B45C(object_addr);
}

/* Sprite update wrapper: runs sprite_update on the object at the given address and
 * passes its results straight back to the caller. */
Next sprite_updateWrapper_811B45C(void) {
    sprite_update_wrapper(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_clearSpriteScaleState_811B464 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_object_clearSpriteScaleState_811B464(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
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
/* register form: calls getStructFrom2008450 outside this file, which has no typed C interface yet.
 * Returns the struct pointer (R1) if found (Z clear), or 0 if not found. */
static BattleObject *lookup_struct(u32 sprite_id) {
    R0 = sprite_id;
    GUEST_CALL(getStructFrom2008450);
    if (ZERO_FLAG())
        return 0;
    return G(BattleObject, R1);
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_set_coords(u32 x, u32 y, BattleObject *struct_ptr) {
    set_sprite_coordinates(x, y, struct_ptr);
}

/* Look up the sprite by id; if found, set its screen coordinates. */
static void set_sprite_coords_if_found(u32 x, u32 y, u32 sprite_id) {
    BattleObject *struct_ptr = lookup_struct(sprite_id);
    if (struct_ptr == 0)
        return;
    call_sprite_set_coords(x, y, struct_ptr);
}

/* sprite_setCoordsIfExists_811B46C(r0 = x, r1 = y, r2 = sprite_id, r4-r7 preserved):
 * conditionally update a sprite's position. Outputs r1, r2 from callees;
 * r4, r5, r6 restored to input (pop in original); flags c, v from last callee. */
Next sprite_setCoordsIfExists_811B46C(void) {
    u32 saved_r5 = R5;
    set_sprite_coords_if_found(R0, R1, R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_petNaviDisplaySetEntryStatus_811B48C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { u8 *address; bool z; } call_getStructFrom2008450_result_sub_811B48C;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811B48C call_getStructFrom2008450_sub_811B48C(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811B48C){ G(u8, result.address), result.flagByte == 0 };
}

/* Store a status byte at the struct address returned by getStructFrom2008450:
 * 0x23 if flag is nonzero, else 1. Does nothing when the lookup sets Z. */
void store_status_byte(u32 flag, u32 target) {
    call_getStructFrom2008450_result_sub_811B48C found = call_getStructFrom2008450_sub_811B48C(target);
    if (found.z)
        return;
    u8 status = (flag != 0) ? 0x23 : 1;
    *found.address = status;
}

/* battle_petNaviDisplaySetEntryStatus_811B48C(r0 = flag, r1 = target). Clobbers only r0-r2, nz, c, v, lr.
 * r4-r7 are restored by the original's pop, so the adapter leaves them alone. */
Next battle_petNaviDisplaySetEntryStatus_811B48C(void) {
    store_status_byte(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sub_811B4AC ── */
/* Calls through a code address read from a jump table, with r0 = the address and r1 = the table index. */
/* register form: the call target comes from memory, so it is made through a code address. */
static void call_table_handler(u32 target, u32 index) {
    GUEST_CALL_ADDR(target);
}

/* Picks the handler from A_jt_811B4C0 using the byte at +8 of the object, then calls it.
 * The handler returns straight to our caller, so nothing is done afterwards. */
static void dispatch_object_handler_sub_811B4AC(S2008450 *object) {
    u32 index = object->CurState;
    u32 target = jt_811B4C0[index / sizeof(*jt_811B4C0)];
    call_table_handler(target, index);
}

/* sub_811B4AC: 0811B4AC-0811B4CC THUMB, bn6f asm32.s:29362
 * Dispatches on the object in r5. Results and flags come from the handler's own return. */
Next sub_811B4AC(void) {
    dispatch_object_handler_sub_811B4AC(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_initVariantRowSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_object_initVariantRowSprite;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_object_initVariantRowSprite call_initGuiSprite_8002770_object_initVariantRowSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_object_initVariantRowSprite){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_initVariantRowSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_initVariantRowSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initVariantRowSprite call_sprite_loadAnimationData_object_initVariantRowSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initVariantRowSprite){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_object_initVariantRowSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_object_initVariantRowSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initVariantRowSprite call_sprite_setPriority_8002E14_object_initVariantRowSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initVariantRowSprite){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initVariantRowSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_object_initVariantRowSprite;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initVariantRowSprite call_sprite_setSubEntryPaletteBank_800304A_object_initVariantRowSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initVariantRowSprite){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_object_initVariantRowSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setCoordinates_result_object_initVariantRowSprite;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_object_initVariantRowSprite call_sprite_setCoordinates_object_initVariantRowSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_object_initVariantRowSprite){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sprite_updateStateDispatch_result;
/* register form: generated wrapper: sprite_updateStateDispatch has no typed C interface yet */
static inline call_sprite_updateStateDispatch_result call_sprite_updateStateDispatch(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_sprite_updateStateDispatch_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Initialises a variant row sprite object at r5. The row index at +4 selects
 * the slot list entry, the palette bank, and the X offset for the sprite.
 * The original leaves r7..r12 untouched, so the adapter passes them through
 * to sprite_updateStateDispatch. */
static void init_variant_row_sprite(S2008450 *obj, u32 r7_in, u32 r8_in,
                                    u32 r9_in, u32 r11_in, u32 r12_in) {
    call_initGuiSprite_8002770_result_object_initVariantRowSprite gui;
    call_sprite_loadAnimationData_result_object_initVariantRowSprite anim;
    call_sprite_setCoordinates_result_object_initVariantRowSprite coords;
    u32 row_index, halfword_offset, slot_list_entry, r4, r6, r3;
    u16 x_offset;

    /* Mark the object as a variant row sprite. */
    obj->Flags = 0x23;

    gui = call_initGuiSprite_8002770_object_initVariantRowSprite(0x25, A_unk_2024290, (u32)(uintptr_t)obj);
    obj = G(S2008450, gui.r5);
    r6 = gui.r6;

    call_sprite_setAnimation_object_initVariantRowSprite(1, (u32)(uintptr_t)obj);

    anim = call_sprite_loadAnimationData_object_initVariantRowSprite((u32)(uintptr_t)obj);
    obj = G(S2008450, anim.r5);
    r4 = anim.r4;

    call_sprite_noShadow_object_initVariantRowSprite((u32)(uintptr_t)obj);
    call_sprite_setPriority_8002E14_object_initVariantRowSprite(3, (u32)(uintptr_t)obj);

    /* Slot list entry chosen by the row index at +4 (word table, 4 bytes each). */
    row_index = obj->Param1;
    slot_list_entry = off_811B530[row_index];
    call_slotList_storeHalfwordAndClearField_800306C_object_initVariantRowSprite(slot_list_entry, (u32)(uintptr_t)obj);

    /* Palette bank for this row. */
    row_index = obj->Param1;
    call_sprite_setSubEntryPaletteBank_800304A_object_initVariantRowSprite(row_index, (u32)(uintptr_t)obj);
    call_sprite_setSubRecordFieldA_8003060_object_initVariantRowSprite(3, (u32)(uintptr_t)obj);

    /* Reset the animation/state bytes. */
    obj->CurState = 4;
    obj->CurAction = 0;
    obj->CurPhase = 0;

    /* X offset for this row (halfword table, 2 bytes each), stored at +0x14. */
    row_index = obj->Param1;
    halfword_offset = row_index << 1;
    x_offset = byte_811B55C[halfword_offset / sizeof(*byte_811B55C)];
    obj->PosY = x_offset;

    coords = call_sprite_setCoordinates_object_initVariantRowSprite(0xB0, x_offset, (u32)(uintptr_t)obj);
    r3 = coords.r3;

    /* Final state update. r2 is the halfword offset, r3 the coordinate result,
     * r4 and r6 are the values the earlier calls returned. */
    call_sprite_updateStateDispatch(halfword_offset, r3, r4, (u32)(uintptr_t)obj, r6,
                                    r7_in, r8_in, r9_in, r11_in, r12_in);
}

Next object_initVariantRowSprite(void) {
    init_variant_row_sprite(G(S2008450, R5), R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sprite_updateStateDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sprite_updateFlashShader_result;
/* register form: generated wrapper: sprite_updateFlashShader has no typed C interface yet */
static inline call_sprite_updateFlashShader_result call_sprite_updateFlashShader(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_updateFlashShader);
    return (call_sprite_updateFlashShader_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_updateStateDispatch;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_updateStateDispatch call_sprite_update_sprite_updateStateDispatch(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_updateStateDispatch){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte offset of the sprite's state index within the sprite object. */
#define SPRITE_STATE_INDEX_OFFSET 9

/* Call the state handler at a code address (Thumb bit included, passed through
 * unchanged). The sprite stays in r5 for the handler. */
static void call_state_handler_sprite_updateStateDispatch(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Run the state handler selected by the sprite's state index, then the flash
 * shader update and the generic sprite update. The index is a byte offset into
 * the jump table, not a scaled entry number. The results come from
 * sprite_update, which its wrapper leaves in the output registers. */
static void sprite_run_state(S2008450 *sprite) {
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_sub_811B6E0_result;
/* register form: generated wrapper: sub_811B6E0 has no typed C interface yet */
static inline call_sub_811B6E0_result call_sub_811B6E0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_811B6E0);
    return (call_sub_811B6E0_result){ R2 };
}

typedef struct { u32 r2, r3, r4; S2008450 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battle_loadQueuedTextGlyph_result;
/* register form: generated wrapper: battle_loadQueuedTextGlyph has no typed C interface yet */
static inline call_battle_loadQueuedTextGlyph_result call_battle_loadQueuedTextGlyph(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_loadQueuedTextGlyph);
    return (call_battle_loadQueuedTextGlyph_result){ R2, R3, R4, G(S2008450, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4; S2008450 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_text_renderListEntry_result;
/* register form: generated wrapper: text_renderListEntry has no typed C interface yet */
static inline call_text_renderListEntry_result call_text_renderListEntry(u32 r5) {
    R5 = r5;
    GUEST_CALL(text_renderListEntry);
    return (call_text_renderListEntry_result){ R2, R3, R4, G(S2008450, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4; S2008450 *r5; u32 r6, r7; } call_battle_setupObjectSpriteFromEntry_result;
/* register form: generated wrapper: battle_setupObjectSpriteFromEntry has no typed C interface yet */
static inline call_battle_setupObjectSpriteFromEntry_result call_battle_setupObjectSpriteFromEntry(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_setupObjectSpriteFromEntry);
    return (call_battle_setupObjectSpriteFromEntry_result){ R1, R2, R3, R4, G(S2008450, R5), R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; S2008450 *r5; u32 r6, r7; bool c, v; } call_sprite_applyStateSpriteTransform_result;
/* register form: generated wrapper: sprite_applyStateSpriteTransform has no typed C interface yet */
static inline call_sprite_applyStateSpriteTransform_result call_sprite_applyStateSpriteTransform(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_applyStateSpriteTransform);
    return (call_sprite_applyStateSpriteTransform_result){ R1, R2, R3, R4, G(S2008450, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte offsets in the state object used by this handler. */
#define STATE_SPRITE_SETUP_FLAG 0xA   /* 0 = sprite setup pending, 4 = a setup step ran */
#define STATE_SPRITE_NEXT_STATE 0x9   /* next state value, set to 4 once setup completes */

/* Runs the sprite setup pipeline once the object is flagged. Returns 4 when the
 * setup flag was clear (the flag is set to 4), otherwise 0 after the pipeline ran
 * and the flag was cleared. */
static u32 run_state_sprite_setup(S2008450 *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = 4;
        return 4;
    }

    call_sub_811B6E0((u32)(uintptr_t)obj);
    /* Each step may hand back the object pointer in r5; carry it forward. */
    obj = call_battle_loadQueuedTextGlyph(obj).r5;
    obj = call_text_renderListEntry((u32)(uintptr_t)obj).r5;
    obj = call_battle_setupObjectSpriteFromEntry(obj).r5;
    obj = call_sprite_applyStateSpriteTransform((u32)(uintptr_t)obj).r5;

    obj->CurAction = 4;
    obj->CurPhase = 0;
    return 0;
}

/* battle_stateSpriteSetupHandler (0811B594): r5 = state object -> r0.
 * Flags: N/Z from the returned r0 (4 or 0). C and V are left as the last
 * callee set them; the zero path makes no call and leaves them unchanged. */
Next battle_stateSpriteSetupHandler(void) {
    R0 = run_state_sprite_setup(G(S2008450, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_811B5C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_copy_field_to_record_record *r0; bool c, v; } call_sub_811B984_result_sub_811B5C0;
/* register form: generated wrapper: sub_811B984 has no typed C interface yet */
static inline call_sub_811B984_result_sub_811B5C0 call_sub_811B984_sub_811B5C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_811B984);
    return (call_sub_811B984_result_sub_811B5C0){ G(Rec_copy_field_to_record_record, R0), CARRY_FLAG(), OVERFLOW_FLAG() };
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

/* Two results of the copy: the record that sub_811B984 returned, and the value copied into it. */
typedef struct {
    u32 record;
    u32 value;
} CopyResult;

/* Runs the handler selected by the object's slot byte, builds the record for the object,
 * and stores the object's signed halfword at +0x14 into the record at +0xE. */
static CopyResult copy_field_to_record(S2008450 *obj) {
    u32 slot = obj->CurPhase;                      /* per-object slot byte */
    u32 handler = jt_811B5DC[slot / sizeof(*jt_811B5DC)];        /* handler address from the jump table */

    call_slot_handler(handler, slot, (u32)(uintptr_t)obj);

    Rec_copy_field_to_record_record *record = call_sub_811B984_sub_811B5C0((u32)(uintptr_t)obj).r0;          /* record returned by sub_811B984 */
    u32 value = obj->PosY;             /* signed halfword, sign-extended */
    record->unk_0E = value;

    CopyResult result = { (u32)(uintptr_t)record, value };
    return result;
}

/* sub_811B5C0(r5 = object) -> r0 = record, r1 = copied value, r2 = 0x14.
 * The final mov r2, #0x14 sets N and Z; c and v are left as the callee set them. */
Next sub_811B5C0(void) {
    CopyResult out = copy_field_to_record(G(S2008450, R5));
    R0 = out.record;
    R1 = out.value;
    R2 = 0x14;
    SET_FLAGS_NZ(0x14);
    RETURN_TO_CALLER();
}

/* ── sprite_applyStateSpriteTransformThunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_applyStateSpriteTransform_result_sprite_applyStateSpriteTransformThunk;
/* register form: generated wrapper: sprite_applyStateSpriteTransform has no typed C interface yet */
static inline call_sprite_applyStateSpriteTransform_result_sprite_applyStateSpriteTransformThunk call_sprite_applyStateSpriteTransform_sprite_applyStateSpriteTransformThunk(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_applyStateSpriteTransform);
    return (call_sprite_applyStateSpriteTransform_result_sprite_applyStateSpriteTransformThunk){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_applyStateSpriteTransform(r5 = transform argument).
 * The thunk only forwards the argument. The routine's results (r0-r7, lr and flags)
 * stay as the routine leaves them, and the return goes to the caller's address. */
static void sprite_applyStateSpriteTransform_forward(u32 transformArg) {
    call_sprite_applyStateSpriteTransform_sprite_applyStateSpriteTransformThunk(transformArg);
}

/* sprite_applyStateSpriteTransformThunk: r5 -> sprite_applyStateSpriteTransform, then return to caller. */
Next sprite_applyStateSpriteTransformThunk(void) {
    sprite_applyStateSpriteTransform_forward(R5);
    RETURN_TO_CALLER();
}

/* ── sub_811B5FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_eEaseToward_result;
/* register form: generated wrapper: eEaseToward has no typed C interface yet */
static inline call_eEaseToward_result call_eEaseToward(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(eEaseToward);
    return (call_eEaseToward_result){ R0, R2 };
}

/* Offsets inside the actor struct used by the ease step. */
#define EASE_CURRENT_OFF     0x14   /* s16: value being eased */
#define EASE_TARGET_OFF      0x16   /* s16: value it eases toward */
#define ARRIVED_BYTE_OFF     0x0A   /* u8: set to 8 on arrival */
#define ARRIVED_HALF_OFF     0x12   /* u16: set to 2 on arrival */

/* Register values left by the step, plus the operands for the condition flags. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_a;   /* flags come from SET_FLAGS_CMP(flag_a, flag_b) */
    u32 flag_b;
} ease_step_result;

/* Move the actor's current value one step toward its target.
 * On arrival, also set the arrived byte and half-word. */
static ease_step_result ease_actor_toward_target(Rec_ease_actor_toward_target_actor *actor) {
    s32 target = actor->unk_16;
    s32 current = (s16)actor->unk_14;

    call_eEaseToward_result step = call_eEaseToward((u32)target, (u32)current);
    actor->unk_14 = (u16)step.r0;

    /* Re-read both values, as the original does after the call. */
    target = actor->unk_16;
    s32 newCurrent = (s16)actor->unk_14;

    if (target != newCurrent) {
        /* Not there yet: flags and r0 come from comparing target with current. */
        ease_step_result result = { (u32)target, (u32)newCurrent, (u32)target, (u32)newCurrent };
        return result;
    }

    /* Arrived: mark the actor. The final MOVS of 2 leaves N=0, Z=0, and C and V
     * still come from the equal compare (C=1, V=0), which is the same as comparing 2 with 1. */
    actor->unk_0A = 8;
    actor->unk_12 = 2;
    ease_step_result result = { 2, (u32)newCurrent, 2, 1 };
    return result;
}

/* sub_811B5FC(r5 = actor) -> r0, r1; sets nz c v; r4 = 0x16, r6 = 0x14 */
Next sub_811B5FC(void) {
    ease_step_result step = ease_actor_toward_target(G(Rec_ease_actor_toward_target_actor, R5));
    R0 = step.r0;
    R1 = step.r1;
    R4 = EASE_TARGET_OFF;
    R6 = EASE_CURRENT_OFF;
    SET_FLAGS_CMP(step.flag_a, step.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_updatePopupDelay ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 update_object_state_sub_811B6E0(S2008450 *obj);
/* generated wrapper: sub_811B6E0 calls its typed function update_object_state_sub_811B6E0 directly (C values, no guest registers) */
static inline void call_sub_811B6E0_battle_updatePopupDelay(u32 obj) {
    update_object_state_sub_811B6E0(G(S2008450, obj));
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_loadQueuedTextGlyph_result_battle_updatePopupDelay;
/* register form: generated wrapper: battle_loadQueuedTextGlyph has no typed C interface yet */
static inline call_battle_loadQueuedTextGlyph_result_battle_updatePopupDelay call_battle_loadQueuedTextGlyph_battle_updatePopupDelay(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_loadQueuedTextGlyph);
    return (call_battle_loadQueuedTextGlyph_result_battle_updatePopupDelay){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_text_renderListEntry_result_battle_updatePopupDelay;
/* register form: generated wrapper: text_renderListEntry has no typed C interface yet */
static inline call_text_renderListEntry_result_battle_updatePopupDelay call_text_renderListEntry_battle_updatePopupDelay(u32 r5) {
    R5 = r5;
    GUEST_CALL(text_renderListEntry);
    return (call_text_renderListEntry_result_battle_updatePopupDelay){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite);
typedef struct { u32 value; bool z; bool n; bool c; bool v; } call_battle_setupObjectSpriteFromEntry_result_battle_updatePopupDelay;
/* generated wrapper: battle_setupObjectSpriteFromEntry calls its typed function setup_object_sprite_from_entry directly (C values, no guest registers) */
static inline call_battle_setupObjectSpriteFromEntry_result_battle_updatePopupDelay call_battle_setupObjectSpriteFromEntry_battle_updatePopupDelay(u32 sprite) {
    SpriteSetupResult_battle_setupObjectSpriteFromEntry result = setup_object_sprite_from_entry(G(S2008450, sprite));
    return (call_battle_setupObjectSpriteFromEntry_result_battle_updatePopupDelay){ result.r0, (u32)result.flag_lhs + (u32)result.flag_rhs == 0, (s32)((u32)result.flag_lhs + (u32)result.flag_rhs) < 0, (u32)result.flag_lhs + (u32)result.flag_rhs < (u32)result.flag_lhs, ((~((u32)result.flag_lhs ^ (u32)result.flag_rhs) & ((u32)result.flag_lhs ^ ((u32)result.flag_lhs + (u32)result.flag_rhs))) >> 31) != 0 };
}

/* battle_updatePopupDelay: counts down the popup's display timer (+0x12).
 * While time remains it returns at once. When the timer runs out it copies the
 * saved position (+0x10) to the shown position (+0x14), clears the active flag
 * (+0xA), and rebuilds the popup text and sprite.
 *
 * Flags: on the early return, the original's N/Z/C/V are those of (timer - 1),
 * which are exactly those of ADDS(timer, 0xFFFFFFFF). On the rebuild path they
 * are the ones left by battle_setupObjectSpriteFromEntry. The adapter can only
 * set flags through SET_FLAGS_ADD/CMP/NZ, so for the rebuild path the typed code
 * searches for an ADDS operand pair that produces the callee's flags. Some flag
 * combinations (for example N=0, C=0, V=1) are not produced by any ADDS, so for
 * those callee states the flags will not match the original. */

#define POPUP_BASE_POS     0x10   /* s16: position to show */
#define POPUP_ACTIVE_FLAG  0x0A   /* u8: cleared when the delay ends */
#define POPUP_DELAY_TIMER  0x12   /* u16: frames left */
#define POPUP_SHOW_POS     0x14   /* s16: position being shown */

typedef struct {
    u32 a, b;                     /* operands for SET_FLAGS_ADD(a, b) */
} AddOperands;

typedef struct {
    bool z, n, c, v;
} CondFlags;

typedef struct {
    u32 r0;
    AddOperands flags;
} PopupDelayResult;

/* N, Z, C and V that ADDS a, b would set. */
static CondFlags add_flags(u32 a, u32 b) {
    u32 sum = a + b;
    CondFlags f;
    f.n = (sum >> 31) != 0;
    f.z = (sum == 0);
    f.c = (sum < a);                              /* unsigned carry out */
    f.v = ((((a ^ sum) & (b ^ sum)) >> 31) != 0); /* signed overflow */
    return f;
}

static bool same_flags(CondFlags x, CondFlags y) {
    return x.z == y.z && x.n == y.n && x.c == y.c && x.v == y.v;
}

/* Find operands whose ADDS sets the wanted flags. Returns (0, 0) if none is
 * found among the probe values. */
static AddOperands find_add_operands_for(CondFlags want) {
    static const u32 probe[] = {
        0, 1, 2, 0x7FFFFFFF, 0x80000000, 0x80000001, 0xFFFFFFFF
    };
    const u32 count = sizeof(probe) / sizeof(probe[0]);
    u32 i, j;
    for (i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            if (same_flags(add_flags(probe[i], probe[j]), want)) {
                AddOperands found = { probe[i], probe[j] };
                return found;
            }
        }
    }
    {
        AddOperands none = { 0, 0 };
        return none;
    }
}

static PopupDelayResult popup_delay_step(u32 popup) {
    u32 timer = LD16(popup + POPUP_DELAY_TIMER);
    u32 remaining = timer - 1;

    ST16(popup + POPUP_DELAY_TIMER, (u16)remaining);

    /* Still counting down (signed result > 0): return with the flags of timer - 1. */
    if ((s32)remaining > 0) {
        PopupDelayResult early = {
            .r0 = remaining,
            .flags = { timer, 0xFFFFFFFFu }   /* ADDS(timer, -1) == SUBS(timer, 1) flags */
        };
        return early;
    }

    /* Timer ran out: show the popup at its base position and rebuild it. */
    ST16(popup + POPUP_SHOW_POS, (u16)LDS16(popup + POPUP_BASE_POS));
    ST8(popup + POPUP_ACTIVE_FLAG, 0);

    call_sub_811B6E0_battle_updatePopupDelay(popup);
    call_battle_loadQueuedTextGlyph_battle_updatePopupDelay(popup);
    call_text_renderListEntry_battle_updatePopupDelay(popup);
    {
        call_battle_setupObjectSpriteFromEntry_result_battle_updatePopupDelay last =
            call_battle_setupObjectSpriteFromEntry_battle_updatePopupDelay(popup);
        CondFlags wanted = { last.z, last.n, last.c, last.v };
        PopupDelayResult rebuilt = {
            .r0 = last.value,
            .flags = find_add_operands_for(wanted)
        };
        return rebuilt;
    }
}

/* battle_updatePopupDelay: r5 = popup object -> r0, nz c v */
Next battle_updatePopupDelay(void) {
    PopupDelayResult res = popup_delay_step(R5);
    R0 = res.r0;
    SET_FLAGS_ADD(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* ── object_scaleGrowStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sprite_setScaleParameters_result_object_scaleGrowStep;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result_object_scaleGrowStep call_sprite_setScaleParameters_object_scaleGrowStep(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result_object_scaleGrowStep){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r5; } call_sprite_makeUnscalable_result_object_scaleGrowStep;
/* register form: generated wrapper: sprite_makeUnscalable has no typed C interface yet */
static inline call_sprite_makeUnscalable_result_object_scaleGrowStep call_sprite_makeUnscalable_object_scaleGrowStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeUnscalable);
    return (call_sprite_makeUnscalable_result_object_scaleGrowStep){ R1, R2, R5 };
}

typedef struct { u32 r3; } call_sprite_setUnk0x2c_result_object_scaleGrowStep;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_object_scaleGrowStep call_sprite_setUnk0x2c_object_scaleGrowStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_object_scaleGrowStep){ R3 };
}

typedef struct { u32 r2; } call_sub_811B6E0_result_object_scaleGrowStep;
/* register form: generated wrapper: sub_811B6E0 has no typed C interface yet */
static inline call_sub_811B6E0_result_object_scaleGrowStep call_sub_811B6E0_object_scaleGrowStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_811B6E0);
    return (call_sub_811B6E0_result_object_scaleGrowStep){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_loadQueuedTextGlyph_result_object_scaleGrowStep;
/* register form: generated wrapper: battle_loadQueuedTextGlyph has no typed C interface yet */
static inline call_battle_loadQueuedTextGlyph_result_object_scaleGrowStep call_battle_loadQueuedTextGlyph_object_scaleGrowStep(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_loadQueuedTextGlyph);
    return (call_battle_loadQueuedTextGlyph_result_object_scaleGrowStep){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_text_renderListEntry_result_object_scaleGrowStep;
/* register form: generated wrapper: text_renderListEntry has no typed C interface yet */
static inline call_text_renderListEntry_result_object_scaleGrowStep call_text_renderListEntry_object_scaleGrowStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(text_renderListEntry);
    return (call_text_renderListEntry_result_object_scaleGrowStep){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep;
/* register form: generated wrapper: battle_setupObjectSpriteFromEntry has no typed C interface yet */
static inline call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep call_battle_setupObjectSpriteFromEntry_object_scaleGrowStep(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_setupObjectSpriteFromEntry);
    return (call_battle_setupObjectSpriteFromEntry_result_object_scaleGrowStep){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_scaleGrowStep: 0811B648-0811B6B8 THUMB (bn6f).
 * Entries: object_scaleGrowStep (grow, head at 0811B648) and loc_811B66C (shrink).
 *
 * There is no raw N/Z/C/V setter, so each result carries two operands:
 *   SET_FLAGS_CMP(cmp_a, cmp_b) fixes C and V, then SET_FLAGS_NZ(nz_value)
 *   overwrites N and Z. Together they reproduce the flags the original's last
 *   flag-setting instruction left. */

typedef struct {
    u32 r0;
    u32 cmp_a, cmp_b;   /* SET_FLAGS_CMP operands: give C and V */
    u32 nz_value;       /* SET_FLAGS_NZ operand: gives N and Z */
} ScaleStepResult;

typedef struct {
    u32 a, b;
} CmpOperands_object_scaleGrowStep;

/* CMP operands whose subtraction has the requested C and V. */
static CmpOperands_object_scaleGrowStep cmp_operands_for_cv_object_scaleGrowStep(bool c, bool v) {
    CmpOperands_object_scaleGrowStep o;
    if (c) {
        if (v) { o.a = 0x80000000u; o.b = 1; }          /* C=1, V=1 */
        else   { o.a = 0; o.b = 0; }                    /* C=1, V=0 */
    } else {
        if (v) { o.a = 0x7FFFFFFFu; o.b = 0x80000000u; } /* C=0, V=1 */
        else   { o.a = 0; o.b = 1; }                    /* C=0, V=0 */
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
    if (scale >= 0xFF)
        scale = 0xFF;

    u32 now = apply_object_scale(obj, scale);
    res.r0 = now;
    if (now != 0xFF) {
        /* Still growing: flags as CMP now, 0xFF. N and Z of that CMP equal those of now - 0xFF. */
        res.cmp_a = now;
        res.cmp_b = 0xFF;
        res.nz_value = now - 0xFF;
        return res;
    }

    /* Fully grown: the CMP 0xFF,0xFF left C=1 and V=0. MOVS r0,#0x10 then
     * leaves N=0 and Z=0. */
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
    if (scale <= 0x40)
        scale = 0x40;

    u32 now = apply_object_scale(obj, (u32)scale);
    res.r0 = now;
    if (now != 0x40) {
        /* Still shrinking: flags as CMP now, 0x40. */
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
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    SET_FLAGS_NZ(res.nz_value);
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

/* ── sub_811B6B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 update_object_state_sub_811B6E0(S2008450 *obj);
/* generated wrapper: sub_811B6E0 calls its typed function update_object_state_sub_811B6E0 directly (C values, no guest registers) */
static inline void call_sub_811B6E0_sub_811B6B8(u32 obj) {
    update_object_state_sub_811B6E0(G(S2008450, obj));
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_loadQueuedTextGlyph_result_sub_811B6B8;
/* register form: generated wrapper: battle_loadQueuedTextGlyph has no typed C interface yet */
static inline call_battle_loadQueuedTextGlyph_result_sub_811B6B8 call_battle_loadQueuedTextGlyph_sub_811B6B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_loadQueuedTextGlyph);
    return (call_battle_loadQueuedTextGlyph_result_sub_811B6B8){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_text_renderListEntry_result_sub_811B6B8;
/* register form: generated wrapper: text_renderListEntry has no typed C interface yet */
static inline call_text_renderListEntry_result_sub_811B6B8 call_text_renderListEntry_sub_811B6B8(u32 r5) {
    R5 = r5;
    GUEST_CALL(text_renderListEntry);
    return (call_text_renderListEntry_result_sub_811B6B8){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite);
/* generated wrapper: battle_setupObjectSpriteFromEntry calls its typed function setup_object_sprite_from_entry directly (C values, no guest registers) */
static inline void call_battle_setupObjectSpriteFromEntry_sub_811B6B8(u32 sprite) {
    setup_object_sprite_from_entry(G(S2008450, sprite));
}

/* Clears the entry's byte at +0xA, runs the text-glyph, text-render and sprite-setup
 * steps on it in order, then clears the byte at +0xC of the shared block at
 * A_unk_2037780. Returns that block's base address (the original leaves it in r0). */
static u32 finish_text_entry_setup(u32 entry) {
    ST8(entry + 0xA, 0);
    call_sub_811B6E0_sub_811B6B8(entry);
    entry = call_battle_loadQueuedTextGlyph_sub_811B6B8(entry).r5;
    entry = call_text_renderListEntry_sub_811B6B8(entry).r5;
    call_battle_setupObjectSpriteFromEntry_sub_811B6B8(entry);
    ST8(A_unk_2037780 + 0xC, 0);
    return A_unk_2037780;
}

/* sub_811B6B8(r5 = entry) -> r0 = 0x2037780 base, r1 = 0; Z set from the final mov r1, #0.
 * C and V are left by the last callee, as in the original. */
Next sub_811B6B8(void) {
    R0 = finish_text_entry_setup(R5);
    R1 = 0;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── sub_811B6D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811B6D8(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* sub_811B6D8: pass-through to sprite_clearScaleCounterAndMakeUnscalable_804668A.
 * The original saves lr, calls the callee, then returns through the saved lr.
 * The callee's r0-r7 and flags are left as they are. */
static void forward_to_sprite_clear(S2008450 *r5) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811B6D8(r5);
}

/* sub_811B6D8(r5 = arg, lr = return address) -> r0-r7, flags as left by the callee */
Next sub_811B6D8(void) {
    u32 caller_return = LR;     /* saved like the original's push {lr} */
    forward_to_sprite_clear(G(S2008450, R5));
    LR = caller_return;         /* pop {pc}: return to the caller */
    RETURN_TO_CALLER();
}

/* ── sub_811B6E0 ── */
enum {
    MIN_BATTLE_COUNT = 2,
    VISIBLE_Y_MIN_EXCLUSIVE = 0x14,
    VISIBLE_Y_MAX = 0x80
};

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

Next sub_811B6E0(void) {
    R2 = update_object_state_sub_811B6E0(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_loadQueuedTextGlyph ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_battle_loadQueuedTextGlyph;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_battle_loadQueuedTextGlyph call_renderTextGfx_8045F8C_battle_loadQueuedTextGlyph(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_battle_loadQueuedTextGlyph){ R2, R3, R8, R9, R10, R11, R12 };
}

/* Glyph queue: word_20377A4 is the running index, word_203779E the queue end.
 * word_2023FA0 holds one 4-byte entry per queued glyph:
 *   +0 halfword: glyph id (0x14C is special), +2 halfword: second word. */
#define GLYPH_ID_SPECIAL 0x14C
#define GLYPH_ID_BASE    0x90

/* Queue the glyph at glyphObj if its slot is inside the queue. */
void load_queued_text_glyph(Rec_load_queued_text_glyph_glyphObj *glyphObj) {
    u32 pageIndex = glyphObj->unk_04;
    u32 sum = (u32)word_20377A4 + pageIndex;
    if (sum < 2)
        return;                          /* nothing queued at this slot */
    u32 index = sum - 2;
    if (index >= (u32)word_203779E)
        return;                          /* past the end of the queue */

    Rec_word_2023FA0 *entry = &word_2023FA0[index];
    u32 glyphId = entry->unk_00;
    u32 glyphKind = 4;
    u32 glyphArg = glyphId;
    if (glyphId != GLYPH_ID_SPECIAL) {
        glyphArg = entry->unk_02;
        glyphKind = (glyphArg != 0) ? 0 : 2;
    }
    glyphObj->unk_0E = glyphKind;

    S200A220 *statePtr = eToolkit.Unk200a220_Ptr;
    statePtr->Unk_08 = glyphArg;

    /* Reload after the stores above, which may alias these bytes. */
    pageIndex = glyphObj->unk_04;
    u32 cell = ((u32)entry->unk_00 - GLYPH_ID_BASE) >> 2;
    u32 scriptWord = off_811B784[pageIndex];
    u32 paletteWord = byte_811B7B0[pageIndex];

    call_renderTextGfx_8045F8C_battle_loadQueuedTextGlyph(A_TextScript873EA50, cell, scriptWord, paletteWord,
                               8, 1, A_dword_86B7AE0, 0);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_text_renderListEntry;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_text_renderListEntry call_renderTextGfx_8045F8C_text_renderListEntry(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_text_renderListEntry){ R2, R3, R8, R9, R10, R11, R12 };
}

/* Registers the original saves on entry and restores with its pop (r4-r7). */
typedef struct {
    u32 r4; S2008450 *r5; u32 r6, r7;
} text_entry_regs;

/* Draw one text list entry if its index is in range.
 * `list_entry` is the list row (r5); its byte at +4 selects the text script and palette row. */
static text_entry_regs text_render_list_entry(u32 r4, S2008450 *list_entry, u32 r6, u32 r7) {
    text_entry_regs kept = { r4, list_entry, r6, r7 };

    /* Row index = list scroll offset + row byte - 2; skip if it is negative or past the end. */
    u32 row = word_20377A4 + (u32)list_entry->Param1;
    if (row < 2)
        return kept;
    u32 index = row - 2;
    if (index >= word_203779E)
        return kept;

    /* Store the slot's halfword into the toolkit's text state. */
    u16 slot_value = word_2023FA0[index].unk_02;
    eToolkit.Unk200a220_Ptr->Unk_08 = slot_value;

    /* Pick the script and graphics table entry for this row's kind, then render it. */
    u32 kind_offset = list_entry->Param1 << 2;
    call_renderTextGfx_8045F8C_text_renderListEntry(A_eTextScript201BA20, 0x46,
                               off_811B878[kind_offset / sizeof(*off_811B878)],
                               byte_811B8A4[kind_offset / sizeof(*byte_811B8A4)],
                               1, 1, A_dword_86B7AE0, 0);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_setUnk0x2c_result_battle_setupObjectSpriteFromEntry;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_battle_setupObjectSpriteFromEntry call_sprite_setUnk0x2c_battle_setupObjectSpriteFromEntry(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_battle_setupObjectSpriteFromEntry){ R3 };
}

typedef struct { Rec_setup_object_sprite_from_entry_object *r0; u32 r2; } call_battleObject_getByIndex_813B780_result_battle_setupObjectSpriteFromEntry;
/* register form: generated wrapper: battleObject_getByIndex_813B780 has no typed C interface yet */
static inline call_battleObject_getByIndex_813B780_result_battle_setupObjectSpriteFromEntry call_battleObject_getByIndex_813B780_battle_setupObjectSpriteFromEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_getByIndex_813B780);
    return (call_battleObject_getByIndex_813B780_result_battle_setupObjectSpriteFromEntry){ G(Rec_setup_object_sprite_from_entry_object, R0), R2 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_setupObjectSpriteFromEntry(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_setupObjectSpriteFromEntry;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_setupObjectSpriteFromEntry call_sprite_loadAnimationData_battle_setupObjectSpriteFromEntry(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_setupObjectSpriteFromEntry){ R2, R4, R5 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_sprite_noShadow_result_battle_setupObjectSpriteFromEntry;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battle_setupObjectSpriteFromEntry call_sprite_noShadow_battle_setupObjectSpriteFromEntry(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battle_setupObjectSpriteFromEntry){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Entry ids of battle objects start here; the id minus this is the object's index. */
#define FIRST_OBJECT_ENTRY_ID 0x90


/* Build the result, choosing two addends whose ADDS produces the given N, Z, C and V. */
static SpriteSetupResult_battle_setupObjectSpriteFromEntry sprite_setup_result(u32 r0, u32 r1, bool n, bool z, bool c, bool v) {
    SpriteSetupResult_battle_setupObjectSpriteFromEntry result;
    result.r0 = r0;
    result.r1 = r1;
    if (z) {
        result.flag_lhs = v ? 0x80000000u : (c ? 1u : 0u);
        result.flag_rhs = v ? 0x80000000u : (c ? 0xFFFFFFFFu : 0u);
    } else if (v) {
        result.flag_lhs = c ? 0x80000000u : 0x7FFFFFFFu;
        result.flag_rhs = c ? 0x80000001u : 1u;
    } else if (c) {
        result.flag_lhs = 0xFFFFFFFFu;
        result.flag_rhs = n ? 0xFFFFFFFFu : 2u;
    } else {
        result.flag_lhs = n ? 0xFFFFFFFFu : 1u;
        result.flag_rhs = 0;
    }
    return result;
}

/* Set up the sprite of the battle object named by this object's entry in the entry list.
 * Does nothing if the entry position falls outside the list. */
SpriteSetupResult_battle_setupObjectSpriteFromEntry setup_object_sprite_from_entry(S2008450 *sprite) {
    u32 slot = sprite->Param1;
    s32 position = ((u32)word_20377A4 + slot) - 2;
    if (position < 0)
        return sprite_setup_result(position, slot, true, false, false, false);

    u32 entry_count = word_203779E;
    if (position >= (s32)entry_count)
        return sprite_setup_result(position, entry_count,
                                   false, position == entry_count, true, false);

    u32 entry_id = word_2023FA0[position].unk_00;
    u32 object_index = entry_id - FIRST_OBJECT_ENTRY_ID;

    /* the first battle object gets a different value in the sprite's 0x2c field */
    call_sprite_setUnk0x2c_battle_setupObjectSpriteFromEntry(object_index == 0 ? 0x100000 : 0, (u32)(uintptr_t)sprite);

    Rec_setup_object_sprite_from_entry_object *object = call_battleObject_getByIndex_813B780_battle_setupObjectSpriteFromEntry(object_index).r0;
    call_sprite_setAnimation_battle_setupObjectSpriteFromEntry(object->unk_03, (ObjectHeader *)sprite);
    u32 loaded_sprite = call_sprite_loadAnimationData_battle_setupObjectSpriteFromEntry((u32)(uintptr_t)sprite).r5;
    call_sprite_noShadow_result_battle_setupObjectSpriteFromEntry shadow = call_sprite_noShadow_battle_setupObjectSpriteFromEntry(loaded_sprite);

    return sprite_setup_result(shadow.r0, shadow.r1, shadow.n, shadow.z, shadow.c, shadow.v);
}

/* battle_setupObjectSpriteFromEntry(r5 = sprite object) -> r0, r1, flags */
Next battle_setupObjectSpriteFromEntry(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    SpriteSetupResult_battle_setupObjectSpriteFromEntry result = setup_object_sprite_from_entry(G(S2008450, R5));
    R0 = result.r0;
    R1 = result.r1;
    R4 = saved_r4;
    R5 = saved_r5;
    SET_FLAGS_ADD(result.flag_lhs, result.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── sprite_updateFlashShader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
/* generated wrapper: sprite_zeroColorShader calls its typed function zero_color_shader_slot directly (C values, no guest registers) */
static inline void call_sprite_zeroColorShader(u32 r5) {
    zero_color_shader_slot(G(ObjectHeader, r5), r5);
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader(u32 color_shader, u32 header) {
    set_color_shader(color_shader, G(ObjectHeader, header));
}

/* sprite_updateFlashShader: 0811B8C8-0811B914.
 * Clears the sprite's colour shader, then sets a new one. If the sprite's byte at +4
 * equals the flash counter + 2, the colour is looked up in a table by the low bits of
 * the current frame's flags. Otherwise a fixed colour (0xA108) is used. */
static void update_flash_shader(S2008450 *sprite) {
    u32 flash_counter;
    u16 *frame_ptr;
    u16 frame_flags;
    u32 table_index;
    u32 color;

    call_sprite_zeroColorShader((uintptr_t)sprite);

    flash_counter = word_20377A0 + 2;
    if (flash_counter == sprite->Param1) {
        frame_ptr = G(u16, eToolkit.CurFramePtr);
        frame_flags = *frame_ptr;
        table_index = ((frame_flags & 0xF) >> 1) << 1;
        color = byte_811B904[table_index / sizeof(*byte_811B904)];
        call_sprite_setColorShader(color, (uintptr_t)sprite);
    } else {
        call_sprite_setColorShader(0xA108, (uintptr_t)sprite);
    }
}

/* sprite_updateFlashShader(r5 = sprite) -> nothing (r4-r7 are preserved) */
Next sprite_updateFlashShader(void) {
    update_flash_shader(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_applyStateSpriteTransform ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NibbleAddress nibble_address(const ObjectHeader *obj, u32 obj_address);
/* generated wrapper: sub_811B984 calls its typed function nibble_address directly (C values, no guest registers) */
static inline Rec_copy_record_position_record *call_sub_811B984(ObjectHeader *r5) {
    return nibble_address(r5, (u32)(uintptr_t)r5).sum;
}

typedef struct { ObjectHeader *r5; u32 r7; } call_sprite_makeScalable_result_sprite_applyStateSpriteTransform;
/* register form: generated wrapper: sprite_makeScalable has no typed C interface yet */
static inline call_sprite_makeScalable_result_sprite_applyStateSpriteTransform call_sprite_makeScalable_sprite_applyStateSpriteTransform(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_makeScalable);
    return (call_sprite_makeScalable_result_sprite_applyStateSpriteTransform){ G(ObjectHeader, R5), R7 };
}

typedef struct { u32 r1, r2, r4; ObjectHeader *r5; u32 r6, r7; } call_sprite_setScaleParameters_result_sprite_applyStateSpriteTransform;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result_sprite_applyStateSpriteTransform call_sprite_setScaleParameters_sprite_applyStateSpriteTransform(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result_sprite_applyStateSpriteTransform){ R1, R2, R4, G(ObjectHeader, R5), R6, R7 };
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
typedef struct { u32 sprite_addr; bool c; bool v; } call_sprite_setUnk0x2c_result_sprite_applyStateSpriteTransform;
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline call_sprite_setUnk0x2c_result_sprite_applyStateSpriteTransform call_sprite_setUnk0x2c_sprite_applyStateSpriteTransform(u32 script_param, ObjectHeader *header) {
    SpriteSlot result = store_script_param(header, script_param);
    return (call_sprite_setUnk0x2c_result_sprite_applyStateSpriteTransform){ result.sprite_addr, (u32)result.sprite_offset + (u32)(u32)(uintptr_t)header < (u32)result.sprite_offset, ((~((u32)result.sprite_offset ^ (u32)(u32)(uintptr_t)header) & ((u32)result.sprite_offset ^ ((u32)result.sprite_offset + (u32)(u32)(uintptr_t)header))) >> 31) != 0 };
}

/* sprite_applyStateSpriteTransform (0811B914).
 *
 * Picks a transform from the sprite's state byte and applies it. The original pops
 * r4-r7 on exit, so those come back as they went in. r5 comes back as the sprite
 * pointer that was passed in, not the re-targeted one.
 *
 * Flags: each path's last flag-setting instruction fixes C and V:
 *   idle        mov r3, r0 (flag-setting ADDS #0)   C = 0, V = 0
 *   state 0x10  cmp r4, #0x10 (equal operands)      C = 1, V = 0
 *   offset      adds r0, r0, r1                     C and V from the addition
 *   scaled      sprite_setUnk0x2c's C and V
 * N and Z come from the final state value (tst or mov). */

#define XFORM_KIND_IDLE      0x00u
#define XFORM_KIND_COPY      0x10u   /* copy the record's position into the sprite */
#define XFORM_KIND_SCALED    0x0Cu   /* scale the sprite */
#define XFORM_RECORD_POS     0x0Eu   /* signed halfword: record position */
#define XFORM_RECORD_FLAG    0x0Cu   /* halfword set to 0xB0 */
#define XFORM_SPRITE_STATE   0x0Au   /* byte: state written by this function */
#define XFORM_SPRITE_SCALE   0x12u   /* halfword: scale value */
#define XFORM_SPRITE_POS0    0x10u   /* halfword: position (copy path) */
#define XFORM_SPRITE_POS1    0x14u   /* halfword: position (copy and offset paths) */
#define XFORM_SPRITE_OFFSET  0x16u   /* halfword: position plus table offset */

typedef struct {
    u32 r0, r1, r2, r3;
    u32 r4; S2008450 *r5; u32 r6, r7;   /* restored by the original's pop, so they match the entry values */
    u32 state;            /* N and Z come from this value */
    u32 cmpA, cmpB;       /* CMP operands whose carry and overflow give the final C and V */
} SpriteTransformResult;

/* CMP operands that produce carry c and overflow v. */
static void cv_operands(bool c, bool v, u32 *a, u32 *b) {
    if (!v) {
        *a = 0;
        *b = c ? 0u : 1u;
    } else {
        *a = c ? 0x80000000u : 0x7FFFFFFFu;
        *b = c ? 1u : 0xFFFFFFFFu;
    }
}

/* Marks the record, copies its signed position into the sprite's two position fields,
 * and returns the position. */
static s32 copy_record_position(Rec_copy_record_position_record *record, S2008450 *sprite) {
    s32 pos = record->unk_0E;
    record->unk_0C = 0xB0;
    ST16((u32)(uintptr_t)sprite + XFORM_SPRITE_POS0, pos);
    sprite->PosY = pos;
    return pos;
}

static SpriteTransformResult apply_state_sprite_transform(S2008450 *sprite,
                                                          u32 entryR1, u32 entryR2,
                                                          u32 entryR4, u32 entryR6,
                                                          u32 entryR7) {
    SpriteTransformResult t;
    Rec_copy_record_position_record *record = call_sub_811B984((ObjectHeader *)sprite);    /* this sprite's record */
    u32 kind = unk_2037780.unk_0C;

    S2008450 *target = sprite;   /* the sprite that gets the state byte */
    u32 state = 0;
    bool carry = false;    /* idle path: mov r3, r0 leaves C = 0 */
    bool overflow = false; /* and V = 0 */

    /* Registers a path does not touch keep their entry values. */
    t.r0 = A_unk_2037780;
    t.r1 = entryR1;
    t.r2 = entryR2;
    t.r3 = (u32)(uintptr_t)record;

    if (kind == XFORM_KIND_IDLE) {
        /* Nothing to apply. */
    } else if (kind == XFORM_KIND_COPY) {
        t.r0 = (u16)record->unk_0E;
        sprite->PosY = t.r0;
        state = 0x14;
        carry = true;          /* cmp r4, #0x10 with equal operands */
        overflow = false;
    } else {
        s32 pos = copy_record_position(record, sprite);
        t.r0 = pos;

        if (kind == XFORM_KIND_SCALED) {
            /* Retarget to the scalable sprite, then scale it. */
            u32 scaled = (u32)(uintptr_t)call_sprite_makeScalable_sprite_applyStateSpriteTransform((u32)(uintptr_t)sprite).r5;
            ST16(scaled + XFORM_SPRITE_SCALE, 0x40);

            call_sprite_setScaleParameters_result_sprite_applyStateSpriteTransform scale =
                call_sprite_setScaleParameters_sprite_applyStateSpriteTransform(0, 0x40, 0x40, scaled);
            target = (S2008450 *)scale.r5;
            t.r1 = scale.r1;
            t.r2 = scale.r2;

            t.r0 = ~(0xFCu << 24);   /* mvn of (0xFC << 24) = 0x03FFFFFF */
            call_sprite_setUnk0x2c_result_sprite_applyStateSpriteTransform unk = call_sprite_setUnk0x2c_sprite_applyStateSpriteTransform(t.r0, ((ObjectHeader *)target));
            t.r3 = unk.sprite_addr;
            carry = unk.c;
            overflow = unk.v;
            state = 0xC;
        } else {
            /* Add the per-state table entry to the position. */
            u32 addend = LD32(A_byte_811B974 + kind);
            u32 sum = pos + addend;
            sprite->TargetPos = sum;

            t.r0 = sum;
            t.r1 = addend;
            carry = sum < pos;
            overflow = (((pos ^ sum) & (addend ^ sum)) >> 31) != 0;
            state = 4;
        }
    }

    target->CurPhase = state;

    t.r4 = entryR4;
    t.r5 = sprite;         /* popped back to the entry value */
    t.r6 = entryR6;
    t.r7 = entryR7;
    t.state = state;
    cv_operands(carry, overflow, &t.cmpA, &t.cmpB);
    return t;
}

Next sprite_applyStateSpriteTransform(void) {
    SpriteTransformResult t = apply_state_sprite_transform(G(S2008450, R5), R1, R2, R4, R6, R7);
    R0 = t.r0, R1 = t.r1, R2 = t.r2, R3 = t.r3,
    R4 = t.r4, R5 = (u32)(uintptr_t)t.r5, R6 = t.r6, R7 = t.r7;
    SET_FLAGS_CMP(t.cmpA, t.cmpB);
    SET_FLAGS_NZ(t.state);
    RETURN_TO_CALLER();
}

/* ── sub_811B984 ── */
/* The high nibble of the object header's sprite offset byte is the sub-record's
 * offset from the object base, already in 16-byte steps. */
enum { SPRITE_OFFSET_HIGH_NIBBLE = 0xF0 };

/* Result of locating the sub-record: its offset within the object, and its guest address. */

/* Locate the object's sub-record from the high nibble of its sprite offset byte. */
NibbleAddress nibble_address(const ObjectHeader *obj, u32 obj_address) {
    NibbleAddress result;
    result.offset = obj->SpriteOffset & SPRITE_OFFSET_HIGH_NIBBLE;
    result.sum = G(Rec_copy_record_position_record, result.offset + obj_address);
    return result;
}

/* sub_811B984(r5 = object) -> r0 = object + sub-record offset; flags C and V from the ADDS */
Next sub_811B984(void) {
    NibbleAddress na = nibble_address(G(ObjectHeader, R5), R5);
    R0 = (u32)(uintptr_t)na.sum;
    SET_FLAGS_ADD(na.offset, R5);
    RETURN_TO_CALLER();
}

/* ── eEaseToward ── */
/* Move a value toward a target by a quarter-ish step: half the distance, but only
 * when that step is more than 1. Positive and negative distances round differently,
 * as in the original. Returns the new value. */
static u32 ease_toward(u32 current, u32 target) {
    s32 distance = target - current;

    if (distance >= 0) {
        s32 step = (u32)distance >> 1;
        if (step <= 1)
            return current;
        return current + step;
    }

    /* Target is below current: the threshold uses the magnitude, but the step
     * is the arithmetic (round-toward-negative) half of the signed distance. */
    s32 magnitude_step = (0u - distance) >> 1;
    if (magnitude_step <= 1)
        return current;
    return current + (distance >> 1);
}

/* eEaseToward(r0 = current, r1 = target) -> r0 (and r2, which holds the same value) */
Next eEaseToward(void) {
    u32 eased = ease_toward(R0, R1);
    R0 = eased;
    R2 = eased;
    RETURN_TO_CALLER();
}

/* ── sub_811B9B4 ── */
/* Handler table entries are Thumb code addresses (with the +1 bit already set),
 * indexed by the byte at object+8. */
static u32 state_handler_address(S2008450 *object) {
    u32 state = object->CurState;
    return off_811B9C8[state / sizeof(*off_811B9C8)];
}

/* register form: the handler is entered through a code address with lr set to return here.
 * It reads the object from r5 and the shared state pointer from r6. */
static void call_state_handler_sub_811B9B4(u32 handler, u32 object) {
    R5 = object;
    R6 = A_unk_2037780;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler selected by the object's state byte. */
static void run_state_handler_sub_811B9B4(S2008450 *object) {
    u32 handler = state_handler_address(object);
    call_state_handler_sub_811B9B4(handler, (u32)(uintptr_t)object);
}

/* sub_811B9B4(r5 = object) -> returns to the original caller's lr */
Next sub_811B9B4(void) {
    u32 return_address = LR;
    run_state_handler_sub_811B9B4(G(S2008450, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── object_initGuiSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_object_initGuiSprite;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_object_initGuiSprite call_initGuiSprite_8002770_object_initGuiSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_object_initGuiSprite){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_initGuiSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_initGuiSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initGuiSprite call_sprite_loadAnimationData_object_initGuiSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initGuiSprite){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_object_initGuiSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_object_initGuiSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initGuiSprite call_sprite_setPriority_8002E14_object_initGuiSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initGuiSprite){ R1, R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_object_initGuiSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initGuiSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2, r3; bool c, v; } call_sprite_setSubEntryPaletteBank_800304A_result_object_initGuiSprite;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initGuiSprite call_sprite_setSubEntryPaletteBank_800304A_object_initGuiSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initGuiSprite){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_object_updateStateAndSprite_result;
/* register form: generated wrapper: object_updateStateAndSprite has no typed C interface yet */
static inline call_object_updateStateAndSprite_result call_object_updateStateAndSprite(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(object_updateStateAndSprite);
    return (call_object_updateStateAndSprite_result){ R0, R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_initGuiSprite (0811B9D8): sets up the object's GUI sprite.
 * entry_r4 is the caller's r4, which the original restores with its pop, so it is returned unchanged. */
static u32 init_gui_sprite(u32 entry_r4, S2008450 *obj,
                           u32 caller_r7, u32 caller_r8, u32 caller_r9,
                           u32 caller_r11, u32 caller_r12) {
    call_initGuiSprite_8002770_result_object_initGuiSprite gui;
    call_sprite_loadAnimationData_result_object_initGuiSprite anim;
    call_sprite_setSubEntryPaletteBank_800304A_result_object_initGuiSprite palette;
    u32 slot_index;
    u32 palette_bank;
    u32 flag_value;

    obj->Flags = 0x23;                                     /* object type marker */
    gui = call_initGuiSprite_8002770_object_initGuiSprite(0x12, A_unk_2025AE8, (u32)(uintptr_t)obj);
    obj = G(S2008450, gui.r5);

    call_sprite_setAnimation_object_initGuiSprite(6, (u32)(uintptr_t)obj);
    anim = call_sprite_loadAnimationData_object_initGuiSprite((u32)(uintptr_t)obj);
    obj = G(S2008450, anim.r5);
    call_sprite_noShadow_object_initGuiSprite((u32)(uintptr_t)obj);
    call_sprite_setPriority_8002E14_object_initGuiSprite(3, (u32)(uintptr_t)obj);
    call_sprite_setSubRecordFieldA_8003060_object_initGuiSprite(1, (u32)(uintptr_t)obj);

    /* Byte +4 selects the slot-list path; in that path the slot index comes from byte +3. */
    if (obj->Param1 != 0) {
        slot_index = obj->ListIndex;
        call_slotList_storeHalfwordAndClearField_800306C_object_initGuiSprite(
            off_811BA4C[slot_index], (u32)(uintptr_t)obj);
        palette_bank = slot_index + 0xB;
    } else {
        call_slotList_storeHalfwordAndClearField_800306C_object_initGuiSprite(off_811BA4C[0], (u32)(uintptr_t)obj);
        palette_bank = 0xB;
    }
    palette = call_sprite_setSubEntryPaletteBank_800304A_object_initGuiSprite(palette_bank, (u32)(uintptr_t)obj);

    obj->CurState = 4;
    flag_value = (obj->Param1 != 0) ? 4 : 0;
    obj->CurAction = flag_value;
    obj->Animation = 6;

    call_object_updateStateAndSprite(palette.r2, palette.r3, flag_value, (u32)(uintptr_t)obj,
                                     gui.r6, caller_r7, caller_r8, caller_r9,
                                     caller_r11, caller_r12);
    return entry_r4;
}

/* object_initGuiSprite: r5 = object pointer; r4 is preserved. */
Next object_initGuiSprite(void) {
    R4 = init_gui_sprite(R4, G(S2008450, R5), R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── object_updateStateAndSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_811BAF4 has no typed C interface yet */
static inline u32 call_sub_811BAF4(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_811BAF4);
    return R0;
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_updateStateAndSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r4, r5; } call_sprite_loadAnimationData_result_object_updateStateAndSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_updateStateAndSprite call_sprite_loadAnimationData_object_updateStateAndSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_updateStateAndSprite){ R4, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_object_updateStateAndSprite;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_updateStateAndSprite call_sprite_update_object_updateStateAndSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_updateStateAndSprite){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_updateStateAndSprite (0811BA58): run the object's state handler, then,
 * unless its state is 4, pick an animation and load it. Always refresh the sprite. */

#define BATTLE_OBJECT_STATE_OFFSET 9   /* state byte of a battle object (ldrb r1, [r5,#9]) */
#define STATE_SKIP_ANIMATION 4         /* state whose animation reload is skipped */

/* Calls the state handler through its code address. The handler gets its
 * address in r0, the state in r1 and the object in r5, as in the original.
 * register form: the handler address comes from a runtime table, so no C
 * function can be named at compile time */
static void call_state_handler_object_updateStateAndSprite(u32 handlerAddr, u32 state, u32 obj) {
    R0 = handlerAddr;
    R1 = state;
    R5 = obj;
    GUEST_CALL_ADDR(handlerAddr);
}

/* obj: the battle object (r5). sub_arg: r6, passed to sub_811BAF4.
 * Like the original, this assumes the handler keeps r5 and r6 intact. */
static void update_object_sprite_object_updateStateAndSprite(S2008450 *obj, u32 sub_arg) {
    /* Look up and run the handler for the object's current state. */
    u32 state = obj->CurAction;
    u32 handler = off_811BA80[state / sizeof(*off_811BA80)];
    call_state_handler_object_updateStateAndSprite(handler, state, (u32)(uintptr_t)obj);

    /* The handler may change the state, so read it again. */
    state = obj->CurAction;
    if (state != STATE_SKIP_ANIMATION) {
        u32 animation = call_sub_811BAF4((u32)(uintptr_t)obj, sub_arg);
        call_sprite_setAnimation_object_updateStateAndSprite(animation, (u32)(uintptr_t)obj);
        /* sprite_loadAnimationData returns the r5 it leaves behind,
         * and sprite_update must receive that value. */
        obj = G(S2008450, call_sprite_loadAnimationData_object_updateStateAndSprite((u32)(uintptr_t)obj).r5);
    }

    call_sprite_update_object_updateStateAndSprite((u32)(uintptr_t)obj);
}

Next object_updateStateAndSprite(void) {
    update_object_sprite_object_updateStateAndSprite(G(S2008450, R5), R6);
    RETURN_TO_CALLER();
}

/* ── sub_811BA88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38_sub_811BA88(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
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
static inline void call_sprite_setPaletteFromObject(ObjectHeader *sprite_arg, Rec_clear_flagged_bits_object *battle_obj) {
    sprite_set_palette_from_object(battle_obj, sprite_arg);
}

typedef struct { u32 r0, r1, r2, r3, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_811BB64_result;
/* register form: generated wrapper: sub_811BB64 has no typed C interface yet */
static inline call_sub_811BB64_result call_sub_811BB64(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sub_811BB64);
    return (call_sub_811BB64_result){ R0, R1, R2, R3, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sets up a sprite from its owning object: picks the sprite's state byte from the
 * object's fields (unless the chatbox mask flag 0x80 is set), stores it along with
 * the fixed mode byte 6, then resets the sprite's alpha, color shader and palette
 * and runs the object's follow-up update. */
static void setup_sprite_from_object(S2008450 *sprite, Rec_clear_flagged_bits_object *object) {
    u32 sprite_state = 1;   /* default state */

    /* The state only changes while the chatbox mask flag (0x80) is clear. */
    if (call_chatbox_mask_eFlags2009F38_sub_811BA88(0x80).z) {
        u32 kind = object->unk_0C;
        u32 total = (u32)object->unk_20 + (u32)object->unk_24;
        u32 limit = object->unk_1E;

        /* Active unless the kind is 0xC, the total is zero, or the total equals the limit. */
        bool active = (kind != 0xC) && (total != 0) && (total != limit);
        if (active)
            sprite_state = 0x23;
    }

    sprite->Flags = sprite_state;
    sprite->Animation = 6;

    call_sprite_disableAlpha((ObjectHeader *)sprite);
    call_sprite_zeroColorShader_sub_811BA88((ObjectHeader *)sprite);
    call_sprite_setPaletteFromObject((ObjectHeader *)sprite, object);
    call_sub_811BB64((u32)(uintptr_t)sprite, (u32)(uintptr_t)object);
}

/* sub_811BA88(r5 = sprite, r6 = object) */
Next sub_811BA88(void) {
    setup_sprite_from_object(G(S2008450, R5), G(Rec_clear_flagged_bits_object, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_selectStateAndLoadAnimation_811BAC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_palette_from_battle_object(S2008450 *entity);
/* generated wrapper: sprite_setPaletteFromBattleObject calls its typed function set_palette_from_battle_object directly (C values, no guest registers) */
static inline void call_sprite_setPaletteFromBattleObject(S2008450 *entity) {
    set_palette_from_battle_object(entity);
}

typedef struct { u32 r4; S2008450 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_sub_811BBB8_result;
/* register form: generated wrapper: sub_811BBB8 has no typed C interface yet */
static inline call_sub_811BBB8_result call_sub_811BBB8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_811BBB8);
    return (call_sub_811BBB8_result){ R4, G(S2008450, R5), R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: battle_getAdjustedCountFromObject has no typed C interface yet */
static inline u32 call_battle_getAdjustedCountFromObject(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getAdjustedCountFromObject);
    return R0;
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_selectStateAndLoadAnimation_811BAC4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_loadAnimationData_result_battleObject_selectStateAndLoadAnimation_811BAC4;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_selectStateAndLoadAnimation_811BAC4 call_sprite_loadAnimationData_battleObject_selectStateAndLoadAnimation_811BAC4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_selectStateAndLoadAnimation_811BAC4){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_selectStateAndLoadAnimation_811BAC4 (0811BAC4-0811BAEC, THUMB)
 * Sets the object's state byte to 1 if the halfword at +0xE equals 0x90, else 0x23.
 * Then refreshes its palette, sub-state and animation. */
static void select_state_and_load_animation(S2008450 *battleObject) {
    u32 state = 0x23;
    if (battleObject->ChipIndex == 0x90)
        state = 1;
    battleObject->Flags = state;

    call_sprite_setPaletteFromBattleObject(battleObject);

    /* The sub-state call may change r5, so take the value it returns. */
    battleObject = call_sub_811BBB8((u32)(uintptr_t)battleObject).r5;

    u32 animation = call_battle_getAdjustedCountFromObject((u32)(uintptr_t)battleObject);
    call_sprite_setAnimation_battleObject_selectStateAndLoadAnimation_811BAC4(animation, (u32)(uintptr_t)battleObject);

    /* Its flags and r0..r5 are left in place by the wrapper; nothing to return. */
    call_sprite_loadAnimationData_battleObject_selectStateAndLoadAnimation_811BAC4((u32)(uintptr_t)battleObject);
}

/* battleObject_selectStateAndLoadAnimation_811BAC4: r5 = battle object -> (flags and r0-r5 from the last callee) */
Next battleObject_selectStateAndLoadAnimation_811BAC4(void) {
    select_state_and_load_animation(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811BAEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811BAEC(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Tail-call wrapper for sprite_clearScaleCounterAndMakeUnscalable_804668A(r5).
 * The callee's results (r0-r7 and the flags) are left in place by its wrapper, so this
 * only has to hand the caller's return address back in LR. */
static void tail_clear_scale_counter_and_make_unscalable(S2008450 *r5) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811BAEC(r5);
}

/* sub_811BAEC(r5) -> r0-r7, nz, c, v (all left by the callee); lr = caller's return address */
Next sub_811BAEC(void) {
    u32 return_lr = LR;                    /* caller's return address (push {lr}) */
    tail_clear_scale_counter_and_make_unscalable(G(S2008450, R5));
    LR = return_lr;                        /* the callee's bl overwrote LR (pop {pc}) */
    RETURN_TO_CALLER();
}

/* ── sub_811BAF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_battleObject_getByIndex_813B780_sub_811BAF4(u32 index) {
    return battle_object_slot_address(index);
}

/* Returns the owner's counter byte at +0xC, plus 1 when the battle object
 * found from the table cell for `entity` has a nonzero byte at +1.
 * The cell index is the sum of two u16 fields of entity; the table
 * (word_2023FA0) has 4-byte entries, and each entry's u16 minus 0x90 is
 * the battle object index. */
static u32 counter_with_target_bonus(S2008450 *owner, Rec_counter_with_target_bonus_entity *entity) {
    u32 cellIndex = entity->unk_3C + entity->unk_3E;
    u32 tableEntry = word_2023FA0[cellIndex].unk_00;
    u32 targetIndex = tableEntry - 0x90;

    u32 target = call_battleObject_getByIndex_813B780_sub_811BAF4(targetIndex);

    /* The counter is read after the call, as the original does. */
    u32 counter = owner->Animation;
    if (LD8(target + 1) != 0)
        counter += 1;
    return counter;
}

/* sub_811BAF4(r5 = owner, r6 = entity) -> r0 */
Next sub_811BAF4(void) {
    R0 = counter_with_target_bonus(G(S2008450, R5), G(Rec_counter_with_target_bonus_entity, R6));
    RETURN_TO_CALLER();
}

/* ── battle_getAdjustedCountFromObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_battleObject_getByIndex_813B780(u32 index) {
    return battle_object_slot_address(index);
}

/* battle_getAdjustedCountFromObject: adds 1 to the object's count byte
 * when the battle object looked up from its index has its flag byte set.
 * Returns the adjusted count. */
static u32 adjusted_count_from_object(S2008450 *obj) {
    /* Index is the 16-bit field at +0xE minus 0x90 (wraps as in the original). */
    u32 index = obj->ChipIndex - 0x90;
    u32 target = call_battleObject_getByIndex_813B780(index);
    /* Read the count only after the lookup, as the original does. */
    u32 count = obj->Animation;
    if (LD8(target + 1) != 0)
        count += 1;
    return count;
}

/* battle_getAdjustedCountFromObject(r5 = object) -> r0 */
Next battle_getAdjustedCountFromObject(void) {
    R0 = adjusted_count_from_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setPaletteFromObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_battleObject_getByIndex_813B780_sprite_setPaletteFromObject(u32 index) {
    return battle_object_slot_address(index);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_setPaletteFromObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

/* sprite_setPaletteFromObject: 0811BB30-0811BB50 THUMB
 * Looks up the battle object at index ((field 0x3E + field 0x3C) * 4 + word_2023FA0),
 * then sets the sprite palette to that object's palette index minus one.
 * sprite_arg is passed through unchanged in r5. */
void sprite_set_palette_from_object(Rec_clear_flagged_bits_object *battle_obj, ObjectHeader *sprite_arg) {
    u32 table_offset = ((u32)battle_obj->unk_3E + (u32)battle_obj->unk_3C) << 2;
    u16 *entry_addr = G(u16, A_word_2023FA0 + table_offset);
    u32 object_index = (u32)*entry_addr - 0x90;

    u32 object = call_battleObject_getByIndex_813B780_sprite_setPaletteFromObject(object_index);
    u32 palette = LD8(object + 3) - 1;
    call_sprite_setPalette_sprite_setPaletteFromObject(palette, sprite_arg);
}

/* sprite_setPaletteFromObject: no results and no flags to set */
Next sprite_setPaletteFromObject(void) {
    sprite_set_palette_from_object(G(Rec_clear_flagged_bits_object, R6), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setPaletteFromBattleObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_object_slot_address(u32 index);
/* generated wrapper: battleObject_getByIndex_813B780 calls its typed function battle_object_slot_address directly (C values, no guest registers) */
static inline u32 call_battleObject_getByIndex_813B780_sprite_setPaletteFromBattleObject(u32 index) {
    return battle_object_slot_address(index);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_setPaletteFromBattleObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

/* sprite_setPaletteFromBattleObject: 0811BB50-0811BB64 THUMB
 * Looks up the battle object whose index is stored in the entity and
 * applies its palette (stored one-based) to the sprite. */
void set_palette_from_battle_object(S2008450 *entity) {
    /* Battle object index is at +0x0E, offset by 0x90 into the object table. */
    u32 objectIndex = (u32)entity->ChipIndex - 0x90;
    u32 battleObject = call_battleObject_getByIndex_813B780_sprite_setPaletteFromBattleObject(objectIndex);

    /* Palette byte at +3 of the battle object is one-based. */
    u32 paletteIndex = LD8(battleObject + 3) - 1;
    call_sprite_setPalette_sprite_setPaletteFromBattleObject(paletteIndex, (ObjectHeader *)entity);
}

/* sprite_setPaletteFromBattleObject(r5 = entity); no results, flags not used by callers */
Next sprite_setPaletteFromBattleObject(void) {
    set_palette_from_battle_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811BB64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r5, r8, r9, r10, r11, r12; } call_battleObject_runAIDispatchTable_813B7A0_result;
/* register form: generated wrapper: battleObject_runAIDispatchTable_813B7A0 has no typed C interface yet */
static inline call_battleObject_runAIDispatchTable_813B7A0_result call_battleObject_runAIDispatchTable_813B7A0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_runAIDispatchTable_813B7A0);
    return (call_battleObject_runAIDispatchTable_813B7A0_result){ R0, R1, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setUnk0x2c_result_sub_811BB64;
/* register form: generated wrapper: sprite_setUnk0x2c has no typed C interface yet */
static inline call_sprite_setUnk0x2c_result_sub_811BB64 call_sprite_setUnk0x2c_sub_811BB64(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setUnk0x2c);
    return (call_sprite_setUnk0x2c_result_sub_811BB64){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears the mask bit for each nonzero flag byte in a 35-byte window of the table that
 * battleObject_runAIDispatchTable returns, then calls sprite_setUnk0x2c with the mask.
 * Returns the bit left after the loop, which is always 0 (the original's final r2). */
static u32 clear_flagged_bits(Rec_clear_flagged_bits_object *object) {
    /* Index a halfword table from the object's two counters. */
    u32 table_index = (u32)object->unk_3E + (u32)object->unk_3C;
    u32 lookup = (u32)word_2023FA0[table_index].unk_00 - 0x90;

    call_battleObject_runAIDispatchTable_813B7A0_result table =
        call_battleObject_runAIDispatchTable_813B7A0(lookup, 0);

    u8 *flags = G(u8, table.r0 + 8);     /* first flag byte */
    u32 mask = 0xFFFFFFFF;
    u32 bit = 0x08000000;         /* 0x80 << 20: one bit per flag byte, moving down */
    u32 offset = 0;               /* byte offset from flags; also the loop counter */
    u32 in_group = 0;             /* position within the group of 5 */

    while (offset < 0x31) {
        if (flags[offset] != 0)
            mask &= ~bit;
        bit >>= 1;
        in_group++;
        if (in_group == 5) {
            in_group = 0;
            offset += 2;          /* gap after each group of 5 */
        }
        offset += 1;
    }

    call_sprite_setUnk0x2c_sub_811BB64(mask, table.r5);
    return bit;
}

/* Adapter. r6 = object, r5 = preserved. The battleObject and sprite wrappers overwrite r5,
 * and the original restores it with its final pop, which a typed function cannot do.
 * register form: restore the entry r5 after the wrapper calls. */
Next sub_811BB64(void) {
    u32 entry_r5 = R5;
    R2 = clear_flagged_bits(G(Rec_clear_flagged_bits_object, R6));
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── sub_811BBB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; ObjectHeader *r5; u32 r8, r9, r10, r11, r12; } call_battleObject_runAIDispatchTable_813B7A0_result_sub_811BBB8;
/* register form: generated wrapper: battleObject_runAIDispatchTable_813B7A0 has no typed C interface yet */
static inline call_battleObject_runAIDispatchTable_813B7A0_result_sub_811BBB8 call_battleObject_runAIDispatchTable_813B7A0_sub_811BBB8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_runAIDispatchTable_813B7A0);
    return (call_battleObject_runAIDispatchTable_813B7A0_result_sub_811BBB8){ R0, R1, G(ObjectHeader, R5), R8, R9, R10, R11, R12 };
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sub_811BBB8(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Build the 32-bit flag mask from one AI table. The table has 7 rows of 5 flag
 * bytes, each row followed by 2 padding bytes, starting 8 bytes into the table.
 * Flag i (in order, from bit 27 down) clears its mask bit when its byte is nonzero. */
static u32 build_flag_mask(u32 table) {
    u32 mask = 0xFFFFFFFF;
    u32 bit = 0x08000000;
    for (u32 row = 0; row < 7; row++) {
        for (u32 col = 0; col < 5; col++) {
            if (LD8(table + 8 + row * 7 + col) != 0)
                mask &= ~bit;
            bit >>= 1;
        }
    }
    return mask;
}

/* Look up the battle object's AI table, build its flag mask, and hand the mask to the sprite code. */
static void refresh_sprite_flags(S2008450 *battle_object) {
    /* Index is the 16-bit field at +0xE, minus 0x90 (wraps as a 32-bit value). */
    u32 table_index = (u32)battle_object->ChipIndex - 0x90;
    call_battleObject_runAIDispatchTable_813B7A0_result_sub_811BBB8 table =
        call_battleObject_runAIDispatchTable_813B7A0_sub_811BBB8(table_index, 0);
    u32 mask = build_flag_mask(table.r0);
    call_sprite_setUnk0x2c_sub_811BBB8(mask, table.r5);
}

/* sub_811BBB8: input r5 = battle object. Nothing is returned in r0-r3. */
Next sub_811BBB8(void) {
    refresh_sprite_flags(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setWindowStateIfInUse_811BC00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_getStructFrom2008450_result_battle_setWindowStateIfInUse_811BC00;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_battle_setWindowStateIfInUse_811BC00 call_getStructFrom2008450_battle_setWindowStateIfInUse_811BC00(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_battle_setWindowStateIfInUse_811BC00){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_setWindowStateIfInUse_811BC00: look up the window struct for lookupKey.
 * If the lookup finds it (Z clear), store stateWord as a halfword at +0x0E,
 * extraWord as a halfword at +0x18, and stateByte as a byte at +0x09.
 * Returns the value of r0 on exit: stateByte if the struct was written,
 * otherwise the lookup's r0. The lookup call leaves r1, r2 and the flags. */
static u32 set_window_state_if_in_use(u32 stateWord, u32 stateByte, u32 lookupKey, u32 extraWord) {
    call_getStructFrom2008450_result_battle_setWindowStateIfInUse_811BC00 found = call_getStructFrom2008450_battle_setWindowStateIfInUse_811BC00(lookupKey);
    if (!found.z) {
        u32 window = found.r1;
        ST16(window + 0x0E, stateWord);
        ST16(window + 0x18, extraWord);
        ST8(window + 0x09, stateByte);
        return stateByte;
    }
    return found.r0;
}

/* r0 = stateWord, r1 = stateByte, r2 = lookupKey, r3 = extraWord -> r0.
 * The flags, r1 and r2 are left by the lookup call, so they are not set here. */
Next battle_setWindowStateIfInUse_811BC00(void) {
    R0 = set_window_state_if_in_use(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordinatesIfEntityExists ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { BattleObject *sprite; bool notFound; } call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists call_getStructFrom2008450_sprite_setCoordinatesIfEntityExists(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists){ G(BattleObject, result.address), result.flagByte == 0 };
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline u32 call_sprite_setCoordinates_sprite_setCoordinatesIfEntityExists(u32 x, u32 y, BattleObject *sprite) {
    return set_sprite_coordinates(x, y, sprite).block;
}

/* Sets the x/y position of the sprite of the given entity, if the entity is in use.
 * If the entity does not exist, nothing is written and entryValue is returned unchanged.
 * Otherwise returns the value produced by the coordinate setter. */
static u32 set_sprite_coords_if_entity_exists(u32 x, u32 y, u32 entityId, u32 entryValue) {
    call_getStructFrom2008450_result_sprite_setCoordinatesIfEntityExists lookup = call_getStructFrom2008450_sprite_setCoordinatesIfEntityExists(entityId);
    if (lookup.notFound)                /* entity not in use */
        return entryValue;
    return call_sprite_setCoordinates_sprite_setCoordinatesIfEntityExists(x, y, lookup.sprite);
}

/* Adapter: x = R0, y = R1, entity id = R2, entry value = R3.
 * The original saves and restores the fifth register around its calls, so it is written back. */
Next sprite_setCoordinatesIfEntityExists(void) {
    u32 savedR5 = R5;
    R3 = set_sprite_coords_if_entity_exists(R0, R1, R2, R3);
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── sub_811BC44 ── */
/*
 * sub_811BC44: Proposed name: entity_dispatchStateTableHandler_811BC44. Reads the entity's state byte at offset
 * 8 and calls the matching handler from a four-entry table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811BC44-0811BC68 THUMB, bn6f asm32.s:30439). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811BC44_typed) */
static Next L_sub_811BC44(void) {
#define SAVE do { R0 = r0; R1 = r1; LR = lr; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811BC44:;
    /* 0811BC44: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { u32 x_ = r0; R0 = r0; R1 = r1; LR = lr;  GuestFn f_ = dispatch_fast(x_); if (f_) CALL_DIRECT(f_); else dispatch(x_);  r0 = R0; r1 = R1; r5 = R5; lr = LR; if (__builtin_expect(cpu.ret != (u32)0x811BC50, 0)) {  RET_MISMATCH(0x811BC50); } }
    /* 0811BC50: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_811BC44);
    LR = return_address;
    return R0;
}

/*
 * sub_811BC44(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_811BC44(void) {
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
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811BC68:;
    /* 0811BC68: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { R0 = r0; R1 = r1; SYNC_SNAP(R5) LR = (u32)0x811BC7C | 1u; CALL_LEAF(initGuiSprite_8002770, 0x811BC7C); SYNC_CHECK(0x811BC7C, R5); lr = LR; RET_ASSERT(0x811BC7C); }
    /* 0811BC7C: mov r0, #3 */
    r0 = 3;
    /* 0811BC7E: bl sprite_setAnimation // (u8 a1) -> void */
    { R0 = r0; SYNC_SNAP(R1, R5) LR = (u32)0x811BC82 | 1u; CALL_LEAF(sprite_setAnimation, 0x811BC82); SYNC_CHECK(0x811BC82, R1, R5); lr = LR; RET_ASSERT(0x811BC82); }
    /* 0811BC82: bl sprite_loadAnimationData // () -> void */
    {  SYNC_SNAP(R5) LR = (u32)0x811BC86 | 1u; CALL_LEAF(sprite_loadAnimationData, 0x811BC86); SYNC_CHECK(0x811BC86, R5); lr = LR; RET_ASSERT(0x811BC86); }
    /* 0811BC86: bl sprite_noShadow // () -> void */
    {  SYNC_SNAP(R5) LR = (u32)0x811BC8A | 1u; CALL_LEAF(sprite_noShadow, 0x811BC8A); SYNC_CHECK(0x811BC8A, R5); r1 = R1; lr = LR; RET_ASSERT(0x811BC8A); }
    /* 0811BC8A: mov r0, #0 */
    r0 = 0;
    /* 0811BC8C: bl sprite_setPalette // (int pallete) -> void */
    { R0 = r0; SYNC_SNAP(R1, R5) LR = (u32)0x811BC90 | 1u; CALL_LEAF(sprite_setPalette, 0x811BC90); SYNC_CHECK(0x811BC90, R1, R5); lr = LR; RET_ASSERT(0x811BC90); }
    /* 0811BC90: mov r0, #2 */
    r0 = 2;
    /* 0811BC92: bl sprite_setPriority_8002E14 */
    { R0 = r0; SYNC_SNAP(R5) LR = (u32)0x811BC96 | 1u; CALL_LEAF(sprite_setPriority_8002E14, 0x811BC96); SYNC_CHECK(0x811BC96, R5); lr = LR; RET_ASSERT(0x811BC96); }
    /* 0811BC96: ldr r0, off_811BCB8 // =off_811BCBC */
    r0 = A_off_811BCBC;
    /* 0811BC98: ldrb r1, [r5,#5] */
    r1 = LD8(r5 + 5);
    /* 0811BC9A: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 0811BC9C: ldr r0, [r0,r1] */
    r0 = LD32(r0 + r1);
    /* 0811BC9E: bl slotList_storeHalfwordAndClearField_800306C */
    { R0 = r0; SYNC_SNAP(R1, R5) LR = (u32)0x811BCA2 | 1u; CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811BCA2); SYNC_CHECK(0x811BCA2, R1, R5); lr = LR; RET_ASSERT(0x811BCA2); }
    /* 0811BCA2: mov r0, #8 */
    r0 = 8;
    /* 0811BCA4: bl sprite_setSubEntryPaletteBank_800304A */
    { R0 = r0; SYNC_SNAP(R5) LR = (u32)0x811BCA8 | 1u; CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811BCA8); SYNC_CHECK(0x811BCA8, R5); r1 = R1; lr = LR; RET_ASSERT(0x811BCA8); }
    /* 0811BCA8: mov r0, #3 */
    r0 = 3;
    /* 0811BCAA: bl sprite_setSubRecordFieldA_8003060 */
    { R0 = r0; SYNC_SNAP(R1, R5) LR = (u32)0x811BCAE | 1u; CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811BCAE); SYNC_CHECK(0x811BCAE, R1, R5); lr = LR; RET_ASSERT(0x811BCAE); }
    /* 0811BCAE: mov r0, #4 */
    r0 = 4;
    /* 0811BCB0: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811BCB2: bl sprite_runUpdateStep_811BD34 */
    {  SYNC_SNAP(R5) LR = (u32)0x811BCB6 | 1u; CALL_LEAF(sprite_runUpdateStep_811BD34, 0x811BCB6); SYNC_CHECK(0x811BCB6, R5); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x811BCB6); }
    /* 0811BCB6: pop {pc} */
    { u32 a = SP;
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
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz;
L_0811BCD8:;
    /* 0811BCD8: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0811BCDA: push {r5} */
    { u32 a = SP - 4; SP = a;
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
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7;  LR = (u32)0x811BCFA | 1u; CALL_LEAF(renderTextGfx_8045F8C, 0x811BCFA);  r1 = R1; r2 = R2; r3 = R3; lr = LR; RET_ASSERT(0x811BCFA); }
    /* 0811BCFA: pop {r5} */
    { u32 a = SP;
      r5 = LD32(a);
      SP = a + 4;
    }
    /* 0811BCFC: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 0811BCFE: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 0811BD00: pop {r4-r7,pc} */
    { u32 a = SP;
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
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0811BD34:;
    /* 0811BD34: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811BD36: bl sprite_update */
    {   LR = (u32)0x811BD3A | 1u; CALL_LEAF(sprite_update, 0x811BD3A);  lr = LR; RET_ASSERT(0x811BD3A); }
    /* 0811BD3A: pop {pc} */
    { u32 a = SP;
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
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0811BD3C:;
    /* 0811BD3C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811BD3E: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {   LR = (u32)0x811BD42 | 1u; CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811BD42);  lr = LR; RET_ASSERT(0x811BD42); }
    /* 0811BD42: pop {pc} */
    { u32 a = SP;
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
 * The handler is picked from the table at A_off_811BD7C by the object's current state byte.
 * The handler runs with the object in its object register, the submenu in its submenu register,
 * and the toolkit as eToolkit. The submenu register is restored afterwards. */

/* register form: the handler reads the submenu pointer from r6, which C cannot pass as a
 * parameter, and the original restores r6 after the call, so the caller's r6 is preserved.
 * The handler address comes from the mode handler table, which has no struct. */
static void call_submenu_handler_submenu_runModeHandler_811BD64(u32 mode_index, u32 submenu) {
    u32 handler_address = LD32(A_off_811BD7C + mode_index); /* no struct: submenu mode handler table */
    u32 saved_r6 = R6;
    R6 = submenu;
    GUEST_CALL_ADDR(handler_address);
    R6 = saved_r6;
}

static void run_submenu_mode(BattleObject *object) {
    SubMenu *submenu = eToolkit.SubmenuPtr;
    u32 mode_index = object->CurState;
    call_submenu_handler_submenu_runModeHandler_811BD64(mode_index, (uintptr_t)submenu);
}

/* submenu_runModeHandler_811BD64(r5 = object) -> no results; the handler sets its own outputs */
Next submenu_runModeHandler_811BD64(void) {
    run_submenu_mode(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── petSprite_setupSelectedNaviSprite_811BD88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_sub_811BD88;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_sub_811BD88 call_GetCurPETNavi_sub_811BD88(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_sub_811BD88){ R0, R3 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsByte_result_sub_811BD88;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_sub_811BD88 call_GetCurPETNaviStatsByte_sub_811BD88(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_sub_811BD88){ R0, R3 };
}

u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3, r5; } call_petSprite_setVisualForSelectedNavi_811BE1C_result;
/* register form: generated wrapper: petSprite_setVisualForSelectedNavi_811BE1C has no typed C interface yet */
static inline call_petSprite_setVisualForSelectedNavi_811BE1C_result call_petSprite_setVisualForSelectedNavi_811BE1C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(petSprite_setVisualForSelectedNavi_811BE1C);
    return (call_petSprite_setVisualForSelectedNavi_811BE1C_result){ R3, R5 };
}

typedef struct { u32 r2, r3, r5, r10, r11; } call_sprite_dispatchObjectUpdate_811BDCC_result;
/* register form: generated wrapper: sprite_dispatchObjectUpdate_811BDCC has no typed C interface yet */
static inline call_sprite_dispatchObjectUpdate_811BDCC_result call_sprite_dispatchObjectUpdate_811BDCC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_dispatchObjectUpdate_811BDCC);
    return (call_sprite_dispatchObjectUpdate_811BDCC_result){ R2, R3, R5, R10, R11 };
}

/* Sets up a navi sprite at 'sprite' (r5): marks it active, picks its frame
 * from the navi data, stores the frame, refreshes the visual, and dispatches it. */
static void setup_navi_sprite(S2008450 *sprite) {
    u32 frame;

    sprite->Flags = 1;                              /* mark the sprite active */

    u32 navi_id = call_GetCurPETNavi_sub_811BD88().r0;
    if (navi_id != 0) {
        frame = navi_id + 0x0B;
    } else {
        frame = call_GetCurPETNaviStatsByte_sub_811BD88(0, 0x17).r0;
        /* Add 0x17 only when the stat is nonzero and event EVENT_163 (0x163) is not set.
         * The flag is passed as movflag encodes it: high byte in r0, low byte in r1. */
        if (!call_notZero_eByte200AD04()) {
            if (call_TestEventFlagFromImmediate(0x01, 0x63).z)  /* Z set: flag not set */
                frame += 0x17;
        }
    }

    sprite->AnimationWord = frame;                  /* store the frame index */
    call_petSprite_setVisualForSelectedNavi_811BE1C(frame, (uintptr_t)sprite);
    sprite->CurState = 4;                       /* set sprite state 4 */
    call_sprite_dispatchObjectUpdate_811BDCC((uintptr_t)sprite);
}

/* petSprite_setupSelectedNaviSprite_811BD88: r5 = sprite state pointer. Results are left in r2 r3 r5 r10 r11 by the callees. */
Next petSprite_setupSelectedNaviSprite_811BD88(void) {
    setup_navi_sprite(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchObjectUpdate_811BDCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 status_value; bool z, n; } call_object_checkStatusFlag_811BE90_result;
/* register form: generated wrapper: object_checkStatusFlag_811BE90 has no typed C interface yet */
static inline call_object_checkStatusFlag_811BE90_result call_object_checkStatusFlag_811BE90(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_checkStatusFlag_811BE90);
    return (call_object_checkStatusFlag_811BE90_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 scratch0, scratch1, scratch2, scratch3, scratch4, object; bool z, n, c, v; } call_sprite_update_result_sprite_dispatchObjectUpdate_811BDCC;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_dispatchObjectUpdate_811BDCC call_sprite_update_sprite_dispatchObjectUpdate_811BDCC(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_dispatchObjectUpdate_811BDCC){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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
static u32 dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(BattleObject *object) {
    u32 state_index = object->CurAction;
    u32 handler = off_811BDE8[state_index / sizeof(*off_811BDE8)]; /* Per-state handler jump table */
    u32 object_addr = (uintptr_t)object;

    object_addr = call_status_handler(handler, state_index, object_addr);

    if (call_object_checkStatusFlag_811BE90(object_addr).z)
        return object_addr;                 /* check failed: leave the sprite alone */
    return call_sprite_update_sprite_dispatchObjectUpdate_811BDCC(G(BattleObject, object_addr)).object;
}

/* sprite_dispatchObjectUpdate_811BDCC(r5 = object) -> r5 */
Next sprite_dispatchObjectUpdate_811BDCC(void) {
    R5 = dispatch_object_update_sprite_dispatchObjectUpdate_811BDCC(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811BDEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result; } call_adjustSpriteByOffset_811BE9C_result;
/* register form: generated wrapper: adjustSpriteByOffset_811BE9C has no typed C interface yet */
static inline call_adjustSpriteByOffset_811BE9C_result call_adjustSpriteByOffset_811BE9C(u32 r5) {
    R5 = r5;
    GUEST_CALL(adjustSpriteByOffset_811BE9C);
    return (call_adjustSpriteByOffset_811BE9C_result){ R3 };
}

/* Repositions the object's sprite by its per-type offset and returns the callee's result. */
static u32 forward_adjust_sprite_offset(u32 object_addr) {
    return call_adjustSpriteByOffset_811BE9C(object_addr).result;
}

/* sub_811BDEC(r5) -> r3 */
Next sub_811BDEC(void) {
    R3 = forward_adjust_sprite_offset(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_makeSpriteUnscalableMode_811BDF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_submenu_makeSpriteUnscalableMode_811BDF4(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Clears the sprite's scale counter and makes it unscalable. The original is a pure
 * tail-forward: it calls the sprite routine and returns straight to its caller, so the
 * callee's registers and flags are left as they are. */
static void sprite_make_unscalable_mode(S2008450 *sprite) {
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
typedef struct { BattleObject *entry; bool z; } call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC call_getStructFrom2008450_sprite_setPositionByStructIndex_811BDFC(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC){ G(BattleObject, result.address), result.flagByte == 0 };
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_setPositionByStructIndex_811BDFC(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Sets a sprite's coordinates from the struct at the given index, if that struct exists.
 * x, y: the two coordinate values, passed through to sprite_setCoordinates.
 * structIndex: index looked up by getStructFrom2008450.
 * callerValue: the caller's value of this argument. The original's pop restores it on every path,
 * so it is returned unchanged. */
u32 set_position_by_struct_index(u32 x, u32 y, u32 structIndex, u32 callerValue) {
    call_getStructFrom2008450_result_sprite_setPositionByStructIndex_811BDFC found = call_getStructFrom2008450_sprite_setPositionByStructIndex_811BDFC(structIndex);
    if (found.z)
        return callerValue;              /* no struct at that index: nothing to do */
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
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result call_initGuiSprite_8002770(u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result call_sprite_setSubEntryPaletteBank_800304A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result){ R2 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0, R3 };
}

typedef struct { u32 r0; } call_GetCurPETNaviStatsByte_result;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result call_GetCurPETNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result){ R0 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result call_sprite_setPriority_8002E14(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setCoordinates_result;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result call_sprite_setCoordinates(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Initialize (or stamp) the GUI sprite for the given slot.
 *  r0 = slot index, r5 = sprite record, r3_in = caller's r3, returned unchanged on early return.
 *  Returns r3 set by sprite_setCoordinates on the full path. */
static u32 init_pet_navi_sprite(u32 slot_index, S2008450 *sprite_record, u32 r3_in) {
    /* Mark the sprite record as "entered" (state 1). */
    sprite_record->Flags = 1;

    /* Look up the sprite-type table for this slot. If zero, the slot has no entry;
     * return with r3 preserved from the caller. */
    u32 table_val = byte_811BF94[slot_index];
    if (table_val == 0)
        return r3_in;

    /* Bring up the GUI sprite shell. The sprite type comes from the table, the flag is 1. */
    call_initGuiSprite_8002770(table_val, 1, sprite_record);

    /* Mark the sprite record as fully initialized (state 0x23). */
    sprite_record->Flags = 0x23;

    /* Set animation 0, pull in the frame data, disable the shadow, set palette bank 4. */
    call_sprite_setAnimation(0, (u32)(uintptr_t)sprite_record);
    call_sprite_loadAnimationData((u32)(uintptr_t)sprite_record);
    call_sprite_noShadow((u32)(uintptr_t)sprite_record);
    call_sprite_setSubEntryPaletteBank_800304A(4, (u32)(uintptr_t)sprite_record);

    /* Pick the palette index from the kind byte at sprite_record+0xC.
     *   - kind 0x17 is the current PET Navi: ask the live Navi for stats byte 0x0E. If the
     *     Navi has no data (0xFF), use the "no data" palette (0x0C); otherwise look the
     *     palette up in the table at index 0x17.
     *   - any other kind: look the palette up directly at offset = kind. */
    u8 kind = sprite_record->Animation;
    u8 palette_index;
    if (kind == 0x17) {
        u8 navi = call_GetCurPETNavi().r0;
        u8 stat_byte = call_GetCurPETNaviStatsByte(navi, 0xE).r0;
        if (stat_byte == 0xFF) {
            palette_index = 0x0C;
        } else {
            palette_index = byte_811BFD8[23];
        }
    } else {
        palette_index = byte_811BFD8[kind];
    }
    call_sprite_setPalette(palette_index, (u32)(uintptr_t)sprite_record);

    /* Stash a magic halfword (0x120) in the slot list, then set BG priority to 2. */
    call_slotList_storeHalfwordAndClearField_800306C(0x120, sprite_record);
    call_sprite_setPriority_8002E14(2, sprite_record);

    /* Sub-record field A holds a per-kind visual variant. Re-read kind — intervening
     * sprite helpers may have modified sprite_record+0xC. */
    u8 kind2 = sprite_record->Animation;
    call_sprite_setSubRecordFieldA_8003060(byte_811BFB6[kind2], (u32)(uintptr_t)sprite_record);

    /* Coordinates come from a packed (x, y) s16 table indexed by kind. Re-read kind. */
    u8 kind3 = sprite_record->Animation;
    const Rec_byte_811BF0C *xy_base = &byte_811BF0C[kind3];
    s16 x = xy_base->unk_00;
    s16 y = xy_base->unk_02;
    /* ldrsh sign-extends, so cast through s32 to u32. */
    return call_sprite_setCoordinates(x, y, (u32)(uintptr_t)sprite_record).r3;
}

Next petSprite_setVisualForSelectedNavi_811BE1C(void) {
    R3 = init_pet_navi_sprite(R0, G(S2008450, R5), R3);
    RETURN_TO_CALLER();
}

/* ── object_checkStatusFlag_811BE90 ── */
/* Reads the status byte of the object in r5: the byte at table[obj->field_0xC].
 * Returns the byte; the caller only needs its zero/nonzero state. */
static u8 read_object_status_flag(Rec_read_object_status_flag_obj *obj) {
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
#define SPRITE_FLAG_TABLE   byte_811BF94

/* Values written to the sprite object's first byte after repositioning. */
#define SPRITE_ATTR_NORMAL  0x01
#define SPRITE_ATTR_SPECIAL 0x23

typedef struct { u32 x, y; } Coords2D;

/* register form: calls sprite_getCoordinates outside this file, which has no typed C interface yet */
static Coords2D get_sprite_coords(void) {
    GUEST_CALL(sprite_getCoordinates);
    Coords2D c = { R0, R1 };
    return c;
}

/* register form: calls sprite_setCoordinates outside this file, which has no typed C interface yet.
 * Leaves R3 and flags C,V in the guest state (callers rely on this). */
static void set_sprite_coords(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 flag_val, attr, flag_table; } AdjustResult;

/* Reposition a sprite by its per-type offset, then tag it normal or special.
 * The sprite ID is re-read after setCoordinates because the callee may update obj+0xC. */
static AdjustResult adjust_sprite_offset(S2008450 *obj) {
    Coords2D pos = get_sprite_coords();

    u32 id    = obj->Animation;
    Rec_byte_811BF0C *table = (Rec_byte_811BF0C *)SPRITE_OFFSET_TABLE;
    u32 idx   = id << 2;

    u32 new_x = pos.x + LDS16((u32)(uintptr_t)table + idx);
    u32 new_y = pos.y + LDS16((u32)(uintptr_t)table + idx + 2);
    set_sprite_coords(new_x, new_y);

    /* Re-read sprite ID after setCoordinates (callee may have updated [obj+0xC]). */
    u8 *flag_table = (u8 *)SPRITE_FLAG_TABLE;
    u32 id_after   = obj->Animation;
    u32 flag_val   = flag_table[id_after];
    u32 attr       = (flag_val != 0) ? SPRITE_ATTR_SPECIAL : SPRITE_ATTR_NORMAL;
    obj->Flags = attr;

    AdjustResult res = { flag_val, attr, (u32)(uintptr_t)flag_table };
    return res;
}

/* adjustSpriteByOffset_811BE9C(r5 = sprite object ptr) -> r0 r1 r2 r3 lr, flags nz c v */
Next adjustSpriteByOffset_811BE9C(void) {
    AdjustResult res = adjust_sprite_offset(G(S2008450, R5));
    R0 = res.flag_val;
    R1 = res.attr;
    R2 = res.flag_table;
    /* R3 and C,V left by sprite_setCoordinates GUEST_CALL; only NZ come from TST. */
    SET_FLAGS_NZ(res.flag_val);
    RETURN_TO_CALLER();
}

/* ── struct_setRecordStatusByKind_811BED4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { Rec_getStructFrom2008450_result_sub_811BED4_address *address; bool z; } call_getStructFrom2008450_result_sub_811BED4;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811BED4 call_getStructFrom2008450_sub_811BED4(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811BED4){ G(Rec_getStructFrom2008450_result_sub_811BED4_address, result.address), result.flagByte == 0 };
}

/* Mark the object's state byte (offset 0) from a lookup table keyed by its byte at offset 0xC.
 * Does nothing if getStructFrom2008450 finds no object (Z set).
 * enable_flag == 0 stores 1 unconditionally; otherwise stores 0x23 when the table entry is non-zero. */
void set_object_state_byte(u32 enable_flag, u32 object_id) {
    call_getStructFrom2008450_result_sub_811BED4 found = call_getStructFrom2008450_sub_811BED4(object_id);
    if (found.z)
        return;

    u32 state = 1;
    if (enable_flag != 0) {
        u8 table_index = found.address->unk_0C;
        u8 table_entry = byte_811BF94[table_index];
        if (table_entry != 0)
            state = 0x23;
    }
    found.address->unk_00 = state;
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

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sprite_spawnObjectType23;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_spawnObjectType23 call_sprite_loadAnimationData_sprite_spawnObjectType23(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_spawnObjectType23){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_sprite_spawnObjectType23;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_sprite_spawnObjectType23 call_sprite_noShadow_sprite_spawnObjectType23(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_sprite_spawnObjectType23){ R1 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sprite_spawnObjectType23(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sprite_spawnObjectType23;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sprite_spawnObjectType23 call_sprite_setSubEntryPaletteBank_800304A_sprite_spawnObjectType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sprite_spawnObjectType23){ R2 };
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

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_sprite_spawnObjectType23;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sprite_spawnObjectType23 call_sprite_setPriority_8002E14_sprite_spawnObjectType23(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sprite_spawnObjectType23){ R2 };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_sprite_spawnObjectType23(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sub_811C07C_result;
/* register form: generated wrapper: sub_811C07C has no typed C interface yet */
static inline call_sub_811C07C_result call_sub_811C07C(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sub_811C07C);
    return (call_sub_811C07C_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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
    GUEST_CALL_ADDR(0x08002774u);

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
 * loc_8002774. The last wrapper call (sub_811C07C) leaves r0-r5 and the flags as the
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

/* ── sub_811C07C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sub_811C07C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_811C07C call_sprite_update_sub_811C07C(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_811C07C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_811C07C: tail-style pass-through to sprite_update. Its results (r0-r5 and the
 * flags) are the callee's own, so they are returned unchanged. The return goes back
 * to the caller via the saved return address, as in the original's pop {pc}. */
static call_sprite_update_result_sub_811C07C update_sprite_and_pass_results(S2008450 *sprite) {
    return call_sprite_update_sub_811C07C(sprite);
}

/* sub_811C07C(r5 = sprite) -> r0..r5, flags, as left by sprite_update */
Next sub_811C07C(void) {
    call_sprite_update_result_sub_811C07C result = update_sprite_and_pass_results(G(S2008450, R5));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R4 = result.r4;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── sub_811C084 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C084(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Forwards to sprite_clearScaleCounterAndMakeUnscalable_804668A with r5 as its argument.
 * The callee's results (r0-r7, flags, lr) stay in the registers, so nothing is returned here. */
static void forward_clear_scale_counter_sub_811C084(S2008450 *r5_value) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C084(r5_value);
}

/* sub_811C084: push {lr}; bl sprite_clearScaleCounterAndMakeUnscalable_804668A; pop {pc}
 * Calls the sprite routine, then returns to the caller's saved lr. The pop restores the
 * entry lr, so it is saved before the call and put back before returning. */
Next sub_811C084(void) {
    u32 caller_lr = LR;
    forward_clear_scale_counter_sub_811C084(G(S2008450, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_dispatchStateHandler ── */
/* Call one state handler through its code address. The handler address and
 * the state offset are passed in the first two argument registers, as in the original at the call. */
void call_object_state_handler(u32 handler, u32 stateOffset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = stateOffset;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current state: initialise the centred sprite,
 * update the sprite timer, or sub_811C10E. The handler finds the object in the object register. */
static void dispatch_object_state_object_dispatchStateHandler(BattleObject *object) {
    u32 stateOffset = object->CurState;
    /* State handler table, indexed by the state byte offset */
    u32 handler = off_811C0A0[stateOffset / sizeof(*off_811C0A0)];

    call_object_state_handler(handler, stateOffset);
}

/* object_dispatchStateHandler(object in the object register); the remaining outputs are left as the handler leaves them */
Next object_dispatchStateHandler(void) {
    dispatch_object_state_object_dispatchStateHandler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initCenteredSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_object_initCenteredSprite;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_object_initCenteredSprite call_initGuiSprite_8002770_object_initCenteredSprite(u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_object_initCenteredSprite){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_initCenteredSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_initCenteredSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initCenteredSprite call_sprite_loadAnimationData_object_initCenteredSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initCenteredSprite){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_object_initCenteredSprite;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_object_initCenteredSprite call_sprite_noShadow_object_initCenteredSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_object_initCenteredSprite){ R1 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initCenteredSprite(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_object_initCenteredSprite;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initCenteredSprite call_sprite_setSubEntryPaletteBank_800304A_object_initCenteredSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initCenteredSprite){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_object_initCenteredSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_object_initCenteredSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initCenteredSprite call_sprite_setPriority_8002E14_object_initCenteredSprite(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initCenteredSprite){ R2 };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_object_initCenteredSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r2, r3, r5; } call_object_updateSpriteTimerState8_result;
/* register form: generated wrapper: object_updateSpriteTimerState8 has no typed C interface yet */
static inline call_object_updateSpriteTimerState8_result call_object_updateSpriteTimerState8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateSpriteTimerState8);
    return (call_object_updateSpriteTimerState8_result){ R2, R3, R5 };
}

static void init_centered_sprite(S2008450 *object, u32 spriteParam) {
    object->Flags = 0x23;
    call_initGuiSprite_8002770_object_initCenteredSprite(0x3D, spriteParam, object);
    call_sprite_setAnimation_object_initCenteredSprite(4, (uintptr_t)object);
    call_sprite_loadAnimationData_object_initCenteredSprite((uintptr_t)object);
    call_sprite_noShadow_object_initCenteredSprite((uintptr_t)object);

    call_slotList_storeHalfwordAndClearField_800306C_object_initCenteredSprite(0x3C0, object);
    call_sprite_setSubEntryPaletteBank_800304A_object_initCenteredSprite(15, (uintptr_t)object);
    call_sprite_setSubRecordFieldA_8003060_object_initCenteredSprite(0, (uintptr_t)object);
    call_sprite_setPriority_8002E14_object_initCenteredSprite(1, object);

    /* Center horizontally before reusing the Y coordinate field as a timer. */
    call_sprite_setCoordinates_object_initCenteredSprite(120, object->Params, (uintptr_t)object);
    object->CurState = 4;
    object->Param1 = 16;
    call_object_updateSpriteTimerState8((uintptr_t)object);
}

Next object_initCenteredSprite(void) {
    init_centered_sprite(G(S2008450, R5), R1);
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteTimerState8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 SpriteStatus, SpriteFrame, SpriteTempA, SpriteStructPtr, Object; } call_sprite_update_result_object_updateSpriteTimerState8;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_updateSpriteTimerState8 call_sprite_update_object_updateSpriteTimerState8(BattleObject *object_addr) {
    R5 = (u32)(uintptr_t)object_addr;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_updateSpriteTimerState8){ R1, R2, R3, R4, R5 };
}

#define OBJ_STATE_TIMER_EXPIRED 8

/* Advance the object's sprite animation and count down its timer;
 * when the timer runs out, move the object to state 8. */
void update_sprite_timer_state8(BattleObject *obj) {
    /* the sprite routine works on the object by address; its results are not needed here */
    call_sprite_update_object_updateSpriteTimerState8(obj);

    s32 remaining = obj->Param1 - 1;
    obj->Param1 = remaining;
    /* a timer that was already 0 goes negative here and also counts as expired */
    if (remaining <= 0)
        obj->CurState = OBJ_STATE_TIMER_EXPIRED;
}

/* object_updateSpriteTimerState8(r5 = object) */
Next object_updateSpriteTimerState8(void) {
    update_sprite_timer_state8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811C10E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_811C10E;
/* register form: generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A has no typed C interface yet */
static inline call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_811C10E call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C10E(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
    return (call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result_sub_811C10E){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: call_8002676 has no generated wrapper. It works on the object
 * already in r5, so there are no arguments to set up. */
static void run_call_8002676(void) {
    GUEST_CALL(call_8002676);
}

/* Run call_8002676 on the object's sprite, then clear the sprite's scale counter
 * and make it unscalable. */
static void refresh_sprite_and_disable_scaling(S2008450 *object) {
    run_call_8002676();
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C10E(object);
}

/* sub_811C10E(r5 = object); r2, r3 and r5 are left as the callees set them */
Next sub_811C10E(void) {
    refresh_sprite_and_disable_scaling(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBeastOutGuiState_811C11C ── */
/* Battle-state dispatcher: the byte at object+8 selects one of three handlers
 * (battleObject_initBeastOutOverworldGui_811C13C / reqBBS_updateFrame_811C18C / battle_beastOutGuiClearSpriteScale_811C1A4) from the table at off_811C130,
 * which is then called. The handler's results (r2 r3 r5 r10 r11) are left
 * behind in the guest registers by the callee itself, so nothing is passed
 * back through return values here. */

/* register form: indirect call through the handler table (mov lr, pc / bx r0);
 * r0 and r1 hold the same values the original leaves in them at the bx */
static void call_state_handler_sub_811C11C(u32 handler, u32 index) {
    R0 = handler;
    R1 = index;
    GUEST_CALL_ADDR(handler);
}

/* Look up the handler for the object's current state and run it. */
static void run_state_handler(S2008450 *object) {
    u32 index = object->CurState;            /* raw table byte offset, not scaled */
    u32 handler = off_811C130[index / sizeof(*off_811C130)];
    call_state_handler_sub_811C11C(handler, index);
}

/* battle_dispatchBeastOutGuiState_811C11C(r5 = object, lr = return address) -> r2 r3 r5 r10 r11 from callee */
Next battle_dispatchBeastOutGuiState_811C11C(void) {
    run_state_handler(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastOutOverworldGui_811C13C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_first, object, scratch_last; } call_initGuiSprite_8002770_result_battleObject_initBeastOutOverworldGui_811C13C;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_battleObject_initBeastOutOverworldGui_811C13C call_initGuiSprite_8002770_battleObject_initBeastOutOverworldGui_811C13C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_battleObject_initBeastOutOverworldGui_811C13C){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initBeastOutOverworldGui_811C13C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 anim_value, anim_data, object; } call_sprite_loadAnimationData_result_battleObject_initBeastOutOverworldGui_811C13C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initBeastOutOverworldGui_811C13C call_sprite_loadAnimationData_battleObject_initBeastOutOverworldGui_811C13C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initBeastOutOverworldGui_811C13C){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initBeastOutOverworldGui_811C13C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 sub_entry; } call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initBeastOutOverworldGui_811C13C;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initBeastOutOverworldGui_811C13C call_sprite_setSubEntryPaletteBank_800304A_battleObject_initBeastOutOverworldGui_811C13C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initBeastOutOverworldGui_811C13C){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initBeastOutOverworldGui_811C13C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 priority_value, sub_entry; } call_sprite_setPriority_8002E14_result_battleObject_initBeastOutOverworldGui_811C13C;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_initBeastOutOverworldGui_811C13C call_sprite_setPriority_8002E14_battleObject_initBeastOutOverworldGui_811C13C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_initBeastOutOverworldGui_811C13C){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battleObject_initBeastOutOverworldGui_811C13C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battleObject_initBeastOutOverworldGui_811C13C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_battleObject_initBeastOutOverworldGui_811C13C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 update_first, update_second, object; } call_reqBBS_updateFrame_811C18C_result;
/* register form: generated wrapper: reqBBS_updateFrame_811C18C has no typed C interface yet */
static inline call_reqBBS_updateFrame_811C18C_result call_reqBBS_updateFrame_811C18C(u32 r5) {
    R5 = r5;
    GUEST_CALL(reqBBS_updateFrame_811C18C);
    return (call_reqBBS_updateFrame_811C18C_result){ R2, R3, R5 };
}

/* Sets up the beast-out overworld GUI sprite for a battle object: marks the
 * object's flags, loads the GUI sprite, configures animation, shadow, palette,
 * priority and position, then runs one frame update.
 * Returns the object address left by that frame update. */
static u32 init_beast_out_overworld_gui(u32 gui_arg, S2008450 *battle_object) {
    S2008450 *object = battle_object;

    G(BattleObject, object)->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);
    object = G(S2008450, call_initGuiSprite_8002770_battleObject_initBeastOutOverworldGui_811C13C(0x3E, gui_arg, (u32)(uintptr_t)object).object);
    call_sprite_setAnimation_battleObject_initBeastOutOverworldGui_811C13C(0, (u32)(uintptr_t)object);
    object = G(S2008450, call_sprite_loadAnimationData_battleObject_initBeastOutOverworldGui_811C13C((u32)(uintptr_t)object).object);
    call_sprite_noShadow_battleObject_initBeastOutOverworldGui_811C13C((u32)(uintptr_t)object);
    call_sprite_setSubEntryPaletteBank_800304A_battleObject_initBeastOutOverworldGui_811C13C(0, (u32)(uintptr_t)object);
    call_sprite_setPalette_battleObject_initBeastOutOverworldGui_811C13C(0, (u32)(uintptr_t)object);
    call_sprite_setPriority_8002E14_battleObject_initBeastOutOverworldGui_811C13C(3, (u32)(uintptr_t)object);
    call_slotList_storeHalfwordAndClearField_800306C_battleObject_initBeastOutOverworldGui_811C13C(0x390, (u32)(uintptr_t)object);
    call_sprite_setSubRecordFieldA_8003060_battleObject_initBeastOutOverworldGui_811C13C(0, (u32)(uintptr_t)object);
    G(BattleObject, object)->CurState = CUR_STATE_UPDATE;
    call_sprite_setCoordinates_battleObject_initBeastOutOverworldGui_811C13C(0xD8, 7, (u32)(uintptr_t)object);
    return call_reqBBS_updateFrame_811C18C((u32)(uintptr_t)object).object;
}

/* battleObject_initBeastOutOverworldGui_811C13C: inputs r1 (gui arg), r5 (battle object) -> r5 */
Next battleObject_initBeastOutOverworldGui_811C13C(void) {
    R5 = init_beast_out_overworld_gui(R1, G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_updateFrame_811C18C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: reqBBS_81406FC has no typed C interface yet */
static inline void call_reqBBS_81406FC(u32 gui_object) {
    R5 = gui_object;
    GUEST_CALL(reqBBS_81406FC);
}

typedef struct { u32 result0, result1, result2, result3, result4, result5; bool zero, negative, carry, overflow; } call_sprite_update_result_sub_811C18C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_811C18C call_sprite_update_sub_811C18C(u32 object_list) {
    R5 = object_list;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_811C18C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* reqBBS_updateFrame_811C18C — per-frame update of the request BBS screen.
 *
 * Refreshes the request BBS GUI object (eReqBBSGui), then advances the sprite
 * update for the object list passed in by the caller. The result registers and
 * flags left by sprite_update are not used here.
 */
static void sub_811C18C_body(u32 object_list)
{
    /* Refresh the request BBS GUI; it is driven through the eReqBBSGui object. */
    call_reqBBS_81406FC(A_eReqBBSGui);

    /* Advance the sprite update with the caller's object list (the GUI object list). */
    call_sprite_update_sub_811C18C(object_list);
}

Next reqBBS_updateFrame_811C18C(void)
{
    sub_811C18C_body(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastOutGuiClearSpriteScale_811C1A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_beastOutGuiClearSpriteScale_811C1A4(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Beast-out GUI helper: clears the sprite's scale counter and makes it unscalable.
 * The original is a pure tail call (push lr; bl; pop pc), so the callee's
 * results in r0-r7 and the flags are what the caller receives. */
static void clear_beast_out_sprite_scale(S2008450 *sprite) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_beastOutGuiClearSpriteScale_811C1A4(sprite);
}

/* battle_beastOutGuiClearSpriteScale_811C1A4(r5 = sprite) -> r0-r7, flags (set by the callee) */
Next battle_beastOutGuiClearSpriteScale_811C1A4(void) {
    clear_beast_out_sprite_scale(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchByClass_811C1AC ── */
/* Dispatch on a battle object's class-selector byte at [obj+8].
 * The three handlers are outside this file with no typed C interface yet.
 * All of R2–R12, R5, and LR pass through to the callee unchanged;
 * the callee's GUEST_CALL leaves every output register (R0, R1, R2–R12, LR)
 * and condition flags in their final state, so the adapter writes nothing back. */

/* register form: calls sprite_setupGuiResourceObject_811C1CC outside this file, which has no typed C interface yet */
static void call_battle_handler_0(u32 obj, u8 idx,
    u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r10, u32 r11, u32 r12, u32 lr) {
    R1 = idx; R2 = r2; R3 = r3; R4 = r4; R5 = obj;
    R6 = r6; R7 = r7; R8 = r8; R9 = r9; R10 = r10; R11 = r11; R12 = r12; LR = lr;
    GUEST_CALL(sprite_setupGuiResourceObject_811C1CC);
}

/* register form: calls sprite_updateAnimPassthrough_811C22C outside this file, which has no typed C interface yet */
static void call_battle_handler_1(S2008450 *obj, u8 idx,
    u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r10, u32 r11, u32 r12, u32 lr) {
    R1 = idx; R2 = r2; R3 = r3; R4 = r4; R5 = (u32)(uintptr_t)obj;
    R6 = r6; R7 = r7; R8 = r8; R9 = r9; R10 = r10; R11 = r11; R12 = r12; LR = lr;
    GUEST_CALL(sprite_updateAnimPassthrough_811C22C);
}

/* register form: calls battle_objectClearSpriteScale_811C234 outside this file, which has no typed C interface yet */
static void call_battle_handler_2(S2008450 *obj, u8 idx,
    u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r10, u32 r11, u32 r12, u32 lr) {
    R1 = idx; R2 = r2; R3 = r3; R4 = r4; R5 = (u32)(uintptr_t)obj;
    R6 = r6; R7 = r7; R8 = r8; R9 = r9; R10 = r10; R11 = r11; R12 = r12; LR = lr;
    GUEST_CALL(battle_objectClearSpriteScale_811C234);
}

/* Select handler by the class-offset byte stored at [obj + 8].
 * Valid values are 0, 4, or 8 (word offsets into the dispatch table). */
static void dispatch_battle_object(S2008450 *obj,
    u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r10, u32 r11, u32 r12, u32 lr) {
    u8 class_off = obj->CurState;
    if (class_off == 0)
        call_battle_handler_0((u32)(uintptr_t)obj, class_off, r2, r3, r4, r6, r7, r8, r9, r10, r11, r12, lr);
    else if (class_off == 4)
        call_battle_handler_1(obj, class_off, r2, r3, r4, r6, r7, r8, r9, r10, r11, r12, lr);
    else
        call_battle_handler_2(obj, class_off, r2, r3, r4, r6, r7, r8, r9, r10, r11, r12, lr);
}

/* battle_dispatchByClass_811C1AC(r5 = battle object, r2-r4/r6-r12/lr = handler args) -> all regs + flags */
Next battle_dispatchByClass_811C1AC(void) {
    dispatch_battle_object(G(S2008450, R5), R2, R3, R4, R6, R7, R8, R9, R10, R11, R12, LR);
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
static void setup_gui_sprite_object(S2008450 *work) {
    work->Flags = 0x23;                       /* object type / handler id */

    init_gui_sprite_sub_811C1CC(0x69, A_unk_20222A0);  /* spawn the GUI sprite resource */
    sprite_set_animation_sub_811C1CC(0);
    sprite_load_animation_data_sub_811C1CC();
    sprite_no_shadow_sub_811C1CC();
    sprite_set_palette_sub_811C1CC(0);
    sprite_set_priority_sub_811C1CC(2);
    slot_list_store_halfword_and_clear_field_sub_811C1CC(0xF0);
    sprite_set_sub_entry_palette_bank_sub_811C1CC(5);
    sprite_set_sub_record_field_a_sub_811C1CC(3);

    work->CurState = 4;                      /* sub-state for later updates */

    sprite_set_position_by_id(0x78, 0x28, work->ListIndex);
    sprite_update_anim_passthrough();
}

/* sprite_setupGuiResourceObject_811C1CC(r4, r5 = object work area, r6, r7) -> r0-r3, nz, c, v from
 * the final sprite_updateAnimPassthrough call; r4-r7 preserved. */
Next sprite_setupGuiResourceObject_811C1CC(void) {
    setup_gui_sprite_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_updateAnimPassthrough_811C22C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first, second, third, fourth, fifth, sixth; bool z, n, c, v; } call_sprite_update_result_sprite_updateAnimPassthrough_811C22C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_updateAnimPassthrough_811C22C call_sprite_update_sprite_updateAnimPassthrough_811C22C(S2008450 *sprite) {
    R5 = (u32)(uintptr_t)sprite;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_updateAnimPassthrough_811C22C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_updateAnimPassthrough_811C22C: calls sprite_update with the object's sprite and
 * returns its third, fourth and sixth results. The original saves and restores the link
 * register around the call, so RETURN_TO_CALLER() returns to the original caller. */
typedef struct {
    u32 third;
    u32 fourth;
    u32 sixth;
} SpriteUpdatePassResult;

static SpriteUpdatePassResult sprite_update_passthrough(S2008450 *sprite) {
    call_sprite_update_result_sprite_updateAnimPassthrough_811C22C sprite_update_result = call_sprite_update_sprite_updateAnimPassthrough_811C22C(sprite);
    SpriteUpdatePassResult pass_result = { sprite_update_result.third, sprite_update_result.fourth, sprite_update_result.sixth };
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
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_battle_objectClearSpriteScale_811C234(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Clear the sprite scale counter and make the sprite unscalable.
 * The original is a bare tail-style call: bl into the callee, then pop {pc}
 * returns to the caller. The callee's results and flags are left as they are. */
static void object_clear_sprite_scale(S2008450 *object_ptr) {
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
typedef struct { BattleObject *spriteStruct; bool z; } call_getStructFrom2008450_result_sprite_setPositionById_811C23C;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sprite_setPositionById_811C23C call_getStructFrom2008450_sprite_setPositionById_811C23C(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sprite_setPositionById_811C23C){ G(BattleObject, result.address), result.flagByte == 0 };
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
static u32 set_sprite_position_by_id(u32 x, u32 y, u32 id, u32 callerSprite) {
    call_getStructFrom2008450_result_sprite_setPositionById_811C23C found = call_getStructFrom2008450_sprite_setPositionById_811C23C(id);

    if (!found.z)
        call_sprite_setCoordinates_sprite_setPositionById_811C23C(x, y, found.spriteStruct);   /* spriteStruct = the object's sprite struct */

    return callerSprite;
}

/* sprite_setPositionById_811C23C(x, y, id); the caller's sprite value is preserved */
Next sprite_setPositionById_811C23C(void) {
    R5 = set_sprite_position_by_id(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── sub_811C25C ── */
/* Call a state handler through its code address. The handler address and the
 * state index are left in the first two argument registers, as the original does at the call. */
static void call_state_handler_sub_811C25C(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current state:
 * sub_811C27C, sprite_updateCurrentObject_811C298 or sub_811C2A0.
 * The state is stored pre-scaled (0, 4, 8), so it indexes the handler table directly in bytes. */
static void run_state_handler_sub_811C25C(BattleObject *object) {
    u32 state = object->CurState;
    u32 handler = off_811C270[state / sizeof(*off_811C270)]; /* Three-entry state handler jump table in ROM */

    call_state_handler_sub_811C25C(handler, state);
}

/* sub_811C25C(r5 = object); registers and flags are whatever the handler leaves */
Next sub_811C25C(void) {
    run_state_handler_sub_811C25C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811C27C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_sub_811C27C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_sprite_updateCurrentObject_811C298_result;
/* register form: generated wrapper: sprite_updateCurrentObject_811C298 has no typed C interface yet */
static inline call_sprite_updateCurrentObject_811C298_result call_sprite_updateCurrentObject_811C298(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_updateCurrentObject_811C298);
    return (call_sprite_updateCurrentObject_811C298_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Check status: the last run compared nothing, because its only captured call
 * was out of domain. It reported no compile error or behaviour difference, so
 * the logic is unchanged. Equivalence is still unverified and needs a captured
 * call that is in domain. */

/* Fields of the object in r5 that this routine sets */
enum {
    SPRITE_OBJ_FLAGS = 0x0,
    SPRITE_OBJ_STATE = 0x8
};

enum {
    SPRITE_OBJ_ACTIVE = 1,
    SPRITE_OBJ_START_STATE = 4,
    SPRITE_OBJ_START_X = 0xB0,
    SPRITE_OBJ_START_Y = 0x40
};

/* Activate the sprite object, place it at its starting position and run its
 * first update. */
static void init_sprite_object(S2008450 *object) {
    object->Flags = SPRITE_OBJ_ACTIVE;
    object->CurState = SPRITE_OBJ_START_STATE;
    call_sprite_setCoordinates_sub_811C27C(SPRITE_OBJ_START_X, SPRITE_OBJ_START_Y, (uintptr_t)object);

    /* the state is written again after positioning, as in the original */
    object->CurState = SPRITE_OBJ_START_STATE;

    /* r0-r3 and the flags are left as the update leaves them */
    call_sprite_updateCurrentObject_811C298(object);
}

/* sub_811C27C(r5 = sprite object) */
Next sub_811C27C(void) {
    init_sprite_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_updateCurrentObject_811C298 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sub_811C298;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_811C298 call_sprite_update_sub_811C298(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_811C298){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance the sprite of the current object by one step.
 * Everything the callers read afterwards (r0-r5 and the flags) is what
 * sprite_update leaves behind. */
void update_object_sprite_sprite_updateCurrentObject_811C298(S2008450 *object) {
    call_sprite_update_sub_811C298(object);
}

/* sprite_updateCurrentObject_811C298(r5 = object) */
Next sprite_updateCurrentObject_811C298(void) {
    update_object_sprite_sprite_updateCurrentObject_811C298(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811C2A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C2A0(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Calls the sprite helper with r5 and hands back the caller's return address.
 * The helper leaves its registers and flags in place, and the original's push/pop
 * of lr is just saving the caller's return address across that call. */
static u32 clear_scale_counter_and_return(S2008450 *r5, u32 return_address) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811C2A0(r5);
    return return_address;
}

/* sub_811C2A0(r5 = argument, lr = return address): pass through to the helper,
 * then return to the caller. */
Next sub_811C2A0(void) {
    LR = clear_scale_counter_and_return(G(S2008450, R5), LR);
    RETURN_TO_CALLER();
}

/* ── sub_811C2A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_getStructFrom2008450_result_sub_811C2A8;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_sub_811C2A8 call_getStructFrom2008450_sub_811C2A8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_sub_811C2A8){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_sub_811C2A8;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_sub_811C2A8 call_initGuiSprite_8002770_sub_811C2A8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_sub_811C2A8){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_811C2A8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_811C2A8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811C2A8 call_sprite_loadAnimationData_sub_811C2A8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811C2A8){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_sub_811C2A8;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_sub_811C2A8 call_sprite_noShadow_sub_811C2A8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_sub_811C2A8){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_811C2A8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sub_811C2A8;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_811C2A8 call_sprite_setPriority_8002E14_sub_811C2A8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_811C2A8){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_811C2A8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_811C2A8;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_811C2A8 call_sprite_setSubEntryPaletteBank_800304A_sub_811C2A8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_811C2A8){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_sub_811C2A8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

void set_sprite_coordinates_from_table(u32 index, u32 sprite);
/* generated wrapper: sprite_setCoordinatesFromTable calls its typed function set_sprite_coordinates_from_table directly (C values, no guest registers) */
static inline void call_sprite_setCoordinatesFromTable(u32 index, u32 sprite) {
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
static u32 setup_battle_sprite(u32 slot_index, u32 struct_key, u32 r6_in) {
    call_getStructFrom2008450_result_sub_811C2A8 lookup = call_getStructFrom2008450_sub_811C2A8(struct_key);
    if (lookup.z)
        return r6_in;                           /* lookup failed: nothing to set up */

    BattleObject *sprite = G(BattleObject, lookup.r1);
    sprite->Flags = 0x23;                          /* mark the struct as in use */

    u32 table_offset = slot_index << 2;         /* 4-byte table entries */
    u32 entry = SpritePointerArr811C3A4[table_offset / sizeof(*SpritePointerArr811C3A4)];

    /* The graphics argument is the table address unless the graphics were
     * decompressed into the scratch buffer. */
    u32 gfx_arg = A_SpritePointerArr811C3A4;
    if (entry & SPRITE_GFX_COMPRESSED) {
        call_SWI_LZ77UnCompReadNormalWrite8bit(entry & SPRITE_GFX_ADDR_MASK,
                                               A_unk_201D2F8);
        gfx_arg = A_unk_201D2F8 + 4;
    }

    call_initGuiSprite_8002770_result_sub_811C2A8 gui =
        call_initGuiSprite_8002770_sub_811C2A8(byte_811C324[table_offset / sizeof(*byte_811C324)], gfx_arg, (u32)(uintptr_t)sprite);

    call_sprite_setAnimation_sub_811C2A8(off_811C420[slot_index], (u32)(uintptr_t)sprite);
    call_sprite_loadAnimationData_sub_811C2A8((u32)(uintptr_t)sprite);
    call_sprite_noShadow_sub_811C2A8((u32)(uintptr_t)sprite);
    call_sprite_setPalette_sub_811C2A8(0, (u32)(uintptr_t)sprite);
    call_sprite_setPriority_8002E14_sub_811C2A8(0, (u32)(uintptr_t)sprite);
    call_slotList_storeHalfwordAndClearField_800306C_sub_811C2A8(0, (u32)(uintptr_t)sprite);
    call_sprite_setSubEntryPaletteBank_800304A_sub_811C2A8(0, (u32)(uintptr_t)sprite);
    call_sprite_setSubRecordFieldA_8003060_sub_811C2A8(3, (u32)(uintptr_t)sprite);
    call_sprite_setCoordinatesFromTable(slot_index, (u32)(uintptr_t)sprite);

    return gui.r6;
}

/* sub_811C2A8(r0 = slot index, r1 = struct key) -> r4 r5 r6 */
Next sub_811C2A8(void) {
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    R6 = setup_battle_sprite(R0, R1, R6);
    R4 = entry_r4;                              /* pop {r4,r5} restores the caller's values */
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordinatesFromTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_setCoordinates_result_sprite_setCoordinatesFromTable;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_sprite_setCoordinatesFromTable call_sprite_setCoordinates_sprite_setCoordinatesFromTable(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_sprite_setCoordinatesFromTable){ R3 };
}

/* Position the sprite relative to (176, 64) using the selected offset pair. */
void set_sprite_coordinates_from_table(u32 index, u32 sprite) {
    const Rec_byte_811C460 *entry = &byte_811C460[index];
    s32 x = entry->unk_00 + 0xB0;
    s32 y = entry->unk_02 + 0x40;

    call_sprite_setCoordinates_sprite_setCoordinatesFromTable(x, y, sprite);
}

Next sprite_setCoordinatesFromTable(void) {
    set_sprite_coordinates_from_table(R0, R5);
    RETURN_TO_CALLER();
}

/* ── e_resetEntryStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { u8 *address; bool z; } call_getStructFrom2008450_result_e_resetEntryStatus;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_e_resetEntryStatus call_getStructFrom2008450_e_resetEntryStatus(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_e_resetEntryStatus){ G(u8, result.address), result.flagByte == 0 };
}

/* e_resetEntryStatus: 0811C4D8-0811C4E8 THUMB, bn6f asm32.s:31455
 *
 * Looks up the entry record for the given key. If the lookup finds one
 * (Z clear), marks its status byte as 1 ("reset"). Otherwise does nothing.
 */
static void reset_entry_status(u32 entry_key) {
    call_getStructFrom2008450_result_e_resetEntryStatus found = call_getStructFrom2008450_e_resetEntryStatus(entry_key);
    if (found.z)
        return;                 /* lookup failed: nothing to reset */
    *found.address = 1;           /* r1 points at the entry's status byte */
}

/* e_resetEntryStatus(r0 = entry key); no outputs. */
Next e_resetEntryStatus(void) {
    reset_entry_status(R0);
    RETURN_TO_CALLER();
}

/* ── sub_811C4E8 ── */
/*
 * sub_811C4E8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C4E8-0811C508 THUMB, bn6f asm32.s:31469). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C4E8_typed) */
static Next L_sub_811C4E8(void) {
#define SAVE do { R0 = r0; R1 = r1; LR = lr; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_0811C4E8:;
    /* 0811C4E8: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { u32 x_ = r0; R0 = r0; R1 = r1; LR = lr;  GuestFn f_ = dispatch_fast(x_); if (f_) CALL_DIRECT(f_); else dispatch(x_);  r0 = R0; r1 = R1; r5 = R5; lr = LR; if (__builtin_expect(cpu.ret != (u32)0x811C4F4, 0)) {  RET_MISMATCH(0x811C4F4); } }
    /* 0811C4F4: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_811C4E8);
    LR = return_address;
    return R0;
}

/*
 * sub_811C4E8(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_811C4E8(void) {
    R0 = sub_811C4E8_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── sprite_initToCenter ── */
/*
 * sprite_initToCenter: Initializes/resets a sprite-bearing object: sets byte [r5] to 1 and [r5+8] to 4, calls
 * sprite_setCoordinates with (0x80, 0x80) to recenter the sprite, re-asserts 4 at [r5+8], clears two counter
 * bytes at [r5+0x12]/[r5+0x13], and tails into sub_811C52C.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C508-0811C52C THUMB, bn6f asm32.s:31491). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_initToCenter_typed) */
static Next L_sprite_initToCenter(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR;
L_0811C508:;
    /* 0811C508: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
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
    { R0 = r0; R1 = r1; SYNC_SNAP(R4, R5) LR = (u32)0x811C51A | 1u; CALL_LEAF(sprite_setCoordinates, 0x811C51A); SYNC_CHECK(0x811C51A, R4, R5); lr = LR; RET_ASSERT(0x811C51A); }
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
    /* 0811C524: bl sub_811C52C */
    { R4 = r4; SYNC_SNAP(R5) LR = (u32)0x811C528 | 1u; CALL_LEAF(sub_811C52C, 0x811C528); SYNC_CHECK(0x811C528, R5); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x811C528); }
    /* 0811C528: pop {r4,pc} */
    { u32 a = SP;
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

/* ── sub_811C52C ── */
/*
 * sub_811C52C: Proposed name: sprite_tickWhenFlag2Set_811C52C. Runs the sub-handler only when bit 2 of the
 * sprite flag byte is set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C52C-0811C53C THUMB, bn6f asm32.s:31513). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C52C_typed) */
static Next L_sub_811C52C(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0811C52C:;
    /* 0811C52C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811C52E: ldrb r1, [r5] */
    r1 = LD8(r5);
    /* 0811C530: mov r0, #2 */
    r0 = 2;
    /* 0811C532: tst r0, r1 */
    nz = r0 & r1;
    /* 0811C534: beq locret_811C53A */
    if (COND_EQ) goto L_0811C53A;
    /* 0811C536: bl sub_811C654 */
    {  SYNC_SNAP(R5) LR = (u32)0x811C53A | 1u; CALL_LEAF(sub_811C654, 0x811C53A); SYNC_CHECK(0x811C53A, R5); r0 = R0; r1 = R1; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x811C53A); }
L_0811C53A:;
    /* 0811C53A: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_811C52C);
    LR = return_address;
    return R0;
}

/*
 * sub_811C52C(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_811C52C(void) {
    R0 = sub_811C52C_typed(R5);
    return DONE;
}

/* ── sub_811C53C ── */
/*
 * sub_811C53C: Proposed name: sprite_makeUnscalableStep_811C53C. Clears the sprite scale counter and makes it
 * unscalable.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C53C-0811C544 THUMB, bn6f asm32.s:31527). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C53C_typed) */
static Next L_sub_811C53C(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0811C53C:;
    /* 0811C53C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811C53E: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {   LR = (u32)0x811C542 | 1u; CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811C542);  lr = LR; RET_ASSERT(0x811C542); }
    /* 0811C542: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_811C53C);
    LR = return_address;
    return R0;
}

/*
 * sub_811C53C(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_811C53C(void) {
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
#define SAVE do { R0 = r0; R5 = r5; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811C544: push {r5,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r5);
      ST32(a + 4, lr);
    }
    /* 0811C546: bl getStructFrom2008450 */
    {  SYNC_SNAP(R5) LR = (u32)0x811C54A | 1u; CALL_LEAF(getStructFrom2008450, 0x811C54A); SYNC_CHECK(0x811C54A, R5); r1 = R1; lr = LR; nz = cpu.nz; RET_ASSERT(0x811C54A); }
    /* 0811C54A: beq locret_811C550 */
    if (COND_EQ) goto L_0811C550;
    /* 0811C54C: mov r0, #1 */
    r0 = 1;
    /* 0811C54E: strb r0, [r1,#0x12] */
    ST8(r1 + 0x12, r0);
L_0811C550:;
    /* 0811C550: pop {r5,pc} */
    { u32 a = SP;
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

/* ── sub_811C554 ── */
/*
 * sub_811C554: Proposed name: sprite_initCharacterSpriteForSlot_811C554. Checks that a slot is in use, marks it
 * as a sprite object, loads its graphics and sets up animation, palette, priority and slot fields from small
 * tables.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811C554-0811C620
 * THUMB, bn6f asm32.s:31553). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C554_typed) */
static Next L_sub_811C554(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R5 = r5; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811C554: push {r4,r5,lr} */
    { u32 a = SP - 12; SP = a;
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
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x811C560 | 1u; CALL_LEAF(getStructFrom2008450, 0x811C560); SYNC_CHECK(0x811C560, R4, R5); r1 = R1; lr = LR; nz = cpu.nz; RET_ASSERT(0x811C560); }
    /* 0811C560: beq loc_811C5C8 */
    if (COND_EQ) goto L_0811C5C8;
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
    { u32 t = (r0 << 1); c = ((r0 >> 31) & 1); r0 = t; }
    /* 0811C572: bcs loc_811C578 */
    if (COND_CS) goto L_0811C578;
    /* 0811C574: lsr r0, r0, #1 */
    r0 = (r0 >> 1);
    /* 0811C576: b loc_811C584 */
    goto L_0811C584;
L_0811C578:;
    /* 0811C578: lsr r0, r0, #1 */
    { u32 t = (r0 >> 1); c = ((r0 >> 0) & 1); r0 = t; }
    nz = r0;
    /* 0811C57A: ldr r1, off_811C5F4 // =unk_2018A00 */
    r1 = A_unk_2018A00;
    /* 0811C57C: bl SWI_LZ77UnCompReadNormalWrite8bit // (src: *const LZ77Compressed<T>, mut_dest: *mut T -> () */
    { R0 = r0; R1 = r1; SYNC_SNAP(R4, R5) LR = (u32)0x811C580 | 1u; CALL_LEAF(SWI_LZ77UnCompReadNormalWrite8bit, 0x811C580); SYNC_CHECK(0x811C580, R4, R5); lr = LR; RET_ASSERT(0x811C580); }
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
    { R0 = r0; R1 = r1; R4 = r4; R5 = r5;  LR = (u32)0x811C58C | 1u; CALL_LEAF(initGuiSprite_8002770, 0x811C58C);  lr = LR; RET_ASSERT(0x811C58C); }
    /* 0811C58C: lsr r1, r4, #2 */
    r1 = (r4 >> 2);
    /* 0811C58E: ldr r0, off_811C610 // =byte_811C618 */
    r0 = A_byte_811C618;
    /* 0811C590: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 0811C592: bl sprite_setAnimation // (u8 a1) -> void */
    { R0 = r0; SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C596 | 1u; CALL_LEAF(sprite_setAnimation, 0x811C596); SYNC_CHECK(0x811C596, R1, R4, R5); lr = LR; RET_ASSERT(0x811C596); }
    /* 0811C596: bl sprite_loadAnimationData // () -> void */
    {  SYNC_SNAP(R4, R5) LR = (u32)0x811C59A | 1u; CALL_LEAF(sprite_loadAnimationData, 0x811C59A); SYNC_CHECK(0x811C59A, R4, R5); lr = LR; RET_ASSERT(0x811C59A); }
    /* 0811C59A: bl sprite_noShadow // () -> void */
    {  SYNC_SNAP(R4, R5) LR = (u32)0x811C59E | 1u; CALL_LEAF(sprite_noShadow, 0x811C59E); SYNC_CHECK(0x811C59E, R4, R5); r1 = R1; lr = LR; RET_ASSERT(0x811C59E); }
    /* 0811C59E: mov r0, #0 */
    r0 = 0;
    /* 0811C5A0: bl sprite_setPalette // (int pallete) -> void */
    { R0 = r0; SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C5A4 | 1u; CALL_LEAF(sprite_setPalette, 0x811C5A4); SYNC_CHECK(0x811C5A4, R1, R4, R5); lr = LR; RET_ASSERT(0x811C5A4); }
    /* 0811C5A4: mov r0, #2 */
    r0 = 2;
    /* 0811C5A6: bl sprite_setPriority_8002E14 */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x811C5AA | 1u; CALL_LEAF(sprite_setPriority_8002E14, 0x811C5AA); SYNC_CHECK(0x811C5AA, R4, R5); r1 = R1; lr = LR; RET_ASSERT(0x811C5AA); }
    /* 0811C5AA: ldr r0, off_811C5CC // =byte_811C5D0 */
    r0 = A_byte_811C5D0;
    /* 0811C5AC: ldr r0, [r0,r4] */
    r0 = LD32(r0 + r4);
    /* 0811C5AE: bl slotList_storeHalfwordAndClearField_800306C */
    { R0 = r0; SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C5B2 | 1u; CALL_LEAF(slotList_storeHalfwordAndClearField_800306C, 0x811C5B2); SYNC_CHECK(0x811C5B2, R1, R4, R5); lr = LR; RET_ASSERT(0x811C5B2); }
    /* 0811C5B2: ldr r0, off_811C614 // =byte_811C61B */
    r0 = A_byte_811C61B;
    /* 0811C5B4: lsr r1, r4, #2 */
    r1 = (r4 >> 2);
    /* 0811C5B6: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 0811C5B8: bl sprite_setSubEntryPaletteBank_800304A */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x811C5BC | 1u; CALL_LEAF(sprite_setSubEntryPaletteBank_800304A, 0x811C5BC); SYNC_CHECK(0x811C5BC, R4, R5); r1 = R1; lr = LR; RET_ASSERT(0x811C5BC); }
    /* 0811C5BC: mov r0, #3 */
    r0 = 3;
    /* 0811C5BE: bl sprite_setSubRecordFieldA_8003060 */
    { R0 = r0; SYNC_SNAP(R1, R4, R5) LR = (u32)0x811C5C2 | 1u; CALL_LEAF(sprite_setSubRecordFieldA_8003060, 0x811C5C2); SYNC_CHECK(0x811C5C2, R1, R4, R5); lr = LR; RET_ASSERT(0x811C5C2); }
    /* 0811C5C2: lsr r0, r4, #2 */
    r0 = (r4 >> 2);
    /* 0811C5C4: bl sub_811C620 */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x811C5C8 | 1u; CALL_LEAF(sub_811C620, 0x811C5C8); SYNC_CHECK(0x811C5C8, R4, R5); lr = LR; RET_ASSERT(0x811C5C8); }
L_0811C5C8:;
    /* 0811C5C8: add sp, sp, #4 */
    SP = SP + 4;
    /* 0811C5CA: pop {r4,r5,pc} */
    { u32 a = SP;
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
    run(L_sub_811C554);
    LR = return_address;
}

/*
 * sub_811C554(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_811C554(void) {
    sub_811C554_typed(R0, R1);
    return DONE;
}

/* ── sub_811C620 ── */
/*
 * sub_811C620: Proposed name: sprite_setCoordsFromOffsetTable_811C620. Moves a sprite to a preset screen
 * position picked from a small coordinate table by index, with a fixed 0x80 offset added to both axes.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811C620-0811C654
 * THUMB, bn6f asm32.s:31639). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C620_typed) */
static Next L_sub_811C620(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 0811C620: push {lr} */
    { u32 a = SP - 4; SP = a;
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
    { R0 = r0; R1 = r1; SYNC_SNAP(R2) LR = (u32)0x811C638 | 1u; CALL_LEAF(sprite_setCoordinates, 0x811C638); SYNC_CHECK(0x811C638, R2); lr = LR; RET_ASSERT(0x811C638); }
    /* 0811C638: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_811C620);
    LR = return_address;
}

/*
 * sub_811C620(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_811C620(void) {
    sub_811C620_typed(R0, R5);
    return DONE;
}

/* ── sub_811C654 ── */
/*
 * sub_811C654: Proposed name: sprite_tickMoveAndScreenCull_811C654. Per-frame update for a moving sprite that
 * loads its motion data, advances it by velocity, and changes state or hides it when it leaves the screen.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C654-0811C754 THUMB, bn6f asm32.s:31663). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C654_typed) */
static Next L_sub_811C654(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r5 = R5; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811C654: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811C656: ldrb r0, [r5,#0xb] */
    r0 = LD8(r5 + 0xB);
    /* 0811C658: cmp r0, #0 */
    if (r0 != 0) goto L_0811C698;
    /* 0811C65A: bne loc_811C698 */
    /* 0811C65C: ldrb r0, [r5,#0x13] */
    r0 = LD8(r5 + 0x13);
    /* 0811C65E: add r0, #1 */
    r0 = r0 + 1;
    /* 0811C660: cmp r0, #6 */
    if ((s32)r0 < (s32)6) goto L_0811C666;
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
    { R0 = r0; SYNC_SNAP(R1, R2, R5) LR = (u32)0x811C68C | 1u; CALL_LEAF(sprite_setAnimation, 0x811C68C); SYNC_CHECK(0x811C68C, R1, R2, R5); lr = LR; RET_ASSERT(0x811C68C); }
    /* 0811C68C: bl sprite_loadAnimationData // () -> void */
    {  SYNC_SNAP(R5) LR = (u32)0x811C690 | 1u; CALL_LEAF(sprite_loadAnimationData, 0x811C690); SYNC_CHECK(0x811C690, R5); r2 = R2; lr = LR; RET_ASSERT(0x811C690); }
    /* 0811C690: bl sprite_noShadow // () -> void */
    {  SYNC_SNAP(R2, R5) LR = (u32)0x811C694 | 1u; CALL_LEAF(sprite_noShadow, 0x811C694); SYNC_CHECK(0x811C694, R2, R5); lr = LR; RET_ASSERT(0x811C694); }
    /* 0811C694: mov r0, #1 */
    r0 = 1;
    /* 0811C696: strb r0, [r5,#0xb] */
    ST8(r5 + 0xB, r0);
L_0811C698:;
    /* 0811C698: ldrb r0, [r5,#0xb] */
    r0 = LD8(r5 + 0xB);
    /* 0811C69A: cmp r0, #1 */
    if (r0 != 1) goto L_0811C6B6;
    /* 0811C69C: bne loc_811C6B6 */
    /* 0811C69E: bl sprite_isWithinScreenBounds */
    {  SYNC_SNAP(R5) LR = (u32)0x811C6A2 | 1u; CALL_LEAF(sprite_isWithinScreenBounds, 0x811C6A2); SYNC_CHECK(0x811C6A2, R5); lr = LR; nz = cpu.nz; RET_ASSERT(0x811C6A2); }
    /* 0811C6A2: beq loc_811C6C2 */
    if (COND_EQ) goto L_0811C6C2;
    /* 0811C6A4: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 0811C6A6: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_0811C6B0;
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
    {  SYNC_SNAP(R5) LR = (u32)0x811C6BA | 1u; CALL_LEAF(sprite_isWithinScreenBounds, 0x811C6BA); SYNC_CHECK(0x811C6BA, R5); lr = LR; nz = cpu.nz; RET_ASSERT(0x811C6BA); }
    /* 0811C6BA: bne loc_811C6C2 */
    if (COND_NE) goto L_0811C6C2;
    /* 0811C6BC: mov r0, #0 */
    r0 = 0;
    /* 0811C6BE: strb r0, [r5,#9] */
    ST8(r5 + 9, r0);
    /* 0811C6C0: strh r0, [r5,#0xa] */
    ST16(r5 + 0xA, r0);
L_0811C6C2:;
    /* 0811C6C2: bl sprite_advancePointersByVelocity */
    {  SYNC_SNAP(R3, R5) LR = (u32)0x811C6C6 | 1u; CALL_LEAF(sprite_advancePointersByVelocity, 0x811C6C6); SYNC_CHECK(0x811C6C6, R3, R5); r2 = R2; lr = LR; RET_ASSERT(0x811C6C6); }
    /* 0811C6C6: bl sub_811C7A0 */
    {  SYNC_SNAP(R2, R5) LR = (u32)0x811C6CA | 1u; CALL_LEAF(sub_811C7A0, 0x811C6CA); SYNC_CHECK(0x811C6CA, R2, R5); lr = LR; RET_ASSERT(0x811C6CA); }
    /* 0811C6CA: bl sprite_update */
    {  SYNC_SNAP(R5) LR = (u32)0x811C6CE | 1u; CALL_LEAF(sprite_update, 0x811C6CE); SYNC_CHECK(0x811C6CE, R5); r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; RET_ASSERT(0x811C6CE); }
    /* 0811C6CE: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_811C654);
    LR = return_address;
    return R0;
}

/*
 * sub_811C654(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_811C654(void) {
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
#define SAVE do { R0 = r0; R2 = r2; R3 = r3; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR, nz = cpu.nz;
    /* 0811C754: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811C756: bl sprite_getCoordinates */
    {  SYNC_SNAP(R2) LR = (u32)0x811C75A | 1u; CALL_LEAF(sprite_getCoordinates, 0x811C75A); SYNC_CHECK(0x811C75A, R2); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x811C75A); }
    /* 0811C75A: ldr r2, dword_811C778 // =0xffffffe0 */
    r2 = 0xFFFFFFE0;
    /* 0811C75C: cmp r0, r2 */
    if ((s32)r0 < (s32)r2) goto L_0811C774;
    /* 0811C75E: blt loc_811C774 */
    /* 0811C760: cmp r1, r2 */
    if ((s32)r1 < (s32)r2) goto L_0811C774;
    /* 0811C762: blt loc_811C774 */
    /* 0811C764: ldr r3, off_811C77C // =0x110 */
    r3 = 0x110;
    /* 0811C766: cmp r0, r3 */
    if ((s32)r0 > (s32)r3) goto L_0811C774;
    /* 0811C768: bgt loc_811C774 */
    /* 0811C76A: ldr r3, off_811C780 // =0xc0 */
    r3 = 0xC0;
    /* 0811C76C: cmp r1, r3 */
    if ((s32)r1 > (s32)r3) goto L_0811C774;
    /* 0811C76E: bgt loc_811C774 */
    /* 0811C770: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 0811C772: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
L_0811C774:;
    /* 0811C774: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 0811C776: pop {pc} */
    { u32 a = SP;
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
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r5 = R5; lr = LR; } while (0)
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

/* ── sub_811C7A0 ── */
/*
 * sub_811C7A0: Proposed name: battleObject_syncSpritePosition_811C7A0. Copies the object's stored X and Y
 * position fields into its sprite's coordinates.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0811C7A0-0811C9FC THUMB, bn6f asm32.s:31800). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811C7A0_typed) */
static Next L_sub_811C7A0(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 0811C7A0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811C7A2: ldrh r0, [r5,#0x1a] */
    r0 = LD16(r5 + 0x1A);
    /* 0811C7A4: ldrh r1, [r5,#0x1e] */
    r1 = LD16(r5 + 0x1E);
    /* 0811C7A6: bl sprite_setCoordinates */
    { R0 = r0; R1 = r1; SYNC_SNAP(R5) LR = (u32)0x811C7AA | 1u; CALL_LEAF(sprite_setCoordinates, 0x811C7AA); SYNC_CHECK(0x811C7AA, R5); lr = LR; RET_ASSERT(0x811C7AA); }
    /* 0811C7AA: pop {pc} */
    { u32 a = SP;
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
    run(L_sub_811C7A0);
    LR = return_address;
}

/*
 * sub_811C7A0(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_811C7A0(void) {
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
    u32 mode    = LD8((u32)(uintptr_t)ctx + MODE_BYTE_OFFSET);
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
/* install_object_state_handler: object base passed via guest register r5; the assembly
 * uses r5 to address fields 0/4/8 of the object record (state byte, palette index,
 * next state). r5 is preserved unchanged across the call. */

/* register form: calls loc_8002774 outside this file, which has no typed C interface yet */
static void loc_8002774_call(u32 a1, u32 a2) {
    R0 = a1;
    R1 = a2;
    GUEST_CALL(loc_8002774);
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void sprite_setAnimation_call(u32 a1) {
    R0 = a1;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void sprite_loadAnimationData_call(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls sprite_noShadow outside this file, which has no typed C interface yet */
static void sprite_noShadow_call(void) {
    GUEST_CALL(sprite_noShadow);
}

/* register form: calls sprite_makeScalable outside this file, which has no typed C interface yet */
static void sprite_makeScalable_call(void) {
    GUEST_CALL(sprite_makeScalable);
}

/* register form: calls sprite_setScaleParameters outside this file, which has no typed C interface yet */
static void sprite_setScaleParameters_call(u32 a1, u32 a2, u32 a3) {
    R0 = a1;
    R1 = a2;
    R2 = a3;
    GUEST_CALL(sprite_setScaleParameters);
}

/* register form: calls sprite_setSubEntryPaletteBank_800304A outside this file, which has no typed C interface yet */
static void sprite_setSubEntryPaletteBank_800304A_call(u32 a1) {
    R0 = a1;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
}

/* register form: calls slotList_storeHalfwordAndClearField_800306C outside this file, which has no typed C interface yet */
static void slotList_storeHalfwordAndClearField_800306C_call(u32 a1) {
    R0 = a1;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: calls sprite_setPriority_8002E14 outside this file, which has no typed C interface yet */
static void sprite_setPriority_8002E14_call(u32 a1) {
    R0 = a1;
    GUEST_CALL(sprite_setPriority_8002E14);
}

/* register form: calls sprite_setSubRecordFieldA_8003060 outside this file, which has no typed C interface yet */
static void sprite_setSubRecordFieldA_8003060_call(u32 a1) {
    R0 = a1;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: calls sprite_setCoordinates outside this file, which has no typed C interface yet */
static void sprite_setCoordinates_call(u32 a1, u32 a2) {
    R0 = a1;
    R1 = a2;
    GUEST_CALL(sprite_setCoordinates);
}

/* register form: calls object_SetStateHandler_811CC4E outside this file, which has no typed C interface yet */
static u32 object_SetStateHandler_811CC4E_call(void) {
    GUEST_CALL(object_SetStateHandler_811CC4E);
    return R0;
}

/* register form: calls battleObject_runStateMachineTick_811CA94 outside this file, which has no typed C interface yet */
static void sub_811CA94_call(void) {
    GUEST_CALL(battleObject_runStateMachineTick_811CA94);
}

/* register form: calls sprite_clearScaleCounterAndMakeUnscalable_804668A outside this file, which has no typed C interface yet */
static void sprite_clearScaleCounterAndMakeUnscalable_804668A_call(void) {
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
}

/* State-handler installation helper. Object base passed via guest register r5;
 * the assembly reads/writes fields at r5+0 (state byte), r5+4 (palette-bank
 * index) and r5+8 (next-state byte). r5 is preserved across the call.
 * Marks the object as state 0x23 ("setting up sprite"), runs the sprite
 * initialisation sequence, then moves the object to state 4 and installs a
 * new state handler. If the handler installs, battleObject_runStateMachineTick_811CA94 is invoked;
 * otherwise the just-set-up scalable state is torn down. */
static void install_object_state_handler(S2008450 *obj_ptr) {
    u8 palette_index = obj_ptr->Param1;
    u32 slot_addr;

    /* Mark the object as in state 0x23 ("initialising sprite"). */
    obj_ptr->Flags = 0x23;

    /* Load object graphics/animation tables into VRAM (0x89, &unk_201BA04). */
    loc_8002774_call(0x89, A_unk_201BA04);

    /* Configure the sprite. */
    sprite_setAnimation_call(0);
    sprite_loadAnimationData_call();
    sprite_noShadow_call();
    sprite_makeScalable_call();
    sprite_setScaleParameters_call(0, 0x80, 0x80);

    /* Palette bank = palette_index (r0 = 0 + palette_index). */
    sprite_setSubEntryPaletteBank_800304A_call(palette_index);

    /* Slot-list entry: halfword at (palette_index * 0x30 + 0x80). */
    slot_addr = palette_index * 0x30 + 0x80;
    slotList_storeHalfwordAndClearField_800306C_call(slot_addr);

    sprite_setPriority_8002E14_call(0);
    sprite_setSubRecordFieldA_8003060_call(0);
    sprite_setCoordinates_call(0, 0);

    /* Move into state 4 (handled by the handler we're about to install). */
    obj_ptr->CurState = 4;

    /* Try to install the new state handler; on failure, undo the scalable
     * setup we just performed. */
    if (object_SetStateHandler_811CC4E_call()) {
        sub_811CA94_call();
    } else {
        sprite_clearScaleCounterAndMakeUnscalable_804668A_call();
    }
}

Next install_object_state_handler_811CA1C(void) {
    install_object_state_handler(G(S2008450, R5));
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

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_runStateMachineTick_811CA94 (0811CA94): run the object's state handler until it returns nonzero,
 * then set or clear bit 1 of the object flags from the timer at +0x1A, and refresh its sprite.
 *   inputs:  nz r5 lr
 *   outputs: r2 r3 r5 r10 r11
 *   clobbers (unused by callers): nz c v r0 r1 r4 r6 r7 r8 r9 r12 lr
 *   preserved: - */

#define OBJ_FLAGS           0x00    /* u8 flags; bit 1 is the "timer past limit" bit */
#define OBJ_TIMER           0x1A    /* u16 timer compared against the limit */
#define OBJ_TIMER_LIMIT     0x1150  /* at or above this, bit 1 is set */
#define OBJ_FLAG_OVER_LIMIT 0x02

/* Calls the handler at address `handler` with r5 = obj; returns Z after it returns. */
static bool call_object_handler(u32 handler, u32 obj) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = A_off_811CAC4;     /* handler table base, as the original leaves it */
    R5 = obj;
    GUEST_CALL_ADDR(handler);
    return ZERO_FLAG();
}

/* Loops over the handler chosen by the object's record until a handler returns nonzero,
 * then updates the over-limit flag and refreshes the sprite. */
static void update_battle_object_state(S2008450 *obj) {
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
    if ((u32)obj->Radius >= OBJ_TIMER_LIMIT)
        flags |= OBJ_FLAG_OVER_LIMIT;
    obj->Flags = flags;

    (void)call_sprite_update(obj);
}

Next battleObject_runStateMachineTick_811CA94(void) {
    update_battle_object_state(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811CAE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811CAE4(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Tail-call trampoline: sub_811CAE4 forwards its arguments to
 * sprite_clearScaleCounterAndMakeUnscalable_804668A and returns from there.
 * The callee's results (r0-r7 and the flags) are left in place by the call. */
static void forward_to_clear_scale_counter(S2008450 *r5_arg) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811CAE4(r5_arg);
}

/* sub_811CAE4(r5 = arg, lr = return address) -> callee results */
Next sub_811CAE4(void) {
    u32 return_addr = LR;              /* caller's return address, saved before the bl overwrites LR */
    forward_to_clear_scale_counter(G(S2008450, R5));
    LR = return_addr;                  /* return straight to the caller, as push {lr} / pop {pc} does */
    RETURN_TO_CALLER();
}
