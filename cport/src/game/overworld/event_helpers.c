/*
 * overworld/event_helpers.c
 * Helpers of cutscenes: deliver mail, start a battle, play the L-button message.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── deliverCutsceneMail_8098BE8 ── */
AddMailResult add_mail_entry(u32 raw_id);

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag(u32 flag) {
    story_flag_clear(flag);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline u32 call_SetEventFlag(u32 flag) {
    return story_flag_set(flag).mask;
}

enum {
    NO_CUTSCENE_MAIL = 0xFF,      /* the cutscene has no mail to deliver */
    CUTSCENE_MAIL_BASE = 0x1CA0,  /* first inbox mail id for cutscene deliveries */
    CUTSCENE_CLEAR_BASE = 0x1D20, /* "mail not seen" event-flag block base */
    CUTSCENE_SET_BASE = 0x1DA0    /* "mail delivered" event-flag block base */
};

/* Deliver the mail named by the cutscene state (mail id in Unk_06, completion byte in Unk_07).
 * With no mail id nothing happens. Otherwise the message is added to the inbox; if the
 * completion byte is set, the "not seen" flag is cleared and the "delivered" flag is set. */
static void deliver_cutscene_mail(CutsceneState *cutscene) {
    u32 mail_id = cutscene->Unk_06;

    if (mail_id == NO_CUTSCENE_MAIL) {
        return;
    }

    add_mail_entry(CUTSCENE_MAIL_BASE + mail_id);

    if (cutscene->Unk_07 == 0) {
        return;
    }

    call_ClearEventFlag(CUTSCENE_CLEAR_BASE + cutscene->Unk_06);
    call_SetEventFlag(CUTSCENE_SET_BASE + cutscene->Unk_06);
}

Next deliverCutsceneMail_8098BE8(void) {
    deliver_cutscene_mail(G(CutsceneState, R5));
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cross_loadEntryFields_8098CCC ── */
enum {
    NO_PARTNER = 0xFF,             /* record value: the entry names no partner character */
    PARTNER_LIST_TERMINATOR = 0xFF /* byte written after the partner id */
};

/* Select one Cross System entry of the table at off_8098C28 using the index
 * byte in the work area, copy its fixed fields into the work area, and if the
 * record names a partner character, write that id and the terminator into the
 * partner state block.
 * Returns the address of the partner state block. */
static u32 load_cross_entry(CutsceneState *work) {
    const Rec_off_8098C28 *entry = &off_8098C28[work->CutsceneParam32];
    work->DefaultScriptTable = (uintptr_t)entry;

    work->Unk_05 = entry->unk_13;
    work->Unk_06 = entry->unk_10;
    work->Unk_07 = entry->unk_11;

    GameState *partner = eToolkit.GameStatePtr;
    u8 partner_id = entry->unk_12;
    if (partner_id != NO_PARTNER) {
        partner->EnterMapFadeType = partner_id;
        partner->EnterMapFadeParam2 = PARTNER_LIST_TERMINATOR;
    }
    return (uintptr_t)partner;
}

Next cross_loadEntryFields_8098CCC(void) {
    R2 = load_cross_entry(G(CutsceneState, R5));
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chipApplyNaviEntry_8098E24 ── */
EventFlagByte story_flag_set(u32 flag);
EventFlagByte story_flag_clear(u32 flag);

enum {
    ENTRY_NO_FADE = 0xFF,         /* the entry does not override the map-enter fade */
    ENTER_MAP_FADE_PARAM2 = 0xFF, /* second fade parameter used with an override */
};

/* Apply a per-Navi behaviour entry from the chip table.
 * Writes the entry pointer into the chip-use record, copies two bytes of the
 * entry, optionally overrides the map-enter fade, then sets and clears the
 * event flags the entry names. */

static GameState *apply_chip_use_entry(CutsceneState *chip_use) {
    u8 navi_idx = chip_use->CutsceneParam32;
    const Rec_off_8098CFC *entry = &off_8098CFC[navi_idx];

    /* Store the entry pointer and two of its bytes into the chip-use record */
    chip_use->DefaultScriptTable = (uintptr_t)entry;
    chip_use->Unk_06 = entry->unk_10;
    chip_use->Unk_07 = entry->unk_11;

    GameState *game = eToolkit.GameStatePtr;

    /* Optional override of the map-enter fade */
    u8 fade_param = entry->unk_12;
    if (fade_param != ENTRY_NO_FADE) {
        game->EnterMapFadeType = fade_param;
        game->EnterMapFadeParam2 = ENTER_MAP_FADE_PARAM2;
    }

    GameState *result = game;

    /* Event flags to set and to clear; 0 means none */
    u16 set_flag = entry->unk_14;
    if (set_flag != 0) {
        EventFlagByte changed = story_flag_set(set_flag);
    }

    u16 clear_flag = entry->unk_16;
    if (clear_flag != 0) {
        EventFlagByte changed = story_flag_clear(clear_flag);
    }

    return result;
}

Next chipApplyNaviEntry_8098E24(void) {
    GameState *res = apply_chip_use_entry(G(CutsceneState, R5));
    R2 = (u32)(uintptr_t)res;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── cross_applyEntrySettingBytes_8098E6C ── */

enum {
    CROSS_ENTRY_SIZE = 0x1C,  /* bytes per entry of the Cross entry table */
    CROSS_SETTING_COUNT = 3,  /* setting bytes carried by each entry */
    CROSS_SETTING_KEEP = 0xFF /* entry byte that leaves the current setting alone */
};

/* One entry of the Cross entry table, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x18];
    u8 Settings[CROSS_SETTING_COUNT];
    u8 pad_1B[1];
} CrossEntry;

/* Copy the selected Cross entry's setting bytes into the game state, starting at GameProgress.
 * Returns the entry's index and its byte offset in the table. */
static u32 apply_cross_entry_settings(const CutsceneState *crossState) {
    GameState *state = eToolkit.GameStatePtr;
    u32 index = crossState->CutsceneParam32;
    u32 offset = index * CROSS_ENTRY_SIZE;
    const CrossEntry *entry = (const CrossEntry *)&off_8098CFC[index];
    u8 *settings = &state->GameProgress;

    for (u32 i = 0; i < CROSS_SETTING_COUNT; ++i) {
        u8 value = entry->Settings[i];
        if (value != CROSS_SETTING_KEEP) {
            settings[i] = value;
        }
    }

    return offset;
}

Next cross_applyEntrySettingBytes_8098E6C(void) {
    u32 selection = apply_cross_entry_settings(G(CutsceneState, R5));
    R2 = selection;
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── start_battle_809913C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_get_battle_effects_from_settings_settings *battle_settings_list0_entry(u32 index);
/* generated wrapper: getBattleSettingsFromList0 calls its typed function battle_settings_list0_entry directly (C values, no guest registers) */
static inline Rec_get_battle_effects_from_settings_settings *call_getBattleSettingsFromList0(u32 index) {
    return battle_settings_list0_entry(index);
}

ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);
/* generated wrapper: SetScreenFade calls its typed function set_screen_fade directly (C values, no guest registers) */
static inline void call_SetScreenFade_start_battle_809913C(u32 fadeIndex, u32 timer) {
    set_screen_fade(fadeIndex, timer, 0);
}

void start_battle_StartBattle(Rec_get_battle_effects_from_settings_settings *battle_data, u32 update_player_state,
                              u32 sound_param);
DriveOutScan scan_drive_out_events(u32 event, u32 flag_address);

/* layout as this function uses it: the battle request in the cutscene state */
typedef struct {
    u8 pad_00[4];
    u16 settings_id; /* battle settings entry, also the drive-out event ID */
    u8 pad_06[1];
    u8 fade_out; /* nonzero: fade the screen after starting the battle */
} BattleStartInfo;

enum { UPDATE_PLAYER_STATE = 1, BATTLE_START_FADE_TYPE = 0x2C, BATTLE_START_FADE_STEP = 0x10 };

/* Start the battle described by info, run the drive-out story event check,
 * then fade the screen if the request asks for it. */
static void run_battle_start(BattleStartInfo *info, u32 sound_param) {
    Rec_get_battle_effects_from_settings_settings *settings = call_getBattleSettingsFromList0(info->settings_id);

    start_battle_StartBattle(settings, UPDATE_PLAYER_STATE, sound_param);

    /* the scan's flag address only passes through to its result, which is unused here */
    scan_drive_out_events(info->settings_id, 0);

    if (info->fade_out != 0) {
        call_SetScreenFade_start_battle_809913C(BATTLE_START_FADE_TYPE, BATTLE_START_FADE_STEP);
    }
}

/* start_battle_809913C(r2 = sound param, r5 = battle info ptr) -> nothing; the
 * original ends with mov r0, #0, so the flags are set from zero. */
Next start_battle_809913C(void) {
    run_battle_start(G(BattleStartInfo, R5), R2);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_cutsceneLoadEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ArchiveDecompressResult decompress_text_archive_for_cutscene(u32 archive, u32 aux_a, u32 aux_b, u32 aux_c);
/* generated wrapper: DecompressTextArchiveForCutscene calls its typed function decompress_text_archive_for_cutscene directly (C values, no guest registers) */
static inline u32 call_DecompressTextArchiveForCutscene(u32 archive) {
    return decompress_text_archive_for_cutscene(archive, 0, 0, 0).result;
}

u32 set_ow_player_facing_direction(u8 facing);
/* generated wrapper: SetOWPlayerFacingDirection calls its typed function set_ow_player_facing_direction directly (C values, no guest registers) */
static inline void call_SetOWPlayerFacingDirection_ow_cutsceneLoadEntry(u32 facing) {
    set_ow_player_facing_direction((u8)facing);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_ow_cutsceneLoadEntry(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

u32 set_player_coords(u32 x, u32 y, u32 z);
/* generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 calls its typed function set_player_coords directly (C values, no guest registers) */
static inline void call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_ow_cutsceneLoadEntry(u32 x, u32 y, u32 z) {
    set_player_coords(x, y, z);
}

Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
/* generated wrapper: camera_writeUnk03_14_80301b2 calls its typed function set_camera_shake_and_source directly (C values, no guest registers) */
static inline void call_camera_writeUnk03_14_80301b2_ow_cutsceneLoadEntry(u32 shakeEffectIndex, u32 positionSrcPtr) {
    set_camera_shake_and_source((u8)shakeEffectIndex, positionSrcPtr);
}

u32 set_camera_xyz(u32 camera_x, u32 camera_y, u32 camera_z);
/* generated wrapper: SetCameraXYZ calls its typed function set_camera_xyz directly (C values, no guest registers) */
static inline void call_SetCameraXYZ_ow_cutsceneLoadEntry(u32 camera_x, u32 camera_y, u32 camera_z) {
    set_camera_xyz(camera_x, camera_y, camera_z);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline u32 call_ClearEventFlagFromImmediate_ow_cutsceneLoadEntry(u32 high, u32 low) {
    return story_flag_clear_from_immediate(high, low).mask;
}

#define EVENT_EVENT_CUR_DIR_LOCKED 0x15

enum {
    EVENT_CUR_DIR_LOCKED_HIGH_BYTE = 0x17, /* high byte of the "facing direction locked" event flag */
    ENTRY_FLAG_SETUP_SCENE = 1,            /* entry flag: configure the player and camera */
    ENTRY_FLAG_DIR_LOCK_SHIFT = 7          /* entry flag bit holding the direction-lock status */
};

/* Load and apply one overworld cutscene entry. Reads the current entry index from the cutscene state,
 * looks up its 20-byte record in the cutscene table, optionally decompresses its text archive,
 * advances the index, and (if the entry asks for it) configures the player and camera. Always stores
 * the entry's direction-lock status. Returns 0, so the caller sees Z set and N clear. */
static s32 ow_cutsceneLoadEntry_logic(Rec_ow_cutsceneLoadEntry_logic_context *context) {
    u32 entryIdx = context->unk_06;
    const Rec_byte_8098E9C *tableEntry = &byte_8098E9C[entryIdx];

    /* Decompress the text archive referenced by this entry (if any) */
    u32 archivePtr = tableEntry->unk_00;
    if (archivePtr != 0) {
        u32 archive = call_DecompressTextArchiveForCutscene(archivePtr);
        context->unk_30 = archive;
    }

    /* Advance the cutscene state to the entry's next index */
    context->unk_06 = tableEntry->unk_04;

    u32 flags = tableEntry->unk_07;
    if (flags & ENTRY_FLAG_SETUP_SCENE) {
        /* Set the player's facing direction */
        call_SetOWPlayerFacingDirection_ow_cutsceneLoadEntry(tableEntry->unk_05);

        /* Select a fixed animation: animation base plus facing direction */
        call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_ow_cutsceneLoadEntry(tableEntry->unk_06 +
                                                                                    tableEntry->unk_05);

        /* Player position, converted to 16.16 fixed */
        u32 px = tableEntry->unk_08 << 16;
        u32 py = tableEntry->unk_0A << 16;
        u32 pz = tableEntry->unk_0C << 16;
        call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4_ow_cutsceneLoadEntry(px, py, pz);

        /* Reset a camera auxiliary field */
        call_camera_writeUnk03_14_80301b2_ow_cutsceneLoadEntry(0, py);

        /* Camera position in 16.16 fixed */
        u32 cx = tableEntry->unk_0E << 16;
        u32 cy = tableEntry->unk_10 << 16;
        u32 cz = tableEntry->unk_12 << 16;
        call_SetCameraXYZ_ow_cutsceneLoadEntry(cx, cy, cz);

        /* Unlock the player's facing direction */
        call_ClearEventFlagFromImmediate_ow_cutsceneLoadEntry(EVENT_CUR_DIR_LOCKED_HIGH_BYTE,
                                                              EVENT_EVENT_CUR_DIR_LOCKED);
    }

    /* Store the direction-lock indicator */
    context->unk_08 = (flags >> ENTRY_FLAG_DIR_LOCK_SHIFT) & 1;

    return 0;
}

Next ow_cutsceneLoadEntry(void) {
    R0 = ow_cutsceneLoadEntry_logic(G(Rec_ow_cutsceneLoadEntry_logic_context, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── camera_setUnk0314 ── */
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);

typedef struct {
    u32 status;
    u32 positionSrcPtr;
    Camera *camera;
} CameraSetUnk0314Result;

/* camera_setUnk0314: sets the camera's shake effect index to 1 and makes the
 * overworld player's position the camera's source. Always returns status 0. */
static CameraSetUnk0314Result camera_set_unk0314(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    CameraSetUnk0314Result result;
    result.positionSrcPtr = (uintptr_t)&player->X;
    result.camera = set_camera_shake_and_source(1, result.positionSrcPtr);
    result.status = 0;
    return result;
}

Next camera_setUnk0314(void) {
    CameraSetUnk0314Result result = camera_set_unk0314();
    R0 = result.status;
    R2 = (u32)result.camera;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── RunLMessageTextScript ── */
CurPETNaviInfo read_cur_pet_navi(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
NaviStatsLookup navi_stats_lookup_GetNaviStatsByte(u32 record_flag, u32 field_offset);
u16 *decompress_text_archive_for_cutscene_DecompressTextArchiveForCutscene2(u16 *archive_ptr);
void chatbox_uncomp_map_text_archives_chatbox_uncompMapTextArchives_803FD3C(void);
void run_train_script(u32 script_idx);

/* Test a story progress flag; the event number is passed as its two bytes. */
static bool is_event_flag_set(u32 event) {
    EventFlagByte flag = story_flag_test_from_immediate(event >> 8, event & 0xFF);
    return (flag.value & flag.mask) != 0;
}

/* Choose MegaMan's special L-button message, with jokes taking priority.
 * Returns NULL when neither applies. */
static u16 *get_l_message_archive(u16 *joke_archive, u16 *poem_archive) {
    if (read_cur_pet_navi().navi != 0) {
        return NULL;
    }

    if (eToolkit.GameStatePtr->MapGroup < INTERNET_MAP_GROUP_START) {
        /* Outside the Internet, MegaMan must be active in the PET. */
        if (is_event_flag_set(EVENT_COPYBOT_ACTIVE)) {
            return NULL;
        }
        if (!is_event_flag_set(EVENT_PET_NAVI_ACTIVE)) {
            return NULL;
        }
        if (is_event_flag_set(EVENT_172A)) {
            return NULL;
        }
    }

    u32 navi = read_cur_pet_navi().navi;
    if (navi_stats_lookup_GetNaviStatsByte(navi, offsetof(NaviStats, Humor)).value == 1) {
        return joke_archive;
    }

    navi = read_cur_pet_navi().navi;
    if (navi_stats_lookup_GetNaviStatsByte(navi, offsetof(NaviStats, Poem)).value == 1) {
        return poem_archive;
    }

    return NULL;
}

/* Play the joke or poem if one applies, else the map's L-button message. Returns 0. */
static u32 run_l_message_text_script(u16 *joke_archive, u16 *poem_archive) {
    u16 *compressed_archive = get_l_message_archive(joke_archive, poem_archive);

    if (compressed_archive != NULL) {
        u16 *archive = decompress_text_archive_for_cutscene_DecompressTextArchiveForCutscene2(compressed_archive);
        chatbox_runScript_impl(archive, 0);
    } else {
        /* Use the map's saved message when no joke or poem applies. */
        chatbox_uncomp_map_text_archives_chatbox_uncompMapTextArchives_803FD3C();
        run_train_script(eToolkit.GameStatePtr->LMessageScriptIndex);
    }

    return 0;
}

Next RunLMessageTextScript(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    R0 = run_l_message_text_script(G(u16, A_CompText8738B24 + COMPRESSED_PTR_FLAG),
                                   G(u16, A_CompText873A528 + COMPRESSED_PTR_FLAG));
    SET_FLAGS_NZ(R0);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── ow_applySpawnEntry ── */
/* ow_applySpawnEntry: applies a scripted player/camera state from the spawn table to the overworld.
 * The table entry is selected by the cutscene state's parameter byte. */

u32 set_ow_player_facing_direction(u8 facing);
u32 set_player_coords(u32 x, u32 y, u32 z);
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
u32 set_camera_xyz(u32 camera_x, u32 camera_y, u32 camera_z);
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);

enum {
    /* the two bytes of the "current direction locked" event flag */
    CUR_DIR_LOCKED_FLAG_HIGH = 0x17,
    CUR_DIR_LOCKED_FLAG_LOW = 0x15,
    NO_CAMERA_SHAKE = 0
};

typedef struct {
    u32 status;  /* always 0 */
    u32 cameraZ; /* the camera Z position, if one was set */
} OwSpawnEntryResult;

/* Apply one spawn entry. The player and camera are only moved if the entry's apply flag is set;
 * otherwise cameraZ and flagArray keep the values passed in. */
static OwSpawnEntryResult apply_spawn_script(CutsceneState *state, u32 cameraZ) {
    u8 index = state->CutsceneParam32;
    const Rec_byte_809929C *entry = &byte_809929C[index];
    OwSpawnEntryResult result = {0, cameraZ};

    u32 textArchive = entry->unk_00;
    if (textArchive != 0) {
        state->TextArchivePtr = textArchive;
    }

    state->Unk_05 = entry->unk_04;

    if (entry->unk_07 == 0) {
        return result;
    }

    set_ow_player_facing_direction(entry->unk_05);

    u32 playerX = entry->unk_08 << 16;
    u32 playerY = entry->unk_0A << 16;
    u32 playerZ = entry->unk_0C << 16;
    set_player_coords(playerX, playerY, playerZ);

    set_camera_shake_and_source(NO_CAMERA_SHAKE, playerY);

    u32 cameraX = entry->unk_0E << 16;
    u32 cameraY = entry->unk_10 << 16;
    result.cameraZ = entry->unk_12 << 16;
    set_camera_xyz(cameraX, cameraY, result.cameraZ);

    story_flag_clear_from_immediate(CUR_DIR_LOCKED_FLAG_HIGH, CUR_DIR_LOCKED_FLAG_LOW);
    return result;
}

Next ow_applySpawnEntry(void) {
    OwSpawnEntryResult result = apply_spawn_script(G(CutsceneState, R5), R2);
    R0 = result.status;
    R2 = result.cameraZ;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── camera_followOverworldPlayer ── */
typedef struct Camera Camera_followOverworldPlayerUnused;

Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);

enum { FOLLOW_PLAYER_SHAKE_EFFECT = 1 };

typedef struct {
    u32 positionSrc;
    Camera *camera;
} FollowOverworldPlayerResult;

/* Make the camera follow the overworld player: the player's position becomes the camera's source. */
static FollowOverworldPlayerResult followOverworldPlayerCamera(void) {
    OWPlayerObject *playerObj = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;
    FollowOverworldPlayerResult result;

    result.positionSrc = (uintptr_t)&playerObj->X;
    result.camera = set_camera_shake_and_source(FOLLOW_PLAYER_SHAKE_EFFECT, result.positionSrc);
    return result;
}

Next camera_followOverworldPlayer(void) {
    FollowOverworldPlayerResult result = followOverworldPlayerCamera();
    R0 = 0;
    R2 = (uintptr_t)result.camera;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_setFixedAnimationFromFacing_8099E2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ow_player_facing_direction(void);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_byte_8099E2C(void) {
    return get_ow_player_facing_direction();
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

/* owPlayer_setFixedAnimationFromFacing_8099E2C() -> r0 = 0; N/Z from r0, other outputs as the animation setter leaves them */
Next owPlayer_setFixedAnimationFromFacing_8099E2C(void) {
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

MysteryDataResult_mysteryData_lookupForNavi_809FC96 look_up_mystery_data_contents(u32 navi_id);
typedef struct {
    u32 contents_first;
    u32 contents_second;
    u32 type_offset;
} call_mysteryData_lookupForNavi_809FC96_result;
/* generated wrapper: mysteryData_lookupForNavi_809FC96 calls its typed function look_up_mystery_data_contents directly (C values, no guest registers) */
static inline call_mysteryData_lookupForNavi_809FC96_result call_mysteryData_lookupForNavi_809FC96(u32 navi_id) {
    MysteryDataResult_mysteryData_lookupForNavi_809FC96 result = look_up_mystery_data_contents(navi_id);
    return (call_mysteryData_lookupForNavi_809FC96_result){result.first_text_param, result.second_text_param,
                                                           result.type_offset};
}

/* A Navi picks up a mystery data: record which one it is, look up what it holds for this
 * Navi, and store the contents for later use. Always returns 0. */
static u32 gather_mystery_data_for_navi(CutsceneState *cutscene) {
    Rec_gather_mystery_data_for_navi_record *record = call_getMysteryDataId();
    u32 data_id = record->unk_90;

    /* layout of the toolkit as this function uses it: the slot of the state that receives the result */
    Rec_gather_mystery_data_for_navi_state *state = ((Rec_gather_mystery_data_for_navi_toolkit *)&eToolkit)->unk_2C;
    state->unk_4C = data_id;

    call_mysteryData_lookupForNavi_809FC96_result found = call_mysteryData_lookupForNavi_809FC96(data_id);
    state->unk_54 = found.contents_first;
    state->unk_58 = found.contents_second;
    cutscene->CutsceneParam32 = found.type_offset;

    return 0;
}

/* mysteryData_gatherForNavi(r5 = cutscene state) -> r0 = 0
 * r1-r3, C and V are left as the content lookup returns them. */
Next mysteryData_gatherForNavi(void) {
    u32 saved_r7 = R7; /* getMysteryDataId returns its record in r7 */
    R0 = gather_mystery_data_for_navi(G(CutsceneState, R5));
    R7 = saved_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}
