/*
 * engine/sprite.c
 * The sprite interface: load, animate, palette, priority, shadow, position.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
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

Next sprite_loadAnimationData(void) {
    AnimLoadResult res = load_sprite_animation_data_sprite_loadAnimationData(G(ObjectHeader, R5));
    R0 = res.palette_offset;
    R1 = res.palette_row;
    R2 = res.sum;
    R3 = res.subframe;
    RETURN_TO_CALLER();
}

/* ── sprite_loadAnimationData_spritePtrProvidedDirectly ── */
AnimLoadResult load_animation_frame(ObjectSprite *sprite);

/* Load the current animation frame of a sprite whose record is given directly. */
AnimLoadResult call_sprite_loadAnimationData_by_address(ObjectSprite *sprite) {
    return load_animation_frame(sprite);
}

/* sprite_loadAnimationData_spritePtrProvidedDirectly(r5 = sprite record) -> r0-r3 as the loader leaves them */
Next sprite_loadAnimationData_spritePtrProvidedDirectly(void) {
    AnimLoadResult frame = call_sprite_loadAnimationData_by_address(G(ObjectSprite, R5));
    R0 = frame.palette_offset;
    R1 = frame.palette_row;
    R2 = frame.sum;
    R3 = frame.subframe;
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
    R0 = update.sub_frame_offset;
    R1 = update.palette_row;
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    SET_FLAGS_ADD(update.carry_overflow, update.carry_overflow); /* C and V */
    SET_FLAGS_NZ(update.palette_row);
    RETURN_TO_CALLER();
}

/* ── sprite_chatbox_80026D6 ── */
/* Forwards to _sprite_update, entered through its Thumb address (+1). The original pushes
 * and pops r4/lr around the call; that saving is not reproduced here. */
/* register form: call through a code address (mov lr, pc; bx r4) */
SpriteUpdateResult update_sprite_animation(ObjectSprite *sprite, u32 sub_frame_in);
/* generated wrapper: _sprite_update calls its typed function update_sprite_animation directly (C values, no guest registers) */
static inline void call_sprite_update_thumb(u32 entry_r5) {
    update_sprite_animation(G(ObjectSprite, entry_r5), 0);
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

/* Load a sprite into an object's sprite data.
 * category is a byte offset into SpritePointersList (a multiple of the entry size) and
 * index selects the sprite within that category.
 * flags2 is stored in the sprite's SpriteFlags2 and returned. */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    u32 objectFlags = object->Flags;
    object->Flags = objectFlags & ~OBJECT_FLAG_STOP_SPRITE_UPDATE;

    ObjectSprite *sprite = object_sprite(object);

    /* Use the sprite listed for this id in the table at 0x200DCA0, if there is one */
    u32 spriteData = call_lookupValueForIdInTableAt_200DCA0_8002986((category << 8) | index);
    if (spriteData == 0) {
        /* SpritePointersList holds each category's list address as a plain u32 */
        const u32 *categoryList = SpritePointersList[category / sizeof(u32)];
        spriteData = categoryList[index];
        /* Entries with the top bit set fall back to the white dot placeholder */
        if ((s32)spriteData < 0) {
            spriteData = A_spriteWhiteDot;
        }
    }

    call_sprite_initialize(spriteData, sprite);
    sprite->SpriteFlags2 = flags2;
    return flags2;
}

/* sprite_load(r0 = SpriteFlags2, r1 = category, r2 = index, r5 = object) -> r1 = SpriteFlags2 */
Next sprite_load(void) {
    ObjectHeader *object = G(ObjectHeader, R5);
    R1 = load_object_sprite_sprite_load(R0, R1, R2, object);
    R5 = (u32)(uintptr_t)object; /* r5 is preserved, though sprite_initialize was given the sprite pointer */
    RETURN_TO_CALLER();
}

/* ── sprite_initialize ── */
/* Sprite field defaults. */
enum {
    ANIMATION_RESOURCE_OFFSET = 4, /* the animation resource pointer is the base plus this */
    DEFAULT_CELL_SIZE_8X8 = 8,     /* default OamAttributes and CurFrame */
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
void init_sprite_fields(u8 *resource_base, ObjectSprite *sprite);

enum {
    GUI_SPRITE_OFFSET = 0x20, /* where the sprite sits in its object */
    GUI_SPRITE_FLAGS = 0x80   /* SpriteFlags2 and start frame of a GUI sprite */
};

/* Set up the GUI sprite embedded in `object`, using entry `spriteId` of guiSpritePtrs,
 * or `fallbackSprite` when that entry has its top bit set. `spriteByte3` becomes the
 * sprite's SpriteFlags2. */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3) {
    ObjectSprite *sprite = (ObjectSprite *)(uintptr_t)(object + GUI_SPRITE_OFFSET);
    u32 spriteData = guiSpritePtrs[spriteId];

    if ((s32)spriteData < 0) {
        spriteData = fallbackSprite;
    }

    init_sprite_fields((u8 *)(uintptr_t)spriteData, sprite);
    sprite->SpriteFlags2 = spriteByte3;
    sprite->CurFrame = GUI_SPRITE_FLAGS;
}

