/*
 * engine/graphics_animations.c
 * Runs the background and palette animations that change tiles in video memory.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── LoadGFXAnim ── */
/* Calls the command handler through its code address, with the argument
 * registers set as the original does before `mov lr, pc; bx r6`. */
static void call_gfx_anim_handler(
    u32 handler, u32 next, u32 command_byte, u32 param1, u32 command_word,
    u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = next;
    R1 = command_byte;
    R2 = param1;
    R3 = command_word;
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7, kept_r8 = R8, kept_r9 = R9, kept_r12 = R12;
    R6 = handler;
    R7 = state;
    GUEST_CALL_ADDR(handler);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    R8 = kept_r8;
    R9 = kept_r9;
    R12 = kept_r12;
}

/* Starts one GFX animation script: fills its state slot, then runs the
 * command handler. */
void load_gfx_anim(const Rec_load_gfx_anim_script *script) {
    u8 index = script->Index;
    GFXAnimState *state = G(GFXAnimState, A_eGFXAnimStates + index * sizeof(GFXAnimState));

    state->Index = index;

    u32 param0 = script->Param0;
    state->ScriptParam0 = param0;

    u32 param1 = script->Param1;
    state->Param1 = param1;

    u32 command = script->Command;
    state->Command_Param2to3 = command;

    /* The next script entry follows this one; command 8 has no delay. */
    u32 next = (u32)(uintptr_t)script + oGFXAnimData_ParamNext;
    u32 timer = 1;
    if (command != 8) {
        timer = script->Delay;
    }

    state->Timer = timer;
    state->IsActive = 1;
    state->LoopAddress = next;
    state->CommandPos = next;

    /* The handler table is indexed by the stored command byte, unscaled. */
    u8 command_byte = state->Command;
    u32 handler = off_8001C24[command_byte / sizeof(*off_8001C24)];
    call_gfx_anim_handler(handler, next, command_byte, param1, command, (uintptr_t)state);
}

/* LoadGFXAnim(r0 = script) -> nothing. Restores r4-r9, r12 and lr, and
 * leaves r1-r3 holding the entry values of r8, r9 and r12, as the original does. */
Next LoadGFXAnim(void) {
    u32 entry_r8 = R8, entry_r9 = R9, entry_r12 = R12;
    load_gfx_anim(G(Rec_load_gfx_anim_script, R0));
    R1 = entry_r8;
    R2 = entry_r9;
    R3 = entry_r12;
    RETURN_TO_CALLER();
}

/* ── TerminateGFXAnim ── */
PaletteSlot terminate_palette_slot(u32 slotIndex);

/* Stop a running graphics animation: clear its slot's active byte, then free the
 * palette pool entry with the same index. Returns the freed entry's size and address. */
call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index) {
    u8 *state = &eGFXAnimStates[anim_index * sizeof(GFXAnimState)];
    *state = 0;
    PaletteSlot slot = terminate_palette_slot(anim_index);
    return (call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim){slot.size, (uintptr_t)slot.slotAddress};
}

