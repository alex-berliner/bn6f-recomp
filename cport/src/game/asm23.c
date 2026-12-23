/*
 * asm23.c: readable functions of bn6f asm23.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── scene_resetAllStateAndReturnZero_8088CA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: scene_resetAllStateForNewScene_8005D88 has no typed C interface yet */
static inline void call_scene_resetAllStateForNewScene_8005D88(u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(scene_resetAllStateForNewScene_8005D88);
}

/* Reset all scene state for a new scene, then return 0.
 * The original calls scene_resetAllStateForNewScene_8005D88 and leaves r0 = 0. */
static u32 scene_resetAllStateAndReturnZero(u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    call_scene_resetAllStateForNewScene_8005D88(r4, r6, r7, r9, r11, r12);
    return 0;
}

/* scene_resetAllStateAndReturnZero_8088CA0(r4, r6, r7, r9, r11, r12) -> r0 = 0 */
Next scene_resetAllStateAndReturnZero_8088CA0(void) {
    R0 = scene_resetAllStateAndReturnZero(R4, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── dispatch_8089140 ── */
/* register form: the routine is called through its code address (mov lr, pc; bx r0), which no
 * typed call expresses. The routine may change r4-r7, so they are saved here and restored
 * before returning, as the original's pop does. */
static u32 call_guest_routine(u32 target, u32 selector) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = target;
    R1 = selector;
    GUEST_CALL_ADDR(target);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return R0;
}

/* Read the routine index byte at state_ptr, look up its routine in the table
 * at off_8089154 (byte offset, unscaled as in the original), and call it.
 * Returns the routine's r0. */
static u32 dispatch_by_state(u8 *state_ptr) {
    u32 selector = *state_ptr;
    u32 target = off_8089154[selector / sizeof(*off_8089154)];
    return call_guest_routine(target, selector);
}

/* dispatch_8089140: r5 = state pointer, returns the routine's r0 with nz set from it */
Next dispatch_8089140(void) {
    R0 = dispatch_by_state(G(u8, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8089160 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_camera_writeUnk03_14_80301b2_result;
/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline call_camera_writeUnk03_14_80301b2_result call_camera_writeUnk03_14_80301b2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
    return (call_camera_writeUnk03_14_80301b2_result){ R2 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_doPETEffect_8033fc0_result;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result call_doPETEffect_8033fc0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3; u8 *r5; u32 r10; bool c, v; } call_submenu_loadSelectedEntryGfx_result;
/* register form: generated wrapper: submenu_loadSelectedEntryGfx has no typed C interface yet */
static inline call_submenu_loadSelectedEntryGfx_result call_submenu_loadSelectedEntryGfx(u32 r0) {
    R0 = r0;
    GUEST_CALL(submenu_loadSelectedEntryGfx);
    return (call_submenu_loadSelectedEntryGfx_result){ R1, R2, R3, G(u8, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_8089160: 08089160-0808917C THUMB, bn6f asm23.s:453
 *
 * Runs the camera and PET effect setup for the menu, loads the selected
 * entry's graphics, and sets the byte at the pointer returned in r5 to 4.
 * Returns 1, as the original leaves r0. */
static u32 setup_pet_effect_menu(u32 r1_in) {
    call_camera_writeUnk03_14_80301b2_result camera =
        call_camera_writeUnk03_14_80301b2(0, r1_in);

    /* The PET effect takes the camera's r2 result as its second argument. */
    call_doPETEffect_8033fc0(0, camera.r2);

    /* The entry graphics call returns the menu state pointer in r5. */
    call_submenu_loadSelectedEntryGfx_result gfx = call_submenu_loadSelectedEntryGfx(0);
    *gfx.r5 = 4;

    return 1;
}

Next sub_8089160(void) {
    R0 = setup_pet_effect_menu(R1);
    RETURN_TO_CALLER();
}

/* ── sub_808917C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_GetCameraXYZ_result;
/* register form: generated wrapper: GetCameraXYZ has no typed C interface yet */
static inline call_GetCameraXYZ_result call_GetCameraXYZ(void) {
    GUEST_CALL(GetCameraXYZ);
    return (call_GetCameraXYZ_result){ R0, R1, R2 };
}

typedef struct { u32 r4, r7, r8, r9; bool z, n; } call_sub_80303FC_result;
/* register form: generated wrapper: sub_80303FC has no typed C interface yet */
static inline call_sub_80303FC_result call_sub_80303FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_80303FC);
    return (call_sub_80303FC_result){ R4, R7, R8, R9, ZERO_FLAG(), NEGATIVE_FLAG() };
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

typedef struct { u32 r3, r7; } call_sprite_queueIndexedOamEntry_result;
/* register form: generated wrapper: sprite_queueIndexedOamEntry has no typed C interface yet */
static inline call_sprite_queueIndexedOamEntry_result call_sprite_queueIndexedOamEntry(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_queueIndexedOamEntry);
    return (call_sprite_queueIndexedOamEntry_result){ R3, R7 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_runFrameAlternatingLists_result;
/* register form: generated wrapper: sprite_runFrameAlternatingLists has no typed C interface yet */
static inline call_sprite_runFrameAlternatingLists_result call_sprite_runFrameAlternatingLists(void) {
    GUEST_CALL(sprite_runFrameAlternatingLists);
    return (call_sprite_runFrameAlternatingLists_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3; u8 *r5; u32 r10; bool c, v; } call_PlaySoundEffect_result_sub_808917C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_808917C call_PlaySoundEffect_sub_808917C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_808917C){ R1, R2, R3, G(u8, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    CAMERA_KEY_B          = 0x0002,  /* held: scroll faster */
    CAMERA_KEY_L          = 0x0200,  /* pressed: leave camera scrolling */
    CAMERA_DIRECTIONS     = 8,
    CAMERA_FAST_STEPS     = 0x10,    /* byte offset of the fast step set in the step table */
    CAMERA_STATE_EXIT     = 8
};

/* Let the D-pad move the camera (B speeds it up). L leaves this mode.
 * state is the address of the caller's state byte. Always returns 1. */
/* register form: the candidate camera position is a 3-word buffer on the guest
 * stack, whose guest address is passed to sub_80303FC. Also, the callees can
 * leave r1-r4 and r7 as they got them, and those values are visible afterwards,
 * so they are set here as the original has them at each call. */
static u32 update_camera_scroll(u32 soundArg, u32 state) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    u32 savedR7 = R7;
    Rec_update_camera_scroll_joypad *joypad = G(Rec_update_camera_scroll_joypad, LD32(A_eToolkit + oToolkit_JoypadPtr));

    if (LD16((u32)(uintptr_t)joypad + 2) & CAMERA_KEY_L) {
        R1 = CAMERA_KEY_L;
        call_PlaySoundEffect_result_sub_808917C sound = call_PlaySoundEffect_sub_808917C(SOUND_EXIT_SUBMENU, soundArg);
        ST8((u32)(uintptr_t)sound.r5, CAMERA_STATE_EXIT);
        R5 = savedR5;
        return 1;
    }

    u32 heldKeys = LD16((u32)(uintptr_t)joypad);
    u32 directionKeys = 0;
    u32 direction;

    /* Find the held D-pad direction; diagonals are listed first. */
    for (direction = 0; direction < CAMERA_DIRECTIONS; direction++) {
        directionKeys = LD8(A_byte_8089208 + direction);
        if ((heldKeys & directionKeys) == directionKeys)
            break;
    }

    if (direction < CAMERA_DIRECTIONS) {
        u32 speedOffset = (heldKeys & CAMERA_KEY_B) ? CAMERA_FAST_STEPS : 0;
        call_GetCameraXYZ_result camera = call_GetCameraXYZ();

        /* Each table entry is a signed (x, y) step in whole units; positions are 16.16. */
        Rec_update_camera_scroll_step *step = G(Rec_update_camera_scroll_step, A_off_8089214 + (direction << 1) + speedOffset);
        u32 stepX = (u32)LDS8((u32)(uintptr_t)step) << 16;
        u32 stepY = (u32)LDS8((u32)(uintptr_t)step + 1) << 16;
        u32 newX = camera.r0 + stepX;
        u32 newY = camera.r1 + stepY;

        SP -= 0xC;
        ST32(SP, newX);
        ST32(SP + 4, newY);
        ST32(SP + 8, camera.r2);

        R1 = newY;
        R2 = camera.r2;
        R3 = (u32)(uintptr_t)step;
        R4 = direction;
        R7 = stepY;
        call_sub_80303FC_result check = call_sub_80303FC(SP);

        /* Move the camera if the new position passes the check,
         * otherwise queue the sprite for this direction. */
        if (check.z)
            call_SetCameraXYZ(LD32(SP), LD32(SP + 4), LD32(SP + 8));
        else
            call_sprite_queueIndexedOamEntry(check.r4);

        SP += 0xC;
    } else {
        /* No direction held: leave what the search loop left behind. */
        R1 = heldKeys & directionKeys;
        R2 = directionKeys;
        R3 = A_byte_8089208;
    }

    call_sprite_runFrameAlternatingLists();
    R4 = savedR4;
    R7 = savedR7;
    return 1;
}

/* sub_808917C(r2 = passed to PlaySoundEffect, r5 = state address) -> r0 = 1 */
Next sub_808917C(void) {
    R0 = update_camera_scroll(R2, R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8089234 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_camera_targetPlayer_result;
/* register form: generated wrapper: camera_targetPlayer has no typed C interface yet */
static inline call_camera_targetPlayer_result call_camera_targetPlayer(void) {
    GUEST_CALL(camera_targetPlayer);
    return (call_camera_targetPlayer_result){ R2 };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_doPETEffect_8033fc0_result_sub_8089234;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result_sub_8089234 call_doPETEffect_8033fc0_sub_8089234(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result_sub_8089234){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Target the player with the camera, then trigger the PET effect with
 * r0 = 1 and the camera's r2 result. Returns 0 (the original's final
 * `mov r0, #0`). */
static u32 target_player_and_play_pet_effect(void) {
    call_camera_targetPlayer_result camera = call_camera_targetPlayer();
    call_doPETEffect_8033fc0_sub_8089234(1, camera.r2);
    return 0;
}

Next sub_8089234(void) {
    R0 = target_player_and_play_pet_effect();
    RETURN_TO_CALLER();
}

/* ── submenu_loadSelectedEntryGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_CopyWords_result_submenu_loadSelectedEntryGfx;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_submenu_loadSelectedEntryGfx call_CopyWords_submenu_loadSelectedEntryGfx(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_submenu_loadSelectedEntryGfx){ R1, R2, R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_decompAndCopyData_result_submenu_loadSelectedEntryGfx;
/* register form: generated wrapper: decompAndCopyData has no typed C interface yet */
static inline call_decompAndCopyData_result_submenu_loadSelectedEntryGfx call_decompAndCopyData_submenu_loadSelectedEntryGfx(u32 r0) {
    R0 = r0;
    GUEST_CALL(decompAndCopyData);
    return (call_decompAndCopyData_result_submenu_loadSelectedEntryGfx){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlaySoundEffect_result_submenu_loadSelectedEntryGfx;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_loadSelectedEntryGfx call_PlaySoundEffect_submenu_loadSelectedEntryGfx(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_loadSelectedEntryGfx){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* submenu_loadSelectedEntryGfx: 08089244-08089280 THUMB, bn6f asm23.s:571 */

/* Registers the function leaves behind after its last call. */
typedef struct {
    u32 r1, r2, r3, r10;
} SelectedEntryGfxRegs;

/* Copy the 0x20-word graphics block for the selected menu entry into the
 * decompression work buffer, decompress the menu graphics, then play the
 * menu cursor-move sound. */
static SelectedEntryGfxRegs load_selected_entry_gfx(u32 entryIndex) {
    u32 srcBlock = (entryIndex << 5) + A_byte_87DE44C;

    call_CopyWords_submenu_loadSelectedEntryGfx(srcBlock, A_gfxDecompressWorkBuffer, 0x20);

    call_decompAndCopyData_result_submenu_loadSelectedEntryGfx decomp = call_decompAndCopyData_submenu_loadSelectedEntryGfx(A_byte_8089268);

    /* The sound call's r2 argument is whatever decompAndCopyData left in r2. */
    call_PlaySoundEffect_result_submenu_loadSelectedEntryGfx sound = call_PlaySoundEffect_submenu_loadSelectedEntryGfx(SOUND_MENU_CUR_MOVE, decomp.r2);

    SelectedEntryGfxRegs regs;
    /* PlaySoundEffect preserves r1 and r3, so they still hold the values
     * decompAndCopyData left in them. */
    regs.r1 = decomp.r1;
    regs.r2 = sound.r2;
    regs.r3 = decomp.r3;
    regs.r10 = sound.r10;
    return regs;
}

/* submenu_loadSelectedEntryGfx(r0 = entry index) -> r1 r2 r3 r10, flags c v */
Next submenu_loadSelectedEntryGfx(void) {
    /* The c and v flags come from the sound call's wrapper and are left untouched here. */
    SelectedEntryGfxRegs regs = load_selected_entry_gfx(R0);
    R1 = regs.r1;
    R2 = regs.r2;
    R3 = regs.r3;
    R10 = regs.r10;
    RETURN_TO_CALLER();
}

/* ── sprite_runFrameAlternatingLists ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_scriptListRun_8001158_result;
/* register form: generated wrapper: scriptListRun_8001158 has no typed C interface yet */
static inline call_scriptListRun_8001158_result call_scriptListRun_8001158(u32 r0) {
    R0 = r0;
    GUEST_CALL(scriptListRun_8001158);
    return (call_scriptListRun_8001158_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for a CMP a, b that leave the given carry and overflow flags.
 * Only C and V are reproduced here; N and Z are outside the contract. */
typedef struct {
    u32 a;
    u32 b;
} CmpOperands_sprite_runFrameAlternatingLists;

static CmpOperands_sprite_runFrameAlternatingLists cmp_operands_for_carry_overflow(bool carry, bool overflow) {
    CmpOperands_sprite_runFrameAlternatingLists ops;
    if (carry) {
        if (overflow) {
            ops.a = 0x80000000u; ops.b = 0x00000001u;   /* C=1, V=1 */
        } else {
            ops.a = 0x00000001u; ops.b = 0x00000000u;   /* C=1, V=0 */
        }
    } else {
        if (overflow) {
            ops.a = 0x7FFFFFFFu; ops.b = 0xFFFFFFFFu;   /* C=0, V=1 */
        } else {
            ops.a = 0x00000000u; ops.b = 0x00000001u;   /* C=0, V=0 */
        }
    }
    return ops;
}

/* Pick the frame's sprite list (first list if the frame index is below 8),
 * run it, then run the fixed trailing list. Returns the flags of the last run. */
static CmpOperands_sprite_runFrameAlternatingLists run_alternating_lists(void) {
    u16 *frame_ptr = G(u16, eToolkit.CurFramePtr);
    u32 frame_index = *frame_ptr & 0x1F;

    u32 first_list = A_byte_80892A4;
    if (frame_index < 8)
        first_list = A_byte_80892F4;

    call_scriptListRun_8001158(first_list);

    call_scriptListRun_8001158_result last = call_scriptListRun_8001158(A_byte_8089344);
    return cmp_operands_for_carry_overflow(last.c, last.v);
}

Next sprite_runFrameAlternatingLists(void) {
    CmpOperands_sprite_runFrameAlternatingLists ops = run_alternating_lists();
    SET_FLAGS_CMP(ops.a, ops.b);
    RETURN_TO_CALLER();
}

/* ── t4_mapEnterSetupObjectsAndFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){ R1, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r7, r8, r9, r10, r11, r12; } call_mapObject_spawnMapObjectsForMap_result;
/* register form: generated wrapper: mapObject_spawnMapObjectsForMap has no typed C interface yet */
static inline call_mapObject_spawnMapObjectsForMap_result call_mapObject_spawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    GUEST_CALL(mapObject_spawnMapObjectsForMap);
    return (call_mapObject_spawnMapObjectsForMap_result){ R2, R4, R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result_t4_mapEnterSetupObjectsAndFlags;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_t4_mapEnterSetupObjectsAndFlags call_TestEventFlagFromImmediate_t4_mapEnterSetupObjectsAndFlags(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_t4_mapEnterSetupObjectsAndFlags){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void spawn_selected_object_list(u32 list_index, u32 spawn_arg);
/* generated wrapper: battle_spawnObjectListByIndex_8035450 calls its typed function spawn_selected_object_list directly (C values, no guest registers) */
static inline void call_battle_spawnObjectListByIndex_8035450(u32 list_index, u32 spawn_arg) {
    spawn_selected_object_list(list_index, spawn_arg);
}

/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate_t4_mapEnterSetupObjectsAndFlags(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

typedef struct { u32 r1, r2, r3, r8, r9, r10, r11, r12; bool c, v; } call_soulWeapons_apply_8142510_result;
/* register form: generated wrapper: soulWeapons_apply_8142510 has no typed C interface yet */
static inline call_soulWeapons_apply_8142510_result call_soulWeapons_apply_8142510(void) {
    GUEST_CALL(soulWeapons_apply_8142510);
    return (call_soulWeapons_apply_8142510_result){ R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

static u32 setup_map_objects_and_flags(u32 mapContext) {
    call_FreeAllObjectsOfSpecifiedTypes(0x20);
    call_mapObject_spawnMapObjectsForMap(mapContext);

    /* Spawn the extra objects for this map according to event progress. */
    GameState *mapState = eToolkit.GameStatePtr;
    if (mapState->MapId == 0x290 && mapState->GameProgress == 0x23) {
        if (call_TestEventFlagFromImmediate_t4_mapEnterSetupObjectsAndFlags(6, 0x16).z) {
            call_battle_spawnObjectListByIndex_8035450(0, mapContext);
        } else if (call_TestEventFlagFromImmediate_t4_mapEnterSetupObjectsAndFlags(6, 0x1A).z) {
            call_battle_spawnObjectListByIndex_8035450(1, mapContext);
        }
    }

    call_SetEventFlagFromImmediate_t4_mapEnterSetupObjectsAndFlags(7, 0x40);
    call_soulWeapons_apply_8142510();
    return 0;
}

Next t4_mapEnterSetupObjectsAndFlags(void) {
    R0 = setup_map_objects_and_flags(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_runUpdateJumpTable_80895A8 ── */
/* Each object's state byte indexes a table of 32-bit handler addresses. The
 * original adds the raw state byte to the table base, not a scaled index,
 * so the same offset is kept here. */
#define BATTLE_OBJECT_SUBSTATE_OFFSET 0x70

/* Calls one update handler through its code address. The handler gets
 * r0 = its table entry, r1 = the jump table base, and r7 = the object's
 * sub-struct. r7 is restored afterwards, as the original's pop does.
 * Returns the handler's r0.
 * register form: the handler is reached through a code address and reads
 * its sub-struct and table base from r7 and r1, so those are set directly. */
static u32 call_update_handler(u32 handler, u32 substate) {
    u32 saved_r7 = R7;
    R0 = handler;
    R1 = A_jt_80895C0;
    R7 = substate;
    GUEST_CALL_ADDR(handler);
    R7 = saved_r7;
    return R0;
}

/* Runs the update handler selected by the object's state byte.
 * Returns the handler's result, which sets the flags for the caller. */
static u32 battleObject_runUpdate(u8 *object) {
    u8 state = *object;
    u32 handler = jt_80895C0[state / sizeof(*jt_80895C0)];
    return call_update_handler(handler, (uintptr_t)object + BATTLE_OBJECT_SUBSTATE_OFFSET);
}

Next battleObject_runUpdateJumpTable_80895A8(void) {
    u32 result = battleObject_runUpdate(G(u8, R5));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── owPlayer_beastOutFacingStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r5, r7; bool z, n; } call_e_scenarioEffectStateCountersAnySet_result_owPlayer_beastOutFacingStep;
/* register form: generated wrapper: e_scenarioEffectStateCountersAnySet has no typed C interface yet */
static inline call_e_scenarioEffectStateCountersAnySet_result_owPlayer_beastOutFacingStep call_e_scenarioEffectStateCountersAnySet_owPlayer_beastOutFacingStep(void) {
    GUEST_CALL(e_scenarioEffectStateCountersAnySet);
    return (call_e_scenarioEffectStateCountersAnySet_result_owPlayer_beastOutFacingStep){ R1, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; } call_SetOWPlayerFacingDirection_result_owPlayer_beastOutFacingStep;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result_owPlayer_beastOutFacingStep call_SetOWPlayerFacingDirection_owPlayer_beastOutFacingStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result_owPlayer_beastOutFacingStep){ R3 };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_owPlayer_beastOutFacingStep(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owPlayer_beastOutFacingStep(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_owPlayer_beastOutFacingStep(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

u32 select_soul_weapon_cursor_dir(void);
/* generated wrapper: selectSoulWeaponCursorDir calls its typed function select_soul_weapon_cursor_dir directly (C values, no guest registers) */
static inline u32 call_selectSoulWeaponCursorDir(void) {
    return select_soul_weapon_cursor_dir();
}

u32 get_player_coords_and_process(void);
/* generated wrapper: ow_getPlayerTileMapIndex_8142990 calls its typed function get_player_coords_and_process directly (C values, no guest registers) */
static inline u32 call_ow_getPlayerTileMapIndex_8142990(void) {
    return get_player_coords_and_process();
}

typedef struct { u32 r0, r5; } call_getSoulWeaponCursorDir8_result;
/* register form: generated wrapper: getSoulWeaponCursorDir8 has no typed C interface yet */
static inline call_getSoulWeaponCursorDir8_result call_getSoulWeaponCursorDir8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getSoulWeaponCursorDir8);
    return (call_getSoulWeaponCursorDir8_result){ R0, R5 };
}

typedef struct { u32 r1, r2, r3, r5; } call_battle_initBeastSpAIChipQueues_result;
/* register form: generated wrapper: battle_initBeastSpAIChipQueues has no typed C interface yet */
static inline call_battle_initBeastSpAIChipQueues_result call_battle_initBeastSpAIChipQueues(void) {
    GUEST_CALL(battle_initBeastSpAIChipQueues);
    return (call_battle_initBeastSpAIChipQueues_result){ R1, R2, R3, R5 };
}

void set_scenario_effect_state_b(u8 value);
/* generated wrapper: e_setScenarioEffectStateB calls its typed function set_scenario_effect_state_b directly (C values, no guest registers) */
static inline void call_e_setScenarioEffectStateB_owPlayer_beastOutFacingStep(u32 value) {
    set_scenario_effect_state_b((u8)value);
}

typedef struct { u32 r1, r2, r3, r5; } call_cutscene_startCameraScript_result_owPlayer_beastOutFacingStep;
/* register form: generated wrapper: cutscene_startCameraScript has no typed C interface yet */
static inline call_cutscene_startCameraScript_result_owPlayer_beastOutFacingStep call_cutscene_startCameraScript_owPlayer_beastOutFacingStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(cutscene_startCameraScript);
    return (call_cutscene_startCameraScript_result_owPlayer_beastOutFacingStep){ R1, R2, R3, R5 };
}

/* Constants of the beast-out facing step. */
#define OW_BEAST_OUT_FACING_DIR   4     /* facing used on the fixed-facing path */
#define OW_BEAST_STATE_FIXED      0x74  /* state byte written on the fixed-facing path */
#define OW_BEAST_STATE_CURSOR     4     /* state byte written on the cursor-facing path */

/* Fixed-facing path: face the player at a constant direction, set the
 * animation and AI data, then mark the beast state. */
static void beast_out_fixed_facing(CutsceneState *state_ptr) {
    call_SetOWPlayerFacingDirection_owPlayer_beastOutFacingStep(OW_BEAST_OUT_FACING_DIR);
    u32 facing = call_GetOWPlayerFacingDirection_owPlayer_beastOutFacingStep();
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owPlayer_beastOutFacingStep(facing);
    call_ai_setAIDataUnk18_8089CB0_owPlayer_beastOutFacingStep(0, state_ptr);
    ST8(state_ptr, OW_BEAST_STATE_FIXED);
}

/* Cursor path: face the direction the soul-weapon cursor points, start the
 * beast animation and camera script, then mark the beast state.
 * The callees preserve r4-r7, so state_ptr stays valid for the whole path. */
static void beast_out_cursor_facing(u32 state_ptr) {
    u32 cursor_dir = call_selectSoulWeaponCursorDir();
    u32 tile_index = call_ow_getPlayerTileMapIndex_8142990();
    u32 facing_dir = call_getSoulWeaponCursorDir8(tile_index, cursor_dir).r0;
    call_SetOWPlayerFacingDirection_owPlayer_beastOutFacingStep(facing_dir);
    u32 facing = call_GetOWPlayerFacingDirection_owPlayer_beastOutFacingStep();
    /* Animation id for this facing, from the byte table. */
    u32 anim = byte_80896A8[facing];
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owPlayer_beastOutFacingStep(anim);
    call_battle_initBeastSpAIChipQueues();
    call_e_setScenarioEffectStateB_owPlayer_beastOutFacingStep(0);
    call_cutscene_startCameraScript_owPlayer_beastOutFacingStep(state_ptr);
    ST8(state_ptr, OW_BEAST_STATE_CURSOR);
}

/* Picks the path from the scenario check (bne: Z clear takes the cursor path).
 * Always returns 1, which the original leaves in r0. */
static u32 beast_out_facing_step(CutsceneState *state_ptr) {
    call_e_scenarioEffectStateCountersAnySet_result_owPlayer_beastOutFacingStep scen = call_e_scenarioEffectStateCountersAnySet_owPlayer_beastOutFacingStep();
    if (scen.z)
        beast_out_fixed_facing(state_ptr);
    else
        beast_out_cursor_facing((uintptr_t)state_ptr);
    return 1;
}

/* owPlayer_beastOutFacingStep: 0808964C
 * Entry r5 is the beast state byte pointer. r1-r3 are left by the last callee. */
Next owPlayer_beastOutFacingStep(void) {
    R0 = beast_out_facing_step(G(CutsceneState, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80896B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; } call_sub_8089CF8_result;
/* register form: generated wrapper: ow_allocateThreeMapObjects_8089CF8 has no typed C interface yet */
static inline call_sub_8089CF8_result call_sub_8089CF8(u32 r1, u32 r2, u32 r3, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R7 = r7;
    GUEST_CALL(ow_allocateThreeMapObjects_8089CF8);
    return (call_sub_8089CF8_result){ R1, R2, R3, R5 };
}

/* Result of the helper: the three argument registers the caller gets back. */
typedef struct {
    u32 r1, r2, r3;
} RegTriple;

/* If the byte at [obj+0x13] is zero, run the ow_allocateThreeMapObjects_8089CF8 step, then mark the
 * object with state 0xC (the byte at [obj] is written through the object pointer
 * that the callee returns in r5). Otherwise leave everything as it is.
 * The r1..r3 values are the callee's results when the step runs, and the
 * inputs when it does not. */
static RegTriple update_object_if_idle(u32 r1, u32 r2, u32 r3, CutsceneState *obj, u32 r7) {
    RegTriple out = { r1, r2, r3 };

    if (obj->CutsceneCameraScriptActive == 0) {
        call_sub_8089CF8_result step = call_sub_8089CF8(r1, r2, r3, r7);
        ST8(step.r5, 0xC);
        out.r1 = step.r1;
        out.r2 = step.r2;
        out.r3 = step.r3;
    }
    return out;
}

/* sub_80896B0(r1, r2, r3, r5, r7) -> r0 = 1, r1..r3 as described above */
Next sub_80896B0(void) {
    RegTriple out = update_object_if_idle(R1, R2, R3, G(CutsceneState, R5), R7);
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── sub_80896C4 ── */
/* sub_80896C4(r5 = object) -> r0 = 1, with N/Z set from that 1.
 * If the byte at object+0x13 is zero, the object's state byte (+0) is set to 0xC. */
static u32 update_state_if_idle(Rec_update_state_if_idle_object *object) {
    if (object->unk_13 == 0) {
        object->unk_00 = 0xC;
    }
    return 1;
}

/* sub_80896C4: r5 = object; returns r0 = 1 and sets N/Z from it (MOV r0, #1). */
Next sub_80896C4(void) {
    R0 = update_state_if_idle(G(Rec_update_state_if_idle_object, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_scenarioEffectInputStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 action, temp1, temp2, temp3, stateObject, mapObjectTrio, toolkit; bool z, n; } call_battleObject_scenarioEffectInputHandler_8089704_result;
u32 handle_scenario_effect_input(Toolkit *toolkit, u32 buttonInput);
/* register form: generated wrapper: battleObject_scenarioEffectInputHandler_8089704 runs its typed function handle_scenario_effect_input directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_scenarioEffectInputHandler_8089704_result call_battleObject_scenarioEffectInputHandler_8089704(u32 r2) {
    R2 = r2;
    R0 = handle_scenario_effect_input(G(Toolkit, R10), R2);
    SET_FLAGS_NZ(R0);
    return (call_battleObject_scenarioEffectInputHandler_8089704_result){ R0, R1, R2, R3, R5, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void start_cutscene_script(CutsceneState *cameraState, u32 mapObjectTrio);
/* generated wrapper: camera_startCutsceneScript calls its typed function start_cutscene_script directly (C values, no guest registers) */
static inline void call_camera_startCutsceneScript(CutsceneState *cameraState, u32 mapObjectTrio) {
    start_cutscene_script(cameraState, mapObjectTrio);
}

typedef struct { u32 scratch1, scratch2, scratch3, stateObject; } call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result_battle_scenarioEffectInputStep;
CutsceneState *clear_entry_and_make_unscalable(u32 index, CutsceneState *saved_r5);
/* register form: generated wrapper: battle_clearEntryFlagAndMakeUnscalable_80468EC runs its typed function clear_entry_and_make_unscalable directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result_battle_scenarioEffectInputStep call_battle_clearEntryFlagAndMakeUnscalable_80468EC_battle_scenarioEffectInputStep(u32 r0) {
    R0 = r0;
    R5 = (u32)(uintptr_t)clear_entry_and_make_unscalable(R0, G(CutsceneState, R5));
    return (call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result_battle_scenarioEffectInputStep){ R1, R2, R3, R5 };
}

void start_cutscene_camera_script(void);
/* generated wrapper: cutscene_startCameraScript calls its typed function start_cutscene_camera_script directly (C values, no guest registers) */
static inline void call_cutscene_startCameraScript(u32 unused_r5) {
    start_cutscene_camera_script();
}

/* battle_scenarioEffectInputStep: 080896D4-08089704 THUMB, bn6f asm23.s:949
 *
 * Runs the scenario-effect input handler and dispatches on its action code:
 *   Z set (no input)       -> nothing
 *   action 1               -> start the cutscene camera script
 *   action 2               -> set the state byte to 0x10
 *   anything else          -> start the cutscene script, clear the entry flag,
 *                             and set the state byte to 0x18
 * The state object comes back from the handler, and the later calls and the
 * store use the values the callees left behind.
 */
static void scenario_effect_input_step(u32 buttonInput) {
    call_battleObject_scenarioEffectInputHandler_8089704_result handler =
        call_battleObject_scenarioEffectInputHandler_8089704(buttonInput);

    if (handler.z)
        return;

    if (handler.action == 1) {
        call_cutscene_startCameraScript(handler.stateObject);
        return;
    }

    if (handler.action == 2) {
        ST8(handler.stateObject, 0x10);
        return;
    }

    call_camera_startCutsceneScript(G(CutsceneState, handler.stateObject), handler.mapObjectTrio);
    call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result_battle_scenarioEffectInputStep cleared =
        call_battle_clearEntryFlagAndMakeUnscalable_80468EC_battle_scenarioEffectInputStep(1);
    ST8(cleared.stateObject, 0x18);
}

/* battle_scenarioEffectInputStep(r2) -> r0 = 1 always; r5 and r7 are restored to their entry values */
Next battle_scenarioEffectInputStep(void) {
    u32 entryR5 = R5;
    u32 entryR7 = R7;
    scenario_effect_input_step(R2);
    R5 = entryR5;
    R7 = entryR7;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── battleObject_scenarioEffectInputHandler_8089704 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_scenario_effect_state_byte(void);
/* generated wrapper: battle_getScenarioEffectStateField_81421D0 calls its typed function read_scenario_effect_state_byte directly (C values, no guest registers) */
static inline u32 call_battle_getScenarioEffectStateField_81421D0_battleObject_scenarioEffectInputHandler_8089704(void) {
    return read_scenario_effect_state_byte();
}

u32 read_scenario_effect_byte(u8 *effect_state_address);
typedef struct { u32 result; bool z; } call_battle_checkScenarioEffectActive_8142190_result;
/* generated wrapper: battle_checkScenarioEffectActive_8142190 calls its typed function read_scenario_effect_byte directly (C values, no guest registers) */
static inline call_battle_checkScenarioEffectActive_8142190_result call_battle_checkScenarioEffectActive_8142190(u32 r0) {
    u32 result = read_scenario_effect_byte(G(u8, A_eScenarioEffectState2000780 + 0x10 + r0));
    return (call_battle_checkScenarioEffectActive_8142190_result){ result, result == 0 };
}

typedef struct { u32 r2, r3, r4; bool z, n; } call_sub_8142A84_result;
/* register form: generated wrapper: ow_countPanelChipsAtPlayerPos_8142A84 has no typed C interface yet */
static inline call_sub_8142A84_result call_sub_8142A84(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_countPanelChipsAtPlayerPos_8142A84);
    return (call_sub_8142A84_result){ R2, R3, R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleObject_scenarioEffectInputHandler_8089704;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_scenarioEffectInputHandler_8089704 call_PlaySoundEffect_battleObject_scenarioEffectInputHandler_8089704(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_scenarioEffectInputHandler_8089704){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

void set_scenario_effect_state_b(u8 value);
/* generated wrapper: e_setScenarioEffectStateB calls its typed function set_scenario_effect_state_b directly (C values, no guest registers) */
static inline void call_e_setScenarioEffectStateB(u32 value) {
    set_scenario_effect_state_b((u8)value);
}

/* Handle one frame of the scenario-effect selection input during battle.
 *
 * Reads the joypad held-button word (offset +2) and shoulder word (offset +4) from
 * the toolkit's joypad pointer.  Dispatches:
 *   A (0x1):  attempt to advance the effect sub-state; on failure play CANT_JACK_IN,
 *             on success play SELECT; ow_countPanelChipsAtPlayerPos_8142A84 gates whether the advance is allowed.
 *   B (0x2):  play UNSELECT.
 *   L (0x40): play 0x66, cycle the effect state backward (0→3 wrap).
 *   R (0x80): play UNK_66, cycle the effect state forward (3→0 wrap).
 *
 * Returns an action code: 0 = nothing / blocked, 1 = shoulder cycled,
 * 2 = A advanced, 3 = B unselected.  The caller tests Z on the return. */
u32 handle_scenario_effect_input(Toolkit *toolkit, u32 r2) {
    Joypad *joypad = toolkit->JoypadPtr;
    u16 held   = joypad->Pressed;

    /* A button */
    if (held & 1) {
        u32 state = call_battle_getScenarioEffectStateField_81421D0_battleObject_scenarioEffectInputHandler_8089704();
        call_battle_checkScenarioEffectActive_8142190_result act =
            call_battle_checkScenarioEffectActive_8142190(state);

        if (act.z) {
            /* No active effect to jack into */
            call_PlaySoundEffect_battleObject_scenarioEffectInputHandler_8089704(SOUND_CANT_JACK_IN, r2);
            return 0;
        }

        call_sub_8142A84_result gate = call_sub_8142A84(act.result);
        if (gate.z) {
            /* Advance not allowed this frame */
            return 0;
        }

        call_PlaySoundEffect_battleObject_scenarioEffectInputHandler_8089704(SOUND_SELECT_67, gate.r2);
        return 2;
    }

    /* B button */
    if (held & 2) {
        call_PlaySoundEffect_battleObject_scenarioEffectInputHandler_8089704(SOUND_UNSELECT_68, r2);
        return 3;
    }

    /* Shoulder buttons (separate joypad word at offset +4) */
    u16 shoulder = joypad->LowSensitivityHeld;

    if (shoulder & 0x40) {
        /* L: cycle backward with wrap 0→3 */
        call_PlaySoundEffect_battleObject_scenarioEffectInputHandler_8089704(0x66, r2);
        u32 cur = call_battle_getScenarioEffectStateField_81421D0_battleObject_scenarioEffectInputHandler_8089704();
        s32 dec = cur - 1;
        if (dec < 0)
            dec = 3;
        call_e_setScenarioEffectStateB(dec);
        return 1;
    }

    if (shoulder & 0x80) {
        /* R: cycle forward with wrap 3→0 */
        call_PlaySoundEffect_battleObject_scenarioEffectInputHandler_8089704(SOUND_UNK_66, r2);
        u32 cur = call_battle_getScenarioEffectStateField_81421D0_battleObject_scenarioEffectInputHandler_8089704();
        u32 inc = cur + 1;
        if ((s32)inc >= 4)
            inc = 0;
        call_e_setScenarioEffectStateB(inc);
        return 1;
    }

    return 0;
}

/* battleObject_scenarioEffectInputHandler_8089704
 * (r2 = sound param, r10 = toolkit ptr, lr = return addr) -> r0, nz
 *  r2 r3 r5 r7 r10 outputs are left by callee wrappers. */
Next battleObject_scenarioEffectInputHandler_8089704(void) {
    R0 = handle_scenario_effect_input(G(Toolkit, R10), R2);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_startChatScriptAtScenarioState2_8089792 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_sub_81421D0_result;
/* register form: generated wrapper: battle_getScenarioEffectStateField_81421D0 has no typed C interface yet */
static inline call_sub_81421D0_result call_sub_81421D0(void) {
    GUEST_CALL(battle_getScenarioEffectStateField_81421D0);
    return (call_sub_81421D0_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_sub_8089CA4_result_sub_8089792;
/* register form: generated wrapper: ai_runChatScript has no typed C interface yet */
static inline call_sub_8089CA4_result_sub_8089792 call_sub_8089CA4_sub_8089792(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ai_runChatScript);
    return (call_sub_8089CA4_result_sub_8089792){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_startChatScriptAtScenarioState2_8089792 -- runs battle_getScenarioEffectStateField_81421D0, passes its result (+2) and its r5 to
 * ai_runChatScript, then stores the marker byte 0x14 at the address ai_runChatScript
 * leaves in r5. Returns 1 in r0; r2/r3 are simply whatever ai_runChatScript left
 * behind. r4-r7 must be preserved: battle_getScenarioEffectStateField_81421D0 clobbers them, and the
 * original pushes/pops them around the calls, so the entry values are handed
 * through and written back by the adapter. */
typedef struct {
    u32 r0;
    u32 r4, r5, r6, r7;
} sub_8089792_out;

static sub_8089792_out sub_8089792_body(u32 r4, u32 r5, u32 r6, u32 r7)
{
    /* First helper produces a value in r0 and the r5 the second one wants. */
    call_sub_81421D0_result setup = call_sub_81421D0();

    /* Second helper resolves the target (r0 = setup value + 2, r5 = setup r5;
     * r10 passes through untouched inside the wrapper). */
    call_sub_8089CA4_result_sub_8089792 target = call_sub_8089CA4_sub_8089792(setup.r0 + 2, setup.r5);

    /* Store the marker byte 0x14 at the address the helper returned in r5. */
    ST8(target.r5, 0x14);

    sub_8089792_out out;
    out.r0 = 1;                 /* the function's return value */
    out.r4 = r4;                /* preserved saved registers */
    out.r5 = r5;
    out.r6 = r6;
    out.r7 = r7;
    return out;
}

/* inputs: r5 r10 lr; outputs: r0 r2 r3; preserved: r4-r7.
 * r2/r3 are left in place by the call_sub_8089CA4_sub_8089792 wrapper, so the adapter
 * does not touch them; it only writes r0 and restores r4-r7. */
Next ai_startChatScriptAtScenarioState2_8089792(void) {
    sub_8089792_out out = sub_8089792_body(R4, R5, R6, R7);
    R0 = out.r0;
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOut_checkOrInit_80897A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battleObject_beastOut_checkOrInit_80897A6(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

typedef struct { u32 r1, r2, r3, r5; } call_battle_initBeastSpAIChipQueues_result_battleObject_beastOut_checkOrInit_80897A6;
/* register form: generated wrapper: battle_initBeastSpAIChipQueues has no typed C interface yet */
static inline call_battle_initBeastSpAIChipQueues_result_battleObject_beastOut_checkOrInit_80897A6 call_battle_initBeastSpAIChipQueues_battleObject_beastOut_checkOrInit_80897A6(void) {
    GUEST_CALL(battle_initBeastSpAIChipQueues);
    return (call_battle_initBeastSpAIChipQueues_result_battleObject_beastOut_checkOrInit_80897A6){ R1, R2, R3, R5 };
}

typedef struct { u32 r5; } call_ow_freeMapObjectTrio_result_battleObject_beastOut_checkOrInit_80897A6;
/* register form: generated wrapper: ow_freeMapObjectTrio has no typed C interface yet */
static inline call_ow_freeMapObjectTrio_result_battleObject_beastOut_checkOrInit_80897A6 call_ow_freeMapObjectTrio_battleObject_beastOut_checkOrInit_80897A6(u32 r7) {
    R7 = r7;
    GUEST_CALL(ow_freeMapObjectTrio);
    return (call_ow_freeMapObjectTrio_result_battleObject_beastOut_checkOrInit_80897A6){ R5 };
}

u32 read_scenario_effect_state_byte(void);
/* generated wrapper: battle_getScenarioEffectStateField_81421D0 calls its typed function read_scenario_effect_state_byte directly (C values, no guest registers) */
static inline u32 call_battle_getScenarioEffectStateField_81421D0(void) {
    return read_scenario_effect_state_byte();
}

typedef struct { u32 r2, r5; } call_battleObject_beastOutTickCountdown_81421B2_result;
/* register form: generated wrapper: battleObject_beastOutTickCountdown_81421B2 has no typed C interface yet */
static inline call_battleObject_beastOutTickCountdown_81421B2_result call_battleObject_beastOutTickCountdown_81421B2(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_beastOutTickCountdown_81421B2);
    return (call_battleObject_beastOutTickCountdown_81421B2_result){ R2, R5 };
}

typedef struct { u32 r1, r2, r3, r5; } call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result;
/* register form: generated wrapper: battle_clearEntryFlagAndMakeUnscalable_80468EC has no typed C interface yet */
static inline call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result call_battle_clearEntryFlagAndMakeUnscalable_80468EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearEntryFlagAndMakeUnscalable_80468EC);
    return (call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result){ R1, R2, R3, R5 };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_battleObject_beastOut_checkOrInit_80897A6(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

static u32 check_or_init_beast_out(CutsceneState *battleObject, u32 mapObjectTrio) {
    /* Wait until the object and chatbox allow Beast Out to proceed. */
    if (battleObject->CutsceneCameraScriptActive != 0)
        return 1;
    if (!call_chatbox_mask_eFlags2009F38_battleObject_beastOut_checkOrInit_80897A6(0x80))
        return 1;

    if (call_chatbox_GetState_8045F4C() != 0) {
        call_battle_initBeastSpAIChipQueues_battleObject_beastOut_checkOrInit_80897A6();
        ST8(battleObject, 0x0C);
    } else {
        /* Advance the Beast Out countdown and update the AI state. */
        call_ow_freeMapObjectTrio_battleObject_beastOut_checkOrInit_80897A6(mapObjectTrio);
        u32 effectState = call_battle_getScenarioEffectStateField_81421D0();
        call_battleObject_beastOutTickCountdown_81421B2(effectState);
        call_battle_clearEntryFlagAndMakeUnscalable_80468EC(1);
        call_ai_setAIDataUnk18_8089CB0_battleObject_beastOut_checkOrInit_80897A6(0x0A, battleObject);
        ST8(battleObject, 0x20);
    }

    return 1;
}

Next battleObject_beastOut_checkOrInit_80897A6(void) {
    R0 = check_or_init_beast_out(G(CutsceneState, R5), R7);
    RETURN_TO_CALLER();
}

/* ── battle_tickChipLockoutAndFade_80897E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 maskedFlags;
    bool z, n;
} call_chatbox_mask_eFlags2009F38_result_battle_tickChipLockoutAndFade_80897E8;

/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_battle_tickChipLockoutAndFade_80897E8 call_chatbox_mask_eFlags2009F38_battle_tickChipLockoutAndFade_80897E8(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_battle_tickChipLockoutAndFade_80897E8){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    bool z, n, c, v;
} call_battle_tickChipLockout_8089CB4_result_battle_tickChipLockoutAndFade_80897E8;

/* register form: generated wrapper: battle_tickChipLockout_8089CB4 has no typed C interface yet */
static inline call_battle_tickChipLockout_8089CB4_result_battle_tickChipLockoutAndFade_80897E8 call_battle_tickChipLockout_8089CB4_battle_tickChipLockoutAndFade_80897E8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickChipLockout_8089CB4);
    return (call_battle_tickChipLockout_8089CB4_result_battle_tickChipLockoutAndFade_80897E8){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 fadeLevel, fadeParams, fadeSlot; SubMenu *stateAddr;
    bool c, v;
} call_SetScreenFade_result;

/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHATBOX_BLOCK_FLAG       0x80
#define LOCKOUT_FADE_MODE        4
#define LOCKOUT_FADE_LEVEL       0xFF
#define LOCKOUT_STATE_VALUE      0x24

static void tick_lockout_and_fade(u32 state_addr) {
    /* Pause the chip lockout while the chatbox blocks battle progression. */
    if (!call_chatbox_mask_eFlags2009F38_battle_tickChipLockoutAndFade_80897E8(CHATBOX_BLOCK_FLAG).z)
        return;

    if (call_battle_tickChipLockout_8089CB4_battle_tickChipLockoutAndFade_80897E8(state_addr).z)
        return;

    /* Start the fade and advance the battle state when the lockout expires. */
    call_SetScreenFade_result fade = call_SetScreenFade(LOCKOUT_FADE_MODE, LOCKOUT_FADE_LEVEL);
    u8 *battle_state = (u8 *)(uintptr_t)fade.stateAddr;
    *battle_state = LOCKOUT_STATE_VALUE;
}

Next battle_tickChipLockoutAndFade_80897E8(void) {
    tick_lockout_and_fade(R5);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── battleObject_startFadeIfNoneActive_8089808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_8089808;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_8089808 call_IsScreenFadeActive_sub_8089808(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_8089808){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_8089808;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8089808 call_SetScreenFade_sub_8089808(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8089808){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_sub_8089808(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

/* battleObject_startFadeIfNoneActive_8089808: if no screen fade is running, start a 0x10-step fade,
 * queue AI data unit 0x18 with type 5, and set the byte at the object's
 * offset 0 to 0x28. Always returns 1 (the original sets r0 = 1 on both paths). */
static u32 start_fade_if_inactive(CutsceneState *objectPtr) {
    if (call_IsScreenFadeActive_sub_8089808().z)      /* Z set: a fade is already running */
        return 1;
    call_SetScreenFade_sub_8089808(0, 0x10);
    call_ai_setAIDataUnk18_8089CB0_sub_8089808(5, objectPtr);
    ST8(objectPtr, 0x28);
    return 1;
}

/* battleObject_startFadeIfNoneActive_8089808: r5 = object pointer -> r0 = 1 */
Next battleObject_startFadeIfNoneActive_8089808(void) {
    R0 = start_fade_if_inactive(G(CutsceneState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_chipLockoutExpiredSetState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 tick_chip_lockout(CutsceneState *obj);
/* generated wrapper: battle_tickChipLockout_8089CB4 calls its typed function tick_chip_lockout directly (C values, no guest registers) */
static inline bool call_battle_tickChipLockout_8089CB4(CutsceneState *obj) {
    u32 result = tick_chip_lockout(obj);
    return result == 0;
}

typedef struct { u32 scratch, cursor_arg_a, cursor_arg_b, battle_work, toolkit; } call_sub_8142BB6_result;
/* register form: generated wrapper: battle_tickSoulWeaponCursorSlots_8142BB6 has no typed C interface yet */
static inline call_sub_8142BB6_result call_sub_8142BB6(u32 r2, u32 r3) {
    R2 = r2;
    R3 = r3;
    GUEST_CALL(battle_tickSoulWeaponCursorSlots_8142BB6);
    return (call_sub_8142BB6_result){ R1, R2, R3, R5, R10 };
}

/* battle_chipLockoutExpiredSetState (0x08089826)
 * Ticks the chip-use lockout timer. If the tick reports Z set, nothing else happens.
 * Otherwise the soul weapon cursor slots are ticked and the battle work state byte is set.
 * The cursor tick keeps the battle work pointer unchanged, so the byte is written through the
 * same pointer the timer tick was given.
 * Always returns 1. */

#define CHIP_LOCKOUT_EXPIRED_STATE 0x2C

static u32 chip_lockout_expired_set_state(u32 cursor_arg_a, u32 cursor_arg_b, CutsceneState *battle_work, u8 *battle_state) {
    if (!call_battle_tickChipLockout_8089CB4(battle_work)) {
        call_sub_8142BB6(cursor_arg_a, cursor_arg_b);
        *battle_state = CHIP_LOCKOUT_EXPIRED_STATE;
    }
    return 1;
}

/* sub_8089826(r2, r3, r5) -> r0; r1, r2, r3 and r10 are left as the callees leave them */
Next battle_chipLockoutExpiredSetState(void) {
    R0 = chip_lockout_expired_set_state(R2, R3, G(CutsceneState, R5), G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initBeastOutAiTurn_808983A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r7; bool c, v; } call_battle_initAIChipQueueSlot3_result;
/* register form: generated wrapper: battle_initAIChipQueueSlot3 has no typed C interface yet */
static inline call_battle_initAIChipQueueSlot3_result call_battle_initAIChipQueueSlot3(void) {
    GUEST_CALL(battle_initAIChipQueueSlot3);
    return (call_battle_initAIChipQueueSlot3_result){ R1, R2, R3, R5, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 scenario_effect_is_active(void);
/* generated wrapper: battleScenarioEffect_isActive_814216E calls its typed function scenario_effect_is_active directly (C values, no guest registers) */
static inline u32 call_battleScenarioEffect_isActive_814216E_battle_initBeastOutAiTurn_808983A(void) {
    return scenario_effect_is_active();
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_battle_initBeastOutAiTurn_808983A(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

/* battle_initBeastOutAiTurn_808983A: 0808983A-0808985A THUMB, bn6f asm23.s:1165
 *
 * If the screen fade is not active, queue the AI chip slot, store whether a battle
 * scenario effect is running into the AI struct (+0xC), set the AI data unk18
 * parameter to 0x1E, and mark the turn state byte as 0x30. Always returns 1.
 */
#define BEAST_OUT_AI_UNK18_PARAM      0x1E
#define BEAST_OUT_TURN_STATE          0x30
#define AI_STRUCT_EFFECT_ACTIVE_OFF   0xC

static void battle_initBeastOutAiTurn(CutsceneState *turnStateAddr, Rec_battle_initBeastOutAiTurn_aiStructAddr *aiStructAddr) {
    /* beq: the fade check skips the whole setup when Z is set */
    if (call_IsScreenFadeActive().z)
        return;

    call_battle_initAIChipQueueSlot3();

    u32 effectActive = call_battleScenarioEffect_isActive_814216E_battle_initBeastOutAiTurn_808983A();
    aiStructAddr->unk_0C = effectActive;

    call_ai_setAIDataUnk18_8089CB0_battle_initBeastOutAiTurn_808983A(BEAST_OUT_AI_UNK18_PARAM, turnStateAddr);
    ST8(turnStateAddr, BEAST_OUT_TURN_STATE);
}

/* sub_808983A(r5 = turn state addr, r7 = AI struct addr) -> r0 = 1 */
Next battle_initBeastOutAiTurn_808983A(void) {
    battle_initBeastOutAiTurn(G(CutsceneState, R5), G(Rec_battle_initBeastOutAiTurn_aiStructAddr, R7));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── battle_tickBeastSp_808985A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 count_alive_actors_on_team(u32 team);
/* generated wrapper: battle_countAliveActorsOnTeam_8142C20 calls its typed function count_alive_actors_on_team directly (C values, no guest registers) */
static inline u32 call_battle_countAliveActorsOnTeam_8142C20(u32 team) {
    return count_alive_actors_on_team(team);
}

u32 scenario_effect_is_active(void);
/* generated wrapper: battleScenarioEffect_isActive_814216E calls its typed function scenario_effect_is_active directly (C values, no guest registers) */
static inline u32 call_battleScenarioEffect_isActive_814216E_battle_tickBeastSp_808985A(void) {
    return scenario_effect_is_active();
}

u32 tick_chip_lockout(CutsceneState *obj);
/* generated wrapper: battle_tickChipLockout_8089CB4 calls its typed function tick_chip_lockout directly (C values, no guest registers) */
static inline bool call_battle_tickChipLockout_8089CB4_battle_tickBeastSp_808985A(CutsceneState *obj) {
    u32 result = tick_chip_lockout(obj);
    return result == 0;
}

typedef struct { u32 r1, r2, r3, r5, r7; bool z, n; } call_sub_8142ADA_result;
/* register form: generated wrapper: ow_countEntriesAdjacentToPlayer_8142ADA has no typed C interface yet */
static inline call_sub_8142ADA_result call_sub_8142ADA(void) {
    GUEST_CALL(ow_countEntriesAdjacentToPlayer_8142ADA);
    return (call_sub_8142ADA_result){ R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_camera_startCutsceneScript_result_battle_tickBeastSp_808985A;
/* register form: generated wrapper: camera_startCutsceneScript has no typed C interface yet */
static inline call_camera_startCutsceneScript_result_battle_tickBeastSp_808985A call_camera_startCutsceneScript_battle_tickBeastSp_808985A(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(camera_startCutsceneScript);
    return (call_camera_startCutsceneScript_result_battle_tickBeastSp_808985A){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Beast SP state codes written to the byte at the state pointer (r5). */
enum {
    BEAST_SP_STATE_MISMATCH  = 0x34,
    BEAST_SP_STATE_CUTSCENE  = 0x18,
    BEAST_SP_STATE_NOT_READY = 0x3C,
};

typedef struct {
    u32 r0;
    u32 r1;   /* r1 as the original leaves it on this path */
} BeastTickResult;

/* One step of the Beast SP handshake. r0 is always 1.
 * state_addr: byte the state machine writes (r5).
 * obj_addr:   object whose word at +0xC must match the scenario effect (r7).
 * r1_in:      r1 on entry, returned unchanged on paths that do not touch it. */
static BeastTickResult tick_beast_sp(CutsceneState *state_addr, Rec_tick_beast_sp_obj_addr *obj_addr, u32 r1_in) {
    BeastTickResult out = { 1, r1_in };

    /* Wait until the alive count matches the scenario effect state. */
    u32 alive_count = call_battle_countAliveActorsOnTeam_8142C20(0);
    u32 effect_active = call_battleScenarioEffect_isActive_814216E_battle_tickBeastSp_808985A();
    if (effect_active != alive_count)
        return out;

    /* Chip lockout must be clear (Z set means locked out). */
    if (call_battle_tickChipLockout_8089CB4_battle_tickBeastSp_808985A(state_addr))
        return out;

    /* Compare the scenario effect state against the object's expected value. */
    effect_active = call_battleScenarioEffect_isActive_814216E_battle_tickBeastSp_808985A();
    out.r1 = obj_addr->unk_0C;
    if (effect_active != out.r1) {
        ST8(state_addr, BEAST_SP_STATE_MISMATCH);
        return out;
    }

    /* Check readiness; the callee's r1 is what the original leaves behind. */
    call_sub_8142ADA_result ready = call_sub_8142ADA();
    out.r1 = ready.r1;
    if (!ready.z) {
        ST8(state_addr, BEAST_SP_STATE_NOT_READY);
        return out;
    }

    /* Ready: start the cutscene and advance the state. */
    call_camera_startCutsceneScript_result_battle_tickBeastSp_808985A cutscene =
        call_camera_startCutsceneScript_battle_tickBeastSp_808985A((uintptr_t)state_addr, (uintptr_t)obj_addr);
    out.r1 = cutscene.r1;
    ST8(state_addr, BEAST_SP_STATE_CUTSCENE);
    return out;
}

Next battle_tickBeastSp_808985A(void) {
    BeastTickResult out = tick_beast_sp(G(CutsceneState, R5), G(Rec_tick_beast_sp_obj_addr, R7), R1);
    R0 = out.r0;
    R1 = out.r1;
    RETURN_TO_CALLER();
}

/* ── ai_chatScriptTickStoreState38_808989C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 tick_chip_lockout(CutsceneState *obj);
/* generated wrapper: battle_tickChipLockout_8089CB4 calls its typed function tick_chip_lockout directly (C values, no guest registers) */
static inline bool call_sub_8089CB4(CutsceneState *obj) {
    u32 result = tick_chip_lockout(obj);
    return result == 0;
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_sub_8089CA4_result_sub_808989C;
/* register form: generated wrapper: ai_runChatScript has no typed C interface yet */
static inline call_sub_8089CA4_result_sub_808989C call_sub_8089CA4_sub_808989C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ai_runChatScript);
    return (call_sub_8089CA4_result_sub_808989C){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/*
 * ai_chatScriptTickStoreState38_808989C — conditional update of the object pointed to by r5.
 *
 * First battle_tickChipLockout_8089CB4 tests the object (r10 carries the surrounding context).
 * If it reports "nothing to do" (Z set) the routine stops there. Otherwise
 * it runs ai_runChatScript with kind 7, which leaves its results in r1/r2/r3
 * and may adjust the object pointer in r5, then stores 0x38 at that
 * (possibly updated) pointer. Both paths return r0 = 1; r5 itself is
 * preserved to the caller (the original saves and restores it).
 */

/* Body: run the kind-7 update and the 0x38 store unless the check says skip. */
static void sub_808989C_body(CutsceneState *r5) {
    if (call_sub_8089CB4(r5))
        return;                                 /* check failed: leave the object alone */

    /* ai_runChatScript leaves r1/r2/r3 (and its updated r5) behind for the caller;
     * the guest registers already hold them after the wrapper call. */
    call_sub_8089CA4_result_sub_808989C res = call_sub_8089CA4_sub_808989C(7, (uintptr_t)r5);
    ST8(res.r5, 0x38);
}

/* ai_chatScriptTickStoreState38_808989C(r5 = object ptr, r10 = context) -> r0 = 1, r2/r3 from ai_runChatScript when run */
Next ai_chatScriptTickStoreState38_808989C(void) {
    u32 r5 = R5;
    sub_808989C_body(G(CutsceneState, r5));
    R5 = r5;        /* the original's pop restores r5, which ai_runChatScript may have changed */
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastModeAiPhaseInit_80898B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_battleObject_beastModeAiPhaseInit_80898B2(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 scenario_effect_is_active(void);
/* generated wrapper: battleScenarioEffect_isActive_814216E calls its typed function scenario_effect_is_active directly (C values, no guest registers) */
static inline bool call_battleScenarioEffect_isActive_814216E_battleObject_beastModeAiPhaseInit_80898B2(void) {
    u32 result = scenario_effect_is_active();
    return result == 0;
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_battleObject_beastModeAiPhaseInit_80898B2(u32 value, u32 aiData) {
    set_ai_data_unk18(G(CutsceneState, aiData), (u16)value);
}

typedef struct { u32 r1, r2, r3, r5, r7; bool z, n; } call_ow_countEntriesAdjacentToPlayer_8142ADA_result;
/* register form: generated wrapper: ow_countEntriesAdjacentToPlayer_8142ADA has no typed C interface yet */
static inline call_ow_countEntriesAdjacentToPlayer_8142ADA_result call_ow_countEntriesAdjacentToPlayer_8142ADA(void) {
    GUEST_CALL(ow_countEntriesAdjacentToPlayer_8142ADA);
    return (call_ow_countEntriesAdjacentToPlayer_8142ADA_result){ R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void start_cutscene_script(CutsceneState *cameraState, u32 mapObjectTrio);
/* generated wrapper: camera_startCutsceneScript calls its typed function start_cutscene_script directly (C values, no guest registers) */
static inline void call_camera_startCutsceneScript_battleObject_beastModeAiPhaseInit_80898B2(CutsceneState *cameraState, u32 mapObjectTrio) {
    start_cutscene_script(cameraState, mapObjectTrio);
}

static u32 init_beast_mode_ai_phase(CutsceneState *aiData, u32 context) {
    /* Leave the current phase alone while the chatbox gate is set. */
    if (!call_chatbox_mask_eFlags2009F38_battleObject_beastModeAiPhaseInit_80898B2(0x80))
        return 1;

    if (call_battleScenarioEffect_isActive_814216E_battleObject_beastModeAiPhaseInit_80898B2()) {
        call_ai_setAIDataUnk18_8089CB0_battleObject_beastModeAiPhaseInit_80898B2(30, (uintptr_t)aiData);
        ST8(aiData, 0x5C);
    } else if (!call_ow_countEntriesAdjacentToPlayer_8142ADA().z) {
        ST8(aiData, 0x3C);
    } else {
        call_camera_startCutsceneScript_battleObject_beastModeAiPhaseInit_80898B2(aiData, context);
        ST8(aiData, 0x18);
    }

    return 1;
}

Next battleObject_beastModeAiPhaseInit_80898B2(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    R0 = init_beast_mode_ai_phase(G(CutsceneState, R5), R7);
    R4 = savedR4;
    R5 = savedR5;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_processChipLockout ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_battle_tickChipLockout_8089CB4_result_battle_processChipLockout;
/* register form: generated wrapper: battle_tickChipLockout_8089CB4 has no typed C interface yet */
static inline call_battle_tickChipLockout_8089CB4_result_battle_processChipLockout call_battle_tickChipLockout_8089CB4_battle_processChipLockout(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickChipLockout_8089CB4);
    return (call_battle_tickChipLockout_8089CB4_result_battle_processChipLockout){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3; u8 *r5; bool c, v; } call_ow_markAdjacentNavicust_result;
/* register form: generated wrapper: ow_markAdjacentNavicust has no typed C interface yet */
static inline call_ow_markAdjacentNavicust_result call_ow_markAdjacentNavicust(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ow_markAdjacentNavicust);
    return (call_ow_markAdjacentNavicust_result){ R1, R2, R3, G(u8, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_processChipLockout (bn6f 0x080898E8): if the chip lockout tick reports
 * "not finished" (Z clear), mark the adjacent Navicust cells and set the lockout
 * byte at r5 to 0x40. The routine always returns 1 in r0. */
static void process_chip_lockout(u32 r4, u32 r5, u32 r6, u32 r7) {
    call_battle_tickChipLockout_8089CB4_result_battle_processChipLockout tick = call_battle_tickChipLockout_8089CB4_battle_processChipLockout(r5);
    if (tick.z)
        return;   /* lockout tick reported no change; nothing more to do */

    call_ow_markAdjacentNavicust_result mark = call_ow_markAdjacentNavicust(r4, r5, r6, r7);
    /* The original stores through the r5 that ow_markAdjacentNavicust returned. */
    *mark.r5 = 0x40;
}

/* battle_processChipLockout(void): r0 = 1 on return.
 * mov r0, #1 sets only N and Z, so C and V are left as the last callee set them. */
Next battle_processChipLockout(void) {
    process_chip_lockout(R4, R5, R6, R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_setStateIfTeamAlive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r7; bool c, v; } call_battle_countAliveActorsOnTeam_8142C20_result;
/* register form: generated wrapper: battle_countAliveActorsOnTeam_8142C20 has no typed C interface yet */
static inline call_battle_countAliveActorsOnTeam_8142C20_result call_battle_countAliveActorsOnTeam_8142C20_ai_setStateIfTeamAlive(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_countAliveActorsOnTeam_8142C20);
    return (call_battle_countAliveActorsOnTeam_8142C20_result){ R0, R5, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_ai_runChatScript_result_ai_setStateIfTeamAlive;
/* register form: generated wrapper: ai_runChatScript has no typed C interface yet */
static inline call_ai_runChatScript_result_ai_setStateIfTeamAlive call_ai_runChatScript_ai_setStateIfTeamAlive(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ai_runChatScript);
    return (call_ai_runChatScript_result_ai_setStateIfTeamAlive){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_ai_setStateIfTeamAlive(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

/* ai_setStateIfTeamAlive: if team 0x10 still has living actors, run chat script 8,
 * call ai_setAIDataUnk18 with 0x1E, then store 0x44 to the state byte at the
 * current r5. The callees change r5 and r7, so the store uses the r5 returned by
 * ai_runChatScript. The adapter restores r5 and r7 afterwards, as the original's pop does. */
#define ALIVE_CHECK_TEAM      0x10
#define ALIVE_CHAT_SCRIPT_ID  8
#define ALIVE_UNK18_PARAM     0x1E
#define ALIVE_STATE_VALUE     0x44

/* Returns 1: the original always leaves r0 = 1. */
static u32 set_state_if_team_alive(void) {
    call_battle_countAliveActorsOnTeam_8142C20_result count =
        call_battle_countAliveActorsOnTeam_8142C20_ai_setStateIfTeamAlive(ALIVE_CHECK_TEAM);
    if (count.r0 != 0) {
        call_ai_runChatScript_result_ai_setStateIfTeamAlive chat =
            call_ai_runChatScript_ai_setStateIfTeamAlive(ALIVE_CHAT_SCRIPT_ID, count.r5);
        call_ai_setAIDataUnk18_8089CB0_ai_setStateIfTeamAlive(ALIVE_UNK18_PARAM, G(CutsceneState, chat.r5));
        ST8(chat.r5, ALIVE_STATE_VALUE);
    }
    return 1;
}

/* Only r5 and r7 are changed by the callees, so only those are restored from entry. */
Next ai_setStateIfTeamAlive(void) {
    u32 entry_r5 = R5;
    u32 entry_r7 = R7;
    R0 = set_state_if_team_alive();
    R5 = entry_r5;
    R7 = entry_r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── owPlayer_cutsceneTurnAnimStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result_owPlayer_cutsceneTurnAnimStep;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_owPlayer_cutsceneTurnAnimStep call_chatbox_mask_eFlags2009F38_owPlayer_cutsceneTurnAnimStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_owPlayer_cutsceneTurnAnimStep){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n, c, v; } call_battle_tickChipLockout_8089CB4_result_owPlayer_cutsceneTurnAnimStep;
/* register form: generated wrapper: battle_tickChipLockout_8089CB4 has no typed C interface yet */
static inline call_battle_tickChipLockout_8089CB4_result_owPlayer_cutsceneTurnAnimStep call_battle_tickChipLockout_8089CB4_owPlayer_cutsceneTurnAnimStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickChipLockout_8089CB4);
    return (call_battle_tickChipLockout_8089CB4_result_owPlayer_cutsceneTurnAnimStep){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r5, r7; } call_getSoulWeaponCursorDir8ByEffect_result;
/* register form: generated wrapper: getSoulWeaponCursorDir8ByEffect has no typed C interface yet */
static inline call_getSoulWeaponCursorDir8ByEffect_result call_getSoulWeaponCursorDir8ByEffect(void) {
    GUEST_CALL(getSoulWeaponCursorDir8ByEffect);
    return (call_getSoulWeaponCursorDir8ByEffect_result){ R0, R5, R7 };
}

typedef struct { u32 r3; } call_SetOWPlayerFacingDirection_result_owPlayer_cutsceneTurnAnimStep;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result_owPlayer_cutsceneTurnAnimStep call_SetOWPlayerFacingDirection_owPlayer_cutsceneTurnAnimStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result_owPlayer_cutsceneTurnAnimStep){ R3 };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_owPlayer_cutsceneTurnAnimStep(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owPlayer_cutsceneTurnAnimStep(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_camera_startCutsceneScript_result_owPlayer_cutsceneTurnAnimStep;
/* register form: generated wrapper: camera_startCutsceneScript has no typed C interface yet */
static inline call_camera_startCutsceneScript_result_owPlayer_cutsceneTurnAnimStep call_camera_startCutsceneScript_owPlayer_cutsceneTurnAnimStep(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(camera_startCutsceneScript);
    return (call_camera_startCutsceneScript_result_owPlayer_cutsceneTurnAnimStep){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_owPlayer_cutsceneTurnAnimStep(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

/* Result of the cutscene turn step. r0 is the returned value; r5 and r7 are
 * the values the original restores from the stack when it pops on exit. */
typedef struct {
    u32 r0;
    u32 r5;
    u32 r7;
} CutsceneTurnResult;

/* Turns the overworld player toward the cutscene direction and starts the cutscene
 * script. Does nothing while chatbox flag 0x80 is set or the chip lockout is active.
 * Always returns 1. */
static CutsceneTurnResult run_cutscene_turn_anim_step(u32 r5_entry, u32 r7_entry) {
    CutsceneTurnResult result = { 1, r5_entry, r7_entry };

    /* Chatbox flag 0x80 set: skip the whole step. */
    if (!call_chatbox_mask_eFlags2009F38_owPlayer_cutsceneTurnAnimStep(0x80).z)
        return result;

    /* Chip lockout active: skip the whole step. */
    if (call_battle_tickChipLockout_8089CB4_owPlayer_cutsceneTurnAnimStep(r5_entry).z)
        return result;

    /* Face the direction chosen by the soul weapon cursor. */
    call_getSoulWeaponCursorDir8ByEffect_result soul = call_getSoulWeaponCursorDir8ByEffect();
    call_SetOWPlayerFacingDirection_owPlayer_cutsceneTurnAnimStep(soul.r0);

    /* Pick the turn animation for the resulting facing direction. */
    u32 facing = call_GetOWPlayerFacingDirection_owPlayer_cutsceneTurnAnimStep();
    u32 anim = byte_8089958[facing];
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owPlayer_cutsceneTurnAnimStep(anim);

    /* Start the cutscene script; the store below goes through the r5 it returns. */
    call_camera_startCutsceneScript_result_owPlayer_cutsceneTurnAnimStep cam = call_camera_startCutsceneScript_owPlayer_cutsceneTurnAnimStep(soul.r5, soul.r7);
    call_ai_setAIDataUnk18_8089CB0_owPlayer_cutsceneTurnAnimStep(0x1E, G(CutsceneState, cam.r5));
    ST8(cam.r5, 0x48);

    return result;
}

/* owPlayer_cutsceneTurnAnimStep (0x0808991C): r5 and r7 in, r0 = 1 out.
 * r5 and r7 come back unchanged, as the original pops them. */
Next owPlayer_cutsceneTurnAnimStep(void) {
    CutsceneTurnResult result = run_cutscene_turn_anim_step(R5, R7);
    R0 = result.r0;
    R5 = result.r5;
    R7 = result.r7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_chipLockoutExpire ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_battle_tickChipLockout_8089CB4_result_battle_chipLockoutExpire;
/* register form: generated wrapper: battle_tickChipLockout_8089CB4 has no typed C interface yet */
static inline call_battle_tickChipLockout_8089CB4_result_battle_chipLockoutExpire call_battle_tickChipLockout_8089CB4_battle_chipLockoutExpire(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickChipLockout_8089CB4);
    return (call_battle_tickChipLockout_8089CB4_result_battle_chipLockoutExpire){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_battle_chipLockoutExpire;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_chipLockoutExpire call_SetScreenFade_battle_chipLockoutExpire(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_chipLockoutExpire){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CHIP_LOCKOUT_TIMER  0x13  /* byte at chip+0x13: frames left in the chip lockout */
#define CHIP_STATE_RESTORED 0x4C  /* object state written when the lockout expires */

/* Count down a chip's lockout. When the tick reports it has run out, fade the screen
 * and return the chip to its normal state. */
static void chip_lockout_expire(u32 chip) {
    if (LD8(chip + CHIP_LOCKOUT_TIMER) != 0)
        return;                                 /* still locked out */
    if (call_battle_tickChipLockout_8089CB4_battle_chipLockoutExpire(chip).z)
        return;                                 /* tick says the lockout continues */
    call_SetScreenFade_battle_chipLockoutExpire(4, 0xFF);
    ST8(chip, CHIP_STATE_RESTORED);
}

/* battle_chipLockoutExpire: 08089960-0808997E. Always returns r0 = 1. */
Next battle_chipLockoutExpire(void) {
    CutsceneState *chip = G(CutsceneState, R5);
    chip_lockout_expire((u32)(uintptr_t)chip);
    R5 = (u32)(uintptr_t)chip;              /* the original pops r5 back to its entry value */
    R0 = 1;
    SET_FLAGS_NZ(R0);       /* MOV r0,#1 sets N and Z only; C and V stay from the last callee */
    RETURN_TO_CALLER();
}

/* ── sub_808997E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_808997E;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_808997E call_IsScreenFadeActive_sub_808997E(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_808997E){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_808997E;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_808997E call_SetScreenFade_sub_808997E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_808997E){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_sub_808997E(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

/* Once the screen fade is running, stop it, restore the default fade setting,
 * and set the status byte at status_addr to 0x50. Always returns 1. */
static u32 finish_screen_fade(CutsceneState *status_addr) {
    /* IsScreenFadeActive: Z set means no fade is running, so do nothing */
    if (!call_IsScreenFadeActive_sub_808997E().z) {
        call_SetScreenFade_sub_808997E(0, 0x10);
        call_ai_setAIDataUnk18_8089CB0_sub_808997E(5, status_addr);
        ST8((u32)(uintptr_t)status_addr, 0x50);
    }
    return 1;
}

/* sub_808997E(r5 = status pointer) -> r0 = 1 */
Next sub_808997E(void) {
    R0 = finish_screen_fade(G(CutsceneState, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_808999C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_battle_tickChipLockout_8089CB4_result_sub_808999C;
/* register form: generated wrapper: battle_tickChipLockout_8089CB4 has no typed C interface yet */
static inline call_battle_tickChipLockout_8089CB4_result_sub_808999C call_battle_tickChipLockout_8089CB4_sub_808999C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickChipLockout_8089CB4);
    return (call_battle_tickChipLockout_8089CB4_result_sub_808999C){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r5; bool c, v; } call_e_popScenarioEffectEntry_result;
/* register form: generated wrapper: e_popScenarioEffectEntry has no typed C interface yet */
static inline call_e_popScenarioEffectEntry_result call_e_popScenarioEffectEntry(void) {
    GUEST_CALL(e_popScenarioEffectEntry);
    return (call_e_popScenarioEffectEntry_result){ R0, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r5, r10; } call_ow_dealDamageToCurrentNavi_result;
/* register form: generated wrapper: ow_dealDamageToCurrentNavi has no typed C interface yet */
static inline call_ow_dealDamageToCurrentNavi_result call_ow_dealDamageToCurrentNavi(u32 r0) {
    R0 = r0;
    GUEST_CALL(ow_dealDamageToCurrentNavi);
    return (call_ow_dealDamageToCurrentNavi_result){ R2, R5, R10 };
}

typedef struct { u32 r5; } call_e_clearScenarioEffectStateFlag_result;
/* register form: generated wrapper: e_clearScenarioEffectStateFlag has no typed C interface yet */
static inline call_e_clearScenarioEffectStateFlag_result call_e_clearScenarioEffectStateFlag(void) {
    GUEST_CALL(e_clearScenarioEffectStateFlag);
    return (call_e_clearScenarioEffectStateFlag_result){ R5 };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_sub_808999C(u32 value, u32 aiData) {
    set_ai_data_unk18(G(CutsceneState, aiData), (u16)value);
}

typedef struct { u32 r0, r3; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0, R3 };
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; bool c, v; } call_GetMaxAndCurHPForCurPETNavi_80010D4_result_sub_808999C;
/* register form: generated wrapper: GetMaxAndCurHPForCurPETNavi_80010D4 has no typed C interface yet */
static inline call_GetMaxAndCurHPForCurPETNavi_80010D4_result_sub_808999C call_GetMaxAndCurHPForCurPETNavi_80010D4_sub_808999C(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetMaxAndCurHPForCurPETNavi_80010D4);
    return (call_GetMaxAndCurHPForCurPETNavi_80010D4_result_sub_808999C){ R0, R1, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Status byte value written once the scenario effect has been finished. */
#define SCENARIO_STATUS_DONE 0x54
/* AI data timer value armed after the scenario effect is handled. */
#define SCENARIO_AI_TIMER 0x1E

/* Ends the scenario effect: clears its state flag, arms the AI timer and
 * marks the status byte done. The status pointer comes back from the
 * clear call, as in the original. */
static void end_scenario_effect(void) {
    u32 status_ptr = call_e_clearScenarioEffectStateFlag().r5;
    call_ai_setAIDataUnk18_8089CB0_sub_808999C(SCENARIO_AI_TIMER, status_ptr);
    ST8(status_ptr, SCENARIO_STATUS_DONE);
}

/* Runs one step of the scenario effect for the status byte at status_ptr.
 * Always returns 1 (the original sets r0 = 1 on every path). */
static u32 run_scenario_effect(u32 status_ptr) {
    /* Nothing to do while the chip lockout check reports Z. */
    if (call_battle_tickChipLockout_8089CB4_sub_808999C(status_ptr).z)
        return 1;

    call_e_popScenarioEffectEntry_result popped = call_e_popScenarioEffectEntry();
    if (popped.r0 == 0) {
        end_scenario_effect();
        return 1;
    }

    call_ow_dealDamageToCurrentNavi(popped.r0);

    u32 pet = call_GetCurPETNavi().r0;
    call_GetMaxAndCurHPForCurPETNavi_80010D4_result_sub_808999C hp =
        call_GetMaxAndCurHPForCurPETNavi_80010D4_sub_808999C(pet);
    if (hp.r0 == 0) {
        end_scenario_effect();
        return 1;
    }

    call_ai_setAIDataUnk18_8089CB0_sub_808999C(SCENARIO_AI_TIMER, hp.r5);
    return 1;
}

/* sub_808999C(r5 = status pointer) -> r0 = 1 */
Next sub_808999C(void) {
    R0 = run_scenario_effect(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80899D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_80899D8;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_80899D8 call_IsScreenFadeActive_sub_80899D8(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_80899D8){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { bool z, n, c, v; } call_battle_tickChipLockout_8089CB4_result_sub_80899D8;
/* register form: generated wrapper: battle_tickChipLockout_8089CB4 has no typed C interface yet */
static inline call_battle_tickChipLockout_8089CB4_result_sub_80899D8 call_battle_tickChipLockout_8089CB4_sub_80899D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickChipLockout_8089CB4);
    return (call_battle_tickChipLockout_8089CB4_result_sub_80899D8){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3; u8 *r5; bool c, v; } call_sub_8142BF4_result;
/* register form: generated wrapper: sub_8142BF4 has no typed C interface yet */
static inline call_sub_8142BF4_result call_sub_8142BF4(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_8142BF4);
    return (call_sub_8142BF4_result){ R1, R2, R3, G(u8, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Once the screen fade has finished and the chip lockout is clear, call
 * sub_8142BF4 and set the byte at r5 to 0x58. */
static void check_fade_and_chip_lockout(u32 arg_r4, u32 arg_r5, u32 arg_r6, u32 arg_r7) {
    /* Z set means the fade is not active, so skip the rest */
    if (call_IsScreenFadeActive_sub_80899D8().z)
        return;

    /* Z set means the chip lockout is still running, so skip the rest */
    if (call_battle_tickChipLockout_8089CB4_sub_80899D8(arg_r5).z)
        return;

    /* sub_8142BF4 may change r5, so store to the address it returns */
    call_sub_8142BF4_result res = call_sub_8142BF4(arg_r4, arg_r5, arg_r6, arg_r7);
    *res.r5 = 0x58;
}

/* sub_80899D8(r4..r7 = pass-through, r10 = toolkit) -> r0 = 1 always */
Next sub_80899D8(void) {
    check_fade_and_chip_lockout(R4, R5, R6, R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_stepRunCameraScriptOnLastActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 count_alive_actors_on_team(u32 team);
/* generated wrapper: battle_countAliveActorsOnTeam_8142C20 calls its typed function count_alive_actors_on_team directly (C values, no guest registers) */
static inline u32 call_battle_countAliveActorsOnTeam_8142C20_object_stepRunCameraScriptOnLastActor(u32 team) {
    return count_alive_actors_on_team(team);
}

typedef struct { u32 r0, r4, r5, r7; } call_battleScenarioEffect_isActive_814216E_result;
/* register form: generated wrapper: battleScenarioEffect_isActive_814216E has no typed C interface yet */
static inline call_battleScenarioEffect_isActive_814216E_result call_battleScenarioEffect_isActive_814216E_object_stepRunCameraScriptOnLastActor(void) {
    GUEST_CALL(battleScenarioEffect_isActive_814216E);
    return (call_battleScenarioEffect_isActive_814216E_result){ R0, R4, R5, R7 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_camera_startCutsceneScript_result;
/* register form: generated wrapper: camera_startCutsceneScript has no typed C interface yet */
static inline call_camera_startCutsceneScript_result call_camera_startCutsceneScript_object_stepRunCameraScriptOnLastActor(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(camera_startCutsceneScript);
    return (call_camera_startCutsceneScript_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for the compare whose C and V flags the original leaves behind.
 * The adapter sets them with SET_FLAGS_CMP(lhs, rhs). */
typedef struct {
    u32 lhs;
    u32 rhs;
} FlagCompare;

/* Returns a compare whose C and V match the given values. */
static FlagCompare compare_for_cv(bool c, bool v) {
    FlagCompare f;
    if (c) {
        if (v) { f.lhs = 0x80000000u; f.rhs = 1; }          /* C=1 V=1 */
        else   { f.lhs = 1;           f.rhs = 0; }          /* C=1 V=0 */
    } else {
        if (v) { f.lhs = 0x7FFFFFFFu; f.rhs = 0x80000000u; } /* C=0 V=1 */
        else   { f.lhs = 0;           f.rhs = 1; }          /* C=0 V=0 */
    }
    return f;
}

/* If the scenario effect is not active, the flags come from comparing its
 * result with the alive count. Otherwise the camera script starts on the
 * last actor, its state byte becomes 0x18, and the flags come from that call.
 * The camera call takes r5/r7 as left by battleScenarioEffect_isActive. */
static FlagCompare run_camera_script_on_last_actor(void) {
    /* The alive count lives in r4 across the isActive call in the original. */
    u32 alive_count = call_battle_countAliveActorsOnTeam_8142C20_object_stepRunCameraScriptOnLastActor(0);
    call_battleScenarioEffect_isActive_814216E_result active =
        call_battleScenarioEffect_isActive_814216E_object_stepRunCameraScriptOnLastActor();

    if (active.r0 != alive_count) {
        FlagCompare f;
        f.lhs = active.r0;
        f.rhs = alive_count;
        return f;
    }

    call_camera_startCutsceneScript_result camera =
        call_camera_startCutsceneScript_object_stepRunCameraScriptOnLastActor(active.r5, active.r7);
    ST8(camera.r5, 0x18);
    return compare_for_cv(camera.c, camera.v);
}

/* object_stepRunCameraScriptOnLastActor() -> r0 = 1, flags from the compare */
Next object_stepRunCameraScriptOnLastActor(void) {
    FlagCompare f = run_camera_script_on_last_actor();
    R0 = 1;
    SET_FLAGS_CMP(f.lhs, f.rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutActivate_8089A10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 tick_chip_lockout(CutsceneState *obj);
/* generated wrapper: battle_tickChipLockout_8089CB4 calls its typed function tick_chip_lockout directly (C values, no guest registers) */
static inline bool call_battle_tickChipLockout_8089CB4_battleObject_beastOutActivate_8089A10(CutsceneState *obj) {
    u32 result = tick_chip_lockout(obj);
    return result == 0;
}

u32 get_soul_weapons_map_index(Toolkit *toolkit_addr);
/* generated wrapper: GetSoulWeaponsMapIndex calls its typed function get_soul_weapons_map_index directly (C values, no guest registers) */
static inline u32 call_GetSoulWeaponsMapIndex_battleObject_beastOutActivate_8089A10(void) {
    return get_soul_weapons_map_index(&eToolkit);
}

typedef struct { u32 r1, r2; } call_SetCutsceneCameraScript_result_battleObject_beastOutActivate_8089A10;
/* register form: generated wrapper: SetCutsceneCameraScript has no typed C interface yet */
static inline call_SetCutsceneCameraScript_result_battleObject_beastOutActivate_8089A10 call_SetCutsceneCameraScript_battleObject_beastOutActivate_8089A10(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCutsceneCameraScript);
    return (call_SetCutsceneCameraScript_result_battleObject_beastOutActivate_8089A10){ R1, R2 };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_battleObject_beastOutActivate_8089A10(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

static u32 activate_beast_out(CutsceneState *battleObject) {
    if (call_battle_tickChipLockout_8089CB4_battleObject_beastOutActivate_8089A10(battleObject))
        return 1;

    /* Start the Beast Out camera script for the current map. */
    u32 mapIndex = call_GetSoulWeaponsMapIndex_battleObject_beastOutActivate_8089A10();
    u32 cameraScript = off_8089A40[mapIndex];
    battleObject->CutsceneCameraScriptPtr = cameraScript;
    call_SetCutsceneCameraScript_battleObject_beastOutActivate_8089A10(cameraScript);

    /* Begin the Beast Out activation sequence. */
    battleObject->CutsceneCameraScriptActive = 1;
    call_ai_setAIDataUnk18_8089CB0_battleObject_beastOutActivate_8089A10(0x3C, battleObject);
    ST8(battleObject, 0x60);
    return 1;
}

Next battleObject_beastOutActivate_8089A10(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    R0 = activate_beast_out(G(CutsceneState, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_handleChipLockoutTransition_8089A60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 tick_chip_lockout(CutsceneState *obj);
/* generated wrapper: battle_tickChipLockout_8089CB4 calls its typed function tick_chip_lockout directly (C values, no guest registers) */
static inline bool call_battle_tickChipLockout_8089CB4_battle_handleChipLockoutTransition_8089A60(CutsceneState *obj) {
    u32 result = tick_chip_lockout(obj);
    return result == 0;
}

typedef struct { u32 r0, r4; CutsceneState *r5; u32 r7; } call_battle_getSoulWeaponBase_81427CE_result;
u32 soul_weapon_base_value(void);
/* register form: generated wrapper: battle_getSoulWeaponBase_81427CE runs its typed function soul_weapon_base_value directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_getSoulWeaponBase_81427CE_result call_battle_getSoulWeaponBase_81427CE(void) {
    R0 = soul_weapon_base_value();
    return (call_battle_getSoulWeaponBase_81427CE_result){ R0, R4, G(CutsceneState, R5), R7 };
}

typedef struct { u32 r3; } call_ClearEventFlag_result;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result call_ClearEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result){ R3 };
}

typedef struct { u32 r0; CutsceneState *r5; Rec_e_scenarioEffectStateCountersAnySet_result_battle_handleChipLockoutTransition_8089A60_r7 *r7; } call_e_scenarioEffectStateCountersAnySet_result_battle_handleChipLockoutTransition_8089A60;
/* register form: generated wrapper: e_scenarioEffectStateCountersAnySet has no typed C interface yet */
static inline call_e_scenarioEffectStateCountersAnySet_result_battle_handleChipLockoutTransition_8089A60 call_e_scenarioEffectStateCountersAnySet_battle_handleChipLockoutTransition_8089A60(void) {
    GUEST_CALL(e_scenarioEffectStateCountersAnySet);
    return (call_e_scenarioEffectStateCountersAnySet_result_battle_handleChipLockoutTransition_8089A60){ R0, G(CutsceneState, R5), G(Rec_e_scenarioEffectStateCountersAnySet_result_battle_handleChipLockoutTransition_8089A60_r7, R7) };
}

typedef struct { CutsceneState *r5; } call_e_clearScenarioEffectValue_result;
void clear_scenario_effect_value(void);
/* register form: generated wrapper: e_clearScenarioEffectValue runs its typed function clear_scenario_effect_value directly (the adapter's statements, no GUEST_CALL) */
static inline call_e_clearScenarioEffectValue_result call_e_clearScenarioEffectValue(void) {
    clear_scenario_effect_value();
    return (call_e_clearScenarioEffectValue_result){ G(CutsceneState, R5) };
}

/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline void call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
}

/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r4; CutsceneState *r5; u32 r6; } call_GetSoulWeaponsMapIndex_result;
u32 get_soul_weapons_map_index(Toolkit *toolkit);
/* register form: generated wrapper: GetSoulWeaponsMapIndex runs its typed function get_soul_weapons_map_index directly (the adapter's statements, no GUEST_CALL) */
static inline call_GetSoulWeaponsMapIndex_result call_GetSoulWeaponsMapIndex(void) {
    R0 = get_soul_weapons_map_index(G(Toolkit, R10));
    return (call_GetSoulWeaponsMapIndex_result){ R0, R4, G(CutsceneState, R5), R6 };
}

typedef struct { u32 r2, r3; CutsceneState *r5; u32 r8, r9, r10, r11, r12; } call_sprite_loadBeastSpAnims_result;
u32 load_beast_sp_anims(void);
/* register form: generated wrapper: sprite_loadBeastSpAnims runs its typed function load_beast_sp_anims directly (the adapter's statements, no GUEST_CALL) */
static inline call_sprite_loadBeastSpAnims_result call_sprite_loadBeastSpAnims(void) {
    R0 = load_beast_sp_anims();
    return (call_sprite_loadBeastSpAnims_result){ R2, R3, G(CutsceneState, R5), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4; CutsceneState *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R3, R4, G(CutsceneState, R5), R6, R7, R10 };
}

typedef struct { u32 r1, r2, r4; CutsceneState *r5; u32 r6, r7; } call_playCertainMapMusicBasedOnEventByte_8036e44_result;
/* register form: generated wrapper: playCertainMapMusicBasedOnEventByte_8036e44 has no typed C interface yet */
static inline call_playCertainMapMusicBasedOnEventByte_8036e44_result call_playCertainMapMusicBasedOnEventByte_8036e44(void) {
    GUEST_CALL(playCertainMapMusicBasedOnEventByte_8036e44);
    return (call_playCertainMapMusicBasedOnEventByte_8036e44_result){ R1, R2, R4, G(CutsceneState, R5), R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; CutsceneState *r5; u32 r6, r7, r10; } call_PlayMapMusic_result;
/* register form: generated wrapper: PlayMapMusic has no typed C interface yet */
static inline call_PlayMapMusic_result call_PlayMapMusic(u32 r2) {
    R2 = r2;
    GUEST_CALL(PlayMapMusic);
    return (call_PlayMapMusic_result){ R1, R2, R3, R4, G(CutsceneState, R5), R6, R7, R10 };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_battle_handleChipLockoutTransition_8089A60(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

/* battle_handleChipLockoutTransition_8089A60 (bn6f 0x08089A60).
 * Runs once a chip lockout has ended. While the lockout still holds, does nothing.
 * Otherwise it clears the lockout's event flags, resets the game-state byte, and,
 * unless EVENT_28 is set or the soul-weapon map index is 6 or more, starts the beast
 * animations, the sound effect and the map music. Then it resets the AI data and
 * writes 0x64 to the byte at state_ptr.
 * Returns 1 (the original's r0 on exit). state_ptr is the caller's r5. */
static u32 handle_chip_lockout_transition(u32 state_ptr, Toolkit *toolkit) {
    /* Lockout still running: leave everything alone. */
    bool tick = call_battle_tickChipLockout_8089CB4_battle_handleChipLockoutTransition_8089A60(G(CutsceneState, state_ptr));
    if (tick)
        return 1;

    /* Lockout over. Callees return r5/r7 too; later code uses the latest values. */
    call_battle_getSoulWeaponBase_81427CE_result soulWeapon = call_battle_getSoulWeaponBase_81427CE();
    state_ptr = (u32)(uintptr_t)soulWeapon.r5;
    call_ClearEventFlag(soulWeapon.r0);

    call_e_scenarioEffectStateCountersAnySet_result_battle_handleChipLockoutTransition_8089A60 counters = call_e_scenarioEffectStateCountersAnySet_battle_handleChipLockoutTransition_8089A60();
    state_ptr = (u32)(uintptr_t)counters.r5;
    counters.r7->unk_10 = counters.r0;

    call_e_clearScenarioEffectValue_result clearedValue = call_e_clearScenarioEffectValue();
    state_ptr = (u32)(uintptr_t)clearedValue.r5;

    /* Event flags EVENT_740 and EVENT_225, passed as the original's r0/r1 pairs. */
    call_SetEventFlagFromImmediate(7, 0x40);
    call_ClearEventFlagFromImmediate(2, EVENT_FLAG_STATE_RESET);

    /* Reset the saved byte in the game state. */
    GameState *gameState = toolkit->GameStatePtr;
    gameState->SavedByte = 0;

    /* Unless EVENT_28 is set, start the beast effects if the soul-weapon map index is below 6. */
    call_TestEventFlagFromImmediate_result eventFlag = call_TestEventFlagFromImmediate(0, 0x28);
    bool event28Set = !eventFlag.z;
    if (!event28Set) {
        call_GetSoulWeaponsMapIndex_result soulWeaponMap = call_GetSoulWeaponsMapIndex();
        state_ptr = (u32)(uintptr_t)soulWeaponMap.r5;
        if ((s32)soulWeaponMap.r0 < 6) {
            call_sprite_loadBeastSpAnims_result beast = call_sprite_loadBeastSpAnims();
            state_ptr = (u32)(uintptr_t)beast.r5;

            /* 0x164 = 0x65 + 0xFF; PlaySoundEffect takes r2 from the beast call. */
            call_PlaySoundEffect_result sound = call_PlaySoundEffect(0x164, beast.r2);
            state_ptr = (u32)(uintptr_t)sound.r5;

            call_playCertainMapMusicBasedOnEventByte_8036e44_result music =
                call_playCertainMapMusicBasedOnEventByte_8036e44();
            state_ptr = (u32)(uintptr_t)music.r5;

            call_PlayMapMusic_result map = call_PlayMapMusic(music.r2);
            state_ptr = (u32)(uintptr_t)map.r5;
        }
    }

    /* Reset the AI data and mark the state byte. */
    call_ai_setAIDataUnk18_8089CB0_battle_handleChipLockoutTransition_8089A60(0x1E, G(CutsceneState, state_ptr));
    ST8(state_ptr, 0x64);
    return 1;
}

Next battle_handleChipLockoutTransition_8089A60(void) {
    R0 = handle_chip_lockout_transition(R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── ai_chipLockoutWaitState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 tick_chip_lockout(CutsceneState *obj);
/* generated wrapper: battle_tickChipLockout_8089CB4 calls its typed function tick_chip_lockout directly (C values, no guest registers) */
static inline bool call_battle_tickChipLockout_8089CB4_ai_chipLockoutWaitState(CutsceneState *obj) {
    u32 result = tick_chip_lockout(obj);
    return result == 0;
}

typedef struct { u32 r1, r2, r3; CutsceneState *r5; bool c, v; } call_ai_runChatScript_result_ai_chipLockoutWaitState;
/* register form: generated wrapper: ai_runChatScript has no typed C interface yet */
static inline call_ai_runChatScript_result_ai_chipLockoutWaitState call_ai_runChatScript_ai_chipLockoutWaitState(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ai_runChatScript);
    return (call_ai_runChatScript_result_ai_chipLockoutWaitState){ R1, R2, R3, G(CutsceneState, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_ai_chipLockoutWaitState(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

static u32 update_chip_lockout_wait_state(u32 aiData) {
    if (!call_battle_tickChipLockout_8089CB4_ai_chipLockoutWaitState(G(CutsceneState, aiData))) {
        /* Run the lockout chat and advance to the next AI state. */
        aiData = (u32)(uintptr_t)call_ai_runChatScript_ai_chipLockoutWaitState(0x0C, aiData).r5;
        call_ai_setAIDataUnk18_8089CB0_ai_chipLockoutWaitState(30, G(CutsceneState, aiData));
        ST8(aiData, 0x68);
    }

    return 1;
}

Next ai_chipLockoutWaitState(void) {
    CutsceneState *aiData = G(CutsceneState, R5);
    R0 = update_chip_lockout_wait_state((u32)(uintptr_t)aiData);
    R5 = (u32)(uintptr_t)aiData;
    RETURN_TO_CALLER();
}

/* ── battle_handleBeastOutStep_8089AE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 tick_chip_lockout(CutsceneState *obj);
/* generated wrapper: battle_tickChipLockout_8089CB4 calls its typed function tick_chip_lockout directly (C values, no guest registers) */
static inline bool call_battle_tickChipLockout_8089CB4_battle_handleBeastOutStep_8089AE8(CutsceneState *obj) {
    u32 result = tick_chip_lockout(obj);
    return result == 0;
}

typedef struct { u32 r1, r2; } call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa_result;
/* register form: generated wrapper: cutsceneCamera_focusCameraOnPlayerMaybe_8036faa has no typed C interface yet */
static inline call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa_result call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa(void) {
    GUEST_CALL(cutsceneCamera_focusCameraOnPlayerMaybe_8036faa);
    return (call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa_result){ R1, R2 };
}

typedef struct { u32 r3; } call_SetOWPlayerFacingDirection_result;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result call_SetOWPlayerFacingDirection(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result){ R3 };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_battle_handleBeastOutStep_8089AE8(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_battle_handleBeastOutStep_8089AE8(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

/* battle_handleBeastOutStep_8089AE8 (0x08089AE8): one step of the beast-out sequence.
 * Waits while chatbox mask 0x80 is set or the chip lockout is active. Otherwise it
 * faces the player, sets the animation, and picks the next state from ai_ctx+0x10. */
static void beast_out_step(CutsceneState *obj, Rec_beast_out_step_ai_ctx *ai_ctx) {
    /* chatbox_mask_eFlags2009F38 returns Z set when the mask is clear. */
    if (!call_chatbox_mask_eFlags2009F38(0x80))
        return;

    /* battle_tickChipLockout returns Z set when the lockout is idle. */
    if (call_battle_tickChipLockout_8089CB4_battle_handleBeastOutStep_8089AE8(obj))
        return;

    call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa();
    obj->CutsceneCameraScriptActive = 0;

    call_SetOWPlayerFacingDirection(4);
    u32 facing = call_GetOWPlayerFacingDirection_battle_handleBeastOutStep_8089AE8();
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(facing);

    if (ai_ctx->unk_10 == 0) {
        call_ai_setAIDataUnk18_8089CB0_battle_handleBeastOutStep_8089AE8(0, obj);
        ST8(obj, 0x70);
    } else {
        call_ai_setAIDataUnk18_8089CB0_battle_handleBeastOutStep_8089AE8(0x1E, obj);
        ST8(obj, 0x6C);
    }
}

/* Entry point: r5 = obj, r7 = ai_ctx. Always returns 1 in r0. */
Next battle_handleBeastOutStep_8089AE8(void) {
    beast_out_step(G(CutsceneState, R5), G(Rec_beast_out_step_ai_ctx, R7));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── battle_tickChipLockoutLockoutAndAttack_8089B2E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 tick_chip_lockout(CutsceneState *obj);
/* generated wrapper: battle_tickChipLockout_8089CB4 calls its typed function tick_chip_lockout directly (C values, no guest registers) */
static inline bool call_battle_tickChipLockout_8089CB4_battle_tickChipLockoutLockoutAndAttack_8089B2E(CutsceneState *obj) {
    u32 result = tick_chip_lockout(obj);
    return result == 0;
}

typedef struct { CutsceneState *r5; } call_chatbox_storeWord_8045EDC_result;
/* register form: generated wrapper: chatbox_storeWord_8045EDC has no typed C interface yet */
static inline call_chatbox_storeWord_8045EDC_result call_chatbox_storeWord_8045EDC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_storeWord_8045EDC);
    return (call_chatbox_storeWord_8045EDC_result){ G(CutsceneState, R5) };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_ai_runChatScript_result;
/* register form: generated wrapper: ai_runChatScript has no typed C interface yet */
static inline call_ai_runChatScript_result call_ai_runChatScript(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ai_runChatScript);
    return (call_ai_runChatScript_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_battle_tickChipLockoutLockoutAndAttack_8089B2E(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

/* battle_tickChipLockoutLockoutAndAttack_8089B2E: 08089B2E-08089B54 THUMB
 * Unless the chip lockout check reports Z (the chip is locked out), show a
 * chatbox message, run the attack chat script, set the attack AI data, and
 * mark the entry as 0x70. Always returns 1. */
static u32 chip_lockout_lockout_and_attack(CutsceneState *entry, Rec_chip_lockout_lockout_and_attack_owner *owner) {
    /* Z set means the chip is locked out: nothing to do. */
    if (call_battle_tickChipLockout_8089CB4_battle_tickChipLockoutLockoutAndAttack_8089B2E(entry))
        return 1;

    /* Show the message whose id is stored at owner+0x10. */
    u32 message_id = owner->unk_10;
    u32 state_ptr = (u32)(uintptr_t)call_chatbox_storeWord_8045EDC(2, message_id).r5;

    /* Run the attack chat script, then set the attack AI data. */
    state_ptr = call_ai_runChatScript(0x11, state_ptr).r5;
    call_ai_setAIDataUnk18_8089CB0_battle_tickChipLockoutLockoutAndAttack_8089B2E(0x1E, G(CutsceneState, state_ptr));

    /* Mark the state byte as 0x70. */
    ST8(state_ptr, 0x70);
    return 1;
}

/* battle_tickChipLockoutLockoutAndAttack_8089B2E(r5 = entry, r7 = owner) -> r0 = 1 */
Next battle_tickChipLockoutLockoutAndAttack_8089B2E(void) {
    R0 = chip_lockout_lockout_and_attack(G(CutsceneState, R5), G(Rec_chip_lockout_lockout_and_attack_owner, R7));
    RETURN_TO_CALLER();
}

/* ── owPlayer_handleBeastSpawnTransition_8089B54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_owPlayer_handleBeastSpawnTransition_8089B54(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 tick_chip_lockout(CutsceneState *obj);
/* generated wrapper: battle_tickChipLockout_8089CB4 calls its typed function tick_chip_lockout directly (C values, no guest registers) */
static inline bool call_battle_tickChipLockout_8089CB4_owPlayer_handleBeastSpawnTransition_8089B54(CutsceneState *obj) {
    u32 result = tick_chip_lockout(obj);
    return result == 0;
}

typedef struct { u32 scratch; } call_SetOWPlayerFacingDirection_result_owPlayer_handleBeastSpawnTransition_8089B54;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result_owPlayer_handleBeastSpawnTransition_8089B54 call_SetOWPlayerFacingDirection_owPlayer_handleBeastSpawnTransition_8089B54(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result_owPlayer_handleBeastSpawnTransition_8089B54){ R3 };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection_owPlayer_handleBeastSpawnTransition_8089B54(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owPlayer_handleBeastSpawnTransition_8089B54(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

typedef struct { u32 scratch_first, scratch_second, work_address; } call_reqBBS_clearFlag_8140A0C_result;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result call_reqBBS_clearFlag_8140A0C(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result){ R1, R3, R5 };
}

/* Event flag whose set state holds back the beast spawn. */
#define EVENT_FLAG_BEAST_SPAWN_HOLD   0x80
/* Facing direction the player takes when the beast spawns. */
#define FACING_DIRECTION_BEAST_SPAWN  4
/* Value written to the player's state byte once the spawn transition is done. */
#define OW_PLAYER_STATE_SPAWN_DONE    0x18

/* Runs the beast spawn transition for the overworld player.
 * Does nothing when the spawn-hold flag is set or the chip lockout is active.
 * Otherwise it turns the player, plays the fixed animation, clears the BBS flag,
 * and marks the player's state byte as spawn-done. Always returns 1.
 * lockout_address and player_state refer to the same overworld player state:
 * the former is handed to the lockout check, the latter is written here. */
static u32 owPlayer_handleBeastSpawnTransition(CutsceneState *lockout_address, u8 *player_state) {
    /* Hold the spawn while the flag is set. */
    if (!call_chatbox_mask_eFlags2009F38_owPlayer_handleBeastSpawnTransition_8089B54(EVENT_FLAG_BEAST_SPAWN_HOLD))
        return 1;

    /* Hold the spawn while the chip lockout is active. */
    if (call_battle_tickChipLockout_8089CB4_owPlayer_handleBeastSpawnTransition_8089B54(lockout_address))
        return 1;

    call_SetOWPlayerFacingDirection_owPlayer_handleBeastSpawnTransition_8089B54(FACING_DIRECTION_BEAST_SPAWN);
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_owPlayer_handleBeastSpawnTransition_8089B54(
        call_GetOWPlayerFacingDirection_owPlayer_handleBeastSpawnTransition_8089B54());

    call_reqBBS_clearFlag_8140A0C();
    *player_state = OW_PLAYER_STATE_SPAWN_DONE;

    return 1;
}

/* owPlayer_handleBeastSpawnTransition_8089B54(r5 = overworld player state) -> r0 = 1 */
Next owPlayer_handleBeastSpawnTransition_8089B54(void) {
    R0 = owPlayer_handleBeastSpawnTransition(G(CutsceneState, R5), G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8089B7E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_battle_tickChipLockout_8089CB4_result_sub_8089B7E;
/* register form: generated wrapper: battle_tickChipLockout_8089CB4 has no typed C interface yet */
static inline call_battle_tickChipLockout_8089CB4_result_sub_8089B7E call_battle_tickChipLockout_8089CB4_sub_8089B7E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickChipLockout_8089CB4);
    return (call_battle_tickChipLockout_8089CB4_result_sub_8089B7E){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3; CutsceneState *r5; bool c, v; } call_ai_runChatScript_result_sub_8089B7E;
/* register form: generated wrapper: ai_runChatScript has no typed C interface yet */
static inline call_ai_runChatScript_result_sub_8089B7E call_ai_runChatScript_sub_8089B7E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ai_runChatScript);
    return (call_ai_runChatScript_result_sub_8089B7E){ R1, R2, R3, G(CutsceneState, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chip-lockout check for the battle object at state_ptr. If the lockout tick
 * reports the chip is not locked out (Z clear), run the chat script with
 * argument 0 and set the object's state byte to 0x78. Always returns 1. */
static u32 chip_lockout_check(u32 state_ptr) {
    if (!call_battle_tickChipLockout_8089CB4_sub_8089B7E(state_ptr).z) {
        /* The script call may change r5, so store through its returned value. */
        call_ai_runChatScript_result_sub_8089B7E script = call_ai_runChatScript_sub_8089B7E(0, state_ptr);
        state_ptr = (u32)(uintptr_t)script.r5;
        ST8(state_ptr, 0x78);
    }
    return 1;
}

/* sub_8089B7E(r5 = state_ptr) -> r0 = 1; N/Z from r0, C/V as left by the callees */
Next sub_8089B7E(void) {
    R0 = chip_lockout_check(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8089B94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8089B94(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* Chatbox event flag 0x80 gates a one-time arm of the object's byte at +8.
 * If the flag is already set, nothing is written and 1 is returned.
 * Otherwise the byte at object+8 is set to 1 and 0 is returned. */
static u32 arm_chatbox_if_flag_clear(u32 object) {
    bool flag = call_chatbox_mask_eFlags2009F38_sub_8089B94(0x80);
    if (!flag)                 /* Z clear: the flag is set, so do not arm */
        return 1;
    ST8(object + 8, 1);          /* arm the object */
    return 0;
}

/* sub_8089B94(r5 = object, lr = return address) -> r0 (flags from r0) */
Next sub_8089B94(void) {
    R0 = arm_chatbox_if_flag_clear(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_waitChipLockoutEnd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_battle_tickChipLockout_8089CB4_result_battle_waitChipLockoutEnd;
/* register form: generated wrapper: battle_tickChipLockout_8089CB4 has no typed C interface yet */
static inline call_battle_tickChipLockout_8089CB4_result_battle_waitChipLockoutEnd call_battle_tickChipLockout_8089CB4_battle_waitChipLockoutEnd(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickChipLockout_8089CB4);
    return (call_battle_tickChipLockout_8089CB4_result_battle_waitChipLockoutEnd){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void run_ai_chat_script(CutsceneState *ai, u32 script_index);
/* generated wrapper: ai_runChatScript calls its typed function run_ai_chat_script directly (C values, no guest registers) */
static inline void call_ai_runChatScript_battle_waitChipLockoutEnd(u32 script_index, CutsceneState *ai) {
    run_ai_chat_script(ai, script_index);
}

/* battle_waitChipLockoutEnd: once the chip lockout has finished ticking, run chat script 0xD
 * and set the lockout byte at lockoutByteAddr to 0x80. Always returns 1 (the original sets r0 = 1). */
static u32 wait_chip_lockout_end(CutsceneState *lockoutByteAddr) {
    /* The tick call sets Z while the lockout is still running. */
    if (!call_battle_tickChipLockout_8089CB4_battle_waitChipLockoutEnd((u32)(uintptr_t)lockoutByteAddr).z) {
        call_ai_runChatScript_battle_waitChipLockoutEnd(0xD, lockoutByteAddr);
        ST8((u32)(uintptr_t)lockoutByteAddr, 0x80);
    }
    return 1;
}

/* battle_waitChipLockoutEnd: r5 = lockout byte address -> r0 = 1 */
Next battle_waitChipLockoutEnd(void) {
    R0 = wait_chip_lockout_end(G(CutsceneState, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_event745OnceInit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38_ai_event745OnceInit(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate_ai_event745OnceInit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_ai_event745OnceInit(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

/* ai_event745OnceInit: one-time setup for event 745. Returns 1 on both paths.
 * Only runs the setup if chatbox_mask(0x80) left Z set (flag not already handled). */
static u32 ai_event745_once_init(CutsceneState *ai_data) {
    if (!call_chatbox_mask_eFlags2009F38_ai_event745OnceInit(0x80).z)
        return 1;

    /* movflag EVENT_745: set event flag group 7, bit 0x45 */
    call_SetEventFlagFromImmediate_ai_event745OnceInit(7, 0x45);

    ST8((u32)(uintptr_t)ai_data + 8, 0);
    call_ai_setAIDataUnk18_8089CB0_ai_event745OnceInit(0x1E, ai_data);
    ST8((u32)(uintptr_t)ai_data, 0x1C);
    return 1;
}

/* ai_event745OnceInit: r5 = AI data pointer. Returns r0 = 1; N/Z set from that result,
 * C/V left as the last flag-setting callee left them. */
Next ai_event745OnceInit(void) {
    R0 = ai_event745_once_init(G(CutsceneState, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_aiChipLockoutWait ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n, c, v; } call_battle_tickChipLockout_8089CB4_result;
/* register form: generated wrapper: battle_tickChipLockout_8089CB4 has no typed C interface yet */
static inline call_battle_tickChipLockout_8089CB4_result call_battle_tickChipLockout_8089CB4_battle_aiChipLockoutWait(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_tickChipLockout_8089CB4);
    return (call_battle_tickChipLockout_8089CB4_result){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void run_ai_chat_script(CutsceneState *ai, u32 script_index);
/* generated wrapper: ai_runChatScript calls its typed function run_ai_chat_script directly (C values, no guest registers) */
static inline void call_ai_runChatScript_battle_aiChipLockoutWait(u32 script_index, CutsceneState *ai) {
    run_ai_chat_script(ai, script_index);
}

/* Ticks the AI's chip-lockout timer. While the lockout is still running, it
 * shows the chat script with code 0x0E and marks the state byte at r5 as 0x88.
 * Always returns 1. Flags are left as the last callee set them, with N/Z from the result. */
static u32 ai_chip_lockout_wait(CutsceneState *state_ptr) {
    call_battle_tickChipLockout_8089CB4_result tick = call_battle_tickChipLockout_8089CB4_battle_aiChipLockoutWait((u32)(uintptr_t)state_ptr);
    if (!tick.z) {
        call_ai_runChatScript_battle_aiChipLockoutWait(0xE, state_ptr);
        ST8((u32)(uintptr_t)state_ptr, 0x88);
    }
    return 1;
}

/* battle_aiChipLockoutWait(r5 = state ptr) -> r0 = 1 */
Next battle_aiChipLockoutWait(void) {
    R0 = ai_chip_lockout_wait(G(CutsceneState, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_setupStateTimer1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_ai_setupStateTimer1C(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0_ai_setupStateTimer1C(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

/* ai_setupStateTimer1C (0x08089BFA): if chatbox_mask_eFlags(0x80) is clear, set the
 * AI state byte at +8 to 0, call ai_setAIDataUnk18(0x1E), and set the state byte to
 * 0x1C. Always returns 1. */
static u32 setup_state_timer_1c(CutsceneState *ai_state) {
    if (!call_chatbox_mask_eFlags2009F38_ai_setupStateTimer1C(0x80))
        return 1;
    ST8((u32)(uintptr_t)ai_state + 8, 0);
    call_ai_setAIDataUnk18_8089CB0_ai_setupStateTimer1C(0x1E, ai_state);
    ST8((u32)(uintptr_t)ai_state, 0x1C);
    return 1;
}

/* ai_setupStateTimer1C: r5 = AI state pointer -> r0 = 1 (nz from r0) */
Next ai_setupStateTimer1C(void) {
    R0 = setup_state_timer_1c(G(CutsceneState, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── beastOverworldAi_decideTransformOrIdle_8089C16 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_beastOverworldAi_decideTransformOrIdle_8089C16;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_beastOverworldAi_decideTransformOrIdle_8089C16 call_GetCurPETNavi_beastOverworldAi_decideTransformOrIdle_8089C16(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_beastOverworldAi_decideTransformOrIdle_8089C16){ R0, R3 };
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; bool c, v; } call_GetMaxAndCurHPForCurPETNavi_80010D4_result;
/* register form: generated wrapper: GetMaxAndCurHPForCurPETNavi_80010D4 has no typed C interface yet */
static inline call_GetMaxAndCurHPForCurPETNavi_80010D4_result call_GetMaxAndCurHPForCurPETNavi_80010D4(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetMaxAndCurHPForCurPETNavi_80010D4);
    return (call_GetMaxAndCurHPForCurPETNavi_80010D4_result){ R0, R1, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_beastOverworldAi_decideTransformOrIdle_8089C16(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

void set_ai_data_unk18(CutsceneState *aiData, u16 value);
/* generated wrapper: ai_setAIDataUnk18_8089CB0 calls its typed function set_ai_data_unk18 directly (C values, no guest registers) */
static inline void call_ai_setAIDataUnk18_8089CB0(u32 value, CutsceneState *aiData) {
    set_ai_data_unk18(aiData, (u16)value);
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

u32 scenario_effect_is_active(void);
/* generated wrapper: battleScenarioEffect_isActive_814216E calls its typed function scenario_effect_is_active directly (C values, no guest registers) */
static inline bool call_battleScenarioEffect_isActive_814216E(void) {
    u32 result = scenario_effect_is_active();
    return result == 0;
}

typedef struct { u32 r5, r7; bool z, n; } call_e_scenarioEffectStateCountersAnySet_result;
/* register form: generated wrapper: e_scenarioEffectStateCountersAnySet has no typed C interface yet */
static inline call_e_scenarioEffectStateCountersAnySet_result call_e_scenarioEffectStateCountersAnySet(void) {
    GUEST_CALL(e_scenarioEffectStateCountersAnySet);
    return (call_e_scenarioEffectStateCountersAnySet_result){ R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* beastOverworldAi_decideTransformOrIdle_8089C16
 *
 * Gate byte at +0x13: if already set, skip entirely.
 * Otherwise marks +0x08, checks the current PET-Navi's HP:
 *   HP == 0 → KO: clears the mark, plays KO animation for navi 0, sets state 0x84.
 *   HP != 0 → hurt: plays facing-direction animation, then checks battle scenario
 *              effects and counters to decide between transform (0x7C) and idle (0x1C).
 * Always returns 1 (caller uses this as "reaction handled" flag).
 */
static void beastOverworldAi_decideTransformOrIdle_impl(CutsceneState *player_obj) {
    /* If the overworld gate at +0x13 is already set, nothing to do */
    if (player_obj->CutsceneCameraScriptActive != 0)
        return;

    /* Mark that a reaction is being handled */
    ST8((uintptr_t)player_obj + 8, 1);

    u32 navi = call_GetCurPETNavi_beastOverworldAi_decideTransformOrIdle_8089C16().r0;
    u32 hp = call_GetMaxAndCurHPForCurPETNavi_80010D4(navi).r0;

    if (hp == 0) {
        /* PET-Navi is KO'd */
        ST8((uintptr_t)player_obj + 8, 0);  /* r0 == 0 here, matching original strb */

        navi = call_GetCurPETNavi_beastOverworldAi_decideTransformOrIdle_8089C16().r0;
        if (navi == 0)
            call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_beastOverworldAi_decideTransformOrIdle_8089C16(0x3A);

        call_ai_setAIDataUnk18_8089CB0(0x1E, player_obj);
        ST8(player_obj, 0x84);   /* KO state */
    } else {
        /* PET-Navi is alive / hurt */
        u32 facing = call_GetOWPlayerFacingDirection();
        call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_beastOverworldAi_decideTransformOrIdle_8089C16(facing);
        call_ai_setAIDataUnk18_8089CB0(0x1E, player_obj);

        bool eff =
            call_battleScenarioEffect_isActive_814216E();

        if (eff) {
            /* Scenario effect is not active → go idle */
            call_ai_setAIDataUnk18_8089CB0(0, player_obj);
            ST8(player_obj, 0x1C);
        } else {
            call_e_scenarioEffectStateCountersAnySet_result cnt =
                call_e_scenarioEffectStateCountersAnySet();

            if (!cnt.z) {
                /* Counters are set → go idle */
                call_ai_setAIDataUnk18_8089CB0(0, player_obj);
                ST8(player_obj, 0x1C);
            } else {
                /* All clear → Beast-overworld transform */
                ST8(player_obj, 0x7C);
            }
        }
    }
}

/* beastOverworldAi_decideTransformOrIdle_8089C16(r5 = player_obj, r10) -> r0 */
Next beastOverworldAi_decideTransformOrIdle_8089C16(void) {
    beastOverworldAi_decideTransformOrIdle_impl(G(CutsceneState, R5));
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearLockoutSetSoulMapEntry_8089C78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 tick_chip_lockout(CutsceneState *obj);
/* generated wrapper: battle_tickChipLockout_8089CB4 calls its typed function tick_chip_lockout directly (C values, no guest registers) */
static inline bool call_battle_tickChipLockout_8089CB4_sub_8089C78(u32 obj) {
    u32 result = tick_chip_lockout(G(CutsceneState, obj));
    return result == 0;
}

u32 focus_camera_on_player_coords(Toolkit *toolkit);
/* generated wrapper: cutsceneCamera_focusCameraOnPlayerMaybe_8036faa calls its typed function focus_camera_on_player_coords directly (C values, no guest registers) */
static inline void call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa_sub_8089C78(void) {
    focus_camera_on_player_coords(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r0; Rec_GetSoulWeaponsMapIndex_result_sub_8089C78_r5 *r5; } call_GetSoulWeaponsMapIndex_result_sub_8089C78;
/* register form: generated wrapper: GetSoulWeaponsMapIndex has no typed C interface yet */
static inline call_GetSoulWeaponsMapIndex_result_sub_8089C78 call_GetSoulWeaponsMapIndex_sub_8089C78(void) {
    GUEST_CALL(GetSoulWeaponsMapIndex);
    return (call_GetSoulWeaponsMapIndex_result_sub_8089C78){ R0, G(Rec_GetSoulWeaponsMapIndex_result_sub_8089C78_r5, R5) };
}

/* Typed result: r0, plus r1/r2 which are only valid where mask is all ones.
 * Where mask is 0 the original leaves r1/r2 as the lockout check left them. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 mask;
} ChipLockoutResult_sub_8089C78;

/* Clears the object's flag at +0x13 and points +0x34 at the soul weapon's map entry.
 * If the lockout check reports Z set, returns 1 and touches nothing else. */
static ChipLockoutResult_sub_8089C78 tick_lockout_and_set_map_entry(CutsceneState *battleObject) {
    ChipLockoutResult_sub_8089C78 out;
    bool lockout;
    call_GetSoulWeaponsMapIndex_result_sub_8089C78 map;
    u32 entryOffset;
    u32 entryAddr;

    lockout = call_battle_tickChipLockout_8089CB4_sub_8089C78((uintptr_t)battleObject);
    if (lockout) {
        out.r0 = 1;
        out.r1 = 0;
        out.r2 = 0;
        out.mask = 0;          /* keep r1/r2 from the lockout check */
        return out;
    }

    call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa_sub_8089C78();
    battleObject->CutsceneCameraScriptActive = 0;

    map = call_GetSoulWeaponsMapIndex_sub_8089C78();
    entryOffset = 0x10 * map.r0;
    entryAddr = A_byte_80894D4 + entryOffset;
    map.r5->unk_34 = entryAddr;   /* map.r5 is the object pointer after the call */

    out.r0 = 0;
    out.r1 = entryAddr;
    out.r2 = entryOffset;
    out.mask = 0xFFFFFFFFu;
    return out;
}

/* battleObject_clearLockoutSetSoulMapEntry_8089C78(r5 = battle object) -> r0 r1 r2 */
Next battleObject_clearLockoutSetSoulMapEntry_8089C78(void) {
    ChipLockoutResult_sub_8089C78 res = tick_lockout_and_set_map_entry(G(CutsceneState, R5));
    R0 = res.r0;
    /* Select without branching: computed value where mask is set, else the
     * register value left by the last guest call. */
    R1 = (res.r1 & res.mask) | (R1 & ~res.mask);
    R2 = (res.r2 & res.mask) | (R2 & ~res.mask);
    RETURN_TO_CALLER();
}

/* ── ai_runChatScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_chatbox_runScript_result;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run a chat script from the AI's text archive. */
void run_ai_chat_script(CutsceneState *ai, u32 script_index) {
    u32 archive = ai->TextArchivePtr;
    call_chatbox_runScript(archive, script_index);
}

Next ai_runChatScript(void) {
    run_ai_chat_script(G(CutsceneState, R5), R0);
    RETURN_TO_CALLER();
}

/* ── ai_setAIDataUnk18_8089CB0 ── */
void set_ai_data_unk18(CutsceneState *aiData, u16 value) {
    aiData->CutsceneScript3LongPauseTimer = value;
}

Next ai_setAIDataUnk18_8089CB0(void) {
    set_ai_data_unk18(G(CutsceneState, R5), (u16)R0);
    RETURN_TO_CALLER();
}

/* ── battle_tickChipLockout_8089CB4 ── */
/* Counts down the 16-bit chip lockout timer at obj+0x18 while it is nonzero.
 * Returns 0 if the timer was running (it is decremented and stored),
 * or 1 if it had already expired (nothing is written). */
u32 tick_chip_lockout(CutsceneState *obj) {
    u16 lockout = obj->CutsceneScript3LongPauseTimer;
    if (lockout == 0)
        return 1;
    obj->CutsceneScript3LongPauseTimer = lockout - 1;
    return 0;
}

/* battle_tickChipLockout_8089CB4(r5 = battle object) -> r0; sets nz c v.
 * C is set when the timer was running (the original's 0 - 1 borrow),
 * and N/Z follow the returned r0. */
Next battle_tickChipLockout_8089CB4(void) {
    R0 = tick_chip_lockout(G(CutsceneState, R5));
    SET_FLAGS_CMP(0, R0);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_startCameraScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 matrix_value; CutsceneState *cutscene; } call_battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA_result;
/* register form: generated wrapper: battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA has no typed C interface yet */
static inline call_battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA_result call_battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA(void) {
    GUEST_CALL(battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA);
    return (call_battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA_result){ R3, G(CutsceneState, R5) };
}

typedef struct { u32 script_arg_out, script_aux_out; } call_SetCutsceneCameraScript_result_cutscene_startCameraScript;
/* register form: generated wrapper: SetCutsceneCameraScript has no typed C interface yet */
static inline call_SetCutsceneCameraScript_result_cutscene_startCameraScript call_SetCutsceneCameraScript_cutscene_startCameraScript(u32 script) {
    R0 = script;
    GUEST_CALL(SetCutsceneCameraScript);
    return (call_SetCutsceneCameraScript_result_cutscene_startCameraScript){ R1, R2 };
}

/* cutscene_startCameraScript: 08089CC4-08089CDC THUMB, bn6f asm23.s:1861
 *
 * Point the cutscene state's camera script at byte_8089480, run the camera
 * setup for it, and set the script-active flag. The cutscene state comes
 * from the scenario effect call. Returns the matrix value that call
 * leaves behind, which the caller expects as a result.
 */
static u32 start_camera_script_returning_matrix_value(void) {
    call_battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA_result init =
        call_battleObject_scenarioEffectInitPlayerOffsetMatrix_81429CA();
    CutsceneState *cutscene = init.cutscene;

    cutscene->CutsceneCameraScriptPtr = A_byte_8089480;
    call_SetCutsceneCameraScript_cutscene_startCameraScript(A_byte_8089480);
    cutscene->CutsceneCameraScriptActive = 1;
    return init.matrix_value;
}

void start_cutscene_camera_script(void) {
    start_camera_script_returning_matrix_value();
}

/* cutscene_startCameraScript: the callee wrappers leave the other results
 * as the original does; the matrix value is written here. */
Next cutscene_startCameraScript(void) {
    R3 = start_camera_script_returning_matrix_value();
    RETURN_TO_CALLER();
}

/* ── camera_startCutsceneScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_SetCutsceneCameraScript_result;
/* register form: generated wrapper: SetCutsceneCameraScript has no typed C interface yet */
static inline call_SetCutsceneCameraScript_result call_SetCutsceneCameraScript(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCutsceneCameraScript);
    return (call_SetCutsceneCameraScript_result){ R1, R2 };
}

typedef struct { u32 r5; } call_ow_freeMapObjectTrio_result;
/* register form: generated wrapper: ow_freeMapObjectTrio has no typed C interface yet */
static inline call_ow_freeMapObjectTrio_result call_ow_freeMapObjectTrio(u32 r7) {
    R7 = r7;
    GUEST_CALL(ow_freeMapObjectTrio);
    return (call_ow_freeMapObjectTrio_result){ R5 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_battle_initAIChipQueueSlot3_result_camera_startCutsceneScript;
/* register form: generated wrapper: battle_initAIChipQueueSlot3 has no typed C interface yet */
static inline call_battle_initAIChipQueueSlot3_result_camera_startCutsceneScript call_battle_initAIChipQueueSlot3_camera_startCutsceneScript(void) {
    GUEST_CALL(battle_initAIChipQueueSlot3);
    return (call_battle_initAIChipQueueSlot3_result_camera_startCutsceneScript){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* camera_startCutsceneScript: 08089CDC-08089CF8 THUMB, bn6f asm23.s:1880 */

/* Point the camera state at the cutscene script, mark it active, free the
 * map object trio, and reset the AI chip queue. */
void start_cutscene_script(CutsceneState *cameraState, u32 mapObjectTrio) {
    cameraState->CutsceneCameraScriptPtr = A_byte_808948A;   /* script pointer */
    call_SetCutsceneCameraScript(A_byte_808948A);
    cameraState->CutsceneCameraScriptActive = 1;                 /* cutscene active flag */
    call_ow_freeMapObjectTrio(mapObjectTrio);
    call_battle_initAIChipQueueSlot3_camera_startCutsceneScript();
}

/* Thin adapter: r5 = camera state, r7 = map object trio. */
Next camera_startCutsceneScript(void) {
    start_cutscene_script(G(CutsceneState, R5), R7);
    RETURN_TO_CALLER();
}

/* ── ow_allocateThreeMapObjects_8089CF8 ── */
typedef struct {
    u32 allocArg1, allocArg2, allocArg3;
    u32 slot;
    u32 objectHandle;
} call_map_allocObject_8004822_result;

/* register form: generated wrapper: map_allocObject_8004822 has no typed C interface yet */
static inline call_map_allocObject_8004822_result call_map_allocObject_8004822(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(map_allocObject_8004822);
    return (call_map_allocObject_8004822_result){ R1, R2, R3, R4, R5 };
}

enum {
    OVERWORLD_MAP_OBJECT_TYPE = 0x12,
    MAP_OBJECT_COUNT = 3
};

/* Store the three object handles in consecutive slots, including failed allocations. */
static void alloc_three_objects(u32 *handles, u32 allocArg1, u32 allocArg2, u32 allocArg3) {
    u32 slot = 0;

    do {
        call_map_allocObject_8004822_result allocation =
            call_map_allocObject_8004822(OVERWORLD_MAP_OBJECT_TYPE,
                                         allocArg1, allocArg2, allocArg3, slot);
        *handles++ = allocation.objectHandle;

        /* Carry the allocator's returned arguments into the next allocation. */
        allocArg1 = allocation.allocArg1;
        allocArg2 = allocation.allocArg2;
        allocArg3 = allocation.allocArg3;
        slot = allocation.slot + 1;
    } while ((s32)slot < MAP_OBJECT_COUNT);
}

Next ow_allocateThreeMapObjects_8089CF8(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    alloc_three_objects(G(u32, R7), R1, R2, R3);
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── ow_freeMapObjectTrio ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover_first, leftover_second, leftover_third; } call_FreeOverworldMapObject_result;
UnscalableResult free_overworld_map_object_FreeOverworldMapObject(u32 object);
/* generated wrapper: FreeOverworldMapObject calls its typed function free_overworld_map_object_FreeOverworldMapObject directly (C values, no guest registers) */
static inline call_FreeOverworldMapObject_result call_FreeOverworldMapObject(OverworldMapObject *r5) {
    UnscalableResult result = free_overworld_map_object_FreeOverworldMapObject((u32)(uintptr_t)r5);
    return (call_FreeOverworldMapObject_result){ result.mask_or_addr, result.pass_or_after, result.offset_or_mask };
}

enum { MAP_OBJECT_TRIO_SLOTS = 3 };

/* Frees each overworld map object listed in a three-slot array of object pointers; empty slots are skipped.
 * caller_object: the caller's current object, handed back unchanged.
 * objects: the caller-provided array of map object addresses. */
static u32 free_map_object_trio(u32 caller_object, const u32 *objects) {
    for (u32 slot = 0; slot < MAP_OBJECT_TRIO_SLOTS; slot++) {
        u32 object = objects[slot];
        if (object != 0)
            call_FreeOverworldMapObject(G(OverworldMapObject, object));
    }
    return caller_object;
}

/* ow_freeMapObjectTrio(r5 = caller's r5, r7 = object array) -> r5 unchanged.
 * r4-r7 are preserved; the loop variables live in C locals. */
Next ow_freeMapObjectTrio(void) {
    R5 = free_map_object_trio(R5, G(u32, R7));
    RETURN_TO_CALLER();
}

/* ── battle_initBeastSpAIChipQueues ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 slot_result;
    u32 preserved_first;
    u32 preserved_second;
    u32 preserved_third;
    u32 preserved_fourth;
    bool carry;
    bool overflow;
} call_battleObject_initAIChipQueueSlot_80468C6_result_battle_initBeastSpAIChipQueues;
/* register form: generated wrapper: battleObject_initAIChipQueueSlot_80468C6 has no typed C interface yet */
static inline call_battleObject_initAIChipQueueSlot_80468C6_result_battle_initBeastSpAIChipQueues call_battleObject_initAIChipQueueSlot_80468C6_battle_initBeastSpAIChipQueues(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battleObject_initAIChipQueueSlot_80468C6);
    return (call_battleObject_initAIChipQueueSlot_80468C6_result_battle_initBeastSpAIChipQueues){ R1, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 clear_result;
    u32 clear_preserved;
} call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result_battle_initBeastSpAIChipQueues;
/* register form: generated wrapper: battle_clearEntryFlagAndMakeUnscalable_80468EC has no typed C interface yet */
static inline call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result_battle_initBeastSpAIChipQueues call_battle_clearEntryFlagAndMakeUnscalable_80468EC_battle_initBeastSpAIChipQueues(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearEntryFlagAndMakeUnscalable_80468EC);
    return (call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result_battle_initBeastSpAIChipQueues){ R3, R5 };
}

/* battle_initBeastSpAIChipQueues: 08089D26-08089D44 THUMB, bn6f asm23.s:1935
 *
 * Initializes two AI chip queue slots: a beast-SP slot for entry 4 and a
 * slot for entry 3, with the entry flag cleared between them.
 * The clear step's result is returned to the caller; its preserved value
 * is not kept, since the adapter restores the caller's value itself. */
enum {
    BEAST_SP_ENTRY_SLOT = 4,
    FOLLOWUP_ENTRY_SLOT = 3,
};

typedef struct {
    u32 slot_result;
    u32 clear_result;
} BeastQueueResult;

static BeastQueueResult init_beast_sp_ai_chip_queues(void) {
    BeastQueueResult result;

    call_battleObject_initAIChipQueueSlot_80468C6_battle_initBeastSpAIChipQueues(BEAST_SP_ENTRY_SLOT, 1, 0);
    call_battle_clearEntryFlagAndMakeUnscalable_80468EC_result_battle_initBeastSpAIChipQueues cleared =
        call_battle_clearEntryFlagAndMakeUnscalable_80468EC_battle_initBeastSpAIChipQueues(0);
    call_battleObject_initAIChipQueueSlot_80468C6_result_battle_initBeastSpAIChipQueues second =
        call_battleObject_initAIChipQueueSlot_80468C6_battle_initBeastSpAIChipQueues(FOLLOWUP_ENTRY_SLOT, 0, 1);

    result.slot_result = second.slot_result;
    result.clear_result = cleared.clear_result;
    return result;
}

/* Thin adapter: the results go out in r1 and r3; r5 is restored to the
 * value it had on entry, as the original's stack pop does. */
Next battle_initBeastSpAIChipQueues(void) {
    u32 caller_value = R5;
    BeastQueueResult result = init_beast_sp_ai_chip_queues();
    R1 = result.slot_result;
    R3 = result.clear_result;
    R5 = caller_value;
    RETURN_TO_CALLER();
}

/* ── battle_initAIChipQueueSlot3 ── */
/* generated wrapper of the game function it calls (tools/abi/gen.py) */
typedef struct { u32 queue_result; bool carry, overflow; } call_battleObject_initAIChipQueueSlot_80468C6_result;
/* register form: generated wrapper: battleObject_initAIChipQueueSlot_80468C6 has no typed C interface yet */
static inline call_battleObject_initAIChipQueueSlot_80468C6_result call_battleObject_initAIChipQueueSlot_80468C6(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battleObject_initAIChipQueueSlot_80468C6);
    return (call_battleObject_initAIChipQueueSlot_80468C6_result){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Typed interface of battle_clearEntryFlagAndMakeUnscalable_80468EC: clears the flag
 * byte of entry `index` and makes its sprite unscalable. The value it returns is not
 * needed here; the caller's kept value is passed through unchanged. */
CutsceneState *clear_entry_and_make_unscalable(u32 index, CutsceneState *kept_value);

/* Battle actor slot whose AI chip queue is initialized here. */
enum { BATTLE_ACTOR_SLOT_AI_QUEUE = 3 };

typedef struct { u32 queue_result; u32 kept_value; } init_ai_chip_queue_slot3_result;

/* Clear the entry flag for slot 0, then initialize the AI chip queue slot for battle
 * actor slot 3 with list arguments (0, 0). The kept value is handed back unchanged so
 * the caller's value is restored on return. */
static init_ai_chip_queue_slot3_result init_ai_chip_queue_slot3(CutsceneState *kept_value) {
    init_ai_chip_queue_slot3_result result;
    clear_entry_and_make_unscalable(0, kept_value);
    call_battleObject_initAIChipQueueSlot_80468C6_result queue_init =
        call_battleObject_initAIChipQueueSlot_80468C6(BATTLE_ACTOR_SLOT_AI_QUEUE, 0, 0);
    result.queue_result = queue_init.queue_result;
    result.kept_value = (u32)(uintptr_t)kept_value;
    return result;
}

/* battle_initAIChipQueueSlot3(void): thin adapter; r1 and r5 come from the typed function,
 * and the flags are left by the queue-init call. */
Next battle_initAIChipQueueSlot3(void) {
    init_ai_chip_queue_slot3_result result = init_ai_chip_queue_slot3(G(CutsceneState, R5));
    R1 = result.queue_result;
    R5 = result.kept_value;
    RETURN_TO_CALLER();
}
