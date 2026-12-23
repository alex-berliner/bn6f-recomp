/*
 * asm24.c: readable functions of bn6f asm24.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_808BEFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: scene_resetAllStateForNewScene_8005D88 has no typed C interface yet */
static inline void call_scene_resetAllStateForNewScene_8005D88_sub_808BEFC(u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(scene_resetAllStateForNewScene_8005D88);
}

/* sub_808BEFC (0808BEFC): reset all scene state before entering a new scene.
 * The original's only other effect is r0 = 0, and r0 is a free clobber, so nothing is returned. */
static void reset_all_state_for_new_scene(u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    call_scene_resetAllStateForNewScene_8005D88_sub_808BEFC(r4, r6, r7, r9, r11, r12);
}

/* sub_808BEFC(r4, r6, r7, r9, r11, r12 passed through) -> - */
Next sub_808BEFC(void) {
    reset_all_state_for_new_scene(R4, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── cutscene_runCrowPeckEffectFrame_808C378 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_ReadOWPlayerObjectCoords_result_sub_808C378;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_808C378 call_ReadOWPlayerObjectCoords_sub_808C378(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_808C378){ R0, R1, R2 };
}

typedef struct { u32 r0, r7; } call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){ R0, R7 };
}

typedef struct { u32 r3; } call_SpawnOverworldMapObject_result_sub_808C378;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_sub_808C378 call_SpawnOverworldMapObject_sub_808C378(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_sub_808C378){ R3 };
}

void tick_crows(void);
/* generated wrapper: t3_tickCrows calls its typed function tick_crows directly (C values, no guest registers) */
static inline void call_t3_tickCrows(void) {
    tick_crows();
}

typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result call_camera_initShakeEffect_80302a8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result){ R2 };
}

/* Work area inside the controlling object (at r5 + 0x70). */
#define EFFECT_WORK            0x70
#define oEffectWork_TimeLeft   0x00  /* frames remaining; callers test it for zero/sign */
#define oEffectWork_SpawnTimer 0x04  /* frames until the next spawn */
#define oEffectWork_CrowDelay  0x08  /* frames before the crows start ticking */
#define oEffectWork_LastSector 0x0C  /* sector (0-7) of the previous random roll */
#define oEffect_Initialized    0x04

#define EFFECT_DURATION        0x3C
#define EFFECT_CROW_DELAY      0xC
#define SPAWNED_OBJECT_TYPE    0x17
#define SPAWNED_OBJECT_PARAM   0x00200800
#define SPAWN_Z_OFFSET         0x00100000

/* Spawn one map object above the player. Its low parameter byte is random, but
 * never falls in the same 32-wide sector as the previous one. */
static void spawn_effect_object(Rec_spawn_effect_object_work *work) {
    call_ReadOWPlayerObjectCoords_result_sub_808C378 player = call_ReadOWPlayerObjectCoords_sub_808C378();
    u32 roll;
    u32 sector;

    do {
        roll = call_GetRNG().r0 & 0xFF;
        sector = roll >> 5;
    } while (sector == work->unk_0C);
    work->unk_0C = sector;

    call_SpawnOverworldMapObject_sub_808C378(SPAWNED_OBJECT_TYPE, player.r0, player.r1,
                                 player.r2 + SPAWN_Z_OFFSET,
                                 SPAWNED_OBJECT_PARAM + roll);
}

/* Run one frame of the effect: spawn objects, tick the crows and shake the camera.
 * Returns the remaining time. */
static u32 update_effect(Rec_update_effect_object *object) {
    u32 work = (uintptr_t)object + EFFECT_WORK;

    if (object->unk_04 == 0) {
        object->unk_04 = 1;
        ST32(work + oEffectWork_SpawnTimer, 0);
        ST32(work + oEffectWork_LastSector, 0xFFFFFFFF);
        ST32(work + oEffectWork_TimeLeft, EFFECT_DURATION);
        ST32(work + oEffectWork_CrowDelay, EFFECT_CROW_DELAY);
    }

    s32 spawn_timer = LD32(work + oEffectWork_SpawnTimer);
    ST32(work + oEffectWork_SpawnTimer, spawn_timer - 1);
    if (spawn_timer <= 1) {
        ST32(work + oEffectWork_SpawnTimer, 1);
        spawn_effect_object(G(Rec_spawn_effect_object_work, work));
    }

    ST32(work + oEffectWork_TimeLeft, LD32(work + oEffectWork_TimeLeft) - 1);

    s32 crow_delay = LD32(work + oEffectWork_CrowDelay);
    if (crow_delay >= 1)
        ST32(work + oEffectWork_CrowDelay, crow_delay - 1);
    else
        call_t3_tickCrows();

    call_camera_initShakeEffect_80302a8(0, 1);

    return LD32(work + oEffectWork_TimeLeft);
}

