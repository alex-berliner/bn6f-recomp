/*
 * overworld/object_interaction.c
 * Projects overworld objects to the screen and tests which object the player touches or talks to.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── projectObjectToScreen_800362C ── */
/* The 240x160 screen: its centre, the clip bounds with a margin around it, and
 * the position reported for points outside those bounds. */
enum {
    SCREEN_CENTER_X = 0x78,
    SCREEN_CENTER_Y = 0x50,
    SCREEN_CLIP_MIN_X = -0x20,
    SCREEN_CLIP_MAX_X = 0xF0 + 0x20,
    SCREEN_CLIP_MIN_Y = -0x20,
    SCREEN_CLIP_MAX_Y = 0xA0 + 0x40,
    CLIP_FALLBACK_X = 0xA0,
    CLIP_FALLBACK_Y = 0x50
};

/* eCamera layout as this function uses it: only the mirror-x flag byte. */
typedef struct {
    u8 pad_00[0x4C];
    u8 MirrorX;
} CameraMirrorView;

/* Project the world position of `object` into screen space, relative to the
 * camera's next-frame scroll. When the camera's mirror flag is set the x axis
 * is mirrored. Points outside the clip bounds collapse to the fixed fallback
 * position with the visible flag cleared. */
ScreenProjection project_object_to_screen(Rec_draw_and_refresh_hp_gauges_position *object) {
    ScreenProjection out;
    Camera *camera = eToolkit.CameraPtr;

    s32 x = (u32)object->unk_02 - ((s32)camera->nextX_3c >> 16);
    if (((const CameraMirrorView *)&eCamera)->MirrorX != 0) {
        x = -x;
    }
    x += SCREEN_CENTER_X; /* centre horizontally on the screen */

    s32 y = object->unk_06 - ((s32)camera->nextY_40 >> 16);
    y += SCREEN_CENTER_Y; /* centre vertically on the screen */
    s32 depth = object->unk_0A - ((s32)camera->nextZ_44 >> 16);
    y -= depth; /* height shifts with Z distance */

    if (x >= SCREEN_CLIP_MIN_X && x < SCREEN_CLIP_MAX_X && y >= SCREEN_CLIP_MIN_Y && y < SCREEN_CLIP_MAX_Y) {
        out.x = x;
        out.y = y;
        out.visible = 1;
    } else {
        out.x = CLIP_FALLBACK_X;
        out.y = CLIP_FALLBACK_Y;
        out.visible = 0;
    }
    out.camera = (uintptr_t)camera;
    return out;
}

Next projectObjectToScreen_800362C(void) {
    ScreenProjection out = project_object_to_screen(G(Rec_draw_and_refresh_hp_gauges_position, R0));
    R0 = out.x;
    R1 = out.y;
    R2 = out.visible;
    RETURN_TO_CALLER();
}

/* ── cameraProjectObject_8003694 ── */
/* Project a world-space object position through the camera into screen
 * coordinates and depth, then clip against the visible viewport.
 *
 * obj_ptr  : pointer to object (u32 x, u32 y, u32 z at offsets 0, 4, 8)
 * toolkit  : pointer to the toolkit struct (used to fetch camera pointer)
 *
 * Returns screen_x, screen_y, visibility flag, and a depth word.
 * Flags (nzcv) come from the depth word + 0x60 addition. */

#define VIEWPORT_X_MIN  (-0x20)
#define VIEWPORT_X_MAX  0x110
#define VIEWPORT_Y_MIN  (-0x20)
#define VIEWPORT_Y_MAX  0xE0
#define SCREEN_X_OFFSET 0x78 /* half-width of the 240-pixel GBA screen */
#define SCREEN_Y_OFFSET 0x52 /* baseline offset for floor Y */
#define DEPTH_BIAS      0x800000u
#define DRAW_Z_OFFSET   0x60

