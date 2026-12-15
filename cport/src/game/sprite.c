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
/* Sprite data for an object sits at an offset from the object, given by the
 * high nibble of its type byte, in 16-byte units. */
static u32 sprite_data_address(u32 object_addr) {
    ObjectHeader *object = G(ObjectHeader, object_addr);
    u32 typeAndSprite = object->TypeAndSpriteOffset;
    u32 spriteOffset = (typeAndSprite >> 4) << 4;
    return object_addr + spriteOffset;
}

/* register form: the loader at A__sprite_loadAnimationData+1 takes its object
 * pointer in r5 and is reached through a literal-pool address. The original pops
 * r4 and r5 after the call, so they are saved here and restored afterwards. */
static void call_animation_loader(u32 spriteData) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    R5 = spriteData;
    GUEST_CALL_ADDR(A__sprite_loadAnimationData + 1);
    R4 = savedR4;
    R5 = savedR5;
}

/* Load the animation data for an object, using the sprite data at its computed address. */
static void load_sprite_animation_data(u32 object) {
    call_animation_loader(sprite_data_address(object));
}

/* sprite_loadAnimationData(r5 = object) -> r0..r5, lr as left by the loader; r4 and r5 preserved */
Next sprite_loadAnimationData(void) {
    load_sprite_animation_data(R5);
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

/* ── sprite_chatbox_80026D6 ── */
/* Forwards to _sprite_update, entered through its Thumb address (+1). The original pushes
 * and pops r4/lr around the call; that saving is not reproduced here. */
/* register form: call through a code address (mov lr, pc; bx r4) */
static void call_sprite_update_thumb(void) {
    GUEST_CALL_ADDR(A__sprite_update + 1);
}

/* sprite_chatbox_80026D6: no inputs or outputs; returns to the caller after the forwarded call. */
Next sprite_chatbox_80026D6(void) {
    call_sprite_update_thumb();
    RETURN_TO_CALLER();
}

/* ── sprite_load ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_lookupValueForIdInTableAt_200DCA0_8002986_result;
/* register form: generated wrapper: lookupValueForIdInTableAt_200DCA0_8002986 has no typed C interface yet */
static inline call_lookupValueForIdInTableAt_200DCA0_8002986_result call_lookupValueForIdInTableAt_200DCA0_8002986(u32 r0) {
    R0 = r0;
    GUEST_CALL(lookupValueForIdInTableAt_200DCA0_8002986);
    return (call_lookupValueForIdInTableAt_200DCA0_8002986_result){ R0, R5 };
}

void init_sprite_fields(u32 resource_base, u32 sprite);
/* generated wrapper: sprite_initialize calls its typed function init_sprite_fields directly (C values, no guest registers) */
static inline void call_sprite_initialize(u32 resource_base, u32 sprite) {
    init_sprite_fields(resource_base, sprite);
}

#define SPRITE_LOAD_CLEARED_OBJECT_FLAG 0x08

/* Load a sprite into an object's sprite data.
 * category is a byte offset into SpritePointersList and index selects the sprite
 * within that category. flags2 is stored in the sprite's SpriteFlags2 and returned. */
static u32 load_object_sprite(u32 flags2, u32 category, u32 index, u32 object) {
    u32 objectFlags = LD8(object + oObjectHeader_Flags);
    ST8(object + oObjectHeader_Flags, objectFlags & ~SPRITE_LOAD_CLEARED_OBJECT_FLAG);

    /* The high nibble of this header byte is the offset of the sprite data in the object */
    u32 sprite = object + (LD8(object + oObjectHeader_TypeAndSpriteOffset) & 0xF0);

    /* Use the sprite listed for this id in the table at 0x200DCA0, if there is one */
    u32 spriteData = call_lookupValueForIdInTableAt_200DCA0_8002986((category << 8) | index).r0;
    if (spriteData == 0) {
        u32 categoryList = LD32(A_SpritePointersList + category);
        spriteData = LD32(categoryList + index * 4);
        /* Entries with the top bit set fall back to the white dot placeholder */
        if ((s32)spriteData < 0)
            spriteData = A_spriteWhiteDot;
    }

    call_sprite_initialize(spriteData, sprite);
    ST8(sprite + oObjectSprite_SpriteFlags2, flags2);
    return flags2;
}

/* sprite_load(r0 = SpriteFlags2, r1 = category, r2 = index, r5 = object) -> r1 = SpriteFlags2 */
Next sprite_load(void) {
    u32 object = R5;
    R1 = load_object_sprite(R0, R1, R2, object);
    R5 = object;    /* r5 is preserved, though sprite_initialize was given the sprite pointer */
    RETURN_TO_CALLER();
}

/* ── sprite_initialize ── */
/* Initialize a sprite object's fields to their defaults.
 * resource_base is the value in r0 on entry: the animation resource pointer is set to
 * resource_base + 4. Every other field is cleared, except OamAttributes and CurFrame (set to 8)
 * and SpriteAttrs2Ptr (set to 0xFFFFFFFF). Returns nothing; r0 is clobbered. */
void init_sprite_fields(u32 resource_base, u32 sprite_addr) {
    ObjectSprite *sprite = G(ObjectSprite, sprite_addr);
    sprite->AnimationResourcePtr = resource_base + 4;
    sprite->SpriteFlags2 = 0;
    sprite->AnimationIndex = 0;
    sprite->SpriteRenderDataPtr = 0;
    sprite->PaletteIndex = 0;
    sprite->SpriteExtraBytes = 0;
    sprite->ColorShader = 0;
    sprite->ScriptParam = 0;
    ST16(sprite_addr + oObjectSprite_ScratchHalfword, 0);
    ST16(sprite_addr + oObjectSprite_FrameCounter, 0);
    sprite->InitFlag = 0;
    sprite->PaletteRowIndex = 0;
    sprite->SpriteFlags4Ptr = 0;
    sprite->ScratchByte = 0;
    sprite->SpriteAttrs2Ptr = 0xFFFFFFFFu;
    sprite->OamAttributes = 8;
    sprite->CurFrame = 8;
}

/* sprite_initialize(r0 = resource base, r5 = sprite object) -> nothing */
Next sprite_initialize(void) {
    init_sprite_fields(R0, R5);
    RETURN_TO_CALLER();
}

/* ── spriteLoadMugshot_800275A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_initialize has no typed C interface yet */
static inline void call_sprite_initialize_spriteLoadMugshot_800275A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_initialize);
}

