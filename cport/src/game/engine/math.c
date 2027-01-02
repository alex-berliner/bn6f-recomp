/*
 * engine/math.c
 * Angles, circle points, throw arcs, the random number generators, and (second range) the sprite scaling matrix
 * and division.
 * The sprite scaling matrix, division and a few small thunks.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── calcAngle_800117C ── */
/* calcAngle_800117C: angle from two packed fixed-point vectors.
 * Takes the high halfword of each argument, runs the BIOS ArcTan2 (SWI 0x0A),
 * and returns the angle shifted down to 8 bits. r2 gets the first argument's
 * sign-extended high halfword. */

AngleResult calc_angle(u32 first, u32 second) {
    s32 first_hi = (s32)first >> 16;
    s32 second_hi = (s32)second >> 16;
    u32 raw = bios_arctan2(second_hi, first_hi);

    AngleResult result;
    result.angle = raw >> 8;
    result.first_hi = first_hi;
    return result;
}

/* calcAngle_800117C(r0 = first, r1 = second) -> r0 = angle, r2 = first high halfword */
Next calcAngle_800117C(void) {
    AngleResult res = calc_angle(R0, R1);
    R0 = res.angle;
    R2 = res.first_hi;
    RETURN_TO_CALLER();
}

/* ── battle_calcAngleOctant_800118A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AngleResult calc_angle(u32 first, u32 second);
/* generated wrapper: calcAngle_800117C calls its typed function calc_angle directly (C values, no guest registers) */
static inline u32 call_calcAngle_800117C(u32 first, u32 second) {
    return calc_angle(first, second).angle;
}

enum { ANGLE_EIGHTH_TURN = 0x20, DIRECTION_MASK = 3 };

/* Round the vector's angle to the nearest cardinal direction (1..4).
 * A zero vector has no direction. */
u32 angle_octant(u32 dx, u32 dy) {
    if ((dx | dy) == 0) {
        return 0;
    }

    u32 angle = call_calcAngle_800117C(dx, dy);
    return (((angle + ANGLE_EIGHTH_TURN) >> 6) & DIRECTION_MASK) + 1;
}

/* battle_calcAngleOctant_800118A(r0 = dx, r1 = dy) -> r0 */
Next battle_calcAngleOctant_800118A(void) {
    R0 = angle_octant(R0, R1);
    RETURN_TO_CALLER();
}

/* ── math_getPolarVector ── */
/* Converts an angle index and a magnitude into a 2D vector using the
 * cos/sin tables (halfword entries, indexed by 2 * angle). Each component
 * is the product shifted right by 8. The raw 32-bit products are also
 * returned, because the original leaves them in the last two output registers. */

PolarVector polar_vector(u32 angleIndex, u32 scale) {
    /* Table entries are halfwords, so the byte offset is angle * 2. */
    u32 offset = angleIndex << 1;
    /* Cosine table in ROM (signed halfwords); bn6f_structs.h has no typed table for it */
    s32 cosValue = math_cosTable[offset / sizeof(*math_cosTable)];
    /* Sine table in ROM (signed halfwords); bn6f_structs.h has no typed table for it */
    s32 sinValue = byte_80066E0[offset / sizeof(*byte_80066E0)];

    PolarVector v;
    v.cosProduct = cosValue * scale;
    v.negSinProduct = (0u - sinValue) * scale;
    v.cosOut = (s32)v.cosProduct >> 8;
    v.negSinOut = (s32)v.negSinProduct >> 8;
    return v;
}

Next math_getPolarVector(void) {
    PolarVector v = polar_vector(R0, R1);
    R0 = v.cosOut;
    R1 = v.negSinOut;
    R2 = v.negSinProduct;
    RETURN_TO_CALLER();
}

/* ── math_directionToVector ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PolarVector polar_vector(u32 angleIndex, u32 scale);
/* generated wrapper: math_getPolarVector calls its typed function polar_vector directly (C values, no guest registers) */
static inline void call_math_getPolarVector_math_directionToVector(u32 angleIndex, u32 scale) {
    polar_vector(angleIndex, scale);
}

/* Converts a 1-based direction index into a polar vector. Direction 0 means
 * "no direction" and produces nothing. Otherwise the index is converted to a
 * 0-based angle in units of 64 and passed to math_getPolarVector, along with
 * the second argument forwarded unchanged. */
static void direction_to_vector(u32 direction, u32 forwarded_arg) {
    if (direction == 0) {
        return;
    }
    call_math_getPolarVector_math_directionToVector((direction - 1) << 6, forwarded_arg);
}

/* math_directionToVector(r0 = direction, r1 = forwarded arg) -> - */
Next math_directionToVector(void) {
    direction_to_vector(R0, R1);
    RETURN_TO_CALLER();
}

/* ── overworldObject_withinBoxCheck_signed_80011D6 ── */
/* Result of the box test: r0 gets 'inside', r2 gets the doubled size. */

/* Tests whether (x, y) falls within a box of width and height 2*size centred
 * on (box_x, box_y). Each offset is computed as (coord - box + size) and
 * compared as an unsigned value, so anything below the box wraps to a large
 * number and fails the test. */
BoxCheckResult overworld_box_check(u32 x, u32 y, u32 box_x, u32 box_y, u32 size) {
    BoxCheckResult result;
    u32 extent = size << 1;
    u32 offset_x = x - box_x + size;
    u32 offset_y;

    result.extent = extent;
    result.inside = 0;

    if (offset_x >= extent) {
        return result;
    }

    offset_y = y - box_y + size;
    if (offset_y >= extent) {
        return result;
    }

    result.inside = 1;
    return result;
}