ProjectionResult project_object_to_screen_sub_8003694(Rec_project_object_to_screen_sub_8003694_obj_ptr *obj_ptr) {
    Camera *camera = eToolkit.CameraPtr;

    /* World-to-camera offsets */
    u32 dx = obj_ptr->unk_00 - camera->nextX_3c;
    u32 dy = obj_ptr->unk_04 - camera->nextY_40;

    /* Screen X: average of the two offsets, shifted down, then centered */
    u32 screen_x = (u32)((s32)(dx + dy) >> 16) + SCREEN_X_OFFSET;

    /* Half-difference of Y and X offsets: a depth-like intermediate */
    u32 half_diff = (s32)(dy - dx) >> 1;

    /* Depth Z: camera Z biased + 0x800000, plus the half-difference */
    u32 cam_z = camera->nextZ_44;
    u32 depth_raw = (s32)(cam_z + DEPTH_BIAS + half_diff) >> 16;

    /* Screen Y: half_diff minus object Z plus camera Z, shifted down */
    u32 obj_z = obj_ptr->unk_08;
    u32 screen_y = (u32)((s32)(half_diff - obj_z + cam_z) >> 16) + SCREEN_Y_OFFSET;

    /* Clip test against viewport bounds (signed comparisons) */
    bool inside = (s32)screen_x >= VIEWPORT_X_MIN && (s32)screen_x < VIEWPORT_X_MAX &&
                  (s32)screen_y >= VIEWPORT_Y_MIN && (s32)screen_y < VIEWPORT_Y_MAX;

    ProjectionResult res;
    res.screen_x = screen_x;
    res.screen_y = screen_y;
    res.visible = inside ? 1 : 0;
    res.depth_raw = depth_raw;
    res.depth_final = depth_raw + DRAW_Z_OFFSET;
    return res;
}

Next cameraProjectObject_8003694(void) {
    ProjectionResult p = project_object_to_screen_sub_8003694(G(Rec_project_object_to_screen_sub_8003694_obj_ptr, R0));
    R0 = p.screen_x;
    R1 = p.screen_y;
    R2 = p.visible;
    RETURN_TO_CALLER();
}

/* ── object_Clear3RAMBytes_800371A ── */
/* Clear three one-byte game variables (byte_2036778, dword_203CA7C, byte_2036830). Each store is a
 * single byte, even though dword_203CA7C is named as a dword. Takes no arguments and returns nothing. */
void clear_three_ram_bytes(void) {
    byte_2036778 = 0;
    dword_203CA7C = 0;
    byte_2036830 = 0;
}

/* 0800371A: no inputs or outputs. */
Next object_Clear3RAMBytes_800371A(void) {
    clear_three_ram_bytes();
    RETURN_TO_CALLER();
}

/* ── object_800372A ── */
enum { OBJECT_TYPE_MASK = 0xF };

typedef struct {
    u8 *count_ptr;
    u32 slot_offset;
} SlotInfo;

/* Append the object to the slot list selected by its type nibble. */
static SlotInfo register_object_in_slot(BattleObject *object) {
    u8 type = object->Type;
    const Rec_object_PtrPairs_800374C *pair = &object_PtrPairs_800374C[type & OBJECT_TYPE_MASK];
    u32 *slots = (u32 *)(uintptr_t)pair->unk_00; /* pointer field unk_00 is still u32 */
    u8 *count_ptr = pair->unk_04;
    u8 count = *count_ptr;

    slots[count] = (uintptr_t)object;
    *count_ptr = count + 1;

    return (SlotInfo){count_ptr, count << 2};
}

Next object_800372A(void) {
    SlotInfo info = register_object_in_slot(G(BattleObject, R5));
    R2 = (u32)(uintptr_t)info.count_ptr;
    R3 = info.slot_offset;
    RETURN_TO_CALLER();
}

/* ── ZeroFillObjectInteractionAreas_800378C ── */
void zero_fill_by_word(u32 dest, u32 size);

/* Size in bytes of the overworld object interaction area table. */
enum { OW_OBJECT_INTERACTION_AREAS_SIZE = 0x280 };

/* Clear the overworld object interaction area table and reset its entry count to 0. */
void zero_fill_object_interaction_areas(void) {
    zero_fill_by_word(A_eOWObjectInteractionAreas, OW_OBJECT_INTERACTION_AREAS_SIZE);
    eNumOWObjectInteractionAreas = 0;
}

