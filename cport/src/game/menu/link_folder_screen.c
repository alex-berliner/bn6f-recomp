/*
 * menu/link_folder_screen.c
 * The screen before a link battle: folder check, rules and player boxes.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── menu_resetToState10_8130020 ── */
LinkSyncRecord *copy_link_state_to_end(void);
u32 hide_chatbox_visible(void);
call_getStructFrom2008450_result_e_setEntryValue0C store_entry_value(u32 entry_index_raw, u32 value);
void spawn_estruct_records(EmotionRecord *table_addr);
u32 apply_obj_oam_attr(u32 attrIndex, u32 structIndex);

enum {
    LINK_MESSAGE_LEAVING = 0xFEDB, /* what the other side reads in the record */
    MENU_STEP_WAIT_FOR_PARTNER = 0x10,
    PARTNER_OAM_STRUCT = 6
};

/* Tell the other side that this one leaves the comparison, and draw the menu as at the start. */
void start_camera_chatbox_step(SubMenu *menu) {
    LinkSyncRecord *record = copy_link_state_to_end();

    record->unk_0A = LINK_MESSAGE_LEAVING;
    menu->CursorBPrev = 0;
    record->State = 0;
    menu->JumpOffset02 = MENU_STEP_WAIT_FOR_PARTNER;
    menu->ByteTimer = 0;
    menu->JumpOffset03 = 0;
    hide_chatbox_visible();
    store_entry_value(menu->PieceY, 1);
    spawn_estruct_records(eStructSpawnRecordsB_812F064);
    apply_obj_oam_attr(0, PARTNER_OAM_STRUCT);
}

