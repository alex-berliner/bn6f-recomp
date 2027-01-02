/*
 * overworld/camera.c
 * The overworld camera: position, limits, modes and the scroll of each layer.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── camera_init_802FF4C ── */
void dispatch_camera_update(Camera *camera);
void zero_fill_by_word(u32 dest, u32 size);
void camera_doShakeEffect(Rec_camera_doShakeEffect_cam *cam);
BgScrollSyncResult camera_runModeHandler(const Camera *camera, u32 camera_addr, u32 scroll_mask);
u32 camera_save_position_camera_SavePosition_803011A(Camera *camera);

enum {
    CAMERA_CLEARED_BYTES = 0x4C, /* all but the last word */
    SCREEN_TILES_X = 30,
    SCREEN_TILES_Y = 20,
    HALF_TILES_TO_FIXED = 18, /* half of the tiles times 8 pixels, in 16.16 */
    INTERNET_GROUP_START = 0x80,
    MODE_NEXT_POSITION_GROUP_START = 0xE0,
    MODE_PLAIN_GROUP_START = 0xD0,
    MODE_CLAMPED_GROUP_START = 0xF0
};

/* The camera mode of a map: fixed for the special groups, else a byte of the group's table. */
static u32 camera_mode_of_map(u32 map_group, u32 map_number) {
    if ((s32)map_group >= MODE_CLAMPED_GROUP_START) {
        return CAMERA_SCROLL_CLAMPED;
    }
    if ((s32)map_group >= MODE_NEXT_POSITION_GROUP_START) {
        return CAMERA_SCROLL_NEXT_POSITION;
    }
    if ((s32)map_group >= MODE_PLAIN_GROUP_START) {
        return CAMERA_SCROLL_PLAIN_LAST;
    }
    u32 modes =
        (s32)map_group >= INTERNET_GROUP_START ? off_803378C[map_group - INTERNET_GROUP_START] : off_8033770[map_group];
    return ((const u8 *)(uintptr_t)modes)[map_number];
}

/* Set the camera up for a new map: clear it, take its limits from the map's size, put it at the given position, choose
 * its mode and run it once. Returns the saved Y scroll position. */
u32 camera_init(u32 x, u32 y, u32 z, u32 map_group, u32 map_number) {
    Camera *camera = eToolkit.CameraPtr;

    u32 position_mode = camera->PositionUpdateMode;
    u32 position_source = camera->PositionSrcPtr;
    zero_fill_by_word((uintptr_t)camera, CAMERA_CLEARED_BYTES);
    camera->PositionUpdateMode = position_mode;
    camera->PositionSrcPtr = position_source;

    u32 x_limit = (eMapTilesState200be70.MapWidth - SCREEN_TILES_X) << HALF_TILES_TO_FIXED;
    camera->MaxScrollX = x_limit;
    camera->MinX16_16 = 0 - x_limit;
    u32 y_limit = (eMapTilesState200be70.MapHeight - SCREEN_TILES_Y) << HALF_TILES_TO_FIXED;
    camera->CameraMinZ = y_limit;
    camera->MinY = 0 - y_limit;

    camera->X = x;
    camera->Y = y;
    camera->Z = z;
    camera->ScrollX = 0;
    camera->CameraYInt = 0;
    camera->Mode = camera_mode_of_map(map_group, map_number);

    camera_doShakeEffect((Rec_camera_doShakeEffect_cam *)camera);
    dispatch_camera_update(camera);
    camera_runModeHandler(camera, (uintptr_t)camera, 0);
    return camera_save_position_camera_SavePosition_803011A(camera);
}

