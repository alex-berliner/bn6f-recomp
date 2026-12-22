/*
 * dat27.c: readable functions of bn6f dat27.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_80950B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 entry_address, lookup_scratch_a, lookup_scratch_b; } call_getIndexed20ByteTableEntry_80355DE_result;
/* register form: generated wrapper: getIndexed20ByteTableEntry_80355DE has no typed C interface yet */
static inline call_getIndexed20ByteTableEntry_80355DE_result call_getIndexed20ByteTableEntry_80355DE(u32 r0) {
    R0 = r0;
    GUEST_CALL(getIndexed20ByteTableEntry_80355DE);
    return (call_getIndexed20ByteTableEntry_80355DE_result){ R0, R1, R2 };
}

enum {
    DEFAULT_SCRIPT_TABLE_INDEX = 0x19    /* which 20-byte table entry this cutscene uses */
};

/* Point the cutscene's default script table at its entry in the 20-byte-entry table.
 * The object is taken to be the cutscene state: inferred from the routine's
 * cutscene role and the field at this position, not confirmed by the symbols. */
static void load_default_script_table(CutsceneState *cutscene) {
    call_getIndexed20ByteTableEntry_80355DE_result entry =
        call_getIndexed20ByteTableEntry_80355DE(DEFAULT_SCRIPT_TABLE_INDEX);

    cutscene->DefaultScriptTable = entry.entry_address;
}

/* sub_80950B8(r5 = cutscene state) -> flags of 0 (Z set), r1/r2 from the table lookup */
Next sub_80950B8(void) {
    load_default_script_table(G(CutsceneState, R5));
    SET_FLAGS_NZ(0);    /* the original ends with `mov r0, #0` */
    RETURN_TO_CALLER();
}

