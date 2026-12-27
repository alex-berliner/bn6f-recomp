/*
 * sprite.c: readable functions of bn6f sprite.s, up to 0x08002F2C, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sprite_loadAnimationData ── */
AnimLoadResult load_animation_frame(ObjectSprite *sprite);

/* Load the animation data of an object's sprite: the sprite block sits at an offset from the object, given by the
 * high nibble of its type byte, in 16-byte units. */
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object) {
    return load_animation_frame(object_sprite(object));
}

/* sprite_loadAnimationData(r5 = object) -> r0-r3 and the flags, as the loader leaves them */
Next sprite_loadAnimationData(void) {
    AnimLoadResult res = load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, R5));
    R0 = res.palette_offset;
    R1 = res.palette_row;
    R2 = res.sum;
    R3 = res.subframe;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── sprite_loadAnimationData_spritePtrProvidedDirectly ── */
/* Calls sprite_loadAnimationData through its code address (thumb bit set),
 * the same way the original's `mov lr, pc; bx r4` does. Clobbers lr and r4
 * as the original's call does; the caller's lr is saved by the adapter. */
static void call_sprite_loadAnimationData_by_address(void) {
    /* register form: call through a code address, so no wrapper exists */
    GUEST_CALL_ADDR(A__sprite_loadAnimationData + 1);
}

/* Forwards to sprite_loadAnimationData. Results (r2, r3, r4) are left in the
 * registers by the callee, and the caller's return address is restored before
 * returning. */
Next sprite_loadAnimationData_spritePtrProvidedDirectly(void) {
    u32 return_address = LR;
    call_sprite_loadAnimationData_by_address();
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── sprite_update ── */
SpriteUpdateResult update_sprite_animation(ObjectSprite *sprite, u32 r3);

/* Update the animation of an object's sprite. */
SpriteUpdateResult sprite_update_frame(ObjectHeader *header) {
    return update_sprite_animation(object_sprite(header), object_sprite_offset(header));
}

/* sprite_update(r5 = object) -> r0-r3 and the flags, as _sprite_update leaves them */
Next sprite_update(void) {
    SpriteUpdateResult update = sprite_update_frame(G(ObjectHeader, R5));
    R0 = update.r0;
    R1 = update.r1;
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    SET_FLAGS_ADD(update.carry_overflow, update.carry_overflow);  /* C and V */
    SET_FLAGS_NZ(update.r1);
    RETURN_TO_CALLER();
}

/* ── sprite_chatbox_80026D6 ── */
/* Forwards to _sprite_update, entered through its Thumb address (+1). The original pushes
 * and pops r4/lr around the call; that saving is not reproduced here. */
/* register form: call through a code address (mov lr, pc; bx r4) */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static void call_sprite_update_thumb(u32 entry_r5) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    GUEST_CALL_ADDR(A__sprite_update + 1);
    R5 = kept_r5;
}

/* sprite_chatbox_80026D6: no inputs or outputs; returns to the caller after the forwarded call. */
Next sprite_chatbox_80026D6(void) {
    call_sprite_update_thumb(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_load ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 lookup_value_for_id(u32 id);
/* generated wrapper: lookupValueForIdInTableAt_200DCA0_8002986 calls its typed function lookup_value_for_id directly (C values, no guest registers) */
static inline u32 call_lookupValueForIdInTableAt_200DCA0_8002986(u32 id) {
    return lookup_value_for_id(id);
}

void init_sprite_fields(u8 *resource_base, ObjectSprite *sprite);
/* generated wrapper: sprite_initialize calls its typed function init_sprite_fields directly (C values, no guest registers) */
static inline void call_sprite_initialize(u32 resource_base, ObjectSprite *sprite) {
    init_sprite_fields(G(u8, resource_base), sprite);
}

#define SPRITE_LOAD_CLEARED_OBJECT_FLAG 0x08

/* Load a sprite into an object's sprite data.
 * category is a byte offset into SpritePointersList and index selects the sprite
 * within that category. flags2 is stored in the sprite's SpriteFlags2 and returned. */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    u32 objectFlags = object->Flags;
    object->Flags = objectFlags & ~SPRITE_LOAD_CLEARED_OBJECT_FLAG;

    /* The high nibble of this header byte is the offset of the sprite data in the object */
    ObjectSprite *sprite = G(ObjectSprite, (uintptr_t)object + (object->TypeAndSpriteOffset & 0xF0));

    /* Use the sprite listed for this id in the table at 0x200DCA0, if there is one */
    u32 spriteData = call_lookupValueForIdInTableAt_200DCA0_8002986((category << 8) | index);
    if (spriteData == 0) {
        u32 *categoryList = G(u32, LD32(A_SpritePointersList + category));
        spriteData = categoryList[index];
        /* Entries with the top bit set fall back to the white dot placeholder */
        if ((s32)spriteData < 0)
            spriteData = A_spriteWhiteDot;
    }

    call_sprite_initialize(spriteData, G(ObjectSprite, sprite));
    sprite->SpriteFlags2 = flags2;
    return flags2;
}

/* sprite_load(r0 = SpriteFlags2, r1 = category, r2 = index, r5 = object) -> r1 = SpriteFlags2 */
Next sprite_load(void) {
    ObjectHeader *object = G(ObjectHeader, R5);
    R1 = load_object_sprite_sprite_load(R0, R1, R2, object);
    R5 = (u32)(uintptr_t)object;    /* r5 is preserved, though sprite_initialize was given the sprite pointer */
    RETURN_TO_CALLER();
}

/* ── sprite_initialize ── */
/* Sprite field defaults. */
enum {
    ANIMATION_RESOURCE_OFFSET = 4,   /* the animation resource pointer is the base plus this */
    DEFAULT_CELL_SIZE_8X8 = 8,       /* default OamAttributes and CurFrame */
};

/* Value stored in SpriteAttrs2Ptr when no attribute block is attached. */
#define SPRITE_ATTRS2_NONE 0xFFFFFFFFu

/* Initialize a sprite object's fields to their defaults.
 * The animation resource pointer is resource_base + ANIMATION_RESOURCE_OFFSET. Every other
 * field is cleared, except OamAttributes and CurFrame (set to DEFAULT_CELL_SIZE_8X8) and
 * SpriteAttrs2Ptr (set to SPRITE_ATTRS2_NONE). Returns nothing. */
void init_sprite_fields(u8 *resource_base, ObjectSprite *sprite) {
    sprite->AnimationResourcePtr = resource_base + ANIMATION_RESOURCE_OFFSET;
    sprite->SpriteFlags2 = 0;
    sprite->AnimationIndex = 0;
    sprite->SpriteRenderDataPtr = 0;
    sprite->PaletteIndex = 0;
    sprite->SpriteExtraBytes = 0;
    sprite->ColorShader = 0;
    sprite->ScriptParam = 0;
    /* The original clears two halfwords here (0x10-0x11 and 0x12-0x13), so each
     * byte of both is cleared in the same order. */
    sprite->ScratchHalfword = 0;
    sprite->OamModeFlags = 0;
    sprite->FrameCounter = 0;
    sprite->OamFlipAffine = 0;
    sprite->InitFlag = 0;
    sprite->PaletteRowIndex = 0;
    sprite->SpriteFlags4Ptr = 0;
    sprite->ScratchByte = 0;
    sprite->SpriteAttrs2Ptr = SPRITE_ATTRS2_NONE;
    sprite->OamPalettePriority = DEFAULT_CELL_SIZE_8X8;
    sprite->CurFrame = DEFAULT_CELL_SIZE_8X8;
}

/* sprite_initialize: adapter that passes the resource base and the sprite object on. */
Next sprite_initialize(void) {
    init_sprite_fields(G(u8, R0), G(ObjectSprite, R5));
    RETURN_TO_CALLER();
}

/* ── spriteLoadMugshot_800275A ── */
/* Frame value that marks a freshly loaded sprite's current frame as invalid. */
enum { SPRITE_FRAME_INVALID = 0x80 };

void init_sprite_fields(u8 *resource_base, ObjectSprite *sprite_addr);

/* Load the mugshot sprite for portrait mugshot_index into the sprite at
 * sprite_addr, then mark its current frame invalid. sprite is the same sprite
 * as a struct pointer; sprite_initialize does not move it. */
void load_mugshot_sprite(u32 mugshot_index, ObjectSprite *sprite_addr, ObjectSprite *sprite) {
    init_sprite_fields(mugshotSpritePtrs[mugshot_index], sprite_addr);
    sprite->CurFrame = SPRITE_FRAME_INVALID;
}

/* spriteLoadMugshot_800275A: r0 = mugshot index, r5 = sprite. r5 is not written, so it is returned unchanged. */
Next spriteLoadMugshot_800275A(void) {
    load_mugshot_sprite(R0, G(ObjectSprite, R5), G(ObjectSprite, R5));
    RETURN_TO_CALLER();
}

/* ── initGuiSprite_8002770 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_initialize has no typed C interface yet */
static inline void call_sprite_initialize_initGuiSprite_8002770(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_initialize);
}

/* Set up the GUI sprite embedded at +0x20 in `object`, using entry `spriteId` of
 * guiSpritePtrs. A table entry with the top bit clear means "use `fallbackSprite`"
 * is not needed; an entry with the top bit set is used as is, otherwise the
 * fallback replaces it. `spriteByte3` is stored at byte 3 of the sprite after
 * initialization. */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3) {
    ObjectSprite *sprite = G(ObjectSprite, object + 0x20);
    u32 spriteData = guiSpritePtrs[spriteId];

    /* negative entries (ROM/RAM pointers with bit 31 set) fall back */
    if ((s32)spriteData < 0)
        spriteData = fallbackSprite;

    call_sprite_initialize_initGuiSprite_8002770(spriteData, (uintptr_t)sprite);
    sprite->SpriteFlags2 = spriteByte3;
    sprite->CurFrame = 0x80;
}

/* initGuiSprite_8002770(r0 = sprite id, r1 = fallback sprite, r5 = object) */
Next initGuiSprite_8002770(void) {
    u32 object = R5;
    init_gui_sprite_initGuiSprite_8002770(R0, R1, object, 0x80);
    R5 = object; /* the call pointed r5 at the embedded sprite */
    RETURN_TO_CALLER();
}

/* loc_8002774(r0 = sprite id, r1 = fallback sprite, r5 = object) */
Next loc_8002774(void) {
    u32 object = R5;
    init_gui_sprite_initGuiSprite_8002770(R0, R1, object, 0);
    R5 = object; /* the call pointed r5 at the embedded sprite */
    RETURN_TO_CALLER();
}

/* ── sprite_initMugshot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_sprite_fields(u8 *resource_base, ObjectSprite *sprite);
/* generated wrapper: sprite_initialize calls its typed function init_sprite_fields directly (C values, no guest registers) */
static inline void call_sprite_initialize_sprite_initMugshot(u32 resource_base, ObjectSprite *sprite) {
    init_sprite_fields(G(u8, resource_base), sprite);
}

enum {
    MUGSHOT_INITIAL_FRAME = 0x80  /* current-frame value given to a freshly set up mugshot */
};

/* sprite_initMugshot: looks up the mugshot sprite data for an index, initializes
 * the object's sprite with it, and then sets the sprite's current frame to the
 * mugshot starting value. */
static void init_mugshot_sprite(u32 mugshot_index, S2008450 *sprite_obj) {
    ObjectSprite *mugshot = &sprite_obj->SpriteData;
    u32 sprite_data = (uintptr_t)mugshotSpritePtrs[mugshot_index];

    call_sprite_initialize_sprite_initMugshot(sprite_data, mugshot);
    mugshot->CurFrame = MUGSHOT_INITIAL_FRAME;
}

/* sprite_initMugshot(r0 = mugshot index, r5 = sprite object); no outputs.
 * The original pushes and pops r5, so it is restored after the call. */