/* camera_init_802FF4C(r0, r1, r2 = position, r3 = map group, r4 = map number, r10 = toolkit) -> r1 = saved Y scroll */
Next camera_init_802FF4C(void) {
    R1 = camera_init(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── camera_802FFF4 ── */
void dispatch_camera_update(Camera *camera);
void camera_doShakeEffect(Rec_camera_doShakeEffect_cam *cam);
void nullsub_7_body(void);
void camera_load_position_from_source(Camera *camera);
void camera_apply_delta_to_render_info_scroll(Camera *camera);
void camera_applyScrollToBgLayers(Camera *camera);
void apply_scroll_delta_to_bg_scroll(Rec_apply_scroll_delta_to_bg_scroll_camera *camera);

u32 camera_save_position_camera_SavePosition_803011A(Camera *camera);
/* generated wrapper: camera_SavePosition_803011A calls its typed function camera_save_position_camera_SavePosition_803011A directly (C values, no guest registers) */
static inline void call_camera_SavePosition_803011A(Camera *camera) {
    camera_save_position_camera_SavePosition_803011A(camera);
}

/* Values of the camera's PositionUpdateMode. */
enum { POSITION_UPDATE_NONE = 0, POSITION_UPDATE_FROM_SOURCE = 1 };

/* Values of the camera's Mode: byte offsets into the mode handler table. */
enum {
    CAMERA_UPDATE_RENDER_INFO_SCROLL = 0x0,
    CAMERA_UPDATE_RENDER_INFO_SCROLL_ALT = 0x4,
    CAMERA_UPDATE_BG_LAYER_SCROLL = 0x8,
    CAMERA_UPDATE_BG_SCROLL_DELTA = 0xC,
    CAMERA_UPDATE_RENDER_INFO_SCROLL_LAST = 0x10
};

/* camera_802FFF4: 0802FFF4-08030054 THUMB, bn6f asm03_0.s:22086
 * Runs one frame of the camera: the position update, the shake effect, the dispatch update
 * and the mode handler, then saves the position. */
void camera_update(void) {
    Camera *camera = eToolkit.CameraPtr;

    switch (camera->PositionUpdateMode) {
    case POSITION_UPDATE_NONE:
        nullsub_7_body();
        break;
    case POSITION_UPDATE_FROM_SOURCE:
        camera_load_position_from_source(camera);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }

    camera_doShakeEffect((Rec_camera_doShakeEffect_cam *)camera);

    dispatch_camera_update(camera);

    switch (camera->Mode) {
    case CAMERA_UPDATE_RENDER_INFO_SCROLL:
    case CAMERA_UPDATE_RENDER_INFO_SCROLL_ALT:
    case CAMERA_UPDATE_RENDER_INFO_SCROLL_LAST:
        camera_apply_delta_to_render_info_scroll(camera);
        break;
    case CAMERA_UPDATE_BG_LAYER_SCROLL:
        camera_applyScrollToBgLayers(camera);
        break;
    case CAMERA_UPDATE_BG_SCROLL_DELTA:
        apply_scroll_delta_to_bg_scroll((Rec_apply_scroll_delta_to_bg_scroll_camera *)camera);
        break;
    default:
        break; /* not an entry of the handler table: out of domain */
    }

    call_camera_SavePosition_803011A(camera);
}

/* Entry point: the callees can change r4-r9 and r12, so the values from entry
 * are kept and written back, as the original's push/pop does. r10 and r11 stay
 * as the dispatch update leaves them. */
Next camera_802FFF4(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7, entry_r8 = R8, entry_r9 = R9, entry_r12 = R12;
    camera_update();
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7, R8 = entry_r8, R9 = entry_r9, R12 = entry_r12;
    RETURN_TO_CALLER();
}

/* ── camera_dispatchUpdate_8030054 ── */
CameraOffsets camera_update_derived_offsets(Camera *camera);
CameraBoundsResult clamp_camera_position(Camera *camera);
u32 apply_next_pos_to_scroll(Camera *camera);

/* Turn the camera's position into its scroll position, in the way of its mode. */
void dispatch_camera_update(Camera *camera) {
    switch (camera->Mode) {
    case CAMERA_SCROLL_PLAIN:
    case CAMERA_SCROLL_PLAIN_TOO:
    case CAMERA_SCROLL_PLAIN_LAST:
        camera_update_derived_offsets(camera);
        break;
    case CAMERA_SCROLL_CLAMPED:
        clamp_camera_position(camera);
        break;
    case CAMERA_SCROLL_NEXT_POSITION:
        apply_next_pos_to_scroll(camera);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* camera_dispatchUpdate_8030054(r5 = camera) */
Next camera_dispatchUpdate_8030054(void) {
    dispatch_camera_update(G(Camera, R5));
    RETURN_TO_CALLER();
}

/* ── camera_updateDerivedOffsets_803007C ── */
/* Scroll offsets derived from the camera's pending target position, one field
 * per output register, plus the value the final NEG compares against for the flags. */

/* Recompute the camera's scroll offsets from its next-position targets and
 * store them as 16-bit values in the camera struct. */
CameraOffsets camera_update_derived_offsets(Camera *camera) {
    CameraOffsets out;

    /* Negate the next X and Y targets. */
    u32 neg_next_x = 0 - camera->nextX_3c;
    u32 neg_next_y = 0 - camera->nextY_40;

    /* ScrollX = -((neg_x + neg_y) >> 16), arithmetic shift. */
    u32 sum = neg_next_x + neg_next_y;
    u32 scroll_x = 0 - ((s32)sum >> 16);
    camera->ScrollX = scroll_x;

    /* CameraYInt = -((half of (neg_y - neg_x) + nextZ) >> 16). */
    u32 half_diff = (s32)(neg_next_y - neg_next_x) >> 1;
    u32 next_z = camera->nextZ_44;
    u32 y_int = (s32)(half_diff + next_z) >> 16;
    u32 camera_y = 0 - y_int;
    camera->CameraYInt = camera_y;

    out.scroll_x = scroll_x;
    out.next_z = next_z;
    out.zero = 0;
    out.camera_y = camera_y;
    out.neg_next_y = neg_next_y;
    out.neg_next_x = neg_next_x;
    out.y_int = y_int;
    return out;
}

/* camera_updateDerivedOffsets_803007C(camera = R5) -> R1, R2, R4, R6, R7, R8, nz, c, v */
Next camera_updateDerivedOffsets_803007C(void) {
    CameraOffsets res = camera_update_derived_offsets(G(Camera, R5));
    R1 = res.scroll_x, R2 = res.next_z, R4 = res.zero, R6 = res.camera_y, R7 = res.neg_next_y, R8 = res.neg_next_x;
    SET_FLAGS_CMP(0, res.y_int);
    RETURN_TO_CALLER();
}

/* ── battle_clampCameraToBounds_80300AC ── */
/* battle_clampCameraToBounds_80300AC: keep the battle camera's X, Y and Z scroll inside the stage
 * bounds. */

CameraBoundsResult clamp_camera_position(Camera *camera) {
    CameraBoundsResult result;

    /* Horizontal: clamp the next X to [MinX16_16, MaxScrollX], then store its integer part. */
    s32 x = camera->nextX_3c;
    s32 minX = camera->MinX16_16;
    if (x < minX) {
        x = minX;
    }
    s32 maxX = camera->MaxScrollX;
    if (x > maxX) {
        x = maxX;
    }
    camera->nextX_3c = x;
    result.scrollX = x >> 16;
    camera->ScrollX = result.scrollX;

    /* Vertical: clamp the next Y against bounds that move with the next Z. */
    u32 nextZ = camera->nextZ_44;
    u32 y = camera->nextY_40;
    u32 lowY = camera->MinY + nextZ;
    if ((s32)y < (s32)lowY) {
        y = lowY;
    }
    u32 highY = camera->CameraMinZ + nextZ;
    if ((s32)y > (s32)highY) {
        y = highY;
    }
    camera->nextY_40 = y;

    /* Depth: clamp the next Z against bounds that move with the clamped Y, recording both bounds. */
    u32 z = camera->nextZ_44;
    u32 lowZ = camera->MinY + y;
    camera->MinZ = lowZ;
    if ((s32)z < (s32)lowZ) {
        z = lowZ;
    }
    u32 highZ = camera->CameraMinZ + y;
    camera->MaxZ = highZ;
    if ((s32)z > (s32)highZ) {
        z = highZ;
    }
    camera->nextZ_44 = z;
    result.depth = z;

    /* On-screen Y: the integer part of the height relative to the depth. */
    result.cameraYInt = (s32)(y - z) >> 16;
    camera->CameraYInt = result.cameraYInt;

    return result;
}

/* The bare return at the end of the routine. It has no work of its own, so callers that
 * jump here keep the state they already had. */
static void camera_clamp_exit(void) {
    /* nothing left to do: the routine returns here */
}

/* battle_clampCameraToBounds_80300AC: entry used by the game. r5 = camera object. */
Next battle_clampCameraToBounds_80300AC(void) {
    CameraBoundsResult result = clamp_camera_position(G(Camera, R5));
    R1 = result.scrollX;
    R4 = result.depth;
    R6 = result.cameraYInt;
    RETURN_TO_CALLER();
}

/* locret_8030102: entry into the shared tail. Makes its one typed call, writes no
 * registers, and returns with the caller's registers and flags unchanged. */
Next locret_8030102(void) {
    camera_clamp_exit();
    RETURN_TO_CALLER();
}

/* ── camera_applyNextPosToScroll ── */
enum {
    SCROLL_BASE_OFFSET = 0x80, /* added to both axes of the integer camera position */
    SCROLL_X_ADJUST = 8,       /* further X offset (+0x88 in total) */
    SCROLL_Y_ADJUST = 0x30     /* further Y offset (+0xB0 in total) */
};

/* Convert the camera's fixed-point next position to pixel scroll values.
 * Writes ScrollX and CameraYInt. Returns the Y base before the final Y adjustment,
 * so the adapter can set the flags from the final add. */
u32 apply_next_pos_to_scroll(Camera *camera) {
    s32 nextX = camera->nextX_3c;
    u32 scrollX = (nextX >> 16) + SCROLL_BASE_OFFSET + SCROLL_X_ADJUST;
    camera->ScrollX = scrollX;

    s32 nextY = camera->nextY_40;
    u32 scrollYBase = (nextY >> 16) + SCROLL_BASE_OFFSET;
    camera->CameraYInt = scrollYBase + SCROLL_Y_ADJUST;
    return scrollYBase;
}

/* camera_applyNextPosToScroll: r5 = camera; returns r4 = Y scroll, flags from the final add */
Next camera_applyNextPosToScroll(void) {
    u32 scrollYBase = apply_next_pos_to_scroll(G(Camera, R5));
    R4 = scrollYBase + SCROLL_Y_ADJUST;
    RETURN_TO_CALLER();
}

/* ── camera_SavePosition_803011A ── */
/* Copy the camera's current scroll position into its saved slots.
 * Returns the saved Y value, which the original leaves in r1. */
u32 camera_save_position_camera_SavePosition_803011A(Camera *camera) {
    u16 scroll_x = camera->ScrollX;
    camera->SavedScrollX = scroll_x;

    u16 camera_y = camera->CameraYInt;
    camera->SavedCameraYInt = camera_y;
    return camera_y;
}

/* camera_SavePosition_803011A(r5 = camera) -> r1 */
Next camera_SavePosition_803011A(void) {
    R1 = camera_save_position_camera_SavePosition_803011A(G(Camera, R5));
    RETURN_TO_CALLER();
}

/* ── nullsub_7 ── */
/* nullsub_7 (0x08030124): a no-op stub. The original is just `mov pc, lr`,
 * so it does nothing and returns to its caller. */
void nullsub_7_body(void) {
}

/* nullsub_7: no inputs, no outputs, no flags. */
Next nullsub_7(void) {
    nullsub_7_body();
    RETURN_TO_CALLER();
}

/* ── camera_LoadPositionFromSource_8030126 ── */
/* Copy the camera position (X, Y, Z words) from the struct that
 * camera->PositionSrcPtr points to into the camera's own fields.
 * The source pointer is read once, before any field is written, as the
 * original does. */
void camera_load_position_from_source(Camera *camera) {

    Rec_camera_load_position_from_source_source *source = camera->PositionSrc;

    camera->X = source->unk_00;
    camera->Y = source->unk_04;
    camera->Z = source->unk_08;
}

/* camera_LoadPositionFromSource_8030126(r5 = camera) -> no results.
 * r2 and r7 are scratch and are not preserved. */
Next camera_LoadPositionFromSource_8030126(void) {
    camera_load_position_from_source(G(Camera, R5));
    RETURN_TO_CALLER();
}

/* ── camera_applyDeltaToRenderInfoScroll_8030136 ── */
/* Shift the BG scroll by how far the camera moved since the last frame.
 * camera: the camera struct. The render info is the one the battle toolkit points to. */
void camera_apply_delta_to_render_info_scroll(Camera *camera) {
    u32 delta_x = camera->ScrollX - camera->SavedScrollX;
    u32 delta_y = camera->CameraYInt - camera->SavedCameraYInt;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Add the camera movement to the current background scroll (16-bit wrap). */
    u16 scroll_x = render_info->BG1ScrollX + delta_x;
    u16 scroll_y = render_info->BG1ScrollY + delta_y;

    /* Write the new scroll to the primary and alternate background registers. */
    render_info->BG1ScrollX = scroll_x;
    render_info->BG1ScrollY = scroll_y;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BGScrollY2 = scroll_y;
}

/* camera_applyDeltaToRenderInfoScroll_8030136: 08030136-08030158 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: -
 *   clobbers: nz c v r0 r1 r2 r4 r6 r7 */
Next camera_applyDeltaToRenderInfoScroll_8030136(void) {
    camera_apply_delta_to_render_info_scroll(G(Camera, R5));
    RETURN_TO_CALLER();
}

/* ── camera_applyScrollToBgLayers_8030158 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipSelectCheck check_chip_select_offsets(void);
/* generated wrapper: camera_shouldApplyBgScrollToBothLayerPairs_80269E2 calls its typed function check_chip_select_offsets directly (C values, no guest registers) */
static inline u32 call_camera_shouldApplyBgScrollToBothLayerPairs_80269E2(void) {
    return check_chip_select_offsets().allowed;
}

/* Scroll the BG layers by how far the camera moved since the last frame.
 * The BG1 pair always follows the camera. The BG2/BG3 pair follows only
 * when the camera helper says it should. */
void camera_applyScrollToBgLayers(Camera *camera) {
    u16 deltaX = camera->ScrollX - camera->SavedScrollX;
    u16 deltaY = camera->CameraYInt - camera->SavedCameraYInt;

    /* BG1 pair always follows the camera. */
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG1ScrollXAlt += deltaX;
    renderInfo->BGScrollY2 += deltaY;

    /* BG2/BG3 pair follows only when the helper returns zero. */
    if (call_camera_shouldApplyBgScrollToBothLayerPairs_80269E2() != 0) {
        return;
    }

    renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG2ScrollX += deltaX;
    renderInfo->BG3ScrollY += deltaY;
}

/* camera_applyScrollToBgLayers_8030158: the camera object is the first argument,
 * the toolkit is the global eToolkit. The camera argument is unchanged on return. */
Next camera_applyScrollToBgLayers_8030158(void) {
    camera_applyScrollToBgLayers(G(Camera, R5));
    RETURN_TO_CALLER();
}

/* ── camera_applyScrollDeltaToBgScroll ── */

/* Adds the camera's scroll movement since the last frame to the BG scroll registers of the render
 * info. */
void apply_scroll_delta_to_bg_scroll(Rec_apply_scroll_delta_to_bg_scroll_camera *camera) {
    u32 delta_x = camera->ScrollX - (u32)camera->SavedScrollX;
    u32 delta_y = camera->CameraYInt - camera->SavedCameraYInt;

    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    u32 bg_scroll_x = render_info->BG1ScrollX + delta_x;
    u32 bg_scroll_y_before = render_info->BG1ScrollY;
    u32 bg_scroll_y = bg_scroll_y_before + delta_y;

    render_info->BG1ScrollX = bg_scroll_x;
    render_info->BG1ScrollY = bg_scroll_y;
}

/* camera_applyScrollDeltaToBgScroll: inputs r5 (camera), outputs c v */
Next camera_applyScrollDeltaToBgScroll(void) {
    apply_scroll_delta_to_bg_scroll(G(Rec_apply_scroll_delta_to_bg_scroll_camera, R5));
    RETURN_TO_CALLER();
}

/* ── camera_writeUnk03_14_80301b2 ── */
/* Point the camera at a new shake effect and position source. Returns the
 * camera object so the caller can keep using it. */
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr) {
    Camera *camera = eToolkit.CameraPtr;
    camera->PositionUpdateMode = shakeEffectIndex;
    camera->PositionSrcPtr = positionSrcPtr;
    return camera;
}

/* Adapter: shake effect index, position source pointer and the camera object's
 * address are passed through the registers. */
Next camera_writeUnk03_14_80301b2(void) {
    R2 = (u32)set_camera_shake_and_source((u8)R0, R1);
    RETURN_TO_CALLER();
}

/* ── camera_targetPlayer ── */
/* Point the camera at the overworld player: set the camera's follow flag and
 * store the player's position block as its target.
 * Returns the camera pointer. */
u32 camera_follow_player(void) {
    Camera *camera = eToolkit.CameraPtr;
    camera->PositionUpdateMode = 1;

    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    camera->PositionSrcPtr = (uintptr_t)&player->X;

    return (uintptr_t)camera;
}

/* camera_targetPlayer(r10 = toolkit, lr) -> r2 = camera pointer */
Next camera_targetPlayer(void) {
    R2 = camera_follow_player();
    RETURN_TO_CALLER();
}

/* ── GetCameraXYZ ── */
/* Read the current camera position (X/Y/Z) from the toolkit's active camera object.
 * The toolkit is the global eToolkit; its CameraPtr is the active camera. */
void get_camera_xyz(u32 *out_x, u32 *out_y, u32 *out_z) {
    Camera *camera = eToolkit.CameraPtr;
    *out_x = camera->X;
    *out_y = camera->Y;
    *out_z = camera->Z;
}

/* GetCameraXYZ(inputs: lr; outputs: r0 r1 r2; clobbers: r3) */
Next GetCameraXYZ(void) {
    u32 x, y, z;
    get_camera_xyz(&x, &y, &z);
    R0 = x;
    R1 = y;
    R2 = z;
    RETURN_TO_CALLER();
}

/* ── SetCameraXYZ ── */
/* Store a new X/Y/Z camera position into the camera object that the
 * active toolkit points to. Returns the camera object pointer. */
u32 set_camera_xyz(u32 camera_x, u32 camera_y, u32 camera_z) {
    Camera *camera = eToolkit.CameraPtr;

    camera->X = camera_x;
    camera->Y = camera_y;
    camera->Z = camera_z;
    return (uintptr_t)camera;
}

/* SetCameraXYZ: x, y, z in; the camera object pointer is returned in the output. */
Next SetCameraXYZ(void) {
    set_camera_xyz(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── camera_doShakeEffect_80301e8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_isInFrontOfCamera(void);
/* generated wrapper: camera_isObjectInFrontOfCamera_80269D0 calls its typed function object_isInFrontOfCamera directly (C values, no guest registers) */
static inline u32 call_camera_isObjectInFrontOfCamera_80269D0(void) {
    return object_isInFrontOfCamera();
}

CurSubsystemResult check_cur_subsystem_in_use(void);
/* generated wrapper: IsCurSubsystemInUse calls its typed function check_cur_subsystem_in_use directly (C values, no guest registers) */
static inline bool call_IsCurSubsystemInUse(void) {
    CurSubsystemResult result = check_cur_subsystem_in_use();
    return result.is_in_use == 0;
}

PauseFlagCheckResult battle_pause_flag_check(void);
/* generated wrapper: battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 calls its typed function battle_pause_flag_check directly (C values, no guest registers) */
static inline u32 call_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    return battle_pause_flag_check().blocked;
}

RngStepResult advance_secondary_rng_GetRNGSecondary(void);
/* generated wrapper: GetRNGSecondary calls its typed function advance_secondary_rng_GetRNGSecondary directly (C values, no guest registers) */
static inline u32 call_GetRNGSecondary(void) {
    return advance_secondary_rng_GetRNGSecondary().new_seed;
}

/* Camera shake: table of 8-byte entries (random mask, bias), indexed by magnitude or shake index.
 */
#define SHAKE_TABLE ((Rec_random_shake_offset_entry *)(uintptr_t)A_byte_8030284)

/* Random offset for one axis: (rng & mask) << 16, minus the entry's bias. */
static u32 random_shake_offset(Rec_random_shake_offset_entry *entry) {
    u32 random = call_GetRNGSecondary();
    u32 masked = (random & entry->unk_00) << 16;
    return masked - entry->unk_04;
}

/* Apply one frame of shake using the given table entry. */
static void shake_camera_frame(Rec_camera_doShakeEffect_cam *cam, Rec_random_shake_offset_entry *entry) {
    u32 offset_x = random_shake_offset(entry);
    cam->nextX_3c = cam->X + offset_x;
    cam->ShakeOffsetX = 0;

    /* eCamera byte at 0x4C: when nonzero, the X shake offset is mirrored
     * (the header has no named field there yet, so it is read from the padding). */
    u32 mirror = eCamera.pad_4C[0];
    if (mirror != 0) {
        cam->ShakeOffsetX = (0 - offset_x) << 1;
    }

    u32 offset_y = random_shake_offset(entry);
    cam->nextY_40 = cam->Y + offset_y;
    cam->nextZ_44 = cam->Z;
}

/* The duration counter is used while an object is in front of the camera,
 * or while the subsystem is busy, or while time is stopped/paused. */
static bool use_duration_shake(void) {
    if (call_camera_isObjectInFrontOfCamera_80269D0() != 0) {
        return true;
    }
    if (call_IsCurSubsystemInUse()) {
        return true;
    }
    return call_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4() != 0;
}

/* Advance the camera shake by one frame and set the next camera position. */
void camera_doShakeEffect(Rec_camera_doShakeEffect_cam *cam) {
    Rec_random_shake_offset_entry *shake_table = SHAKE_TABLE;

    if (use_duration_shake()) {
        u16 duration = cam->ShakeDuration;
        if (duration != 0) {
            u32 magnitude = cam->ShakeMagnitude;
            cam->ShakeDuration = duration - 1;
            shake_camera_frame(cam, &shake_table[magnitude]);
            return;
        }
    }

    u16 frames = cam->ShakeFrames;
    if (frames == 0) {
        /* Shake finished: reset magnitude and snap to the base position. */
        cam->ShakeMagnitude = 0;
        cam->nextX_3c = cam->X;
        cam->nextY_40 = cam->Y;
        cam->nextZ_44 = cam->Z;
        cam->ShakeOffsetX = 0;
        return;
    }

    u32 index = cam->ShakeIndex;
    cam->ShakeFrames = frames - 1;
    shake_camera_frame(cam, &shake_table[index]);
}

Next camera_doShakeEffect_80301e8(void) {
    camera_doShakeEffect(G(Rec_camera_doShakeEffect_cam, R5));
    RETURN_TO_CALLER();
}

/* ── camera_initShakeEffect_80302a8 ── */
/* Start a camera shake: the camera is reached through the toolkit.
 * Stores the shake magnitude and duration into the camera struct.
 * Returns the camera's address. */
u32 camera_initShakeEffect(u16 magnitude, u16 duration) {
    Camera *camera = eToolkit.CameraPtr;
    camera->ShakeMagnitude = magnitude;
    camera->ShakeDuration = duration;
    return (uintptr_t)camera;
}

/* camera_initShakeEffect_80302a8(r0 = magnitude, r1 = duration) -> r2 */
Next camera_initShakeEffect_80302a8(void) {
    R2 = camera_initShakeEffect((u16)R0, (u16)R1);
    RETURN_TO_CALLER();
}

/* ── cameraSetShake ── */
/* cameraSetShake: store the shake index and frame count in the camera object.
 * Returns the camera pointer, which the original leaves in r2. */
u32 camera_set_shake(u32 shake_index, u32 shake_frames) {
    Camera *camera = eToolkit.CameraPtr;
    camera->ShakeIndex = shake_index;
    camera->ShakeFrames = shake_frames;
    return (uintptr_t)camera;
}

/* cameraSetShake(shake index, shake frames) -> camera pointer */
Next cameraSetShake(void) {
    R2 = camera_set_shake(R0, R1);
    RETURN_TO_CALLER();
}

/* ── camera_raiseYWithLimit ── */
/* camera_raiseYWithLimit: 080302C0-080302D0 THUMB, bn6f asm03_0.s:22561
 * Stores newY (and companion) into the camera only when newY is not below
 * the camera's current Y limit (signed compare). Returns the camera pointer
 * and the limit value that was read, which the original leaves in r2 and r3.
 */

CameraRaiseResult camera_raiseYWithLimit_core(u32 candidateY, u32 companionValue) {
    CameraRaiseResult result;
    Camera *cameraPtr = eToolkit.CameraPtr;
    /* The summary calls the 0xE slot the camera's Y limit; the field name is the struct's name at that offset */
    u16 currentLimitY = cameraPtr->ShakeMagnitude;

    result.cameraPtr = (uintptr_t)cameraPtr;
    result.previousLimitY = currentLimitY;

    /* Only raise the limit when the new value is not below the current one */
    if ((s32)candidateY >= currentLimitY) {
        /* Y limit, and the companion value written alongside it */
        cameraPtr->ShakeMagnitude = candidateY;
        cameraPtr->ShakeDuration = companionValue;
    }
    return result;
}

/* camera_raiseYWithLimit(r0 = newY, r1 = companion) -> r2, r3 */
Next camera_raiseYWithLimit(void) {
    CameraRaiseResult result = camera_raiseYWithLimit_core(R0, R1);
    R2 = result.cameraPtr;
    R3 = result.previousLimitY;
    RETURN_TO_CALLER();
}

/* ── camera_callModeHandler ── */
ScrollCopyResult copy_scroll_to_render_layers(void);
SnapScrollResult snap_scroll_to_camera(void);
ScrollClearResult clear_scroll_offsets(void);
BgScrollSyncResult sync_camera_bg_scroll(void);
void do_nothing_nullsub_60(void);

/* Camera modes are byte offsets into the game's handler table. */
enum {
    CAMERA_MODE_COPY_TO_LAYERS = 0x0,
    CAMERA_MODE_SNAP_SCROLL = 0x4,
    CAMERA_MODE_CLEAR_SCROLL = 0x8,
    CAMERA_MODE_SYNC_BG_SCROLL = 0xC,
    CAMERA_MODE_IDLE = 0x10
};

/* Run the per-frame update for the camera's current mode.
 * The result has the layout of the background sync's result: render info pointer (not used by
 * callers), then the scroll mask and camera address that the mode's handler leaves behind. */
BgScrollSyncResult camera_runModeHandler(const Camera *camera, u32 camera_addr, u32 scroll_mask) {
    BgScrollSyncResult result = {0, scroll_mask, camera_addr};

    switch (camera->Mode) {
    case CAMERA_MODE_COPY_TO_LAYERS: {
        ScrollCopyResult copied = copy_scroll_to_render_layers();
        result = (BgScrollSyncResult){0, copied.mask, (uintptr_t)copied.camera};
        break;
    }
    case CAMERA_MODE_SNAP_SCROLL: {
        SnapScrollResult snapped = snap_scroll_to_camera();
        result = (BgScrollSyncResult){0, snapped.mask, (uintptr_t)snapped.camera};
        break;
    }
    case CAMERA_MODE_CLEAR_SCROLL: {
        ScrollClearResult cleared = clear_scroll_offsets();
        result = (BgScrollSyncResult){0, cleared.mask, (uintptr_t)cleared.camera};
        break;
    }
    case CAMERA_MODE_SYNC_BG_SCROLL:
        result = sync_camera_bg_scroll();
        break;
    case CAMERA_MODE_IDLE:
        do_nothing_nullsub_60();
        break;
    default:
        /* Past the end of the handler table: not a valid camera mode. */
        break;
    }

    return result;
}

Next camera_callModeHandler(void) {
    BgScrollSyncResult result = camera_runModeHandler(G(Camera, R5), R5, R4);
    R4 = result.r4;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── camera_CopyScrollToRenderLayers_80302F8 ── */
/* Mask for the 8-bit scroll offsets the render layers take. */
#define SCROLL_OFFSET_MASK 0xFF

/* Result of copying scroll: the camera and the scroll mask. */

/* Copy the camera's scroll position into the render info block.
 * Each scroll value is truncated to 8 bits and written to the
 * X and Y scroll registers of the background layers. */
ScrollCopyResult copy_scroll_to_render_layers(void) {
    ScrollCopyResult result;
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_OFFSET_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_OFFSET_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* X scroll goes to the three horizontal background offsets. */
    render_info->BG1ScrollX = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BG2ScrollX = scroll_x;

    /* Y scroll goes to the three vertical background offsets. */
    render_info->BG1ScrollY = scroll_y;
    render_info->BGScrollY2 = scroll_y;
    render_info->BG3ScrollY = scroll_y;

    result.camera = camera;
    result.mask = SCROLL_OFFSET_MASK;
    return result;
}

/* camera_CopyScrollToRenderLayers_80302F8() -> r4 = mask, r5 = camera */
Next camera_CopyScrollToRenderLayers_80302F8(void) {
    ScrollCopyResult result = copy_scroll_to_render_layers();
    R5 = (u32)result.camera;
    R4 = result.mask;
    RETURN_TO_CALLER();
}

/* ── renderInfo_SnapScrollToCamera_8030316 ── */
/* renderInfo_SnapScrollToCamera_8030316: 08030316-08030336 THUMB
 * Copies the camera's scroll position into the BG scroll registers, masked to 8 bits,
 * and zeroes BG2 X and BG3 Y.
 * Returns the mask in r4 and the camera pointer in r5. */

#define SCROLL_MASK 0xFF

/* Snap the render-info background scroll to the camera's scroll position,
 * then reset BG2 X and BG3 Y to zero. */
SnapScrollResult snap_scroll_to_camera(void) {
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Snap the background scroll to the camera, both X copies and both Y copies. */
    render_info->BG1ScrollX = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BG1ScrollY = scroll_y;
    render_info->BGScrollY2 = scroll_y;

    /* BG2 X and BG3 Y are reset to zero. */
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    return (SnapScrollResult){SCROLL_MASK, camera};
}

/* renderInfo_SnapScrollToCamera_8030316() -> r4 = mask, r5 = camera */
Next renderInfo_SnapScrollToCamera_8030316(void) {
    SnapScrollResult result = snap_scroll_to_camera();
    R4 = result.mask;
    R5 = (u32)(uintptr_t)result.camera;
    RETURN_TO_CALLER();
}

/* ── render_ClearScrollOffsets_8030336 ── */
/* 8-bit mask applied to the camera scroll values. */
enum { SCROLL_LOW_BYTE_MASK = 0xFF };

/* Result of clearing scroll offsets: the camera and the 8-bit scroll mask. */

/* Copy the low 8 bits of the camera scroll into the render info, then zero the
 * fields that the render info also keeps separately. The write order matches the
 * original, so the later zero writes win where the fields overlap. */
ScrollClearResult clear_scroll_offsets(void) {
    ScrollClearResult result;
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_LOW_BYTE_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_LOW_BYTE_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Mirror the camera's low byte into the horizontal and vertical scroll fields. */
    render_info->BG1ScrollX = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BG2ScrollX = scroll_x;
    render_info->BG1ScrollY = scroll_y;
    render_info->BGScrollY2 = scroll_y;
    render_info->BG3ScrollY = scroll_y;

    /* Then zero the main offsets; these overwrite some of the values written above. */
    render_info->BG1ScrollX = 0;
    render_info->BG1ScrollY = 0;
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    result.camera = camera;
    result.mask = SCROLL_LOW_BYTE_MASK;
    return result;
}

/* render_ClearScrollOffsets_8030336() -> r4 = 0xFF, r5 = camera pointer */
Next render_ClearScrollOffsets_8030336(void) {
    ScrollClearResult result = clear_scroll_offsets();
    R4 = result.mask;
    R5 = (u32)(uintptr_t)result.camera;
    RETURN_TO_CALLER();
}

/* ── camera_syncBgScroll ── */
/* Mask for the BG scroll registers: the 9-bit scroll range of the BG layer. */
#define BG_SCROLL_MASK 0x1FF

enum {
    /* The BG layer's vertical scroll is this many pixels less than the camera's integer Y. */
    BG_SCROLL_Y_LIFT_PIXELS = 8
};

/* Results of camera_syncBgScroll that the adapter must hand back. */

/* Copy the camera scroll into the BG scroll offsets of the render info.
 * X is stored masked; Y is offset up by 8 pixels, then masked. */
BgScrollSyncResult sync_camera_bg_scroll(void) {
    Camera *camera = eToolkit.CameraPtr;
    u32 scroll_x = camera->ScrollX;
    u32 camera_y = camera->CameraYInt;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;
    u32 mask = BG_SCROLL_MASK;

    render_info->BG1ScrollX = scroll_x & mask;

    u32 bg_y = (camera_y - BG_SCROLL_Y_LIFT_PIXELS) & mask;
    render_info->BG1ScrollY = bg_y;

    BgScrollSyncResult result = {(uintptr_t)render_info, mask, (uintptr_t)camera};
    return result;
}

/* camera_syncBgScroll: 0803035E-0803037A THUMB, bn6f asm03_0.s:23116 inputs: r10 lr; clobbers: r1 r7 */
Next camera_syncBgScroll(void) {
    BgScrollSyncResult res = sync_camera_bg_scroll();
    R4 = res.r4;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── nullsub_60 ── */
/* Empty stub: does nothing. */
void do_nothing_nullsub_60(void) {
}

/* nullsub_60() */
Next nullsub_60(void) {
    do_nothing_nullsub_60();
    RETURN_TO_CALLER();
}