/* overworldObject_withinBoxCheck_signed_80011D6(r0 = x, r1 = y, r2 = box_x, r3 = box_y, r4 = size)
 *   -> r0 = 1 if inside the box, else 0; r2 = size << 1 */
Next overworldObject_withinBoxCheck_signed_80011D6(void) {
    BoxCheckResult box = overworld_box_check(R0, R1, R2, R3, R4);
    R0 = box.inside;
    R2 = box.extent;
    RETURN_TO_CALLER();
}

/* ── getPointInCircle ── */
/* Returns 1 if (x, y) lies inside or on the circle centred on (center_x, center_y)
 * with the given radius, else 0. The test is the sign of radius^2 - distance^2,
 * computed with 32-bit wraparound. */
static u32 point_in_circle(u32 x, u32 y, u32 center_x, u32 center_y, u32 radius) {
    u32 dx = x - center_x;
    u32 dy = y - center_y;
    u32 radius_squared = radius * radius;
    u32 distance_squared = dx * dx + dy * dy;
    u32 difference = radius_squared - distance_squared;

    /* A negative difference means the point is outside the circle. */
    if ((s32)difference < 0) {
        return 0;
    }
    return 1;
}

/* getPointInCircle(r0 = x, r1 = y, r2 = cx, r3 = cy, r4 = radius) -> r0 (1 inside, 0 outside) */
Next getPointInCircle(void) {
    R0 = point_in_circle(R0, R1, R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── battle_calcTargetApproach ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

enum {
    Z_COORD = 2 /* index of Z in a run of X, Y, Z coordinate words */
};

/* No horizontal travel: if the target height is below the current one, return
 * the time taken to cover the height difference with zero initial Z velocity.
 * Otherwise return zero frames, with `speed` as the velocity. */
static void calc_vertical_approach(const u32 *coords, u32 targetZ, u32 speed, u32 accel, TargetApproach *result) {
    u32 height = targetZ - coords[Z_COORD];

    if ((s32)height >= 0) {
        result->zVelocity = speed;
        result->frames = 0;
        return;
    }

    u32 timeSquared = bios_divide(height, accel >> 8).quotient;
    u32 time = bios_square_root(timeSquared);
    u32 roundUp = (time & 0xFF) != 0 ? 1 : 0;

    result->frames = (time >> 8) + roundUp;
    result->zVelocity = 0;
}

/* Work out how to get from the X/Y/Z position at `position` to the target,
 * moving at horizontal speed `speed` under Z acceleration `accel`. */
TargetApproach calc_target_approach(Rec_calc_target_approach_position *position, u32 targetX, u32 targetY, u32 targetZ,
                                    u32 speed, u32 accel, u32 currentY) {
    TargetApproach result;
    result.speed = speed;
    result.currentY = currentY;

    if (speed == 0) {
        calc_vertical_approach(&position->unk_00, targetZ, speed, accel, &result);
        return result;
    }

    u32 x = position->unk_00;
    u32 y = position->unk_04;
    result.currentY = y;

    /* horizontal distance to the target */
    u32 dx = (s32)(targetX - x) >> 8;
    u32 dy = (s32)(targetY - y) >> 8;
    u32 distance = bios_square_root(dx * dx + dy * dy) << 8;

    /* travel time = distance / speed, rounded to the nearest frame */
    BiosDivision travel = bios_divide(distance, speed);
    u32 halfSpeed = speed >> 1;
    u32 frames = travel.quotient;
    if ((s32)(travel.remainder - halfSpeed) >= 0) {
        frames++;
    }
    result.speed = halfSpeed;

    if (frames == 0) {
        /* the original passes the position already advanced past X and Y, so
         * the height is read relative to the Z word rather than to X */
        calc_vertical_approach(&position->unk_08, targetZ, halfSpeed, accel, &result);
        return result;
    }

    /* initial Z velocity that lands on the target height after `frames` */
    u32 height = targetZ - position->unk_08;
    u32 climbVelocity = bios_divide(height, frames).quotient;
    u32 accelCompensation = ((0 - accel) * frames) >> 1;

    result.zVelocity = climbVelocity + accelCompensation;
    result.frames = frames;
    return result;
}

/* battle_calcTargetApproach(r0 = position, r1/r2/r3 = target X/Y/Z, r4 = speed,
 * r6 = Z acceleration) -> r0 = Z velocity, r1 = frames, r4, r7 */
Next battle_calcTargetApproach(void) {
    TargetApproach result = calc_target_approach(G(Rec_calc_target_approach_position, R0), R1, R2, R3, R4, R6, R7);
    R0 = result.zVelocity;
    R1 = result.frames;
    R4 = result.speed;
    R7 = result.currentY;
    RETURN_TO_CALLER();
}

/* ── object_calcStepDeltas ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Per-frame movement steps for an object moving toward a target.
 * stepCount is the number of frames the move takes; stepX and stepY are the
 * per-frame deltas, in the same units as the original calculation. */
typedef struct {
    u32 stepCount;
    u32 stepX;
    u32 stepY;
} StepDeltas;

/* Computes the offset from the object's current position (first two words of
 * the object struct) to the target, then divides it by the step count. */
static StepDeltas calc_step_deltas(Rec_calc_step_deltas_obj *obj, s32 targetX, s32 targetY, u32 speed, u32 frames) {
    u32 dx = targetX - obj->unk_00;
    u32 dy = targetY - obj->unk_04;

    /* Frame count is speed * 2 / -frames, rounded up when the remainder
     * reaches half the divisor. */
    BiosDivision count = bios_divide(speed << 1, 0u - frames);
    u32 stepCount = count.quotient;
    u32 halfMagnitude = count.magnitude >> 1;
    if ((s32)(count.remainder - halfMagnitude) >= 0) {
        stepCount += 1;
    }

    StepDeltas out;
    out.stepCount = stepCount;
    out.stepX = bios_divide(dx, stepCount).quotient;
    out.stepY = bios_divide(dy, stepCount).quotient;
    return out;
}

/* object_calcStepDeltas(r0 = object, r1 = target X, r2 = target Y,
 *                       r3 = speed, r4 = frames) -> no result registers used. */
Next object_calcStepDeltas(void) {
    (void)calc_step_deltas(G(Rec_calc_step_deltas_obj, R0), (s32)R1, (s32)R2, R3, R4);
    RETURN_TO_CALLER();
}

/* ── math_calcStepToPointAndArcTerms_80012C6 ── */
AngleResult calc_angle(u32 first, u32 second);
PolarVector polar_vector(u32 angleIndex, u32 scale);

/* Turns toward the point (pos_x, pos_y) from the reference point stored at ref_pos,
 * then computes a polar step of length (distance / (2 * speed)) along that angle.
 * The callers do not read the results; the second divide is kept so its BIOS call
 * (including divide-by-zero behavior) still happens. */
static void aim_step(Rec_aim_step_ref_pos *ref_pos, u32 pos_x, u32 pos_y, u32 scale_in, u32 speed) {
    u32 ref_x = ref_pos->unk_00;
    u32 ref_y = ref_pos->unk_04;

    /* Offset from the reference point to the position, in 8.8 fixed point. */
    u32 dx = pos_x - ref_x;
    u32 dy = pos_y - ref_y;

    /* Direction of the offset. */
    u32 angle = calc_angle(dy, dx).angle;

    /* Whole-pixel distance from the offset. */
    u32 dx_px = (s32)dx >> 8;
    u32 dy_px = (s32)dy >> 8;
    u32 dist_px = bios_square_root(dx_px * dx_px + dy_px * dy_px);

    /* Fixed-point distance divided by twice the speed. */
    u32 step = bios_divide(dist_px << 8, speed << 1).quotient;

    polar_vector(angle, step);

    /* Same divide the original performs; its result is not used by any caller. */
    bios_divide(scale_in << 17, speed * speed);
}

/* math_calcStepToPointAndArcTerms_80012C6(r0 = ref_pos, r1 = pos_x, r2 = pos_y, r4 = scale_in, r6 = speed); r5, r8 preserved. */
Next math_calcStepToPointAndArcTerms_80012C6(void) {
    aim_step(G(Rec_aim_step_ref_pos, R0), R1, R2, R4, R6);
    RETURN_TO_CALLER();
}

/* ── math_getThrowSpeeds ── */
AngleResult calc_angle(u32 first, u32 second);
PolarVector polar_vector(u32 angleIndex, u32 scale);

/* Launch speeds that carry a thrown object from the position at start_ptr
 * (three words: x, y, z) to the target in `duration` frames under `gravity`. */
ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity) {
    u32 start_x = start_ptr->unk_00;
    u32 start_y = start_ptr->unk_04;
    u32 start_z = start_ptr->unk_08;
    u32 dx = target_x - start_x;
    u32 dy = target_y - start_y;

    /* Heading and distance on the ground plane */
    u32 angle = calc_angle(dy, dx).angle;
    u32 dx_whole = (s32)dx >> 8;
    u32 dy_whole = (s32)dy >> 8;
    u32 distance = bios_square_root(dy_whole * dy_whole + dx_whole * dx_whole) << 8;

    /* Cover that distance evenly over the flight */
    u32 ground_speed = bios_divide(distance, duration).quotient;
    PolarVector ground = polar_vector(angle, ground_speed);

    /* Vertical launch speed: (height change - gravity * t^2 / 2) / t */
    s32 gravity_drop = (s32)(duration * duration * gravity) >> 1;
    u32 height_change = target_z - start_z;
    BiosDivision rise = bios_divide(height_change - gravity_drop, duration);

    return (ThrowSpeeds){ground.cosOut, ground.negSinOut, rise.quotient, rise.magnitude};
}

/* math_getThrowSpeeds(r0 = start position, r1/r2/r3 = target x/y/z,
 * r4 = duration, r6 = gravity) -> r0/r1/r2 = x/y/z speeds, r3 = z speed without its sign */
Next math_getThrowSpeeds(void) {
    ThrowSpeeds speeds = get_throw_speeds(G(Rec_get_throw_speeds_start_ptr, R0), R1, R2, R3, R4, R6);
    R0 = speeds.x;
    R1 = speeds.y;
    R2 = speeds.z;
    R3 = speeds.rise_magnitude;
    SET_FLAGS_ADD(R2, 0);
    RETURN_TO_CALLER();
}

/* ── battle_orStateFlags5c_8001382 ── */
/* Set bits in the battle state's alliance permission flags.
 * bits: flag bits to OR in. */
void or_alliance_permission_flags(u32 bits) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 *flags_addr = &battle_state->AlliancePermissionFlags;
    u32 flags = *flags_addr;
    *flags_addr = flags | bits;
}

