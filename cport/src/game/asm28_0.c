/*
 * asm28_0.c: readable functions of bn6f asm28_0.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── deliverCutsceneMail_8098BE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r6, r7; } call_addMail_802f238_result;
/* register form: generated wrapper: addMail_802f238 has no typed C interface yet */
static inline call_addMail_802f238_result call_addMail_802f238(u32 r0) {
    R0 = r0;
    GUEST_CALL(addMail_802f238);
    return (call_addMail_802f238_result){ R1, R2, R3, R4, R6, R7 };
}

/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline void call_ClearEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlag_result;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result call_SetEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CUTSCENE_MAIL_BASE  0x1CA0   /* first inbox mail slot for cutscene deliveries */
#define CUTSCENE_CLEAR_BASE 0x1D20   /* "mail not seen" event-flag block base */
#define CUTSCENE_SET_BASE   0x1DA0   /* "mail delivered" event-flag block base */

typedef struct {
    u32 r1;
    u32 r2;
} DeliverMailResult;

/* Deliver a cutscene mail from a script record (r5 + 6 = mail id, r5 + 7 = completion byte).
 * If mail id is 0xFF, nothing happens; r2 passes through unchanged.
 * Otherwise addMail queues the message; if the completion byte is set the
 * "not seen" flag is cleared and the "delivered" flag is set. */
static DeliverMailResult deliver_cutscene_mail(CutsceneState *scriptPtr, u32 initialR2) {
    DeliverMailResult result;
    u32 mailId = scriptPtr->Unk_06;

    if (mailId == 0xFF) {
        result.r1 = 0xFF;
        result.r2 = initialR2;
        return result;
    }

    call_addMail_802f238_result addResult = call_addMail_802f238(CUTSCENE_MAIL_BASE + mailId);
    result.r1 = addResult.r1;
    result.r2 = addResult.r2;

    if (scriptPtr->Unk_07 == 0)
        return result;

    call_ClearEventFlag(CUTSCENE_CLEAR_BASE + mailId);
    call_SetEventFlag_result setResult = call_SetEventFlag(CUTSCENE_SET_BASE + mailId);
    result.r1 = setResult.r1;

    return result;
}