/* ZeroFillObjectInteractionAreas_800378C(): no register arguments. */
Next ZeroFillObjectInteractionAreas_800378C(void) {
    zero_fill_object_interaction_areas();
    RETURN_TO_CALLER();
}

/* ── createOWObjectInteractionArea_80037ac ── */
#define MAX_OW_OBJECT_INTERACTION_AREAS 0x20

/* One half in 16.16 fixed point, added before truncating so the value rounds. */
enum { FIXED_POINT_HALF = 0x8000 };

/* Round a 16.16 fixed-point coordinate to the nearest integer. */
static u32 round_fixed_coord(u32 coord) {
    return (coord + FIXED_POINT_HALF) >> 16;
}

/* Append an overworld object interaction area. The request is dropped if the
 * list is already full. The packed words are returned either way. */
InteractionAreaPacked create_ow_object_interaction_area(u32 x, u32 y, u32 z, u32 radiusAndReach, u32 flags,
                                                        u32 interactionFlagMask, u32 *interactionFlags) {
    u32 xyPacked = (round_fixed_coord(y) << 16) | round_fixed_coord(x);
    InteractionAreaPacked packed;
    packed.radiusReach = radiusAndReach << 16;
    packed.zRadiusReach = round_fixed_coord(z) | packed.radiusReach;

    u32 count = eNumOWObjectInteractionAreas;
    if ((s32)count >= MAX_OW_OBJECT_INTERACTION_AREAS) {
        return packed;
    }

    OWObjectInteractionArea *area = &eOWObjectInteractionAreas[count];
    area->xyPacked_00 = xyPacked;
    area->Z_Radius_ZReachAmount = packed.zRadiusReach;
    area->Flags = flags;
    area->InteractionFlagMask = interactionFlagMask;
    area->InteractionFlagsPtr = interactionFlags;

    eNumOWObjectInteractionAreas++;
    return packed;
}

/* createOWObjectInteractionArea_80037ac(r0 = x, r1 = y, r2 = z, r3 = radius/reach,
 *     r4 = flags, r5 = interaction flag mask, r6 = interaction flags) -> r2, r3 */
Next createOWObjectInteractionArea_80037ac(void) {
    InteractionAreaPacked packed = create_ow_object_interaction_area(R0, R1, R2, R3, R4, R5, G(u32, R6));
    R2 = packed.zRadiusReach;
    R3 = packed.radiusReach;
    RETURN_TO_CALLER();
}

/* ── checkOWObjectInteractions_80037f4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 overlap, scratch;
} call_checkOWObjectInteractionAreasOverlap_8003894_result;
AreaOverlap check_interaction_areas_overlap(OWObjectInteractionArea *areaA, OWObjectInteractionArea *areaB);
/* generated wrapper: checkOWObjectInteractionAreasOverlap_8003894 calls its typed function check_interaction_areas_overlap directly (C values, no guest registers) */
static inline call_checkOWObjectInteractionAreasOverlap_8003894_result
call_checkOWObjectInteractionAreasOverlap_8003894(OWObjectInteractionArea *r0, OWObjectInteractionArea *r1) {
    AreaOverlap result = check_interaction_areas_overlap(r0, r1);
    return (call_checkOWObjectInteractionAreasOverlap_8003894_result){result.overlap, result.scratch};
}

/* Scan all ordered pairs of OW interaction areas registered for this frame.
 * When an area's interaction mask shares bits with the other area's flags AND their
 * hitboxes overlap, OR the shared bits into each area's event-flag word, and if the
 * first area carries the snap-player flag, copy the other area's X/Y/Z to the player.
 * Clears the area count before returning.
 * Also hands back the last "other" area visited, the outer pass count and the final
 * inner index; all three are the values passed in when there is no pair to scan. */