/* Load a mugshot sprite: look up the sprite data for mugshot index r0 in
 * mugshotSpritePtrs, initialize it with sprite_initialize, then set the
 * sprite's field at +0x16 to 0x80. Assumes sprite_initialize leaves the
 * sprite pointer (r5) unchanged, as the lifter's sync check expects. */
static void load_mugshot_sprite(u32 mugshot_index, u32 sprite) {
    u32 table_entry = A_mugshotSpritePtrs + (mugshot_index << 2);
    call_sprite_initialize_spriteLoadMugshot_800275A(LD32(table_entry), sprite);
    ST16(sprite + 0x16, 0x80);
}

/* spriteLoadMugshot_800275A: r0 = mugshot index, r5 = sprite. No outputs. */
Next spriteLoadMugshot_800275A(void) {
    load_mugshot_sprite(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setRenderFlushState_80027B4 ── */
/* sprite_setRenderFlushState_80027B4: 080027B4-080027C4 THUMB, bn6f sprite.s:222
 * Sets the render flush flag at A_dword_200F350 to 1. Clobbers r0, r1 only. */
void sprite_set_render_flush_state(void) {
    ST32(A_dword_200F350, 1);
}

/* sprite_setRenderFlushState_80027B4(lr) -> (nothing) */
Next sprite_setRenderFlushState_80027B4(void) {
    sprite_set_render_flush_state();
    RETURN_TO_CALLER();
}

/* ── sprite_initBattleFadeGfxState_80027C4 ── */
/* Reset the battle fade graphics state block: clear the index byte, set the
 * byte at +0 to 0x0C, and set the timer halfword to 0x032F. */
void init_battle_fade_gfx_state(void) {
    GFXAnimState *state = G(GFXAnimState, A_byte_20098A8);
    state->Index = 0;
    state->IsActive = 0xC;
    state->Timer = 0x32F;
}

/* sprite_initBattleFadeGfxState_80027C4: 080027C4-080027D4 THUMB
 *   inputs: lr   outputs: -   clobbers: nz r0 r1   preserved: - */
Next sprite_initBattleFadeGfxState_80027C4(void) {
    init_battle_fade_gfx_state();
    RETURN_TO_CALLER();
}

/* ── palette_InitTransferState_80027D4 ── */
/* Set up the palette transfer state block at byte_20098A8:
 * +0 = 0x0A, +1 = 0x04, +2 = 0x02FF (halfword). */
static void palette_init_transfer_state(void) {
    ST8(A_byte_20098A8 + 1, 4);
    ST8(A_byte_20098A8, 0xA);
    ST16(A_byte_20098A8 + 2, 0x2FF);
}

/* palette_InitTransferState_80027D4: no inputs or outputs. */
Next palette_InitTransferState_80027D4(void) {
    palette_init_transfer_state();
    RETURN_TO_CALLER();
}

/* ── sprite_initPlacementSettings ── */
/* Reset the sprite placement settings to their starting values. */
static void init_placement_settings(void) {
    ST8(A_byte_20098A9, 0);
    ST8(A_byte_20098A8, 0x10);
    ST16(A_word_20098AA, 0x2FF);   /* the disassembly comment says 0xFF; the data word is 0x2FF */
}

/* sprite_initPlacementSettings() */
Next sprite_initPlacementSettings(void) {
    init_placement_settings();
    RETURN_TO_CALLER();
}

/* ── sprite_resetPaletteCount_800286C ── */
/* Zero the sprite palette counter in IWRAM (dword_200F340). */
void sprite_resetPaletteCount(void) {
    ST32(A_dword_200F340, 0);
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
void load_anim_frame_tiles(u32 obj) {
    u32 frame = LD32(LD32(obj + 0x1C)) + LD32(obj + 0x18);

    if (frame == LD32(obj + 0x24))
        return;

    ST32(obj + 0x24, frame);                 /* remember the uploaded frame */

    u32 tile_bytes = LD32(frame);            /* size word at the frame record */
    u32 tile_src = frame + 4;                /* tile data follows the size word */
    u32 vram_dest = 0x06010000u + (LD16(obj + 0x08) << 5);   /* OBJ tile base + slot offset */

    call_QueueEightWordAlignedGFXTransfer(tile_src, vram_dest, tile_bytes);
}

/* sprite_loadAnimFrameTiles_8002874(r5 = object) */
Next sprite_loadAnimFrameTiles_8002874(void) {
    load_anim_frame_tiles(R5);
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
static void reset_sprite_obj_vars(void) {
    ST32(A_dword_20093A8, 0);
    call_WordFill(A_dword_200A890, 0x388, 0xFFFFFFFFu);
}

/* sprite_resetObjVars_800289C: no inputs beyond lr, no outputs, no flags. */
Next sprite_resetObjVars_800289C(void) {
    reset_sprite_obj_vars();
    RETURN_TO_CALLER();
}

/* ── initUncompSpriteState_80028d4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R3 };
}

/* register form: generated wrapper: HalfwordFill has no typed C interface yet */
static inline void call_HalfwordFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(HalfwordFill);
}

/* register form: generated wrapper: ByteFill has no typed C interface yet */
static inline void call_ByteFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(ByteFill);
}

/* Clears the 0x50-byte uncompressed sprite state block at byte_200DCA0, stores
 * slot_value at its 0x4c word, fills the halfword table at +4 (0x18 entries)
 * with 0x7FFF, and fills the byte table at +0x1C (0x30 bytes) with 0xFF.
 * The original restores r5 from the stack, so the caller's r5 is unchanged. */
void init_uncomp_sprite_state(u32 slot_value) {
    u32 state = A_byte_200DCA0;

    call_ZeroFillByWord(state, ZERO_FILL_STATE_RECORD);
    ST32(state + (A_dword_200DCEC - 0x200DCA0), slot_value);
    call_HalfwordFill(state + 4, 0x18, 0x7FFF);   /* 0x80 << 24, inverted, >> 16 */
    call_ByteFill(state + 0x1C, 0x30, 0xFF);
}

/* initUncompSpriteState_80028d4(r0 = slot value) -> (r5 unchanged) */
Next initUncompSpriteState_80028d4(void) {
    init_uncomp_sprite_state(R0);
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
static u32 uncomp_sprite_list(u32 sprite_load) {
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

/* uncompSprite_8002906(r0 = sprite_load_data) -> r0 = TRUE/FALSE; r2 = r9 on exit */
Next uncompSprite_8002906(void) {
    R0 = uncomp_sprite_list(R0);
    R2 = R9;
    RETURN_TO_CALLER();
}

/* ── lookupValueForIdInTableAt_200DCA0_8002986 ── */
/* Table at byte_200DCA0: 12 entries, each with a u16 id at +4 + 2*i and a u32 value at +0x1C + 4*i.
 * Returns the value of the first entry whose id matches, or 0 if none does. */
#define ID_TABLE_BASE A_byte_200DCA0
#define ID_TABLE_COUNT 12
#define ID_TABLE_ID_OFFSET 4
#define ID_TABLE_VALUE_OFFSET 0x1C

static u32 lookup_value_for_id(u32 id) {
    for (u32 i = 0; i < ID_TABLE_COUNT; i++) {
        u16 entry_id = LD16(ID_TABLE_BASE + ID_TABLE_ID_OFFSET + i * 2);
        if (id == entry_id)
            return LD32(ID_TABLE_BASE + ID_TABLE_VALUE_OFFSET + i * 4);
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
static bool decompress_listed_sprites(u32 entry) {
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

        u32 categoryTable = LD32(spriteTable + (spriteId >> 8));
        u32 spritePtr = LD32(categoryTable + (spriteId & 0xFF) * 4);
        if ((s32)spritePtr >= 0)
            continue;                       /* top bit clear: not compressed */

        u32 src = spritePtr & 0x7FFFFFFF;
        u32 size = LD32(src) >> 8;          /* size from the LZ77 header */
        if ((s32)(dest + size) >= (s32)CACHE_AREA_END)
            return false;

        if (LD8(SPRITE_CACHE + CACHE_COUNT) >= CACHE_SLOTS)
            return false;

        /* claim a slot, then decompress into it */
        u32 slot = LD8(SPRITE_CACHE + CACHE_COUNT);
        ST16(SPRITE_CACHE + CACHE_IDS + slot * 2, spriteId);
        ST32(SPRITE_CACHE + CACHE_DATA_PTRS + slot * 4, dest + 4);
        ST8(SPRITE_CACHE + CACHE_COUNT, slot + 1);
        call_SWI_LZ77UnCompReadNormalWrite8bit(src, dest);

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
#define SPRITE_BUFFER_NEXT      A_dword_200DCEC
#define SPRITE_BUFFER_END       A_dword_2033000
#define MAX_LOADED_SPRITES      12
#define SPRITE_COMPRESSED_FLAG  0x80000000u

/* If the sprite is stored compressed, unpack it into the sprite buffer and
 * record it in the loaded-sprite table.
 * category is the byte offset of the sprite list in SpritePointersList, and
 * index is the sprite within that list.
 * Returns false if the sprite is not compressed, does not fit in the buffer,
 * or the table is full. */
static bool decompress_sprite(u32 category, u32 index) {
    u32 key = (category << 8) | index;
    u32 dest = LD32(SPRITE_BUFFER_NEXT);

    u32 list = LD32(A_SpritePointersList + (key >> 8));
    u32 pointer = LD32(list + (key & 0xFF) * 4);
    if (!(pointer & SPRITE_COMPRESSED_FLAG))
        return false;

    u32 src = pointer & ~SPRITE_COMPRESSED_FLAG;
    u32 size = LD32(src) >> 8;          /* unpacked size, from the LZ77 header */
    if ((s32)(dest + size) >= (s32)SPRITE_BUFFER_END)
        return false;

    u32 count = LD8(LOADED_SPRITE_COUNT);
    if (count >= MAX_LOADED_SPRITES)
        return false;

    ST16(LOADED_SPRITE_KEYS + count * 2, key);
    ST32(LOADED_SPRITE_DATA + count * 4, dest + 4);   /* data starts after a 4-byte prefix */
    ST8(LOADED_SPRITE_COUNT, count + 1);

    call_SWI_LZ77UnCompReadNormalWrite8bit_sprite_decompress(src, dest);
    ST32(SPRITE_BUFFER_NEXT, dest + size);
    return true;
}

/* sprite_decompress(r0 = category, r1 = index) -> r0 = 1 if unpacked, else 0 */
Next sprite_decompress(void) {
    R0 = decompress_sprite(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sprite_decompressTemp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_sprite_clearSlot_8002BCC_result;
void sprite_clear_slot(u32 slot_base);
/* register form: generated wrapper: sprite_clearSlot_8002BCC runs its typed function sprite_clear_slot directly (the adapter's statements, no GUEST_CALL) */
static inline call_sprite_clearSlot_8002BCC_result call_sprite_clearSlot_8002BCC(u32 r5) {
    R5 = r5;
    sprite_clear_slot(R5);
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

typedef struct {
    u32 loaded;          /* r0 on exit */
    u32 cmp_a, cmp_b;    /* operands of the last flag-setting compare */
    u32 r5;              /* r5 on exit: entry value, restored by the original's pop */
    u32 r1, r2, r3;      /* r1..r3 on exit: entry r8, r9, r12, restored by the original's pops */
} SpriteDecompressResult;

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
    u32 table = LD32(A_SpritePointersList + (key >> 8));
    u32 data_word = LD32(table + ((key & 0xFF) << 2));
    if ((s32)data_word >= 0)
        return outcome(0, data_word, 0);
    u32 src = data_word & 0x7FFFFFFF;

    /* The decompressed size is in the LZ77 header. It must stay below the buffer limit. */
    u32 size = LD32(src) >> 8;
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
    call_SWI_LZ77UnCompReadNormalWrite8bit_sprite_decompressTemp(src, free_ptr);

    /* Last flag-setting op on this path: SUBS of (free_ptr + 4) by 4. */
    return outcome(1, free_ptr + 4, 4);
}

static SpriteDecompressResult sprite_decompress_temp(u32 entry_r0, u32 entry_r1,
                                                     u32 entry_r5, u32 entry_r8,
                                                     u32 entry_r9, u32 entry_r12) {
    SpriteDecompressResult res;
    DecompressOutcome done;
    call_sprite_clearSlot_8002BCC_result cleared;

    /* register form: sprite_clearSlot_8002BCC reads the shifted key from r0, but its
     * generated wrapper only takes r5, so r0 must be set in the guest register first. */
    R0 = (entry_r0 << 8) | entry_r1;
    cleared = call_sprite_clearSlot_8002BCC(A_byte_200DCA0);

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
    SpriteDecompressResult res = sprite_decompress_temp(R0, R1, R5, R8, R9, R12);
    R0 = res.loaded;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── sprite_clearSlot_8002BCC ── */
/* Reset one sprite slot. The byte at `slot_base` is the slot index. The 16-bit
 * attribute for that slot is set to 0x7FFF (hidden), and its 32-bit link field
 * is set to 0xFFFFFFFF (free). The struct is not confirmed by the part, so the
 * oBattleObject_* names are the closest bn6f fields at these offsets. */
void sprite_clear_slot(u32 slot_base_addr) {
    BattleObject *slot_base = G(BattleObject, slot_base_addr);
    u32 slot_index = slot_base->Flags;
    ST16(slot_base_addr + oBattleObject_Param1 + (slot_index << 1), BATTLE_OBJECT_PARAM1_CLEARED);
    ST32(slot_base_addr + oBattleObject_ContactPanelOffsetX + (slot_index << 2), 0xFFFFFFFF);
}

/* Adapter: the slot base is passed in as the function's input. The original
 * preserves the input and output registers, so nothing is written back. */
Next sprite_clearSlot_8002BCC(void) {
    sprite_clear_slot(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setScaleParameters ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r6, r7; bool z, n, c, v; } call_sprite_setAffineTransform_802FE7A_result;
/* register form: generated wrapper: sprite_setAffineTransform_802FE7A has no typed C interface yet */
static inline call_sprite_setAffineTransform_802FE7A_result call_sprite_setAffineTransform_802FE7A(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_setAffineTransform_802FE7A);
    return (call_sprite_setAffineTransform_802FE7A_result){ R0, R1, R2, R3, R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sprite_setScaleParameters: 08002C24-08002C52 THUMB, bn6f sprite.s:946
 * Finds the object's sprite block (the header's high nibble gives its offset).
 * If the sprite's scale flags (low two bits) are clear, returns the sprite offset
 * in r3 and does nothing else. Otherwise applies an affine transform using an
 * index taken from SpriteFlags3, and returns the callee's r3.
 * The original pops r0-r2 back before the call, so the call receives the
 * entry values of r0-r2. */
static u32 set_scale_parameters(u32 arg0, u32 arg1, u32 arg2, u32 object_addr) {
    ObjectHeader *object = G(ObjectHeader, object_addr);
    u32 sprite_offset = object->TypeAndSpriteOffset & 0xF0;
    ObjectSprite *sprite = G(ObjectSprite, object_addr + sprite_offset);

    if ((sprite->SpriteFlags & 3) == 0)
        return sprite_offset;

    u32 affine_index = (sprite->SpriteFlags3 & 0x3E) >> 1;
    return call_sprite_setAffineTransform_802FE7A(arg0, arg1, arg2, affine_index).r3;
}

/* sprite_setScaleParameters(r0, r1, r2, r5 = object) -> r3
 * r1/r2 stay as on entry on the early-return path and are left by the callee otherwise.
 * r5 and r4/r6/r7 are preserved on both paths. */
Next sprite_setScaleParameters(void) {
    R3 = set_scale_parameters(R0, R1, R2, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setObjWindowMode ── */
/* Set the object-window mode bits (bits 2-3) on an object's sprite block.
 * Returns the fixed value 8, the new sprite flags, and the address of the
 * sprite block. */
typedef struct {
    u32 return_value;
    u32 sprite_flags;
    u32 sprite_addr;
} ObjWindowModeResult;

static ObjWindowModeResult set_obj_window_mode(u32 object_addr) {
    ObjectHeader *object = G(ObjectHeader, object_addr);
    ObjWindowModeResult result;

    /* The sprite block sits at the object address plus the high nibble of the
     * header's type/sprite-offset byte, scaled by 16. */
    ObjectSprite *sprite = G(ObjectSprite, (object->TypeAndSpriteOffset & 0xF0u) + object_addr);

    /* Clear bits 2-3, then set bit 3 (object-window mode). */
    u32 flags = sprite->SpriteFlags;
    flags = (flags & ~0xCu) | 0x8u;
    sprite->SpriteFlags = flags;

    result.return_value = 0x8u;
    result.sprite_flags = flags;
    result.sprite_addr = (uintptr_t)sprite;
    return result;
}

Next sprite_setObjWindowMode(void) {
    ObjWindowModeResult result = set_obj_window_mode(R5);
    R0 = result.return_value;
    R1 = result.sprite_flags;
    R3 = result.sprite_addr;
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
void set_sprite_alpha_blend(u32 alpha_level, u32 object) {
    call_sprite_setAlpha(alpha_level, SPRITE_ALPHA_MODE_BLEND, object);
}

/* sprite_setAlpha_8002c7a(r0 = alpha level, r5 = object)
 * The result registers and flags are the ones sprite_setAlpha leaves behind. */
Next sprite_setAlpha_8002c7a(void) {
    set_sprite_alpha_blend(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setAlpha ── */
/* sprite_setAlpha: 08002C7E-08002CB6 THUMB, bn6f sprite.s:1017
 *   inputs:  r0 r2 r5 r10 lr
 *   outputs: nz c v r0 r1 r2 r3 r7
 *   preserved: r7 (saved and restored by the original's push/pop) */

typedef struct {
    u32 r0, r1, r2, r3;
    u32 alphaMinus16;   /* alpha - 0x10: the operand the original's NEG set C and V from */
} SpriteAlphaResult_sprite_setAlpha;

static SpriteAlphaResult_sprite_setAlpha sprite_set_alpha(u32 alpha, u32 spriteBits, u32 objectBase_addr, u32 toolkit_addr) {
    ObjectHeader *objectBase = G(ObjectHeader, objectBase_addr);
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    SpriteAlphaResult_sprite_setAlpha res;
    u32 spriteBase, flags, block, byte0, alphaMinus16;

    /* The sprite block starts at the object header with the low nibble of the type byte cleared. */
    spriteBase = objectBase_addr + (objectBase->TypeAndSpriteOffset & 0xF0);
    flags = G(ObjectSprite, spriteBase)->SpriteFlags;
    flags = (flags & ~0x0Cu) | spriteBits;
    G(ObjectSprite, spriteBase)->SpriteFlags = flags;

    /* Alpha block in the toolkit. Byte 0 is written twice: first with bits 6-7 cleared, then zeroed
     * below. The first write is kept so the write sequence matches the original. */
    block = toolkit->Unk2009740_Ptr;
    byte0 = LD8(block) & 0x3F;
    ST8(block, byte0);
    ST8(block + 2, alpha);
    alphaMinus16 = alpha - 0x10;
    ST8(block + 3, 0u - alphaMinus16);
    ST8(block, 0);
    ST8(block + 1, 0x3F);

    res.r0 = 0x3F;
    res.r1 = byte0;
    res.r2 = 0;
    res.r3 = block;
    res.alphaMinus16 = alphaMinus16;
    return res;
}

/* sprite_setAlpha(r0 = alpha, r2 = sprite flag bits, r5 = object, r10 = toolkit) -> r0..r3, flags */
Next sprite_setAlpha(void) {
    SpriteAlphaResult_sprite_setAlpha res = sprite_set_alpha(R0, R2, R5, R10);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(0, res.alphaMinus16);  /* C and V as NEG's 0 - (alpha - 0x10) */
    SET_FLAGS_NZ(R0);                    /* N and Z from the final MOV r0, #0x3F */
    RETURN_TO_CALLER();
}

/* ── sprite_disableAlpha ── */
/* Sprite-block offset is the high nibble of TypeAndSpriteOffset, in 16-byte steps. */
#define OBJECT_SPRITE_OFFSET_MASK 0xF0u
/* Sprite flag bits that select the alpha (transparency) mode. */
#define SPRITE_FLAG_ALPHA_MASK 0x0Cu

/* sprite_disableAlpha: clears the alpha bits (0x0C) in the sprite flags of an object's sprite.
 * The sprite block sits at the object base plus the high nibble of the header's
 * TypeAndSpriteOffset byte, in 16-byte steps.
 * Returns the sprite address, the updated flags, and the offset used for the
 * ADDS-style carry/overflow flags. */
typedef struct {
    u32 offset;   /* high nibble of the type/offset byte, scaled to bytes (16-byte steps) */
    u32 sprite;   /* object base + offset: address of the sprite block */
    u32 flags;    /* sprite flags with the alpha bits cleared */
} SpriteAlphaResult;

static SpriteAlphaResult disable_sprite_alpha(ObjectHeader *object, u32 object_addr) {
    SpriteAlphaResult result;
    u8 type_and_offset = object->TypeAndSpriteOffset;

    /* Keep only the high nibble; it is already a byte offset. */
    result.offset = type_and_offset & OBJECT_SPRITE_OFFSET_MASK;
    result.sprite = object_addr + result.offset;

    /* Clear the alpha bits in the sprite flags and write them back. */
    ObjectSprite *sprite = (ObjectSprite *)((u8 *)object + result.offset);
    u8 flags = sprite->SpriteFlags & ~SPRITE_FLAG_ALPHA_MASK;
    sprite->SpriteFlags = flags;
    result.flags = flags;

    return result;
}

/* sprite_disableAlpha(object) -> new sprite flags and sprite address.
 * C and V come from the address calculation (offset added to the object), as in the original. */
Next sprite_disableAlpha(void) {
    SpriteAlphaResult res = disable_sprite_alpha(G(ObjectHeader, R5), R5);
    R1 = res.flags;
    R3 = res.sprite;
    SET_FLAGS_ADD(res.offset, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_getMosaicScalingParameters ── */
/* Mosaic scaling data for an object's sprite. scalingParam is the toolkit's global
 * scaling byte (scaling table offset 2); spriteFlags is the sprite's flag bits 2-3 (mask 0xC). */
typedef struct {
    u32 scalingParam;
    u32 spriteFlags;
} MosaicScalingResult;

/* object: sprite object address. Reads the sprite flags first, then the global
 * scaling parameter from the toolkit. */
static MosaicScalingResult get_mosaic_scaling_params(u32 object_addr) {
    ObjectHeader *object = G(ObjectHeader, object_addr);
    MosaicScalingResult result;

    /* Sprite data sits at the object plus its type nibble rounded down to 16 bytes. */
    ObjectSprite *spriteData = G(ObjectSprite, object_addr + (object->TypeAndSpriteOffset & 0xF0));
    result.spriteFlags = spriteData->SpriteFlags & 0xC;

    /* The scaling table pointer lives in the toolkit. The scaling parameter is the byte
     * at offset 2 of that table. The table's struct has no named fields here, so the
     * offset stays a number and the address is named for what it points to. */
    u32 scalingTable = eToolkit.Unk2009740_Ptr;
    u32 scalingParamByte = scalingTable + 2;
    result.scalingParam = LD8(scalingParamByte);

    return result;
}

/* sprite_getMosaicScalingParameters: 08002CE0-08002CF6 THUMB
 * inputs: r0 r10 lr; outputs: r0 r2 */
Next sprite_getMosaicScalingParameters(void) {
    MosaicScalingResult result = get_mosaic_scaling_params(R0);
    R0 = result.scalingParam;
    R2 = result.spriteFlags;
    RETURN_TO_CALLER();
}

/* ── sprite_makeScalable ── */
/* register form: calls loc_8002D22 outside this file, which has no typed C interface yet.
   The original push {r5,lr} must be replicated because loc_8002D22's pop {r5,lr}
   restores the caller's r5 and return address. */
static void tail_cont_scalable(u32 scaled_ptr, u32 rounded_offset) {
    SP -= 8;
    ST32(SP, R5);
    ST32(SP + 4, LR);
    R5 = scaled_ptr;
    R3 = rounded_offset;
    GUEST_CALL(loc_8002D22);
    /* loc_8002D22 pops {r5,lr} and returns to sprite_makeScalable's caller. */
}

/* Round the sprite offset in an object header down to a 16-byte boundary
 * and add it to the object pointer, yielding the scalable sprite data pointer.
 * Then tail-jump into the continuation routine at loc_8002D22. */
static void sprite_make_scalable(u32 obj_ptr_addr) {
    ObjectHeader *obj_ptr = G(ObjectHeader, obj_ptr_addr);
    u32 raw_off = obj_ptr->SpriteOffset;
    u32 rounded = (raw_off >> 4) << 4;
    u32 scaled  = obj_ptr_addr + rounded;
    tail_cont_scalable(scaled, rounded);
}

/* sprite_makeScalable(r5 = object ptr) → tail-calls loc_8002D22 */
Next sprite_makeScalable(void) {
    sprite_make_scalable(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_makeUnscalable ── */
/* Sprite scale mode lives in the low two bits of SpriteFlags. */
#define SPRITE_SCALE_MODE_MASK   0x03u
/* Bits 1..5 of SpriteFlags3 hold the flag-word bit index of that mode. */
#define SPRITE_SCALE_INDEX_MASK  0x3Eu
/* High nibble of TypeAndSpriteOffset: the sprite's offset within the object, in 16-byte steps. */
#define SPRITE_OFFSET_MASK       0xF0u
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

/* register form: flags_clearFlagWordBit_802FE6A has no typed C interface yet, so it is
 * called through GUEST_CALL. The bit index goes in R0; its results and flags are read back here. */
static FlagWordClearResult clear_flag_word_bit_guest(u32 bit_index) {
    FlagWordClearResult res;
    R0 = bit_index;
    GUEST_CALL(flags_clearFlagWordBit_802FE6A);
    res.flag_word_addr = R1;
    res.flag_word_after = R2;
    res.flag_bit_mask = R3;
    res.z = ZERO_FLAG();
    res.n = NEGATIVE_FLAG();
    res.c = CARRY_FLAG();
    return res;
}

/* The values the adapter writes back, plus the operands for the final flags. The four
 * output fields mean different things on the two paths (see the body below). */
typedef struct {
    u32 value;          /* first output: sprite flags (unscaled) or bit index (scaled) */
    u32 mask_or_addr;   /* second output: scale mask (unscaled) or flag word address (scaled) */
    u32 pass_or_after;  /* third output: pass-through value (unscaled) or flag word after the clear */
    u32 offset_or_mask; /* fourth output: sprite offset (unscaled) or flag bit mask (scaled) */
    u32 flags_a, flags_b;  /* ADDS operands that give the N/Z/C/V the original leaves */
} UnscalableResult;

/* Clear the sprite's scale mode and its bit in the flag word, if it has one.
 * The sprite part of the object sits at the offset given by the high nibble of the
 * object header's TypeAndSpriteOffset. The object pointer itself is not changed. */
static UnscalableResult sprite_makeUnscalable_body(ObjectHeader *object, u32 pass_through) {
    UnscalableResult out;
    u32 sprite_offset = object->TypeAndSpriteOffset & SPRITE_OFFSET_MASK;
    ObjectSprite *sprite = (ObjectSprite *)((u8 *)object + sprite_offset);
    u32 sprite_flags = sprite->SpriteFlags;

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
    sprite->SpriteFlags = sprite_flags & ~SPRITE_SCALE_MODE_MASK;
    u32 flags3 = sprite->SpriteFlags3;
    u32 bit_index = (flags3 & SPRITE_SCALE_INDEX_MASK) >> 1;
    sprite->SpriteFlags3 = flags3 & ~SPRITE_SCALE_INDEX_MASK;

    /* The callee's results and flags are the final ones on this path.
     * V is not set by the callee, so it is taken as 0 here. */
    FlagWordClearResult cleared = clear_flag_word_bit_guest(bit_index);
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
u32 sprite_palette_of_object(u32 object_addr) {
    ObjectHeader *object = G(ObjectHeader, object_addr);
    u8 type_and_sprite = object->TypeAndSpriteOffset;
    ObjectSprite *sprite_base = G(ObjectSprite, (type_and_sprite & 0xF0) + object_addr);
    return sprite_base->PaletteIndex;
}

/* sprite_getPalette(r0 = object) -> r0 = palette index */
Next sprite_getPalette(void) {
    R0 = sprite_palette_of_object(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_setAnimation ── */
/* Sets the animation index of an object's sprite. The high nibble of the
 * object's header byte gives the offset of its sprite block, and the animation
 * index is stored in that block. Leaves r0 unchanged and sets no flags. */
static void set_sprite_animation(u32 object_addr, u8 animationIndex) {
    ObjectHeader *object = G(ObjectHeader, object_addr);
    u8 typeAndSpriteOffset = object->TypeAndSpriteOffset;
    ObjectSprite *spriteBlock = G(ObjectSprite, object_addr + (typeAndSpriteOffset & 0xF0));
    spriteBlock->AnimationIndex = animationIndex;
}

/* sprite_setAnimation(r0 = animation index, r5 = object) -> no outputs */
Next sprite_setAnimation(void) {
    set_sprite_animation(R5, (u8)R0);
    RETURN_TO_CALLER();
}

/* ── sprite_getFinalPalette ── */
/* sprite_getFinalPalette: 08002DC8-08002DD8 THUMB, bn6f sprite.s:1279 */

/* Returns the palette bits (high nibble of OamAttributes) of an object's sprite.
 * The sprite struct sits at an offset from the object header, taken from the
 * high nibble of the header's type/sprite byte (low nibble is ignored). */
static u32 sprite_palette_of(u32 object_addr) {
    ObjectHeader *object = G(ObjectHeader, object_addr);
    u32 typeAndSprite = object->TypeAndSpriteOffset;
    u32 spriteOffset = (typeAndSprite >> 4) << 4;
    ObjectSprite *sprite = G(ObjectSprite, object_addr + spriteOffset);
    u32 oamAttributes = sprite->OamAttributes;
    return oamAttributes & 0xF0;
}

/* sprite_getFinalPalette(r0 = object) -> r1 = palette bits */
Next sprite_getFinalPalette(void) {
    R1 = sprite_palette_of(R0);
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

typedef struct {
    u8 masked;   /* low-nibble result  (-> N, Z) */
    u8 shifted;  /* type nibble << 4   (-> C, V) */
} SpritePaletteInfo;

static SpritePaletteInfo clear_final_palette(ObjectHeader *header) {
    u32 type_and_offset = header->TypeAndSpriteOffset;
    u8 shifted = (u8)((type_and_offset >> 4) << 4);   /* same as & 0xF0 */

    /* the sprite sits shifted bytes past the object header */
    ObjectSprite *sprite = (ObjectSprite *)((u8 *)header + shifted);

    u8 masked = sprite->OamAttributes & SPRITE_PALETTE_LOW_NIBBLE_MASK;
    sprite->OamAttributes = masked;

    return (SpritePaletteInfo){ .masked = masked, .shifted = shifted };
}

/* sprite_clearFinalPalette(r5 = object header address)
 * -> r1 = 0xF0, r3 = sprite address; N,Z from BIC(masked); C,V from Thumb ADD(shifted, header) */
Next sprite_clearFinalPalette(void) {
    SpritePaletteInfo info = clear_final_palette(G(ObjectHeader, R5));
    R1 = FINAL_PALETTE_HIGH_NIBBLE;
    R3 = R5 + info.shifted;             /* guest address of the sprite */
    SET_FLAGS_ADD(info.shifted, R5);    /* C, V from the header + offset addition */
    SET_FLAGS_NZ(info.masked);          /* N, Z from the BIC result (overwrites ADD's N, Z) */
    RETURN_TO_CALLER();
}

/* ── sprite_getFrameParameters ── */
/* Result of sprite_getFrameParameters: the attribute byte (cleared of the
 * flip bits when the frame has a duration), the animation index, the sprite
 * block pointer, and the frame duration that the original's CMP tested. */
struct sprite_frame_params {
    u32 attr_flags;
    u32 anim_frame_duration;
    u32 anim_index;
    ObjectSprite *sprite;
};

/* Bits cleared from the attribute byte when the frame duration is non-zero. */
#define FRAME_ATTR_CLEAR_MASK 0xC0u

/* Bits of the object's type byte that hold the sprite block offset, in
 * 16-byte units from the object. */
#define SPRITE_OFFSET_MASK_sprite_getFrameParameters 0xF0u

/* Locate an object's sprite block (stored in the high nibble of its type byte,
 * in 16-byte units from the object) and read its frame parameters. */
static struct sprite_frame_params read_sprite_frame_params(ObjectHeader *object) {
    struct sprite_frame_params p;

    /* The type byte in the object's header gives the sprite block offset. */
    u32 sprite_offset = object->TypeAndSpriteOffset & SPRITE_OFFSET_MASK_sprite_getFrameParameters;
    p.sprite = (ObjectSprite *)((u8 *)object + sprite_offset);

    p.attr_flags = p.sprite->AttributeFlags;
    p.anim_frame_duration = p.sprite->AnimFrameDuration;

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
    struct sprite_frame_params p = read_sprite_frame_params(G(ObjectHeader, R5));
    R0 = p.attr_flags;
    R1 = p.anim_index;
    R2 = p.anim_index;
    R3 = (u32)(uintptr_t)p.sprite;
    SET_FLAGS_CMP(p.anim_frame_duration, 0);
    RETURN_TO_CALLER();
}

/* ── checkSubEntryHiddenFlag_8002E04 ── */
/* checkSubEntryHiddenFlag_8002E04: read an attribute byte from one of an object's sub-entries.
 *
 * r5 points at an object; the high nibble of its byte at +2 selects one of
 * up to 16 sub-entries (16 bytes each, i.e. (byte & 0xF0) + r5). The entry's
 * byte at +3 is tested for bit 3 (a "hidden/disabled" style attribute).
 * Returns that masked value in r0 and the entry address in r3; the NZ flags
 * reflect the masked value, as the original's ANDS does.
 */
typedef struct {
    u32 attr_bit;   /* r0: entry byte & 0x08, source of the NZ flags */
    u32 entry_addr; /* r3: address of the selected sub-entry */
} SubEntryAttr;

static SubEntryAttr read_sub_entry_attr(u32 obj) {
    SubEntryAttr res;
    u32 entry = obj + (LD8(obj + 2) & 0xF0);
    res.entry_addr = entry;
    res.attr_bit = LD8(entry + 3) & 8;
    return res;
}

/* checkSubEntryHiddenFlag_8002E04(r5 = object pointer) -> nz from (entry byte & 8), r3 = entry address */
Next checkSubEntryHiddenFlag_8002E04(void) {
    SubEntryAttr res = read_sub_entry_attr(R5);
    R3 = res.entry_addr;
    SET_FLAGS_NZ(res.attr_bit);
    RETURN_TO_CALLER();
}

/* ── sprite_hasShadow ── */
/* sprite_hasShadow: 08002E3C-08002E52 THUMB, bn6f sprite.s:1383
 * Sets the shadow bit (bit 0) and clears bit 2 of the object's sprite SpriteFlags2.
 * The sprite lives at object + (TypeAndSpriteOffset & 0xF0).
 * Flags: N/Z come from the final flag value, C/V from the address add. */

enum {
    SPRITE_FLAGS2_SHADOW_BIT = 1,       /* bit 0: draw the shadow */
    SPRITE_FLAGS2_NO_SHADOW_BIT = 4,    /* bit 2: no-shadow flag */
};

typedef struct {
    u32 flags;   /* new SpriteFlags2 value, the result of the final bit operation */
    u32 mask;    /* last mask used, the no-shadow bit */
    u32 sprite;  /* address of the sprite struct */
    u32 offset;  /* masked sprite offset that was added to the object address */
} ShadowFlagResult;

static ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object) {
    ShadowFlagResult res;

    /* Upper nibble of TypeAndSpriteOffset, scaled to a byte offset (value & 0xF0). */
    u32 offset = (object->TypeAndSpriteOffset >> 4) << 4;
    ObjectSprite *sprite = (ObjectSprite *)((u8 *)object + offset);

    /* Set the shadow bit, clear the no-shadow bit, and store back as a byte. */
    u32 flags = sprite->SpriteFlags2;
    flags = (flags | SPRITE_FLAGS2_SHADOW_BIT) & ~SPRITE_FLAGS2_NO_SHADOW_BIT;
    sprite->SpriteFlags2 = flags;

    res.flags = flags;
    res.mask = SPRITE_FLAGS2_NO_SHADOW_BIT;
    res.sprite = (u32)(uintptr_t)sprite;
    res.offset = offset;
    return res;
}

/* sprite_hasShadow(r5 = object) -> r0 = new flags, r1 = 4, r3 = sprite address */
Next sprite_hasShadow(void) {
    ShadowFlagResult res = set_sprite_shadow_flags(G(ObjectHeader, R5));
    R0 = res.flags;
    R1 = res.mask;
    R3 = res.sprite;
    /* The original's last ADDS sets C and V (offset + object), then the BIC sets N and Z. */
    SET_FLAGS_ADD(res.offset, R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_removeShadow ── */
/* sprite_removeShadow: clears the shadow bits (0x01 and 0x04) in the
 * SpriteFlags2 byte of the object's sprite block. The sprite block sits at
 * object + (TypeAndSpriteOffset & 0xF0).
 * Returns the sprite block pointer, the 0xF0-masked offset used by the
 * address add (for the C and V flags), the new flags byte, and the last
 * mask value applied. */
#define SPRITE_FLAG2_SHADOW_A 0x01
#define SPRITE_FLAG2_SHADOW_B 0x04
#define SPRITE_OFFSET_MASK_sprite_removeShadow 0xF0   /* high nibble of the type byte: offset to the sprite block */

typedef struct {
    ObjectSprite *sprite;  /* the sprite block */
    u32 offset;            /* masked sprite offset, added to the object address */
    u32 flags;             /* new SpriteFlags2 value */
    u32 last_mask;         /* last shadow mask applied */
} ShadowClearResult;

static ShadowClearResult clear_shadow_flags(ObjectHeader *object) {
    ShadowClearResult res;
    /* The high nibble of the type byte is the offset to the sprite block. */
    res.offset = object->TypeAndSpriteOffset & SPRITE_OFFSET_MASK_sprite_removeShadow;
    /* The sprite block lies res.offset bytes past the object header. */
    res.sprite = (ObjectSprite *)((u8 *)object + res.offset);

    u32 flags = res.sprite->SpriteFlags2;
    flags &= ~SPRITE_FLAG2_SHADOW_A;
    flags &= ~SPRITE_FLAG2_SHADOW_B;
    res.sprite->SpriteFlags2 = flags;

    res.flags = flags;
    res.last_mask = SPRITE_FLAG2_SHADOW_B;
    return res;
}

/* sprite_removeShadow(r5 = object) -> r0, r1, r3, nz, c, v */
Next sprite_removeShadow(void) {
    ShadowClearResult res = clear_shadow_flags(G(ObjectHeader, R5));
    /* The pointer ADDS sets C and V; the later BICS set only N and Z. */
    SET_FLAGS_ADD(res.offset, R5);
    SET_FLAGS_NZ(res.flags);
    R0 = res.flags;
    R1 = res.last_mask;
    R3 = (u32)res.sprite;
    RETURN_TO_CALLER();
}

/* ── sub_8002EAC ── */
/* Set bit 1 (0x02) in the CurFrame byte of an object's sprite.
 * The high nibble of the header's TypeAndSpriteOffset byte, in units of 16 bytes,
 * is the offset from the object to its sprite data. */
static void set_sprite_cur_frame_bit1(u32 object_addr) {
    ObjectHeader *object = G(ObjectHeader, object_addr);
    ObjectSprite *sprite = G(ObjectSprite, object_addr + (object->TypeAndSpriteOffset & 0xF0));
    u8 cur_frame = LD8((uintptr_t)sprite + oObjectSprite_CurFrame);

    ST8((uintptr_t)sprite + oObjectSprite_CurFrame, cur_frame | 2);
}

/* sub_8002EAC(r5 = object) */
Next sub_8002EAC(void) {
    set_sprite_cur_frame_bit1(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_setColorShader ── */
/* sprite_setColorShader: 08002ED0-08002EDC THUMB, bn6f sprite.s:1490
 * Stores the color shader halfword (r0) into the object's sprite block.
 * The sprite block sits at the object's address with its low nibble cleared
 * from the type-and-sprite-offset byte. Returns the sprite block address.
 * The original's last flag-setting instruction is the ADDS that forms that
 * address, so the flags come from adding the object address to the masked offset. */
static u32 set_color_shader(u32 color_shader, u32 object) {
    u32 type_and_offset = LD8(object + oObjectHeader_TypeAndSpriteOffset);
    u32 sprite_offset = (type_and_offset >> 4) << 4;   /* clear the low nibble */
    u32 sprite = sprite_offset + object;
    ST16(sprite + oObjectSprite_ColorShader, (u16)color_shader);
    return sprite;
}

/* sprite_setColorShader(r0 = color shader, r5 = object) -> r3; flags from the address add */
Next sprite_setColorShader(void) {
    R3 = set_color_shader(R0, R5);
    /* ADDS(masked offset, object): the masked offset is R3 - R5 modulo 2^32 */
    SET_FLAGS_ADD(R3 - R5, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_getColorShader ── */
/* Returns the color-shader halfword of the sprite attached to an object.
 * The sprite block sits at the object address plus the high nibble of
 * oObjectHeader_TypeAndSpriteOffset, in 16-byte steps. */
u16 get_sprite_color_shader(u32 object) {
    u8 typeAndSpriteOffset = LD8(object + oObjectHeader_TypeAndSpriteOffset);
    u32 spriteBase = object + (u32)(typeAndSpriteOffset & 0xF0);
    return LD16(spriteBase + oObjectSprite_ColorShader);
}

/* sprite_getColorShader: 08002EDC-08002EE8 THUMB, bn6f sprite.s:1503
 *   inputs:  r0 lr
 *   outputs: r0
 *   clobbers (unused by callers): nz c v r3
 *   preserved: - */
Next sprite_getColorShader(void) {
    R0 = get_sprite_color_shader(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_zeroColorShader ── */
/* Clears the color shader of the sprite block that an object's header points to.
 * The header byte's low nibble is masked off, and the result is added to the
 * object pointer. The sum is kept so the adapter can set C and V from that add. */
typedef struct {
    u32 sum;   /* block address (r3) */
    u32 lhs;   /* first addend, for C/V */
    u32 rhs;   /* second addend, for C/V */
} ShaderSlot;

static ShaderSlot zero_color_shader_slot(u32 object) {
    ShaderSlot slot;
    slot.lhs = (u32)LD8(object + oObjectHeader_TypeAndSpriteOffset) & 0xF0u;
    slot.rhs = object;
    slot.sum = slot.lhs + slot.rhs;
    ST16(slot.sum + oObjectSprite_ColorShader, 0);
    return slot;
}

/* sprite_zeroColorShader(r5 = object) -> r3 = block address; C/V from the add */
Next sprite_zeroColorShader(void) {
    ShaderSlot slot = zero_color_shader_slot(R5);
    R3 = slot.sum;
    SET_FLAGS_ADD(slot.lhs, slot.rhs);
    RETURN_TO_CALLER();
}