/* TerminateGFXAnim(r0 = anim index, lr = return address) -> r1 r2; r4-r7 preserved */
Next TerminateGFXAnim(void) {
    call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim res = terminate_gfx_anim(R0);
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── IsGFXAnimActive ── */
/* Read the state byte of GFX animation slot `anim_index`: eGFXAnimStates[anim_index].
 * IsGFXAnimActive returns this byte and sets the flags from it (TST r0, r0). */
u32 read_gfx_anim_state(u32 anim_index) {
    u8 *state_addr = &eGFXAnimStates[anim_index * sizeof(GFXAnimState)];
    return *state_addr;
}

/* IsGFXAnimActive: 08001B84-08001B94 THUMB, bn6f asm00_0.s:3985
 *   inputs:  r0 = anim index
 *   outputs: r0 = slot state byte, flags N/Z from it
 *   clobbers: c v r0 r1
 *   preserved: r4 r5 r6 r7 */
Next IsGFXAnimActive(void) {
    R0 = read_gfx_anim_state(R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ProcessGFXAnims ── */
void queue_anim_frame_gfx_upload(const u32 *anim_data, const GFXAnimState *anim_state);
void render_anim_tile_sheet(const AnimTileSheetFrame *frame, GFXAnimState *state);
void change_map_tiles(const MapTileChange *change, GFXAnimState *state);
void gfxAnimState_gotoNext(const u32 *animDataNext, const GFXAnimState *animState);
void play_frame_sound(u32 *param_next_addr, u32 sound_param);
EventFlagByte apply_sprite_event_flag(const u32 *flagWord);
void build_gfx_anim_frame(const AnimFrameData *anim_data, const GFXAnimState *state);

/* The control word of a script entry; any other value is data of the frame. */
enum {
    GFXANIM_CTRL_END = 0,
    GFXANIM_CTRL_LOOP_BACK = 1, /* go on at the loop entry */
    GFXANIM_CTRL_SET_LOOP = 2,  /* the next word is the loop entry: remember it and go on there */
};

/* What an animation does with each entry (byte offsets into off_8001C24). */
enum {
    GFXANIM_UPLOAD_FRAME = 0,
    GFXANIM_DRAW_TILE_SHEET = 4,
    GFXANIM_CHANGE_MAP_TILES = 8,
    GFXANIM_UPLOAD_PALETTE_FRAME = 12,
    GFXANIM_PLAY_SOUND = 16,
    GFXANIM_SET_EVENT_FLAG = 20,
    GFXANIM_BUILD_FRAME = 24,
};

/* Show one entry of the script. */
static void show_gfx_anim_entry(GFXAnimEntry *entry, GFXAnimState *state) {
    switch (state->Command) {
    case GFXANIM_UPLOAD_FRAME:
        queue_anim_frame_gfx_upload(&entry->Control, state);
        break;
    case GFXANIM_DRAW_TILE_SHEET:
        render_anim_tile_sheet((const AnimTileSheetFrame *)entry, state);
        break;
    case GFXANIM_CHANGE_MAP_TILES:
        change_map_tiles((const MapTileChange *)entry, state);
        break;
    case GFXANIM_UPLOAD_PALETTE_FRAME:
        gfxAnimState_gotoNext(&entry->Control, state);
        break;
    case GFXANIM_PLAY_SOUND:
        play_frame_sound(&entry->Control, state->Command);
        break;
    case GFXANIM_SET_EVENT_FLAG:
        apply_sprite_event_flag(&entry->Control);
        break;
    case GFXANIM_BUILD_FRAME:
        build_gfx_anim_frame((const AnimFrameData *)entry, state);
        break;
    default: /* past the handler table */
        break;
    }
}

/* Count down the animation's timer and, once it has run out, show the next entry of its script. */
static void step_gfx_anim(GFXAnimState *state) {
    /* signed: a timer that was already 0 also counts as run out */
    s32 timer = state->Timer - 1;
    state->Timer = timer;
    if (timer > 0) {
        return;
    }

    /* every command's entries have the same size */
    GFXAnimEntry *entry = state->NextEntry + byte_8001C08[state->Command / sizeof(*byte_8001C08)] / sizeof(*entry);

    switch (entry->Control) {
    case GFXANIM_CTRL_END:
        state->IsActive = 0;
        return;
    case GFXANIM_CTRL_SET_LOOP:
        entry = entry->LoopStart;
        state->LoopEntry = entry;
        break;
    case GFXANIM_CTRL_LOOP_BACK:
        entry = state->LoopEntry;
        break;
    default:
        break;
    }

    state->NextEntry = entry;
    state->Timer = entry->Duration;
    show_gfx_anim_entry(entry, state);
}

/* Advance every active GFX animation (tile and palette animations, sounds, flags). */
static void process_gfx_anims(void) {
    GFXAnimState *states = (GFXAnimState *)eGFXAnimStates;

    for (u32 i = 0; i < NUM_GFX_ANIMS; i++) {
        if (states[i].IsActive != 0) {
            step_gfx_anim(&states[i]);
        }
    }
}

/* ProcessGFXAnims() -> nothing (r4-r12 preserved) */
Next ProcessGFXAnims(void) {
    process_gfx_anims();
    RETURN_TO_CALLER();
}

/* ── sprite_QueueAnimFrameGfxUpload_8001C44 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

/* Queue the graphics upload for one animation frame: the source is the first
 * word of the anim data (its next-params pointer), the destination and size
 * come from the anim state's first two params. */
void queue_anim_frame_gfx_upload(const u32 *anim_data, const GFXAnimState *anim_state) {
    u32 src_addr = anim_data[0];
    u32 dest_addr = anim_state->ScriptParam0;
    u32 transfer_size = anim_state->Param1;

    queue_eight_word_transfer(src_addr, dest_addr, transfer_size);
}

/* sprite_QueueAnimFrameGfxUpload_8001C44(r0 = anim data, r7 = anim state) */
Next sprite_QueueAnimFrameGfxUpload_8001C44(void) {
    queue_anim_frame_gfx_upload(G(u32, R0), G(GFXAnimState, R7));
    RETURN_TO_CALLER();
}

/* ── sub_8001C52 ── */
void redraw_window_cells(MapTilesState200be70 *map_state);

enum { MAP_TILE_PALETTE_MASK = 0xF000 };

/* The layers' offsets follow the first word of the tilemap. */
static u8 *tilemap_layer(u32 layer) {
    const u32 *header = (const u32 *)eMapTilesState200be70.TilemapPtr;
    return (u8 *)header + header[1 + layer];
}

/* Graphics animation command: change CopyCount tiles of a layer, which keep their palette, and draw the window again. */
void change_map_tiles(const MapTileChange *change, GFXAnimState *state) {
    u8 *layer = tilemap_layer(state->Param3);
    s32 changes_left = state->CopyCount;

    do {
        u16 *tile = (u16 *)(layer + change->offset);
        *tile = (*tile & MAP_TILE_PALETTE_MASK) | change->tile;
        change++;
        changes_left--;
    } while (changes_left > 0);

    redraw_window_cells(&eMapTilesState200be70);
    state->IsActive = 0;
}

/* sub_8001C52(r0 = the tiles to change, r7 = animation state) -> r5 = the map's tile state */
Next sub_8001C52(void) {
    u32 caller_r4 = R4, state = R7;
    change_map_tiles(G(MapTileChange, R0), G(GFXAnimState, state));
    R4 = caller_r4;
    R7 = state;
    R5 = A_eMapTilesState200be70;
    RETURN_TO_CALLER();
}

/* ── gfx_renderAnimTileSheet_8001C94 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void copy_words_8(const u32 *src, u32 *dst);
void reorder_eight_words(const u32 *src, u32 *dst);
void copy_words_reversed(u32 *src, u32 *dst);
RotateTileResult rotate_tile_180(u32 *src, u32 *dest);

enum {
    TILE_INDEX_MASK = 0x3FF, /* low 10 bits of a descriptor: tile number */
    TILE_TYPE_SHIFT = 10,    /* top 6 bits of a descriptor: decoder type */
    TILE_BYTES_SHIFT = 5,    /* 32 bytes per 8x8 4bpp tile */
    TILE_WORDS = 8,

    /* decoder types, as byte offsets into the original's jump table */
    TILE_COPY = 0,
    TILE_FLIP_HORIZONTAL = 4,
    TILE_FLIP_VERTICAL = 8,
    TILE_ROTATE_180 = 0xC
};

/* Render one frame of a GFX animation tile sheet: walk the frame's tile
 * descriptor list, decode each tile by its type into the slot's EWRAM scratch
 * buffer, then queue a word-aligned copy of the whole scratch sheet to the
 * state's destination. */
void render_anim_tile_sheet(const AnimTileSheetFrame *frame, GFXAnimState *state) {
    const u16 *tiles = frame->tiles;

    /* EWRAM scratch buffer selected by the state's slot index */
    u32 *scratch = off_8001AB8[state->Param3];

    /* base address of this animation's tile graphics */
    u8 *tile_base = state->ScriptParam0Bytes;

    /* The body always runs once, even when the descriptor list is empty. */
    s32 i = 0;
    do {
        u16 descriptor = tiles[i];
        u32 tile_offset = (descriptor & TILE_INDEX_MASK) << TILE_BYTES_SHIFT;
        u32 type_offset = (descriptor >> TILE_TYPE_SHIFT) << 2;
        u32 *tile = (u32 *)(tile_base + tile_offset);

        switch (type_offset) {
        case TILE_COPY:
            copy_words_8(tile, scratch);
            break;
        case TILE_FLIP_HORIZONTAL:
            reorder_eight_words(tile, scratch);
            break;
        case TILE_FLIP_VERTICAL:
            copy_words_reversed(tile, scratch);
            break;
        case TILE_ROTATE_180:
            rotate_tile_180(tile, scratch);
            break;
        default: /* no decoder: outside the table */
            break;
        }

        scratch += TILE_WORDS;
        i++;
    } while (i < state->CopyCount);

    /* Queue the copy of the finished sheet. The slot index is read again, as
     * in the original. */
    queue_eight_word_transfer((uintptr_t)off_8001AB8[state->Param3], state->Param1,
                              state->CopyCount << TILE_BYTES_SHIFT);
}

/* gfx_renderAnimTileSheet_8001C94(r0 = *GFXAnimDataNext, r7 = *GFXAnimState) */
Next gfx_renderAnimTileSheet_8001C94(void) {
    render_anim_tile_sheet(G(AnimTileSheetFrame, R0), G(GFXAnimState, R7));
    RETURN_TO_CALLER();
}

/* ── buildGFXAnimFrame_8001CFC ── */
/* buildGFXAnimFrame_8001CFC (08001CFC-08001D64, bn6f).
 * Each 16-bit entry in the anim data list picks a 64-byte source block (bits 0-9,
 * counted from ScriptParam0) and a copy handler (bits 10-15).
 * The handler writes into the frame buffer slot, which advances by one block per entry.
 * Then the whole frame is queued as one GFX transfer. */

enum {
    ENTRY_BLOCK_MASK = 0x3FF,
    ENTRY_HANDLER_SHIFT = 10,
    BLOCK_WORDS_COUNT = 16,

    /* byte offsets into the copy handler table */
    HANDLER_COPY = 0,
    HANDLER_BYTE_REVERSED = 4,
    HANDLER_FLIPPED_VERTICALLY = 8,
    HANDLER_REVERSED_MASKED = 12
};

/* One 64-byte block of tile graphics. */
typedef struct {
    u32 words[BLOCK_WORDS_COUNT];
} AnimTileBlock;

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 copy_64_bytes(u32 *dst, const u32 *src);
u32 byte_reverse_block(u32 *src, u32 *dst);
void copy_reversed_halves(const FlipTilePair *src, FlipTilePair *dst);
void convert_and_store_block(u32 mask_a, u32 mask_b, u32 *src, u32 *dst);

/* Frame buffer slot for this state, from the table indexed by Param3. */
static AnimTileBlock *frame_buffer_slot(const GFXAnimState *state) {
    return (AnimTileBlock *)off_8001AB8[state->Param3];
}

/* Builds the frame block by block, then queues it for transfer to Param1. */
void build_gfx_anim_frame(const AnimFrameData *anim_data, const GFXAnimState *state) {
    const u16 *entries = anim_data->entries;
    AnimTileBlock *dest = frame_buffer_slot(state);
    AnimTileBlock *src_blocks = (AnimTileBlock *)state->ScriptParam0Bytes;
    s32 i = 0;

    /* The loop body always runs at least once. The limit is re-read each pass. */
    do {
        u32 entry = entries[i];
        u32 handler_offset = (entry >> ENTRY_HANDLER_SHIFT) << 2;
        u32 block_index = entry & ENTRY_BLOCK_MASK;
        AnimTileBlock *src = &src_blocks[block_index];

        switch (handler_offset) {
        case HANDLER_COPY:
            copy_64_bytes(dest->words, src->words);
            break;
        case HANDLER_BYTE_REVERSED:
            byte_reverse_block(src->words, dest->words);
            break;
        case HANDLER_FLIPPED_VERTICALLY:
            copy_reversed_halves((const FlipTilePair *)src, (FlipTilePair *)dest);
            break;
        case HANDLER_REVERSED_MASKED:
            /* the two masks are the handler offset and the source byte offset */
            convert_and_store_block(handler_offset, block_index * sizeof(AnimTileBlock), src->words, dest->words);
            break;
        default:
            break; /* past the end of the handler table: out of domain */
        }
        dest++;
    } while (++i < state->CopyCount);

    /* Queue the built frame from the buffer slot (looked up again) to Param1. */
    queue_eight_word_transfer((uintptr_t)frame_buffer_slot(state), state->Param1,
                              state->CopyCount * sizeof(AnimTileBlock));
}

Next buildGFXAnimFrame_8001CFC(void) {
    build_gfx_anim_frame(G(AnimFrameData, R0), G(GFXAnimState, R7));
    RETURN_TO_CALLER();
}

/* ── gfx_copy32ByteBlock_8001D64 ── */
enum {
    WORDS_PER_BLOCK = 8 /* one 0x20-byte graphics block */
};

/* Copy one 32-byte graphics block from src to dst, one word at a time.
 * Each word is read before it is written, as in the original, so overlapping
 * blocks behave the same. */
void copy_words_8(const u32 *src, u32 *dst) {
    for (u32 i = 0; i < WORDS_PER_BLOCK; i++) {
        dst[i] = src[i];
    }
}

/* gfx_copy32ByteBlock_8001D64(r4 = src, r5 = dst); returns via lr */
Next gfx_copy32ByteBlock_8001D64(void) {
    copy_words_8(G(u32, R4), G(u32, R5));
    RETURN_TO_CALLER();
}

/* ── gfx_flipTile4bppHorizontal_8001D86 ── */
/* gfx_flipTile4bppHorizontal_8001D86: mirror one 8x8 4bpp tile horizontally. Each of its eight rows is one word
 * of eight pixels (nibbles), so reversing the nibble order of each word flips the tile. */

#define TILE_ROWS_gfx_flipTile4bppHorizontal_8001D86 8

#define HIGH_BYTES_MASK_gfx_flipTile4bppHorizontal_8001D86 0xFF00FF00u
#define LOW_BYTES_MASK                                     0x00FF00FFu
#define HIGH_NIBBLES_MASK                                  0xF0F0F0F0u
#define LOW_NIBBLES_MASK                                   0x0F0F0F0Fu

/* Swap the two bytes inside each 16-bit half of a word. */
static u32 swap_bytes_in_halfwords(u32 w) {
    return ((w & HIGH_BYTES_MASK_gfx_flipTile4bppHorizontal_8001D86) >> 8) | ((w & LOW_BYTES_MASK) << 8);
}

/* Rotate a word right by 16 bits, exchanging its two halfwords. */
static u32 rotate_right_16(u32 w) {
    return (w >> 16) | (w << 16);
}

/* Swap the two nibbles inside each byte of a word. */
static u32 swap_nibbles_in_bytes(u32 w) {
    return ((w & HIGH_NIBBLES_MASK) >> 4) | ((w & LOW_NIBBLES_MASK) << 4);
}

/* Copy a tile's rows from src to dst, reversing the pixel order within each row. */
void reorder_eight_words(const u32 *src, u32 *dst) {
    u32 row;

    for (row = 0; row < TILE_ROWS_gfx_flipTile4bppHorizontal_8001D86; row++) {
        u32 halves_swapped = rotate_right_16(swap_bytes_in_halfwords(src[row]));
        dst[row] = swap_nibbles_in_bytes(halves_swapped);
    }
}

Next gfx_flipTile4bppHorizontal_8001D86(void) {
    reorder_eight_words(G(u32, R4), G(u32, R5));
    RETURN_TO_CALLER();
}

/* ── gfx_copyTileVFlip_8001EAE ── */
enum {
    TILE_ROWS_sub_8001EAE = 8 /* an 8x8 4bpp tile is eight words, one per pixel row */
};

/* Copy one 4bpp tile with its rows in reverse order, mirroring it vertically. Each row is loaded and
 * then stored in turn, so overlapping buffers behave as in the original. */
void copy_words_reversed(u32 *src, u32 *dst) {
    for (u32 row = 0; row < TILE_ROWS_sub_8001EAE; row++) {
        dst[TILE_ROWS_sub_8001EAE - 1 - row] = src[row];
    }
}

Next gfx_copyTileVFlip_8001EAE(void) {
    copy_words_reversed(G(u32, R4), G(u32, R5));
    RETURN_TO_CALLER();
}

/* ── gfx_rotateTile4bpp180_8001ED0 ── */
#define TILE_ROWS        8
#define HIGH_BYTES_MASK  0xFF00FF00u
#define HIGH_PIXELS_MASK 0xF0F0F0F0u

/* What the original leaves behind in registers after the last row. */

/* Copy a 4bpp 8x8 tile rotated by 180 degrees: rows go in bottom-to-top order
 * and the eight pixels of each row are mirrored. */
RotateTileResult rotate_tile_180(u32 *src, u32 *dest) {
    RotateTileResult result;
    u32 i;

    for (i = 0; i < TILE_ROWS; i++) {
        u32 row = src[i];

        /* reverse the four bytes: swap within halfwords, then swap halfwords */
        row = ((row & HIGH_BYTES_MASK) >> 8) | ((row & (HIGH_BYTES_MASK >> 8)) << 8);
        row = (row >> 16) | (row << 16);

        /* swap the two pixels inside each byte */
        result.lastHighPixels = row & HIGH_PIXELS_MASK;
        result.lastLowPixels = (row & (HIGH_PIXELS_MASK >> 4)) << 4;
        result.lastRow = (result.lastHighPixels >> 4) | result.lastLowPixels;

        dest[(TILE_ROWS - 1 - i)] = result.lastRow;
    }
    return result;
}

/* gfx_rotateTile4bpp180_8001ED0(r4 = source tile, r5 = destination tile) -> r0, r2, r3, r8, r9, nz, c */
/* register form: C must be cleared while V stays untouched, and SET_FLAGS_CMP and
 * SET_FLAGS_ADD both overwrite V, so C is written on its own. */
Next gfx_rotateTile4bpp180_8001ED0(void) {
    RotateTileResult result = rotate_tile_180(G(u32, R4), G(u32, R5));
    R2 = result.lastHighPixels;
    R3 = result.lastLowPixels;
    R8 = HIGH_BYTES_MASK;
    R9 = HIGH_PIXELS_MASK;
    cpu.c = 0; /* the last left shift only ever pushes out a masked-off (zero) bit */
    SET_FLAGS_NZ(R0 = result.lastRow);
    RETURN_TO_CALLER();
}

/* ── copyStruct_64bytes_8002000 ── */
enum { COPY_WORD_COUNT = 16 }; /* a 64-byte structure, in words */

/* Copy one 64-byte (16-word) structure from src to dst, word by word.
 * Returns the last word of the source, re-read after the copy. */
u32 copy_64_bytes(u32 *dst, const u32 *src) {
    for (u32 word = 0; word < COPY_WORD_COUNT; word++) {
        dst[word] = src[word];
    }
    return src[COPY_WORD_COUNT - 1]; /* last word, re-read after the copy */
}

Next copyStruct_64bytes_8002000(void) {
    R0 = copy_64_bytes(G(u32, R5), G(u32, R4));
    RETURN_TO_CALLER();
}

/* ── gfx_copy16WordsByteReversed_8002042 ── */
enum {
    BLOCK_WORDS = 16, /* one block is 64 bytes */
    WORD_BYTE1_MASK = 0x0000FF00,
    WORD_BYTE2_MASK = 0x00FF0000
};

/* Swap the four bytes of one 32-bit word (a full byte reversal). */
static u32 byte_reverse32(u32 w) {
    return (w >> 24) | ((w >> 8) & WORD_BYTE1_MASK) | ((w << 8) & WORD_BYTE2_MASK) | (w << 24);
}

/* Copy a block of words from src to dst, byte-reversing each one and keeping it
 * at the same offset. Each word is loaded and stored before the next one.
 * Returns the last word stored. */
u32 byte_reverse_block(u32 *src, u32 *dst) {
    u32 out = 0;
    for (u32 i = 0; i < BLOCK_WORDS; i++) {
        out = byte_reverse32(src[i]);
        dst[i] = out;
    }
    return out;
}

Next gfx_copy16WordsByteReversed_8002042(void) {
    u32 result = byte_reverse_block(G(u32, R4), G(u32, R5));
    R1 = BLOCK_WORDS;
    RETURN_TO_CALLER();
}

/* ── gfx_copyTwoTilesFlippedVertically_800218C ── */
/* Layout as this function uses it: two 4bpp 8x8 tiles, one word per pixel row. */
enum { FLIP_TILE_COUNT = 2, FLIP_TILE_ROWS = 8 };

/* Copies two 4bpp tiles from src to dst, flipping each one top to bottom; the tiles keep their places. */
void copy_reversed_halves(const FlipTilePair *src, FlipTilePair *dst) {
    for (u32 tile = 0; tile < FLIP_TILE_COUNT; tile++) {
        for (u32 row = 0; row < FLIP_TILE_ROWS; row++) {
            dst->rows[tile][FLIP_TILE_ROWS - 1 - row] = src->rows[tile][row];
        }
    }
}

Next gfx_copyTwoTilesFlippedVertically_800218C(void) {
    copy_reversed_halves(G(FlipTilePair, R4), G(FlipTilePair, R5));
    RETURN_TO_CALLER();
}

/* ── gfx_copy16WordsReversedMasked_80021CE ── */
enum {
    BLOCK_WORDS_sub_80021CE = 16,
    GROUP_WORDS = 8 /* word order is reversed within each group of this size */
};

/* Swap the two 16-bit halves of a word. */
static u32 swap_half_words(u32 value) {
    return (value >> 16) | (value << 16);
}

/* Shift the bytes of one word: the bits selected by mask_a move down 8 bits,
 * the bits selected by mask_b move up 8 bits, then the halves are swapped. */
static u32 blend_bytes(u32 word, u32 mask_a, u32 mask_b) {
    u32 shifted_down = (word & mask_a) >> 8;
    u32 shifted_up = (word & mask_b) << 8;
    return swap_half_words(shifted_down | shifted_up);
}

/* Convert the words of the block at src and store them into the block at dst,
 * writing each group of words in reverse order. */
void convert_and_store_block(u32 mask_a, u32 mask_b, u32 *src, u32 *dst) {
    for (u32 i = 0; i < BLOCK_WORDS_sub_80021CE; i++) {
        u32 word = src[i];
        dst[i ^ (GROUP_WORDS - 1)] = blend_bytes(word, mask_a, mask_b);
    }
}

/* r1 ends as the rotate amount 0x10. */
Next gfx_copy16WordsReversedMasked_80021CE(void) {
    convert_and_store_block(R2, R3, G(u32, R4), G(u32, R5));
    R1 = 0x10;
    RETURN_TO_CALLER();
}

/* ── sprite_gfxAnimState_GotoNext_8002310 ── */
u32 set_palette_slot(Palette20097a0 *slot, u32 priority, u32 source, u32 color_count, u32 palette_ptr);

/* The top bit of the next-step word is not part of the value handed to the palette fill. */
static const u32 NEXT_PARAM_VALUE_MASK = 0x7FFFFFFF;

/* Advance a GFX animation state to its next step: take the next-step value from the
 * first word of the next-animation data and fill the software palette slot chosen by
 * the state's index, using the state's parameters. */
void gfxAnimState_gotoNext(const u32 *animDataNext, const GFXAnimState *animState) {
    u32 source = *animDataNext & NEXT_PARAM_VALUE_MASK;
    u32 priority = (u8)animState->ScriptParam0; /* only the low byte is used */
    u32 colorCount = animState->CopyCount;
    Palette20097a0 *slot = (Palette20097a0 *)ePalette20097a0 + animState->Index;
    u32 palettePtr = animState->Param1;

    set_palette_slot(slot, priority, source, colorCount, palettePtr);
}

/* sprite_gfxAnimState_GotoNext_8002310 (r0 = GFXAnimDataNext, r7 = GFXAnimState; r4 preserved).
 * The c/v flags are clobbered by this function, so no flag setting is needed here. */
Next sprite_gfxAnimState_GotoNext_8002310(void) {
    gfxAnimState_gotoNext(G(u32, R0), G(GFXAnimState, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_playFrameSound ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool z;
    bool n;
    bool c;
    bool v;
} call_PlaySoundEffect_result;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result){
        (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0,
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

/* sprite_playFrameSound: plays the sound attached to the current animation frame.
 * ParamNext (offset 0) holds a sound id; a negative value means this frame has no sound.
 * The loaded id is the result on both paths. The flags come from comparing the id with 0
 * when there is no sound, or from PlaySoundEffect when there is one. */

void play_frame_sound(u32 *param_next_addr, u32 sound_param) {
    s32 sound_id = *param_next_addr;

    if (sound_id < 0) {
        /* No sound this frame: flags are those of comparing the id with 0. */
        return;
    }

    call_PlaySoundEffect(sound_id, sound_param);
}

Next sprite_playFrameSound(void) {
    play_frame_sound(G(u32, R0), R2);
    RETURN_TO_CALLER();
}

/* ── sprite_setOrClearEventFlag ── */
EventFlagByte story_flag_set(u32 flag);
EventFlagByte story_flag_clear(u32 flag);

/* Sets or clears the event flag named by an entry's 32-bit flag word.
 * A negative word means clear: the sign bit is dropped and the low 31 bits name the flag.
 * Otherwise the word itself names the flag to set. Returns the flag's byte as the flag call reports it. */
EventFlagByte apply_sprite_event_flag(const u32 *flagWord) {
    u32 entryWord = *flagWord;
    if ((s32)entryWord >= 0) {
        return story_flag_set(entryWord);
    }
    return story_flag_clear((entryWord << 1) >> 1);
}

Next sprite_setOrClearEventFlag(void) {
    EventFlagByte flagByte = apply_sprite_event_flag(G(u32, R0));
    cpu.c = 0;
    cpu.v = 0;
    RETURN_TO_CALLER();
}

/* ── LoadGFXAnims ── */
void load_gfx_anim(const Rec_load_gfx_anim_script *script);

/* LoadGFXAnims: walks a list of GFXAnimScript pointers, loading each one, until it reaches a negative
 * (terminator) entry. Returns the terminator. */
u32 load_gfx_anim_list(u32 *gfxAnimList) {
    u32 *entry = gfxAnimList;

    /* an entry is a script's address or the terminator */
    for (; (s32)*entry >= 0; entry++) {
        load_gfx_anim((const Rec_load_gfx_anim_script *)(uintptr_t)*entry);
    }
    return *entry;
}

/* LoadGFXAnims(r0 = gfx_anim_data_arr). Every list has an entry, and loading one leaves the
 * caller's r8, r9 and r12 in r1 to r3. */
Next LoadGFXAnims(void) {
    load_gfx_anim_list(G(u32, R0));
    R1 = R8;
    R2 = R9;
    R3 = R12;
    RETURN_TO_CALLER();
}

/* ── zeroFill_e20097A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_e20097A0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size of the palette buffer that zeroFill_e20097A0 clears. */
#define PALETTE_BUFFER_BYTES 0x108

/* Clear the ePalette20097a0 buffer to zero, one word at a time. */
void zero_fill_palette_buffer(void) {
    call_ZeroFillByWord_zeroFill_e20097A0(A_ePalette20097a0, PALETTE_BUFFER_BYTES);
}

/* zeroFill_e20097A0: no register inputs or outputs; returns to LR. */
Next zeroFill_e20097A0(void) {
    zero_fill_palette_buffer();
    RETURN_TO_CALLER();
}
