/*
 * asm34.c: readable functions of bn6f asm34.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_812D378 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r6, r7; } call_CopyBackgroundTiles_result_sub_812D378;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_812D378 call_CopyBackgroundTiles_sub_812D378(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_812D378){ R2, R3, R6, R7 };
}

/* Upload the two background tile blocks (BG tile block 1), reusing the tile id buffers
 * unk_201D620 (30x20 upper block) and unk_201DB20 (60x17 block starting 30 columns left). */
void load_background_tile_blocks(void) {
    call_CopyBackgroundTiles_sub_812D378(0, 0, 1, A_unk_201D620, 0x1E, 0x14);
    call_CopyBackgroundTiles_sub_812D378(0u - 0x1Eu, 2, 1, A_unk_201DB20, 0x3C, 0x11);
}

/* sub_812D378(void): r4-r7 are preserved for the caller; the wrappers clobber them. */
Next sub_812D378(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    load_background_tile_blocks();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initChipSearchList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_battle_initChipSearchList(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

void remove_folder_chips_from_pack(void);
/* generated wrapper: removeFolderChipsFromPack calls its typed function remove_folder_chips_from_pack directly (C values, no guest registers) */
static inline void call_removeFolderChipsFromPack(void) {
    remove_folder_chips_from_pack();
}

typedef struct { u32 r0, r5, r7; } call_buildChipSearchTable_811FE7C_result;
/* register form: generated wrapper: buildChipSearchTable_811FE7C has no typed C interface yet */
static inline call_buildChipSearchTable_811FE7C_result call_buildChipSearchTable_811FE7C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(buildChipSearchTable_811FE7C);
    return (call_buildChipSearchTable_811FE7C_result){ R0, R5, R7 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_fieldLockDispatch_8120018_result_battle_initChipSearchList;
/* register form: generated wrapper: battle_fieldLockDispatch_8120018 has no typed C interface yet */
static inline call_battle_fieldLockDispatch_8120018_result_battle_initChipSearchList call_battle_fieldLockDispatch_8120018_battle_initChipSearchList(u32 r0, u32 r1, u32 r2, u32 r3, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R8 = r8;
    GUEST_CALL(battle_fieldLockDispatch_8120018);
    return (call_battle_fieldLockDispatch_8120018_result_battle_initChipSearchList){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* battle_initChipSearchList (0812D3A8): clear the scratch buffer, rebuild the battle
 * chip search list, record its entry count in the search record, then set the
 * toolkit's lock-state bytes. fieldLockArg (r8) is passed through unchanged. */
static void init_battle_chip_search_list(u32 fieldLockArg) {
    /* Clear the scratch buffer and drop folder chips from the pack. */
    call_ZeroFillByEightWords_battle_initChipSearchList(A_word_2023FA0, 0x20);
    call_removeFolderChipsFromPack();

    /* Build the search table. Its r7 result is the search record the count is stored in. */
    call_buildChipSearchTable_811FE7C_result table =
        call_buildChipSearchTable_811FE7C(A_battleChipSearchList, 1);
    u32 entryCount = table.r0 + 1;
    ST16(table.r7 + 0x28, entryCount);

    call_battle_fieldLockDispatch_8120018_battle_initChipSearchList(A_battleChipSearchList, entryCount, 5, 4, fieldLockArg);

    /* Toolkit lock-state block: byte +2 = 5, byte +3 = 4. */
    S2001c04 *lockState = eToolkit.S2001c04_Ptr;
    ST8((uintptr_t)lockState + 2, 5);
    ST8((uintptr_t)lockState + 3, 4);
}

Next battle_initChipSearchList(void) {
    init_battle_chip_search_list(R8);
    RETURN_TO_CALLER();
}

/* ── battle_renderChipPackScreenTilemap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_work_address(void);
/* generated wrapper: submenu_getWork calls its typed function submenu_work_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_submenu_getWork_battle_renderChipPackScreenTilemap(void) {
    return submenu_work_address();
}

void draw_chip_list_names(u32 firstEntry, Rec_word_2023FA0 *chipList, u32 tileDest, u32 palette, s32 rowCount);
/* generated wrapper: sub_8120194 calls its typed function draw_chip_list_names directly (C values, no guest registers) */
static inline void call_sub_8120194(u32 firstEntry, Rec_word_2023FA0 *chipList, u32 tileDest, u32 palette, u32 r5) {
    draw_chip_list_names(firstEntry, chipList, tileDest, palette, (s32)r5);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_CopyBackgroundTiles_result_battle_renderChipPackScreenTilemap;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battle_renderChipPackScreenTilemap call_CopyBackgroundTiles_battle_renderChipPackScreenTilemap(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battle_renderChipPackScreenTilemap){ R2, R3, R4, R5, R6, R7 };
}

void load_folder_chip_gfx(u32 first_entry, u32 entry_array, u32 dest, u32 template_src, u32 gfx_slots, s32 count);
/* generated wrapper: battle_loadFolderChipGfx_8120390 calls its typed function load_folder_chip_gfx directly (C values, no guest registers) */
static inline void call_battle_loadFolderChipGfx_8120390(u32 first_entry, Rec_word_2023FA0 *entry_array, u32 dest, u32 template_src, u32 gfx_slots, u32 r5) {
    load_folder_chip_gfx(first_entry, (u32)(uintptr_t)entry_array, dest, template_src, gfx_slots, (s32)r5);
}

void build_chip_slot_list(u32 entry_index, u32 entry_base, u32 out_list, u32 slot_base, u32 count);
/* generated wrapper: battle_buildChipFolderOamPack_81203E4 calls its typed function build_chip_slot_list directly (C values, no guest registers) */
static inline void call_battle_buildChipFolderOamPack_81203E4(u32 entry_index, Rec_word_2023FA0 *entry_base, u32 out_list, u32 slot_base, u32 unused_r4, u32 count) {
    build_chip_slot_list(entry_index, (u32)(uintptr_t)entry_base, out_list, slot_base, count);
}

typedef struct { u32 r7; } call_battle_loadChipIconSlots_8120458_result;
/* register form: generated wrapper: battle_loadChipIconSlots_8120458 has no typed C interface yet */
static inline call_battle_loadChipIconSlots_8120458_result call_battle_loadChipIconSlots_8120458(u32 r0, Rec_word_2023FA0 *r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = (u32)(uintptr_t)r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_loadChipIconSlots_8120458);
    return (call_battle_loadChipIconSlots_8120458_result){ R7 };
}

void fill_chip_pack_entries(u32 first_index, u32 records, u32 *entries, u32 pack_arg, s32 count);
/* generated wrapper: battle_fillChipPackEntries_81204C4 calls its typed function fill_chip_pack_entries directly (C values, no guest registers) */
static inline void call_battle_fillChipPackEntries_81204C4(u32 first_index, Rec_word_2023FA0 *records, u32 *entries, u32 pack_arg, u32 r5) {
    fill_chip_pack_entries(first_index, (u32)(uintptr_t)records, entries, pack_arg, (s32)r5);
}

void decode_panels(u32 first, Rec_word_2023FA0 *table_base, u32 dst, u32 src_base, u32 count);
/* generated wrapper: battle_decodePanelTiles_8120618 calls its typed function decode_panels directly (C values, no guest registers) */
static inline void call_battle_decodePanelTiles_8120618(u32 first, Rec_word_2023FA0 *table_base, u32 *dst, u32 src_base, u32 count) {
    decode_panels(first, table_base, (u32)(uintptr_t)dst, src_base, count);
}

void place_chip_pack_sprite_triple(void);
/* generated wrapper: battle_placeChipPackSpriteTriple_812D5EC calls its typed function place_chip_pack_sprite_triple directly (C values, no guest registers) */
static inline void call_battle_placeChipPackSpriteTriple_812D5EC(void) {
    place_chip_pack_sprite_triple();
}

/* Offset in the submenu work area of the chip pack list position (read before each column). */
#define CHIP_PACK_WORK_LIST_POS 0x2E

/* Number of list rows handed to every column builder. */
#define CHIP_PACK_VISIBLE_ROWS 7

/* All columns are copied to the same row, tile block and height. */
#define CHIP_PACK_LIST_Y 4
#define CHIP_PACK_LIST_BLOCK 2
#define CHIP_PACK_LIST_HEIGHT 0xE

typedef struct {
    u32 r4, r5, r6, r7;
} SavedRegs;

/* Copy one finished column of the chip pack list onto the background. */
static void copy_chip_pack_column(u32 x, u32 tiles, u32 width) {
    call_CopyBackgroundTiles_battle_renderChipPackScreenTilemap(x, CHIP_PACK_LIST_Y, CHIP_PACK_LIST_BLOCK, tiles,
                             width, CHIP_PACK_LIST_HEIGHT);
}

/* Build and draw the chip pack list, one column at a time, then place its sprites.
 * The caller's r4-r7 are handed back unchanged. */
static SavedRegs render_chip_pack_screen(SavedRegs saved) {
    u32 work = (u32)(uintptr_t)call_submenu_getWork_battle_renderChipPackScreenTilemap();

    /* column at x = 3, 8 tiles wide */
    call_sub_8120194(LD16(work + CHIP_PACK_WORK_LIST_POS), word_2023FA0,
                     A_unk_202DFA0, 0xA, CHIP_PACK_VISIBLE_ROWS);
    copy_chip_pack_column(3, A_unk_202DFA0, 8);

    /* folder chip graphics */
    call_battle_loadFolderChipGfx_8120390(LD16(work + CHIP_PACK_WORK_LIST_POS), word_2023FA0,
                                          A_unk_202E080, A_byte_812C288,
                                          0x6007600, CHIP_PACK_VISIBLE_ROWS);
    copy_chip_pack_column(1, A_unk_202E080, 2);

    call_battle_buildChipFolderOamPack_81203E4(LD16(work + CHIP_PACK_WORK_LIST_POS), word_2023FA0,
                                               A_unk_202E0B8, 0x935C,
                                               0x6006B80, CHIP_PACK_VISIBLE_ROWS);
    copy_chip_pack_column(0xB, A_unk_202E0B8, 2);

    /* chip icons */
    call_battle_loadChipIconSlots_8120458(LD16(work + CHIP_PACK_WORK_LIST_POS), word_2023FA0,
                                          A_unk_202E0F0, 0xA216, CHIP_PACK_VISIBLE_ROWS);
    copy_chip_pack_column(0xD, A_unk_202E0F0, 1);

    /* pack entries */
    call_battle_fillChipPackEntries_81204C4(LD16(work + CHIP_PACK_WORK_LIST_POS), word_2023FA0,
                                            ePackEntriesTilemap, 0x834F, CHIP_PACK_VISIBLE_ROWS);
    copy_chip_pack_column(0xE, A_ePackEntriesTilemap, 2);

    /* rightmost column, built in the header tilemap buffer */
    call_battle_decodePanelTiles_8120618(LD16(work + CHIP_PACK_WORK_LIST_POS), word_2023FA0,
                                         eChipPackScreenHeaderTilemap, 0xA200,
                                         CHIP_PACK_VISIBLE_ROWS);
    copy_chip_pack_column(0x10, A_eChipPackScreenHeaderTilemap, 2);

    call_battle_placeChipPackSpriteTriple_812D5EC();
    return saved;
}

/* battle_renderChipPackScreenTilemap() -> r4-r7 unchanged */
Next battle_renderChipPackScreenTilemap(void) {
    SavedRegs saved = { R4, R5, R6, R7 };
    saved = render_chip_pack_screen(saved);
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── submenu_drawScreenElement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: submenu_getWork has no typed C interface yet */
static inline Rec_unk_2037780 *call_submenu_getWork_submenu_drawScreenElement(void) {
    GUEST_CALL(submenu_getWork);
    return G(Rec_unk_2037780, R0);
}

/* register form: generated wrapper: battleObject_queueOamFrameAndAdvanceAnim has no typed C interface yet */
static inline void call_battleObject_queueOamFrameAndAdvanceAnim(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_unk_2037780 *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_queueOamFrameAndAdvanceAnim);
}

void submit_cursor_oam(void);
/* generated wrapper: submenu_submitCursorOam calls its typed function submit_cursor_oam directly (C values, no guest registers) */
static inline void call_submenu_submitCursorOam(void) {
    submit_cursor_oam();
}

/* Entry values of r4..r7, returned so the adapter can restore them. */
typedef struct {
    u32 r4, r5, r6, r7;
} saved_regs;

/* Draws the submenu's screen element, then the cursor. The cursor call leaves
 * r0..r3 and the flags for the caller. Callers expect r4..r7 unchanged, so the
 * entry values are handed back for the adapter to restore. */
static saved_regs draw_submenu_screen_element(u32 r4_entry, u32 r5_entry, u32 r6_entry, u32 r7_entry) {
    Rec_unk_2037780 *work = call_submenu_getWork_submenu_drawScreenElement();
    call_battleObject_queueOamFrameAndAdvanceAnim(
        2, 0x20, 0x2A, 0x13,             /* layer and position arguments */
        A_byte_8129178, work, 0x40000000, 0x20002);
    call_submenu_submitCursorOam();

    saved_regs keep = { r4_entry, r5_entry, r6_entry, r7_entry };
    return keep;
}

Next submenu_drawScreenElement(void) {
    saved_regs keep = draw_submenu_screen_element(R4, R5, R6, R7);
    R4 = keep.r4;
    R5 = keep.r5;
    R6 = keep.r6;
    R7 = keep.r7;
    RETURN_TO_CALLER();
}

/* ── sub_812D528 ── */
/* UNVERIFIED: the body at loc_812D532 and the definition of GUEST_CALL were not
 * provided, so this has not been checked against the original.
 *
 * sub_812D528 is only an alternate entry into the routine continuing at
 * loc_812D532: it saves r4-r7 and lr, sets r2 = 0xC6 and branches there.
 * The shared body pops that frame itself.
 *
 * Assumption to check: GUEST_CALL(loc_812D532) must get control back when the
 * body returns by popping the saved lr into pc. If GUEST_CALL only recognises a
 * return address that it puts in LR itself, this conversion will not work, and
 * sub_812D528 should be converted together with loc_812D532. */

#define SHARED_BODY_R2 0xC6  /* the value this entry point passes to the shared body */

/* register form: the callee pops the 20-byte frame that this entry pushes */
static SubMenu *enter_shared_body(u32 r4, u32 r5, u32 r6, u32 r7, u32 lr) {
    SP -= 20;
    ST32(SP, r4);
    ST32(SP + 4, r5);
    ST32(SP + 8, r6);
    ST32(SP + 12, r7);
    ST32(SP + 16, lr);

    R2 = SHARED_BODY_R2;
    GUEST_CALL(loc_812D532);

    LR = lr;  /* keep our own return address for RETURN_TO_CALLER */
    return G(SubMenu, R5);
}

Next sub_812D528(void) {
    R5 = (u32)(uintptr_t)enter_shared_body(R4, R5, R6, R7, LR);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStructGroupSlot0_812D52E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_getStructFrom2008450_result_battle_spawnEStructGroupSlot0_812D52E;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_battle_spawnEStructGroupSlot0_812D52E call_getStructFrom2008450_battle_spawnEStructGroupSlot0_812D52E(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_battle_spawnEStructGroupSlot0_812D52E){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: battle_spawnEStructGroup has no typed C interface yet */
static inline void call_battle_spawnEStructGroup_battle_spawnEStructGroupSlot0_812D52E(u32 r0, u32 r1, u32 r2, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    GUEST_CALL(battle_spawnEStructGroup);
}

/* Outputs of the shared body: r5 and r7 as they are on return. The original
 * restores both from the stack on every path, so they always come back unchanged. */
typedef struct {
    SubMenu *r5;
    u32 r7;
} SpawnRegs;

/* Shared body of battle_spawnEStructGroupSlot0_812D52E and loc_812D532.
 * group_arg is the r2 value handed to battle_spawnEStructGroup. */
static SpawnRegs spawn_group_slot0(u32 group_arg, SubMenu *r5, u32 r7) {
    SpawnRegs out = { r5, r7 };

    /* Spawn only when getStructFrom2008450(0) sets Z; otherwise return unchanged. */
    if (!call_getStructFrom2008450_battle_spawnEStructGroupSlot0_812D52E(0).z)
        return out;

    call_battle_spawnEStructGroup_battle_spawnEStructGroupSlot0_812D52E(A_byte_812C258, 0, group_arg, r7);
    return out;
}

/* battle_spawnEStructGroupSlot0_812D52E: the head sets r2 = 0x30 before the shared body. */
Next battle_spawnEStructGroupSlot0_812D52E(void) {
    SpawnRegs out = spawn_group_slot0(0x30, G(SubMenu, R5), R7);
    R5 = (u32)(uintptr_t)out.r5;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* loc_812D532: entered with r2 live from the caller. The caller's pushed
 * {r4-r7,lr} frame is popped here. */
Next loc_812D532(void) {
    SpawnRegs out = spawn_group_slot0(R2, G(SubMenu, R5), R7);
    R5 = (u32)(uintptr_t)out.r5;
    R7 = out.r7;
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── battle_spawnEStructGroupSlot3_812D54C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline bool call_getStructFrom2008450_battle_spawnEStructGroupSlot3_812D54C(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return result.flagByte == 0;
}

void spawn_estruct_group(u32 recordTable, s32 firstIndex, u32 x, u32 leader);
/* generated wrapper: battle_spawnEStructGroup calls its typed function spawn_estruct_group directly (C values, no guest registers) */
static inline void call_battle_spawnEStructGroup(u32 recordTable, u32 r1, u32 x, u32 leader) {
    spawn_estruct_group(recordTable, (s32)r1, x, leader);
}

enum {
    ESTRUCT_GROUP_FIRST_SLOT = 3,
    ESTRUCT_GROUP_SPAWN_X = 0xC0
};

/* Spawn the group only if its first slot is free. */
void spawn_estruct_group_slot3(u32 leader) {
    if (!call_getStructFrom2008450_battle_spawnEStructGroupSlot3_812D54C(ESTRUCT_GROUP_FIRST_SLOT))
        return;

    call_battle_spawnEStructGroup(A_byte_812C268, ESTRUCT_GROUP_FIRST_SLOT,
                                  ESTRUCT_GROUP_SPAWN_X, leader);
}

/* inputs: r7 lr; outputs: none; clobbers: nz c v r0 r1 r2 r3 lr; preserved: r4 r5 r6 r7 */
Next battle_spawnEStructGroupSlot3_812D54C(void) {
    spawn_estruct_group_slot3(R7);
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStructGroup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(record);
}

StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { BattleObject *address; bool z; } call_getStructFrom2008450_result;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result){ G(BattleObject, result.address), result.flagByte == 0 };
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

#define ESTRUCT_GROUP_EXTRA    2     /* indices firstIndex .. firstIndex+2 are visited */
#define ESTRUCT_SPRITE_Y       0x58  /* second coordinate shared by every member */
#define ESTRUCT_LEADER_OFFSET  0x14  /* struct field: link to the group's first struct */

/* Spawn the EStruct records from a table, then place each existing struct of the
 * 3-slot group at (x, 0x58) and link it to the leader.
 * The leader is the struct in slot 0. It is only picked up when the group starts
 * at index 0; otherwise the caller's r7 value (`leader`) is stored as the link. */
void spawn_estruct_group(u32 recordTable, s32 firstIndex, u32 x, u32 leader) {
    s32 lastIndex = firstIndex + ESTRUCT_GROUP_EXTRA;
    s32 index = firstIndex;

    call_battle_spawnEStructRecordsFromTable_80465A0(recordTable);

    do {
        call_getStructFrom2008450_result slot = call_getStructFrom2008450(index);

        if (!slot.z) {                       /* this slot has a struct */
            u32 estruct = (u32)(uintptr_t)slot.address;

            if (index == 0)
                leader = estruct;

            call_sprite_setCoordinates(x, ESTRUCT_SPRITE_Y, G(BattleObject, estruct));
            ST32(estruct + ESTRUCT_LEADER_OFFSET, leader);
        }
        index++;
    } while (index <= lastIndex);
}

/* battle_spawnEStructGroup(r0 = record table, r1 = first index, r2 = x, r7 = leader) */
Next battle_spawnEStructGroup(void) {
    u32 savedR5 = R5;   /* sprite_setCoordinates takes its struct in r5 */
    spawn_estruct_group(R0, (s32)R1, R2, R7);
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── submenu_clearSelectedFieldElements ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: submenu_getWork has no typed C interface yet */
static inline Rec_unk_2037780 *call_submenu_getWork_submenu_clearSelectedFieldElements(void) {
    GUEST_CALL(submenu_getWork);
    return G(Rec_unk_2037780, R0);
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_setFieldsInThreeTableEntries_811980C_result_submenu_clearSelectedFieldElements;
/* register form: generated wrapper: setFieldsInThreeTableEntries_811980C has no typed C interface yet */
static inline call_setFieldsInThreeTableEntries_811980C_result_submenu_clearSelectedFieldElements call_setFieldsInThreeTableEntries_811980C_submenu_clearSelectedFieldElements(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(setFieldsInThreeTableEntries_811980C);
    return (call_setFieldsInThreeTableEntries_811980C_result_submenu_clearSelectedFieldElements){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears the field elements of the submenu's selected cell. The cell is found by
 * summing two 16-bit cursor values from the submenu work struct and indexing a table
 * of 0x20-byte entries at word_2023FA0. The cell's word at +0x1C is split into a
 * 9-bit field (bits 7-15) and a 7-bit field (bits 0-6). The callee's result and
 * flags are left in place by the wrapper call. */
void clear_selected_field_elements(void) {
    u32 submenu_work = (u32)(uintptr_t)call_submenu_getWork_submenu_clearSelectedFieldElements();
    u32 cursor_row = LD16(submenu_work + 0x2A);
    u32 cursor_col = LD16(submenu_work + 0x2E);
    u32 cell_index = cursor_row + cursor_col;

    u32 cell_addr = A_word_2023FA0 + 0x20 * cell_index;
    u32 cell_word = LD32(cell_addr + 0x1C);

    u32 high_field = (cell_word << 16) >> 23;
    u32 low_field = cell_word & 0x7F;

    call_setFieldsInThreeTableEntries_811980C_submenu_clearSelectedFieldElements(high_field, low_field, 0, cell_index);
}

Next submenu_clearSelectedFieldElements(void) {
    clear_selected_field_elements();
    RETURN_TO_CALLER();
}

/* ── sub_812D5D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r4; } call_setFieldsInThreeTableEntries_811980C_result;
/* register form: generated wrapper: setFieldsInThreeTableEntries_811980C has no typed C interface yet */
static inline call_setFieldsInThreeTableEntries_811980C_result call_setFieldsInThreeTableEntries_811980C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(setFieldsInThreeTableEntries_811980C);
    return (call_setFieldsInThreeTableEntries_811980C_result){ R1, R2, R4 };
}

/* Unpacks a 9-bit field (bits 0-8) and a 6-bit field (bits 9-14) from packed_word,
 * passes them with word_b and word_c to setFieldsInThreeTableEntries_811980C, and
 * returns the 9-bit field. The original keeps that field in r4 across the call
 * (the callee preserves r4) and copies it back into r0. The callee's r1, r2 and r3
 * results stay in the guest registers. */
static u32 set_fields_from_packed_word(u32 packed_word, u32 word_b, u32 word_c) {
    u32 field_low9 = packed_word & 0x1FF;          /* bits 0-8 */
    u32 field_mid6 = (packed_word >> 9) & 0x3F;    /* bits 9-14 */
    call_setFieldsInThreeTableEntries_811980C(field_low9, field_mid6, word_b, word_c);
    return field_low9;
}

/* sub_812D5D0(r0 = packed_word, r1 = word_b, r2 = word_c) -> r0 */
Next sub_812D5D0(void) {
    R0 = set_fields_from_packed_word(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_placeChipPackSpriteTriple_812D5EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_work_address(void);
/* generated wrapper: submenu_getWork calls its typed function submenu_work_address directly (C values, no guest registers) */
static inline u32 call_submenu_getWork(void) {
    return (u32)(uintptr_t)submenu_work_address();
}

typedef struct { u32 r2, r3; } call_sprite_setPositionForIdRange3_8119854_result;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result call_sprite_setPositionForIdRange3_8119854(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result){ R2, R3 };
}

/* Place the chip-pack sprite triple: look up the submenu work area (its result is
 * not needed), then move sprite group 0xC6 to (0x58, 0) via the position helper. */
void place_chip_pack_sprite_triple(void) {
    (void)call_submenu_getWork();
    (void)call_sprite_setPositionForIdRange3_8119854(0xC6, 0x58, 0);
}

/* battle_placeChipPackSpriteTriple_812D5EC: no register results; returns to caller. */
Next battle_placeChipPackSpriteTriple_812D5EC(void) {
    place_chip_pack_sprite_triple();
    RETURN_TO_CALLER();
}

/* ── battleObject_queueOamFrameAndAdvanceAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result call_battleObject_queueOamFromTableRow_811FAF4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result){ R0, R5, R6, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result call_battleObject_advanceAnimTableBy0xFF_8120CC8(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result){ result.index, result.byte };
}

/* battleObject_queueOamFrameAndAdvanceAnim: 0812D600-0812D668 THUMB, bn6f asm34.s:388
 *
 * Queues one OAM entry for the battle object, then steps its animation when the
 * animation state (high nibble of the anim byte) is 1. The state is written back
 * with the low nibble preserved.
 *
 * Parameters (registers on entry):
 *   attr01       r0  attribute word 0/1, shifted into the high half
 *   pos          r1  base position, offset by the halfword at frame_index
 *   frame_index  r2  offset of a halfword in the object (0 = no halfword)
 *   anim_offset  r3  offset of the anim byte in the object
 *   arg4         r4  forwarded to the OAM queue helper
 *   obj          r5  battle object base address
 *   arg6         r6  forwarded to the OAM queue helper
 *   arg7         r7  forwarded to the OAM queue helper
 */
void queue_oam_frame_and_advance_anim(u32 attr01, u32 pos, u32 frame_index,
                                             u32 anim_offset, u32 arg4, Rec_unk_2037780 *obj,
                                             u32 arg6, u32 arg7) {
    /* Optional halfword offset; zero when frame_index is 0. */
    u32 frame_slot = 0;
    if (frame_index != 0)
        frame_slot = LD16((u32)(uintptr_t)obj + frame_index);

    /* Read the anim byte before queueing, as the original does. */
    u32 anim_byte = LD8((u32)(uintptr_t)obj + anim_offset);

    call_battleObject_queueOamFromTableRow_811FAF4_result q =
        call_battleObject_queueOamFromTableRow_811FAF4(
            (attr01 << 16) | (pos + frame_slot * 0x10),  /* r0 */
            arg7,                                        /* r1 */
            anim_byte & 0xF,                             /* r2: low nibble = layer */
            arg4,                                        /* r3 */
            arg6);                                       /* r4 */

    /* The original continues with the r5 the callee leaves behind. */
    u32 base = q.r5;
    u32 anim_state = anim_byte >> 4;
    u32 new_state;

    if (anim_state == 1) {
        /* Step the animation table; it returns a new anim byte and a new state. */
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_result adv =
            call_battleObject_advanceAnimTableBy0xFF_8120CC8(q.r0, dword_8129180);
        ST8(base + anim_offset, adv.index);
        new_state = adv.byte;
    } else {
        new_state = anim_state - 1;
    }

    /* Keep the low nibble of the stored byte, replace the high nibble with the state. */
    {
        u32 low_nibble = LD8(base + anim_offset) & 0xF;
        ST8(base + anim_offset, low_nibble | (new_state << 4));
    }
}

/* battleObject_queueOamFrameAndAdvanceAnim(r0..r7 as above) -> no results, no flags.
 * The helper calls overwrite r4..r7, so save them on entry and restore them on return,
 * as the original's push/pop does. */
Next battleObject_queueOamFrameAndAdvanceAnim(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    queue_oam_frame_and_advance_anim(R0, R1, R2, R3, R4, G(Rec_unk_2037780, R5), R6, R7);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── sub_812D668 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_work_address(void);
/* generated wrapper: submenu_getWork calls its typed function submenu_work_address directly (C values, no guest registers) */
static inline u32 call_submenu_getWork_sub_812D668(void) {
    return (u32)(uintptr_t)submenu_work_address();
}

/* register form: generated wrapper: battleObject_queueOamFrameAndAdvanceAnim has no typed C interface yet */
static inline void call_battleObject_queueOamFrameAndAdvanceAnim_sub_812D668(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_queueOamFrameAndAdvanceAnim);
}

/* Queue the submenu sprite at (164, 32) and advance its animation. */
static void draw_submenu_sprite(void) {
    u32 work = call_submenu_getWork_sub_812D668();

    call_battleObject_queueOamFrameAndAdvanceAnim_sub_812D668(
        0xA4, 0x20, 0x34, 0x15, A_byte_8129178, work, 0x40000000, 2);
}

Next sub_812D668(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    draw_submenu_sprite();
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── submenu_processConfirmCancelInput ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_work_address(void);
/* generated wrapper: submenu_getWork calls its typed function submenu_work_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_submenu_getWork_submenu_processConfirmCancelInput(void) {
    return submenu_work_address();
}

u32 submenu_toggle_nz(u32 aux, SubMenu *menu);
/* generated wrapper: submenu_toggle calls its typed function submenu_toggle_nz directly (C values, no guest registers) */
static inline bool call_submenu_toggle(u32 aux, SubMenu *menu) {
    u32 result = submenu_toggle_nz(aux, menu);
    return result == 0;
}

typedef struct { u32 r2, r3, r4, r6, r8, r9, r10, r12; bool c, v; } call_menu_adjustCursorOrValue_811F7F8_result;
/* register form: generated wrapper: menu_adjustCursorOrValue_811F7F8 has no typed C interface yet */
static inline call_menu_adjustCursorOrValue_811F7F8_result call_menu_adjustCursorOrValue_811F7F8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(menu_adjustCursorOrValue_811F7F8);
    return (call_menu_adjustCursorOrValue_811F7F8_result){ R2, R3, R4, R6, R8, R9, R10, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Row and work-struct fields used by the confirm/cancel handler. */
#define WORK_ACTIVE_OFF        0x28  /* halfword in the submenu work: nonzero = active */
#define ROW_CONFIRM_ROUTE_OFF  0x11  /* byte in the row: nonzero sends A to the cancel path */
#define ROW_FLAGS_OFF          0x1B  /* byte in the row: bit 0 is set on cancel */
#define ROW_STATE_OFF          0x26  /* halfword in the row: 4 = confirmed, 8 = cancelled */

#define ROW_STATE_CONFIRMED    4
#define ROW_STATE_CANCELLED    8

#define SOUND_CONFIRM          0x81
#define SOUND_CANCEL           0x83

/* Set bit 0 of the row's flag byte. */
static void set_row_cancel_flag(SubMenu *row) {
    row->MenuFlags = row->MenuFlags | 1;
}

/* Handle confirm (A) and cancel (B) for one submenu row.
 * row:    the row being processed
 * r2_in:  the caller's r2, passed to the toggle and used for the sound
 * The wrappers clobber R4-R7; the adapter restores them. */
static void submenu_confirmOrCancel(SubMenu *row, u32 r2_in) {
    u32 work = (u32)(uintptr_t)call_submenu_getWork_submenu_processConfirmCancelInput();
    u32 sound_r2 = r2_in;
    u32 new_state;

    if (LD16(work + WORK_ACTIVE_OFF) != 0) {
        u32 state = row->CursorBPrev;
        if (state == ROW_STATE_CONFIRMED || state == ROW_STATE_CANCELLED)
            return;

        /* Toggle returns nonzero (Z clear) when the row should not be handled here. */
        if (!call_submenu_toggle(r2_in, row))
            return;

        /* Adjust the cursor or value with the held low-sensitivity buttons. */
        {
            Joypad *joypad = eToolkit.JoypadPtr;
            u32 held = joypad->LowSensitivityHeld;
            sound_r2 = call_menu_adjustCursorOrValue_811F7F8(held, 7, 0, 10, work).r2;
        }
    }

    /* B always cancels. A confirms unless the row routes it to cancel. */
    if (!call_IsButtonPressed(JOYPAD_B)) {
        set_row_cancel_flag(row);
        new_state = ROW_STATE_CANCELLED;
    } else {
        if (call_IsButtonPressed(JOYPAD_A))
            return;   /* neither button pressed */

        if (row->ExitFlags != 0) {
            set_row_cancel_flag(row);
            new_state = ROW_STATE_CANCELLED;
        } else {
            new_state = ROW_STATE_CONFIRMED;
        }
    }

    row->CursorBPrev = new_state;

    if (new_state == ROW_STATE_CONFIRMED)
        call_PlaySoundEffect(SOUND_CONFIRM, sound_r2);
    else
        call_PlaySoundEffect(SOUND_CANCEL, sound_r2);
}

/* submenu_processConfirmCancelInput: 0812D690-0812D6F8 THUMB
 * The original pushes and pops r4-r7, so they are restored on return. */
Next submenu_processConfirmCancelInput(void) {
    u32 saved[4] = {R4, R5, R6, R7};
    submenu_confirmOrCancel(G(SubMenu, saved[1]), R2);
    R4 = saved[0];
    R5 = saved[1];
    R6 = saved[2];
    R7 = saved[3];
    RETURN_TO_CALLER();
}

/* ── submenu_getWork ── */
/* Returns the address of the submenu work area (unk_2037780).
 * The original loads this constant from a literal pool and returns it in r0. */
Rec_unk_2037780 *submenu_work_address(void) {
    return &unk_2037780;
}

/* submenu_getWork(lr) -> r0 */
Next submenu_getWork(void) {
    R0 = (u32)(uintptr_t)submenu_work_address();
    RETURN_TO_CALLER();
}

/* ── submenu_toggle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_work_address(void);
/* generated wrapper: submenu_getWork calls its typed function submenu_work_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_submenu_getWork_submenu_toggle(void) {
    return submenu_work_address();
}

u32 read_pressed_buttons(void);
typedef struct { bool z; bool n; } call_IsButtonPressed_result_submenu_toggle;
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline call_IsButtonPressed_result_submenu_toggle call_IsButtonPressed_submenu_toggle(u32 r0) {
    u32 result = read_pressed_buttons();
    return (call_IsButtonPressed_result_submenu_toggle){ (r0 & result) == 0, (s32)(r0 & result) < 0 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { bool z; bool n; } call_PlaySoundEffect_result_submenu_toggle;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_submenu_toggle call_PlaySoundEffect_submenu_toggle(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_submenu_toggle){ (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0 };
}

/* Flag source for SET_FLAGS_NZ: a zero result sets Z, a set sign bit sets N,
 * anything else sets neither. */
static u32 nz_source(bool z, bool n) {
    if (z)
        return 0;
    return n ? 0x80000000u : 1u;
}

/* Start (or B while in submenu mode) enters or leaves the submenu.
 *   aux  = r2 on entry, passed on to PlaySoundEffect
 *   menu = r5 on entry, menu state pointer; mode byte at +2
 * Returns the flag source for the final NZ flags. */
u32 submenu_toggle_nz(u32 aux, SubMenu *menu) {
    u32 work = (u32)(uintptr_t)call_submenu_getWork_submenu_toggle();
    bool start_pressed = !call_IsButtonPressed_submenu_toggle(JOYPAD_START).z;

    if (!start_pressed) {
        if (menu->JumpOffset02 != 0x20)
            return 0;                       /* not in submenu mode: result is 0 (Z set) */
        call_IsButtonPressed_result_submenu_toggle b = call_IsButtonPressed_submenu_toggle(JOYPAD_B);
        if (b.z)                            /* B not pressed: leave with the B test's flags */
            return nz_source(b.z, b.n);
    }

    if (menu->JumpOffset02 == 0x20) {
        /* Leave submenu: restore the mode saved in the work block */
        menu->JumpOffset02 = LD8(work + 0xD);
        call_PlaySoundEffect_result_submenu_toggle exit_sfx = call_PlaySoundEffect_submenu_toggle(SOUND_EXIT_SUBMENU, aux);
        return nz_source(exit_sfx.z, exit_sfx.n);
    }

    /* Enter submenu: save the current mode, switch to submenu mode, reset the timer */
    ST8(work + 0xD, menu->JumpOffset02);
    menu->JumpOffset02 = 0x20;
    ST16(work + 0x34, 0);
    call_PlaySoundEffect_result_submenu_toggle enter_sfx = call_PlaySoundEffect_submenu_toggle(SOUND_MENU_SELECT, aux);
    return nz_source(enter_sfx.z, enter_sfx.n);
}

Next submenu_toggle(void) {
    u32 nz_src = submenu_toggle_nz(R2, G(SubMenu, R5));
    SET_FLAGS_NZ(nz_src);
    RETURN_TO_CALLER();
}

/* ── submenu_updateCursorAndTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_work_address(void);
/* generated wrapper: submenu_getWork calls its typed function submenu_work_address directly (C values, no guest registers) */
static inline u32 call_submenu_getWork_submenu_updateCursorAndTiles(void) {
    return (u32)(uintptr_t)submenu_work_address();
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; bool z, n; } call_submenu_toggle_result;
/* register form: generated wrapper: submenu_toggle has no typed C interface yet */
static inline call_submenu_toggle_result call_submenu_toggle_submenu_updateCursorAndTiles(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(submenu_toggle);
    return (call_submenu_toggle_result){ R2, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n; } call_battle_confirmSelectionEntry_result;
/* register form: generated wrapper: battle_confirmSelectionEntry has no typed C interface yet */
static inline call_battle_confirmSelectionEntry_result call_battle_confirmSelectionEntry(u32 r2, u32 r5, u32 r8) {
    R2 = r2;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(battle_confirmSelectionEntry);
    return (call_battle_confirmSelectionEntry_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result call_menu_moveCursorUpDown_811FA22(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result){ R0, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r4, r5, r6, r7; } call_copyBgTilesToBlock0_result_submenu_updateCursorAndTiles;
/* register form: generated wrapper: copyBgTilesToBlock0 has no typed C interface yet */
static inline call_copyBgTilesToBlock0_result_submenu_updateCursorAndTiles call_copyBgTilesToBlock0_submenu_updateCursorAndTiles(void) {
    GUEST_CALL(copyBgTilesToBlock0);
    return (call_copyBgTilesToBlock0_result_submenu_updateCursorAndTiles){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5; } call_sub_812D668_result_submenu_updateCursorAndTiles;
/* register form: generated wrapper: sub_812D668 has no typed C interface yet */
static inline call_sub_812D668_result_submenu_updateCursorAndTiles call_sub_812D668_submenu_updateCursorAndTiles(void) {
    GUEST_CALL(sub_812D668);
    return (call_sub_812D668_result_submenu_updateCursorAndTiles){ R4, R5 };
}

/* submenu_updateCursorAndTiles: 0812D748-0812D778 THUMB, bn6f asm34.s:585
 * Per-frame update of the submenu. If submenu_toggle reports Z clear, nothing
 * else happens. Otherwise, when no selection was confirmed, the held D-pad moves
 * the cursor stored at work+0x34. The background tiles are refreshed unless the
 * toggle returned early. */
static void update_submenu_cursor_and_tiles(u32 toggleArg2, u32 toggleArg5, u32 confirmArg8) {
    u32 work = call_submenu_getWork_submenu_updateCursorAndTiles();

    call_submenu_toggle_result toggle = call_submenu_toggle_submenu_updateCursorAndTiles(toggleArg2, toggleArg5);
    if (!toggle.z)
        return;

    call_battle_confirmSelectionEntry_result confirm =
        call_battle_confirmSelectionEntry(toggle.r2, toggle.r5, confirmArg8);

    if (confirm.z) {
        /* No selection confirmed: move the cursor up or down from the held D-pad. */
        u32 joypad = LD32(A_eToolkit + oToolkit_JoypadPtr);
        u32 heldDpad = LD16(joypad + oJoypad_LowSensitivityHeld);
        u32 cursorPos = LD16(work + 0x34);

        call_menu_moveCursorUpDown_811FA22_result moved =
            call_menu_moveCursorUpDown_811FA22(heldDpad, 7, 1, cursorPos,
                                               confirm.r4, confirm.r5, confirm.r6, work);
        ST16(work + 0x34, moved.r0);
    }

    call_copyBgTilesToBlock0_submenu_updateCursorAndTiles();
    call_sub_812D668_submenu_updateCursorAndTiles();
}

/* submenu_updateCursorAndTiles(r2, r5, r8) -> no results (r8..r12 are left by the callees).
 * The original pushes and pops r7, so the adapter restores it after the typed call. */
Next submenu_updateCursorAndTiles(void) {
    u32 savedR7 = R7;
    update_submenu_cursor_and_tiles(R2, R5, R8);
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_renderChipPackScreenTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_copyBgTilesToBlock0_result;
/* register form: generated wrapper: copyBgTilesToBlock0 has no typed C interface yet */
static inline call_copyBgTilesToBlock0_result call_copyBgTilesToBlock0(void) {
    GUEST_CALL(copyBgTilesToBlock0);
    return (call_copyBgTilesToBlock0_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5; } call_sub_812D668_result;
/* register form: generated wrapper: sub_812D668 has no typed C interface yet */
static inline call_sub_812D668_result call_sub_812D668(void) {
    GUEST_CALL(sub_812D668);
    return (call_sub_812D668_result){ R4, R5 };
}

static void render_chip_pack_screen_tiles(u32 screen) {
    /* Refresh the chip pack tiles only in screen state 0x20. */
    if (LD8(screen + 2) != 0x20)
        return;

    call_copyBgTilesToBlock0();
    call_sub_812D668();
}

Next battle_renderChipPackScreenTiles(void) {
    render_chip_pack_screen_tiles(R5);
    RETURN_TO_CALLER();
}

/* ── copyBgTilesToBlock0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R2, R3 };
}

/* Copy an 8-by-17 region to background block 0 at tile (21, 2). */
void copy_bg_tiles_to_block0(void) {
    call_CopyBackgroundTiles(21, 2, 0, A_unk_20227A0, 8, 17);
}

Next copyBgTilesToBlock0(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    copy_bg_tiles_to_block0();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_confirmSelectionEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_work_address(void);
/* generated wrapper: submenu_getWork calls its typed function submenu_work_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_submenu_getWork_battle_confirmSelectionEntry(void) {
    return submenu_work_address();
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed_battle_confirmSelectionEntry(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_confirmSelectionEntry(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_fieldLockDispatch_8120018_result;
/* register form: generated wrapper: battle_fieldLockDispatch_8120018 has no typed C interface yet */
static inline call_battle_fieldLockDispatch_8120018_result call_battle_fieldLockDispatch_8120018(u32 r0, u32 r1, u32 r2, u32 r3, u32 r8) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R8 = r8;
    GUEST_CALL(battle_fieldLockDispatch_8120018);
    return (call_battle_fieldLockDispatch_8120018_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void clear_selected_field_elements(void);
/* generated wrapper: submenu_clearSelectedFieldElements calls its typed function clear_selected_field_elements directly (C values, no guest registers) */
static inline void call_submenu_clearSelectedFieldElements(void) {
    clear_selected_field_elements();
}

/* Result of confirming the menu selection. flagValue is the value the original's last
 * flag-setting instruction tested: 1 when A was pressed, 0 otherwise. r4-r7 are handed
 * back as the original's epilogue restores them from the stack. */
typedef struct {
    u32 flagValue;
    u32 r4, r5, r6, r7;
} ConfirmResult;

/* Confirms the current menu selection when A is pressed: plays the select sound,
 * records the new selection in the toolkit's state, and, if the chip list is not
 * down to a single entry, refreshes the field lock and clears the selected field elements. */
static ConfirmResult confirm_selection_entry(u32 entryR2, u32 savedR4, u32 savedR5,
                                             u32 savedR6, u32 savedR7, u32 r8) {
    ConfirmResult result;
    result.flagValue = 0;
    result.r4 = savedR4;
    result.r5 = savedR5;
    result.r6 = savedR6;
    result.r7 = savedR7;

    /* The work item is the value the original keeps in r5 from submenu_getWork. */
    u32 work = (u32)(uintptr_t)call_submenu_getWork_battle_confirmSelectionEntry();
    if (call_IsButtonPressed_battle_confirmSelectionEntry(JOYPAD_A))         /* Z set means A is not pressed */
        return result;

    call_PlaySoundEffect_battle_confirmSelectionEntry(SOUND_MENU_SELECT, entryR2);

    S2001c04 *toolkitState = eToolkit.S2001c04_Ptr;
    u16 newSelection = LD16(work + 0x34);
    u8 oldSelection = LD8((u32)(uintptr_t)toolkitState + 2);
    ST8((u32)(uintptr_t)toolkitState + 2, newSelection);

    /* The flag byte at +3 is toggled with bit 2; if the selection changed it is
     * rebuilt from the lookup table first. */
    u8 newFlags;
    if (newSelection != oldSelection)
        newFlags = (u8)(LD8(IWRAM_ROM(A_byte_30069A0) + newSelection) ^ 4);
    else
        newFlags = (u8)(LD8((u32)(uintptr_t)toolkitState + 3) ^ 4);
    ST8((u32)(uintptr_t)toolkitState + 3, newFlags);

    u16 chipCount = LD16(work + 0x28);
    if (chipCount != 1) {
        call_battle_fieldLockDispatch_8120018(A_battleChipSearchList,
                                              (u32)chipCount - 1,
                                              newSelection,
                                              newFlags,
                                              r8);
        call_submenu_clearSelectedFieldElements();
    }

    result.flagValue = 1;
    return result;
}

/* battle_confirmSelectionEntry: r2 = entry selection, r8 = field-lock argument.
 * Outputs: nz from the flag value, r4-r7 restored. */
Next battle_confirmSelectionEntry(void) {
    ConfirmResult res = confirm_selection_entry(R2, R4, R5, R6, R7, R8);
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    SET_FLAGS_NZ(res.flagValue);
    RETURN_TO_CALLER();
}

/* ── submenu_tickChatboxHideTimer_812D814 ── */
/*
 * submenu_tickChatboxHideTimer_812D814: Proposed name: submenu_tickChatboxHideTimer_812D814. Counts down the
 * submenu timer at offset 0x6c of the shared submenu work struct, and when it reaches zero calls
 * chatbox_8040818 to hide the chatbox.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0812D814-0812D830
 * THUMB, bn6f asm34.s:714). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is submenu_tickChatboxHideTimer_812D814_typed) */
static Next L_submenu_tickChatboxHideTimer_812D814(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0812D814: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0812D816: bl submenu_getWork */
    {  SYNC_SNAP(R1) LR = (u32)0x812D81A | 1u; CALL_LEAF(submenu_getWork, 0x812D81A); SYNC_CHECK(0x812D81A, R1); r0 = R0; lr = LR; RET_ASSERT(0x812D81A); }
    /* 0812D81A: ldr r1, [r0,#0x6c] */
    r1 = LD32(r0 + 0x6C);
    /* 0812D81C: tst r1, r1 */
    if ((r1 & r1) == 0) goto L_0812D82E;
    /* 0812D81E: beq locret_812D82E */
    /* 0812D820: sub r1, #1 */
    r1 = SUBS(r1, 1);
    nz = r1;
    /* 0812D822: str r1, [r0,#0x6c] */
    ST32(r0 + 0x6C, r1);
    /* 0812D824: bne locret_812D82E */
    if (COND_NE) goto L_0812D82E;
    /* 0812D826: bl chatbox_8040818 */
    { R1 = r1;  LR = (u32)0x812D82A | 1u; CALL_LEAF(chatbox_8040818, 0x812D82A);  lr = LR; RET_ASSERT(0x812D82A); }
    /* 0812D82A: mov r0, #0 */
    r0 = 0;
    /* 0812D82C: tst r0, r0 */
L_0812D82E:;
    /* 0812D82E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void submenu_tickChatboxHideTimer_812D814_typed(void) {
    u32 return_address = LR;
    run(L_submenu_tickChatboxHideTimer_812D814);
    LR = return_address;
}

/*
 * submenu_tickChatboxHideTimer_812D814() -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next submenu_tickChatboxHideTimer_812D814(void) {
    submenu_tickChatboxHideTimer_812D814_typed();
    return DONE;
}

/* ── sub_812D830 ── */
/*
 * sub_812D830: Proposed name: submenu_isChatboxHideTimerRunning_812D830. Tests whether the submenu chatbox hide
 * timer is still counting, leaving the result in the flags for the caller.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0812D830-0812D83C
 * THUMB, bn6f asm34.s:733). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_812D830_typed) */
static Next L_sub_812D830(void) {
#define SAVE do { R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0812D830: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0812D832: bl submenu_getWork */
    {  SYNC_SNAP(R1) LR = (u32)0x812D836 | 1u; CALL_LEAF(submenu_getWork, 0x812D836); SYNC_CHECK(0x812D836, R1); r0 = R0; lr = LR; RET_ASSERT(0x812D836); }
    /* 0812D836: ldr r1, [r0,#0x6c] */
    r1 = LD32(r0 + 0x6C);
    /* 0812D838: tst r1, r1 */
    /* 0812D83A: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_812D830_typed(void) {
    u32 return_address = LR;
    run(L_sub_812D830);
    LR = return_address;
}

/*
 * sub_812D830() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_812D830(void) {
    sub_812D830_typed();
    return DONE;
}

/* ── npc_runScript41OncePerCooldown ── */
/*
 * npc_runScript41OncePerCooldown: Runs text script 0x41 from eTextScript201BA20 once, guarding repeats with a
 * 100-frame cooldown stored in the object's work area.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0812D83C-0812D854
 * THUMB, bn6f asm34.s:745). Contract: inputs r4 r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is npc_runScript41OncePerCooldown_typed) */
static Next L_npc_runScript41OncePerCooldown(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
    /* 0812D83C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0812D83E: ldr r0, [r5,#0x6c] */
    r0 = LD32(r5 + 0x6C);
    /* 0812D840: tst r0, r0 */
    if ((r0 & r0) != 0) goto L_0812D84E;
    /* 0812D842: bne locret_812D84E */
    /* 0812D844: ldr r0, off_812D850 // =0x64 */
    r0 = 0x64;
    /* 0812D846: str r0, [r5,#0x6c] */
    ST32(r5 + 0x6C, r0);
    /* 0812D848: mov r0, #0x41 */
    r0 = 0x41;
    /* 0812D84A: bl chatbox_runScript_803FD9C_on_eTextScript201BA20 */
    { R0 = r0;  LR = (u32)0x812D84E | 1u; CALL_LEAF(chatbox_runScript_803FD9C_on_eTextScript201BA20, 0x812D84E);  r0 = R0; r5 = R5; lr = LR; if (__builtin_expect(cpu.ret != (u32)0x812D84E, 0)) {  RET_MISMATCH(0x812D84E); } }
L_0812D84E:;
    /* 0812D84E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r4, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void npc_runScript41OncePerCooldown_typed(u32 a4, u32 object_npc_work) {
    R4 = a4;
    R5 = object_npc_work;
    u32 return_address = LR;
    run(L_npc_runScript41OncePerCooldown);
    LR = return_address;
}

/*
 * npc_runScript41OncePerCooldown(r4 = a4, r5 = object_npc_work) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next npc_runScript41OncePerCooldown(void) {
    npc_runScript41OncePerCooldown_typed(R4, R5);
    return DONE;
}

/* ── sub_812D854 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_unk_2037780 *submenu_work_address(void);
/* generated wrapper: submenu_getWork calls its typed function submenu_work_address directly (C values, no guest registers) */
static inline Rec_unk_2037780 *call_submenu_getWork_sub_812D854(void) {
    return submenu_work_address();
}

/* Reads the 16-bit cell value at entry (sum of two halfwords of the submenu
 * object) * 32 in the table at word_2023FA0 and repacks it: the low 7 bits
 * move up to bits 9..15, the upper bits move down to bits 0..8, and bit 15
 * is forced on. Original: sub_812D854. */
static u32 pack_cell_entry(void) {
    u32 submenu = (u32)(uintptr_t)call_submenu_getWork_sub_812D854();
    u32 index = LD16(submenu + 0x2E) + LD16(submenu + 0x2A);
    u32 entry = A_word_2023FA0 + (index << 5);
    u32 value = LD16(entry + 0x1C);

    u32 high_bits = value >> 7;
    u32 low_bits = (value & 0x7F) << 9;
    return low_bits | high_bits | 0x8000;
}

/* sub_812D854(-> r0) */
Next sub_812D854(void) {
    R0 = pack_cell_entry();
    RETURN_TO_CALLER();
}

/* ── t4_transitionToTextState1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_screenFade_80062C8_result_t4_transitionToTextState1C;
/* register form: generated wrapper: screenFade_80062C8 has no typed C interface yet */
static inline call_screenFade_80062C8_result_t4_transitionToTextState1C call_screenFade_80062C8_t4_transitionToTextState1C(void) {
    GUEST_CALL(screenFade_80062C8);
    return (call_screenFade_80062C8_result_t4_transitionToTextState1C){ R0 };
}

typedef struct { u32 r2, r3; SubMenu *r5; bool c, v; } call_SetScreenFade_result_t4_transitionToTextState1C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_t4_transitionToTextState1C call_SetScreenFade_t4_transitionToTextState1C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_t4_transitionToTextState1C){ R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: eStruct200BC30_getRef has no typed C interface yet */
static inline Rec_eStruct200BC30 *call_eStruct200BC30_getRef_t4_transitionToTextState1C(void) {
    GUEST_CALL(eStruct200BC30_getRef);
    return G(Rec_eStruct200BC30, R0);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_t4_transitionToTextState1C;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_t4_transitionToTextState1C call_chatbox_runScript_803FD9C_on_eTextScript201BA20_t4_transitionToTextState1C(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_t4_transitionToTextState1C){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_pack_addAllFolderChipsToPack_result_t4_transitionToTextState1C;
/* register form: generated wrapper: pack_addAllFolderChipsToPack has no typed C interface yet */
static inline call_pack_addAllFolderChipsToPack_result_t4_transitionToTextState1C call_pack_addAllFolderChipsToPack_t4_transitionToTextState1C(void) {
    GUEST_CALL(pack_addAllFolderChipsToPack);
    return (call_pack_addAllFolderChipsToPack_result_t4_transitionToTextState1C){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: The pack call supplies all four flags and both results.
 * Only the path that skips it needs to replace them with the final comparison. */
static void t4_finishTextTransitionWithoutPack(u32 textFlags) {
    R0 = 0;
    R1 = textFlags;
    SET_FLAGS_CMP(0, 0);
}

void t4_enterTextState1C(u32 context, SubMenu *menu) {
    if (call_screenFade_80062C8_t4_transitionToTextState1C().r0 == 0x0C)
        menu = call_SetScreenFade_t4_transitionToTextState1C(8, 0x10).r5;

    /* Save the previous state and initialize the text state. */
    menu->Unk_16 = menu->JumpOffset02;
    menu->JumpOffset02 = 0x1C;
    menu->SubStateOffset = 0;
    menu->JumpOffset03 = 0;

    u32 textFlags = menu->MenuFlags;
    if (!(textFlags & 1)) {
        u32 ref = (u32)(uintptr_t)call_eStruct200BC30_getRef_t4_transitionToTextState1C();
        u32 script = LD8(ref + 0x0E) == 2 ? 0x30 : 0x40;
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_t4_transitionToTextState1C chat =
            call_chatbox_runScript_803FD9C_on_eTextScript201BA20_t4_transitionToTextState1C(script, context, (u32)(uintptr_t)menu);
        menu = G(SubMenu, chat.r5);
        textFlags = chat.r1;
    }

    /* Return folder chips to the pack when leaving a nonzero state. */
    if (menu->Unk_16 != 0)
        call_pack_addAllFolderChipsToPack_t4_transitionToTextState1C();
    else
        t4_finishTextTransitionWithoutPack(textFlags);
}

Next t4_transitionToTextState1C(void) {
    t4_enterTextState1C(R4, G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── t4_restoreBgTilemapAfterBattle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bg_tile_id_blocks(Toolkit *toolkit);
/* generated wrapper: ZeroFillGFX30025c0 calls its typed function zero_fill_bg_tile_id_blocks directly (C values, no guest registers) */
static inline void call_ZeroFillGFX30025c0_t4_restoreBgTilemapAfterBattle(void) {
    zero_fill_bg_tile_id_blocks(G(Toolkit, A_eToolkit));
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_t4_restoreBgTilemapAfterBattle(void) {
    reset_entity_records();
}

typedef struct { u32 r3, r4, r6, r7; } call_CopyBackgroundTiles_result_t4_restoreBgTilemapAfterBattle;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_t4_restoreBgTilemapAfterBattle call_CopyBackgroundTiles_t4_restoreBgTilemapAfterBattle(u32 r0, u32 r1, u32 r2, u32 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_t4_restoreBgTilemapAfterBattle){ R3, R4, R6, R7 };
}

typedef struct { SubMenu *r5; u32 r7; } call_battle_spawnEStructGroupSlot0_812D52E_result;
/* register form: generated wrapper: battle_spawnEStructGroupSlot0_812D52E has no typed C interface yet */
static inline call_battle_spawnEStructGroupSlot0_812D52E_result call_battle_spawnEStructGroupSlot0_812D52E(u32 r4, SubMenu *r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnEStructGroupSlot0_812D52E);
    return (call_battle_spawnEStructGroupSlot0_812D52E_result){ G(SubMenu, R5), R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r7; } call_sub_812D5D0_result;
/* register form: generated wrapper: sub_812D5D0 has no typed C interface yet */
static inline call_sub_812D5D0_result call_sub_812D5D0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sub_812D5D0);
    return (call_sub_812D5D0_result){ R0, R1, R2, R3, R4, R5, R7 };
}

typedef struct { u32 r4, r5, r7; } call_sub_812D934_result;
/* register form: generated wrapper: sub_812D934 has no typed C interface yet */
static inline call_sub_812D934_result call_sub_812D934(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_812D934);
    return (call_sub_812D934_result){ R4, R5, R7 };
}

typedef struct { u32 r3, r4, r5, r7; } call_sub_812D954_result;
/* register form: generated wrapper: sub_812D954 has no typed C interface yet */
static inline call_sub_812D954_result call_sub_812D954(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_812D954);
    return (call_sub_812D954_result){ R3, R4, R5, R7 };
}

void spawn_estruct_group_slot3(u32 leader);
/* generated wrapper: battle_spawnEStructGroupSlot3_812D54C calls its typed function spawn_estruct_group_slot3 directly (C values, no guest registers) */
static inline void call_battle_spawnEStructGroupSlot3_812D54C(u32 leader) {
    spawn_estruct_group_slot3(leader);
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_battle_spawnEStructsFromTablePair_result;
/* register form: generated wrapper: battle_spawnEStructsFromTablePair has no typed C interface yet */
static inline call_battle_spawnEStructsFromTablePair_result call_battle_spawnEStructsFromTablePair(void) {
    GUEST_CALL(battle_spawnEStructsFromTablePair);
    return (call_battle_spawnEStructsFromTablePair_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Registers the original saves with push {r4-r7,lr} and restores with pop. */
typedef struct {
    u32 r4, r5, r6, r7;
} RestoredRegs;

/* Rebuilds the battle background tilemap and spawns the post-battle effect groups.
 * The original copies its r5 argument into r7 (mov r7, r5) and uses that value as
 * the effect group base for both spawn calls. The entry values of r4-r7 are
 * restored by the pop, so they are passed in and returned unchanged. */
static RestoredRegs restore_bg_tilemap_after_battle(u32 entry_r4, SubMenu *entry_r5,
                                                    u32 entry_r6, u32 entry_r7) {
    SubMenu *group_base = entry_r5;

    call_ZeroFillGFX30025c0_t4_restoreBgTilemapAfterBattle();
    call_battle_resetEStructRecords_8046664_t4_restoreBgTilemapAfterBattle();

    /* Fill a 30x20 background tile block from the table at dword_201E420. */
    call_CopyBackgroundTiles_result_t4_restoreBgTilemapAfterBattle tiles =
        call_CopyBackgroundTiles_t4_restoreBgTilemapAfterBattle(0, 0, 1, dword_201E420, 0x1E, 0x14);

    /* Spawn the first effect group at group_base. The original passes the same
     * value in r5 and r7. */
    call_battle_spawnEStructGroupSlot0_812D52E_result group0 =
        call_battle_spawnEStructGroupSlot0_812D52E(tiles.r4, group_base, tiles.r6, (u32)(uintptr_t)group_base);

    /* Read a halfword from the group record at offset 0x2A and use it as the first argument. */
    u16 record_field = group0.r5->ListRow;
    call_sub_812D5D0_result step1 = call_sub_812D5D0(record_field, 0, 0);

    /* The first argument of sub_812D934 is the r0 left by the previous call. */
    call_sub_812D934_result step2 = call_sub_812D934(step1.r0, 0);
    call_sub_812D954_result step3 = call_sub_812D954(0, step2.r5);

    call_battle_spawnEStructGroupSlot3_812D54C((u32)(uintptr_t)group_base);
    call_sub_812D5D0(0, 3, 0);
    call_battle_spawnEStructsFromTablePair();

    return (RestoredRegs){ entry_r4, (u32)(uintptr_t)entry_r5, entry_r6, entry_r7 };
}

Next t4_restoreBgTilemapAfterBattle(void) {
    RestoredRegs saved = restore_bg_tilemap_after_battle(R4, G(SubMenu, R5), R6, R7);
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEStructsFromTablePair ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnEStructsFromTablePair;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnEStructsFromTablePair call_battle_spawnEStructRecordsFromTable_80465A0_battle_spawnEStructsFromTablePair(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_battle_spawnEStructsFromTablePair){ R0, R1, R2, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Table-driven spawn of E-structs. This is the body shared by both entry points:
 * it passes a record table to the game's spawner and returns the spawner's r0.
 * The spawner's flags and r1/r2 are left in place by the call. */
static u32 spawn_estructs_from_table(u32 table_addr) {
    return call_battle_spawnEStructRecordsFromTable_80465A0_battle_spawnEStructsFromTablePair(table_addr).r0;
}

/* Main entry (battle_spawnEStructsFromTablePair): spawns from spawn table A,
 * then returns to the caller through lr. */
Next battle_spawnEStructsFromTablePair(void) {
    R0 = spawn_estructs_from_table(A_battleEStructSpawnTableA_812C278);
    RETURN_TO_CALLER();
}

/* Second entry (loc_812D922): spawns from record table B and returns through lr.
 * The original pushes lr at this label and pops it at the end, which leaves the
 * stack unchanged and returns to the same lr, so this is a plain return. */
Next loc_812D922(void) {
    R0 = spawn_estructs_from_table(A_battleEStructRecordTableB_812C280);
    RETURN_TO_CALLER();
}

/* ── sub_812D934 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r7; } call_chatbox_expandStringById_result;
/* register form: generated wrapper: chatbox_expandStringById has no typed C interface yet */
static inline call_chatbox_expandStringById_result call_chatbox_expandStringById(u32 r2, u32 r3, u32 r4) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(chatbox_expandStringById);
    return (call_chatbox_expandStringById_result){ R0, R5, R7 };
}

/* Table of string-pointer entries at A_off_812D94C, indexed by word.
 * Entry i points at a chatbox string. */

/* Result of expanding a string: r0 and r5/r7 from the callee, plus r4,
 * which the original restores from its entry value. */
typedef struct {
    u32 r0;
    u32 r4;
    u32 r5;
    u32 r7;
} ExpandStringResult;

/* Look up the string pointer for table_index, then expand it with
 * print parameter 0xA. string_arg is passed to the callee as r4.
 * saved_r4 is the caller's r4 on entry, which the original restores. */
static ExpandStringResult expand_table_string(u32 string_arg, u32 table_index, u32 saved_r4) {
    u32 string_ptr = off_812D94C[table_index];
    call_chatbox_expandStringById_result res =
        call_chatbox_expandStringById(string_ptr, 0xA, string_arg);

    ExpandStringResult out;
    out.r0 = res.r0;
    out.r4 = saved_r4;
    out.r5 = res.r5;
    out.r7 = res.r7;
    return out;
}

/* sub_812D934(r0 = string_arg, r1 = table_index) -> r0 r4 r5 r7 */
Next sub_812D934(void) {
    ExpandStringResult res = expand_table_string(R0, R1, R4);
    R0 = res.r0;
    R4 = res.r4;
    R5 = res.r5;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── sub_812D954 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; } call_call_sub_3005EBA_result;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result call_call_sub_3005EBA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result){ R6, R7 };
}

typedef struct { u32 r2, r3; } call_CopyBackgroundTiles_result_sub_812D954;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_812D954 call_CopyBackgroundTiles_sub_812D954(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_812D954){ R2, R3 };
}

enum {
    STRIP_TILE_BLOCK = 2,   /* which 32x32 tile block the strip lives in */
    STRIP_WIDTH      = 8,   /* in tiles */
    STRIP_HEIGHT     = 2,
    STRIP_SLIDE_BASE = 8    /* a shifted strip is drawn at home + 8 - slide */
};

/* Redraw one of the 8x2 background tile strips: clear its home rectangle,
 * then copy its tile map. Strips other than the first are copied shifted
 * horizontally by the slide value at state + 0x30. */
static void draw_tile_strip(u32 strip, SubMenu *state) {
    u32 offset = strip * 4;
    u32 tile_ids = off_812D9D4[offset / sizeof(*off_812D9D4)];
    u32 home_x = byte_812D9E0[offset / sizeof(*byte_812D9E0)];
    u32 draw_x = home_x;
    u32 y;

    if (offset != 0)
        draw_x = home_x + (STRIP_SLIDE_BASE - (u32)state->PageScroll);

    y = byte_812D9E0[offset / sizeof(*byte_812D9E0) + 2];

    /* fill the home rectangle with tile 0 */
    call_call_sub_3005EBA(home_x, y, STRIP_TILE_BLOCK, 0,
                          STRIP_WIDTH, STRIP_HEIGHT);

    /* copy the strip's tiles at the (possibly slid) position */
    call_CopyBackgroundTiles_sub_812D954(draw_x, y, STRIP_TILE_BLOCK, tile_ids,
                             STRIP_WIDTH, STRIP_HEIGHT);
}

/* sub_812D954(r0 = strip index, r5 = state); r3 is left as CopyBackgroundTiles leaves it */
Next sub_812D954(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_tile_strip(R0, G(SubMenu, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_scrollChipPackScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool c, v; } call_call_sub_3005EBA_result_battle_scrollChipPackScreen;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result_battle_scrollChipPackScreen call_call_sub_3005EBA_battle_scrollChipPackScreen(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result_battle_scrollChipPackScreen){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Update the selected 8-by-2 region of the chip pack screen. */
static void scroll_chip_pack_screen(u32 region) {
    u32 offset = region * 4;
    u32 x = byte_812D9E0[offset / sizeof(*byte_812D9E0)];
    u32 y = byte_812D9E0[offset / sizeof(*byte_812D9E0) + 2];

    /* The original computes a scroll adjustment but uses the base coordinates. */
    call_call_sub_3005EBA_battle_scrollChipPackScreen(x, y, 2, 0, 8, 2);
}

Next battle_scrollChipPackScreen(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    scroll_chip_pack_screen(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── submenu_submitCursorOam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: submenu_getWork has no typed C interface yet */
static inline Rec_unk_2037780 *call_submenu_getWork_submenu_submitCursorOam(void) {
    GUEST_CALL(submenu_getWork);
    return G(Rec_unk_2037780, R0);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_submitOamFromStruct_result;
/* register form: generated wrapper: object_submitOamFromStruct has no typed C interface yet */
static inline call_object_submitOamFromStruct_result call_object_submitOamFromStruct(u32 r0, u32 r1, u32 r2, u32 r3, Rec_unk_2037780 *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_submitOamFromStruct);
    return (call_object_submitOamFromStruct_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* submenu_submitCursorOam: 0812D9F0-0812DA08 THUMB
 * Submits the submenu cursor's OAM entry. The struct submission takes the
 * value returned by submenu_getWork as its r5 argument. The original pushes
 * and pops r5, so the adapter restores the caller's r5 before returning. */
#define CURSOR_OAM_ARG0 0x92
#define CURSOR_OAM_ARG1 0x1C
#define CURSOR_OAM_ARG2 0x28
#define CURSOR_OAM_ARG3 0x2E

void submit_cursor_oam(void) {
    Rec_unk_2037780 *work = call_submenu_getWork_submenu_submitCursorOam();
    call_object_submitOamFromStruct(CURSOR_OAM_ARG0, CURSOR_OAM_ARG1,
                                    CURSOR_OAM_ARG2, CURSOR_OAM_ARG3, work);
}

Next submenu_submitCursorOam(void) {
    u32 caller_r5 = R5;
    submit_cursor_oam();
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── object_submitOamFromStruct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_computeAndQueueOamEntry_811FA98_result;
/* register form: generated wrapper: object_computeAndQueueOamEntry_811FA98 has no typed C interface yet */
static inline call_object_computeAndQueueOamEntry_811FA98_result call_object_computeAndQueueOamEntry_811FA98(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_computeAndQueueOamEntry_811FA98);
    return (call_object_computeAndQueueOamEntry_811FA98_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_submitOamFromStruct: 0812DA08-0812DA3C THUMB.
 * Packs the OAM attribute word from r0 (high half) and r1 (low half), reads two
 * halfword attributes from the struct at r5 + r2 and r5 + r3, then queues the entry
 * through object_computeAndQueueOamEntry_811FA98. The original pushes and pops
 * r4, r6 and r7, so the adapter restores them after the call. */

typedef struct {
    u32 attr01;   /* packed attr0/attr1 word, first argument of the compute call */
    u32 attr2;    /* halfword at [struct_base + offset2] */
    u32 attr3;    /* halfword at [struct_base + offset3] */
} oam_submit_args;

/* Reads the struct fields and builds the call arguments. */
static oam_submit_args read_oam_submit_args(u32 hi_bits, u32 lo_bits, u32 offset2,
                                            u32 offset3, Rec_unk_2037780 *struct_base) {
    oam_submit_args args;
    args.attr01 = (hi_bits << 16) | lo_bits;
    args.attr2 = LD16((u32)(uintptr_t)struct_base + offset2);
    args.attr3 = LD16((u32)(uintptr_t)struct_base + offset3);
    return args;
}

/* sub_812DA08(r0 = hi_bits, r1 = lo_bits, r2 = offset2, r3 = offset3, r5 = struct_base).
 * The compute call is the last flag-setting instruction, so its flags and r0-r3 are
 * left in place for the caller. r4, r6 and r7 are restored to their entry values. */
Next object_submitOamFromStruct(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    oam_submit_args args = read_oam_submit_args(R0, R1, R2, R3, G(Rec_unk_2037780, R5));
    call_object_computeAndQueueOamEntry_811FA98(args.attr01, 0x20002, args.attr2, args.attr3,
                                                7, 0xC24C, 0x64);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── submenu_drawScreenElementIfUnused ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_getStructFrom2008450_result_submenu_drawScreenElementIfUnused;
/* register form: generated wrapper: getStructFrom2008450 has no typed C interface yet */
static inline call_getStructFrom2008450_result_submenu_drawScreenElementIfUnused call_getStructFrom2008450_submenu_drawScreenElementIfUnused(u32 r0) {
    R0 = r0;
    GUEST_CALL(getStructFrom2008450);
    return (call_getStructFrom2008450_result_submenu_drawScreenElementIfUnused){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_submenu_drawScreenElement_result;
/* register form: generated wrapper: submenu_drawScreenElement has no typed C interface yet */
static inline call_submenu_drawScreenElement_result call_submenu_drawScreenElement(void) {
    GUEST_CALL(submenu_drawScreenElement);
    return (call_submenu_drawScreenElement_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

static void draw_screen_element_if_unused(void) {
    /* Draw the submenu element only when slot 6 is unused. */
    if (call_getStructFrom2008450_submenu_drawScreenElementIfUnused(6).z)
        call_submenu_drawScreenElement();
}

Next submenu_drawScreenElementIfUnused(void) {
    draw_screen_element_if_unused();
    RETURN_TO_CALLER();
}

/* ── npc_runDialog41 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; Rec_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_r5 *r5; u32 r6, r7; bool c, v; } call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result;
/* register form: generated wrapper: chatbox_runScript_803FD9C_on_eTextScript201BA20 has no typed C interface yet */
static inline call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result call_chatbox_runScript_803FD9C_on_eTextScript201BA20(u32 r0, u32 r4, u32 r5) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_runScript_803FD9C_on_eTextScript201BA20);
    return (call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result){ R1, R2, R3, R4, G(Rec_chatbox_runScript_803FD9C_on_eTextScript201BA20_result_r5, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

static u32 run_npc_dialog_41(u8 dialogParam, u32 context, u32 npc) {
    ST8(npc + 0x1F, dialogParam);
    ST8(npc + 2, 0x30);

    call_chatbox_runScript_803FD9C_on_eTextScript201BA20_result script =
        call_chatbox_runScript_803FD9C_on_eTextScript201BA20(0x41, context, npc);

    /* Start the NPC's dialog timer. */
    script.r5->unk_28 = 0xF0;
    return 0xF0;
}

Next npc_runDialog41(void) {
    R0 = run_npc_dialog_41((u8)R0, R4, R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_finishCommScreenStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_screenFade_80062C8_result_rfu_finishCommScreenStep;
/* register form: generated wrapper: screenFade_80062C8 has no typed C interface yet */
static inline call_screenFade_80062C8_result_rfu_finishCommScreenStep call_screenFade_80062C8_rfu_finishCommScreenStep(void) {
    GUEST_CALL(screenFade_80062C8);
    return (call_screenFade_80062C8_result_rfu_finishCommScreenStep){ R0 };
}

typedef struct { u32 r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result call_eStruct200BC30_getJumpOffset00(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result){ R0 };
}

typedef struct { u32 r3, r4, r5; } call_link_resetHardwareAndClearLinkBuffers_81440D8_result;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result call_link_resetHardwareAndClearLinkBuffers_81440D8(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result){ R3, R4, R5 };
}

/* register form: generated wrapper: battle_initWaitTimer has no typed C interface yet */
static inline void call_battle_initWaitTimer(u32 r7) {
    R7 = r7;
    GUEST_CALL(battle_initWaitTimer);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_pack_addAllFolderChipsToPack_result;
/* register form: generated wrapper: pack_addAllFolderChipsToPack has no typed C interface yet */
static inline call_pack_addAllFolderChipsToPack_result call_pack_addAllFolderChipsToPack(void) {
    GUEST_CALL(pack_addAllFolderChipsToPack);
    return (call_pack_addAllFolderChipsToPack_result){ R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void finish_comm_screen_step(Rec_finish_comm_screen_step_commScreen *commScreen, u32 battle) {
    if (call_screenFade_80062C8_rfu_finishCommScreenStep().r0 == 0xC)
        call_SetScreenFade(8, 0x10);

    if (call_eStruct200BC30_getJumpOffset00().r0 == 0)
        call_link_resetHardwareAndClearLinkBuffers_81440D8();
    else
        call_battle_initWaitTimer(battle);

    /* Advance the communication screen and clear its step state. */
    commScreen->unk_02 = 0x1C;
    commScreen->unk_0C = 0;
    commScreen->unk_03 = 0;

    call_pack_addAllFolderChipsToPack();
}

Next rfu_finishCommScreenStep(void) {
    u32 savedR0 = R0;
    finish_comm_screen_step(G(Rec_finish_comm_screen_step_commScreen, R5), R7);
    R0 = savedR0;
    RETURN_TO_CALLER();
}
