/*
 * overworld/cutscene_graphics_steps.c
 * Cutscene steps that load graphics, redraw map blocks or face objects to the player.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── cutscene_loadInitGraphics_80946C4 ── */
CopyListResult process_copy_list(const CopyListEntry *entry);

/* Load the cutscene's startup graphics: decompress or copy every block listed in
 * initRefs_80946D4 (three compressed blocks, the first of which goes to VRAM,
 * and one plain copy). The two incoming values are handed to the copy-list
 * loader, whose result carries what its last entry leaves behind. */
static CopyListResult load_init_graphics_80946C4(void) {
    return process_copy_list(initRefs_80946D4);
}

/* cutscene_loadInitGraphics_80946C4() -> nz (always zero) */
Next cutscene_loadInitGraphics_80946C4(void) {
    CopyListResult copy = load_init_graphics_80946C4();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_restoreTilemapFromSnapshot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void blit_tilemap_block_and_redraw(u32 block);
/* generated wrapper: ow_blitTilemapBlockAndRedraw calls its typed function blit_tilemap_block_and_redraw directly (C values, no guest registers) */
static inline void call_ow_blitTilemapBlockAndRedraw(u32 block) {
    blit_tilemap_block_and_redraw(block);
}

/* Restore the overworld tilemap from its saved snapshot block and redraw it.
 * Always returns 0; callers see the Z flag set from that result. */
static u32 restore_tilemap_from_snapshot(void) {
    call_ow_blitTilemapBlockAndRedraw(A_unk_2025404);
    return 0;
}

/* ow_restoreTilemapFromSnapshot() -> r0 = 0, flags NZ of r0 */
Next ow_restoreTilemapFromSnapshot(void) {
    R0 = restore_tilemap_from_snapshot();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_refreshMapTilemap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void blit_tilemap_block_and_redraw(u32 block);
/* generated wrapper: ow_blitTilemapBlockAndRedraw calls its typed function blit_tilemap_block_and_redraw directly (C values, no guest registers) */
static inline void call_ow_blitTilemapBlockAndRedraw_ow_refreshMapTilemap(u32 block) {
    blit_tilemap_block_and_redraw(block);
}

/* ow_refreshMapTilemap (0x08094714): redraw the overworld map tilemap.
 * Calls ow_blitTilemapBlockAndRedraw on eOverworldMapTilemap and returns 0.
 * The callee's r1, r2, r3, r8, r9, r12, C and V are left as the callee set them,
 * since the Thumb MOVS of 0 only updates N and Z. */
static void refresh_overworld_map_tilemap(void) {
    call_ow_blitTilemapBlockAndRedraw_ow_refreshMapTilemap(A_eOverworldMapTilemap);
}

/* ow_refreshMapTilemap: returns r0 = 0; Z set, N clear. */
Next ow_refreshMapTilemap(void) {
    refresh_overworld_map_tilemap();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_clearAndRedrawTilemap ── */
void zero_fill_by_word(u32 dest, u32 size);
void blit_tilemap_block_and_redraw(u32 block);

enum { OVERWORLD_TILEMAP_BYTES = 0x1000 };

/* Clear the overworld tilemap buffer, then redraw it from the tilemap block.
 * Always returns 0. */
static u32 clear_and_redraw_overworld_tilemap(void) {
    zero_fill_by_word(A_eOverworldMapTilemap, OVERWORLD_TILEMAP_BYTES);
    blit_tilemap_block_and_redraw(A_eOverworldMapTilemap);
    return 0;
}

/* ow_clearAndRedrawTilemap(void) -> r0 = 0, flags N/Z from r0 */
Next ow_clearAndRedrawTilemap(void) {
    /* what the zero fill leaves behind: its size argument and clear C/V */
    SET_FLAGS_ADD(0, 0);
    R0 = clear_and_redraw_overworld_tilemap();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_blitTilemapBlockAndRedraw ── */
u32 copy_halfwords_CopyHalfwords(u32 src, u32 dest, u32 size);

void redraw_tilemap_at_camera(void);
/* generated wrapper: ow_redrawTilemapAtCamera calls its typed function redraw_tilemap_at_camera directly (C values, no guest registers) */
static inline void call_ow_redrawTilemapAtCamera(void) {
    redraw_tilemap_at_camera();
}

/* A 34-row block of tilemap entries. Source rows are packed, 0x64 apart. */
enum {
    BLOCK_ROWS = 0x22,
    BLOCK_ROW_SIZE = 0x64,   /* source row pitch, also the count given to CopyHalfwords */
    BLOCK_DEST_ROW = 0x2B,   /* map row where the block starts */
    BLOCK_DEST_X_OFF = 0x42, /* byte offset of the starting column (0x21 tiles) */
    TILE_ENTRY_SIZE = 2      /* bytes per tilemap entry */
};

/* Paste a tilemap block into the current overworld map, then redraw the
 * visible tiles at the camera position. */
void blit_tilemap_block_and_redraw(u32 block) {
    Rec_blit_tilemap_block_and_redraw_map_header *map_header =
        (Rec_blit_tilemap_block_and_redraw_map_header *)eMapTilesState200be70.TilemapPtr;
    u32 tilemap = (uintptr_t)map_header + map_header->unk_08;
    u32 map_row_size = eMapTilesState200be70.MapWidth * TILE_ENTRY_SIZE; /* map width is in tiles */
    u32 dest = tilemap + BLOCK_DEST_X_OFF + BLOCK_DEST_ROW * map_row_size;

    for (s32 row = 0; row < BLOCK_ROWS; row++) {
        copy_halfwords_CopyHalfwords(block + row * BLOCK_ROW_SIZE, dest + row * map_row_size, BLOCK_ROW_SIZE);
    }

    call_ow_redrawTilemapAtCamera();
}

/* ow_blitTilemapBlockAndRedraw(r0 = source block); the other outputs are left by the last copy and the redraw */
Next ow_blitTilemapBlockAndRedraw(void) {
    u32 block = R0;
    R2 = BLOCK_ROW_SIZE; /* the size the last copy leaves behind, seen by the redraw */
    blit_tilemap_block_and_redraw(block);
    RETURN_TO_CALLER();
}

/* ── sub_80950B8 ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

enum {
    DEFAULT_SCRIPT_TABLE_INDEX = 0x19 /* which 20-byte table entry this cutscene uses */
};

/* Point the cutscene's default script table at its entry in the 20-byte-entry table.
 * The object is taken to be the cutscene state: inferred from the routine's
 * cutscene role and the field at this position, not confirmed by the symbols.
 * Returns the table lookup, whose base and offset the callers receive. */
static Indexed20ByteEntry load_default_script_table(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(DEFAULT_SCRIPT_TABLE_INDEX);

    cutscene->DefaultScriptTable = entry.entry_address;
    return entry;
}

Next sub_80950B8(void) {
    Indexed20ByteEntry entry = load_default_script_table(G(CutsceneState, R5));
    R2 = entry.byte_offset;
    SET_FLAGS_NZ(0); /* the original ends by returning 0 */
    RETURN_TO_CALLER();
}

/* ── cutscene_copyRow2To2001130_80950C8 ── */
u8 copy_oam_template(u32 index);

enum {
    CUTSCENE_OAM_TEMPLATE_ROW = 2, /* template table row that this cutscene step loads */
};

/* Loads the cutscene's 16-byte OAM template row into the header buffer at byte_2001130.
 * Always returns 0. */
static u32 load_cutscene_oam_template(void) {
    copy_oam_template(CUTSCENE_OAM_TEMPLATE_ROW);
    return 0;
}

/* cutscene_copyRow2To2001130_80950C8(lr) -> r0 = 0; flags nz from r0 */
Next cutscene_copyRow2To2001130_80950C8(void) {
    R0 = load_cutscene_oam_template();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── copyOamEntryToHeader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_oam_template(u32 index);
/* generated wrapper: copyOamEntry_80AA004 calls its typed function copy_oam_template directly (C values, no guest registers) */
static inline void call_copyOamEntry_80AA004(u32 index) {
    copy_oam_template(index);
}

/* Copy OAM entry 0 into the header. The original ends with `mov r0, #0`, and
 * callers branch on the flags from it, so that 0 is returned.
 * r1-r5 and r7 are left exactly as copyOamEntry_80AA004 leaves them. */
static u32 copy_first_oam_entry_to_header(void) {
    call_copyOamEntry_80AA004(0);
    return 0;
}

/* copyOamEntryToHeader() -> N/Z flags (always zero) */
Next copyOamEntryToHeader(void) {
    u32 result = copy_first_oam_entry_to_header();
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── copy_setHeaderTemplateRow1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 copy_oam_template(u32 index);
/* generated wrapper: copyOamEntry_80AA004 calls its typed function copy_oam_template directly (C values, no guest registers) */
static inline void call_copyOamEntry_80AA004_copy_setHeaderTemplateRow1(u32 index) {
    copy_oam_template(index);
}

/* Copy header template row 1 (through copyOamEntry_80AA004).
 * Returns 0, which callers see as the Z flag set. */
static u32 set_header_template_row1(void) {
    call_copyOamEntry_80AA004_copy_setHeaderTemplateRow1(1);
    return 0;
}

/* copy_setHeaderTemplateRow1() -> r0 = 0, flags from it; r1-r5, r7 as the copy leaves them */
Next copy_setHeaderTemplateRow1(void) {
    R0 = set_header_template_row1();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80958BC ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

enum {
    DEFAULT_SCRIPT_TABLE_ENTRY = 0x1B /* entry of the 20-byte-entry table used by cutscenes */
};

/* Look up the cutscene's entry of the 20-byte-entry table and store its address as the default script table. */
static Indexed20ByteEntry load_default_script_table_sub_80958BC(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(DEFAULT_SCRIPT_TABLE_ENTRY);

    cutscene->DefaultScriptTable = entry.entry_address;
    return entry;
}

Next sub_80958BC(void) {
    Indexed20ByteEntry entry = load_default_script_table_sub_80958BC(G(CutsceneState, R5));
    R2 = entry.byte_offset;
    SET_FLAGS_NZ(0); /* the original ends by zeroing its return value */
    RETURN_TO_CALLER();
}

/* ── palette_loadTableRow2_80958CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_palette_table_row(u32 rowIndex);
/* generated wrapper: palette_copyTableRow_80AA104 calls its typed function copy_palette_table_row directly (C values, no guest registers) */
static inline void call_palette_copyTableRow_80AA104(u32 rowIndex) {
    copy_palette_table_row(rowIndex);
}

enum { PALETTE_TABLE_ROW = 2 };

/* Load row 2 of the palette table. Always returns 0. */
static u32 load_palette_table_row_2(void) {
    call_palette_copyTableRow_80AA104(PALETTE_TABLE_ROW);
    return 0;
}

/* palette_loadTableRow2_80958CC() -> r0 = 0, flags NZ from it; r1-r5, r7 are left by the palette copy */
Next palette_loadTableRow2_80958CC(void) {
    R0 = load_palette_table_row_2();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8095B0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 copy_palette_table_row(u32 rowIndex);
/* generated wrapper: palette_copyTableRow_80AA104 calls its typed function copy_palette_table_row directly (C values, no guest registers) */
static inline void call_palette_copyTableRow_80AA104_sub_8095B0C(u32 rowIndex) {
    copy_palette_table_row(rowIndex);
}

/* Copy row 1 of the palette table. Always returns 0, which callers see as the Z flag set. */
static u32 copy_palette_row_1(void) {
    call_palette_copyTableRow_80AA104_sub_8095B0C(1);
    return 0;
}

/* sub_8095B0C() -> flags from the 0 result; r1-r5 and r7 are as the palette copy leaves them */
Next sub_8095B0C(void) {
    u32 result = copy_palette_row_1();
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── sub_8095C58 ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

enum {
    DEFAULT_SCRIPT_TABLE_ENTRY_sub_8095C58 = 0x1C, /* index into the 20-byte-per-entry table */
};

typedef struct {
    u32 status;      /* always 0; callers test its N/Z flags */
    u32 byte_offset; /* left over from the table lookup */
} SetDefaultScriptTableResult;

/* Point the cutscene's default script table at entry 0x1C of the 20-byte-per-entry table.
 * Returns status 0, along with the table base and byte offset of the lookup. */
static SetDefaultScriptTableResult set_object_table_entry(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(DEFAULT_SCRIPT_TABLE_ENTRY_sub_8095C58);
    cutscene->DefaultScriptTable = entry.entry_address;
    return (SetDefaultScriptTableResult){0, entry.byte_offset};
}

/* sub_8095C58(r5 = cutscene state) -> flags N/Z */
Next sub_8095C58(void) {
    SetDefaultScriptTableResult result = set_object_table_entry(G(CutsceneState, R5));
    R2 = result.byte_offset;
    SET_FLAGS_NZ(result.status);
    RETURN_TO_CALLER();
}

/* ── event_setFlagsByByte200AD04_80963C4 ── */
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
u32 read_event_byte_200AD04(void);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

enum {
    ENTRY_EVENT_FLAG_LOW = 0xE3,        /* with high byte 1: always set here */
    BYTE_200AD04_EVENT_FLAG_LOW = 0x7A, /* with high byte 0: set when the byte at 0x200AD04 is nonzero */
};

/* Sets event flag (1, 0xE3). If the byte at 0x200AD04 is nonzero, also sets
 * event flag (0, 0x7A) and clears event flag (0, 0x7B). */
static u32 update_event_flags_for_byte200AD04(void) {
    story_flag_set_from_immediate(1, ENTRY_EVENT_FLAG_LOW);
    u32 update = 0;

    if (read_event_byte_200AD04() != 0) {
        story_flag_set_from_immediate(0, BYTE_200AD04_EVENT_FLAG_LOW);
        story_flag_clear_from_immediate(0, EVENT_FLAG_PRESS_START_BLINK);
    }

    return update;
}

/* event_setFlagsByByte200AD04_80963C4() -> Z set (r0 = 0) */
Next event_setFlagsByByte200AD04_80963C4(void) {
    u32 update = update_event_flags_for_byte200AD04();
    R0 = update;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_loadObjectTableEntry1D_80968B0 ── */
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

/* Which 20-byte table entry this routine selects */
enum { DEFAULT_SCRIPT_TABLE_ENTRY_INDEX = 0x1D };

/* The function's status (always 0), plus the table base and byte offset of the lookup. */
typedef struct {
    u32 status;
    u32 byte_offset;
} LoadTableEntry1DResult;

/* Look up entry 0x1D of the 20-byte-entry table and store its address as the cutscene's
 * default script table. Always returns status 0. */
static LoadTableEntry1DResult load_table_entry_1d(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(DEFAULT_SCRIPT_TABLE_ENTRY_INDEX);

    cutscene->DefaultScriptTable = entry.entry_address;
    return (LoadTableEntry1DResult){0, entry.byte_offset};
}

/* cutscene_loadObjectTableEntry1D_80968B0(r5 = cutscene state) -> Z set */
Next cutscene_loadObjectTableEntry1D_80968B0(void) {
    LoadTableEntry1DResult result = load_table_entry_1d(G(CutsceneState, R5));
    R0 = result.status;
    R2 = result.byte_offset;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── get_areAllKeyIconsEarned ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TitleScreenIcons count_title_screen_icons(void);
/* generated wrapper: GetTitleScreenIconCount calls its typed function count_title_screen_icons directly (C values, no guest registers) */
static inline u32 call_GetTitleScreenIconCount(void) {
    return count_title_screen_icons().bitmask;
}

/* Icon bits that must all be present for every key icon to count as earned. */
#define KEY_ICONS_MASK 0xF6

/* Sets byte 4 of the caller's work area to 1 if all key title-screen icons are earned, else 0. */
static void check_all_key_icons_earned(CutsceneState *work) {
    u32 key_icons = call_GetTitleScreenIconCount() & KEY_ICONS_MASK;
    bool all_earned = key_icons == KEY_ICONS_MASK;

    work->CutsceneParam32 = all_earned;
}

Next get_areAllKeyIconsEarned(void) {
    check_all_key_icons_earned(G(CutsceneState, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_resetGameStateForScene_8097580 ── */
void reset_state_for_new_scene(void);

/* cutscene_resetGameStateForScene_8097580: reset the game state ahead of a new scene -> r0 = 0, flags from it */
Next cutscene_resetGameStateForScene_8097580(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reset_state_for_new_scene();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── cutscene_resetGameStateReturnZero_8097654 ── */
void reset_game_state_init_resetGameState(void);

/* Cutscene callback: reset the game state; returns 0, flags from it. */
Next cutscene_resetGameStateReturnZero_8097654(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reset_game_state_init_resetGameState();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_runSoundCalls_8097660 ── */
PlayBgmResult play_bgm(u32 song_id, u32 channel_arg, u32 channel_index);
void play_sound_table_entry(u32 index, u32 arg1, u32 arg2);
SoundQueueFlags sound_8000672_impl(u32 sound_index, u32 param1, u32 param2);

enum {
    CUTSCENE_SONG_ID = 0xE,
    CUTSCENE_BGM_CHANNEL_ARG = 8,
    CUTSCENE_BGM_CHANNEL_INDEX = 0x1F,
    CUTSCENE_SOUND_INDEX = 0x1F,
    SOUND_ENTRY_ARG1 = 0xFFFF,
    SOUND_REQUEST_ARG2 = -0x100,
    SMASH_SOUND_PARAM1 = 0xD0
};

/* What the sound setup leaves for its caller. */
typedef struct {
    u32 value;
    u32 param1;
    u32 param2;
    SoundQueueFlags queue_flags;
} SmashSoundResult;

/* Start the cutscene's music, queue one sound table entry and dispatch the smash
 * handler sound. The value is always 0. */
static SmashSoundResult smash_sound_setup(void) {
    SmashSoundResult result;

    play_bgm(CUTSCENE_SONG_ID, CUTSCENE_BGM_CHANNEL_ARG, CUTSCENE_BGM_CHANNEL_INDEX);
    play_sound_table_entry(CUTSCENE_SOUND_INDEX, SOUND_ENTRY_ARG1, SOUND_REQUEST_ARG2);

    result.param1 = SMASH_SOUND_PARAM1;
    result.param2 = SOUND_REQUEST_ARG2;
    result.queue_flags = sound_8000672_impl(CUTSCENE_SOUND_INDEX, result.param1, result.param2);
    result.value = 0;
    return result;
}

/* cutscene_runSoundCalls_8097660() -> r0 = 0. Z is set from the zero result. */
Next cutscene_runSoundCalls_8097660(void) {
    SmashSoundResult result = smash_sound_setup();
    R0 = result.value;
    R2 = result.param2;
    SET_FLAGS_ADD(result.queue_flags.lhs, result.queue_flags.rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8098024 ── */
CurPETNaviInfo read_cur_pet_navi(void);
EventFlagByte story_flag_set(u32 flag);

/* First of the per-navi event flags, one for each navi after navi 0 (MegaMan). */
#define EVENT_FLAG_PET_NAVI_BASE 0x3b8

/* What the flag update leaves behind for the caller. */

/* If a navi other than MegaMan is in the PET, set that navi's event flag. */
static void set_current_pet_navi_flag(void) {
    CurPETNaviInfo current = read_cur_pet_navi();

    if (current.navi != 0) {
        story_flag_set(EVENT_FLAG_PET_NAVI_BASE + (current.navi - 1));
    }
}

/* sub_8098024() -> nz (always "zero") */
Next sub_8098024(void) {
    set_current_pet_navi_flag();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_runObjectTextScript_8098370 ── */

/* Start the text script whose index is the object's cutscene parameter, from the
 * given text script archive. Returns 0, which callers see as the Z flag set. */
static u32 run_object_text_script(CutsceneState *object, u16 *archive) {
    u32 scriptIndex = object->CutsceneParam32;

    chatbox_runScript_impl(archive, scriptIndex);
    return 0;
}

/* cutscene_runObjectTextScript_8098370(r5 = object) -> flags nz; r4-r7 are kept.
 * The eTextScript2033404 archive has no typed global, so its address is turned
 * into a pointer here. */
Next cutscene_runObjectTextScript_8098370(void) {
    u32 sr4 = R4, sr5 = R5, sr6 = R6, sr7 = R7;
    u32 result = run_object_text_script(G(CutsceneState, R5), G(u16, A_eTextScript2033404));
    SET_FLAGS_NZ(result);
    R4 = sr4;
    R5 = sr5;
    R6 = sr6;
    R7 = sr7;
    RETURN_TO_CALLER();
}

/* ── ow_faceObjectTowardPlayerIfUnset_8098440 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ow_player_facing_direction(void);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction();
}

enum { FACING_DIR_UNSET = 0xFF, FACING_DIR_HALF_TURN = 4, FACING_DIR_MASK = 7 };

/* Face the player by reversing their direction if the object's facing is unset. */
static void face_toward_player_if_unset(CutsceneState *object) {
    if (object->Unk_06 != FACING_DIR_UNSET) {
        return;
    }

    u32 player_dir = call_GetOWPlayerFacingDirection();
    object->Unk_06 = (player_dir + FACING_DIR_HALF_TURN) & FACING_DIR_MASK;
}

Next ow_faceObjectTowardPlayerIfUnset_8098440(void) {
    face_toward_player_if_unset(G(CutsceneState, R5));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_attachObjectRecordTableEntry_80988CC ── */
/* Layout of the records in overworldObjectRecordTable_80984C8 */
#define RECORD_SIZE        0x14
#define RECORD_COPIED_BYTE 0x10

typedef struct {
    u32 copied_byte;
    u32 record_offset;
} RecordSetup;

/* Attach the object's table record and cache its associated byte. */
static RecordSetup attach_object_record(CutsceneState *object) {
    RecordSetup setup;
    u32 index = object->CutsceneParam32;
    const u8 *record;

    setup.record_offset = index * RECORD_SIZE;
    record = &overworldObjectRecordTable_80984C8[setup.record_offset];
    object->DefaultScriptTable = (uintptr_t)record;

    setup.copied_byte = record[RECORD_COPIED_BYTE];
    object->Unk_05 = setup.copied_byte;
    return setup;
}

Next ow_attachObjectRecordTableEntry_80988CC(void) {
    RecordSetup setup = attach_object_record(G(CutsceneState, R5));
    R2 = setup.record_offset;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutsceneScript_copyLinkedStateToObject_8098950 ── */
/* Copy the game state's jack-out lock state into the cutscene state's parameter byte.
 * Returns the game state it was read from. */
static GameState *copy_jack_out_lock_to_cutscene(CutsceneState *cutscene) {
    GameState *state = eToolkit.GameStatePtr;
    cutscene->CutsceneParam32 = state->JackOutLockState;
    return state;
}

/* cutsceneScript_copyLinkedStateToObject_8098950(r5 = cutscene state) -> r3 = game state; flags as after "mov r0, #0" */
Next cutsceneScript_copyLinkedStateToObject_8098950(void) {
    R3 = (uintptr_t)copy_jack_out_lock_to_cutscene(G(CutsceneState, R5));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_setPlayerPosAndFacing ── */
void move_overworld_player(u32 new_x, u32 new_y, u32 new_z);
u32 set_ow_player_facing_direction(u8 facing);

/* Place the overworld player at the selected spawn entry and turn them to
 * face the direction that entry specifies. */
static u32 place_player_at_spawn(void) {
    Warp2011bb0 *state = eToolkit.Warp2011bb0_Ptr;

    state->WarpState = 0;

    u32 spawn_number = state->WarpIndex; /* 1-based */

    WarpDataEntry *spawn_list = state->WarpDataPtr;
    WarpDataEntry *spawn = &spawn_list[spawn_number - 1];

    u32 x = spawn->unk_04;
    u32 y = spawn->unk_08;
    u32 z = spawn->unk_0C;
    move_overworld_player(x, y, z);

    set_ow_player_facing_direction(spawn->unk_03);

    return z;
}

/* ow_setPlayerPosAndFacing(r10 = toolkit); returns with Z set */
Next ow_setPlayerPosAndFacing(void) {
    u32 placed = place_player_at_spawn();
    R2 = placed;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}
