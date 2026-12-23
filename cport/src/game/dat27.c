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
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

enum {
    DEFAULT_SCRIPT_TABLE_INDEX = 0x19    /* which 20-byte table entry this cutscene uses */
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

/* sub_80950B8(r5 = cutscene state) -> 0 with its flags (Z set), r1/r2 from the table lookup */
Next sub_80950B8(void) {
    Indexed20ByteEntry entry = load_default_script_table(G(CutsceneState, R5));
    R0 = 0;
    R1 = entry.table_base;
    R2 = entry.byte_offset;
    SET_FLAGS_NZ(0);    /* the original ends by returning 0 */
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
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

enum {
    DEFAULT_SCRIPT_TABLE_ENTRY = 0x1B   /* entry of the 20-byte-entry table used by cutscenes */
};

/* Look up the cutscene's entry of the 20-byte-entry table and store its address as the default script table. */
static Indexed20ByteEntry load_default_script_table_sub_80958BC(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(DEFAULT_SCRIPT_TABLE_ENTRY);

    cutscene->DefaultScriptTable = entry.entry_address;
    return entry;
}

/* sub_80958BC(r5 = cutscene state) -> r1, r2 as left by the table lookup; Z set */
Next sub_80958BC(void) {
    Indexed20ByteEntry entry = load_default_script_table_sub_80958BC(G(CutsceneState, R5));
    R1 = entry.table_base;
    R2 = entry.byte_offset;
    SET_FLAGS_NZ(0);    /* the original ends by zeroing its return value */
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
    u32 table_base;  /* left over from the table lookup */
    u32 byte_offset; /* left over from the table lookup */
} SetDefaultScriptTableResult;

/* Point the cutscene's default script table at entry 0x1C of the 20-byte-per-entry table.
 * Returns status 0, along with the table base and byte offset of the lookup. */
static SetDefaultScriptTableResult set_object_table_entry(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(DEFAULT_SCRIPT_TABLE_ENTRY_sub_8095C58);
    cutscene->DefaultScriptTable = entry.entry_address;
    return (SetDefaultScriptTableResult){ 0, entry.table_base, entry.byte_offset };
}

/* sub_8095C58(r5 = cutscene state) -> flags N/Z; r1, r2 from the table lookup */
Next sub_8095C58(void) {
    SetDefaultScriptTableResult result = set_object_table_entry(G(CutsceneState, R5));
    R0 = result.status;
    R1 = result.table_base;
    R2 = result.byte_offset;
    SET_FLAGS_NZ(result.status);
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
Indexed20ByteEntry get_indexed_20_byte_entry(u32 index);

/* Which 20-byte table entry this routine selects */
enum { DEFAULT_SCRIPT_TABLE_ENTRY_INDEX = 0x1D };

/* The function's status (always 0), plus the table base and byte offset of the lookup. */
typedef struct { u32 status; u32 table_base; u32 byte_offset; } LoadTableEntry1DResult;

/* Look up entry 0x1D of the 20-byte-entry table and store its address as the cutscene's
 * default script table. Always returns status 0. */
static LoadTableEntry1DResult load_table_entry_1d(CutsceneState *cutscene) {
    Indexed20ByteEntry entry = get_indexed_20_byte_entry(DEFAULT_SCRIPT_TABLE_ENTRY_INDEX);

    cutscene->DefaultScriptTable = entry.entry_address;
    return (LoadTableEntry1DResult){ 0, entry.table_base, entry.byte_offset };
}

/* cutscene_loadObjectTableEntry1D_80968B0(r5 = cutscene state) -> Z set; r1, r2 as left by the table lookup */
Next cutscene_loadObjectTableEntry1D_80968B0(void) {
    LoadTableEntry1DResult result = load_table_entry_1d(G(CutsceneState, R5));
    R0 = result.status;
    R1 = result.table_base;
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
void chatbox_runScript_impl(Toolkit *toolkit, u16 *archive, u32 script_idx);

/* Start the text script whose index is the object's cutscene parameter, from the
 * given text script archive. Returns 0, which callers see as the Z flag set. */
static u32 run_object_text_script(CutsceneState *object, u16 *archive) {
    u32 scriptIndex = object->CutsceneParam32;

    chatbox_runScript_impl(&eToolkit, archive, scriptIndex);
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
u32 get_ow_player_facing_direction(u32 toolkit);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

enum {
    FACING_DIR_UNSET = 0xFF,
    FACING_DIR_HALF_TURN = 4,
    FACING_DIR_MASK = 7
};

/* Face the player by reversing their direction if the object's facing is unset. */
static u32 face_toward_player_if_unset(CutsceneState *object, u32 previous_value) {
    if (object->Unk_06 != FACING_DIR_UNSET)
        return previous_value;

    u32 player_dir = call_GetOWPlayerFacingDirection();
    object->Unk_06 = (player_dir + FACING_DIR_HALF_TURN) & FACING_DIR_MASK;
    return FACING_DIR_MASK;
}

Next ow_faceObjectTowardPlayerIfUnset_8098440(void) {
    R1 = face_toward_player_if_unset(G(CutsceneState, R5), R1);
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_attachObjectRecordTableEntry_80988CC ── */
/* Layout of the records in overworldObjectRecordTable_80984C8 */
#define RECORD_SIZE         0x14
#define RECORD_COPIED_BYTE  0x10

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

/* ow_attachObjectRecordTableEntry_80988CC(r5 = object) -> r1, r2, flags of `mov r0, #0` */
Next ow_attachObjectRecordTableEntry_80988CC(void) {
    RecordSetup setup = attach_object_record(G(CutsceneState, R5));
    R1 = setup.copied_byte;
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
    Rec_place_player_at_spawn_spawn *spawn_list = G(Rec_place_player_at_spawn_spawn, state->WarpDataPtr);
    Rec_place_player_at_spawn_spawn *spawn = &spawn_list[spawn_number - 1];

    u32 x = spawn->unk_04;
    u32 y = spawn->unk_08;
    u32 z = spawn->unk_0C;
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(x, y, z);

    call_SetOWPlayerFacingDirection(spawn->unk_03);
}

/* ow_setPlayerPosAndFacing(r10 = toolkit); returns with Z set */
Next ow_setPlayerPosAndFacing(void) {
    place_player_at_spawn(G(Toolkit, R10));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}