/* deliverCutsceneMail_8098BE8(r5 = script record ptr, r10 = toolkit) -> r1 r2, nz */
Next deliverCutsceneMail_8098BE8(void) {
    DeliverMailResult r = deliver_cutscene_mail(G(CutsceneState, R5), R2);
    R0 = 0;
    R1 = r.r1;
    R2 = r.r2;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cross_loadEntryFields_8098CCC ── */
/* Select one entry of the table at off_8098C28 (0x14-byte records) using the
 * index byte in the work area, copy its fixed fields into the work area, and
 * if the record names a partner character, write that id plus the 0xFF
 * terminator into the partner state block (state+0x3C).
 * Always ends with r0 = 0 and Z set, r1 = 0xFF; r2 keeps the partner state pointer. */
static u32 load_cross_entry(CutsceneState *work, Toolkit *state) {
    const Rec_off_8098C28 *entry = &off_8098C28[(u32)work->CutsceneParam32];
    work->DefaultScriptTable = (u32)(uintptr_t)entry;

    work->Unk_05 = entry->unk_13;
    work->Unk_06 = entry->unk_10;
    work->Unk_07 = entry->unk_11;

    GameState *partner = state->GameStatePtr;
    u8 partner_id = entry->unk_12;
    if (partner_id != 0xFF) {
        partner->EnterMapFadeParam1 = partner_id;
        partner->EnterMapFadeParam2 = 0xFF;
    }
    return (u32)(uintptr_t)partner;
}

/* cross_loadEntryFields_8098CCC(r5 = work area, r10 = state block) -> nz, r1 = 0xFF, r2, r0 = 0 */
Next cross_loadEntryFields_8098CCC(void) {
    R2 = load_cross_entry(G(CutsceneState, R5), G(Toolkit, R10));
    R1 = 0xFF;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chipApplyNaviEntry_8098E24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlag_result_sub_8098E24;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result_sub_8098E24 call_SetEventFlag_sub_8098E24(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result_sub_8098E24){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlag_result;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result call_ClearEventFlag_sub_8098E24(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Apply a per-Navi behaviour entry from the chip table.
 * Writes the resolved entry pointer into the chip-use record, copies two
 * overlay bytes, optionally stamps a byte into the battle object's inner
 * struct, then fires any event-flag set/clear encoded in the entry.
 *
 *   chip_use  = chip-use record (r5 on entry)
 *   toolkit   = battle toolkit pointer (r10 on entry)
 *   entry     = A_off_8098CFC + 0x1C * byte at chip_use+4
 *
 * Returns the r1 and r2 values the original leaves in registers on exit. */
struct ChipEntryResult {
    u32 r1;
    u32 r2;
};

static struct ChipEntryResult apply_chip_use_entry(CutsceneState *chip_use, Toolkit *toolkit) {
    u8 navi_idx = chip_use->CutsceneParam32;
    const Rec_off_8098CFC *entry = &off_8098CFC[navi_idx];

    /* Store resolved entry pointer and two overlay bytes into chip-use record */
    chip_use->DefaultScriptTable = (u32)(uintptr_t)entry;
    chip_use->Unk_06 = entry->unk_10;
    chip_use->Unk_07 = entry->unk_11;

    /* Battle object inner struct (read through toolkit) */
    GameState *inner = toolkit->GameStatePtr;

    /* Propagate optional overlay byte; 0xFF means "do nothing" */
    u8 overlay = entry->unk_12;
    if (overlay != 0xFF) {
        inner->EnterMapFadeParam1 = overlay;
        inner->EnterMapFadeParam2 = 0xFF;
    }

    /* Fire event-flag set/clear pairs; r1 default is 0xFF */
    u32 r1_result = 0xFF;

    u16 set_flag = entry->unk_14;
    if (set_flag != 0) {
        call_SetEventFlag_result_sub_8098E24 s = call_SetEventFlag_sub_8098E24(set_flag);
        r1_result = s.r1;
    }

    u16 clear_flag = entry->unk_16;
    if (clear_flag != 0) {
        call_ClearEventFlag_result c = call_ClearEventFlag_sub_8098E24(clear_flag);
        r1_result = c.r1;
    }

    struct ChipEntryResult out = { r1_result, (u32)(uintptr_t)inner };
    return out;
}

/* chipApplyNaviEntry_8098E24(r5 = chip-use record, r10 = toolkit) -> r1, r2, nz */
Next chipApplyNaviEntry_8098E24(void) {
    struct ChipEntryResult res = apply_chip_use_entry(G(CutsceneState, R5), G(Toolkit, R10));
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cross_applyEntrySettingBytes_8098E6C ── */
typedef struct {
    u32 index;
    u32 offset;
} CrossEntrySelection;

/* Apply the selected Cross entry's settings. A byte of 0xFF keeps the current value. */
static CrossEntrySelection apply_cross_entry_settings(Rec_apply_cross_entry_settings_crossState *crossState) {
    GameState *settings = eToolkit.GameStatePtr;
    u32 index = crossState->unk_04;
    u32 offset = index * 0x1C;
    u8 *entry = G(u8, A_off_8098CFC + offset);

    for (u32 i = 0; i < 3; ++i) {
        u8 value = entry[i + 24];
        if (value != 0xFF)
            ST8((uintptr_t)settings + 6 + i, value);
    }

    return (CrossEntrySelection){ index, offset };
}

Next cross_applyEntrySettingBytes_8098E6C(void) {
    CrossEntrySelection selection = apply_cross_entry_settings(G(Rec_apply_cross_entry_settings_crossState, R5));
    R1 = selection.index;
    R2 = selection.offset;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── start_battle_809913C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_settings_list0_entry(u32 index);
/* generated wrapper: getBattleSettingsFromList0 calls its typed function battle_settings_list0_entry directly (C values, no guest registers) */
static inline u32 call_getBattleSettingsFromList0(u32 index) {
    return battle_settings_list0_entry(index);
}

typedef struct { u32 r2, r3, r4; Rec_StartBattle_result_r5 *r5; u32 r6, r7, r10; } call_StartBattle_result;
/* register form: generated wrapper: StartBattle has no typed C interface yet */
static inline call_StartBattle_result call_StartBattle(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(StartBattle);
    return (call_StartBattle_result){ R2, R3, R4, G(Rec_StartBattle_result_r5, R5), R6, R7, R10 };
}

typedef struct { u32 r1, r3, r4; Rec_handleDriveOutEvents_803522E_result_r5 *r5; u32 r6, r7; } call_handleDriveOutEvents_803522E_result;
/* register form: generated wrapper: handleDriveOutEvents_803522E has no typed C interface yet */
static inline call_handleDriveOutEvents_803522E_result call_handleDriveOutEvents_803522E(u32 r0) {
    R0 = r0;
    GUEST_CALL(handleDriveOutEvents_803522E);
    return (call_handleDriveOutEvents_803522E_result){ R1, R3, R4, G(Rec_handleDriveOutEvents_803522E_result_r5, R5), R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_start_battle_809913C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_start_battle_809913C call_SetScreenFade_start_battle_809913C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_start_battle_809913C){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start a battle from the battle info block at info_ptr (r5 on entry), then
 * fade out with effect 0x2C / 0x10 when the byte at +7 is set. Battle info
 * fields: +4 = halfword settings id, +7 = fade-out flag. */
static void run_battle_start(Rec_run_battle_start_info_ptr *info_ptr, u32 start_arg) {
    u32 settings = call_getBattleSettingsFromList0(info_ptr->unk_04);
    call_StartBattle_result started = call_StartBattle(settings, 1, start_arg);

    /* StartBattle returns r5, and the original reads the battle info from that
     * register, so continue from the returned pointer. */
    call_handleDriveOutEvents_803522E_result drive =
        call_handleDriveOutEvents_803522E(started.r5->unk_04);

    if (drive.r5->unk_07 != 0)
        call_SetScreenFade_start_battle_809913C(0x2C, 0x10);
}

/* start_battle_809913C(r2 = start arg, r5 = battle info ptr) -> nothing; the
 * original ends with mov r0, #0, so the flags are set from zero. */
Next start_battle_809913C(void) {
    run_battle_start(G(Rec_run_battle_start_info_ptr, R5), R2);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_cutsceneLoadEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; } call_DecompressTextArchiveForCutscene_result;
/* register form: generated wrapper: DecompressTextArchiveForCutscene has no typed C interface yet */
static inline call_DecompressTextArchiveForCutscene_result call_DecompressTextArchiveForCutscene(u32 r0) {
    R0 = r0;
    GUEST_CALL(DecompressTextArchiveForCutscene);
    return (call_DecompressTextArchiveForCutscene_result){ R0, R2, R3 };
}

/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline void call_SetOWPlayerFacingDirection_ow_cutsceneLoadEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_ow_cutsceneLoadEntry(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

typedef struct { u32 r3; } call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result_ow_cutsceneLoadEntry;
/* register form: generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 has no typed C interface yet */
static inline call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result_ow_cutsceneLoadEntry call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_ow_cutsceneLoadEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4);
    return (call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result_ow_cutsceneLoadEntry){ R3 };
}

/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline void call_camera_writeUnk03_14_80301b2_ow_cutsceneLoadEntry(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
}

/* register form: generated wrapper: SetCameraXYZ has no typed C interface yet */
static inline void call_SetCameraXYZ_ow_cutsceneLoadEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCameraXYZ);
}

typedef struct { u32 r1, r3; bool v; } call_ClearEventFlagFromImmediate_result_ow_cutsceneLoadEntry;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_ow_cutsceneLoadEntry call_ClearEventFlagFromImmediate_ow_cutsceneLoadEntry(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_ow_cutsceneLoadEntry){ R1, R3, OVERFLOW_FLAG() };
}

#define EVENT_EVENT_CUR_DIR_LOCKED 0x15

/* Load and apply one overworld cutscene entry.
 * Reads the current entry index from context+6, looks up a 20-byte record in the
 * cutscene table, optionally decompresses its text archive, advances the index,
 * and (if the entry's flag bit 0 is set) configures the player and camera.
 * Always stores bit 7 of the flags byte to context+8 (direction-lock status).
 * Returns 0, so the caller sees Z set and N clear.
 * *outR1 gets the value left in r1: 1 if the setup block is skipped, else the
 * r1 returned by the event flag clear. */
static s32 ow_cutsceneLoadEntry_logic(Rec_ow_cutsceneLoadEntry_logic_context *context, u32 *outR1) {
    u32 entryIdx = context->unk_06;
    const Rec_byte_8098E9C *tableEntry = &byte_8098E9C[entryIdx];

    /* Decompress the text archive referenced by this entry (if any) */
    u32 archivePtr = tableEntry->unk_00;
    if (archivePtr != 0) {
        call_DecompressTextArchiveForCutscene_result res =
            call_DecompressTextArchiveForCutscene(archivePtr);
        context->unk_30 = res.r0;
    }

    /* Advance the cutscene state to the next entry index stored in field 4 */
    context->unk_06 = tableEntry->unk_04;

    /* Bit 0 of the flags field (byte +7) gates the player/camera setup block */
    u32 flags = tableEntry->unk_07;
    *outR1 = 1;
    if (flags & 1) {
        /* Set the player's facing direction from field +5 */
        call_SetOWPlayerFacingDirection_ow_cutsceneLoadEntry(tableEntry->unk_05);

        /* Select a fixed animation based on fields +6 and +5 */
        call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_ow_cutsceneLoadEntry(
            (u32)tableEntry->unk_06 + (u32)tableEntry->unk_05);

        /* Player position: signed shorts at +8, +10, +12 converted to 16.16 fixed */
        u32 px = (tableEntry->unk_08)  << 16;
        u32 py = (tableEntry->unk_0A) << 16;
        u32 pz = (tableEntry->unk_0C) << 16;
        call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_ow_cutsceneLoadEntry(px, py, pz);

        /* Reset a camera auxiliary field */
        call_camera_writeUnk03_14_80301b2_ow_cutsceneLoadEntry(0, py);

        /* Camera position: signed shorts at +14, +16, +18 in 16.16 fixed */
        u32 cx = (tableEntry->unk_0E) << 16;
        u32 cy = (tableEntry->unk_10) << 16;
        u32 cz = (tableEntry->unk_12) << 16;
        call_SetCameraXYZ_ow_cutsceneLoadEntry(cx, cy, cz);

        /* Unlock the player's facing direction */
        call_ClearEventFlagFromImmediate_result_ow_cutsceneLoadEntry cleared =
            call_ClearEventFlagFromImmediate_ow_cutsceneLoadEntry(0x17, EVENT_EVENT_CUR_DIR_LOCKED);
        *outR1 = cleared.r1;
    }

    /* Store bit 7 of the flags field as the direction-lock indicator */
    context->unk_08 = (flags >> 7) & 1;

    return 0;
}

Next ow_cutsceneLoadEntry(void) {
    u32 r1;
    R0 = ow_cutsceneLoadEntry_logic(G(Rec_ow_cutsceneLoadEntry_logic_context, R5), &r1);
    R1 = r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── camera_setUnk0314 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_camera_writeUnk03_14_80301b2_result_camera_setUnk0314;
/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline call_camera_writeUnk03_14_80301b2_result_camera_setUnk0314 call_camera_writeUnk03_14_80301b2_camera_setUnk0314(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
    return (call_camera_writeUnk03_14_80301b2_result_camera_setUnk0314){ R2 };
}

/* camera_setUnk0314: passes 1 and the address of the camera state block's
 * +0x1C field to camera_writeUnk03_14_80301b2. The state block is reached
 * through the toolkit's pointer at +0x3C and then the pointer at +0x18. */
static u32 camera_set_unk0314(void) {
    GameState *owner = eToolkit.GameStatePtr;
    OWPlayerObject *state = owner->OverworldPlayerObjectPtr;
    call_camera_writeUnk03_14_80301b2_camera_setUnk0314(1, (u32)(uintptr_t)state + 0x1C);
    return 0;
}

/* camera_setUnk0314(void) -> r0 = 0; the original's final MOV sets N = 0, Z = 1 */
Next camera_setUnk0314(void) {
    R0 = camera_set_unk0314();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── RunLMessageTextScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0 };
}

typedef struct { u32 r1; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_RunLMessageTextScript;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_RunLMessageTextScript call_TestEventFlagFromImmediate_RunLMessageTextScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_RunLMessageTextScript){ R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_GetNaviStatsByte_result;
/* register form: generated wrapper: GetNaviStatsByte has no typed C interface yet */
static inline call_GetNaviStatsByte_result call_GetNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetNaviStatsByte);
    return (call_GetNaviStatsByte_result){ R0, R3 };
}

u32 decompress_text_archive_for_cutscene_DecompressTextArchiveForCutscene2(u32 archive_ptr);
/* generated wrapper: DecompressTextArchiveForCutscene2 calls its typed function decompress_text_archive_for_cutscene_DecompressTextArchiveForCutscene2 directly (C values, no guest registers) */
static inline u32 call_DecompressTextArchiveForCutscene2(u32 archive_ptr) {
    return decompress_text_archive_for_cutscene_DecompressTextArchiveForCutscene2(archive_ptr);
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_chatbox_runScript_result_RunLMessageTextScript;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_RunLMessageTextScript call_chatbox_runScript_RunLMessageTextScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_RunLMessageTextScript){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void chatbox_uncomp_map_text_archives_chatbox_uncompMapTextArchives_803FD3C(void);
/* generated wrapper: chatbox_uncompMapTextArchives_803FD3C calls its typed function chatbox_uncomp_map_text_archives_chatbox_uncompMapTextArchives_803FD3C directly (C values, no guest registers) */
static inline void call_chatbox_uncompMapTextArchives_803FD3C(void) {
    chatbox_uncomp_map_text_archives_chatbox_uncompMapTextArchives_803FD3C();
}

void run_train_script(u32 script_idx);
/* generated wrapper: chatbox_runTrainScript calls its typed function run_train_script directly (C values, no guest registers) */
static inline void call_chatbox_runTrainScript(u32 script_idx) {
    run_train_script(script_idx);
}

/* Choose MegaMan's special L-button message, with jokes taking priority. */
static u32 get_l_message_archive(void) {
    if (call_GetCurPETNavi().r0 != 0)
        return 0;

    GameState *gameState = eToolkit.GameStatePtr;
    if (gameState->MapGroup < INTERNET_MAP_GROUP_START) {
        /* Outside the Internet, MegaMan must be active in the PET. */
        if (!call_TestEventFlagFromImmediate_RunLMessageTextScript(EVENT_COPYBOT_ACTIVE >> 8,
                                             EVENT_COPYBOT_ACTIVE & 0xFF).z)
            return 0;
        if (call_TestEventFlagFromImmediate_RunLMessageTextScript(EVENT_PET_NAVI_ACTIVE >> 8,
                                            EVENT_PET_NAVI_ACTIVE & 0xFF).z)
            return 0;
        if (!call_TestEventFlagFromImmediate_RunLMessageTextScript(EVENT_172A >> 8,
                                             EVENT_172A & 0xFF).z)
            return 0;
    }

    u32 navi = call_GetCurPETNavi().r0;
    if (call_GetNaviStatsByte(navi, oNaviStats_Humor).r0 == 1)
        return A_CompText8738B24 + COMPRESSED_PTR_FLAG;

    navi = call_GetCurPETNavi().r0;
    if (call_GetNaviStatsByte(navi, oNaviStats_Poem).r0 == 1)
        return A_CompText873A528 + COMPRESSED_PTR_FLAG;

    return 0;
}

static u32 run_l_message_text_script(void) {
    u32 compressedArchive = get_l_message_archive();

    if (compressedArchive != 0) {
        u32 archive = call_DecompressTextArchiveForCutscene2(compressedArchive);
        call_chatbox_runScript_RunLMessageTextScript(archive, 0);
    } else {
        /* Use the map's saved message when no joke or poem applies. */
        call_chatbox_uncompMapTextArchives_803FD3C();
        GameState *gameState = eToolkit.GameStatePtr;
        call_chatbox_runTrainScript(gameState->SavedByte);
    }

    return 0;
}

Next RunLMessageTextScript(void) {
    R0 = run_l_message_text_script();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_applySpawnEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline void call_SetOWPlayerFacingDirection_ow_applySpawnEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
}

typedef struct { u32 r3; } call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result_ow_applySpawnEntry;
/* register form: generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 has no typed C interface yet */
static inline call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result_ow_applySpawnEntry call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_ow_applySpawnEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4);
    return (call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result_ow_applySpawnEntry){ R3 };
}

/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline void call_camera_writeUnk03_14_80301b2_ow_applySpawnEntry(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
}

/* register form: generated wrapper: SetCameraXYZ has no typed C interface yet */
static inline void call_SetCameraXYZ_ow_applySpawnEntry(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCameraXYZ);
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlagFromImmediate_result_ow_applySpawnEntry;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_ow_applySpawnEntry call_ClearEventFlagFromImmediate_ow_applySpawnEntry(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_ow_applySpawnEntry){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_applySpawnEntry: applies a scripted player/camera state from the spawn table to the OW state.
 * r5 points to the overworld state; the script entry is selected by state[4] (0x14 bytes each). */

/* camera_writeUnk03_14 wrapper that preserves r10 in the caller frame. */
static void call_camera_writeUnk03_preserve(u32 r0, u32 r1) {
    /* register form: camera_writeUnk03_14 uses r10 as a base pointer; the caller must not have
     * r10 shifted into its slot.  A single push of r10 around the call prevents the trampoline
     * from landing on a stale value. */
    SP -= 4;
    ST32(SP, R10);
    call_camera_writeUnk03_14_80301b2_ow_applySpawnEntry(r0, r1);
    R10 = LD32(SP);
    SP += 4;
}

/* Apply one script entry; returns 0 (always).  If the entry's coord flag is set, also calls
 * SetOWPlayerFacingDirection / owPlayer coords / camera write / SetCameraXYZ / ClearEventFlag.
 * *r1_out receives the value left in r1: the entry's table offset if the flag is clear, else
 * what ClearEventFlag leaves there. */
static u32 apply_spawn_script(CutsceneState *state, u32 *r1_out) {
    u8 index = state->CutsceneParam32;
    const Rec_byte_809929C *entry = &byte_809929C[index];
    *r1_out = 0x14u * index;

    u32 dest = entry->unk_00;
    if (dest != 0)
        state->TextArchivePtr = dest;

    state->Unk_05 = entry->unk_04;

    if (entry->unk_07 == 0)
        return 0;

    call_SetOWPlayerFacingDirection_ow_applySpawnEntry(entry->unk_05);

    s32 px = (u32)entry->unk_08 << 16;
    s32 py = (u32)entry->unk_0A << 16;
    s32 pz = (u32)entry->unk_0C << 16;
    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_ow_applySpawnEntry(px, py, pz);

    call_camera_writeUnk03_preserve(0, py);

    s32 cx = (u32)entry->unk_0E << 16;
    s32 cy = (u32)entry->unk_10 << 16;
    s32 cz = (u32)entry->unk_12 << 16;
    call_SetCameraXYZ_ow_applySpawnEntry(cx, cy, cz);

    *r1_out = call_ClearEventFlagFromImmediate_ow_applySpawnEntry(0x17u, 0x15u).r1;
    return 0;
}

/* ow_applySpawnEntry(r5 = OW state ptr, r10 = global, lr) -> nz r1 r2 r3 r4 r5 r7; clobbers c v r0 */
Next ow_applySpawnEntry(void) {
    u32 r1;
    R0 = apply_spawn_script(G(CutsceneState, R5), &r1);
    R1 = r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── camera_followOverworldPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_camera_writeUnk03_14_80301b2_result;
/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline call_camera_writeUnk03_14_80301b2_result call_camera_writeUnk03_14_80301b2_camera_followOverworldPlayer(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
    return (call_camera_writeUnk03_14_80301b2_result){ R2 };
}

/* Follow the overworld player for the camera: passes the player object's
 * field at +0x1C to the camera-write helper alongside mode 1.
 * r10 (toolkit pointer) is read as an argument; the callee sets r2. */
static void followOverworldPlayerCamera(Toolkit *toolkit) {
    GameState *gameState = toolkit->GameStatePtr;
    OWPlayerObject *playerObj = gameState->OverworldPlayerObjectPtr;
    call_camera_writeUnk03_14_80301b2_camera_followOverworldPlayer(1, (uintptr_t)playerObj + 0x1C);
}

/* camera_followOverworldPlayer(r10 = toolkit) -> r0=0, nz, r2 from callee */
Next camera_followOverworldPlayer(void) {
    followOverworldPlayerCamera(G(Toolkit, R10));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── byte_8099E2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_byte_8099E2C(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_byte_8099E2C(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

/* Fix the overworld player's animation to the direction they are currently facing.
 * Always returns 0. */
static u32 fix_ow_player_animation_to_facing(void) {
    u32 facing = call_GetOWPlayerFacingDirection_byte_8099E2C();

    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_byte_8099E2C(facing);
    return 0;
}

/* byte_8099E2C() -> r0 = 0; N/Z from r0, other outputs as the animation setter leaves them */
Next byte_8099E2C(void) {
    R0 = fix_ow_player_animation_to_facing();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── mysteryData_gatherForNavi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_mystery_data_id(void);
/* generated wrapper: getMysteryDataId calls its typed function get_mystery_data_id directly (C values, no guest registers) */
static inline Rec_gather_mystery_data_for_navi_record *call_getMysteryDataId(void) {
    return G(Rec_gather_mystery_data_for_navi_record, get_mystery_data_id());
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r12; bool c, v; } call_mysteryData_lookupForNavi_809FC96_result;
/* register form: generated wrapper: mysteryData_lookupForNavi_809FC96 has no typed C interface yet */
static inline call_mysteryData_lookupForNavi_809FC96_result call_mysteryData_lookupForNavi_809FC96(u32 r0) {
    R0 = r0;
    GUEST_CALL(mysteryData_lookupForNavi_809FC96);
    return (call_mysteryData_lookupForNavi_809FC96_result){ R0, R1, R2, R3, R5, R6, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Byte offsets used by the mystery data gather step */
enum {
    GATHER_SOURCE_DATA_ID  = 0x90, /* mystery data ID, in the record from getMysteryDataId */
    GATHER_TOOLKIT_STATE   = 0x2C, /* toolkit slot pointing to the state that receives the result */
    GATHER_STATE_DATA_ID   = 0x4C,
    GATHER_STATE_CONTENT_0 = 0x54, /* first word of the looked-up contents */
    GATHER_STATE_CONTENT_1 = 0x58, /* second word of the looked-up contents */
    GATHER_OBJECT_RESULT   = 0x04, /* byte in the caller's object */
};

/* A Navi picks up a mystery data: record which one it is, look up what it holds for this
 * Navi, and store the contents for later use. Always returns 0. */
static u32 gather_mystery_data_for_navi(Rec_gather_mystery_data_for_navi_object *object, Rec_gather_mystery_data_for_navi_toolkit *toolkit) {
    Rec_gather_mystery_data_for_navi_record *record = call_getMysteryDataId();
    u32 data_id = record->unk_90;

    Rec_gather_mystery_data_for_navi_state *state = toolkit->unk_2C;
    state->unk_4C = data_id;

    call_mysteryData_lookupForNavi_809FC96_result found =
        call_mysteryData_lookupForNavi_809FC96(data_id);
    state->unk_54 = found.r0;
    state->unk_58 = found.r1;
    object->unk_04 = found.r2;

    return 0;
}

/* mysteryData_gatherForNavi(r5 = object, r10 = toolkit) -> r0 = 0
 * r1-r3, r12, C and V are left as the content lookup returns them. */
Next mysteryData_gatherForNavi(void) {
    u32 saved_r7 = R7; /* getMysteryDataId returns its record in r7 */
    R0 = gather_mystery_data_for_navi(G(Rec_gather_mystery_data_for_navi_object, R5), G(Rec_gather_mystery_data_for_navi_toolkit, R10));
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── e_playPetEffectStoreBugFragsAndSetFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_play_pet_effect_store_bugfrags_effect *r5; u32 r6, r7, r10; } call_doPETEffect_8033fc0_result_e_playPetEffectStoreBugFragsAndSetFlag;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result_e_playPetEffectStoreBugFragsAndSetFlag call_doPETEffect_8033fc0_e_playPetEffectStoreBugFragsAndSetFlag(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result_e_playPetEffectStoreBugFragsAndSetFlag){ G(Rec_play_pet_effect_store_bugfrags_effect, R5), R6, R7, R10 };
}

typedef struct { u32 r0, r1; } call_sub_802D15E_result;
/* register form: generated wrapper: bugFrag_getStoredValue_802D15E has no typed C interface yet */
static inline call_sub_802D15E_result call_sub_802D15E(void) {
    GUEST_CALL(bugFrag_getStoredValue_802D15E);
    return (call_sub_802D15E_result){ R0, R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_gameState_getProtectedBugfrags_803D0F4_result;
/* register form: generated wrapper: gameState_getProtectedBugfrags_803D0F4 has no typed C interface yet */
static inline call_gameState_getProtectedBugfrags_803D0F4_result call_gameState_getProtectedBugfrags_803D0F4(void) {
    GUEST_CALL(gameState_getProtectedBugfrags_803D0F4);
    return (call_gameState_getProtectedBugfrags_803D0F4_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r5; } call_pet_setEffectStateFlagIfActive_8003984_result;
/* register form: generated wrapper: pet_setEffectStateFlagIfActive_8003984 has no typed C interface yet */
static inline call_pet_setEffectStateFlagIfActive_8003984_result call_pet_setEffectStateFlagIfActive_8003984(void) {
    GUEST_CALL(pet_setEffectStateFlagIfActive_8003984);
    return (call_pet_setEffectStateFlagIfActive_8003984_result){ R1, R5 };
}

typedef struct { u32 r1; } call_e_setFlag2001010Bit7_result_e_playPetEffectStoreBugFragsAndSetFlag;
/* register form: generated wrapper: e_setFlag2001010Bit7 has no typed C interface yet */
static inline call_e_setFlag2001010Bit7_result_e_playPetEffectStoreBugFragsAndSetFlag call_e_setFlag2001010Bit7_e_playPetEffectStoreBugFragsAndSetFlag(void) {
    GUEST_CALL(e_setFlag2001010Bit7);
    return (call_e_setFlag2001010Bit7_result_e_playPetEffectStoreBugFragsAndSetFlag){ R1 };
}

/* register form: sub_809A284 has no generated wrapper. It runs with the r5-r7 that
 * doPETEffect_8033fc0 set up and hands back its result in r1. r4-r7 are put back
 * afterwards, as the original's pop does. */
static u32 get_bugfrag_effect_value(u32 effect, u32 r6, u32 r7) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 value;

    R5 = effect;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_809A284);
    value = R1;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return value;
}

/* Start the PET effect, record the BugFrag count in its state, and set the
 * related effect and event flags. */
static void play_pet_effect_store_bugfrags(u32 r2) {
    call_doPETEffect_8033fc0_result_e_playPetEffectStoreBugFragsAndSetFlag pet = call_doPETEffect_8033fc0_e_playPetEffectStoreBugFragsAndSetFlag(0, r2);
    Rec_play_pet_effect_store_bugfrags_effect *effect = pet.r5;
    u8 kind = get_bugfrag_effect_value((u32)(uintptr_t)effect, pet.r6, pet.r7);
    u32 bugfrags;

    effect->unk_08 = kind;
    effect->unk_04 = kind;

    if (effect->unk_08 == 0x32)
        bugfrags = call_sub_802D15E().r0;
    else
        bugfrags = call_gameState_getProtectedBugfrags_803D0F4().r0;
    effect->unk_70 = bugfrags;

    call_pet_setEffectStateFlagIfActive_8003984();
    call_e_setFlag2001010Bit7_e_playPetEffectStoreBugFragsAndSetFlag();
}

/* e_playPetEffectStoreBugFragsAndSetFlag(r2) -> Z set */
Next e_playPetEffectStoreBugFragsAndSetFlag(void) {
    play_pet_effect_store_bugfrags(R2);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── sub_809A02C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; Rec_sub_809A2DC_result_r5 *r5; } call_sub_809A2DC_result;
/* register form: generated wrapper: screen_loadInitGraphics_809A2DC has no typed C interface yet */
static inline call_sub_809A2DC_result call_sub_809A2DC(void) {
    GUEST_CALL(screen_loadInitGraphics_809A2DC);
    return (call_sub_809A2DC_result){ R1, R2, R3, G(Rec_sub_809A2DC_result_r5, R5) };
}

/* Run screen_loadInitGraphics_809A2DC, then set the word at +0x74 of the object it leaves in r5 to 0x20.
 * Always returns 0. */
static u32 init_object_field_74(void) {
    call_sub_809A2DC_result object = call_sub_809A2DC();    /* r5 = the object */

    object.r5->unk_74 = 0x20;
    return 0;
}

/* sub_809A02C() -> nz */
Next sub_809A02C(void) {
    u32 caller_r5 = R5;                     /* screen_loadInitGraphics_809A2DC replaces r5; the caller keeps its own */
    R0 = init_object_field_74();
    R5 = caller_r5;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTrader_stepCountdown_809A03C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; } call_ow_bugfragTraderDrawScreen_result_sub_809A03C;
/* register form: generated wrapper: ow_bugfragTraderDrawScreen has no typed C interface yet */
static inline call_ow_bugfragTraderDrawScreen_result_sub_809A03C call_ow_bugfragTraderDrawScreen_sub_809A03C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ow_bugfragTraderDrawScreen);
    return (call_ow_bugfragTraderDrawScreen_result_sub_809A03C){ R1, R2, R3, R8, R9, R10, R11, R12 };
}

/* Offset in the r5 work struct of the screen's countdown timer. */
#define TRADER_TIMER_OFFSET 0x74
#define TRADER_TIMER_END    0x15

/* Advance the Bug Frag Trader screen countdown by one step (2 units), stopping at
 * TRADER_TIMER_END, and redraw the screen.
 * Returns true while the countdown is still running, false once it has finished. */
static bool bugfrag_trader_step_countdown(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *work) {
    s32 timer = work->unk_74 - 2;
    work->unk_74 = timer;

    bool running = timer > TRADER_TIMER_END;
    if (!running) {
        timer = TRADER_TIMER_END;
        work->unk_74 = timer;
    }

    call_ow_bugfragTraderDrawScreen_sub_809A03C(timer, (u32)(uintptr_t)work);
    return running;
}

/* ow_bugfragTrader_stepCountdown_809A03C(r5 = work struct) -> Z set when the countdown has finished */
Next ow_bugfragTrader_stepCountdown_809A03C(void) {
    u32 running = bugfrag_trader_step_countdown(G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5));
    SET_FLAGS_NZ(running);
    RETURN_TO_CALLER();
}

/* ── submenu_chipTraderRunResultScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_chatbox_runScript_result_submenu_chipTraderRunResultScript;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_submenu_chipTraderRunResultScript call_chatbox_runScript_submenu_chipTraderRunResultScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_submenu_chipTraderRunResultScript){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r8, r9, r10, r11, r12; } call_ow_bugfragTraderDrawScreen_result_submenu_chipTraderRunResultScript;
/* register form: generated wrapper: ow_bugfragTraderDrawScreen has no typed C interface yet */
static inline call_ow_bugfragTraderDrawScreen_result_submenu_chipTraderRunResultScript call_ow_bugfragTraderDrawScreen_submenu_chipTraderRunResultScript(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ow_bugfragTraderDrawScreen);
    return (call_ow_bugfragTraderDrawScreen_result_submenu_chipTraderRunResultScript){ R1, R2, R3, R5, R8, R9, R10, R11, R12 };
}

/* Fields of the submenu state (r5) used here */
enum {
    CHIP_TRADER_SCRIPT_INDEX = 0x08,  /* which message of the trader's script to run */
    CHIP_TRADER_PHASE_STEP   = 0x09,  /* reset once the result has been shown */
    CHIP_TRADER_SCREEN_ARG   = 0x74   /* passed to the trader screen drawing routine */
};

/* Show the chip trader's result message, redraw the trader screen and reset
 * the step counter. Returns 0, the value the original ends on. */
static u32 run_chip_trader_result_script(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *menu) {
    call_chatbox_runScript_submenu_chipTraderRunResultScript(A_TextScriptChipTrader86C580C,
                           menu->unk_08);
    call_ow_bugfragTraderDrawScreen_submenu_chipTraderRunResultScript(menu->unk_74, (u32)(uintptr_t)menu);
    menu->unk_09 = 0;
    return 0;
}

/* submenu_chipTraderRunResultScript(r5 = submenu state) */
Next submenu_chipTraderRunResultScript(void) {
    u32 result = run_chip_trader_result_script(G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTraderExchange ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_ow_bugfragTraderExchange(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_ow_bugfragTraderExchange(void) {
    return chatbox_get_state();
}

void clear_trader_state(Toolkit *toolkit_addr);
/* generated wrapper: submenu_clearTraderState calls its typed function clear_trader_state directly (C values, no guest registers) */
static inline void call_submenu_clearTraderState(void) {
    clear_trader_state(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r0, r1, r4, r5, r6, r7, r8, r9; } call_chipTraderRollReward_result;
/* register form: generated wrapper: chipTraderRollReward has no typed C interface yet */
static inline call_chipTraderRollReward_result call_chipTraderRollReward(void) {
    GUEST_CALL(chipTraderRollReward);
    return (call_chipTraderRollReward_result){ R0, R1, R4, R5, R6, R7, R8, R9 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_GiveChips_result_ow_bugfragTraderExchange;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result_ow_bugfragTraderExchange call_GiveChips_ow_bugfragTraderExchange(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result_ow_bugfragTraderExchange){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_TakeBugfrags_result;
/* register form: generated wrapper: TakeBugfrags has no typed C interface yet */
static inline call_TakeBugfrags_result call_TakeBugfrags(u32 r0) {
    R0 = r0;
    GUEST_CALL(TakeBugfrags);
    return (call_TakeBugfrags_result){ R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 r4; Rec_sub_803F798_result_r5 *r5; Rec_sub_803F798_result_r7 *r7; u32 r8, r9, r10, r11, r12; } call_sub_803F798_result;
/* register form: generated wrapper: sub_803F798 has no typed C interface yet */
static inline call_sub_803F798_result call_sub_803F798(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803F798);
    return (call_sub_803F798_result){ R4, G(Rec_sub_803F798_result_r5, R5), G(Rec_sub_803F798_result_r7, R7), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4; OverworldNPCObject *r5; u32 r6, r7; } call_chatbox_runScript_result_ow_bugfragTraderExchange;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_ow_bugfragTraderExchange call_chatbox_runScript_ow_bugfragTraderExchange(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_ow_bugfragTraderExchange){ R4, G(OverworldNPCObject, R5), R6, R7 };
}

void draw_bugfrag_trader_screen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object, Toolkit *toolkit);
/* generated wrapper: ow_bugfragTraderDrawScreen calls its typed function draw_bugfrag_trader_screen directly (C values, no guest registers) */
static inline void call_ow_bugfragTraderDrawScreen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object) {
    draw_bugfrag_trader_screen(column, object, &eToolkit);
}

#define TRADE_BUGFRAG_COST    10      /* BugFrags paid per trade */
#define TRADE_RESULT_SCRIPT   0xF     /* script in TextScriptChipTrader86C580C */

/* offsets into the trade work area at eS200AC80 */
#define TRADE_CHIP_ID         0x4
#define TRADE_CHIP_CODE       0x6
#define TRADE_WORD_30         0x30

/* Pay the BugFrags, give the rolled chip and start the result dialogue.
 * Returns the trader state to draw afterwards. */
static OverworldNPCObject *perform_bugfrag_trade(Toolkit *toolkit, u32 r11, u32 r12) {
    /* Reset the trader state, then roll and hand out the reward chip */
    call_submenu_clearTraderState();
    call_chipTraderRollReward_result reward = call_chipTraderRollReward();
    eS200AC80.unk_04 = reward.r0;
    eS200AC80.unk_06 = reward.r1;
    call_GiveChips_ow_bugfragTraderExchange(reward.r0, reward.r1, 1);

    call_TakeBugfrags_result paid = call_TakeBugfrags(TRADE_BUGFRAG_COST);

    GameState *counters = toolkit->GameStatePtr;
    ST16((uintptr_t)counters + 0xC, counters->MapId);
    call_sub_803F798_result after = call_sub_803F798(
        paid.r1, paid.r2, (uintptr_t)counters, paid.r4, paid.r5, paid.r6, A_eS200AC80,
        reward.r8, reward.r9, r11, r12);

    /* Publish the chip ID and code for the dialogue text */
    Chatbox *text_args = toolkit->ChatboxPtr;
    u32 chip_id = after.r7->unk_04;
    text_args->TextParam1 = chip_id;
    after.r5->unk_7C = chip_id;
    u32 chip_code = after.r7->unk_06;
    text_args->TextParam2 = chip_code;
    after.r5->unk_80 = chip_code;

    call_chatbox_runScript_result_ow_bugfragTraderExchange script =
        call_chatbox_runScript_ow_bugfragTraderExchange(A_TextScriptChipTrader86C580C, TRADE_RESULT_SCRIPT);
    u32 trader = (u32)(uintptr_t)script.r5;

    /* Clear the pending reward and advance the trader state */
    ST16(script.r7 + TRADE_WORD_30, 0);
    ST16(script.r7 + TRADE_CHIP_ID, 0);
    ST16(script.r7 + TRADE_CHIP_CODE, 0);
    ST16(trader + 6, 0);
    ST8(trader + 5, 0);
    ST32(trader + 0xC, 0x28);
    ST8(trader + 9, 1);
    return G(OverworldNPCObject, trader);
}

/* Per-frame step of the BugFrag trader's exchange while its dialogue runs.
 * Returns true only while chatbox flag 0x80 is set and flag 8 is not. */
static bool bugfrag_trader_exchange(u32 trader, Toolkit *toolkit, u32 r11, u32 r12) {
    if (!call_chatbox_mask_eFlags2009F38_ow_bugfragTraderExchange(0x80)) {
        if (call_chatbox_mask_eFlags2009F38_ow_bugfragTraderExchange(8)) {
            call_ow_bugfragTraderDrawScreen(LD32(trader + 0x74), G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, trader));
            return true;
        }
        if (call_chatbox_GetState_8045F4C_ow_bugfragTraderExchange() == 0)
            trader = (u32)(uintptr_t)perform_bugfrag_trade(toolkit, r11, r12);
    }
    call_ow_bugfragTraderDrawScreen(LD32(trader + 0x74), G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, trader));
    return false;
}

/* ow_bugfragTraderExchange(r5 = trader state, r10 = toolkit) -> nz */
Next ow_bugfragTraderExchange(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    bool waiting = bugfrag_trader_exchange(saved_r5, G(Toolkit, R10), R11, R12);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_NZ(waiting);
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTraderSlideInTick_809A104 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_809A104(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; } call_ow_bugfragTraderDrawScreen_result_sub_809A104;
/* register form: generated wrapper: ow_bugfragTraderDrawScreen has no typed C interface yet */
static inline call_ow_bugfragTraderDrawScreen_result_sub_809A104 call_ow_bugfragTraderDrawScreen_sub_809A104(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ow_bugfragTraderDrawScreen);
    return (call_ow_bugfragTraderDrawScreen_result_sub_809A104){ R1, R2, R3, R8, R9, R10, R11, R12 };
}

/* r5 work struct: current scroll/slide position of the BugFrag trader screen */
#define TRADER_SCREEN_POS_OFFSET 0x74
#define TRADER_SCREEN_POS_STEP 2
#define TRADER_SCREEN_POS_MAX 0x20

/* Draw the BugFrag trader screen, advancing its slide-in by one step unless the
 * chatbox holds it (flag 0x80 set while flag 8 is clear).
 * Returns 0 once the slide has reached its end, 1 otherwise. */
static u32 update_bugfrag_trader_screen(u32 work) {
    u32 *pos_addr = G(u32, work + TRADER_SCREEN_POS_OFFSET);

    if (!call_chatbox_mask_eFlags2009F38_sub_809A104(8) || call_chatbox_mask_eFlags2009F38_sub_809A104(0x80)) {
        u32 pos = *pos_addr + TRADER_SCREEN_POS_STEP;
        *pos_addr = pos;

        if ((s32)pos >= TRADER_SCREEN_POS_MAX) {
            /* clamp to the final position and report that the slide is done */
            *pos_addr = TRADER_SCREEN_POS_MAX;
            call_ow_bugfragTraderDrawScreen_sub_809A104(*pos_addr, work);
            return 0;
        }
    }

    call_ow_bugfragTraderDrawScreen_sub_809A104(*pos_addr, work);
    return 1;
}

/* ow_bugfragTraderSlideInTick_809A104(r5 = work struct) -> Z set when the slide has finished */
Next ow_bugfragTraderSlideInTick_809A104(void) {
    R0 = update_bugfrag_trader_screen(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809A138 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlagFromImmediate_result_sub_809A138;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_809A138 call_TestEventFlagFromImmediate_sub_809A138(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_809A138){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2, r4, r5, r6, r7; } call_gameState_getProtectedBugfrags_803D0F4_result_sub_809A138;
/* register form: generated wrapper: gameState_getProtectedBugfrags_803D0F4 has no typed C interface yet */
static inline call_gameState_getProtectedBugfrags_803D0F4_result_sub_809A138 call_gameState_getProtectedBugfrags_803D0F4_sub_809A138(void) {
    GUEST_CALL(gameState_getProtectedBugfrags_803D0F4);
    return (call_gameState_getProtectedBugfrags_803D0F4_result_sub_809A138){ R0, R2, R4, R5, R6, R7 };
}

void load_two_compressed_assets(void);
/* generated wrapper: loadTwoCompressedAssets calls its typed function load_two_compressed_assets directly (C values, no guest registers) */
static inline void call_loadTwoCompressedAssets(void) {
    load_two_compressed_assets();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_809A138(void) {
    reset_entity_records();
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_809A138;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_809A138 call_battle_spawnEStructRecordsFromTable_80465A0_sub_809A138(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result_sub_809A138){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_setFieldsInThreeTableEntries_811980C_result_sub_809A138;
/* register form: generated wrapper: setFieldsInThreeTableEntries_811980C has no typed C interface yet */
static inline call_setFieldsInThreeTableEntries_811980C_result_sub_809A138 call_setFieldsInThreeTableEntries_811980C_sub_809A138(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(setFieldsInThreeTableEntries_811980C);
    return (call_setFieldsInThreeTableEntries_811980C_result_sub_809A138){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_sprite_setPositionForIdRange3_8119854_result_sub_809A138;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_sub_809A138 call_sprite_setPositionForIdRange3_8119854_sub_809A138(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_sub_809A138){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlagFromImmediate_result_sub_809A138;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_sub_809A138 call_ClearEventFlagFromImmediate_sub_809A138(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_sub_809A138){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; } call_ow_bugfragTraderDrawScreen_result_sub_809A138;
/* register form: generated wrapper: ow_bugfragTraderDrawScreen has no typed C interface yet */
static inline call_ow_bugfragTraderDrawScreen_result_sub_809A138 call_ow_bugfragTraderDrawScreen_sub_809A138(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ow_bugfragTraderDrawScreen);
    return (call_ow_bugfragTraderDrawScreen_result_sub_809A138){ R1, R2, R3, R8, R9, R10, R11, R12 };
}

/* Fields of the bugfrag trader's work area (r5). */
enum {
    TRADER_STATE         = 0x04,  /* u8: current menu state */
    TRADER_TIMER         = 0x0C,  /* s32: frames left in the countdown */
    TRADER_SHOWN_FRAGS   = 0x70,  /* u32: bugfrag count shown on screen */
    TRADER_SCREEN_ARG    = 0x74,  /* u32: argument for the screen drawing */
    TRADER_TABLE_VALUE_A = 0x7C,
    TRADER_TABLE_VALUE_B = 0x80
};

/* BIOS Div (svc 6): returns the remainder of numerator / denominator. */
static u32 bios_div_remainder(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R1;
}

/* Advance the trader while EVENT_F6 is set: first run the countdown, ticking
 * the shown bugfrag count down every 4th frame; once it has expired, resync the
 * count and, if EVENT_F5 is set, set up the next screen.
 * Returns 0 after that setup, 1 after drawing the trader screen. */
static u32 update_bugfrag_trader(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *trader) {
    if (!call_TestEventFlagFromImmediate_sub_809A138(EVENT_F6 >> 8, EVENT_F6 & 0xFF).z) {
        s32 timer = trader->unk_0C;

        if (timer > 0) {
            u32 frames_left = timer - 1;

            trader->unk_0C = frames_left;
            if (bios_div_remainder(frames_left, 4) == 0)
                trader->unk_70 = trader->unk_70 - 1;
        } else {
            trader->unk_70 = call_gameState_getProtectedBugfrags_803D0F4_sub_809A138().r0;

            if (!call_TestEventFlagFromImmediate_sub_809A138(EVENT_F5 >> 8, EVENT_F5 & 0xFF).z) {
                trader->unk_04 = 0x20;
                call_loadTwoCompressedAssets();
                call_battle_resetEStructRecords_8046664_sub_809A138();
                call_battle_spawnEStructRecordsFromTable_80465A0_sub_809A138(A_byte_8099E90);
                call_setFieldsInThreeTableEntries_811980C_sub_809A138(trader->unk_7C,
                                                          trader->unk_80,
                                                          0, 0);
                call_sprite_setPositionForIdRange3_8119854_sub_809A138(0xFFFFFFD0, 0x58, 0);
                call_ClearEventFlagFromImmediate_sub_809A138(EVENT_F6 >> 8, EVENT_F6 & 0xFF);
                return 0;
            }
        }
    }

    call_ow_bugfragTraderDrawScreen_sub_809A138(trader->unk_74, (u32)(uintptr_t)trader);
    return 1;
}

/* sub_809A138(r5 = trader work area) -> nz */
Next sub_809A138(void) {
    R0 = update_bugfrag_trader(G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTrader_slideInFrame_809A1B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_sprite_setPositionForIdRange3_8119854_result_sub_809A1B4;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_sub_809A1B4 call_sprite_setPositionForIdRange3_8119854_sub_809A1B4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_sub_809A1B4){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_sub_809A1B4;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_sub_809A1B4 call_entity_runAllUpdateHandlers_80465BC_sub_809A1B4(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_sub_809A1B4){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_sub_809A1B4;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_sub_809A1B4 call_battle_updateEStructSprites_80465F8_sub_809A1B4(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_sub_809A1B4){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r5, r8, r9, r10, r11, r12; } call_ow_bugfragTraderDrawScreen_result_sub_809A1B4;
/* register form: generated wrapper: ow_bugfragTraderDrawScreen has no typed C interface yet */
static inline call_ow_bugfragTraderDrawScreen_result_sub_809A1B4 call_ow_bugfragTraderDrawScreen_sub_809A1B4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ow_bugfragTraderDrawScreen);
    return (call_ow_bugfragTraderDrawScreen_result_sub_809A1B4){ R2, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_sub_809A1B4;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_809A1B4 call_TestEventFlagFromImmediate_sub_809A1B4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_809A1B4){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* One frame of the screen's slide-in.
 * Advances the slide counter by 0x10 (capped at 0x60), moves the sprites along with it,
 * updates the entities and redraws the Bugfrag Trader screen.
 * Returns true if event flag EVENT_F5 is set. */
static bool update_bugfrag_trader_slide(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *trader, Toolkit *toolkit) {
    u32 slide = (u32)trader->unk_04 + 0x10;

    if (slide > 0x60) {
        /* Past the end of the slide: reload two trader fields and hold at the end position */
        Chatbox *data = toolkit->ChatboxPtr;
        trader->unk_06 = data->TextParam1;
        trader->unk_05 = data->TextParam2;
        slide = 0x60;
    }
    trader->unk_04 = slide;

    /* x follows the slide, y is fixed */
    call_sprite_setPositionForIdRange3_8119854_sub_809A1B4(slide - 0x30, 0x58, 0);
    call_entity_runAllUpdateHandlers_80465BC_sub_809A1B4();
    call_battle_updateEStructSprites_80465F8_sub_809A1B4();
    call_ow_bugfragTraderDrawScreen_sub_809A1B4(trader->unk_74, (u32)(uintptr_t)trader);

    return !call_TestEventFlagFromImmediate_sub_809A1B4(EVENT_F5 >> 8, EVENT_F5 & 0xFF).z;
}

/* ow_bugfragTrader_slideInFrame_809A1B4(r5 = trader state, r10 = toolkit) -> Z clear if EVENT_F5 is set */
Next ow_bugfragTrader_slideInFrame_809A1B4(void) {
    R0 = update_bugfrag_trader_slide(G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTraderSlideOutStep_809A1FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_sprite_setPositionForIdRange3_8119854_result_sub_809A1FC;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_sub_809A1FC call_sprite_setPositionForIdRange3_8119854_sub_809A1FC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_sub_809A1FC){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_sub_809A1FC;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_sub_809A1FC call_entity_runAllUpdateHandlers_80465BC_sub_809A1FC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_sub_809A1FC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_updateEStructSprites_80465F8_result_sub_809A1FC;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_sub_809A1FC call_battle_updateEStructSprites_80465F8_sub_809A1FC(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_sub_809A1FC){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_809A1FC(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_gameState_getProtectedBugfrags_803D0F4_result_sub_809A1FC;
/* register form: generated wrapper: gameState_getProtectedBugfrags_803D0F4 has no typed C interface yet */
static inline call_gameState_getProtectedBugfrags_803D0F4_result_sub_809A1FC call_gameState_getProtectedBugfrags_803D0F4_sub_809A1FC(void) {
    GUEST_CALL(gameState_getProtectedBugfrags_803D0F4);
    return (call_gameState_getProtectedBugfrags_803D0F4_result_sub_809A1FC){ R0, R1, R2, R3, R4, R5, R6 };
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C_sub_809A1FC(void) {
    return chatbox_get_state();
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; } call_ow_bugfragTraderDrawScreen_result_sub_809A1FC;
/* register form: generated wrapper: ow_bugfragTraderDrawScreen has no typed C interface yet */
static inline call_ow_bugfragTraderDrawScreen_result_sub_809A1FC call_ow_bugfragTraderDrawScreen_sub_809A1FC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ow_bugfragTraderDrawScreen);
    return (call_ow_bugfragTraderDrawScreen_result_sub_809A1FC){ R1, R2, R3, R8, R9, R10, R11, R12 };
}

/* Fields of the trader screen's state object (r5) */
#define TRADER_SLIDE_OFFSET  0x04  /* u8: remaining slide-in distance of the sprites */
#define TRADER_CANNOT_TRADE  0x09  /* u8: 1 = enough bugfrags and the chatbox is idle clears nothing; passed on to the screen drawer */
#define TRADER_SCREEN_ARG_sub_809A1FC    0x74  /* u32: argument for ow_bugfragTraderDrawScreen */

#define TRADER_SLIDE_STEP     0x10
#define TRADER_SPRITE_BASE_X  (-0x30)
#define TRADER_SPRITE_Y       0x58
#define TRADER_MIN_BUGFRAGS   10

/* Per-frame update of the bugfrag trader screen.
 * Returns 0 if chatbox flag 8 is set, 1 otherwise. */
static u32 update_bugfrag_trader_screen_sub_809A1FC(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *trader) {
    /* Slide the sprites toward their resting position, stopping at 0. */
    s32 slide = trader->unk_04 - TRADER_SLIDE_STEP;
    if (slide < 0)
        slide = 0;
    trader->unk_04 = slide;
    call_sprite_setPositionForIdRange3_8119854_sub_809A1FC(slide + TRADER_SPRITE_BASE_X, TRADER_SPRITE_Y, 0);

    call_entity_runAllUpdateHandlers_80465BC_sub_809A1FC();
    call_battle_updateEStructSprites_80465F8_sub_809A1FC();

    if (call_chatbox_mask_eFlags2009F38_sub_809A1FC(8)) {
        /* Flag clear: just redraw, leaving the state byte as it is. */
        call_ow_bugfragTraderDrawScreen_sub_809A1FC(trader->unk_74, (uintptr_t)trader);
        return 1;
    }

    /* The state byte is set only with at least 10 bugfrags and chatbox state 0. */
    s32 bugfrags = call_gameState_getProtectedBugfrags_803D0F4_sub_809A1FC().r0;
    if (bugfrags >= TRADER_MIN_BUGFRAGS && call_chatbox_GetState_8045F4C_sub_809A1FC() == 0) {
        trader->unk_09 = 1;
        call_ow_bugfragTraderDrawScreen_sub_809A1FC(trader->unk_74, (uintptr_t)trader);
    } else {
        trader->unk_09 = 0;
        call_ow_bugfragTraderDrawScreen_sub_809A1FC(trader->unk_74, (uintptr_t)trader);
    }
    return 0;
}

/* ow_bugfragTraderSlideOutStep_809A1FC(r5 = trader screen state) -> nz (Z set when chatbox flag 8 is set) */
Next ow_bugfragTraderSlideOutStep_809A1FC(void) {
    R0 = update_bugfrag_trader_screen_sub_809A1FC(G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── event_playPetEffectAndReloadGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r10; bool v; } call_doPETEffect_8033fc0_result_event_playPetEffectAndReloadGfx;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result_event_playPetEffectAndReloadGfx call_doPETEffect_8033fc0_event_playPetEffectAndReloadGfx(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result_event_playPetEffectAndReloadGfx){ R3, R4, R5, R6, R7, R10, OVERFLOW_FLAG() };
}

/* register form: generated wrapper: copyMemory_8001850 has no typed C interface yet */
static inline void call_copyMemory_8001850(void) {
    GUEST_CALL(copyMemory_8001850);
}

typedef struct { u32 r2, r3, r5, r7; bool c, v; } call_gfxTransfer_8033978_result;
/* register form: generated wrapper: gfxTransfer_8033978 has no typed C interface yet */
static inline call_gfxTransfer_8033978_result call_gfxTransfer_8033978(void) {
    GUEST_CALL(gfxTransfer_8033978);
    return (call_gfxTransfer_8033978_result){ R2, R3, R5, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_scenario_initEffectState_8003962_result;
/* register form: generated wrapper: scenario_initEffectState_8003962 has no typed C interface yet */
static inline call_scenario_initEffectState_8003962_result call_scenario_initEffectState_8003962(void) {
    GUEST_CALL(scenario_initEffectState_8003962);
    return (call_scenario_initEffectState_8003962_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_zeroFill_8003AB2_result_event_playPetEffectAndReloadGfx;
/* register form: generated wrapper: zeroFill_8003AB2 has no typed C interface yet */
static inline call_zeroFill_8003AB2_result_event_playPetEffectAndReloadGfx call_zeroFill_8003AB2(void) {
    GUEST_CALL(zeroFill_8003AB2);
    return (call_zeroFill_8003AB2_result_event_playPetEffectAndReloadGfx){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: scenario_ClearEffectActiveFlag_800399A has no typed C interface yet */
static inline void call_scenario_ClearEffectActiveFlag_800399A(void) {
    GUEST_CALL(scenario_ClearEffectActiveFlag_800399A);
}

typedef struct { u32 r1; } call_event_ackNewFlagByte_8003AEA_result;
/* register form: generated wrapper: event_ackNewFlagByte_8003AEA has no typed C interface yet */
static inline call_event_ackNewFlagByte_8003AEA_result call_event_ackNewFlagByte_8003AEA(void) {
    GUEST_CALL(event_ackNewFlagByte_8003AEA);
    return (call_event_ackNewFlagByte_8003AEA_result){ R1 };
}

/* event_playPetEffectAndReloadGfx: 0809A260-0809A2DC THUMB, bn6f asm28_0.s:1346
 * Plays a PET effect, reloads the effect graphics, and clears the effect state.
 * r2 is the effect argument that doPETEffect receives. */
static void play_pet_effect_and_reload_gfx(u32 effect_id) {
    call_doPETEffect_8033fc0_event_playPetEffectAndReloadGfx(1, effect_id);
    call_copyMemory_8001850();
    call_gfxTransfer_8033978();
    call_scenario_initEffectState_8003962();
    call_zeroFill_8003AB2();
    call_scenario_ClearEffectActiveFlag_800399A();
    call_event_ackNewFlagByte_8003AEA();
}

/* Result of the table lookup at sub_809A284. Every register the code after the
 * label leaves behind is carried here so the adapter can write it. */
typedef struct {
    u32 value;      /* r1: table value on a match, otherwise the key itself */
    u32 entry;      /* r2: address of the matching entry, or one past the table */
    u32 offset;     /* r4: byte offset of the matching entry, or 0x30 */
    u32 game_state; /* r3: the toolkit's game-state pointer (unchanged) */
} PetEffectLookup;

/* sub_809A284 (entered mid-function): read the game-state key (bytes 4 and 5 of the
 * game state, high byte first) and scan the 6-entry table at byte_809A2AC
 * (8 bytes per entry: a u32 key, then a u8 value). */
static PetEffectLookup lookup_pet_effect_value(void) {
    PetEffectLookup result = {0};
    GameState *game_state = eToolkit.GameStatePtr;
    u32 key = (game_state->MapGroup << 8) | game_state->MapNumber;
    const Rec_byte_809A2AC *entry = byte_809A2AC;
    u32 offset = 0;

    result.game_state = (uintptr_t)game_state;
    while (offset < 0x30) {
        if (entry->unk_00 == key) {
            result.value = entry->unk_04;
            result.entry = (u32)(uintptr_t)entry;
            result.offset = offset;
            return result;
        }
        entry += 1;
        offset += 8;
    }
    /* No match: the loop ran past the end of the table. */
    result.value = key;
    result.entry = (u32)(uintptr_t)entry;
    result.offset = offset;
    return result;
}

/* Head entry: the original ends with mov r0, #0 and pop {r4-r7, pc}. */
Next event_playPetEffectAndReloadGfx(void) {
    play_pet_effect_and_reload_gfx(R2);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* Mid-function entry: nothing was pushed for this entry, and the code after the label
 * ends with mov pc, lr, so it returns with RETURN_TO_CALLER(). Every exit ends on an
 * equal comparison (Z set), so the flags are set from an equal compare. */
Next sub_809A284(void) {
    PetEffectLookup found = lookup_pet_effect_value();
    R1 = found.value;
    R2 = found.entry;
    R3 = found.game_state;
    R4 = found.offset;
    SET_FLAGS_CMP(found.offset, found.offset);
    RETURN_TO_CALLER();
}

/* ── screen_loadInitGraphics_809A2DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_decompAndCopyData_result_sub_809A2DC;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_sub_809A2DC call_decompAndCopyData_sub_809A2DC(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_sub_809A2DC){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Load this screen's graphics from its init-refs list: 0x20 bytes into the
 * work-RAM buffer at unk_3001B20 and 0x220 bytes into VRAM at 0x600D000. */
static void load_init_graphics(void) {
    call_decompAndCopyData_sub_809A2DC(A_byte_809A2EC);
}

/* screen_loadInitGraphics_809A2DC() -> r1, r2, r3 as left by decompAndCopyData; r5 unchanged */
Next screen_loadInitGraphics_809A2DC(void) {
    load_init_graphics();
    RETURN_TO_CALLER();
}

/* ── loadTwoCompressedAssets ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result_loadTwoCompressedAssets;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_loadTwoCompressedAssets call_decompAndCopyData_loadTwoCompressedAssets(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_loadTwoCompressedAssets){ R2, R3, R4, R5, R6, R7 };
}

/* Decompress the two compressed assets listed in initRefs_809A318
 * (comp_86C7980 and comp_86C73D8) and copy each to its destination. */
void load_two_compressed_assets(void) {
    call_decompAndCopyData_loadTwoCompressedAssets(A_initRefs_809A318);
}

/* loadTwoCompressedAssets() */
Next loadTwoCompressedAssets(void) {
    load_two_compressed_assets();
    RETURN_TO_CALLER();
}

/* ── sub_809A334 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_decompAndCopyData_result_sub_809A334;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_sub_809A334 call_decompAndCopyData_sub_809A334(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_sub_809A334){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Load the bug-fragment trader's graphics. The init table at initRefs_809A344
 * holds two {source, destination, size} records, NULL-terminated, which
 * decompAndCopyData processes. */
static void load_bug_frag_trader_graphics(void) {
    call_decompAndCopyData_sub_809A334(A_initRefs_809A344);
}

/* sub_809A334(): no arguments. The callee's r1-r3 and flags are left as the
 * wrapper's call leaves them, and RETURN_TO_CALLER restores the caller's lr. */
Next sub_809A334(void) {
    load_bug_frag_trader_graphics();
    RETURN_TO_CALLER();
}

/* ── ow_bugfragTraderDrawScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R6, R7 };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draw the Bugfrag Trader screen: copy its two background tile blocks and render its text.
 * `column` is the left tile column of the layout; `object` is the caller's work struct (r5). */
void draw_bugfrag_trader_screen(u32 column, Rec_update_bugfrag_trader_screen_sub_809A1FC_trader *object, Toolkit *toolkit) {
    S200A220 *unk200a220 = toolkit->Unk200a220_Ptr;
    unk200a220->Unk_08 = object->unk_70;

    /* 9x5 tile panel at the top of the screen */
    call_CopyBackgroundTiles(column, 0, 0, A_bugFragTraderTilemap_86C54D4, 9, 5);

    /* 7x2 tile label, one column in and two rows down */
    call_CopyBackgroundTiles(column + 1, 2, 0, A_byte_8099E5C, 7, 2);

    /* The trader's text, drawn with the 86A5D60 font */
    call_renderTextGfx_8045F8C(A_TextScriptChipTrader86C580C, 0x40, A_unk_200EF40, 0x600D400,
                               7, 1, A_textFontGlyphTiles_86A5D60, 4);
}

/* ow_bugfragTraderDrawScreen(r0 = tile column, r5 = work struct, r10 = toolkit) */
Next ow_bugfragTraderDrawScreen(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_bugfrag_trader_screen(R0, G(Rec_update_bugfrag_trader_screen_sub_809A1FC_trader, R5), G(Toolkit, R10));
    R4 = saved_r4;   /* the calls load their arguments into r4-r7; the original restores them */
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_809A3BC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; Rec_sub_809A334_result_r5 *r5; bool c, v; } call_sub_809A334_result;
/* register form: generated wrapper: sub_809A334 has no typed C interface yet */
static inline call_sub_809A334_result call_sub_809A334(void) {
    GUEST_CALL(sub_809A334);
    return (call_sub_809A334_result){ R1, R2, R3, G(Rec_sub_809A334_result_r5, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_809A334 may change the object pointer in r5, so the store goes through
 * the r5 it returns. Writes 0x20 to field +0x74 and returns 0 (the original's r0). */
static u32 set_object_state_after_update(void) {
    call_sub_809A334_result update = call_sub_809A334();
    update.r5->unk_74 = 0x20;
    return 0;
}

/* sub_809A3BC: r5 = object -> r0 = 0. Flags: nz from r0, c and v as left by sub_809A334. */
Next sub_809A3BC(void) {
    R0 = set_object_state_after_update();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809A3CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_menu_drawTraderTilesAndText_809A80C_result_sub_809A3CC;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_sub_809A3CC call_menu_drawTraderTilesAndText_809A80C_sub_809A3CC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_sub_809A3CC){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Step the trader menu's scroll position down by 2, clamped to a floor of 0x15.
 * Redraws the trader tiles and text either way.
 * Returns 1 if the scroll is still above the floor, else 0. */
static u32 advance_trader_scroll(u32 menu) {
    u32 scroll = LD32(menu + 0x74) - 2;
    ST32(menu + 0x74, scroll);

    if ((s32)scroll > 0x15) {
        call_menu_drawTraderTilesAndText_809A80C_sub_809A3CC(scroll, menu);
        return 1;
    }

    scroll = 0x15;
    ST32(menu + 0x74, scroll);
    call_menu_drawTraderTilesAndText_809A80C_sub_809A3CC(scroll, menu);
    return 0;
}

/* sub_809A3CC(r5 = menu) -> r0 (0 or 1), flags from the r0 result */
Next sub_809A3CC(void) {
    R0 = advance_trader_scroll(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809A3EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_chatbox_runScript_result_sub_809A3EC;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_sub_809A3EC call_chatbox_runScript_sub_809A3EC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_sub_809A3EC){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_menu_drawTraderTilesAndText_809A80C_result_sub_809A3EC;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_sub_809A3EC call_menu_drawTraderTilesAndText_809A80C_sub_809A3EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_sub_809A3EC){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start the trader chat for the battle object in r5: run its chat script,
 * then draw the trader tiles and text using the object's field at +0x74. */
static void start_trader_chat(u32 battleObject) {
    u32 scriptIdx = LD32(battleObject + 8);
    call_chatbox_runScript_sub_809A3EC(A_TextScriptChipTrader86C580C, scriptIdx);

    u32 traderData = LD32(battleObject + 0x74);
    call_menu_drawTraderTilesAndText_809A80C_sub_809A3EC(traderData, battleObject);
}

/* sub_809A3EC(r5 = battle object) -> r0 = 0 (original returns 0 with Z set) */
Next sub_809A3EC(void) {
    start_trader_chat(R5);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809A404 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_menu_drawTraderTilesAndText_809A80C_result_sub_809A404;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_sub_809A404 call_menu_drawTraderTilesAndText_809A80C_sub_809A404(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_sub_809A404){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_809A404;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_809A404 call_chatbox_mask_eFlags2009F38_sub_809A404(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_809A404){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; } call_chatbox_GetState_8045F4C_result_sub_809A404;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_sub_809A404 call_chatbox_GetState_8045F4C_sub_809A404(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_sub_809A404){ R0, R1 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_chatbox_runScript_result_sub_809A404;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_sub_809A404 call_chatbox_runScript_sub_809A404(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_sub_809A404){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r3; bool c, v; } call_ClearEventFlagFromImmediate_result_sub_809A404;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_sub_809A404 call_ClearEventFlagFromImmediate_sub_809A404(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_sub_809A404){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Trader chip prompt: each tick redraws the trader tiles, then checks the chatbox mask
 * for flag 8. If it is clear, the prompt is done and returns 1. If the chatbox is idle,
 * it starts the trader's chip script, sets flag 0x17/0x25, marks the object's state as
 * active, and returns 0. If the chatbox is busy, it clears the object's flag byte and
 * returns 0. */
static u32 trader_chip_tick(u32 obj) {
    call_menu_drawTraderTilesAndText_809A80C_sub_809A404(LD32(obj + 0x74), obj);

    if (call_chatbox_mask_eFlags2009F38_sub_809A404(8).z)
        return 1;

    if (call_chatbox_GetState_8045F4C_sub_809A404().r0 != 0) {
        ST8(obj + 9, 0);
        return 0;
    }

    call_chatbox_runScript_sub_809A404(A_TextScriptChipTrader86C580C, 0x33);
    call_ClearEventFlagFromImmediate_sub_809A404(0x17, 0x25);
    ST32(obj + 0x84, 8);
    ST8(obj + 9, 1);
    return 0;
}

/* sub_809A404(r5 = trader object) -> r0 = 1 when done, 0 while still running */
Next sub_809A404(void) {
    R0 = trader_chip_tick(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809A44C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_menu_drawTraderTilesAndText_809A80C_result_sub_809A44C;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_sub_809A44C call_menu_drawTraderTilesAndText_809A80C_sub_809A44C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_sub_809A44C){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_sub_809A44C;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_809A44C call_TestEventFlagFromImmediate_sub_809A44C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_809A44C){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_809A44C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_809A44C call_PlaySoundEffect_sub_809A44C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_809A44C){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_chatbox_8040818_result;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result call_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result){ R1, R2 };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_809A44C;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_809A44C call_chatbox_mask_eFlags2009F38_sub_809A44C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_809A44C){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void set_chatbox_var4c_from_table(Rec_chip_trader_menu_step_traderObj *base);
/* generated wrapper: chatbox_setVar4CFromTable calls its typed function set_chatbox_var4c_from_table directly (C values, no guest registers) */
static inline void call_chatbox_setVar4CFromTable(Rec_chip_trader_menu_step_traderObj *base) {
    set_chatbox_var4c_from_table(base);
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_chatbox_runScript_result_sub_809A44C;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_sub_809A44C call_chatbox_runScript_sub_809A44C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_sub_809A44C){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chip trader menu step (sub_809A44C).
 * Returns 0 when the menu consumed the frame (B pressed, or the chatbox
 * dialogue was started), 1 when the trader is idle and nothing was shown. */
#define EVENT_1725_FLAG_ARG0 0x17   /* movflag EVENT_1725: r0 */
#define EVENT_1725_FLAG_ARG1 0x25   /* movflag EVENT_1725: r1 */
#define TRADER_ANIM_COUNTDOWN 0x84  /* countdown counter in the trader object */
#define TRADER_CHATBOX_SAVE   0x88  /* chatbox pointer saved in the trader object */
#define TRADER_TALK_STATE     9     /* byte flag set while the trader talks */
#define JOYPAD_BUTTON_B_BIT   0x02  /* bit 1 of the pad byte at offset 2 */
#define CHATBOX_IDLE_FLAG     8     /* chatbox_mask_eFlags2009F38 argument */

static u32 chip_trader_menu_step(Rec_chip_trader_menu_step_traderObj *traderObj) {
    /* Draw the trader tiles and text. The next sound call uses the r2 this leaves. */
    call_menu_drawTraderTilesAndText_809A80C_result_sub_809A44C drawn =
        call_menu_drawTraderTilesAndText_809A80C_sub_809A44C(traderObj->unk_74, (u32)(uintptr_t)traderObj);

    call_TestEventFlagFromImmediate_result_sub_809A44C flag =
        call_TestEventFlagFromImmediate_sub_809A44C(EVENT_1725_FLAG_ARG0, EVENT_1725_FLAG_ARG1);

    /* Event flag is set: the trader menu is active. */
    if (!flag.z) {
        /* Count down the pending-input counter if it is not already zero. */
        u32 countdown = traderObj->unk_84;
        if (countdown != 0)
            traderObj->unk_84 = countdown - 1;

        /* B pressed: play the cancel sound and open the chatbox. */
        Joypad *joypad = eToolkit.JoypadPtr;
        if (LD8((u32)(uintptr_t)joypad + 2) & JOYPAD_BUTTON_B_BIT) {
            traderObj->unk_09 = 1;
            call_PlaySoundEffect_sub_809A44C(SOUND_UNSELECT_68, drawn.r2);
            call_chatbox_8040818();
            return 0;
        }
    }

    /* Chatbox busy flag clear: nothing to say, the trader is idle. */
    if (call_chatbox_mask_eFlags2009F38_sub_809A44C(CHATBOX_IDLE_FLAG).z)
        return 1;

    /* Start the chip trader dialogue script. */
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    traderObj->unk_88 = chatbox->TextParam1;
    call_chatbox_setVar4CFromTable(traderObj);
    call_chatbox_runScript_sub_809A44C(A_TextScriptChipTrader86C580C, 0x35);
    traderObj->unk_09 = 0;
    return 0;
}

/* sub_809A44C: r5 = trader object. Returns r0 = 0 or 1 with flags set from it. */
Next sub_809A44C(void) {
    R0 = chip_trader_menu_step(G(Rec_chip_trader_menu_step_traderObj, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809A4B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_809A4B8;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_809A4B8 call_chatbox_mask_eFlags2009F38_sub_809A4B8(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_809A4B8){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_menu_drawTraderTilesAndText_809A80C_result_sub_809A4B8;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_sub_809A4B8 call_menu_drawTraderTilesAndText_809A80C_sub_809A4B8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_sub_809A4B8){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Trader menu step counter lives at +0x74 of the menu object (r5). */
#define TRADER_MENU_TIMER      0x74
#define TRADER_MENU_TIMER_STEP 2
#define TRADER_MENU_TIMER_END  0x20

/* Advances the trader menu by one step and draws it. The counter moves forward unless
 * flag 0x80 is set while flag 0x08 is clear, in which case the current frame is only
 * redrawn. Once the counter reaches its end value it is clamped there and the menu is
 * finished.
 * Returns 0 when finished, 1 while still running. */
static u32 update_trader_menu(u32 menu) {
    bool hold_frame = false;

    if (call_chatbox_mask_eFlags2009F38_sub_809A4B8(0x08).z) {        /* flag 0x08 clear */
        hold_frame = !call_chatbox_mask_eFlags2009F38_sub_809A4B8(0x80).z;  /* flag 0x80 set */
    }

    if (!hold_frame) {
        u32 timer = LD32(menu + TRADER_MENU_TIMER) + TRADER_MENU_TIMER_STEP;
        ST32(menu + TRADER_MENU_TIMER, timer);

        if ((s32)timer >= TRADER_MENU_TIMER_END) {
            ST32(menu + TRADER_MENU_TIMER, TRADER_MENU_TIMER_END);
            call_menu_drawTraderTilesAndText_809A80C_sub_809A4B8(TRADER_MENU_TIMER_END, menu);
            return 0;
        }
    }

    call_menu_drawTraderTilesAndText_809A80C_sub_809A4B8(LD32(menu + TRADER_MENU_TIMER), menu);
    return 1;
}

/* sub_809A4B8(r5 = menu object) -> r0 = 1 while running, 0 when finished */
Next sub_809A4B8(void) {
    R0 = update_trader_menu(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── mysteryData_clearFlagsAndInitEffects_809A4EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_ClearEventFlagFromImmediate_result_mysteryData_clearFlagsAndInitEffects_809A4EC;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_mysteryData_clearFlagsAndInitEffects_809A4EC call_ClearEventFlagFromImmediate_mysteryData_clearFlagsAndInitEffects_809A4EC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_mysteryData_clearFlagsAndInitEffects_809A4EC){ R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; bool v; } call_doPETEffect_8033fc0_result_mysteryData_clearFlagsAndInitEffects_809A4EC;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result_mysteryData_clearFlagsAndInitEffects_809A4EC call_doPETEffect_8033fc0_mysteryData_clearFlagsAndInitEffects_809A4EC(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result_mysteryData_clearFlagsAndInitEffects_809A4EC){ R3, R4, R5, R6, R7, R10, OVERFLOW_FLAG() };
}

void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850_mysteryData_clearFlagsAndInitEffects_809A4EC(void) {
    copy_init_data_blocks();
}

void load_map_gfx(void);
/* generated wrapper: gfxTransfer_8033978 calls its typed function load_map_gfx directly (C values, no guest registers) */
static inline void call_gfxTransfer_8033978_mysteryData_clearFlagsAndInitEffects_809A4EC(void) {
    load_map_gfx();
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_mysteryData_clearFlagsAndInitEffects_809A4EC(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_mysteryData_clearFlagsAndInitEffects_809A4EC(void) {
    init_struct_2001010();
}

void clear_effect_active_flag(void);
/* generated wrapper: scenario_ClearEffectActiveFlag_800399A calls its typed function clear_effect_active_flag directly (C values, no guest registers) */
static inline void call_scenario_ClearEffectActiveFlag_800399A_mysteryData_clearFlagsAndInitEffects_809A4EC(void) {
    clear_effect_active_flag();
}

typedef struct { u32 r1; } call_event_ackNewFlagByte_8003AEA_result_mysteryData_clearFlagsAndInitEffects_809A4EC;
/* register form: generated wrapper: event_ackNewFlagByte_8003AEA has no typed C interface yet */
static inline call_event_ackNewFlagByte_8003AEA_result_mysteryData_clearFlagsAndInitEffects_809A4EC call_event_ackNewFlagByte_8003AEA_mysteryData_clearFlagsAndInitEffects_809A4EC(void) {
    GUEST_CALL(event_ackNewFlagByte_8003AEA);
    return (call_event_ackNewFlagByte_8003AEA_result_mysteryData_clearFlagsAndInitEffects_809A4EC){ R1 };
}

/* Clear two event flags, run the PET effect setup, reset the effect state, and
 * acknowledge the new-flag byte. The original ends with r0 = 0. r2 is passed
 * through to doPETEffect_8033fc0 unchanged. */
static u32 mysteryData_clearFlagsAndInitEffects(u32 r2) {
    /* movflag EVENT_F5 */
    call_ClearEventFlagFromImmediate_mysteryData_clearFlagsAndInitEffects_809A4EC(0x00, 0xF5);
    /* movflag EVENT_1725 */
    call_ClearEventFlagFromImmediate_mysteryData_clearFlagsAndInitEffects_809A4EC(0x17, 0x25);

    call_doPETEffect_8033fc0_mysteryData_clearFlagsAndInitEffects_809A4EC(1, r2);
    call_copyMemory_8001850_mysteryData_clearFlagsAndInitEffects_809A4EC();
    call_gfxTransfer_8033978_mysteryData_clearFlagsAndInitEffects_809A4EC();
    call_scenario_initEffectState_8003962_mysteryData_clearFlagsAndInitEffects_809A4EC();
    call_zeroFill_8003AB2_mysteryData_clearFlagsAndInitEffects_809A4EC();
    call_scenario_ClearEffectActiveFlag_800399A_mysteryData_clearFlagsAndInitEffects_809A4EC();
    call_event_ackNewFlagByte_8003AEA_mysteryData_clearFlagsAndInitEffects_809A4EC();

    return 0;
}

/* mysteryData_clearFlagsAndInitEffects_809A4EC: r2 -> r0 */
Next mysteryData_clearFlagsAndInitEffects_809A4EC(void) {
    R0 = mysteryData_clearFlagsAndInitEffects(R2);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809A520 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_menu_drawTraderTilesAndText_809A80C_result_sub_809A520;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_sub_809A520 call_menu_drawTraderTilesAndText_809A80C_sub_809A520(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_sub_809A520){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_809A520;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_809A520 call_chatbox_mask_eFlags2009F38_sub_809A520(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_809A520){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_chatbox_GetState_8045F4C_result_sub_809A520;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_sub_809A520 call_chatbox_GetState_8045F4C_sub_809A520(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_sub_809A520){ R0 };
}

typedef struct { u32 r0, r1, r2, r3; u8 *r4; u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_813D48C_result;
/* register form: generated wrapper: sub_813D48C has no typed C interface yet */
static inline call_sub_813D48C_result call_sub_813D48C(u32 r0, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_813D48C);
    return (call_sub_813D48C_result){ R0, R1, R2, R3, G(u8, R4), R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_GiveChips_result_sub_809A520;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result_sub_809A520 call_GiveChips_sub_809A520(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result_sub_809A520){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_GiveItem_result_sub_809A520;
/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline call_GiveItem_result_sub_809A520 call_GiveItem_sub_809A520(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
    return (call_GiveItem_result_sub_809A520){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_GiveBugfrags_result_sub_809A520;
/* register form: generated wrapper: GiveBugfrags has no typed C interface yet */
static inline call_GiveBugfrags_result_sub_809A520 call_GiveBugfrags_sub_809A520(u32 r0) {
    R0 = r0;
    GUEST_CALL(GiveBugfrags);
    return (call_GiveBugfrags_result_sub_809A520){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_803F798_result_sub_809A520;
/* register form: generated wrapper: sub_803F798 has no typed C interface yet */
static inline call_sub_803F798_result_sub_809A520 call_sub_803F798_sub_809A520(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803F798);
    return (call_sub_803F798_result_sub_809A520){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5, r8, r9, r10, r11, r12; } call_sub_803F9E4_result_sub_809A520;
/* register form: generated wrapper: sub_803F9E4 has no typed C interface yet */
static inline call_sub_803F9E4_result_sub_809A520 call_sub_803F9E4_sub_809A520(u32 r8, u32 r9, u32 r11, u32 r12) {
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_803F9E4);
    return (call_sub_803F9E4_result_sub_809A520){ R1, R2, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r5, r10; bool c, v; } call_PlaySoundEffect_result_sub_809A520;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_809A520 call_PlaySoundEffect_sub_809A520(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_809A520){ R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: get_bugfragTraderCost has no typed C interface yet */
static inline u32 call_get_bugfragTraderCost(u32 r5) {
    R5 = r5;
    GUEST_CALL(get_bugfragTraderCost);
    return R0;
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_chatbox_runScript_result_sub_809A520;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_sub_809A520 call_chatbox_runScript_sub_809A520(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_sub_809A520){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

static u32 divide_trader_cost(u32 cost, u32 divisor, u32 traderType) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = cost;
    R1 = divisor;
    R2 = traderType;
    swi_call(6);
    return R0;
}

/* Wait for the trader prompt, then handle the player's choice and reward. */
static u32 update_bugfrag_trader_sub_809A520(u32 menu, u32 *scriptOffset) {
    call_menu_drawTraderTilesAndText_809A80C_result_sub_809A520 draw =
        call_menu_drawTraderTilesAndText_809A80C_sub_809A520(LD32(menu + 0x74), menu);

    if (call_chatbox_mask_eFlags2009F38_sub_809A520(0x80).z ||
        call_chatbox_mask_eFlags2009F38_sub_809A520(0x20).z)
        return 1;

    if (call_chatbox_GetState_8045F4C_sub_809A520().r0 != 0) {
        call_chatbox_runScript_sub_809A520(A_TextScriptChipTrader86C580C, 0x33);
        ST32(menu + 0x84, 8);
        ST8(menu + 9, 0);
        *scriptOffset = 0x84;
        return 0;
    }

    call_sub_813D48C_result reward =
        call_sub_813D48C(LD32(menu + 0x88), menu, draw.r6,
                         draw.r8, draw.r9, draw.r11, draw.r12);

    if (reward.r0 == 0 || reward.r0 == 2) {
        call_chatbox_runScript_sub_809A520(A_TextScriptChipTrader86C580C, 0x36);
        ST8(menu + 9, 2);
        return 0;
    }

    u32 rewardId = reward.r2;
    u32 rewardScript;
    u32 grantResult = reward.r2;
    u8 *itemList = reward.r4;
    u32 itemIndex = reward.r6;

    switch (reward.r1) {
    case 1: {
        /* Item 0x86 awards every item in the bundle. */
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = rewardId;

        if (rewardId == 0x86) {
            itemList = byte_809A628;
            itemIndex = 0;
        }

        for (;;) {
            u32 item = rewardId;
            if (rewardId == 0x86) {
                item = itemList[itemIndex];
                if (item == 0xFF)
                    break;
            }

            call_GiveItem_result_sub_809A520 given =
                call_GiveItem_sub_809A520(item, 1, menu, reward.r7,
                              reward.r9, reward.r11, reward.r12);
            grantResult = given.r2;
            reward.r8 = given.r8;
            reward.r9 = given.r9;
            reward.r11 = given.r11;
            reward.r12 = given.r12;

            if (rewardId != 0x86)
                break;
            ++itemIndex;
        }

        rewardScript = 0x38;
        break;
    }

    case 2: {
        /* The reward value is the number of BugFrags. */
        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = rewardId;
        grantResult = call_GiveBugfrags_sub_809A520(rewardId).r2;
        rewardScript = 0x39;
        break;
    }

    default: {
        /* Keep the chip and its code for the reward display. */
        u32 chipCode = reward.r3;
        ST32(menu + 0x7C, rewardId);
        ST32(menu + 0x80, chipCode);

        Chatbox *chatbox = eToolkit.ChatboxPtr;
        chatbox->TextParam1 = rewardId;
        chatbox->TextParam2 = chipCode;
        grantResult = call_GiveChips_sub_809A520(rewardId, chipCode, 1).r2;
        rewardScript = 0x37;
        break;
    }
    }

    ST32(menu + 0x8C, rewardScript);

    /* Record the current map before committing the trade. */
    GameState *gameState = eToolkit.GameStatePtr;
    ST16((u32)(uintptr_t)gameState + oGameState_LastMapGroup,
         gameState->MapId);

    call_sub_803F798_result_sub_809A520 saved =
        call_sub_803F798_sub_809A520(0x8C, grantResult, (u32)(uintptr_t)gameState, (u32)(uintptr_t)itemList, menu,
                         itemIndex, reward.r7, reward.r8, reward.r9,
                         reward.r11, reward.r12);
    call_sub_803F9E4_result_sub_809A520 committed =
        call_sub_803F9E4_sub_809A520(saved.r8, saved.r9, saved.r11, saved.r12);

    menu = committed.r5;
    ST8(menu + 9, 1);
    call_PlaySoundEffect_sub_809A520(SOUND_UNK_8A, saved.r2);

    /* Initialize the trader animation and cost display. */
    u32 cost = call_get_bugfragTraderCost(menu);
    ST16(menu + 0x1A, cost);

    u32 traderType = LD32(menu + 0x88);
    ST16(menu + 0x0E, off_809A624[traderType]);
    ST16(menu + 0x0C, 10);

    u32 tens = divide_trader_cost(cost, 10, traderType);
    ST8(menu + 0x0F, tens);
    return 0;
}

Next sub_809A520(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = update_bugfrag_trader_sub_809A520(R5, &R1);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── init_stepCountdownAndSceneSetup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlagFromImmediate_result_init_stepCountdownAndSceneSetup;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_init_stepCountdownAndSceneSetup call_TestEventFlagFromImmediate_init_stepCountdownAndSceneSetup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_init_stepCountdownAndSceneSetup){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_bugFrag_getStoredValue_802D15E_result;
/* register form: generated wrapper: bugFrag_getStoredValue_802D15E has no typed C interface yet */
static inline call_bugFrag_getStoredValue_802D15E_result call_bugFrag_getStoredValue_802D15E(void) {
    GUEST_CALL(bugFrag_getStoredValue_802D15E);
    return (call_bugFrag_getStoredValue_802D15E_result){ R0 };
}

void load_two_compressed_assets(void);
/* generated wrapper: loadTwoCompressedAssets calls its typed function load_two_compressed_assets directly (C values, no guest registers) */
static inline void call_loadTwoCompressedAssets_init_stepCountdownAndSceneSetup(void) {
    load_two_compressed_assets();
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_init_stepCountdownAndSceneSetup(void) {
    reset_entity_records();
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result call_battle_spawnEStructRecordsFromTable_80465A0_init_stepCountdownAndSceneSetup(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_setFieldsInThreeTableEntries_811980C_result_init_stepCountdownAndSceneSetup;
/* register form: generated wrapper: setFieldsInThreeTableEntries_811980C has no typed C interface yet */
static inline call_setFieldsInThreeTableEntries_811980C_result_init_stepCountdownAndSceneSetup call_setFieldsInThreeTableEntries_811980C_init_stepCountdownAndSceneSetup(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(setFieldsInThreeTableEntries_811980C);
    return (call_setFieldsInThreeTableEntries_811980C_result_init_stepCountdownAndSceneSetup){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_sprite_setPositionForIdRange3_8119854_result_init_stepCountdownAndSceneSetup;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_init_stepCountdownAndSceneSetup call_sprite_setPositionForIdRange3_8119854_init_stepCountdownAndSceneSetup(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_init_stepCountdownAndSceneSetup){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlagFromImmediate_result_init_stepCountdownAndSceneSetup;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_init_stepCountdownAndSceneSetup call_ClearEventFlagFromImmediate_init_stepCountdownAndSceneSetup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_init_stepCountdownAndSceneSetup){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_menu_drawTraderTilesAndText_809A80C_result;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result call_menu_drawTraderTilesAndText_809A80C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* init_stepCountdownAndSceneSetup (0809A630): once the countdown event flag F6 is set,
 * tick a 16-bit countdown and drain the value at +0x70 each step. When the countdown
 * runs out, set up the scene and clear F6. Otherwise, draw the trader tiles and text.
 * Returns 0 after the scene setup, 1 when only drawing.
 * The adapter sets N/Z from the result. C/V are left as the last callee set them,
 * which matches the original (its final flag-setting instruction is the MOV of r0). */

/* Draws the trader tiles and text for this object. */
static void draw_trader_screen(u32 obj) {
    call_menu_drawTraderTilesAndText_809A80C(LD32(obj + 0x74), obj);
}

static u32 step_countdown_and_scene_setup(u32 obj) {
    /* Nothing to step unless event flag F6 is set. */
    if (call_TestEventFlagFromImmediate_init_stepCountdownAndSceneSetup(0, EVENT_F6).z) {
        draw_trader_screen(obj);
        return 1;
    }

    u16 countdown = LD16(obj + 0xC);
    if (countdown != 0) {
        /* Still counting down: tick the timer and drain the value at +0x70. */
        ST16(obj + 0xC, (u16)(countdown - 1));
        ST32(obj + 0x70, LD32(obj + 0x70) - LD8(obj + 0xF));
        draw_trader_screen(obj);
        return 1;
    }

    /* Countdown finished: load the stored value and check flag F5. */
    ST32(obj + 0x70, call_bugFrag_getStoredValue_802D15E().r0);
    if (call_TestEventFlagFromImmediate_init_stepCountdownAndSceneSetup(0, EVENT_F5).z) {
        draw_trader_screen(obj);
        return 1;
    }

    /* Set up the scene: assets, E-struct records, sprite table and position. */
    ST8(obj + 4, 0x20);
    call_loadTwoCompressedAssets_init_stepCountdownAndSceneSetup();
    call_battle_resetEStructRecords_8046664_init_stepCountdownAndSceneSetup();
    call_battle_spawnEStructRecordsFromTable_80465A0_init_stepCountdownAndSceneSetup(A_byte_8099E90);
    call_setFieldsInThreeTableEntries_811980C_init_stepCountdownAndSceneSetup(LD32(obj + 0x7C), LD32(obj + 0x80), 0, 0);
    call_sprite_setPositionForIdRange3_8119854_init_stepCountdownAndSceneSetup(0xFFFFFFD0, 0x58, 0);

    /* The scene is set up, so clear F6. */
    call_ClearEventFlagFromImmediate_init_stepCountdownAndSceneSetup(0, EVENT_F6);
    return 0;
}

/* Thin adapter: the object pointer comes in r5, the result goes to r0. */
Next init_stepCountdownAndSceneSetup(void) {
    R0 = step_countdown_and_scene_setup(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_updateChatboxProgressSprites ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_sprite_setPositionForIdRange3_8119854_result_object_updateChatboxProgressSprites;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_object_updateChatboxProgressSprites call_sprite_setPositionForIdRange3_8119854_object_updateChatboxProgressSprites(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_object_updateChatboxProgressSprites){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_object_updateChatboxProgressSprites;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_object_updateChatboxProgressSprites call_entity_runAllUpdateHandlers_80465BC_object_updateChatboxProgressSprites(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_object_updateChatboxProgressSprites){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_object_updateChatboxProgressSprites;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_object_updateChatboxProgressSprites call_battle_updateEStructSprites_80465F8_object_updateChatboxProgressSprites(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_object_updateChatboxProgressSprites){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_menu_drawTraderTilesAndText_809A80C_result_object_updateChatboxProgressSprites;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_object_updateChatboxProgressSprites call_menu_drawTraderTilesAndText_809A80C_object_updateChatboxProgressSprites(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_object_updateChatboxProgressSprites){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_object_updateChatboxProgressSprites;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_object_updateChatboxProgressSprites call_TestEventFlagFromImmediate_object_updateChatboxProgressSprites(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_object_updateChatboxProgressSprites){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chatbox progress sprites: the sprite's slide offset (byte at +4) rises to 0x60,
 * copying the chatbox scroll values into the sprite the first time it reaches the
 * top. Then the sprites are positioned and drawn. Returns 1 if the event flag
 * EVENT_F5 is set, else 0. */
#define CHATBOX_SLIDE_MAX   0x60
#define CHATBOX_EVENT_FLAG  0xF5   /* EVENT_F5 */

static u32 update_chatbox_progress_sprites(u32 obj) {
    u32 slide = LD8(obj + 4) + 0x10;

    if (slide > CHATBOX_SLIDE_MAX) {
        /* Past the top: latch the chatbox scroll values into the object and clamp. */
        u32 chatbox = LD32(A_eToolkit + oToolkit_ChatboxPtr);
        ST16(obj + 6, LD32(chatbox + 0x4C));
        ST8(obj + 5, LD32(chatbox + 0x50));
        slide = CHATBOX_SLIDE_MAX;
    }
    ST8(obj + 4, slide);

    /* Position the sprites: slide - 48 horizontally, fixed Y of 0x58, index 0. */
    call_sprite_setPositionForIdRange3_8119854_object_updateChatboxProgressSprites(slide - 0x30, 0x58, 0);
    call_entity_runAllUpdateHandlers_80465BC_object_updateChatboxProgressSprites();
    call_battle_updateEStructSprites_80465F8_object_updateChatboxProgressSprites();
    call_menu_drawTraderTilesAndText_809A80C_object_updateChatboxProgressSprites(LD32(obj + 0x74), obj);

    /* Z clear means the flag is set. */
    if (call_TestEventFlagFromImmediate_object_updateChatboxProgressSprites(0, CHATBOX_EVENT_FLAG).z)
        return 0;
    return 1;
}

/* object_updateChatboxProgressSprites(r5 = object) -> r0 */
Next object_updateChatboxProgressSprites(void) {
    R0 = update_chatbox_progress_sprites(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809A6EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_sprite_setPositionForIdRange3_8119854_result_sub_809A6EC;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_sub_809A6EC call_sprite_setPositionForIdRange3_8119854_sub_809A6EC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_sub_809A6EC){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_sub_809A6EC;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_sub_809A6EC call_entity_runAllUpdateHandlers_80465BC_sub_809A6EC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_sub_809A6EC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_updateEStructSprites_80465F8_result_sub_809A6EC;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_sub_809A6EC call_battle_updateEStructSprites_80465F8_sub_809A6EC(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_sub_809A6EC){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_sub_809A6EC;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_sub_809A6EC call_chatbox_mask_eFlags2009F38_sub_809A6EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_sub_809A6EC){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_chatbox_GetState_8045F4C_result_sub_809A6EC;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_sub_809A6EC call_chatbox_GetState_8045F4C_sub_809A6EC(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_sub_809A6EC){ R0 };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_menu_drawTraderTilesAndText_809A80C_result_sub_809A6EC;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_sub_809A6EC call_menu_drawTraderTilesAndText_809A80C_sub_809A6EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_sub_809A6EC){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_chatbox_runScript_result_sub_809A6EC;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_sub_809A6EC call_chatbox_runScript_sub_809A6EC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_sub_809A6EC){ R2, R4, R5, R6, R7 };
}

/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_sub_809A6EC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

/* Struct offsets of the trader-menu entity (r5 on entry). */
#define ENTITY_SLIDE_BYTE    0x04   /* byte: slide position, drops by 16 per frame, floored at 0 */
#define ENTITY_MENU_FLAG     0x09   /* byte: trader menu active */
#define ENTITY_MENU_OBJ      0x74   /* word: pointer to the trader menu object */
#define ENTITY_STATE_WORD    0x84   /* word: set to 8 when the trade script starts */

#define TRADER_SCRIPT_ID     0x33   /* script index inside the chip-trader archive */

/* Event flag EVENT_1725 is passed to ClearEventFlagFromImmediate as the pair (0x17, 0x25). */
#define TRADER_FLAG_HI       0x17
#define TRADER_FLAG_LO       0x25

/* Chatbox mask bit checked each frame. */
#define CHATBOX_MASK_BIT     8

/* Redraws the trader menu tiles and text for this entity. */
static void redraw_trader_menu(u32 entity) {
    call_menu_drawTraderTilesAndText_809A80C_sub_809A6EC(LD32(entity + ENTITY_MENU_OBJ), entity);
}

/* Per-frame update of the trader menu entity.
 * Returns 1 when the chatbox is idle, 0 otherwise. */
static u32 trader_menu_update(u32 entity) {
    /* Slide the position byte down by 16 each frame, clamped at 0 (signed compare). */
    u32 slide = LD8(entity + ENTITY_SLIDE_BYTE) - 0x10;
    if ((s32)slide < 0)
        slide = 0;
    ST8(entity + ENTITY_SLIDE_BYTE, slide);

    /* Position the sprites from the slide offset (slide - 0x30), then update the entity sprites. */
    call_sprite_setPositionForIdRange3_8119854_sub_809A6EC(slide - 0x30, 0x58, 0);
    call_entity_runAllUpdateHandlers_80465BC_sub_809A6EC();
    call_battle_updateEStructSprites_80465F8_sub_809A6EC();

    /* Chatbox idle: only redraw the menu. */
    if (call_chatbox_mask_eFlags2009F38_sub_809A6EC(CHATBOX_MASK_BIT).z) {
        redraw_trader_menu(entity);
        return 1;
    }

    /* Chatbox busy with a script that is already showing: hide the menu and redraw. */
    if (call_chatbox_GetState_8045F4C_sub_809A6EC().r0 != 0) {
        ST8(entity + ENTITY_MENU_FLAG, 0);
        redraw_trader_menu(entity);
        return 0;
    }

    /* Chatbox free: start the trade script, clear the flag, and enter the trade state. */
    call_chatbox_runScript_sub_809A6EC(A_TextScriptChipTrader86C580C, TRADER_SCRIPT_ID);
    call_ClearEventFlagFromImmediate_sub_809A6EC(TRADER_FLAG_HI, TRADER_FLAG_LO);
    ST32(entity + ENTITY_STATE_WORD, 8);
    ST8(entity + ENTITY_MENU_FLAG, 1);
    redraw_trader_menu(entity);
    return 0;
}

/* sub_809A6EC: r5 = entity -> r0 = 1 if idle, else 0; nz set from r0. */
Next sub_809A6EC(void) {
    R0 = trader_menu_update(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── mysteryData_advanceSlideWhenClear_809A784 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result_mysteryData_advanceSlideWhenClear_809A784;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_mysteryData_advanceSlideWhenClear_809A784 call_chatbox_mask_eFlags2009F38_mysteryData_advanceSlideWhenClear_809A784(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_mysteryData_advanceSlideWhenClear_809A784){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_menu_drawTraderTilesAndText_809A80C_result_mysteryData_advanceSlideWhenClear_809A784;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_mysteryData_advanceSlideWhenClear_809A784 call_menu_drawTraderTilesAndText_809A80C_mysteryData_advanceSlideWhenClear_809A784(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_mysteryData_advanceSlideWhenClear_809A784){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Mystery-data slide progress: byte offset of the slide position in the object at r5. */
#define MYSTERY_SLIDE_POS_OFFSET 0x74
#define MYSTERY_SLIDE_STEP       2
#define MYSTERY_SLIDE_LIMIT      0x20

/* Advance the slide by one step while the chatbox is clear. The slide position is
 * always passed to the draw routine. Returns 1 while the slide is still in progress
 * (or the chatbox is busy), and 0 once it reaches the limit. */
static u32 advance_mystery_slide_when_clear(u32 mystery_obj) {
    /* Chatbox flag 0x80 set (Z clear): hold the slide and redraw at the current position. */
    if (!call_chatbox_mask_eFlags2009F38_mysteryData_advanceSlideWhenClear_809A784(0x80).z) {
        call_menu_drawTraderTilesAndText_809A80C_mysteryData_advanceSlideWhenClear_809A784(LD32(mystery_obj + MYSTERY_SLIDE_POS_OFFSET), mystery_obj);
        return 1;
    }

    /* Otherwise step the slide position forward. */
    u32 slide_pos = LD32(mystery_obj + MYSTERY_SLIDE_POS_OFFSET) + MYSTERY_SLIDE_STEP;
    ST32(mystery_obj + MYSTERY_SLIDE_POS_OFFSET, slide_pos);

    if ((s32)slide_pos < MYSTERY_SLIDE_LIMIT) {
        call_menu_drawTraderTilesAndText_809A80C_mysteryData_advanceSlideWhenClear_809A784(slide_pos, mystery_obj);
        return 1;
    }

    /* Clamp at the limit, redraw, and report the slide as finished. */
    ST32(mystery_obj + MYSTERY_SLIDE_POS_OFFSET, MYSTERY_SLIDE_LIMIT);
    call_menu_drawTraderTilesAndText_809A80C_mysteryData_advanceSlideWhenClear_809A784(MYSTERY_SLIDE_LIMIT, mystery_obj);
    return 0;
}

/* mysteryData_advanceSlideWhenClear_809A784(r5 = mystery object) -> r0 (0 = done, 1 = in progress) */
Next mysteryData_advanceSlideWhenClear_809A784(void) {
    R0 = advance_mystery_slide_when_clear(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── npc_chipTraderStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_npc_chipTraderStep;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_npc_chipTraderStep call_chatbox_mask_eFlags2009F38_npc_chipTraderStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_npc_chipTraderStep){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1; } call_chatbox_GetState_8045F4C_result_npc_chipTraderStep;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_npc_chipTraderStep call_chatbox_GetState_8045F4C_npc_chipTraderStep(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_npc_chipTraderStep){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_menu_drawTraderTilesAndText_809A80C_result_npc_chipTraderStep;
/* register form: generated wrapper: menu_drawTraderTilesAndText_809A80C has no typed C interface yet */
static inline call_menu_drawTraderTilesAndText_809A80C_result_npc_chipTraderStep call_menu_drawTraderTilesAndText_809A80C_npc_chipTraderStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(menu_drawTraderTilesAndText_809A80C);
    return (call_menu_drawTraderTilesAndText_809A80C_result_npc_chipTraderStep){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_chatbox_runScript_result_npc_chipTraderStep;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_npc_chipTraderStep call_chatbox_runScript_npc_chipTraderStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_npc_chipTraderStep){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r3; bool c, v; } call_ClearEventFlagFromImmediate_result_npc_chipTraderStep;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_npc_chipTraderStep call_ClearEventFlagFromImmediate_npc_chipTraderStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_npc_chipTraderStep){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r5; } call_chatbox_8040818_result_npc_chipTraderStep;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_npc_chipTraderStep call_chatbox_8040818_npc_chipTraderStep(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_npc_chipTraderStep){ R2, R5 };
}

/* Chip trader NPC field offsets. */
enum {
    OFS_COUNTDOWN    = 0x0C,  /* u16: frames left before the trader acts */
    OFS_BUSY         = 0x09,  /* u8: 1 while the trader waits on the chatbox */
    OFS_POS          = 0x70,  /* s32: position value, moved each frame during countdown */
    OFS_POS_STEP     = 0x0F,  /* u8: per-frame amount subtracted from OFS_POS */
    OFS_DRAW_DATA    = 0x74,  /* pointer passed to the trader tile/text drawer */
    OFS_INTRO_TIMER  = 0x84,  /* set to 8 when the trade intro starts */
};

/* One step of the chip trader. Returns 1 while the trader is still waiting
 * (tiles redrawn), 0 when the intro is running or the chatbox was busy.
 * Callee wrappers leave their flags in the CPU state, so C and V pass through
 * from the last call made here. */
static u32 chip_trader_step(u32 npc) {
    u32 countdown = LD16(npc + OFS_COUNTDOWN);

    /* Countdown still running: tick it down and slide the position. */
    if (countdown != 0) {
        ST16(npc + OFS_COUNTDOWN, countdown - 1);
        ST32(npc + OFS_POS, LD32(npc + OFS_POS) - LD8(npc + OFS_POS_STEP));
        call_menu_drawTraderTilesAndText_809A80C_npc_chipTraderStep(LD32(npc + OFS_DRAW_DATA), npc);
        return 1;
    }

    /* Countdown finished: check chatbox flag 0x20. If it is clear, just redraw. */
    if (call_chatbox_mask_eFlags2009F38_npc_chipTraderStep(0x20).z) {
        call_menu_drawTraderTilesAndText_809A80C_npc_chipTraderStep(LD32(npc + OFS_DRAW_DATA), npc);
        return 1;
    }

    /* Chatbox is busy with another script: mark the trader busy and wait. */
    if (call_chatbox_GetState_8045F4C_npc_chipTraderStep().r0 != 0) {
        call_chatbox_8040818_npc_chipTraderStep();
        ST8(npc + OFS_BUSY, 1);
        return 0;
    }

    /* Chatbox is free: redraw, start the chip trader script, set EVENT_1725,
     * and start the intro timer. */
    call_menu_drawTraderTilesAndText_809A80C_npc_chipTraderStep(LD32(npc + OFS_DRAW_DATA), npc);
    ST8(npc + OFS_BUSY, 0);
    call_chatbox_runScript_npc_chipTraderStep(A_TextScriptChipTrader86C580C, 0x33);
    call_ClearEventFlagFromImmediate_npc_chipTraderStep(0x17, 0x25);  /* movflag EVENT_1725 */
    ST32(npc + OFS_INTRO_TIMER, 8);
    return 0;
}

Next npc_chipTraderStep(void) {
    R0 = chip_trader_step(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── menu_drawTraderTilesAndText_809A80C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; } call_CopyBackgroundTiles_result_menu_drawTraderTilesAndText_809A80C;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_menu_drawTraderTilesAndText_809A80C call_CopyBackgroundTiles_menu_drawTraderTilesAndText_809A80C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_menu_drawTraderTilesAndText_809A80C){ R6, R7 };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_renderTextGfx_8045F8C_result_menu_drawTraderTilesAndText_809A80C;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_menu_drawTraderTilesAndText_809A80C call_renderTextGfx_8045F8C_menu_drawTraderTilesAndText_809A80C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_menu_drawTraderTilesAndText_809A80C){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Draws the two background tile blocks and the trader text.
 * First copies the source record's word at +0x70 into the toolkit's
 * Unk200a220 buffer at +8. */
void draw_trader_tiles_and_text(u32 tile_column, Rec_chip_trader_menu_step_traderObj *source_ptr) {
    S200A220 *buffer = eToolkit.Unk200a220_Ptr;
    buffer->Unk_08 = source_ptr->unk_70;

    /* Large block: 9x5 tiles at the given column, row 0. */
    call_CopyBackgroundTiles_menu_drawTraderTilesAndText_809A80C(tile_column, 0, 0, A_tileIds86C5790, 9, 5);

    /* Small block: 6x2 tiles, two columns right of the first, row 2. */
    call_CopyBackgroundTiles_menu_drawTraderTilesAndText_809A80C(tile_column + 2, 2, 0, A_tileIds8099E78, 6, 2);

    /* Render the trader's text into the 0x600D400 tile area. */
    call_renderTextGfx_8045F8C_menu_drawTraderTilesAndText_809A80C(A_eTextScript2033404, 6, A_unk_200EF40, 0x600D400,
                               6, 1, A_textFontGlyphTiles_86A5D60, 4);
}

Next menu_drawTraderTilesAndText_809A80C(void) {
    /* The callee wrappers overwrite r4-r7 with their own arguments.
     * The original pushes and pops them, so put the entry values back. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_trader_tiles_and_text(R0, G(Rec_chip_trader_menu_step_traderObj, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_setVar4CFromTable ── */
/* Copy one byte from the table at dword_809A890, indexed by the word at [r5 + 0x88],
 * into the chatbox's variable slot 4C, then clear the companion slot 50. */
void set_chatbox_var4c_from_table(Rec_chip_trader_menu_step_traderObj *base) {
    Chatbox *chatbox = eToolkit.ChatboxPtr;
    u32 index = base->unk_88;
    u8 entry = dword_809A890[index];

    chatbox->TextParam1 = entry;
    chatbox->TextParam2 = 0;
}

/* chatbox_setVar4CFromTable(r5 = base) -> no outputs */
Next chatbox_setVar4CFromTable(void) {
    set_chatbox_var4c_from_table(G(Rec_chip_trader_menu_step_traderObj, R5));
    RETURN_TO_CALLER();
}

/* ── get_bugfragTraderCost ── */
/* r5 field holding the index of the bugfrag being traded. */
#define OBJ_BUGFRAG_INDEX_OFFSET 0x88

/* Trader cost for the bugfrag at index `index`: one byte from the table
 * at A_dword_809A890 (bytes 0x0A, 0x14, 0x1E, 0x32). */
static u32 bugfrag_trader_cost(Rec_bugfrag_trader_cost_object *object) {
    u32 index = object->unk_88;
    return dword_809A890[index];
}

/* get_bugfragTraderCost(r5 = object) -> r0 */
Next get_bugfragTraderCost(void) {
    R0 = bugfrag_trader_cost(G(Rec_bugfrag_trader_cost_object, R5));
    RETURN_TO_CALLER();
}

/* ── scenario_initScreenFromPendingRequest_809A8E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r10; } call_doPETEffect_8033fc0_result_sub_809A8E4;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result_sub_809A8E4 call_doPETEffect_8033fc0_sub_809A8E4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result_sub_809A8E4){ R3, R4, R5, R10 };
}

typedef struct { u32 r1, r5; } call_pet_setEffectStateFlagIfActive_8003984_result_sub_809A8E4;
/* register form: generated wrapper: pet_setEffectStateFlagIfActive_8003984 has no typed C interface yet */
static inline call_pet_setEffectStateFlagIfActive_8003984_result_sub_809A8E4 call_pet_setEffectStateFlagIfActive_8003984_sub_809A8E4(void) {
    GUEST_CALL(pet_setEffectStateFlagIfActive_8003984);
    return (call_pet_setEffectStateFlagIfActive_8003984_result_sub_809A8E4){ R1, R5 };
}

typedef struct { u32 r5; } call_e_setFlag2001010Bit7_result_sub_809A8E4;
/* register form: generated wrapper: e_setFlag2001010Bit7 has no typed C interface yet */
static inline call_e_setFlag2001010Bit7_result_sub_809A8E4 call_e_setFlag2001010Bit7_sub_809A8E4(void) {
    GUEST_CALL(e_setFlag2001010Bit7);
    return (call_e_setFlag2001010Bit7_result_sub_809A8E4){ R5 };
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664_sub_809A8E4(void) {
    reset_entity_records();
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_decompAndCopyData_result_sub_809A8E4;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_sub_809A8E4 call_decompAndCopyData_sub_809A8E4(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_sub_809A8E4){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the eS200AC80 record read and cleared here */
#define S200AC80_VALUE_A  0x04   /* word_200AC84 */
#define S200AC80_VALUE_B  0x06   /* word_200AC86 */
#define S200AC80_MODE     0x30   /* low half of dword_200ACB0 */

/* Fields of the caller's state object (r5) */
#define STATE_STEP        0x04
#define STATE_SUBSTEP     0x05
#define STATE_TIMER       0x06
#define STATE_VALUE_A     0x7C
#define STATE_VALUE_B     0x80

/* Fields of the chatbox that receive the same two values */
#define CHATBOX_VALUE_A   0x4C
#define CHATBOX_VALUE_B   0x50

/* Set up the screen: hand the two pending values from eS200AC80 to the chatbox
 * and the state object, pick the first step, reset effects and load graphics.
 * Always returns 0. */
static u32 init_from_pending_request(u32 effect_arg, Rec_init_from_pending_request_state *state, Toolkit *toolkit) {
    call_doPETEffect_8033fc0_sub_809A8E4(0, effect_arg);

    Chatbox *chatbox = toolkit->ChatboxPtr;

    u32 value_a = eS200AC80.unk_04;
    chatbox->TextParam1 = value_a;
    state->unk_7C = value_a;

    u32 value_b = eS200AC80.unk_06;
    chatbox->TextParam2 = value_b;
    state->unk_80 = value_b;

    /* mode 3 starts at step 3, every other mode at step 9 */
    u32 first_step = 9;
    if (eS200AC80.unk_30_u16 == 3)
        first_step = 3;
    state->unk_04 = first_step;

    /* the request has been consumed */
    eS200AC80.unk_30_u16 = 0;
    eS200AC80.unk_04 = 0;
    eS200AC80.unk_06 = 0;
    state->unk_06 = 0;
    state->unk_05 = 0;

    call_pet_setEffectStateFlagIfActive_8003984_sub_809A8E4();
    call_e_setFlag2001010Bit7_sub_809A8E4();
    call_battle_resetEStructRecords_8046664_sub_809A8E4();
    call_decompAndCopyData_sub_809A8E4(A_byte_809A934);   /* list of compressed graphics to load */

    return 0;
}

/* scenario_initScreenFromPendingRequest_809A8E4(r2 = PET effect argument, r5 = state object, r10 = toolkit) */
Next scenario_initScreenFromPendingRequest_809A8E4(void) {
    R0 = init_from_pending_request(R2, G(Rec_init_from_pending_request_state, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_setupSceneOnEventF5_809A950 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_sub_809A950;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_809A950 call_TestEventFlagFromImmediate_sub_809A950(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_809A950){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0_sub_809A950(u32 record) {
    spawn_emotion_records(record);
}

typedef struct { u32 r4, r5, r6, r7; } call_setFieldsInThreeTableEntries_811980C_result_sub_809A950;
/* register form: generated wrapper: setFieldsInThreeTableEntries_811980C has no typed C interface yet */
static inline call_setFieldsInThreeTableEntries_811980C_result_sub_809A950 call_setFieldsInThreeTableEntries_811980C_sub_809A950(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(setFieldsInThreeTableEntries_811980C);
    return (call_setFieldsInThreeTableEntries_811980C_result_sub_809A950){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setPositionForIdRange3_8119854_result_sub_809A950;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_sub_809A950 call_sprite_setPositionForIdRange3_8119854_sub_809A950(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_sub_809A950){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the object in r5 that this routine touches. */
enum {
    OBJ_STATE_BYTE   = 0x04,
    OBJ_TABLE_ARG_0  = 0x7C,
    OBJ_TABLE_ARG_1  = 0x80,
};

/* If event flag F5 is set, reset the object's state byte, spawn the records listed at
 * byte_809A898, set up the three table entries from the object's two stored values and
 * place sprite ID range 3. Returns 0 if that was done, 1 if the flag is clear. */
static u32 setup_scene_on_event_f5(Rec_setup_scene_on_event_f5_object *object) {
    if (call_TestEventFlagFromImmediate_sub_809A950(EVENT_F5 >> 8, EVENT_F5 & 0xFF).z)
        return 1;

    object->unk_04 = 0;
    call_battle_spawnEStructRecordsFromTable_80465A0_sub_809A950(A_byte_809A898);
    call_setFieldsInThreeTableEntries_811980C_sub_809A950(object->unk_7C,
                                              object->unk_80, 0, 0);
    call_sprite_setPositionForIdRange3_8119854_sub_809A950(-48, 0x58, 0);
    return 0;
}

/* battle_setupSceneOnEventF5_809A950(r5 = object) -> r0, with NZ set from it */
Next battle_setupSceneOnEventF5_809A950(void) {
    R0 = setup_scene_on_event_f5(G(Rec_setup_scene_on_event_f5_object, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_scriptStepSlideSpriteTriple ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_sprite_setPositionForIdRange3_8119854_result_battle_scriptStepSlideSpriteTriple;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_battle_scriptStepSlideSpriteTriple call_sprite_setPositionForIdRange3_8119854_battle_scriptStepSlideSpriteTriple(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_battle_scriptStepSlideSpriteTriple){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_battle_scriptStepSlideSpriteTriple;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_battle_scriptStepSlideSpriteTriple call_entity_runAllUpdateHandlers_80465BC_battle_scriptStepSlideSpriteTriple(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_battle_scriptStepSlideSpriteTriple){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result_battle_scriptStepSlideSpriteTriple;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_battle_scriptStepSlideSpriteTriple call_battle_updateEStructSprites_80465F8_battle_scriptStepSlideSpriteTriple(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_battle_scriptStepSlideSpriteTriple){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_battle_scriptStepSlideSpriteTriple;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_battle_scriptStepSlideSpriteTriple call_TestEventFlagFromImmediate_battle_scriptStepSlideSpriteTriple(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_battle_scriptStepSlideSpriteTriple){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    SLIDE_STEP = 0x10,          /* progress added per call */
    SLIDE_END = 0x60,           /* progress at which the slide stops */
    SLIDE_X_ORIGIN = 0x30,      /* sprite X is progress minus this */
    SLIDE_SPRITE_Y = 0x58,
};

/* Slide three sprites one step further in from the left, then update entities and sprites.
 * `step` is the script step's state: +4 slide progress, +5 and +6 values taken from the
 * chatbox on a step that would overshoot the end.
 * Returns 1 once event flag 0xF5 is set, else 0. */
static u32 step_slide_sprite_triple(Rec_step_slide_sprite_triple_step *step, Toolkit *toolkit) {
    s32 progress = (u32)step->unk_04 + SLIDE_STEP;

    if (progress > SLIDE_END) {
        Chatbox *chatbox = toolkit->ChatboxPtr;
        step->unk_06 = chatbox->TextParam1;
        step->unk_05 = chatbox->TextParam2;
        progress = SLIDE_END;
    }
    step->unk_04 = progress;

    call_sprite_setPositionForIdRange3_8119854_battle_scriptStepSlideSpriteTriple(progress - SLIDE_X_ORIGIN, SLIDE_SPRITE_Y, 0);
    call_entity_runAllUpdateHandlers_80465BC_battle_scriptStepSlideSpriteTriple();
    call_battle_updateEStructSprites_80465F8_battle_scriptStepSlideSpriteTriple();

    /* TestEventFlagFromImmediate: Z clear when the flag is set */
    return call_TestEventFlagFromImmediate_battle_scriptStepSlideSpriteTriple(0, 0xF5).z ? 0 : 1;
}

/* battle_scriptStepSlideSpriteTriple(r5 = script step state, r10 = toolkit)
 * -> nz (Z clear when flag 0xF5 is set) */
Next battle_scriptStepSlideSpriteTriple(void) {
    R0 = step_slide_sprite_triple(G(Rec_step_slide_sprite_triple_step, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809A9CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_sprite_setPositionForIdRange3_8119854_result_sub_809A9CC;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_sub_809A9CC call_sprite_setPositionForIdRange3_8119854_sub_809A9CC(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_sub_809A9CC){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_sub_809A9CC;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_sub_809A9CC call_entity_runAllUpdateHandlers_80465BC_sub_809A9CC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_sub_809A9CC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_updateEStructSprites_80465F8_result_sub_809A9CC;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_sub_809A9CC call_battle_updateEStructSprites_80465F8_sub_809A9CC(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_sub_809A9CC){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_809A9CC(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* Per-frame step of a sliding sprite group. The byte at state+4 counts down by 0x10
 * per frame to 0, and the group's x position follows it, ending at -0x30.
 * Battle entities and sprites keep updating meanwhile.
 * Returns 1 if chatbox flag 0x80 is set, else 0. */
static u32 update_sliding_sprites(CutsceneState *state) {
    s32 slide = (u32)state->CutsceneParam32 - 0x10;
    if (slide < 0)
        slide = 0;
    state->CutsceneParam32 = slide;

    call_sprite_setPositionForIdRange3_8119854_sub_809A9CC(slide - 0x30, 0x58, 0);
    call_entity_runAllUpdateHandlers_80465BC_sub_809A9CC();
    call_battle_updateEStructSprites_80465F8_sub_809A9CC();

    if (call_chatbox_mask_eFlags2009F38_sub_809A9CC(0x80))
        return 0;
    return 1;
}

/* sub_809A9CC(r5 = state) -> nz */
Next sub_809A9CC(void) {
    R0 = update_sliding_sprites(G(CutsceneState, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── scenario_resetEffectsAndStartPetEffect_809AA04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_sub_809AA04(void) {
    init_effect_state();
}

typedef struct { u32 leftover, scratch1, scratch2, scratch3, scratch4, scratch5; bool carry, overflow; } call_zeroFill_8003AB2_result;
/* register form: generated wrapper: zeroFill_8003AB2 has no typed C interface yet */
static inline call_zeroFill_8003AB2_result call_zeroFill_8003AB2_sub_809AA04(void) {
    GUEST_CALL(zeroFill_8003AB2);
    return (call_zeroFill_8003AB2_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void clear_effect_active_flag(void);
/* generated wrapper: scenario_ClearEffectActiveFlag_800399A calls its typed function clear_effect_active_flag directly (C values, no guest registers) */
static inline void call_scenario_ClearEffectActiveFlag_800399A_sub_809AA04(void) {
    clear_effect_active_flag();
}

/* register form: generated wrapper: event_ackNewFlagByte_8003AEA has no typed C interface yet */
static inline void call_event_ackNewFlagByte_8003AEA_sub_809AA04(void) {
    GUEST_CALL(event_ackNewFlagByte_8003AEA);
}

typedef struct { u32 first, second, third, toolkit; bool carry, overflow; } call_doPETEffect_8033fc0_result_sub_809AA04;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result_sub_809AA04 call_doPETEffect_8033fc0_sub_809AA04(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result_sub_809AA04){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reset the scripted-effect (cutscene) state: initialise the effect state, clear its
 * buffer, active flag and new-flag byte, then run PET effect 1. */
static void reset_effect_state_and_start_pet_effect(void) {
    call_scenario_initEffectState_8003962_sub_809AA04();
    call_zeroFill_8003AB2_result fill = call_zeroFill_8003AB2_sub_809AA04();
    call_scenario_ClearEffectActiveFlag_800399A_sub_809AA04();
    call_event_ackNewFlagByte_8003AEA_sub_809AA04();
    /* the buffer clear's leftover value is passed on to the effect start */
    call_doPETEffect_8033fc0_sub_809AA04(1, fill.leftover);
}

/* scenario_resetEffectsAndStartPetEffect_809AA04() -> Z set (the original ends with r0 = 0); the callee-saved registers are kept for the caller */
Next scenario_resetEffectsAndStartPetEffect_809AA04(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    reset_effect_state_and_start_pet_effect();
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── pet_endState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_doPETEffect_8033fc0_result_pet_endState;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result_pet_endState call_doPETEffect_8033fc0_pet_endState(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result_pet_endState){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r5; } call_sub_8003984_result;
/* register form: generated wrapper: pet_setEffectStateFlagIfActive_8003984 has no typed C interface yet */
static inline call_sub_8003984_result call_sub_8003984(void) {
    GUEST_CALL(pet_setEffectStateFlagIfActive_8003984);
    return (call_sub_8003984_result){ R1, R5 };
}

typedef struct { u32 r5; } call_e_setFlag2001010Bit7_result;
/* register form: generated wrapper: e_setFlag2001010Bit7 has no typed C interface yet */
static inline call_e_setFlag2001010Bit7_result call_e_setFlag2001010Bit7(void) {
    GUEST_CALL(e_setFlag2001010Bit7);
    return (call_e_setFlag2001010Bit7_result){ R5 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_result_pet_endState;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_pet_endState call_chatbox_runScript_pet_endState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_pet_endState){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3; Rec_battle_resetEStructRecords_8046664_result_r5 *r5; bool c, v; } call_battle_resetEStructRecords_8046664_result;
/* register form: generated wrapper: battle_resetEStructRecords_8046664 has no typed C interface yet */
static inline call_battle_resetEStructRecords_8046664_result call_battle_resetEStructRecords_8046664(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
    return (call_battle_resetEStructRecords_8046664_result){ R1, R2, R3, G(Rec_battle_resetEStructRecords_8046664_result_r5, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* pet_endState (0809AAB8): end-of-PET-screen cleanup.
 * Runs the PET effect and battle-state setup calls, shows the end-of-battle
 * text script, resets the E-struct records, then clears the byte at
 * record->+8. Returns the registers the callers see afterwards. */
typedef struct {
    u32 r1, r2, r3, r5;
} PetEndStateResult;

static PetEndStateResult end_pet_state(u32 r2, u32 entry_r5) {
    call_doPETEffect_8033fc0_pet_endState(0, r2);
    call_sub_8003984();
    call_e_setFlag2001010Bit7();
    call_chatbox_runScript_pet_endState(A_eTextScript2033404, 0xA);

    call_battle_resetEStructRecords_8046664_result reset = call_battle_resetEStructRecords_8046664();
    reset.r5->unk_08 = 0;

    /* The original pops r5 back to its entry value, so the caller's r5 is unchanged. */
    PetEndStateResult result;
    result.r1 = reset.r1;
    result.r2 = reset.r2;
    result.r3 = reset.r3;
    result.r5 = entry_r5;
    return result;
}

/* pet_endState(r2 = doPETEffect argument, r5 = preserved base) -> r1 r2 r3 r5, nz */
Next pet_endState(void) {
    PetEndStateResult res = end_pet_state(R2, R5);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── chatbox_stepScriptAdvance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_chatbox_stepScriptAdvance;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_chatbox_stepScriptAdvance call_chatbox_runScript_chatbox_stepScriptAdvance(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_chatbox_stepScriptAdvance){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_ClearEventFlagFromImmediate_result_chatbox_stepScriptAdvance;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_chatbox_stepScriptAdvance call_ClearEventFlagFromImmediate_chatbox_stepScriptAdvance(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_chatbox_stepScriptAdvance){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chatbox_stepScriptAdvance (0809AADC): advance the chatbox's text-script step.
 * Returns (result, r1). The result is 0 when a script ran or the step is done, 1 when
 * the mask check says to wait. The caller reads the Z flag from the result. */
#define CHATBOX_DONE_FLAG_OFS  0x08   /* byte: set to 1 when the intro script is started, 0 when it has finished */
#define CHATBOX_MODE_OFS       0x84   /* word: mode written once the intro script completes */
#define EVENT_1725_R0          0x17   /* EVENT_1725 is passed as two halves: r0 = 0x17, r1 = 0x25 */
#define EVENT_1725_R1          0x25

typedef struct {
    u32 r1;
    u32 result;
} chatbox_step_result;

static chatbox_step_result chatbox_step_script_advance(Rec_chatbox_step_script_advance_chatbox *chatbox) {
    chatbox_step_result out;
    call_chatbox_mask_eFlags2009F38_result mask = call_chatbox_mask_eFlags2009F38(8);

    if (mask.z) {
        /* Mask bit not set: nothing to do this frame. */
        out.r1 = mask.r1;
        out.result = 1;
        return out;
    }

    if (call_chatbox_GetState_8045F4C() == 0) {
        /* Start the intro script, mark the chatbox busy, and clear EVENT_1725. */
        call_chatbox_runScript_chatbox_stepScriptAdvance(A_eTextScript2033404, 0xC);
        chatbox->unk_08 = 1;
        call_ClearEventFlagFromImmediate_chatbox_stepScriptAdvance(EVENT_1725_R0, EVENT_1725_R1);
        chatbox->unk_84 = 8;
        out.r1 = 0x84;
        out.result = 0;
        return out;
    }

    /* Otherwise run the follow-up script and mark the chatbox idle. */
    {
        call_chatbox_runScript_result_chatbox_stepScriptAdvance script = call_chatbox_runScript_chatbox_stepScriptAdvance(A_eTextScript2033404, 0xB);
        out.r1 = script.r1;
    }
    chatbox->unk_08 = 0;
    out.result = 0;
    return out;
}

/* chatbox_stepScriptAdvance: inputs r5 r10 lr; outputs nz r1 r2 r3 r4 r5 r7 */
Next chatbox_stepScriptAdvance(void) {
    chatbox_step_result res = chatbox_step_script_advance(G(Rec_chatbox_step_script_advance_chatbox, R5));
    R0 = res.result;
    R1 = res.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_lotteryStep_809AB20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_battle_lotteryStep_809AB20;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_battle_lotteryStep_809AB20 call_TestEventFlagFromImmediate_battle_lotteryStep_809AB20(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_battle_lotteryStep_809AB20){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_chatbox_runScript_result;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battle_lotteryStep_809AB20(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline void call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r7; } call_ow_checkSecretCode_result;
/* register form: generated wrapper: ow_checkSecretCode has no typed C interface yet */
static inline call_ow_checkSecretCode_result call_ow_checkSecretCode(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_checkSecretCode);
    return (call_ow_checkSecretCode_result){ R0, R1, R2, R3, R4, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_GiveChips_result;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result call_GiveChips(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_decompAndCopyData_result;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result call_decompAndCopyData(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_GiveItem_result;
/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline call_GiveItem_result call_GiveItem(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
    return (call_GiveItem_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 lookup_id_pair(u32 id);
/* generated wrapper: get_valueFromIdPairTable calls its typed function lookup_id_pair directly (C values, no guest registers) */
static inline u32 call_get_valueFromIdPairTable(u32 id) {
    return lookup_id_pair(id);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_GiveNaviCustPrograms_result;
/* register form: generated wrapper: GiveNaviCustPrograms has no typed C interface yet */
static inline call_GiveNaviCustPrograms_result call_GiveNaviCustPrograms(u32 r0, u32 r1, u32 r2, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveNaviCustPrograms);
    return (call_GiveNaviCustPrograms_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Fields of the lottery state object (r5). */
#define LOTTERY_SUBSTEP       0x05
#define LOTTERY_TIMER         0x06
#define LOTTERY_STATE         0x08
#define LOTTERY_PRIZE_MESSAGE 0x74
#define LOTTERY_CODE_INFO     0x78
#define LOTTERY_CHIP_ID       0x7C
#define LOTTERY_CHIP_CODE     0x80
#define LOTTERY_COUNTDOWN     0x84

#define CHATBOX_ENTERED_CODE  0x4C   /* two words typed by the player */
#define JOYPAD_PRESSED        0x02
#define JOYPAD_B_BUTTON       0x02

enum { CODE_WINS = 1, CODE_ALTERNATE_REPLY = 2 };
enum { PRIZE_KEY_ITEM = 1, PRIZE_ITEM = 2, PRIZE_NAVICUST_PROGRAM = 3 };  /* otherwise: a chip */

typedef struct {
    u32 waiting;   /* 1 while still waiting for input, 0 once cancelled or checked */
    u32 r1;        /* value left in r1 for the caller */
} LotteryResult;

/* register form: the entered code is copied to a stack buffer whose guest address is passed on */
static call_ow_checkSecretCode_result check_entered_code(u32 entered_code) {
    SP -= 8;
    call_CopyWords(entered_code, SP, 8);
    call_ow_checkSecretCode_result result = call_ow_checkSecretCode(SP);
    SP += 8;
    return result;
}

/* Show a lottery message; the entry is then finished. */
static LotteryResult finish_with_script(u32 archive, u32 script) {
    LotteryResult result;
    result.r1 = call_chatbox_runScript(archive, script).r1;
    result.waiting = 0;
    return result;
}

/* One frame of the lottery number entry. */
static LotteryResult lottery_step(Rec_lottery_step_lottery *lottery, Toolkit *toolkit, u32 sound_r2,
                                  u32 r9, u32 r11, u32 r12) {
    /* With event flag 1725 set, B cancels the entry. */
    call_TestEventFlagFromImmediate_result_battle_lotteryStep_809AB20 cancel_flag = call_TestEventFlagFromImmediate_battle_lotteryStep_809AB20(0x17, 0x25);
    u32 leftover_r1 = cancel_flag.r1;

    if (!cancel_flag.z) {
        u32 countdown = lottery->unk_84;
        if (countdown != 0)
            lottery->unk_84 = countdown - 1;

        Joypad *joypad = toolkit->JoypadPtr;
        leftover_r1 = LD8((uintptr_t)joypad + JOYPAD_PRESSED) & JOYPAD_B_BUTTON;
        if (leftover_r1 != 0) {
            lottery->unk_08 = 4;
            call_PlaySoundEffect(SOUND_UNSELECT_68, sound_r2);
            return finish_with_script(A_eTextScript2033404, 0xB);
        }
    }

    /* Wait until the chatbox reports that the code has been entered. */
    if (call_chatbox_mask_eFlags2009F38_battle_lotteryStep_809AB20(8)) {
        LotteryResult still_waiting = { 1, leftover_r1 };
        return still_waiting;
    }

    call_ow_checkSecretCode_result code =
        check_entered_code((uintptr_t)toolkit->ChatboxPtr + CHATBOX_ENTERED_CODE);
    lottery->unk_78 = code.r4;

    if (code.r0 == CODE_ALTERNATE_REPLY) {
        LotteryResult result = finish_with_script(A_eTextScript2033404, 0x14);
        lottery->unk_08 = 1;
        return result;
    }
    if (code.r0 != CODE_WINS) {
        LotteryResult result = finish_with_script(A_eTextScript2033404, 0xD);
        lottery->unk_08 = 1;
        return result;
    }

    /* Winning code: hand out the prize. */
    u32 prize_type = code.r1;
    u32 prize_id = code.r2;
    u32 prize_variant = code.r3;
    Chatbox *chatbox = toolkit->ChatboxPtr;
    chatbox->TextParam1 = prize_id;
    chatbox->TextParam2 = prize_variant;

    u32 message;
    u32 next_state = 3;

    if (prize_type == PRIZE_KEY_ITEM) {
        call_GiveItem(prize_id, 1, code.r5, code.r7, r9, r11, r12);
        message = call_get_valueFromIdPairTable(prize_id);
    } else if (prize_type == PRIZE_ITEM) {
        if (call_GiveItem(prize_id, 1, code.r5, code.r7, r9, r11, r12).r0 == 0) {
            message = 0x11;
        } else {
            message = 0x12;
            next_state = 0;
        }
    } else if (prize_type == PRIZE_NAVICUST_PROGRAM) {
        chatbox->TextParam1 = prize_id;
        call_GiveNaviCustPrograms(prize_id, prize_variant, 1, code.r5, code.r7, r9, r11, r12);
        message = 0x13;
    } else {
        lottery->unk_7C = prize_id;
        lottery->unk_80 = prize_variant;
        lottery->unk_06 = 0;
        lottery->unk_05 = 0;
        call_GiveChips(prize_id, prize_variant, 1);
        call_decompAndCopyData(A_dword_809AC2C);   /* load the chip prize graphics */
        message = 0xF;
    }

    lottery->unk_74 = message;
    lottery->unk_08 = next_state;
    return finish_with_script(A_TextScriptLottery86C67E4, 0xE);
}

/* battle_lotteryStep_809AB20(r5 = lottery state) -> Z set when the entry is finished */
Next battle_lotteryStep_809AB20(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    LotteryResult result = lottery_step(G(Rec_lottery_step_lottery, R5), G(Toolkit, R10), R2, R9, R11, R12);
    R1 = result.r1;
    SET_FLAGS_NZ(result.waiting);
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── get_valueFromIdPairTable ── */
enum {
    ID_PAIR_SIZE = 2,
    ID_PAIR_TERMINATOR = 0xFF,
    ID_PAIR_DEFAULT_VALUE = 0x1A,
};

/* Return the value for the first matching ID, or the default at the end of the table. */
u32 lookup_id_pair(u32 id) {
    for (const u8 *entry = byte_809AC68; ; entry += ID_PAIR_SIZE) {
        u8 key = entry[0];
        u8 value = entry[1];

        if (key == ID_PAIR_TERMINATOR)
            return ID_PAIR_DEFAULT_VALUE;
        if (key == id)
            return value;
    }
}

/* get_valueFromIdPairTable(r0 = id) -> r0 */
Next get_valueFromIdPairTable(void) {
    R0 = lookup_id_pair(R0);
    RETURN_TO_CALLER();
}

/* ── lottery_clearFlagAndRunScript_809AC70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline void call_ClearEventFlag_lottery_clearFlagAndRunScript_809AC70(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_chatbox_runScript_result_lottery_clearFlagAndRunScript_809AC70;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_lottery_clearFlagAndRunScript_809AC70 call_chatbox_runScript_lottery_clearFlagAndRunScript_809AC70(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_lottery_clearFlagAndRunScript_809AC70){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Game-term names for the lottery state struct fields used here. */
#define LOTTERY_STATE_SCRIPT_IDX_OFS  0x74  /* script index to run after the flag is cleared */
#define LOTTERY_STATE_FLAG_OFS        0x78  /* event flag bitfield to clear */

/* Clear the lottery's event flag, then run its result text script. */
static void lottery_clear_flag_and_run_script(Rec_lottery_clear_flag_and_run_script_lottery_state *lottery_state) {
    u32 entry_flag_bitfield = lottery_state->unk_78;
    u32 script_idx = lottery_state->unk_74;

    call_ClearEventFlag_lottery_clearFlagAndRunScript_809AC70(entry_flag_bitfield);
    call_chatbox_runScript_lottery_clearFlagAndRunScript_809AC70(A_TextScriptLottery86C67E4, script_idx);
}

/* lottery_clearFlagAndRunScript_809AC70: r5 = lottery state; returns r0 = 0 */
Next lottery_clearFlagAndRunScript_809AC70(void) {
    lottery_clear_flag_and_run_script(G(Rec_lottery_clear_flag_and_run_script_lottery_state, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── npc_lotteryTalkStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_runScript_impl(Toolkit *toolkit, u16 *archive, u32 script_idx);
/* generated wrapper: chatbox_runScript calls its typed function chatbox_runScript_impl directly (C values, no guest registers) */
static inline void call_chatbox_runScript_npc_lotteryTalkStep(u16 *archive, u32 script_idx) {
    chatbox_runScript_impl(&eToolkit, archive, script_idx);
}

/* npc_lotteryTalkStep: 0809AC88-0809ACA4 THUMB, bn6f asm28_0.s:2653.
 * Starts the lottery NPC's talk script, then sets the NPC's state byte to
 * 0x1C if the NPC's script index is 0xF afterwards, else 0. */

#define LOTTERY_SCRIPT_INDEX_DONE 0xF   /* script index that selects the 0x1C state */
#define LOTTERY_STATE_DONE        0x1C

/* Returns the state byte stored into the NPC. */
static u32 lottery_npc_talk_step(OverworldNPCObject *npc) {
    /* Run the lottery talk script from the NPC's current script index. */
    call_chatbox_runScript_npc_lotteryTalkStep(TextScriptLottery86C67E4, npc->Unk_74);

    /* Read the script index again, since the script may have changed it. */
    u32 state = (npc->Unk_74 == LOTTERY_SCRIPT_INDEX_DONE) ? LOTTERY_STATE_DONE : 0;

    /* The member name for the state byte is assumed: it was not in the supplied definitions. */
    npc->CurState = state;
    return state;
}

/* npc_lotteryTalkStep(r5 = NPC) -> r1 = stored state, r5 unchanged; Z set, N clear */
Next npc_lotteryTalkStep(void) {
    u32 npc_addr = R5;
    R1 = lottery_npc_talk_step(G(OverworldNPCObject, npc_addr));
    R5 = npc_addr;   /* the script call overwrites it */
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_resetObjectAndPlaceSprite_809ACA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_emotion_records(u32 record);
/* generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 calls its typed function spawn_emotion_records directly (C values, no guest registers) */
static inline void call_battle_spawnEStructRecordsFromTable_80465A0(u32 record) {
    spawn_emotion_records(record);
}

typedef struct { u32 r4, r5, r6, r7; } call_setFieldsInThreeTableEntries_811980C_result;
/* register form: generated wrapper: setFieldsInThreeTableEntries_811980C has no typed C interface yet */
static inline call_setFieldsInThreeTableEntries_811980C_result call_setFieldsInThreeTableEntries_811980C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(setFieldsInThreeTableEntries_811980C);
    return (call_setFieldsInThreeTableEntries_811980C_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setPositionForIdRange3_8119854_result_sub_809ACA4;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_sub_809ACA4 call_sprite_setPositionForIdRange3_8119854_sub_809ACA4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_sub_809ACA4){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Resets the flag byte at object+4, reloads the object's two table fields,
 * and positions the sprite at a fixed offset. */
static void reset_object_and_place_sprite(Rec_reset_object_and_place_sprite_object *object) {
    /* Clear the flag byte at object+4. */
    object->unk_04 = 0;

    /* Load the spawn table and set up its entries. Must run before the
     * fields below are read, since the call may change them. */
    call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_809AA24);

    u32 field7C = object->unk_7C;
    u32 field80 = object->unk_80;
    call_setFieldsInThreeTableEntries_811980C(field7C, field80, 0, 0);

    /* Place the sprite at (-48, 88). */
    call_sprite_setPositionForIdRange3_8119854_sub_809ACA4(0xFFFFFFD0, 0x58, 0);
}

/* battle_resetObjectAndPlaceSprite_809ACA4(r5 = object) -> r0 = 0, flags set from r0 */
Next battle_resetObjectAndPlaceSprite_809ACA4(void) {
    reset_object_and_place_sprite(G(Rec_reset_object_and_place_sprite_object, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_animateWindowOpen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6; bool v; } call_sprite_setPositionForIdRange3_8119854_result;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result call_sprite_setPositionForIdRange3_8119854(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result){ R2, R3, R4, R5, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r7, r8, r9, r10, r11, r12; } call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){ R1, R2, R3, R7, R8, R9, R10, R11, R12 };
}

/* Chatbox open-window animation, one frame. The chatbox's progress byte (+4) runs
 * up to CHATBOX_OPEN_MAX. While still below it, store the new progress and slide the
 * sprite; once past it, copy the target size and position from the owner object and
 * pin progress at the maximum. Returns 1 while still opening, 0 once finished. */
#define CHATBOX_PROGRESS      0x04   /* u8: open progress */
#define CHATBOX_TARGET_Y      0x05   /* u8: target Y, copied from owner */
#define CHATBOX_TARGET_W      0x06   /* u16: target width, copied from owner */
#define CHATBOX_OPEN_MAX      0x60
#define CHATBOX_SLIDE_BASE    0x58   /* sprite Y passed to the slide call */
#define CHATBOX_SLIDE_OFFSET  0x30   /* progress is shifted down by this for the slide X */
#define OWNER_PTR_FIELD       0x2C   /* ctx -> owner object pointer */
#define OWNER_TARGET_W        0x4C
#define OWNER_TARGET_Y        0x50

static u32 chatbox_stepOpenAnimation(Rec_chatbox_stepOpenAnimation_chatbox *chatbox, Toolkit *ctx) {
    u32 progress = (u32)chatbox->unk_04 + 0x10;
    bool stillOpening;

    if (progress <= CHATBOX_OPEN_MAX) {
        chatbox->unk_04 = progress;
        call_sprite_setPositionForIdRange3_8119854(progress - CHATBOX_SLIDE_OFFSET,
                                                   CHATBOX_SLIDE_BASE, 0);
        stillOpening = true;
    } else {
        Chatbox *owner = ctx->ChatboxPtr;
        chatbox->unk_06 = owner->TextParam1;
        chatbox->unk_05 = owner->TextParam2;
        chatbox->unk_04 = CHATBOX_OPEN_MAX;
        stillOpening = false;
    }

    call_entity_runAllUpdateHandlers_80465BC();
    call_battle_updateEStructSprites_80465F8();
    return stillOpening ? 1 : 0;
}

/* chatbox_animateWindowOpen: 0809ACD0-0809AD0C THUMB
 * inputs r5 (chatbox), r10 (ctx); returns 1 (still opening) or 0 in r0 */
Next chatbox_animateWindowOpen(void) {
    R0 = chatbox_stepOpenAnimation(G(Rec_chatbox_stepOpenAnimation_chatbox, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_updateSlideInCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, v; } call_TestEventFlagFromImmediate_result_sprite_updateSlideInCutscene;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sprite_updateSlideInCutscene call_TestEventFlagFromImmediate_sprite_updateSlideInCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sprite_updateSlideInCutscene){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool v; } call_sprite_setPositionForIdRange3_8119854_result_sprite_updateSlideInCutscene;
/* register form: generated wrapper: sprite_setPositionForIdRange3_8119854 has no typed C interface yet */
static inline call_sprite_setPositionForIdRange3_8119854_result_sprite_updateSlideInCutscene call_sprite_setPositionForIdRange3_8119854_sprite_updateSlideInCutscene(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sprite_setPositionForIdRange3_8119854);
    return (call_sprite_setPositionForIdRange3_8119854_result_sprite_updateSlideInCutscene){ R2, R3, R4, R5, R6, R7, OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_entity_runAllUpdateHandlers_80465BC_result_sprite_updateSlideInCutscene;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result_sprite_updateSlideInCutscene call_entity_runAllUpdateHandlers_80465BC_sprite_updateSlideInCutscene(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result_sprite_updateSlideInCutscene){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; bool c, v; } call_battle_updateEStructSprites_80465F8_result_sprite_updateSlideInCutscene;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result_sprite_updateSlideInCutscene call_battle_updateEStructSprites_80465F8_sprite_updateSlideInCutscene(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result_sprite_updateSlideInCutscene){ R1, R2, R3, R4, R5, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sprite_updateSlideInCutscene(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

typedef struct {
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 gateFlag;   /* final r0 and flags: 1 unless the chatbox mask flag is set */
} SlideInCutsceneResult;

/* Close the slide-in offset stored at sprite+4 by 16 (clamped at 0),
 * then reposition the sprite from it. */
static void slide_in_step(CutsceneState *sprite) {
    s32 offset = (u32)sprite->CutsceneParam32 - 0x10;
    if (offset < 0)
        offset = 0;
    sprite->CutsceneParam32 = offset;
    /* x = offset - 48 (the original adds 0xFFFFFFD0), y = 0x58, third argument 0 */
    call_sprite_setPositionForIdRange3_8119854_sprite_updateSlideInCutscene(offset - 0x30, 0x58, 0);
}

/* While EVENT_F5 is set, slide the sprite in. Then run the entity and
 * e-structure update handlers. The original pops r4-r7 on return, so
 * they come back as they went in. */
static SlideInCutsceneResult update_slide_in_cutscene(CutsceneState *sprite, u32 r4, u32 r6, u32 r7) {
    SlideInCutsceneResult out;

    /* TestEventFlag: Z is clear when the flag is set */
    if (!call_TestEventFlagFromImmediate_sprite_updateSlideInCutscene(0, EVENT_F5).z)
        slide_in_step(sprite);

    call_entity_runAllUpdateHandlers_80465BC_sprite_updateSlideInCutscene();
    call_battle_updateEStructSprites_80465F8_sprite_updateSlideInCutscene();

    /* Gate is 0 while the chatbox mask flag is set (Z), otherwise 1 */
    out.gateFlag = call_chatbox_mask_eFlags2009F38_sprite_updateSlideInCutscene(0x80) ? 0 : 1;

    out.r4 = r4;
    out.r5 = (u32)(uintptr_t)sprite;
    out.r6 = r6;
    out.r7 = r7;
    return out;
}

Next sprite_updateSlideInCutscene(void) {
    SlideInCutsceneResult res = update_slide_in_cutscene(G(CutsceneState, R5), R4, R6, R7);
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    SET_FLAGS_NZ(res.gateFlag);   /* the original's last flag-setting instruction is mov r0, r7 */
    RETURN_TO_CALLER();
}

/* ── clearBeastOutState ── */
/* EVENT_F5 as the two flag bytes passed to ClearEventFlagFromImmediate */
enum {
    EVENT_F5_BANK = 0x00,
    EVENT_F5_STATE = 0xF5,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flag_scratch; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R3 };
}

typedef struct {
    u32 scratch_a, scratch_b, scratch_c, scratch_d,
        scratch_e, scratch_f, scratch_g, scratch_h;
    bool carry, overflow;
} call_doPETEffect_8033fc0_result;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result call_doPETEffect_8033fc0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void init_effect_state(void);
void init_struct_2001010(void);
void clear_effect_active_flag(void);
u32 ack_new_flag_byte(void);

/* clearBeastOutState: clears the two beast-out event flags, runs the PET
 * effect setup and teardown calls, and returns the new-flag byte that was
 * acked. effect_arg is passed through to the PET effect call. */
static u32 clear_beast_out_state(u32 effect_arg) {
    /* clear event flag EVENT_F5 */
    call_ClearEventFlagFromImmediate(EVENT_F5_BANK, EVENT_F5_STATE);
    /* clear event flag EVENT_1725 */
    call_ClearEventFlagFromImmediate(EVENT_FLAG_BANK_BEAST_OUT, EVENT_FLAG_STATE_RESET);

    /* PET effect index 1 */
    call_doPETEffect_8033fc0(1, effect_arg);
    init_effect_state();
    init_struct_2001010();
    clear_effect_active_flag();
    return ack_new_flag_byte();
}

/* clearBeastOutState(effect_arg = R2) -> R1 = acked flag byte, R0 = 0, flags from R0 */
Next clearBeastOutState(void) {
    R1 = clear_beast_out_state(R2);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── pet_exitToPetMenuReturnZero_809ADA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 out_a, out_b, out_c, out_d, out_e, out_f, out_g; } call_pet_returnToPetMenu_result;
/* register form: generated wrapper: pet_returnToPetMenu has no typed C interface yet */
static inline call_pet_returnToPetMenu_result call_pet_returnToPetMenu(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(pet_returnToPetMenu);
    return (call_pet_returnToPetMenu_result){ R2, R3, R8, R9, R10, R11, R12 };
}

/* Forwards the caller's values unchanged to pet_returnToPetMenu, which ends the
 * scenario and restores the PET menu. The menu's results are left in the
 * machine state by the wrapper, so this function only reports success (0). */
static u32 return_to_pet_menu(u32 forward_a, u32 forward_b, u32 forward_c, u32 forward_d,
                              u32 forward_e, u32 forward_f, u32 forward_g) {
    call_pet_returnToPetMenu(forward_a, forward_b, forward_c, forward_d, forward_e, forward_f, forward_g);
    return 0;
}

/* pet_exitToPetMenuReturnZero_809ADA8: leave the current screen and return to the PET menu.
 * Always reports 0; the menu's own results come from pet_returnToPetMenu. */
Next pet_exitToPetMenuReturnZero_809ADA8(void) {
    R0 = return_to_pet_menu(R4, R5, R6, R7, R9, R11, R12);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 has no typed C interface yet */
static inline void call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4);
}

/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline void call_SetOWPlayerFacingDirection_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

/* register form: generated wrapper: ZeroOWPlayerNaviPaletteIndex has no typed C interface yet */
static inline void call_ZeroOWPlayerNaviPaletteIndex_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(void) {
    GUEST_CALL(ZeroOWPlayerNaviPaletteIndex);
}

void setup_overworld_player_sprite(Toolkit *toolkit);
/* generated wrapper: ow_player_setupOverworldSprite_809E4F8 calls its typed function setup_overworld_player_sprite directly (C values, no guest registers) */
static inline void call_sub_809E4F8(void) {
    setup_overworld_player_sprite(&eToolkit);
}

typedef struct { u32 r2; } call_SpawnOverworldMapObject_result_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00 call_SpawnOverworldMapObject_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00){ R2 };
}

/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline void call_SetEventFlag_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00 call_TestEventFlagFromImmediate_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline void call_camera_writeUnk03_14_80301b2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
}

typedef struct { u32 r3; } call_SetCameraXYZ_result;
/* register form: generated wrapper: SetCameraXYZ has no typed C interface yet */
static inline call_SetCameraXYZ_result call_SetCameraXYZ(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCameraXYZ);
    return (call_SetCameraXYZ_result){ R3 };
}

/* Spawn table: one 0x3C-byte record per entry, selected by a byte of the game state */
#define SPAWN_ENTRY_SIZE          0x3C
#define SPAWN_ENTRY_EVENT_FLAG    0x20  /* event flag to set on entry, 0 = none */
#define SPAWN_ENTRY_PLAYER_X      0x24
#define SPAWN_ENTRY_PLAYER_Y      0x28
#define SPAWN_ENTRY_PLAYER_FACING 0x2C
#define SPAWN_ENTRY_OBJECT_X      0x30
#define SPAWN_ENTRY_OBJECT_Y      0x34
#define SPAWN_ENTRY_OBJECT_PARAM  0x38

#define TOOLKIT_GAME_STATE_PTR    0x3C
#define GAME_STATE_SPAWN_INDEX    0x12

#define SPAWNED_MAP_OBJECT_TYPE   0x2E

/* Values the caller expects to survive this function. Spawning the map object
 * overwrites some of these registers, so they are handed back afterwards. */
typedef struct {
    u32 r4, r5, r7;
} CallerValues;

/* Place the player and a map object from the current spawn record, then center the
 * camera halfway between them. Returns the caller's values unchanged. */
static CallerValues load_spawn_and_center_camera(CutsceneState *object, Toolkit *toolkit, CallerValues caller) {
    GameState *game_state = toolkit->GameStatePtr;
    u32 spawn_index = game_state->LastMapChangeCounter;
    u32 entry = A_byte_809ADB4 + spawn_index * SPAWN_ENTRY_SIZE;

    /* set up the overworld player */
    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(
        LD32(entry + SPAWN_ENTRY_PLAYER_X), LD32(entry + SPAWN_ENTRY_PLAYER_Y), 0);
    call_SetOWPlayerFacingDirection_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(LD32(entry + SPAWN_ENTRY_PLAYER_FACING));
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(LD32(entry + SPAWN_ENTRY_PLAYER_FACING));
    call_ZeroOWPlayerNaviPaletteIndex_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00();
    call_sub_809E4F8();

    call_SpawnOverworldMapObject_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(SPAWNED_MAP_OBJECT_TYPE,
                                 LD32(entry + SPAWN_ENTRY_OBJECT_X),
                                 LD32(entry + SPAWN_ENTRY_OBJECT_Y),
                                 0,
                                 LD32(entry + SPAWN_ENTRY_OBJECT_PARAM));

    u32 event_flag = LD32(entry + SPAWN_ENTRY_EVENT_FLAG);
    if (event_flag != 0)
        call_SetEventFlag_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(event_flag);

    /* byte 4 of the calling object depends on whether the CopyBot is active */
    u32 object_value = 0x2D;
    call_TestEventFlagFromImmediate_result_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00 copybot =
        call_TestEventFlagFromImmediate_owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(0x17, 0x29);  /* EVENT_COPYBOT_ACTIVE */
    if (!copybot.z)
        object_value = 0x2E;
    object->CutsceneParam32 = object_value;

    /* the second argument is whatever the flag test left in r1 */
    call_camera_writeUnk03_14_80301b2(0, copybot.r1);

    /* center the camera on the midpoint of the player and the spawned object */
    s32 sum_x = LD32(entry + SPAWN_ENTRY_PLAYER_X) + LD32(entry + SPAWN_ENTRY_OBJECT_X);
    s32 sum_y = LD32(entry + SPAWN_ENTRY_PLAYER_Y) + LD32(entry + SPAWN_ENTRY_OBJECT_Y);
    call_SetCameraXYZ(sum_x >> 1, sum_y >> 1, 0);

    return caller;
}

/* owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(r5 = map object, r10 = toolkit) */
Next owMapObject_loadSpawnAndCenterCameraOnEntry_809AF00(void) {
    CallerValues kept = load_spawn_and_center_camera(G(CutsceneState, R5), G(Toolkit, R10), (CallerValues){ R4, R5, R7 });
    R4 = kept.r4;
    R5 = kept.r5;
    R7 = kept.r7;
    SET_FLAGS_NZ(0);  /* the original ends with `mov r0, #0` */
    RETURN_TO_CALLER();
}

/* ── owPlayer_prepareCopyBotScene_809AF7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 has no typed C interface yet */
static inline void call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4);
}

/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline void call_SetOWPlayerFacingDirection(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_809AF7C(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

typedef struct { u32 r3; } call_ZeroOWPlayerNaviPaletteIndex_result;
/* register form: generated wrapper: ZeroOWPlayerNaviPaletteIndex has no typed C interface yet */
static inline call_ZeroOWPlayerNaviPaletteIndex_result call_ZeroOWPlayerNaviPaletteIndex(void) {
    GUEST_CALL(ZeroOWPlayerNaviPaletteIndex);
    return (call_ZeroOWPlayerNaviPaletteIndex_result){ R3 };
}

/* Chooses the OW player state entry from byte_809ADB4 (0x3C bytes per entry, indexed by
 * the owner's form byte at +0x12). The entry at +0x10 is used unless EVENT_COPYBOT_ACTIVE
 * is set. Stores the chosen entry at out_addr+0x34, then applies its position, facing and
 * animation to the OW player. The original pops r4-r7 on exit, so r7 is left as it was on
 * entry; the adapter does not write it. */
static void apply_ow_player_state(Toolkit *owner, CutsceneState *out_addr) {
    GameState *player_data = owner->GameStatePtr;
    u32 form_index = player_data->LastMapChangeCounter;
    u32 entry = A_byte_809ADB4 + 0x3C * form_index;

    /* Z is clear when EVENT_COPYBOT_ACTIVE is set. */
    bool copybot_active = !call_TestEventFlagFromImmediate(0x17, 0x29).z;
    if (!copybot_active)
        entry += 0x10;

    out_addr->DefaultScriptTable = entry;

    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(
        LD32(entry + 0x4), LD32(entry + 0x8), LD32(entry + 0xC));
    call_SetOWPlayerFacingDirection(LD8(entry + 0x3));
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_sub_809AF7C(LD8(entry + 0x3));
    call_ZeroOWPlayerNaviPaletteIndex();
}

/* owPlayer_prepareCopyBotScene_809AF7C(r5 = out address, r10 = owner object) -> flags from r0 = 0 */
Next owPlayer_prepareCopyBotScene_809AF7C(void) {
    apply_ow_player_state(G(Toolkit, R10), G(CutsceneState, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_setupCoordTriggerRequest ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r5, r7, r8, r9, r10, r11, r12; } call_checkCoordinateTrigger_8031a7a_result;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result call_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result){ R0, R2, R3, R5, R7, R8, R9, R10, R11, R12 };
}

/* Offsets in the overworld player object */
#define PLAYER_COORDS      0x1C    /* start of the position vector */
#define PLAYER_Z           0x24    /* height, 16.16 fixed point */

/* Offsets in the request block being filled in */
#define REQUEST_BYTE_4     0x04
#define REQUEST_BYTE_5     0x05
#define REQUEST_VARIANT    0x06
#define REQUEST_HALF_18    0x18
#define REQUEST_HALF_1A    0x1A

#define FIRST_TRIGGER_ID   0xC0    /* trigger id that maps to table entry 0 */
#define HIGH_GROUND_Z      0x3C

/* Fill in a request based on the coordinate trigger the player is standing on.
 * Returns the player's integer height (the original leaves it in r1). */
static s32 setup_coord_trigger_request(Toolkit *toolkit, CutsceneState *request) {
    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    u32 trigger_id = call_checkCoordinateTrigger_8031a7a((uintptr_t)player + PLAYER_COORDS).r0;

    request->CutsceneParam32 = dword_809B050[(trigger_id - FIRST_TRIGGER_ID)];
    request->Unk_05 = 0x1A;

    /* the variant and its parameter depend on how high the player is */
    player = game_state->OverworldPlayerObjectPtr;
    s32 height = (s32)player->Z >> 16;
    bool is_high = height >= HIGH_GROUND_Z;

    request->Unk_06 = is_high ? 2 : 3;
    request->CutsceneScript4LongPauseTimer = is_high ? 0 : 0x18;
    request->CutsceneScript3LongPauseTimer = 0xFFFF;

    return height;
}

/* ow_setupCoordTriggerRequest(r5 = request, r10 = toolkit) -> r1 = player height, Z set */
Next ow_setupCoordTriggerRequest(void) {
    R1 = (u32)setup_coord_trigger_request(G(Toolkit, R10), G(CutsceneState, R5));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_beastTransformStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ow_beastTransformStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 zero_ow_player_navi_palette_index(void);
/* generated wrapper: ZeroOWPlayerNaviPaletteIndex calls its typed function zero_ow_player_navi_palette_index directly (C values, no guest registers) */
static inline void call_ZeroOWPlayerNaviPaletteIndex_ow_beastTransformStep(void) {
    zero_ow_player_navi_palette_index();
}

u32 store_ow_player_navi_palette_index(u8 palette_index);
/* generated wrapper: SetOWPlayerNaviPaletteIndex calls its typed function store_ow_player_navi_palette_index directly (C values, no guest registers) */
static inline void call_SetOWPlayerNaviPaletteIndex(u32 palette_index) {
    store_ow_player_navi_palette_index((u8)palette_index);
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_SpawnOverworldMapObject_result_ow_beastTransformStep;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_ow_beastTransformStep call_SpawnOverworldMapObject_ow_beastTransformStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_ow_beastTransformStep){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ow_beastTransformStep: 0809B054-0809B0D8 THUMB.
 * Updates the unit's beast-form state from the controller timer. On a form change, or
 * when a beast form has no pending flag, it plays the transition sound, updates the navi
 * palette, and spawns the beast map object at the object's position. */

/* Result of one step. flags is the value r0 holds at exit; the adapter sets N/Z from it.
 * r4 and r5 are the values the original restores with its pop. */
typedef struct {
    u32 flags;
    u32 r1, r2, r3;
    u32 r4, r5;
} BeastStepResult;

/* The beast controller is at owner+0x3C; its +0x18 field points to the map object. */
static OWPlayerObject *beast_object(Toolkit *owner) {
    return owner->GameStatePtr->OverworldPlayerObjectPtr;
}

/* The object's +0x24 field is 16.16 fixed point; its integer part is the timer. */
static s32 beast_timer_whole(Toolkit *owner) {
    return (s32)beast_object(owner)->Z >> 16;
}

/* No change: r1 is the current form, r2 and r3 pass through unchanged. */
static BeastStepResult unchanged_result(u32 form, u32 in_r2, u32 in_r3) {
    BeastStepResult res = { .flags = 1, .r1 = form, .r2 = in_r2, .r3 = in_r3 };
    return res;
}

/* Plays the transition sound, switches the navi palette, and spawns the beast map object.
 * Positions are read before the sound call, as in the original. */
static BeastStepResult beast_transition(Toolkit *owner, u32 sound_id, u32 z_bias, bool to_beast) {
    u32 obj = (u32)(uintptr_t)beast_object(owner);
    u32 x = LD16(obj + 0x1E) - 0x40;
    u32 y = LD16(obj + 0x22) + 0x40;
    u32 z = LD16(obj + 0x26) + z_bias;

    call_PlaySoundEffect_ow_beastTransformStep(sound_id, y);
    if (to_beast)
        call_SetOWPlayerNaviPaletteIndex(4);
    else
        call_ZeroOWPlayerNaviPaletteIndex_ow_beastTransformStep();

    call_SpawnOverworldMapObject_result_ow_beastTransformStep spawn =
        call_SpawnOverworldMapObject_ow_beastTransformStep(0xB, x << 16, y << 16, z << 16, 0x48020000);
    BeastStepResult res = { .flags = 0, .r1 = spawn.r1, .r2 = spawn.r2, .r3 = spawn.r3 };
    return res;
}

/* The state machine proper. unit = r5 (beast state block), owner = r10. */
static BeastStepResult beast_step_core(CutsceneState *unit, Toolkit *owner, u32 in_r2, u32 in_r3) {
    /* The form becomes 2 once the timer reaches 60, otherwise 3. */
    u32 new_form = 3;
    if (beast_timer_whole(owner) >= 60)
        new_form = 2;
    unit->Unk_07 = new_form;

    u32 old_form = unit->Unk_06;
    if (old_form == 2) {
        /* Already in beast form: stop while the pending flag is set. */
        if (unit->OWPlayerCoordSpecialTimer != 0)
            return unchanged_result(old_form, in_r2, in_r3);
        return beast_transition(owner, 0xE2, 0x50, true);
    }

    /* Form unchanged: nothing to do. */
    if (new_form == old_form)
        return unchanged_result(old_form, in_r2, in_r3);

    return beast_transition(owner, 0xE1, 0x40, false);
}

/* r4 and r5 come back to their entry values, as the original's pop restores them. */
static BeastStepResult beast_transform_step(CutsceneState *unit, Toolkit *owner, u32 in_r2, u32 in_r3, u32 in_r4) {
    BeastStepResult res = beast_step_core(unit, owner, in_r2, in_r3);
    res.r4 = in_r4;
    res.r5 = (uintptr_t)unit;
    return res;
}

/* Thin adapter: r5 = unit, r10 = owner, r2/r3/r4 pass through. */
Next ow_beastTransformStep(void) {
    BeastStepResult res = beast_transform_step(G(CutsceneState, R5), G(Toolkit, R10), R2, R3, R4);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R4 = res.r4;
    R5 = res.r5;
    SET_FLAGS_NZ(res.flags);
    RETURN_TO_CALLER();
}

/* ── ow_periodicObjectSpawner ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_SpawnOverworldMapObject_result;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result call_SpawnOverworldMapObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Periodic overworld map-object spawner (per-frame tick handler of an
 * overworld object, r5 = object, r10 = toolkit).
 *
 * The object's signed 16-bit lifetime at +0x1A is decremented every tick.
 * Whether the spawner is "armed" depends on the object's mode bytes:
 *   - byte +6 == 2: armed once the lifetime has run out (<= 0),
 *   - otherwise:    armed while the lifetime is still running (> 0)
 *                   and byte +7 == 2.
 * While armed, a tick counter at +0x18 is incremented and every 8th tick a
 * map object is spawned through SpawnOverworldMapObject, taking its position
 * data from the map state block reached via toolkit->+0x3C.
 *
 * Register contract: outputs nz (set from the final r0 = 1), r1 is unchanged
 * when not armed, 7 (the period mask) when armed between spawns, and the
 * callee's r1 on the spawn path; r2/r3 are left behind by
 * SpawnOverworldMapObject on the spawn path (the wrapper leaves them in
 * place), and r4-r7 are restored to their entry values by the original's
 * push/pop — so they are passed in and handed back unchanged even though the
 * callee runs over them. */
typedef struct {
    u32 r1;                /* period mask or callee's r1, else entry value */
    u32 r4, r5, r6, r7;    /* saved-register values to restore afterwards */
} OwPeriodicSpawnRegs;

static OwPeriodicSpawnRegs periodic_object_spawn(u32 r1, u32 r4, CutsceneState *r5, u32 r6, u32 r7, Toolkit *toolkit)
{
    OwPeriodicSpawnRegs regs;
    regs.r1 = r1;
    regs.r4 = r4; regs.r5 = (u32)(uintptr_t)r5; regs.r6 = r6; regs.r7 = r7;

    /* Count the signed lifetime down; the decrement is done in 32 bits but
     * only the low half is stored back. */
    s32 life = (u32)(s16)r5->CutsceneScript4LongPauseTimer - 1;
    r5->CutsceneScript4LongPauseTimer = life;

    bool armed;
    if (r5->Unk_06 == 2) {
        armed = life <= 0;                          /* fire after expiry */
    } else {
        armed = life > 0 && r5->Unk_07 == 2;       /* fire while alive  */
    }
    if (!armed)
        return regs;

    /* Period gate: bump the tick counter at +0x18, act on every 8th tick. */
    u32 tick = (u32)r5->CutsceneScript3LongPauseTimer + 1;
    r5->CutsceneScript3LongPauseTimer = tick;
    regs.r1 = 7;
    if (tick & 7)
        return regs;

    /* toolkit->+0x3C is the map state, its +0x18 the spawn parameter block:
     * +1C/+20/+24 are the three spawn arguments, and the object's mode byte
     * +7 selects the object kind (folded into the high half of r4's constant). */
    GameState *map_state = toolkit->GameStatePtr;
    OWPlayerObject *spawn_data = map_state->OverworldPlayerObjectPtr;
    u32 kind       = 0x48000001u | ((u32)r5->Unk_07 << 16);

    regs.r1 = call_SpawnOverworldMapObject(0xB,
                                           spawn_data->X,
                                           spawn_data->Y,
                                           spawn_data->Z,
                                           kind).r1;
    return regs;
}

/* ow_periodicObjectSpawner (0x0809B0D8)
 * inputs: r5 r10 lr; outputs: nz r1 r2 r3 r4 r5 r7; preserved: r4 r5 r6 r7 */
Next ow_periodicObjectSpawner(void) {
    OwPeriodicSpawnRegs regs = periodic_object_spawn(R1, R4, G(CutsceneState, R5), R6, R7, G(Toolkit, R10));
    R1 = regs.r1;
    R4 = regs.r4, R5 = regs.r5, R6 = regs.r6, R7 = regs.r7;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809B130 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_checkCoordinateTrigger_8031a7a_result_sub_809B130;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result_sub_809B130 call_checkCoordinateTrigger_8031a7a_sub_809B130(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result_sub_809B130){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result_sub_809B130;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_sub_809B130 call_TestEventFlagFromImmediate_sub_809B130(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_sub_809B130){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3; } call_StartCutscene_result_sub_809B130;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result_sub_809B130 call_StartCutscene_sub_809B130(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result_sub_809B130){ R1, R2, R3 };
}

#define COPYBOT_TRIGGER_MIN 0xC0
#define COPYBOT_TRIGGER_MAX 0xCF

/* If the player is standing on one of the coordinate triggers 0xC0..0xCF,
 * start a cutscene: the Copybot cutscene when EVENT_COPYBOT_ACTIVE is set,
 * otherwise the entrance-interact cutscene. Always returns 0. */
static u32 start_copybot_trigger_cutscene(Toolkit *ctx_base) {
    GameState *obj = ctx_base->GameStatePtr;
    s32 trigger = call_checkCoordinateTrigger_8031a7a_sub_809B130((u32)(uintptr_t)obj->OverworldPlayerObjectPtr + 0x1C).r0;

    if (trigger < COPYBOT_TRIGGER_MIN || trigger > COPYBOT_TRIGGER_MAX)
        return 0;

    /* EVENT_COPYBOT_ACTIVE = flag (0x17, 0x29); Z clear when the flag is set */
    if (!call_TestEventFlagFromImmediate_sub_809B130(0x17, 0x29).z) {
        call_StartCutscene_sub_809B130(A_byte_809AFC0, 0);
    } else {
        call_StartCutscene_sub_809B130(A_CutsceneScriptEntranceInteract_8098384, 0x08010002);
    }
    return 0;
}

/* sub_809B130(r10 = context base) -> r0 = 0 */
Next sub_809B130(void) {
    R0 = start_copybot_trigger_cutscene(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── owPlayer_applyStepAnimTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline void call_SetOWPlayerFacingDirection_owPlayer_applyStepAnimTable(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owPlayer_applyStepAnimTable(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

/* Step animation table: 4-byte entries of { anim byte, facing byte, fixed anim select, unused }. */
#define STEP_ANIM_TABLE       A_byte_809B7D4
#define STEP_ANIM_ENTRY_SIZE  4

/* Copies the table entry for the player's current step into dst, sets the
 * player's facing and fixed animation, and clears the byte at owner+0x10.
 * Returns 0. */
static u32 apply_step_anim_table(CutsceneState *dst, Toolkit *player) {
    /* Step index lives at player->state(+0x3C)->[4]. */
    GameState *state = player->GameStatePtr;
    u32 stepIndex = state->MapGroup;
    Rec_byte_809B7D4 *entry = G(Rec_byte_809B7D4, STEP_ANIM_TABLE + stepIndex * STEP_ANIM_ENTRY_SIZE);

    u32 animByte = entry->unk_00;
    u32 facing = entry->unk_01;

    dst->CutsceneParam32 = animByte;
    dst->Unk_05 = facing;

    call_SetOWPlayerFacingDirection_owPlayer_applyStepAnimTable(facing);
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owPlayer_applyStepAnimTable(entry->unk_02);

    /* Clear the flag byte in the player's owner object. */
    Warp2011bb0 *owner = player->Warp2011bb0_Ptr;
    owner->WarpState = 0;

    return 0;
}

Next owPlayer_applyStepAnimTable(void) {
    R0 = apply_step_anim_table(G(CutsceneState, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_storeFacingDir4to7 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ow_player_facing_direction(u32 toolkit);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

/* ow_storeFacingDir4to7: 0809B7EC-0809B800 THUMB, bn6f asm28_0.s:3472
 *
 * Reads the overworld player's facing direction, rotates it by 4 steps
 * (mod 8), and stores the result as a byte in the overworld object.
 */
#define OW_FACING_MASK         7
#define OW_FACING_ROTATE       4

static void store_facing_dir_4to7(OverworldNPCObject *object) {
    u32 facing = call_GetOWPlayerFacingDirection();
    u32 rotated = (facing + OW_FACING_ROTATE) & OW_FACING_MASK;
    object->MovementDistance = rotated;
}

/* ow_storeFacingDir4to7(r5 = object base) -> r0 = 0, r1 = 7, Z set */
Next ow_storeFacingDir4to7(void) {
    store_facing_dir_4to7(G(OverworldNPCObject, R5));
    R1 = OW_FACING_MASK;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_mapObject_initFromTableEntry_809B800 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6; } call_SpawnOverworldMapObject_result_sub_809B800;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_sub_809B800 call_SpawnOverworldMapObject_sub_809B800(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_sub_809B800){ R2, R4, R5, R6 };
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result_sub_809B800;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_809B800 call_SetEventFlagFromImmediate_sub_809B800(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_809B800){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlag_result_sub_809B800;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result_sub_809B800 call_ClearEventFlag_sub_809B800(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result_sub_809B800){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-entry data table: one 0x34-byte record per index. */
#define ENTRY_SIZE            0x34
#define ENTRY_SPAWN_X         0x10   /* s16 */
#define ENTRY_SPAWN_Y         0x12   /* s16 */
#define ENTRY_SPAWN_Z         0x14   /* s16 */
#define ENTRY_SPAWN_PARAM     0x16   /* u16, halved before use */
#define ENTRY_WORK_VALUE      0x1E   /* u16 */
#define ENTRY_FLAG_TO_CLEAR   0x20   /* u16 event flag, 0 = none */

#define SPAWNED_OBJECT_TYPE   0xC

/* Set up an object from its table entry: record the entry, spawn the matching
 * overworld map object, and reset the related event flags. */
static void init_object_from_entry(Rec_init_object_from_entry_self *self) {
    const Rec_byte_809B174 *entry = &byte_809B174[self->unk_08];
    self->unk_34 = (u32)(uintptr_t)entry;

    /* Work area inside the object, starting with the spawn parameters. */
    Rec_init_object_from_entry_work *work = G(Rec_init_object_from_entry_work, (u32)(uintptr_t)self + 0x70);

    /* Spawn position in 16.16 fixed point. */
    u32 x = (u32)entry->unk_10 << 16;
    work->unk_00 = x;
    u32 y = (u32)entry->unk_12 << 16;
    work->unk_04 = y;
    u32 z = (u32)entry->unk_14 << 16;
    work->unk_08 = z;
    u32 param = entry->unk_16 >> 1;
    work->unk_0C = param;

    u32 spawned = call_SpawnOverworldMapObject_sub_809B800(SPAWNED_OBJECT_TYPE, x, y, z, param).r5;
    work->unk_10 = spawned;
    work->unk_14 = entry->unk_1E;
    work->unk_1C = 0;
    self->unk_14 = 0;

    call_SetEventFlagFromImmediate_sub_809B800(0, 0x38);   /* EVENT_38 */
    call_SetEventFlagFromImmediate_sub_809B800(0, 0x39);   /* EVENT_39 */

    u32 flag = entry->unk_20;
    if (flag != 0)
        call_ClearEventFlag_sub_809B800(flag);
}

/* ow_mapObject_initFromTableEntry_809B800(r5 = object); r1-r3 are left as the callees set them */
Next ow_mapObject_initFromTableEntry_809B800(void) {
    u32 saved_r4 = R4, self = R5, saved_r6 = R6;
    init_object_from_entry(G(Rec_init_object_from_entry_self, self));
    R4 = saved_r4;      /* spawning overwrites r4-r6; the caller expects them back */
    R5 = self;
    R6 = saved_r6;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── object_setEventFlagsLoadRecord ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result_object_setEventFlagsLoadRecord;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_object_setEventFlagsLoadRecord call_SetEventFlagFromImmediate_object_setEventFlagsLoadRecord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_object_setEventFlagsLoadRecord){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define OBJECT_RECORD_INDEX_OFFSET 0x08   /* byte: which record this object uses */
#define OBJECT_RECORD_PTR_OFFSET   0x34   /* word: address of that record */
#define OBJECT_RECORD_SIZE         0x34

/* Point the object at its ROM record, then set event flags 0x38 and 0x39. */
static void set_event_flags_and_load_record(Rec_set_event_flags_and_load_record_object *object) {
    u32 record_index = object->unk_08;
    u32 record = A_byte_809B174 + record_index * OBJECT_RECORD_SIZE;

    object->unk_34 = record;

    /* The setter takes a flag number split into high and low bytes. */
    call_SetEventFlagFromImmediate_object_setEventFlagsLoadRecord(EVENT_38 >> 8, EVENT_38 & 0xFF);
    call_SetEventFlagFromImmediate_object_setEventFlagsLoadRecord(EVENT_39 >> 8, EVENT_39 & 0xFF);
}

/* object_setEventFlagsLoadRecord(r5 = object); r1 and r3 are left as the last flag call set them */
Next object_setEventFlagsLoadRecord(void) {
    set_event_flags_and_load_record(G(Rec_set_event_flags_and_load_record_object, R5));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutscene_stepMoveByPhaseTableThenSound_809B890 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; Rec_add_phase_table_step_obj *r6; } call_cutscene_addPhaseTableStepToXY_809B9EC_result;
/* register form: generated wrapper: cutscene_addPhaseTableStepToXY_809B9EC has no typed C interface yet */
static inline call_cutscene_addPhaseTableStepToXY_809B9EC_result call_cutscene_addPhaseTableStepToXY_809B9EC(u32 r3, u32 r4, u32 r6) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(cutscene_addPhaseTableStepToXY_809B9EC);
    return (call_cutscene_addPhaseTableStepToXY_809B9EC_result){ R1, R2, R3, G(Rec_add_phase_table_step_obj, R6) };
}

typedef struct { u32 r1, r3; bool z, n; } call_checkSubEntryHiddenFlag_8002E04_result;
/* register form: generated wrapper: checkSubEntryHiddenFlag_8002E04 has no typed C interface yet */
static inline call_checkSubEntryHiddenFlag_8002E04_result call_checkSubEntryHiddenFlag_8002E04(u32 r5) {
    R5 = r5;
    GUEST_CALL(checkSubEntryHiddenFlag_8002E04);
    return (call_checkSubEntryHiddenFlag_8002E04_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_cutscene_stepMoveByPhaseTableThenSound_809B890;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_cutscene_stepMoveByPhaseTableThenSound_809B890 call_PlaySoundEffect_cutscene_stepMoveByPhaseTableThenSound_809B890(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_cutscene_stepMoveByPhaseTableThenSound_809B890){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets in the object (r5) and its phase-table control block (obj + 0x70). */
#define PHASE_OBJ_FRAME_COUNTER   0x14  /* object's frame counter */
#define PHASE_OBJ_TABLE_PTR       0x34  /* pointer to the phase table */
#define PHASE_OBJ_CTRL_BLOCK      0x70  /* offset of the control block from the object */
#define PHASE_CTRL_COUNTDOWN      0x14  /* control block: frames until the next step */
#define PHASE_CTRL_SUB_ENTRY_PTR  0x10  /* control block: sub-entry for the hidden-flag check */
#define PHASE_CTRL_SOUND_PLAYED   0x1C  /* control block: sound already triggered */
#define PHASE_TABLE_THRESHOLD_0   0x18  /* phase table: end frame of phase 0 */
#define PHASE_TABLE_THRESHOLD_1   0x1A  /* phase table: end frame of phase 1 */
#define PHASE_TABLE_THRESHOLD_2   0x1C  /* phase table: end frame of phase 2 */
#define PHASE_SOUND_EFFECT_ID     0x18C /* 0x8D + 0xFF */

/* Values the adapter writes back to the guest registers. */
struct PhaseStepOut {
    u32 r0;  /* 0 = all phases done, 1 = step queued */
    u32 r3;  /* left by the last call; the frame counter when no step was queued */
    u32 r4;  /* restored to entry value */
    u32 r5;  /* the object, restored */
    u32 r6;  /* restored to entry value */
    u32 r7;  /* restored to entry value */
};

/* Advances the object's frame counter and countdown, queues the current
 * phase-table step, and plays the sound once when the sub-entry check passes.
 * The original restores r4-r7 on every exit, so the entry values are passed in
 * and returned unchanged. */
static struct PhaseStepOut step_phase_table(Rec_step_phase_table_obj *obj, u32 savedR4, u32 savedR6, u32 savedR7) {
    struct PhaseStepOut out;
    Rec_step_phase_table_table *table = obj->unk_34;
    u32 ctrl = (u32)(uintptr_t)obj + PHASE_OBJ_CTRL_BLOCK;
    u32 frame;
    s32 countdown;
    u32 phase;
    call_cutscene_addPhaseTableStepToXY_809B9EC_result step;

    out.r4 = savedR4;
    out.r5 = (u32)(uintptr_t)obj;
    out.r6 = savedR6;
    out.r7 = savedR7;

    /* Advance the object's frame counter. */
    frame = obj->unk_14 + 1;
    obj->unk_14 = frame;

    /* Count the control block's countdown down, but never below zero. */
    countdown = LD32(ctrl + PHASE_CTRL_COUNTDOWN);
    if (countdown >= 1)
        ST32(ctrl + PHASE_CTRL_COUNTDOWN, countdown - 1);

    /* Pick the phase from the frame counter. */
    if ((s32)frame < (s32)table->unk_18) {
        phase = 0;
    } else if ((s32)frame < (s32)table->unk_1A) {
        phase = 1;
    } else if ((s32)frame < (s32)table->unk_1C) {
        phase = 2;
    } else {
        /* All phases finished: nothing queued, r3 still holds the frame counter. */
        out.r0 = 0;
        out.r3 = frame;
        return out;
    }

    /* Queue this phase's movement step. */
    step = call_cutscene_addPhaseTableStepToXY_809B9EC(A_byte_809B8F0, phase, ctrl);
    out.r0 = 1;
    out.r3 = step.r3;

    /* The callee hands back r6, and the original continues with that value. */
    ctrl = (u32)(uintptr_t)step.r6;

    /* Play the sound once, after the sub-entry check passes. */
    if (LD32(ctrl + PHASE_CTRL_SOUND_PLAYED) == 0) {
        call_checkSubEntryHiddenFlag_8002E04_result sub =
            call_checkSubEntryHiddenFlag_8002E04(LD32(ctrl + PHASE_CTRL_SUB_ENTRY_PTR));
        out.r3 = sub.r3;
        if (!sub.z) {
            call_PlaySoundEffect_result_cutscene_stepMoveByPhaseTableThenSound_809B890 sound;
            ST32(ctrl + PHASE_CTRL_SOUND_PLAYED, 1);
            /* r2 is the value left by the step call. */
            sound = call_PlaySoundEffect_cutscene_stepMoveByPhaseTableThenSound_809B890(PHASE_SOUND_EFFECT_ID, step.r2);
            out.r3 = sound.r3;
        }
    }
    return out;
}

/* cutscene_stepMoveByPhaseTableThenSound_809B890 (r5 = object) -> r0, nz.
 * Entry r4, r6, r7 are read first, since the callees may change them. */
Next cutscene_stepMoveByPhaseTableThenSound_809B890(void) {
    struct PhaseStepOut out = step_phase_table(G(Rec_step_phase_table_obj, R5), R4, R6, R7);
    R0 = out.r0, R3 = out.r3, R4 = out.r4, R5 = out.r5;
    R6 = out.r6, R7 = out.r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_mapObject_refreshCameraFocus_809B910 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SetEventFlagFromImmediate_result_sub_809B910;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_sub_809B910 call_SetEventFlagFromImmediate_sub_809B910(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_sub_809B910){ R3 };
}

typedef struct { u32 r3; } call_ClearEventFlag_result_sub_809B910;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result_sub_809B910 call_ClearEventFlag_sub_809B910(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result_sub_809B910){ R3 };
}

typedef struct { u32 r2; } call_camera_writeUnk03_14_80301b2_result_sub_809B910;
/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline call_camera_writeUnk03_14_80301b2_result_sub_809B910 call_camera_writeUnk03_14_80301b2_sub_809B910(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
    return (call_camera_writeUnk03_14_80301b2_result_sub_809B910){ R2 };
}

/* Sign-extended 16-bit value as 16.16 fixed point (ldrsh, then lsl #16). */
static u32 fixed16_from_s16(s32 v) {
    return v << 16;
}

/* Fill this object's camera request record (obj + 0x70) from the object's
 * data block (obj + 0x34), set two event flags, clear the flag named in the
 * data block if one is given, then hand the record to the camera. */
static void refresh_camera_focus(Rec_refresh_camera_focus_obj *obj) {
    Rec_refresh_camera_focus_data *data = obj->unk_34;     /* per-object data block */
    Rec_refresh_camera_focus_cam *cam = G(Rec_refresh_camera_focus_cam, (u32)(uintptr_t)obj + 0x70);            /* camera request record */
    u32 entry_flag;

    /* Focus position in 16.16 fixed point, then the remaining record fields. */
    cam->unk_00 = fixed16_from_s16(data->unk_22);
    cam->unk_04 = fixed16_from_s16(data->unk_24);
    cam->unk_08 = fixed16_from_s16(data->unk_26);
    cam->unk_0C = data->unk_28 >> 1;
    cam->unk_18 = data->unk_30;
    cam->unk_14 = 0x10;
    cam->unk_1C = 0;
    obj->unk_14 = 0;

    call_SetEventFlagFromImmediate_sub_809B910(0, 0x38);   /* EVENT_38 */
    call_SetEventFlagFromImmediate_sub_809B910(0, 0x39);   /* EVENT_39 */

    entry_flag = data->unk_32;
    if (entry_flag != 0)
        call_ClearEventFlag_sub_809B910(entry_flag);

    obj->unk_09 = 0;
    call_camera_writeUnk03_14_80301b2_sub_809B910(1, (u32)(uintptr_t)cam);
}

Next ow_mapObject_refreshCameraFocus_809B910(void) {
    refresh_camera_focus(G(Rec_refresh_camera_focus_obj, R5));
    SET_FLAGS_NZ(0);      /* final mov r0, #0 sets N = 0, Z = 1 */
    RETURN_TO_CALLER();
}

/* ── cutscene_stepMoveByPhaseTable_809B974 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; Rec_add_phase_table_step_obj *r6; } call_cutscene_addPhaseTableStepToXY_809B9EC_result_cutscene_stepMoveByPhaseTable_809B974;
/* register form: generated wrapper: cutscene_addPhaseTableStepToXY_809B9EC has no typed C interface yet */
static inline call_cutscene_addPhaseTableStepToXY_809B9EC_result_cutscene_stepMoveByPhaseTable_809B974 call_cutscene_addPhaseTableStepToXY_809B9EC_cutscene_stepMoveByPhaseTable_809B974(u32 r3, u32 r4, u32 r6) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(cutscene_addPhaseTableStepToXY_809B9EC);
    return (call_cutscene_addPhaseTableStepToXY_809B9EC_result_cutscene_stepMoveByPhaseTable_809B974){ R1, R2, R3, G(Rec_add_phase_table_step_obj, R6) };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_cutscene_stepMoveByPhaseTable_809B974;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_cutscene_stepMoveByPhaseTable_809B974 call_PlaySoundEffect_cutscene_stepMoveByPhaseTable_809B974(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_cutscene_stepMoveByPhaseTable_809B974){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* cutscene_stepMoveByPhaseTable_809B974: advance a scripted move by one frame.
 * Counts down the move timer (sets obj+0x09 when it runs out), picks the current
 * phase from the frame count and the table's three thresholds, queues that phase's
 * step, and plays the move sound once. The original pops r4-r7 back to their entry
 * values, so those are passed in and returned unchanged. */

#define MOVE_SOUND_ID 0x18D   /* 0x8E + 0xFF in the original */

typedef struct {
    u32 r4, r5, r6, r7;
} StepMoveRegs;

static StepMoveRegs cutscene_step_move_by_phase_table(Rec_cutscene_step_move_by_phase_table_obj *obj, u32 entry_r4,
                                                      u32 entry_r6, u32 entry_r7) {
    Rec_cutscene_step_move_by_phase_table_table *table = obj->unk_34;   /* phase table with three u16 thresholds */
    u32 sub = (u32)(uintptr_t)obj + 0x70;           /* sub-object: move timer at +0x18, sound flag at +0x1C */
    u32 frame;
    u32 phase = 0;
    call_cutscene_addPhaseTableStepToXY_809B9EC_result_cutscene_stepMoveByPhaseTable_809B974 step;
    StepMoveRegs out;

    /* Advance the frame counter and count down the move timer. */
    frame = obj->unk_14 + 1;
    obj->unk_14 = frame;
    {
        s32 timer = LD32(sub + 0x18);
        if (timer < 1)
            obj->unk_09 = 1;                 /* timer ran out */
        else
            ST32(sub + 0x18, timer - 1);
    }

    /* Phase = how many of the three thresholds the frame has reached (0..3). */
    if ((s32)frame >= (s32)table->unk_2A) {
        phase = 1;
        if ((s32)frame >= (s32)table->unk_2C) {
            phase = 2;
            if ((s32)frame >= (s32)table->unk_2E)
                phase = 3;
        }
    }

    /* Queue this frame's step of the move. The callee leaves its r6 (the
     * sub-object pointer) and r2 in place, and both are read back from the result. */
    step = call_cutscene_addPhaseTableStepToXY_809B9EC_cutscene_stepMoveByPhaseTable_809B974(A_byte_809B9CC, phase, sub);
    sub = (u32)(uintptr_t)step.r6;

    /* Play the move sound the first time this move reaches its sound flag. */
    if (LD32(sub + 0x1C) == 0) {
        ST32(sub + 0x1C, 1);
        call_PlaySoundEffect_cutscene_stepMoveByPhaseTable_809B974(MOVE_SOUND_ID, step.r2);
    }

    out.r4 = entry_r4;
    out.r5 = (u32)(uintptr_t)obj;
    out.r6 = entry_r6;
    out.r7 = entry_r7;
    return out;
}

/* cutscene_stepMoveByPhaseTable_809B974(r5 = object) -> flags NZ from the final mov r0,#1 */
Next cutscene_stepMoveByPhaseTable_809B974(void) {
    StepMoveRegs regs = cutscene_step_move_by_phase_table(G(Rec_cutscene_step_move_by_phase_table_obj, R5), R4, R6, R7);
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;   /* preserved by the original's pop */
    R7 = regs.r7;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── cutscene_addPhaseTableStepToXY_809B9EC ── */
/* Result of one phase-table step: the updated X and Y positions, the scaled
 * Y delta left in r2, and the object pointer, which is unchanged. */
typedef struct {
    u32 x;   /* r1: new X position, stored at obj+0 */
    u32 dy;  /* r2: scaled Y delta (the original leaves it in r2) */
    u32 y;   /* r3: new Y position, stored at obj+4 */
    Rec_add_phase_table_step_obj *obj; /* r6: object pointer, unchanged */
} StepResult;

/* Advance an object's X/Y position by one step of a phase table.
 * table:      base of the phase table (r3 on entry)
 * step_index: index into the table, scaled by 2 (r4 on entry)
 * obj:        object whose phase index is at +0xC and whose X/Y are at +0/+4 */
static StepResult add_phase_table_step(u32 table, u32 step_index, Rec_add_phase_table_step_obj *obj) {
    /* Each phase is 8 bytes; each step is a pair of signed bytes (dx, dy). */
    u32 phase_offset = obj->unk_0C << 3;
    Rec_add_phase_table_step_entry *entry = G(Rec_add_phase_table_step_entry, table + phase_offset + (step_index << 1));

    /* Signed deltas, scaled into the 32-bit position's fixed-point range (<< 14). */
    u32 dx = (u32)entry->unk_00 << 14;
    u32 dy = (u32)entry->unk_01 << 14;

    u32 x = obj->unk_00 + dx;
    obj->unk_00 = x;

    u32 y = obj->unk_04 + dy;
    obj->unk_04 = y;

    StepResult result = {x, dy, y, obj};
    return result;
}

/* cutscene_addPhaseTableStepToXY_809B9EC: 0809B9EC-0809BA14 THUMB, bn6f asm28_0.s:3731
 * inputs: r3 r4 r6 lr   outputs: r1 r2 r3 r6   clobbers: nz c v r0   preserved: r4 r5 r6 r7 */
Next cutscene_addPhaseTableStepToXY_809B9EC(void) {
    StepResult step = add_phase_table_step(R3, R4, G(Rec_add_phase_table_step_obj, R6));
    R1 = step.x;
    R2 = step.dy;
    R3 = step.y;
    R6 = (u32)(uintptr_t)step.obj;
    RETURN_TO_CALLER();
}

/* ── battle_loadBeastSpDmg_809BA14 ── */
/* Beast special damage values kept in the cutscene state block at +0x70. */
#define BEAST_SP_DMG_BLOCK_OFFSET   0x70
#define BEAST_SP_DMG_COUNT_MAX      0x10

typedef struct {
    u32 values[4];   /* words at +0x00, +0x04, +0x08, +0x0C */
    u32 count;       /* word at +0x14, capped at 16 (signed compare) */
} BeastSpDmg;

/* Read the beast special damage parameters from the cutscene state.
 * The count is capped at 16; values compared as signed, so negative
 * counts pass through unchanged. */
static BeastSpDmg load_beast_sp_dmg(Toolkit *toolkit) {
    CutsceneState *cutscene_state = toolkit->CutsceneStatePtr;
    Rec_load_beast_sp_dmg_block *block = G(Rec_load_beast_sp_dmg_block, (uintptr_t)cutscene_state + BEAST_SP_DMG_BLOCK_OFFSET);
    BeastSpDmg result;

    result.values[0] = block->unk_00;
    result.values[1] = block->unk_04;
    result.values[2] = block->unk_08;
    result.values[3] = block->unk_0C;

    s32 count = block->unk_14;
    if (count > BEAST_SP_DMG_COUNT_MAX)
        count = BEAST_SP_DMG_COUNT_MAX;
    result.count = count;
    return result;
}

/* battle_loadBeastSpDmg_809BA14(r10 = toolkit) -> r0..r3 = values, r4 = capped count
 * (r5/r6 are saved and restored by the original, so they stay unchanged) */
Next battle_loadBeastSpDmg_809BA14(void) {
    BeastSpDmg dmg = load_beast_sp_dmg(G(Toolkit, R10));
    R0 = dmg.values[0];
    R1 = dmg.values[1];
    R2 = dmg.values[2];
    R3 = dmg.values[3];
    R4 = dmg.count;
    RETURN_TO_CALLER();
}

/* ── ow_warpTableSpawnAndTeleport ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_TestEventFlagFromImmediate_result_ow_warpTableSpawnAndTeleport;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_ow_warpTableSpawnAndTeleport call_TestEventFlagFromImmediate_ow_warpTableSpawnAndTeleport(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_ow_warpTableSpawnAndTeleport){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6; } call_SpawnOverworldMapObject_result_ow_warpTableSpawnAndTeleport;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_ow_warpTableSpawnAndTeleport call_SpawnOverworldMapObject_ow_warpTableSpawnAndTeleport(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_ow_warpTableSpawnAndTeleport){ R2, R4, R5, R6 };
}

typedef struct { u32 r3; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate_ow_warpTableSpawnAndTeleport(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R3 };
}

typedef struct { u32 r3; } call_ClearEventFlag_result_ow_warpTableSpawnAndTeleport;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result_ow_warpTableSpawnAndTeleport call_ClearEventFlag_ow_warpTableSpawnAndTeleport(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result_ow_warpTableSpawnAndTeleport){ R3 };
}

/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline void call_camera_writeUnk03_14_80301b2_ow_warpTableSpawnAndTeleport(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
}

typedef struct { u32 r3; } call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result;
/* register form: generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 has no typed C interface yet */
static inline call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_ow_warpTableSpawnAndTeleport(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4);
    return (call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_result){ R3 };
}

#define TOOLKIT_GAME_STATE_PTR_ow_warpTableSpawnAndTeleport  0x3C

/* Game state fields */
#define GAME_STATE_MAP_PAIR     0x04   /* current map group/number, as a halfword */
#define GAME_STATE_PREV_MAP     0x0C   /* map group/number halfword that was left */
#define GAME_STATE_PLAYER_X     0x24
#define GAME_STATE_PLAYER_Y     0x28
#define GAME_STATE_PLAYER_Z     0x2C

/* The object running the warp (r5) */
#define WARPER_ENTRY_INDEX      0x08
#define WARPER_TIMER            0x14
#define WARPER_DATA             0x70

/* Warp work data, inside the warper object */
#define WARP_X                  0x00
#define WARP_Y                  0x04
#define WARP_Z                  0x08
#define WARP_HALF_PARAM         0x0C
#define WARP_MAP_OBJECT         0x10
#define WARP_PARAM_E            0x14
#define WARP_ENTRY_PTR          0x1C

/* Warp table (byte_809BA30) */
#define WARP_ENTRY_SIZE         0x14
#define WARP_ENTRY_COUNT        0x10
#define ENTRY_X                 0x00
#define ENTRY_Y                 0x02
#define ENTRY_Z                 0x04
#define ENTRY_PARAM_6           0x06
#define ENTRY_PARAM_E           0x0E
#define ENTRY_CLEAR_FLAG        0x10

/* Route table (byte_809BE6C): { u16 previous map, u16 current map } per warp entry */
#define ROUTE_SIZE              4
#define ROUTE_PREV_MAP          0
#define ROUTE_CUR_MAP           2

/* Find which warp entry matches the map transition that just happened. */
static u32 find_warp_index(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    u32 prev_map = LD16((u32)(uintptr_t)game_state + GAME_STATE_PREV_MAP);
    u32 cur_map = game_state->MapId;
    const Rec_byte_809BE6C *route = byte_809BE6C;
    u32 index = 0;

    while (route->unk_02 != cur_map || route->unk_00 != prev_map) {
        route += 1;
        index++;
    }
    return index;
}

/* Spawn the warp's map object, set up the warp work data and point the camera at it. */
static void spawn_warp_object(Rec_spawn_warp_object_warper *warper, u32 index) {
    Rec_spawn_warp_object_warp *warp = G(Rec_spawn_warp_object_warp, (u32)(uintptr_t)warper + WARPER_DATA);
    const Rec_byte_809BA30 *entry = &byte_809BA30[index];
    warp->unk_1C = (u32)(uintptr_t)entry;

    /* 16.16 fixed-point position */
    u32 x = (u32)entry->unk_00 << 16;
    warp->unk_00 = x;
    u32 y = (u32)entry->unk_02 << 16;
    warp->unk_04 = y;
    u32 z = (u32)entry->unk_04 << 16;
    warp->unk_08 = z;
    u32 half_param = entry->unk_06 >> 1;
    warp->unk_0C = half_param;

    u32 map_object = call_SpawnOverworldMapObject_ow_warpTableSpawnAndTeleport(0xC, x, y, z, half_param).r5;
    warp->unk_10 = map_object;
    warp->unk_14 = entry->unk_0E;
    warper->unk_14 = 0;

    call_SetEventFlagFromImmediate_ow_warpTableSpawnAndTeleport(0, 0x38);    /* EVENT_38 */
    call_SetEventFlagFromImmediate_ow_warpTableSpawnAndTeleport(0, 0x39);    /* EVENT_39 */

    u32 flag_to_clear = entry->unk_10;
    if (flag_to_clear != 0)
        call_ClearEventFlag_ow_warpTableSpawnAndTeleport(flag_to_clear);

    call_camera_writeUnk03_14_80301b2_ow_warpTableSpawnAndTeleport(1, (u32)(uintptr_t)warp);
}

/* Pick the warp entry (forced to 3 while EVENT_128 is set), spawn its object if
 * the index is valid, then place the player at the saved coordinates. */
static void warp_spawn_and_teleport(Rec_spawn_warp_object_warper *warper, Toolkit *toolkit) {
    u32 index;
    if (!call_TestEventFlagFromImmediate_ow_warpTableSpawnAndTeleport(1, 0x28).z)    /* EVENT_128 */
        index = 3;
    else
        index = find_warp_index(toolkit);
    warper->unk_08 = index;

    if ((s32)index < WARP_ENTRY_COUNT)
        spawn_warp_object(warper, index);

    GameState *game_state = toolkit->GameStatePtr;
    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_ow_warpTableSpawnAndTeleport(
        game_state->PlayerX,
        game_state->PlayerY,
        game_state->PlayerZ);
}

/* ow_warpTableSpawnAndTeleport(r5 = warper object, r10 = toolkit); r4-r6 are preserved */
Next ow_warpTableSpawnAndTeleport(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    warp_spawn_and_teleport(G(Rec_spawn_warp_object_warper, R5), G(Toolkit, R10));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cutscene_stepMoveByPhaseTableUntilEnd_809BEC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_cutscene_addPhaseTableStepToXY_809B9EC_result_cutscene_stepMoveByPhaseTableUntilEnd_809BEC0;
/* register form: generated wrapper: cutscene_addPhaseTableStepToXY_809B9EC has no typed C interface yet */
static inline call_cutscene_addPhaseTableStepToXY_809B9EC_result_cutscene_stepMoveByPhaseTableUntilEnd_809BEC0 call_cutscene_addPhaseTableStepToXY_809B9EC_cutscene_stepMoveByPhaseTableUntilEnd_809BEC0(u32 r3, u32 r4, u32 r6) {
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(cutscene_addPhaseTableStepToXY_809B9EC);
    return (call_cutscene_addPhaseTableStepToXY_809B9EC_result_cutscene_stepMoveByPhaseTableUntilEnd_809BEC0){ R1, R2, R3 };
}

/* cutscene_stepMoveByPhaseTableUntilEnd_809BEC0: 0809BEC0-0809BFE8 THUMB, bn6f asm28_0.s:4053
 *   inputs:  r5 (object)   lr
 *   outputs: nz r1 r2 r3 r4 r5 r7
 *   clobbers (unused by callers): c v r0 lr
 *   preserved: r4 r5 r6 r7 (the original pops them back from its push) */

#define PHASE_BLOCK_OFF      0x70   /* phase state block inside the object */
#define PHASE_TABLE_PTR_OFF  0x1C   /* block + 0x1C: pointer to the phase table */
#define PHASE_TIMER_OFF      0x14   /* block + 0x14: countdown, stops at 0 */
#define STEP_COUNTER_OFF     0x14   /* object + 0x14: frame step counter */
#define TABLE_THRESHOLD_OFF  0x08   /* table + 8/0xA/0xC: u16 end frame of each phase */
#define PHASE_COUNT          3

typedef struct {
    u32 queued;   /* 1: a phase move step was queued, 0: the table has run out */
    u32 counter;  /* step counter to hand back in r3 */
} PhaseStepResult;

static PhaseStepResult step_phase_table_until_end(Rec_step_phase_table_until_end_obj *obj) {
    PhaseStepResult out;
    u32 phase = (u32)(uintptr_t)obj + PHASE_BLOCK_OFF;
    u16 *table = G(u16, LD32(phase + PHASE_TABLE_PTR_OFF));

    /* Advance the step counter once per call. */
    u32 counter = obj->unk_14 + 1;
    obj->unk_14 = counter;

    /* Count the timer down, but never below zero. */
    s32 timer = LD32(phase + PHASE_TIMER_OFF);
    if (timer >= 1)
        ST32(phase + PHASE_TIMER_OFF, timer - 1);

    /* Find the first phase whose end frame is still ahead. */
    for (u32 index = 0; index < PHASE_COUNT; index++) {
        u32 end_frame = table[index + 4];
        if ((s32)counter < (s32)end_frame) {
            call_cutscene_addPhaseTableStepToXY_809B9EC_result_cutscene_stepMoveByPhaseTableUntilEnd_809BEC0 step =
                call_cutscene_addPhaseTableStepToXY_809B9EC_cutscene_stepMoveByPhaseTableUntilEnd_809BEC0(A_byte_809BF04, index, phase);
            out.queued = 1;
            out.counter = step.r3;
            return out;
        }
    }

    /* Past the last phase: the table is finished. */
    out.queued = 0;
    out.counter = counter;
    return out;
}

Next cutscene_stepMoveByPhaseTableUntilEnd_809BEC0(void) {
    /* The wrapper call overwrites guest r4 and r6 with its arguments; the original
     * restores them from its push. Read the entry values now, write them back below. */
    u32 entry_r4 = R4, entry_r6 = R6;   /* register form: r6 is preserved, not an output, and the
                                           callee's argument setup clobbers it; only a guest write
                                           can hand the entry value back, as the original's pop does */
    PhaseStepResult res = step_phase_table_until_end(G(Rec_step_phase_table_until_end_obj, R5));
    R0 = res.queued;
    R3 = res.counter;
    R4 = entry_r4;
    R6 = entry_r6;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_loadEnterMapEntry ── */
/* Table of enter-map entries at byte_809BF24, 0x1C bytes each. */
#define ENTER_MAP_ENTRY_SIZE 0x1C
#define ENTER_MAP_NO_FADE 0xFF
#define ENTER_MAP_DEFAULT_FADE_PARAM2 0x10

/* Table entry fields (the table entry has no named struct). */
#define ENTER_MAP_ENTRY_MAP_NUMBER 0x13      /* map number to enter */
#define ENTER_MAP_ENTRY_GAME_PROGRESS 0x10   /* game progress value */
#define ENTER_MAP_ENTRY_MAP_SUB_AREA 0x11    /* map sub-area */
#define ENTER_MAP_ENTRY_FADE_PARAM1 0x12     /* fade byte, or ENTER_MAP_NO_FADE */

/* lastFadeValue: the fade byte if there is no fade, else the default fade param 2.
 * gameState: the game-state pointer. */
typedef struct {
    u32 lastFadeValue;
    u32 gameState;
} EnterMapResult;

/* Copy the table entry for the map index stored in the map entry into the map entry,
 * then, if the entry has a fade byte, set the game's fade parameters. */
static EnterMapResult load_enter_map_entry(GameState *mapEntry) {
    EnterMapResult out;
    u32 index = mapEntry->MapGroup;
    const Rec_byte_809BF24 *entry = &byte_809BF24[index];

    /* Store the table entry pointer, then copy three transition bytes from the table entry. */
    mapEntry->SavedRealWorldCoords_FacingDirection_MapId = (uintptr_t)entry;
    mapEntry->MapNumber = entry->unk_13;
    mapEntry->GameProgress = entry->unk_10;
    mapEntry->MapSubArea = entry->unk_11;

    GameState *gameState = eToolkit.GameStatePtr;
    u8 fadeParam1 = entry->unk_12;

    out.lastFadeValue = fadeParam1;
    if (fadeParam1 != ENTER_MAP_NO_FADE) {
        gameState->EnterMapFadeParam1 = fadeParam1;
        gameState->EnterMapFadeParam2 = ENTER_MAP_DEFAULT_FADE_PARAM2;
        out.lastFadeValue = ENTER_MAP_DEFAULT_FADE_PARAM2;
    }
    out.gameState = (uintptr_t)gameState;
    return out;
}

/* Adapter: R5 holds the map entry; returns the last fade value in R1 and the game state in R2. */
Next ow_loadEnterMapEntry(void) {
    EnterMapResult res = load_enter_map_entry(G(GameState, R5));
    R1 = res.lastFadeValue;
    R2 = res.gameState;
    SET_FLAGS_NZ(0);   /* the final move of 0 sets N and Z */
    RETURN_TO_CALLER();
}

/* ── start_resetProgressAndPetNavi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n, c, v; } call_TestEventFlag_result_start_resetProgressAndPetNavi;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_start_resetProgressAndPetNavi call_TestEventFlag_start_resetProgressAndPetNavi(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_start_resetProgressAndPetNavi){ R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_start_resetProgressAndPetNavi;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_start_resetProgressAndPetNavi call_TestEventFlagFromImmediate_start_resetProgressAndPetNavi(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_start_resetProgressAndPetNavi){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6; } call_storeGameProgressToGameProgressBuffer_8035364_result;
/* register form: generated wrapper: storeGameProgressToGameProgressBuffer_8035364 has no typed C interface yet */
static inline call_storeGameProgressToGameProgressBuffer_8035364_result call_storeGameProgressToGameProgressBuffer_8035364(u32 r0) {
    R0 = r0;
    GUEST_CALL(storeGameProgressToGameProgressBuffer_8035364);
    return (call_storeGameProgressToGameProgressBuffer_8035364_result){ R4, R5, R6 };
}

typedef struct { u32 r1; bool c, v; } call_ClearEventFlag_result_start_resetProgressAndPetNavi;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result_start_resetProgressAndPetNavi call_ClearEventFlag_start_resetProgressAndPetNavi(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result_start_resetProgressAndPetNavi){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(Toolkit *toolkit);
/* generated wrapper: writeCurPETNaviToS2001c04_Unk07_80010c6 calls its typed function write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6 directly (C values, no guest registers) */
static inline void call_writeCurPETNaviToS2001c04_Unk07_80010c6(void) {
    write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(&eToolkit);
}

typedef struct { u32 r3; } call_SetCurPETNavi_result;
/* register form: generated wrapper: SetCurPETNavi has no typed C interface yet */
static inline call_SetCurPETNavi_result call_SetCurPETNavi(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCurPETNavi);
    return (call_SetCurPETNavi_result){ R3 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_reloadCurNaviBaseStats_8120df0_result;
/* register form: generated wrapper: reloadCurNaviBaseStats_8120df0 has no typed C interface yet */
static inline call_reloadCurNaviBaseStats_8120df0_result call_reloadCurNaviBaseStats_8120df0(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviBaseStats_8120df0);
    return (call_reloadCurNaviBaseStats_8120df0_result){ R1, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; } call_resetPetNaviSetup_8033FDC_result;
/* register form: generated wrapper: resetPetNaviSetup_8033FDC has no typed C interface yet */
static inline call_resetPetNaviSetup_8033FDC_result call_resetPetNaviSetup_8033FDC(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(resetPetNaviSetup_8033FDC);
    return (call_resetPetNaviSetup_8033FDC_result){ R1, R2, R3, R8, R9, R10, R11, R12 };
}

/* Reset game progress and set up the PET navi from the new-game parameter block.
 * Parameter block fields: +0x14 navi id, +0x16 flag to test, +0x18 flag to clear. */
static void reset_progress_and_pet_navi(CutsceneState *params_owner, Toolkit *toolkit, u32 r8, u32 r9, u32 r11, u32 r12) {
    CutsceneState *owner = params_owner;
    Rec_reset_progress_and_pet_navi_params *params = G(Rec_reset_progress_and_pet_navi_params, owner->DefaultScriptTable);
    u32 test_flag = params->unk_16;

    /* If the flag is set and EVENT_120 is set, reset the saved game progress to 0x80 */
    if (!call_TestEventFlag_start_resetProgressAndPetNavi(test_flag).z) {
        if (!call_TestEventFlagFromImmediate_start_resetProgressAndPetNavi(1, 0x20).z) {
            call_storeGameProgressToGameProgressBuffer_8035364_result stored =
                call_storeGameProgressToGameProgressBuffer_8035364(0);
            owner = G(CutsceneState, stored.r5);
            GameState *game_state = toolkit->GameStatePtr;
            game_state->GameProgress = 0x80;
        }
    }

    /* Clear the event flag named in the parameter block, if any */
    params = G(Rec_reset_progress_and_pet_navi_params, owner->DefaultScriptTable);
    u32 clear_flag = params->unk_18;
    if (clear_flag != 0)
        call_ClearEventFlag_start_resetProgressAndPetNavi(clear_flag);

    /* Select the navi and reload its stats */
    call_writeCurPETNaviToS2001c04_Unk07_80010c6();
    call_SetCurPETNavi(params->unk_14);

    call_reloadCurNaviBaseStats_8120df0_result stats =
        call_reloadCurNaviBaseStats_8120df0((u32)(uintptr_t)owner, r8, r9, r11, r12);
    call_resetPetNaviSetup_8033FDC(stats.r4, stats.r5, stats.r6, stats.r7,
                                   stats.r9, stats.r11, stats.r12);
}

/* start_resetProgressAndPetNavi(r5 = owner struct, r10 = toolkit, r8, r9, r11, r12) -> returns 0 (Z set) */
Next start_resetProgressAndPetNavi(void) {
    reset_progress_and_pet_navi(G(CutsceneState, R5), G(Toolkit, R10), R8, R9, R11, R12);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── bbs_grantPostMailAndMarkRead_809C09C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_reqBBS_8140974_result;
/* register form: generated wrapper: reqBBS_8140974 has no typed C interface yet */
static inline call_reqBBS_8140974_result call_reqBBS_8140974(void) {
    GUEST_CALL(reqBBS_8140974);
    return (call_reqBBS_8140974_result){ R0, R5 };
}

typedef struct { u32 r1, r2, r3, r4, r6, r7; } call_addMail_802f238_result_sub_809C09C;
/* register form: generated wrapper: addMail_802f238 has no typed C interface yet */
static inline call_addMail_802f238_result_sub_809C09C call_addMail_802f238_sub_809C09C(u32 r0) {
    R0 = r0;
    GUEST_CALL(addMail_802f238);
    return (call_addMail_802f238_result_sub_809C09C){ R1, R2, R3, R4, R6, R7 };
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag_sub_809C09C(u32 flag) {
    story_flag_clear(flag);
}

EventFlagByte story_flag_set(u32 flag);
typedef struct { u32 mask; u32 address; } call_SetEventFlag_result_sub_809C09C;
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline call_SetEventFlag_result_sub_809C09C call_SetEventFlag_sub_809C09C(u32 flag) {
    EventFlagByte result = story_flag_set(flag);
    return (call_SetEventFlag_result_sub_809C09C){ result.mask, result.address };
}

/* Event flag bases for BBS posts: one block of flags per board, indexed by
 * the post number plus the board offset returned by reqBBS_8140974. */
#define BBS_MAIL_BASE        0x1CA0
#define BBS_POST_FLAG_CLEAR  0x1D20
#define BBS_POST_FLAG_SET    0x1DA0

typedef struct {
    u32 r1, r2, r3;   /* registers the callers read after the call */
} BbsMailResult;

/* Flag/mail id for this post: base + post number (byte 6 of the script
 * entry) + the current board's offset. */
static u32 bbs_post_id(u32 base, CutsceneState *entry) {
    u32 board_offset = call_reqBBS_8140974().r0;
    return base + entry->Unk_06 + board_offset;
}

/* Send the mail tied to a BBS post; if byte 7 of the entry is set, also
 * swap the post's flags (clear one, set the other). */
static BbsMailResult send_bbs_post_mail(CutsceneState *entry) {
    BbsMailResult out;

    u32 board_offset = call_reqBBS_8140974().r0;
    u32 mail_id = BBS_MAIL_BASE + entry->Unk_06 + board_offset;
    call_addMail_802f238_result_sub_809C09C mail = call_addMail_802f238_sub_809C09C(mail_id);

    if (entry->Unk_07 == 0) {
        out.r1 = mail.r1;
        out.r2 = mail.r2;
        out.r3 = mail.r3;
        return out;
    }

    call_ClearEventFlag_sub_809C09C(bbs_post_id(BBS_POST_FLAG_CLEAR, entry));

    board_offset = call_reqBBS_8140974().r0;
    u32 set_id = BBS_POST_FLAG_SET + entry->Unk_06 + board_offset;
    call_SetEventFlag_result_sub_809C09C set = call_SetEventFlag_sub_809C09C(set_id);

    out.r1 = set.mask;
    out.r2 = board_offset;   /* original leaves the last board offset in r2 */
    out.r3 = set.address;
    return out;
}

/* bbs_grantPostMailAndMarkRead_809C09C(r5 = script entry) -> r0 = 0, nz from 0 */
Next bbs_grantPostMailAndMarkRead_809C09C(void) {
    BbsMailResult res = send_bbs_post_mail(G(CutsceneState, R5));
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── camera_restartWithScriptHead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_SetCutsceneCameraScript_result;
/* register form: generated wrapper: SetCutsceneCameraScript has no typed C interface yet */
static inline call_SetCutsceneCameraScript_result call_SetCutsceneCameraScript(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCutsceneCameraScript);
    return (call_SetCutsceneCameraScript_result){ R2 };
}

/* Prepare the cutscene camera script buffer from the coordinate data the camera
 * struct points to, flag the camera for restart, and load the script.
 * Returns the r2 value produced by SetCutsceneCameraScript. */
static u32 camera_restart_with_script_head(u32 camera) {
    Rec_camera_restart_with_script_head_script_data *script_data = G(Rec_camera_restart_with_script_head_script_data, LD32(camera + 4));
    ST32(camera + 0x70, (u32)(uintptr_t)script_data);

    u8 *buf = byte_20065E0;
    *buf = 0;

    /* Pack each 16-bit coordinate field (upper half) into two bytes, shifted left by 4 */
    u32 val = (script_data->unk_00 >> 16) << 4;
    buf[1] = val;
    buf[2] = val >> 8;

    val = (script_data->unk_04 >> 16) << 4;
    buf[3] = val;
    buf[4] = val >> 8;

    val = (script_data->unk_08 >> 16) << 4;
    buf[5] = val;
    buf[6] = val >> 8;

    /* Trigger byte: 8 at the last slot */
    buf[7] = 8;

    /* Mark the camera struct: restart flag and script-pointer slot */
    ST8(camera + 0x13, 1);
    ST32(camera + 0x3C, buf);

    /* Load the script into the camera system */
    return call_SetCutsceneCameraScript((uintptr_t)buf).r2;
}

/* camera_restartWithScriptHead(r5 = camera ptr) -> nz r2 r3 */
Next camera_restartWithScriptHead(void) {
    R2 = camera_restart_with_script_head(R5);
    R3 = (A_byte_20065E5 - A_byte_20065E0) + 1;   /* last byte offset after the third pair */
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_player_updateCoords_809C7FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result;
/* register form: generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 has no typed C interface yet */
static inline call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188);
    return (call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result){ R3 };
}

/* Per-frame player coordinate update (an overworld object callback).
 * r5 holds the player object; the word at obj+0x70 points at its coordinate
 * block, whose three words (offsets +0, +4, +8) are pushed through the shared
 * helper that copies them to the "next" coords, writes them back and then
 * applies them again through its own indirection.
 *
 * Everything the original leaves behind for its callers is already in place
 * after the helper call: r2/r3 are the helper's leftovers and r4-r7 are
 * untouched (the original's push/pop around the call restores them anyway),
 * so only the flags need to be set here (mov r0,#0 at the end clears N and
 * sets Z; r0 itself is a clobber and callers never read it). */
static void ow_run_player_coord_update(Rec_ow_run_player_coord_update_player *player) {
    Rec_ow_run_player_coord_update_coords *coords = player->unk_70;
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(
        coords->unk_00,
        coords->unk_04,
        coords->unk_08);
}

Next ow_player_updateCoords_809C7FC(void) {
    ow_run_player_coord_update(G(Rec_ow_run_player_coord_update_player, R5));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_setFixedAnimationFromLookup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool c, v; } call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result;
/* register form: generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c has no typed C interface yet */
static inline call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 r0) {
    R0 = r0;
    GUEST_CALL(owPlayer_setS200ace0_fixedAnimationSelect_809e13c);
    return (call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result registers of owPlayer_setFixedAnimationFromLookup: r3 is whatever the
 * animation-select callee leaves there; r4/r5/r7 are the saved registers the
 * original pushes and pops, so they come back unchanged. */
typedef struct {
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r7;
} FixedAnimFromLookupResult;

/* Apply the fixed animation looked up from the player's state:
 * [player+0x70] points at the shared state block, whose byte 0x0C indexes the
 * table at dword_809C82C (1,3,5,7) to pick the animation id. r10 must still
 * hold the caller's value for the callee; r4/r5/r7 are passed through because
 * the callee may clobber them and the original restores them on return. */
static FixedAnimFromLookupResult setFixedAnimationFromLookup(Rec_setFixedAnimationFromLookup_player *player, u32 r4, u32 r7) {
    FixedAnimFromLookupResult out;

    Rec_setFixedAnimationFromLookup_state *state = player->unk_70;
    u32 poseIndex = state->unk_0C;
    u32 animId = dword_809C82C[poseIndex];

    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_result call =
        call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(animId);

    out.r3 = call.r3;
    out.r4 = r4;
    out.r5 = (u32)(uintptr_t)player;
    out.r7 = r7;
    return out;
}

/* owPlayer_setFixedAnimationFromLookup(r5 = player, r10 = context) -> nz r3 r4 r5 r7 */
Next owPlayer_setFixedAnimationFromLookup(void) {
    FixedAnimFromLookupResult out = setFixedAnimationFromLookup(G(Rec_setFixedAnimationFromLookup_player, R5), R4, R7);
    R3 = out.r3;
    R4 = out.r4;
    R5 = out.r5;
    R7 = out.r7;
    SET_FLAGS_NZ(0);   /* mov r0, #0: Z set, N clear */
    RETURN_TO_CALLER();
}

/* ── loadWorkByteFromStepTable_809C830 ── */
/* loadWorkByteFromStepTable_809C830 -- copy one lookup byte into the work object.
 *
 * The state block pointed to by [r5+0x70] holds two selector bytes:
 *   byte 0xC picks one of the four words in the table at off_809C850,
 *   byte 0xD indexes into the word that was picked.
 * The byte read that way is stored at [r5+5].
 *
 * Register contract: r5 in (work object); r1 left holding the byte index,
 * r2 the selected table word and r3 the state pointer for the caller;
 * r4-r7 restored; flags end as "mov r0,#0" leaves them (Z set, N clear);
 * r0 scratch.
 */
struct Sub809C830Result {
    u32 r1;   /* byte index into the table word */
    u32 r2;   /* selected table word */
    u32 r3;   /* state pointer loaded from [r5+0x70] */
};

static struct Sub809C830Result lookup_work_byte(Rec_lookup_work_byte_obj *obj) {
    struct Sub809C830Result out;

    Rec_lookup_work_byte_state *state = obj->unk_70;
    u8 *table_word = off_809C850[state->unk_0C];
    u32 index = state->unk_0D;

    obj->unk_05 = table_word[index];

    out.r1 = index;
    out.r2 = (u32)(uintptr_t)table_word;
    out.r3 = (u32)(uintptr_t)state;
    return out;
}

Next loadWorkByteFromStepTable_809C830(void) {
    struct Sub809C830Result out = lookup_work_byte(G(Rec_lookup_work_byte_obj, R5));
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── sub_809C870 ── */
/* sub_809C870: 0809C870-0809C890 THUMB
 * Copies a lookup-table byte into the object's second byte field.
 * The table is indexed by the object's first byte at +5 and stores the result at +6. */
static void update_object_level_from_table(Rec_update_object_level_from_table_object *object) {
    u8 table_index = object->unk_05;
    u8 table_value = byte_809C884[table_index];
    object->unk_06 = table_value;
}

/* sub_809C870(r5 = object) -> nothing (r0 is clobbered and set to 0 by the original) */
Next sub_809C870(void) {
    update_object_level_from_table(G(Rec_update_object_level_from_table_object, R5));
    RETURN_TO_CALLER();
}

/* ── ow_applyCutsceneDirOffset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PlayerPos read_player_position(void);
typedef struct { u32 x; u32 y; u32 z; } call_ow_getPlayerPosition_result;
/* generated wrapper: ow_getPlayerPosition calls its typed function read_player_position directly (C values, no guest registers) */
static inline call_ow_getPlayerPosition_result call_ow_getPlayerPosition(void) {
    PlayerPos result = read_player_position();
    return (call_ow_getPlayerPosition_result){ result.x, result.y, result.z };
}

/* Result of the cutscene direction offset: r1/r2/r3 carry the adjusted
 * tile coordinates (each sum shifted back into the high half, as the
 * original does), r5 passes through untouched. */
typedef struct {
    u32 x;    /* r1 */
    u32 y;    /* r2 */
    u32 z;    /* r3 */
    OverworldMapObject *actor; /* r5, unchanged */
} CutsceneDirOffsetResult;

/* Read the player's position, add the per-direction offset selected by
 * the cutscene state's facing byte, and hand the result back in tile
 * coordinates. The actor byte at +4 selects one of the 8-byte offset
 * slots inside the chosen direction's table row. */
static CutsceneDirOffsetResult cutscene_dir_offset(OverworldMapObject *actor) {
    CutsceneDirOffsetResult res;

    call_ow_getPlayerPosition_result pos = call_ow_getPlayerPosition();
    u32 px = pos.x >> 16; /* high halfword: tile x */
    u32 py = pos.y >> 16; /* high halfword: tile y */
    u32 pz = pos.z >> 16; /* high halfword: tile z */

    /* Cutscene state -> current facing direction (0-3). */
    Rec_cutscene_dir_offset_state *state = G(Rec_cutscene_dir_offset_state, LD32(A_eCutsceneState + 0x70));
    u32 dir = state->unk_0C;

    /* Pick the direction's offset row, then the slot within it. */
    u32 row = off_809C8CC[dir];
    u32 slot = actor->Param1 << 3;
    Rec_cutscene_dir_offset_offsets *offsets = G(Rec_cutscene_dir_offset_offsets, row + slot);

    res.x = (px + (u32)offsets->unk_00) << 16;
    res.y = (py + (u32)offsets->unk_02) << 16;
    res.z = (pz + (u32)offsets->unk_04) << 16;
    res.actor = actor;
    return res;
}

/* ow_applyCutsceneDirOffset(r5 = actor, r10 = context) -> r1 r2 r3 r5 */
Next ow_applyCutsceneDirOffset(void) {
    CutsceneDirOffsetResult res = cutscene_dir_offset(G(OverworldMapObject, R5));
    R1 = res.x;
    R2 = res.y;
    R3 = res.z;
    R5 = (u32)(uintptr_t)res.actor;
    RETURN_TO_CALLER();
}

/* ── cutscene_clearEntryEventFlags_809C940 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag_sub_809C940(u32 flag) {
    story_flag_clear(flag);
}

/* Clear every event flag in the cutscene state's entry flag bitfield.
 * Takes and returns r5, which the original preserves; r10 is read by
 * ClearEventFlag and stays as on entry. */
static OverworldMapObject *clear_cutscene_entry_flags(OverworldMapObject *r5) {
    Rec_clear_cutscene_entry_flags_cutsceneState *cutsceneState = G(Rec_clear_cutscene_entry_flags_cutsceneState, LD32(A_eCutsceneState + 0x70));
    u32 entryFlagBitfield = cutsceneState->unk_14;

    call_ClearEventFlag_sub_809C940((u16)entryFlagBitfield);
    return r5;
}

Next cutscene_clearEntryEventFlags_809C940(void) {
    R5 = (u32)(uintptr_t)clear_cutscene_entry_flags(G(OverworldMapObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_setEventFlagFromStruct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlag_result_e_setEventFlagFromStruct;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result_e_setEventFlagFromStruct call_SetEventFlag_e_setEventFlagFromStruct(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result_e_setEventFlagFromStruct){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* e_setEventFlagFromStruct: raise the event flag recorded in an object's state block.
 *
 * r5 points to an object whose field at +0x70 holds a pointer to a state block;
 * the event flag id is the word at +0x10 of that block. It is passed to
 * SetEventFlag (with r10 as the context the wrapper keeps intact), which leaves
 * its r1/r3 results and the C/V flags behind. Afterwards r0 is zeroed, and that
 * constant zero is what callers see in the N/Z flags (N clear, Z set).
 * r4-r7 are pushed/popped by the original, so r4, r5 and r7 - which callers read
 * afterwards - simply keep their entry values; r6 is preserved as well. */

typedef struct {
    u32 r4;
    u32 r5;
    u32 r7;
} EventFlagFromStructResult;

static EventFlagFromStructResult set_event_flag_from_struct(Rec_set_event_flag_from_struct_object *object, u32 r4, u32 r7) {
    EventFlagFromStructResult out;

    Rec_set_event_flag_from_struct_state *state = object->unk_70;
    u32 flagId = state->unk_10;
    call_SetEventFlag_e_setEventFlagFromStruct(flagId);

    out.r4 = r4;
    out.r5 = (uintptr_t)object;
    out.r7 = r7;
    return out;
}

/* inputs: r5 r10 lr; outputs: nz r3 r4 r5 r7; clobbers: c v r0 r1 lr */
Next e_setEventFlagFromStruct(void) {
    EventFlagFromStructResult out = set_event_flag_from_struct(G(Rec_set_event_flag_from_struct_object, R5), R4, R7);
    R4 = out.r4;
    R5 = out.r5;
    R7 = out.r7;
    SET_FLAGS_NZ(0);              /* mov r0, #0 after the call */
    RETURN_TO_CALLER();
}

/* ── overworldCoordInteractionUpdate_809C968 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool player_advance_allowed(void);
/* generated wrapper: check_playerCanAdvanceForward_8034C36 calls its typed function player_advance_allowed directly (C values, no guest registers) */
static inline bool call_check_playerCanAdvanceForward_8034C36(void) {
    bool result = player_advance_allowed();
    return ((u32)result) == 0;
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_overworldCoordInteractionUpdate_809C968(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

u32 cutscene_script_position(void);
/* generated wrapper: IsCutsceneScriptNonNull calls its typed function cutscene_script_position directly (C values, no guest registers) */
static inline bool call_IsCutsceneScriptNonNull(void) {
    u32 result = cutscene_script_position();
    return result == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_CheckKeyItem_result;
/* register form: generated wrapper: CheckKeyItem has no typed C interface yet */
static inline call_CheckKeyItem_result call_CheckKeyItem(u32 r0) {
    R0 = r0;
    GUEST_CALL(CheckKeyItem);
    return (call_CheckKeyItem_result){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r5; } call_StartCutscene_result;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result call_StartCutscene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result){ R2, R5 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_overworldCoordInteractionUpdate_809C968(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate_overworldCoordInteractionUpdate_809C968(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Event-flag arguments as movflag loads them: r0 = group, r1 = index. */
#define COORD_FLAG_224_R0 2u
#define COORD_FLAG_224_R1 0x24u
#define COORD_FLAG_1B9_R0 1u
#define COORD_FLAG_1B9_R1 0xB9u
#define COORD_FLAG_1BA_R0 1u
#define COORD_FLAG_1BA_R1 0xBAu

#define COORD_OBJECT_FIELD      0x83u  /* byte in eOWPlayerObject holding the chosen coord value */
#define COORD_VALUE_MIN         0x30u
#define COORD_VALUE_MAX         0x33u
#define COORD_MAP_GROUP_MIN     0x80u
#define COORD_MAP_GROUP_BASE    0x90u
#define COORD_KEY_ITEM          0x2Cu
#define COORD_ENTRY_SIZE        0x18u
#define COORD_ENTRY_FLAG_OFFSET 0x10u
#define COORD_ENTRY_KEY_OFFSET  0xDu

/* Z is clear when the flag is set. */
static bool immediate_flag_set(u32 group, u32 index) {
    return !call_TestEventFlagFromImmediate_overworldCoordInteractionUpdate_809C968(group, index);
}

static bool event_flag_set(u32 flag) {
    return !call_TestEventFlag(flag);
}

static bool cutscene_running(void) {
    return !call_IsCutsceneScriptNonNull();
}

static bool can_advance_forward(void) {
    return !call_check_playerCanAdvanceForward_8034C36();
}

static void clear_interaction_flags(void) {
    call_ClearEventFlagFromImmediate_overworldCoordInteractionUpdate_809C968(COORD_FLAG_1BA_R0, COORD_FLAG_1BA_R1);
    call_ClearEventFlagFromImmediate_overworldCoordInteractionUpdate_809C968(COORD_FLAG_1B9_R0, COORD_FLAG_1B9_R1);
}

/* Flag 1B9 is clear. If the player is on an interaction tile with a valid value,
 * remember that value and set flag 1B9. Returns the r2 the original leaves. */
static u32 first_contact(Toolkit *toolkit, u32 r2) {
    u32 mapGroup = toolkit->GameStatePtr->MapGroup;
    if (mapGroup < COORD_MAP_GROUP_MIN || cutscene_running()) {
        clear_interaction_flags();
        return r2;
    }

    GameState *gameState = toolkit->GameStatePtr;
    u32 coordValue = gameState->CoordInteractionValue;
    if (coordValue < COORD_VALUE_MIN || coordValue > COORD_VALUE_MAX) {
        clear_interaction_flags();
        return r2;
    }

    ST8(A_eOWPlayerObject + COORD_OBJECT_FIELD, coordValue);
    call_SetEventFlagFromImmediate(COORD_FLAG_1B9_R0, COORD_FLAG_1B9_R1);
    /* The original leaves the field offset in r2. */
    return COORD_OBJECT_FIELD;
}

/* Flags 1B9 and 1BA are both set. If the tile has a script and the key item
 * condition is met, start its cutscene; otherwise play the "can't jack in" sound. */
static u32 second_contact(Toolkit *toolkit, u32 r2) {
    GameState *gameState = toolkit->GameStatePtr;
    if (gameState->CoordInteractionValue != 0) {
        clear_interaction_flags();
        return r2;
    }

    u32 objectCoord = LD8(A_eOWPlayerObject + COORD_OBJECT_FIELD);
    gameState = toolkit->GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;

    /* Two-level table: by map group (offset from 0x90), then by map number. */
    u32 mapTable = off_809C0F0[(mapGroup - COORD_MAP_GROUP_BASE)];
    u32 entries = LD32(mapTable + (mapNumber << 2));
    if (entries == 0) {
        clear_interaction_flags();
        return r2;
    }

    u32 entry = entries + (objectCoord - COORD_VALUE_MIN) * COORD_ENTRY_SIZE;
    if (event_flag_set(LD32(entry + COORD_ENTRY_FLAG_OFFSET))) {
        clear_interaction_flags();
        return r2;
    }

    call_CheckKeyItem_result key = call_CheckKeyItem(COORD_KEY_ITEM);
    u32 requiredKeyLevel = LD8(entry + COORD_ENTRY_KEY_OFFSET) + 1;
    if ((s32)key.r0 < (s32)requiredKeyLevel) {
        u32 sound =
            call_PlaySoundEffect_overworldCoordInteractionUpdate_809C968(SOUND_CANT_JACK_IN, key.r2);
        clear_interaction_flags();
        return sound;
    }

    call_StartCutscene_result cutscene =
        call_StartCutscene(A_byte_809C354, entry);
    clear_interaction_flags();
    return cutscene.r2;
}

/* toolkit = r10 on entry; r2 is passed in and returned as the original leaves it. */
u32 overworld_coord_interaction_update(Toolkit *toolkit, u32 r2) {
    if (!can_advance_forward() ||
        !immediate_flag_set(COORD_FLAG_224_R0, COORD_FLAG_224_R1)) {
        clear_interaction_flags();
        return r2;
    }

    if (!immediate_flag_set(COORD_FLAG_1B9_R0, COORD_FLAG_1B9_R1))
        return first_contact(toolkit, r2);

    if (!immediate_flag_set(COORD_FLAG_1BA_R0, COORD_FLAG_1BA_R1)) {
        call_SetEventFlagFromImmediate(COORD_FLAG_1BA_R0, COORD_FLAG_1BA_R1);
        return r2;
    }

    return second_contact(toolkit, r2);
}

Next overworldCoordInteractionUpdate_809C968(void) {
    R2 = overworld_coord_interaction_update(G(Toolkit, R10), R2);
    RETURN_TO_CALLER();
}

/* ── sub_809CA40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_809CA40(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* Result of the map-entry check. `stride` is r2 as the original leaves it:
 * the entry stride (0x18) on paths that reach the lookup, otherwise the entry value. */
typedef struct {
    u32 found;
    u32 stride;
} MapEntryCheck;

/* Checks whether the event flag of the current map's table entry is set.
 * Valid indices are 0x30..0x33. Returns 1 if the flag is set, else 0.
 * `stride_in` is r2 on entry and is returned unchanged on the early-out paths. */
static MapEntryCheck check_map_entry_flag(u32 index, u32 stride_in) {
    MapEntryCheck result = { 0, stride_in };

    /* Only indices 0x30..0x33 (signed compare) have an entry. */
    if ((s32)index < 0x30 || (s32)index > 0x33)
        return result;

    /* Two-level table: first by map group (group - 0x90, 4-byte entries), then by map number. */
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 map_number = game_state->MapNumber;
    u32 number_table = off_809C0F0[(map_group - 0x90)];
    u32 entry_list = LD32(number_table + (map_number << 2));

    /* No entry list for this map: nothing to check. */
    if (entry_list == 0)
        return result;

    /* Entries are 0x18 bytes; the event flag sits at offset 0x10. */
    u32 entry_stride = 0x18;
    Rec_check_map_entry_flag_entry *entry = G(Rec_check_map_entry_flag_entry, entry_list + (index - 0x30) * entry_stride);
    u32 event_flag = entry->unk_10;

    result.stride = entry_stride;
    /* TestEventFlag sets Z when the flag is clear. */
    if (call_TestEventFlag_sub_809CA40(event_flag))
        result.found = 0;
    else
        result.found = 1;
    return result;
}

/* sub_809CA40(r0 = index, r2 = stride) -> r0 = found (0/1), r2 = stride; NZ from r0 */
Next sub_809CA40(void) {
    MapEntryCheck check = check_map_entry_flag(R0, R2);
    R0 = check.found;
    R2 = check.stride;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_lookupScenarioTileData_809CA84 ── */
struct TileLookupResult {
    u32 value;   /* r0: byte from tile data + 1, or 0 if no tile data */
    u32 stride;  /* r2: 0x18 if tile data found, else unchanged */
};

/* Look up a byte in the current map's tile data table at the player's
 * position index (offset 0x83 of the overworld player object).
 * Returns 0 when the tile has no entry; otherwise the byte at offset 0xD
 * in the tile record for the player's slot, plus 1.
 * The caller also uses r2 as the record stride (0x18) when a hit occurs. */
static struct TileLookupResult tile_lookup(Toolkit *toolkit, u32 prev_stride) {
    struct TileLookupResult res;
    res.value  = 0;
    res.stride = prev_stride;

    u32 player_index = LD8(A_eOWPlayerObject + 0x83);
    GameState *game_state = toolkit->GameStatePtr;
    u32 group_index  = (game_state->MapGroup - 0x90) << 2;
    u32 map_index    = game_state->MapNumber << 2;

    u32 table_row = off_809C0F0[group_index / sizeof(*off_809C0F0)];
    Rec_tile_lookup_tile_ptr *tile_ptr  = G(Rec_tile_lookup_tile_ptr, LD32(table_row + map_index));

    if (tile_ptr != 0) {
        res.stride = 0x18;
        res.value  = (u32)tile_ptr[(player_index - 0x30)].unk_0D + 1;
    }

    return res;
}

/* ow_lookupScenarioTileData_809CA84(r10 = toolkit) -> r0, r2; preserves r4-r7 */
Next ow_lookupScenarioTileData_809CA84(void) {
    struct TileLookupResult res = tile_lookup(G(Toolkit, R10), R2);
    R0 = res.value;
    R2 = res.stride;
    RETURN_TO_CALLER();
}

/* ── pet_runEffect0AndChatbox30 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_doPETEffect_8033fc0_result_pet_runEffect0AndChatbox30;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result_pet_runEffect0AndChatbox30 call_doPETEffect_8033fc0_pet_runEffect0AndChatbox30(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result_pet_runEffect0AndChatbox30){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r5; } call_pet_setEffectStateFlagIfActive_8003984_result_pet_runEffect0AndChatbox30;
/* register form: generated wrapper: pet_setEffectStateFlagIfActive_8003984 has no typed C interface yet */
static inline call_pet_setEffectStateFlagIfActive_8003984_result_pet_runEffect0AndChatbox30 call_pet_setEffectStateFlagIfActive_8003984_pet_runEffect0AndChatbox30(void) {
    GUEST_CALL(pet_setEffectStateFlagIfActive_8003984);
    return (call_pet_setEffectStateFlagIfActive_8003984_result_pet_runEffect0AndChatbox30){ R1, R5 };
}

typedef struct { u32 r5; } call_e_setFlag2001010Bit7_result_pet_runEffect0AndChatbox30;
/* register form: generated wrapper: e_setFlag2001010Bit7 has no typed C interface yet */
static inline call_e_setFlag2001010Bit7_result_pet_runEffect0AndChatbox30 call_e_setFlag2001010Bit7_pet_runEffect0AndChatbox30(void) {
    GUEST_CALL(e_setFlag2001010Bit7);
    return (call_e_setFlag2001010Bit7_result_pet_runEffect0AndChatbox30){ R5 };
}

typedef struct { u32 r1, r2, r3; OverworldNPCObject *r5; bool c, v; } call_chatbox_runScript_result_pet_runEffect0AndChatbox30;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_pet_runEffect0AndChatbox30 call_chatbox_runScript_pet_runEffect0AndChatbox30(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_pet_runEffect0AndChatbox30){ R1, R2, R3, G(OverworldNPCObject, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Script index for the PET chatbox message shown by this routine. */
#define PET_EFFECT0_CHATBOX_SCRIPT 0x1E

/* Runs PET effect 0 with the caller's r2 argument, sets the effect-state and event flags,
 * shows the chatbox script, then clears two fields of the object that the script call left
 * in r5. Returns 0, the value the original leaves in r0. */
static u32 run_pet_effect0_and_chatbox30(u32 effect_arg) {
    call_doPETEffect_8033fc0_pet_runEffect0AndChatbox30(0, effect_arg);
    call_pet_setEffectStateFlagIfActive_8003984_pet_runEffect0AndChatbox30();
    call_e_setFlag2001010Bit7_pet_runEffect0AndChatbox30();

    call_chatbox_runScript_result_pet_runEffect0AndChatbox30 chatbox =
        call_chatbox_runScript_pet_runEffect0AndChatbox30(A_eTextScript2033404, PET_EFFECT0_CHATBOX_SCRIPT);

    /* The object pointer is the r5 that the chatbox call left behind. */
    OverworldNPCObject *object = chatbox.r5;
    object->CurState = 0;
    object->NextYBackup = 0;
    return 0;
}

/* doPETEffect0AndChatbox30 entry point (r2 = effect argument). */
Next pet_runEffect0AndChatbox30(void) {
    u32 entry_r5 = R5;   /* the original pops r5 back from its stack save on return */
    R0 = run_pet_effect0_and_chatbox30(R2);
    SET_FLAGS_NZ(R0);
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── petNaviSelectDialogStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_petNaviSelectDialogStep;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_petNaviSelectDialogStep call_chatbox_mask_eFlags2009F38_petNaviSelectDialogStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_petNaviSelectDialogStep){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_chatbox_runScript_result_petNaviSelectDialogStep;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_petNaviSelectDialogStep call_chatbox_runScript_petNaviSelectDialogStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_petNaviSelectDialogStep){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_chatbox_GetState_8045F4C_result_petNaviSelectDialogStep;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result_petNaviSelectDialogStep call_chatbox_GetState_8045F4C_petNaviSelectDialogStep(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result_petNaviSelectDialogStep){ R0 };
}

typedef struct { u32 r1; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_petNaviSelectDialogStep;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_petNaviSelectDialogStep call_TestEventFlagFromImmediate_petNaviSelectDialogStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_petNaviSelectDialogStep){ R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(Toolkit *toolkit);
/* generated wrapper: writeCurPETNaviToS2001c04_Unk07_80010c6 calls its typed function write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6 directly (C values, no guest registers) */
static inline void call_writeCurPETNaviToS2001c04_Unk07_80010c6_petNaviSelectDialogStep(void) {
    write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(G(Toolkit, A_eToolkit));
}

/* register form: generated wrapper: SetCurPETNavi has no typed C interface yet */
static inline void call_SetCurPETNavi_petNaviSelectDialogStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCurPETNavi);
}

/* Run text script `scriptIdx` from the pet-navi select archive, store the next
 * dialog step in the dialog object, and return 0. */
static u32 run_text_and_set_step(Rec_pet_navi_select_dialog_step_dialog *dialog, u32 scriptIdx, u32 nextStep) {
    call_chatbox_runScript_petNaviSelectDialogStep(A_eTextScript2033404, scriptIdx);
    dialog->unk_08 = nextStep;
    return 0;
}

/* Test event flag 0x63 (EVENT_163). TestEventFlagFromImmediate leaves Z clear when the flag is set. */
static bool event_163_is_set(void) {
    return !call_TestEventFlagFromImmediate_petNaviSelectDialogStep(1, 0x63).z;
}

/* One step of the pet-navi selection dialog. Returns the value for r0 (1 or 0). */
static u32 pet_navi_select_dialog_step(Rec_pet_navi_select_dialog_step_dialog *dialog) {
    /* Mask 8 clear: nothing to select, the dialog is done. */
    if (call_chatbox_mask_eFlags2009F38_petNaviSelectDialogStep(8).z)
        return 1;

    /* Mask 0x100 set: show the selection prompt and move to step 2. */
    if (!call_chatbox_mask_eFlags2009F38_petNaviSelectDialogStep(0x100).z)
        return run_text_and_set_step(dialog, 0x20, 2);

    if (call_chatbox_GetState_8045F4C_petNaviSelectDialogStep().r0 == 0) {
        if (event_163_is_set()) {
            /* Flag set: make pet navi 0 the current navi, then finish. */
            call_writeCurPETNaviToS2001c04_Unk07_80010c6_petNaviSelectDialogStep();
            call_SetCurPETNavi_petNaviSelectDialogStep(0);
            dialog->unk_70 = 0;
            return run_text_and_set_step(dialog, 0x20, 0);
        }
        /* Flag clear: show the "not available" text and move to step 1. */
        return run_text_and_set_step(dialog, 0x1F, 1);
    }

    if (event_163_is_set())
        return run_text_and_set_step(dialog, 0x1F, 1);
    return run_text_and_set_step(dialog, 0x20, 0);
}

/* petNaviSelectDialogStep(r5 = dialog) -> r0 */
Next petNaviSelectDialogStep(void) {
    R0 = pet_navi_select_dialog_step(G(Rec_pet_navi_select_dialog_step_dialog, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_waitLink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_clear_e200AD04_result;
/* register form: generated wrapper: clear_e200AD04 has no typed C interface yet */
static inline call_clear_e200AD04_result call_clear_e200AD04(void) {
    GUEST_CALL(clear_e200AD04);
    return (call_clear_e200AD04_result){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_resetStateForNewBattle_803F6B0_result;
/* register form: generated wrapper: battle_resetStateForNewBattle_803F6B0 has no typed C interface yet */
static inline call_battle_resetStateForNewBattle_803F6B0_result call_battle_resetStateForNewBattle_803F6B0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_resetStateForNewBattle_803F6B0);
    return (call_battle_resetStateForNewBattle_803F6B0_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11; bool z, n; } call_battle_getLinkStateCode_803F560_result_battle_waitLink;
/* register form: generated wrapper: battle_getLinkStateCode_803F560 has no typed C interface yet */
static inline call_battle_getLinkStateCode_803F560_result_battle_waitLink call_battle_getLinkStateCode_803F560_battle_waitLink(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_getLinkStateCode_803F560);
    return (call_battle_getLinkStateCode_803F560_result_battle_waitLink){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1; } call_setByte_200AD04_803F4EC_result;
/* register form: generated wrapper: setByte_200AD04_803F4EC has no typed C interface yet */
static inline call_setByte_200AD04_803F4EC_result call_setByte_200AD04_803F4EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(setByte_200AD04_803F4EC);
    return (call_setByte_200AD04_803F4EC_result){ R1 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_chatbox_runScript_result_battle_waitLink;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_battle_waitLink call_chatbox_runScript_battle_waitLink(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_battle_waitLink){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 waiting;         /* r0: 1 while the caller should keep waiting */
    u32 r1;              /* r1 as the path taken leaves it */
    u32 flagLhs;         /* operands of an addition that yields the final C and V */
    u32 flagRhs;
} WaitLinkResult;

/* register form: loc_803F512 has no generated wrapper, and the r1 it leaves is part of the result */
static u32 battle_waitLink_call803F512(void) {
    GUEST_CALL(loc_803F512);
    return R1;
}

static WaitLinkResult battle_waitLink_result(u32 waiting, u32 r1, bool carry, bool overflow) {
    /* operand pairs for C/V = 0/0, 0/1, 1/0, 1/1 */
    static const u32 lhs[4] = { 0, 0x7FFFFFFF, 0xFFFFFFFF, 0x80000000 };
    static const u32 rhs[4] = { 0, 1, 1, 0x80000000 };
    u32 index = (carry ? 2 : 0) + (overflow ? 1 : 0);
    WaitLinkResult result;

    result.waiting = waiting;
    result.r1 = r1;
    result.flagLhs = lhs[index];
    result.flagRhs = rhs[index];
    return result;
}

/* Wait for the link partner before a battle. */
static WaitLinkResult battle_waitLink_step(Rec_battle_waitLink_step_state *state, u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 startChatbox = 1;
    u32 r1;

    /* first call: start the wait and reset the battle/link state */
    if (state->unk_70 == 0) {
        state->unk_70 = 1;
        call_clear_e200AD04();
        call_battle_resetStateForNewBattle_803F6B0_result reset =
            call_battle_resetStateForNewBattle_803F6B0(0);
        r1 = battle_waitLink_call803F512();
        return battle_waitLink_result(1, r1, reset.c, reset.v);
    }

    if (!call_battle_getLinkStateCode_803F560_battle_waitLink(1, (u32)(uintptr_t)state, r8, r9, r11, r12).z) {
        u32 delay = word_200AD06;

        startChatbox = 0;
        /* count down before reporting that the wait is over */
        if (delay != 0) {
            word_200AD06 = delay - 1;
            return battle_waitLink_result(1, A_word_200AD04, true, false);
        }
    }

    r1 = call_setByte_200AD04_803F4EC(startChatbox).r1;
    state->unk_08 = startChatbox;
    if (startChatbox == 0)
        return battle_waitLink_result(0, r1, false, false);

    call_chatbox_runScript_result_battle_waitLink chat = call_chatbox_runScript_battle_waitLink(A_eTextScript2033404, 0x22);
    return battle_waitLink_result(0, chat.r1, chat.c, chat.v);
}

/* battle_waitLink(r5 = state) -> r0 = still waiting */
Next battle_waitLink(void) {
    u32 entryR4 = R4, entryR12 = R12;
    WaitLinkResult result = battle_waitLink_step(G(Rec_battle_waitLink_step_state, R5), R8, R9, R11, R12);
    SET_FLAGS_ADD(result.flagLhs, result.flagRhs);
    R0 = result.waiting;
    SET_FLAGS_NZ(R0);
    R1 = result.r1;
    R4 = entryR4, R12 = entryR12;
    RETURN_TO_CALLER();
}

/* ── pet_confirmNaviSelect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_checkLinkPartnerCamera_result;
/* register form: generated wrapper: battle_checkLinkPartnerCamera has no typed C interface yet */
static inline call_battle_checkLinkPartnerCamera_result call_battle_checkLinkPartnerCamera(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_checkLinkPartnerCamera);
    return (call_battle_checkLinkPartnerCamera_result){ R1, R2, R3, R5, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_pet_confirmNaviSelect;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_pet_confirmNaviSelect call_chatbox_mask_eFlags2009F38_pet_confirmNaviSelect(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_pet_confirmNaviSelect){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1; bool c, v; } call_SetEventFlagFromImmediate_result_pet_confirmNaviSelect;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_pet_confirmNaviSelect call_SetEventFlagFromImmediate_pet_confirmNaviSelect(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_pet_confirmNaviSelect){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(Toolkit *toolkit);
/* generated wrapper: writeCurPETNaviToS2001c04_Unk07_80010c6 calls its typed function write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6 directly (C values, no guest registers) */
static inline void call_writeCurPETNaviToS2001c04_Unk07_80010c6_pet_confirmNaviSelect(void) {
    write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r3; } call_SetCurPETNavi_result_pet_confirmNaviSelect;
/* register form: generated wrapper: SetCurPETNavi has no typed C interface yet */
static inline call_SetCurPETNavi_result_pet_confirmNaviSelect call_SetCurPETNavi_pet_confirmNaviSelect(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCurPETNavi);
    return (call_SetCurPETNavi_result_pet_confirmNaviSelect){ R3 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_pet_confirmNaviSelect;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_pet_confirmNaviSelect call_PlaySoundEffect_pet_confirmNaviSelect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_pet_confirmNaviSelect){ R1, R2, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7; } call_chatbox_runScript_result_pet_confirmNaviSelect;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_pet_confirmNaviSelect call_chatbox_runScript_pet_confirmNaviSelect(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_pet_confirmNaviSelect){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_link_resetHardwareAndClearLinkBuffers_81440D8_result_pet_confirmNaviSelect;
/* register form: generated wrapper: link_resetHardwareAndClearLinkBuffers_81440D8 has no typed C interface yet */
static inline call_link_resetHardwareAndClearLinkBuffers_81440D8_result_pet_confirmNaviSelect call_link_resetHardwareAndClearLinkBuffers_81440D8_pet_confirmNaviSelect(void) {
    GUEST_CALL(link_resetHardwareAndClearLinkBuffers_81440D8);
    return (call_link_resetHardwareAndClearLinkBuffers_81440D8_result_pet_confirmNaviSelect){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle object and toolkit fields used by the navi confirm step. */
#define PETCONFIRM_CURSOR       0x74  /* battle object: menu cursor value */
#define PETCONFIRM_NAVI_ID      0x78  /* battle object: navi id chosen by the cursor */
#define PETCONFIRM_DONE         0x08  /* battle object: byte set when the step has finished */
#define PETCONFIRM_TK_MENU      0x40  /* toolkit: menu state pointer */
#define PETCONFIRM_TK_PET       0x2C  /* toolkit: PET state pointer */
#define PETCONFIRM_TK_INPUT     0x04  /* toolkit: input state pointer (key bits at +2) */

#define PETCONFIRM_RANGE_COUNT  7     /* cursor ranges, one word each */
#define PETCONFIRM_RANGE_SPAN   0xF   /* each range covers 15 cursor values */
#define PETCONFIRM_RANGE_TABLE  A_byte_809CCF8  /* range start values */
#define PETCONFIRM_NAVI_TABLE   byte_809CD18  /* navi id for each range */

/* Ends the navi selection: reset the link hardware and mark the step done. */
static void close_navi_select(Rec_close_navi_select_battle_obj *battle_obj) {
    call_link_resetHardwareAndClearLinkBuffers_81440D8_pet_confirmNaviSelect();
    battle_obj->unk_08 = 1;
}

/* Confirms the navi under the cursor. Returns 0xFF-style "handled" as 0 and
 * "nothing to do" as 1, matching the original return values. */
static u32 confirm_navi_select(Rec_close_navi_select_battle_obj *battle_obj, u32 arg_r8, u32 arg_r9,
                               u32 arg_r11, u32 arg_r12) {
    /* Link camera check failed: clear the done flag and report not handled. */
    if (!call_battle_checkLinkPartnerCamera((u32)(uintptr_t)battle_obj, arg_r8, arg_r9, arg_r11, arg_r12).z) {
        battle_obj->unk_08 = 0;
        return 0;
    }

    /* Flag 8 is not set for this menu: nothing to confirm. */
    if (call_chatbox_mask_eFlags2009F38_pet_confirmNaviSelect(8).z)
        return 1;

    u32 cursor = battle_obj->unk_74;

    /* Find the cursor range that contains the current cursor value. */
    for (u32 i = 0; i < PETCONFIRM_RANGE_COUNT * 4; i += 4) {
        s32 range_start = (s32)byte_809CCF8[i / sizeof(*byte_809CCF8)];
        if ((s32)cursor < range_start || (s32)cursor >= range_start + PETCONFIRM_RANGE_SPAN)
            continue;

        /* A navi was picked: record it and start the navi change. */
        u32 navi_id = PETCONFIRM_NAVI_TABLE[i / sizeof(*PETCONFIRM_NAVI_TABLE)];
        S2001c04 *menu = eToolkit.S2001c04_Ptr;
        ST32((u32)(uintptr_t)menu + 0x30, cursor);
        battle_obj->unk_78 = navi_id;

        call_SetEventFlagFromImmediate_pet_confirmNaviSelect(1, 0x63);   /* sets EVENT_163 */
        call_writeCurPETNaviToS2001c04_Unk07_80010c6_pet_confirmNaviSelect();

        Chatbox *pet_state = eToolkit.ChatboxPtr;
        pet_state->TextParam1 = navi_id;
        call_SetCurPETNavi_pet_confirmNaviSelect(navi_id);
        call_PlaySoundEffect_pet_confirmNaviSelect(0x8D, (u32)(uintptr_t)pet_state);
        call_chatbox_runScript_pet_confirmNaviSelect(A_eTextScript2033404, 0x23);

        close_navi_select(battle_obj);
        return 0;
    }

    /* No range matched: cancel if the cancel key (bit 1) is held. */
    u16 keys = eToolkit.JoypadPtr->Pressed;
    if ((keys & 2) == 0)
        return 1;

    call_PlaySoundEffect_pet_confirmNaviSelect(SOUND_UNSELECT_68, PETCONFIRM_RANGE_TABLE);
    call_writeCurPETNaviToS2001c04_Unk07_80010c6_pet_confirmNaviSelect();
    call_chatbox_runScript_pet_confirmNaviSelect(A_eTextScript2033404, 0x20);

    close_navi_select(battle_obj);
    return 0;
}

/* pet_confirmNaviSelect(r5 = battle object, r8/r9/r11/r12 passed through) -> r0 */
Next pet_confirmNaviSelect(void) {
    R0 = confirm_navi_select(G(Rec_close_navi_select_battle_obj, R5), R8, R9, R11, R12);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_runGlobalScript21 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_chatbox_runScript_result_chatbox_runGlobalScript21;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_chatbox_runGlobalScript21 call_chatbox_runScript_chatbox_runGlobalScript21(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_chatbox_runGlobalScript21){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the global text script 0x21 from the global text-script archive.
 * The original always returns 0 in r0. */
static u32 chatbox_run_global_script_21(void) {
    call_chatbox_runScript_chatbox_runGlobalScript21(A_eTextScript2033404, 0x21);
    return 0;
}

/* chatbox_runGlobalScript21: 0809CD34-0809CD44 THUMB
 * inputs: r10 lr; outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr; preserved: r4 r5 r6 r7 */
Next chatbox_runGlobalScript21(void) {
    R0 = chatbox_run_global_script_21();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_endScenarioEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_doPETEffect_8033fc0_result_ow_endScenarioEffect;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result_ow_endScenarioEffect call_doPETEffect_8033fc0_ow_endScenarioEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result_ow_endScenarioEffect){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void init_effect_state(void);
/* generated wrapper: scenario_initEffectState_8003962 calls its typed function init_effect_state directly (C values, no guest registers) */
static inline void call_scenario_initEffectState_8003962_ow_endScenarioEffect(void) {
    init_effect_state();
}

void init_struct_2001010(void);
/* generated wrapper: zeroFill_8003AB2 calls its typed function init_struct_2001010 directly (C values, no guest registers) */
static inline void call_zeroFill_8003AB2_ow_endScenarioEffect(void) {
    init_struct_2001010();
}

void clear_effect_active_flag(void);
/* generated wrapper: scenario_ClearEffectActiveFlag_800399A calls its typed function clear_effect_active_flag directly (C values, no guest registers) */
static inline void call_scenario_ClearEffectActiveFlag_800399A_ow_endScenarioEffect(void) {
    clear_effect_active_flag();
}

typedef struct { u32 r1; } call_event_ackNewFlagByte_8003AEA_result_ow_endScenarioEffect;
/* register form: generated wrapper: event_ackNewFlagByte_8003AEA has no typed C interface yet */
static inline call_event_ackNewFlagByte_8003AEA_result_ow_endScenarioEffect call_event_ackNewFlagByte_8003AEA_ow_endScenarioEffect(void) {
    GUEST_CALL(event_ackNewFlagByte_8003AEA);
    return (call_event_ackNewFlagByte_8003AEA_result_ow_endScenarioEffect){ R1 };
}

/* Teardown for the overworld scenario effect: plays the PET effect with
 * argument 1, resets the effect state, clears the fill, clears the active
 * flag, and acknowledges the new flag byte. The entry r2 is passed through
 * to the PET effect call. */
static void end_scenario_effect(u32 r2) {
    call_doPETEffect_8033fc0_ow_endScenarioEffect(1, r2);
    call_scenario_initEffectState_8003962_ow_endScenarioEffect();
    call_zeroFill_8003AB2_ow_endScenarioEffect();
    call_scenario_ClearEffectActiveFlag_800399A_ow_endScenarioEffect();
    call_event_ackNewFlagByte_8003AEA_ow_endScenarioEffect();
}

/* ow_endScenarioEffect(r2 = entry r2) -> r0 = 0 */
Next ow_endScenarioEffect(void) {
    end_scenario_effect(R2);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809CD60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_clear_e200AD04_result_sub_809CD60;
/* register form: generated wrapper: clear_e200AD04 has no typed C interface yet */
static inline call_clear_e200AD04_result_sub_809CD60 call_clear_e200AD04_sub_809CD60(void) {
    GUEST_CALL(clear_e200AD04);
    return (call_clear_e200AD04_result_sub_809CD60){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_resetStateForNewBattle_803F6B0_result_sub_809CD60;
/* register form: generated wrapper: battle_resetStateForNewBattle_803F6B0 has no typed C interface yet */
static inline call_battle_resetStateForNewBattle_803F6B0_result_sub_809CD60 call_battle_resetStateForNewBattle_803F6B0_sub_809CD60(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_resetStateForNewBattle_803F6B0);
    return (call_battle_resetStateForNewBattle_803F6B0_result_sub_809CD60){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11; bool z, n; } call_battle_getLinkStateCode_803F560_result_sub_809CD60;
/* register form: generated wrapper: battle_getLinkStateCode_803F560 has no typed C interface yet */
static inline call_battle_getLinkStateCode_803F560_result_sub_809CD60 call_battle_getLinkStateCode_803F560_sub_809CD60(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_getLinkStateCode_803F560);
    return (call_battle_getLinkStateCode_803F560_result_sub_809CD60){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: setByte_200AD04_803F4EC has no typed C interface yet */
static inline void call_setByte_200AD04_803F4EC_sub_809CD60(u32 r0) {
    R0 = r0;
    GUEST_CALL(setByte_200AD04_803F4EC);
}

/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_sub_809CD60(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_chatbox_runScript_result_sub_809CD60;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_sub_809CD60 call_chatbox_runScript_sub_809CD60(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_sub_809CD60){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 busy;           /* 1 while still waiting, 0 once the exit script has started */
    u32 r1;             /* value left in r1 */
    u32 flagA, flagB;   /* addends whose sum reproduces the final C and V flags */
} LinkExitResult;

/* Pick addends for which an ADDS yields the wanted carry and overflow. */
static void set_carry_overflow_sub_809CD60(LinkExitResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->flagA = 0x80000000;
        result->flagB = 0x80000000;
    } else if (carry) {
        result->flagA = 0xFFFFFFFF;
        result->flagB = 1;
    } else if (overflow) {
        result->flagA = 0x7FFFFFFF;
        result->flagB = 1;
    } else {
        result->flagA = 0;
        result->flagB = 0;
    }
}

/* register form: loc_803F512 has no generated wrapper; returns the r1 it leaves behind */
static u32 run_loc_803F512(void) {
    GUEST_CALL(loc_803F512);
    return R1;
}

/* Leaving a link battle: on the first frame reset the battle state. After that, wait
 * for the link to go idle (or for the countdown to run out), then clear event flag
 * 0x163 and start the closing chatbox script. */
static LinkExitResult update_link_battle_exit(Rec_battle_waitLink_step_state *state, u32 r8, u32 r9, u32 r11, u32 r12) {
    LinkExitResult result;
    u32 linkIdle;

    if (state->unk_70 == 0) {
        state->unk_70 = 1;
        call_clear_e200AD04_sub_809CD60();
        call_battle_resetStateForNewBattle_803F6B0_result_sub_809CD60 reset =
            call_battle_resetStateForNewBattle_803F6B0_sub_809CD60(0);
        result.r1 = run_loc_803F512();
        result.busy = 1;
        set_carry_overflow_sub_809CD60(&result, reset.c, reset.v);
        return result;
    }

    if (call_battle_getLinkStateCode_803F560_sub_809CD60(1, (u32)(uintptr_t)state, r8, r9, r11, r12).z) {
        linkIdle = 1;
    } else {
        linkIdle = 0;
        u32 countdown = word_200AD06;
        if (countdown != 0) {
            word_200AD06 = countdown - 1;
            result.r1 = A_word_200AD04;
            result.busy = 1;
            /* the decrement of a nonzero halfword: carry set, no overflow */
            set_carry_overflow_sub_809CD60(&result, true, false);
            return result;
        }
    }

    call_setByte_200AD04_803F4EC_sub_809CD60(linkIdle);
    state->unk_08 = linkIdle;
    call_ClearEventFlagFromImmediate_sub_809CD60(1, 0x63); /* EVENT_163 */
    call_chatbox_runScript_result_sub_809CD60 script =
        call_chatbox_runScript_sub_809CD60(A_eTextScript2033404, 0x31);
    result.r1 = script.r1;
    result.busy = 0;
    set_carry_overflow_sub_809CD60(&result, script.c, script.v);
    return result;
}

/* sub_809CD60(r5 = state) -> r0 = still busy, r1, flags; r4 and r12 are preserved */
Next sub_809CD60(void) {
    u32 savedR4 = R4, savedR12 = R12;
    LinkExitResult result = update_link_battle_exit(G(Rec_battle_waitLink_step_state, R5), R8, R9, R11, R12);
    R0 = result.busy;
    R1 = result.r1;
    R4 = savedR4, R12 = savedR12;
    SET_FLAGS_ADD(result.flagA, result.flagB);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_809CDC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_chatbox_runScript_result_sub_809CDC4;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_sub_809CDC4 call_chatbox_runScript_sub_809CDC4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_sub_809CDC4){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Runs chatbox text script 0x1F from the text archive at A_eTextScript2033404.
 * Returns 0: the original always sets r0 to 0 after the call. */
static u32 run_chatbox_script_1f(void) {
    call_chatbox_runScript_sub_809CDC4(A_eTextScript2033404, 0x1F);
    return 0;
}

/* sub_809CDC4(void) -> r0 = 0 */
Next sub_809CDC4(void) {
    R0 = run_chatbox_script_1f();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── petNaviGrantElementFolderEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_petNaviGrantElementFolderEvent;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_petNaviGrantElementFolderEvent call_GetCurPETNavi_petNaviGrantElementFolderEvent(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_petNaviGrantElementFolderEvent){ R0, R3 };
}

typedef struct { u32 r4, r5, r6, r7; } call_pet_copyNaviStatsFieldsToFirstNavi_result;
/* register form: generated wrapper: pet_copyNaviStatsFieldsToFirstNavi has no typed C interface yet */
static inline call_pet_copyNaviStatsFieldsToFirstNavi_result call_pet_copyNaviStatsFieldsToFirstNavi(void) {
    GUEST_CALL(pet_copyNaviStatsFieldsToFirstNavi);
    return (call_pet_copyNaviStatsFieldsToFirstNavi_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_reloadCurNaviBaseStats_8120df0_result_petNaviGrantElementFolderEvent;
/* register form: generated wrapper: reloadCurNaviBaseStats_8120df0 has no typed C interface yet */
static inline call_reloadCurNaviBaseStats_8120df0_result_petNaviGrantElementFolderEvent call_reloadCurNaviBaseStats_8120df0_petNaviGrantElementFolderEvent(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviBaseStats_8120df0);
    return (call_reloadCurNaviBaseStats_8120df0_result_petNaviGrantElementFolderEvent){ R1, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_reloadCurNaviStatBoosts_813c3ac_result;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result call_reloadCurNaviStatBoosts_813c3ac(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result){ R1, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_petNaviTryGiveElementFolder_8120D10_result;
/* register form: generated wrapper: petNaviTryGiveElementFolder_8120D10 has no typed C interface yet */
static inline call_petNaviTryGiveElementFolder_8120D10_result call_petNaviTryGiveElementFolder_8120D10(u32 r0) {
    R0 = r0;
    GUEST_CALL(petNaviTryGiveElementFolder_8120D10);
    return (call_petNaviTryGiveElementFolder_8120D10_result){ R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_petNaviGrantElementFolderEvent;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_petNaviGrantElementFolderEvent call_chatbox_runScript_petNaviGrantElementFolderEvent(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_petNaviGrantElementFolderEvent){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* petNaviGrantElementFolderEvent: 0809CDD4-0809CE14 THUMB, bn6f asm28_0.s:5456.
 *
 * Refreshes the navi's stats, tries to grant the element folder, and if the grant
 * happened, shows the matching chatbox message. Always returns 0.
 *
 * The C/V flags are not set here: the original's last flag-setting instruction is
 * MOVS r0, #0, which only changes N and Z, so C/V stay as the last callee left them.
 * The adapter's SET_FLAGS_NZ matches that. */

/* Stat refresh picks its source by the navi: navi 0 copies the first navi's stat
 * fields, any other navi uses the base-stat reload. Chip stat boosts are applied
 * afterwards, then the folder grant is attempted. */
static void grant_element_folder_event(u32 entry_r5, u32 entry_r8, u32 entry_r9,
                                       u32 entry_r11, u32 entry_r12) {
    u32 r4, r5, r6, r7;
    u32 r8 = entry_r8;
    u32 r9 = entry_r9;
    u32 r11 = entry_r11;
    u32 r12 = entry_r12;

    if (call_GetCurPETNavi_petNaviGrantElementFolderEvent().r0 == 0) {
        /* Navi 0: copy the stat fields of the first navi. */
        call_pet_copyNaviStatsFieldsToFirstNavi_result copied =
            call_pet_copyNaviStatsFieldsToFirstNavi();
        r4 = copied.r4;
        r5 = copied.r5;
        r6 = copied.r6;
        r7 = copied.r7;
    } else {
        /* Any other navi: reload its base stats. */
        call_reloadCurNaviBaseStats_8120df0_result_petNaviGrantElementFolderEvent base =
            call_reloadCurNaviBaseStats_8120df0_petNaviGrantElementFolderEvent(entry_r5, r8, r9, r11, r12);
        r4 = base.r4;
        r5 = base.r5;
        r6 = base.r6;
        r7 = base.r7;
        r8 = base.r8;
        r9 = base.r9;
        r11 = base.r11;
        r12 = base.r12;
    }

    /* Apply the chip stat boosts on top of the refreshed stats. */
    call_reloadCurNaviStatBoosts_813c3ac(r4, r5, r6, r7, r9, r11, r12);

    /* Try to grant the element folder (argument 0). Z set means nothing was granted. */
    call_petNaviTryGiveElementFolder_8120D10_result folder =
        call_petNaviTryGiveElementFolder_8120D10(0);
    if (folder.z)
        return;

    /* Pick the chatbox script by the folder id returned in r1:
     * 0x10 -> 0x32, 0xF -> 0x34, anything else -> 0x33. */
    u32 script_index;
    if (folder.r1 == 0x10)
        script_index = 0x32;
    else if (folder.r1 == 0xF)
        script_index = 0x34;
    else
        script_index = 0x33;

    call_chatbox_runScript_petNaviGrantElementFolderEvent(A_eTextScript2033404, script_index);
}

/* sub_809CDD4 entry: r5 r8 r9 r11 r12 are the inputs the typed function reads. */
Next petNaviGrantElementFolderEvent(void) {
    grant_element_folder_event(R5, R8, R9, R11, R12);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_checkLinkPartnerCamera ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11; } call_battle_getLinkStateCode_803F560_result;
/* register form: generated wrapper: battle_getLinkStateCode_803F560 has no typed C interface yet */
static inline call_battle_getLinkStateCode_803F560_result call_battle_getLinkStateCode_803F560(u32 r4, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_getLinkStateCode_803F560);
    return (call_battle_getLinkStateCode_803F560_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11 };
}

typedef struct { u32 r1, r2, r3, r4; bool z, n; } call_sub_803F644_result;
/* register form: generated wrapper: sub_803F644 has no typed C interface yet */
static inline call_sub_803F644_result call_sub_803F644(void) {
    GUEST_CALL(sub_803F644);
    return (call_sub_803F644_result){ R1, R2, R3, R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r4; Rec_link_getSlotState_803F740_result_r5 *r5; } call_link_getSlotState_803F740_result;
/* register form: generated wrapper: link_getSlotState_803F740 has no typed C interface yet */
static inline call_link_getSlotState_803F740_result call_link_getSlotState_803F740(u32 r0) {
    R0 = r0;
    GUEST_CALL(link_getSlotState_803F740);
    return (call_link_getSlotState_803F740_result){ R1, R2, R4, G(Rec_link_getSlotState_803F740_result_r5, R5) };
}

/* battle_checkLinkPartnerCamera (0809CE14).
 * Checks whether the link partner's camera data can be used. If the link state
 * code, the link check and the slot-4 state query all succeed, stores that slot
 * state into the camera record at +0x74 and returns 0. Otherwise returns the
 * r4 value the original would have left in r0 (flags come from it). */
#define CAMERA_RECORD_SLOT_STATE 0x74u
#define PARTNER_CAMERA_SLOT      4u

static u32 check_link_partner_camera(u32 camera, u32 r8, u32 r9, u32 r11, u32 r12) {
    /* The callee's r5 is not used here: the original stores through r5 as
     * last set by link_getSlotState (slot.r5 below). */
    call_battle_getLinkStateCode_803F560_result link =
        call_battle_getLinkStateCode_803F560(1, camera, r8, r9, r11, r12);
    if (link.r0 != 0)
        return link.r4;

    call_sub_803F644_result link_check = call_sub_803F644();
    if (link_check.z)                  /* Z set: link not active */
        return link_check.r4;

    call_link_getSlotState_803F740_result slot =
        call_link_getSlotState_803F740(PARTNER_CAMERA_SLOT);
    if (slot.r1 != 0)                  /* slot query reported an error */
        return slot.r4;

    /* Store through r5 as left by link_getSlotState, as the original does. */
    slot.r5->unk_74 = slot.r2;
    return 0;
}

/* battle_checkLinkPartnerCamera(r5 = camera record, r8, r9, r11, r12) -> flags from r0 */
Next battle_checkLinkPartnerCamera(void) {
    /* The generated callees overwrite r4, r5 and r12; the original restores them
     * on exit (pop / mov r12, r7), so write the entry values back. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r12 = R12;
    R0 = check_link_partner_camera(entry_r5, R8, R9, R11, entry_r12);
    R4 = entry_r4;
    R5 = entry_r5;
    R12 = entry_r12;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── pet_copyNaviStatsFieldsToFirstNavi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_pet_copyNaviStatsFieldsToFirstNavi(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Stat ids copied between NAVI slots, from the ROM table at A_byte_809CE84.
 * The list ends at the 0xFFFFFFFF sentinel. */
static const u32 navi_stat_ids[] = {
    0x2D, 0x2E, 0x2F, 0x30, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B,
    0xFFFFFFFF
};
#define NAVI_STAT_LIST_END 0xFFFFFFFFu
#define NAVI_STAT_MAX      10

/* Read each stat of the currently selected PET NAVI (the NAVI id is the byte
 * at +7 of the NAVI struct that the toolkit points to at +0x40), then write
 * those values into the first NAVI slot. */
static void copy_navi_stats_to_first_navi(void) {
    u32 source_navi = eToolkit.S2001c04_Ptr->CurPETNaviId;
    u32 saved[NAVI_STAT_MAX];
    u32 i;

    /* Read every stat into a local buffer first. */
    for (i = 0; navi_stat_ids[i] != NAVI_STAT_LIST_END; i++)
        saved[i] = call_GetCurPETNaviStatsByte(source_navi, navi_stat_ids[i]);

    /* Then write them to NAVI slot 0. */
    for (i = 0; navi_stat_ids[i] != NAVI_STAT_LIST_END; i++)
        call_SetCurPETNaviStatsByte_pet_copyNaviStatsFieldsToFirstNavi(0, navi_stat_ids[i], saved[i]);
}

Next pet_copyNaviStatsFieldsToFirstNavi(void) {
    copy_navi_stats_to_first_navi();
    RETURN_TO_CALLER();
}

/* ── tryStartBbsGuiCutscene_809CF2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool player_advance_allowed(void);
/* generated wrapper: check_playerCanAdvanceForward_8034C36 calls its typed function player_advance_allowed directly (C values, no guest registers) */
static inline bool call_check_playerCanAdvanceForward_8034C36_tryStartBbsGuiCutscene_809CF2C(void) {
    bool result = player_advance_allowed();
    return ((u32)result) == 0;
}

typedef struct { u32 r0, r1, r2, r3; } call_reqBBS_81407D8_result;
/* register form: generated wrapper: reqBBS_81407D8 has no typed C interface yet */
static inline call_reqBBS_81407D8_result call_reqBBS_81407D8(void) {
    GUEST_CALL(reqBBS_81407D8);
    return (call_reqBBS_81407D8_result){ R0, R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3; } call_StartCutscene_result_tryStartBbsGuiCutscene_809CF2C;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result_tryStartBbsGuiCutscene_809CF2C call_StartCutscene_tryStartBbsGuiCutscene_809CF2C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result_tryStartBbsGuiCutscene_809CF2C){ R1, R2, R3 };
}

static void try_start_bbs_gui_cutscene(void) {
    if (call_check_playerCanAdvanceForward_8034C36_tryStartBbsGuiCutscene_809CF2C())
        return;

    if (call_reqBBS_81407D8().r0 == 0)
        return;

    /* Convert the one-based BBS selection to a cutscene parameter. */
    u32 selection = eReqBBSGui.TotalPointsIdx;
    call_StartCutscene_tryStartBbsGuiCutscene_809CF2C(A_byte_809CEB4, 0x32 + (selection - 1));
}

Next tryStartBbsGuiCutscene_809CF2C(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    try_start_bbs_gui_cutscene();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}