/* menu_resetToState10_8130020(r5 = menu) */
Next menu_resetToState10_8130020(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    start_camera_chatbox_step(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── camera_beginLinkPan ── */
Rec_unk_2037780 *t4_work_area_address(void);
LinkSyncRecord *copy_link_state_to_end(void);

enum { LINK_PAN_STATE = 8, LINK_PAN_MODE = 2, LINK_PAN_FLAG = 0x8000 };

/* Start the camera pan of a link step: store the pan value in the menu, and send the mode
 * and the value to the other player. */
void begin_link_pan(SubMenu *menu) {
    menu->JumpOffset02 = LINK_PAN_STATE;
    menu->JumpOffset03 = 0;
    menu->ListRow = t4_work_area_address()->unk_0C | LINK_PAN_FLAG;

    LinkSyncRecord *sent = copy_link_state_to_end();
    menu->CursorBPrev = LINK_PAN_MODE;
    sent->State = LINK_PAN_MODE;
    sent->unk_0A = menu->ListRow;
}

Next camera_beginLinkPan(void) {
    u32 saved_r4 = R4;
    begin_link_pan(G(SubMenu, R5));
    R4 = saved_r4;
    R1 = LINK_PAN_MODE;
    R2 = LINK_PAN_FLAG;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── t4_sceneInit ── */
void zero_fill_vram_zeroFillVRAM(void);
/* generated wrapper: zeroFillVRAM calls its typed function zero_fill_vram_zeroFillVRAM directly (C values, no guest registers) */
static inline void call_zeroFillVRAM_t4_sceneInit(void) {
    zero_fill_vram_zeroFillVRAM();
}

void zero_fill_palette_3001960(void);
/* generated wrapper: ZeroFill_byte_3001960 calls its typed function zero_fill_palette_3001960 directly (C values, no guest registers) */
static inline void call_ZeroFill_byte_3001960_t4_sceneInit(void) {
    zero_fill_palette_3001960();
}

void zero_fill_bg_tile_id_blocks(void);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_t4_sceneInit(void) {
    zero_fill_bg_tile_id_blocks();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_t4_sceneInit(void) {
    reset_entity_records();
}

void queue_text_chars(void);
/* generated wrapper: t4_queueTextChars calls its typed function queue_text_chars directly (C values, no guest registers) */
static inline void call_t4_queueTextChars(void) {
    queue_text_chars();
}

void load_battle_hud_assets(void);
/* generated wrapper: sprite_loadBattleHudAssets calls its typed function load_battle_hud_assets directly (C values, no guest registers) */
static inline void call_sprite_loadBattleHudAssets(void) {
    load_battle_hud_assets();
}

void load_records_and_init_emotions(void);
/* generated wrapper: scene_loadRecordsAndInitEmotions_81301DC calls its typed function load_records_and_init_emotions directly (C values, no guest registers) */
static inline void call_scene_loadRecordsAndInitEmotions_81301DC(void) {
    load_records_and_init_emotions();
}

void render_folder_name_gfx(void);
/* generated wrapper: scene_renderFolderNameGfx_8130208 calls its typed function render_folder_name_gfx directly (C values, no guest registers) */
static inline void call_scene_renderFolderNameGfx_8130208(void) {
    render_folder_name_gfx();
}

choice_oam_regs queue_choice_oam(u32 saved_first, u32 saved_second, u32 saved_third, u32 saved_fourth);
/* generated wrapper: object_queueChoiceOam calls its typed function queue_choice_oam directly (C values, no guest registers) */
static inline void call_object_queueChoiceOam(void) {
    queue_choice_oam(0, 0, 0, 0);
}

Rec_unk_2037780 *t4_work_area_address(void);
u32 apply_overlay_palette(u32 entry_index);
u32 hide_chatbox_visible(void);
void zero_fill_by_eight_words(u32 dest, u32 size);
CopyTilesResult copy_scene_background(void);
PlayerBoxResult draw_player_box(void);
void refresh_chip_pack_buffer(void);
void draw_folder_screen(void);
anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

#define SCENE_DISPCNT   0x1F40
#define SCENE_WORK_SIZE 0x80

enum {
    SCENE_PALETTE_ENTRY = 0x10,
    /* halfword positions in the render info */
    RENDER_DISPCNT_HALFWORD = 0,
    RENDER_FIRST_SCROLL_HALFWORD = 8,
    RENDER_LAST_SCROLL_HALFWORD = 13,
    SCENE_FADE_TYPE = 8,
    SCENE_FADE_STEP = 0x10,
    FIRST_FADE_SLOT_OFFSET_t4_sceneInit = 0
};

/* Set up the scene: clear video memory and work RAM, reset the display, load the
 * HUD, background and folder graphics, draw the screen and start the screen fade. */
ScreenFadeResult init_scene_t4_sceneInit(SubMenu *menu) {
    Rec_unk_2037780 *work = t4_work_area_address();

    call_zeroFillVRAM_t4_sceneInit();
    call_ZeroFill_byte_3001960_t4_sceneInit();
    call_ZeroFillGFX30025c0_t4_sceneInit();
    apply_overlay_palette(SCENE_PALETTE_ENTRY);
    call_battle_resetEStructRecords_8046664_t4_sceneInit();
    hide_chatbox_visible();

    /* set the display control and reset the six background scroll values */
    u16 *render_halfwords = (u16 *)eToolkit.RenderInfoPtr;
    render_halfwords[RENDER_DISPCNT_HALFWORD] = SCENE_DISPCNT;
    for (u32 i = RENDER_FIRST_SCROLL_HALFWORD; i <= RENDER_LAST_SCROLL_HALFWORD; i++) {
        render_halfwords[i] = 0;
    }

    zero_fill_by_eight_words((uintptr_t)work, SCENE_WORK_SIZE);

    call_t4_queueTextChars();
    call_sprite_loadBattleHudAssets();
    copy_scene_background();
    call_scene_loadRecordsAndInitEmotions_81301DC();
    call_scene_renderFolderNameGfx_8130208();
    call_object_queueChoiceOam();

    draw_player_box();
    refresh_chip_pack_buffer();
    draw_folder_screen();

    /* start the menu's animation at the first entry of the table */
    anim_table_read_result anim = read_anim_table_byte(0, dword_8129180);
    menu->Unk_17 = anim.index;
    *(u8 *)&menu->ScrollX = anim.byte; /* only the low byte is written */

    /* its results and flags are what this function returns with */
    ScreenFadeResult closed_result =
        set_screen_fade(SCENE_FADE_TYPE, SCENE_FADE_STEP, FIRST_FADE_SLOT_OFFSET_t4_sceneInit);
    return closed_result;
}

/* t4_sceneInit: output registers and flags are those of the screen fade start.
 * The callees' register code can change the saved registers, so they are put back. */
Next t4_sceneInit(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ScreenFadeResult fade = init_scene_t4_sceneInit(G(SubMenu, saved_r5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R0 = fade.fade_index, R1 = fade.timer;
    R2 = fade.fade_params, R3 = fade.slot_offset;
    SET_FLAGS_CMP(fade.cmpLhs, fade.cmpRhs);
    RETURN_TO_CALLER();
}

/* ── sprite_loadBattleHudAssets ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_and_load_init_refs(void);
/* generated wrapper: decomp_buildInitRefTable_812AF3C calls its typed function build_and_load_init_refs directly (C values, no guest registers) */
static inline void call_decomp_buildInitRefTable_812AF3C_sprite_loadBattleHudAssets(void) {
    build_and_load_init_refs();
}

void load_decompressed_asset(void);
/* generated wrapper: loadDecompressedAsset_812AF78 calls its typed function load_decompressed_asset directly (C values, no guest registers) */
static inline void call_loadDecompressedAsset_812AF78_sprite_loadBattleHudAssets(void) {
    load_decompressed_asset();
}

void load_init_refs(void);
/* generated wrapper: sprite_decompressInitRefAssets_812AFA4 calls its typed function load_init_refs directly (C values, no guest registers) */
static inline void call_sprite_decompressInitRefAssets_812AFA4(void) {
    load_init_refs();
}

CopyListResult process_copy_list(const CopyListEntry *entry);

/* Load the battle HUD sprite and palette assets: run the three decompression
 * setup steps, then process the HUD's own copy list (tiles, sprites, palette). */
void load_battle_hud_assets(void) {
    call_decomp_buildInitRefTable_812AF3C_sprite_loadBattleHudAssets();
    call_loadDecompressedAsset_812AF78_sprite_loadBattleHudAssets();
    call_sprite_decompressInitRefAssets_812AFA4();
    /* The list is not empty, so the two carry-over values of the copy routine
     * are not needed: its entries replace them. */
    process_copy_list(byte_8130124);
}

/* sprite_loadBattleHudAssets: no arguments and no computed results. */
Next sprite_loadBattleHudAssets(void) {
    load_battle_hud_assets();
    RETURN_TO_CALLER();
}

/* ── t4_loadSceneBackground ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    SCENE_TILE_BLOCK = 1,        /* BG tile block that receives the scene map */
    SCENE_MAP_WIDTH_TILES = 30,  /* one screen across */
    SCENE_MAP_HEIGHT_TILES = 20, /* one screen down */
};

/* Copy the whole-screen background map in RAM into the scene's BG tile block. */
CopyTilesResult copy_scene_background(void) {
    /* the RAM tile map has no typed global, so its pointer is made from its address */
    return copy_background_tile_block(0, 0, SCENE_TILE_BLOCK, unk_201F820, SCENE_MAP_WIDTH_TILES,
                                      SCENE_MAP_HEIGHT_TILES);
}

void load_scene_background(void) {
    copy_scene_background();
}

/* t4_loadSceneBackground: no inputs. */
Next t4_loadSceneBackground(void) {
    CopyTilesResult copy = copy_scene_background();
    R2 = copy.offset;
    RETURN_TO_CALLER();
}

/* ── t4_queueTextChars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *t4_work_area_address(void);
/* generated wrapper: t4_getWork calls its typed function t4_work_area_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_t4_getWork_t4_queueTextChars(void) {
    return t4_work_area_address();
}

void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_t4_queueTextChars(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* t4_queueTextChars (0x08130194): queue the text-stream header and the
 * characters of the current text list into the text buffer, then clear
 * the work item's pending flag. */

enum {
    TEXT_QUEUE_CLEAR_BYTES = 0x10, /* bytes of the text buffer zeroed before queuing */
    TEXT_QUEUE_HEADER_CHAR = 0x26  /* character code of the leading header entry */
};

/* The toolkit's text source, layout as this function uses it. */
typedef struct TextSourceRecord {
    u8 pad_00[5];
    u8 CharCount;
} TextSourceRecord;

/* Fills the text buffer with a header pair (header code, 1), then one
 * (char, 1) pair per character from the toolkit's text source. The
 * character loop always runs at least once, so a zero count still emits
 * one pair. */
void queue_text_chars(void) {
    Rec_unk_2037780 *work = call_t4_getWork_t4_queueTextChars();

    call_ZeroFillByEightWords_t4_queueTextChars(A_word_2023FA0, TEXT_QUEUE_CLEAR_BYTES);

    Rec_word_2023FA0 *dest = word_2023FA0;
    dest->unk_00 = TEXT_QUEUE_HEADER_CHAR;
    dest->unk_02 = 1;
    dest++;

    const TextSourceRecord *text_source = (const TextSourceRecord *)eToolkit.S2001c04_Ptr;
    u32 char_count = text_source->CharCount;
    u8 *chars = unk_20018EC;

    u32 i = 0;
    do {
        dest->unk_00 = chars[i];
        dest->unk_02 = 1;
        dest++;
        i++;
    } while (i < char_count);

    work->unk_0C = 0;
}

/* t4_queueTextChars: no register inputs beyond r10 (always A_eToolkit).
 * The original restores r4-r7 with its pop, so they are not written here. */
Next t4_queueTextChars(void) {
    queue_text_chars();
    RETURN_TO_CALLER();
}

/* ── scene_loadRecordsAndInitEmotions_81301DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_scene_loadRecordsAndInitEmotions_81301DC(
    u32 record) {
    spawn_emotion_records(G(EmotionRecord, record));
}

EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);
/* generated wrapper: battle_initEmotionTableEntry_8046670 calls its typed function init_emotion_table_entry directly (C values, no guest registers) */
static inline void call_battle_initEmotionTableEntry_8046670_scene_loadRecordsAndInitEmotions_81301DC(u32 kind,
                                                                                                      u32 index,
                                                                                                      u32 value) {
    init_emotion_table_entry((u8)kind, index, value);
}

/* The toolkit's S2001c04 block, layout as this function uses it. */
typedef struct {
    u8 pad_00[5];
    u8 SlotCount; /* number of emotion entries to initialise */
} SceneSlotRecord;

enum {
    SCENE_EMOTION_KIND = 0x1F,    /* type byte given to every entry this scene creates */
    EMOTION_VALUE_INDEX_SHIFT = 8 /* the entry's value holds its index above the low byte */
};

/* Load the record table, then initialise one emotion entry per counted slot.
 * The body runs at least once, even when the count is 0. */
void load_records_and_init_emotions(void) {
    call_battle_spawnEStructRecordsFromTable_80465A0_scene_loadRecordsAndInitEmotions_81301DC(A_byte_812F044);

    u32 slot_count = ((SceneSlotRecord *)eToolkit.S2001c04_Ptr)->SlotCount;
    u32 slot = 0;
    do {
        call_battle_initEmotionTableEntry_8046670_scene_loadRecordsAndInitEmotions_81301DC(
            SCENE_EMOTION_KIND, slot, slot << EMOTION_VALUE_INDEX_SHIFT);
        slot++;
    } while (slot < slot_count);
}

/* scene_loadRecordsAndInitEmotions_81301DC: 081301DC-08130208 THUMB.
 * The original restores its saved registers on return, so the adapter writes no outputs. */
Next scene_loadRecordsAndInitEmotions_81301DC(void) {
    load_records_and_init_emotions();
    RETURN_TO_CALLER();
}

/* ── scene_renderFolderNameGfx_8130208 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
/* generated wrapper: renderTextGfx_8045F8C calls its typed function render_text_entry directly (C values, no guest registers) */
static inline void call_renderTextGfx_8045F8C_scene_renderFolderNameGfx_8130208(u32 text_base, u32 entry_index,
                                                                                u32 work_buffer, u32 vram_dest,
                                                                                u32 width, u32 lines, u32 glyph_tiles,
                                                                                u32 palette_offset) {
    render_text_entry(G(u16, text_base), entry_index, work_buffer, vram_dest, width, lines, glyph_tiles,
                      palette_offset);
}

enum {
    FOLDER_NAME_INDEX_MASK = 0xF, /* low nibble selects the folder name entry */
    FOLDER_NAME_WIDTH = 8         /* width of the rendered folder name */
};

/* Render the name of the currently selected folder name entry
 * (low nibble of word_2023FA0) from TextScriptFolderNames into VRAM. */
void render_folder_name_gfx(void) {
    u32 name_index = word_2023FA0[0].unk_00_u8 & FOLDER_NAME_INDEX_MASK;
    u32 work_buffer = off_8130240; /* byte_2017A00 */
    u32 vram_dest = dword_8130248; /* 0x06010C00 */

    call_renderTextGfx_8045F8C_scene_renderFolderNameGfx_8130208(A_TextScriptFolderNames, name_index, work_buffer,
                                                                 vram_dest, FOLDER_NAME_WIDTH, 1, A_dword_86B7AE0, 0);
}

/* scene_renderFolderNameGfx_8130208() */
Next scene_renderFolderNameGfx_8130208(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    render_folder_name_gfx();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_queueStaticOamBatch8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sprite_queueOamEntryThunk_802FE28(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

#define STRIP_SPRITE_COUNT 8
#define STRIP_X_STEP       (8 << 16) /* attr1 X sits in the high halfword of attr01: +8 pixels */
#define STRIP_TILE_STEP    2         /* each 8x16 sprite uses two tiles */
#define STRIP_QUEUE_ARG2   0
#define STRIP_QUEUE_ARG3   5

/* Queue the static strip of eight 8x16 sprites, left to right. */
void queue_static_sprite_strip(void) {
    u32 attr01 = dword_8130280; /* OAM attr0/attr1 of the leftmost sprite */
    u32 attr2 = dword_813028C;  /* OAM attr2 (tile, priority, palette) of the leftmost sprite */

    for (s32 i = 0; i < STRIP_SPRITE_COUNT; i++) {
        call_sprite_queueOamEntryThunk_802FE28(attr01, attr2, STRIP_QUEUE_ARG2, STRIP_QUEUE_ARG3);
        attr01 += STRIP_X_STEP;
        attr2 += STRIP_TILE_STEP;
    }
}

/* sprite_queueStaticOamBatch8() */
Next sprite_queueStaticOamBatch8(void) {
    queue_static_sprite_strip();
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStructIfSlotEmpty ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline bool call_getStructFrom2008450_battle_spawnEStructIfSlotEmpty(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return result.flagByte == 0;
}

void spawn_EStructRecordsAtPosition(EmotionRecord *table, u32 position, u32 spriteArg);
/* generated wrapper: battle_spawnEStructRecordsAtPosition calls its typed function spawn_EStructRecordsAtPosition directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsAtPosition_battle_spawnEStructIfSlotEmpty(u32 table, u32 position,
                                                                                            u32 spriteArg) {
    spawn_EStructRecordsAtPosition(G(EmotionRecord, table), position, spriteArg);
}

#define ESTRUCT_SPAWN_LIMIT 0x40 /* third argument to battle_spawnEStructRecordsAtPosition */

/* Spawns the slot-0 EStruct records when getStructFrom2008450(0) leaves Z set.
 * The original's bne skips the spawn when Z is clear. */
void spawn_estructs_if_slot_empty(void) {
    if (!call_getStructFrom2008450_battle_spawnEStructIfSlotEmpty(0)) {
        return;
    }
    call_battle_spawnEStructRecordsAtPosition_battle_spawnEStructIfSlotEmpty(A_battleEStructSlot0SpawnTable, 0,
                                                                             ESTRUCT_SPAWN_LIMIT);
}

/* battle_spawnEStructIfSlotEmpty: no register results; r0-r3 and the flags are clobbered. */
Next battle_spawnEStructIfSlotEmpty(void) {
    spawn_estructs_if_slot_empty();
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStruct1IfEmpty ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline bool call_getStructFrom2008450_battle_spawnEStruct1IfEmpty(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return result.flagByte == 0;
}

void spawn_EStructRecordsAtPosition(EmotionRecord *table, u32 position, u32 spriteArg);
/* generated wrapper: battle_spawnEStructRecordsAtPosition calls its typed function spawn_EStructRecordsAtPosition directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsAtPosition(u32 table, u32 position, u32 spriteArg) {
    spawn_EStructRecordsAtPosition(G(EmotionRecord, table), position, spriteArg);
}

enum { ESTRUCT_SLOT1_SPAWN_X = 0xB0 };

/* Spawn the battle records for slot 1 only if the slot is free. */
void spawn_estruct1_if_empty(void) {
    if (!call_getStructFrom2008450_battle_spawnEStruct1IfEmpty(1)) {
        return;
    }

    call_battle_spawnEStructRecordsAtPosition(A_battleEStructSlot1SpawnTable, 1, ESTRUCT_SLOT1_SPAWN_X);
}

/* inputs: lr; outputs: -; clobbers: nz c v r0 r1 r2 r3 lr; preserved: r4 r5 r6 r7 */
Next battle_spawnEStruct1IfEmpty(void) {
    spawn_estruct1_if_empty();
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStructRecordsAtPosition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(EmotionRecord *record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_battle_spawnEStructRecordsAtPosition(
    EmotionRecord *record) {
    spawn_emotion_records(record);
}

StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    BattleObject *address;
    bool unused;
} call_getStructFrom2008450_result_battle_spawnEStructRecordsAtPosition;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_battle_spawnEStructRecordsAtPosition
call_getStructFrom2008450_battle_spawnEStructRecordsAtPosition(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_battle_spawnEStructRecordsAtPosition){result.address,
                                                                                   result.flagByte == 0};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_battle_spawnEStructRecordsAtPosition(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

enum { ESTRUCT_SPAWN_Y = 0x44 };

/* Spawn the table's records, then position the sprite if its slot is in use. */
void spawn_EStructRecordsAtPosition(EmotionRecord *table, u32 position, u32 spriteX) {
    call_battle_spawnEStructRecordsFromTable_80465A0_battle_spawnEStructRecordsAtPosition(table);

    call_getStructFrom2008450_result_battle_spawnEStructRecordsAtPosition entry =
        call_getStructFrom2008450_battle_spawnEStructRecordsAtPosition(position);
    if (entry.unused) {
        return;
    }

    call_sprite_setCoordinates_battle_spawnEStructRecordsAtPosition(spriteX, ESTRUCT_SPAWN_Y, entry.address);
}

Next battle_spawnEStructRecordsAtPosition(void) {
    u32 entryR5 = R5;
    spawn_EStructRecordsAtPosition(G(EmotionRecord, R0), R1, R2);
    R5 = entryR5;
    RETURN_TO_CALLER();
}

/* ── e_setEntryValue0CWrap ── */
/* An entry index keeps only its low 15 bits. */
enum { ENTRY_INDEX_MASK = 0x7FFF };

call_getStructFrom2008450_result_e_setEntryValue0C set_entry_value_0C(u32 value, u32 index);

/* Write the value into field 0xC of the masked entry and pass on what the writer reports. */
call_getStructFrom2008450_result_e_setEntryValue0C store_entry_value(u32 entry_index_raw, u32 value) {
    return set_entry_value_0C(entry_index_raw & ENTRY_INDEX_MASK, value);
}

/* Same store, returning the masked entry index. */
u32 set_entry_value0c_wrap(u32 entry_index_raw, u32 value) {
    store_entry_value(entry_index_raw, value);
    return entry_index_raw & ENTRY_INDEX_MASK;
}

/* 081302F4: thin adapter. r4 and r5 are restored to their entry values,
 * as the original's pop {r4-r7,pc} does. */
Next e_setEntryValue0CWrap(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;

    call_getStructFrom2008450_result_e_setEntryValue0C found = store_entry_value(R0, R1);
    R2 = found.r2;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── t4_folderScreenHandleInput_8130370 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *t4_work_area_address(void);
/* generated wrapper: t4_getWork calls its typed function t4_work_area_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_t4_getWork_sub_8130370(void) {
    return t4_work_area_address();
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_sub_8130370(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_8130370(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

GridCursorMove move_grid_cursor(u32 keys, u32 window_rows, u32 wrap_enabled, SubMenu *base, u32 offset);
CursorMove move_cursor_left_right(u32 keys, u32 count, u32 flags, u32 index);
void refresh_chip_pack_buffer(void);
void draw_folder_screen(void);

/* Folder / chip-pack screen: one frame of cursor input and drawing. */

enum {
    ROW_TIMER_RESET = 0x1A, /* value written to the three row timers */
    GRID_WINDOW_ROWS = 1,
    RESULT_CONFIRM = 4,
    RESULT_CANCEL = 8,
    SFX_CONFIRM = 0x81,
    SFX_CANCEL = 0x83
};

/* Block behind the toolkit's S2001c04 pointer; layout as this function uses it. */
typedef struct {
    u8 pad_00[5];
    u8 lastIndex; /* last position of the left/right cursor */
} FolderCursorRange;

/* What the grid cursor mover leaves for this function's caller. */
typedef struct {
    u32 visible_last;
    u32 wrap_flag;
} FolderInputOutputs;

/* Held buttons, read through the toolkit's joypad pointer. */
static u32 read_held_buttons(void) {
    return eToolkit.JoypadPtr->LowSensitivityHeld;
}

/* Cancel was requested: set bit 0 of the menu's flags. */
static void set_cancel_flag(SubMenu *menu) {
    menu->MenuFlags |= 1;
}

/* outputs holds the caller's values, replaced only when the grid cursor runs. */
static FolderInputOutputs handle_folder_input(SubMenu *menu, FolderInputOutputs outputs) {
    /* The screen's work area is laid out as a submenu. */
    SubMenu *work = (SubMenu *)call_t4_getWork_sub_8130370();

    work->EntryCount = ROW_TIMER_RESET;
    work->PieceXOrCount = ROW_TIMER_RESET;
    work->PageScrollPrev = ROW_TIMER_RESET;

    /* Grid cursor active (1-based, 0 = not on the grid): move it. If it did not
     * consume the input, fall through to the left/right menu cursor. */
    bool grid_consumed = false;
    if (work->SubStateOffset != 0) {
        u32 keys = read_held_buttons();
        u32 cell_offset = dword_8130400[work->SubStateOffset - 1];
        GridCursorMove grid = move_grid_cursor(keys, GRID_WINDOW_ROWS, 0, work, cell_offset);
        outputs.visible_last = grid.visible_last;
        outputs.wrap_flag = grid.wrap_flag;
        grid_consumed = grid.result != 0;
    }

    if (!grid_consumed) {
        u32 item_count = ((const FolderCursorRange *)eToolkit.S2001c04_Ptr)->lastIndex + 1;
        u32 keys = read_held_buttons();
        CursorMove move = move_cursor_left_right(keys, item_count, 0, work->SubStateOffset);

        if (move.index != work->SubStateOffset) {
            work->SubStateOffset = move.index;
            refresh_chip_pack_buffer();
        }
    }

    draw_folder_screen();

    /* B cancels. A confirms, unless A is armed to act as cancel. */
    u32 result;
    if (!call_IsButtonPressed_sub_8130370(JOYPAD_B)) {
        set_cancel_flag(menu);
        result = RESULT_CANCEL;
    } else {
        if (call_IsButtonPressed_sub_8130370(JOYPAD_A)) {
            return outputs; /* A not pressed: nothing to do */
        }
        if (menu->ExitFlags != 0) {
            set_cancel_flag(menu);
            result = RESULT_CANCEL;
        } else {
            result = RESULT_CONFIRM;
        }
    }

    menu->CursorBPrev = result;
    /* The second sound argument is a leftover of the drawing in the original. */
    call_PlaySoundEffect_sub_8130370(result == RESULT_CONFIRM ? SFX_CONFIRM : SFX_CANCEL, 0);
    return outputs;
}

/* menu: the caller's menu state. */
void folder_menu_frame(SubMenu *menu) {
    FolderInputOutputs outputs = {0, 0};
    handle_folder_input(menu, outputs);
}

/* t4_folderScreenHandleInput_8130370: thin adapter. Restores the saved r4..r7
 * on return, as the original's pop does. */
Next t4_folderScreenHandleInput_8130370(void) {
    u32 r4_in = R4, r5_in = R5, r6_in = R6, r7_in = R7;
    R7 = r5_in;
    FolderInputOutputs out = handle_folder_input(G(SubMenu, r5_in), (FolderInputOutputs){R9, R12});
    R4 = r4_in, R5 = r5_in;
    R6 = r6_in, R7 = r7_in;
    R9 = out.visible_last;
    R12 = out.wrap_flag;
    RETURN_TO_CALLER();
}

/* ── t4_getWork ── */
/* Address of the t4 work area (unk_2037780). Returns the address itself, not its contents. */
Rec_unk_2037780 *t4_work_area_address(void) {
    return &unk_2037780;
}

/* t4_getWork: returns the work area address in r0. */
Next t4_getWork(void) {
    R0 = (u32)(uintptr_t)t4_work_area_address();
    RETURN_TO_CALLER();
}

/* ── t4_getWorkByte0CWithBit15_813040C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *t4_work_area_address(void);
/* generated wrapper: t4_getWork calls its typed function t4_work_area_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_t4_getWork_sub_813040C(void) {
    return t4_work_area_address();
}

/* Returns the work item's byte at +0xC with bit 15 set (0x80 << 8).
 * t4_getWorkByte0CWithBit15_813040C: r0 = work byte at +0xC | 0x8000 */
#define WORK_FLAG_HIGH 0x8000u

u32 get_work_flag_word(void) {
    Rec_unk_2037780 *work = call_t4_getWork_sub_813040C();
    u32 status = work->unk_0C;
    return status | WORK_FLAG_HIGH;
}

/* t4_getWorkByte0CWithBit15_813040C() -> r0 */
Next t4_getWorkByte0CWithBit15_813040C(void) {
    R0 = get_work_flag_word();
    RETURN_TO_CALLER();
}

/* ── npc_startDialogScript ── */
ScreenFadeBytes read_screen_fade_bytes(void);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
Rec_eStruct200BC30 *eStruct200BC30_address(void);
u32 run_chatbox_text_script(u32 script_idx);

enum {
    FADE_KIND_OPENING = 0xC,
    DIALOG_FADE_KIND = 8,
    DIALOG_FADE_SPEED = 0x10,
    DIALOG_STEP = 0x1C,
    MENU_FLAG_NO_SCRIPT = 1,
    LINK_MODE_WITH_OWN_SCRIPT = 2,
    DIALOG_SCRIPT = 0x40,
    DIALOG_OWN_SCRIPT = 0x30
};

/* npc_startDialogScript (08130428): move the menu to its dialog step and start the dialog's script, unless the menu's
 * flag says that there is none. The step it comes from is kept in FolderSlotBPrev. */
void start_npc_dialog(SubMenu *menu) {
    if (read_screen_fade_bytes().fade_mode == FADE_KIND_OPENING) {
        set_screen_fade(DIALOG_FADE_KIND, DIALOG_FADE_SPEED, 0);
    }
    menu->FolderSlotBPrev = menu->JumpOffset02;
    menu->JumpOffset02 = DIALOG_STEP;
    menu->SubStateOffset = 0;
    menu->JumpOffset03 = 0;
    if (menu->MenuFlags & MENU_FLAG_NO_SCRIPT) {
        return;
    }
    run_chatbox_text_script(eStruct200BC30_address()->unk_0E == LINK_MODE_WITH_OWN_SCRIPT ? DIALOG_OWN_SCRIPT
                                                                                          : DIALOG_SCRIPT);
}

/* npc_startDialogScript(r5 = menu) */
Next npc_startDialogScript(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    start_npc_dialog(G(SubMenu, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initBgAndLayers ── */
void zero_fill_bg_tile_id_blocks(void);
void reset_entity_records(void);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
void spawn_estructs_if_slot_empty(void);
u32 set_entry_value0c_wrap(u32 entry_index_raw, u32 value);
void spawn_estruct1_if_empty(void);
void spawn_estruct_records(EmotionRecord *table_addr);

enum {
    BG_SCREEN_COLUMNS = 30,    /* visible screen width in tiles */
    BG_SCREEN_ROWS = 20,       /* visible screen height in tiles */
    SLOT1_ESTRUCT_ENTRY = 0x80 /* entry index set after the slot 1 eStructs are spawned */
};

/* Set up the battle background and its effect layers. */
SubMenu *init_bg_and_layers(SubMenu *context) {
    zero_fill_bg_tile_id_blocks();
    reset_entity_records();

    /* copy a full-screen tilemap to tile block 1 at (0, 0) */
    copy_background_tile_block(0, 0, 1, unk_201F320, BG_SCREEN_COLUMNS, BG_SCREEN_ROWS);

    spawn_estructs_if_slot_empty();
    /* the caller's halfword at 0x2A selects the entry whose value is cleared */
    set_entry_value0c_wrap(((Rec_init_bg_and_layers_estruct *)context)->unk_2A, 0);

    spawn_estruct1_if_empty();
    set_entry_value0c_wrap(SLOT1_ESTRUCT_ENTRY, 1);
    spawn_estruct_records(eStructSpawnRecordsA_812F05C);

    return context;
}

/* battle_initBgAndLayers(r5) -> r5 (unchanged) */
Next battle_initBgAndLayers(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R5 = (u32)(uintptr_t)init_bg_and_layers(G(SubMenu, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── e_spawnStructsFromTable ── */
EmotionWalkResult walk_emotion_records(EmotionRecord *record, u32 entry_offset, u32 value);

/* Shared body of e_spawnStructsFromTable: spawn the eStruct records listed in a table,
 * up to its terminating entry. */
void spawn_estruct_records(EmotionRecord *table_addr) {

    walk_emotion_records(table_addr, 0, 0);
}

/* e_spawnStructsFromTable: spawn the first record table (A). */
Next e_spawnStructsFromTable(void) {
    spawn_estruct_records(eStructSpawnRecordsA_812F05C);
    RETURN_TO_CALLER();
}

/* loc_81304AA: spawn the second record table (B).
 * The original pushes lr on entry and pops it back into pc, so the net guest stack effect is zero
 * and the function returns to the lr it was entered with. The jumper's own pushed word stays on
 * the stack for the jumper to pop, so this adapter leaves the stack alone and returns to LR. */
Next loc_81304AA(void) {
    spawn_estruct_records(eStructSpawnRecordsB_812F064);
    RETURN_TO_CALLER();
}

/* ── t4_refreshChipPackBuffer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *t4_work_area_address(void);
/* generated wrapper: t4_getWork calls its typed function t4_work_area_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_t4_getWork_t4_refreshChipPackBuffer(void) {
    return t4_work_area_address();
}

void battle_clear_buffer(u32 dst);
/* generated wrapper: battle_ClearBuffer_811FE34 calls its typed function battle_clear_buffer directly (C values, no guest registers) */
static inline void call_battle_ClearBuffer_811FE34(u32 dst) {
    battle_clear_buffer(dst);
}

u32 build_pack_for_slot(u32 slot, ChipIconListEntry *pack, u32 take_skip, Rec_unk_20343E0 *hit_list);
/* Rebuild the chip-pack buffer from the folder in the t4 work area, or clear it
 * when the folder has no entries. */
void refresh_chip_pack_buffer(void) {
    Rec_unk_2037780 *folder = call_t4_getWork_t4_refreshChipPackBuffer();
    u8 entry_count = folder->unk_0C;

    if (entry_count == 0) {
        call_battle_ClearBuffer_811FE34(A_unk_2023FB0);
    } else {
        build_pack_for_slot(entry_count - 1, t4_chip_pack, 1, t4_chip_pack_hits);
    }
}

/* t4_refreshChipPackBuffer: no results beyond the restored registers r5 and r7. */
Next t4_refreshChipPackBuffer(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    refresh_chip_pack_buffer();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawFolderScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *t4_work_area_address(void);
/* generated wrapper: t4_getWork calls its typed function t4_work_area_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_t4_getWork(void) {
    return t4_work_area_address();
}

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_battle_drawFolderScreen(u32 x, u32 y, u32 background, u32 tile, u32 width,
                                                                 u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

void draw_chip_select_names(u32 first_index, ChipFolderEntry *list, u16 *dest, u32 palette, s32 count);
/* generated wrapper: battle_drawChipSelectFighterNames_81200EC calls its typed function draw_chip_select_names directly (C values, no guest registers) */
static inline void call_battle_drawChipSelectFighterNames_81200EC_battle_drawFolderScreen(u32 first_index,
                                                                                          ChipFolderEntry *list,
                                                                                          u16 *dest, u32 palette,
                                                                                          u32 r5) {
    draw_chip_select_names(first_index, list, dest, palette, (s32)r5);
}

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline void call_CopyBackgroundTiles_battle_drawFolderScreen(u32 start_col, u32 start_row, u32 block_index,
                                                                    u16 *tile_ids_addr, u32 width, u32 height) {
    copy_background_tile_block(start_col, start_row, block_index, tile_ids_addr, width, height);
}

void load_folder_chip_gfx(u32 first_entry, ChipFolderEntry *entry_array, FolderChipSlot *dest, u32 template_src,
                          u32 gfx_slots, s32 count);
/* generated wrapper: battle_loadFolderChipGfx_8120390 calls its typed function load_folder_chip_gfx directly (C values, no guest registers) */
static inline void call_battle_loadFolderChipGfx_8120390_battle_drawFolderScreen(u32 first_entry,
                                                                                 ChipFolderEntry *entry_array,
                                                                                 FolderChipSlot *dest, u32 template_src,
                                                                                 u32 gfx_slots, u32 r5) {
    load_folder_chip_gfx(first_entry, entry_array, dest, template_src, gfx_slots, (s32)r5);
}

void build_chip_slot_list(u32 entry_index, ChipFolderEntry *entry_base, ChipTilePair *out_list, u32 slot_base,
                          u32 count);
/* generated wrapper: battle_buildChipFolderOamPack_81203E4 calls its typed function build_chip_slot_list directly (C values, no guest registers) */
static inline void call_battle_buildChipFolderOamPack_81203E4_battle_drawFolderScreen(
    u32 entry_index, ChipFolderEntry *entry_base, ChipTilePair *out_list, u32 slot_base, u32 unused_r4, u32 count) {
    build_chip_slot_list(entry_index, entry_base, out_list, slot_base, count);
}

void load_chip_icon_slots(u32 list_pos, const ChipIconListEntry *list, Rec_load_chip_icon_slots_entry *table, s32 count,
                          u32 tile_base);
/* generated wrapper: battle_loadChipIconSlots_8120458 calls its typed function load_chip_icon_slots directly (C values, no guest registers) */
static inline void call_battle_loadChipIconSlots_8120458_battle_drawFolderScreen(u32 list_pos, u32 list,
                                                                                 Rec_load_chip_icon_slots_entry *table,
                                                                                 u32 tile_base, u32 r5) {
    load_chip_icon_slots(list_pos, G(ChipIconListEntry, list), table, (s32)r5, tile_base);
}

void fill_chip_pack_entries(u32 first_index, ChipFolderEntry *records, u32 *entries, u32 pack_arg, s32 count);

enum {
    PANEL_STATE_NONE = 0,

    FOLDER_BG_BLOCK = 2,
    PANEL_ROW = 8,
    PANEL_HEIGHT_battle_drawFolderScreen = 10,
    VISIBLE_CHIPS = 5,

    EMPTY_FRAME_COLUMN = 8,
    EMPTY_FRAME_WIDTH = 15,
    EMPTY_FRAME_TILE = 0,

    CHIP_GFX_COLUMN_battle_drawFolderScreen = 8,
    CHIP_GFX_WIDTH_battle_drawFolderScreen = 2,
    NAMES_COLUMN_battle_drawFolderScreen = 10,
    NAMES_WIDTH_battle_drawFolderScreen = 8,
    CHIP_TILES_COLUMN = 18,
    CHIP_TILES_WIDTH = 2,
    ICON_COLUMN = 20,
    ICON_WIDTH = 1,
    PACK_COLUMN = 21,
    PACK_WIDTH = 2,

    NAMES_PALETTE_battle_drawFolderScreen = 10,

    TILE_PALETTE_SHIFT = 12,
    CHIP_TILES_BASE = (9 << TILE_PALETTE_SHIFT) | 0x35C,
    ICON_TILES_BASE = (10 << TILE_PALETTE_SHIFT) | 0x216,
    PACK_TILES_BASE = (8 << TILE_PALETTE_SHIFT) | 0x34F,

    CHIP_GFX_VRAM_battle_drawFolderScreen = 0x6007200,
    CHIP_TILES_VRAM = 0x6006B80
};

/* The first chip shown by the current panel: a halfword of the folder work area.
 * dword_8130618 maps panel state 1..3 to its byte offset (always even). */
static u32 folder_selected_field(Rec_unk_2037780 *folder) {
    u32 table_index = folder->unk_0C - 1; /* panel state byte, always nonzero here */
    u32 field_offset = dword_8130618[table_index];
    const u16 *work_halfwords = (const u16 *)folder;
    return work_halfwords[field_offset / sizeof(u16)];
}

/* Draws the folder screen panels for the current panel state. */
void draw_folder_screen(void) {
    Rec_unk_2037780 *folder = call_t4_getWork();

    if (folder->unk_0C == PANEL_STATE_NONE) {
        /* No panel state: draw the empty frame and stop. */
        call_call_sub_3005EBA_battle_drawFolderScreen(EMPTY_FRAME_COLUMN, PANEL_ROW, FOLDER_BG_BLOCK, EMPTY_FRAME_TILE,
                                                      EMPTY_FRAME_WIDTH, PANEL_HEIGHT_battle_drawFolderScreen);
        return;
    }

    /* chip names */
    call_battle_drawChipSelectFighterNames_81200EC_battle_drawFolderScreen(
        folder_selected_field(folder), folder_screen_entries, iChipSelectFolderPanelTileIds,
        NAMES_PALETTE_battle_drawFolderScreen, VISIBLE_CHIPS);
    call_CopyBackgroundTiles_battle_drawFolderScreen(NAMES_COLUMN_battle_drawFolderScreen, PANEL_ROW, FOLDER_BG_BLOCK,
                                                     iChipSelectFolderPanelTileIds, NAMES_WIDTH_battle_drawFolderScreen,
                                                     PANEL_HEIGHT_battle_drawFolderScreen);

    /* chip graphics */
    call_battle_loadFolderChipGfx_8120390_battle_drawFolderScreen(folder_selected_field(folder), folder_screen_entries,
                                                                  folder_chip_slots, A_byte_812F06C,
                                                                  CHIP_GFX_VRAM_battle_drawFolderScreen, VISIBLE_CHIPS);
    call_CopyBackgroundTiles_battle_drawFolderScreen(
        CHIP_GFX_COLUMN_battle_drawFolderScreen, PANEL_ROW, FOLDER_BG_BLOCK, (u16 *)folder_chip_slots,
        CHIP_GFX_WIDTH_battle_drawFolderScreen, PANEL_HEIGHT_battle_drawFolderScreen);

    /* chip tile pairs */
    call_battle_buildChipFolderOamPack_81203E4_battle_drawFolderScreen(folder_selected_field(folder),
                                                                       folder_screen_entries, folder_tile_pairs,
                                                                       CHIP_TILES_BASE, CHIP_TILES_VRAM, VISIBLE_CHIPS);
    call_CopyBackgroundTiles_battle_drawFolderScreen(CHIP_TILES_COLUMN, PANEL_ROW, FOLDER_BG_BLOCK,
                                                     (u16 *)folder_tile_pairs, CHIP_TILES_WIDTH,
                                                     PANEL_HEIGHT_battle_drawFolderScreen);

    /* chip icons */
    call_battle_loadChipIconSlots_8120458_battle_drawFolderScreen(
        folder_selected_field(folder), (uintptr_t)folder_screen_entries, unk_2024538, ICON_TILES_BASE, VISIBLE_CHIPS);
    call_CopyBackgroundTiles_battle_drawFolderScreen(ICON_COLUMN, PANEL_ROW, FOLDER_BG_BLOCK, (u16 *)unk_2024538,
                                                     ICON_WIDTH, PANEL_HEIGHT_battle_drawFolderScreen);

    /* chip pack entries */
    fill_chip_pack_entries(folder_selected_field(folder), folder_screen_entries, unk_2024554, PACK_TILES_BASE,
                           VISIBLE_CHIPS);
    call_CopyBackgroundTiles_battle_drawFolderScreen(PACK_COLUMN, PANEL_ROW, FOLDER_BG_BLOCK, (u16 *)unk_2024554,
                                                     PACK_WIDTH, PANEL_HEIGHT_battle_drawFolderScreen);
}

Next battle_drawFolderScreen(void) {
    /* Preserved registers: the original's pop restores them to their entry values. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    draw_folder_screen();
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_813061C ── */
enum {
    FIRST_TILE = 0x21C0, /* tile-table value of the first entry */
    BAND_COUNT = 3,
    COLUMNS_PER_ROW = 10,
    ROWS_PER_BAND = 2,
    ENTRIES_PER_BAND = ROWS_PER_BAND * COLUMNS_PER_ROW
};

/* Fills the tile-index table at unk_2025A70 with ascending values starting at FIRST_TILE.
 * Each band is a top row followed by a bottom row. Tiles are numbered column by column:
 * top entry, then the entry below it. */
static void fill_tile_index_table(void) {
    u16 tile = FIRST_TILE;
    for (u32 band = 0; band < BAND_COUNT; band++) {
        for (u32 column = 0; column < COLUMNS_PER_ROW; column++) {
            u32 top = band * ENTRIES_PER_BAND + column;
            unk_2025A70[top] = tile;
            unk_2025A70[top + COLUMNS_PER_ROW] = tile + 1;
            tile += ROWS_PER_BAND;
        }
    }
}

/* sub_813061C: no arguments, no results. */
Next sub_813061C(void) {
    fill_tile_index_table();
    RETURN_TO_CALLER();
}

/* ── object_queueChoiceOam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *t4_work_area_address(void);
/* generated wrapper: t4_getWork calls its typed function t4_work_area_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_t4_getWork_object_queueChoiceOam(void) {
    return t4_work_area_address();
}

void queue_static_sprite_strip(void);
/* generated wrapper: sprite_queueStaticOamBatch8 calls its typed function queue_static_sprite_strip directly (C values, no guest registers) */
static inline void call_sprite_queueStaticOamBatch8(void) {
    queue_static_sprite_strip();
}

u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin, u32 attr2Base, u32 numerator);
/* generated wrapper: object_computeAndQueueOamEntry_811FA98 calls its typed function compute_and_queue_oam_entry directly (C values, no guest registers) */
static inline void call_object_computeAndQueueOamEntry_811FA98(u32 attr01, u32 packed, u32 layer, u32 scale, u32 origin,
                                                               u32 attr2Base, u32 numerator) {
    compute_and_queue_oam_entry(attr01, packed, layer, scale, origin, attr2Base, numerator);
}

/* OAM arguments of the choice cursor sprite. */
enum {
    CHOICE_CURSOR_ATTR01 = 0xBA003D,
    CHOICE_CURSOR_PACKED = 0x20002,
    CHOICE_CURSOR_LAYER = 0x1E,
    CHOICE_CURSOR_ORIGIN = 5,
    CHOICE_CURSOR_ATTR2_BASE = 0xC24C,
    CHOICE_CURSOR_NUMERATOR = 0x46
};

/* Queue the choice cursor's OAM entry. The work area's choice count picks a
 * byte offset from a small table; the halfword of the work area at that offset
 * is passed on as the scale. The four caller values are returned unchanged. */

choice_oam_regs queue_choice_oam(u32 saved_first, u32 saved_second, u32 saved_third, u32 saved_fourth) {
    choice_oam_regs saved = {saved_first, saved_second, saved_third, saved_fourth};
    Rec_unk_2037780 *work = call_t4_getWork_object_queueChoiceOam();
    call_sprite_queueStaticOamBatch8();

    u32 choice_count = work->unk_0C;
    if (choice_count == 0) {
        return saved;
    }

    u32 table_index = choice_count - 1;
    u32 byte_offset = dword_8130688[table_index];
    /* the header struct ends at the choice count, so view the work area as halfwords */
    const u16 *work_halfwords = (const u16 *)work;
    u32 scale = work_halfwords[byte_offset / sizeof(u16)];
    call_object_computeAndQueueOamEntry_811FA98(CHOICE_CURSOR_ATTR01, CHOICE_CURSOR_PACKED, CHOICE_CURSOR_LAYER, scale,
                                                CHOICE_CURSOR_ORIGIN, CHOICE_CURSOR_ATTR2_BASE,
                                                CHOICE_CURSOR_NUMERATOR);
    return saved;
}

Next object_queueChoiceOam(void) {
    choice_oam_regs regs = queue_choice_oam(R4, R5, R6, R7);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── battle_packChipEntryRecord ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *t4_work_area_address(void);
/* generated wrapper: t4_getWork calls its typed function t4_work_area_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_t4_getWork_battle_packChipEntryRecord(void) {
    return t4_work_area_address();
}

void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

u32 battle_getPlayerCurState(u32 playerIndex);
/* generated wrapper: battle_getPlayerCurState_8137884 calls its typed function battle_getPlayerCurState directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerCurState_8137884(u32 playerIndex) {
    return battle_getPlayerCurState(playerIndex);
}

u8 *lookup_table_entry(u32 index);

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_CopyBytes(u8 *src, u8 *dst, u32 count) {
    copy_bytes_backward(src, dst, count);
}

enum {
    CHIP_TEXT_BYTES = 0x20,   /* script text copied into the record */
    CHIP_DATA_HALFWORDS = 30, /* size of one chip's data entry */
    CHIP_RECORD_BYTES = 0x60  /* size of the whole packed record */
};

/* The packed record at unk_202708C, layout as this function uses it. */
typedef struct {
    u8 text[CHIP_TEXT_BYTES];
    u16 chipData[CHIP_DATA_HALFWORDS];
    u32 checksum;
} PackedChipRecord;

/* One chip's data entry, layout as this function uses it. */
typedef struct {
    u16 halfwords[CHIP_DATA_HALFWORDS];
} ChipDataEntry;

/* Pack one chip entry record for the battle UI into unk_202708C.
 *
 * Empty slot (chip number 0): zero-fill the record.
 * Otherwise: look up the chip's text, copy its start into the record, copy the
 * chip's data after that, and store the sum of the data halfwords.
 * In both cases the caller's struct gets the record size and two cleared words. */
void pack_chip_entry_record(Rec_pack_chip_entry_record_record *record) {
    Rec_unk_2037780 *work = call_t4_getWork_battle_packChipEntryRecord();
    u32 chip_number = work->unk_0C;

    if (chip_number == 0) {
        call_ZeroFillByHalfword(A_unk_202708C, CHIP_RECORD_BYTES);
    } else {
        PackedChipRecord *packed = (PackedChipRecord *)unk_202708C;
        u32 chip_index = chip_number - 1;
        u32 player_state = call_battle_getPlayerCurState_8137884(chip_index);
        u8 *text_address = lookup_table_entry(player_state >> 4);

        /* the script lookup gives the text's address as a number */
        call_CopyBytes(text_address, packed->text, CHIP_TEXT_BYTES);

        const ChipDataEntry *chip = (const ChipDataEntry *)eToolkit.S_Chip_2002178_Ptr + chip_index;
        u32 checksum = 0;
        for (u32 i = 0; i < CHIP_DATA_HALFWORDS; i++) {
            u16 half = chip->halfwords[i];
            packed->chipData[i] = half;
            checksum += half;
        }
        packed->checksum = checksum;
    }

    record->unk_34 = CHIP_RECORD_BYTES;
    record->unk_40 = 0;
    record->unk_3C = 0;
}

/* battle_packChipEntryRecord: r5 = record pointer. The callees clobber r4-r7,
 * but the original's pops restore them, so the adapter puts the entry values back. */
Next battle_packChipEntryRecord(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    pack_chip_entry_record(G(Rec_pack_chip_entry_record_record, entry_r5));
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── writeTableHalfwordOrZero_81306F0 ── */
/* Sprite record fill (writeTableHalfwordOrZero_81306F0).
 * Writes two halfwords into the record at dst from the object at obj:
 *   +0x08: 0 when the object's transfer position equals its code limit,
 *          otherwise the table entry at that byte position in unk_202708C.
 *   +0x0A: SPRITE_POS_BIAS plus the object's list top.
 * Returns the table position: unchanged when the limit matched, else one entry further. */
#define SPRITE_POS_BIAS 0xFED9

u32 write_sprite_fields(Rec_write_sprite_fields_dst *dst, SubMenu *obj) {
    u32 position = obj->TransferPosition;

    if (position == obj->CodeLimit) {
        dst->unk_08 = 0;
    } else {
        /* the position counts bytes and moves in whole halfword entries */
        dst->unk_08 = unk_202708C[position / sizeof(unk_202708C[0])];
        position += sizeof(unk_202708C[0]);
    }

    dst->unk_0A = SPRITE_POS_BIAS + obj->ListTop;
    return position;
}

Next writeTableHalfwordOrZero_81306F0(void) {
    write_sprite_fields(G(Rec_write_sprite_fields_dst, R0), G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── npc_verifyCodePuzzleEntry ── */
void start_npc_dialog(SubMenu *menu);
void start_camera_chatbox_step(SubMenu *menu);

/* npc_verifyCodePuzzleEntry (0x08130728): records one code-entry halfword pair
 * into two tables. When the entry list is complete, it checks both checksums:
 * if both match, it moves the menu to its next state, else it starts the
 * matching dialog script. */

enum {
    CODE_ENTRY_BYTES = 2,      /* the table offset advances by one halfword per pick */
    CODE_SUM_FIRST = 0x20 / 2, /* first halfword covered by the checksum */
    CODE_SUM_END = 0x5C / 2    /* the stored checksum follows the last summed halfword */
};

/* layout as this function uses it: the picked halfwords and their expected checksum */
typedef struct {
    u16 halfwords[CODE_SUM_END];
    u32 checksum;
} CodeEntryTable;

/* Sum of the halfwords in one table's checksum range. */
static u32 sum_code_table(const CodeEntryTable *table) {
    u32 sum = 0;
    for (u32 i = CODE_SUM_FIRST; i < CODE_SUM_END; i++) {
        sum += table->halfwords[i];
    }
    return sum;
}

VerifyResult npc_verify_code_entry(Rec_npc_verify_code_entry_entry *entry, SubMenu *obj, u32 passthrough) {
    CodeEntryTable *table_a = (CodeEntryTable *)&unk_20270EC;
    CodeEntryTable *table_b = (CodeEntryTable *)&unk_202714C;

    /* Store this entry's code value into both tables at the current offset. */
    u32 offset = obj->CodeIndex;
    u32 value_a = entry->unk_08;
    table_a->halfwords[offset >> 1] = value_a;
    u32 value_b = entry->unk_18;
    table_b->halfwords[offset >> 1] = value_b;

    offset += CODE_ENTRY_BYTES;
    obj->CodeIndex = offset;

    /* Still collecting entries. */
    u32 limit = obj->CodeLimit;
    if ((s32)offset < (s32)limit) {
        return (VerifyResult){limit, value_b, offset, passthrough, offset, limit, offset - limit};
    }

    /* All entries collected: verify table A, then table B. */
    if (sum_code_table(table_a) == table_a->checksum && sum_code_table(table_b) == table_b->checksum) {
        start_camera_chatbox_step(obj);
        return (VerifyResult){0};
    }

    /* A checksum is wrong. */
    start_npc_dialog(obj);
    return (VerifyResult){0};
}

/* npc_verifyCodePuzzleEntry(r0 = entry, r5 = object, r3 passed through).
 * The original's push/pop restores r4-r7, so the callees' changes are undone here. */
Next npc_verifyCodePuzzleEntry(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    VerifyResult res = npc_verify_code_entry(G(Rec_npc_verify_code_entry_entry, R0), G(SubMenu, R5), R3);
    R0 = res.r0, R1 = res.r1, R2 = res.r2, R3 = res.r3;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_CMP(res.flag_cmp_a, res.flag_cmp_b);
    SET_FLAGS_NZ(res.flag_nz);
    RETURN_TO_CALLER();
}

/* ── folderHasFlaggedChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ModeCheckResult check_mode_or_link_state(void);
/* generated wrapper: link_checkModeByteOrStateBits_803DD60 calls its typed function check_mode_or_link_state directly (C values, no guest registers) */
static inline u32 call_sub_803DD60_folderHasFlaggedChip(void) {
    return check_mode_or_link_state().is_set;
}

Bitfield9Split split9BitsFromBitfield(u32 bitfield);
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline u32 call_split9BitsFromBitfield_8021AE0_folderHasFlaggedChip(u32 bitfield) {
    return split9BitsFromBitfield(bitfield).low;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_find_flagged_chip_in_folder_chip_data *call_getChip8021DA8_folderHasFlaggedChip(u32 which_chip) {
    return G(Rec_find_flagged_chip_in_folder_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

enum {
    FOLDER_CHIPS_OFFSET = 0x20, /* start of the chip list inside the buffer */
    FOLDER_CHIP_COUNT = 30,
    CHIP_DATA_FLAG_10 = 0x10 /* bit of the flag byte in ChipData */
};

/* Folder buffer, layout as this function uses it: one halfword per chip after the header. */
typedef struct {
    u8 pad_00[FOLDER_CHIPS_OFFSET];
    u16 Chips[FOLDER_CHIP_COUNT];
} FolderChipList;

/* Look for a chip with flag 0x10 set in its chip data among the folder's chips.
 * link_checkModeByteOrStateBits_803DD60 picks which of the two folder buffers is searched. */
FlaggedChipSearch find_flagged_chip_in_folder(void) {
    FlaggedChipSearch result;
    u32 folder_addr = A_unk_202714C;
    const FolderChipList *folder = (const FolderChipList *)&unk_202714C;
    u32 slot;

    if (call_sub_803DD60_folderHasFlaggedChip() != 0) {
        folder_addr = A_unk_20270EC;
        folder = (const FolderChipList *)&unk_20270EC;
    }

    result.chips = folder_addr + FOLDER_CHIPS_OFFSET;
    result.found = 1;

    for (slot = 0; slot < FOLDER_CHIP_COUNT; slot++) {
        /* each entry is a halfword; its low 9 bits and the rest are split apart */
        u32 chip = call_split9BitsFromBitfield_8021AE0_folderHasFlaggedChip(folder->Chips[slot]);
        Rec_find_flagged_chip_in_folder_chip_data *chip_data = call_getChip8021DA8_folderHasFlaggedChip(chip);

        if (chip_data->unk_16 & CHIP_DATA_FLAG_10) {
            return result;
        }
    }

    result.found = 0;
    return result;
}

/* folderHasFlaggedChip() -> r0 = found, r1 = chip list; r4 and r5 are left unchanged */
Next folderHasFlaggedChip(void) {
    FlaggedChipSearch result = find_flagged_chip_in_folder();
    R0 = result.found;
    R1 = result.chips;
    RETURN_TO_CALLER();
}

/* ── battle_checkFolderChipRulesAndShowMessage_81307BC ── */
FlaggedChipSearch find_flagged_chip_in_folder(void);
ChipLimitCheck check_element_chip_limits(u32 element);
u32 run_chatbox_text_script(u32 script_idx);

enum {
    /* Message shown when the folder has a flagged chip. */
    MSG_FLAGGED_CHIP_FOUND = 0x3E,
    /* Message shown when the Navi's element chip limit is reached. */
    MSG_ELEMENT_LIMIT_REACHED = 0x3F,
    /* State the object enters once one of these messages has been started. */
    STATE_CHIP_RULE_MESSAGE = 0x1C
};

/* Saves the object's current state, then switches it to the message state.
 * (The meanings of the other cleared fields are not known yet.) */
static void reset_object_state(Rec_reset_object_state_object *object) {
    u32 saved_state = object->unk_02;
    object->unk_49 = saved_state;
    object->unk_02 = STATE_CHIP_RULE_MESSAGE;
    object->unk_0C = 0;
    object->unk_03 = 0;
}

/* If the folder has a flagged chip, show that message. Otherwise, if the Navi's
 * element chip limits are exceeded, show the limit message. Returns 1 if a message
 * was started; when neither applies, returns 0 and leaves the object alone.
 * detail receives the chip list address, which the limit check may replace with
 * its own leftover value; after a message it is the offset of the saved state. */
u32 show_flagged_chip_message(Rec_reset_object_state_object *object, u32 *detail) {
    FlaggedChipSearch folder = find_flagged_chip_in_folder();
    *detail = folder.chips;

    if (folder.found != 0) {
        run_chatbox_text_script(MSG_FLAGGED_CHIP_FOUND);
    } else {
        ChipLimitCheck limits = check_element_chip_limits(folder.chips);
        if (limits.over_limit == 0) {
            return 0;
        }
        run_chatbox_text_script(MSG_ELEMENT_LIMIT_REACHED);
    }

    reset_object_state(object);
    *detail = offsetof(Rec_reset_object_state_object, unk_49);
    return 1;
}

/* battle_checkFolderChipRulesAndShowMessage_81307BC(r4, r5, r10 = A_eToolkit, lr) -> r0 r1, nz set from r0.
 * C and V stay as the text script left them when a message is shown, and are
 * clear when the limit check finds nothing. */
Next battle_checkFolderChipRulesAndShowMessage_81307BC(void) {
    u32 message_shown = show_flagged_chip_message(G(Rec_reset_object_state_object, R5), &R1);
    R0 = message_shown;
    SET_FLAGS_NZ(R0);
    cpu.c = message_shown && CARRY_FLAG();
    cpu.v = message_shown && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── t4_updateChoiceOamAndPlayerBox ── */
/* t4_updateChoiceOamAndPlayerBox: 081307F4-08130810 THUMB, bn6f asm36.s:1146
 *
 * If the choice menu is not hidden and its mode is the player box mode, queue
 * the choice OAM entry and draw the player box.
 *
 * Known limitation: on the drawing path, the carry and overflow flags are
 * reported as carry set and overflow clear, and are not guaranteed to match
 * the original. */

choice_oam_regs queue_choice_oam(u32 r4, u32 r5, u32 r6, u32 r7);
PlayerBoxResult draw_player_box(void);

enum {
    CHOICE_STATE_HIDDEN = 8, /* menu state: the choice menu is hidden */
    CHOICE_MODE_BOX = 4      /* menu mode: the player box is shown */
};

/* The value handed back to the caller with the number its N and Z flags come
 * from, plus the carry and overflow flags. */

/* The three caller values and the menu address are handed on to the choice OAM
 * queueing routine. */
ChoiceBoxUpdate update_choice_oam_and_player_box(SubMenu *menu, u32 caller_value_a, u32 menu_address,
                                                 u32 caller_value_b, u32 caller_value_c) {
    u8 state = menu->JumpOffset01;

    if (state == CHOICE_STATE_HIDDEN) {
        /* Hidden: hand back the state and the flags of its comparison. */
        ChoiceBoxUpdate hidden = {{state, state - CHOICE_STATE_HIDDEN}, state >= CHOICE_STATE_HIDDEN, false};
        return hidden;
    }

    u8 mode = menu->FolderSlotBPrev;
    if (mode != CHOICE_MODE_BOX) {
        /* No player box: hand back the mode and the flags of its comparison. */
        ChoiceBoxUpdate no_box = {{mode, mode - CHOICE_MODE_BOX}, mode >= CHOICE_MODE_BOX, false};
        return no_box;
    }

    /* Queue the choice OAM entry, then draw the player box. */
    queue_choice_oam(caller_value_a, menu_address, caller_value_b, caller_value_c);
    ChoiceBoxUpdate drawn = {draw_player_box(), true, false};
    return drawn;
}

/* Thin adapter: the typed function does the work, and this writes r0 and flags. */
Next t4_updateChoiceOamAndPlayerBox(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ChoiceBoxUpdate res = update_choice_oam_and_player_box(G(SubMenu, R5), R4, R5, R6, R7);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R0 = res.box.r0;
    SET_FLAGS_NZ(res.box.nz_value);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── t4_drawPlayerBox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *t4_work_area_address(void);
/* generated wrapper: t4_getWork calls its typed function t4_work_area_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_t4_getWork_t4_drawPlayerBox(void) {
    return t4_work_area_address();
}

void call_sub_3005EBA_fixed_args(void);
/* generated wrapper: callSub3005EBAWithFixedArgs_8130850 calls its typed function call_sub_3005EBA_fixed_args directly (C values, no guest registers) */
static inline void call_sub_8130850(void) {
    call_sub_3005EBA_fixed_args();
}

u32 battle_getPlayerCurState(u32 playerIndex);
/* generated wrapper: battle_getPlayerCurState_8137884 calls its typed function battle_getPlayerCurState directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerCurState_8137884_t4_drawPlayerBox(u32 playerIndex) {
    return battle_getPlayerCurState(playerIndex);
}

void fill_text_rows_and_notify(u32 chatbox_index, u16 *base, u32 tile, s32 start, s32 count);

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
typedef struct {
    u32 start_col;
    bool z;
    bool n;
} call_CopyBackgroundTiles_result_t4_drawPlayerBox;
/* generated wrapper: CopyBackgroundTiles calls its typed function copy_background_tile_block directly (C values, no guest registers) */
static inline call_CopyBackgroundTiles_result_t4_drawPlayerBox call_CopyBackgroundTiles_t4_drawPlayerBox(
    u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width, u32 height) {
    CopyTilesResult result =
        copy_background_tile_block(start_col, start_row, block_index, tile_ids_addr, width, height);
    return (call_CopyBackgroundTiles_result_t4_drawPlayerBox){start_col, (u32)result.row == (u32)result.end_row,
                                                              (s32)((u32)result.row - (u32)result.end_row) < 0};
}

enum {
    /* text rows of the player box */
    BOX_TEXT_TILE = 0xA,
    BOX_TEXT_START = 1,
    BOX_TEXT_COUNT = 0xF,
    /* background tile rectangle of the player box */
    BOX_COLUMN = 8,
    BOX_ROW = 6,
    BOX_TILE_BLOCK = 2,
    BOX_WIDTH = 0xF,
    BOX_HEIGHT = 2
};

/* value whose N flag is set, for a negative comparison in the tile copy */
#define NZ_NEGATIVE_VALUE 0x80000000u

/* t4_drawPlayerBox: when the player slot byte of the work area is nonzero, redraw the
 * player's chatbox row and its background tiles. */
PlayerBoxResult draw_player_box(void) {
    Rec_unk_2037780 *work = call_t4_getWork_t4_drawPlayerBox();
    call_sub_8130850();

    /* The slot is 1-based; 0 means there is no box to draw. */
    u32 slot_plus_one = work->unk_0C;
    if (slot_plus_one == 0) {
        return (PlayerBoxResult){0, 0};
    }

    u32 player_state = call_battle_getPlayerCurState_8137884_t4_drawPlayerBox(slot_plus_one - 1);
    u32 state_index = player_state >> 4;

    fill_text_rows_and_notify(state_index, unk_20347D8, BOX_TEXT_TILE, BOX_TEXT_START, BOX_TEXT_COUNT);

    /* Draw the box tiles. */
    call_CopyBackgroundTiles_result_t4_drawPlayerBox box = call_CopyBackgroundTiles_t4_drawPlayerBox(
        BOX_COLUMN, BOX_ROW, BOX_TILE_BLOCK, unk_20347D8, BOX_WIDTH, BOX_HEIGHT);

    u32 nz_value;
    if (box.z) {
        nz_value = 0;
    } else if (box.n) {
        nz_value = NZ_NEGATIVE_VALUE;
    } else {
        nz_value = 1;
    }
    return (PlayerBoxResult){box.start_col, nz_value};
}

/* Thin adapter: no arguments. The original pushes r4-r7 on entry and pops them on return, so the
 * callees' changes to those registers are undone here. */
Next t4_drawPlayerBox(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_player_box();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── callSub3005EBAWithFixedArgs_8130850 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
/* generated wrapper: call_sub_3005EBA calls its typed function fill_background_rect directly (C values, no guest registers) */
static inline void call_call_sub_3005EBA_sub_8130850(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height) {
    fill_background_rect(x, y, background, tile, width, height);
}

/* bg_fillTilemapRect_3005EBA with fixed arguments r0=8, r1=6, r2=2, r3=0, r4=0xF, r5=2.
 * Its results (r1, r2, c, v) stay in the registers for the caller. */
void call_sub_3005EBA_fixed_args(void) {
    call_call_sub_3005EBA_sub_8130850(8, 6, 2, 0, 0xF, 2);
}

/* callSub3005EBAWithFixedArgs_8130850: push {r4-r7,lr}; load fixed arguments; bl bg_fillTilemapRect_3005EBA; pop {r4-r7,pc}.
 * The call wrapper overwrites r4 and r5 with its arguments, so they are saved on entry
 * and restored before returning, as the original's pop does. */
Next callSub3005EBAWithFixedArgs_8130850(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    call_sub_3005EBA_fixed_args();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}