/* battle_orStateFlags5c_8001382(r0 = bits); no outputs */
Next battle_orStateFlags5c_8001382(void) {
    or_alliance_permission_flags(R0);
    RETURN_TO_CALLER();
}

/* ── battle_clearAlliancePermissionFlags ── */
/* Clear the bits in `mask` from the battle state's alliance permission flags.
 * Reads the battle state through the toolkit; writes nothing to registers. */
static void clear_alliance_permission_flags(u32 mask) {
    BattleState *battleState = eToolkit.BattleStatePtr;
    u32 flags = battleState->AlliancePermissionFlags;
    battleState->AlliancePermissionFlags = flags & ~mask;
}

/* battle_clearAlliancePermissionFlags(r0 = mask) -> (none) */
Next battle_clearAlliancePermissionFlags(void) {
    clear_alliance_permission_flags(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getStateUnk5c_800139A ── */
/* Returns the alliance permission flags of the current battle state, found through the toolkit.
 * The argument is ignored (the toolkit is always A_eToolkit). It remains only because other
 * files still pass it; drop it once those callers are updated. */
u32 read_alliance_permission_flags(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    return battle_state->AlliancePermissionFlags;
}

/* battle_getStateUnk5c_800139A() -> r0 = alliance permission flags */
Next battle_getStateUnk5c_800139A(void) {
    R0 = read_alliance_permission_flags();
    RETURN_TO_CALLER();
}

/* ── battle_SetStateUnk5c_80013A2 ── */
/* Store the alliance permission flags into the current battle state.
 * Returns the battle state pointer. */
u32 set_alliance_permission_flags(u32 flags) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    battle_state->AlliancePermissionFlags = flags;
    return (uintptr_t)battle_state;
}

/* Adapter: the flags come in the first argument register and the battle state pointer goes back in the second. */
Next battle_SetStateUnk5c_80013A2(void) {
    set_alliance_permission_flags(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80013AA ── */
/* One entry of a sprite table; the offsets count from the start of the table. */
typedef struct {
    u32 FirstDataOffset;
    u32 SecondDataOffset;
    u32 ListNumberOffset; /* to a word that leads, from its own place, to the number of the part list */
    u32 PartListsOffset;  /* to the offsets of the part lists, which count from there */
} OamTableEntry;

/* One part of a sprite. */
typedef struct {
    u8 Tile;
    s8 X, Y;
    u8 SizeAndFlips; /* bits 0-3 size, bits 4-7 go to the flip bits of the attributes */
    u8 Shape;
} OamPart;

typedef struct {
    u8 Width, Height;
} OamPartSize;

typedef struct {
    u32 attr01;
    u32 attr2;
} OamAttributes;

typedef struct {
    const u8 *first_data, *second_data; /* what the entry points to */
    u32 count;                          /* OAM entries written */
} OamBuildResult;

enum {
    OAM_PART_LIST_END = 0xFF,
    OAM_PART_SIZE_MASK = 0xF,
    OAM_PART_FLIP_MASK = 0xF0,
    OAM_SIZES_PER_SHAPE = 4,
    OAM_COORDINATE_MASK = 0x1FF,
    OAM_ENTRY_NUMBER_MASK = 0xFF
};

#define OAM_PART_SIZES ((const OamPartSize *)(uintptr_t)A_byte_80014BC)

/* Where a part goes along one axis: mirrored about the origin when the sprite is flipped. */
static u32 oam_part_coordinate(s32 origin, s32 offset, u32 size, bool flip) {
    return (flip ? origin - offset - size : origin + offset) & OAM_COORDINATE_MASK;
}

/* Write the OAM entries of a sprite's parts, until the list ends or `bytes_left` is used up.
 * entry_and_flips: bits 0-7 the entry of the table, bit 8 flips sideways, bit 9 upside down. */
static OamBuildResult build_oam_entries(const u8 *table, u32 entry_and_flips, OamAttributes *oam, s32 x, s32 y,
                                        u32 palette, u32 first_tile, s32 bytes_left) {
    const u32 *entries = (const u32 *)table;
    const OamTableEntry *entry = (const OamTableEntry *)(table + entries[entry_and_flips & OAM_ENTRY_NUMBER_MASK]);
    bool flip_x = ((entry_and_flips >> 8) & 1) ^ eCamera.pad_4C[0]; /* the camera's side mirrors the field */
    bool flip_y = (entry_and_flips >> 9) & 1;

    const u32 *list_number = (const u32 *)(table + entry->ListNumberOffset);
    u32 number = *((const u8 *)list_number + *list_number);
    const u32 *part_lists = (const u32 *)(table + entry->PartListsOffset);
    const OamPart *part = (const OamPart *)((const u8 *)part_lists + part_lists[number]);

    u32 count = 0;
    for (; part->Tile != OAM_PART_LIST_END; part++, count++) {
        bytes_left -= sizeof(OamAttributes);
        if (bytes_left < 0) {
            break;
        }

        u32 size = part->SizeAndFlips & OAM_PART_SIZE_MASK;
        const OamPartSize *pixels = &OAM_PART_SIZES[part->Shape * OAM_SIZES_PER_SHAPE + size];
        u32 attr01 = (part->Shape << 14) + (size << 30);
        attr01 += oam_part_coordinate(y, part->Y, pixels->Height, flip_y);
        attr01 += oam_part_coordinate(x, part->X, pixels->Width, flip_x) << 16;
        attr01 += (flip_x << 28) ^ ((part->SizeAndFlips & OAM_PART_FLIP_MASK) << 22);
        attr01 += flip_y << 29;

        oam[count].attr01 = attr01;
        oam[count].attr2 = part->Tile + (palette << 12) + first_tile;
    }

    return (OamBuildResult){table + entry->FirstDataOffset, table + entry->SecondDataOffset, count};
}

/* sub_80013AA(r0 = table, r1 = entry and flips, r2 = OAM entries, r3 = x, r4 = y, r5 = palette, r6 = first tile,
 * r7 = bytes left) -> r0, r1 = the entry's data, r2 = entries written */
Next sub_80013AA(void) {
    OamBuildResult built = build_oam_entries(G(u8, R0), R1, G(OamAttributes, R2), R3, R4, R5, R6, R7);
    R0 = (uintptr_t)built.first_data;
    R1 = (uintptr_t)built.second_data;
    R2 = built.count;
    RETURN_TO_CALLER();
}

/* ── calc_hypotFixed12 ── */
/* Hypotenuse of a 12-bit fixed-point vector (x, y), returned in 12-bit fixed point.
 * Squares the integer parts, takes the BIOS square root of the sum, and shifts back. */
u32 hypot_fixed12(s32 x, s32 y) {
    s32 x_int = x >> 12;
    s32 y_int = y >> 12;
    u32 x_sq = x_int * x_int;
    u32 y_sq = y_int * y_int;
    u32 root = bios_square_root(x_sq + y_sq);
    return root << 12;
}

/* calc_hypotFixed12(r0 = x, r1 = y) -> r0 = length, r2 = whole part of y */
Next calc_hypotFixed12(void) {
    s32 y = (s32)R1;
    R0 = hypot_fixed12((s32)R0, y);
    R2 = y >> 12;
    RETURN_TO_CALLER();
}

/* ── copyWords_80014EC ── */
enum {
    WORD_BYTES = 4 /* the copy moves one 32-bit word per step; sizes count bytes */
};

/* Copy `size` bytes (a multiple of 4) of words from src to dst, one word at a time, for a non-
 * overlapping or forward-safe copy. */
static u32 copy_words_forward(const u32 *src, u32 *dst, u32 size) {
    u32 before;
    do {
        *dst++ = *src++;
        before = size;
        size -= WORD_BYTES;
    } while ((s32)before > WORD_BYTES); /* continue while more than one word was left */
    return before;
}

/* Copy words from the end backwards, for when dst is above src and the ranges overlap.
 * Returns the count before the final decrement, as above. */
static u32 copy_words_backward(const u32 *src, u32 *dst, u32 size) {
    u32 before;
    s32 last_word;

    size -= WORD_BYTES;
    last_word = (s32)size / WORD_BYTES; /* signed: an empty size steps back one word */
    src += last_word;
    dst += last_word;
    do {
        *dst-- = *src--;
        before = size;
        size -= WORD_BYTES;
    } while ((s32)before >= WORD_BYTES); /* continue while the old count held a word */
    return before;
}

/* Copy `size` bytes of words from src to dst, backwards if the destination is above the source.
 * Returns the count before the final decrement. */
u32 copy_words_copyWords_80014EC(const u32 *src, u32 *dst, u32 size, bool dst_above_src) {
    if (dst_above_src) {
        return copy_words_backward(src, dst, size);
    }
    return copy_words_forward(src, dst, size);
}

/* copyWords_80014EC(r0 = src, r1 = dst, r2 = size) -> r0..r7 unchanged */
Next copyWords_80014EC(void) {
    u32 before = copy_words_copyWords_80014EC(G(u32, R0), G(u32, R1), R2, (s32)R0 < (s32)R1);
    RETURN_TO_CALLER();
}

/* ── SeedRNG ── */
/* Initial value the primary RNG seed is reset to. */
#define PRIMARY_RNG_INITIAL_SEED 0xA338244Fu

/* Seed the primary RNG with its fixed initial value.
 * Writes only the seed; no registers are returned. */
void seed_primary_rng(void) {
    /* The header declares no global for the primary RNG seed */
    ePrimaryRngSeed = PRIMARY_RNG_INITIAL_SEED;
}

/* SeedRNG: () -> () */
Next SeedRNG(void) {
    seed_primary_rng();
    RETURN_TO_CALLER();
}

/* ── GetRNG ── */
/* GetRNG: advance the primary RNG seed (one step of a xorshift-style LCG).
 * Returns the new seed. Also leaves the old seed doubled, the old top bit,
 * and the carry/overflow flags from the final add of (doubled + top bit) + 1
 * for callers that look at them. */

#define RNG_SCRAMBLE 0x873CA9E5u

RngStep advance_rng_GetRNG(void) {
    RngStep step;
    u32 seed = ePrimaryRngSeed; /* Primary RNG seed (the header has no global for it) */

    step.shifted = seed << 1;
    step.signBit = seed >> 31;
    step.sum = step.shifted + step.signBit;

    /* Add 1 and scramble; the stored seed is the result. */
    step.result = (step.sum + 1u) ^ RNG_SCRAMBLE;
    ePrimaryRngSeed = step.result; /* Primary RNG seed */
    return step;
}

/* GetRNG(): () -> new seed in R0 */
Next GetRNG(void) {
    RngStep step = advance_rng_GetRNG();
    R0 = step.result;
    R2 = step.shifted;
    R3 = step.signBit;
    RETURN_TO_CALLER();
}

/* ── GetPositiveSignedRNG ── */
/* GetPositiveSignedRNG: 08001532-0800154C THUMB, bn6f asm00_0.s:2891
 *
 * Advances the primary RNG seed: rotate left by one, add one, XOR with a
 * fixed constant, store back. Returns the new seed with its top bit cleared.
 *
 * The original's last flag-setting ADDS (add r0, #1) overflows only when its
 * operand is 0x7FFFFFFF, and the following LSL/LSR pair leaves C clear. The
 * adapter reproduces that with SET_FLAGS_ADD(sum, overflow_probe), where the
 * probe is 1 only when sum == 0x7FFFFFFF, so the carry stays clear and the
 * overflow flag matches.
 *
 *   inputs:  lr
 *   outputs: c v r0 r2 r3 r7
 *   clobbers (unused by callers): nz r1
 *   preserved: r7 */

#define RNG_XOR_CONSTANT    0x873CA9E5u
#define RNG_SIGN_CLEAR_MASK 0x7FFFFFFFu /* keeps everything but the top bit */
#define RNG_SIGNED_MAX      0x7FFFFFFFu /* largest positive s32: +1 overflows */

PositiveRngResult step_positive_rng(void) {
    PositiveRngResult out;
    u32 seed = ePrimaryRngSeed;

    /* Rotate left by one: the old top bit lands in bit 0. */
    out.seed_shl1 = seed << 1;
    out.seed_sign = seed >> 31;
    u32 sum = out.seed_shl1 + out.seed_sign;

    /* Advance the seed and store it. */
    u32 next_seed = (sum + 1) ^ RNG_XOR_CONSTANT;
    /* Primary RNG seed */
    ePrimaryRngSeed = next_seed;

    /* Return the seed with its top bit cleared. */
    out.value = next_seed & RNG_SIGN_CLEAR_MASK;

    /* Flag operands: carry always clear, overflow only when sum == INT_MAX. */
    out.flag_lhs = sum;
    out.flag_rhs = (sum == RNG_SIGNED_MAX) ? 1u : 0u;
    return out;
}

/* GetPositiveSignedRNG(lr) -> r0, r2, r3, flags c/v */
Next GetPositiveSignedRNG(void) {
    PositiveRngResult res = step_positive_rng();
    R0 = res.value;
    R2 = res.seed_shl1;
    R3 = res.seed_sign;
    SET_FLAGS_ADD(res.flag_lhs, res.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── GetRNGSecondary ── */
/* Constant XORed into the secondary RNG seed on every step (the original's rng_80015A0). */
#define RNG_SECONDARY_XOR 0x873CA9E5u

/* Results of one RNG step: the new seed, the XOR constant, and the
 * old seed's top bit. */

/* Advance the secondary RNG seed: shift left by one, add the old top bit back
 * in as the low bit, add one, then XOR with the constant. Stores the new seed. */
RngStepResult advance_secondary_rng_GetRNGSecondary(void) {
    u32 old_seed = eSecondaryRngSeed;
    u32 old_sign_bit = old_seed >> 31;
    u32 shifted = old_seed << 1;
    u32 new_seed = ((shifted + old_sign_bit) + 1) ^ RNG_SECONDARY_XOR;

    eSecondaryRngSeed = new_seed;

    RngStepResult result;
    result.new_seed = new_seed;
    result.xor_constant = RNG_SECONDARY_XOR;
    result.old_sign_bit = old_sign_bit;
    return result;
}

Next GetRNGSecondary(void) {
    RngStepResult result = advance_secondary_rng_GetRNGSecondary();
    R0 = result.new_seed;
    R3 = result.old_sign_bit;
    RETURN_TO_CALLER();
}

/* ── GetPositiveSignedRNGSecondary ── */
/* Advance the secondary RNG: rotate the seed left by one bit, add one, then XOR
 * with the feedback constant. The new seed is stored back. The value returned is
 * the new seed with bit 31 cleared, so it is never negative. */
#define SECONDARY_RNG_FEEDBACK      0x873CA9E5u
#define SECONDARY_RNG_POSITIVE_MASK 0x7FFFFFFFu

u32 advance_secondary_rng(void) {
    u32 seed = eSecondaryRngSeed;             /* Secondary RNG seed */
    u32 rotated = (seed << 1) + (seed >> 31); /* rotate left by 1 */
    u32 next_seed = (rotated + 1) ^ SECONDARY_RNG_FEEDBACK;
    eSecondaryRngSeed = next_seed;                  /* Secondary RNG seed */
    return next_seed & SECONDARY_RNG_POSITIVE_MASK; /* clear the sign bit */
}

/* GetPositiveSignedRNGSecondary(): r0 = positive random value.
 * r7 is saved and restored by the original, so it is not touched here. */
Next GetPositiveSignedRNGSecondary(void) {
    R0 = advance_secondary_rng();
    RETURN_TO_CALLER();
}

/* ── dead_rng_800157C ── */
/* Value xored into the seed at the end of each RNG step. */
#define RNG_XOR_KEY 0x873CA9E5

/* Advance the RNG seed word at dword_20018E8 by one step:
 * rotate left by one, add 1, then xor with the RNG key. */
static void advance_rng_seed(void) {
    u32 seed = dword_20018E8;
    u32 shifted = (seed << 1) + (seed >> 31); /* rotate left by one */
    dword_20018E8 = (shifted + 1) ^ RNG_XOR_KEY;
}

/* dead_rng_800157C: 0800157C-080015B4 THUMB.
 * No inputs beyond lr, no outputs; r0-r3 are clobbered and r7 is preserved. */
Next dead_rng_800157C(void) {
    advance_rng_seed();
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntryThunk_802FE28 ── */
/* sprite_queueOamEntryThunk_802FE28 (0802FE28): forwards every argument and the
 * return address to sprite_queueOamEntry. The original pushes r4/lr, calls the
 * target through a literal-pool pointer (sprite_queueOamEntry+1, Thumb bit set),
 * then pops and returns. The callee's results and flags pass straight through. */

/* Queue one hardware sprite: the two attribute words, the layer list it belongs to and its place in that list. */
/* register form: the routine runs from IWRAM and is reached through its code address */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order) {
    R0 = attr01;
    R1 = attr2;
    R2 = layer;
    R3 = order;
    GUEST_CALL(sprite_queueOamEntry);
}

/* sprite_queueOamEntryThunk_802FE28(r0 = attributes 0 and 1, r1 = attribute 2, r2 = layer, r3 = place in the layer) */
Next sprite_queueOamEntryThunk_802FE28(void) {
    queue_sprite_oam_entry(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntriesThunk ── */
/*
 * sprite_queueOamEntriesThunk: Pass-through veneer that long-calls sprite_queueOamEntries with all arguments
 * untouched.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802FE38-0802FE48
 * THUMB, bn6f asm03_0.s:22193). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_queueOamEntriesThunk_typed) */
static Next L_sprite_queueOamEntriesThunk(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, lr = LR;
    /* 0802FE38: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0802FE3A: ldr r4, off_802FE44 // =sprite_queueOamEntries+1 */
    r4 = (A_sprite_queueOamEntries + 1);
    /* 0802FE3C: mov lr, pc */
    lr = 0x802FE40;
    /* 0802FE3E: bx r4 */
    {
        R4 = r4;
        LR = (u32)0x802FE40;
        CALL_LEAF(sprite_queueOamEntries, 0x802FE40);
        lr = LR;
        RET_ASSERT(0x802FE40);
    }
    /* 0802FE40: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sprite_queueOamEntriesThunk_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_sprite_queueOamEntriesThunk);
    LR = return_address;
}

/*
 * sprite_queueOamEntriesThunk(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sprite_queueOamEntriesThunk(void) {
    sprite_queueOamEntriesThunk_typed(R0, R1);
    return DONE;
}

/* ── battle_allocateActorIndex_802FE48 ── */
/* Actor-slot bitmap: bit 31 is slot 0, bit 16 is slot 15.
 * A slot is free when its bit is clear. Claim the first free slot, set its bit,
 * and store the bitmap back. If all slots are taken, nothing is written. */
enum { ACTOR_SLOT_COUNT = 16, ACTOR_SLOT_NONE = 0xFF, ACTOR_FIRST_SLOT_BIT = 0x80000000u };

ActorIndexResult allocate_actor_index(void) {
    ActorIndexResult out;
    u32 bitmap = dword_2009A2C;
    u32 bit = ACTOR_FIRST_SLOT_BIT;
    u32 slot = 0;

    while (slot < ACTOR_SLOT_COUNT) {
        if ((bitmap & bit) == 0) {
            bitmap |= bit;
            dword_2009A2C = bitmap; /* Actor-slot bitmap */
            out.slot = slot;
            out.bitmap = bitmap;
            out.bit = bit;
            return out;
        }
        bit >>= 1;
        slot++;
    }

    /* All slots are in use. */
    out.slot = ACTOR_SLOT_NONE;
    out.bitmap = bitmap;
    out.bit = bit;
    return out;
}

/* battle_allocateActorIndex_802FE48() -> r0 = slot, r1 = bitmap, r2 = bit, r3 = bitmap address */
Next battle_allocateActorIndex_802FE48(void) {
    ActorIndexResult res = allocate_actor_index();
    R0 = res.slot;
    R1 = res.bitmap;
    R2 = res.bit;
    R3 = A_dword_2009A2C;
    RETURN_TO_CALLER();
}

/* ── flags_clearFlagWordBit_802FE6A ── */
#define FLAG_WORD_BITS    32          /* width of the flag word */
#define FLAG_WORD_TOP_BIT 0x80000000u /* the bit that index 0 selects */

/* Clear one bit of the 32-bit flag word at dword_2009A2C.
 * Bits are numbered from the top: index 0 is 0x80000000, index 31 is 1.
 * Only the low byte of the index counts; 32 or more leaves the word as it was. */
ClearFlagBitResult clear_flag_word_bit(u32 bit_index) {
    ClearFlagBitResult result;
    u32 shift = bit_index & 0xFF;

    result.mask = 0;
    if (shift < FLAG_WORD_BITS) {
        result.mask = FLAG_WORD_TOP_BIT >> shift;
    }

    /* only a shift of exactly the word width moves the set top bit into carry */
    result.carry = (shift == FLAG_WORD_BITS);

    result.flags = dword_2009A2C & ~result.mask;
    dword_2009A2C = result.flags;
    return result;
}

/* flags_clearFlagWordBit_802FE6A(r0 = bit index) -> r1 = flag word, r2 = mask,
 * r3 = address of the flag word, NZ from the flag word, C from the mask shift */
Next flags_clearFlagWordBit_802FE6A(void) {
    ClearFlagBitResult r = clear_flag_word_bit(R0);
    R1 = r.flags;
    R2 = r.mask;
    R3 = A_dword_2009A2C;
    SET_FLAGS_NZ(r.flags);
    cpu.c = r.carry;
    RETURN_TO_CALLER();
}

/* ── sprite_setAffineTransform_802FE7A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_aiDivMod_quotient(u32 divisor);
/* generated wrapper: battle_aiDivMod_802FF10 calls its typed function battle_aiDivMod_quotient directly (C values, no guest registers) */
static inline u32 call_battle_aiDivMod_802FF10(u32 divisor) {
    return battle_aiDivMod_quotient(divisor);
}

enum {
    SECOND_MATRIX_OFFSET = 16 /* entries between the two matrices built by one call */
};

/* Entry `index` gets the matrix rotated by `tag`, and entry
 * `index + SECOND_MATRIX_OFFSET` gets the unrotated one (table sample 0).
 *
 * The same `tag` picks the sample for both scales and both divisions. */

/* Signed table sample, optionally negated, times scale.
 * Returns the low 32 bits of the product. */
static u32 scaled_sample(s32 sample, u32 scale, bool negate) {
    if (negate) {
        sample = -sample;
    }
    return sample * scale;
}

AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y) {
    u32 scale_x = raw_x >> 2;
    u32 scale_y = raw_y >> 2;
    u32 table_index = tag << 1;
    S200A6F0 *entries = &word_200A6F0;
    S200A6F0 *entry_a = &entries[index];
    S200A6F0 *entry_b = &entries[index + SECOND_MATRIX_OFFSET];
    u32 last_product;
    AffineSetup out;

    entry_b->RotationAngle = 0;
    entry_a->RotationAngle = tag;

    /* First pair: rotation values scaled by scale_x. */
    u32 quotient_x = call_battle_aiDivMod_802FF10(scale_x);
    entry_a->ScreenScaleX = quotient_x;
    entry_b->MatrixPA = scaled_sample(math_cosTable[0], scale_x, false) >> 4;
    entry_a->MatrixPA = scaled_sample(math_cosTable[tag], scale_x, false) >> 4;
    entry_b->MatrixPB = scaled_sample((s16)math_sinTable[0], scale_x, false) >> 4;
    entry_a->MatrixPB = scaled_sample((s16)math_sinTable[tag], scale_x, false) >> 4;

    /* Second pair: scale_y, with the negated sine. */
    u32 quotient_y = call_battle_aiDivMod_802FF10(scale_y);
    entry_a->ScreenScaleY = quotient_y;
    entry_b->MatrixPD = scaled_sample(math_cosTable[0], scale_y, false) >> 4;
    entry_a->MatrixPD = scaled_sample(math_cosTable[tag], scale_y, false) >> 4;
    entry_b->MatrixPC = scaled_sample((s16)math_sinTable[0], scale_y, true) >> 4;

    last_product = scaled_sample((s16)math_sinTable[tag], scale_y, true);
    entry_a->MatrixPC = last_product >> 4;

    out.entry = (uintptr_t)entry_a;
    out.table_index = table_index;
    out.scale_y = scale_y;
    out.result = last_product >> 4;
    out.carry = ((last_product >> 3) & 1) != 0;
    return out;
}

/* sprite_setAffineTransform_802FE7A(r0 = tag, r1 = x, r2 = y, r3 = index) */
Next sprite_setAffineTransform_802FE7A(void) {
    AffineSetup s = set_affine_entries(R0, R1, R3, R2);
    R0 = s.entry;
    R1 = A_math_sinTable;
    R2 = s.table_index;
    R3 = s.scale_y;
    RETURN_TO_CALLER();
}

/* ── battle_aiDivMod_802FF10 ── */
/* battle_aiDivMod_802FF10: 0802FF10-0802FF2C THUMB, bn6f asm03_0.s:21923
 * Division by repeated subtraction of the divisor from a fixed dividend of 0x100.
 * Returns the quotient; returns 0 when the divisor is 0. Compares are signed, as in the original.
 *
 * Adapter: the divisor arrives in the third argument register and the quotient returns there.
 * The other registers are left unchanged (the original pops them).
 */

/* Fixed dividend the AI divides by the divisor. */
enum { AI_DIVMOD_DIVIDEND = 0x100 };

u32 battle_aiDivMod_quotient(u32 divisor) {
    u32 remainder = AI_DIVMOD_DIVIDEND;
    u32 quotient = 0;

    if (divisor == 0) {
        return quotient;
    }

    /* Subtract the divisor while the remainder is not signed-less-than it. */
    while (!((s32)remainder < (s32)divisor)) {
        remainder -= divisor;
        quotient++;
    }
    return quotient;
}

/* battle_aiDivMod_802FF10(divisor) -> quotient */
Next battle_aiDivMod_802FF10(void) {
    R3 = battle_aiDivMod_quotient(R3);
    RETURN_TO_CALLER();
}

/* ── cleareMemory_802FF2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* Size of the scratch work buffer that gets cleared, as ZeroFillByEightWords takes it. */
enum { WORK_BUFFER_SIZE = 0x180 };

/* Clear the global state word, then zero-fill the work buffer.
 * Results: none. The two scratch outputs are left as the zero-fill leaves them. */
void clear_work_buffers(void) {
    dword_2009A2C = 0; /* Global state word has no typed variable in the header */
    call_ZeroFillByEightWords(A_word_200A6F0, WORK_BUFFER_SIZE);
}

/* cleareMemory_802FF2C() -> two scratch outputs (from the zero-fill call) */
Next cleareMemory_802FF2C(void) {
    clear_work_buffers();
    RETURN_TO_CALLER();
}