OWPairResult scan_ow_pairs(u32 last_other_in, u32 passes_in, u32 other_index_in) {
    u32 count = eNumOWObjectInteractionAreas;
    if ((s32)count <= 1) {
        eNumOWObjectInteractionAreas = 0;
        OWPairResult untouched = {last_other_in, passes_in, other_index_in};
        return untouched;
    }

    u32 last_other = last_other_in;
    u32 passes = 0;
    u32 last_other_index = other_index_in;

    for (u32 i = 0; i < count; i++) {
        OWObjectInteractionArea *area = &eOWObjectInteractionAreas[i];

        u32 j;
        for (j = 0; j < count; j++) {
            if (i == j) {
                continue;
            }
            OWObjectInteractionArea *other = &eOWObjectInteractionAreas[j];
            last_other = (uintptr_t)other;

            /* quick reject: no shared interaction bits */
            u32 area_mask = area->InteractionFlagMask;
            u32 other_flags = other->Flags;
            if ((area_mask & other_flags) == 0) {
                continue;
            }

            /* full hitbox overlap test */
            if (call_checkOWObjectInteractionAreasOverlap_8003894(area, other).overlap == 0) {
                continue;
            }

            u32 *area_events = area->InteractionFlagsPtr;
            *area_events |= area_mask & other_flags;

            u32 area_flags = area->Flags;
            if (area_flags & OW_OBJECT_INTERACTION_AREA_FLAG_0x200000) {
                /* snap-player area: record the touched object's position */
                eOWPlayerObject.TouchedX = other->X;
                eOWPlayerObject.TouchedY = other->Y;
                eOWPlayerObject.Unk_76 = other->Z;
            }

            u32 other_mask = other->InteractionFlagMask;
            u32 *other_events = other->InteractionFlagsPtr;
            *other_events |= area_flags & other_mask;
        }

        passes = i + 1;
        last_other_index = j;
    }

    eNumOWObjectInteractionAreas = 0;
    OWPairResult scanned = {last_other, passes, last_other_index};
    return scanned;
}

/* checkOWObjectInteractions_80037f4() -> r4 r6 r7 (r5 preserved) */
Next checkOWObjectInteractions_80037f4(void) {
    OWPairResult result = scan_ow_pairs(R4, R6, R7);
    R4 = result.r4;
    R6 = result.r6;
    R7 = result.r7;
    RETURN_TO_CALLER();
}

/* ── checkOWObjectInteractionAreasOverlap_8003894 ── */

/* Test whether two overworld objects' interaction areas overlap.
 * In the X/Y plane this is a circle-circle test. On the Z axis, the lower
 * object reaches upward by its Z reach amount toward the higher one.
 * The exported signature passes both areas as u32 addresses, which its other
 * callers rely on, so they are converted to area pointers here. Typing the
 * parameters as OWObjectInteractionArea * requires changing those callers too. */
AreaOverlap check_interaction_areas_overlap(OWObjectInteractionArea *areaA, OWObjectInteractionArea *areaB) {
    AreaOverlap result;
    const OWObjectInteractionArea *a = areaA;
    const OWObjectInteractionArea *b = areaB;

    u32 dx = (s16)a->X - (s16)b->X;
    u32 dy = (s16)a->Y - (s16)b->Y;
    u32 distanceSquared = dx * dx + dy * dy;

    s32 radiusSum = a->Radius + b->Radius;

    if ((s32)distanceSquared >= radiusSum * radiusSum) {
        result.overlap = 0;
        result.scratch = distanceSquared;
        return result;
    }

    s32 zA = (s16)a->Z;
    s32 zB = (s16)b->Z;

    if (zA < zB) {
        /* A is lower, so A reaches toward B */
        s32 reachA = zA + a->ZReachAmount;
        result.overlap = zB <= reachA;
        result.scratch = reachA;
    } else {
        /* B is lower or level, so B reaches toward A */
        s32 reachB = zB + b->ZReachAmount;
        result.overlap = zA <= reachB;
        result.scratch = zA;
    }
    return result;
}

/* checkOWObjectInteractionAreasOverlap_8003894(r0 = area A, r1 = area B) -> r0, r2 */
Next checkOWObjectInteractionAreasOverlap_8003894(void) {
    AreaOverlap result =
        check_interaction_areas_overlap(G(OWObjectInteractionArea, R0), G(OWObjectInteractionArea, R1));
    R0 = result.overlap;
    R2 = result.scratch;
    RETURN_TO_CALLER();
}