/* initGuiSprite_8002770(r0 = sprite id, r1 = fallback sprite, r5 = object) */
Next initGuiSprite_8002770(void) {
    u32 object = R5;
    init_gui_sprite_initGuiSprite_8002770(R0, R1, object, GUI_SPRITE_FLAGS);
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
    MUGSHOT_INITIAL_FRAME = 0x80 /* current-frame value given to a freshly set up mugshot */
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
#define FADE_GFX_RESET_TIMER     0x32F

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
enum { PALETTE_DMA_ENTRY_SIZE = 4, PALETTE_DMA_ENTRY_COUNT = 10, PALETTE_DMA_TRANSFER_LENGTH = 0x2FF };

/* Initialize the palette DMA transfer task. */
void palette_init_transfer_state(void) {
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
#define SPRITE_PROJECTION_BLOCK  byte_20098A8
#define SPRITE_PROJECTION_MODE_A 8
#define SPRITE_PROJECTION_MODE_B 4
#define SPRITE_PROJECTION_LIMIT  0x2FF

/* Reset the sprite projection parameter block. */
void init_sprite_projection(void) {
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
#define PLACEMENT_BYTE_START_VALUE 0x10  /* byte_20098A8 (unk_00) */
#define PLACEMENT_WORD_START_VALUE 0x2FF /* halfword at 0x20098AA */

/* Reset the sprite placement settings to their starting values. */
void init_placement_settings(void) {
    byte_20098A8.unk_01 = 0; /* projection: isometric */
    byte_20098A8.unk_00 = PLACEMENT_BYTE_START_VALUE;
    word_20098AA = PLACEMENT_WORD_START_VALUE;
}

/* sprite_initPlacementSettings() */
Next sprite_initPlacementSettings(void) {
    init_placement_settings();
    RETURN_TO_CALLER();
}

/* ── sprite_loadPalette_8002818 ── */
#define PALETTE_SIZE            0x20   /* 16 colours, 2 bytes each */
#define CARRY_BITS_LEFT_BY_TINT 0x8420 /* in r3, which the callers hand on */

void tint_colors(u32 color, bool subtract, u16 *colors, s32 byte_count);

enum {
    TINT_COLOUR_MASK = 0x7FFF, /* the RGB15 colour of a colour shader */
    TINT_SUBTRACT_SHIFT = 15   /* its top bit: subtract the colour instead of adding it */
};

/* One 16-colour palette, as the words it is copied in. */
typedef struct {
    u32 words[PALETTE_SIZE / sizeof(u32)];
} SpritePaletteBlock;

/* Start of an animation frame record; layout as this function uses it. */
typedef struct {
    u32 pad_00;
    u32 PaletteOffset; /* from the sprite resource, to the size word in front of its palettes */
} SpriteFramePaletteRef;

/* Load a sprite's 16-colour palette into its slot of the sprite palette buffer,
 * then apply the sprite's optional colour tint.  Returns the palette slot's
 * address (or what the tint routine leaves in its place). */
u32 load_sprite_palette(ObjectSprite *sprite) {
    /* Use the override palettes if set (a plain address there), else locate them in the sprite resource. */
    const SpritePaletteBlock *palettes = (const SpritePaletteBlock *)(uintptr_t)sprite->ScratchByte;
    if (palettes == NULL) {
        const SpriteFramePaletteRef *frame = (const SpriteFramePaletteRef *)sprite->AnimationSubFramePtr;
        palettes = (const SpritePaletteBlock *)(sprite->AnimationResourcePtr + frame->PaletteOffset + sizeof(u32));
    }

    /* The palette slot is the high nibble of the palette and priority byte. */
    SpritePaletteBlock *slots = (SpritePaletteBlock *)(uintptr_t)A_byte_3001550;
    SpritePaletteBlock *slot = &slots[sprite->OamPalettePriority >> 4];

    *slot = palettes[sprite->PaletteIndex + sprite->PaletteRowIndex];

    u32 tint = sprite->ColorShader;
    if (tint == 0) {
        return (uintptr_t)slot;
    }

    tint_colors(tint & TINT_COLOUR_MASK, tint >> TINT_SUBTRACT_SHIFT, (u16 *)slot, PALETTE_SIZE);
    return CARRY_BITS_LEFT_BY_TINT;
}

/* sprite_loadPalette_8002818(r5 = sprite) -> r3 = palette slot */
Next sprite_loadPalette_8002818(void) {
    R3 = load_sprite_palette(G(ObjectSprite, R5));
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
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

#define OBJ_TILE_VRAM_BASE 0x06010000u /* start of the sprite (OBJ) tile memory */

/* layout as this function uses it: where the object's animation data begins */
typedef struct {
    const u8 *data;
} SpriteAnimSource;

/* layout as this function uses it: one animation frame, a size word followed by the tile data */
typedef struct {
    u32 tile_bytes;
    u8 tiles[];
} SpriteAnimFrame;

/* Upload the animation frame that the object's frame offset now selects.
 * Does nothing if this frame is already the one last uploaded.
 * Returns the transfer queue's word (or count address when full) if a transfer was requested,
 * else the value passed in. */
u32 upload_changed_frame_tiles(Rec_load_anim_frame_tiles_obj *obj, u32 queue_word) {
    const SpriteAnimSource *source = (const SpriteAnimSource *)obj->unk_1C;
    const SpriteAnimFrame *frame = (const SpriteAnimFrame *)(source->data + obj->unk_18);

    if ((uintptr_t)frame == obj->unk_24) {
        return queue_word;
    }

    obj->unk_24 = (uintptr_t)frame; /* remember the uploaded frame */

    u32 tile_bytes = frame->tile_bytes;
    u32 tile_src = (uintptr_t)frame->tiles;
    u32 vram_dest = OBJ_TILE_VRAM_BASE + (obj->unk_08 << 5); /* the object's tile slot */

    return queue_eight_word_transfer(tile_src, vram_dest, tile_bytes).count_address_or_queue_word;
}

/* Make sure the object's current animation frame is in its tile slot. */
void load_anim_frame_tiles(Rec_load_anim_frame_tiles_obj *obj) {
    upload_changed_frame_tiles(obj, 0);
}

/* sprite_loadAnimFrameTiles_8002874(r5 = object) -> r3 */
Next sprite_loadAnimFrameTiles_8002874(void) {
    R3 = upload_changed_frame_tiles(G(Rec_load_anim_frame_tiles_obj, R5), R3);
    RETURN_TO_CALLER();
}

/* ── sprite_resetObjVars_800289C ── */
void word_fill_WordFill(u32 dest, u32 size, u32 value);

#define WORD_ALL_ONES 0xFFFFFFFF /* a word with every bit set */

enum {
    SPRITE_OBJ_TABLE_FILL_SIZE = 0x388 /* size of the object table, as handed to WordFill */
};

/* Clear the sprite object-variable counter, then mark the whole object table
 * at dword_200A890 as unused (every word 0xFFFFFFFF). */
void reset_sprite_obj_vars(void) {
    dword_20093A8 = 0;
    word_fill_WordFill(A_dword_200A890, SPRITE_OBJ_TABLE_FILL_SIZE, WORD_ALL_ONES);
}

/* sprite_resetObjVars_800289C: no inputs beyond lr, no outputs, no flags. */
Next sprite_resetObjVars_800289C(void) {
    u32 saved_r3 = R3;
    reset_sprite_obj_vars();
    R3 = saved_r3;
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
    fill_halfwords_HalfwordFill(A_byte_200DCA0 + STATE_HALFWORD_TABLE_OFFSET, STATE_HALFWORD_TABLE_BYTES,
                                STATE_HALFWORD_TABLE_FILL);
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
#define SPRITE_VRAM_LIMIT                      0x2040000 /* a load may not end at or past this address */
#define LOAD_QUEUE_MAX                         12        /* the queue holds at most 12 loads */
#define SPRITE_LIST_END                        0xFF
#define SPRITE_COMPRESSED_uncompSprite_8002906 0x80000000 /* bit of a sprite's table word */
#define LZ77_SIZE_SHIFT                        8          /* the decompressed size in the LZ77 header */
#define SPRITE_KEY_TYPE_SHIFT                  8

/* One entry of a sprite list. */
typedef struct {
    u8 TypeOffset; /* byte offset of the sprite type in SpritePointersList */
    u8 Index;
} SpriteLoadEntry;

/* The sprite load queue at byte_200DCA0. */
typedef struct {
    u8 Count;
    u8 pad_01[3];
    u16 Keys[LOAD_QUEUE_MAX];  /* (type << 8) | index */
    u32 Dests[LOAD_QUEUE_MAX]; /* where the sprite starts, behind its size word */
    u32 NextDest;              /* next free destination */
} SpriteLoadQueue;

/* Decompresses every sprite in the list and records it in the load queue.
 * Stops at the 0xFF terminator (returns TRUE), or returns FALSE without decompressing
 * the entry that would overflow the memory or the queue. */
u32 uncomp_sprite_list(u32 sprite_load) {
    SpriteLoadQueue *queue = (SpriteLoadQueue *)byte_200DCA0;
    /* the callers hold a list's address as a plain word */
    const SpriteLoadEntry *entry = (const SpriteLoadEntry *)(uintptr_t)sprite_load;

    for (; entry->TypeOffset != SPRITE_LIST_END; entry++) {
        const u32 *sprites = SpritePointersList[entry->TypeOffset / sizeof(u32)];
        const u32 *compressed =
            (const u32 *)(uintptr_t)(sprites[entry->Index] & ~SPRITE_COMPRESSED_uncompSprite_8002906);
        u32 size = *compressed >> LZ77_SIZE_SHIFT;

        if ((s32)(queue->NextDest + size) >= SPRITE_VRAM_LIMIT || queue->Count >= LOAD_QUEUE_MAX) {
            return FALSE;
        }

        queue->Keys[queue->Count] = (entry->TypeOffset << SPRITE_KEY_TYPE_SHIFT) | entry->Index;
        queue->Dests[queue->Count] = queue->NextDest + sizeof(u32);
        queue->Count++;

        bios_lz77_unpack(compressed, queue->NextDest);
        queue->NextDest += size;
    }
    return TRUE;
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
        if (id == table->ids[i]) {
            return table->values[i];
        }
    }
    return 0;
}

/* lookupValueForIdInTableAt_200DCA0_8002986(r0 = id) -> r0 = value, or 0 if not found */
Next lookupValueForIdInTableAt_200DCA0_8002986(void) {
    R0 = lookup_value_for_id(R0);
    RETURN_TO_CALLER();
}

/* ── decompSprites_80029A8 ── */
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);

enum {
    CACHE_SLOTS = 12,
    LIST_TYPE_MASK = 0xF0,
    LIST_TYPE_END = 0xF0,
    LIST_TYPE_EMPTY = 0x00,
    LIST_INDEX_HIGH_BIT = 1,      /* bit of the entry's high byte that belongs to the index */
    DECOMPRESSED_HEADER_BYTES = 4 /* skipped at the start of the unpacked data */
};

#define SPRITE_COMPRESSED 0x80000000u /* top bit of a sprite table pointer */
#define CACHE_AREA_END    A_dword_2033000

/* The decompressed-sprite cache; layout as this function uses it. */
typedef struct {
    u8 count; /* number of slots in use */
    u8 pad_01[3];
    u16 ids[CACHE_SLOTS];  /* sprite id held by each slot */
    u32 data[CACHE_SLOTS]; /* address of each slot's decompressed data */
    u32 nextFree;          /* next free byte of the decompression area */
} DecompSpriteCache;

/* Turn a list entry's index into a sprite id: (category offset << 8) | sprite number. */
static u32 lookup_sprite_id(u32 index) {
    ArmPositionValues sprite = lookup_arm_position(index, 0);
    return (sprite.x << 8) | sprite.y;
}

static bool is_sprite_cached(const DecompSpriteCache *cache, u32 spriteId) {
    for (u32 slot = 0; slot < CACHE_SLOTS; slot++) {
        if (cache->ids[slot] == spriteId) {
            return true;
        }
    }
    return false;
}

/* Decompress every compressed sprite named in the list that is not cached yet.
 * Returns false if the decompression area or the cache slots run out. */
bool decompress_listed_sprites(const SpriteListEntry *list) {
    DecompSpriteCache *cache = (DecompSpriteCache *)byte_200DCA0;
    u32 dest = cache->nextFree;

    for (const SpriteListEntry *item = list;; item++) {
        u32 type = item->type & LIST_TYPE_MASK;
        if (type == LIST_TYPE_END) {
            return true;
        }
        if (type == LIST_TYPE_EMPTY) {
            continue;
        }

        /* 9-bit index: the low byte plus the low bit of the high byte */
        u32 index = item->indexLow;
        index += (item->indexHigh & LIST_INDEX_HIGH_BIT) << 8;

        u32 spriteId = lookup_sprite_id(index);
        if (is_sprite_cached(cache, spriteId)) {
            continue;
        }

        const u8 *const *categoryTable =
            (const u8 *const *)SpritePointersList[(spriteId >> 8) / sizeof(*SpritePointersList)];
        const u8 *spritePtr = categoryTable[spriteId & 0xFF];
        if (((uintptr_t)spritePtr & SPRITE_COMPRESSED) == 0) {
            continue;
        }

        const u32 *src = (const u32 *)(spritePtr - SPRITE_COMPRESSED);
        u32 size = *src >> 8; /* size from the LZ77 header */
        if ((s32)(dest + size) >= (s32)CACHE_AREA_END) {
            return false;
        }

        if (cache->count >= CACHE_SLOTS) {
            return false;
        }

        /* claim a slot, then decompress into it */
        u32 slot = cache->count;
        cache->ids[slot] = spriteId;
        cache->data[slot] = dest + DECOMPRESSED_HEADER_BYTES;
        cache->count = slot + 1;
        bios_lz77_unpack(src, dest);

        dest += size;
        cache->nextFree = dest;
    }
}

/* decompSprites_80029A8(r0 = sprite list) -> r0 = 1 if the whole list fit, else 0 */
Next decompSprites_80029A8(void) {
    R0 = decompress_listed_sprites(G(SpriteListEntry, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_decompress ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum {
    MAX_LOADED_SPRITES = 12,
    SPRITE_DATA_PREFIX_SIZE = 4 /* recorded sprite data starts after this prefix */
};
#define SPRITE_COMPRESSED_FLAG 0x80000000u
#define SPRITE_BUFFER_NEXT     dword_200DCEC /* next free address in the decompression buffer */
#define SPRITE_BUFFER_END      A_dword_2033000

/* The table of decompressed sprites, layout as this function uses it. */
typedef struct {
    u8 Count;
    u8 pad_01[3];
    u16 Keys[MAX_LOADED_SPRITES];      /* sprite key of each entry */
    u32 DataAddrs[MAX_LOADED_SPRITES]; /* address of each entry's sprite data */
} LoadedSpriteTable;

/* If the sprite is stored compressed, unpack it into the sprite buffer and
 * record it in the loaded-sprite table.
 * category is the byte offset of the sprite list in SpritePointersList, and
 * index is the sprite within that list.
 * Returns false if the sprite is not compressed, does not fit in the buffer,
 * or the table is full. */
bool decompress_sprite(u32 category, u32 index) {
    u32 key = (category << 8) | index;
    u32 dest = SPRITE_BUFFER_NEXT;

    const u32 *marked = packed_sprite_lists[(key >> 8) / sizeof(u32)][key & 0xFF];
    if (!((uintptr_t)marked & SPRITE_COMPRESSED_FLAG)) {
        return false;
    }

    const u32 *src = (const u32 *)((const u8 *)marked - SPRITE_COMPRESSED_FLAG);
    u32 size = *src >> 8; /* unpacked size, from the LZ77 header */
    if ((s32)(dest + size) >= (s32)SPRITE_BUFFER_END) {
        return false;
    }

    LoadedSpriteTable *table = (LoadedSpriteTable *)byte_200DCA0;
    u32 count = table->Count;
    if (count >= MAX_LOADED_SPRITES) {
        return false;
    }

    table->Keys[count] = key;
    table->DataAddrs[count] = dest + SPRITE_DATA_PREFIX_SIZE;
    table->Count = count + 1;

    bios_lz77_unpack(src, dest);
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
 * The queue at byte_200DCA0 holds a count, 16-bit entries and one 32-bit slot per entry;
 * the running total that follows it is dword_200DCEC. */
enum { SPRITE_QUEUE_CAPACITY = 12, SPRITE_QUEUE_EMPTY_ENTRY = 0x7FFF };

#define SPRITE_RELEASE_FLAG 0x80000000u /* set in a sprite bank word: release this entry */

/* layout as this function uses it */
typedef struct {
    u8 Count;
    u8 pad_01[3];
    u16 Entries[SPRITE_QUEUE_CAPACITY];
    u32 Slots[SPRITE_QUEUE_CAPACITY];
} SpriteQueue;

SpriteQueuePopResult pop_sprite_queue_entry(u32 entry_value, u32 record_address) {
    SpriteQueuePopResult res;
    SpriteQueue *queue = (SpriteQueue *)byte_200DCA0;
    u32 count = queue->Count;
    const u32 *const *bank;
    const u32 *marked, *record;
    u32 top, entry, value, delta;

    res.entry_value = entry_value;
    res.record_address = record_address;
    res.count_or_bank = count;

    if (count == 0) { /* empty queue: nothing to pop */
        return res;
    }

    /* Look at the newest entry: its high byte is the byte offset of a sprite bank in the
     * pointer list, its low byte a word index into that bank. */
    top = count - 1;
    entry = queue->Entries[top];
    bank = packed_sprite_lists[(entry >> 8) / sizeof(u32)];
    marked = bank[entry & 0xFF];
    value = (uintptr_t)marked;
    res.entry_value = value;
    res.count_or_bank = (uintptr_t)bank;
    if ((s32)value >= 0) { /* not marked for release: leave the queue alone */
        return res;
    }

    /* Marked entry: the other bits point at a record whose top 24 bits are
     * taken off the running total. The entry is then removed from the queue. */
    record = (const u32 *)((const u8 *)marked - SPRITE_RELEASE_FLAG);
    delta = *record >> 8;
    dword_200DCEC -= delta;
    queue->Count = top;
    queue->Entries[top] = SPRITE_QUEUE_EMPTY_ENTRY;
    queue->Slots[top] = -1;

    res.entry_value = delta;
    res.count_or_bank = top;
    res.record_address = (uintptr_t)record;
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
void sprite_clear_slot(BattleObject *slot_base);

/* sprite_decompressTemp (08002B30, bn6f sprite.s:821).
 * Clears the temporary sprite slot, then looks for the sprite key (category << 8) | index
 * in the slot's key list. If the key is not listed and its LZ77 data fits below the
 * buffer limit, the data is unpacked to the free pointer and the key is recorded.
 * Returns 1 if the sprite was unpacked, 0 otherwise. */

enum {
    SLOT_MAX_ENTRIES = 12,
    SPRITE_DATA_HEADER_BYTES = 4,       /* the recorded destination skips these */
    SLOT_BUFFER_LIMIT = A_dword_2033000 /* unpacked data must end below this address */
};

/* Set in a sprite pointer whose data is LZ77-compressed. */
#define SPRITE_COMPRESSED_BIT 0x80000000u

/* The temporary sprite slot, layout as this function uses it. */
typedef struct {
    u8 count;
    u8 pad_01[3];
    u16 keys[SLOT_MAX_ENTRIES];
    u32 destinations[SLOT_MAX_ENTRIES]; /* address of each unpacked sprite */
} TempSpriteSlot;

/* Checks the slot's key list and, for a new key, unpacks its data. */
static u32 decompress_new_sprite(u32 key, TempSpriteSlot *slot) {
    u32 free_ptr = dword_200DCEC;
    u32 i;

    /* Key already listed in this slot: nothing to do. */
    for (i = 0; i < SLOT_MAX_ENTRIES; i++) {
        if (key == slot->keys[i]) {
            return 0;
        }
    }

    /* The category is a byte offset into the list of sprite pointer tables. Bit 31 of a sprite's pointer says that
     * its data is compressed. */
    const u8 *const *table = (const u8 *const *)SpritePointersList[(key >> 8) / sizeof(*SpritePointersList)];
    const u8 *sprite_pointer = table[key & 0xFF];
    if (((uintptr_t)sprite_pointer & SPRITE_COMPRESSED_BIT) == 0) {
        return 0;
    }
    const u32 *compressed = (const u32 *)(sprite_pointer - SPRITE_COMPRESSED_BIT);

    /* The unpacked size is in the LZ77 header. */
    u32 size = *compressed >> 8;
    u32 new_free = free_ptr + size;
    if ((s32)new_free >= SLOT_BUFFER_LIMIT) {
        return 0;
    }

    /* The slot must have room for one more entry. */
    u32 count = slot->count;
    if (count >= SLOT_MAX_ENTRIES) {
        return 0;
    }

    /* Record the key and destination, then unpack. The slot count is not changed here. */
    slot->keys[count] = key;
    slot->destinations[count] = free_ptr + SPRITE_DATA_HEADER_BYTES;
    bios_lz77_unpack(compressed, free_ptr);

    return 1;
}

u32 sprite_decompress_temp(u32 category, u32 index) {
    u32 key = (category << 8) | index;

    sprite_clear_slot((BattleObject *)byte_200DCA0);

    return decompress_new_sprite(key, (TempSpriteSlot *)byte_200DCA0);
}

/* sprite_decompressTemp(r0 = category, r1 = index) -> r0 = success */
Next sprite_decompressTemp(void) {
    R0 = sprite_decompress_temp(R0, R1);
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

    if ((sprite->OamModeFlags & SPRITE_SCALE_FLAGS_MASK) == 0) {
        return (ScaleParameters){sprite_offset, raw_x, raw_y};
    }

    u32 affine_index = (sprite->OamFlipAffine & SPRITE_AFFINE_INDEX_MASK) >> 1;
    AffineSetup setup = set_affine_entries(affine_tag, raw_x, affine_index, raw_y);
    return (ScaleParameters){setup.scale_y, A_math_sinTable, setup.table_index};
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
static const u32 SPRITE_OBJ_WINDOW_MODE_MASK = 0xC; /* bits 2-3: object-window mode field */
static const u32 SPRITE_OBJ_WINDOW_MODE = 0x8;      /* object-window mode value */
static const u32 OBJ_WINDOW_MODE_RESULT = 0x8;      /* fixed value returned to the caller */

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
    RETURN_TO_CALLER();
}

/* ── sprite_disableObjWindowMode ── */
/* Clears the object-window bits (0x0C) in an object's sprite flags.
 * The sprite data sits at the object base plus the high nibble of its
 * type/sprite-offset byte. Returns the sprite address and the new flag
 * value. */
enum { SPRITE_OFFSET_MASK = 0xF0, SPRITE_OBJ_WINDOW_MASK = 0x0C };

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

    SpriteFlagsResult result = {(uintptr_t)sprite, flags};
    return result;
}

Next sprite_disableObjWindowMode(void) {
    SpriteFlagsResult result = disable_obj_window_mode(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setAlpha_8002c7a ── */
SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, ObjectHeader *objectBase);

/* Sprite alpha mode 4 (sprite flag bits 2-3): alpha blending. */
#define SPRITE_ALPHA_MODE_BLEND 4

/* Switch the object's sprite to alpha blending at the given alpha level.
 * sprite_set_alpha sets the sprite's mode bits and writes the toolkit's blend block. */
SpriteAlphaResult_sprite_setAlpha blend_sprite_alpha(u32 alpha_level, ObjectHeader *object) {
    return sprite_set_alpha(alpha_level, SPRITE_ALPHA_MODE_BLEND, object);
}

/* The same, for callers that need no result. */
void set_sprite_alpha_blend(u32 alpha_level, ObjectHeader *object) {
    blend_sprite_alpha(alpha_level, object);
}

/* sprite_setAlpha_8002c7a(r0 = alpha level, r5 = object)
 * The result registers and flags are the ones sprite_setAlpha leaves behind. */
Next sprite_setAlpha_8002c7a(void) {
    SpriteAlphaResult_sprite_setAlpha res = blend_sprite_alpha(R0, G(ObjectHeader, R5));
    R1 = res.firstTargets;
    R2 = res.blendControl;
    R3 = res.blendBlock;
    SET_FLAGS_CMP(0, res.alphaMinus16);
    RETURN_TO_CALLER();
}

/* ── sprite_setAlpha ── */

enum {
    SPRITE_BLEND_FLAGS_MASK = 0x0C,  /* sprite flag bits replaced by the caller's bits */
    BLEND_FIRST_TARGETS_MASK = 0x3F, /* first blend targets, without the effect mode bits */
    BLEND_ALL_SECOND_TARGETS = 0x3F, /* every layer is a second blend target */
    BLEND_COEFFICIENT_MAX = 16       /* the two blend coefficients add up to this */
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
    SpriteAlphaResult_sprite_setAlpha res = {BLEND_ALL_SECOND_TARGETS, firstTargets, 0, (uintptr_t)blend,
                                             alpha - BLEND_COEFFICIENT_MAX};
    return res;
}

Next sprite_setAlpha(void) {
    SpriteAlphaResult_sprite_setAlpha res = sprite_set_alpha(R0, R2, G(ObjectHeader, R5));
    R1 = res.firstTargets;
    R2 = res.blendControl;
    R3 = res.blendBlock;
    SET_FLAGS_CMP(0, res.alphaMinus16);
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
    SpriteModeRecord *sprite = (SpriteModeRecord *)((u8 *)obj + (obj->SpriteOffset & SPRITE_RECORD_OFFSET_MASK));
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
void project_and_cull_sprite(const void *position, void *object);

/* The long call into sprite_projectAndCull, which runs from IWRAM. */
void place_object_sprite(const void *position, void *object) {
    project_and_cull_sprite(position, object);
}

/* sprite_projectAndCullLongcall(r0 = position, r5 = object) */
Next sprite_projectAndCullLongcall(void) {
    place_object_sprite(G(void, R0), G(void, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_makeScalable ── */
ActorSlotResult assign_actor_slot(ObjectSprite *sprite, u32 entry_word);

#define SCALABLE_OFFSET_MASK 0xFFFFFFF0u /* the low bits of the sprite offset are not part of it */

/* Give the object's sprite a battle actor slot, which lets it be scaled. entry_word comes
 * back if the sprite already has a slot. */
ActorSlotResult sprite_make_scalable(ObjectHeader *object, u32 entry_word) {
    u32 sprite_offset = object->SpriteOffset & SCALABLE_OFFSET_MASK;
    return assign_actor_slot((ObjectSprite *)((u8 *)object + sprite_offset), entry_word);
}

/* sprite_makeScalable(r5 = object) -> r0 = 1 if a slot was assigned, r1, r2, r3 = sprite offset */
Next sprite_makeScalable(void) {
    R3 = G(ObjectHeader, R5)->SpriteOffset & SCALABLE_OFFSET_MASK;
    ActorSlotResult slot = sprite_make_scalable(G(ObjectHeader, R5), R2);
    R0 = slot.assigned, R1 = slot.second_left, R2 = slot.third_left;
    RETURN_TO_CALLER();
}

/* ── battle_assignActorSlotToSprite ── */
/* register form: generated wrapper: battle_allocateActorIndex_802FE48 has no typed C interface yet */

enum {
    SPRITE_ACTOR_SLOT_ASSIGNED = 3, /* SpriteFlags bits set while the sprite holds a slot */
    SPRITE_ACTOR_SLOT_MASK = 0x3E,  /* SpriteFlags3 bits 1-5: the slot index */
    NO_ACTOR_SLOT = 0xFF
};

ActorIndexResult allocate_actor_index(void);

/* Give the sprite a battle actor slot, unless it already has one or none is free. ENTRY_WORD comes back in third_left
 * if the sprite already has one. */
ActorSlotResult assign_actor_slot(ObjectSprite *sprite, u32 entry_word) {
    if ((sprite->OamModeFlags & SPRITE_ACTOR_SLOT_ASSIGNED) != 0) {
        return (ActorSlotResult){0, SPRITE_ACTOR_SLOT_ASSIGNED, entry_word};
    }
    ActorIndexResult claimed = allocate_actor_index();
    if (claimed.slot == NO_ACTOR_SLOT) {
        return (ActorSlotResult){0, claimed.bitmap, claimed.bit};
    }
    sprite->OamModeFlags |= SPRITE_ACTOR_SLOT_ASSIGNED;
    sprite->OamFlipAffine = (sprite->OamFlipAffine & ~SPRITE_ACTOR_SLOT_MASK) | (claimed.slot << 1);
    return (ActorSlotResult){1, SPRITE_ACTOR_SLOT_MASK, sprite->OamModeFlags};
}

/* battle_assignActorSlotToSprite(r5 = sprite) -> r0 = 1 if a slot was assigned */
Next battle_assignActorSlotToSprite(void) {
    ActorSlotResult result = assign_actor_slot(G(ObjectSprite, R5), R2);
    R0 = result.assigned;
    R1 = result.second_left;
    R2 = result.third_left;
    SET_FLAGS_NZ(result.assigned);
    RETURN_TO_CALLER();
}

/* Entry after the push: the jumping function already saved r5 and lr. */
Next loc_8002D22(void) {
    ActorSlotResult result = assign_actor_slot(G(ObjectSprite, R5), R2);
    R0 = result.assigned;
    R1 = result.second_left;
    R2 = result.third_left;
    SET_FLAGS_NZ(result.assigned);
    RETURN_POP_FRAME(1u << 5);
}

/* ── sprite_makeUnscalable ── */
/* Sprite scale mode lives in the low two bits of SpriteFlags. */
#define SPRITE_SCALE_MODE_MASK 0x03u
/* Bits 1..5 of SpriteFlags3 hold the flag-word bit index of that mode. */
#define SPRITE_SCALE_INDEX_MASK 0x3Eu
/* ADDS operands that give the N/Z/C flags wanted (see add_operands_for_nzc). */
#define ADD_ALL_ONES          0xFFFFFFFFu
#define ADD_SIGN_BIT          0x80000000u
#define ADD_NEG_CARRY_OPERAND 0xC0000000u
#define ADD_TWO               2u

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
        out.flag_word = pass_through;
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
    out.flag_word = cleared.flag_word_after;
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
    R2 = res.flag_word;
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
#define SPRITE_PALETTE_MASK  0xF0u /* palette bank bits of the sprite's palette/priority field */
#define SPRITE_PALETTE_WHITE 0xF0u /* palette bank 0xF: the all-white flash palette */

/* Shared body of sprite_setFinalPalette: find this object's sprite block,
 * replace the palette bank of its palette/priority field with palette_bits,
 * and store it back. */
FinalPaletteResult set_final_palette_sprite_setFinalPalette(ObjectHeader *object, u32 palette_bits) {
    FinalPaletteResult res;
    res.sprite_base = object_sprite_offset(object);
    res.sprite = object_sprite(object);

    u32 attr = res.sprite->OamPalettePriority;
    attr = (attr & ~SPRITE_PALETTE_MASK) | palette_bits;
    res.sprite->OamPalettePriority = attr;

    res.attr = attr;
    res.palette = palette_bits;
    res.mask = SPRITE_PALETTE_MASK;
    return res;
}

/* sprite_forceWhitePalette head: force the sprite to the white palette, then the shared body. */
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object) {
    return set_final_palette_sprite_setFinalPalette(object, SPRITE_PALETTE_WHITE);
}

/* sprite_forceWhitePalette(r5 = object) -> r0, r1, r2, r3, nz, c, v */
Next sprite_forceWhitePalette(void) {
    FinalPaletteResult res = force_white_palette_sprite_forceWhitePalette(G(ObjectHeader, R5));
    R0 = res.attr;
    R1 = res.palette;
    R2 = res.mask;
    R3 = (u32)(uintptr_t)res.sprite;
    SET_FLAGS_ADD(res.sprite_base, R5);
    RETURN_TO_CALLER();
}

/* sprite_setFinalPalette(r5 = object, r1 = palette bits) -> r0, r1, r2, r3, nz, c, v */
Next sprite_setFinalPalette(void) {
    FinalPaletteResult res = set_final_palette_sprite_setFinalPalette(G(ObjectHeader, R5), R1);
    R0 = res.attr;
    R1 = res.palette;
    R2 = res.mask;
    R3 = (u32)(uintptr_t)res.sprite;
    SET_FLAGS_ADD(res.sprite_base, R5);
    SET_FLAGS_NZ(R0);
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
/* Clear the high nibble of a sprite's final-palette byte. The sprite is located at header +
 * (type_nibble << 4); its OAM attribute byte is masked to the low nibble only. */

#define SPRITE_PALETTE_LOW_NIBBLE_MASK 0x0F /* keeps the palette index, drops the high nibble */

SpritePaletteInfo clear_final_palette(ObjectHeader *header) {
    u8 shifted = object_sprite_offset(header);
    ObjectSprite *sprite = object_sprite(header);

    u8 masked = sprite->OamPalettePriority & SPRITE_PALETTE_LOW_NIBBLE_MASK;
    sprite->OamPalettePriority = masked;

    return (SpritePaletteInfo){.masked = masked, .shifted = shifted};
}

Next sprite_clearFinalPalette(void) {
    SpritePaletteInfo info = clear_final_palette(G(ObjectHeader, R5));
    R3 = R5 + info.shifted;          /* guest address of the sprite */
    SET_FLAGS_ADD(info.shifted, R5); /* C, V from the header + offset addition */
    RETURN_TO_CALLER();
}

/* ── sprite_getFrameParameters ── */
/* Result of sprite_getFrameParameters: the attribute byte (cleared of the
 * animation-end bits, 0x80 and 0x40, while the frame has time left), the animation index, the sprite
 * block pointer, and the frame duration that the original's CMP tested. */

/* Bits cleared from the attribute byte when the frame duration is non-zero. The callers of battle objects test 0x80
 * as the end of the animation. */
#define FRAME_ATTR_CLEAR_MASK 0xC0u

/* Locate an object's sprite block (stored in the high nibble of its type byte,
 * in 16-byte units from the object) and read its frame parameters. */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters p;

    p.sprite = object_sprite(object);

    p.attr_flags = p.sprite->FrameFlags;
    p.anim_frame_duration = p.sprite->AnimFrameTimer;

    /* A frame with a duration keeps only the attribute bits outside the mask. */
    if (p.anim_frame_duration != 0) {
        p.attr_flags &= ~FRAME_ATTR_CLEAR_MASK;
    }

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
enum { SUB_ENTRY_OFFSET_MASK = 0xF0, SUB_ENTRY_HIDDEN = 1 << 3 };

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
    SET_FLAGS_NZ(result.hidden);
    RETURN_TO_CALLER();
}

/* ── sprite_setPriority_8002E14 ── */

#define OAM_PRIORITY_MASK  0xC
#define OAM_PRIORITY_SHIFT 2

/* Set the OAM priority of the sprite belonging to an object.
 * The priority is not range-checked. */
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object) {
    SpritePriorityResult result;
    ObjectSprite *sprite = object_sprite(object);

    result.sprite = (uintptr_t)sprite;
    result.priorityMask = OAM_PRIORITY_MASK;
    result.attributes = sprite->OamPalettePriority & ~result.priorityMask;
    result.attributes |= priority << OAM_PRIORITY_SHIFT;
    sprite->OamPalettePriority = result.attributes;
    return result;
}

Next sprite_setPriority_8002E14(void) {
    SpritePriorityResult result = set_sprite_priority_sprite_setPriority_8002E14(R0, G(ObjectHeader, R5));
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
    RECORD_FIELD_MASK = 0x0C,                     /* bits 2-3 of the record's byte */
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
    SPRITE_FLAGS2_SHADOW_BIT = 1,    /* bit 0: draw the shadow */
    SPRITE_FLAGS2_NO_SHADOW_BIT = 4, /* bit 2: no-shadow flag */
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
    R3 = (u32)res.sprite;
    RETURN_TO_CALLER();
}

/* ── sprite_getIndirectWordShr5_8002E68 ── */
enum {
    SPRITE_OFFSET_HIGH_NIBBLE = 0xF0 /* part of SpriteOffset that locates the sprite data in the object */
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
    SpriteDataRecord *sprite = (SpriteDataRecord *)((u8 *)object + (object->SpriteOffset & SPRITE_OFFSET_HIGH_NIBBLE));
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
    if (entry->unk_00 == 0) {
        return out;
    }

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
    SPRITE_OFFSET_MASK_sub_8002EBE = 0xF0, /* the high nibble of SpriteOffset locates the sprite block */
    SPRITE_FLAG_UNKNOWN = 0x02             /* sprite flag cleared here; meaning not shown by this code */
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
    u32 sprite_offset = (type_and_offset >> 4) << 4; /* clear the low nibble */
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
#define MOSAIC_OBJ_MASK    0xFF00 /* OBJ half of the mosaic size value */

ClearMosaicResult clear_sprite_mosaic(ObjectHeader *header, u32 object_address);

/* Turn the object's sprite mosaic off. */
static MosaicRegs clear_mosaic(u32 spriteFlag, ObjectHeader *object) {
    ClearMosaicResult cleared = clear_sprite_mosaic(object, (uintptr_t)object);

    MosaicRegs out = {cleared.mosaic_bit, cleared.flags, spriteFlag, cleared.sprite_address};
    return out;
}

/* Turn on mosaic for an object's sprite and set the OBJ mosaic size.
 * A zero size or zero flag turns the sprite's mosaic off instead. */
MosaicRegs apply_mosaic(u32 size, u32 spriteFlag, ObjectHeader *object) {
    if (spriteFlag == 0 || size == 0) {
        return clear_mosaic(spriteFlag, object);
    }

    ObjectSprite *sprite = object_sprite(object);
    sprite->OamModeFlags |= spriteFlag;

    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    u32 objSize = size << 8;
    u32 mosaic = (renderInfo->MosaicSize & ~MOSAIC_OBJ_MASK) | objSize;
    renderInfo->MosaicSize = mosaic;

    MosaicRegs out = {objSize, mosaic, MOSAIC_OBJ_MASK, (uintptr_t)renderInfo};
    return out;
}

/* Set an object's mosaic from separate horizontal and vertical sizes. */
MosaicRegs set_mosaic_size(u32 sizeX, u32 sizeY, ObjectHeader *object) {
    u32 shiftedY = sizeY << 4;
    return apply_mosaic(sizeX | shiftedY, SPRITE_FLAG_MOSAIC, object);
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

/* loc_8002F02(r0 = packed size, r2 = sprite flag, r5 = object) -> r0-r3 */
Next loc_8002F02(void) {
    MosaicRegs out = apply_mosaic(R0, R2, G(ObjectHeader, R5));
    R0 = out.obj_size;
    R1 = out.mosaic;
    R2 = out.size_mask;
    R3 = out.render_info_address;
    RETURN_TO_CALLER();
}

/* ── sprite_clearMosaic ── */
/* Clears the mosaic bit of a sprite sub-object. The sprite sub-object sits at
 * the object address plus the offset in the header's TypeAndSpriteOffset byte. */
#define SPRITE_MOSAIC_BIT 0x10

ClearMosaicResult clear_sprite_mosaic(ObjectHeader *header, u32 object_address) {
    ClearMosaicResult result;
    u32 sprite_address = object_address + object_sprite_offset(header);
    ObjectSprite *sprite = object_sprite(header);
    u8 flags = sprite->OamModeFlags & ~SPRITE_MOSAIC_BIT;

    sprite->OamModeFlags = flags;

    result.mosaic_bit = SPRITE_MOSAIC_BIT;
    result.flags = flags;
    result.sprite_address = sprite_address;
    return result;
}

/* sprite_clearMosaic(object) -> mosaic bit, sprite flags, sprite address */
Next sprite_clearMosaic(void) {
    ClearMosaicResult result = clear_sprite_mosaic(G(ObjectHeader, R5), R5);
    R3 = result.sprite_address;
    RETURN_TO_CALLER();
}

/* ── obj_getSpriteFlag10AndRenderInfoHigh_8002F3E ── */
/* Results of obj_getSpriteFlag10AndRenderInfoHigh_8002F3E. */

/* Bit 0x10 of the sprite's SpriteFlags byte. */
enum { SPRITE_FLAG10_MASK = 0x10 };

/* Finds the sprite that belongs to this object (its sprite offset is stored
 * in the high nibble of the header byte), reads its flag 0x10, and returns
 * the high byte of the toolkit's render info mosaic size. */
SpriteFlagMosaic read_sprite_flag10_and_mosaic_high(ObjectHeader *object) {
    SpriteFlagMosaic result;

    /* The sprite block is found through the header's sprite offset. */
    ObjectSprite *sprite = object_sprite(object);
    result.sprite_flag10 = sprite->OamModeFlags & SPRITE_FLAG10_MASK;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u16 mosaic_size = render_info->MosaicSize;
    result.mosaic_high = (mosaic_size >> 8) & 0xFF;

    return result;
}

/* obj_getSpriteFlag10AndRenderInfoHigh_8002F3E(r0 = object, r10 = toolkit) -> r0, r2 */
Next obj_getSpriteFlag10AndRenderInfoHigh_8002F3E(void) {
    SpriteFlagMosaic result = read_sprite_flag10_and_mosaic_high(G(ObjectHeader, R0));
    R0 = result.mosaic_high;
    R2 = result.sprite_flag10;
    RETURN_TO_CALLER();
}

/* ── sprite_setFlip ── */
/* Bits 4-5 of SpriteFlags3 and CurFrame hold the sprite's flip state. */
#define SPRITE_FLIP_BITS 0x30

/* CurFrame is a halfword; its high byte belongs to another field and is kept as it is. */
#define CUR_FRAME_HIGH_BYTE_MASK 0xFF00

/* Set the flip state of an object's sprite.
 * flipMode is shifted into bits 4-5: bit 0 and bit 1 select the two flips. */
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object) {
    SpriteFlipResult result;
    ObjectHeader *header = (ObjectHeader *)object;

    /* The high nibble of SpriteOffset gives where the sprite data sits within the object. */
    u32 offset = object_sprite_offset(header);
    u32 sprite = offset + object;
    ObjectSprite *sprite_block = object_sprite(header);

    u32 flags = sprite_block->OamFlipAffine;
    flags = (flags & ~SPRITE_FLIP_BITS) | (flipMode << 4);
    sprite_block->OamFlipAffine = flags;

    /* Mirror the new flip bits into the current frame byte (low byte of CurFrame). */
    u32 flip = flags & SPRITE_FLIP_BITS;
    u16 frame_word = sprite_block->CurFrame;
    u32 frame = ((frame_word & 0xFF) & ~SPRITE_FLIP_BITS) | flip;
    sprite_block->CurFrame = (frame_word & CUR_FRAME_HIGH_BYTE_MASK) | frame;

    result.frame = frame;
    result.flip = flip;
    result.sprite = sprite;
    result.carry = ((flipMode >> 28) & 1) != 0;
    result.overflow = ((~(offset ^ object) & (offset ^ sprite)) >> 31) != 0;
    return result;
}

/* sprite_setFlip(r0 = flip mode, r5 = object) -> r0, r1, r2, r3, nz, c, v */
Next sprite_setFlip(void) {
    SpriteFlipResult r = set_sprite_flip_sprite_setFlip(R0, R5);
    R0 = SPRITE_FLIP_BITS;
    R2 = r.flip;
    R3 = r.sprite;
    SET_FLAGS_NZ(R1 = r.frame);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── sprite_getFlip ── */
enum { SPRITE_FRAME_FLIP_MASK = 0x30, SPRITE_FRAME_FLIP_SHIFT = 4 };

/* Return the horizontal and vertical flip bits of the current sprite frame. */
u32 get_sprite_flip_bits(BattleObject *object_addr) {
    ObjectHeader *object = (ObjectHeader *)(uintptr_t)object_addr;
    ObjectSprite *sprite = object_sprite(object);
    u8 frame = *&sprite->CurFrame;
    return (frame & SPRITE_FRAME_FLIP_MASK) >> SPRITE_FRAME_FLIP_SHIFT;
}

/* sprite_getFlip(r0 = object) -> r0 */
Next sprite_getFlip(void) {
    R0 = get_sprite_flip_bits(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── sprite_noShadow ── */
/* sprite_noShadow: set the sprite's shadow-off bit and clear bit 0 of SpriteFlags2.
 * The sprite block is found from the high nibble of the object's SpriteOffset
 * (times 16), added to the object pointer. */

#define SPRITE_FLAG2_NO_SHADOW 4 /* SpriteFlags2 bit 2: shadow off */

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object) {
    SpriteNoShadowResult result;

    result.spriteBlockOffset = object_sprite_offset(object);
    result.sprite = object_sprite(object);

    result.flags = (result.sprite->SpriteFlags2 | SPRITE_FLAG2_NO_SHADOW) & ~1u;
    result.sprite->SpriteFlags2 = result.flags;

    result.resultFlag = 1;
    return result;
}

/* sprite_noShadow(r5 = object) -> r0 (new flags), r1 (1), r3 (sprite pointer). */
Next sprite_noShadow(void) {
    SpriteNoShadowResult res = set_sprite_no_shadow(G(ObjectHeader, R5));
    R3 = (u32)res.sprite; /* guest address of the sprite block */
    R0 = res.flags;
    R1 = res.resultFlag;
    RETURN_TO_CALLER();
}

/* ── sprite_setUnk0x2c ── */
/* Where a sprite slot was found: the object's sprite block address, and the
 * aligned sprite-block offset it was built from (the add's first operand). */

/* Find the object's sprite block, store the script parameter in it, and
 * return the block's address together with the offset it was built from. */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param) {
    u32 sprite_offset = object_sprite_offset(header);
    u32 sprite_addr = (u32)header + sprite_offset;
    object_sprite(header)->ScriptParam = script_param;
    return (SpriteSlot){sprite_addr, sprite_offset};
}

/* sprite_setUnk0x2c(r0 = script param, r5 = object) -> r3 */
Next sprite_setUnk0x2c(void) {
    SpriteSlot slot = store_script_param(G(ObjectHeader, R5), R0);
    R3 = slot.sprite_addr;
    RETURN_TO_CALLER();
}

/* ── sprite_getUnk0x2c ── */
/* sprite_getUnk0x2c: 08002FB2-08002FBE THUMB, bn6f sprite.s:1683. Reads the script parameter of the
 * sprite that belongs to an object. The sprite sits at the object address plus the high nibble of the
 * header's type/sprite byte, scaled by 16. Returns the script parameter; C = carry out of (sprite
 * offset + object). */

SpriteScriptParam get_sprite_script_param(ObjectHeader *header) {
    u32 spriteOffset = object_sprite_offset(header);
    ObjectSprite *sprite = object_sprite(header);

    SpriteScriptParam result;
    result.scriptParam = sprite->ScriptParam;
    result.spriteOffset = spriteOffset;
    return result;
}

/* sprite_getUnk0x2c: inputs the object; outputs the script parameter, C flag */
Next sprite_getUnk0x2c(void) {
    SpriteScriptParam res = get_sprite_script_param(G(ObjectHeader, R5));
    R0 = res.scriptParam;
    RETURN_TO_CALLER();
}

/* ── sprite_setBitFromTopAt2C_8002FBE ── */
/* The object's sprite block starts at the offset given by the high nibble of
 * its SpriteOffset byte. */
#define SPRITE_BLOCK_OFFSET_MASK 0xF0
#define WORD_TOP_BIT             0x80000000u
#define WORD_BITS                32

/* Sets one bit in the 32-bit word at +0x2C of the object's sprite block.
 * Bit `shift` counts from the top: shift 0 sets bit 31, shift 31 sets bit 0,
 * and shifts of 32 or more leave the word unchanged. Only the low byte of
 * `shift` is used. */
static void set_bit_in_sub_object(ObjectHeader *obj, u32 shift) {
    Rec_set_bit_in_sub_object_sub *sprite =
        (Rec_set_bit_in_sub_object_sub *)((u8 *)obj + (obj->SpriteOffset & SPRITE_BLOCK_OFFSET_MASK));
    u32 shift_amount = shift & 0xFF;
    u32 bit = (shift_amount >= WORD_BITS) ? 0 : (WORD_TOP_BIT >> shift_amount);
    sprite->unk_2C |= bit;
}

/* sprite_setBitFromTopAt2C_8002FBE(r0 = bit index, r5 = object) */
Next sprite_setBitFromTopAt2C_8002FBE(void) {
    set_bit_in_sub_object(G(ObjectHeader, R5), R0);
    RETURN_TO_CALLER();
}

/* ── sprite_clearBitInWord2C_8002FD4 ── */
/* SPRITE_OFFSET_MASK_sub_8002FD4: the high nibble of the object's SpriteOffset byte is the
 * byte offset from the object to its sprite block.
 * SPRITE_FLAG_COUNT: number of bits in the sprite block's flag word.
 * FIRST_SPRITE_FLAG: flag number 0 is the top bit of that word. */
#define SPRITE_OFFSET_MASK_sub_8002FD4 0xF0
#define SPRITE_FLAG_COUNT              32
#define FIRST_SPRITE_FLAG              0x80000000u

/* Clear one flag in the sprite block of the object. The flag is selected by the
 * low byte of flag_index, counted from the top of the word. An index of 32 or
 * more gives an empty mask, so the word is written back unchanged. */
static void clear_sub_block_flag(ObjectHeader *obj, u32 flag_index) {
    Rec_clear_sub_block_flag_sub_block *sprite =
        (Rec_clear_sub_block_flag_sub_block *)((u8 *)obj + (obj->SpriteOffset & SPRITE_OFFSET_MASK_sub_8002FD4));
    u32 shift = flag_index & 0xFF;
    u32 mask = 0;

    if (shift < SPRITE_FLAG_COUNT) {
        mask = FIRST_SPRITE_FLAG >> shift;
    }

    sprite->unk_2C &= ~mask;
}

/* sprite_clearBitInWord2C_8002FD4(r0 = bit index, r5 = object) -> no results */
Next sprite_clearBitInWord2C_8002FD4(void) {
    clear_sub_block_flag(G(ObjectHeader, R5), R0);
    RETURN_TO_CALLER();
}

/* ── object_writeSubstructField30_8002FEC ── */
/* The high nibble of the object header's sprite offset byte is the byte offset
 * from the object to its sprite data, which is on a 16-byte boundary. */
#define SPRITE_OFFSET_MASK_object_writeSubstructField30_8002FEC 0xF0

/* Set the SpriteFlags4Ptr field of the object's sprite data. */
void object_write_substruct_field30(u32 sprite_flags4, ObjectHeader *object) {
    u32 sprite_offset = object->SpriteOffset & SPRITE_OFFSET_MASK_object_writeSubstructField30_8002FEC;
    ObjectSprite *sprite = (ObjectSprite *)((u8 *)object + sprite_offset);
    sprite->SpriteFlags4Ptr = sprite_flags4;
}

/* object_writeSubstructField30_8002FEC(r0 = value, r5 = object base); no results.
 * Flags and r3 are clobbered, but callers don't rely on them. */
Next object_writeSubstructField30_8002FEC(void) {
    object_write_substruct_field30(R0, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_clearWordAt34ByByte2HighNibble_8002FF8 ── */
enum {
    SPRITE_BLOCK_OFFSET_MASK_sub_8002FF8 =
        0xF0, /* high nibble of SpriteOffset: byte offset of the sprite block in the object */
};

/* Clears the 32-bit word at +0x34 of an object's sprite block. The block
 * starts at the 16-byte-aligned offset from the object base that is given
 * by the high nibble of the header's SpriteOffset byte. */
static void clear_sprite_subslot_field(ObjectHeader *object) {
    Rec_clear_sprite_subslot_field_subslot *sprite_block =
        (Rec_clear_sprite_subslot_field_subslot *)((u8 *)object +
                                                   (object->SpriteOffset & SPRITE_BLOCK_OFFSET_MASK_sub_8002FF8));
    sprite_block->unk_34 = 0;
}

/* sprite_clearWordAt34ByByte2HighNibble_8002FF8(r5 = object) -> nothing; clears the sprite block word, leaves r5 unchanged */
Next sprite_clearWordAt34ByByte2HighNibble_8002FF8(void) {
    clear_sprite_subslot_field(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setField0x3Bit5 ── */
/* sprite_setField0x3Bit5 (08003006): set bit 5 of SpriteFlags2 on the
 * sprite block that belongs to this object. */

#define SPRITE_FLAGS2_BIT5 (1 << 5)

SpriteFlagsResult_sprite_setField0x3Bit5 set_sprite_flags2_bit5(ObjectHeader *object) {
    SpriteFlagsResult_sprite_setField0x3Bit5 result;

    result.sprite = object_sprite(object);
    result.mask = SPRITE_FLAGS2_BIT5;
    result.flags = result.sprite->SpriteFlags2 | result.mask;
    result.sprite->SpriteFlags2 = result.flags;
    return result;
}

Next sprite_setField0x3Bit5(void) {
    SpriteFlagsResult_sprite_setField0x3Bit5 result = set_sprite_flags2_bit5(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_clearSlotFlag20_8003018 ── */
enum {
    SPRITE_FLAG_CLEARED_HERE = 0x20 /* bit of the sprite's flags byte that this function turns off */
};

/* Clears one bit of the flags byte (+3) in the object's sprite. The object is
 * viewed as an array of 16-byte records; the high nibble of its byte +2 is the
 * index of the record that holds the sprite. */
static void clear_subrecord_flag_20(Rec_clear_subrecord_flag_20_object *object) {
    u32 sprite_slot = object->unk_02 >> 4;

    object[sprite_slot].unk_03 &= ~SPRITE_FLAG_CLEARED_HERE;
}

/* sprite_clearSlotFlag20_8003018(r5 = object) -> no results */
Next sprite_clearSlotFlag20_8003018(void) {
    clear_subrecord_flag_20(G(Rec_clear_subrecord_flag_20_object, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setCurFrameBits0CAndFlags2Bit40_800302A ── */
enum {
    CUR_FRAME_FIELD_SHIFT = 2,
    CUR_FRAME_FIELD_MASK = 0x0C,         /* bits 2-3 of CurFrame's low byte */
    SPRITE_FLAGS2_FRAME_FIELD_SET = 0x40 /* set whenever that field is written */
};

/* Sets the 2-bit field (bits 2-3) of the object's sprite CurFrame from the low
 * bits of field, then flags this in SpriteFlags2. Only CurFrame's low byte is
 * read and written. */
static void set_object_sprite_state(u32 field, ObjectHeader *object) {
    ObjectSprite *sprite = object_sprite(object);
    u8 *cur_frame_low = (u8 *)&sprite->CurFrame;

    *cur_frame_low = (*cur_frame_low & ~CUR_FRAME_FIELD_MASK) | (field << CUR_FRAME_FIELD_SHIFT);
    sprite->SpriteFlags2 |= SPRITE_FLAGS2_FRAME_FIELD_SET;
}

/* sprite_setCurFrameBits0CAndFlags2Bit40_800302A(r0 = field, r5 = object) -> nothing (r0-r3 clobbered) */
Next sprite_setCurFrameBits0CAndFlags2Bit40_800302A(void) {
    set_object_sprite_state(R0, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setSubEntryPaletteBank_800304A ── */

#define SIGN_BIT_MASK      0x80000000u
#define SIGNED_MAX         0x7FFFFFFFu
#define ALL_BITS_SET       0xFFFFFFFFu
#define PALETTE_BANK_MASK  0x0F
#define PALETTE_BANK_SHIFT 4
#define BANK_CARRY_SHIFT   28

static void flag_operands_for(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry) {
        if (overflow) {
            *a = SIGN_BIT_MASK;
            *b = SIGN_BIT_MASK; /* C=1, V=1 */
        } else {
            *a = ALL_BITS_SET;
            *b = 1; /* C=1, V=0 */
        }
    } else {
        if (overflow) {
            *a = SIGNED_MAX;
            *b = 1; /* C=0, V=1 */
        } else {
            *a = 0;
            *b = 0; /* C=0, V=0 */
        }
    }
}

/* Set the palette bank nibble (high nibble of OamAttributes) of the object's sprite block
 * (object_sprite()). object_addr is the numeric address of object. */
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr) {
    PaletteBankResult res;
    u32 offset = object_sprite_offset(object);
    u32 sub_entry_addr = offset + object_addr;
    ObjectSprite *sprite = object_sprite(object);

    bool overflow = ((((offset ^ sub_entry_addr) & (object_addr ^ sub_entry_addr)) >> 31) & 1) != 0;

    /* Carry comes from the bank value shifted left by 4. */
    bool carry = ((bank >> BANK_CARRY_SHIFT) & 1) != 0;

    /* Replace the high nibble of the palette byte with the bank nibble. */
    u32 old_byte = sprite->OamPalettePriority;
    u32 new_byte = (old_byte & PALETTE_BANK_MASK) | ((bank & PALETTE_BANK_MASK) << PALETTE_BANK_SHIFT);
    sprite->OamPalettePriority = new_byte;

    res.offset_mask = OBJECT_SPRITE_OFFSET_MASK;
    res.sub_entry_addr = sub_entry_addr;
    flag_operands_for(carry, overflow, &res.flag_a, &res.flag_b);
    return res;
}

Next sprite_setSubEntryPaletteBank_800304A(void) {
    PaletteBankResult res =
        set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(R0, G(ObjectHeader, R5), R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setSubRecordFieldA_8003060 ── */
/* The high nibble of the header's sprite offset byte locates the object's
 * sprite block, in 16-byte steps from the start of the object. */
enum { SUB_RECORD_OFFSET_MASK = 0xF0 };

/* Stores value in the first of the extra bytes of the object's sprite block.
 * Returns the block's offset from the start of the object. */
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value) {
    u32 spriteOffset = obj->SpriteOffset & SUB_RECORD_OFFSET_MASK;
    ObjectSprite *sprite = (ObjectSprite *)((u8 *)obj + spriteOffset);
    *(u8 *)&sprite->SpriteExtraBytes = value; /* only the first byte is written */
    return spriteOffset;
}

/* sprite_setSubRecordFieldA_8003060(r0 = value, r5 = object) -> r3 = sprite block address */
Next sprite_setSubRecordFieldA_8003060(void) {
    u32 spriteOffset = set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(G(ObjectHeader, R5), (u8)R0);
    R3 = spriteOffset + R5;
    RETURN_TO_CALLER();
}

/* ── slotList_storeHalfwordAndClearField_800306C ── */
enum { SLOT_SELECTOR_MASK = 0xF0 };

/* The selector's high nibble gives the byte offset of the selected slot. */
static Rec_slot_store_halfword_and_clear_field_entry *slot_entry_base(Rec_slot_entry_base_slot *slot) {
    u8 offset = slot->unk_02 & SLOT_SELECTOR_MASK;
    return (Rec_slot_store_halfword_and_clear_field_entry *)((u8 *)slot + offset);
}

/* Store the selected slot's halfword and clear the wider field beyond it. */
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot) {
    Rec_slot_entry_base_slot *header = (Rec_slot_entry_base_slot *)(uintptr_t)slot;
    Rec_slot_store_halfword_and_clear_field_entry *entry = slot_entry_base(header);

    entry->unk_08 = value;
    entry->unk_24 = 0;
}

Next slotList_storeHalfwordAndClearField_800306C(void) {
    slot_store_halfword_and_clear_field(R0, G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setCoordinates ── */
/* sprite_setCoordinates: 0800307C-0800308A THUMB, bn6f sprite.s:1849 */

/* One 16-byte sub-entry of a sprite structure, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u16 X;
    u16 Y;
} SpriteSubBlock;

/* Store the X and Y coordinates into the sprite's selected sub-block. The high
 * nibble of the sprite offset byte is the number of that sub-block. */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite) {
    u32 index = sprite->SpriteOffset >> 4;
    SpriteSubBlock *block = &((SpriteSubBlock *)sprite)[index];

    block->X = x;
    block->Y = y;

    SpriteBlock result = {(uintptr_t)block, index * sizeof(SpriteSubBlock)};
    return result;
}

/* Set a sprite's coordinates; also hands back the sub-block's address. */
Next sprite_setCoordinates(void) {
    SpriteBlock block = set_sprite_coordinates(R0, R1, G(BattleObject, R5));
    R3 = block.block;
    SET_FLAGS_ADD(block.offset, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_addCoordinates ── */
/* sprite_addCoordinates: 0800308A-080030A8 THUMB, bn6f sprite.s:1860 */

/* Adds (dx, dy) to the X/Y position of the sprite block that obj selects.
 * The high nibble of the object's sprite offset byte picks one of the
 * 16-byte blocks counted from the start of the object.
 * Returns the new X position. */
u32 sprite_add_coordinates(u32 dx, u32 dy, BattleObject *obj) {
    Rec_sprite_add_coordinates_block *blocks = (Rec_sprite_add_coordinates_block *)obj;
    Rec_sprite_add_coordinates_block *block = &blocks[obj->SpriteOffset >> 4];

    /* positions are signed 16-bit */
    u32 new_x = dx + (s16)block->unk_0C;
    block->unk_0C = new_x;

    u32 new_y = dy + (s16)block->unk_0E;
    block->unk_0E = new_y;

    return new_x;
}

/* sprite_addCoordinates(r0 = dx, r1 = dy, r5 = sprite object) -> r0 = new X */
Next sprite_addCoordinates(void) {
    R0 = sprite_add_coordinates(R0, R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_getCoordinates ── */
/* sprite_getCoordinates: returns the sprite's X/Y (signed 16-bit) and the
 * position block it read them from. The blocks are counted from the start of
 * the sprite struct; the high nibble of its SpriteOffset byte selects one. */

SpriteCoords sprite_get_coordinates(BattleObject *sprite) {
    SpriteCoords coords;
    Rec_SpriteCoords_base *blocks = (Rec_SpriteCoords_base *)sprite;

    coords.base = &blocks[sprite->SpriteOffset >> 4];
    coords.x = coords.base->unk_0C;
    coords.y = coords.base->unk_0E;
    return coords;
}

Next sprite_getCoordinates(void) {
    SpriteCoords c = sprite_get_coordinates(G(BattleObject, R5));
    R0 = (u32)c.x;
    R1 = (u32)c.y;
    RETURN_TO_CALLER();
}

/* ── sprite_getShadowOffsetForFrame_80030BA ── */
/* Shadow offset record, layout as this function uses it: a list of these ends
 * with a record whose flag is SHADOW_LIST_END. */
typedef struct ShadowRecord {
    u8 flag;
    s8 x;
    s8 y;
    u8 pad_03[2];
} ShadowRecord;

enum { SHADOW_LIST_END = 0xFF };

/* Walk the shadow offset list of the sprite's current animation frame and return
 * the (X,Y) shadow offset of record target_frame, or (0,0) if the list ends first. */
struct ShadowOffset get_shadow_offset(ObjectHeader *sprite_object, u32 target_frame) {
    ObjectSprite *sprite_data = object_sprite(sprite_object);

    u8 *frame_data = sprite_data->AnimFrameDataPtr;
    u8 frame_index = *frame_data;

    /* The shadow data sits inside the animation resource and starts with a table of
     * per-frame list positions, relative to the table itself. */
    Rec_get_shadow_offset_subframe *subframe = sprite_data->AnimationSubFramePtr;
    u32 table_offset = subframe->unk_0C;
    const u8 *shadow_data = sprite_data->AnimationResourcePtr + table_offset;
    const u32 *list_offsets = (const u32 *)shadow_data;
    const ShadowRecord *record = (const ShadowRecord *)(shadow_data + list_offsets[frame_index]);

    for (u32 i = 0;; i++, record++) {
        if (record->flag == SHADOW_LIST_END) {
            return (struct ShadowOffset){0, 0};
        }
        if (i == target_frame) {
            return (struct ShadowOffset){record->x, record->y};
        }
    }
}

/* sprite_getShadowOffsetForFrame_80030BA(r0 = sprite object, r1 = frame index) -> r0, r1 */
Next sprite_getShadowOffsetForFrame_80030BA(void) {
    struct ShadowOffset res = get_shadow_offset(G(ObjectHeader, R0), R1);
    R0 = (u32)res.x;
    R1 = (u32)res.y;
    RETURN_TO_CALLER();
}
