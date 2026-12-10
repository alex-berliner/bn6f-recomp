/*
 * dat27.c: readable functions of bn6f dat27.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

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

/* ── get_areAllKeyIconsEarned ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5; } call_GetTitleScreenIconCount_result;
/* register form: generated wrapper: GetTitleScreenIconCount has no typed C interface yet */
static inline call_GetTitleScreenIconCount_result call_GetTitleScreenIconCount(void) {
    GUEST_CALL(GetTitleScreenIconCount);
    return (call_GetTitleScreenIconCount_result){ R1, R2, R3, R4, R5 };
}

/* Icon bits that must all be present for every key icon to count as earned. */
#define KEY_ICONS_MASK 0xF6

/* Sets byte 4 of the caller's work area to 1 if all key title-screen icons are
 * earned, else 0. Returns the earned key-icon bits. */
static u32 check_all_key_icons_earned(u32 work) {
    u32 key_icons = call_GetTitleScreenIconCount().r1 & KEY_ICONS_MASK;
    bool all_earned = key_icons == KEY_ICONS_MASK;

    ST8(work + 4, all_earned);
    return key_icons;
}

/* get_areAllKeyIconsEarned(r5 = work area) -> r1 = earned key-icon bits, r0 = 0, Z set */
Next get_areAllKeyIconsEarned(void) {
    R1 = check_all_key_icons_earned(R5);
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
static u32 run_object_text_script(u32 object) {
    u32 scriptIndex = LD8(object + 4);

    call_chatbox_runScript(A_eTextScript2033404, scriptIndex);
    return 0;
}

/* cutscene_runObjectTextScript_8098370(r5 = object) -> flags nz; r1-r3 are left as chatbox_runScript set them */
Next cutscene_runObjectTextScript_8098370(void) {
    u32 result = run_object_text_script(R5);
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── ow_faceObjectTowardPlayerIfUnset_8098440 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ow_player_facing_direction(u32 toolkit);
/* register form: generated wrapper: GetOWPlayerFacingDirection runs its typed function get_ow_player_facing_direction directly (the adapter's statements, no GUEST_CALL) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    R0 = get_ow_player_facing_direction(R10);
    return R0;
}

#define OW_OBJECT_FACING_DIR   6      /* byte at [r5, #6]: facing direction, 0xFF = unset */
#define FACING_DIR_UNSET       0xFF

/* If this overworld object has no facing direction yet, make it face the
 * player: take the player's facing direction, turn it half a turn
 * (+4 of 8 directions) and store it.
 * Returns the value r1 holds afterwards: 7 (the direction mask) if the
 * direction was set, otherwise r1 unchanged. */
static u32 face_toward_player_if_unset(u32 object, u32 r1_in) {
    if (LD8(object + OW_OBJECT_FACING_DIR) != FACING_DIR_UNSET)
        return r1_in;

    u32 player_dir = call_GetOWPlayerFacingDirection();
    u32 opposite_dir = (player_dir + 4) & 7;
    ST8(object + OW_OBJECT_FACING_DIR, opposite_dir);
    return 7;
}

/* ow_faceObjectTowardPlayerIfUnset_8098440(r5 = overworld object) -> r1, flags from r0 = 0 */
Next ow_faceObjectTowardPlayerIfUnset_8098440(void) {
    R1 = face_toward_player_if_unset(R5, R1);
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── sub_80988CC ── */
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
static RecordSetup attach_object_record(u32 object) {
    RecordSetup setup;
    u32 index = LD8(object + OBJECT_RECORD_INDEX);
    u32 record;

    setup.record_offset = index * RECORD_SIZE;
    record = A_overworldObjectRecordTable_80984C8 + setup.record_offset;
    ST32(object + OBJECT_RECORD_PTR, record);

    setup.copied_byte = LD8(record + RECORD_COPIED_BYTE);
    ST8(object + OBJECT_RECORD_BYTE, setup.copied_byte);
    return setup;
}

/* sub_80988CC(r5 = object) -> r1, r2, flags of `mov r0, #0` */
Next sub_80988CC(void) {
    RecordSetup setup = attach_object_record(R5);
    R1 = setup.copied_byte;
    R2 = setup.record_offset;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── sub_8098950 ── */
/* Copy byte 9 of the struct the toolkit holds at offset 0x3C into byte 4 of the
 * object at r5. Returns that struct pointer; the original leaves it in r3. */
static u32 copy_toolkit_byte_to_object(u32 object, u32 toolkit) {
    u32 source = LD32(toolkit + 0x3C);
    ST8(object + 4, LD8(source + 9));
    return source;
}

/* sub_8098950(r5 = object, r10 = toolkit) -> r3 = source struct; flags as after "mov r0, #0" */
Next sub_8098950(void) {
    R3 = copy_toolkit_byte_to_object(R5, R10);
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
static void place_player_at_spawn(u32 toolkit) {
    u32 state = LD32(toolkit + TOOLKIT_OW_STATE_PTR);

    ST8(state + OW_STATE_PENDING_FLAG, 0);

    u32 spawn_number = LD8(state + OW_STATE_SPAWN_NUMBER);
    u32 spawn_list = LD32(state + OW_STATE_SPAWN_LIST);
    u32 spawn = spawn_list + (spawn_number - 1) * SPAWN_ENTRY_SIZE;

    u32 x = LD32(spawn + SPAWN_ENTRY_X);
    u32 y = LD32(spawn + SPAWN_ENTRY_Y);
    u32 z = LD32(spawn + SPAWN_ENTRY_Z);
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(x, y, z);

    call_SetOWPlayerFacingDirection(LD8(spawn + SPAWN_ENTRY_FACING));
}

/* ow_setPlayerPosAndFacing(r10 = toolkit); returns with Z set */
Next ow_setPlayerPosAndFacing(void) {
    place_player_at_spawn(R10);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}