Next sprite_initMugshot(void) {
    u32 saved_r5 = R5;

    init_mugshot_sprite(R0, G(S2008450, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sprite_setRenderFlushState_80027B4 ── */
/* sprite_setRenderFlushState_80027B4: 080027B4-080027C4 THUMB, bn6f sprite.s:222
 * Sets the render flush flag to 1 so the next render-flush pass runs. */
void sprite_set_render_flush_state(void) {
    /* The header declares no global for this render-flush latch */
    dword_200F350 = 1;
}

/* sprite_setRenderFlushState_80027B4(lr) -> (nothing) */
Next sprite_setRenderFlushState_80027B4(void) {
    sprite_set_render_flush_state();
    RETURN_TO_CALLER();
}

/* ── sprite_initBattleFadeGfxState_80027C4 ── */
/* Reset values for the battle fade graphics state block. */
#define FADE_GFX_RESET_IS_ACTIVE 0xC
#define FADE_GFX_RESET_TIMER 0x32F

/* Reset the battle fade graphics state block: clear the index byte, set the
 * active byte at +0 to FADE_GFX_RESET_IS_ACTIVE, and set the timer halfword to
 * FADE_GFX_RESET_TIMER. The Index (0x01) and Timer (0x02) offsets are assumed and
 * must be checked against Rec_byte_20098A8 in bn6f_records.h. */
void init_battle_fade_gfx_state(void) {
    byte_20098A8.unk_01 = 0;
    byte_20098A8.unk_00 = FADE_GFX_RESET_IS_ACTIVE;
    byte_20098A8.unk_02 = FADE_GFX_RESET_TIMER;
}

/* sprite_initBattleFadeGfxState_80027C4: 080027C4-080027D4 THUMB
 *   inputs: lr   outputs: -   clobbers: nz r0 r1   preserved: - */
Next sprite_initBattleFadeGfxState_80027C4(void) {
    init_battle_fade_gfx_state();
    RETURN_TO_CALLER();
}

/* ── palette_InitTransferState_80027D4 ── */
enum {
    PALETTE_DMA_ENTRY_SIZE = 4,
    PALETTE_DMA_ENTRY_COUNT = 10,
    PALETTE_DMA_TRANSFER_LENGTH = 0x2FF
};

/* Initialize the palette DMA transfer task. */
static void palette_init_transfer_state(void) {
    byte_20098A8.unk_01 = PALETTE_DMA_ENTRY_SIZE;
    byte_20098A8.unk_00 = PALETTE_DMA_ENTRY_COUNT;
    byte_20098A8.unk_02 = PALETTE_DMA_TRANSFER_LENGTH;
}

Next palette_InitTransferState_80027D4(void) {
    palette_init_transfer_state();
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteProjection ── */
/* Sprite projection parameter block at A_byte_20098A8:
 *   +0x0 (u8):  8
 *   +0x1 (u8):  4
 *   +0x2 (u16): 0x2FF
 * The literal pool word at 0x08002810 is 0x2FF. The disassembly comment "=0xff"
 * is wrong: the game stores 0x2FF, so byte +0x3 becomes 0x02. */
#define SPRITE_PROJECTION_BLOCK   byte_20098A8
#define SPRITE_PROJECTION_MODE_A  8
#define SPRITE_PROJECTION_MODE_B  4
#define SPRITE_PROJECTION_LIMIT   0x2FF

/* Reset the sprite projection parameter block. */
static void init_sprite_projection(void) {
    SPRITE_PROJECTION_BLOCK.unk_01 = SPRITE_PROJECTION_MODE_B;
    SPRITE_PROJECTION_BLOCK.unk_00 = SPRITE_PROJECTION_MODE_A;
    SPRITE_PROJECTION_BLOCK.unk_02 = SPRITE_PROJECTION_LIMIT;
}

/* battle_initSpriteProjection: 080027E4-080027F4 THUMB, bn6f sprite.s:270
 * inputs: lr; outputs: -; clobbers: nz r0 r1; preserved: - */
Next battle_initSpriteProjection(void) {
    init_sprite_projection();
    RETURN_TO_CALLER();
}

/* ── sprite_initPlacementSettings ── */
/* Starting values of the sprite placement block at byte_20098A8. */
#define PLACEMENT_BYTE_START_VALUE 0x10     /* byte_20098A8 (unk_00) */
#define PLACEMENT_WORD_START_VALUE 0x2FF    /* halfword at 0x20098AA */

/* Reset the sprite placement settings to their starting values. */
void init_placement_settings(void) {
    byte_20098A8.unk_01 = 0;                /* projection: isometric */
    byte_20098A8.unk_00 = PLACEMENT_BYTE_START_VALUE;
    word_20098AA = PLACEMENT_WORD_START_VALUE;
}

/* sprite_initPlacementSettings() */
Next sprite_initPlacementSettings(void) {
    init_placement_settings();
    RETURN_TO_CALLER();
}

/* ── sprite_loadPalette_8002818 ── */
#define PALETTE_SIZE 0x20 /* 16 colours, 2 bytes each */

/* register form: no generated wrapper covers palette_addOrSubtractColor, which
 * takes its arguments in r0, r2, r6 and r7.  It tints `size` bytes of colours at
 * `palette` by `color`; `operation` is 0 to add or 4 to subtract.  r1 holds the
 * routine's own address, as in the original.  Returns r3 as the routine leaves it. */
static u32 tint_palette(u32 color, u32 operation, u32 palette, u32 size) {
    R0 = color;
    R1 = A_palette_addOrSubtractColor + 1;
    R2 = operation;
    R3 = palette;
    R6 = size;
    R7 = palette;
    GUEST_CALL(palette_addOrSubtractColor);
    return R3;
}

/* Load a sprite's 16-colour palette into its slot of the sprite palette buffer,
 * then apply the sprite's optional colour tint.  Returns the palette slot's
 * address (or what the tint routine leaves in its place). */
u32 load_sprite_palette(u32 sprite) {
    /* Use the override data if set, else locate it in the sprite sheet. */
    u32 source = LD32(sprite + 0x34);
    if (source == 0) {
        u32 sheet = LD32(sprite + 0x1C);
        source = LD32(sheet + 4) + 4 + LD32(sprite + 0x18);
    }

    /* Skip (byte 4 + byte 5) entries of 0x20 bytes to reach the palette. */
    u32 skipCount = LD8(sprite + 4) + LD8(sprite + 5);
    source += skipCount * 0x20;

    /* The palette slot is the high nibble of byte 0x15. */
    u32 slot = LD8(sprite + 0x15) >> 4;
    u32 dest = A_byte_3001550 + slot * PALETTE_SIZE;

    for (u32 offset = 0; offset < PALETTE_SIZE; offset += 4)
        ST32(dest + offset, LD32(source + offset));

    /* Tint halfword: bit 15 selects subtraction, bits 0-14 are an RGB15 colour. */
    u32 tint = LD16(sprite + 6);
    if (tint == 0)
        return dest;

    u32 color = tint & 0x7FFF;
    u32 operation = (tint >> 15) * 4;
    return tint_palette(color, operation, dest, PALETTE_SIZE);
}

/* sprite_loadPalette_8002818(r5 = sprite) -> r3 = palette slot */
Next sprite_loadPalette_8002818(void) {
    R3 = load_sprite_palette(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_resetPaletteCount_800286C ── */
/* Zero the sprite palette counter in IWRAM (dword_200F340). */
void sprite_resetPaletteCount(void) {
    dword_200F340 = 0; /* Sprite palette counter */
}

/* sprite_resetPaletteCount_800286C: no inputs or outputs; clobbers nz, r0, r1. */
Next sprite_resetPaletteCount_800286C(void) {
    sprite_resetPaletteCount();
    RETURN_TO_CALLER();
}

/* ── sprite_loadAnimFrameTiles_8002874 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r6; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Upload the animation frame that the object's frame pointer now selects.
 * The frame record at that pointer is a size word followed by tile data.
 * Does nothing if this frame is already the one last uploaded. */
void load_anim_frame_tiles(Rec_load_anim_frame_tiles_obj *obj) {
    u32 *frame = G(u32, *obj->unk_1C + obj->unk_18);

    if ((u32)(uintptr_t)frame == obj->unk_24)
        return;

    obj->unk_24 = (u32)(uintptr_t)frame;                 /* remember the uploaded frame */

    u32 tile_bytes = *frame;            /* size word at the frame record */
    u32 tile_src = (u32)(uintptr_t)frame + 4;                /* tile data follows the size word */
    u32 vram_dest = 0x06010000u + ((u32)obj->unk_08 << 5);   /* OBJ tile base + slot offset */

    call_QueueEightWordAlignedGFXTransfer(tile_src, vram_dest, tile_bytes);
}

/* sprite_loadAnimFrameTiles_8002874(r5 = object) */
Next sprite_loadAnimFrameTiles_8002874(void) {
    load_anim_frame_tiles(G(Rec_load_anim_frame_tiles_obj, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_resetObjVars_800289C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool v; } call_WordFill_result;
/* register form: generated wrapper: WordFill has no typed C interface yet */
static inline call_WordFill_result call_WordFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(WordFill);
    return (call_WordFill_result){ R2, R3, OVERFLOW_FLAG() };
}

/* Clear the sprite object-variable counter, then fill the object table with
 * 0xFFFFFFFF words (0x388 words starting at dword_200A890). */
void reset_sprite_obj_vars(void) {
    dword_20093A8 = 0;
    call_WordFill(A_dword_200A890, 0x388, 0xFFFFFFFFu);
}

/* sprite_resetObjVars_800289C: no inputs beyond lr, no outputs, no flags. */
Next sprite_resetObjVars_800289C(void) {
    reset_sprite_obj_vars();
    RETURN_TO_CALLER();
}

/* ── initUncompSpriteState_80028d4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

u32 fill_halfwords_HalfwordFill(u32 dest, u32 halfword_count, u32 fill_value);

void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

enum {
    STATE_HALFWORD_TABLE_OFFSET = 0x4,
    STATE_HALFWORD_TABLE_BYTES = 0x18,
    STATE_HALFWORD_TABLE_FILL = 0x7FFF,
    STATE_BYTE_TABLE_BYTES = 0x30,
    STATE_BYTE_TABLE_FILL = 0xFF
};

/* Uncompressed sprite state block, layout as this function uses it. */
typedef struct {
    u8 unk_00[STATE_HALFWORD_TABLE_OFFSET];
    u8 HalfwordTable[STATE_HALFWORD_TABLE_BYTES];
    u8 ByteTable[STATE_BYTE_TABLE_BYTES];
    u32 SpriteData;
} UncompSpriteState;

/* Clears the uncompressed sprite state block, records the sprite data pointer
 * in its last word, then pre-fills its halfword table and byte table. */
void init_uncomp_sprite_state(u32 slot_value) {
    UncompSpriteState *state = (UncompSpriteState *)byte_200DCA0;

    call_ZeroFillByWord(A_byte_200DCA0, ZERO_FILL_STATE_RECORD);
    dword_200DCEC = slot_value;
    fill_halfwords_HalfwordFill(A_byte_200DCA0 + STATE_HALFWORD_TABLE_OFFSET,
                                STATE_HALFWORD_TABLE_BYTES, STATE_HALFWORD_TABLE_FILL);
    call_ByteFill(state->ByteTable, STATE_BYTE_TABLE_BYTES, STATE_BYTE_TABLE_FILL);
}

/* initUncompSpriteState_80028d4(r0 = slot value) -> (r5 unchanged) */
Next initUncompSpriteState_80028d4(void) {
    u32 entry_r3 = R3;
    init_uncomp_sprite_state(R0);
    R3 = entry_r3;
    RETURN_TO_CALLER();
}

/* ── uncompSprite_8002906 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_LZ77UnCompReadNormalWrite8bit_result;
/* register form: generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit has no typed C interface yet */
static inline call_SWI_LZ77UnCompReadNormalWrite8bit_result call_SWI_LZ77UnCompReadNormalWrite8bit_uncompSprite_8002906(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
    return (call_SWI_LZ77UnCompReadNormalWrite8bit_result){ R3 };
}

/* Queue-table layout at the base of A_byte_200DCA0 (the sprite load queue). */
#define SPRITE_VRAM_LIMIT        0x2040000u /* a load may not end at or past this address */
#define LOAD_QUEUE_MAX           12         /* the queue holds at most 12 loads */
#define LOAD_QUEUE_COUNT         0x00       /* byte: number of queued loads */
#define LOAD_QUEUE_KEYS          0x04       /* halfword per entry: (type << 8) | index */
#define LOAD_QUEUE_DESTS         0x1C       /* word per entry: destination + 4 */
#define LOAD_QUEUE_NEXT_DEST     0x4C       /* word: next free destination in VRAM */

/* Decompresses every sprite in the list into VRAM and records it in the load queue.
 * Stops at the 0xFF terminator (returns TRUE), or returns FALSE without decompressing
 * the entry that would overflow VRAM or the queue. */
u32 uncomp_sprite_list(u32 sprite_load) {
    u32 queue = A_byte_200DCA0;
    u32 sprite_table = A_SpritePointersList;
    u32 dest = LD32(queue + LOAD_QUEUE_NEXT_DEST);
    u32 p = sprite_load;

    for (;;) {
        u32 type = LD8(p + oSpriteLoadData_SpriteTypeOffset);
        if (type == 0xFF)
            return TRUE;

        u32 index = LD8(p + oSpriteLoadData_SpriteIndex);

        /* Look up the compressed sprite and clear its SPRITE_IS_COMPRESSED flag. */
        u32 src = LD32(LD32(sprite_table + type) + index * 4);
        src &= 0x7FFFFFFF;

        /* The LZ77 header holds the decompressed size in its upper 24 bits. */
        u32 size = LD32(src) >> 8;
        u32 key = (type << 8) | index;

        if ((s32)(dest + size) >= (s32)SPRITE_VRAM_LIMIT)
            return FALSE;
        if (LD8(queue + LOAD_QUEUE_COUNT) >= LOAD_QUEUE_MAX)
            return FALSE;

        /* Record the load in the queue. */
        u32 count = LD8(queue + LOAD_QUEUE_COUNT);
        ST16(queue + LOAD_QUEUE_KEYS + count * 2, key);
        ST32(queue + LOAD_QUEUE_DESTS + count * 4, dest + 4);
        ST8(queue + LOAD_QUEUE_COUNT, count + 1);

        /* Decompress the sprite into VRAM and advance the destination. */
        call_SWI_LZ77UnCompReadNormalWrite8bit_uncompSprite_8002906(src, dest);
        dest += size;
        ST32(queue + LOAD_QUEUE_NEXT_DEST, dest);

        p += oSpriteLoadData_Size;
    }
}

Next uncompSprite_8002906(void) {
    uncomp_sprite_list(R0);
    R2 = R9;
    RETURN_TO_CALLER();
}

/* ── lookupValueForIdInTableAt_200DCA0_8002986 ── */
/* Table of ids and their 32-bit values, searched by id; layout as this function uses it. */
enum { ID_TABLE_COUNT = 12 };


/* Returns the value of the first entry whose id matches, or 0 if none does. */
u32 lookup_value_for_id(u32 id) {
    /* byte_200DCA0 has no typed global in the headers */
    const IdValueTable *table = byte_200DCA0;

    for (u32 i = 0; i < ID_TABLE_COUNT; i++) {
        if (id == table->ids[i])
            return table->values[i];
    }
    return 0;
}

/* lookupValueForIdInTableAt_200DCA0_8002986(r0 = id) -> r0 = value, or 0 if not found */
Next lookupValueForIdInTableAt_200DCA0_8002986(void) {
    R0 = lookup_value_for_id(R0);
    RETURN_TO_CALLER();
}

/* ── decompSprites_80029A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4; } call_enemy_getArmPosition_800F26C_result;
/* register form: generated wrapper: enemy_getArmPosition_800F26C has no typed C interface yet */
static inline call_enemy_getArmPosition_800F26C_result call_enemy_getArmPosition_800F26C(u32 r0) {
    R0 = r0;
    GUEST_CALL(enemy_getArmPosition_800F26C);
    return (call_enemy_getArmPosition_800F26C_result){ R0, R1, R4 };
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

/* Layout of the decompressed-sprite cache at byte_200DCA0 */
#define SPRITE_CACHE        A_byte_200DCA0
#define CACHE_COUNT         0x00    /* u8: number of slots in use */
#define CACHE_IDS           0x04    /* u16[12]: sprite id held by each slot */
#define CACHE_DATA_PTRS     0x1C    /* u32[12]: decompressed data of each slot */
#define CACHE_NEXT_FREE     0x4C    /* u32: next free byte of the decompression area */
#define CACHE_SLOTS         12
#define CACHE_AREA_END      A_dword_2033000

#define LIST_ENTRY_SIZE     4
#define LIST_TYPE_MASK      0xF0
#define LIST_TYPE_END       0xF0
#define LIST_TYPE_EMPTY     0x00

/* Turn a list entry's index into a sprite id: (category offset << 8) | sprite number.
 * register form: the sprite table base lives in r4 across enemy_getArmPosition_800F26C,
 * which returns r4, but its wrapper takes no r4 argument. The caller's r4 is restored. */
static u32 lookup_sprite_id(u32 index, u32 *spriteTable) {
    u32 callerR4 = R4;
    R4 = *spriteTable;
    call_enemy_getArmPosition_800F26C_result sprite = call_enemy_getArmPosition_800F26C(index);
    *spriteTable = sprite.r4;
    R4 = callerR4;
    return (sprite.r0 << 8) | sprite.r1;
}

static bool is_sprite_cached(u32 spriteId) {
    for (u32 slot = 0; slot < CACHE_SLOTS; slot++) {
        if (LD16(SPRITE_CACHE + CACHE_IDS + slot * 2) == spriteId)
            return true;
    }
    return false;
}

/* Decompress every compressed sprite named in the list that is not cached yet.
 * Returns false if the decompression area or the cache slots run out. */
bool decompress_listed_sprites(u32 entry) {
    u32 dest = LD32(SPRITE_CACHE + CACHE_NEXT_FREE);
    u32 spriteTable = A_SpritePointersList;

    for (;; entry += LIST_ENTRY_SIZE) {
        u32 type = LD8(entry) & LIST_TYPE_MASK;
        if (type == LIST_TYPE_END)
            return true;
        if (type == LIST_TYPE_EMPTY)
            continue;

        /* 9-bit index: byte 2 plus the low bit of byte 3 */
        u32 index = LD8(entry + 2);
        index += (LD8(entry + 3) & 1) << 8;

        u32 spriteId = lookup_sprite_id(index, &spriteTable);
        if (is_sprite_cached(spriteId))
            continue;

        u32 *categoryTable = G(u32, LD32(spriteTable + (spriteId >> 8)));
        u32 spritePtr = categoryTable[(spriteId & 0xFF)];
        if ((s32)spritePtr >= 0)
            continue;                       /* top bit clear: not compressed */

        u32 *src = G(u32, spritePtr & 0x7FFFFFFF);
        u32 size = *src >> 8;          /* size from the LZ77 header */
        if ((s32)(dest + size) >= (s32)CACHE_AREA_END)
            return false;

        if (LD8(SPRITE_CACHE + CACHE_COUNT) >= CACHE_SLOTS)
            return false;

        /* claim a slot, then decompress into it */
        u32 slot = LD8(SPRITE_CACHE + CACHE_COUNT);
        ST16(SPRITE_CACHE + CACHE_IDS + slot * 2, spriteId);
        ST32(SPRITE_CACHE + CACHE_DATA_PTRS + slot * 4, dest + 4);
        ST8(SPRITE_CACHE + CACHE_COUNT, slot + 1);
        call_SWI_LZ77UnCompReadNormalWrite8bit((uintptr_t)src, dest);

        dest += size;
        ST32(SPRITE_CACHE + CACHE_NEXT_FREE, dest);
    }
}

/* decompSprites_80029A8(r0 = sprite list) -> r0 = 1 if the whole list fit, else 0 */
Next decompSprites_80029A8(void) {
    R0 = decompress_listed_sprites(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_decompress ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit_sprite_decompress(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

/* The table of decompressed sprites kept at byte_200DCA0:
 *   +0x00  u8   number of entries
 *   +0x04  u16  sprite key of each entry
 *   +0x1C  u32  address of each entry's sprite data
 * dword_200DCEC holds the next free address in the decompression buffer. */
#define LOADED_SPRITE_COUNT     A_byte_200DCA0
#define LOADED_SPRITE_KEYS      (A_byte_200DCA0 + 0x04)
#define LOADED_SPRITE_DATA      (A_byte_200DCA0 + 0x1C)
#define SPRITE_BUFFER_NEXT      dword_200DCEC
#define SPRITE_BUFFER_END       A_dword_2033000
#define MAX_LOADED_SPRITES      12
#define SPRITE_COMPRESSED_FLAG  0x80000000u

/* If the sprite is stored compressed, unpack it into the sprite buffer and
 * record it in the loaded-sprite table.
 * category is the byte offset of the sprite list in SpritePointersList, and
 * index is the sprite within that list.
 * Returns false if the sprite is not compressed, does not fit in the buffer,
 * or the table is full. */
bool decompress_sprite(u32 category, u32 index) {
    u32 key = (category << 8) | index;
    u32 dest = SPRITE_BUFFER_NEXT;

    u32 *list = G(u32, LD32(A_SpritePointersList + (key >> 8)));
    u32 pointer = list[(key & 0xFF)];
    if (!(pointer & SPRITE_COMPRESSED_FLAG))
        return false;

    u32 *src = G(u32, pointer & ~SPRITE_COMPRESSED_FLAG);
    u32 size = *src >> 8;          /* unpacked size, from the LZ77 header */
    if ((s32)(dest + size) >= (s32)SPRITE_BUFFER_END)
        return false;

    u32 count = LD8(LOADED_SPRITE_COUNT);
    if (count >= MAX_LOADED_SPRITES)
        return false;

    ST16(LOADED_SPRITE_KEYS + count * 2, key);
    ST32(LOADED_SPRITE_DATA + count * 4, dest + 4);   /* data starts after a 4-byte prefix */
    ST8(LOADED_SPRITE_COUNT, count + 1);

    call_SWI_LZ77UnCompReadNormalWrite8bit_sprite_decompress((uintptr_t)src, dest);
    SPRITE_BUFFER_NEXT = dest + size;
    return true;
}

/* sprite_decompress(r0 = category, r1 = index) -> r0 = 1 if unpacked, else 0 */
Next sprite_decompress(void) {
    R0 = decompress_sprite(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sprite_popLastEntryIfBit31_8002ADE ── */
/* Sprite-queue pop for sprite_popLastEntryIfBit31_8002ADE (bn6f sprite.s:783).
 * Queue at A_byte_200DCA0: byte count at +0, 16-bit entries from +4,
 * 32-bit slots from +0x1C, running 32-bit total at +0x4C. */
#define SPRITE_QUEUE          A_byte_200DCA0
#define SPRITE_QUEUE_ENTRIES  4                                  /* 16-bit entries start here */
#define SPRITE_QUEUE_SLOTS    0x1C                               /* 32-bit slots start here */
#define SPRITE_QUEUE_TOTAL    (A_dword_200DCEC - A_byte_200DCA0) /* running total */


SpriteQueuePopResult pop_sprite_queue_entry(u32 r2, u32 r8) {
    SpriteQueuePopResult res;
    u32 queue = SPRITE_QUEUE;
    u32 count = LD8(queue);
    u32 top, entry, bank, value, record, delta;

    res.entry_value = r2;
    res.record_address = r8;
    res.count_or_bank = count;

    if (count == 0)                       /* empty queue: nothing to pop */
        return res;

    /* Look at the newest entry: its high byte selects a sprite bank, its low byte a word offset. */
    top = count - 1;
    entry = LD16(queue + SPRITE_QUEUE_ENTRIES + top * 2);
    bank = LD32(A_SpritePointersList + (entry >> 8));
    value = LD32(bank + ((entry & 0xFF) << 2));
    res.entry_value = value;
    res.count_or_bank = bank;
    if ((s32)value >= 0)                  /* not marked for release: leave the queue alone */
        return res;

    /* Marked entry: the low 31 bits point at a record whose top 24 bits are
     * taken off the running total. The entry is then removed from the queue. */
    record = value & 0x7FFFFFFF;
    delta = LD32(record) >> 8;
    ST32(queue + SPRITE_QUEUE_TOTAL, LD32(queue + SPRITE_QUEUE_TOTAL) - delta);
    ST8(queue, top);
    ST16(queue + SPRITE_QUEUE_ENTRIES + top * 2, 0x7FFF);
    ST32(queue + SPRITE_QUEUE_SLOTS + top * 4, 0xFFFFFFFF);

    res.entry_value = delta;
    res.count_or_bank = top;
    res.record_address = record;
    return res;
}

Next sprite_popLastEntryIfBit31_8002ADE(void) {
    SpriteQueuePopResult res = pop_sprite_queue_entry(R2, R8);
    R2 = res.entry_value;
    R3 = res.count_or_bank;
    R8 = res.record_address;
    RETURN_TO_CALLER();
}

/* ── sprite_decompressTemp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_sprite_clearSlot_8002BCC_result;
void sprite_clear_slot(BattleObject *slot_base);
/* register form: generated wrapper: sprite_clearSlot_8002BCC runs its typed function sprite_clear_slot directly (the adapter's statements, no GUEST_CALL) */
static inline call_sprite_clearSlot_8002BCC_result call_sprite_clearSlot_8002BCC(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    sprite_clear_slot(G(BattleObject, R5));
    return (call_sprite_clearSlot_8002BCC_result){ R0, R5 };
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit_sprite_decompressTemp(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

/* sprite_decompressTemp (08002B30, bn6f sprite.s:821).
 * The sprite key is (r0 << 8) | r1. If the key is not yet in the slot's 12-entry
 * key list and its LZ77 data fits below the buffer limit, the data is decompressed
 * to the slot's free pointer and the key is recorded.
 * Returns r0 = 1 on success, 0 on failure. r1..r3 on exit hold the entry values of
 * r8, r9, r12; r4..r9 and r12 are unchanged. */

#define SLOT_KEY_LIST_OFFSET   4        /* 12 halfword keys follow the count byte */
#define SLOT_KEY_LIST_BYTES    0x18     /* 12 entries * 2 bytes */
#define SLOT_DEST_LIST_OFFSET  0x1C     /* 12 destination pointers, 4 bytes each */
#define SLOT_MAX_ENTRIES       0xC
#define SLOT_FREE_PTR_OFFSET   (A_dword_200DCEC - A_byte_200DCA0)
#define SLOT_BUFFER_LIMIT      A_dword_2033000

/* Result of the lookup/decompress step. cmp_a and cmp_b are the operands of the
 * last flag-setting compare on that path (SET_FLAGS_CMP gives the C and V flags). */
typedef struct {
    u32 loaded;
    u32 cmp_a, cmp_b;
} DecompressOutcome;


static DecompressOutcome outcome(u32 loaded, u32 cmp_a, u32 cmp_b) {
    DecompressOutcome out;
    out.loaded = loaded;
    out.cmp_a = cmp_a;
    out.cmp_b = cmp_b;
    return out;
}

/* Checks the slot's key list and, for a new key, decompresses its data.
 * key: the sprite key returned by sprite_clearSlot_8002BCC (r0).
 * slot: the slot pointer returned by sprite_clearSlot_8002BCC (r5). */
static DecompressOutcome decompress_new_sprite(u32 key, u32 slot) {
    u32 free_ptr = LD32(slot + SLOT_FREE_PTR_OFFSET);
    u32 i;

    /* Key already listed in this slot: nothing to do. */
    for (i = 0; i < SLOT_KEY_LIST_BYTES; i += 2) {
        u32 listed = LD16(slot + SLOT_KEY_LIST_OFFSET + i);
        if (key == listed)
            return outcome(0, key, listed);
    }

    /* Look up the compressed data. The sprite has data only when bit 31 is set. */
    u32 *table = G(u32, LD32(A_SpritePointersList + (key >> 8)));
    u32 data_word = table[(key & 0xFF)];
    if ((s32)data_word >= 0)
        return outcome(0, data_word, 0);
    u32 *src = G(u32, data_word & 0x7FFFFFFF);

    /* The decompressed size is in the LZ77 header. It must stay below the buffer limit. */
    u32 size = *src >> 8;
    u32 new_free = free_ptr + size;
    if ((s32)new_free >= (s32)SLOT_BUFFER_LIMIT)
        return outcome(0, new_free, SLOT_BUFFER_LIMIT);

    /* The slot must have room for one more entry. */
    u32 count = LD8(slot);
    if (count >= SLOT_MAX_ENTRIES)
        return outcome(0, count, SLOT_MAX_ENTRIES);

    /* Record the key and the destination (free pointer + 4), then decompress into free_ptr.
     * The slot count is not changed here. */
    ST16(slot + SLOT_KEY_LIST_OFFSET + count * 2, key);
    ST32(slot + SLOT_DEST_LIST_OFFSET + count * 4, free_ptr + 4);
    call_SWI_LZ77UnCompReadNormalWrite8bit_sprite_decompressTemp((u32)(uintptr_t)src, free_ptr);

    /* Last flag-setting op on this path: SUBS of (free_ptr + 4) by 4. */
    return outcome(1, free_ptr + 4, 4);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
SpriteDecompressResult sprite_decompress_temp(u32 entry_r0, u32 entry_r1,
                                                     BattleObject *entry_r5, u32 entry_r8,
                                                     u32 entry_r9, u32 entry_r12) {
    /* the guest calls below take these registers from here */
    R0 = entry_r0;
    SpriteDecompressResult res;
    DecompressOutcome done;
    call_sprite_clearSlot_8002BCC_result cleared;

    /* register form: sprite_clearSlot_8002BCC reads the shifted key from r0, but its
     * generated wrapper only takes r5, so r0 must be set in the guest register first. */
    R0 = (entry_r0 << 8) | entry_r1;
    cleared = call_sprite_clearSlot_8002BCC(G(BattleObject, A_byte_200DCA0));

    done = decompress_new_sprite(cleared.r0, cleared.r5);

    res.loaded = done.loaded;
    res.cmp_a = done.cmp_a;
    res.cmp_b = done.cmp_b;
    res.r5 = entry_r5;
    res.r1 = entry_r8;
    res.r2 = entry_r9;
    res.r3 = entry_r12;
    return res;
}

/* sprite_decompressTemp: r0 = result, r1..r3 = entry r8, r9, r12, r5 restored, C/V from the last compare. */
Next sprite_decompressTemp(void) {
    SpriteDecompressResult res = sprite_decompress_temp(R0, R1, G(BattleObject, R5), R8, R9, R12);
    R0 = res.loaded;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = (u32)(uintptr_t)res.r5;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── sprite_clearSlot_8002BCC ── */
/* Free link value for a battle object slot (all bits set). */
static const u32 LINK_FIELD_FREE = 0xFFFFFFFF;

/* Reset one sprite slot. The byte at `slot_base->Flags` is the slot index.
 * The slot's 16-bit attribute is set to hidden, and its 32-bit link field is
 * set to free. Param1 begins the 16-bit attribute table (one entry per slot)
 * and ContactPanelOffsetX begins the 32-bit link table (one entry per slot). */
void sprite_clear_slot(BattleObject *slot_base) {
    u32 slot_index = slot_base->Flags;
    u16 *attr_table = (u16 *)&slot_base->Param1;
    u32 *link_table = (u32 *)&slot_base->ContactPanelOffsetX;

    attr_table[slot_index] = BATTLE_OBJECT_PARAM1_CLEARED;
    link_table[slot_index] = LINK_FIELD_FREE;
}

/* Adapter: the slot base is passed in as the function's input. The original
 * preserves the input and output registers, so nothing is written back. */
Next sprite_clearSlot_8002BCC(void) {
    sprite_clear_slot(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_nullsub_8002BEA ── */
/* sprite_nullsub_8002BEA: 08002BEA-08002C24 THUMB, bn6f sprite.s:942
 * Empty leaf routine: pushes and pops r4-r7 and lr, so every register is left
 * as it was and the call simply returns to the caller. Nothing to compute. */
static void return_to_caller_unchanged(void) {
    /* Nothing to do: the saved registers are restored unchanged on return. */
}

/* sprite_nullsub_8002BEA(void) -> returns to LR, leaving r4-r7 unchanged */
Next sprite_nullsub_8002BEA(void) {
    return_to_caller_unchanged();
    RETURN_TO_CALLER();
}

/* ── sprite_setScaleParameters ── */
AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y);

/* sprite_setScaleParameters: 08002C24-08002C52 THUMB, bn6f sprite.s:946 */

/* SpriteFlags: low two bits select the sprite's scale mode. */
/* SpriteFlags3: bits 1-5 hold the affine transform index. */
enum {
    SPRITE_SCALE_FLAGS_MASK = 0x3,
    SPRITE_AFFINE_INDEX_MASK = 0x3E,
};

/* What setting the scale parameters produces: the main result and the two
 * values that stand in place of the raw scales afterwards. */

/* A sprite that does not use scaling yields its sprite offset and keeps the raw
 * scales. Otherwise the affine transform selected by SpriteFlags3 is applied:
 * it yields its second scale, and leaves the sine table address and its table
 * index in place of the raw scales. */
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object) {
    u32 sprite_offset = object_sprite_offset(object);
    ObjectSprite *sprite = object_sprite(object);

    if ((sprite->OamModeFlags & SPRITE_SCALE_FLAGS_MASK) == 0)
        return (ScaleParameters){ sprite_offset, raw_x, raw_y };

    u32 affine_index = (sprite->OamFlipAffine & SPRITE_AFFINE_INDEX_MASK) >> 1;
    AffineSetup setup = set_affine_entries(affine_tag, raw_x, affine_index, raw_y);
    return (ScaleParameters){ setup.scale_y, A_math_sinTable, setup.table_index };
}

/* Returns the object's sprite offset when its sprite does not use scaling,
 * else the result of applying its affine transform. */
u32 set_scale_parameters(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2, ObjectHeader *object) {
    return apply_scale_parameters(affine_arg0, affine_arg1, affine_arg2, object).result;
}

/* sprite_setScaleParameters(affine args, object) -> raw scales or their
 * replacements, and the result. */
Next sprite_setScaleParameters(void) {
    ScaleParameters scale = apply_scale_parameters(R0, R1, R2, G(ObjectHeader, R5));
    R1 = scale.x_after;
    R2 = scale.y_after;
    R3 = scale.result;
    RETURN_TO_CALLER();
}

/* ── sprite_setObjWindowMode ── */
/* Object-window mode lives in bits 2-3 of the sprite flags. */
static const u32 SPRITE_OBJ_WINDOW_MODE_MASK = 0xC;  /* bits 2-3: object-window mode field */
static const u32 SPRITE_OBJ_WINDOW_MODE = 0x8;       /* object-window mode value */
static const u32 OBJ_WINDOW_MODE_RESULT = 0x8;       /* fixed value returned to the caller */

/* Set the object-window mode bits (bits 2-3) on an object's sprite block.
 * Returns the fixed value 8, the new sprite flags, and the address of the
 * sprite block. */

ObjWindowModeResult set_obj_window_mode(ObjectHeader *object) {
    ObjWindowModeResult result;

    /* The sprite block sits at the object address plus the high nibble of the
     * header's type/sprite-offset byte, scaled by 16. */
    ObjectSprite *sprite = object_sprite(object);

    /* Clear bits 2-3, then set bit 3 (object-window mode). */
    u32 flags = sprite->OamModeFlags;
    flags = (flags & ~SPRITE_OBJ_WINDOW_MODE_MASK) | SPRITE_OBJ_WINDOW_MODE;
    sprite->OamModeFlags = flags;

    result.return_value = OBJ_WINDOW_MODE_RESULT;
    result.sprite_flags = flags;
    result.sprite_addr = (uintptr_t)sprite;
    return result;
}

Next sprite_setObjWindowMode(void) {
    ObjWindowModeResult result = set_obj_window_mode(G(ObjectHeader, R5));
    R0 = result.return_value;
    R1 = result.sprite_flags;
    R3 = result.sprite_addr;
    RETURN_TO_CALLER();
}

/* ── sprite_disableObjWindowMode ── */
/* Clears the object-window bits (0x0C) in an object's sprite flags.
 * The sprite data sits at the object base plus the high nibble of its
 * type/sprite-offset byte. Returns the sprite address and the new flag
 * value. */
enum {
    SPRITE_OFFSET_MASK = 0xF0,
    SPRITE_OBJ_WINDOW_MASK = 0x0C
};

/* Layout of the object's sprite data as this function uses it. */
typedef struct {
    u8 pad_00[0x11];
    u8 Flags;
} ObjWindowSprite;


SpriteFlagsResult disable_obj_window_mode(ObjectHeader *object) {
    u32 sprite_offset = object->SpriteOffset & SPRITE_OFFSET_MASK;
    ObjWindowSprite *sprite = (ObjWindowSprite *)((u8 *)object + sprite_offset);

    u32 flags = sprite->Flags & ~SPRITE_OBJ_WINDOW_MASK;
    sprite->Flags = flags;

    SpriteFlagsResult result = { (uintptr_t)sprite, flags };
    return result;
}

/* sprite_disableObjWindowMode(r5 = object) -> r1 (new flags), r3 (sprite) */
Next sprite_disableObjWindowMode(void) {
    SpriteFlagsResult result = disable_obj_window_mode(G(ObjectHeader, R5));
    R1 = result.flags;
    R3 = result.sprite;
    RETURN_TO_CALLER();
}

/* ── sprite_setAlpha_8002c7a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r7; bool z, n, c, v; } call_sprite_setAlpha_result;
/* register form: generated wrapper: sprite_setAlpha has no typed C interface yet */
static inline call_sprite_setAlpha_result call_sprite_setAlpha(u32 r0, u32 r2, u32 r5) {
    R0 = r0;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setAlpha);
    return (call_sprite_setAlpha_result){ R0, R1, R2, R3, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sprite alpha mode 4 (sprite flag bits 2-3): alpha blending. */
#define SPRITE_ALPHA_MODE_BLEND 4

/* Switch the object's sprite to alpha blending at the given alpha level.
 * sprite_setAlpha sets the sprite's mode bits and writes the toolkit's blend block. */
void set_sprite_alpha_blend(u32 alpha_level, ObjectHeader *object) {
    call_sprite_setAlpha(alpha_level, SPRITE_ALPHA_MODE_BLEND, (u32)(uintptr_t)object);
}

/* sprite_setAlpha_8002c7a(r0 = alpha level, r5 = object)
 * The result registers and flags are the ones sprite_setAlpha leaves behind. */
Next sprite_setAlpha_8002c7a(void) {
    set_sprite_alpha_blend(R0, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setAlpha ── */
/* sprite_setAlpha: 08002C7E-08002CB6 THUMB, bn6f sprite.s:1017
 *   inputs:  r0 r2 r5 r10 lr
 *   outputs: nz c v r0 r1 r2 r3 r7
 *   preserved: r7 (saved and restored by the original's push/pop) */

enum {
    SPRITE_BLEND_FLAGS_MASK = 0x0C,    /* sprite flag bits replaced by the caller's bits */
    BLEND_FIRST_TARGETS_MASK = 0x3F,   /* first blend targets, without the effect mode bits */
    BLEND_ALL_SECOND_TARGETS = 0x3F,   /* every layer is a second blend target */
    BLEND_COEFFICIENT_MAX = 16         /* the two blend coefficients add up to this */
};

/* Set the object's sprite blend flags and write the alpha level into the toolkit's alpha block. */
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase) {
    ObjectSprite *sprite = object_sprite(objectBase);
    sprite->OamModeFlags = (sprite->OamModeFlags & ~SPRITE_BLEND_FLAGS_MASK) | spriteBits;

    /* The first byte is written twice: first without the effect mode bits, then zeroed below.
     * The first write is kept so the write sequence matches the original. */
    S2009740 *blend = eToolkit.Unk2009740_Ptr;
    u32 firstTargets = blend->BlendControlLow & BLEND_FIRST_TARGETS_MASK;
    blend->BlendControlLow = firstTargets;
    blend->BlendAlphaFirst = alpha;
    blend->BlendAlphaSecond = BLEND_COEFFICIENT_MAX - alpha;
    blend->BlendControlLow = 0;
    blend->BlendSecondTargets = BLEND_ALL_SECOND_TARGETS;

    /* The values the original leaves behind, then the operand of its last negation (for the flags). */
    SpriteAlphaResult_sprite_setAlpha res = {
        BLEND_ALL_SECOND_TARGETS,
        firstTargets,
        0,
        (uintptr_t)blend,
        alpha - BLEND_COEFFICIENT_MAX
    };
    return res;
}

/* sprite_setAlpha(r0 = alpha, r2 = sprite flag bits, r5 = object, r10 = toolkit) -> r0..r3, flags */
Next sprite_setAlpha(void) {
    SpriteAlphaResult_sprite_setAlpha res = sprite_set_alpha(R0, R2, G(ObjectHeader, R5));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(0, res.alphaMinus16);  /* C and V as NEG's 0 - (alpha - 0x10) */
    SET_FLAGS_NZ(R0);                    /* N and Z from the final MOV r0, #0x3F */
    RETURN_TO_CALLER();
}

/* ── sprite_setByte11Bits2To3To1_8002CB6 ── */
/* Layout of an object's sprite record as this function uses it: only the flag byte is touched. */
typedef struct {
    u8 pad_00[0x11];
    u8 ModeFlags;
} SpriteModeRecord;

enum {
    SPRITE_RECORD_OFFSET_MASK = 0xF0, /* high nibble of SpriteOffset: record's distance from the object */
    SPRITE_MODE_FIELD_MASK = 0x0C,    /* two-bit field (bits 2-3) of the flag byte */
    SPRITE_MODE_FIELD_ONE = 0x04      /* that field set to 1 */
};

/* Set the two-bit mode field in the flag byte of an object's sprite record to 1,
 * leaving the other bits as they are. */
static void set_sprite_mode_field(ObjectHeader *obj) {
    SpriteModeRecord *sprite =
        (SpriteModeRecord *)((u8 *)obj + (obj->SpriteOffset & SPRITE_RECORD_OFFSET_MASK));
    sprite->ModeFlags = (sprite->ModeFlags & ~SPRITE_MODE_FIELD_MASK) | SPRITE_MODE_FIELD_ONE;
}

/* sprite_setByte11Bits2To3To1_8002CB6(r5 = object) -> nothing; r5 is preserved. */
Next sprite_setByte11Bits2To3To1_8002CB6(void) {
    set_sprite_mode_field(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_disableAlpha ── */
/* Sprite flag bits that select the alpha (transparency) mode. */
#define SPRITE_FLAG_ALPHA_MASK 0x0Cu

/* sprite_disableAlpha: clears the alpha bits (0x0C) in the sprite flags of an object's sprite. The
 * sprite block sits at the object base plus the high nibble of the header's TypeAndSpriteOffset byte,
 * in 16-byte steps. */

SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr) {
    SpriteAlphaResult result;
    result.offset = object_sprite_offset(object);
    result.sprite = object_addr + result.offset;

    /* Clear the alpha bits in the sprite flags and write them back. */
    ObjectSprite *sprite = object_sprite(object);
    u8 flags = sprite->OamModeFlags & ~SPRITE_FLAG_ALPHA_MASK;
    sprite->OamModeFlags = flags;
    result.flags = flags;

    return result;
}

/* sprite_disableAlpha(object) -> new sprite flags and sprite address. */
Next sprite_disableAlpha(void) {
    SpriteAlphaResult res = disable_sprite_alpha(G(ObjectHeader, R5), R5);
    R1 = res.flags;
    R3 = res.sprite;
    RETURN_TO_CALLER();
}

/* ── sprite_getMosaicScalingParameters ── */
/* Mosaic scaling data for an object's sprite. scalingParam is the global scaling byte
 * reached through the toolkit; spriteFlags holds the sprite's mosaic-related flag bits. */

enum {
    SPRITE_MOSAIC_FLAGS_MASK = 0xC /* bits 2-3 of the sprite's flags */
};

/* object: the object whose sprite is queried. Reads the sprite flags first, then the
 * global scaling parameter from the toolkit. */
MosaicScalingResult get_mosaic_scaling_params(ObjectHeader *object) {
    MosaicScalingResult result;

    ObjectSprite *spriteData = object_sprite(object);
    result.spriteFlags = spriteData->OamModeFlags & SPRITE_MOSAIC_FLAGS_MASK;
    result.scalingParam = eToolkit.Unk2009740_Ptr->BlendAlphaFirst;

    return result;
}

/* sprite_getMosaicScalingParameters: 08002CE0-08002CF6 THUMB
 * inputs: r0 r10 lr; outputs: r0 r2 */
Next sprite_getMosaicScalingParameters(void) {
    MosaicScalingResult result = get_mosaic_scaling_params(G(ObjectHeader, R0));
    R0 = result.scalingParam;
    R2 = result.spriteFlags;
    RETURN_TO_CALLER();
}

/* ── sprite_getRecordByte11Bit2_8002CF6 ── */
/* sprite_getRecordByte11Bit2_8002CF6: 08002CF6-08002D06 THUMB, bn6f sprite.s:1124 */

enum {
    SPRITE_FLAG_QUERIED = 1 << 2 /* the SpriteFlags bit this function reports */
};

/* Finds the object's sprite, which starts (high nibble of SpriteOffset) * 16 bytes
 * into the object, and returns its queried flag (non-zero if set, 0 if clear). */
static u32 sprite_lookup_flag4(ObjectHeader *obj) {
    u32 sprite_offset = (obj->SpriteOffset >> 4) << 4;
    ObjectSprite *sprite = (ObjectSprite *)((u8 *)obj + sprite_offset);
    return sprite->OamModeFlags & SPRITE_FLAG_QUERIED;
}

/* sprite_getRecordByte11Bit2_8002CF6(r0 = object) -> r0 */
Next sprite_getRecordByte11Bit2_8002CF6(void) {
    R0 = sprite_lookup_flag4(G(ObjectHeader, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_projectAndCullLongcall ── */
/* Long call into sprite_projectAndCull, which is reached through its code address.
 * r5 (the caller's object) is restored afterwards, as the original's push/pop does. */
static void longcall_project_and_cull(u32 arg, u32 object) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = arg;
    R5 = object;
    GUEST_CALL_ADDR(A_sprite_projectAndCull + 1);
    R5 = object;
}

/* sprite_projectAndCullLongcall(r0 = argument passed through, r5 = object) */
Next sprite_projectAndCullLongcall(void) {
    longcall_project_and_cull(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_makeScalable ── */
/* register form: calls loc_8002D22 outside this file, which has no typed C interface yet.
   The original push {r5,lr} must be replicated because loc_8002D22's pop {r5,lr}
   restores the caller's r5 and return address. */
static void tail_cont_scalable(ObjectSprite *scaled_ptr, u32 rounded_offset) {
    SP -= 8;
    ST32(SP, R5);
    ST32(SP + 4, LR);
    R5 = (u32)(uintptr_t)scaled_ptr;
    R3 = rounded_offset;
    GUEST_CALL(loc_8002D22);
    /* loc_8002D22 pops {r5,lr} and returns to sprite_makeScalable's caller. */
}

/* Round the sprite offset in an object header down to a 16-byte boundary
 * and add it to the object's address, yielding the scalable sprite data pointer.
 * Then tail-jump into the continuation routine at loc_8002D22. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void sprite_make_scalable(ObjectHeader *obj, u32 obj_addr) {
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)obj;
    u32 raw_off = obj->SpriteOffset;
    u32 rounded = (raw_off >> 4) << 4;
    u32 scaled  = obj_addr + rounded;
    tail_cont_scalable(G(ObjectSprite, scaled), rounded);
}

/* sprite_makeScalable(r5 = object ptr) → tail-calls loc_8002D22 */
Next sprite_makeScalable(void) {
    sprite_make_scalable(G(ObjectHeader, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_assignActorSlotToSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_battle_allocateActorIndex_802FE48_result;
/* register form: generated wrapper: battle_allocateActorIndex_802FE48 has no typed C interface yet */
static inline call_battle_allocateActorIndex_802FE48_result call_battle_allocateActorIndex_802FE48(void) {
    GUEST_CALL(battle_allocateActorIndex_802FE48);
    return (call_battle_allocateActorIndex_802FE48_result){ R0, R1, R2, R3 };
}

enum {
    SPRITE_ACTOR_SLOT_ASSIGNED = 3,     /* SpriteFlags bits set while the sprite holds a slot */
    SPRITE_ACTOR_SLOT_MASK = 0x3E,      /* SpriteFlags3 bits 1-5: the slot index */
    NO_ACTOR_SLOT = 0xFF
};

typedef struct {
    u32 assigned;   /* 1 if a slot was given to the sprite, else 0 */
    u32 r1;
    u32 r2;
} ActorSlotResult;

/* Give the sprite a battle actor slot, unless it already has one or none is free.
 *
 * register form: the flags are set here because C and V must stay untouched when the
 * sprite already has a slot, but change when a slot is requested, and the adapters
 * cannot branch. */
static ActorSlotResult assign_actor_slot(ObjectSprite *sprite, u32 r2) {
    ActorSlotResult result;
    u32 sprite_flags = LD8((u32)(uintptr_t)sprite + oObjectSprite_OamModeFlags);

    if (sprite_flags & SPRITE_ACTOR_SLOT_ASSIGNED) {
        result.assigned = 0;
        result.r1 = SPRITE_ACTOR_SLOT_ASSIGNED;
        result.r2 = r2;
        SET_FLAGS_NZ(result.assigned);
        return result;
    }

    call_battle_allocateActorIndex_802FE48_result slot = call_battle_allocateActorIndex_802FE48();
    if (slot.r0 == NO_ACTOR_SLOT) {
        result.assigned = 0;
        result.r1 = slot.r1;
        result.r2 = slot.r2;
        SET_FLAGS_CMP(slot.r0, NO_ACTOR_SLOT);
        SET_FLAGS_NZ(result.assigned);
        return result;
    }

    u32 new_flags = LD8((u32)(uintptr_t)sprite + oObjectSprite_OamModeFlags) | SPRITE_ACTOR_SLOT_ASSIGNED;
    ST8((u32)(uintptr_t)sprite + oObjectSprite_OamModeFlags, new_flags);

    u32 flags3 = LD8((u32)(uintptr_t)sprite + oObjectSprite_OamFlipAffine);
    flags3 = (flags3 & ~(u32)SPRITE_ACTOR_SLOT_MASK) | (slot.r0 << 1);
    ST8((u32)(uintptr_t)sprite + oObjectSprite_OamFlipAffine, flags3);

    result.assigned = 1;
    result.r1 = SPRITE_ACTOR_SLOT_MASK;
    result.r2 = new_flags;
    /* slot numbers are small, so the compare and shift leave C and V clear */
    SET_FLAGS_CMP(0, 1);
    SET_FLAGS_NZ(result.assigned);
    return result;
}

/* battle_assignActorSlotToSprite(r5 = sprite) -> r0 = 1 if a slot was assigned */
Next battle_assignActorSlotToSprite(void) {
    ActorSlotResult result = assign_actor_slot(G(ObjectSprite, R5), R2);
    R0 = result.assigned;
    R1 = result.r1;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* Entry after the push: the jumping function already saved r5 and lr. */
Next loc_8002D22(void) {
    ActorSlotResult result = assign_actor_slot(G(ObjectSprite, R5), R2);
    R0 = result.assigned;
    R1 = result.r1;
    R2 = result.r2;
    RETURN_POP_FRAME(1u << 5);
}

/* ── sprite_makeUnscalable ── */
/* Sprite scale mode lives in the low two bits of SpriteFlags. */
#define SPRITE_SCALE_MODE_MASK   0x03u
/* Bits 1..5 of SpriteFlags3 hold the flag-word bit index of that mode. */
#define SPRITE_SCALE_INDEX_MASK  0x3Eu
/* ADDS operands that give the N/Z/C flags wanted (see add_operands_for_nzc). */
#define ADD_ALL_ONES             0xFFFFFFFFu
#define ADD_SIGN_BIT             0x80000000u
#define ADD_NEG_CARRY_OPERAND    0xC0000000u
#define ADD_TWO                  2u

typedef struct {
    u32 a, b;
} AddOperands;

/* Operands of an ADDS whose result gives N=n, Z=z, C=c and V=0. */
static AddOperands add_operands_for_nzc(bool z, bool n, bool c) {
    AddOperands ops;
    if (z) {
        ops.a = c ? ADD_ALL_ONES : 0u;
        ops.b = c ? 1u : 0u;
    } else if (n) {
        ops.a = c ? ADD_NEG_CARRY_OPERAND : ADD_SIGN_BIT;
        ops.b = c ? ADD_NEG_CARRY_OPERAND : 0u;
    } else {
        ops.a = c ? ADD_ALL_ONES : 1u;
        ops.b = c ? ADD_TWO : 1u;
    }
    return ops;
}

/* What the flag-word bit clear leaves behind. The callee's summary does not say what
 * each output holds, so these names are inferred from the clear itself. */
typedef struct {
    u32 flag_word_addr;
    u32 flag_word_after;
    u32 flag_bit_mask;
    bool z, n, c;
} FlagWordClearResult;

ClearFlagBitResult clear_flag_word_bit(u32 bit_index);
/* generated wrapper: flags_clearFlagWordBit_802FE6A calls its typed function clear_flag_word_bit directly (C values, no guest registers) */
static inline FlagWordClearResult call_clear_flag_word_bit_guest(u32 bit_index) {
    FlagWordClearResult res;
    ClearFlagBitResult result = clear_flag_word_bit(bit_index);
    res.flag_word_addr = result.flags;
    res.flag_word_after = result.mask;
    res.flag_bit_mask = A_dword_2009A2C;
    res.z = (result.flags == 0);
    res.n = ((s32)result.flags < 0);
    res.c = (result.carry != 0);
    return res;
}

/* The values the adapter writes back, plus the operands for the final flags. The four
 * output fields mean different things on the two paths (see the body below). */

/* Clear the sprite's scale mode and its bit in the flag word, if it has one.
 * The sprite part of the object sits at the offset given by the high nibble of the
 * object header's TypeAndSpriteOffset. The object pointer itself is not changed. */
UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through) {
    UnscalableResult out;
    u32 sprite_offset = object_sprite_offset(object);
    ObjectSprite *sprite = object_sprite(object);
    u32 sprite_flags = sprite->OamModeFlags;

    if ((sprite_flags & SPRITE_SCALE_MODE_MASK) == 0) {
        /* Not scaled: the original exits after the test, so Z=1 and N=0.
         * C and V come from the sprite-offset add (zero for real RAM addresses),
         * so the operands below give Z=1, N=0, C=0, V=0.
         * The pass-through value is returned unchanged on this path. */
        AddOperands ops = add_operands_for_nzc(true, false, false);
        out.value = sprite_flags;
        out.mask_or_addr = SPRITE_SCALE_MODE_MASK;
        out.pass_or_after = pass_through;
        out.offset_or_mask = sprite_offset;
        out.flags_a = ops.a;
        out.flags_b = ops.b;
        return out;
    }

    /* Clear the scale mode, then clear the matching bit in the flag word. */
    sprite->OamModeFlags = sprite_flags & ~SPRITE_SCALE_MODE_MASK;
    u32 flags3 = sprite->OamFlipAffine;
    u32 bit_index = (flags3 & SPRITE_SCALE_INDEX_MASK) >> 1;
    sprite->OamFlipAffine = flags3 & ~SPRITE_SCALE_INDEX_MASK;

    /* The callee's results and flags are the final ones on this path.
     * V is not set by the callee, so it is taken as 0 here. */
    FlagWordClearResult cleared = call_clear_flag_word_bit_guest(bit_index);
    AddOperands ops = add_operands_for_nzc(cleared.z, cleared.n, cleared.c);

    out.value = bit_index;
    out.mask_or_addr = cleared.flag_word_addr;
    out.pass_or_after = cleared.flag_word_after;
    out.offset_or_mask = cleared.flag_bit_mask;
    out.flags_a = ops.a;
    out.flags_b = ops.b;
    return out;
}

/* sprite_makeUnscalable(object, pass-through) -> results and flags.
 * The object pointer and the return address are left as on entry. */
Next sprite_makeUnscalable(void) {
    UnscalableResult res = sprite_makeUnscalable_body(G(ObjectHeader, R5), R2);
    R0 = res.value;
    R1 = res.mask_or_addr;
    R2 = res.pass_or_after;
    R3 = res.offset_or_mask;
    SET_FLAGS_ADD(res.flags_a, res.flags_b);
    RETURN_TO_CALLER();
}

/* ── sprite_getPalette ── */
/* Palette index of a sprite object. The sprite offset is stored in the high nibble
 * of the type byte, so the low nibble is masked off before adding the object base.
 * Returns the palette index byte (the original leaves nz, c, v and r3 clobbered). */
u32 sprite_palette_of_object(ObjectHeader *object) {
    ObjectSprite *sprite_base = object_sprite(object);
    return sprite_base->PaletteIndex;
}

/* sprite_getPalette(r0 = object) -> r0 = palette index */
Next sprite_getPalette(void) {
    R0 = sprite_palette_of_object(G(ObjectHeader, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_setAnimationAlt ── */
/* sprite_setAnimationAlt: 08002D98-08002DA4 THUMB, bn6f sprite.s:1261
 * Sets the animation index in the object's sprite block. */
static void set_sprite_animation_index(ObjectHeader *object, u8 animation_index) {
    object_sprite(object)->AnimationIndex = animation_index;
}

/* inputs: r0 = animation index, r5 = object; outputs: none; clobbers r3 */
Next sprite_setAnimationAlt(void) {
    set_sprite_animation_index(G(ObjectHeader, R5), (u8)R0);
    RETURN_TO_CALLER();
}

/* ── sprite_setAnimation ── */
/* Sets the animation index of an object's sprite. The high nibble of the
 * object's header byte gives the offset of its sprite block, and the animation
 * index is stored in that block. Leaves r0 unchanged and sets no flags. */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex) {
    ObjectSprite *spriteBlock = object_sprite(object);
    spriteBlock->AnimationIndex = animationIndex;
}

/* sprite_setAnimation(r0 = animation index, r5 = object) -> no outputs */
Next sprite_setAnimation(void) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, R5), (u8)R0);
    RETURN_TO_CALLER();
}

/* ── sprite_forceWhitePalette ── */
/* Result of the final-palette step: the values the adapters write back to r0..r3,
 * plus the operands of the last ADDS, which set the C and V flags. */

#define SPRITE_PALETTE_MASK 0xF0u

/* Shared body of sprite_setFinalPalette: point the sprite data at this object's
 * sprite block, replace its palette field with palette_bits, and store it back. */
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits) {
    FinalPaletteResult res;
    /* The sprite block offset lives in the high nibble; clearing the low nibble
     * gives the offset, which is then added to the object pointer. */
    res.sprite_base = object->TypeAndSpriteOffset & SPRITE_PALETTE_MASK;
    res.sprite = G(ObjectSprite, res.sprite_base + (uintptr_t)object);

    u32 attr = res.sprite->OamPalettePriority;
    attr = (attr & ~SPRITE_PALETTE_MASK) | palette_bits;
    res.sprite->OamPalettePriority = attr;

    res.attr = attr;
    res.palette = palette_bits;
    res.mask = SPRITE_PALETTE_MASK;
    return res;
}

/* sprite_forceWhitePalette head: force the palette field to 0xF0 (white), then the shared body. */
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object) {
    return set_final_palette_sprite_setFinalPalette(object, 0xF0u);
}

/* sprite_forceWhitePalette(r5 = object) -> r0, r1, r2, r3, nz, c, v */
Next sprite_forceWhitePalette(void) {
    FinalPaletteResult res = force_white_palette_sprite_forceWhitePalette(G(ObjectHeader, R5));
    R0 = res.attr;
    R1 = res.palette;
    R2 = res.mask;
    R3 = (u32)(uintptr_t)res.sprite;
    SET_FLAGS_ADD(res.sprite_base, R5);  /* C and V from the ADDS */
    SET_FLAGS_NZ(R0);                    /* N and Z from the final ORR */
    RETURN_TO_CALLER();
}

/* sprite_setFinalPalette(r5 = object, r1 = palette bits) -> r0, r1, r2, r3, nz, c, v */
Next sprite_setFinalPalette(void) {
    FinalPaletteResult res = set_final_palette_sprite_setFinalPalette(G(ObjectHeader, R5), R1);
    R0 = res.attr;
    R1 = res.palette;
    R2 = res.mask;
    R3 = (u32)(uintptr_t)res.sprite;
    SET_FLAGS_ADD(res.sprite_base, R5);  /* C and V from the ADDS */
    SET_FLAGS_NZ(R0);                    /* N and Z from the final ORR */
    RETURN_TO_CALLER();
}

/* ── sprite_getFinalPalette ── */
/* sprite_getFinalPalette: 08002DC8-08002DD8 THUMB, bn6f sprite.s:1279 */

/* Palette bits of an OamAttributes byte: the high nibble. */
enum { OAM_PALETTE_MASK = 0xF0 };

/* Returns the palette bits (high nibble of OamAttributes) of an object's sprite.
 * The sprite struct sits at an offset from the object header, taken from the
 * high nibble of the header's type/sprite byte (low nibble is ignored). */
u32 sprite_palette_of(ObjectHeader *object) {
    ObjectSprite *sprite = object_sprite(object);
    u32 oamAttributes = sprite->OamPalettePriority;
    return oamAttributes & OAM_PALETTE_MASK;
}

/* sprite_getFinalPalette(r0 = object) -> r1 = palette bits */
Next sprite_getFinalPalette(void) {
    R1 = sprite_palette_of(G(ObjectHeader, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_clearFinalPalette ── */
/* Clear the high nibble of a sprite's final-palette byte.
 * The sprite is located at header + (type_nibble << 4); its OAM attribute
 * byte is masked to the low nibble only.
 *
 * Flag sources (last-wins per flag):
 *   BIC Rd,Rm -> N, Z   (masked byte, 0-15)
 *   Thumb ADD Rdn,Rm -> C, V from   shifted + header */

#define SPRITE_PALETTE_LOW_NIBBLE_MASK 0x0F  /* keeps the palette index, drops the high nibble */
#define FINAL_PALETTE_HIGH_NIBBLE      0xF0  /* the nibble cleared from the final palette */


SpritePaletteInfo clear_final_palette(ObjectHeader *header) {
    u8 shifted = object_sprite_offset(header);
    ObjectSprite *sprite = object_sprite(header);

    u8 masked = sprite->OamPalettePriority & SPRITE_PALETTE_LOW_NIBBLE_MASK;
    sprite->OamPalettePriority = masked;

    return (SpritePaletteInfo){ .masked = masked, .shifted = shifted };
}

Next sprite_clearFinalPalette(void) {
    SpritePaletteInfo info = clear_final_palette(G(ObjectHeader, R5));
    R3 = R5 + info.shifted;             /* guest address of the sprite */
    SET_FLAGS_ADD(info.shifted, R5);    /* C, V from the header + offset addition */
    SET_FLAGS_NZ(info.masked);          /* N, Z from the BIC result (overwrites ADD's N, Z) */
    RETURN_TO_CALLER();
}

/* ── sprite_getFrameParameters ── */
/* Result of sprite_getFrameParameters: the attribute byte (cleared of the
 * flip bits when the frame has a duration), the animation index, the sprite
 * block pointer, and the frame duration that the original's CMP tested. */

/* Bits cleared from the attribute byte when the frame duration is non-zero. */
#define FRAME_ATTR_CLEAR_MASK 0xC0u

/* Locate an object's sprite block (stored in the high nibble of its type byte,
 * in 16-byte units from the object) and read its frame parameters. */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters p;

    p.sprite = object_sprite(object);

    p.attr_flags = p.sprite->FrameFlags;
    p.anim_frame_duration = p.sprite->AnimFrameTimer;

    /* A frame with a duration keeps only the attribute bits outside the mask. */
    if (p.anim_frame_duration != 0)
        p.attr_flags &= ~FRAME_ATTR_CLEAR_MASK;

    p.anim_index = p.sprite->AnimationIndex;
    return p;
}

/* sprite_getFrameParameters(r5 = object) -> r0 attr, r1/r2 anim index, r3 sprite block.
 * C and V come from the original's CMP r1, #0 (C set, V clear); N/Z are clobbered. */
Next sprite_getFrameParameters(void) {
    /* Adapter only: the object's guest address is converted to a header pointer,
     * and the sprite block pointer is returned as its guest address in R3. */
    struct sprite_frame_params_sprite_getFrameParameters p = read_sprite_frame_params(G(ObjectHeader, R5));
    R0 = p.attr_flags;
    R1 = p.anim_index;
    R2 = p.anim_index;
    R3 = (u32)(uintptr_t)p.sprite;
    SET_FLAGS_CMP(p.anim_frame_duration, 0);
    RETURN_TO_CALLER();
}

/* ── checkSubEntryHiddenFlag_8002E04 ── */
enum {
    SUB_ENTRY_OFFSET_MASK = 0xF0,
    SUB_ENTRY_HIDDEN = 1 << 3
};


SubEntryAttr read_sub_entry_attr(ObjectHeader *obj) {
    u32 offset = obj->SpriteOffset & SUB_ENTRY_OFFSET_MASK;
    ObjectSprite *entry = (ObjectSprite *)&((u8 *)obj)[offset];

    SubEntryAttr result;
    result.hidden = entry->SpriteFlags2 & SUB_ENTRY_HIDDEN;
    result.entry_offset = offset;
    return result;
}

Next checkSubEntryHiddenFlag_8002E04(void) {
    SubEntryAttr result = read_sub_entry_attr(G(ObjectHeader, R5));
    R1 = SUB_ENTRY_HIDDEN;
    R3 = R5 + result.entry_offset;
    SET_FLAGS_NZ(result.hidden);
    RETURN_TO_CALLER();
}

/* ── sprite_setPriority_8002E14 ── */
/* What the original leaves in r1-r3 after setting a sprite's priority. */

#define OAM_PRIORITY_MASK 0xC
#define OAM_PRIORITY_SHIFT 2

/* Set the OAM priority of the sprite belonging to an object.
 * The high nibble of the header's type byte, times 0x10, is the offset from
 * the object header to its sprite data. The priority is not range-checked. */
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object) {
    SpritePriorityResult result;
    u32 spriteOffset = LD8((u32)(uintptr_t)object + oObjectHeader_TypeAndSpriteOffset) & 0xF0;

    result.sprite = (u32)(uintptr_t)object + spriteOffset;
    result.priorityMask = OAM_PRIORITY_MASK;
    result.attributes = LD8(result.sprite + oObjectSprite_OamPalettePriority) & ~result.priorityMask;
    result.attributes |= priority << OAM_PRIORITY_SHIFT;
    ST8(result.sprite + oObjectSprite_OamPalettePriority, result.attributes);
    return result;
}

/* sprite_setPriority_8002E14(r0 = priority, r5 = object) -> r1, r2, r3 */
Next sprite_setPriority_8002E14(void) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(R0, G(ObjectHeader, R5));
    R1 = result.attributes;
    R2 = result.priorityMask;
    R3 = result.sprite;
    RETURN_TO_CALLER();
}

/* ── sprite_getByte15Bits2To3_8002E2A ── */
/* The sprite record inside an object, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x15];
    u8 unk_15;
} SpriteRecord;

enum {
    SPRITE_RECORD_OFFSET_MASK_sub_8002E2A = 0xF0, /* bits of the header byte that locate the record */
    RECORD_FIELD_MASK = 0x0C,         /* bits 2-3 of the record's byte */
    RECORD_FIELD_SHIFT = 2
};

/* Reads a 2-bit field from an object's sprite record. The high nibble of the
 * header's sprite offset byte selects the record; the field is bits 2-3 of the
 * record's byte at 0x15. Returns the field in the low two bits. */
static u32 read_sprite_subrecord_field(ObjectHeader *object) {
    SpriteRecord *record =
        (SpriteRecord *)((u8 *)object + (object->SpriteOffset & SPRITE_RECORD_OFFSET_MASK_sub_8002E2A));
    return (record->unk_15 & RECORD_FIELD_MASK) >> RECORD_FIELD_SHIFT;
}

/* sprite_getByte15Bits2To3_8002E2A(r5 = object) -> r0 = field (r0, r1, r3 are clobbered) */
Next sprite_getByte15Bits2To3_8002E2A(void) {
    R0 = read_sprite_subrecord_field(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_hasShadow ── */
/* sprite_hasShadow: 08002E3C-08002E52 THUMB, bn6f sprite.s:1383 Sets the shadow bit (bit 0) and clears
 * bit 2 of the object's sprite SpriteFlags2. The sprite lives at object + (TypeAndSpriteOffset &
 * 0xF0). */

enum {
    SPRITE_FLAGS2_SHADOW_BIT = 1,       /* bit 0: draw the shadow */
    SPRITE_FLAGS2_NO_SHADOW_BIT = 4,    /* bit 2: no-shadow flag */
};


ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object) {
    ShadowFlagResult res;

    u32 offset = object_sprite_offset(object);
    ObjectSprite *sprite = object_sprite(object);

    /* Set the shadow bit, clear the no-shadow bit, and store back as a byte. */
    u32 flags = sprite->SpriteFlags2;
    flags = (flags | SPRITE_FLAGS2_SHADOW_BIT) & ~SPRITE_FLAGS2_NO_SHADOW_BIT;
    sprite->SpriteFlags2 = flags;

    res.flags = flags;
    res.mask = SPRITE_FLAGS2_NO_SHADOW_BIT;
    res.sprite = (uintptr_t)sprite;
    res.offset = offset;
    return res;
}

Next sprite_hasShadow(void) {
    ShadowFlagResult res = set_sprite_shadow_flags(G(ObjectHeader, R5));
    R1 = res.mask;
    R3 = res.sprite;
    SET_FLAGS_ADD(res.offset, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_removeShadow ── */
/* sprite_removeShadow: clears the shadow bits (0x01 and 0x04) in the SpriteFlags2 byte of the object's
 * sprite block. The sprite block sits at object + (TypeAndSpriteOffset & 0xF0). */
#define SPRITE_FLAG2_SHADOW_A 0x01
#define SPRITE_FLAG2_SHADOW_B 0x04


ShadowClearResult clear_shadow_flags(ObjectHeader *object) {
    ShadowClearResult res;
    res.offset = object_sprite_offset(object);
    res.sprite = object_sprite(object);

    u32 flags = res.sprite->SpriteFlags2;
    flags &= ~SPRITE_FLAG2_SHADOW_A;
    flags &= ~SPRITE_FLAG2_SHADOW_B;
    res.sprite->SpriteFlags2 = flags;

    res.flags = flags;
    res.last_mask = SPRITE_FLAG2_SHADOW_B;
    return res;
}

Next sprite_removeShadow(void) {
    ShadowClearResult res = clear_shadow_flags(G(ObjectHeader, R5));
    R1 = res.last_mask;
    R3 = (u32)res.sprite;
    RETURN_TO_CALLER();
}

/* ── sprite_getIndirectWordShr5_8002E68 ── */
enum {
    SPRITE_OFFSET_HIGH_NIBBLE = 0xF0  /* part of SpriteOffset that locates the sprite data in the object */
};

/* layout as this function uses it: the sprite data inside an object */
typedef struct {
    u8 pad_00[24];
    u32 WordOffset;   /* byte offset of the wanted word from the data base */
    u8 **DataBasePtr; /* points to the pointer to the data base */
} SpriteDataRecord;

/* sprite_getIndirectWordShr5_8002E68
 * Finds the object's sprite data from the high nibble of its sprite offset byte, follows
 * the data base pointer, and returns the word at the stored offset shifted right by 5.
 * Read-only: no memory is written. */
static u32 read_sprite_data_word_shifted(ObjectHeader *object) {
    SpriteDataRecord *sprite =
        (SpriteDataRecord *)((u8 *)object + (object->SpriteOffset & SPRITE_OFFSET_HIGH_NIBBLE));
    u8 *data_base = *sprite->DataBasePtr;
    u32 *word = (u32 *)(data_base + sprite->WordOffset);
    return *word >> 5;
}

/* sprite_getIndirectWordShr5_8002E68: r5 = object -> r0 = shifted data word */
Next sprite_getIndirectWordShr5_8002E68(void) {
    R0 = read_sprite_data_word_shifted(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8002E7E ── */
/* Fields read from a sprite entry: the validity result, the 9-bit
 * value at +0xC, and the 8-bit value at +0xE. */
typedef struct {
    u32 valid;
    u32 value_c;
    u32 value_e;
} EntryFields;

#define ENTRY_VALUE_C_MASK 0x1FF
#define ENTRY_VALUE_E_MASK 0xFF

/* Entry header byte 0 is the entry type (0 means empty). Byte 2's high nibble
 * selects a 16-byte-aligned sub-block relative to the entry, that is, a count of
 * whole records past it. */
static EntryFields read_entry_fields(Rec_read_entry_fields_entry *entry) {
    EntryFields out = {0, 0, 0};
    if (entry->unk_00 == 0)
        return out;

    Rec_read_entry_fields_entry *block = &entry[entry->unk_02 >> 4];
    out.value_c = block->unk_0C & ENTRY_VALUE_C_MASK;
    out.value_e = block->unk_0E & ENTRY_VALUE_E_MASK;
    out.valid = 1;
    return out;
}

/* sub_8002E7E(r5 = entry) -> r0 = valid, r1 = value_c, r2 = value_e */
Next sub_8002E7E(void) {
    EntryFields f = read_entry_fields(G(Rec_read_entry_fields_entry, R5));
    R0 = f.valid;
    R1 = f.value_c;
    R2 = f.value_e;
    RETURN_TO_CALLER();
}

/* ── battleObject_setSpriteCurFrameFlag_8002EAC ── */
/* Flag bit set in an object sprite's CurFrame value. */
enum { SPRITE_CUR_FRAME_FLAG = 0x02 };

/* Set SPRITE_CUR_FRAME_FLAG in the CurFrame of an object's sprite.
 * The sprite is found from the object header's sprite offset.
 * The header types CurFrame as u16, so the store writes the high byte back
 * with its own value; the original stored only the low byte. */
void set_sprite_cur_frame_flag(ObjectHeader *object) {
    ObjectSprite *sprite = object_sprite(object);

    sprite->CurFrame |= SPRITE_CUR_FRAME_FLAG;
}

/* battleObject_setSpriteCurFrameFlag_8002EAC(r5 = object) */
Next battleObject_setSpriteCurFrameFlag_8002EAC(void) {
    set_sprite_cur_frame_flag(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_clearBit1At16_8002EBE ── */
/* Block stored inside a battle or overworld object, at its sprite offset; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x16];
    u8 Flags;
} Sub8002EBERecord;

enum {
    SPRITE_OFFSET_MASK_sub_8002EBE = 0xF0,  /* the high nibble of SpriteOffset locates the sprite block */
    SPRITE_FLAG_UNKNOWN = 0x02  /* sprite flag cleared here; meaning not shown by this code */
};

/* Clear one flag of the sprite that belongs to obj. The sprite sits inside the
 * object, at an offset that is always a multiple of 16. */
static void clear_sprite_flag(ObjectHeader *obj) {
    Sub8002EBERecord *sprite = (Sub8002EBERecord *)((u8 *)obj + (obj->SpriteOffset & SPRITE_OFFSET_MASK_sub_8002EBE));
    sprite->Flags &= ~SPRITE_FLAG_UNKNOWN;
}

/* sprite_clearBit1At16_8002EBE(r5 = object) -> nothing; flags are not set */
Next sprite_clearBit1At16_8002EBE(void) {
    clear_sprite_flag(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setColorShader ── */
/* sprite_setColorShader: 08002ED0-08002EDC THUMB, bn6f sprite.s:1490
 * Stores the color shader halfword into the object's sprite block. The sprite
 * block sits at the object's address plus the sprite offset, which is the
 * type-and-sprite-offset byte with its low nibble cleared. Returns that offset.
 * The original's last flag-setting instruction is the ADDS that forms the
 * block address, so the flags come from adding the object address to the offset. */
u32 set_color_shader(u32 color_shader, ObjectHeader *header) {
    u8 type_and_offset = header->TypeAndSpriteOffset;
    u32 sprite_offset = (type_and_offset >> 4) << 4;   /* clear the low nibble */
    ObjectSprite *sprite = object_sprite(header);
    sprite->ColorShader = color_shader;
    return sprite_offset;
}

/* sprite_setColorShader(color shader, object) -> sprite block address; flags from the address add */
Next sprite_setColorShader(void) {
    u32 sprite_offset = set_color_shader(R0, G(ObjectHeader, R5));
    R3 = R5 + sprite_offset;
    /* ADDS(sprite offset, object address): sets the flags of the block address */
    SET_FLAGS_ADD(sprite_offset, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_getColorShader ── */
/* Returns the color-shader halfword of the sprite attached to an object.
 * The sprite block is found from the object's header. */
u16 get_sprite_color_shader(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    ObjectSprite *sprite = object_sprite(header);
    return sprite->ColorShader;
}

/* sprite_getColorShader: 08002EDC-08002EE8 THUMB, bn6f sprite.s:1503
 *   inputs:  r0 lr
 *   outputs: r0
 *   clobbers (unused by callers): nz c v r3
 *   preserved: - */
Next sprite_getColorShader(void) {
    R0 = get_sprite_color_shader(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_zeroColorShader ── */
/* Clears the color shader of the sprite block that an object's header points to.
 * The sprite block sits at the object plus the header's sprite offset. The sum is
 * kept so the adapter can set C and V from that add. */

ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address) {
    ShaderSlot slot;
    slot.lhs = object_sprite_offset(header);
    slot.rhs = object_address;
    slot.sum = slot.lhs + slot.rhs;
    object_sprite(header)->ColorShader = 0;
    return slot;
}

/* Object's sprite block address is returned; C/V come from the add of offset and object address. */
Next sprite_zeroColorShader(void) {
    ShaderSlot slot = zero_color_shader_slot(G(ObjectHeader, R5), R5);
    R3 = slot.sum;
    SET_FLAGS_ADD(slot.lhs, slot.rhs);
    RETURN_TO_CALLER();
}

/* ── sprite_setMosaicSize ── */
#define SPRITE_FLAG_MOSAIC 0x10
#define MOSAIC_OBJ_MASK    0xFF00   /* OBJ half of the mosaic size value */


/* register form: sprite_clearMosaic has no wrapper, and what it leaves in r0-r3
 * is also this function's result on that path (r3 goes in untouched). */
static MosaicRegs clear_mosaic(u32 size, u32 sizeY, u32 spriteFlag) {
    MosaicRegs out;

    R0 = size;
    R1 = sizeY;
    R2 = spriteFlag;
    GUEST_CALL(sprite_clearMosaic);
    out.obj_size = R0;
    out.mosaic = R1;
    out.size_mask = R2;
    out.render_info_address = R3;
    return out;
}

/* Turn on mosaic for an object's sprite and set the OBJ mosaic size.
 * A zero size or zero flag turns the sprite's mosaic off instead. */
static MosaicRegs apply_mosaic(u32 size, u32 sizeY, u32 spriteFlag, ObjectHeader *object) {
    if (spriteFlag == 0 || size == 0)
        return clear_mosaic(size, sizeY, spriteFlag);

    /* the header's high nibble gives the sprite struct's offset within the object */
    ObjectSprite *sprite = G(ObjectSprite, (uintptr_t)object + ((object->TypeAndSpriteOffset >> 4) << 4));
    u32 spriteFlags = sprite->OamModeFlags;
    sprite->OamModeFlags = spriteFlags | spriteFlag;

    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    u32 objSize = size << 8;
    u32 mosaic = (renderInfo->MosaicSize & ~MOSAIC_OBJ_MASK) | objSize;
    renderInfo->MosaicSize = mosaic;

    MosaicRegs out = { objSize, mosaic, MOSAIC_OBJ_MASK, (uintptr_t)renderInfo };
    return out;
}

/* Set an object's mosaic from separate horizontal and vertical sizes. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
MosaicRegs set_mosaic_size(u32 sizeX, u32 sizeY, ObjectHeader *object) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)object;
    u32 shiftedY = sizeY << 4;
    MosaicRegs closed_result = apply_mosaic(sizeX | shiftedY, shiftedY, SPRITE_FLAG_MOSAIC, object);
    R5 = kept_r5;
    return closed_result;
}

/* sprite_setMosaicSize(r0 = x size, r1 = y size, r5 = object) -> r0-r3 */
Next sprite_setMosaicSize(void) {
    MosaicRegs out = set_mosaic_size(R0, R1, G(ObjectHeader, R5));
    R0 = out.obj_size;
    R1 = out.mosaic;
    R2 = out.size_mask;
    R3 = out.render_info_address;
    RETURN_TO_CALLER();
}

/* loc_8002F02(r0 = packed size, r1, r2 = sprite flag, r5 = object) -> r0-r3 */
Next loc_8002F02(void) {
    MosaicRegs out = apply_mosaic(R0, R1, R2, G(ObjectHeader, R5));
    R0 = out.obj_size;
    R1 = out.mosaic;
    R2 = out.size_mask;
    R3 = out.render_info_address;
    RETURN_TO_CALLER();
}