/* cutscene_runCrowPeckEffectFrame_808C378(r5 = effect object) -> nz = remaining time */
Next cutscene_runCrowPeckEffectFrame_808C378(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    u32 time_left = update_effect(G(Rec_update_effect_object, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    SET_FLAGS_NZ(time_left);
    RETURN_TO_CALLER();
}

/* ── ow_teleportPlayerToMapEntrySpot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void move_overworld_player(u32 new_x, u32 new_y, u32 new_z);
/* generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 calls its typed function move_overworld_player directly (C values, no guest registers) */
static inline void call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(u32 new_x, u32 new_y, u32 new_z) {
    move_overworld_player(new_x, new_y, new_z);
}

u32 set_ow_player_facing_direction(u8 facing);
/* generated wrapper: SetOWPlayerFacingDirection calls its typed function set_ow_player_facing_direction directly (C values, no guest registers) */
static inline void call_SetOWPlayerFacingDirection(u32 facing) {
    set_ow_player_facing_direction((u8)facing);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_ow_teleportPlayerToMapEntrySpot(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

/* ow_teleportPlayerToMapEntrySpot: picks the map-entry spot for the current map group
 * from a 16-byte-per-entry table (x, y, facing, animation as halfwords) and places the
 * overworld player there. Map group 0x85 always uses entry 3; other groups read their
 * entry index from GameState+5. */
static void teleport_player_to_map_entry_spot(void) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    u32 entryIndex;

    if (mapGroup == 0x85)
        entryIndex = 3;
    else
        entryIndex = gameState->MapNumber;

    /* Each table entry is 16 bytes: +0 x, +2 y, +4 facing, +6 animation (halfwords). */
    Rec_byte_808C684 *entry = G(Rec_byte_808C684, A_byte_808C684 + (entryIndex << 4));

    /* x and y are stored in the upper halfword of the 32-bit coordinates. */
    u32 x = (u32)entry->unk_00 << 16;
    u32 y = (u32)entry->unk_02 << 16;
    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(x, y, 0);

    call_SetOWPlayerFacingDirection(entry->unk_04);
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_ow_teleportPlayerToMapEntrySpot(entry->unk_06);
}

/* ow_teleportPlayerToMapEntrySpot: no outputs; the original's final r0 = 0 is not a result. */
Next ow_teleportPlayerToMapEntrySpot(void) {
    teleport_player_to_map_entry_spot();
    RETURN_TO_CALLER();
}

/* ── pet_awardOverflowHPStatOnce ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_pet_awardOverflowHPStatOnce;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_pet_awardOverflowHPStatOnce call_TestEventFlagFromImmediate_pet_awardOverflowHPStatOnce(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_pet_awardOverflowHPStatOnce){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_pet_awardOverflowHPStatOnce;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_pet_awardOverflowHPStatOnce call_PlaySoundEffect_pet_awardOverflowHPStatOnce(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_pet_awardOverflowHPStatOnce){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_GetMaxAndCurHPForCurPETNavi_80010D4_result;
/* register form: generated wrapper: GetMaxAndCurHPForCurPETNavi_80010D4 has no typed C interface yet */
static inline call_GetMaxAndCurHPForCurPETNavi_80010D4_result call_GetMaxAndCurHPForCurPETNavi_80010D4(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetMaxAndCurHPForCurPETNavi_80010D4);
    return (call_GetMaxAndCurHPForCurPETNavi_80010D4_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_pet_clampNaviStatToCap_80010EC_result;
/* register form: generated wrapper: pet_clampNaviStatToCap_80010EC has no typed C interface yet */
static inline call_pet_clampNaviStatToCap_80010EC_result call_pet_clampNaviStatToCap_80010EC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(pet_clampNaviStatToCap_80010EC);
    return (call_pet_clampNaviStatToCap_80010EC_result){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result_pet_awardOverflowHPStatOnce;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_pet_awardOverflowHPStatOnce call_SetEventFlagFromImmediate_pet_awardOverflowHPStatOnce(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_pet_awardOverflowHPStatOnce){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* EVENT_9D5, split into the two halves the event flag functions take */
#define OVERFLOW_HP_AWARD_FLAG_HI 0x09
#define OVERFLOW_HP_AWARD_FLAG_LO 0xD5
#define OVERFLOW_HP_AWARD_SOUND   0x6B

/* Once per save (guarded by EVENT_9D5): turn the current PET Navi's HP above
 * the threshold into a stat bonus (at least 1). Always returns 0.
 * r2 is only handed through to PlaySoundEffect. */
static u32 award_overflow_hp_stat_once(u32 r2) {
    /* Z clear means the flag is already set: the award was given before. */
    if (call_TestEventFlagFromImmediate_pet_awardOverflowHPStatOnce(OVERFLOW_HP_AWARD_FLAG_HI, OVERFLOW_HP_AWARD_FLAG_LO).z) {
        call_PlaySoundEffect_pet_awardOverflowHPStatOnce(OVERFLOW_HP_AWARD_SOUND, r2);

        s32 naviHP = call_GetMaxAndCurHPForCurPETNavi_80010D4(0).r0;
        s32 threshold = (u32)unk_2000B40.unk_06 * 100;
        s32 bonus = 1;
        if (naviHP > threshold)
            bonus = naviHP - threshold;

        call_pet_clampNaviStatToCap_80010EC(0, bonus);
        call_SetEventFlagFromImmediate_pet_awardOverflowHPStatOnce(OVERFLOW_HP_AWARD_FLAG_HI, OVERFLOW_HP_AWARD_FLAG_LO);
    }
    return 0;
}

/* pet_awardOverflowHPStatOnce(r2) -> nz */
Next pet_awardOverflowHPStatOnce(void) {
    R0 = award_overflow_hp_stat_once(R2);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── camera_runScriptedMove ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline void call_camera_writeUnk03_14_80301b2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
}

typedef struct { u32 r2, r4, r5, r10; } call_submenu_loadSelectedEntryGfx_result;
/* register form: generated wrapper: submenu_loadSelectedEntryGfx has no typed C interface yet */
static inline call_submenu_loadSelectedEntryGfx_result call_submenu_loadSelectedEntryGfx(u32 r0) {
    R0 = r0;
    GUEST_CALL(submenu_loadSelectedEntryGfx);
    return (call_submenu_loadSelectedEntryGfx_result){ R2, R4, R5, R10 };
}

typedef struct { u32 r1, r3; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate_camera_runScriptedMove(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R1, R3 };
}

typedef struct { u32 r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_camera_runScriptedMove;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_camera_runScriptedMove call_PlaySoundEffect_camera_runScriptedMove(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_camera_runScriptedMove){ R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_GetCameraXYZ_result;
/* register form: generated wrapper: GetCameraXYZ has no typed C interface yet */
static inline call_GetCameraXYZ_result call_GetCameraXYZ(void) {
    GUEST_CALL(GetCameraXYZ);
    return (call_GetCameraXYZ_result){ R0, R1 };
}

typedef struct { u32 r0, r4, r7, r8, r9; } call_sub_80303FC_result;
/* register form: generated wrapper: sub_80303FC has no typed C interface yet */
static inline call_sub_80303FC_result call_sub_80303FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_80303FC);
    return (call_sub_80303FC_result){ R0, R4, R7, R8, R9 };
}

typedef struct { u32 r7; } call_sprite_queueIndexedOamEntry_result;
/* register form: generated wrapper: sprite_queueIndexedOamEntry has no typed C interface yet */
static inline call_sprite_queueIndexedOamEntry_result call_sprite_queueIndexedOamEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_queueIndexedOamEntry);
    return (call_sprite_queueIndexedOamEntry_result){ R7 };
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

typedef struct { u32 r2, r3; bool c, v; } call_sprite_runFrameAlternatingLists_result;
/* register form: generated wrapper: sprite_runFrameAlternatingLists has no typed C interface yet */
static inline call_sprite_runFrameAlternatingLists_result call_sprite_runFrameAlternatingLists(void) {
    GUEST_CALL(sprite_runFrameAlternatingLists);
    return (call_sprite_runFrameAlternatingLists_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define KEY_B 0x0002   /* keypad bit 1 (B): selects the second move table */
#define KEY_L 0x0200   /* keypad bit 9 (L): cancels the scripted move */

/* Index of the first entry in byte_808CA18 whose bits are all held in keys, or 8 if none. */
static u32 find_scripted_direction(u32 keys) {
    for (u32 i = 0; i < 8; i++) {
        u32 mask = byte_808CA18[i];
        if ((keys & mask) == mask)
            return i;
    }
    return 8;
}

/* One frame of the scripted camera move. Returns 0 if the L button cancelled it, else 1.
 * unk_r1 and unk_r2 are the caller's r1 and r2, passed through to the calls that use them. */
static u32 camera_scriptedMoveStep(u32 unk_r1, u32 unk_r2) {
    u32 state = A_unk_2000B40;            /* byte +1 holds the move phase */
    u32 phase = LD8(state + 1);
    u32 r2_value = unk_r2;                /* r2 as left by the last callee that set it */

    if (phase == 0) {
        /* First frame of the move: reset the camera setup and read the sub-menu gfx. */
        call_camera_writeUnk03_14_80301b2(0, unk_r1);
        r2_value = call_submenu_loadSelectedEntryGfx(1).r2;
        phase = phase + 1;
        ST8(state + 1, phase);
    }

    /* Keypad state is read through the toolkit's pointer at +4. */
    u32 keys = LD16(LD32(A_eToolkit + 4));

    if (keys & KEY_L) {
        /* Cancel: clear the move phase, clear EVENT_9D4 (passed as r0 = 9, r1 = 0xD4),
         * play the cancel sound and stop. */
        ST8(state + 1, 0);
        call_ClearEventFlagFromImmediate_camera_runScriptedMove(0x9, 0xD4);
        call_PlaySoundEffect_camera_runScriptedMove(0x83, r2_value);
        return 0;
    }

    call_GetCameraXYZ_result cam = call_GetCameraXYZ();
    u32 cam_x = cam.r0;
    u32 cam_y = cam.r1;

    /* Pick a scripted direction from the held keys. With no match the target is the
     * current camera position, and the raw key bits are passed on as the queue argument. */
    u32 dir = find_scripted_direction(keys);
    u32 target_x = cam_x;
    u32 target_y = cam_y;
    u32 queue_arg = keys;
    if (dir < 8) {
        u32 b_offset = (keys & KEY_B) ? 0x10 : 0;
        Rec_camera_scriptedMoveStep_entry *entry = G(Rec_camera_scriptedMoveStep_entry, A_byte_808CA24 + dir * 2 + b_offset);
        s32 dx = LDS8((u32)(uintptr_t)entry);
        s32 dy = LDS8((u32)(uintptr_t)entry + 1);
        target_x = cam_x + ((u32)dx << 16);
        target_y = cam_y + ((u32)dy << 16);
        queue_arg = dir;
    }

    /* register form: the 12-byte move record lives on the guest stack and its address is
     * passed to sub_80303FC, which reads or writes it. */
    SP -= 12;
    Rec_position_outside_map_pos *record = G(Rec_position_outside_map_pos, SP);
    ST32((u32)(uintptr_t)record, target_x);
    ST32((u32)(uintptr_t)record + 4, target_y);
    ST32((u32)(uintptr_t)record + 8, 0);

    u32 reached = call_sub_80303FC((u32)(uintptr_t)record).r0;
    if (reached != 0) {
        /* Target reached: queue the move's sprite and keep the camera where it is. */
        call_sprite_queueIndexedOamEntry(queue_arg);
        call_SetCameraXYZ(cam_x, cam_y, 0);
    } else {
        /* Still moving: put the camera at the target (the record may have been updated). */
        call_SetCameraXYZ(LD32((u32)(uintptr_t)record), LD32((u32)(uintptr_t)record + 4), LD32((u32)(uintptr_t)record + 8));
    }
    call_sprite_runFrameAlternatingLists();

    SP += 12;
    return 1;
}

/* camera_runScriptedMove: 0808C948-0808CA68 THUMB
 * r1 and r2 are passed through; the result is 0 if the move was cancelled, else 1. */
Next camera_runScriptedMove(void) {
    u32 saved_r8 = R8;                    /* the original pushes r8 on entry and pops it back on exit */
    R0 = camera_scriptedMoveStep(R1, R2);
    R1 = saved_r8;
    R8 = saved_r8;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── init_beastSpScenario ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool c, v; } call_ZeroFillByWord_result_init_beastSpScenario;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_init_beastSpScenario call_ZeroFillByWord_init_beastSpScenario(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_init_beastSpScenario){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

void store_player_pos(Rec_store_player_pos_playerObj *playerObj);
/* generated wrapper: ow_storePlayerPosDup calls its typed function store_player_pos directly (C values, no guest registers) */
static inline void call_ow_storePlayerPosDup(Rec_store_player_pos_playerObj *playerObj) {
    store_player_pos(playerObj);
}

typedef struct { u32 r1; bool c, v; } call_ClearEventFlagFromImmediate_result_init_beastSpScenario;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_init_beastSpScenario call_ClearEventFlagFromImmediate_init_beastSpScenario(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_init_beastSpScenario){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: gameState_setUnk09_8001172 has no typed C interface yet */
static inline void call_gameState_setUnk09_8001172(u32 r0) {
    R0 = r0;
    GUEST_CALL(gameState_setUnk09_8001172);
}

typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result_init_beastSpScenario;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_init_beastSpScenario call_TestEventFlagFromImmediate_init_beastSpScenario(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_init_beastSpScenario){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void sync_ai_mode_flags(void);
/* generated wrapper: ai_syncModeEventFlag_808CF50 calls its typed function sync_ai_mode_flags directly (C values, no guest registers) */
static inline void call_sub_808CF50(void) {
    sync_ai_mode_flags();
}

typedef struct { u32 r4, r7; } call_init_queueBeastSpGfx_result;
/* register form: generated wrapper: init_queueBeastSpGfx has no typed C interface yet */
static inline call_init_queueBeastSpGfx_result call_init_queueBeastSpGfx(void) {
    GUEST_CALL(init_queueBeastSpGfx);
    return (call_init_queueBeastSpGfx_result){ R4, R7 };
}

typedef struct { u32 r2, r4, r7; } call_sub_808CBA0_result;
/* register form: generated wrapper: spawnOverworldMapObjects_808CBA0 has no typed C interface yet */
static inline call_sub_808CBA0_result call_sub_808CBA0(void) {
    GUEST_CALL(spawnOverworldMapObjects_808CBA0);
    return (call_sub_808CBA0_result){ R2, R4, R7 };
}

u32 test_map_group_event_flag(void);
/* generated wrapper: ai_testMapGroupEventFlag calls its typed function test_map_group_event_flag directly (C values, no guest registers) */
static inline u32 call_ai_testMapGroupEventFlag(void) {
    return test_map_group_event_flag();
}

void apply_beast_sp_scenario_event_flags(void);
/* generated wrapper: init_applyBeastSpScenarioEventFlags calls its typed function apply_beast_sp_scenario_event_flags directly (C values, no guest registers) */
static inline void call_init_applyBeastSpScenarioEventFlags(void) {
    apply_beast_sp_scenario_event_flags();
}

typedef struct { u32 r2, r7; } call_init_clearBeastSpEventFlagTable_result;
/* register form: generated wrapper: init_clearBeastSpEventFlagTable has no typed C interface yet */
static inline call_init_clearBeastSpEventFlagTable_result call_init_clearBeastSpEventFlagTable(void) {
    GUEST_CALL(init_clearBeastSpEventFlagTable);
    return (call_init_clearBeastSpEventFlagTable_result){ R2, R7 };
}

typedef struct { u32 r3, r4, r6, r7, r10; bool c, v; } call_sound_8000672_result_init_beastSpScenario;
/* register form: generated wrapper: sound_dispatchSmashHandler_8000672 has no typed C interface yet */
static inline call_sound_8000672_result_init_beastSpScenario call_sound_8000672_init_beastSpScenario(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sound_dispatchSmashHandler_8000672);
    return (call_sound_8000672_result_init_beastSpScenario){ R3, R4, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event flag identifiers used during beast-sp scenario initialization. */
#define EVT_GROUP      9
#define EVT_FLAG_9D8   0xD8
#define EVT_FLAG_9D9   0xD9
#define EVT_FLAG_9D3   0xD3

/* Initialize the beast-sp scenario: zero the per-encounter buffer, clear
 * flags, queue graphics, and play the start sound.
 * saved_r5 is the caller's original r5, preserved through the sequence
 * (the wrapper for ow_storePlayerPosDup overwrites R5 with the buffer
 * pointer; the original restores r5 from the stack). */
static u32 init_beastSpScenario_impl(u32 saved_r5) {
    /* Load the scenario buffer pointer and clear 0x98 bytes of state. */
    u32 scenario_buf = dword_808CA44;
    call_ZeroFillByWord_init_beastSpScenario(scenario_buf, 0x98);

    /* Mark byte 3 as initialized (sentinel value 0x20). */
    ST8(scenario_buf + 3, 0x20);

    /* Snapshot the player position into the duplicate slot. */
    call_ow_storePlayerPosDup(G(Rec_store_player_pos_playerObj, scenario_buf));

    /* Clear the two beast-sp encounter-start flags. */
    call_ClearEventFlagFromImmediate_init_beastSpScenario(EVT_GROUP, EVT_FLAG_9D8);
    call_ClearEventFlagFromImmediate_init_beastSpScenario(EVT_GROUP, EVT_FLAG_9D9);

    /* Reset game-state sub-mode to 0. */
    call_gameState_setUnk09_8001172(0);

    /* If flag 9D3 is still set (Z flag set → flag absent → not yet handled),
     * run the extra scenario sub-initialization. */
    if (call_TestEventFlagFromImmediate_init_beastSpScenario(EVT_GROUP, EVT_FLAG_9D3).z)
        call_sub_808CF50();

    /* Unconditionally clear flag 9D3 after the conditional init. */
    call_ClearEventFlagFromImmediate_init_beastSpScenario(EVT_GROUP, EVT_FLAG_9D3);

    /* Queue beast-sp graphics and run core scenario setup. */
    call_init_queueBeastSpGfx();
    call_sub_808CBA0();

    /* Apply scenario event flags only when the map-group test indicates
     * a new encounter (result != 1). */
    if (call_ai_testMapGroupEventFlag() != 1)
        call_init_applyBeastSpScenarioEventFlags();

    /* Clear the event-flag table; its r2 feeds the sound call. */
    call_init_clearBeastSpEventFlagTable_result table = call_init_clearBeastSpEventFlagTable();

    /* Play the scenario-start sound effect (SFX 0x1F, volume 0x100). */
    call_sound_8000672_init_beastSpScenario(0x1F, 0x100, table.r2);

    /* Return original r5: ow_storePlayerPosDup's wrapper left scenario_buf
     * in R5; the original restores it from the saved register on pop. */
    return saved_r5;
}

/* init_beastSpScenario (0x0808CA68): r10 lr in; r2 r3 r5 r7 r10 out. */
Next init_beastSpScenario(void) {
    R5 = init_beastSpScenario_impl(R5);
    /* The asm ends `mov r0, #0` (movs: r0 = 0, Z set): its caller
     * CutsceneCmd_call_native_with_return_value branches on that Z (bne .halt),
     * so without it the script stopped here instead of advancing. */
    R0 = 0;
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ow_storyTriggerSpawnJackoutLockScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 spare_a, spare_b; } call_init_queueBeastSpGfx_result_ow_storyTriggerSpawnJackoutLockScene;
/* register form: generated wrapper: init_queueBeastSpGfx has no typed C interface yet */
static inline call_init_queueBeastSpGfx_result_ow_storyTriggerSpawnJackoutLockScene call_init_queueBeastSpGfx_ow_storyTriggerSpawnJackoutLockScene(void) {
    GUEST_CALL(init_queueBeastSpGfx);
    return (call_init_queueBeastSpGfx_result_ow_storyTriggerSpawnJackoutLockScene){ R4, R7 };
}

typedef struct { bool v; } call_SetEventFlagFromImmediate_result_ow_storyTriggerSpawnJackoutLockScene;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_ow_storyTriggerSpawnJackoutLockScene call_SetEventFlagFromImmediate_ow_storyTriggerSpawnJackoutLockScene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_ow_storyTriggerSpawnJackoutLockScene){ OVERFLOW_FLAG() };
}

typedef struct { u32 spare_a, objects, spare_b; } call_spawnOverworldMapObjects_808CBA0_result;
/* register form: generated wrapper: spawnOverworldMapObjects_808CBA0 has no typed C interface yet */
static inline call_spawnOverworldMapObjects_808CBA0_result call_spawnOverworldMapObjects_808CBA0(void) {
    GUEST_CALL(spawnOverworldMapObjects_808CBA0);
    return (call_spawnOverworldMapObjects_808CBA0_result){ R2, R4, R7 };
}

typedef struct { u32 spare_a, spare_b; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_ow_storyTriggerSpawnJackoutLockScene;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_ow_storyTriggerSpawnJackoutLockScene call_TestEventFlagFromImmediate_ow_storyTriggerSpawnJackoutLockScene(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_ow_storyTriggerSpawnJackoutLockScene){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 spare_a, spare_b, spare_c, spare_d, spare_e; } call_overworld_leaveArea_808CBD8_result;
/* register form: generated wrapper: overworld_leaveArea_808CBD8 has no typed C interface yet */
static inline call_overworld_leaveArea_808CBD8_result call_overworld_leaveArea_808CBD8(u32 r4) {
    R4 = r4;
    GUEST_CALL(overworld_leaveArea_808CBD8);
    return (call_overworld_leaveArea_808CBD8_result){ R2, R4, R5, R7, R10 };
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00_ow_storyTriggerSpawnJackoutLockScene(void) {
    set_event_flag_e17_b0_f7();
}

typedef struct { u32 spare; } call_gameState_setUnk09_8001172_result_ow_storyTriggerSpawnJackoutLockScene;
/* register form: generated wrapper: gameState_setUnk09_8001172 has no typed C interface yet */
static inline call_gameState_setUnk09_8001172_result_ow_storyTriggerSpawnJackoutLockScene call_gameState_setUnk09_8001172_ow_storyTriggerSpawnJackoutLockScene(u32 r0) {
    R0 = r0;
    GUEST_CALL(gameState_setUnk09_8001172);
    return (call_gameState_setUnk09_8001172_result_ow_storyTriggerSpawnJackoutLockScene){ R3 };
}

/* Event flags are passed to the *FromImmediate routines split into high byte (r0)
 * and low byte (r1), as the movflag macro does. */
#define EVENT_FLAG_HI(flag) ((u32)(flag) >> 8)
#define EVENT_FLAG_LO(flag) ((u32)(flag) & 0xFF)

#define EVENT_9D6 0x9D6   /* jack-out lock scene spawned */
#define EVENT_9D7 0x9D7   /* jack-out lock scene: area left */
#define EVENT_9D8 0x9D8   /* condition for leaving the area right away */

#define GAME_STATE_UNK09_JACKOUT_LOCK 3   /* GameState Unk_09 value: jack-out locked */

/* Story trigger: queue the beast special graphics, mark the jack-out lock scene
 * as spawned and spawn its overworld map objects. If event 0x9D8 is already set,
 * also mark 0x9D7, leave the area, set the BBS request flag and set game state
 * field 09 to the jack-out lock value. */
static void spawn_jackout_lock_scene(void) {
    call_init_queueBeastSpGfx_ow_storyTriggerSpawnJackoutLockScene();
    call_SetEventFlagFromImmediate_ow_storyTriggerSpawnJackoutLockScene(EVENT_FLAG_HI(EVENT_9D6), EVENT_FLAG_LO(EVENT_9D6));
    u32 spawned_objects = call_spawnOverworldMapObjects_808CBA0().objects;

    /* Z is set when event 0x9D8 is clear: stop here */
    if (call_TestEventFlagFromImmediate_ow_storyTriggerSpawnJackoutLockScene(EVENT_FLAG_HI(EVENT_9D8), EVENT_FLAG_LO(EVENT_9D8)).z)
        return;

    call_SetEventFlagFromImmediate_ow_storyTriggerSpawnJackoutLockScene(EVENT_FLAG_HI(EVENT_9D7), EVENT_FLAG_LO(EVENT_9D7));
    call_overworld_leaveArea_808CBD8(spawned_objects);
    call_reqBBS_setFlag_e17b0f7_8140A00_ow_storyTriggerSpawnJackoutLockScene();
    call_gameState_setUnk09_8001172_ow_storyTriggerSpawnJackoutLockScene(GAME_STATE_UNK09_JACKOUT_LOCK);
}

/* Adapter: runs the story trigger. The registers left by its callees are kept as the original leaves them. */
Next ow_storyTriggerSpawnJackoutLockScene(void) {
    spawn_jackout_lock_scene();
    RETURN_TO_CALLER();
}

/* ── pet_tryStartRandomEncounterStep_808CB0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_pet_tryStartRandomEncounterStep_808CB0C;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_pet_tryStartRandomEncounterStep_808CB0C call_TestEventFlagFromImmediate_pet_tryStartRandomEncounterStep_808CB0C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_pet_tryStartRandomEncounterStep_808CB0C){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r5, r9, r12; } call_sub_808D11C_result;
/* register form: generated wrapper: ow_clearFlaggedMapTiles_808D11C has no typed C interface yet */
static inline call_sub_808D11C_result call_sub_808D11C(void) {
    GUEST_CALL(ow_clearFlaggedMapTiles_808D11C);
    return (call_sub_808D11C_result){ R2, R5, R9, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7; Toolkit *r10; bool c, v; } call_sound_8000672_result_pet_tryStartRandomEncounterStep_808CB0C;
/* register form: generated wrapper: sound_dispatchSmashHandler_8000672 has no typed C interface yet */
static inline call_sound_8000672_result_pet_tryStartRandomEncounterStep_808CB0C call_sound_8000672_pet_tryStartRandomEncounterStep_808CB0C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sound_dispatchSmashHandler_8000672);
    return (call_sound_8000672_result_pet_tryStartRandomEncounterStep_808CB0C){ R3, R4, R5, R6, R7, G(Toolkit, R10), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_TestPETMenuDataFlag_result;
/* register form: generated wrapper: TestPETMenuDataFlag has no typed C interface yet */
static inline call_TestPETMenuDataFlag_result call_TestPETMenuDataFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestPETMenuDataFlag);
    return (call_TestPETMenuDataFlag_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; } call_ReadOWPlayerObjectCoords_result;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result){ R0, R1, R2, R3 };
}

void set_facing_adjusted_coords(Rec_set_facing_adjusted_coords_obj *obj);
/* generated wrapper: field_calcFacingTargetTile_808CCAC calls its typed function set_facing_adjusted_coords directly (C values, no guest registers) */
static inline Rec_set_facing_adjusted_coords_obj *call_sub_808CCAC(Rec_set_facing_adjusted_coords_obj *obj) {
    set_facing_adjusted_coords(obj);
    return obj;
}

typedef struct { u32 r2, r5, r9; Toolkit *r10; u32 r11, r12; bool z, n; } call_reqBBS_pollTouchTrigger_808CD04_result;
/* register form: generated wrapper: reqBBS_pollTouchTrigger_808CD04 has no typed C interface yet */
static inline call_reqBBS_pollTouchTrigger_808CD04_result call_reqBBS_pollTouchTrigger_808CD04(void) {
    GUEST_CALL(reqBBS_pollTouchTrigger_808CD04);
    return (call_reqBBS_pollTouchTrigger_808CD04_result){ R2, R5, R9, G(Toolkit, R10), R11, R12, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r5; Toolkit *r10; } call_pet_randomEncounterRewardStep_808CD24_result;
/* register form: generated wrapper: pet_randomEncounterRewardStep_808CD24 has no typed C interface yet */
static inline call_pet_randomEncounterRewardStep_808CD24_result call_pet_randomEncounterRewardStep_808CD24(u32 r2) {
    R2 = r2;
    GUEST_CALL(pet_randomEncounterRewardStep_808CD24);
    return (call_pet_randomEncounterRewardStep_808CD24_result){ R2, R5, G(Toolkit, R10) };
}

typedef struct { bool c, v; } call_ClearEventFlagFromImmediate_result_pet_tryStartRandomEncounterStep_808CB0C;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_pet_tryStartRandomEncounterStep_808CB0C call_ClearEventFlagFromImmediate_pet_tryStartRandomEncounterStep_808CB0C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_pet_tryStartRandomEncounterStep_808CB0C){ CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r5; Toolkit *r10; } call_jackIn_attemptJackInCheck_808CFB8_result;
/* register form: generated wrapper: jackIn_attemptJackInCheck_808CFB8 has no typed C interface yet */
static inline call_jackIn_attemptJackInCheck_808CFB8_result call_jackIn_attemptJackInCheck_808CFB8(void) {
    GUEST_CALL(jackIn_attemptJackInCheck_808CFB8);
    return (call_jackIn_attemptJackInCheck_808CFB8_result){ R0, R2, R5, G(Toolkit, R10) };
}

typedef struct { u32 r2, r5, r9, r12; } call_sub_808D108_result;
/* register form: generated wrapper: ow_setupMapTiles_808D108 has no typed C interface yet */
static inline call_sub_808D108_result call_sub_808D108(void) {
    GUEST_CALL(ow_setupMapTiles_808D108);
    return (call_sub_808D108_result){ R2, R5, R9, R12 };
}

typedef struct { u32 r0, r1, r2, r3; Toolkit *r10; } call_battle_pickBattleStateInitPtr_808CC34_result;
/* register form: generated wrapper: battle_pickBattleStateInitPtr_808CC34 has no typed C interface yet */
static inline call_battle_pickBattleStateInitPtr_808CC34_result call_battle_pickBattleStateInitPtr_808CC34(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_pickBattleStateInitPtr_808CC34);
    return (call_battle_pickBattleStateInitPtr_808CC34_result){ R0, R1, R2, R3, G(Toolkit, R10) };
}

typedef struct { u32 r1, r2, r3; bool z, n; } call_StartCutscene_result_pet_tryStartRandomEncounterStep_808CB0C;
/* register form: generated wrapper: StartCutscene has no typed C interface yet */
static inline call_StartCutscene_result_pet_tryStartRandomEncounterStep_808CB0C call_StartCutscene_pet_tryStartRandomEncounterStep_808CB0C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(StartCutscene);
    return (call_StartCutscene_result_pet_tryStartRandomEncounterStep_808CB0C){ R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* pet_tryStartRandomEncounterStep_808CB0C: 0808CB0C-0808CBA0 THUMB */

/* Offsets into the encounter-step data block (base loaded from 0x808CA44) */
#define ENC_ACTIVE_OFFSET  0xC  /* u8: non-zero while an encounter is in progress */
#define ENC_STEPS_OFFSET   0x3  /* u8: countdown before re-rolling the encounter */
#define ENC_SAVED_X        0x1A /* u16: player X snapshotted at first activation */
#define ENC_SAVED_Y        0x1C /* u16: player Y snapshotted at first activation */
#define ENC_STEP_RESET     0x20 /* step-counter value written on (re-)activation */

/* Map group where random encounters are suppressed */

/* Sound IDs played when an encounter attempt fires */
#define SOUND_ENCOUNTER_ATTEMPT     0x1F
#define SOUND_ENCOUNTER_ATTEMPT_SUB 0x13B

/* PET-menu data flag index that blocks encounters */
#define PET_MENU_FLAG_INDEX 1

/* Battle-init sentinel meaning "no battle to start" */
#define BATTLE_INIT_NONE 0

/* jackIn check success code */
#define JACKIN_SUCCESS 1

typedef struct { u32 r2, r3, r10, r11; } EncounterStepResult;

/* Drives the overworld random-encounter step machine for the PET area.
 * Returns the registers (r2, r3, r10, r11) that the original leaves for callers.
 * r5/r9/r12 are preserved by the original's push/pop, so they are not returned. */
static EncounterStepResult pet_tryStartRandomEncounterStep(Toolkit *r10, u32 r11) {
    /* Local data-pointer slot (caller's r5 is restored by pop; this is the working copy) */
    u32 dataPtr = dword_808CA44;
    /* The original does `ldr r5, [dword_808CA44]` and keeps it in r5 for the whole routine;
     * callees that take r5 implicitly (jackIn_attemptJackInCheck, battle_pickBattleStateInitPtr,
     * which tests [r5+4] == 2) must see it, not the caller's r5. */
    R5 = dataPtr;

    u32 r2 = 0, r3 = 0;

    /* ---- Event gate: both EVENT_9D6 and EVENT_9D8 must be set ---- */
    {
        call_TestEventFlagFromImmediate_result_pet_tryStartRandomEncounterStep_808CB0C f1 =
            call_TestEventFlagFromImmediate_pet_tryStartRandomEncounterStep_808CB0C(9, 0xD6);
        r3 = f1.r3;

        if (!f1.z) {
            /* EVENT_9D6 set: initialise sub-state */
            call_sub_808D11C_result init = call_sub_808D11C();
            r2 = init.r2;
            dataPtr = init.r5;

            call_TestEventFlagFromImmediate_result_pet_tryStartRandomEncounterStep_808CB0C f2 =
                call_TestEventFlagFromImmediate_pet_tryStartRandomEncounterStep_808CB0C(9, 0xD8);
            r3 = f2.r3;
            if (f2.z) {
                /* EVENT_9D8 not set — abort */
                return (EncounterStepResult){r2, r3, (u32)(uintptr_t)r10, r11};
            }

            /* Skip encounter on the dedicated no-encounter map */
            GameState *gameStatePtr = G(Toolkit, r10)->GameStatePtr;
            u8 mapGroup = gameStatePtr->MapGroup;
            if (mapGroup != MAP_GROUP_OVERWORLD) {
                call_sound_8000672_result_pet_tryStartRandomEncounterStep_808CB0C snd =
                    call_sound_8000672_pet_tryStartRandomEncounterStep_808CB0C(SOUND_ENCOUNTER_ATTEMPT,
                                       SOUND_ENCOUNTER_ATTEMPT_SUB, r2);
                r3 = snd.r3;
                dataPtr = snd.r5;
                r10 = snd.r10;
            }
        }
    }

    /* ---- PET-menu guard: if the menu flag is set, no encounter ---- */
    {
        call_TestPETMenuDataFlag_result pet = call_TestPETMenuDataFlag(PET_MENU_FLAG_INDEX);
        r2 = pet.r2;
        if (!pet.z) {
            return (EncounterStepResult){r2, r3, (u32)(uintptr_t)r10, r11};
        }
    }

    /* ---- First activation: snapshot player position ---- */
    if (LD8(dataPtr + ENC_ACTIVE_OFFSET) == 0) {
        call_ReadOWPlayerObjectCoords_result coords = call_ReadOWPlayerObjectCoords();
        u32 playerX = coords.r0 >> 16;
        u32 playerY = coords.r1 >> 16;
        ST16(dataPtr + ENC_SAVED_X, playerX);
        ST16(dataPtr + ENC_SAVED_Y, playerY);
        ST8(dataPtr + ENC_STEPS_OFFSET, ENC_STEP_RESET);
        r2 = coords.r2;
        r3 = coords.r3;
    }

    /* ---- Step-counter tick: when it reaches zero, re-roll the encounter ---- */
    {
        u8 steps = LD8(dataPtr + ENC_STEPS_OFFSET);
        steps--;
        ST8(dataPtr + ENC_STEPS_OFFSET, steps);

        if (steps == 0) {
            Rec_set_facing_adjusted_coords_obj *reset = call_sub_808CCAC(G(Rec_set_facing_adjusted_coords_obj, dataPtr));
            dataPtr = (u32)(uintptr_t)reset;
            ST8(dataPtr + ENC_STEPS_OFFSET, ENC_STEP_RESET);
        }
    }

    /* ---- Touch trigger / jack-in branch ---- */
    {
        call_reqBBS_pollTouchTrigger_808CD04_result touch =
            call_reqBBS_pollTouchTrigger_808CD04();
        r2 = touch.r2;
        dataPtr = touch.r5;
        r10 = touch.r10;
        r11 = touch.r11;

        if (!touch.z) {
            /* Touch confirmed → reward / encounter step */
            call_pet_randomEncounterRewardStep_808CD24_result reward =
                call_pet_randomEncounterRewardStep_808CD24(r2);
            r2 = reward.r2;
            dataPtr = reward.r5;
            r10 = reward.r10;
        } else {
            /* No touch → try the jack-in shortcut */
            call_ClearEventFlagFromImmediate_pet_tryStartRandomEncounterStep_808CB0C(0xB, 0xF1);

            call_jackIn_attemptJackInCheck_808CFB8_result jack =
                call_jackIn_attemptJackInCheck_808CFB8();
            r2 = jack.r2;
            dataPtr = jack.r5;
            r10 = jack.r10;

            if (jack.r0 == JACKIN_SUCCESS) {
                call_sub_808D108_result d108 = call_sub_808D108();
                r2 = d108.r2;
                dataPtr = d108.r5;
            }
        }
    }

    /* ---- Battle initialization ---- */
    {
        call_battle_pickBattleStateInitPtr_808CC34_result battle =
            call_battle_pickBattleStateInitPtr_808CC34(dataPtr);
        r2 = battle.r2;
        r3 = battle.r3;
        r10 = battle.r10;

        if (battle.r0 != BATTLE_INIT_NONE) {
            call_StartCutscene_result_pet_tryStartRandomEncounterStep_808CB0C cut =
                call_StartCutscene_pet_tryStartRandomEncounterStep_808CB0C(battle.r0, battle.r1);
            r2 = cut.r2;
            r3 = cut.r3;
        }
    }

    return (EncounterStepResult){r2, r3, (u32)(uintptr_t)r10, r11};
}

Next pet_tryStartRandomEncounterStep_808CB0C(void) {
    /* push {r4-r7,lr} ... pop {r4-r7,pc}: r4-r7 reach the caller as they arrived */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    EncounterStepResult out = pet_tryStartRandomEncounterStep(G(Toolkit, R10), R11);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    R2 = out.r2;
    R3 = out.r3;
    R10 = out.r10;
    R11 = out.r11;
    RETURN_TO_CALLER();
}

/* ── spawnOverworldMapObjects_808CBA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftoverFirst, leftoverSecond, leftoverThird; } call_SpawnOverworldMapObject_result_sub_808CBA0;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result_sub_808CBA0 call_SpawnOverworldMapObject_sub_808CBA0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result_sub_808CBA0){ R2, R3, R6 };
}

/* spawnOverworldMapObjects_808CBA0: spawn the initial batch of overworld map objects.
 *
 * The number of objects depends on where the player is:
 *   - map group 0x85: 12 objects
 *   - any other map with a nonzero MapNumber: 9 objects
 *   - otherwise: 7 objects
 * Each one is spawned as SpawnOverworldMapObject(0x10, 0, 0, 0, index) for
 * index = 0 .. count-1. */
static void spawn_overworld_map_objects(void) {
    GameState *gameState = eToolkit.GameStatePtr;

    u32 count;
    if (gameState->MapGroup == MAP_GROUP_OVERWORLD) {
        count = 12;
    } else if (gameState->MapNumber != 0) {
        count = 9;
    } else {
        count = 7;
    }

    for (u32 index = 0; index < count; index++) {
        call_SpawnOverworldMapObject_sub_808CBA0(0x10, 0, 0, 0, index);
    }
}

/* spawnOverworldMapObjects_808CBA0() -> r2 (left by the last SpawnOverworldMapObject call).
 * The spawn calls overwrite r4-r6, which the original hands back unchanged (push/pop),
 * so they are saved and restored here. */
Next spawnOverworldMapObjects_808CBA0(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    spawn_overworld_map_objects();
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── overworld_leaveArea_808CBD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 pos_y, spawn_param, scratch; } call_SpawnOverworldMapObject_result;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result call_SpawnOverworldMapObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result){ R2, R4, R6 };
}

void set_event_flag_e17_b0_f7(void);
/* generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 calls its typed function set_event_flag_e17_b0_f7 directly (C values, no guest registers) */
static inline void call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    set_event_flag_e17_b0_f7();
}

typedef struct { u32 scratch; } call_gameState_setUnk09_8001172_result;
/* register form: generated wrapper: gameState_setUnk09_8001172 has no typed C interface yet */
static inline call_gameState_setUnk09_8001172_result call_gameState_setUnk09_8001172_sub_808CBD8(u32 r0) {
    R0 = r0;
    GUEST_CALL(gameState_setUnk09_8001172);
    return (call_gameState_setUnk09_8001172_result){ R3 };
}

typedef struct { u32 scratch, toolkit; bool carry, overflow; } call_sound_8000672_result;
/* register form: generated wrapper: sound_dispatchSmashHandler_8000672 has no typed C interface yet */
static inline call_sound_8000672_result call_sound_8000672(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sound_dispatchSmashHandler_8000672);
    return (call_sound_8000672_result){ R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* What the area departure uses, named by their role here. */
enum {
    DEPARTURE_MAP_OBJECT_ID = 0x11,        /* overworld map object spawned on leaving */
    DEPARTURE_GAME_STATE_UNK09 = 3,        /* game state mode while leaving */
    DEPARTURE_SOUND_TABLE_INDEX = 0x1F,    /* sound table entry to dispatch */
    DEPARTURE_SOUND_ARG = 0x13B            /* value handed to that entry */
};

/* Leaving an area: spawn the departure map object, set the BBS flag, switch
 * the game state mode, and play the departure sound unless the current map
 * group is the excluded one. Always returns 0. *last_r1 receives the value the
 * original leaves in r1: the map group, or the sound argument if it played. */
static u32 leave_area_event(u32 spawn_param, u32 *last_r1) {
    call_SpawnOverworldMapObject_result spawn =
        call_SpawnOverworldMapObject(DEPARTURE_MAP_OBJECT_ID, 0, 0, 0, spawn_param);

    call_reqBBS_setFlag_e17b0f7_8140A00();
    call_gameState_setUnk09_8001172_sub_808CBD8(DEPARTURE_GAME_STATE_UNK09);

    u32 map_group = eToolkit.GameStatePtr->MapGroup;
    *last_r1 = map_group;
    if (map_group != MAP_GROUP_OVERWORLD) {
        call_sound_8000672(DEPARTURE_SOUND_TABLE_INDEX, DEPARTURE_SOUND_ARG, spawn.pos_y);
        *last_r1 = DEPARTURE_SOUND_ARG;
    }

    return 0;
}

/* overworld_leaveArea_808CBD8(r4 = passed to SpawnOverworldMapObject, r10 = toolkit) -> r0=0, r1, nz.
 * Preserved: r4 r5 r6 r7 r10. Outputs from callees: r2 (Spawn), r3 (gameState/sound). */
Next overworld_leaveArea_808CBD8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    u32 last_r1;
    u32 r0val = leave_area_event(saved_r4, &last_r1);
    R1 = last_r1;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    SET_FLAGS_NZ(r0val);
    RETURN_TO_CALLER();
}

/* ── battle_checkPlayerActorStoryFlag_808CC10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result_battle_checkPlayerActorStoryFlag_808CC10;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_battle_checkPlayerActorStoryFlag_808CC10 call_TestEventFlagFromImmediate_battle_checkPlayerActorStoryFlag_808CC10(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_battle_checkPlayerActorStoryFlag_808CC10){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R3 };
}

/* EVENT_9D8, split the way TestEventFlagFromImmediate/SetEventFlagFromImmediate take it:
 * r0 = flag bank, r1 = flag index within the bank. */
#define EVENT_9D8_BANK  9
#define EVENT_9D8_INDEX 0xD8

/* Battle actor header field: the player actor's story/state byte lives at +4. */
#define ACTOR_STATE_BYTE 4

/* Check the player actor's story state: if it is in state 2 and story flag EVENT_9D8
 * is not yet set, set the flag and report that we just did.
 * r4/r5/r6 are only carried through unchanged (the original pops them back). */
typedef struct {
    u32 r4, r5, r6;   /* passed through untouched */
    bool flag_set;    /* true only on the turn where we set EVENT_9D8 */
} story_flag_check;

static story_flag_check check_player_actor_story_flag(u32 r4, Rec_battle_chatbox_setCursorTextFromEventFlag_textSource *r5, u32 r6)
{
    story_flag_check res = { r4, (uintptr_t)r5, r6, false };

    /* Only the actor in story state 2 triggers the flag. */
    if (r5->unk_04 != 2)
        return res;

    /* Already set? (TestEventFlagFromImmediate leaves Z clear when the flag is set.) */
    if (!call_TestEventFlagFromImmediate_battle_checkPlayerActorStoryFlag_808CC10(EVENT_9D8_BANK, EVENT_9D8_INDEX).z)
        return res;

    /* First time here: latch the flag and remember it. */
    call_SetEventFlagFromImmediate(EVENT_9D8_BANK, EVENT_9D8_INDEX);
    res.flag_set = true;
    return res;
}

/* battle_checkPlayerActorStoryFlag_808CC10(r5 = player actor, r10 = flag context) -> nz r3 r4 r5 r6 */
Next battle_checkPlayerActorStoryFlag_808CC10(void) {
    story_flag_check res = check_player_actor_story_flag(R4, G(Rec_battle_chatbox_setCursorTextFromEventFlag_textSource, R5), R6);
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    /* r3 is left behind by the TestEventFlagFromImmediate wrapper itself when it runs. */
    SET_FLAGS_NZ((u32)res.flag_set);
    RETURN_TO_CALLER();
}

/* ── battle_pickBattleStateInitPtr_808CC34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6; bool z, n; } call_battle_checkPlayerActorStoryFlag_808CC10_result;
/* register form: generated wrapper: battle_checkPlayerActorStoryFlag_808CC10 has no typed C interface yet */
static inline call_battle_checkPlayerActorStoryFlag_808CC10_result call_battle_checkPlayerActorStoryFlag_808CC10(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkPlayerActorStoryFlag_808CC10);
    return (call_battle_checkPlayerActorStoryFlag_808CC10_result){ R3, R4, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 battle_chatbox_setCursorTextFromEventFlag(Rec_battle_chatbox_setCursorTextFromEventFlag_textSource *textSource, Toolkit *toolkit);
/* generated wrapper: battle_chatbox_setCursorTextFromEventFlag_808CF8C calls its typed function battle_chatbox_setCursorTextFromEventFlag directly (C values, no guest registers) */
static inline bool call_battle_chatbox_setCursorTextFromEventFlag_808CF8C(Rec_battle_chatbox_setCursorTextFromEventFlag_textSource *textSource) {
    u32 result = battle_chatbox_setCursorTextFromEventFlag(textSource, &eToolkit);
    return result == 0;
}

u32 get_ai_mode_for_map_group(void);
/* generated wrapper: ai_getAIModeForMapGroup_808D084 calls its typed function get_ai_mode_for_map_group directly (C values, no guest registers) */
static inline u32 call_ai_getAIModeForMapGroup_808D084_battle_pickBattleStateInitPtr_808CC34(void) {
    return get_ai_mode_for_map_group();
}

typedef struct { u32 r1, r2, r3, r4, r6, r8; bool z, n; } call_battle_checkLockedEventTable_808CDC4_result;
/* register form: generated wrapper: battle_checkLockedEventTable_808CDC4 has no typed C interface yet */
static inline call_battle_checkLockedEventTable_808CDC4_result call_battle_checkLockedEventTable_808CDC4(void) {
    GUEST_CALL(battle_checkLockedEventTable_808CDC4);
    return (call_battle_checkLockedEventTable_808CDC4_result){ R1, R2, R3, R4, R6, R8, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    u32 init_ptr;   /* chosen battle state init table */
    u32 ai_mode;    /* extra value passed back in r1 */
} BattleStateInitPick;

/* Choose the battle state init table for the current story progress.
 * Checks, in order: event flag 0x9D4, player actor story flag, chatbox cursor
 * text flag (also fetches the AI mode of the map group), then the locked
 * event table (returns its r1 as the mode). If none apply, returns 0, 0. */
static BattleStateInitPick pick_battle_state_init_ptr(Rec_battle_chatbox_setCursorTextFromEventFlag_textSource *r5) {
    BattleStateInitPick pick;
    pick.init_ptr = 0;
    pick.ai_mode = 0;

    if (!call_TestEventFlagFromImmediate(9, 0xD4).z) {
        pick.init_ptr = A_byte_808C930;
    } else if (!call_battle_checkPlayerActorStoryFlag_808CC10((uintptr_t)r5).z) {
        pick.init_ptr = A_byte_808CA48;
    } else if (!call_battle_chatbox_setCursorTextFromEventFlag_808CF8C(r5)) {
        pick.init_ptr = A_byte_808C428;
        pick.ai_mode = call_ai_getAIModeForMapGroup_808D084_battle_pickBattleStateInitPtr_808CC34();
    } else {
        call_battle_checkLockedEventTable_808CDC4_result locked =
            call_battle_checkLockedEventTable_808CDC4();
        if (!locked.z) {
            pick.init_ptr = A_byte_808C74C;
            pick.ai_mode = locked.r1;
        }
    }
    return pick;
}

/* battle_pickBattleStateInitPtr_808CC34(r5 = story state arg) -> r0 = init ptr, r1 = AI mode */
Next battle_pickBattleStateInitPtr_808CC34(void) {
    BattleStateInitPick pick = pick_battle_state_init_ptr(G(Rec_battle_chatbox_setCursorTextFromEventFlag_textSource, R5));
    R0 = pick.init_ptr;
    R1 = pick.ai_mode;
    RETURN_TO_CALLER();
}

/* ── ow_storePlayerPosDup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result_ow_storePlayerPosDup;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_ow_storePlayerPosDup call_ReadOWPlayerObjectCoords_ow_storePlayerPosDup(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_ow_storePlayerPosDup){ result.x, result.y };
}

/* Copy the player's overworld position (fixed point, >>16 to get the integer
 * part) into both position pairs of the object at r5: fields 0x16/0x18 and
 * the duplicates at 0x1A/0x1C. */
void store_player_pos(Rec_store_player_pos_playerObj *playerObj) {
    call_ReadOWPlayerObjectCoords_result_ow_storePlayerPosDup coords = call_ReadOWPlayerObjectCoords_ow_storePlayerPosDup();

    s16 x = coords.x >> 16;
    s16 y = coords.y >> 16;

    playerObj->unk_16 = x;
    playerObj->unk_18 = y;
    playerObj->unk_1A = x;
    playerObj->unk_1C = y;
}

/* ow_storePlayerPosDup(r5 = player object, r10 = coords source) -> no outputs */
Next ow_storePlayerPosDup(void) {
    store_player_pos(G(Rec_store_player_pos_playerObj, R5));
    RETURN_TO_CALLER();
}

/* ── object_snapPosToPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result_object_snapPosToPlayer;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_object_snapPosToPlayer call_ReadOWPlayerObjectCoords_object_snapPosToPlayer(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_object_snapPosToPlayer){ result.x, result.y };
}

/* Snap an object's position to the player's overworld coordinates.
 * ReadOWPlayerObjectCoords returns 16.16 fixed-point x (r0) and y (r1);
 * the object stores the integer part at +0x16/+0x18 and +0x1A/+0x1C. */
static void snap_object_to_player_position(Rec_snap_object_to_player_position_object *object) {
    call_ReadOWPlayerObjectCoords_result_object_snapPosToPlayer player = call_ReadOWPlayerObjectCoords_object_snapPosToPlayer();
    u16 x = player.x >> 16;
    u16 y = player.y >> 16;

    object->unk_1A = x;
    object->unk_1C = y;
    object->unk_16 = x;
    object->unk_18 = y;
}

/* object_snapPosToPlayer(r5 = object) */
Next object_snapPosToPlayer(void) {
    snap_object_to_player_position(G(Rec_snap_object_to_player_position_object, R5));
    RETURN_TO_CALLER();
}

/* ── field_calcFacingTargetTile_808CCAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

OWPlayerCoords read_ow_player_coords(void);
typedef struct { u32 x; u32 y; } call_ReadOWPlayerObjectCoords_result_sub_808CCAC;
/* generated wrapper: ReadOWPlayerObjectCoords calls its typed function read_ow_player_coords directly (C values, no guest registers) */
static inline call_ReadOWPlayerObjectCoords_result_sub_808CCAC call_ReadOWPlayerObjectCoords_sub_808CCAC(void) {
    OWPlayerCoords result = read_ow_player_coords();
    return (call_ReadOWPlayerObjectCoords_result_sub_808CCAC){ result.x, result.y };
}

/* Distance moved by one tile step, in the game's coordinate units. */
enum { FACING_TILE_STEP = 0x18 };

/* Overworld facing values, as the index GetOWPlayerFacingDirection-style code
 * uses. The compass names assume +x is east and +y is south. Values 5 and 6
 * take the same step in the original, and any other value steps north (-y). */
enum OWFacing {
    FACING_NORTHEAST = 0,
    FACING_EAST = 1,
    FACING_SOUTHEAST = 2,
    FACING_SOUTH = 3,
    FACING_SOUTHWEST = 4,
    FACING_NORTHWEST = 5,
    FACING_NORTHWEST_ALT = 6,
};

/* Shift the player's tile coords by one tile in the facing direction and
 * store the result (as signed halfwords) into the given object's fields
 * at +0x1A (x) and +0x1C (y).  Directions 0–7 map to the eight cardinal/
 * diagonal facing values; anything ≥ 7 falls into the default (−y) case. */
void set_facing_adjusted_coords(Rec_set_facing_adjusted_coords_obj *obj) {
    s32 facing = call_GetOWPlayerFacingDirection();

    call_ReadOWPlayerObjectCoords_result_sub_808CCAC coords = call_ReadOWPlayerObjectCoords_sub_808CCAC();
    s32 x = (s32)coords.x >> 16;
    s32 y = (s32)coords.y >> 16;

    switch (facing) {
    case FACING_NORTHEAST:
        x += FACING_TILE_STEP;
        y -= FACING_TILE_STEP;
        break;
    case FACING_EAST:
        x += FACING_TILE_STEP;
        break;
    case FACING_SOUTHEAST:
        x += FACING_TILE_STEP;
        y += FACING_TILE_STEP;
        break;
    case FACING_SOUTH:
        y += FACING_TILE_STEP;
        break;
    case FACING_SOUTHWEST:
        x -= FACING_TILE_STEP;
        y += FACING_TILE_STEP;
        break;
    case FACING_NORTHWEST:
    case FACING_NORTHWEST_ALT:
        x -= FACING_TILE_STEP;
        y -= FACING_TILE_STEP;
        break;
    default:
        y -= FACING_TILE_STEP;
        break;
    }

    obj->unk_1A = x;
    obj->unk_1C = y;
}

/* field_calcFacingTargetTile_808CCAC: takes the object pointer and the player context,
 * and returns the object pointer unchanged. */
Next field_calcFacingTargetTile_808CCAC(void) {
    set_facing_adjusted_coords(G(Rec_set_facing_adjusted_coords_obj, R5));
    RETURN_TO_CALLER();
}

/* ── reqBBS_pollTouchTrigger_808CD04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 check_player_script_trigger_reqBBS_81409E4(Toolkit *toolkit);
/* generated wrapper: reqBBS_81409E4 calls its typed function check_player_script_trigger_reqBBS_81409E4 directly (C values, no guest registers) */
static inline u32 call_reqBBS_81409E4(void) {
    return check_player_script_trigger_reqBBS_81409E4(&eToolkit);
}

/* Poll the touch trigger (reqBBS_81409E4) and record the button id.
 *
 * The callee reports which touch input occurred in r0.  If it is one of the
 * ids 0xC0..0xCC, the id is stored into the work area's trigger byte
 * (byte_2000B45, reached through the pointer at dword_808CA44) and the
 * function reports success.  Returns nonzero when a trigger id was recorded.
 *
 * r2/r5/r9/r10/r11/r12 on exit are whatever reqBBS_81409E4 left behind; the
 * generated wrapper already leaves them in place, so nothing here touches them.
 */
static u32 poll_touch_trigger(void) {
    Rec_poll_touch_trigger_workBase *workBase = G(Rec_poll_touch_trigger_workBase, dword_808CA44);   /* pointer to the work area (0x2000B40) */
    u32 triggerId = call_reqBBS_81409E4();

    if (triggerId >= 0xC0 && triggerId <= 0xCC) {
        workBase->unk_05 = triggerId;       /* byte_2000B45: last touch id */
        return 1;
    }
    return 0;
}

/* reqBBS_pollTouchTrigger_808CD04: no register inputs (r10 passes through to
 * the callee untouched); r0 = result, NZ from the result. */
Next reqBBS_pollTouchTrigger_808CD04(void) {
    R0 = poll_touch_trigger();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── pet_randomEncounterRewardStep_808CD24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ai_mode_for_map_group(void);
/* generated wrapper: ai_getAIModeForMapGroup_808D084 calls its typed function get_ai_mode_for_map_group directly (C values, no guest registers) */
static inline u32 call_ai_getAIModeForMapGroup_808D084_pet_randomEncounterRewardStep_808CD24(void) {
    return get_ai_mode_for_map_group();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_pet_randomEncounterRewardStep_808CD24(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_pet_randomEncounterRewardStep_808CD24(u32 flag) {
    story_flag_set(flag);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_pet_randomEncounterRewardStep_808CD24(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_pet_randomEncounterRewardStep_808CD24;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_pet_randomEncounterRewardStep_808CD24 call_PlaySoundEffect_pet_randomEncounterRewardStep_808CD24(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_pet_randomEncounterRewardStep_808CD24){ R2, R4, R5, R6, R7, R10 };
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_pet_randomEncounterRewardStep_808CD24(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

/*
 * Pet random-encounter reward step.
 *
 * Each AI mode owns a table of u16 "area reward" flag IDs indexed by the
 * pet's area byte (stored as area + 0xC0).  If this area's flag is still
 * clear, set it.  The very first time any reward is granted (tracked by
 * EVENT_BF1 in flag group 0xB, bit 0xF1), also play the jingle.
 *
 * r2, r5, r10 are passed through; PlaySoundEffect may alter r2 so we
 * return its post-call value.
 */

typedef struct { u32 r2, r5; Toolkit *r10; } RewardStepResult;

static RewardStepResult pet_randomEncounterRewardStep_body(u32 r2, u32 r5, Toolkit *r10)
{
    RewardStepResult out = { r2, r5, r10 };

    /* Pet AI battle-state pointer; query the active AI mode for this map group. */
    Rec_pet_randomEncounterRewardStep_body_aiState *aiState = G(Rec_pet_randomEncounterRewardStep_body_aiState, dword_808CA44);
    u32 mode = call_ai_getAIModeForMapGroup_808D084_pet_randomEncounterRewardStep_808CD24();

    /* Pick this mode's flag-ID list, then the entry for the current area. */
    u16 *flagList = off_808CD68[mode];
    u32 area = aiState->unk_05;               /* area byte lives at +5, base 0xC0 */
    u16 flag = flagList[(area - 0xC0)];

    /* If the area reward flag is already set, nothing to do. */
    if (!call_TestEventFlag_pet_randomEncounterRewardStep_808CD24(flag))           /* Z set = flag not set yet */
        return out;

    call_SetEventFlag_pet_randomEncounterRewardStep_808CD24(flag);

    /* First reward ever: play the jingle once (EVENT_BF1 tracks it). */
    if (call_TestEventFlagFromImmediate_pet_randomEncounterRewardStep_808CD24(0xB, 0xF1)) {  /* Z set = BF1 not yet set */
        call_PlaySoundEffect_result_pet_randomEncounterRewardStep_808CD24 sfx = call_PlaySoundEffect_pet_randomEncounterRewardStep_808CD24(0xD4, r2);
        out.r2 = sfx.r2;
        out.r10 = G(Toolkit, sfx.r10);
        call_SetEventFlagFromImmediate_pet_randomEncounterRewardStep_808CD24(0xB, 0xF1);
    }

    return out;
}

/* pet_randomEncounterRewardStep_808CD24(r2, r5, r10) -> r2, r5, r10 */
Next pet_randomEncounterRewardStep_808CD24(void) {
    RewardStepResult out = pet_randomEncounterRewardStep_body(R2, R5, G(Toolkit, R10));
    R2  = out.r2;
    R5  = out.r5;
    R10 = (u32)(uintptr_t)out.r10;
    RETURN_TO_CALLER();
}

/* ── battle_checkLockedEventTable_808CDC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ai_mode_for_map_group(void);
/* generated wrapper: ai_getAIModeForMapGroup_808D084 calls its typed function get_ai_mode_for_map_group directly (C values, no guest registers) */
static inline u32 call_ai_getAIModeForMapGroup_808D084(void) {
    return get_ai_mode_for_map_group();
}

EventFlagByte story_flag_test(u32 flag);
typedef struct { u32 address; bool z; } call_TestEventFlag_result_battle_checkLockedEventTable_808CDC4;
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline call_TestEventFlag_result_battle_checkLockedEventTable_808CDC4 call_TestEventFlag_battle_checkLockedEventTable_808CDC4(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (call_TestEventFlag_result_battle_checkLockedEventTable_808CDC4){ result.address, (result.value & result.mask) == 0 };
}

typedef struct { u32 r3, r4, r5, r6, r7; bool z, n; } call_TestEventFlagRange_result;
/* register form: generated wrapper: TestEventFlagRange has no typed C interface yet */
static inline call_TestEventFlagRange_result call_TestEventFlagRange(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(TestEventFlagRange);
    return (call_TestEventFlagRange_result){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Locked-event table used by the battle AI. Each entry is 8 bytes:
 *   [0..1] u16 gate flag   - entry only applies when this event flag is set
 *   [2..3] u16 range start - first flag of the range test
 *   [4..5] u16 range end   - last flag of the range test
 *   [6..7] padding
 * An entry "locks" when its gate flag is set AND one flag in the range is set. */

struct CheckLockedEventsResult {
    u32 index;  /* r1: ai_mode * 3 + matching entry index (0 when nothing matched) */
    u32 r3;     /* r3 exactly as the last TestEventFlag/TestEventFlagRange left it */
    u32 found;  /* 1 when a locked event matched, else 0 - drives the N/Z flags */
};

/* Scan the locked-event table for the current AI map group.
 * Returns whether an entry locked and which one; r3 tracking matters because
 * callers can see the register the last flag-test call left behind. */
static struct CheckLockedEventsResult check_locked_event_table(void) {
    struct CheckLockedEventsResult out;
    u32 ai_mode = call_ai_getAIModeForMapGroup_808D084();
    u32 table = off_808CEBC[ai_mode];
    s32 limit = ((s32)ai_mode < 3) ? 3 : 4;
    u32 last_r3 = 0;
    u32 found = 0;
    s32 i = 0;

    while (i < limit) {
        u32 entry = table + i * 8;

        /* Gate flag: entry skipped entirely when the flag is clear. */
        call_TestEventFlag_result_battle_checkLockedEventTable_808CDC4 gate = call_TestEventFlag_battle_checkLockedEventTable_808CDC4(LD16(entry));
        last_r3 = gate.address;
        if (gate.z) {
            i++;
            continue;
        }

        /* Range test: locked when one of the flags in [start, end] is set. */
        call_TestEventFlagRange_result range =
            call_TestEventFlagRange(LD16(entry + 2), LD16(entry + 4));
        last_r3 = range.r3;
        if (!range.z) {
            found = 1;
            break;              /* i stays on the matching entry */
        }
        i++;
    }

    /* On a match the original reports the entry it stopped at; when the whole
     * table is scanned without a match it resets the index to 0. */
    out.index = ai_mode * 3 + (found ? i : 0);
    out.r3 = last_r3;
    out.found = found;
    return out;
}

/* battle_checkLockedEventTable_808CDC4 (r10 = battle context) ->
 *   nz: Z clear when a locked event matched (tst of the found flag)
 *   r1: ai_mode * 3 + matching entry index
 *   r2: the entry r8 value (the original pops its saved r8 into r2)
 *   r3: leftover from the last flag-test call
 *   r4/r6 are pushed and popped by the original, so they keep their entry
 *   values and the adapter must not touch them. */
Next battle_checkLockedEventTable_808CDC4(void) {
    struct CheckLockedEventsResult res = check_locked_event_table();
    R1 = res.index;
    R2 = R8;
    R3 = res.r3;
    SET_FLAGS_NZ(res.found);
    RETURN_TO_CALLER();
}

/* ── init_clearBeastSpEventFlagTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ai_mode_for_map_group(void);
/* generated wrapper: ai_getAIModeForMapGroup_808D084 calls its typed function get_ai_mode_for_map_group directly (C values, no guest registers) */
static inline u32 call_ai_getAIModeForMapGroup_808D084_init_clearBeastSpEventFlagTable(void) {
    return get_ai_mode_for_map_group();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_init_clearBeastSpEventFlagTable(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r4, r5; } call_ClearEventFlagRange_result_init_clearBeastSpEventFlagTable;
/* register form: generated wrapper: ClearEventFlagRange has no typed C interface yet */
static inline call_ClearEventFlagRange_result_init_clearBeastSpEventFlagTable call_ClearEventFlagRange_init_clearBeastSpEventFlagTable(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(ClearEventFlagRange);
    return (call_ClearEventFlagRange_result_init_clearBeastSpEventFlagTable){ R4, R5 };
}

/* Beast SP event-flag table entry (8 bytes):
 *   +0: u16 gate flag   – must be set for this entry to act
 *   +2: u16 start flag  – beginning of the range to clear
 *   +4: u16 end flag    – end of the range to clear */

/* Clear all Beast SP event-flag ranges whose gate flag is set,
 * for the AI mode matching the current map group.
 * Modes 0-2 have 3 entries; modes >= 3 have 4 entries.
 * Returns 3, the r2 loop-end constant the original leaves behind. */
static u32 clear_beast_sp_event_flags(void) {
    u32 mode = call_ai_getAIModeForMapGroup_808D084_init_clearBeastSpEventFlagTable();

    /* ldr r4, off_808CEB8 (= A_off_808CEBC); ldr r4, [r4, r0] */
    u32 entry_base = off_808CEBC[mode];

    u32 num_entries = ((s32)mode < 3) ? 3 : 4;

    for (u32 i = 0; i < num_entries; i++) {
        u32 offset = i << 3;  /* 8 bytes per entry */

        u16 gate = LD16(entry_base + offset);
        if (!call_TestEventFlag_init_clearBeastSpEventFlagTable(gate)) {
            /* Flag is set – clear the range it guards */
            u16 start = LD16(entry_base + offset + 2);
            u16 end   = LD16(entry_base + offset + 4);
            call_ClearEventFlagRange_init_clearBeastSpEventFlagTable(start, end);
        }
    }

    return 3;
}

/* init_clearBeastSpEventFlagTable(r10, lr) -> r2 r7
 * r4-r8 are preserved via push/pop (not reproduced here);
 * r2 receives the loop constant 3. */
Next init_clearBeastSpEventFlagTable(void) {
    R2 = clear_beast_sp_event_flags();
    RETURN_TO_CALLER();
}

/* ── init_applyBeastSpScenarioEventFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ai_mode_for_map_group(void);
/* generated wrapper: ai_getAIModeForMapGroup_808D084 calls its typed function get_ai_mode_for_map_group directly (C values, no guest registers) */
static inline u32 call_ai_getAIModeForMapGroup_808D084_init_applyBeastSpScenarioEventFlags(void) {
    return get_ai_mode_for_map_group();
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_init_applyBeastSpScenarioEventFlags(u32 flag) {
    story_flag_set(flag);
}

typedef struct { u32 r3, r4, r5; } call_ClearEventFlagRange_result_init_applyBeastSpScenarioEventFlags;
/* register form: generated wrapper: ClearEventFlagRange has no typed C interface yet */
static inline call_ClearEventFlagRange_result_init_applyBeastSpScenarioEventFlags call_ClearEventFlagRange_init_applyBeastSpScenarioEventFlags(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(ClearEventFlagRange);
    return (call_ClearEventFlagRange_result_init_applyBeastSpScenarioEventFlags){ R3, R4, R5 };
}

/* Table of per-mode flag entry arrays (indexed by AI mode 0..3). */
#define BEAST_SP_FLAG_TABLES off_808CEBC

/* Each entry is 8 bytes: [u16 setFlag | u16 clearStart | u16 clearEnd | u16 padding] */

void apply_beast_sp_scenario_event_flags(void) {
    u32 ai_mode = call_ai_getAIModeForMapGroup_808D084_init_applyBeastSpScenarioEventFlags();

    /* Select the flag-entry table for this AI mode. */
    Rec_apply_beast_sp_scenario_event_flags_base *table_ptr = G(Rec_apply_beast_sp_scenario_event_flags_base, BEAST_SP_FLAG_TABLES[ai_mode]);

    /* Modes 0-2 have 3 entries; mode 3 has 4 entries. */
    u32 entry_count = ((s32)ai_mode < 3) ? 3 : 4;

    for (u32 i = 0; i < entry_count; i++) {
        Rec_apply_beast_sp_scenario_event_flags_base *base = G(Rec_apply_beast_sp_scenario_event_flags_base, (u32)(uintptr_t)table_ptr + (i << 3)); /* 8 bytes per entry */

        /* Set the "achieved" flag for this scenario beat. */
        u32 set_flag = base->unk_00;
        call_SetEventFlag_init_applyBeastSpScenarioEventFlags(set_flag);

        /* Clear the previous beats' flags in [start, end]. */
        u32 clear_start = base->unk_02;
        u32 clear_end   = base->unk_04;
        call_ClearEventFlagRange_init_applyBeastSpScenarioEventFlags(clear_start, clear_end);
    }
}

/* 0808CE70: init_applyBeastSpScenarioEventFlags
 * inputs: r10, lr;  outputs: r7 (preserved);  clobbers: r0-r3, lr, nzcv */
Next init_applyBeastSpScenarioEventFlags(void) {
    apply_beast_sp_scenario_event_flags();
    RETURN_TO_CALLER();
}

/* ── ai_testMapGroupEventFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ai_mode_for_map_group(void);
/* generated wrapper: ai_getAIModeForMapGroup_808D084 calls its typed function get_ai_mode_for_map_group directly (C values, no guest registers) */
static inline u32 call_ai_getAIModeForMapGroup_808D084_ai_testMapGroupEventFlag(void) {
    return get_ai_mode_for_map_group();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

/* Test the event flag assigned to the current map group's AI mode.
 * The AI mode indexes a table of u16 event flag IDs.
 * Returns 1 if that flag is set, 0 otherwise. */
u32 test_map_group_event_flag(void) {
    u32 ai_mode = call_ai_getAIModeForMapGroup_808D084_ai_testMapGroupEventFlag();
    u16 event_flag = byte_808CF84[ai_mode];

    if (!call_TestEventFlag(event_flag))    /* TestEventFlag: Z clear when the flag is set */
        return 1;
    return 0;
}

Next ai_testMapGroupEventFlag(void) {
    u32 saved_r7 = R7;
    R0 = test_map_group_event_flag();
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_syncModeEventFlag_808CF50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ai_mode_for_map_group(void);
/* generated wrapper: ai_getAIModeForMapGroup_808D084 calls its typed function get_ai_mode_for_map_group directly (C values, no guest registers) */
static inline u32 call_ai_getAIModeForMapGroup_808D084_sub_808CF50(void) {
    return get_ai_mode_for_map_group();
}

EventFlagByte story_flag_test(u32 flag);
/* generated wrapper: TestEventFlag calls its typed function story_flag_test directly (C values, no guest registers) */
static inline bool call_TestEventFlag_sub_808CF50(u32 flag) {
    EventFlagByte result = story_flag_test(flag);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_sub_808CF50(u32 flag) {
    story_flag_set(flag);
}

/* Per-map-group AI bookkeeping: look up the story event flag that goes with the
 * current AI mode; if that flag is not set yet, set its partner flag.
 * (byte_808CF7C holds the "test" flag IDs, byte_808CF84 the matching "set"
 * flag IDs, both indexed by AI mode as u16 entries.) */
void sync_ai_mode_flags(void) {
    u32 aiMode = call_ai_getAIModeForMapGroup_808D084_sub_808CF50();

    /* TestEventFlag leaves Z set when the flag is clear, so only then set it. */
    if (!call_TestEventFlag_sub_808CF50(byte_808CF7C[aiMode]))
        return;

    call_SetEventFlag_sub_808CF50(byte_808CF84[aiMode]);
}

/* ai_syncModeEventFlag_808CF50() -> r7 (r7 comes back exactly as it entered: the original's
 * pop {r4-r7,pc} restores it from the stack) */
Next ai_syncModeEventFlag_808CF50(void) {
    sync_ai_mode_flags();
    R7 = R7;    /* unchanged output: restored to its entry value */
    RETURN_TO_CALLER();
}

/* ── battle_chatbox_setCursorTextFromEventFlag_808CF8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result_battle_chatbox_setCursorTextFromEventFlag_808CF8C;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_battle_chatbox_setCursorTextFromEventFlag_808CF8C call_TestEventFlagFromImmediate_battle_chatbox_setCursorTextFromEventFlag_808CF8C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_battle_chatbox_setCursorTextFromEventFlag_808CF8C){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r3, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_chatbox_setCursorTextFromEventFlag_808CF8C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_chatbox_setCursorTextFromEventFlag_808CF8C call_PlaySoundEffect_battle_chatbox_setCursorTextFromEventFlag_808CF8C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_chatbox_setCursorTextFromEventFlag_808CF8C){ R2, R3, R5, R6, R7, R10 };
}

/* Battle chatbox: set the cursor text from an event flag (bn6f 0808CF8C).
 *
 * r5 points at an object whose halfword at +6 holds a text id, r10 is the
 * toolkit. If event flag EVENT_9D9 is set, the text id is copied into the
 * chatbox's cursor text field (offset 0x4C) and sound 0x122 plays; if the
 * flag is clear, nothing happens.
 *
 * Returns 1 when the text was written, 0 when the flag was clear; callers
 * branch on the result.
 *
 * Register notes:
 *  - The original computes its 0/1 result in r4 but pops the entry value
 *    back into r4 on exit, so r4 is preserved and the adapter leaves it
 *    untouched; only the N/Z flags carry the result out.
 *  - r2/r3/r6 on the taken path are whatever PlaySoundEffect leaves behind
 *    (and r3 on the early path whatever TestEventFlagFromImmediate leaves);
 *    the wrapper calls leave those guest registers in exactly that state,
 *    so nothing is passed through return values. */
u32 battle_chatbox_setCursorTextFromEventFlag(Rec_battle_chatbox_setCursorTextFromEventFlag_textSource *textSource, Toolkit *toolkit) {
    /* movflag EVENT_9D9: the flag id travels as page in r0, index in r1.
     * TestEventFlagFromImmediate leaves Z set when the flag is clear. */
    if (call_TestEventFlagFromImmediate_battle_chatbox_setCursorTextFromEventFlag_808CF8C(EVENT_9D9 >> 8, EVENT_9D9 & 0xFF).z)
        return 0;

    Chatbox *chatbox = toolkit->ChatboxPtr;
    chatbox->TextParam1 = textSource->unk_06;

    /* r2 still holds the 0x4C cursor-text offset here, as in the original. */
    call_PlaySoundEffect_battle_chatbox_setCursorTextFromEventFlag_808CF8C(0x122, 0x4C);
    return 1;
}

Next battle_chatbox_setCursorTextFromEventFlag_808CF8C(void) {
    u32 written = battle_chatbox_setCursorTextFromEventFlag(G(Rec_battle_chatbox_setCursorTextFromEventFlag_textSource, R5), G(Toolkit, R10));
    SET_FLAGS_NZ(written);
    RETURN_TO_CALLER();
}

/* ── jackIn_attemptJackInCheck_808CFB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadOWPlayerObjectCoords_result_jackIn_attemptJackInCheck_808CFB8;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_jackIn_attemptJackInCheck_808CFB8 call_ReadOWPlayerObjectCoords_jackIn_attemptJackInCheck_808CFB8(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_jackIn_attemptJackInCheck_808CFB8){ R0, R1, R2, R3 };
}

typedef struct { u32 r0, r1, r2, r4, r5; } call_battleObject_computePanelOffsetFromCoords_808D034_result;
/* register form: generated wrapper: battleObject_computePanelOffsetFromCoords_808D034 has no typed C interface yet */
static inline call_battleObject_computePanelOffsetFromCoords_808D034_result call_battleObject_computePanelOffsetFromCoords_808D034(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_computePanelOffsetFromCoords_808D034);
    return (call_battleObject_computePanelOffsetFromCoords_808D034_result){ R0, R1, R2, R4, R5 };
}

typedef struct { u32 r2, r4, r5; bool z, n; } call_ai_isPosInModeArea_result;
/* register form: generated wrapper: ai_isPosInModeArea has no typed C interface yet */
static inline call_ai_isPosInModeArea_result call_ai_isPosInModeArea(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ai_isPosInModeArea);
    return (call_ai_isPosInModeArea_result){ R2, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* Fields of the jack-in state block (pointer stored at dword_808CA44). */
#define JACKIN_RESULT        (A_byte_2000B44 - 0x2000B40)  /* u8: 0 none, 1 new spot, 2 already used */
#define JACKIN_REJECT_COUNT  (A_word_2000B46 - 0x2000B40)  /* u16: saturating counter */
#define JACKIN_SPOT_GROUP    (A_byte_2000B48 - 0x2000B40)  /* u8: bitfield word index + 0x72 */
#define JACKIN_SPOT_ID       (A_byte_2000B49 - 0x2000B40)  /* u8: 0x71..0x90 -> bit 0..31 */
#define JACKIN_PANEL         (A_word_2000B52 - 0x2000B40)  /* u16: current panel */
#define JACKIN_LAST_PANEL    (A_word_2000B54 - 0x2000B40)  /* u16: panel last checked */
#define JACKIN_USED_BITS     0x20                          /* u32 bitfields of used spots */

#define SOUND_JACKIN_REJECT  0x11B

typedef struct {
    u32 result;   /* r0 */
    u32 r2;       /* r2 as the original leaves it */
} JackInCheck;

static JackInCheck attempt_jack_in_check(void) {
    BattleObject *state = G(BattleObject, dword_808CA44);
    JackInCheck out;
    out.result = 0;

    call_ReadOWPlayerObjectCoords_result_jackIn_attemptJackInCheck_808CFB8 coords = call_ReadOWPlayerObjectCoords_jackIn_attemptJackInCheck_808CFB8();
    call_battleObject_computePanelOffsetFromCoords_808D034_result panel =
        call_battleObject_computePanelOffsetFromCoords_808D034(coords.r0, coords.r1, (u32)(uintptr_t)state);
    out.r2 = panel.r2;

    ST16((u32)(uintptr_t)state + JACKIN_PANEL, panel.r2);
    if (panel.r2 != LD16((u32)(uintptr_t)state + JACKIN_LAST_PANEL)) {
        /* Player moved to a different panel: check for a jack-in area there. */
        ST16((u32)(uintptr_t)state + JACKIN_LAST_PANEL, panel.r2);
        call_ai_isPosInModeArea_result area = call_ai_isPosInModeArea(panel.r0, panel.r1);
        out.r2 = area.r2;

        if (!area.z) {
            out.result = 1;
            u32 group = LD8((u32)(uintptr_t)state + JACKIN_SPOT_GROUP);
            s32 spot = LD8((u32)(uintptr_t)state + JACKIN_SPOT_ID);

            if (spot >= 0x71 && spot <= 0x90) {
                u32 bits_offset = JACKIN_USED_BITS + ((group - 0x72) << 2);
                u32 used_bits = LD32((u32)(uintptr_t)state + bits_offset);
                u32 spot_bit = 1u << (spot - 0x71);
                out.r2 = bits_offset;

                if (used_bits & spot_bit) {
                    /* Spot already used: bump the reject counter and buzz. */
                    s32 count = (s32)LD16((u32)(uintptr_t)state + JACKIN_REJECT_COUNT) + 1;
                    if (count >= 0xFFFF)
                        count = 0xFFFF;
                    ST16((u32)(uintptr_t)state + JACKIN_REJECT_COUNT, count);

                    call_PlaySoundEffect_result snd =
                        call_PlaySoundEffect(SOUND_JACKIN_REJECT, bits_offset);
                    snd = call_PlaySoundEffect(SOUND_CANT_JACK_IN, snd.r2);
                    out.r2 = snd.r2;
                    out.result = 2;
                } else {
                    /* First visit: mark the spot as used. */
                    ST32((u32)(uintptr_t)state + bits_offset, used_bits | spot_bit);
                }
            }
        }
    }

    ST8((u32)(uintptr_t)state + JACKIN_RESULT, out.result);
    return out;
}

/* jackIn_attemptJackInCheck_808CFB8() -> r0 = result (0/1/2), r2.
 * The original pushes/pops r4-r7, so r4/r5 are restored after the callees change them. */
Next jackIn_attemptJackInCheck_808CFB8(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    JackInCheck res = attempt_jack_in_check();
    R0 = res.result;
    R2 = res.r2;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_computePanelOffsetFromCoords_808D034 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AIModeChipPair ai_getAIModeChipPair(void);
typedef struct { u32 offsetX; u32 offsetY; } call_ai_getAIModeForChipForMapGroup_808D060_result;
/* generated wrapper: ai_getAIModeForChipForMapGroup_808D060 calls its typed function ai_getAIModeChipPair directly (C values, no guest registers) */
static inline call_ai_getAIModeForChipForMapGroup_808D060_result call_ai_getAIModeForChipForMapGroup_808D060(void) {
    AIModeChipPair result = ai_getAIModeChipPair();
    return (call_ai_getAIModeForChipForMapGroup_808D060_result){ (u32)result.mode_a, (u32)result.mode_b };
}

enum {
    PANEL_COORD_CENTER = 0x80,     /* added to a scaled coordinate to center it */
    PANEL_INDEX_X_STRIDE = 0x100   /* flat lookup index: X in the high byte, Y in the low byte */
};

typedef struct {
    u32 panelX;
    u32 panelY;
    u32 panelIndex;
} PanelOffsetResult;

/* Compute an object's panel position from its 16.16 fixed-point coordinates.
 * The map group's offset pair is added to the integer part of each coordinate,
 * the sum is scaled down to panel units and centered. The panel X and Y are
 * stored into the object, and the flat panel lookup index is returned too. */
static PanelOffsetResult battleObject_computePanelOffsetFromCoords_impl(
    u32 coordX, u32 coordY, BattleObject *obj)
{
    call_ai_getAIModeForChipForMapGroup_808D060_result offset =
        call_ai_getAIModeForChipForMapGroup_808D060();

    u32 sumX = offset.offsetX + ((s32)coordX >> 16);
    u32 sumY = offset.offsetY + ((s32)coordY >> 16);

    u32 panelX = ((s32)sumX >> 5) + PANEL_COORD_CENTER;
    u32 panelY = ((s32)sumY >> 5) + PANEL_COORD_CENTER;

    /* this routine keeps panel X and Y in the state and action bytes */
    obj->CurState = panelX;
    obj->CurAction = panelY;

    PanelOffsetResult result;
    result.panelX = panelX;
    result.panelY = panelY;
    result.panelIndex = panelX * PANEL_INDEX_X_STRIDE + panelY;
    return result;
}

/* battleObject_computePanelOffsetFromCoords_808D034
 *   inputs:  r0 = coordX, r1 = coordY, r5 = object, r10 = toolkit
 *   outputs: r0 = panel X, r1 = panel Y, r2 = panel index
 *            r4, r5 preserved
 *   (nz/c/v are clobbered, callers do not read them) */
Next battleObject_computePanelOffsetFromCoords_808D034(void) {
    u32 preservedR4 = R4;
    PanelOffsetResult result =
        battleObject_computePanelOffsetFromCoords_impl(R0, R1, G(BattleObject, R5));
    R0 = result.panelX;
    R1 = result.panelY;
    R2 = result.panelIndex;
    R4 = preservedR4;
    RETURN_TO_CALLER();
}

/* ── ai_getAIModeForChipForMapGroup_808D060 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ai_mode_for_map_group(void);
/* generated wrapper: ai_getAIModeForMapGroup_808D084 calls its typed function get_ai_mode_for_map_group directly (C values, no guest registers) */
static inline u32 call_ai_getAIModeForMapGroup_808D084_ai_getAIModeForChipForMapGroup_808D060(void) {
    return get_ai_mode_for_map_group();
}

/* AI mode table: for each map-group AI mode, a pair of signed chip-selection
 * parameters (offset 0 and offset 1 into byte_808D07C). */
#define AI_MODE_TABLE A_byte_808D07C


/* Fetch the chip-selection parameter pair for the current map group's AI mode.
 * ai_getAIModeForMapGroup_808D084 returns the mode index (r10 -> r0); each
 * table entry is two signed bytes, loaded with sign extension. */
AIModeChipPair ai_getAIModeChipPair(void) {
    u32 mode = call_ai_getAIModeForMapGroup_808D084_ai_getAIModeForChipForMapGroup_808D060();
    Rec_byte_808D07C *entry = G(Rec_byte_808D07C, AI_MODE_TABLE + mode * 2);

    AIModeChipPair pair;
    pair.mode_a = entry->unk_00;
    pair.mode_b = entry->unk_01;
    return pair;
}

/* ai_getAIModeForChipForMapGroup_808D060: r10 -> r0 = mode param 0, r1 = mode param 1 */
Next ai_getAIModeForChipForMapGroup_808D060(void) {
    AIModeChipPair pair = ai_getAIModeChipPair();
    R0 = (u32)pair.mode_a;
    R1 = (u32)pair.mode_b;
    RETURN_TO_CALLER();
}

/* ── ai_getAIModeForMapGroup_808D084 ── */
enum { OVERWORLD_AI_MODE = 3 };

u32 get_ai_mode_for_map_group(void) {
    GameState *game_state = eToolkit.GameStatePtr;

    if (game_state->MapGroup == MAP_GROUP_OVERWORLD)
        return OVERWORLD_AI_MODE;

    /* Other map groups use the map number as the AI mode. */
    return game_state->MapNumber;
}

/* ai_getAIModeForMapGroup_808D084() -> r0 */
Next ai_getAIModeForMapGroup_808D084(void) {
    R0 = get_ai_mode_for_map_group();
    RETURN_TO_CALLER();
}

/* ── ai_isPosInModeArea ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_ai_mode_for_map_group(void);
/* generated wrapper: ai_getAIModeForMapGroup_808D084 calls its typed function get_ai_mode_for_map_group directly (C values, no guest registers) */
static inline u32 call_ai_getAIModeForMapGroup_808D084_ai_isPosInModeArea(void) {
    return get_ai_mode_for_map_group();
}

typedef struct {
    u32 result;   /* 1 if the position is inside the area, else 0 */
    u32 r2;       /* index + 1 when the original computes it, else the value passed in */
} PosInModeAreaResult;

#define AI_MODE_AREA_TABLE   byte_808D0FC
#define AI_MODE_EXTRA_OFFSET (A_byte_808D104 - A_byte_808D0FC)

/* Check whether a map position lies inside the area for the current AI mode.
 * The table holds a (min, max) byte pair per mode. Mode 3 tests the Y coordinate (y)
 * against its pair; every other mode tests the X coordinate (x).
 * Mode 1 also accepts positions left of its X range when they meet an extra
 * minimum X / minimum Y pair. */
static PosInModeAreaResult is_pos_in_mode_area(s32 x, s32 y, u32 r2) {
    PosInModeAreaResult out;
    u32 mode = call_ai_getAIModeForMapGroup_808D084_ai_isPosInModeArea();
    u32 index = mode << 1;
    s32 lo = AI_MODE_AREA_TABLE[index];
    s32 hi;

    out.result = 0;
    out.r2 = r2;

    if (mode == 3) {
        if (y > lo)
            return out;
        out.r2 = index + 1;
        hi = AI_MODE_AREA_TABLE[out.r2];
        if (y < hi)
            return out;
        out.result = 1;
        return out;
    }

    if (x >= lo) {
        out.r2 = index + 1;
        hi = AI_MODE_AREA_TABLE[out.r2];
        if (x <= hi)
            out.result = 1;
        return out;
    }

    if (index == 2) {
        s32 extra_min_x = AI_MODE_AREA_TABLE[AI_MODE_EXTRA_OFFSET];
        s32 extra_min_y = AI_MODE_AREA_TABLE[AI_MODE_EXTRA_OFFSET + 1];
        if (x >= extra_min_x && y >= extra_min_y)
            out.result = 1;
    }
    return out;
}

/* ai_isPosInModeArea(r0 = x, r1 = y) -> r0 = inside flag (Z set when outside), r2.
 * r1, r4..r7 are restored by the original, so they are left alone. */
Next ai_isPosInModeArea(void) {
    u32 saved_r1 = R1;
    PosInModeAreaResult res = is_pos_in_mode_area((s32)R0, (s32)saved_r1, R2);
    R2 = res.r2;
    R0 = res.result;
    R1 = saved_r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_setupMapTiles_808D108 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 tile_address; /* absolute address of the current battle-map tile */
    u32 tile_offset;  /* unused by this part */
    u32 table_base;   /* unused by this part */
    u32 aux_state;    /* unused by this part */
} call_sub_8142CB0_result;
/* register form: generated wrapper: battle_resolveMapTileAddr_8142CB0 has no typed C interface yet */
static inline call_sub_8142CB0_result call_sub_8142CB0(void) {
    GUEST_CALL(battle_resolveMapTileAddr_8142CB0);
    return (call_sub_8142CB0_result){ R0, R5, R6, R7 };
}

void stamp_map_tile_template(u32 dest, u32 tile_type);
/* generated wrapper: ow_stampMapTileTemplate calls its typed function stamp_map_tile_template directly (C values, no guest registers) */
static inline void call_ow_stampMapTileTemplate(u32 dest, u32 tile_type) {
    stamp_map_tile_template(dest, tile_type);
}

void redraw_map_tilemaps(void);
/* generated wrapper: ow_redrawMapTilemapsCb calls its typed function redraw_map_tilemaps directly (C values, no guest registers) */
static inline void call_sub_8142D4C(void) {
    redraw_map_tilemaps();
}

/* Overworld map tile setup (0x0808D108).
 *
 * Fetches the current tile template address, stamps it onto the map with
 * template index 0, then refreshes the derived map state. The callees set
 * every value this function leaves behind, so nothing is returned here. */
static void ow_setup_map_tiles(void) {
    u32 tile_template = call_sub_8142CB0().tile_address;

    call_ow_stampMapTileTemplate(tile_template, 0);
    call_sub_8142D4C();
}

Next ow_setupMapTiles_808D108(void) {
    ow_setup_map_tiles();
    RETURN_TO_CALLER();
}

/* ── ow_clearFlaggedMapTiles_808D11C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r6, r7; } call_battle_resolveMapTileAddr_8142CB0_result;
/* register form: generated wrapper: battle_resolveMapTileAddr_8142CB0 has no typed C interface yet */
static inline call_battle_resolveMapTileAddr_8142CB0_result call_battle_resolveMapTileAddr_8142CB0(void) {
    GUEST_CALL(battle_resolveMapTileAddr_8142CB0);
    return (call_battle_resolveMapTileAddr_8142CB0_result){ R0, R5, R6, R7 };
}

void stamp_map_tile_template(u32 dest, u32 tile_type);
/* generated wrapper: ow_stampMapTileTemplate calls its typed function stamp_map_tile_template directly (C values, no guest registers) */
static inline void call_ow_stampMapTileTemplate_sub_808D11C(u32 dest, u32 tile_type) {
    stamp_map_tile_template(dest, tile_type);
}

typedef struct { u32 r2, r5, r6, r7, r8, r9, r12; } call_ow_redrawMapTilemapsCb_result;
/* register form: generated wrapper: ow_redrawMapTilemapsCb has no typed C interface yet */
static inline call_ow_redrawMapTilemapsCb_result call_ow_redrawMapTilemapsCb(void) {
    GUEST_CALL(ow_redrawMapTilemapsCb);
    return (call_ow_redrawMapTilemapsCb_result){ R2, R5, R6, R7, R8, R9, R12 };
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

#define TILE_CLEAR_ROWS      30   /* rows of the clear bitmask */
#define TILE_CLEAR_COLUMNS   31   /* bits used per row */
#define TILE_CLEAR_BITMASK   0x20 /* u32[TILE_CLEAR_ROWS] row bitmasks in the state struct */
#define TILE_CLEAR_ROW_BYTE  0x08 /* tile row coordinate handed to the tile resolver */
#define TILE_CLEAR_COL_BYTE  0x09 /* tile column coordinate handed to the tile resolver */
#define TILE_ROW_BASE        0x72
#define TILE_COL_BASE        0x71

/* For every tile flagged in the bitmask, stamp the blank tile template
 * there and redraw the map tilemaps; then clear EVENT_9D6.
 * Returns r2 as the original leaves it: the redraw's r2 if the last cell
 * was flagged, else the row offset (row * 4) of the last row checked. */
static u32 clear_flagged_map_tiles(void) {
    u32 state = dword_808CA44;
    u32 last_r2 = 0;

    for (u32 row = 0; row < TILE_CLEAR_ROWS; row++) {
        for (u32 col = 0; col < TILE_CLEAR_COLUMNS; col++) {
            last_r2 = row << 2;
            u32 row_bits = LD32(state + TILE_CLEAR_BITMASK + (row << 2));
            if ((row_bits & (1u << col)) == 0)
                continue;

            ST8(state + TILE_CLEAR_ROW_BYTE, row + TILE_ROW_BASE);
            ST8(state + TILE_CLEAR_COL_BYTE, col + TILE_COL_BASE);

            u32 tile_addr = call_battle_resolveMapTileAddr_8142CB0().r0;
            call_ow_stampMapTileTemplate_sub_808D11C(tile_addr, 0);
            last_r2 = call_ow_redrawMapTilemapsCb().r2;
        }
    }

    call_ClearEventFlagFromImmediate(0x09, EVENT_FLAG_FLAGGED_TILE);   /* EVENT_9D6 */
    return last_r2;
}

/* ow_clearFlaggedMapTiles_808D11C(r10 = toolkit) -> r2 (r8/r9/r12 left by the tilemap redraw) */
Next ow_clearFlaggedMapTiles_808D11C(void) {
    R2 = clear_flagged_map_tiles();
    RETURN_TO_CALLER();
}

/* ── shop_registerKind4StockEntry_808D25C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r12; bool c, v; } call_sub_8048F88_result;
void add_stock_entry_kind4(void);
/* register form: generated wrapper: shop_addStockEntry_kind4_8048F88 runs its typed function add_stock_entry_kind4 directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_8048F88_result call_sub_8048F88(void) {
    add_stock_entry_kind4();
    return (call_sub_8048F88_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* shop_registerKind4StockEntry_808D25C — run the game-state unpacker shop_addStockEntry_kind4_8048F88, then finish with 0.
 *
 * This function is pure glue: it tail-calls the unpacker (which reads r10 and
 * leaves r1..r9, r12, c, v behind — those are exactly the values its callers
 * observe) and then executes "mov r0, #0", whose only lasting effect is the
 * N/Z flags (N clear, Z set). r0 itself is a clobber, so only the flags and
 * the pass-through registers matter. */

/* Run the unpacker and report the final result value (always 0, matching the
 * original's "mov r0, #0"). The registers shop_addStockEntry_kind4_8048F88 leaves behind stay in
 * the guest register file; nothing here needs to forward them. */
static u32 sub_808D25C_run_unpacker(void) {
    call_sub_8048F88_result regs = call_sub_8048F88();
    (void)regs; /* r2..r12 already hold the unpacker's results in the guest state */
    return 0;
}

Next shop_registerKind4StockEntry_808D25C(void) {
    u32 result = sub_808D25C_run_unpacker();
    R0 = result;
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}