/* ── sub_80950C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_copyOamEntry_80AA004_result_sub_80950C8;
/* register form: generated wrapper: copyOamEntry_80AA004 has no typed C interface yet */
static inline call_copyOamEntry_80AA004_result_sub_80950C8 call_copyOamEntry_80AA004_sub_80950C8(u32 r0) {
    R0 = r0;
    GUEST_CALL(copyOamEntry_80AA004);
    return (call_copyOamEntry_80AA004_result_sub_80950C8){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Copies OAM entry 2 via copyOamEntry_80AA004 (the original passes r0 = 2).
 * The original's trailing "mov r0, #0" makes the result 0. The callee's C and V
 * flags are left as it set them. */
static u32 copy_oam_entry_mode2(void) {
    call_copyOamEntry_80AA004_sub_80950C8(2);
    return 0;
}

/* sub_80950C8(lr) -> r0 = 0; flags nz from r0; r1..r7, c, v as copyOamEntry_80AA004 left them */
Next sub_80950C8(void) {
    R0 = copy_oam_entry_mode2();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── copyOamEntryToHeader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_copyOamEntry_80AA004_result;
/* register form: generated wrapper: copyOamEntry_80AA004 has no typed C interface yet */
static inline call_copyOamEntry_80AA004_result call_copyOamEntry_80AA004(u32 r0) {
    R0 = r0;
    GUEST_CALL(copyOamEntry_80AA004);
    return (call_copyOamEntry_80AA004_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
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
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_copyOamEntry_80AA004_result_copy_setHeaderTemplateRow1;
/* register form: generated wrapper: copyOamEntry_80AA004 has no typed C interface yet */
static inline call_copyOamEntry_80AA004_result_copy_setHeaderTemplateRow1 call_copyOamEntry_80AA004_copy_setHeaderTemplateRow1(u32 r0) {
    R0 = r0;
    GUEST_CALL(copyOamEntry_80AA004);
    return (call_copyOamEntry_80AA004_result_copy_setHeaderTemplateRow1){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 EntryPtr, Aux1, Aux2; } call_getIndexed20ByteTableEntry_80355DE_result_sub_80958BC;
/* register form: generated wrapper: getIndexed20ByteTableEntry_80355DE has no typed C interface yet */
static inline call_getIndexed20ByteTableEntry_80355DE_result_sub_80958BC call_getIndexed20ByteTableEntry_80355DE_sub_80958BC(u32 r0) {
    R0 = r0;
    GUEST_CALL(getIndexed20ByteTableEntry_80355DE);
    return (call_getIndexed20ByteTableEntry_80355DE_result_sub_80958BC){ R0, R1, R2 };
}

#define TABLE_ENTRY_INDEX 0x1B

/* Look up entry 0x1B of the 20-byte-entry table and store its entry pointer in the cutscene state. */
static void load_table_entry_1b(CutsceneState *cutscene) {
    call_getIndexed20ByteTableEntry_80355DE_result_sub_80958BC entry =
        call_getIndexed20ByteTableEntry_80355DE_sub_80958BC(TABLE_ENTRY_INDEX);

    cutscene->DefaultScriptTable = entry.EntryPtr;
}

/* sub_80958BC(cutscene state = R5) -> R1, R2 as left by the table lookup; Z set */
Next sub_80958BC(void) {
    load_table_entry_1b(G(CutsceneState, R5));
    SET_FLAGS_NZ(0);    /* the original ends with `mov r0, #0` */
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_getIndexed20ByteTableEntry_80355DE_result_sub_8095C58;
/* register form: generated wrapper: getIndexed20ByteTableEntry_80355DE has no typed C interface yet */
static inline call_getIndexed20ByteTableEntry_80355DE_result_sub_8095C58 call_getIndexed20ByteTableEntry_80355DE_sub_8095C58(u32 r0) {
    R0 = r0;
    GUEST_CALL(getIndexed20ByteTableEntry_80355DE);
    return (call_getIndexed20ByteTableEntry_80355DE_result_sub_8095C58){ R0, R1, R2 };
}

/* Index of the 20-byte table entry this object uses. */
#define OBJECT_TABLE_ENTRY_INDEX 0x1C
/* Object field (relative to r5) that receives the entry lookup result. */
#define OBJECT_TABLE_ENTRY_OFFSET_sub_8095C58 0x34

/* Look up table entry 0x1C and store the result in the object.
 * Returns 0, whose N/Z flags the callers test. r1 and r2 are left as the lookup set them. */
static u32 set_object_table_entry(CutsceneState *object) {
    object->DefaultScriptTable = call_getIndexed20ByteTableEntry_80355DE_sub_8095C58(OBJECT_TABLE_ENTRY_INDEX).r0;
    return 0;
}

/* sub_8095C58(r5 = object) -> flags N/Z; r1, r2 from the table lookup */
Next sub_8095C58(void) {
    u32 result = set_object_table_entry(G(CutsceneState, R5));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── sub_80963C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool c, v; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_notZero_eByte200AD04_result;
/* register form: generated wrapper: notZero_eByte200AD04 has no typed C interface yet */
static inline call_notZero_eByte200AD04_result call_notZero_eByte200AD04(void) {
    GUEST_CALL(notZero_eByte200AD04);
    return (call_notZero_eByte200AD04_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sets event flag (1, 0xE3). If the byte at eByte200AD04 is nonzero, also sets
 * event flag (0, 0x7A) and clears event flag (0, 0x7B).
 * Always returns 0. r1 and r3 are left as the last callee set them. */
static u32 update_event_flags_for_byte200AD04(void) {
    call_SetEventFlagFromImmediate(1, 0xE3);

    if (!call_notZero_eByte200AD04().z) {
        call_SetEventFlagFromImmediate(0, 0x7A);
        call_ClearEventFlagFromImmediate(0, EVENT_FLAG_PRESS_START_BLINK);
    }

    return 0;
}

/* sub_80963C4() -> Z set (r0 = 0); r1, r3 left over from the callees */
Next sub_80963C4(void) {
    R0 = update_event_flags_for_byte200AD04();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_loadObjectTableEntry1D_80968B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_getIndexed20ByteTableEntry_80355DE_result_sub_80968B0;
/* register form: generated wrapper: getIndexed20ByteTableEntry_80355DE has no typed C interface yet */
static inline call_getIndexed20ByteTableEntry_80355DE_result_sub_80968B0 call_getIndexed20ByteTableEntry_80355DE_sub_80968B0(u32 r0) {
    R0 = r0;
    GUEST_CALL(getIndexed20ByteTableEntry_80355DE);
    return (call_getIndexed20ByteTableEntry_80355DE_result_sub_80968B0){ R0, R1, R2 };
}

/* Offset in the r5 work structure that receives the table entry */
#define WORK_TABLE_ENTRY_OFFSET 0x34
/* Which 20-byte table entry this routine selects */
#define TABLE_ENTRY_INDEX_sub_80968B0 0x1D

/* Look up entry 0x1D of the 20-byte-entry table and store the result in the work
 * structure. Always returns 0. */
static u32 load_table_entry_1d(CutsceneState *work) {
    u32 entry = call_getIndexed20ByteTableEntry_80355DE_sub_80968B0(TABLE_ENTRY_INDEX_sub_80968B0).r0;

    work->DefaultScriptTable = entry;
    return 0;
}

/* cutscene_loadObjectTableEntry1D_80968B0(r5 = work structure) -> Z set; r1, r2 as left by the table lookup */
Next cutscene_loadObjectTableEntry1D_80968B0(void) {
    R0 = load_table_entry_1d(G(CutsceneState, R5));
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

/* Sets byte 4 of the caller's work area to 1 if all key title-screen icons are
 * earned, else 0. Returns the earned key-icon bits. */
static u32 check_all_key_icons_earned(CutsceneState *work) {
    u32 key_icons = call_GetTitleScreenIconCount() & KEY_ICONS_MASK;
    bool all_earned = key_icons == KEY_ICONS_MASK;

    work->CutsceneParam32 = all_earned;
    return key_icons;
}

/* get_areAllKeyIconsEarned(r5 = work area) -> r1 = earned key-icon bits, r0 = 0, Z set */
Next get_areAllKeyIconsEarned(void) {
    R1 = check_all_key_icons_earned(G(CutsceneState, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_resetGameStateForScene_8097580 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value1, value2, value3, value4, value5, value7, value8, value9, value10, value11, value12; } call_clear_gameStateForNewScene_result;
/* register form: generated wrapper: clear_gameStateForNewScene has no typed C interface yet */
static inline call_clear_gameStateForNewScene_result call_clear_gameStateForNewScene(u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(clear_gameStateForNewScene);
    return (call_clear_gameStateForNewScene_result){ R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

/* Reset the game state ahead of a new scene. Always returns 0 (so Z is set for the caller).
 * The five scene arguments are forwarded unchanged; their meaning is not recorded yet. */
static u32 clear_state_for_new_scene(u32 scene_arg0, u32 scene_arg1, u32 scene_arg2, u32 scene_arg3, u32 scene_arg4, u32 scene_arg5) {
    call_clear_gameStateForNewScene(scene_arg0, scene_arg1, scene_arg2, scene_arg3, scene_arg4, scene_arg5);
    return 0;
}

/* cutscene_resetGameStateForScene_8097580: passes its six scene arguments on to the clear routine -> r0 = 0, flags from it */
Next cutscene_resetGameStateForScene_8097580(void) {
    R0 = clear_state_for_new_scene(R4, R6, R7, R9, R11, R12);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8097654 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 out1, out2, out3, out4, out5, out7, out8, out9, out10, out11, out12; } call_init_resetGameState_result;
/* register form: generated wrapper: init_resetGameState has no typed C interface yet */
static inline call_init_resetGameState_result call_init_resetGameState(u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(init_resetGameState);
    return (call_init_resetGameState_result){ R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

/* Reset the game state, then report 0 (the caller sees the Z flag set).
 * The six inputs are passed through to init_resetGameState unchanged;
 * their game meaning is not yet known. */
static u32 reset_game_state_and_return_zero(u32 init_arg_a, u32 init_arg_b, u32 init_arg_c, u32 init_arg_d, u32 init_arg_e, u32 init_arg_f) {
    /* The reset leaves its own results in the output registers. */
    call_init_resetGameState(init_arg_a, init_arg_b, init_arg_c, init_arg_d, init_arg_e, init_arg_f);
    return 0;
}

/* sub_8097654(r4, r6, r7, r9, r11, r12 passed on to init_resetGameState) -> Z set */
Next sub_8097654(void) {
    u32 result = reset_game_state_and_return_zero(R4, R6, R7, R9, R11, R12);
    R0 = result;
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── sub_8097660 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r12; } call_sound_80006A2_result;
/* register form: generated wrapper: sound_80006A2 has no typed C interface yet */
static inline call_sound_80006A2_result call_sound_80006A2(u32 r0, u32 r1, u32 r2, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R12 = r12;
    GUEST_CALL(sound_80006A2);
    return (call_sound_80006A2_result){ R4, R5, R6, R7, R8, R9, R10, R12 };
}

typedef struct { u32 r4, r5, r6, r10; } call_sound_800065A_result;
/* register form: generated wrapper: sound_800065A has no typed C interface yet */
static inline call_sound_800065A_result call_sound_800065A(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sound_800065A);
    return (call_sound_800065A_result){ R4, R5, R6, R10 };
}

typedef struct { u32 r3, r10; bool c, v; } call_sound_dispatchSmashHandler_8000672_result;
/* register form: generated wrapper: sound_dispatchSmashHandler_8000672 has no typed C interface yet */
static inline call_sound_dispatchSmashHandler_8000672_result call_sound_dispatchSmashHandler_8000672(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sound_dispatchSmashHandler_8000672);
    return (call_sound_dispatchSmashHandler_8000672_result){ R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sound setup for the smash handler. Configures sound through three calls; the
 * original passes r12 through to the first one and returns 0 in r0. */
static u32 smash_sound_setup(u32 caller_r12) {
    call_sound_80006A2(0xE, 8, 0x1F, caller_r12);

    /* r2 = -(0xFF + 1) = -0x100. The second call leaves r2 unchanged, so the
     * third call receives the same value. */
    u32 neg_0x100 = 0u - 0x100u;
    call_sound_800065A(0x1F, 0xFFFF, neg_0x100);
    call_sound_dispatchSmashHandler_8000672(0x1F, 0xD0, neg_0x100);

    return 0;
}

/* sub_8097660(r12 = caller value) -> r0 = 0. Z is set from the zero result; C and V
 * are left as the last callee set them, since SET_FLAGS_NZ does not touch them. */
Next sub_8097660(void) {
    R0 = smash_sound_setup(R12);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8098024 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0, R3 };
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlag_result;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result call_SetEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* First of the per-navi event flags, one for each navi after navi 0 (MegaMan). */
#define EVENT_FLAG_PET_NAVI_BASE 0x3b8

/* If a navi other than MegaMan is in the PET, set that navi's event flag. */
static void set_current_pet_navi_flag(void) {
    u32 navi = call_GetCurPETNavi().r0;

    if (navi != 0)
        call_SetEventFlag(EVENT_FLAG_PET_NAVI_BASE + (navi - 1));
}

/* sub_8098024() -> nz (always "zero"); r1/r3 are left as the callees set them */
Next sub_8098024(void) {
    set_current_pet_navi_flag();
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_runObjectTextScript_8098370 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_chatbox_runScript_result;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the text script in the eTextScript2033404 archive whose index is stored
 * at offset 4 of the object. Returns 0, which callers see as the Z flag set. */
static u32 run_object_text_script(CutsceneState *object) {
    u32 scriptIndex = object->CutsceneParam32;

    call_chatbox_runScript(A_eTextScript2033404, scriptIndex);
    return 0;
}

/* cutscene_runObjectTextScript_8098370(r5 = object) -> flags nz; r1-r3 are left as chatbox_runScript set them */
Next cutscene_runObjectTextScript_8098370(void) {
    u32 result = run_object_text_script(G(CutsceneState, R5));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── ow_faceObjectTowardPlayerIfUnset_8098440 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ow_player_facing_direction(u32 toolkit);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

#define OW_OBJECT_FACING_DIR   6      /* byte at [r5, #6]: facing direction, 0xFF = unset */
#define FACING_DIR_UNSET       0xFF

/* If this overworld object has no facing direction yet, make it face the
 * player: take the player's facing direction, turn it half a turn
 * (+4 of 8 directions) and store it.
 * Returns the value r1 holds afterwards: 7 (the direction mask) if the
 * direction was set, otherwise r1 unchanged. */
static u32 face_toward_player_if_unset(CutsceneState *object, u32 r1_in) {
    if (object->Unk_06 != FACING_DIR_UNSET)
        return r1_in;

    u32 player_dir = call_GetOWPlayerFacingDirection();
    u32 opposite_dir = (player_dir + 4) & 7;
    object->Unk_06 = opposite_dir;
    return 7;
}

/* ow_faceObjectTowardPlayerIfUnset_8098440(r5 = overworld object) -> r1, flags from r0 = 0 */
Next ow_faceObjectTowardPlayerIfUnset_8098440(void) {
    R1 = face_toward_player_if_unset(G(CutsceneState, R5), R1);
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_attachObjectRecordTableEntry_80988CC ── */
/* Fields of the object in r5 that this function touches */
#define OBJECT_RECORD_INDEX 0x04    /* u8: which table record the object uses */
#define OBJECT_RECORD_BYTE  0x05    /* u8: copy of the record's byte at +0x10 */
#define OBJECT_RECORD_PTR   0x34    /* u32: address of the record */

/* Layout of the records in overworldObjectRecordTable_80984C8 */
#define RECORD_SIZE         0x14
#define RECORD_COPIED_BYTE  0x10

typedef struct {
    u32 copied_byte;    /* left in r1 */
    u32 record_offset;  /* left in r2 */
} RecordSetup;

/* Point the object at its table record and cache the record's byte at +0x10. */
static RecordSetup attach_object_record(CutsceneState *object) {
    RecordSetup setup;
    u32 index = object->CutsceneParam32;
    const u8 *record;

    setup.record_offset = index * RECORD_SIZE;
    record = &overworldObjectRecordTable_80984C8[setup.record_offset];
    object->DefaultScriptTable = (u32)(uintptr_t)record;

    setup.copied_byte = record[16];
    object->Unk_05 = setup.copied_byte;
    return setup;
}

/* ow_attachObjectRecordTableEntry_80988CC(r5 = object) -> r1, r2, flags of `mov r0, #0` */
Next ow_attachObjectRecordTableEntry_80988CC(void) {
    RecordSetup setup = attach_object_record(G(CutsceneState, R5));
    R1 = setup.copied_byte;
    R2 = setup.record_offset;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutsceneScript_copyLinkedStateToObject_8098950 ── */
/* Copy byte 9 of the struct the toolkit holds at offset 0x3C into byte 4 of the
 * object at r5. Returns that struct pointer; the original leaves it in r3. */
static u32 copy_toolkit_byte_to_object(CutsceneState *object, Toolkit *toolkit) {
    GameState *source = toolkit->GameStatePtr;
    object->CutsceneParam32 = source->JackOutLockState;
    return (u32)(uintptr_t)source;
}

/* cutsceneScript_copyLinkedStateToObject_8098950(r5 = object, r10 = toolkit) -> r3 = source struct; flags as after "mov r0, #0" */
Next cutsceneScript_copyLinkedStateToObject_8098950(void) {
    R3 = copy_toolkit_byte_to_object(G(CutsceneState, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_setPlayerPosAndFacing ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result;
/* register form: generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 has no typed C interface yet */
static inline call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188);
    return (call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result){ R7 };
}

typedef struct { u32 r3; } call_SetOWPlayerFacingDirection_result;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result call_SetOWPlayerFacingDirection(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result){ R3 };
}

/* Field of the toolkit pointing at the overworld state used here. */
#define TOOLKIT_OW_STATE_PTR 0x14

/* Fields of that state. */
#define OW_STATE_PENDING_FLAG  0x10  /* u8, cleared once the player is placed */
#define OW_STATE_SPAWN_NUMBER  0x11  /* u8, 1-based index into the spawn list */
#define OW_STATE_SPAWN_LIST    0x14  /* pointer to the spawn entries */

/* Layout of one spawn entry. */
#define SPAWN_ENTRY_SIZE   0x10
#define SPAWN_ENTRY_FACING 0x03
#define SPAWN_ENTRY_X      0x04
#define SPAWN_ENTRY_Y      0x08
#define SPAWN_ENTRY_Z      0x0C

/* Place the overworld player at the selected spawn entry and turn them to
 * face the direction that entry specifies. */
static void place_player_at_spawn(Toolkit *toolkit) {
    Warp2011bb0 *state = toolkit->Warp2011bb0_Ptr;

    state->WarpState = 0;

    u32 spawn_number = state->WarpIndex;
    u32 spawn_list = state->WarpDataPtr;
    u32 spawn = spawn_list + (spawn_number - 1) * SPAWN_ENTRY_SIZE;

    u32 x = LD32(spawn + SPAWN_ENTRY_X);
    u32 y = LD32(spawn + SPAWN_ENTRY_Y);
    u32 z = LD32(spawn + SPAWN_ENTRY_Z);
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(x, y, z);

    call_SetOWPlayerFacingDirection(LD8(spawn + SPAWN_ENTRY_FACING));
}

/* ow_setPlayerPosAndFacing(r10 = toolkit); returns with Z set */
Next ow_setPlayerPosAndFacing(void) {
    place_player_at_spawn(G(Toolkit, R10));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}
