/*
 * battle/chip_select_list_screen.c
 * UNSURE: A chip list screen with names, counts and a preview, run inside the battle scene.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── getEventFlagList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void fill_bytes_down(u8 *buffer, u32 count, u8 value);
/* generated wrapper: ByteFill calls its typed function fill_bytes_down directly (C values, no guest registers) */
static inline void call_ByteFill(u8 *buffer, u32 count, u32 value) {
    fill_bytes_down(buffer, count, (u8)value);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_getEventFlagList(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

#define EVENT_FLAG_LIST_SLOTS 0x1B  /* number of entries in the flag table and the list */
#define EVENT_FLAG_LIST_BASE  0x197 /* flag that is listed as ID 1 */
#define EVENT_FLAG_LIST_BYTES (EVENT_FLAG_LIST_SLOTS * sizeof(u16)) /* size of the halfword list in bytes */
#define EVENT_FLAG_EMPTY_BYTE 0xFF /* fill byte: two of them make an empty 0xFFFF slot */

/* Build a list of which of 27 event flags are set. Each flag has its own halfword slot
 * in `list`: a set flag stores its 1-based ID, a clear one leaves the slot at 0xFFFF.
 * Returns the number of slots (not the number of flags that are set). */
u32 get_event_flag_list(u8 *list) {
    u16 *slots = (u16 *)list;
    u32 slot;

    call_ByteFill(list, EVENT_FLAG_LIST_BYTES, EVENT_FLAG_EMPTY_BYTE);

    for (slot = 0; slot < EVENT_FLAG_LIST_SLOTS; slot++) {
        /* the flag numbers are a word table in ROM */
        const u32 *flag_entry = &byte_802B2E0[slot];

        if (!call_TestEventFlag_getEventFlagList(*flag_entry)) { /* Z clear when the flag is set */
            slots[slot] = *flag_entry - EVENT_FLAG_LIST_BASE + 1;
        }
    }

    return slot;
}

/* getEventFlagList(r0 = halfword list to fill) -> r0 = slot count */
Next getEventFlagList(void) {
    R0 = get_event_flag_list(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── battle_renderChipSelectNames ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_battle_renderChipSelectNames(u32 text_base, u32 entry_index,
                                                                           u32 work_buffer, u32 vram_dest, u32 width,
                                                                           u32 lines, u32 glyph_tiles,
                                                                           u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

#define CHIP_NAME_ROWS     5
#define CHIP_NAME_GFX_SIZE 0x280 /* bytes of tile graphics per name */
#define CHIP_NAME_VRAM     0x6008E00
#define CHIP_NAME_NONE     0xFFFF /* empty slot in the chip list */
#define NO_MARKED_ROW      0xFF
#define NAME_COLOR_NORMAL  0x8
#define NAME_COLOR_MARKED  0xC

enum {
    EMPTY_SLOT_TEXT_INDEX = 0x29, /* text entry shown for an empty slot */
    CHIP_RECORD_HALFWORDS = 4,    /* size of one chip's record in byte_802B5FC */
    CHIP_RECORD_VALUE = 2,        /* halfword of the record checked against the limit */
    CHIP_TOTAL_LIMIT = 50,        /* a higher total marks the name */
    NAME_RENDER_WIDTH = 0xA       /* width argument of the text renderer */
};

/* Caller's registers that the text renderer's arguments overwrite. */
typedef struct {
    u32 r4, r5, r6, r7;
} ChipNamesSavedRegs;

/* Draw the names of the five chips visible in the chip list.
 * chip_ids: u16 chip list; gfx_buffer: RAM buffer for the rendered names;
 * menu: list state (+0x24 scroll position, +0x10/+0x11 marked entries,
 * +0x12 amount added to each chip's value before the limit check). */
void render_chip_select_names(u16 *chip_ids, u32 gfx_buffer, Rec_render_chip_select_names_menu *menu) {
    for (u32 row = 0; row < CHIP_NAME_ROWS; row++) {
        u32 color = NAME_COLOR_NORMAL;
        u32 list_index = row + menu->unk_24;

        /* The second marked entry only counts if the first one is set. */
        u32 marked = menu->unk_10;
        if (marked != NO_MARKED_ROW) {
            if (list_index == marked) {
                color = NAME_COLOR_MARKED;
            } else {
                marked = menu->unk_11;
                if (marked != NO_MARKED_ROW && list_index == marked) {
                    color = NAME_COLOR_MARKED;
                }
            }
        }

        u32 chip = chip_ids[list_index];
        u32 text_script;
        u32 text_index;
        if (chip == CHIP_NAME_NONE) {
            text_script = A_TextScript8736D74;
            text_index = EMPTY_SLOT_TEXT_INDEX;
            color = NAME_COLOR_MARKED;
        } else {
            /* chips whose total goes over the limit get the marked color too */
            u32 total = byte_802B5FC[chip * CHIP_RECORD_HALFWORDS + CHIP_RECORD_VALUE] + (u32)menu->unk_12;
            if (total > CHIP_TOTAL_LIMIT) {
                color = NAME_COLOR_MARKED;
            }
            text_index = byte_802B3F8[chip];
            text_script = A_TextScriptVirusChipNames;
        }

        u32 gfx_offset = row * CHIP_NAME_GFX_SIZE;
        call_renderTextGfx_8045F8C_battle_renderChipSelectNames(text_script, text_index, gfx_buffer + gfx_offset,
                                                                CHIP_NAME_VRAM + gfx_offset, NAME_RENDER_WIDTH, 1,
                                                                A_dword_86B7AE0, color);
    }
}

/* battle_renderChipSelectNames(r0 = chip list, r1 = gfx buffer, r5 = menu state) */
Next battle_renderChipSelectNames(void) {
    ChipNamesSavedRegs saved = {R4, R5, R6, R7};
    render_chip_select_names(G(u16, R0), R1, G(Rec_render_chip_select_names_menu, R5));
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── queueBcdDigitTiles ── */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);

enum {
    BCD_NUMBER_ROWS = 3,        /* numbers shown per list entry */
    BCD_TABLE_ENTRY_STRIDE = 4, /* table halfwords per list entry id */
    BCD_TOP_DIGIT_SHIFT = 12,   /* bit position of the thousands digit */
    BCD_DIGIT_BITS = 4,
    BCD_DIGIT_MASK = 0xF,
    BCD_TILE_BYTES = 0x20,    /* one 4bpp 8x8 tile */
    BCD_BLANK_TILE = 10,      /* tile after digits 0-9 */
    BCD_EMPTY_ENTRY = 0xFFFF, /* list slot with nothing in it */
    BCD_DIGIT_VRAM = 0x6009A80,
    BCD_GFX_COPY_TYPE = 3 /* word-aligned graphics copy */
};

/* How far the drawing got, and what the last tile copy left behind. */

/* Draw the three 4-digit numbers of the selected list entry into VRAM.
 * digit_tiles: graphics for 0-9 followed by a blank tile.
 * entry_list:  u16 entry ids.
 * menu:        holds the list position as two halfwords. */
BcdTilesResult draw_bcd_digit_rows(u32 digit_tiles, u16 *entry_list, S20364C0 *menu) {
    BcdTilesResult result = {0};
    u32 tile_count = 0;
    u32 row = 0;

    do {
        u32 index = menu->ScrollTop + menu->Unk_20;
        u32 entry = entry_list[index];
        u32 bcd = 0;
        bool digit_shown = false;
        s32 shift;

        if (entry != BCD_EMPTY_ENTRY) {
            u32 number = byte_802B5FC[entry * BCD_TABLE_ENTRY_STRIDE + row];

            bcd = bcd_convert_memory_bcdConvert(number, 0, 0).packed_digits;
        }

        /* Most significant digit first; leading zeros are blank, the ones digit always shows. */
        for (shift = BCD_TOP_DIGIT_SHIFT; shift >= 0; shift -= BCD_DIGIT_BITS) {
            u32 tile = (bcd >> shift) & BCD_DIGIT_MASK;

            if (tile == 0 && !digit_shown && shift != 0) {
                tile = BCD_BLANK_TILE;
            } else {
                digit_shown = true;
            }

            result.last_dest = BCD_DIGIT_VRAM + tile_count * BCD_TILE_BYTES;
            result.last_copy = queue_gfx_transfer_QueueWordAlignedGFXTransfer(
                digit_tiles + tile * BCD_TILE_BYTES, result.last_dest, BCD_TILE_BYTES, BCD_GFX_COPY_TYPE);
            tile_count++;
        }
        row++;
    } while (row < BCD_NUMBER_ROWS);

    result.rows = row;
    return result;
}

/* Draw the selected entry's numbers. Returns the number of rows drawn. */
u32 queue_bcd_digit_tiles(u32 digit_tiles, u16 *entry_list, S20364C0 *menu) {
    return draw_bcd_digit_rows(digit_tiles, entry_list, menu).rows;
}

/* queueBcdDigitTiles(r0 = digit tile graphics, r1 = entry list, r5 = menu state) */
Next queueBcdDigitTiles(void) {
    u32 saved_r4 = R4; /* the original restores r4 */
    BcdTilesResult result = draw_bcd_digit_rows(R0, G(u16, R1), G(S20364C0, R5));
    R2 = BCD_TILE_BYTES;
    R3 = result.last_copy.count_address_or_queue_word;
    R4 = saved_r4;
    SET_FLAGS_CMP(result.rows, BCD_NUMBER_ROWS);
    RETURN_TO_CALLER();
}

/* ── sprite_initSequentialIndices ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

#define SEQ_ROWS        5
#define SEQ_COLS        10    /* entries per half-row */
#define SEQ_TILES_BYTES 0xC80 /* 100 tiles of 0x20 bytes, one per entry */

/* Blank the tile graphics, then point two side-by-side 10x5 blocks of the tilemap
 * at consecutive tile numbers. The numbers alternate left/right along each row. */
void init_sequential_indices(SequentialTilemap *tilemap, u32 first_tile, u32 tile_gfx) {
    /* The shared signature passes the buffer address as a number, so it is converted here. */
    SequentialTilemap *map = tilemap;
    u32 tile = first_tile;

    call_ZeroFillByEightWords(tile_gfx, SEQ_TILES_BYTES);

    for (s32 row = 0; row < SEQ_ROWS; row++) {
        SequentialHalfRow *left = &map->rows[row][0];
        SequentialHalfRow *right = &map->rows[row][1];

        for (s32 col = 0; col < SEQ_COLS; col++) {
            left->entries[col] = tile++;
            right->entries[col] = tile++;
        }
    }
}

/* sprite_initSequentialIndices(r0 = tilemap buffer, r1 = first tile number, r2 = tile graphics) */
Next sprite_initSequentialIndices(void) {
    init_sequential_indices(G(SequentialTilemap, R0), R1, R2);
    RETURN_TO_CALLER();
}

/* ── tilemap_writeTileBlock4x3_802B51C ── */
enum {
    TILE_BLOCK_FIRST_ENTRY = (0xA + 0x1A4) / 2, /* first entry of the block within the buffer */
    TILE_BLOCK_ROWS = 3,
    TILE_BLOCK_COLUMNS = 4,
    TILEMAP_ROW_ENTRIES = 0x3C / 2 /* entries between rows */
};

/* Draw a 4x3 block of consecutive tile entries into the tilemap buffer,
 * starting with `tile` and counting up left to right, top to bottom.
 * The bottom row sits one column to the left of the two above it. */
void write_tile_block(u16 *tilemap, u32 tile) {
    u16 *rowEntries = &tilemap[TILE_BLOCK_FIRST_ENTRY];

    for (s32 row = 0; row < TILE_BLOCK_ROWS; row++) {
        for (s32 column = 0; column < TILE_BLOCK_COLUMNS; column++) {
            rowEntries[column] = tile;
            tile++;
        }

        rowEntries += TILEMAP_ROW_ENTRIES;
        if (row == 1) {
            rowEntries--; /* shift the bottom row left by one entry */
        }
    }
}

/* tilemap_writeTileBlock4x3_802B51C(r0 = tilemap buffer, r1 = first tile entry) */
Next tilemap_writeTileBlock4x3_802B51C(void) {
    write_tile_block(G(u16, R0), R1);
    RETURN_TO_CALLER();
}

/* ── submenu_cancelEntryOnB ── */
void subtract_lookup_value(u32 slot, S20364C0 *object);
void render_chip_select_names(u16 *chip_ids, u32 gfx_buffer, Rec_render_chip_select_names_menu *menu);
BcdTilesResult draw_bcd_digit_rows(u32 digit_tiles, u16 *entry_list, S20364C0 *menu);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* B button bit in the joypad's held-keys halfword. */
#define CANCEL_KEY_B 2

enum {
    SUBMENU_NO_ENTRY = 0xFF, /* marks an empty entry slot */
    DIGIT_TILE_BYTES = 0x20  /* size of one digit glyph copy, passed on to the sound call */
};

/* On B, cancel the most recently filled entry slot of the submenu:
 * undo its value, empty the slot, redraw the names and digits, and play the exit sound.
 * Does nothing if B isn't held or both slots are already empty. */
void cancel_submenu_entry(S20364C0 *menu) {
    Joypad *joypad = eToolkit.JoypadPtr;
    u8 *entry;

    if (!(joypad->LowSensitivityHeld & CANCEL_KEY_B)) {
        return;
    }

    /* The two entry slots share their bytes with these members.
     * The second slot is cancelled first, then the first. */
    entry = &menu->TargetTableIndex;
    if (*entry == SUBMENU_NO_ENTRY) {
        entry = &menu->ScrollPending;
        if (*entry == SUBMENU_NO_ENTRY) {
            return;
        }
    }

    subtract_lookup_value(*entry, menu);
    *entry = SUBMENU_NO_ENTRY;

    render_chip_select_names(unk_2031000, A_decomp_2032000, (Rec_render_chip_select_names_menu *)menu);
    draw_bcd_digit_rows(A_unk_2030E60, unk_2031000, menu);

    play_sound_effect(SOUND_EXIT_SUBMENU, DIGIT_TILE_BYTES);
}

/* submenu_cancelEntryOnB(r5 = submenu state, r10 = toolkit) */
Next submenu_cancelEntryOnB(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    cancel_submenu_entry(G(S20364C0, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_subtractLookupValue ── */
/* Each 8-byte record of byte_802B5FC is four u16 entries. The amount is the
 * record's halfword at byte +4, which is entry 2 of the record. */
enum {
    LOOKUP_RECORD_HALFWORDS = 4,
    LOOKUP_AMOUNT_HALFWORD = 2,
};

/* Subtract a table amount from the object's value byte (wraps at 8 bits).
 * `slot` picks a halfword ID in unk_2031000; that ID picks a record in
 * byte_802B5FC, whose amount entry is the value subtracted. */
void subtract_lookup_value(u32 slot, S20364C0 *object) {
    u32 record_id = unk_2031000[slot];
    u32 amount = byte_802B5FC[record_id * LOOKUP_RECORD_HALFWORDS + LOOKUP_AMOUNT_HALFWORD];
    u32 value = object->JumpOffset12;

    object->JumpOffset12 = value - amount;
}

/* battle_subtractLookupValue(r0 = slot, r5 = object) */
Next battle_subtractLookupValue(void) {
    subtract_lookup_value(R0, G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── sound_playSfx66 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Play sound effect 0x66 (SOUND_UNK_66). The original is a plain call to
 * PlaySoundEffect, and the caller's sound parameter passes through unchanged. */
void play_sound_effect_66(u32 sound_param) {
    play_sound_effect(SOUND_UNK_66, sound_param);
}

/* sound_playSfx66(r2 = argument) */
Next sound_playSfx66(void) {
    play_sound_effect_66(R2);
    RETURN_TO_CALLER();
}

/* ── chatbox_runEText2030860Script_802B5DC ── */

/* Run text script `script_idx` from the given text script archive in the chatbox. */
void show_chatbox_script(u16 *archive, u32 script_idx) {
    chatbox_runScript_impl(archive, script_idx);
}

/* chatbox_runEText2030860Script_802B5DC(r0 = script index): tail of the chatbox script launcher,
 * running a script of the eTextScript2030860 archive. */
Next chatbox_runEText2030860Script_802B5DC(void) {
    u32 sr4 = R4, sr5 = R5, sr6 = R6, sr7 = R7;
    show_chatbox_script(G(u16, A_eTextScript2030860), R0);
    R4 = sr4;
    R5 = sr5;
    R6 = sr6;
    R7 = sr7;
    RETURN_TO_CALLER();
}

/* ── RunTextScriptBattleRunDialog ── */

/* Run one script from the battle "Run" dialog text archive in the chatbox. */
void run_battle_run_dialog_script(u16 *archive, u32 script_idx) {
    chatbox_runScript_impl(archive, script_idx);
}

/* RunTextScriptBattleRunDialog(r0 = script index) */
Next RunTextScriptBattleRunDialog(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_battle_run_dialog_script(G(u16, A_TextScriptBattleRunDialog), R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_802B6ECEnterWithR6Set_802B6EC ── */
/*
 * sub_802B6ECEnterWithR6Set_802B6EC: Proposed name: battleObject_initOnceThenWaitStep_802B6EC. Sets a first-frame flag and enters the
 * shared step body, so setup runs once and later frames only wait.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0802B6EC-0802B6F2 THUMB, bn6f asm03_0.s:11911). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs nz c v
 * r0 r1 r2 r3 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802B6EC_typed) */
static Next L_sub_802B6ECEnterWithR6Set_802B6EC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0802B6EC: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0802B6EE: mov r6, #1 */
    r6 = 1;
    /* 0802B6F0: b loc_802B6F6 */
    TAIL(loc_802B6F6);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r5, r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_802B6EC_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_802B6ECEnterWithR6Set_802B6EC);
    LR = return_address;
    return R0;
}

/*
 * sub_802B6ECEnterWithR6Set_802B6EC(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> r0. The other results
 * its contract lists (nz c v r1 r2 r3 r5 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_802B6ECEnterWithR6Set_802B6EC(void) {
    R0 = sub_802B6EC_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── submenu_storeHalfwordListRecord ── */
/* Halfword list record at word_2036660: a header (one halfword and two bytes), the index of the
 * last list entry, and a copy of a 0xFFFF-terminated halfword list. */

/* layout as this function uses it; the byte at 0x07 is the header struct's own member */
typedef struct {
    u8 pad_00[4];
    u16 HeaderHalfword;
    u8 HeaderByte6;
    u8 pad_07[1];
    u8 LastIndex;
    u8 pad_09[11];
    u16 List[];
} HalfwordListRecord;

void zero_fill_by_word(u32 dest, u32 size);

enum {
    RECORD_SIZE = 0x20,
    INDEX_BEFORE_FIRST_ENTRY = 0xFF, /* stored as a byte, so the first entry gets index 0 */
    ENTRY_TAG_BITS = 0x1C << 9       /* set on every entry when tagging is requested */
};

#define LIST_TERMINATOR 0xFFFFFFFFu /* a sign-extended 0xFFFF entry */

/* Shared body. A non-zero tag_entries sets the tag bits on every entry.
 * The list is copied up to and including the first entry that reads as the terminator after tagging.
 * list_addr is the game address of list; the result reports where the list ended. */
HalfwordListResult store_halfword_list_record(u32 header_halfword, u32 header_byte6, u32 header_byte7, const s16 *list,
                                              u32 list_addr, u32 tag_entries) {
    HalfwordListRecord *record = (HalfwordListRecord *)&word_2036660;
    u32 tag_bits = 0;
    u32 last_index = INDEX_BEFORE_FIRST_ENTRY;
    u16 *dest = record->List;
    u32 value;
    HalfwordListResult res;

    /* Clear the whole record. */
    zero_fill_by_word(A_word_2036660, RECORD_SIZE);

    if (tag_entries != 0) {
        tag_bits = ENTRY_TAG_BITS;
    }

    /* Fill in the record header. */
    record->HeaderHalfword = header_halfword;
    record->HeaderByte6 = header_byte6;
    word_2036660.unk_07 = header_byte7;

    /* Copy the list, tagging each entry, until the terminator has been written. */
    do {
        last_index++;
        value = *list | tag_bits;
        *dest = value;
        list++;
        list_addr += sizeof(*list);
        dest++;
    } while (value != LIST_TERMINATOR);

    record->LastIndex = last_index;

    res.last_value = value;
    res.list_end = list_addr;
    return res;
}

/* Entry at submenu_storeHalfwordListRecord: the entries are stored untagged. */
Next submenu_storeHalfwordListRecord(void) {
    HalfwordListResult res = store_halfword_list_record(R0, R1, R2, G(const s16, R3), R3, 0);
    R3 = res.list_end;
    RETURN_TO_CALLER();
}

/* Entry at loc_802B6F6: r6 comes from the caller; the shared body's pop is replaced by
 * RETURN_POP_FRAME, which restores r4-r7 from the 20 bytes the caller pushed. */
Next loc_802B6F6(void) {
    HalfwordListResult res = store_halfword_list_record(R0, R1, R2, G(const s16, R3), R3, R6);
    R0 = res.last_value;
    R1 = 0xFFFFFFFFu;
    R2 = 0;
    R3 = res.list_end;
    SET_FLAGS_CMP(R0, R1);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── stateMachine_updateAndDispatch_802B734 ── */
u32 set_state_word_to_4(u32 *state_word);
u32 run_current_step_sub_802B76C(u32 background, u32 tile, u32 held_value);
u32 always_true(void);

/* Selectors of off_802B750 (a byte offset; the ROM words, in order: 0x0802b75d, 0x0802b76d, 0x0802b767). */
enum {
    RUN_STATE_MACHINE_SET_STATE_WORD_TO4 = 0,
    RUN_CHIP_PREVIEW_DISPATCH_STEP = 4,
    RUN_STATE_MACHINE_ALWAYS_TRUE_HANDLER = 8,
};

/* Count the frame and run the handler of the chip preview scene's state. Returns whether the scene is over. */
u32 update_state_machine(u32 background, u32 tile, u32 held_value) {
    ChipPreviewWork *work = (ChipPreviewWork *)&word_2036660;
    work->FrameCount++;
    switch (work->State) {
    case RUN_STATE_MACHINE_SET_STATE_WORD_TO4:
        return set_state_word_to_4((u32 *)work);
    case RUN_CHIP_PREVIEW_DISPATCH_STEP:
        return run_current_step_sub_802B76C(background, tile, held_value);
    case RUN_STATE_MACHINE_ALWAYS_TRUE_HANDLER:
        return always_true();
    default: /* past the handler table */
        return 0;
    }
}

/* stateMachine_updateAndDispatch_802B734(no arguments) */
Next stateMachine_updateAndDispatch_802B734(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R0 = update_state_machine(R2, R3, R7);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── stateMachine_setStateWordTo4_802B75C ── */
enum {
    STATE_SECOND_STEP = 4 /* state word value: jump-table offset of the second step */
};

/* Move the state structure to its second step (the whole state word is written) and return 0. */
u32 set_state_word_to_4(u32 *state_word) {
    *state_word = STATE_SECOND_STEP;
    return 0;
}

/* stateMachine_setStateWordTo4_802B75C(r5 = state structure) -> r0 = 0 */
Next stateMachine_setStateWordTo4_802B75C(void) {
    R0 = set_state_word_to_4(G(u32, R5));
    RETURN_TO_CALLER();
}

/* ── stateMachine_alwaysTrueHandler_802B766 ── */
/* Constant predicate: always answers 1 (true). */
u32 always_true(void) {
    return 1;
}

/* stateMachine_alwaysTrueHandler_802B766() -> r0 = 1 */
Next stateMachine_alwaysTrueHandler_802B766(void) {
    R0 = always_true();
    RETURN_TO_CALLER();
}

/* ── chip_previewDispatchStep_802B76C ── */
KindEffectResult sub_effect_fade_out(SubEffectFadeWork *effect, u32 *fade_params, u32 *dispatch_leftover);
void wait_cross_net_ready(Rec_wait_cross_net_ready_comm *comm);
void chip_anim_folder_cycle(ChipPreviewWork *work);
PreviewWaitResult update_and_wait(ChipPreviewStepObject *object, u32 background, u32 tile);
void show_selected_chip(ChipPreviewWork *preview);
void wait_crossnet_ready_fallback(ChipPreviewWork *state, ScreenFadeResult *fade);
void advance_state_after_fade(u32 *state_word);

/* Selectors of off_802B784 (a byte offset; the ROM words, in order: 0x0802b7a1, 0x0802b7e1, 0x0802b80d, 0x0802b8e1, 0x0802b921, 0x0802b9b9, 0x0802b9d5). */
enum {
    RUN_BATTLE_SUB_EFFECT_FADE_OUT_DISPATCH = 0,
    RUN_COMM_WAIT_CROSS_NET_READY = 4,
    RUN_CHIP_ANIM_FOLDER_CYCLE = 8,
    RUN_CHIP_PREVIEW_PLAY_SOUND_AFTER_DELAY = 12,
    RUN_CHIP_PREVIEW_SHOW_SELECTED_CHIP = 16,
    RUN_COMM_WAIT_CROSS_NET_READY_FALLBACK = 20,
    RUN_CHIP_PREVIEW_WAIT_FOR_FADE_END = 24,
};

/* Run the current step of the chip preview. The selector is a byte offset into the handler table. Returns 0: not finished. */
u32 run_current_step_sub_802B76C(u32 background, u32 tile, u32 held_value) {
    /* what the handlers leave in these is not read after the call */
    u32 fade_params = background;
    u32 dispatch_leftover = 0;
    ChipPreviewWork *work = (ChipPreviewWork *)&word_2036660;
    ScreenFadeResult fade = {0};
    switch (work->Step) {
    case RUN_BATTLE_SUB_EFFECT_FADE_OUT_DISPATCH:
        sub_effect_fade_out((SubEffectFadeWork *)work, &fade_params, &dispatch_leftover);
        break;
    case RUN_COMM_WAIT_CROSS_NET_READY:
        wait_cross_net_ready((Rec_wait_cross_net_ready_comm *)work);
        break;
    case RUN_CHIP_ANIM_FOLDER_CYCLE:
        chip_anim_folder_cycle(work);
        break;
    case RUN_CHIP_PREVIEW_PLAY_SOUND_AFTER_DELAY:
        update_and_wait((ChipPreviewStepObject *)work, background, tile);
        break;
    case RUN_CHIP_PREVIEW_SHOW_SELECTED_CHIP:
        show_selected_chip(work);
        break;
    case RUN_COMM_WAIT_CROSS_NET_READY_FALLBACK:
        wait_crossnet_ready_fallback(work, &fade);
        break;
    case RUN_CHIP_PREVIEW_WAIT_FOR_FADE_END:
        advance_state_after_fade((u32 *)work);
        break;
    default: /* past the handler table */
        break;
    }
    return 0;
}

/* chip_previewDispatchStep_802B76C(no arguments) */
Next chip_previewDispatchStep_802B76C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R0 = run_current_step_sub_802B76C(R2, R3, R7);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_subEffectFadeOutDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_8byte_entry_copy(u32 index);
/* generated wrapper: copy_queue8Bytes calls its typed function queue_8byte_entry_copy directly (C values, no guest registers) */
static inline void call_copy_queue8Bytes(u32 index) {
    queue_8byte_entry_copy(index);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 screen_fade_active_flag(void);
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow);

enum {
    FADE_OUT_TYPE = 0x14,          /* screen fade type started by this step */
    FADE_OUT_SPEED = 8,            /* step value of that fade */
    KIND_EFFECT_FLAG_SET = 0x24,   /* follow-up effect kind when the kind flag is set */
    KIND_EFFECT_FLAG_CLEAR = 0x34, /* follow-up effect kind when the kind flag is clear */
    SUBEFFECT_STATE_FADED = 4      /* sub-effect state after the fade out */
};

/* Start a screen fade on the first frame; once it has finished, fire the
 * follow-up kind effect and move the sub-effect to state 4.
 * Returns the follow-up effect's result; before the effect is fired, only the
 * second member is meaningful (the leftover of the fade start or fade check). */
KindEffectResult sub_effect_fade_out(SubEffectFadeWork *effect, u32 *fade_params, u32 *dispatch_leftover) {
    if (effect->Step == 0) {
        effect->Step = 1;
        call_copy_queue8Bytes(0);
        /* the fade goes into the first fade slot, at offset 0 */
        ScreenFadeResult started = set_screen_fade(FADE_OUT_TYPE, FADE_OUT_SPEED, 0);
        *fade_params = started.fade_params;
        return (KindEffectResult){0, started.slot_offset, 0, 0};
    }

    /* the fade check leaves 0 as its scratch value */
    if (screen_fade_active_flag() != 0) {
        return (KindEffectResult){0, 0, 0, 0};
    }

    u32 kind_flag = effect->KindFlag;
    u32 effect_kind = KIND_EFFECT_FLAG_SET;
    if (kind_flag == 0) {
        effect_kind = KIND_EFFECT_FLAG_CLEAR;
    }

    KindEffectResult dispatched = dispatch_kind_effect(effect_kind, kind_flag, *fade_params, 0, false);
    *dispatch_leftover = 0;

    effect->State = SUBEFFECT_STATE_FADED;
    effect->StepAndNext = 0;
    effect->Timer = 0;
    return dispatched;
}

Next battle_subEffectFadeOutDispatch(void) {
    u32 object = R5, saved6 = R6, saved7 = R7, dispatch_leftover = R4;
    KindEffectResult result = sub_effect_fade_out(G(SubEffectFadeWork, object), &R2, &dispatch_leftover);
    R3 = result.effect_arg3;
    R4 = dispatch_leftover;
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── comm_waitCrossNetReady ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754(void) {
    return check_cross_net_battle_ready(false).status;
}

#define CROSS_NET_READY       2 /* result of the readiness check */
#define CROSS_NET_WAIT_FRAMES 0x14
#define COMM_NEXT_STATE       8

/* Wait until the cross-net battle is ready, then pause for a short delay
 * before advancing to the next comm state. */
void wait_cross_net_ready(Rec_wait_cross_net_ready_comm *comm) {
    u32 timer;

    if (comm->unk_02_u8 == 0) {
        if (call_comm_checkCrossNetBattleReady_801E754() != CROSS_NET_READY) {
            return;
        }
        comm->unk_02_u8 = 1;
    }

    timer = comm->unk_10 + 1;
    if ((s32)timer >= CROSS_NET_WAIT_FRAMES) {
        comm->unk_01 = COMM_NEXT_STATE;
        comm->unk_02 = 0;
        comm->unk_0C = 0;
        timer = 0;
    }
    comm->unk_10 = timer;
}

/* comm_waitCrossNetReady(r5 = comm state block); r1/r2 are whatever the readiness check left */
Next comm_waitCrossNetReady(void) {
    wait_cross_net_ready(G(Rec_wait_cross_net_ready_comm, R5));
    RETURN_TO_CALLER();
}

/* ── chipAnimFolderCycle ── */
void queue_copy_for_state(ChipPreviewWork *object);
NameTextTableSelection select_name_text_table(u32 chip_id);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void draw_name_glyph_strip(u32 first_tile, u32 slot);

/* The list of chips that is shown one by one; layout as this function uses it. */
typedef struct {
    u8 State;
    u8 Step;
    u8 pad_02[4];
    u8 MarkedFirst;
    u8 MarkedCount;
    u8 ChipCount;
    u8 pad_09[7];
    u32 Timer;
    u16 Chips[];
} ChipListPreview;

/* Draw the name and the code of a chip into the tiles of its row. */
static void draw_preview_chip_name(u32 chip, u32 row) {
    NameTextTableSelection name = select_name_text_table(chip);

    render_text_entry(name.text_table, name.index, A_byte_203C4E0, PREVIEW_NAME_VRAM + row * PREVIEW_ROW_VRAM_BYTES,
                      PREVIEW_NAME_TILES, 1, A_dword_86B7AE0, 0);
    if ((chip & PREVIEW_CHIP_ID_MASK) < PREVIEW_CODELESS_CHIPS) {
        render_text_entry((u16 *)(uintptr_t)A_TextScript86F0300, chip >> PREVIEW_CHIP_CODE_SHIFT,
                          A_chipPreviewNameGlyphBuffers, PREVIEW_CODE_VRAM + row * PREVIEW_ROW_VRAM_BYTES, 1, 1,
                          A_dword_86B7AE0, 0);
    }
}

/* Show the chips one by one, a new one every 8 frames. The marked ones have another colour and a sound. */
void chip_anim_folder_cycle(ChipPreviewWork *work) {
    ChipListPreview *preview = (ChipListPreview *)work;

    queue_copy_for_state(work);
    u32 timer = preview->Timer++;
    if (timer % PREVIEW_FRAMES_PER_CHIP != 0) {
        return;
    }

    u32 row = timer / PREVIEW_FRAMES_PER_CHIP;
    bool marked = row >= preview->MarkedFirst && row < preview->MarkedFirst + preview->MarkedCount;
    draw_preview_chip_name(preview->Chips[row], row);
    if (marked) {
        play_sound_effect(SOUND_PREVIEW_MARKED, 0);
    }
    draw_name_glyph_strip((marked ? PREVIEW_ROW_TILE_MARKED : PREVIEW_ROW_TILE) + row * PREVIEW_ROW_TILES, row);
    if (row + 1 >= preview->ChipCount) {
        preview->Step = PREVIEW_STEP_SHOWN;
        preview->Timer = 0;
    }
}

/* chipAnimFolderCycle(r5 = preview) */
Next chipAnimFolderCycle(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    chip_anim_folder_cycle(G(ChipPreviewWork, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chip_drawNameGlyphStrip_802B8B0 ── */
u32 bg2_scroll_x_tile(void);
CopyTilesResult copy_requested_bg_tiles(u32 column, u32 line, u32 tile_block, u16 *tile_ids, u32 width, u32 height);

enum {
    STRIP_WIDTH = 9, /* tiles per row of the strip */
    STRIP_HEIGHT = 2,
    STRIP_TILE_BLOCK = 3, /* tile_block argument of the background tile copy */
    STRIP_FIRST_LINE = 5, /* tile line of slot 0 */
    STRIP_LINES_PER_SLOT = 3
};

/* Draw a 9x2 strip of chip name glyph tiles on BG2. Tile numbers run down each column then across,
 * starting at first_tile. The strip goes at the current BG2 scroll column, on the tile line of its slot. */
void draw_name_glyph_strip(u32 first_tile, u32 slot) {
    u16 strip[STRIP_HEIGHT][STRIP_WIDTH];
    u32 tile = first_tile;

    for (u32 column = 0; column < STRIP_WIDTH; column++) {
        strip[0][column] = tile++;
        strip[1][column] = tile++;
    }

    copy_requested_bg_tiles(bg2_scroll_x_tile(), slot * STRIP_LINES_PER_SLOT + STRIP_FIRST_LINE, STRIP_TILE_BLOCK,
                            strip[0], STRIP_WIDTH, STRIP_HEIGHT);
}

/* chip_drawNameGlyphStrip_802B8B0(r0 = first tile, r1 = slot) */
Next chip_drawNameGlyphStrip_802B8B0(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    draw_name_glyph_strip(R0, R1);
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chip_previewPlaySoundAfterDelay_802B8E0 ── */
void queue_copy_for_state(ChipPreviewWork *object);
u32 bg2_scroll_x_tile(void);
PreviewFillResult sound_preview_play_if_ready(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

enum {
    PREVIEW_WAIT_FRAMES = 0x18,
    STATE_AFTER_PREVIEW_SOUND = 0x10,
    TILES_PER_CELL = 3,
    PREVIEW_TOP_TILE = 5,
    PREVIEW_BACKGROUND = 3,
    PREVIEW_TILE = 0,
    PREVIEW_WIDTH_TILES = 9
};

/* Run the per-frame graphics copy and count frames. Once the wait is over, call the preview
 * sound hook with a rectangle derived from the object's cells, then move the object to its
 * next state with substate and timer reset. While still waiting, the incoming values are
 * returned unchanged. */
PreviewWaitResult update_and_wait(ChipPreviewStepObject *object, u32 background, u32 tile) {
    PreviewWaitResult result = {background, tile};

    queue_copy_for_state((ChipPreviewWork *)object);

    if (++object->Timer < PREVIEW_WAIT_FRAMES) {
        return result;
    }

    u32 top = object->TopCell * TILES_PER_CELL + PREVIEW_TOP_TILE;
    u32 height = object->RowCount * TILES_PER_CELL - 1;
    u32 scroll_x_tile = bg2_scroll_x_tile();
    PreviewFillResult fill =
        sound_preview_play_if_ready(scroll_x_tile, top, PREVIEW_BACKGROUND, PREVIEW_TILE, PREVIEW_WIDTH_TILES, height);

    object->State = STATE_AFTER_PREVIEW_SOUND;
    object->Substate = 0;
    object->Timer = 0;

    /* the hook leaves the bottom edge if it drew the rectangle (the right edge then differs
     * from the width), else the top */
    result.background = fill.background;
    result.tile = PREVIEW_TILE;
    return result;
}

Next chip_previewPlaySoundAfterDelay_802B8E0(void) {
    u32 saved_r4 = R4, object = R5;
    PreviewWaitResult result = update_and_wait(G(ChipPreviewStepObject, object), R2, R3);
    R2 = result.background;
    R3 = result.tile;
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── chip_previewShowSelectedChip ── */
void queue_copy_for_state(ChipPreviewWork *object);
void draw_name_glyph_strip(u32 first_tile, u32 slot);
NameTextTableSelection select_name_text_table(u32 chip_id);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void set_byte_2036847_for_state(Rec_set_byte_2036847_for_state_block *block);
u32 bg2_scroll_x_tile(void);
PreviewFillResult sound_preview_play_if_ready(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

enum {
    PREVIEW_SHOW_FRAME = 16,
    PREVIEW_END_FRAME = 96,
    PREVIEW_STEP_WAIT_NET = 0x14,
    PREVIEW_BOX_TOP = 5,
    PREVIEW_BOX_LAYER = 3,
    PREVIEW_BOX_ROWS = 14,
    SOUND_PREVIEW_CHIP = 0x92
};

/* One frame of the preview of the chip that was picked: show its name and play the sound, later clear the box. */
void show_selected_chip(ChipPreviewWork *preview) {
    queue_copy_for_state(preview);

    s32 frame = ++preview->SoundDelay;
    if (frame >= PREVIEW_END_FRAME) {
        preview->Step = PREVIEW_STEP_WAIT_NET;
        preview->Timer = 0;
        set_byte_2036847_for_state((Rec_set_byte_2036847_for_state_block *)&byte_2036840);
        sound_preview_play_if_ready(bg2_scroll_x_tile(), PREVIEW_BOX_TOP, PREVIEW_BOX_LAYER, 0, PREVIEW_NAME_TILES,
                                    PREVIEW_BOX_ROWS);
    } else if (frame == PREVIEW_SHOW_FRAME) {
        NameTextTableSelection name = select_name_text_table(preview->Unk_04);

        draw_name_glyph_strip(PREVIEW_ROW_TILE_MARKED + preview->TopCell * PREVIEW_ROW_TILES, preview->TopCell);
        render_text_entry(name.text_table, name.index, A_byte_203C4E0,
                          PREVIEW_NAME_VRAM + preview->TopCell * PREVIEW_ROW_VRAM_BYTES, PREVIEW_NAME_TILES, 1,
                          A_dword_86B7AE0, 0);
        play_sound_effect(SOUND_PREVIEW_CHIP, 0);
    }
}

/* chip_previewShowSelectedChip(r5 = preview) */
Next chip_previewShowSelectedChip(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    show_selected_chip(G(ChipPreviewWork, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── comm_waitCrossNetReadyFallback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in);
/* generated wrapper: comm_checkCrossNetBattleReady_801E754 calls its typed function check_cross_net_battle_ready directly (C values, no guest registers) */
static inline u32 call_comm_checkCrossNetBattleReady_801E754_comm_waitCrossNetReadyFallback(void) {
    return check_cross_net_battle_ready(false).status;
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_comm_waitCrossNetReadyFallback(u32 fade_index, u32 timer,
                                                                     ScreenFadeResult *fade) {
    *fade = set_screen_fade(fade_index, timer, 0);
}

enum { COMM_STEP_AFTER_FALLBACK = 0x18, FALLBACK_FADE_TYPE = 0x10, FALLBACK_FADE_SPEED = 8 };

/* Check whether the CrossNet battle is ready. When the check returns 0,
 * advance to step 0x18, reset the timer and start a screen fade. */
void wait_crossnet_ready_fallback(ChipPreviewWork *state, ScreenFadeResult *fade) {
    if (call_comm_checkCrossNetBattleReady_801E754_comm_waitCrossNetReadyFallback() != 0) {
        return;
    }

    state->Step = COMM_STEP_AFTER_FALLBACK;
    state->Timer = 0;
    call_SetScreenFade_comm_waitCrossNetReadyFallback(FALLBACK_FADE_TYPE, FALLBACK_FADE_SPEED, fade);
}

/* comm_waitCrossNetReadyFallback(r5 = comm state block) */
Next comm_waitCrossNetReadyFallback(void) {
    ScreenFadeResult fade = FADE_NOT_CALLED;
    wait_crossnet_ready_fallback(G(ChipPreviewWork, R5), &fade);
    R3 = (R3 & ~fade.done_mask) | fade.slot_offset;
    R2 = (R2 & ~fade.done_mask) | fade.fade_params;
    RETURN_TO_CALLER();
}

/* ── chip_previewWaitForFadeEnd_802B9D4 ── */
u32 screen_fade_active_flag(void);

enum {
    /* Value written to the caller's state word once the fade is over.
     * Presumably the next step of the caller's state machine. */
    STATE_AFTER_FADE = 8
};

/* Wait for the screen fade: once no fade is running, advance the caller's
 * state word. While a fade is still active, nothing is changed. */
void advance_state_after_fade(u32 *state_word) {
    if (!screen_fade_active_flag()) {
        *state_word = STATE_AFTER_FADE;
    }
}

Next chip_previewWaitForFadeEnd_802B9D4(void) {
    advance_state_after_fade(G(u32, R5));
    R3 = 0;
    RETURN_TO_CALLER();
}

/* ── chip_queueVariantGfxCopy_802B9E4 ── */
enum {
    COPY_BLOCK_MASK = 3,    /* low bits of the state word: any set means no copy */
    COPY_VARIANT_SHIFT = 4, /* position of the variant in the state word */
    COPY_VARIANT_MASK = 3,
    COPY_VARIANT_REMAPPED = 3,  /* this variant has no entry of its own */
    COPY_VARIANT_SUBSTITUTE = 1 /* entry used in its place */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_8byte_entry_copy(u32 index);
/* generated wrapper: copy_queue8Bytes calls its typed function queue_8byte_entry_copy directly (C values, no guest registers) */
static inline void call_copy_queue8Bytes_sub_802B9E4(u32 index) {
    queue_8byte_entry_copy(index);
}

/* Unless either of the low two bits of the word at +0xC is set, queue the 8-byte
 * copy selected by bits 4-5 of that word (selection 3 uses the same entry as 1). */
void queue_copy_for_state(ChipPreviewWork *object) {
    u32 state = object->FrameCount;

    if ((state & COPY_BLOCK_MASK) != 0) {
        return;
    }

    u32 variant = (state >> COPY_VARIANT_SHIFT) & COPY_VARIANT_MASK;
    if (variant == COPY_VARIANT_REMAPPED) {
        variant = COPY_VARIANT_SUBSTITUTE;
    }

    call_copy_queue8Bytes_sub_802B9E4(variant);
}

/* chip_queueVariantGfxCopy_802B9E4(r5 = object); r0 and r1 are preserved */
Next chip_queueVariantGfxCopy_802B9E4(void) {
    u32 saved_r0 = R0;
    u32 saved_r1 = R1;
    queue_copy_for_state(G(ChipPreviewWork, R5));
    R0 = saved_r0;
    R1 = saved_r1;
    RETURN_TO_CALLER();
}

/* ── copy_queue8Bytes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_copy_queue8Bytes(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Size of one entry in the ROM table byte_802BA48, in bytes. */
enum { TABLE_ENTRY_BYTES = 8 };

/* Number of bytes queued for each transfer into the buffer. */
enum { COPY_TRANSFER_BYTES = 8 };

/* Queue the transfer of one 8-byte entry of byte_802BA48 into the buffer at unk_3001AA0. */
void queue_8byte_entry_copy(u32 index) {
    u32 source = A_byte_802BA48 + index * TABLE_ENTRY_BYTES;
    call_QueueEightWordAlignedGFXTransfer_copy_queue8Bytes(source, A_unk_3001AA0, COPY_TRANSFER_BYTES);
}

/* copy_queue8Bytes(r0 = entry index); r1-r3 are preserved, r4-r6 are left as the queue call sets them */
Next copy_queue8Bytes(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r3 = R3;
    queue_8byte_entry_copy(R0);
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── get_bg2ScrollXTile ── */
/* The tile column just past the one BG2's horizontal scroll is in:
 * scroll position in pixels / 8 (the tile width), plus one. */
u32 bg2_scroll_x_tile(void) {
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u16 scroll_x = render_info->BG2ScrollX;

    return (scroll_x >> 3) + 1;
}

/* get_bg2ScrollXTile(r10 = toolkit) -> r0 */
Next get_bg2ScrollXTile(void) {
    R0 = bg2_scroll_x_tile();
    RETURN_TO_CALLER();
}

/* ── bg_copyTilesIfRequested ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* Copy a block of background tiles, but only if the request byte is set.
 * Returns where the copy stopped (last cell offset and tile id pointer); with
 * no request, these are the tile block and tile id pointer passed in. */
CopyTilesResult copy_requested_bg_tiles(u32 column, u32 line, u32 tile_block, u16 *tile_ids, u32 width, u32 height) {
    CopyTilesResult copy = {.offset = tile_block, .tile_ptr = (uintptr_t)tile_ids};

    if (byte_2036667 != 0) {
        copy = copy_background_tile_block(column, line, tile_block, tile_ids, width, height);
    }
    return copy;
}

/* The same conditional copy, for callers that need no result. */
void copy_bg_tiles_if_requested(u32 j, u32 i, u32 tile_block, u16 *tile_ids, u32 j_size, u32 i_size) {
    copy_requested_bg_tiles(j, i, tile_block, tile_ids, j_size, i_size);
}

/* bg_copyTilesIfRequested(r0 = column, r1 = line, r2 = tile block, r3 = tile ids,
 *                         r4 = width, r5 = height) -> r2, r3 */
Next bg_copyTilesIfRequested(void) {
    CopyTilesResult copy = copy_requested_bg_tiles(R0, R1, R2, G(u16, R3), R4, R5);
    R2 = copy.offset;
    R3 = copy.tile_ptr;
    RETURN_TO_CALLER();
}

/* ── sound_previewPlayIfReady ── */
/* Prototype of the background-rectangle fill behind call_sub_3005EBA. */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

/* What the preview hook hands back to its caller. */

/* Fill the preview's background rectangle, but only once the preview-ready flag is set. */
PreviewFillResult sound_preview_play_if_ready(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    PreviewFillResult result = {background, width};

    if (word_2036660.unk_07 != 0) {
        result.right = width + x;
        result.background = fill_background_rect(x, y, background, tile, width, height);
    }
    return result;
}

Next sound_previewPlayIfReady(void) {
    PreviewFillResult result = sound_preview_play_if_ready(R0, R1, R2, R3, R4, R5);
    R2 = result.background;
    R4 = result.right;
    RETURN_TO_CALLER();
}

/* ── battle_initChipSelect_802BD60 ── */
void run_chip_select_step(S20364C0 *menu);
void clear_object_flag_byte(BattleObject *obj);
S20364C0 *finish_timer_window_step(S20364C0 *window);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
StateTableLookup find_state_table_entry(void);
void clear_chip_select_strip(const S20364C0 *chip_select);

enum {
    /* phases: byte offsets into off_802BDA0 */
    CHIP_SELECT_PHASE_START = 0,
    CHIP_SELECT_PHASE_RUN = 4,
    CHIP_SELECT_PHASE_END = 8,

    CHIP_SELECT_WINDOW_ROW = 2,
    CHIP_SELECT_WINDOW_MAP = 3, /* the background map */
    CHIP_SELECT_WINDOW_WIDTH = 24,
    CHIP_SELECT_WINDOW_HEIGHT = 18
};

/* One frame of the chip select: run its phase, put the window at its scroll column and clear the columns it left.
 * Returns 0 once it is over. */
u32 update_chip_select_screen(void) {
    S20364C0 *menu = &eS20364C0;

    menu->Unk_05 = TRUE; /* still running */
    menu->TableEntryPtr = find_state_table_entry().entry;
    menu->ChipSelectCursorPos = menu->Unk_06; /* the window's column in the frame before */

    switch (menu->JumpOffset00) {
    case CHIP_SELECT_PHASE_START:
        finish_timer_window_step(menu);
        break;
    case CHIP_SELECT_PHASE_RUN:
        run_chip_select_step(menu);
        break;
    case CHIP_SELECT_PHASE_END:
        clear_object_flag_byte((BattleObject *)menu);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }

    copy_background_tile_block((s8)menu->Unk_06, CHIP_SELECT_WINDOW_ROW, CHIP_SELECT_WINDOW_MAP, unk_2034B30,
                               CHIP_SELECT_WINDOW_WIDTH, CHIP_SELECT_WINDOW_HEIGHT);
    clear_chip_select_strip(menu);
    return menu->Unk_05;
}

/* battle_initChipSelect_802BD60() -> r0 = 0 once the chip select is over */
Next battle_initChipSelect_802BD60(void) {
    R0 = update_chip_select_screen();
    RETURN_TO_CALLER();
}

/* ── battle_checkTimerWindowThenSetState4_802BDB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void check_timer_window(S20364C0 *battle_state);
/* generated wrapper: battle_checkTimerWindowSubstate_802C97E calls its typed function check_timer_window directly (C values, no guest registers) */
static inline S20364C0 *call_battle_checkTimerWindowSubstate_802C97E(S20364C0 *battle_state) {
    check_timer_window(battle_state);
    return battle_state;
}

/* The word at the start of the battle state, layout as this function uses it. */
typedef struct {
    u32 State;
} TimerWindowHeader;

enum {
    TIMER_WINDOW_NEXT_STATE = 4 /* state set once the window has been checked */
};

/* Ends the timer-window step: the substate check runs first, then the state
 * word of the battle state it hands back is advanced. Returns that battle state. */
S20364C0 *finish_timer_window_step(S20364C0 *window) {
    S20364C0 *checked = call_battle_checkTimerWindowSubstate_802C97E(window);
    ((TimerWindowHeader *)checked)->State = TIMER_WINDOW_NEXT_STATE;
    return checked;
}

/* battle_checkTimerWindowThenSetState4_802BDB4(r5 = window ptr) -> r5 */
Next battle_checkTimerWindowThenSetState4_802BDB4(void) {
    R5 = (u32)(uintptr_t)finish_timer_window_step(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectStep_802BDC0 ── */
void advance_battle_fade(BattleState *state);
void advance_new_virus_notice(S20364C0 *menu, u16 *notice_archive);
bool chip_select_wait_button_then_branch(S20364C0 *menu);
void dispatch_battle_object_state_sub_802BE90(S20364C0 *menu);
void dispatch_by_step(S20364C0 *object);
void draw_meter_blocks(S20364C0 *chip_select);
void sound_pushRequest(BattleObject *obj);

/* One frame of the battle chip-select screen: run the current step, then draw the meter blocks and push any pending
 * sound request. The frame in which the button wait ends with new virus data to show leaves both out. */
void run_chip_select_step(S20364C0 *menu) {
    switch (menu->CustMenuState) {
    case CHIP_SELECT_OPEN:
        dispatch_by_step(menu);
        break;
    case CHIP_SELECT_MENU:
        dispatch_battle_object_state_sub_802BE90(menu);
        break;
    case CHIP_SELECT_WAIT_BUTTON:
        if (chip_select_wait_button_then_branch(menu)) {
            return;
        }
        break;
    case CHIP_SELECT_VIRUS_DATA_NOTICE:
        advance_new_virus_notice(menu, (u16 *)(uintptr_t)A_TextScriptYouGotNewVirusData);
        break;
    case CHIP_SELECT_FADE:
        advance_battle_fade((BattleState *)menu);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }

    draw_meter_blocks(menu);
    sound_pushRequest((BattleObject *)menu);
}

/* battle_chipSelectStep_802BDC0(r5 = chip-select state) */
Next battle_chipSelectStep_802BDC0(void) {
    run_chip_select_step(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── object_dispatchByStep ── */
void finish_step_and_set_state4(S20364C0 *object);
void tick_object(S20364C0 *obj);

/* Steps of opening the chip select: byte offsets into off_802BE04 */
enum { OPEN_STEP_CLEAR_STRIP = 0, OPEN_STEP_SCROLL_IN = 4 };

/* Run the handler for the object's current step. */
void dispatch_by_step(S20364C0 *object) {
    switch (object->StateHandled) {
    case OPEN_STEP_CLEAR_STRIP:
        finish_step_and_set_state4(object);
        break;
    case OPEN_STEP_SCROLL_IN:
        tick_object(object);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* object_dispatchByStep(r5 = object) */
Next object_dispatchByStep(void) {
    dispatch_by_step(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── objStepFinishSetState4_802BE0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_objStepFinishSetState4_802BE0C(u32 x, u32 y, u32 background, u32 tile,
                                                                        u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

void post_battle_event(u32 event_kind, u32 event_arg);
/* generated wrapper: battle_eStruct2035280_postEvent_801E0A0 calls its typed function post_battle_event directly (C values, no guest registers) */
static inline void call_battle_eStruct2035280_postEvent_801E0A0(u32 event_kind, u32 event_arg) {
    post_battle_event(event_kind, event_arg);
}

enum {
    CLEARED_RECT_BACKGROUND = 3, /* background layer of the rectangle that is blanked */
    CLEARED_RECT_WIDTH = 6,
    CLEARED_RECT_HEIGHT = 2,
    OBJECT_STATE_FINISHED = 4 /* state entered when this step ends */
};

/* Finish the object's current step: blank a small rectangle at the top-left of
 * the background (tile 0), clear the BG2 horizontal scroll, post battle event
 * (0, 0), and move the object to the finished state. */
void finish_step_and_set_state4(S20364C0 *object) {
    call_call_sub_3005EBA_objStepFinishSetState4_802BE0C(0, 0, CLEARED_RECT_BACKGROUND, 0, CLEARED_RECT_WIDTH,
                                                         CLEARED_RECT_HEIGHT);

    eToolkit.RenderInfoPtr->BG2ScrollX = 0;

    call_battle_eStruct2035280_postEvent_801E0A0(0, 0);

    object->StateHandledAndCustMenuStep = OBJECT_STATE_FINISHED;
}

/* objStepFinishSetState4_802BE0C(r5 = object, r10 = toolkit). The original pushes and pops r4. */
Next objStepFinishSetState4_802BE0C(void) {
    u32 saved_r4 = R4;
    finish_step_and_set_state4(G(S20364C0, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickProgressCounter_802BE36 ── */
void draw_timer(u32 time, u32 palette);
void draw_value_as_tiles(u32 value);

/* The counter that this routine ticks; layout as it uses it. */
typedef struct {
    u8 pad_00;
    u8 State;
    u16 Timer;
    u8 Mode;
    u8 pad_05;
    s8 Progress;
    u8 pad_07;
    u8 DrawnValue;
    u8 pad_09[5];
    u8 TimerPalette;
    u8 pad_0F[13];
    u32 BattleTime;
} ProgressCounter;

enum { PROGRESS_STEP = 2, PROGRESS_MAX = 3, PROGRESS_DONE_STATE = 4, COUNTER_HIDDEN_MODE = 2 };

/* Advance the counter's progress. At the maximum the counter goes to its next state and its
 * timer restarts. Then draw the battle timer and the value, unless the counter is hidden. */
void tick_object(S20364C0 *obj) {
    ProgressCounter *counter = (ProgressCounter *)obj;
    s32 progress = counter->Progress + PROGRESS_STEP;

    counter->Progress = progress;
    if (progress >= PROGRESS_MAX) {
        counter->Progress = PROGRESS_MAX;
        counter->State = PROGRESS_DONE_STATE;
        counter->Timer = 0;
    }

    if (counter->Mode != COUNTER_HIDDEN_MODE) {
        draw_timer(counter->BattleTime, counter->TimerPalette);
        draw_value_as_tiles(counter->DrawnValue);
    }
}

/* battleObject_tickProgressCounter_802BE36(r5 = counter); drawing the timer leaves r6 = where the original
 * kept a digit's tiles on its stack, and r7 = its table of digit positions */
Next battleObject_tickProgressCounter_802BE36(void) {
    tick_object(G(S20364C0, R5));
    bool shown = G(ProgressCounter, R5)->Mode != COUNTER_HIDDEN_MODE;
    R6 = set_or_kept(shown, SP - 16, R6);
    R7 = set_or_kept(shown, A_byte_802C538, R7);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBattleObjectState_802BE90 ── */
MenuDispatchResult dispatch_battle_object_battle_objectDispatchByType_802BEB4(S20364C0 *menu, u32 menuAddress,
                                                                              u32 animState);
void dispatch_behavior_vtable(S20364C0 *menu);
u32 update_heal_effect(S20364C0 *effect, u32 previous_address);
u32 run_object_state_handler_runObjectStateHandler_802C1D4(S20364C0 *object, u32 order_reset_value);

/* Run the routine for the menu's current state. */
void dispatch_battle_object_state_sub_802BE90(S20364C0 *menu) {
    switch (menu->StateHandled) {
    case STATE_DISPATCH_BY_TYPE:
        dispatch_battle_object_battle_objectDispatchByType_802BEB4(menu, 0, 0);
        break;
    case STATE_DISPATCH_BEHAVIOR:
        dispatch_behavior_vtable(menu);
        break;
    case STATE_HEAL_EFFECT:
        update_heal_effect(menu, 0);
        break;
    case STATE_RUN_OBJECT_HANDLER:
        run_object_state_handler_runObjectStateHandler_802C1D4(menu, 0);
        break;
    default:
        /* the table has only four entries; other states do not occur */
        break;
    }
}

/* battle_dispatchBattleObjectState_802BE90: dispatch the battle object to its per-state handler. */
Next battle_dispatchBattleObjectState_802BE90(void) {
    dispatch_battle_object_state_sub_802BE90(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchByType_802BEB4 ── */
/* Step values of the menu object, as byte offsets into the handler table. */
enum { STEP_POP_INPUT = 0, STEP_COUNTDOWN = 4, STEP_PICK_ANIM = 8 };

/* What the step handlers leave behind for the caller. */

u32 custMenu_handleInputQueuePop(S20364C0 *menu, S20364C0 *queueAddress);
void object_countdown_tick(S20364C0 *obj);
u32 pick_object_anim_state(S20364C0 *object);

/* Run the handler for the menu object's current step. Only the input-queue pop
 * can change the object address, and only the animation picker sets the
 * animation state; otherwise both are returned as they came in. */
MenuDispatchResult dispatch_battle_object_battle_objectDispatchByType_802BEB4(S20364C0 *menu, u32 menuAddress,
                                                                              u32 animState) {
    MenuDispatchResult result;

    result.menuAddress = menuAddress;
    result.animState = animState;

    switch (menu->CustMenuStep) {
    case STEP_POP_INPUT:
        result.menuAddress = custMenu_handleInputQueuePop(menu, menu);
        break;
    case STEP_COUNTDOWN:
        object_countdown_tick(menu);
        break;
    case STEP_PICK_ANIM:
        result.animState = pick_object_anim_state(menu);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return result;
}

Next battle_objectDispatchByType_802BEB4(void) {
    MenuDispatchResult result = dispatch_battle_object_battle_objectDispatchByType_802BEB4(G(S20364C0, R5), R5, R7);
    R5 = result.menuAddress;
    R7 = result.animState;
    RETURN_TO_CALLER();
}

/* ── custMenu_handleInputQueuePop_802BED4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_popHalfword(S20364C0 *queue);
/* generated wrapper: queue_popHalfword_802C8D4 calls its typed function queue_popHalfword directly (C values, no guest registers) */
static inline u32 call_queue_popHalfword_802C8D4(S20364C0 *queue) {
    return queue_popHalfword(queue);
}

enum { CUST_MENU_SCROLL_STRIP_UPDATE = 8, CUST_MENU_STEP_INPUT_HOLD = 4, CUST_MENU_INPUT_HOLD_FRAMES = 30 };

u32 custMenu_handleInputQueuePop(S20364C0 *menu, S20364C0 *queueAddress) {
    u32 poppedInput = call_queue_popHalfword_802C8D4(queueAddress);

    if (poppedInput == 0) {
        /* Return to the dispatcher and clear both state bytes together. */
        menu->CustMenuState = CUST_MENU_SCROLL_STRIP_UPDATE;
        __builtin_memset(&menu->StateHandled, 0, sizeof(u16));
        return (uintptr_t)queueAddress;
    }

    menu->ChipSelectScrollTimer = poppedInput;

    /* The first battle tutorial shortens the input hold to one frame. */
    u32 holdFrames = 1;
    if (menu->FirstBattleTutorialStep == 0) {
        holdFrames = CUST_MENU_INPUT_HOLD_FRAMES;
    }

    menu->CustMenuStepTimer = holdFrames;
    menu->CustMenuStep = CUST_MENU_STEP_INPUT_HOLD;
    return (uintptr_t)queueAddress;
}

Next custMenu_handleInputQueuePop_802BED4(void) {
    R5 = custMenu_handleInputQueuePop(G(S20364C0, R5), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── object_countdownTick_802BEFC ── */
/* Battle object fields used by the countdown (bn6f struct offsets). */
#define TIMEOUT_STATE_VALUE 8

/* Count one tick down. When the counter reaches zero, switch the object to the timeout state.
 * Matches the original: the byte is stored as (old - 1), and the state is written only when the
 * new value is zero, which is the same as old == 1. */
void object_countdown_tick(S20364C0 *obj) {
    if (--obj->CustMenuStepTimer == 0) {
        obj->CustMenuStep = TIMEOUT_STATE_VALUE;
    }
}

/* object_countdownTick_802BEFC(r5 = object) -> nothing; r0 is clobbered by the original */
Next object_countdownTick_802BEFC(void) {
    object_countdown_tick(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_pickObjectAnimState_802BF0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void battle_drawChipSelectRowTilemapBlock(u32 row);
/* generated wrapper: battle_drawChipSelectRowTilemapBlock_802C810 calls its typed function battle_drawChipSelectRowTilemapBlock directly (C values, no guest registers) */
static inline void call_battle_drawChipSelectRowTilemapBlock_802C810(u32 row) {
    battle_drawChipSelectRowTilemapBlock(row);
}

enum {
    MENU_STATE_DEFAULT = 4,    /* stored while the tutorial step is at most 1 */
    MENU_STATE_TUTORIAL = 0xC, /* stored once the tutorial step is above 1 */
    STATUS_CURSOR_OFFSET = 8,  /* position in the status block handed back after drawing row 0 */
    ROW_BLINK_FRAME_BIT = 8    /* frame counter bit that alternates the drawn row */
};

/* battle_pickObjectAnimState_802BF0C: if either status halfword has bit 0 set, store a
 * menu state in the object and redraw row 0. Otherwise redraw the row picked from
 * bit 3 of the current frame's flags. Returns the address the original was working
 * from when it called the row drawer (inside the status block, or the frame counter),
 * which it leaves behind for its caller. */
u32 pick_object_anim_state(S20364C0 *object) {
    u32 status_bits = dword_2036824.unk_00_u16 | dword_203682C.unk_00_u16;
    u32 source_address;

    if (status_bits & 1) {
        u32 menu_state;
        if (object->FirstBattleTutorialStep > 1) {
            menu_state = MENU_STATE_TUTORIAL;
        } else {
            menu_state = MENU_STATE_DEFAULT;
        }
        object->StateHandledAndCustMenuStep = menu_state;

        source_address = A_dword_2036820 + STATUS_CURSOR_OFFSET;
        call_battle_drawChipSelectRowTilemapBlock_802C810(0);
    } else {
        u16 *frame = eToolkit.CurFramePtr;
        u32 row = (*frame & ROW_BLINK_FRAME_BIT) >> 3;

        source_address = (uintptr_t)frame;
        call_battle_drawChipSelectRowTilemapBlock_802C810(row);
    }
    return source_address;
}

Next battle_pickObjectAnimState_802BF0C(void) {
    R7 = pick_object_anim_state(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── dispatchBattleObjectBehavior_802BF4C ── */
void chipSelectAnimTileStep(S20364C0 *menu);
void dispatch_pending_selection(S20364C0 *menu);
u32 setup_chip_soul_visual(S20364C0 *menu);

/* Run the menu's current step of showing the picked chip. */
void dispatch_behavior_vtable(S20364C0 *menu) {
    switch (menu->CustMenuStep) {
    case PREVIEW_STEP_LOAD:
        setup_chip_soul_visual(menu);
        break;
    case PREVIEW_STEP_TILES:
        chipSelectAnimTileStep(menu);
        break;
    case PREVIEW_STEP_NAME:
        dispatch_pending_selection(menu);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* dispatchBattleObjectBehavior_802BF4C(r5 = menu) */
Next dispatchBattleObjectBehavior_802BF4C(void) {
    dispatch_behavior_vtable(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── setupChipListVisual_802BF6C ── */
#define CHIP_LIST_SIZE   0x2A
#define GFX_VRAM_PRIMARY 0x600BD00
#define GFX_PRIMARY_SIZE (CHIP_LIST_SIZE << 6) /* 0xA80 */
#define GFX_EXTRA_SIZE   0x20

enum {
    PACKED_ID_NONE_setupChipListVisual_802BF6C = 0xFFFF,

    /* group of a packed preview ID */
    PREVIEW_KIND_CHIP = 0,
    PREVIEW_KIND_IMAGE_A = 1,
    PREVIEW_KIND_IMAGE_B = 2,
    PREVIEW_KIND_SHARED_IMAGE = 3,

    /* shared-image previews: highest index that selects each palette */
    SHARED_FIRST_PALETTE_LAST_INDEX = 1,
    SHARED_SECOND_PALETTE_LAST_INDEX = 2,
    SHARED_THIRD_PALETTE_LAST_INDEX = 3,

    /* byte offsets of those palettes in the shared palette data */
    SHARED_FIRST_PALETTE_OFFSET = 0,
    SHARED_SECOND_PALETTE_OFFSET = 0x20,
    SHARED_THIRD_PALETTE_OFFSET = 0x40,
    SHARED_FOURTH_PALETTE_OFFSET = 0x60,

    CUST_MENU_STEP_PREVIEW_QUEUED = 4
};

/* Chip data record, layout as this function uses it: the preview graphics sources. */
typedef struct {
    u8 pad_00[0x24];
    u32 PreviewImageSrc;
    u32 PreviewPaletteSrc;
} ChipPreviewRecord;

ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
/* generated wrapper: ShuffleByteList_PrimaryRNG calls its typed function shuffle_byte_list_ShuffleByteList_PrimaryRNG directly (C values, no guest registers) */
static inline void call_shuffle_byte_list(u8 *list_ptr, u32 count, u32 swaps) {
    shuffle_byte_list_ShuffleByteList_PrimaryRNG(list_ptr, count, swaps);
}

PackedIdFields decode_packed_id_decodePackedIdFields_802C54C(u32 packed, u32 high_in);
/* generated wrapper: decodePackedIdFields_802C54C calls its typed function decode_packed_id_decodePackedIdFields_802C54C directly (C values, no guest registers) */
static inline void call_decode_packed_id(u32 packed, u32 *type, u32 *sub_id) {
    PackedIdFields result = decode_packed_id_decodePackedIdFields_802C54C(packed, 0);
    *type = result.kind;
    *sub_id = result.low;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_queue_gfx_transfer_sub_802BF6C(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

/* Prepare the chip/soul visual: shuffle the chip pool, select image and palette
 * sources based on the menu's packed preview ID, queue two GFX transfers to VRAM,
 * and advance the custom menu to the next step.
 * Returns the chip data record's address for a chip preview, otherwise the pool's. */
u32 setup_chip_soul_visual(S20364C0 *menu) {
    /* Fill the chip pool with sequential indices, then shuffle them */
    u8 *pool = unk_2035320;
    for (u32 i = 0; i < CHIP_LIST_SIZE; i++) {
        pool[i] = i;
    }
    call_shuffle_byte_list(pool, CHIP_LIST_SIZE, CHIP_LIST_SIZE);

    /* Decode the packed chip/soul ID to choose image sources */
    u32 packed_id = menu->ChipSelectScrollTimer;
    u32 image_src, extra_src;
    u32 last_data_addr = (uintptr_t)pool;

    if (packed_id == PACKED_ID_NONE_setupChipListVisual_802BF6C) {
        image_src = A_chipPreviewTilesBase_8733E74;
        extra_src = A_chipPreviewTilesFiveRows;
    } else {
        u32 type, sub_id;
        call_decode_packed_id(packed_id, &type, &sub_id);

        switch (type) {
        case PREVIEW_KIND_CHIP: {
            const ChipPreviewRecord *chip = (const ChipPreviewRecord *)chip_data_ptr_getChip8021DA8(sub_id).addr;
            last_data_addr = (uintptr_t)chip;
            image_src = chip->PreviewImageSrc;
            extra_src = chip->PreviewPaletteSrc;
            break;
        }
        case PREVIEW_KIND_IMAGE_A:
            image_src = A_chipPreviewImageTilesA_8732E54;
            extra_src = A_chipPreviewPaletteA_8733394;
            break;
        case PREVIEW_KIND_IMAGE_B:
            if (sub_id != 0) {
                image_src = A_chipPreviewImageTilesB_87333B4;
                extra_src = A_chipPreviewPaletteB_87338F4;
            } else {
                image_src = A_chipPreviewTileSetA_8733914;
                extra_src = A_ChipSoulPreviewTiles;
            }
            break;
        case PREVIEW_KIND_SHARED_IMAGE: {
            u32 palette_offset;
            if ((s32)sub_id <= SHARED_FIRST_PALETTE_LAST_INDEX) {
                palette_offset = SHARED_FIRST_PALETTE_OFFSET;
            } else if (sub_id <= SHARED_SECOND_PALETTE_LAST_INDEX) {
                palette_offset = SHARED_SECOND_PALETTE_OFFSET;
            } else if (sub_id <= SHARED_THIRD_PALETTE_LAST_INDEX) {
                palette_offset = SHARED_THIRD_PALETTE_OFFSET;
            } else {
                palette_offset = SHARED_FOURTH_PALETTE_OFFSET;
            }
            image_src = A_dword_87343F4;
            extra_src = A_dword_8734934 + palette_offset;
            break;
        }
        default:
            image_src = A_chipPreviewTilesBase_8733E74;
            extra_src = A_chipPreviewTilesFiveRows;
            break;
        }
    }

    /* Queue image transfer to VRAM, then extra data (palette/tiles) transfer */
    call_queue_gfx_transfer_sub_802BF6C(image_src, GFX_VRAM_PRIMARY, GFX_PRIMARY_SIZE);
    call_queue_gfx_transfer_sub_802BF6C(extra_src, A_unk_3001AE0, GFX_EXTRA_SIZE);

    /* Restart the step timer and advance the menu step */
    menu->CustMenuStepTimer = 0;
    menu->CustMenuStep = CUST_MENU_STEP_PREVIEW_QUEUED;

    return last_data_addr;
}

/* setupChipListVisual_802BF6C(r5 = custom menu state) -> r7 */
Next setupChipListVisual_802BF6C(void) {
    R7 = setup_chip_soul_visual(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectAnimTileStep ── */
void battle_fillChipSelectRow(u16 *dest);
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    PREVIEW_TILE_COUNT = 42, /* 7 columns of 6 tiles */
    PREVIEW_TILE_COLUMNS = 7,
    PREVIEW_LEFT_COLUMN = 14,
    PREVIEW_TOP_ROW = 10,
    PREVIEW_TILES_PER_SOUND = 4,
    PREVIEW_NAME_DELAY = 30 /* frames */
};

/* Shows one more tile of the picked chip's picture, in the shuffled order of unk_2035320, with a sound for every fourth.
 * CustMenuStepTimer counts the tiles. After the last one the name follows, half a second later. */
void chipSelectAnimTileStep(S20364C0 *menu) {
    u16 tiles[PREVIEW_TILE_COUNT];
    battle_fillChipSelectRow(tiles);

    u32 shown = menu->CustMenuStepTimer;
    if (shown >= PREVIEW_TILE_COUNT) {
        menu->CustMenuStep = PREVIEW_STEP_NAME;
        menu->CustMenuStepTimer = PREVIEW_NAME_DELAY;
        return;
    }

    u32 tile = unk_2035320[shown];
    copy_tile_block_rows(PREVIEW_LEFT_COLUMN + tile % PREVIEW_TILE_COLUMNS,
                         PREVIEW_TOP_ROW + tile / PREVIEW_TILE_COLUMNS, &tiles[tile], 1, 1);

    shown++;
    menu->CustMenuStepTimer = shown;
    if (shown % PREVIEW_TILES_PER_SOUND == PREVIEW_TILES_PER_SOUND - 1) {
        play_sound_effect(SOUND_UNK_7E, 0);
    }
}

/* battle_chipSelectAnimTileStep(r5 = menu) */
Next battle_chipSelectAnimTileStep(void) {
    chipSelectAnimTileStep(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── submenu_dispatchPendingSelection ── */
PackedIdFields decode_packed_id_decodePackedIdFields_802C54C(u32 packed, u32 high_in);
void draw_chip_name_tile_row(u32 chip, u32 code);
u32 textWindow_openDialog(u32 windowId, u16 *textScript);
NumberPanel draw_number_panel(u16 *text_script, u32 value);
CounterPanelResult draw_counter_panel(u32 value, u16 *text_archive);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    PENDING_ID_NONE = 0xFFFF,
    /* kinds of a packed ID */
    PENDING_CHIP = 0,
    PENDING_DIALOG = 1,
    PENDING_HEAL = 2, /* goes on to STATE_HEAL_EFFECT */
    PENDING_COUNTER = 3,
    HEAL_EFFECT_DELAY = 30, /* frames */
    SFX_CHIP_NAME_SHOWN = 0x96,
    SFX_SELECTION_CONFIRM = 0x95
};

/* Once the countdown has run out, write the name of the pending selection with its sound, and go back to waiting for the
 * next one. */
void dispatch_pending_selection(S20364C0 *menu) {
    menu->CustMenuStepTimer--;
    if (menu->CustMenuStepTimer != 0) {
        return;
    }

    if (menu->ChipSelectScrollTimer != PENDING_ID_NONE) {
        u16 *texts = (u16 *)(uintptr_t)A_TextScript8736D74;
        PackedIdFields id = decode_packed_id_decodePackedIdFields_802C54C(menu->ChipSelectScrollTimer, 0);

        switch (id.kind) {
        case PENDING_CHIP:
            draw_chip_name_tile_row(id.low, id.high);
            play_sound_effect(SFX_CHIP_NAME_SHOWN, 0);
            break;
        case PENDING_DIALOG:
            textWindow_openDialog(id.low, texts);
            play_sound_effect(SFX_SELECTION_CONFIRM, 0);
            break;
        case PENDING_HEAL:
            draw_number_panel(texts, id.low);
            play_sound_effect(SFX_SELECTION_CONFIRM, 0);
            menu->CustMenuStepTimer = HEAL_EFFECT_DELAY;
            menu->StateHandled = STATE_HEAL_EFFECT;
            menu->CustMenuStep = 0;
            return;
        case PENDING_COUNTER:
            draw_counter_panel(id.low, texts);
            play_sound_effect(SFX_SELECTION_CONFIRM, 0);
            break;
        default: /* nothing to show */
            break;
        }
    }
    menu->StateHandledAndCustMenuStep = 0;
}

/* submenu_dispatchPendingSelection(r5 = menu) */
Next submenu_dispatchPendingSelection(void) {
    dispatch_pending_selection(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateHealEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PackedIdFields decode_packed_id_decodePackedIdFields_802C54C(u32 packed, u32 high_in);
/* generated wrapper: decodePackedIdFields_802C54C calls its typed function decode_packed_id_decodePackedIdFields_802C54C directly (C values, no guest registers) */
static inline u32 call_decodePackedIdFields_802C54C(u32 packed) {
    return decode_packed_id_decodePackedIdFields_802C54C(packed, 0).low;
}

PlayerLookupResult find_player_object(void);
typedef struct {
    BattleObject *object;
    u32 sound_param;
} call_battle_preUpdateAndGetPlayerObject_80103EC_result_battle_updateHealEffect;
/* generated wrapper: battle_preUpdateAndGetPlayerObject_80103EC calls its typed function find_player_object directly (C values, no guest registers) */
static inline call_battle_preUpdateAndGetPlayerObject_80103EC_result_battle_updateHealEffect
call_battle_preUpdateAndGetPlayerObject_80103EC_battle_updateHealEffect(void) {
    PlayerLookupResult result = find_player_object();
    return (call_battle_preUpdateAndGetPlayerObject_80103EC_result_battle_updateHealEffect){result.object,
                                                                                            result.aux_2};
}

void object_add_hp(BattleObject *object, s32 amount);
/* generated wrapper: object_addHP calls its typed function object_add_hp directly (C values, no guest registers) */
static inline void call_object_addHP(u32 r0, BattleObject *object) {
    object_add_hp(object, (s32)r0);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_updateHealEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum { HEAL_EFFECT_STATE_HEALED = 4, HEAL_EFFECT_SPRITE_DATA_OFFSET = 8 };

/* Wait for the timer, then heal the player. Remove the effect on the next update.
 * A heal amount of 0 restores the player to full HP. */
u32 update_heal_effect(S20364C0 *effect, u32 previous_address) {
    if (effect->CustMenuStep != 0) {
        u32 sprite_data = effect->TableEntryPtr + HEAL_EFFECT_SPRITE_DATA_OFFSET;
        effect->StateHandledAndCustMenuStep = 0;
        return sprite_data;
    }

    if (--effect->CustMenuStepTimer != 0) {
        return previous_address;
    }

    u32 amount = call_decodePackedIdFields_802C54C(effect->ChipSelectScrollTimer);
    BattleState *battle_state = eToolkit.BattleStatePtr;
    call_battle_preUpdateAndGetPlayerObject_80103EC_result_battle_updateHealEffect found =
        call_battle_preUpdateAndGetPlayerObject_80103EC_battle_updateHealEffect();
    BattleObject *player = found.object;

    if (amount == 0) {
        player->HP = player->MaxHP;
    } else {
        call_object_addHP(amount, player);
    }

    call_PlaySoundEffect_battle_updateHealEffect(SOUND_UNK_8A, found.sound_param);
    battle_state->PlayerHPSnapshot = player->HP;
    effect->CustMenuStep = HEAL_EFFECT_STATE_HEALED;
    return (uintptr_t)battle_state;
}

/* battle_updateHealEffect(r5 = effect object, r10 = toolkit) -> r5 unchanged, r7 */
Next battle_updateHealEffect(void) {
    R7 = update_heal_effect(G(S20364C0, R5), R7);
    RETURN_TO_CALLER();
}

/* ── runObjectStateHandler_802C1D4 ── */
u32 reset_shuffled_order_table(S20364C0 *object);
void chip_folder_screen_open(S20364C0 *screen);

/* Byte offsets into the handler table, as stored in the object's step byte. */
enum { STEP_RESET_ORDER_TABLE = 0, STEP_OPEN_FOLDER_SCREEN = 4 };

/* Run the handler for the object's current step. Returns the value of the reset step; the other
 * one hands back the value that came in. */
u32 run_object_state_handler_runObjectStateHandler_802C1D4(S20364C0 *object, u32 order_reset_value) {
    switch (object->CustMenuStep) {
    case STEP_RESET_ORDER_TABLE:
        return reset_shuffled_order_table(object);
    case STEP_OPEN_FOLDER_SCREEN:
        chip_folder_screen_open(object);
        return order_reset_value;
    default:
        return order_reset_value; /* past the end of the handler table: out of domain */
    }
}

/* runObjectStateHandler_802C1D4(r5 = object) -> r6, r7 */
Next runObjectStateHandler_802C1D4(void) {
    /* address of the work buffer of sub_802C218, below this function's saved lr */
    R6 = set_or_kept(G(S20364C0, R5)->CustMenuStep == STEP_OPEN_FOLDER_SCREEN, SP - 0x7C, R6);
    R7 = run_object_state_handler_runObjectStateHandler_802C1D4(G(S20364C0, R5), R7);
    RETURN_TO_CALLER();
}

/* ── initShuffledOrderTable42_802C1F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShuffleState shuffle_byte_list_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count);
/* generated wrapper: ShuffleByteList_PrimaryRNG calls its typed function shuffle_byte_list_ShuffleByteList_PrimaryRNG directly (C values, no guest registers) */
static inline void call_ShuffleByteList_PrimaryRNG(u8 *list, u32 modulus, u32 count) {
    shuffle_byte_list_ShuffleByteList_PrimaryRNG(list, modulus, count);
}

enum {
    SHUFFLE_ORDER_COUNT = 0x2A,      /* number of entries in the shuffled order table */
    CUST_MENU_STEP_AFTER_SHUFFLE = 4 /* menu step to continue with once the order is shuffled */
};

/* Fill the order table with 0..41, shuffle it, then set the menu step and
 * clear its timer. Returns the address of the table. */
u32 reset_shuffled_order_table(S20364C0 *object) {
    u8 *table = unk_2035320;

    for (u32 i = 0; i < SHUFFLE_ORDER_COUNT; i++) {
        table[i] = i;
    }

    call_ShuffleByteList_PrimaryRNG(table, SHUFFLE_ORDER_COUNT, SHUFFLE_ORDER_COUNT);

    object->CustMenuStepTimer = 0;
    object->CustMenuStep = CUST_MENU_STEP_AFTER_SHUFFLE;
    return (uintptr_t)table;
}

/* initShuffledOrderTable42_802C1F0: r5 = object pointer (preserved).
 * r7 = order table address, as the original sets it; r6 is preserved. */
Next initShuffledOrderTable42_802C1F0(void) {
    R7 = reset_shuffled_order_table(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── sub_802C218 ── */
void chipFolder_clear_tilemap_area(u16 *tilemap);
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);

enum {
    FOLDER_WINDOW_COLUMN = 14,
    FOLDER_WINDOW_ROW = 10,
    FOLDER_WINDOW_WIDTH = 7,
    FOLDER_WINDOW_HEIGHT = 6,
    FOLDER_SCREEN_OPEN_STEP = 4,
    FOLDER_SCREEN_OPEN_TIMER = 30
};

/* The chip folder screen's object; layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u16 Step;
    u8 pad_04[7];
    u8 Timer;
} FolderScreenObject;

/* Clear the window of the chip folder screen and go to the next step. The binary has a second
 * path that revealed the window tile by tile, but nothing reaches it. */
void chip_folder_screen_open(S20364C0 *screen) {
    u16 window[FOLDER_WINDOW_HEIGHT * FOLDER_WINDOW_WIDTH];
    FolderScreenObject *object = (FolderScreenObject *)screen;

    chipFolder_clear_tilemap_area(window);
    copy_tile_block_rows(FOLDER_WINDOW_COLUMN, FOLDER_WINDOW_ROW, window, FOLDER_WINDOW_WIDTH, FOLDER_WINDOW_HEIGHT);
    object->Step = FOLDER_SCREEN_OPEN_STEP;
    object->Timer = FOLDER_SCREEN_OPEN_TIMER;
}

/* sub_802C218(r5 = chip folder screen) -> r6 = address of the original's work buffer on its stack */
Next sub_802C218(void) {
    chip_folder_screen_open(G(S20364C0, R5));
    R6 = SP - 0x78;
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectWaitButtonThenBranch_802C280 ── */
ByteRowLookup get_byte_in_row(u32 row, u32 index);

enum {
    WAIT_BUTTON_IDLE = 0, /* CustMenuStep: wait for the button */
    WAIT_BUTTON_COUNTDOWN = 4,
    WAIT_BUTTON_KEYS = 0x0009, /* A or Start */
    WAIT_BUTTON_FRAMES = 20,
    NEW_VIRUS_DATA_BYTE = 10 /* of row 0 of the table at 0x203EAE0 */
};

/* Chip-select step that waits for A or Start on either side, lets 20 frames pass and goes on to the notice about new
 * virus data, if there is some, or else to the fade. True when it went on to the notice: the original then leaves the
 * step that called this one as well, by a branch to the end of a function with one more register on the stack. */
bool chip_select_wait_button_then_branch(S20364C0 *menu) {
    if (menu->CustMenuStep == WAIT_BUTTON_IDLE) {
        u32 keys = dword_2036824.unk_00_u16 | dword_203682C.unk_00_u16;
        if (keys & WAIT_BUTTON_KEYS) {
            menu->CustMenuStepTimer = WAIT_BUTTON_FRAMES;
            menu->CustMenuStep = WAIT_BUTTON_COUNTDOWN;
        }
        return false;
    }

    menu->CustMenuStepTimer--;
    if (menu->CustMenuStepTimer != 0) {
        return false;
    }

    bool new_virus_data = get_byte_in_row(0, NEW_VIRUS_DATA_BYTE).byte_value != 0;
    menu->CustMenuState = new_virus_data ? CHIP_SELECT_VIRUS_DATA_NOTICE : CHIP_SELECT_FADE;
    menu->StateHandledAndCustMenuStep = 0;
    return new_virus_data;
}

/* battle_chipSelectWaitButtonThenBranch_802C280(r5 = state block): always back to its caller, as only chip select's own C runs it */
Next battle_chipSelectWaitButtonThenBranch_802C280(void) {
    (void)chip_select_wait_button_then_branch(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_newVirusDataMessageStep_802C2D0 ── */
ByteRowLookup get_byte_in_row(u32 row, u32 index);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 chatbox_mask_eFlags(u32 flag_mask);

enum {
    /* steps of the notice, kept in StateHandled */
    NOTICE_STEP_WAIT_CHATBOX = 1,

    /* delay before the "new virus data" notice script plays */
    NOTICE_DELAY_PER_CALL = 2,
    NOTICE_DELAY_END = 0x1E,

    /* cell of the byte table that holds the notice's script index */
    NOTICE_SCRIPT_ROW = 0,
    NOTICE_SCRIPT_COLUMN = 0xA,

    /* one-tile-wide background strip cleared while waiting */
    CLEAR_STRIP_X = 0x1D,
    CLEAR_STRIP_Y = 2,
    CLEAR_STRIP_BACKGROUND = 3,
    CLEAR_STRIP_HEIGHT = 0x12,

    CHATBOX_FLAG_BUSY_battle_newVirusDataMessageStep_802C2D0 = 0x80,
    CUST_STATE_AFTER_NOTICE = 0x10
};

/* Wait for the chatbox to be free, then move the menu on.
 * While the chatbox is busy, try again on a later frame. */
static void wait_for_chatbox_clear(S20364C0 *menu) {
    fill_background_rect(CLEAR_STRIP_X, CLEAR_STRIP_Y, CLEAR_STRIP_BACKGROUND, 0, 1, CLEAR_STRIP_HEIGHT);
    if (chatbox_mask_eFlags(CHATBOX_FLAG_BUSY_battle_newVirusDataMessageStep_802C2D0) != 0) {
        return;
    }
    menu->CustMenuState = CUST_STATE_AFTER_NOTICE;
    menu->StateHandledAndCustMenuStep = 0;
}

/* "New virus data" notice step. First counts a delay timer up on each call; once
 * it reaches the end, looks up the script index and runs the notice script.
 * Later calls wait for the chatbox to clear. */
void advance_new_virus_notice(S20364C0 *menu, u16 *notice_archive) {
    s32 timer;
    u32 script_index;

    if (menu->StateHandled == NOTICE_STEP_WAIT_CHATBOX) {
        wait_for_chatbox_clear(menu);
        return;
    }

    /* the timer byte is read as signed */
    timer = (s8)menu->Unk_06 + NOTICE_DELAY_PER_CALL;
    menu->Unk_06 = timer;
    if (timer < NOTICE_DELAY_END) {
        return;
    }

    script_index = get_byte_in_row(NOTICE_SCRIPT_ROW, NOTICE_SCRIPT_COLUMN).byte_value;
    chatbox_runScript_impl(notice_archive, script_index);
    menu->StateHandled = NOTICE_STEP_WAIT_CHATBOX;
}

/* battle_newVirusDataMessageStep_802C2D0: r5 = menu state object; r5, r6 and r7 are kept. */
Next battle_newVirusDataMessageStep_802C2D0(void) {
    u32 menu = R5, saved_r6 = R6, saved_r7 = R7;
    advance_new_virus_notice(G(S20364C0, menu), G(u16, A_TextScriptYouGotNewVirusData));
    R5 = menu;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_advanceFade_802C328 ── */
enum {
    BATTLE_FADE_ID = 0xC, /* fade parameters to load */
    BATTLE_FADE_TIMER = 0x10,
    FADE_RUNNING = 1, /* value of the fade slot's active flag */
    STATE_AFTER_FADE_battle_advanceFade_802C328 = 8
};

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
u32 screen_fade_active_flag(void);

/* Start a screen fade; the values handed back by the fade routine are not needed. */
void call_set_screen_fade(u32 duration, u32 mode) {
    set_screen_fade(duration, mode, 0);
}

/* Start the battle's screen fade once, then move on when it has finished. */
void advance_battle_fade(BattleState *state) {
    if (state->SubPhaseInitFlag == 0) {
        call_set_screen_fade(BATTLE_FADE_ID, BATTLE_FADE_TIMER);
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INITIALIZED;
    }

    if (screen_fade_active_flag() != FADE_RUNNING) {
        /* Set the entire state word, clearing the subphase and its init flag. */
        *(u32 *)state = STATE_AFTER_FADE_battle_advanceFade_802C328;
    }
}

Next battle_advanceFade_802C328(void) {
    advance_battle_fade(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_resetChipSelectStateByte_802C348 ── */
/* Clear the byte at offset 5 of the battle object (the header of a chip-select
 * entry). ASSUMPTION: the struct is BattleObject and offset 5 is its Param2 byte;
 * the summary does not name the struct, so confirm the field and its width (u8). */
void clear_object_flag_byte(BattleObject *obj) {
    obj->Param2 = 0;
}

/* battle_resetChipSelectStateByte_802C348(object = R5, return address = LR). Clobbers R0 and the flags. */
Next battle_resetChipSelectStateByte_802C348(void) {
    clear_object_flag_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── setupNaviDisplay_802C34E ── */
/* ── Navi display layout and constants ────────────────────────────────────── */

/* The display struct at eS20364C0, layout as this function uses it. */

#define TILE_STAGING_BUF  0x2034B30u  /* unk_2034B30 – EWRAM staging for copied tile sheet */
#define PET_CHIP_VRAM     0x06014000u /* VRAM destination for 80h chip data */
#define PERMUTED_REC_DEST 0x030016B0u /* gfxIWRAMTransferBuffer – WRAM dest for permuted record */

enum {
    NAVI_DISPLAY_ACTIVE = 0xE2,   /* "displayed" sentinel kept in the display state */
    TILE_SHEET_BYTES = 0x36 * 16, /* size of one navi tile sheet */
    PET_CHIP_BYTES = 0x80,        /* size of the PET navi's 80h record */
    PERMUTED_RECORD_BYTES = 0x20  /* size of the PET navi's permuted record */
};

/* ── Register-form helpers (game functions without a typed C interface) ───── */

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill(u8 *dest, u32 count) {
    zero_fill_bytes_ZeroFillByByte(dest, count);
}

void eOWPlayerObject_setUnk04(u32 value);
/* generated wrapper: eStruct200A008_setUnk04 calls its typed function eOWPlayerObject_setUnk04 directly (C values, no guest registers) */
static inline void call_navi_struct_set_field4(u16 value) {
    eOWPlayerObject_setUnk04(value);
}

void set_ow_player_object_field06(u16 value);
/* generated wrapper: eStruct200A008_setUnk06 calls its typed function set_ow_player_object_field06 directly (C values, no guest registers) */
static inline void call_navi_struct_set_field6(u16 value) {
    set_ow_player_object_field06((u16)value);
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);
/* generated wrapper: CopyByEightWords calls its typed function copy_by_eight_words_CopyByEightWords directly (C values, no guest registers) */
static inline void call_copy8(u32 src, u32 dest, u32 size) {
    copy_by_eight_words_CopyByEightWords(src, dest, size, 0);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_queue_gfx(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_cur_pet_navi(void) {
    return read_cur_pet_navi().navi;
}

u32 indexed_80h_record_ptr(u32 index);
/* generated wrapper: getIndexed80hRecordPtr_8028164 calls its typed function indexed_80h_record_ptr directly (C values, no guest registers) */
static inline u32 call_indexed80h_record(u32 navi) {
    return indexed_80h_record_ptr(navi);
}

u32 permuted_record_address(u32 index);
/* generated wrapper: getPermutedRecord32_8028172 calls its typed function permuted_record_address directly (C values, no guest registers) */
static inline u32 call_permuted_record(u32 navi) {
    return permuted_record_address(navi);
}

/* ── Typed implementation ─────────────────────────────────────────────────── */

/* Build the navi display struct from the 12-byte record of the player's side,
 * then queue every associated GFX transfer (portrait, tile sheet, background,
 * extra sheet, and the two PET navi records).
 *
 *   records   : one record per battle side
 *   display   : the display struct to fill
 *   portraits : (source, VRAM destination, size) per navi type */
void setup_navi_display(const Rec_setup_navi_display_entry *records, NaviDisplay *display,
                        const Rec_off_802C3FC *portraits) {
    const Rec_setup_navi_display_entry *record = &records[eToolkit.BattleStatePtr->PlayerSide];

    call_zero_fill((u8 *)display, sizeof(NaviDisplay));

    display->NaviType = record->unk_00;
    display->unk_08 = record->unk_01;
    display->unk_0D = record->unk_03;
    display->unk_1C = record->unk_04;
    display->Reward = record->unk_08;

    /* Hand both halves of the reward to the overworld struct */
    call_navi_struct_set_field4(display->RewardHalves[0]);
    call_navi_struct_set_field6(display->RewardHalves[1]);

    display->State = NAVI_DISPLAY_ACTIVE;

    /* Copy the type-specific tile sheet into the staging buffer */
    call_copy8(off_802C434[display->NaviType], TILE_STAGING_BUF, TILE_SHEET_BYTES);

    /* Queue the portrait of this navi type */
    const Rec_off_802C3FC *portrait = &portraits[display->NaviType];
    call_queue_gfx(portrait->unk_00, portrait->unk_04, portrait->unk_08);

    /* Queue the background tile transfer */
    call_queue_gfx(off_802C424.unk_00, off_802C424.unk_04, off_802C424.unk_08);

    /* Queue the extra tile sheet */
    call_queue_gfx(off_802C448.unk_00, off_802C448.unk_04, off_802C448.unk_08);

    /* Queue the current PET navi's 80h record */
    u32 chip = call_indexed80h_record(call_cur_pet_navi());
    call_queue_gfx(chip, PET_CHIP_VRAM, PET_CHIP_BYTES);

    /* Queue the current PET navi's permuted record */
    u32 permuted = call_permuted_record(call_cur_pet_navi());
    call_queue_gfx(permuted, PERMUTED_REC_DEST, PERMUTED_RECORD_BYTES);
}

/* ── Thin adapter ─────────────────────────────────────────────────────────── */

/* setupNaviDisplay_802C34E(r0 = per-side records) → (r4-r7 preserved)
 * The fixed addresses of the display struct and the portrait table become
 * typed pointers here. */
Next setupNaviDisplay_802C34E(void) {
    setup_navi_display(G(Rec_setup_navi_display_entry, R0), G(NaviDisplay, A_eS20364C0),
                       G(Rec_off_802C3FC, A_off_802C3FC));
    RETURN_TO_CALLER();
}

/* ── battle_chipSelect_handleUpDownInput_802C460 ── */
RowSpan clamp_row_span(s32 start, u32 length);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

enum {
    STRIP_RIGHT_OF_WINDOW = 24, /* the width of the window */
    STRIP_TOP_ROW = 2,
    STRIP_BACKGROUND = 3,
    STRIP_HEIGHT_battle_chipSelect_handleUpDownInput_802C460 = 18
};

/* When the chip-select window moved in this frame, clears the columns of the background that it left. */
void clear_chip_select_strip(const S20364C0 *chip_select) {
    s32 column = (s8)chip_select->Unk_06;
    s32 column_before = (s8)chip_select->ChipSelectCursorPos;
    if (column == column_before) {
        return;
    }

    RowSpan span = column > column_before ? clamp_row_span(column_before, column - column_before)
                                          : clamp_row_span(column + STRIP_RIGHT_OF_WINDOW, column_before - column);
    if (span.drawable != 0) {
        fill_background_rect(span.start, STRIP_TOP_ROW, STRIP_BACKGROUND, 0, span.length,
                             STRIP_HEIGHT_battle_chipSelect_handleUpDownInput_802C460);
    }
}

/* battle_chipSelect_handleUpDownInput_802C460(r5 = chip-select state) */
Next battle_chipSelect_handleUpDownInput_802C460(void) {
    clear_chip_select_strip(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectClampRowSpan_802C490 ── */
/* Last on-screen tile column (the screen is 30 tiles wide). */
#define ROW_LAST_COLUMN 0x1D

/* Shared tail (loc_802C4B2): hand back the "span is drawable" result. */
static u32 chip_select_span_result(u32 drawable) {
    return drawable;
}

/* Clip the span [start, start + length] to the visible columns. A span that
 * starts past the right edge or ends left of column 0 is rejected, leaving
 * start and length as they were (apart from a negative start of a rejected
 * span, which is still raised to 0). An empty clipped span is not drawable. */
RowSpan clamp_row_span(s32 start, u32 length) {
    s32 end = start + length;
    RowSpan span;

    span.start = start;
    span.length = length;
    span.drawable = 0;

    if (start <= ROW_LAST_COLUMN) {
        if (start < 0) {
            span.start = 0;
        }
        if (end >= 0) {
            if (end > ROW_LAST_COLUMN) {
                end = ROW_LAST_COLUMN;
            }
            span.length = end - span.start;
            if (span.length != 0) {
                span.drawable = 1;
            }
        }
    }

    span.drawable = chip_select_span_result(span.drawable);
    return span;
}

/* battle_chipSelectClampRowSpan_802C490(r0 = start column, r4 = length)
 *   -> r0 = start, r4 = length, r2 = drawable; C and V clear */
Next battle_chipSelectClampRowSpan_802C490(void) {
    RowSpan span = clamp_row_span((s32)R0, R4);
    R0 = span.start;
    R4 = span.length;
    R2 = span.drawable;
    SET_FLAGS_ADD(R2, 0);
    RETURN_TO_CALLER();
}

/* loc_802C4B2(r6 = drawable) -> r2; C and V clear. Pops the {r6,lr} pushed by the jumper. */
Next loc_802C4B2(void) {
    R2 = chip_select_span_result(R6);
    SET_FLAGS_ADD(R2, 0);
    RETURN_POP_FRAME(1u << 6);
}

/* ── blitTileBlockToRowBuffer_802C4B6 ── */
/* Copies a width x height block of 16-bit tile entries from the source into the
 * row buffer, one row at a time. The buffer holds 24 entries per row, and the
 * block starts at the given column and row. The source is read continuously. */

#define ROW_BUFFER_WIDTH 0x18 /* entries per buffer row */

/* Returns the source address just past the copied entries. Each loop runs at
 * least once, so width and height are expected to be non-zero.
 * The source is a plain address because the callers in other files pass it as a u32. */
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height) {
    u16 *rowStart = unk_2034B30 + (column + row * ROW_BUFFER_WIDTH);
    u32 rowIndex = 0;

    do {
        u16 *dst = rowStart;
        u32 i = 0;
        do {
            *dst++ = *src++;
            i++;
        } while (i != width);

        rowStart += ROW_BUFFER_WIDTH;
        rowIndex++;
    } while (rowIndex != height);

    return src;
}

/* blitTileBlockToRowBuffer_802C4B6(r0 = column, r1 = row, r2 = src, r3 = width, r4 = height) -> r2 */
Next blitTileBlockToRowBuffer_802C4B6(void) {
    R2 = (uintptr_t)copy_tile_block_rows(R0, R1, G(u16, R2), R3, R4);
    RETURN_TO_CALLER();
}

/* ── battle_drawBattleTimerDigits_802C4E8 ── */
/* Five-big-digit timer display: converts a value to BCD and draws it as five
 * 1x2-tile digits in an M'SS"CC layout (the gaps in the x positions below hold
 * the separator tiles), capped at 9'59"99. Digit glyphs start at tile 0xA0,
 * two tiles per digit, drawn with palette (palette + 9). */

#define TIMER_CAP_BCD     0x95999 /* BCD-coded 9'59"99, largest shown value */
#define TIMER_DIGIT_TILE  0xA0    /* first digit glyph tile ("0" = 0xA0/0xA1) */
#define TIMER_DIGIT_COUNT 5

/* x position (in tiles) of each digit, least significant first -- the
 * original's table at 0x802C538; gaps at 0x0F/0x12 are the separators */
static const u8 timer_digit_x[TIMER_DIGIT_COUNT] = {0x14, 0x13, 0x11, 0x10, 0x0E};

struct PackedBcd playtime_to_bcd(u32 frames, u32 r2_in, u32 r3_in);
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);

enum {
    TIMER_ROW = 4,
    TIMER_DIGIT_HEIGHT = 2,
    TIMER_PALETTE_FIRST = 9,
    TILE_ENTRY_PALETTE_SHIFT = 12,
    BCD_DIGIT_BITS_battle_drawBattleTimerDigits_802C4E8 = 4,
    BCD_DIGIT_MASK_battle_drawBattleTimerDigits_802C4E8 = 0xF
};

/* Draw `time` (converted to BCD) as the five big timer digits, using palette
 * number (palette + 9) for the tile-map entries. */
void draw_timer(u32 time, u32 palette) {
    u32 digits = playtime_to_bcd(time, 0, 0).packed;
    if ((s32)digits > TIMER_CAP_BCD) {
        digits = TIMER_CAP_BCD;
    }

    u32 first_entry = ((palette + TIMER_PALETTE_FIRST) << TILE_ENTRY_PALETTE_SHIFT) | TIMER_DIGIT_TILE;

    for (u32 i = 0; i < TIMER_DIGIT_COUNT; i++) {
        u32 entry = first_entry + (digits & BCD_DIGIT_MASK_battle_drawBattleTimerDigits_802C4E8) * TIMER_DIGIT_HEIGHT;
        u16 tiles[TIMER_DIGIT_HEIGHT] = {entry, entry + 1};

        copy_tile_block_rows(timer_digit_x[i], TIMER_ROW, tiles, 1, TIMER_DIGIT_HEIGHT);
        digits >>= BCD_DIGIT_BITS_battle_drawBattleTimerDigits_802C4E8; /* next digit, up to the ten-minutes place */
    }
}

/* battle_drawBattleTimerDigits_802C4E8(r0 = time value, r1 = palette) -> r6 = where the original kept the digit's
 * tiles on its stack, r7 = its table of digit positions */
Next battle_drawBattleTimerDigits_802C4E8(void) {
    draw_timer(R0, R1);
    R6 = SP - 12;
    R7 = A_byte_802C538;
    RETURN_TO_CALLER();
}

/* ── decodePackedIdFields_802C54C ── */
/* Packed ID layout:
 *   0xFFFF            -> "none": kind 0xFF, low 0xFFFF, high unchanged
 *   bits 15..14 == 0  -> kind 0: low = bits 8..0, high = packed >> 9
 *   bits 15..14 != 0  -> kind = tag (1 or 2), or 3 for any other tag;
 *                        low = bits 13..0, high unchanged
 * The "high" value is passed in and returned unchanged on the paths
 * that do not write it. */
#define PACKED_ID_NONE         0xFFFF
#define PACKED_ID_TAG_SHIFT    14
#define PACKED_ID_PAYLOAD_MASK 0x3FFF
#define PACKED_ID_SUB_MASK     0x1FF
#define PACKED_ID_SUB_SHIFT    9
#define PACKED_ID_NONE_KIND    0xFF
#define PACKED_ID_KIND_ZERO    0
#define PACKED_ID_KIND_OTHER   3
#define PACKED_ID_TAG_KIND_A   1 /* tag 1 keeps its value as the kind */
#define PACKED_ID_TAG_KIND_B   2 /* tag 2 keeps its value as the kind */

PackedIdFields decode_packed_id_decodePackedIdFields_802C54C(u32 packed, u32 high_in) {
    /* Sentinel: nothing to decode, high value untouched. */
    if (packed == PACKED_ID_NONE) {
        return (PackedIdFields){PACKED_ID_NONE_KIND, PACKED_ID_NONE, high_in};
    }

    u32 tag = packed >> PACKED_ID_TAG_SHIFT;

    /* Tag 0: a short field plus a high field taken from the upper bits. */
    if (tag == PACKED_ID_KIND_ZERO) {
        return (PackedIdFields){PACKED_ID_KIND_ZERO, packed & PACKED_ID_SUB_MASK, packed >> PACKED_ID_SUB_SHIFT};
    }

    /* Tags 1 and 2 keep their value as the kind; any other tag maps to 3. */
    u32 kind = (tag == PACKED_ID_TAG_KIND_A || tag == PACKED_ID_TAG_KIND_B) ? tag : PACKED_ID_KIND_OTHER;
    return (PackedIdFields){kind, packed & PACKED_ID_PAYLOAD_MASK, high_in};
}

/* decodePackedIdFields_802C54C(r0 = lr) -> r0, r1, r2 */
Next decodePackedIdFields_802C54C(void) {
    PackedIdFields fields = decode_packed_id_decodePackedIdFields_802C54C(R0, R2);
    R0 = fields.kind;
    R1 = fields.low;
    R2 = fields.high;
    RETURN_TO_CALLER();
}

/* ── battle_fillChipSelectRow_802C588 ── */
#define CHIP_SELECT_FIRST_TILE 0xC1E8u
#define CHIP_SELECT_ROW_LEN    0x2Au

/* Fill the chip-select row with consecutive tile values. */
void battle_fillChipSelectRow(u16 *dest) {
    u16 *row = (u16 *)(uintptr_t)dest;

    for (u32 i = 0; i < CHIP_SELECT_ROW_LEN; i++) {
        row[i] = CHIP_SELECT_FIRST_TILE + i;
    }
}

/* battle_fillChipSelectRow_802C588(r0 = dest) */
Next battle_fillChipSelectRow_802C588(void) {
    battle_fillChipSelectRow(G(u16, R0));
    RETURN_TO_CALLER();
}

/* ── chipFolder_ClearTilemapArea_802C59C ── */
/* Fill 42 halfwords (84 bytes) of tilemap memory at the destination with the blank-tile value 0x90C6.
 * The original leaves the destination register advanced past the area, but that register is
 * clobbered by contract, so the result is not returned. */
#define CHIP_FOLDER_BLANK_TILE  0x90C6
#define CHIP_FOLDER_CLEAR_COUNT 42

void chipFolder_clear_tilemap_area(u16 *tilemap) {
    for (u32 i = 0; i < CHIP_FOLDER_CLEAR_COUNT; i++) {
        tilemap[i] = CHIP_FOLDER_BLANK_TILE;
    }
}

/* chipFolder_ClearTilemapArea_802C59C(r0 = tilemap destination) */
Next chipFolder_ClearTilemapArea_802C59C(void) {
    chipFolder_clear_tilemap_area(G(u16, R0));
    RETURN_TO_CALLER();
}

/* ── textWindow_openDialog_802C5B0 ── */
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);
/* generated wrapper: blitTileBlockToRowBuffer_802C4B6 calls its typed function copy_tile_block_rows directly (C values, no guest registers) */
static inline u32 call_blitTileBlockToRowBuffer_802C4B6_textWindow_openDialog_802C5B0(u32 column, u32 row, u16 *src,
                                                                                      u32 width, u32 height) {
    return (u32)(uintptr_t)copy_tile_block_rows(column, row, src, width, height);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

/* Dialog text layout: where the glyph chunk is drawn and the block copied into the row buffer. */
enum {
    DIALOG_TEXT_GLYPH_CHUNK = 5,     /* glyph chunk index of the dialog text */
    DIALOG_TEXT_VRAM = 0x600BA80,    /* VRAM address the dialog text tiles are drawn to */
    DIALOG_TEXT_WIDTH = 0xA,         /* dialog text width */
    DIALOG_TEXT_PALETTE_OFFSET = 8,  /* palette offset of the dialog text */
    DIALOG_BLIT_X = 2,               /* block x offset in the row buffer */
    DIALOG_BLIT_Y = 0xC,             /* block y offset in the row buffer */
    DIALOG_BLIT_WIDTH = 0xA,         /* block width in halfwords */
    DIALOG_BLIT_HEIGHT = 2,          /* block height in halfwords */
    DIALOG_STACK_FRAME_BYTES = 0x88, /* stack depth at which the callees run */
};

/* Open the dialog window: record the window id in the toolkit's window state,
 * then render the dialog text and draw its tile block into the row buffer.
 * Returns what the row buffer blit returns. */
u32 textWindow_openDialog(u32 windowId, u16 *textScript) {
    S200A220 *windowState = eToolkit.Unk200a220_Ptr;
    windowState->Unk_08 = windowId;

    render_text_entry(textScript, DIALOG_TEXT_GLYPH_CHUNK, A_unk_2035320, DIALOG_TEXT_VRAM, DIALOG_TEXT_WIDTH, 1,
                      A_dword_86B7AE0, DIALOG_TEXT_PALETTE_OFFSET);
    return call_blitTileBlockToRowBuffer_802C4B6_textWindow_openDialog_802C5B0(
        DIALOG_BLIT_X, DIALOG_BLIT_Y, dialog_panel_tiles, DIALOG_BLIT_WIDTH, DIALOG_BLIT_HEIGHT);
}

/* textWindow_openDialog_802C5B0: opens the dialog window for the window id it is given */
Next textWindow_openDialog_802C5B0(void) {
    /* register form: the callees must run on the original's stack frame, which sits
     * 0x88 bytes below the entry SP (saved r4-r7/lr, the 0x70 buffer, the pushed r6),
     * so their stack traffic lands at the same addresses. */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    SP -= DIALOG_STACK_FRAME_BYTES;
    u32 rowBufferCursor = textWindow_openDialog(R0, G(u16, A_TextScript8736D74));
    SP += DIALOG_STACK_FRAME_BYTES;
    R2 = rowBufferCursor;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── submenu_drawCounterPanel_802C5E6 ── */
u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C_sub_802C5E6(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);

enum {
    ZERO_VALUE_DIGIT_COUNT = 4, /* digit count used to place the number when the value is zero */
    LABEL_TEXT_ENTRY = 6,       /* text entry drawn for a nonzero value */
    NUMBER_TEXT_ENTRY_submenu_drawCounterPanel_802C5E6 = 1, /* text entry drawn for the number */
    LABEL_VRAM_DEST = 0x600BC40,
    NUMBER_VRAM_DEST = 0x600BA80,
    LABEL_WIDTH = 3,
    NUMBER_RIGHT_COLUMN = 10, /* the number's width is this minus its digit count */
    TEXT_LINES_submenu_drawCounterPanel_802C5E6 = 1,
    TEXT_PALETTE_OFFSET_submenu_drawCounterPanel_802C5E6 = 8,
    PANEL_COLUMN_submenu_drawCounterPanel_802C5E6 = 2,
    PANEL_ROW_submenu_drawCounterPanel_802C5E6 = 12,
    PANEL_WIDTH_submenu_drawCounterPanel_802C5E6 = 10,
    PANEL_HEIGHT_submenu_drawCounterPanel_802C5E6 = 2
};

/* Draws the counter panel for a value. A nonzero value is stored in the
 * toolkit's buffer and gets its label drawn first; zero counts as four digits.
 * The number is then drawn with a width based on its digit count, followed by
 * the panel's tile block. */
CounterPanelResult draw_counter_panel(u32 value, u16 *text_archive) {
    u32 digit_count;

    if (value == 0) {
        digit_count = ZERO_VALUE_DIGIT_COUNT;
    } else {
        /* The two extra conversion inputs only pass through to unused results. */
        u32 bcd_value = bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
        digit_count = call_countHexDigits_8000C5C_sub_802C5E6(bcd_value);

        /* Store the raw value in the toolkit's buffer, then draw the label. */
        S200A220 *buffer = eToolkit.Unk200a220_Ptr;
        buffer->Unk_08 = value;
        render_text_entry(text_archive, LABEL_TEXT_ENTRY, A_unk_20354E0, LABEL_VRAM_DEST, LABEL_WIDTH,
                          TEXT_LINES_submenu_drawCounterPanel_802C5E6, A_dword_86B7AE0,
                          TEXT_PALETTE_OFFSET_submenu_drawCounterPanel_802C5E6);
    }

    /* Draw the number, right-aligned by digit count. */
    RenderedText number = render_text_entry(text_archive, NUMBER_TEXT_ENTRY_submenu_drawCounterPanel_802C5E6,
                                            A_unk_2035320, NUMBER_VRAM_DEST, NUMBER_RIGHT_COLUMN - digit_count,
                                            TEXT_LINES_submenu_drawCounterPanel_802C5E6, A_dword_86B7AE0,
                                            TEXT_PALETTE_OFFSET_submenu_drawCounterPanel_802C5E6);

    /* Blit the tile block to the row buffer. */
    CounterPanelResult result;
    result.blit_result = (uintptr_t)copy_tile_block_rows(
        PANEL_COLUMN_submenu_drawCounterPanel_802C5E6, PANEL_ROW_submenu_drawCounterPanel_802C5E6, dialog_panel_tiles,
        PANEL_WIDTH_submenu_drawCounterPanel_802C5E6, PANEL_HEIGHT_submenu_drawCounterPanel_802C5E6);
    result.renderer_left_first = number.left_r6;
    result.renderer_left_second = number.left_r7;
    return result;
}

/* submenu_drawCounterPanel_802C5E6: draws the counter panel for r0; r5 is kept. */
Next submenu_drawCounterPanel_802C5E6(void) {
    u32 saved = R5;
    CounterPanelResult panel = draw_counter_panel(R0, G(u16, A_TextScript8736D74));
    R2 = panel.blit_result;
    R5 = saved;
    R6 = panel.renderer_left_first;
    R7 = panel.renderer_left_second;
    RETURN_TO_CALLER();
}

/* ── submenu_drawNumberPanel_802C646 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);

enum {
    ZERO_VALUE_DIGITS = 4, /* layout width used when the value is zero */

    NUMBER_TEXT_ENTRY = 6, /* script entry that prints the number */
    NUMBER_TEXT_WIDTH = 3,
    NUMBER_TEXT_VRAM = 0x600BC40,

    LABEL_TEXT_FIRST_ENTRY = 6, /* the label's script entry is this plus the digit count */
    LABEL_TEXT_MAX_WIDTH = 10,  /* the label's width is this minus the digit count */
    LABEL_TEXT_VRAM = 0x600BA80,

    TEXT_LINES = 1,
    TEXT_PALETTE_OFFSET = 8,

    PANEL_COLUMN = 2,
    PANEL_ROW = 12,
    PANEL_WIDTH = 10,
    PANEL_HEIGHT = 2
};

/* What the panel drawing leaves behind for the caller */

/* Draw a number with its label into VRAM, then blit the 10x2 tile block under it.
 * A zero value renders no new number text and is laid out as 4 digits wide. */
NumberPanel draw_number_panel(u16 *text_script, u32 value) {
    NumberPanel panel;
    u32 digits = ZERO_VALUE_DIGITS;

    if (value != 0) {
        u32 packed_digits = bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
        digits = count_hex_digits_countHexDigits_8000C5C(packed_digits);

        /* the number the text script prints */
        S200A220 *text_state = eToolkit.Unk200a220_Ptr;
        text_state->Unk_08 = value;

        render_text_entry(text_script, NUMBER_TEXT_ENTRY, A_unk_20354E0, NUMBER_TEXT_VRAM, NUMBER_TEXT_WIDTH,
                          TEXT_LINES, A_dword_86B7AE0, TEXT_PALETTE_OFFSET);
    }

    /* the script entry and width depend on how many digits there are */
    panel.label_text =
        render_text_entry(text_script, digits + LABEL_TEXT_FIRST_ENTRY, A_unk_2035320, LABEL_TEXT_VRAM,
                          LABEL_TEXT_MAX_WIDTH - digits, TEXT_LINES, A_dword_86B7AE0, TEXT_PALETTE_OFFSET);

    panel.blit_result =
        (uintptr_t)copy_tile_block_rows(PANEL_COLUMN, PANEL_ROW, dialog_panel_tiles, PANEL_WIDTH, PANEL_HEIGHT);

    return panel;
}

/* submenu_drawNumberPanel_802C646(r0 = number to show, r10 = toolkit) */
Next submenu_drawNumberPanel_802C646(void) {
    u32 saved_r5 = R5;
    NumberPanel panel = draw_number_panel(G(u16, A_TextScript8736D74), R0);
    R2 = panel.blit_result;
    R5 = saved_r5;
    R6 = panel.label_text.left_r6;
    R7 = panel.label_text.left_r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawCounterDigitsToRow_802C6EC ── */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);

#define NUMBER_TILE_BANK 0x90A0u /* first tile index of the digit glyphs */

enum {
    MAX_DRAWN_VALUE = 11,          /* larger values are drawn as this one */
    MAX_VALUE_TILE_BANK = 1 << 12, /* its glyph sits this many tiles further in */
    BLANK_DIGIT = 10,              /* glyph index of the empty digit */
    DRAWN_DIGIT_SLOTS = 5,
    NUMBER_COLUMN = 16,
    NUMBER_ROW = 6,
    GLYPH_TILES = 2, /* each glyph is two tiles high */
    DECIMAL_DIGIT_BITS = 4,
    DECIMAL_DIGIT_MASK = 0xF
};

/* Draw a small number as tile glyphs, right-aligned in five digit slots. Values of 11 and
 * more have a glyph of their own. */
void draw_value_as_tiles(u32 value) {
    u16 tiles[GLYPH_TILES][DRAWN_DIGIT_SLOTS];
    bool is_maximum = (s32)value >= MAX_DRAWN_VALUE;
    u32 bank = is_maximum ? NUMBER_TILE_BANK + MAX_VALUE_TILE_BANK : NUMBER_TILE_BANK;
    u32 digits = is_maximum ? MAX_DRAWN_VALUE : bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
    u32 digit_count = is_maximum ? 1 : count_hex_digits_countHexDigits_8000C5C(digits);

    for (u32 i = 0; i < DRAWN_DIGIT_SLOTS; i++) {
        tiles[0][i] = NUMBER_TILE_BANK + BLANK_DIGIT * GLYPH_TILES;
        tiles[1][i] = tiles[0][i] + 1;
    }

    u32 slot = DRAWN_DIGIT_SLOTS - 1;
    do {
        tiles[0][slot] = bank + (digits & DECIMAL_DIGIT_MASK) * GLYPH_TILES;
        tiles[1][slot] = tiles[0][slot] + 1;
        digits >>= DECIMAL_DIGIT_BITS;
        slot--;
        digit_count--;
    } while ((s32)digit_count > 0);

    copy_tile_block_rows(NUMBER_COLUMN, NUMBER_ROW, &tiles[0][0], DRAWN_DIGIT_SLOTS, GLYPH_TILES);
}

/* battle_drawCounterDigitsToRow_802C6EC(r0 = value to draw); r4-r6 are kept */
Next battle_drawCounterDigitsToRow_802C6EC(void) {
    draw_value_as_tiles(R0);
    RETURN_TO_CALLER();
}

/* ── drawChipNameTileRow ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);

enum {
    CHIP_LABEL_WIDTH = 8,
    CHIP_LABEL_VRAM = 0x600BA80,
    CHIP_LETTER_WIDTH = 1,
    CHIP_LETTER_VRAM = 0x600BC80,
    CHIP_LETTER_TILES = 0x91E4, /* the background entries of its upper and lower tile */
    CHIP_LABEL_LINES = 1,
    CHIP_TEXT_PALETTE = 8,

    CHIP_NAME_COLUMN = 2,
    CHIP_CODE_COLUMN = 11,
    CHIP_TEXT_ROW = 12,
    CHIP_NAME_BLOCK_WIDTH = 9,
    CHIP_TEXT_BLOCK_HEIGHT = 2
};

/* Write a chip's name and its code letter into the window of the chip select. The names come in two archives of 256. */
void draw_chip_name_tile_row(u32 chip, u32 code) {
    u16 *const *names = (u16 *const *)(uintptr_t)A_off_802C7C4;
    render_text_entry(names[chip >> 8], chip & 0xFF, A_unk_2035320, CHIP_LABEL_VRAM, CHIP_LABEL_WIDTH, CHIP_LABEL_LINES,
                      A_dword_86B7AE0, CHIP_TEXT_PALETTE);
    copy_tile_block_rows(CHIP_NAME_COLUMN, CHIP_TEXT_ROW, (u16 *)&byte_802C7EC, CHIP_NAME_BLOCK_WIDTH,
                         CHIP_TEXT_BLOCK_HEIGHT);

    u16 code_tiles[CHIP_TEXT_BLOCK_HEIGHT] = {CHIP_LETTER_TILES, CHIP_LETTER_TILES + 1};
    copy_tile_block_rows(CHIP_CODE_COLUMN, CHIP_TEXT_ROW, code_tiles, 1, CHIP_TEXT_BLOCK_HEIGHT);
    render_text_entry((u16 *)(uintptr_t)A_TextScript86EF71C, code, A_unk_2035520, CHIP_LETTER_VRAM, CHIP_LETTER_WIDTH,
                      CHIP_LABEL_LINES, A_dword_86B7AE0, CHIP_TEXT_PALETTE);
}

/* drawChipNameTileRow(r0 = chip, r1 = code) */
Next drawChipNameTileRow(void) {
    draw_chip_name_tile_row(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_drawChipSelectRowTilemapBlock_802C810 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);
/* generated wrapper: blitTileBlockToRowBuffer_802C4B6 calls its typed function copy_tile_block_rows directly (C values, no guest registers) */
static inline void call_blitTileBlockToRowBuffer_802C4B6_battle_drawChipSelectRowTilemapBlock_802C810(u32 column,
                                                                                                      u32 row, u16 *src,
                                                                                                      u32 width,
                                                                                                      u32 height) {
    (u32)(uintptr_t) copy_tile_block_rows(column, row, src, width, height);
}

/* Each row index selects one of two 10-byte tile strips (A_off_802C82C table). */
#define CHIP_SELECT_BLIT_ORIGIN_X 2
#define CHIP_SELECT_BLIT_ORIGIN_Y 0xE
#define CHIP_SELECT_BLIT_WIDTH    0xA
#define CHIP_SELECT_BLIT_MODE     1

/* Draw the tile block for one chip-select row into the row buffer. */
void battle_drawChipSelectRowTilemapBlock(u32 row) {
    /* Table of tile strip pointers indexed by row */
    u16 *tile_strip = chip_select_row_tiles[row];
    call_blitTileBlockToRowBuffer_802C4B6_battle_drawChipSelectRowTilemapBlock_802C810(
        CHIP_SELECT_BLIT_ORIGIN_X, CHIP_SELECT_BLIT_ORIGIN_Y, tile_strip, CHIP_SELECT_BLIT_WIDTH,
        CHIP_SELECT_BLIT_MODE);
}

/* battle_drawChipSelectRowTilemapBlock_802C810(row from the first argument register)
 * The blit call leaves its own results in the output registers; nothing is rewritten here. */
Next battle_drawChipSelectRowTilemapBlock_802C810(void) {
    battle_drawChipSelectRowTilemapBlock(R0);
    RETURN_TO_CALLER();
}

/* ── battle_chipSelectDrawMeterBlocks_802C85C ── */
u16 *copy_tile_block_rows(u32 column, u32 row, u16 *src, u32 width, u32 height);
/* battle_chipSelectDrawMeterBlocks_802C85C: 0802C85C-0802C8B0 THUMB, bn6f asm03_0.s:14067 */

enum {
    METER_BLINK_FRAME_FLAG = 0x10, /* frame flag bit that selects the second tile set */
    SECOND_TILE_SET_OFFSET = 4,    /* byte offset of the second set in the tile-set table */
    METER_COLUMN = 10,
    METER_ROW = 4,
    METER_WIDTH = 4,
    METER_HEIGHT = 2
};

/* Draws the blinking meter blocks of the chip-select screen.
 * Does nothing while the pulse phase is zero. Otherwise it picks one of two
 * tile sets from a bit of the current frame flags and blits it into the row buffer. */
void draw_meter_blocks(S20364C0 *chip_select) {
    if (chip_select->PulsePhase == 0) {
        return;
    }

    u16 frame_flags = *eToolkit.CurFramePtr;
    u32 table_offset = (frame_flags & METER_BLINK_FRAME_FLAG) ? SECOND_TILE_SET_OFFSET : 0;
    u16 *tile_blocks = meter_tile_sets[table_offset / sizeof(*meter_tile_sets)];

    copy_tile_block_rows(METER_COLUMN, METER_ROW, tile_blocks, METER_WIDTH, METER_HEIGHT);
}

/* battle_chipSelectDrawMeterBlocks_802C85C(r5 = object) */
Next battle_chipSelectDrawMeterBlocks_802C85C(void) {
    draw_meter_blocks(G(S20364C0, R5));
    RETURN_TO_CALLER();
}
