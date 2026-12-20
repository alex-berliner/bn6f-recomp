/*
 * asm03_0_802F2C8.c: readable functions of bn6f asm03_0.s, from 0x0802F2C8, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── resetPaletteScratch_802F2C8 ── */
/* register form: calls ByteFill outside this file, which has no typed C interface yet */
static void byte_fill(u32 mem, u32 byteCount, u32 fillValue) {
    R0 = mem;
    R1 = byteCount;
    R2 = fillValue;
    GUEST_CALL(ByteFill);
}

/* Fill the palette scratch buffer at byte_2006530 with 0x80 (blank) and clear dword_2001140. */
static void reset_palette_scratch(u32 paletteBuf, u32 dwordSlot) {
    byte_fill(paletteBuf, 0x80, 0x80);
    ST32(dwordSlot, 0);
}

/* resetPaletteScratch_802F2C8() -> c/v left by ByteFill */
Next resetPaletteScratch_802F2C8(void) {
    reset_palette_scratch(A_byte_2006530, A_dword_2001140);
    RETURN_TO_CALLER();
}

/* ── startScreen_init_802F530 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears the start screen's state block and resets the toolkit's main jump-table
 * index to 0, which makes the game run startscreen_render_802F544 next.
 * The wrapper call leaves r2/r3/c/v as ZeroFillByWord set them. */
static void startScreen_clear_and_reset_index(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    /* eStartScreen is 0x20 bytes, zero-filled by words */
    call_ZeroFillByWord(A_eStartScreen, ZERO_FILL_SMALL_BUFFER);

    /* Write 0 to the main jump-table index byte, selecting the render step */
    u32 index_ptr = toolkit->MainJumptableIndexPtr;
    ST8(index_ptr, 0);
}

/* startScreen_init_802F530(r10 = toolkit) -> nz = Z (result 0) */
Next startScreen_init_802F530(void) {
    startScreen_clear_and_reset_index(R10);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamEntryThunk_802FE28 ── */
/* sprite_queueOamEntryThunk_802FE28 (0802FE28): forwards every argument and the
 * return address to sprite_queueOamEntry. The original pushes r4/lr, calls the
 * target through a literal-pool pointer (sprite_queueOamEntry+1, Thumb bit set),
 * then pops and returns. The callee's results and flags pass straight through. */

/* Calls sprite_queueOamEntry with the caller's registers untouched. */
void forward_to_sprite_queueOamEntry(void) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(A_sprite_queueOamEntry + 1);
}

/* sprite_queueOamEntryThunk_802FE28: forwards to sprite_queueOamEntry, then returns. */
Next sprite_queueOamEntryThunk_802FE28(void) {
    forward_to_sprite_queueOamEntry();
    RETURN_TO_CALLER();
}

/* ── battle_allocateActorIndex_802FE48 ── */
/* Actor-slot bitmap: bit 31 is slot 0, bit 16 is slot 15.
 * A slot is free when its bit is clear. Claim the first free slot, set its bit,
 * and store the bitmap back. If all slots are taken, nothing is written. */
enum {
    ACTOR_SLOT_COUNT = 16,
    ACTOR_SLOT_NONE = 0xFF,
    ACTOR_FIRST_SLOT_BIT = 0x80000000u
};

typedef struct {
    u32 slot;     /* claimed slot index, or ACTOR_SLOT_NONE if none was free */
    u32 bitmap;   /* bitmap after the claim (unchanged if none was free) */
    u32 bit;      /* bit mask of the last slot tested */
} ActorIndexResult;

static ActorIndexResult allocate_actor_index(void) {
    ActorIndexResult out;
    u32 bitmap = dword_2009A2C;
    u32 bit = ACTOR_FIRST_SLOT_BIT;
    u32 slot = 0;

    while (slot < ACTOR_SLOT_COUNT) {
        if ((bitmap & bit) == 0) {
            bitmap |= bit;
            dword_2009A2C = bitmap;   /* Actor-slot bitmap */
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
/* flags_clearFlagWordBit_802FE6A(r0 = bit index): clear one bit of the 32-bit flag word at
 * dword_2009A2C.  Bits are numbered from the top, so index 0 corresponds to
 * 0x80000000 and index 31 to 0x00000001; an index of 32 or more leaves the
 * word untouched (the mask shifts out completely).
 * Leaves r1 = updated flag word, r2 = mask of the cleared bit,
 * r3 = &dword_2009A2C, NZ from the updated word, and C as left by the
 * register-controlled LSR (C = 1 only for a shift count of exactly 32). */
Next flags_clearFlagWordBit_802FE6A(void) {
    u32 shift = R0 & 0xFF;
    u32 mask = (shift < 32) ? (0x80000000u >> shift) : 0;

    R3 = A_dword_2009A2C;
    R1 = LD32(R3) & ~mask;
    R2 = mask;
    ST32(R3, R1);

    /* C comes from the `lsr r2, r0` barrel shift: for a count of exactly 32
     * the shifted-out bit 31 of 0x80000000 is set, otherwise C = 0 (a count
     * of 0 leaves C alone, but bit 31 of 0x80000000 shifted by 0 is the
     * `lsl r2, r2, #0x18` carry, also 0). V stays as the caller had it. */
    cpu.c = (shift == 32);   /* register form: C without touching V; no flag macro sets only C */

    /* NZ come from the `bic` that produced the stored word */
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── sprite_setAffineTransform_802FE7A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_aiDivMod_quotient(u32 divisor);
/* generated wrapper: battle_aiDivMod_802FF10 calls its typed function battle_aiDivMod_quotient directly (C values, no guest registers) */
static inline u32 call_battle_aiDivMod_802FF10(u32 divisor) {
    return battle_aiDivMod_quotient(divisor);
}

/* Table entries are 12 bytes. Entry `index` gets the cos/sin values for the
 * first scale and entry `index + 16` gets the second set.
 * Byte layout: +0 pa, +2 pb, +4 pc, +6 pd (s16), +8 tag, +9 and +10 (u8).
 *
 * The sample index is tag << 1 (a byte offset into the 256-entry tables).
 * battle_aiDivMod_802FF10 leaves r2 unchanged, so the index is the same for
 * both lookups and both calls; only r3 (the stored byte) is read from it. */

/* Table sample (signed 16-bit at table + offset), optionally negated, times scale.
 * Returns the 32-bit product exactly as MUL leaves it. */
static u32 scaled_sample(u32 table, u32 offset, u32 scale, bool negate) {
    s32 sample = LDS16(table + offset);
    if (negate)
        sample = -sample;
    return sample * scale;
}

typedef struct {
    u32 entry;        /* address of entry `index` (-> r0) */
    u32 table_index;  /* tag << 1 (-> r2) */
    u32 scale_y;      /* second scale, raw_y >> 2 (-> r3) */
    u32 result;       /* final product >> 4 (sets N and Z) */
    bool carry;       /* C of that LSR #4: bit 3 of the final product */
} AffineSetup;

static AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y) {
    u32 scale_x = raw_x >> 2;
    u32 scale_y = raw_y >> 2;
    u32 table_index = tag << 1;
    u32 entry_a = A_word_200A6F0 + 12u * index;
    u32 entry_b = A_word_200A6F0 + 12u * (index + 0x10u);
    u32 last;
    AffineSetup out;

    ST8(entry_b + 8, 0);
    ST8(entry_a + 8, tag);

    /* First pair: rotation values scaled by scale_x. */
    u32 dx = call_battle_aiDivMod_802FF10(scale_x);
    ST8(entry_a + 9, dx);
    ST16(entry_b + 0, scaled_sample(A_math_cosTable, 0, scale_x, false) >> 4);
    ST16(entry_a + 0, scaled_sample(A_math_cosTable, table_index, scale_x, false) >> 4);
    ST16(entry_b + 2, scaled_sample(A_math_sinTable, 0, scale_x, false) >> 4);
    ST16(entry_a + 2, scaled_sample(A_math_sinTable, table_index, scale_x, false) >> 4);

    /* Second pair: scale_y, with the negated sine. */
    u32 dy = call_battle_aiDivMod_802FF10(scale_y);
    ST8(entry_a + 10, dy);
    ST16(entry_b + 6, scaled_sample(A_math_cosTable, 0, scale_y, false) >> 4);
    ST16(entry_a + 6, scaled_sample(A_math_cosTable, table_index, scale_y, false) >> 4);
    ST16(entry_b + 4, scaled_sample(A_math_sinTable, 0, scale_y, true) >> 4);

    last = scaled_sample(A_math_sinTable, table_index, scale_y, true);
    ST16(entry_a + 4, last >> 4);

    out.entry = entry_a;
    out.table_index = table_index;
    out.scale_y = scale_y;
    out.result = last >> 4;
    out.carry = ((last >> 3) & 1) != 0;
    return out;
}

/* sprite_setAffineTransform_802FE7A(r0 = tag, r1 = x, r2 = y, r3 = index) */
Next sprite_setAffineTransform_802FE7A(void) {
    AffineSetup s = set_affine_entries(R0, R1, R3, R2);
    R0 = s.entry;
    R1 = A_math_sinTable;
    R2 = s.table_index;
    R3 = s.scale_y;
    /* The original ends on LSRS #4: N and Z come from the result, C is bit 3 of
     * the product, V is 0 (the last flag-setting NEG cannot overflow).
     * ADDS of (-carry) and (result + carry) gives the same N, Z, C and V = 0. */
    SET_FLAGS_ADD(0u - (u32)s.carry, s.result + (u32)s.carry);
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

    if (divisor == 0)
        return quotient;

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
typedef struct { u32 end_address, fill_scratch_a, fill_scratch_b; bool v; } call_ZeroFillByEightWords_result;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result call_ZeroFillByEightWords(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result){ R1, R2, R3, OVERFLOW_FLAG() };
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

/* ── camera_init_802FF4C ── */
/* Saved high registers that the original pushes on entry and pops back before
 * returning, so the caller sees them unchanged. */
typedef struct {
    u32 r5, r6, r7, r8, r9, r12;
} CameraSavedRegisters;

/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word_camera_init_802FF4C(u32 mem, u32 num_bytes) {
    R0 = mem;
    R1 = num_bytes;
    GUEST_CALL(ZeroFillByWord);
}

/* register form: camera_doShakeEffect_80301e8 reads the camera pointer from r5 and
 * pass-through values from r6/r7; it has no typed C interface yet */
static void camera_do_shake_effect(u32 camera, u32 saved_r9, u32 saved_r12) {
    R5 = camera;
    R6 = saved_r9;
    R7 = saved_r12;
    GUEST_CALL(camera_doShakeEffect_80301e8);
}

/* register form: calls camera_dispatchUpdate_8030054 outside this file, which has no typed C interface yet */
static void camera_dispatch_update(void) {
    GUEST_CALL(camera_dispatchUpdate_8030054);
}

/* register form: calls camera_callModeHandler outside this file, which has no typed C interface yet */
static void run_camera_post_update(void) {
    GUEST_CALL(camera_callModeHandler);
}

/* register form: calls camera_SavePosition_803011A outside this file, which has no typed C interface yet */
static void camera_save_position(void) {
    GUEST_CALL(camera_SavePosition_803011A);
}

/* Reset the camera for a newly entered map: zero its state (keeping the mode
 * byte and one live field), derive its movement limits from the map size,
 * move it to the player, pick the shake setting for the map group, and run
 * the camera update chain. Returns the saved high registers unchanged, since
 * the original pops them back before returning. */
static CameraSavedRegisters camera_init(u32 x, u32 y, u32 z, u32 map_group, u32 map_number,
                                        u32 toolkit_addr, CameraSavedRegisters saved)
{
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    Camera *camera = toolkit->CameraPtr;

    /* Clear the camera block, preserving Unk_03 and Unk_14 across the fill. */
    u32 mode = camera->ShakeEffectIndex;
    u32 unk14 = camera->PositionSrcPtr;
    zero_fill_by_word_camera_init_802FF4C((uintptr_t)camera, 0x4C);
    camera->ShakeEffectIndex = mode;
    camera->PositionSrcPtr = unk14;

    /* Movement limits from the map dimensions, in 1/4-tile fixed point (<< 18):
     * Unk_1c/Unk_20 hold the maxima, Unk_18/Unk_24 the negated minima. */
    u32 x_limit = (eMapTilesState200be70.MapWidth - 0x1E) << 18;
    camera->MaxScrollX = x_limit;
    camera->MinX16_16 = 0 - x_limit;
    u32 y_limit = (eMapTilesState200be70.MapHeight - 0x14) << 18;
    camera->CameraMinZ = y_limit;
    camera->MinY = 0 - y_limit;

    /* Place the camera at the player's position and clear the scroll state. */
    camera->X = x;
    camera->Y = y;
    camera->Z = z;
    camera->ScrollX = 0;
    camera->CameraYInt = 0;

    /* Shake strength for this map: fixed values for groups >= 0xD0, otherwise
     * a per-group table of byte arrays indexed by the map number. */
    u32 shake;
    if ((s32)map_group >= 0xF0) {
        shake = 8;
    } else if ((s32)map_group >= 0xE0) {
        shake = 0xC;
    } else if ((s32)map_group >= 0xD0) {
        shake = 0x10;
    } else {
        u32 table;
        u32 index;
        if ((s32)map_group >= 0x80) {
            table = A_off_803378C;
            index = map_group - 0x80;
        } else {
            table = A_off_8033770;
            index = map_group;
        }
        shake = LD32(LD32(table + index * 4) + map_number);
    }
    camera->Mode = shake;

    camera_do_shake_effect((uintptr_t)camera, saved.r9, saved.r12);
    camera_dispatch_update();
    run_camera_post_update();
    camera_save_position();
    return saved;
}

/* camera_init_802FF4C(r0 = player_x, r1 = player_y, r2 = player_z,
 *                     r3 = map_group, r4 = map_number, r10 = toolkit) -> ()
 * Leaves c/v and r1/r3/r4 as camera_SavePosition_803011A left them, and
 * restores r5-r9/r12 exactly as the original's epilogue does. */
Next camera_init_802FF4C(void) {
    CameraSavedRegisters saved = camera_init(R0, R1, R2, R3, R4, R10,
        (CameraSavedRegisters){ R5, R6, R7, R8, R9, R12 });
    R5 = saved.r5; R6 = saved.r6; R7 = saved.r7;
    R8 = saved.r8; R9 = saved.r9; R12 = saved.r12;
    RETURN_TO_CALLER();
}

/* ── camera_802FFF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 work_a, work_b, work_c, work_d, work_e; bool z, n, c, v; } call_camera_doShakeEffect_80301e8_result;
/* register form: generated wrapper: camera_doShakeEffect_80301e8 has no typed C interface yet */
static inline call_camera_doShakeEffect_80301e8_result call_camera_doShakeEffect_80301e8(u32 r5) {
    R5 = r5;
    GUEST_CALL(camera_doShakeEffect_80301e8);
    return (call_camera_doShakeEffect_80301e8_result){ R2, R3, R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 work_a, work_b, work_c, camera, work_d, work_e, work_f, work_g, work_h, work_i, work_j; bool z, n, c, v; } call_camera_dispatchUpdate_8030054_result;
/* register form: generated wrapper: camera_dispatchUpdate_8030054 has no typed C interface yet */
static inline call_camera_dispatchUpdate_8030054_result call_camera_dispatchUpdate_8030054(u32 r5) {
    R5 = r5;
    GUEST_CALL(camera_dispatchUpdate_8030054);
    return (call_camera_dispatchUpdate_8030054_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 camera_save_position_camera_SavePosition_803011A(u32 camera);
/* generated wrapper: camera_SavePosition_803011A calls its typed function camera_save_position_camera_SavePosition_803011A directly (C values, no guest registers) */
static inline void call_camera_SavePosition_803011A(u32 camera) {
    camera_save_position_camera_SavePosition_803011A(camera);
}

/* camera_802FFF4: 0802FFF4-08030054 THUMB, bn6f asm03_0.s:22086
 * Runs the camera's shake-effect handler, the shake update, the dispatch update,
 * the mode handler, and then saves the position. Keeps r4-r9 and r12 as they were on entry.
 * Leaves r10 and r11 as the dispatch update left them. */

typedef struct {
    u32 r4, r5, r6, r7, r8, r9, r12;
} camera_saved_regs_t;

/* register form: the handler is called through a code address (`mov lr, pc; bx r0`)
 * with r0 = handler, r1 = table offset and r5 = camera. The handler may change r5,
 * so the camera pointer it leaves in r5 is returned. */
static u32 call_camera_handler(u32 camera, u32 handler, u32 offset) {
    R5 = camera;
    R0 = handler;
    R1 = offset;
    GUEST_CALL_ADDR(handler);
    return R5;
}

static void camera_update(void) {
    Camera *camera = eToolkit.CameraPtr;

    /* Shake-effect handler, picked by the shake index (word table, index scaled by 4). */
    u32 shake_offset = (u32)camera->ShakeEffectIndex << 2;
    /* Shake-effect handler table */
    u32 camera_addr = call_camera_handler((u32)(uintptr_t)camera, off_8030034[shake_offset / sizeof(*off_8030034)], shake_offset);

    call_camera_doShakeEffect_80301e8(camera_addr);

    /* The dispatch update can move the camera pointer, so use the one it returns. */
    camera_addr = call_camera_dispatchUpdate_8030054(camera_addr).camera;
    camera = (Camera *)(uintptr_t)camera_addr;

    /* Mode handler. The table offset is the raw mode byte, not scaled, as in the original. */
    u32 mode = camera->Mode;
    /* Camera mode handler table */
    camera_addr = call_camera_handler(camera_addr, off_8030040[mode / sizeof(*off_8030040)], mode);

    call_camera_SavePosition_803011A(camera_addr);
}

/* Entry point: the callee calls above clobber r4-r9 and r12, so the values from entry
 * are kept and written back, as the original's push/pop does. */
Next camera_802FFF4(void) {
    camera_saved_regs_t saved = {R4, R5, R6, R7, R8, R9, R12};
    camera_update();
    R4 = saved.r4, R5 = saved.r5, R6 = saved.r6, R7 = saved.r7,
    R8 = saved.r8, R9 = saved.r9, R12 = saved.r12;
    RETURN_TO_CALLER();
}

/* ── camera_dispatchUpdate_8030054 ── */
/* Call the camera update handler selected by the current mode. */
static void call_camera_mode_handler(u32 handler, u32 mode) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = mode;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_camera_update(Camera *camera, const u32 *handlers) {
    /* The camera mode is a byte offset into the handler table. */
    u32 mode = camera->Mode;
    u32 handler = handlers[mode / sizeof(*handlers)];

    call_camera_mode_handler(handler, mode);
}

Next camera_dispatchUpdate_8030054(void) {
    dispatch_camera_update(G(Camera, R5), G(u32, A_off_8030068));
    RETURN_TO_CALLER();
}

/* ── camera_updateDerivedOffsets_803007C ── */
/* Scroll offsets derived from the camera's pending target position, one field
 * per output register, plus the value the final NEG compares against for the flags. */
typedef struct {
    u32 scroll_x;      /* ScrollX, before truncation to 16 bits */
    u32 next_z;        /* nextZ, reloaded from the camera */
    u32 zero;          /* always 0 */
    u32 camera_y;      /* CameraYInt, negated */
    u32 neg_next_y;    /* nextY, negated */
    u32 neg_next_x;    /* nextX, negated */
    u32 y_int;         /* flags come from 0 - y_int */
} CameraOffsets;

/* Recompute the camera's scroll offsets from its next-position targets and
 * store them as 16-bit values in the camera struct. */
static CameraOffsets camera_update_derived_offsets(Camera *camera) {
    CameraOffsets out;

    /* Negate the next X and Y targets. */
    u32 neg_next_x = 0 - camera->nextX_3c;
    u32 neg_next_y = 0 - camera->nextY_40;

    /* ScrollX = -((neg_x + neg_y) >> 16), arithmetic shift. */
    u32 sum = neg_next_x + neg_next_y;
    u32 scroll_x = 0 - (u32)((s32)sum >> 16);
    camera->ScrollX = scroll_x;

    /* CameraYInt = -((half of (neg_y - neg_x) + nextZ) >> 16). */
    u32 half_diff = (u32)((s32)(neg_next_y - neg_next_x) >> 1);
    u32 next_z = camera->nextZ_44;
    u32 y_int = (u32)((s32)(half_diff + next_z) >> 16);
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
    R1 = res.scroll_x, R2 = res.next_z, R4 = res.zero,
    R6 = res.camera_y, R7 = res.neg_next_y, R8 = res.neg_next_x;
    SET_FLAGS_CMP(0, res.y_int);
    RETURN_TO_CALLER();
}

/* ── camera_SavePosition_803011A ── */
/* Copy the camera's current scroll position into its saved slots.
 * Returns the saved Y value, which the original leaves in r1. */
u32 camera_save_position_camera_SavePosition_803011A(u32 camera_addr) {
    Camera *camera = G(Camera, camera_addr);
    u16 scroll_x = camera->ScrollX;
    camera->SavedScrollX = scroll_x;

    u16 camera_y = camera->CameraYInt;
    camera->SavedCameraYInt = camera_y;
    return camera_y;
}

/* camera_SavePosition_803011A(r5 = camera) -> r1 */
Next camera_SavePosition_803011A(void) {
    R1 = camera_save_position_camera_SavePosition_803011A(R5);
    RETURN_TO_CALLER();
}

/* ── nullsub_7 ── */
/* nullsub_7 (0x08030124): a no-op stub. The original is just `mov pc, lr`,
 * so it does nothing and returns to its caller. */
static void nullsub_7_body(void) {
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
static void camera_load_position_from_source(u32 camera_addr) {
    Camera *camera = G(Camera, camera_addr);
    u32 source = camera->PositionSrcPtr;

    camera->X = LD32(source);
    camera->Y = LD32(source + 4);
    camera->Z = LD32(source + 8);
}

/* camera_LoadPositionFromSource_8030126(r5 = camera) -> no results.
 * r2 and r7 are scratch and are not preserved. */
Next camera_LoadPositionFromSource_8030126(void) {
    camera_load_position_from_source(R5);
    RETURN_TO_CALLER();
}

/* ── camera_applyDeltaToRenderInfoScroll_8030136 ── */
/* Shift the BG scroll by how far the camera moved since the last frame.
 * camera: the camera struct. The battle toolkit is A_eToolkit. */
static void camera_apply_delta_to_render_info_scroll(u32 camera_addr) {
    Camera *camera = G(Camera, camera_addr);
    u32 delta_x = camera->ScrollX - camera->SavedScrollX;
    u32 delta_y = camera->CameraYInt - camera->SavedCameraYInt;

    RenderInfo *render_info = G(RenderInfo, eToolkit.RenderInfoPtr);

    /* Add the camera movement to the current background scroll (16-bit wrap). */
    u16 scroll_x = render_info->BGScrollXOffset + delta_x;
    u16 scroll_y = render_info->BGScrollY + delta_y;

    /* Write the new scroll to the primary and alternate background registers. */
    render_info->BGScrollXOffset = scroll_x;
    render_info->BGScrollY = scroll_y;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BGScrollY2 = scroll_y;
}

/* camera_applyDeltaToRenderInfoScroll_8030136: 08030136-08030158 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: -
 *   clobbers: nz c v r0 r1 r2 r4 r6 r7 */
Next camera_applyDeltaToRenderInfoScroll_8030136(void) {
    camera_apply_delta_to_render_info_scroll(R5);
    RETURN_TO_CALLER();
}

/* ── camera_applyScrollToBgLayers_8030158 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: camera_shouldApplyBgScrollToBothLayerPairs_80269E2 has no typed C interface yet */
static inline u32 call_camera_shouldApplyBgScrollToBothLayerPairs_80269E2(void) {
    GUEST_CALL(camera_shouldApplyBgScrollToBothLayerPairs_80269E2);
    return R0;
}

/* Scroll the BG layers by how far the camera moved since the last frame.
 * The BG1 pair always follows the camera. The BG2/BG3 pair follows only
 * when the camera helper says it should. */
static void camera_applyScrollToBgLayers(Camera *camera) {
    u16 deltaX = camera->ScrollX - camera->SavedScrollX;
    u16 deltaY = camera->CameraYInt - camera->SavedCameraYInt;

    /* BG1 pair always follows the camera. */
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG1ScrollXAlt += deltaX;
    renderInfo->BGScrollY2 += deltaY;

    /* BG2/BG3 pair follows only when the helper returns zero. */
    if (call_camera_shouldApplyBgScrollToBothLayerPairs_80269E2() != 0)
        return;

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

/* ── camera_writeUnk03_14_80301b2 ── */
/* Point the camera at a new shake effect and position source. Returns the
 * camera object so the caller can keep using it. */
static Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr) {
    Camera *camera = eToolkit.CameraPtr;
    camera->ShakeEffectIndex = shakeEffectIndex;
    camera->PositionSrcPtr = positionSrcPtr;
    return camera;
}

/* Adapter: shake effect index, position source pointer and the camera object's
 * address are passed through the registers. */
Next camera_writeUnk03_14_80301b2(void) {
    R2 = (u32)set_camera_shake_and_source((u8)R0, R1);
    RETURN_TO_CALLER();
}

/* ── GetCameraXYZ ── */
/* Read the current camera position (X/Y/Z) from the toolkit's active camera object.
 * The toolkit is the global eToolkit; its CameraPtr is the active camera. */
static void get_camera_xyz(u32 *out_x, u32 *out_y, u32 *out_z) {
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
    Camera *camera = G(Camera, eToolkit.CameraPtr);

    camera->X = camera_x;
    camera->Y = camera_y;
    camera->Z = camera_z;
    return (uintptr_t)camera;
}

/* SetCameraXYZ: x, y, z in; the camera object pointer is returned in the output. */
Next SetCameraXYZ(void) {
    R3 = set_camera_xyz(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── camera_initShakeEffect_80302a8 ── */
/* Start a camera shake: the camera is reached through the toolkit.
 * Stores the shake magnitude and duration into the camera struct.
 * Returns the camera's address. */
static u32 camera_initShakeEffect(u16 magnitude, u16 duration) {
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
typedef struct {
    u32 cameraPtr;      /* camera struct pointer, read from the toolkit */
    u32 previousLimitY; /* Y limit read before any update */
} CameraRaiseResult;

static CameraRaiseResult camera_raiseYWithLimit_core(u32 candidateY, u32 companionValue) {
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
/* register form: the handler expects the camera object in r5, and the call goes through a code address. */
static void invoke_mode_handler(u32 handler, u32 camera) {
    R5 = camera;
    GUEST_CALL_ADDR(handler);
}

/* The camera mode is a byte offset into the handler table. */
static void camera_runModeHandler(Camera *camera, u32 camera_addr,
                                  const u32 *mode_handlers) {
    u8 mode = camera->Mode;
    u32 handler = mode_handlers[mode / sizeof(*mode_handlers)];
    invoke_mode_handler(handler, camera_addr);
}

Next camera_callModeHandler(void) {
    camera_runModeHandler(G(Camera, R5), R5, G(u32, A_off_80302E4));
    RETURN_TO_CALLER();
}

/* ── camera_CopyScrollToRenderLayers_80302F8 ── */
/* Mask for the 8-bit scroll offsets the render layers take. */
#define SCROLL_OFFSET_MASK 0xFF

/* Result of copying scroll: the camera and the scroll mask. */
typedef struct {
    Camera *camera;
    u32 mask;
} ScrollCopyResult;

/* Copy the camera's scroll position into the render info block.
 * Each scroll value is truncated to 8 bits and written to the
 * X and Y scroll registers of the background layers. */
static ScrollCopyResult copy_scroll_to_render_layers(void) {
    ScrollCopyResult result;
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_OFFSET_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_OFFSET_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* X scroll goes to the three horizontal background offsets. */
    render_info->BGScrollXOffset = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BG2ScrollX = scroll_x;

    /* Y scroll goes to the three vertical background offsets. */
    render_info->BGScrollY = scroll_y;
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

typedef struct {
    u32 mask;
    Camera *camera;
} SnapScrollResult;

/* Snap the render-info background scroll to the camera's scroll position,
 * then reset BG2 X and BG3 Y to zero. */
static SnapScrollResult snap_scroll_to_camera(void) {
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Snap the background scroll to the camera, both X copies and both Y copies. */
    render_info->BGScrollXOffset = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BGScrollY = scroll_y;
    render_info->BGScrollY2 = scroll_y;

    /* BG2 X and BG3 Y are reset to zero. */
    render_info->BG2ScrollX = 0;
    render_info->BG3ScrollY = 0;

    return (SnapScrollResult){ SCROLL_MASK, camera };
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
typedef struct {
    Camera *camera;
    u32 mask;
} ScrollClearResult;

/* Copy the low 8 bits of the camera scroll into the render info, then zero the
 * fields that the render info also keeps separately. The write order matches the
 * original, so the later zero writes win where the fields overlap. */
static ScrollClearResult clear_scroll_offsets(void) {
    ScrollClearResult result;
    Camera *camera = eToolkit.CameraPtr;
    u16 scroll_x = camera->ScrollX & SCROLL_LOW_BYTE_MASK;
    u16 scroll_y = camera->CameraYInt & SCROLL_LOW_BYTE_MASK;
    RenderInfo *render_info = eToolkit.RenderInfoPtr;

    /* Mirror the camera's low byte into the horizontal and vertical scroll fields. */
    render_info->BGScrollXOffset = scroll_x;
    render_info->BG1ScrollXAlt = scroll_x;
    render_info->BG2ScrollX = scroll_x;
    render_info->BGScrollY = scroll_y;
    render_info->BGScrollY2 = scroll_y;
    render_info->BG3ScrollY = scroll_y;

    /* Then zero the main offsets; these overwrite some of the values written above. */
    render_info->BGScrollXOffset = 0;
    render_info->BGScrollY = 0;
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

/* ── nullsub_60 ── */
/* Empty stub: does nothing. */
static void do_nothing_nullsub_60(void) {
}

/* nullsub_60() */
Next nullsub_60(void) {
    do_nothing_nullsub_60();
    RETURN_TO_CALLER();
}

/* ── initMapTilesState_803037c ── */
/* Tables used to look up a map's data, split by world:
 *  - descriptor tables: [map_group][map_number] -> MapBGDescriptor
 *  - callback tables:   [map_group][map_number] -> 3 function pointers   */
#define REAL_WORLD_CALLBACK_TABLE realWorldMapCallbackTable /* [*const [[*const Fn; 3]]; REAL_WORLD_NUM_GROUPS] */
#define INTERNET_CALLBACK_TABLE   internetMapCallbackTable /* Nullable<[*const [[*const Fn; 3]]>; INTERNET_NUM_GROUPS] */

/* Per-map callbacks stored in the map tiles state (three function pointers). */
#define MAP_CALLBACK_ENTRY_SIZE 12

/* Set up eMapTilesState200be70 for the given map: resolve the map's BG
 * descriptor (from the real-world or internet table, depending on the map
 * group) and its three per-map callbacks, then record the tilemap's width and
 * height, the palette and tileset pointers, and the address of the buffer the
 * tilemap will be decompressed into. */
void init_map_tiles_state(u32 map_group, u32 map_number) {
    u32 descriptor_table;
    u32 callback_table;

    if (map_group < INTERNET_MAP_GROUP_START) {
        /* Real-world maps: both tables are always present. */
        descriptor_table = A_realWorldMapBgDescriptors_80329A8;
        callback_table = A_realWorldMapCallbackTable;
    } else {
        /* Internet maps use their own table set, indexed from 0. */
        descriptor_table = A_internetMapBgDescriptors_80329C4;
        callback_table = A_internetMapCallbackTable;
        map_group -= INTERNET_MAP_GROUP_START;
    }

    u32 descriptor = LD32(descriptor_table + map_group * 4)
                   + map_number * oMapBGDescriptor_Size;
    eMapTilesState200be70.MapBGDescriptorPtr = descriptor;

    /* The entry holds three consecutive 32-bit callback pointers; copy each
     * one into its matching state field, in order. */
    u32 callbacks = LD32(callback_table + map_group * 4)
                  + map_number * MAP_CALLBACK_ENTRY_SIZE;
    for (u32 i = 0; i < 3; i++) {
        ST32(A_eMapTilesState200be70 + oMapTilesState200be70_UnkCallback_18 + i * 4,
             LD32(callbacks + i * 4));
    }

    u32 tilemap = LD32(descriptor + oMapBGDescriptor_TilemapPtr);
    u32 decomp_buffer = A_eDecompBuffer2013A00;

    eMapTilesState200be70.MapWidth = LD8(tilemap + oMapBGTilemapHeader_Width);
    eMapTilesState200be70.MapHeight = LD8(tilemap + oMapBGTilemapHeader_Height);
    eMapTilesState200be70.PalettePtr = LD32(descriptor + oMapBGDescriptor_PalettePtr);
    eMapTilesState200be70.TilesetPtr = LD32(descriptor + oMapBGDescriptor_TilesetPtr);
    eMapTilesState200be70.UnkCallback0C = decomp_buffer;
}

/* initMapTilesState_803037c(r0 = map_group, r1 = map_number) -> ()
 * r4-r9/r12 are saved and restored by the original, so they end unchanged. */
Next initMapTilesState_803037c(void) {
    init_map_tiles_state(R0, R1);
    RETURN_TO_CALLER();
}

/* ── mapTiles_ResetDimensionsToDefault_80303E8 ── */
/* mapTiles_ResetDimensionsToDefault_80303E8: sets the map width and height
 * in the MapTiles state to the default size of 0x20 tiles. */
#define DEFAULT_MAP_DIMENSION 0x20

void map_tiles_reset_dimensions_to_default(void) {
    eMapTilesState200be70.MapWidth = DEFAULT_MAP_DIMENSION;
    eMapTilesState200be70.MapHeight = DEFAULT_MAP_DIMENSION;
}

/* mapTiles_ResetDimensionsToDefault_80303E8(lr) -> - */
Next mapTiles_ResetDimensionsToDefault_80303E8(void) {
    map_tiles_reset_dimensions_to_default();
    RETURN_TO_CALLER();
}

/* ── t3_setMapTilesSize64 ── */
/* Map tile grid side length in tiles: 64 (64x64 map). */
#define MAP_TILES_SIDE_64 0x40

/* Set the map's tile dimensions to 64x64. */
void set_map_tiles_size_64(void) {
    eMapTilesState200be70.MapWidth = MAP_TILES_SIDE_64;
    eMapTilesState200be70.MapHeight = MAP_TILES_SIDE_64;
}

Next t3_setMapTilesSize64(void) {
    set_map_tiles_size_64();
    RETURN_TO_CALLER();
}

/* ── decompAndCopyMapTiles_8030472 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_CopyByEightWords_result;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result){ R2, R3 };
}

typedef struct { u32 r1, r2, r3; } call_SWI_LZ77UnCompReadNormalWrite8bit_result;
/* register form: generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit has no typed C interface yet */
static inline call_SWI_LZ77UnCompReadNormalWrite8bit_result call_SWI_LZ77UnCompReadNormalWrite8bit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
    return (call_SWI_LZ77UnCompReadNormalWrite8bit_result){ R1, R2, R3 };
}

typedef struct { u32 r2, r3; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R2, R3 };
}

/* Decompresses and installs the current overworld map's graphics:
 *   1. copies the BG palette (0x1A0 bytes past its 4-byte header) to work RAM,
 *   2. LZ77-decompresses both BG tilesets into the scratch buffer and copies
 *      them to their VRAM offsets,
 *   3. copies the BG tilemap header, then decompresses the tile entries
 *      behind it into the same buffer,
 * and finally dispatches the map state's post-load callback. */

#define BG_VRAM_BASE      0x6000000u
#define BG_TILESET_COUNT  2
#define PALETTE_BYTES     (13u << 5)   /* 0x1A0 */

/* register form: the callback is dispatched with `mov lr, pc; bx r0` and takes
 * its arguments from registers plain C cannot reach: the map state pointer in
 * r5, the tileset list base in r6, its end in r7, and the leftovers of the
 * last LZ77 SWI in r1-r3 (the original even passes the callback its own
 * address in r0). Right after it returns, the original pops r4-r7 and
 * r8/r9/r12; restoring guest registers around an opaque call cannot be
 * expressed in typed C, so the helper saves and restores them itself. */
static void run_map_load_callback(u32 callback, u32 state, u32 tileset_base,
                                  u32 tileset_end,
                                  u32 swi_r1, u32 swi_r2, u32 swi_r3)
{
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    R0 = callback;      /* the original branches to r0 holding its own address */
    R1 = swi_r1;
    R2 = swi_r2;
    R3 = swi_r3;
    R5 = state;
    R6 = tileset_base;
    R7 = tileset_end;
    GUEST_CALL_ADDR(callback);

    /* the original's pop {r4-r7} / pop {r1-r3} into r8/r9/r12 */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

void decomp_and_copy_map_tiles(void)
{

    /* BG palette: skip the 4-byte header, copy 0x1A0 bytes to work RAM. */
    u32 palette_src = eMapTilesState200be70.PalettePtr + 4;
    call_CopyByEightWords(palette_src, A_palette_3001960, PALETTE_BYTES);

    /* Two BG tilesets (BG1, BG2): LZ77-decompress each into the scratch
     * buffer, then copy the uncompressed data to its VRAM offset. */
    u32 tileset_base = eMapTilesState200be70.TilesetPtr;
    u32 tileset = tileset_base;
    for (u32 i = 0; i < BG_TILESET_COUNT; i++) {
        u32 comp_src = LD32(tileset + oMapBGTilesetHeader_CompressedDataOffset)
                     + tileset_base;
        call_SWI_LZ77UnCompReadNormalWrite8bit(comp_src, A_eDecompBuffer2013A00);

        u32 vram_dest = LD32(tileset + oMapBGTilesetHeader_VRAMOffset)
                      + BG_VRAM_BASE;
        u32 copy_bytes = LD32(tileset + oMapBGTilesetHeader_WordCount) << 2;
        call_CopyByEightWords(A_eDecompBuffer2013A00, vram_dest, copy_bytes);

        tileset += oMapBGTilesetHeader_Size;
    }

    /* BG tilemap: copy the plain header with CopyWords, then LZ77-decompress
     * the tile entries following it into the buffer behind that header. */
    u32 bg_desc = eMapTilesState200be70.MapBGDescriptorPtr;
    u32 tilemap = LD32(bg_desc + oMapBGDescriptor_TilemapPtr);
    call_CopyWords(tilemap, A_eDecompBuffer2013A00, oMapBGTilemapHeader_Size);
    call_SWI_LZ77UnCompReadNormalWrite8bit_result decomp =
        call_SWI_LZ77UnCompReadNormalWrite8bit(
            tilemap + oMapBGTilemapHeader_Size,
            A_eDecompBuffer2013A00 + oMapBGTilemapHeader_Size);

    /* Hand control to the map's post-load callback. */
    run_map_load_callback(eMapTilesState200be70.UnkCallback_1c,
                          A_eMapTilesState200be70, tileset_base, tileset,
                          decomp.r1, decomp.r2, decomp.r3);
}

Next decompAndCopyMapTiles_8030472(void) {
    decomp_and_copy_map_tiles();
    RETURN_TO_CALLER();
}

/* ── LoadBGAnimData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit_LoadBGAnimData(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c; } call_CopyByEightWords_result_LoadBGAnimData;
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline call_CopyByEightWords_result_LoadBGAnimData call_CopyByEightWords_LoadBGAnimData(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
    return (call_CopyByEightWords_result_LoadBGAnimData){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

/* Final register and flag values of LoadBGAnimData.
 * C and V are given as the operands of an addition that produces them,
 * N and Z as a value that has them. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cv_lhs, cv_rhs;
    u32 nz_value;
} BGAnimLoadResult;

/* Pick addition operands that leave exactly this carry and overflow. */
static void set_carry_overflow(BGAnimLoadResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->cv_lhs = 0x80000000u;
        result->cv_rhs = 0x80000000u;
    } else if (carry) {
        result->cv_lhs = 0xFFFFFFFFu;
        result->cv_rhs = 1;
    } else if (overflow) {
        result->cv_lhs = 0x7FFFFFFFu;
        result->cv_rhs = 1;
    } else {
        result->cv_lhs = 0;
        result->cv_rhs = 0;
    }
}

/* Load one background animation frame: queue its palette, then decompress its
 * tile graphics and tilemap and copy them into place. Both parts are optional.
 * r1, r2 and r3 are passed in because they stay unchanged if there is nothing to load. */
static BGAnimLoadResult load_bg_anim_data(u32 anim, Toolkit *toolkit, u32 r1, u32 r2, u32 r3) {
    BGAnimLoadResult result;
    bool carry = false;
    bool overflow = false;

    u32 palette_src = LD32(anim + oBGAnimData_PaletteSrc);
    result.r0 = palette_src;
    result.r1 = r1;
    result.r2 = r2;
    result.r3 = r3;

    if (palette_src != 0) {
        result.r0 = palette_src + 4;    /* skip the palette header */
        result.r1 = LD32(anim + oBGAnimData_PaletteDest);
        result.r2 = LD32(anim + oBGAnimData_PaletteSize);
        call_QueueEightWordAlignedGFXTransfer_result queued =
            call_QueueEightWordAlignedGFXTransfer(result.r0, result.r1, result.r2);
        result.r3 = queued.r3;
        carry = queued.c;
        overflow = queued.v;
    }

    u32 gfx = LD32(anim + oBGAnimData_GFXSrc);
    if (gfx == 0) {
        set_carry_overflow(&result, carry, overflow);
        result.nz_value = 0;
        return result;
    }

    /* Tile graphics: word 0 gives the size, word 1 the offset of the LZ77 data. */
    call_SWI_LZ77UnCompReadNormalWrite8bit_LoadBGAnimData(gfx + LD32(gfx + 4), A_eDecompressionBuf2034A00);
    u32 gfx_dest = LD32(anim + oBGAnimData_GFXDest);
    u32 gfx_size = LD32(gfx) << 2;
    call_CopyByEightWords_LoadBGAnimData(A_eDecompressionBuf2034A00, gfx_dest, gfx_size);

    /* Tilemap: width and height bytes, with the LZ77 data at offset 0xC. */
    call_SWI_LZ77UnCompReadNormalWrite8bit_LoadBGAnimData(LD32(anim + oBGAnimData_TilemapSrc) + 0xC,
                                           A_eDecompressionBuf2034A00);
    u32 dest_offset = LD32(anim + oBGAnimData_TilemapDestOffset);
    u32 tilemap_base = toolkit->iBGTileIdBlocks_Ptr;
    u32 tilemap_dest = dest_offset + tilemap_base;
    u32 tilemap = LD32(anim + oBGAnimData_TilemapSrc);
    u32 width = LD8(tilemap);
    u32 height = LD8(tilemap + 1);
    call_CopyByEightWords_result_LoadBGAnimData copied =
        call_CopyByEightWords_LoadBGAnimData(A_eDecompressionBuf2034A00, tilemap_dest, (width * height) << 1);

    result.r0 = copied.r0;
    result.r1 = copied.r1;
    result.r2 = copied.r2;
    result.r3 = height;    /* the copy preserves r3, so the height is left there */
    /* V is left over from the addition that formed the tilemap address. */
    overflow = ((~(dest_offset ^ tilemap_base) & (dest_offset ^ tilemap_dest)) >> 31) != 0;
    set_carry_overflow(&result, copied.c, overflow);
    result.nz_value = copied.z ? 0 : (copied.n ? 0x80000000u : 1);
    return result;
}

/* LoadBGAnimData(r0 = BGAnimData pointer, r10 = toolkit) */
Next LoadBGAnimData(void) {
    BGAnimLoadResult result = load_bg_anim_data(R0, G(Toolkit, R10), R1, R2, R3);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_ADD(result.cv_lhs, result.cv_rhs);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── ow_redrawTilemapAtCamera ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_redrawBGTileMapWholeWindow_803086C_result;
/* register form: generated wrapper: redrawBGTileMapWholeWindow_803086C has no typed C interface yet */
static inline call_redrawBGTileMapWholeWindow_803086C_result call_redrawBGTileMapWholeWindow_803086C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(redrawBGTileMapWholeWindow_803086C);
    return (call_redrawBGTileMapWholeWindow_803086C_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Redraw the overworld BG tilemap for the whole window, centered on the camera.
 * The camera's X/Y (signed 16-bit pixels at +4/+6) are converted to tile units. */
static void redraw_tilemap_at_camera(u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    Camera *camera = toolkit->CameraPtr;
    s32 camera_x = (s16)camera->ScrollX;
    s32 camera_y = (s16)camera->CameraYInt;

    call_redrawBGTileMapWholeWindow_803086C(camera_x >> 3,
                                            camera_y >> 3,
                                            A_eMapTilesState200be70);
}

/* register form: the original pushes r4-r7, r8, r9 and r12 and pops them after the
 * call, but the callee (and the wrapper, which loads r5) changes them. Restoring
 * them here keeps them as on entry. r1/r2/r3/c/v stay as the callee left them. */
void redraw_tilemap_at_camera_preserving(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;
    u32 saved_r12 = R12;

    redraw_tilemap_at_camera(R10);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
}

/* ow_redrawTilemapAtCamera(r10 = toolkit pointer) */
Next ow_redrawTilemapAtCamera(void) {
    redraw_tilemap_at_camera_preserving();
    RETURN_TO_CALLER();
}

/* ── EnterMap_RunMapGroupAsmFunction_8030A00 ── */
/* Calls a map-group handler through its code address, as the original does with
 * `mov lr, pc; bx r0`. r0 = handler address, r1 = jump table base. */
static void call_map_group_handler(u32 handler, u32 table_base) {
    /* register form: the handler's inputs are r0 (its address) and r1 (the table base) */
    R0 = handler;
    R1 = table_base;
    GUEST_CALL_ADDR(handler);
}

/* Picks the jump table for a map group and runs the handler stored at its entry.
 * Groups from UNKNOWN_MAP_GROUP_START up use the unknown-group table, groups from
 * INTERNET_MAP_GROUP_START up use the internet table, and the rest use the real-world table. */
static void run_map_group_function(u32 map_group) {
    u32 table_base;
    u32 index;
    u32 handler;

    if ((s32)map_group >= (s32)UNKNOWN_MAP_GROUP_START) {
        table_base = A_EnterMap_UnkMapGroupJumptable;
        index = map_group - UNKNOWN_MAP_GROUP_START;
    } else if ((s32)map_group >= (s32)INTERNET_MAP_GROUP_START) {
        table_base = A_EnterMap_InternetMapGroupJumptable;
        index = map_group - INTERNET_MAP_GROUP_START;
    } else {
        table_base = A_EnterMap_RealWorldMapGroupJumptable;
        index = map_group;
    }

    handler = LD32(table_base + (index << 2));
    call_map_group_handler(handler, table_base);
}

/* EnterMap_RunMapGroupAsmFunction_8030A00: r0 = map group.
 * Outputs (r5 r8 r9 r10 r11 r12) come from the handler it runs. */
Next EnterMap_RunMapGroupAsmFunction_8030A00(void) {
    run_map_group_function(R0);
    RETURN_TO_CALLER();
}

/* ── LoadGFXAnimsForMapGroup ── */
/* Calls the map group's loader through a code address (register form).
 * r0 = shifted table index, r1 = map_number exactly as the caller passed it,
 * r2 = loader address. The loader's own results in r1, r2 and r4-r12 are left alone. */
/* register form: call through a code address (mov lr, pc; bx rN) */
static void call_map_group_loader(u32 loader_addr, u32 shifted_index, u32 map_number) {
    R0 = shifted_index;
    R1 = map_number;
    R2 = loader_addr;
    GUEST_CALL_ADDR(loader_addr);
}

/* Picks the jump table for map_group (unknown range, internet, or real world)
 * and runs that group's loader. Values are full 32-bit, with signed range checks
 * as in the original cmp/bge sequence. */
static void load_gfx_anims_for_map_group(u32 map_group, u32 map_number) {
    u32 table;
    u32 index;
    u32 shifted_index;

    if ((s32)map_group >= (s32)UNKNOWN_MAP_GROUP_START) {
        table = A_UnkMapGroupRangeLoadGFXAnimsJumptable;
        index = map_group - UNKNOWN_MAP_GROUP_START;
    } else if ((s32)map_group >= (s32)INTERNET_MAP_GROUP_START) {
        table = A_InternetMapGroupLoadGFXAnimsJumptable;
        index = map_group - INTERNET_MAP_GROUP_START;
    } else {
        table = A_RealWorldMapGroupLoadGFXAnimsJumptable;
        index = map_group;
    }

    shifted_index = index << 2;
    call_map_group_loader(LD32(table + shifted_index), shifted_index, map_number);
}

/* LoadGFXAnimsForMapGroup(r0 = map_group, r1 = map_number).
 * The loader clobbers LR, so the caller's return address is saved first and
 * restored before returning (the original's push {lr} / pop {pc}). */
Next LoadGFXAnimsForMapGroup(void) {
    u32 return_addr = LR;
    load_gfx_anims_for_map_group(R0, R1);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── npc_freeAllObjectsThenSpawnObjectsFromList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 spawn_carry_first, spawn_carry_second, leftover_a, leftover_b, leftover_c, leftover_d, leftover_e, leftover_f, leftover_g; } call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){ R3, R4, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 object, script_selector, spawn_carry_first, spawn_carry_second; } call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result;
/* register form: generated wrapper: npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c has no typed C interface yet */
static inline call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c);
    return (call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result){ R0, R1, R3, R4 };
}

#define NPC_LIST_END 0xFF

/* Where the list walk ended: the list cursor, the NPC index (or the current
 * list pointer if nothing was done) and the last list entry read. */
typedef struct {
    u32 cursor;
    u32 index;
    u32 script;
} NpcListResult;

/* Switch the overworld to a new NPC script list: free every NPC object, then
 * spawn one for each script in the 0xFF-terminated list. Does nothing if the
 * list is already the current one. The three free_context values are only
 * forwarded to the object freeing routine; entry_script is returned unchanged
 * when nothing is done. */
static NpcListResult load_npc_list(const u32 *list, u32 entry_script,
                                   u32 free_context_a, u32 free_context_b,
                                   u32 free_context_c) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 list_address = (u32)(uintptr_t)list;
    u32 current_list = game_state->Ptr_20;
    NpcListResult result;

    if (list_address == current_list) {
        result.cursor = list_address;
        result.index = current_list;
        result.script = entry_script;
        return result;
    }
    game_state->Ptr_20 = list_address;

    call_FreeAllObjectsOfSpecifiedTypes_result freed =
        call_FreeAllObjectsOfSpecifiedTypes(OVERWORLD_NPC_OBJECT_F, (u32)(uintptr_t)game_state,
                                            free_context_a, free_context_b, free_context_c);

    u32 carry_first = freed.spawn_carry_first;
    u32 carry_second = freed.spawn_carry_second;
    const u32 *entry = list;
    u32 index = 0;
    u32 script;
    while ((script = *entry) != NPC_LIST_END) {
        call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c_result spawned =
            call_npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c(index, script, carry_first, carry_second);
        carry_first = spawned.spawn_carry_first;
        carry_second = spawned.spawn_carry_second;
        index = spawned.script_selector + 1;
        entry++;
    }

    result.cursor = (u32)(uintptr_t)entry;
    result.index = index;
    result.script = script;
    return result;
}

/* npc_freeAllObjectsThenSpawnObjectsFromList(r0 = NPC script list) */
Next npc_freeAllObjectsThenSpawnObjectsFromList(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    NpcListResult result = load_npc_list(G(u32, R0), R2, R5, R6, R7);
    R0 = result.cursor;
    R1 = result.index;
    R2 = result.script;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    SET_FLAGS_CMP(0, 0);    /* both exits follow a compare of equal values */
    RETURN_TO_CALLER();
}

/* ── npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 position, movement; OverworldNPCObject *object; } call_SpawnOverworldNPCObject_result;
/* register form: generated wrapper: SpawnOverworldNPCObject has no typed C interface yet */
static inline call_SpawnOverworldNPCObject_result call_SpawnOverworldNPCObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldNPCObject);
    return (call_SpawnOverworldNPCObject_result){ R3, R4, G(OverworldNPCObject, R5) };
}

/* The caller's values that are handed back unchanged after the spawn. */
typedef struct {
    u32 first_value;
    u32 which_script;
    u32 anim_script;
} npc_spawn_caller_values;

/* Spawn an overworld NPC object with index 0, then record which NPC script it
 * runs and stash the animation script pointer in its UnkFlags_60 field (temp
 * storage, overwritten later by npc_init_809E590). Nothing is written if the
 * spawn failed. */
static npc_spawn_caller_values spawn_npc_with_anim_script(u32 first_value, u32 which_script, u32 anim_script,
                                                          u32 position, u32 movement) {
    npc_spawn_caller_values caller_values = { first_value, which_script, anim_script };
    call_SpawnOverworldNPCObject_result spawn =
        call_SpawnOverworldNPCObject(0, which_script, anim_script, position, movement);
    OverworldNPCObject *npc = spawn.object;

    if (npc != NULL) {
        npc->WhichNPCScript = which_script;
        npc->UnkFlags_60 = anim_script;
    }
    return caller_values;
}

/* sub_8030A8C(r1 = which script, r2 = animation script, r3, r4 passed through) */
Next npc_spawnObjectThenSetUnk10_TempAnimScriptPtr_8030a8c(void) {
    npc_spawn_caller_values caller_values = spawn_npc_with_anim_script(R0, R1, R2, R3, R4);
    R0 = caller_values.first_value;
    R1 = caller_values.which_script;
    R2 = caller_values.anim_script;
    RETURN_TO_CALLER();
}

/* ── decompressCoordEventData_8030aa4 ── */
/*
 * Coordinate-event record layout (per map):
 *   u32 section_offset[4];   -- offsets into the decompression buffer, filled
 *                               in below once the payload is unpacked
 *   u8  lz77_data[];         -- compressed payload, at record + 0x10
 * The four sections are handed to the map-script / object stream handlers
 * after decompression into the shared scratch buffer DecompBuf_2027A00.
 */

/* register form: calls SWI_LZ77UnCompReadNormalWrite8bit outside this file, which has no typed C interface yet */
static void lz77_uncompress(u32 src, u32 dest) {
    R0 = src;
    R1 = dest;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
}

/* register form: calls coordEvent_initTableHeader_8030B0C outside this file, which has no typed C interface yet */
static void call_sub_8030B0C(u32 arg) {
    R0 = arg;
    GUEST_CALL(coordEvent_initTableHeader_8030B0C);
}

/* register form: calls sub_8031600 outside this file, which has no typed C interface yet */
static void call_sub_8031600(u32 arg) {
    R0 = arg;
    GUEST_CALL(sub_8031600);
}

/* register form: calls chatbox_loadScriptWordAndResetScroll_803189C outside this file, which has no typed C interface yet */
static void call_chatbox_loadScriptWordAndResetScroll_803189C(u32 arg) {
    R0 = arg;
    GUEST_CALL(chatbox_loadScriptWordAndResetScroll_803189C);
}

/* register form: calls overworldObject55_ReadStreamEntry_8031A68 outside this file, which has no typed C interface yet */
static void call_overworldObject55_ReadStreamEntry_8031A68(u32 arg) {
    R0 = arg;
    GUEST_CALL(overworldObject55_ReadStreamEntry_8031A68);
}

/*
 * Decompress the coordinate-event data for (map_group, map_number) into the
 * shared LZ77 scratch buffer and feed the four resulting sections (object
 * table, ..., chatbox script, object stream) to their consumers.
 *
 * in_r4..in_r12 are the entry values of the callee-saved registers: the
 * original pushes/pops them around the guest calls, and the guest callees
 * really do trash some of them, so they must be written back on exit.
 */
static void decompress_coord_event(s32 map_group, u32 map_number,
                                   u32 in_r4, u32 in_r5, u32 in_r6, u32 in_r7,
                                   u32 in_r8, u32 in_r9, u32 in_r12) {
    u32 table;
    u32 group;
    u32 map_entries;
    u32 record;
    u32 buf;

    /* Internet maps live in a separate table, indexed from the first
     * internet group; everything below that is a real-world group. */
    if (map_group >= (s32)INTERNET_MAP_GROUP_START) {
        table = A_pt_803354C;
        group = (u32)map_group - INTERNET_MAP_GROUP_START;
    } else {
        table = A_pt_8033530;
        group = (u32)map_group;
    }

    /* table[group] -> per-map array of record pointers, then [map_number]. */
    map_entries = LD32(table + group * 4);
    record = LD32(map_entries + map_number * 4);

    buf = A_DecompBuf_2027A00;

    /* Compressed payload sits after the four section offsets. */
    lz77_uncompress(record + 0x10, buf);

    call_sub_8030B0C(LD32(record + 0x00) + buf);
    call_sub_8031600(LD32(record + 0x04) + buf);
    call_chatbox_loadScriptWordAndResetScroll_803189C(LD32(record + 0x08) + buf);
    call_overworldObject55_ReadStreamEntry_8031A68(LD32(record + 0xC) + buf);

    /* register form: the guest callees leave clobbered values in r5/r12 (and
     * may clobber the other callee-saved registers too); the original caller
     * preserves r4-r9/r12 with its push/pop, so the entry values must be
     * written back into the guest registers before returning. */
    R4 = in_r4;
    R5 = in_r5;
    R6 = in_r6;
    R7 = in_r7;
    R8 = in_r8;
    R9 = in_r9;
    R12 = in_r12;
}

/*
 * decompressCoordEventData_8030aa4(r0 = map_group, r1 = map_number) -> ()
 * The original restores r4-r9/r12 from its push/pop, so the typed function
 * receives their entry values and hands them back unchanged.
 */
Next decompressCoordEventData_8030aa4(void) {
    decompress_coord_event((s32)R0, R1, R4, R5, R6, R7, R8, R9, R12);
    RETURN_TO_CALLER();
}

/* ── coordEvent_initTableHeader_8030B0C ── */
/* Start a coord-event table. The table header at dword_2011D10 gets:
 *   - the read pointer, advanced past the first 4 bytes of the data,
 *   - the low halfword of the data's first word, stored at word_2011D14,
 *   - 0xFE at byte_2011D18 and byte_2011D19 (end-of-entry markers). */
static void coordEvent_initTableHeader(u32 dataPtr) {
    u32 firstWord = LD32(dataPtr);

    word_2011D14 = firstWord;
    dword_2011D10 = dataPtr + 4;
    byte_2011D18 = 0xFE;
    ST8(A_byte_2011D19, 0xFE);
}

/* coordEvent_initTableHeader_8030B0C: r0 = pointer to table data; no outputs. */
Next coordEvent_initTableHeader_8030B0C(void) {
    coordEvent_initTableHeader(R0);
    RETURN_TO_CALLER();
}

/* ── checkCollision_8030b6a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5; } call_owObject_lineDraw_8030CAC_result;
/* register form: generated wrapper: owObject_lineDraw_8030CAC has no typed C interface yet */
static inline call_owObject_lineDraw_8030CAC_result call_owObject_lineDraw_8030CAC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(owObject_lineDraw_8030CAC);
    return (call_owObject_lineDraw_8030CAC_result){ R0, R5 };
}

typedef struct { u32 r2, r3; } call_findFirstEntryWithId_8030B1E_result;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result call_findFirstEntryWithId_8030B1E(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    return (call_findFirstEntryWithId_8030B1E_result){ R2, R3 };
}

typedef struct { u32 r3; bool z, n; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* checkCollision_8030b6a: 08030B6A-08030CAC THUMB, bn6f asm03_0.s:24014
 * Scans the id list in the collision state block for the object in r0. Each record whose
 * id matches is tested against the object's position (signed 16-bit field at +0xA). An
 * event flag may veto the record, and otherwise its handler runs. Handler results add to
 * the hit total. A handler that reports zero with a total below 4 moves on to the next
 * record; a non-zero result restarts the pass. Returns the r12 accumulator when the list is
 * exhausted, or 0 after the object-stack copy. The entry values of r4-r9 and r12 are
 * written back on exit, as the original's pops do. */

#define COLL_BASE_ADDR          A_dword_2011D10   /* collision state block */
#define COLL_OFF_DATA           0x00   /* u32: pointer to the record data */
#define COLL_OFF_PASS_HALF      0x06   /* u16: zeroed at the start of each pass */
#define COLL_OFF_PASS_BYTE      0x0A   /* u8: zeroed at the start of each pass */
#define COLL_OFF_HIT_TOTAL      0x0B   /* u8: running total of handler results */
#define COLL_OFF_FLAG_BYTE      0x0C   /* u8: flag byte of the last matched record */
#define COLL_OFF_CURSOR         0x10   /* u32: scan position in the id list */
#define COLL_OFF_SCAN_END       0x14   /* u32: end of the id list */
#define COLL_OFF_SCAN_START     0x18   /* u32: first id-list entry */
#define COLL_CURSOR_STEP        0x10   /* size of one id-list entry */
#define COLL_RECORD_STEP        4      /* size of one record: u16 id, u16 data offset */
#define COLL_OBJ_POS            0x0A   /* signed 16-bit object field tested against the record range */
#define COLL_EVENT_FLAG_BASE    0x1640 /* first event flag used by record flag bytes */
#define COLL_OBJECT_PTR         A_dword_200F3D0  /* holds the current object pointer */
#define COLL_HANDLER_TABLE      A_dword_8030C40  /* table of handler code addresses */

typedef struct {
    u32 r0, r1, r2, r3, r12;
} CollisionHandlerRegs;

/* register form: GUEST_CALL_ADDR returns only R0, but the handler's r1, r2, r3 and r12
 * results are read here after the call. The handler is reached through a table, so no
 * wrapper covers it. */
static CollisionHandlerRegs call_collision_handler(u32 handler, u32 obj, u32 id, u32 record,
                                                   u32 arg3, u32 base, u32 rec,
                                                   u32 idx4, u32 acc) {
    R0 = obj;
    R1 = id;
    R2 = record;
    R3 = arg3;
    R5 = base;
    R6 = idx4;
    R7 = rec;
    R12 = acc;
    GUEST_CALL_ADDR(handler);
    return (CollisionHandlerRegs){ R0, R1, R2, R3, R12 };
}

/* One full scan. Returns the accumulator, or 0 if a handler result pushed the hit total to 4
 * or more (after copying the object's words, as the original does). */
static u32 scan_collision_list(u32 obj) {
    u32 base = COLL_BASE_ADDR;
    u32 acc = 0;   /* the r12 accumulator, updated by handler calls */

    ST32(COLL_OBJECT_PTR, obj);
    ST8(base + COLL_OFF_HIT_TOTAL, 0);

    for (;;) {   /* one pass over the id list; a handler result may restart it */
        ST32(base + COLL_OFF_SCAN_END, base + COLL_OFF_SCAN_START);
        ST8(base + COLL_OFF_PASS_BYTE, 0);
        ST16(base + COLL_OFF_PASS_HALF, 0);

        call_owObject_lineDraw_8030CAC_result ld = call_owObject_lineDraw_8030CAC(obj, base);
        obj = ld.r0;
        base = ld.r5;

        u32 cursor = base + COLL_OFF_SCAN_START;
        ST32(base + COLL_OFF_CURSOR, cursor);

        bool restart = false;
        while (cursor != LD32(base + COLL_OFF_SCAN_END)) {
            u32 id = LD16(cursor);
            call_findFirstEntryWithId_8030B1E_result found =
                call_findFirstEntryWithId_8030B1E(id, base);

            u32 record = found.r2;
            while (record != 0 && LD16(record) == id) {
                /* record: data pointer + offset gives min, range, flag byte, handler index */
                u32 rec = LD32(base + COLL_OFF_DATA) + LD16(record + 2);
                s32 min = LDS8(rec);
                s32 max = min + LD8(rec + 2);
                s32 pos = LDS16(obj + COLL_OBJ_POS);

                if (pos < min || pos > max) {       /* outside the range: next record */
                    record += COLL_RECORD_STEP;
                    continue;
                }

                u8 flags = LD8(rec + 1);
                ST8(base + COLL_OFF_FLAG_BYTE, flags);

                u32 arg3 = pos;
                if (flags & 0x80) {
                    /* the high bit gates the record on an event flag */
                    call_TestEventFlag_result te =
                        call_TestEventFlag(COLL_EVENT_FLAG_BASE + (flags & 0x7F));
                    if (!te.z) {                    /* flag already set: skip this record */
                        record += COLL_RECORD_STEP;
                        continue;
                    }
                    arg3 = te.r3;
                }

                u32 idx4 = LD8(rec + 3) << 2;
                u32 handler = LD32(COLL_HANDLER_TABLE + idx4);
                CollisionHandlerRegs h = call_collision_handler(handler, obj, id, record,
                                                                arg3, base, rec, idx4, acc);
                obj = h.r0;
                id = h.r1;
                acc = h.r12;

                s32 hits = LD8(base + COLL_OFF_HIT_TOTAL) + h.r3;
                ST8(base + COLL_OFF_HIT_TOTAL, hits);

                if (hits >= 4) {
                    /* enough hits: copy the words at +0x0C..+0x14 over the first three
                     * words of the object pointer saved at entry, then finish with 0 */
                    u32 p = LD32(COLL_OBJECT_PTR);
                    ST32(p, LD32(p + 0x0C));
                    ST32(p + 4, LD32(p + 0x10));
                    ST32(p + 8, LD32(p + 0x14));
                    return 0;
                }
                if (h.r3 != 0) {                    /* handler asked for a rescan */
                    restart = true;
                    break;
                }
                record = h.r2 + COLL_RECORD_STEP;   /* continue with the next record */
            }

            if (restart)
                break;

            /* no more matching records for this id: advance the cursor */
            cursor = LD32(base + COLL_OFF_CURSOR) + COLL_CURSOR_STEP;
            ST32(base + COLL_OFF_CURSOR, cursor);
        }

        if (!restart)
            return acc;
    }
}

/* register form: the original pushes r4-r9 and r12 on entry and pops them back on every
 * exit. The callees it reaches may leave these changed, so their entry values are kept
 * here and written back once the scan has finished. */
static u32 check_collision(u32 obj) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    u32 result = scan_collision_list(obj);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    return result;
}

Next checkCollision_8030b6a(void) {
    R0 = check_collision(R0);
    RETURN_TO_CALLER();
}

/* ── owObject_lineDraw_8030CAC ── */
/* Field offsets in OWObjectCoords used by the Bresenham line routine */
#define OW_CUR_X   2
#define OW_CUR_Y   6
#define OW_TGT_X   0xE
#define OW_TGT_Y   0x12

/* register form: calls owObject_trailAddTile_8030DA2 outside this file, which has no typed C interface yet.
 * Passes the full register state the original had at each call site. */
static void draw_tile(u32 r0, u32 r1, u32 r2, u32 r3,
                      u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0; R1 = r1; R2 = r2; R3 = r3;
    R4 = r4; R5 = r5; R6 = r6; R7 = r7;
    GUEST_CALL(owObject_trailAddTile_8030DA2);
}

/* Bresenham line-draw on OWObjectCoords: draws from target to current position.
 * Returns the step_x value that ends up in R3 for the caller. */
static u32 ow_line_draw(u32 obj, u32 ctx) {
    /* First draw at the "next" position. */
    s32 next_x = LDS16(obj + oOWObjectCoords_NextX);
    s32 next_y = LDS16(obj + oOWObjectCoords_NextY);
    draw_tile(obj, 0, 0, 0, next_x, ctx, 0, next_y);

    /* Deltas from current (offset 2/6) to target (offset 0xE/0x12). */
    s32 dx = LDS16(obj + OW_CUR_X) - LDS16(obj + OW_TGT_X);
    s32 dy = LDS16(obj + OW_CUR_Y) - LDS16(obj + OW_TGT_Y);

    s32 adx = dx < 0 ? -dx : dx;
    s32 ady = dy < 0 ? -dy : dy;

    if (adx > ady) {
        /* X-dominant: step along x, conditionally adjust y. */
        s32 x = LDS16(obj + OW_TGT_X);
        s32 end_x = LDS16(obj + OW_CUR_X);
        s32 y = LDS16(obj + OW_TGT_Y);
        s32 sx = (dx < 0) ? -1 : 1;
        s32 sy = (dy < 0) ? -1 : 1;
        s32 err = -adx - 1;   /* mvn r1 after making adx positive */

        for (;;) {
            x += sx;
            if (x == end_x) break;
            err += 2 * ady;
            if (err >= adx) { y += sy; err -= 2 * adx; }
            draw_tile(sy, adx, ady, sx,
                      x, err, end_x, y);
        }

        /* Final draw at cur position. */
        draw_tile(obj, adx, ady, sx,
                  end_x, ctx, end_x, LDS16(obj + OW_CUR_Y));
        return sx;

    } else if (adx < ady) {
        /* Y-dominant: step along y, conditionally adjust x. */
        s32 x = LDS16(obj + OW_TGT_X);
        s32 y = LDS16(obj + OW_TGT_Y);
        s32 end_y = LDS16(obj + OW_CUR_Y);
        s32 sx = (dx < 0) ? -1 : 1;
        s32 sy = (dy < 0) ? -1 : 1;
        s32 err = -ady - 1;   /* mvn r2 after making ady positive */

        for (;;) {
            y += sy;
            if (y == end_y) break;
            err += 2 * adx;
            if (err >= ady) { x += sx; err -= 2 * ady; }
            draw_tile(sy, adx, ady, sx,
                      x, err, end_y, y);
        }

        draw_tile(obj, adx, ady, sx,
                  LDS16(obj + OW_CUR_X), ctx,
                  end_y, LDS16(obj + OW_CUR_Y));
        return sx;

    } else if (dx != 0) {
        /* |dx| == |dy|, diagonal: step both axes every iteration. */
        s32 x = LDS16(obj + OW_TGT_X);
        s32 y = LDS16(obj + OW_TGT_Y);
        s32 end_y = LDS16(obj + OW_CUR_Y);
        s32 sx = (dx < 0) ? -1 : 1;
        s32 sy = (dy < 0) ? -1 : 1;

        for (;;) {
            y += sy;
            if (y == end_y) break;
            x += sx;
            draw_tile(sy, adx, ady, sx,
                      x, ctx, end_y, y);
        }

        draw_tile(obj, adx, ady, sx,
                  LDS16(obj + OW_CUR_X), ctx,
                  end_y, LDS16(obj + OW_CUR_Y));
        return sx;

    } else {
        /* Degenerate: dx == 0 and dy == 0, no line to draw. */
        s32 tgt_y = LDS16(obj + OW_TGT_Y);
        draw_tile(obj, 0, 0, tgt_y,
                  LDS16(obj + OW_CUR_X), ctx, 0,
                  LDS16(obj + OW_CUR_Y));
        return tgt_y;
    }
}

/* owObject_lineDraw_8030CAC(r0 = OWObjectCoords*, r5 = draw context) -> r0, r3, r5, r7, r8 */
Next owObject_lineDraw_8030CAC(void) {
    R3 = ow_line_draw(R0, R5);
    RETURN_TO_CALLER();
}

/* ── owObject_trailAddTile_8030DA2 ── */
/* Trail recorder state at dword_2011D10 (disassembly symbols:
 * word_2011D16, byte_2011D18, byte_2011D19, byte_2011D1A, dword_2011D24). */
#define oTrail_LastTile   0x06 /* u16: flattened index of the last tile recorded */
#define oTrail_Pitch      0x08 /* u8: tiles per row used to flatten a position (low bit ignored) */
#define oTrail_RowBias    0x09 /* u8: rows the grid origin is shifted down (halved when used) */
#define oTrail_Count      0x0A /* u8: number of entries recorded so far */
#define oTrail_BytesUsed  0x14 /* u32: bytes of entry data recorded so far */
#define oTrail_Entries    0x18 /* the entries themselves, TRAIL_ENTRY_SIZE bytes each */
#define oTrailEntry_Tile  0x00 /* u16: flattened tile index */
#define oTrailEntry_X     0x04 /* u32: pixel x, aligned down to a multiple of 8 */
#define oTrailEntry_Y     0x08 /* u32: pixel y, aligned down to a multiple of 8 */

#define TRAIL_MAX_ENTRIES 16
#define TRAIL_ENTRY_SIZE  0x10

/* Record the tile containing pixel position (x, y) in the trail recorder at
 * dword_2011D10.  A run of positions over the same tile is recorded only once,
 * and once 16 entries are held further tiles are ignored. */
static void trail_add_tile(s32 x, s32 y) {
    u32 trail = A_dword_2011D10;

    /* Flatten the position into a single tile index: each axis is converted
     * from pixels (8 px per tile) and biased (x by half the pitch, y by half
     * the row bias); the pitch's low bit is dropped for the row stride. */
    u32 pitch = LD8(trail + oTrail_Pitch);
    u32 column = (x >> 3) + (pitch >> 1);
    u32 row = (y >> 3) + (LD8(trail + oTrail_RowBias) >> 1);
    u32 tile = row * (pitch & ~1u) + column;

    u32 count = LD8(trail + oTrail_Count);
    if (LD16(trail + oTrail_LastTile) == tile || count + 1 >= TRAIL_MAX_ENTRIES)
        return; /* same tile as the previous entry, or the recorder is full */

    ST16(trail + oTrail_LastTile, tile);
    ST8(trail + oTrail_Count, count + 1);
    ST32(trail + oTrail_BytesUsed, LD32(trail + oTrail_BytesUsed) + TRAIL_ENTRY_SIZE);

    /* Fill the next free entry, indexed by the count from before the increment. */
    u32 entry = trail + oTrail_Entries + TRAIL_ENTRY_SIZE * count;
    ST16(entry + oTrailEntry_Tile, tile);
    ST32(entry + oTrailEntry_X, x & ~7u);
    ST32(entry + oTrailEntry_Y, y & ~7u);
}

/* owObject_trailAddTile_8030DA2(r4 = pixel x, r7 = pixel y) -> r0, r4, r5, r7 unchanged.
 * The original only writes the trail recorder and saves/restores those
 * registers, so the adapter simply leaves them alone. */
Next owObject_trailAddTile_8030DA2(void) {
    trail_add_tile((s32)R4, (s32)R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_segmentHitTestOffset_8030E14 ── */
/* battleObject_segmentHitTestOffset_8030E14 — hit-test a segment against a point table and solve the crossing.
 *
 * The segment endpoints arrive split across the argument registers:
 * (x1,y1) = (r2,r4), (x2,y2) = (r3,r5).  `matrix` (r0) points at reference
 * point 0, an (x,y) pair at +0/+4, with reference point 1 at +0xC/+0x10.
 * mode (r6) == 1 makes the test one-sided (reference point 1 is not checked).
 * A hit needs reference point 0 strictly on the negative side of the
 * segment's (extended) line and, unless mode is 1, reference point 1 not on
 * that side.  On a hit each axis of the crossing point is solved by dividing
 * the line equation at reference point 0 by the other axis's delta
 * (battleObject_collisionProjectRay_8031048) and un-biasing by reference point 0's coordinates; a miss
 * answers (0,0).  The remaining output registers carry the working values
 * the original leaves behind on each path. */

typedef struct {
    u32 quotient;  /* battleObject_collisionProjectRay_8031048's result, left in r7 */
    u32 remainder; /* what it leaves in r6 (becomes this function's r6 output) */
} DivideResult;

typedef struct {
    u32 x, y;                          /* r0/r1: crossing offset from reference point 0 */
    u32 reg4, reg6, reg7, reg8, reg9;  /* the other listed output registers */
} SegmentHit;

/* register form: calls battleObject_collisionProjectRay_8031048 outside this file, which has no typed C interface yet */
static DivideResult axis_divide(u32 matrix, u32 cross, u32 side, u32 dividend, u32 divisor)
{
    DivideResult out;
    R0 = matrix;    /* point table the result is taken against */
    R2 = cross;     /* line constant */
    R3 = dividend;  /* numerator, mirrored into r6 as at the call site */
    R4 = divisor;   /* the original's call site duplicates the divisor into r4 */
    R5 = side;      /* sign value still live in r5 at the call site */
    R6 = dividend;
    R7 = divisor;
    GUEST_CALL(battleObject_collisionProjectRay_8031048);
    out.quotient  = R7;
    out.remainder = R6;
    return out;
}

/* Sign of the segment's (extended) line at (px,py): negative on one side,
 * positive on the other, zero on the line. */
static s32 line_side(u32 cross, u32 dy, u32 neg_dx, u32 px, u32 py)
{
    return cross + px * dy + py * neg_dx;
}

/* Miss: answer (0,0); r4 keeps the last py*neg_dx product, r6/r7 the segment
 * deltas, r8 the mode stashed on entry, r9 the caller's value untouched. */
static SegmentHit miss(u32 last_product, u32 dy, u32 neg_dx, u32 mode, u32 r9_in)
{
    SegmentHit hit;
    hit.x = 0;
    hit.y = 0;
    hit.reg4 = last_product;
    hit.reg6 = dy;
    hit.reg7 = neg_dx;
    hit.reg8 = mode;
    hit.reg9 = r9_in;
    return hit;
}

static SegmentHit segment_line_hit(u32 matrix, u32 x1, u32 y1, u32 x2, u32 y2,
                                   u32 mode, u32 r9_in)
{
    u32 dy     = y2 - y1;            /* segment y delta */
    u32 neg_dx = x1 - x2;            /* negated segment x delta */
    u32 cross  = x2 * y1 - x1 * y2;  /* constant of the segment's line */

    u32 ref0_x = LD32(matrix);       /* reference point 0 */
    u32 ref0_y = LD32(matrix + 4);

    /* Reference point 0 must lie strictly on the negative side of the line. */
    s32 side0 = line_side(cross, dy, neg_dx, ref0_x, ref0_y);
    if (side0 >= 0)
        return miss(ref0_y * neg_dx, dy, neg_dx, mode, r9_in);

    /* Unless mode 1 makes the test one-sided, reference point 1 must not be
     * on that side too.  The sign value sitting in r5 at the solve calls is
     * the one from whichever test actually ran. */
    u32 live_side = side0;
    if (mode != 1) {
        u32 ref1_x = LD32(matrix + 0xC);
        u32 ref1_y = LD32(matrix + 0x10);
        s32 side1 = line_side(cross, dy, neg_dx, ref1_x, ref1_y);
        if (side1 < 0)
            return miss(ref1_y * neg_dx, dy, neg_dx, mode, r9_in);
        live_side = side1;
    }

    /* Hit: solve one axis at a time, dividing out the other axis's delta.
     * The original re-reads reference point 0 after each divide, so mirror
     * those load points. */
    DivideResult y_axis = axis_divide(matrix, cross, live_side,
                                      0u - (cross + ref0_x * dy), neg_dx);
    ref0_y = LD32(matrix + 4);
    u32 y = y_axis.quotient - ref0_y;    /* r8, returned in r1 */

    DivideResult x_axis = axis_divide(matrix, cross, live_side,
                                      0u - (cross + ref0_y * neg_dx), dy);
    ref0_x = LD32(matrix);
    u32 x = x_axis.quotient - ref0_x;    /* r9, returned in r0 */

    SegmentHit hit;
    hit.x = x;
    hit.y = y;
    hit.reg4 = x;                  /* r4 mirrors the x result */
    hit.reg6 = x_axis.remainder;   /* r6/r7 keep the last divide's leftovers */
    hit.reg7 = x_axis.quotient;
    hit.reg8 = y;                  /* r8 mirrors the y result */
    hit.reg9 = x;
    return hit;
}

/* battleObject_segmentHitTestOffset_8030E14(r0 = matrix, r2/r4 = (x1,y1), r3/r5 = (x2,y2), r6 = mode,
 *             r9 passed through on a miss)
 *   -> r0/r1 crossing offset from reference point 0 ((0,0) on a miss),
 *      plus the r4/r6..r9 outputs */
Next battleObject_segmentHitTestOffset_8030E14(void) {
    SegmentHit hit = segment_line_hit(R0, R2, R4, R3, R5, R6, R9);
    R0 = hit.x, R1 = hit.y, R4 = hit.reg4;
    R6 = hit.reg6, R7 = hit.reg7, R8 = hit.reg8, R9 = hit.reg9;
    RETURN_TO_CALLER();
}

/* ── camera_computeScrollDelta_8030E8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r6, r7; } call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C;
/* register form: generated wrapper: battleObject_collisionProjectRay_8031048 has no typed C interface yet */
static inline call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(u32 r2, u32 r3, u32 r6, u32 r7) {
    R2 = r2;
    R3 = r3;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_collisionProjectRay_8031048);
    return (call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C){ R2, R6, R7 };
}

/* camera_computeScrollDelta_8030E8C: 08030E8C-08030F04 THUMB, bn6f asm03_0.s:24452
 *
 * Checks the reference point against the object's two boundary edges. Inside them,
 * projects a ray along each axis and returns the scroll deltas from the hits.
 * Outside them, returns zero deltas.
 */

typedef struct {
    u32 r0, r1, r4, r6, r7, r8, r9;
} ScrollDelta;

/* Out of bounds: zero deltas. r4 is the edge product the original's last multiply
 * left behind; r6, r7 and r8 keep dx, dy and the mode; r9 is unchanged. */
static ScrollDelta scroll_out_of_bounds(u32 edge_product, u32 dx, u32 dy,
                                        u32 mode, u32 r9_in) {
    ScrollDelta d = { 0, 0, edge_product, dx, dy, mode, r9_in };
    return d;
}

static ScrollDelta camera_scroll_delta(u32 bounds, u32 pos_a, u32 pos_b,
                                       u32 ref_a, u32 ref_b, u32 mode, u32 r9_in) {
    u32 dx = ref_b - ref_a;
    u32 dy = pos_a - pos_b;
    u32 cross = pos_b * ref_a - pos_a * ref_b;

    /* First boundary edge: the sum must be negative for the point to be inside */
    u32 edge0_a = LD32(bounds);
    u32 edge0_b = LD32(bounds + 4);
    u32 edge0_product = edge0_b * dy;
    if ((s32)(cross + edge0_a * dx + edge0_product) >= 0)
        return scroll_out_of_bounds(edge0_product, dx, dy, mode, r9_in);

    /* Second boundary edge, checked unless mode is 1 */
    if (mode != 1) {
        u32 edge1_a = LD32(bounds + 0xC);
        u32 edge1_b = LD32(bounds + 0x10);
        u32 edge1_product = edge1_b * dy;
        if ((s32)(cross + edge1_a * dx + edge1_product) < 0)
            return scroll_out_of_bounds(edge1_product, dx, dy, mode, r9_in);
    }

    /* Project a ray along X, then along Y, and take the hit offsets */
    u32 neg1 = 0 - (edge0_a * dx + cross);
    call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C first =
        call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(cross, neg1, neg1, dy);
    u32 delta_y = first.r7 - LD32(bounds + 4);

    u32 neg2 = 0 - (LD32(bounds + 4) * dy + first.r2);
    call_battleObject_collisionProjectRay_8031048_result_camera_computeScrollDelta_8030E8C second =
        call_battleObject_collisionProjectRay_8031048_camera_computeScrollDelta_8030E8C(first.r2, neg2, neg2, dx);
    u32 delta_x = second.r7 - LD32(bounds);

    ScrollDelta d = { delta_x, delta_y, delta_x, second.r6, second.r7, delta_y, delta_x };
    return d;
}

/* camera_computeScrollDelta_8030E8C(r0 = bounds, r2, r3, r4, r5, r6 = mode, r9 passed through)
 *   -> r0, r1, r4, r6, r7, r8, r9 */
Next camera_computeScrollDelta_8030E8C(void) {
    ScrollDelta d = camera_scroll_delta(R0, R2, R3, R4, R5, R6, R9);
    R0 = d.r0, R1 = d.r1, R4 = d.r4, R6 = d.r6;
    R7 = d.r7, R8 = d.r8, R9 = d.r9;
    RETURN_TO_CALLER();
}

/* ── battle_runTextboxUpdateAndSetStateBit1_8030F04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 line_constant;
    u32 projected_dx;
    u32 projected_dy;
} call_battleObject_collisionProjectRay_8031048_result;

/* register form: generated wrapper: battleObject_collisionProjectRay_8031048 has no typed C interface yet */
static inline call_battleObject_collisionProjectRay_8031048_result call_battleObject_collisionProjectRay_8031048(u32 r2, u32 r3, u32 r6, u32 r7) {
    R2 = r2;
    R3 = r3;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_collisionProjectRay_8031048);
    return (call_battleObject_collisionProjectRay_8031048_result){ R2, R6, R7 };
}

typedef struct {
    u32 offset_x;
    u32 offset_y;
    u32 offset_x_or_edge_product;
    u32 direction_x;
    u32 direction_y;
    u32 offset_y_or_mode;
    u32 saved_offset_x;
} TextboxRayResult;

/* Coordinate indices in the box's array of 32-bit words. */
enum {
    BOX_A_X = 0,
    BOX_A_Y = 1,
    BOX_B_X = 3,
    BOX_B_Y = 4
};

/* A miss preserves the segment direction and previous horizontal offset. */
static TextboxRayResult textbox_miss(u32 edge_product, u32 dx, u32 dy,
                                     u32 mode, u32 previous_offset_x) {
    return (TextboxRayResult){
        .offset_x = 0,
        .offset_y = 0,
        .offset_x_or_edge_product = edge_product,
        .direction_x = dx,
        .direction_y = dy,
        .offset_y_or_mode = mode,
        .saved_offset_x = previous_offset_x
    };
}

/* Test the box corners against the segment and project both offsets. */
static TextboxRayResult textbox_projectRaysAcrossSegment(const volatile u32 *box,
                                                         u32 start_x, u32 start_y,
                                                         u32 end_x, u32 end_y,
                                                         u32 mode, u32 previous_offset_x) {
    u32 dx = end_x - start_x;
    u32 dy = end_y - start_y;
    u32 line_constant = start_y * start_x - end_y * end_x;

    /* Corner A must lie on the positive side of the segment. */
    u32 corner_a_x = box[BOX_A_X];
    u32 edge_a_y = box[BOX_A_Y] * dy;
    u32 edge_a_x = line_constant + corner_a_x * dx;

    if ((s32)(edge_a_x + edge_a_y) <= 0)
        return textbox_miss(edge_a_y, dx, dy, mode, previous_offset_x);

    /* Mode 1 skips the opposite corner test. */
    if (mode != 1) {
        u32 corner_b_x = box[BOX_B_X];
        u32 edge_b_y = box[BOX_B_Y] * dy;

        if ((s32)(line_constant + corner_b_x * dx + edge_b_y) > 0)
            return textbox_miss(edge_b_y, dx, dy, mode, previous_offset_x);
    }

    /* Find the vertical offset from corner A. */
    u32 vertical_numerator = -edge_a_x;
    call_battleObject_collisionProjectRay_8031048_result vertical =
        call_battleObject_collisionProjectRay_8031048(
            line_constant, vertical_numerator, vertical_numerator, dy);
    u32 offset_y = vertical.projected_dy - box[BOX_A_Y];

    /* Use the updated line constant for the horizontal projection. */
    u32 corner_a_y = box[BOX_A_Y];
    u32 horizontal_numerator = -(corner_a_y * dy + vertical.line_constant);
    call_battleObject_collisionProjectRay_8031048_result horizontal =
        call_battleObject_collisionProjectRay_8031048(
            vertical.line_constant, horizontal_numerator, horizontal_numerator, dx);
    u32 offset_x = horizontal.projected_dy - box[BOX_A_X];

    return (TextboxRayResult){
        .offset_x = offset_x,
        .offset_y = offset_y,
        .offset_x_or_edge_product = offset_x,
        .direction_x = horizontal.projected_dx,
        .direction_y = horizontal.projected_dy,
        .offset_y_or_mode = offset_y,
        .saved_offset_x = offset_x
    };
}

Next battle_runTextboxUpdateAndSetStateBit1_8030F04(void) {
    TextboxRayResult result = textbox_projectRaysAcrossSegment(
        G(u32, R0), R4, R3, R5, R2, R6, R9);
    R0 = result.offset_x, R1 = result.offset_y;
    R4 = result.offset_x_or_edge_product;
    R6 = result.direction_x, R7 = result.direction_y;
    R8 = result.offset_y_or_mode, R9 = result.saved_offset_x;
    RETURN_TO_CALLER();
}

/* ── battle_scrollHitTestLineVsWedge_8030F7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r6, r7; } call_sub_8031048_result;
/* register form: generated wrapper: battleObject_collisionProjectRay_8031048 has no typed C interface yet */
static inline call_sub_8031048_result call_sub_8031048(u32 r2, u32 r3, u32 r6, u32 r7) {
    R2 = r2;
    R3 = r3;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_collisionProjectRay_8031048);
    return (call_sub_8031048_result){ R2, R6, R7 };
}

/* battle_scrollHitTestLineVsWedge_8030F7C: Segment-edge intersection test.
 * obj points to a structure holding two edge endpoints:
 *   edge 0 = (LD32(obj), LD32(obj+4)),  edge 1 = (LD32(obj+0xC), LD32(obj+0x10)).
 * A segment is defined by two points (xA,yA)→(xB,yB).
 * Compute signed distance from each endpoint to the separating edge via
 * battleObject_collisionProjectRay_8031048.  On failure (no edge separates) return 0 in r0/r1.
 * mode == 1 tests only edge 0; otherwise both edges must have the right sign. */
typedef struct {
    u32 r0, r1, r4, r6, r7, r8, r9;
} seg_result;

static seg_result seg_intersect(u32 obj, u32 xA, u32 yA, u32 xB, u32 yB,
                                u32 mode, u32 r9_in)
{
    /* Direction vector and 2-D cross product of the segment */
    u32 dy    = yB - xB;                       /* sub r6, r5, r4 */
    u32 dx    = xA - yA;                       /* sub r7, r2, r3 */
    u32 cross = yA * xB - xA * yB;            /* mul/mul/sub r2 */

    /* Dot product of edge-0 normal with the test point (signed compare) */
    u32 ax = LD32(obj);
    u32 ay = LD32(obj + 4);
    s32 dot0 = cross + ax * dy + ay * dx;

    if (dot0 <= 0) {
        /* First edge check fails: r4 retains ay*dx from the mul */
        seg_result fail = {0, 0, ay * dx, dy, dx, mode, r9_in};
        return fail;
    }

    /* If mode != 1, verify edge 1 has opposite sign */
    if (mode != 1) {
        u32 bx = LD32(obj + 0xC);
        u32 by = LD32(obj + 0x10);
        s32 dot1 = cross + bx * dy + by * dx;
        if (dot1 > 0) {
            /* Second edge check fails: r4 retains by*dx */
            seg_result fail = {0, 0, by * dx, dy, dx, mode, r9_in};
            return fail;
        }
    }

    /* Success: intersect with edge 0, then edge 1, via battleObject_collisionProjectRay_8031048 */
    u32 s1 = -(ax * dy + cross);
    call_sub_8031048_result res1 = call_sub_8031048(cross, s1, s1, dx);
    u32 r8 = res1.r7 - LD32(obj + 4);

    u32 s2 = -(LD32(obj + 4) * dx + res1.r2);
    call_sub_8031048_result res2 = call_sub_8031048(res1.r2, s2, s2, dy);
    u32 r9 = res2.r7 - LD32(obj);

    seg_result succ = {r9, r8, r9, res2.r6, res2.r7, r8, r9};
    return succ;
}

Next battle_scrollHitTestLineVsWedge_8030F7C(void) {
    seg_result r = seg_intersect(R0, R2, R3, R4, R5, R6, R9);
    R0 = r.r0, R1 = r.r1, R4 = r.r4, R6 = r.r6, R7 = r.r7, R8 = r.r8, R9 = r.r9;
    RETURN_TO_CALLER();
}

/* ── camera_moveByDelta_80310B0 ── */
/* Result of camera_move_by_delta. The adapter writes r3, r4 and r6, then sets
 * C/V as ADDS(flag_a, flag_b), the last flag-setting operation on each path. */
typedef struct {
    u32 r3;
    u32 r4;
    u32 r6;
    u32 flag_a;
    u32 flag_b;
} CameraDeltaResult;

/* Scale the delta into camera units and add it to the camera position,
 * plus the offsets from the limits block. r4_in and r6_in are returned
 * unchanged when nothing moves. */
static CameraDeltaResult camera_move_by_delta(u32 dx_raw, u32 dy_raw, u32 r4_in, u32 r6_in) {
    CameraDeltaResult res;
    u32 dx = dx_raw << 14;
    u32 dy = dy_raw << 14;
    u32 camera, x, y;

    res.r4 = r4_in;
    res.r6 = r6_in;

    if (dx == 0 && dy == 0) {
        /* Nothing to move. The original's final CMP r3,#0 leaves C=1, V=0,
         * and ADDS 0xFFFFFFFF + 1 gives the same flags. */
        res.r3 = 0;
        res.flag_a = 0xFFFFFFFF;
        res.flag_b = 1;
        return res;
    }

    res.r3 = 1;
    res.r4 = A_dword_200F3E0;
    camera = dword_200F3D0;

    /* X position: add the delta and the limits-block offset. */
    x = LD32(camera) + dx;
    x += dword_200F3F8;
    ST32(camera, x);

    /* Y position: same, using the second offset. The flags come from the
     * final add, so keep its operands for the adapter. */
    y = LD32(camera + 4) + dy;
    res.flag_a = y;
    res.flag_b = dword_200F3FC;
    res.r6 = y + res.flag_b;
    ST32(camera + 4, res.r6);

    return res;
}

/* camera_moveByDelta_80310B0: r0 = dx, r1 = dy; outputs r3, r4, r6, C, V */
Next camera_moveByDelta_80310B0(void) {
    CameraDeltaResult res = camera_move_by_delta(R0, R1, R4, R6);
    R3 = res.r3;
    R4 = res.r4;
    R6 = res.r6;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── sprite_worldToScreenPos_80310EC ── */
/* Converts a world-space position to screen space. Each world value is 18.14
 * fixed point (>> 14). The view offsets stored at view+4 and view+8 are in
 * pixels, scaled by << 2 here as in the original. Writes the four screen
 * coordinates (left, top, right, bottom) into the sprite. */
static u32 fixed_to_pixels(u32 fixedValue) {
    return (u32)((s32)fixedValue >> 14);
}

static void sprite_worldToScreenPos(u32 sprite, u32 owner, u32 worldPos) {
    u32 view = LD32(owner + 0x10);
    u32 viewX = LD32(view + 4) << 2;
    u32 viewY = LD32(view + 8) << 2;

    /* Left edge: world X plus the sprite's X offset, minus the view X. */
    ST32(sprite + 0x00, fixed_to_pixels(LD32(worldPos + 0x00) + LD32(sprite + 0x18)) - viewX);
    /* Top edge: world Y plus the sprite's Y offset, minus the view Y. */
    ST32(sprite + 0x04, fixed_to_pixels(LD32(worldPos + 0x04) + LD32(sprite + 0x1C)) - viewY);
    /* Right edge: world X2 minus the view X. */
    ST32(sprite + 0x0C, fixed_to_pixels(LD32(worldPos + 0x0C)) - viewX);
    /* Bottom edge: world Y2 minus the view Y. */
    ST32(sprite + 0x10, fixed_to_pixels(LD32(worldPos + 0x10)) - viewY);
}

Next sprite_worldToScreenPos_80310EC(void) {
    sprite_worldToScreenPos(R0, R5, R6);
    RETURN_TO_CALLER();
}

/* ── sub_8031122 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_worldToScreenPos_80310EC has no typed C interface yet */
static inline void call_sprite_worldToScreenPos_80310EC_sub_8031122(u32 r0, u32 r5, u32 r6) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_worldToScreenPos_80310EC);
}

/* sub_8031122: clear the two words at dword_200F3F8/dword_200F3FC, then
 * project the sprite with the caller's owner value. r0 and r5 pass through
 * to the callee as in the original. */
static void reset_and_project_sprite(u32 owner, u32 aux) {
    u32 state = A_dword_200F3E0;

    ST32(state + 0x18, 0);   /* dword_200F3F8 = 0 */
    ST32(state + 0x1C, 0);   /* dword_200F3FC = 0 */

    call_sprite_worldToScreenPos_80310EC_sub_8031122(state, aux, owner);
}

/* sub_8031122(r0 = owner, r5 = aux) -> r0 (left by the callee) */
Next sub_8031122(void) {
    reset_and_project_sprite(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_applyShakeOffsetAndProject_8031136 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_worldToScreenPos_80310EC has no typed C interface yet */
static inline void call_sprite_worldToScreenPos_80310EC_battleObject_applyShakeOffsetAndProject_8031136(u32 r0, u32 r5, u32 r6) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_worldToScreenPos_80310EC);
}

static void applyShakeOffsetAndProject(const u32 *coords, u32 position, u32 battleObject) {
    enum {
        WORLD_X = 0,
        WORLD_Y = 1,
        CAMERA_X = 3,
        CAMERA_Y = 4
    };

    u32 shakeX = coords[WORLD_X] - coords[CAMERA_X];
    dword_200F3F8 = shakeX;

    u32 shakeY = coords[WORLD_Y] - coords[CAMERA_Y];
    dword_200F3FC = shakeY;

    /* Keep the shake only when both axes have the same positive offset. */
    if ((s32)shakeX <= 0 || shakeX != shakeY) {
        shakeX = 0;
        shakeY = 0;
    }

    dword_200F3F8 = shakeX;
    dword_200F3FC = shakeY;

    call_sprite_worldToScreenPos_80310EC_battleObject_applyShakeOffsetAndProject_8031136(
        A_dword_200F3E0, battleObject, position);
}

Next battleObject_applyShakeOffsetAndProject_8031136(void) {
    applyShakeOffsetAndProject(G(u32, R0), R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_scrollAccumulateStep_8031176 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_worldToScreenPos_80310EC has no typed C interface yet */
static inline void call_sprite_worldToScreenPos_80310EC_battle_scrollAccumulateStep_8031176(u32 r0, u32 r5, u32 r6) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_worldToScreenPos_80310EC);
}

/* Scroll accumulator update, then hand the accumulator base to
 * sprite_worldToScreenPos_80310EC. The result is left in r0 by that callee. */
static void scroll_accumulate_step(u32 srcBlock, u32 r5Value) {
    s32 dx, dy;

    /* Offset between the source block and the scroll reference, per axis. */
    dx = LD32(srcBlock) - LD32(srcBlock + 0xC);
    dword_200F3F8 = dx;
    dy = LD32(srcBlock + 4) - LD32(srcBlock + 0x10);
    dword_200F3FC = dy;

    /* Keep the offset only when both axes are negative and equal; otherwise clear it. */
    if (!(dx < 0 && dy < 0 && dx == dy)) {
        dword_200F3F8 = 0;
        dword_200F3FC = 0;
    }

    call_sprite_worldToScreenPos_80310EC_battle_scrollAccumulateStep_8031176(A_dword_200F3E0, r5Value, srcBlock);
}

/* battle_scrollAccumulateStep_8031176(r0 = source block, r5 = passed through) -> r0 (from callee) */
Next battle_scrollAccumulateStep_8031176(void) {
    /* The callee's bl overwrites LR, so save our return address and restore it before returning. */
    u32 returnAddr = LR;
    scroll_accumulate_step(R0, R5);
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── scroll_updateObjectDelta_80311B6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_worldToScreenPos_80310EC has no typed C interface yet */
static inline void call_sprite_worldToScreenPos_80310EC(u32 r0, u32 r5, u32 r6) {
    R0 = r0;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(sprite_worldToScreenPos_80310EC);
}

/* Offsets of the two screen-offset words inside the shared sprite-state block. */
#define SCREEN_OFFSET_X (A_dword_200F3F8 - 0x200F3E0)
#define SCREEN_OFFSET_Y (A_dword_200F3FC - 0x200F3E0)

/* Recompute the screen offsets from the object's position and origin, then
 * hand the result to sprite_worldToScreenPos. Both offsets are cleared when
 * both are nonzero; otherwise the freshly computed values are kept. */
static void update_screen_offsets(u32 obj, u32 caller_r5) {
    u32 state = A_dword_200F3E0;

    u32 offset_x = LD32(obj) - LD32(obj + 0xC);
    u32 offset_y = LD32(obj + 4) - LD32(obj + 0x10);
    ST32(state + SCREEN_OFFSET_X, offset_x);
    ST32(state + SCREEN_OFFSET_Y, offset_y);

    if (offset_x != 0 && offset_y != 0) {
        ST32(state + SCREEN_OFFSET_X, 0);
        ST32(state + SCREEN_OFFSET_Y, 0);
    }

    call_sprite_worldToScreenPos_80310EC(state, caller_r5, obj);
}

/* scroll_updateObjectDelta_80311B6(r0 = object, r5 = caller value) -> r0 is left by the callee.
 * The original's r0 is not written here; it is whatever the callee leaves. */
Next scroll_updateObjectDelta_80311B6(void) {
    update_screen_offsets(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sub_80311F4 ── */
/* register form: calls sub_8031122 with current R0,R1,R2; no typed C interface yet */
static void call_8031122(void) {
    GUEST_CALL(sub_8031122);
}

/* register form: calls battleObject_isHitByPanelRectangle_8031570(r2=0,r3=0x20,r4=0x20,r5=0); no typed C interface yet */
static u32 call_8031570(void) {
    R2 = 0; R4 = 0x20; R3 = 0x20; R5 = 0;
    GUEST_CALL(battleObject_isHitByPanelRectangle_8031570);
    return R0;
}

/* register form: calls scroll_updateObjectDelta_80311B6 with current R0,R5; no typed C interface yet */
static void call_80311B6(void) {
    GUEST_CALL(scroll_updateObjectDelta_80311B6);
}

/* register form: calls battleObject_segmentHitTestOffset_8030E14(r2=0,r3=0x20,r4=0x20,r5=0,r6=1); no typed C interface yet */
static void call_8030E14(void) {
    R2 = 0; R4 = 0x20; R3 = 0x20; R5 = 0; R6 = 1;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
}

/* register form: calls camera_moveByDelta_80310B0; no typed C interface yet */
static void call_camera_moveByDelta(s32 dx, s32 dy) {
    R0 = (u32)dx; R1 = (u32)dy;
    GUEST_CALL(camera_moveByDelta_80310B0);
}

/* "neg ; lsr #1 ; neg" on a signed value, matching the original's bit pattern. */
static s32 neg_lsr1_neg(s32 v) {
    u32 a = 0u - v;
    a >>= 1;
    return 0u - a;
}

typedef struct {
    u32 r0, r1, r2, r5, r12;
} S119F4Out;

/* register form: the callees (notably scroll_updateObjectDelta_80311B6, and sub_8031122) write through
 * their R0 pointer into the saved {r0-r2,r5} stack frame, so we must use the real
 * guest stack to reproduce the exact memory writes and the final popped values
 * of R0/R1/R2/R5. R12 is intentionally not pushed, matching the original. */
static S119F4Out sub_80311F4_body(void) {
    /* push {lr}; push {r0-r2,r5} */
    SP -= 4;
    ST32(SP, LR);
    SP -= 16;
    ST32(SP,     R0);
    ST32(SP + 4, R1);
    ST32(SP + 8, R2);
    ST32(SP + 12, R5);

    call_8031122();

    call_8031570();
    R3 = 0;
    SET_FLAGS_CMP(R0, 0u);
    if (!ZERO_FLAG()) {
        /* pop {r0-r2,r5}, then push {r0-r2,r5} again (net SP unchanged;
         * the frame sits in the same memory so callee writes through R0
         * land in it, matching the original). */
        R0 = LD32(SP);
        R1 = LD32(SP + 4);
        R2 = LD32(SP + 8);
        R5 = LD32(SP + 12);
        SP += 16;
        SP -= 16;
        ST32(SP,     R0);
        ST32(SP + 4, R1);
        ST32(SP + 8, R2);
        ST32(SP + 12, R5);

        call_80311B6();
        call_8030E14();
        s32 dx = neg_lsr1_neg((s32)R0);
        s32 dy = neg_lsr1_neg((s32)R1);
        call_camera_moveByDelta(dx, dy);
    }

    /* loc_8031234: mov r0,r12 ; mov r1,#3 ; orr r0,r1 ; mov r12,r0
     * (ORR sets NZ from r12|3; POP right after doesn't touch flags). */
    R12 |= 3;

    /* pop {r0-r2,r5,pc} */
    R0 = LD32(SP);
    R1 = LD32(SP + 4);
    R2 = LD32(SP + 8);
    R5 = LD32(SP + 12);
    LR = LD32(SP + 16);
    SP += 20;

    return (S119F4Out){ R0, R1, R2, R5, R12 };
}

Next sub_80311F4(void) {
    S119F4Out o = sub_80311F4_body();
    R0 = o.r0;
    R1 = o.r1;
    R2 = o.r2;
    R5 = o.r5;
    R12 = o.r12;
    SET_FLAGS_NZ(o.r12);
    RETURN_TO_CALLER();
}

/* ── camera_initAndActivate_803123E ── */
/* Constants of the camera init. */
enum {
    CAMERA_CENTER_EXTENT = 0x20,       /* scroll extent of a centered view */
    CAMERA_ACTIVE_BIT    = 1 << 0,     /* status: camera is active */
    CAMERA_READY_BIT     = 1 << 1,     /* status: camera is ready */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_8031122 has no typed C interface yet */
static inline u32 call_sub_8031122(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_8031122);
    return R0;
}

typedef struct { u32 scrollX, scrollY, scratch4, scratch6, scratch7, scratch8, scratch9; } call_camera_computeScrollDelta_8030E8C_result;
/* register form: generated wrapper: camera_computeScrollDelta_8030E8C has no typed C interface yet */
static inline call_camera_computeScrollDelta_8030E8C_result call_camera_computeScrollDelta_8030E8C(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(camera_computeScrollDelta_8030E8C);
    return (call_camera_computeScrollDelta_8030E8C_result){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 moveResult, scratch4, scratch6; bool carry, overflow; } call_camera_moveByDelta_80310B0_result_camera_initAndActivate_803123E;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_camera_initAndActivate_803123E call_camera_moveByDelta_80310B0_camera_initAndActivate_803123E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_camera_initAndActivate_803123E){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result values of camera_initAndActivate_803123E. The entry values
 * setupArg, entryArg1, entryArg2 and cameraArg are restored from the
 * stack on exit, so they come back as they went in. */
typedef struct {
    u32 setupArg, entryArg1, entryArg2, moveResult, cameraArg, statusWord;
} CameraInitResult;

/* Start the camera with a centered scroll, then flag it active.
 * setupArg and cameraArg seed sub_8031122. The scroll delta is halved and
 * applied to the camera. The active and ready bits are set on the way out. */
static CameraInitResult camera_initAndActivate(u32 setupArg, u32 entryArg1, u32 entryArg2,
                                               u32 cameraArg, u32 statusWord) {
    CameraInitResult out;

    u32 scrollBase = call_sub_8031122(setupArg, cameraArg);

    /* Centered scroll: zero origin, centered extents, step of 1 */
    call_camera_computeScrollDelta_8030E8C_result delta =
        call_camera_computeScrollDelta_8030E8C(scrollBase, 0, CAMERA_CENTER_EXTENT, 0, CAMERA_CENTER_EXTENT, 1);

    u32 deltaX = delta.scrollX >> 1;
    s32 deltaY = (s32)delta.scrollY >> 1;

    call_camera_moveByDelta_80310B0_result_camera_initAndActivate_803123E moved =
        call_camera_moveByDelta_80310B0_camera_initAndActivate_803123E(deltaX, deltaY);

    /* The entry values are restored unchanged on the original's exit */
    out.setupArg = setupArg;
    out.entryArg1 = entryArg1;
    out.entryArg2 = entryArg2;
    out.moveResult = moved.moveResult;
    out.cameraArg = cameraArg;
    out.statusWord = statusWord | CAMERA_ACTIVE_BIT | CAMERA_READY_BIT;
    return out;
}

/* camera_initAndActivate_803123E(r0, r5, r12) -> r0 r1 r2 r3 r5 r12 */
Next camera_initAndActivate_803123E(void) {
    CameraInitResult result = camera_initAndActivate(R0, R1, R2, R5, R12);
    R0 = result.setupArg;
    R1 = result.entryArg1;
    R2 = result.entryArg2;
    R3 = result.moveResult;
    R5 = result.cameraArg;
    R12 = result.statusWord;
    RETURN_TO_CALLER();
}

/* ── battle_advanceCinematicCameraByTextboxCharCount_8031264 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_8031122 has no typed C interface yet */
static inline u32 call_sub_8031122_battle_advanceCinematicCameraByTextboxCharCount_8031264(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_8031122);
    return R0;
}

typedef struct { u32 delta_x, delta_y, aux_a, aux_b, aux_c, aux_d, aux_e; } call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result;
/* register form: generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 has no typed C interface yet */
static inline call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result call_battle_runTextboxUpdateAndSetStateBit1_8030F04(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runTextboxUpdateAndSetStateBit1_8030F04);
    return (call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 pos_a, pos_b, pos_c; bool carry, overflow; } call_camera_moveByDelta_80310B0_result_battle_advanceCinematicCameraByTextboxCharCount_8031264;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_advanceCinematicCameraByTextboxCharCount_8031264 call_camera_moveByDelta_80310B0_battle_advanceCinematicCameraByTextboxCharCount_8031264(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_advanceCinematicCameraByTextboxCharCount_8031264){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Window extent passed to the textbox update in both the horizontal and vertical slots. */
static const u32 TEXTBOX_WINDOW_SPAN = 0x20;
/* Low two bits of the status word that the caller reads. */
static const u32 CINEMATIC_STATUS_BITS = 3;

/* Battle cinematic: nudges the camera by the textbox's character progress, then
 * sets the status bits of the status word (which the caller reads).
 * The character count, the two saved arguments, the camera context and the
 * status word are returned unchanged, apart from the status bits. */
typedef struct {
    u32 char_count;
    u32 saved_arg1;
    u32 saved_arg2;
    u32 camera_pos_a;
    u32 camera_context;
    u32 status_word;
} CinematicCameraResult;

static CinematicCameraResult advance_cinematic_camera_by_textbox(u32 char_count, u32 saved_arg1,
                                                                 u32 saved_arg2, u32 camera_context,
                                                                 u32 status_word) {
    CinematicCameraResult out;

    /* Textbox progress feeds the update; the first call's result is the textbox position. */
    u32 textbox_progress = call_sub_8031122_battle_advanceCinematicCameraByTextboxCharCount_8031264(char_count, camera_context);
    call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result textbox =
        call_battle_runTextboxUpdateAndSetStateBit1_8030F04(textbox_progress, 0, TEXTBOX_WINDOW_SPAN, 0, TEXTBOX_WINDOW_SPAN, 1);

    /* Halve the horizontal delta, keeping the sign of the negated value. */
    u32 dx = 0u - textbox.delta_x;
    dx = dx >> 1;
    dx = 0u - dx;

    /* Halve the vertical delta. */
    u32 dy = textbox.delta_y >> 1;

    call_camera_moveByDelta_80310B0_result_battle_advanceCinematicCameraByTextboxCharCount_8031264 camera =
        call_camera_moveByDelta_80310B0_battle_advanceCinematicCameraByTextboxCharCount_8031264(dx, dy);

    /* Inputs come back unchanged; the camera's first position word is the output; set the status bits. */
    out.char_count = char_count;
    out.saved_arg1 = saved_arg1;
    out.saved_arg2 = saved_arg2;
    out.camera_pos_a = camera.pos_a;
    out.camera_context = camera_context;
    out.status_word = status_word | CINEMATIC_STATUS_BITS;
    return out;
}

/* battle_advanceCinematicCameraByTextboxCharCount_8031264 (r0 r5 r12 lr -> r0 r1 r2 r3 r5 r12) */
Next battle_advanceCinematicCameraByTextboxCharCount_8031264(void) {
    CinematicCameraResult res = advance_cinematic_camera_by_textbox(R0, R1, R2, R5, R12);
    R0 = res.char_count;
    R1 = res.saved_arg1;
    R2 = res.saved_arg2;
    R3 = res.camera_pos_a;
    R5 = res.camera_context;
    R12 = res.status_word;
    RETURN_TO_CALLER();
}

/* ── camera_panOnScrollLineTest_803128E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_8031122 has no typed C interface yet */
static inline u32 call_sub_8031122_sub_803128E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_8031122);
    return R0;
}

typedef struct { u32 r0, r4, r6, r7; } call_math_pointLeftOfLineTest_80315DC_result;
/* register form: generated wrapper: math_pointLeftOfLineTest_80315DC has no typed C interface yet */
static inline call_math_pointLeftOfLineTest_80315DC_result call_math_pointLeftOfLineTest_80315DC(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointLeftOfLineTest_80315DC);
    return (call_math_pointLeftOfLineTest_80315DC_result){ R0, R4, R6, R7 };
}

/* register form: generated wrapper: scroll_updateObjectDelta_80311B6 has no typed C interface yet */
static inline u32 call_sub_80311B6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(scroll_updateObjectDelta_80311B6);
    return R0;
}

typedef struct { u32 r0, r1, r4, r6, r7, r8, r9; } call_battle_scrollHitTestLineVsWedge_8030F7C_result;
/* register form: generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C has no typed C interface yet */
static inline call_battle_scrollHitTestLineVsWedge_8030F7C_result call_battle_scrollHitTestLineVsWedge_8030F7C(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_scrollHitTestLineVsWedge_8030F7C);
    return (call_battle_scrollHitTestLineVsWedge_8030F7C_result){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool c, v; } call_camera_moveByDelta_80310B0_result_sub_803128E;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_sub_803128E call_camera_moveByDelta_80310B0_sub_803128E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_sub_803128E){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* camera_panOnScrollLineTest_803128E: 0803128E-080312D0 THUMB, bn6f asm03_0.s:25060
 * Probes a point against a scroll line. If the point lies to the left of that line,
 * it runs the line-vs-wedge hit test and nudges the camera by half the hit result.
 * Either way, bit 0 and bit 1 of r12 are set on return.
 * r0, r1, r2 and r5 are returned unchanged (the original restores them from the stack).
 */

typedef struct {
    u32 r0, r1, r2, r3, r5, r12;
} ScrollCheckRegs;

static ScrollCheckRegs scroll_check_and_nudge_camera(u32 in_r0, u32 in_r1, u32 in_r2,
                                                     u32 in_r5, u32 in_r12) {
    ScrollCheckRegs out;
    call_math_pointLeftOfLineTest_80315DC_result left_test;
    call_battle_scrollHitTestLineVsWedge_8030F7C_result hit;
    call_camera_moveByDelta_80310B0_result_sub_803128E cam;
    u32 probe_result;
    u32 hit_seed;

    /* Probe a point, then test it against the scroll line (span 0x20, slot 0). */
    probe_result = call_sub_8031122_sub_803128E(in_r0, in_r5);
    left_test = call_math_pointLeftOfLineTest_80315DC(probe_result, 0, 0x20, 0x20, 0);

    out.r3 = 0;
    if (left_test.r0 != 0) {
        /* Point is left of the line: run the wedge hit test, then nudge the camera. */
        hit_seed = call_sub_80311B6(in_r0, in_r5);
        hit = call_battle_scrollHitTestLineVsWedge_8030F7C(hit_seed, 0, 0x20, 0x20, 0, 1);
        cam = call_camera_moveByDelta_80310B0_sub_803128E(hit.r0 >> 1, hit.r1 >> 1);
        out.r3 = cam.r3;
    }

    /* Registers the original restores on return, plus the flag bits OR'd into r12. */
    out.r0 = in_r0;
    out.r1 = in_r1;
    out.r2 = in_r2;
    out.r5 = in_r5;
    out.r12 = in_r12 | 3;
    return out;
}

/* Thin adapter: r0 r1 r2 r5 r12 in; r0 r1 r2 r3 r5 r12 out. */
Next camera_panOnScrollLineTest_803128E(void) {
    ScrollCheckRegs out = scroll_check_and_nudge_camera(R0, R1, R2, R5, R12);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    R5 = out.r5;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── sub_80312D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: scroll_updateObjectDelta_80311B6 has no typed C interface yet */
static inline u32 call_sub_80311B6_sub_80312D0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(scroll_updateObjectDelta_80311B6);
    return R0;
}

typedef struct { u32 hit_x, hit_y, scratch_a, scratch_b, scratch_c, scratch_d, scratch_e; } call_sub_8030E14_result_sub_80312D0;
/* register form: generated wrapper: battleObject_segmentHitTestOffset_8030E14 has no typed C interface yet */
static inline call_sub_8030E14_result_sub_80312D0 call_sub_8030E14_sub_80312D0(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
    return (call_sub_8030E14_result_sub_80312D0){ R0, R1, R4, R6, R7, R8, R9 };
}

typedef struct { u32 camera_pos, scratch_a, scratch_b; bool carry, overflow; } call_camera_moveByDelta_80310B0_result_sub_80312D0;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_sub_80312D0 call_camera_moveByDelta_80310B0_sub_80312D0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_sub_80312D0){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Halve a signed camera offset the way the original does: negate, shift right
 * logically by one, negate again. */
static u32 halve_camera_offset(u32 offset) {
    return 0u - ((0u - offset) >> 1);
}

/* Fixed probe distance below the target (the original's 32-pixel y offset),
 * and the low two state bits that the nudge sets. */
enum {
    PROBE_OFFSET_PIXELS = 0x20,
    NUDGE_STATE_BITS = 0x3,
};

/* Values produced by the nudge: the moved camera position and the updated state word. */
typedef struct {
    u32 moved_pos;
    u32 state_word;
} CameraNudgeResult;

/* Look up the camera target, measure it against a fixed probe offset,
 * halve the offset, and nudge the camera by that amount. */
static CameraNudgeResult camera_nudge(u32 lookup_key, u32 scroll_object, u32 state_word) {
    u32 target = call_sub_80311B6_sub_80312D0(lookup_key, scroll_object);

    /* Fixed probe: no x offset, y offset PROBE_OFFSET_PIXELS, zero x/y start, step mode 1 */
    call_sub_8030E14_result_sub_80312D0 probe = call_sub_8030E14_sub_80312D0(
        target, 0, PROBE_OFFSET_PIXELS, 0, 0u - PROBE_OFFSET_PIXELS, 1);

    u32 dx = halve_camera_offset(probe.hit_x);
    u32 dy = halve_camera_offset(probe.hit_y);

    call_camera_moveByDelta_80310B0_result_sub_80312D0 moved = call_camera_moveByDelta_80310B0_sub_80312D0(dx, dy);

    CameraNudgeResult out;
    out.moved_pos = moved.camera_pos;
    out.state_word = state_word | NUDGE_STATE_BITS;
    return out;
}

/* sub_80312D0: thin adapter. */
Next sub_80312D0(void) {
    /* register form: the wrappers overwrite LR and the argument registers, so the
     * caller's return address and the preserved registers are saved here and restored before returning */
    u32 return_addr = LR;
    u32 kept_arg0 = R0, kept_arg1 = R1, kept_arg2 = R2, kept_arg5 = R5;

    CameraNudgeResult out = camera_nudge(R0, R5, R12);
    R0 = kept_arg0, R1 = kept_arg1, R2 = kept_arg2, R5 = kept_arg5;
    R3 = out.moved_pos, R12 = out.state_word;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── camera_recenterAndSetCtrlBits_803135E ── */
/* camera_recenterAndSetCtrlBits_803135E: recenter camera and set bits 0-1 of the r12 control word.
 *
 * Pushes r0..r2, r5 and lr; calls scroll_updateObjectDelta_80311B6 to seed a view; calls
 * battle_scrollHitTestLineVsWedge_8030F7C to compute a delta against a 64x32 box anchored at (0x20, 0x20)
 * with layer 1; halves the delta and feeds it to camera_moveByDelta_80310B0;
 * then ORs 3 into the r12 control word and tail-returns through the saved
 * lr so the caller sees the original r0/r1/r2/r5 intact. */
Next camera_recenterAndSetCtrlBits_803135E(void) {
    /* Reserve the same 20 bytes the original's push {r0-r2,r5,lr} uses,
     * so any callee that peeks at the frame sees the same layout. */
    u32 sp = SP -= 20;
    ST32(sp,      R0);
    ST32(sp + 4,  R1);
    ST32(sp + 8,  R2);
    ST32(sp + 12, R5);
    ST32(sp + 16, LR);

    /* Seed the base view via scroll_updateObjectDelta_80311B6 (return values ignored). */
    GUEST_CALL(scroll_updateObjectDelta_80311B6);

    /* Ask battle_scrollHitTestLineVsWedge_8030F7C for a delta against a 64x32 box at (0x20, 0x20),
     * layer 1. The function returns the dx/dy in r0/r1. */
    R2 = 0;
    R4 = 0x40;   /* 0x20 + 0x20 */
    R3 = 0x20;
    R5 = 0x20;   /* 0 + 0x20 */
    R6 = 1;
    GUEST_CALL(battle_scrollHitTestLineVsWedge_8030F7C);

    /* Halve the delta (logical >>1) and apply it to the camera. */
    R0 = R0 >> 1;
    R1 = R1 >> 1;
    GUEST_CALL(camera_moveByDelta_80310B0);

    /* Merge bits 0 and 1 into the r12 control word; flags come from
     * the ORR result so callers can branch on nz if they care. */
    R0 = R12 | 3;
    SET_FLAGS_NZ(R0);
    R12 = R0;

    /* pop {r0-r2,r5,pc} -- restore the snapshot and return to caller. */
    R0  = LD32(sp);
    R1  = LD32(sp + 4);
    R2  = LD32(sp + 8);
    R5  = LD32(sp + 12);
    LR  = LD32(sp + 16);
    SP = sp + 20;

    RETURN_TO_CALLER();
}

/* ── battleObject_applyFullscreenShakeAndCameraBump_8031388 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 has no typed C interface yet */
static inline u32 call_battleObject_applyShakeOffsetAndProject_8031136(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_applyShakeOffsetAndProject_8031136);
    return R0;
}

typedef struct {
    u32 offsetX, offsetY, segmentLength, segmentX, segmentY, projection;
} call_battleObject_segmentHitTestOffset_8030E14_result;

/* register form: generated wrapper: battleObject_segmentHitTestOffset_8030E14 has no typed C interface yet */
static inline call_battleObject_segmentHitTestOffset_8030E14_result call_battleObject_segmentHitTestOffset_8030E14(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
    return (call_battleObject_segmentHitTestOffset_8030E14_result){ R0, R4, R6, R7, R8, R9 };
}

typedef struct {
    u32 cameraPosition, scrollX, scrollY;
    bool carry, overflow;
} call_camera_moveByDelta_80310B0_result_battleObject_applyFullscreenShakeAndCameraBump_8031388;

/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battleObject_applyFullscreenShakeAndCameraBump_8031388 call_camera_moveByDelta_80310B0_battleObject_applyFullscreenShakeAndCameraBump_8031388(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battleObject_applyFullscreenShakeAndCameraBump_8031388){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    FULLSCREEN_SHAKE_TEST_EXTENT = 0x20,
    CAMERA_SHAKE_UPDATED = 1
};

/* Project the shaken object and apply the horizontal camera bump for this frame. */
static u32 apply_fullscreen_shake_and_camera_bump(u32 shakeOffset, u32 object, u32 shakeFlags) {
    u32 projected = call_battleObject_applyShakeOffsetAndProject_8031136(shakeOffset, object);

    /* Use the crossing offset from the full-screen segment test. */
    u32 cameraDeltaX = call_battleObject_segmentHitTestOffset_8030E14(
        projected, -1, -1, FULLSCREEN_SHAKE_TEST_EXTENT, 0, 1
    ).offsetX;

    call_camera_moveByDelta_80310B0_battleObject_applyFullscreenShakeAndCameraBump_8031388(
        cameraDeltaX, 0
    );

    return shakeFlags | CAMERA_SHAKE_UPDATED;
}

Next battleObject_applyFullscreenShakeAndCameraBump_8031388(void) {
    u32 savedR0 = R0, savedR1 = R1, savedR2 = R2, savedR5 = R5;
    R12 = apply_fullscreen_shake_and_camera_bump(R0, R5, R12);
    R0 = savedR0;
    R1 = savedR1;
    R2 = savedR2;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_setupMessageWindow_80313B0 ── */
/* Window size in pixels used for the message window's scroll (the 0x20 window). */
enum { MESSAGE_WINDOW_SIZE = 0x20 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_scrollAccumulateStep_8031176 has no typed C interface yet */
static inline u32 call_battle_scrollAccumulateStep_8031176_battle_setupMessageWindow_80313B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_scrollAccumulateStep_8031176);
    return R0;
}

typedef struct { u32 delta_x, delta_y, scratch_a, scratch_b, scratch_c, scratch_d; } call_camera_computeScrollDelta_8030E8C_result_battle_setupMessageWindow_80313B0;
/* register form: generated wrapper: camera_computeScrollDelta_8030E8C has no typed C interface yet */
static inline call_camera_computeScrollDelta_8030E8C_result_battle_setupMessageWindow_80313B0 call_camera_computeScrollDelta_8030E8C_battle_setupMessageWindow_80313B0(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(camera_computeScrollDelta_8030E8C);
    return (call_camera_computeScrollDelta_8030E8C_result_battle_setupMessageWindow_80313B0){ R0, R4, R6, R7, R8, R9 };
}

typedef struct { u32 result_a, result_b, result_c; bool carry, overflow; } call_camera_moveByDelta_80310B0_result_battle_setupMessageWindow_80313B0;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_setupMessageWindow_80313B0 call_camera_moveByDelta_80310B0_battle_setupMessageWindow_80313B0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_setupMessageWindow_80313B0){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Values the message window setup leaves for the caller. */
typedef struct {
    u32 object, preserved_a, preserved_b, scroll_accum, request_flags;
} MessageWindowOutputs;

/* Start the message window's camera scroll: accumulate a scroll step for the object,
 * compute the scroll delta for a message-sized window at speed 1, move the camera by
 * that delta, and set bit 0 of the request flags. The arguments the original restores
 * (object, preserved_a, preserved_b, scroll_accum) are returned unchanged. */
static MessageWindowOutputs battle_setupMessageWindow(u32 object, u32 preserved_a, u32 preserved_b,
                                                      u32 scroll_accum, u32 request_flags) {
    MessageWindowOutputs out;

    u32 scroll_step = call_battle_scrollAccumulateStep_8031176_battle_setupMessageWindow_80313B0(object, scroll_accum);
    call_camera_computeScrollDelta_8030E8C_result_battle_setupMessageWindow_80313B0 delta =
        call_camera_computeScrollDelta_8030E8C_battle_setupMessageWindow_80313B0(scroll_step, MESSAGE_WINDOW_SIZE, MESSAGE_WINDOW_SIZE, 0, MESSAGE_WINDOW_SIZE, 1);
    call_camera_moveByDelta_80310B0_battle_setupMessageWindow_80313B0(delta.delta_x, 0);

    /* The original restores these from the stack, so they return unchanged. */
    out.object = object;
    out.preserved_a = preserved_a;
    out.preserved_b = preserved_b;
    out.scroll_accum = scroll_accum;
    out.request_flags = request_flags | 1;
    return out;
}

Next battle_setupMessageWindow_80313B0(void) {
    MessageWindowOutputs out = battle_setupMessageWindow(R0, R1, R2, R5, R12);
    R0 = out.object;
    R1 = out.preserved_a;
    R2 = out.preserved_b;
    R5 = out.scroll_accum;
    R12 = out.request_flags;  /* R3 is left as camera_moveByDelta leaves it; flags are clobbered */
    RETURN_TO_CALLER();
}

/* ── battle_runTextboxUpdateAndSetStateBit1_80313D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 has no typed C interface yet */
static inline u32 call_battleObject_applyShakeOffsetAndProject_8031136_battle_runTextboxUpdateAndSetStateBit1_80313D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_applyShakeOffsetAndProject_8031136);
    return R0;
}

typedef struct {
    u32 cameraDelta, updateWork, updateMode, scrollWork, horizontalOffset, verticalOffset;
} call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4;

/* register form: generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 has no typed C interface yet */
static inline call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4 call_battle_runTextboxUpdateAndSetStateBit1_8030F04_battle_runTextboxUpdateAndSetStateBit1_80313D4(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runTextboxUpdateAndSetStateBit1_8030F04);
    return (call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4){ R1, R4, R6, R7, R8, R9 };
}

typedef struct {
    u32 cameraPosition, scrollOffset, scaledDelta;
    bool carry, overflow;
} call_camera_moveByDelta_80310B0_result_battle_runTextboxUpdateAndSetStateBit1_80313D4;

/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_runTextboxUpdateAndSetStateBit1_80313D4 call_camera_moveByDelta_80310B0_battle_runTextboxUpdateAndSetStateBit1_80313D4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_runTextboxUpdateAndSetStateBit1_80313D4){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BATTLE_TEXTBOX_UPDATE_SIZE = 0x20,
    BATTLE_STATE_TEXTBOX_UPDATED = 1 << 1
};

static const u32 BATTLE_TEXTBOX_FILL_VALUE = 0xFFFFFFFFu;

/* Apply the object's shake offset, update the textbox and run the camera
 * redraw pass before marking the textbox update complete. */
static u32 battle_runTextboxUpdateAndSetStateBit1(u32 projectionInput, u32 object, u32 stateFlags) {
    u32 projectedPosition =
        call_battleObject_applyShakeOffsetAndProject_8031136_battle_runTextboxUpdateAndSetStateBit1_80313D4(
            projectionInput, object);

    call_battle_runTextboxUpdateAndSetStateBit1_8030F04_result_battle_runTextboxUpdateAndSetStateBit1_80313D4 textbox =
        call_battle_runTextboxUpdateAndSetStateBit1_8030F04_battle_runTextboxUpdateAndSetStateBit1_80313D4(
            projectedPosition, BATTLE_TEXTBOX_UPDATE_SIZE, 0,
            BATTLE_TEXTBOX_FILL_VALUE, BATTLE_TEXTBOX_FILL_VALUE, 1);

    call_camera_moveByDelta_80310B0_battle_runTextboxUpdateAndSetStateBit1_80313D4(
        0, textbox.cameraDelta);

    return stateFlags | BATTLE_STATE_TEXTBOX_UPDATED;
}

/* battle_runTextboxUpdateAndSetStateBit1_80313D4 (r0 r5 r12 lr -> r0 r1 r2 r3 r5 r12) */
Next battle_runTextboxUpdateAndSetStateBit1_80313D4(void) {
    u32 savedR0 = R0, savedR1 = R1, savedR2 = R2, savedR5 = R5;
    R12 = battle_runTextboxUpdateAndSetStateBit1(R0, R5, R12);
    R0 = savedR0;
    R1 = savedR1;
    R2 = savedR2;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_scrollTickStepOrStop_80313FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_scrollAccumulateStep_8031176 has no typed C interface yet */
static inline u32 call_battle_scrollAccumulateStep_8031176(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_scrollAccumulateStep_8031176);
    return R0;
}

typedef struct {
    u32 wedgeOffset, lineA, lineB, wedgeA, wedgeB, wedgeC;
} call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollTickStepOrStop_80313FC;
/* register form: generated wrapper: battle_scrollHitTestLineVsWedge_8030F7C has no typed C interface yet */
static inline call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollTickStepOrStop_80313FC call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollTickStepOrStop_80313FC(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_scrollHitTestLineVsWedge_8030F7C);
    return (call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollTickStepOrStop_80313FC){ R1, R4, R6, R7, R8, R9 };
}

typedef struct {
    u32 cameraX, cameraY, cameraZ;
    bool carry, overflow;
} call_camera_moveByDelta_80310B0_result_battle_scrollTickStepOrStop_80313FC;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_battle_scrollTickStepOrStop_80313FC call_camera_moveByDelta_80310B0_battle_scrollTickStepOrStop_80313FC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_battle_scrollTickStepOrStop_80313FC){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    /* extent passed to the wedge hit test (three equal extent arguments) */
    WEDGE_HIT_EXTENT = 0x20,
    /* bit 1 of the status flags: the scroll has arrived at its target */
    SCROLL_ARRIVED_FLAG = 2,
};

/* battle_scrollTickStepOrStop_80313FC (080313FC): advance the scroll step, hit-test
 * the scroll wedge, nudge the camera, and set the arrived flag in the status flags.
 * The original restores its input arguments from the stack, so those come back unchanged. */
typedef struct {
    u32 scrollInput, callerArg1, callerArg2, cameraX, scrollObject, statusFlags;
} battle_scrollTickResult;

static battle_scrollTickResult battle_scrollTickStepOrStop(u32 scrollInput, u32 callerArg1, u32 callerArg2,
                                                           u32 scrollObject, u32 statusFlags) {
    battle_scrollTickResult out;

    /* Advance the scroll and test the new position against the wedge */
    u32 scrollDelta = call_battle_scrollAccumulateStep_8031176(scrollInput, scrollObject);
    call_battle_scrollHitTestLineVsWedge_8030F7C_result_battle_scrollTickStepOrStop_80313FC wedgeHit =
        call_battle_scrollHitTestLineVsWedge_8030F7C_battle_scrollTickStepOrStop_80313FC(scrollDelta, 0, WEDGE_HIT_EXTENT, WEDGE_HIT_EXTENT, WEDGE_HIT_EXTENT, 1);

    /* Move the camera by zero along the hit-test result */
    call_camera_moveByDelta_80310B0_result_battle_scrollTickStepOrStop_80313FC cameraMove =
        call_camera_moveByDelta_80310B0_battle_scrollTickStepOrStop_80313FC(0, wedgeHit.wedgeOffset);

    out.scrollInput = scrollInput;                 /* restored unchanged */
    out.callerArg1 = callerArg1;                   /* restored unchanged */
    out.callerArg2 = callerArg2;                   /* restored unchanged */
    out.cameraX = cameraMove.cameraX;              /* left behind by the camera call */
    out.scrollObject = scrollObject;               /* restored unchanged */
    out.statusFlags = statusFlags | SCROLL_ARRIVED_FLAG;
    return out;
}

Next battle_scrollTickStepOrStop_80313FC(void) {
    battle_scrollTickResult res = battle_scrollTickStepOrStop(R0, R1, R2, R5, R12);
    R0 = res.scrollInput;
    R1 = res.callerArg1;
    R2 = res.callerArg2;
    R3 = res.cameraX;
    R5 = res.scrollObject;
    R12 = res.statusFlags;
    RETURN_TO_CALLER();
}

/* ── camera_edgeScrollTwoPass_8031420 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 has no typed C interface yet */
static inline u32 call_sub_8031136(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_applyShakeOffsetAndProject_8031136);
    return R0;
}

typedef struct { u32 r0, r4, r6, r7, r8, r9; } call_sub_8030E14_result;
/* register form: generated wrapper: battleObject_segmentHitTestOffset_8030E14 has no typed C interface yet */
static inline call_sub_8030E14_result call_sub_8030E14(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_segmentHitTestOffset_8030E14);
    return (call_sub_8030E14_result){ R0, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool v; } call_camera_moveByDelta_80310B0_result;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result call_camera_moveByDelta_80310B0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result){ R3, R4, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r4, r6, r7, r8, r9; } call_sub_8030F04_result;
/* register form: generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 has no typed C interface yet */
static inline call_sub_8030F04_result call_sub_8030F04(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runTextboxUpdateAndSetStateBit1_8030F04);
    return (call_sub_8030F04_result){ R1, R4, R6, R7, R8, R9 };
}

/* Camera edge-scroll driver (camera_edgeScrollTwoPass_8031420).
 *
 * Scrolls the camera off the edge of one map and into the next, in two passes.
 * Each pass re-anchors the camera with battleObject_applyShakeOffsetAndProject_8031136, asks for a scroll delta
 * (battleObject_segmentHitTestOffset_8030E14 for the first pass, battle_runTextboxUpdateAndSetStateBit1_8030F04 for the second), applies it
 * with camera_moveByDelta_80310B0, and folds the move's status flag (r3) into
 * the caller's r12 accumulator: bit 0 from the first pass, bit 1 from the
 * second. If the first move reports status 1 the routine returns immediately
 * and skips the second pass.
 *
 * r0/r1/r2/r5 are preserved across the whole routine (the original saves and
 * pops them); r3 ends up holding the last move's status flag. r4/r6 and the
 * condition flags are scratch.
 */

/* Everything the routine leaves behind: r0/r1/r2/r5 unchanged from entry,
 * r3 = status of the last camera move, r12 = accumulated status bits. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
    u32 r12;
} EdgeScrollResult;

static EdgeScrollResult camera_edge_scroll(u32 r0, u32 r1, u32 r2, u32 r5, u32 r12)
{
    EdgeScrollResult out;

    /* Pass 1: re-anchor, then request a scroll with extents
     * (x = -1, y = -1, width 0x20, height 0, layer 0) and apply it. */
    u32 anchor = call_sub_8031136(r0, r5);
    call_sub_8030E14_result delta0 =
        call_sub_8030E14(anchor, -1, -1, 0x20, 0, 0);
    call_camera_moveByDelta_80310B0_result move0 =
        call_camera_moveByDelta_80310B0(delta0.r0, 0);

    r12 |= move0.r3;

    out.r0 = r0;
    out.r1 = r1;
    out.r2 = r2;
    out.r5 = r5;
    out.r3 = move0.r3;
    out.r12 = r12;

    /* Status 1 after the first move: the scroll is complete, stop here. */
    if (move0.r3 == 1)
        return out;

    /* Pass 2: re-anchor again, then request the opposite scroll
     * (x = 0x20, y = 0, width -1, height -1, layer 0) and apply it. */
    anchor = call_sub_8031136(r0, r5);
    call_sub_8030F04_result delta1 =
        call_sub_8030F04(anchor, 0x20, 0, -1, -1, 0);
    call_camera_moveByDelta_80310B0_result move1 =
        call_camera_moveByDelta_80310B0(0, delta1.r1);

    out.r3 = move1.r3;
    out.r12 = r12 | (move1.r3 << 1);
    return out;
}

/* camera_edgeScrollTwoPass_8031420(r0, r5 = camera anchor, r12 = status accumulator)
 *   -> r0 r1 r2 r5 unchanged, r3 = last move status, r12 = accumulated bits */
Next camera_edgeScrollTwoPass_8031420(void) {
    EdgeScrollResult out = camera_edge_scroll(R0, R1, R2, R5, R12);
    R0 = out.r0;
    R1 = out.r1;
    R2 = out.r2;
    R3 = out.r3;
    R5 = out.r5;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battle_camScrollTwoPass_8031478 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_scrollAccumulateStep_8031176 has no typed C interface yet */
static inline u32 call_sub_8031176(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_scrollAccumulateStep_8031176);
    return R0;
}

typedef struct { u32 r0, r4, r6, r7, r8, r9; } call_sub_8030E8C_result;
/* register form: generated wrapper: camera_computeScrollDelta_8030E8C has no typed C interface yet */
static inline call_sub_8030E8C_result call_sub_8030E8C(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(camera_computeScrollDelta_8030E8C);
    return (call_sub_8030E8C_result){ R0, R4, R6, R7, R8, R9 };
}

typedef struct { u32 r3, r4, r6; bool v; } call_camera_moveByDelta_80310B0_result_sub_8031478;
/* register form: generated wrapper: camera_moveByDelta_80310B0 has no typed C interface yet */
static inline call_camera_moveByDelta_80310B0_result_sub_8031478 call_camera_moveByDelta_80310B0_sub_8031478(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_moveByDelta_80310B0);
    return (call_camera_moveByDelta_80310B0_result_sub_8031478){ R3, R4, R6, OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battleObject_applyShakeOffsetAndProject_8031136 has no typed C interface yet */
static inline u32 call_sub_8031136_sub_8031478(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_applyShakeOffsetAndProject_8031136);
    return R0;
}

typedef struct { u32 r1, r4, r6, r7, r8, r9; } call_sub_8030F04_result_sub_8031478;
/* register form: generated wrapper: battle_runTextboxUpdateAndSetStateBit1_8030F04 has no typed C interface yet */
static inline call_sub_8030F04_result_sub_8031478 call_sub_8030F04_sub_8031478(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_runTextboxUpdateAndSetStateBit1_8030F04);
    return (call_sub_8030F04_result_sub_8031478){ R1, R4, R6, R7, R8, R9 };
}

/* Two-pass camera scroll used during battle transitions.
 * Pass 1 nudges the camera horizontally; pass 2 (only if horizontal delta != 1)
 * nudges vertically. r12 accumulates a bitmask of both deltas. */

typedef struct { u32 r3; u32 r12; } cam_scroll_result_t;

static cam_scroll_result_t two_pass_cam_scroll(u32 r0, u32 r5, u32 r12_in) {
    /* Pass 1: adjust battle objects, then nudge camera horizontally (dy = 0). */
    u32 r0a = call_sub_8031176(r0, r5);
    call_sub_8030E8C_result e8c = call_sub_8030E8C(r0a, 0x20, 0x20, 0, 0x20, 0);
    call_camera_moveByDelta_80310B0_result_sub_8031478 cam1 =
        call_camera_moveByDelta_80310B0_sub_8031478(e8c.r0, 0);

    /* Fold horizontal delta (shift 0) into the accumulated mask. */
    u32 r12 = r12_in | cam1.r3;

    /* If the camera shifted by exactly one unit horizontally, skip vertical pass. */
    if (cam1.r3 == 1)
        return (cam_scroll_result_t){ .r3 = cam1.r3, .r12 = r12 };

    /* Pass 2: adjust objects in reverse, then nudge camera vertically (dx = 0). */
    u32 r0b = call_sub_8031136_sub_8031478(r0, r5);
    call_sub_8030F04_result_sub_8031478 f04 =
        call_sub_8030F04_sub_8031478(r0b, 0x20, 0, 0 - 1, 0 - 1, 0);
    call_camera_moveByDelta_80310B0_result_sub_8031478 cam2 =
        call_camera_moveByDelta_80310B0_sub_8031478(0, f04.r1);

    /* Fold vertical delta (shift 1) into the mask. */
    r12 |= (cam2.r3 << 1);

    return (cam_scroll_result_t){ .r3 = cam2.r3, .r12 = r12 };
}

/* battle_camScrollTwoPass_8031478(r0, r5, r12) -> r0 r1 r2 r3 r5 r12
 * r0, r1, r2, r5 are preserved (saved/restored via stack in the original).
 * r3, r12 are computed by the two-pass scroll. */
Next battle_camScrollTwoPass_8031478(void) {
    /* register form: preserve r0-r2,r5 across wrapper calls that clobber them */
    u32 s0 = R0, s1 = R1, s2 = R2, s5 = R5;
    cam_scroll_result_t res = two_pass_cam_scroll(s0, s5, R12);
    R0 = s0, R1 = s1, R2 = s2, R5 = s5, R3 = res.r3, R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── math_pointCrossHalfPlaneTest_8031594 ── */
/* Results of the half-plane test: the verdict plus the intermediate values the caller reads back. */
struct HalfPlaneTest {
    u32 inside;      /* 1 if the signed sum is negative, else 0 */
    u32 cross;       /* line_q*line_r - line_p*line_s */
    u32 dot;         /* x*(line_s - line_r) + y*(line_p - line_q) */
    u32 y_term;      /* y*(line_p - line_q) */
    u32 span_s_r;    /* line_s - line_r */
    u32 span_p_q;    /* line_p - line_q */
};

/* Tests a point (x first, then y) against the line described by
 * (line_p, line_q, line_r, line_s). The point is inside when the sum of the
 * cross term and the dot term is negative. */
static struct HalfPlaneTest half_plane_test(const u32 *point, u32 line_p, u32 line_q,
                                            u32 line_r, u32 line_s) {
    struct HalfPlaneTest test;

    test.span_s_r = line_s - line_r;
    test.span_p_q = line_p - line_q;
    test.cross = line_q * line_r - line_p * line_s;

    u32 x = point[0];
    u32 y = point[1];
    test.y_term = y * test.span_p_q;
    test.dot = x * test.span_s_r + test.y_term;

    /* The sign of the sum decides which side of the line the point is on. */
    test.inside = ((s32)(test.cross + test.dot) < 0) ? 1 : 0;
    return test;
}

/* math_pointCrossHalfPlaneTest_8031594(r0 = point, r2, r3, r4, r5) -> r0, r2, r3, r4, r6, r7 */
Next math_pointCrossHalfPlaneTest_8031594(void) {
    struct HalfPlaneTest t = half_plane_test(G(u32, R0), R2, R3, R4, R5);
    R0 = t.inside;
    R2 = t.cross;
    R3 = t.dot;
    R4 = t.y_term;
    R6 = t.span_s_r;
    R7 = t.span_p_q;
    RETURN_TO_CALLER();
}

/* ── math_pointLeftOfLineTest_80315DC ── */
/* Result of the point-versus-line test, one field per output register of the original. */
typedef struct {
    u32 leftOfLine;  /* r0: 1 if the point lies left of the line, else 0 */
    u32 cross;       /* r2: y1*x1 - y2*x2 */
    u32 dotTerm;     /* r3: px*dx + py*dy */
    u32 pyDy;        /* r4: py*dy, the last product left in r4 */
    u32 dx;          /* r6: x2 - x1 */
    u32 dy;          /* r7: y2 - y1 */
} PointLineTest;

/* Tests whether the point stored at pointAddr (px at +0, py at +4) lies left of
 * the line from (x1, y1) to (x2, y2). The sign of the test is taken as signed. */
static PointLineTest math_point_left_of_line(u32 pointAddr, u32 y2, u32 y1, u32 x1, u32 x2) {
    PointLineTest t;
    u32 px;
    u32 py;
    s32 sum;

    t.dx = x2 - x1;
    t.dy = y2 - y1;
    t.cross = y1 * x1 - y2 * x2;

    px = LD32(pointAddr);
    py = LD32(pointAddr + 4);
    t.pyDy = py * t.dy;
    t.dotTerm = px * t.dx + t.pyDy;

    sum = (s32)(t.cross + t.dotTerm);
    if (sum > 0)
        t.leftOfLine = 1;
    else
        t.leftOfLine = 0;
    return t;
}

/* math_pointLeftOfLineTest_80315DC(r0 = point ptr, r2 = y2, r3 = y1, r4 = x1, r5 = x2)
 *   -> r0 = left flag, r2 = cross, r3 = dot term, r4 = py*dy, r6 = dx, r7 = dy */
Next math_pointLeftOfLineTest_80315DC(void) {
    PointLineTest t = math_point_left_of_line(R0, R2, R3, R4, R5);
    R0 = t.leftOfLine;
    R2 = t.cross;
    R3 = t.dotTerm;
    R4 = t.pyDy;
    R6 = t.dx;
    R7 = t.dy;
    RETURN_TO_CALLER();
}

/* ── sub_8031600 ── */
enum {
    TEXT_COMMAND_SIZE = 4,
    TEXT_PRINTER_END_BYTE = 0xFE
};

/* Queue the command operand and mark the text printer idle. */
static void text_printer_queue_end_command(const u32 *command, u32 cursor,
                                          u16 *operand, u32 *next_cursor,
                                          u8 *first_marker, u8 *second_marker) {
    u32 entry = *command;

    *operand = entry;
    *next_cursor = cursor + TEXT_COMMAND_SIZE;
    *first_marker = TEXT_PRINTER_END_BYTE;
    *second_marker = TEXT_PRINTER_END_BYTE;
}

Next sub_8031600(void) {
    text_printer_queue_end_command(G(u32, R0), R0,
                                   G(u16, A_word_2011A24),
                                   G(u32, A_dword_2011A20),
                                   G(u8, A_byte_2011A26),
                                   G(u8, A_byte_2011A27));
    RETURN_TO_CALLER();
}

/* ── checkZCoordModifiers_8031612 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_getOWObjectGridCellIndex_80316F8_result_checkZCoordModifiers_8031612;
/* register form: generated wrapper: getOWObjectGridCellIndex_80316F8 has no typed C interface yet */
static inline call_getOWObjectGridCellIndex_80316F8_result_checkZCoordModifiers_8031612 call_getOWObjectGridCellIndex_80316F8_checkZCoordModifiers_8031612(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(getOWObjectGridCellIndex_80316F8);
    return (call_getOWObjectGridCellIndex_80316F8_result_checkZCoordModifiers_8031612){ R1, R3 };
}

typedef struct { u32 r2, r3; } call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612 call_findFirstEntryWithId_8030B1E_checkZCoordModifiers_8031612(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    return (call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612){ R2, R3 };
}

/* register form: The modifier handlers use the scan registers as arguments
 * and return multiple registers and flags directly to the caller. */
static void call_z_modifier_handler(u32 object, u32 cell, u32 entry,
                                    u32 modifier, u32 lastModifier, u32 type) {
    u32 offset = type * 4;
    u32 handler = LD32(A_dword_8031690 + offset);

    R0 = object;
    R1 = cell;
    R2 = entry;
    R3 = modifier;
    R4 = handler;
    R5 = A_dword_2011A20;
    R6 = offset;
    R7 = lastModifier;
    LR = 0x08031676;
    SET_FLAGS_ADD(A_dword_8031690, offset);
    GUEST_CALL_ADDR(handler);
}

/* register form: Preserve the saved registers across the indirect handler
 * and leave its variable register and flag results intact. */
static void check_z_coord_modifiers(u32 object) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    u32 saved8 = R8, saved9 = R9, saved12 = R12;
    u32 grid = A_dword_2011A20;

    ST32(A_dword_200F3D0, object);

    u32 cell = call_getOWObjectGridCellIndex_80316F8_checkZCoordModifiers_8031612(object, grid).r1;
    call_findFirstEntryWithId_8030B1E_result_checkZCoordModifiers_8031612 first =
        call_findFirstEntryWithId_8030B1E_checkZCoordModifiers_8031612(cell, grid);

    u32 entry = first.r2;
    u32 best = first.r3;
    u32 lastModifier = 0;
    u32 type = 0xFF;

    if (entry != 0) {
        best = 0;

        /* Choose the highest modifier at or below the object's height.
         * The last entry wins when heights are equal. */
        while (LD16(entry) == cell) {
            lastModifier = LD32(grid) + LD16(entry + 2);
            s32 height = (s32)LDS8(lastModifier);
            s32 objectHeight = (s32)LDS16(object + 0xA);

            if (objectHeight >= height &&
                (best == 0 || (s32)LDS8(best) <= height))
                best = lastModifier;

            entry += 4;
        }

        if (best != 0) {
            ST32(A_dword_2011A34, best);
            type = LD8(best + 3);
        }
    }

    if (type != 0xFF) {
        call_z_modifier_handler(object, cell, entry, best, lastModifier, type);
    } else {
        /* All no-handler paths end with an equal comparison. */
        R0 = 0;
        R1 = 0;
        R2 = entry;
        R3 = best;
        SET_FLAGS_CMP(0, 0);
    }

    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    R8 = saved8;
    R9 = saved9;
    R12 = saved12;
}

Next checkZCoordModifiers_8031612(void) {
    check_z_coord_modifiers(R0);
    RETURN_TO_CALLER();
}

/* ── battle_calcRelPosToTarget_803172E ── */
/* battle_calcRelPosToTarget_803172E: 0803172E-08031760 THUMB, bn6f asm03_0.s:25764
 * Writes the source object's position relative to the target, doubled, into the
 * block at A_dword_200F3E0: x, y, then the next x and next y (16 bytes apart at
 * offsets 0x0, 0x4, 0xC, 0x10). Each coordinate is the 16.16 fixed-point position
 * shifted down by 15 bits, minus the target's tile coordinate times 2.
 * Returns the block address, the source pointer, and the last value written. */
typedef struct {
    u32 r0;   /* block address (A_dword_200F3E0) */
    u32 r6;   /* source object pointer, passed through unchanged */
    u32 r7;   /* last value written (next y relative to target) */
} RelPosResult;

/* Fixed-point coordinate at addr, converted to whole units. */
static u32 read_coord_units(u32 addr) {
    return (u32)((s32)LD32(addr) >> 15);
}

static RelPosResult calc_rel_pos_to_target(u32 source, u32 target) {
    RelPosResult res;
    u32 block = A_dword_200F3E0;
    /* Target tile coordinates, doubled. */
    u32 target_x2 = LD32(target + 0xC) << 1;
    u32 target_y2 = LD32(target + 0x10) << 1;
    u32 value;

    /* Position x and y (offsets 0x0 and 0x4 of the source). */
    value = read_coord_units(source + 0x0) - target_x2;
    ST32(block + 0x0, value);
    value = read_coord_units(source + 0x4) - target_y2;
    ST32(block + 0x4, value);

    /* Next position x and y (offsets 0xC and 0x10 of the source). */
    value = read_coord_units(source + 0xC) - target_x2;
    ST32(block + 0xC, value);
    value = read_coord_units(source + 0x10) - target_y2;
    ST32(block + 0x10, value);

    res.r0 = block;
    res.r6 = source;
    res.r7 = value;
    return res;
}

/* battle_calcRelPosToTarget_803172E(r0 = source object, r5 = target object) -> r0, r6, r7 */
Next battle_calcRelPosToTarget_803172E(void) {
    RelPosResult res = calc_rel_pos_to_target(R0, R5);
    R0 = res.r0;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── table_GetCurrentEntryHeader_8031760 ── */
/* Result registers of table_GetCurrentEntryHeader_8031760. */
typedef struct {
    s32 signed_byte0;   /* r0: header byte 0, sign-extended */
    u32 byte2;          /* r1: header byte 2 when selector == 1, else 0 */
    u32 header_ptr;     /* r2: current entry header address */
    u32 byte1;          /* r3: header byte 1 */
    u32 table_base;     /* r5: table base, dword_2011A20 */
} EntryHeaderRegs;

/* Reads the current entry header. selector == 1 also reads byte 2;
 * otherwise that field is 0. */
static EntryHeaderRegs get_current_entry_header(u32 selector) {
    EntryHeaderRegs regs;

    regs.table_base = A_dword_2011A20;
    /* Header pointer lives at dword_2011A34, i.e. table_base + 0x14. */
    regs.header_ptr = dword_2011A34;
    regs.signed_byte0 = LDS8(regs.header_ptr);

    if (selector == 1)
        regs.byte2 = LD8(regs.header_ptr + 2);
    else
        regs.byte2 = 0;

    regs.byte1 = LD8(regs.header_ptr + 1);
    return regs;
}

/* table_GetCurrentEntryHeader_8031760(r0 = selector, lr) -> r0 r1 r2 r3 r5 */
Next table_GetCurrentEntryHeader_8031760(void) {
    EntryHeaderRegs regs = get_current_entry_header(R0);

    R0 = (u32)regs.signed_byte0;
    R1 = regs.byte2;
    R2 = regs.header_ptr;
    R3 = regs.byte1;
    R5 = regs.table_base;
    RETURN_TO_CALLER();
}

/* ── textbox_sumCursorEntryHeader_80317C2 ── */
/* Fixed parameters of the cursor blink step: the blink period and the two step lengths. */
enum {
    CURSOR_BLINK_PERIOD_textbox_sumCursorEntryHeader_80317C2 = 0x10,
    CURSOR_BLINK_ON_FRAMES = 8,
    CURSOR_BLINK_OFF_FRAMES = 8,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 rel_pos; } call_battle_calcRelPosToTarget_803172E_result_sub_80317C2;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_sub_80317C2 call_battle_calcRelPosToTarget_803172E_sub_80317C2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_sub_80317C2){ R0 };
}

typedef struct { u32 advance, blink_timer, blink_frame, blink_length; } call_textbox_computeCursorBlinkAdvance_80315B8_result;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result call_textbox_computeCursorBlinkAdvance_80315B8(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result){ R0, R4, R6, R7 };
}

typedef struct { u32 first_byte, second_byte, third_byte, entry_pointer, entry_offset; } call_table_GetCurrentEntryHeader_8031760_result_sub_80317C2;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result_sub_80317C2 call_table_GetCurrentEntryHeader_8031760_sub_80317C2(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result_sub_80317C2){ R0, R1, R2, R3, R5 };
}

/* Sum of the two values returned by the table lookup, plus the operands
 * (the adapter needs them to set N/Z/C/V the way the original ADDS does). */
typedef struct {
    u32 sum;
    u32 lhs;
    u32 rhs;
} EntrySumResult;

/* Finds the target's relative position, computes the cursor blink step from it,
 * then adds the first two bytes of the current table entry header. */
static EntrySumResult compute_cursor_entry_sum(u32 target, u32 slot) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_sub_80317C2(target, slot).rel_pos;

    /* The blink step is advanced with the fixed cursor blink parameters. */
    u32 blink_step = call_textbox_computeCursorBlinkAdvance_80315B8(rel_pos, 0, CURSOR_BLINK_PERIOD_textbox_sumCursorEntryHeader_80317C2, CURSOR_BLINK_ON_FRAMES, CURSOR_BLINK_OFF_FRAMES).advance;

    call_table_GetCurrentEntryHeader_8031760_result_sub_80317C2 header =
        call_table_GetCurrentEntryHeader_8031760_sub_80317C2(blink_step);

    EntrySumResult result;
    result.lhs = header.first_byte;
    result.rhs = header.second_byte;
    result.sum = result.lhs + result.rhs;
    return result;
}

/* textbox_sumCursorEntryHeader_80317C2(r0 = target, r5 = slot) -> r0 = sum, r1 = 0.
 * Flags: N/Z from the final MOV of r1 = 0, C/V from the add.
 * r2/r3 are left as the table lookup left them. */
Next textbox_sumCursorEntryHeader_80317C2(void) {
    EntrySumResult res = compute_cursor_entry_sum(R0, R5);
    R0 = res.sum;
    SET_FLAGS_ADD(res.lhs, res.rhs);
    SET_FLAGS_NZ(0);
    R1 = 0;
    RETURN_TO_CALLER();
}

/* ── table_GetCurrentEntryColumnCount_80317FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 base_size;   /* header field 0: signed count at +0 */
    u32 extra_size;  /* header field 1: byte at +1 */
    u32 aux_a;       /* other header output, unused here */
    u32 aux_b;       /* other header output, unused here */
    u32 aux_c;       /* other header output, unused here */
} call_table_GetCurrentEntryHeader_8031760_result_table_GetCurrentEntryColumnCount_80317FA;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result_table_GetCurrentEntryColumnCount_80317FA call_table_GetCurrentEntryHeader_8031760_table_GetCurrentEntryColumnCount_80317FA(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result_table_GetCurrentEntryColumnCount_80317FA){ R0, R1, R2, R3, R5 };
}

/* Sum of the two fields returned by table_GetCurrentEntryHeader_8031760, with the
 * operands kept so the adapter can set the C and V flags from the add. */
typedef struct {
    u32 sum;
    u32 first;
    u32 second;
} ColumnCountSum;

static ColumnCountSum column_count_sum(void) {
    call_table_GetCurrentEntryHeader_8031760_result_table_GetCurrentEntryColumnCount_80317FA header =
        call_table_GetCurrentEntryHeader_8031760_table_GetCurrentEntryColumnCount_80317FA(1);
    ColumnCountSum result;
    result.first = header.base_size;
    result.second = header.extra_size;
    result.sum = result.first + result.second;
    return result;
}

/* table_GetCurrentEntryColumnCount_80317FA: returns the column count for the current
 * entry header (header field 0 plus field 1). The second output register is always
 * left as 0. The final flags are N/Z from that 0 (Z set, N clear); C and V are those
 * of the add. */
Next table_GetCurrentEntryColumnCount_80317FA(void) {
    ColumnCountSum s = column_count_sum();
    R0 = s.sum;
    R1 = 0;
    SET_FLAGS_ADD(s.first, s.second);
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── battle_calcPanelDistance_803182A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6, r7; } call_battle_calcRelPosToTarget_803172E_result_battle_calcPanelDistance_803182A;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_calcPanelDistance_803182A call_battle_calcRelPosToTarget_803172E_battle_calcPanelDistance_803182A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_calcPanelDistance_803182A){ R0, R6, R7 };
}

typedef struct { u32 r0, r1, r3, r5; } call_table_GetCurrentEntryHeader_8031760_result_battle_calcPanelDistance_803182A;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result_battle_calcPanelDistance_803182A call_table_GetCurrentEntryHeader_8031760_battle_calcPanelDistance_803182A(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result_battle_calcPanelDistance_803182A){ R0, R1, R3, R5 };
}

/* battle_calcPanelDistance_803182A: 0803182A-08031852 THUMB, bn6f asm03_0.s:25936 */

/* Thumb shift-by-register uses the low byte of the shift register, and shifts
 * of 32 or more saturate (ASR fills with the sign bit, LSR yields zero). */
static u32 asr_by_reg_battle_calcPanelDistance_803182A(u32 value, u32 shift) {
    if (shift == 0)
        return value;
    if (shift >= 32)
        return (value & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    return (s32)value >> shift;
}

static u32 lsr_by_reg_battle_calcPanelDistance_803182A(u32 value, u32 shift) {
    if (shift == 0)
        return value;
    if (shift >= 32)
        return 0u;
    return value >> shift;
}

/* Results of battle_calcPanelDistance_803182A, plus the operands of a CMP whose
 * C and V match the original's final flags. */
struct PanelDistanceResult {
    u32 value;        /* r0 */
    u32 shifted;      /* r1: 2 >> shift; its N and Z are the final N and Z */
    u32 loaded;       /* r2: *saved_ptr >> shift */
    u32 flags_cmp_a;  /* CMP operands giving C and V (see below) */
    u32 flags_cmp_b;
};

static struct PanelDistanceResult calc_panel_distance(u32 r0_in, u32 r5_in) {
    struct PanelDistanceResult out;
    call_table_GetCurrentEntryHeader_8031760_result_battle_calcPanelDistance_803182A entry;
    u32 saved_ptr, shift, width, diff, doubled, loaded, sum;
    u32 carry, overflow;

    /* Pointer to a stored value, kept across the second call. */
    saved_ptr = call_battle_calcRelPosToTarget_803172E_battle_calcPanelDistance_803182A(r0_in, r5_in).r0;

    entry = call_table_GetCurrentEntryHeader_8031760_battle_calcPanelDistance_803182A(1);
    shift = entry.r3 & 0xFF;

    /* (entry.r0 + entry.r1) - (8 >> shift), doubled */
    width = asr_by_reg_battle_calcPanelDistance_803182A(8, shift);
    diff = (entry.r0 + entry.r1) - width;
    doubled = diff << 1;

    /* Add the shifted stored value, then halve with an arithmetic shift. */
    loaded = asr_by_reg_battle_calcPanelDistance_803182A(LD32(saved_ptr), shift);
    sum = doubled + loaded;
    out.value = (s32)sum >> 1;
    out.shifted = lsr_by_reg_battle_calcPanelDistance_803182A(2, shift);
    out.loaded = loaded;

    /* V comes from the ADD that produced sum (signed overflow). */
    overflow = ((doubled ^ sum) & (loaded ^ sum)) >> 31;

    /* C comes from the last instruction that sets it: LSR by register,
     * or the ASR #1 if the shift is zero (its carry is bit 0 of sum). */
    if (shift == 0)
        carry = sum & 1u;
    else if (shift > 32)
        carry = 0u;
    else
        carry = (2u >> (shift - 1)) & 1u;

    /* Choose CMP operands that set C = carry and V = overflow.
     * N and Z are overwritten by the adapter's SET_FLAGS_NZ. */
    if (overflow) {
        out.flags_cmp_a = carry ? 0x80000000u : 0x7FFFFFFFu;
        out.flags_cmp_b = carry ? 1u : 0xFFFFFFFFu;
    } else {
        out.flags_cmp_a = carry;
        out.flags_cmp_b = carry ? 0u : 1u;
    }
    return out;
}

Next battle_calcPanelDistance_803182A(void) {
    struct PanelDistanceResult d = calc_panel_distance(R0, R5);
    R0 = d.value;
    R1 = d.shifted;
    R2 = d.loaded;
    SET_FLAGS_CMP(d.flags_cmp_a, d.flags_cmp_b);  /* sets C and V */
    SET_FLAGS_NZ(R1);                             /* sets N and Z; must leave C and V alone */
    RETURN_TO_CALLER();
}

/* ── battle_calcDistPanelBetween_8031852 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6, r7; } call_battle_calcRelPosToTarget_803172E_result_battle_calcDistPanelBetween_8031852;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_calcDistPanelBetween_8031852 call_battle_calcRelPosToTarget_803172E_battle_calcDistPanelBetween_8031852(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_calcDistPanelBetween_8031852){ R0, R6, R7 };
}

typedef struct { u32 r0, r1, r3, r5; } call_table_GetCurrentEntryHeader_8031760_result;
/* register form: generated wrapper: table_GetCurrentEntryHeader_8031760 has no typed C interface yet */
static inline call_table_GetCurrentEntryHeader_8031760_result call_table_GetCurrentEntryHeader_8031760(u32 r0) {
    R0 = r0;
    GUEST_CALL(table_GetCurrentEntryHeader_8031760);
    return (call_table_GetCurrentEntryHeader_8031760_result){ R0, R1, R3, R5 };
}

/* battle_calcDistPanelBetween_8031852: 08031852-08031874 THUMB, bn6f asm03_0.s:25962
 *   inputs:  r0 r5 lr
 *   outputs: nz c v r0 r1 r2 r3 lr
 *   clobbers (unused by callers): r5 r6 r7
 *   preserved: -
 *
 * Half the distance between two panels:
 *   ((entry.r0 + entry.r1) * 2 - (table_word >> shift)) >> 1
 * where relPos comes from battle_calcRelPosToTarget, table_word = [relPos + 4],
 * entry comes from table_GetCurrentEntryHeader(1), and shift = entry.r3 & 0xFF.
 * Returns r1 = 2 >> shift (logical). The flags are N/Z from r1, C from the last
 * shift, and V from the subtraction. No listed macro sets C and V alone, so the
 * adapter sets them with SET_FLAGS_CMP on operands chosen to give the same C and V,
 * then sets N/Z from r1 (assumes SET_FLAGS_NZ leaves C and V unchanged).
 */

typedef struct {
    u32 r0;      /* result: half the difference */
    u32 r1;      /* 2 >> shift */
    u32 r2;      /* table word arithmetically shifted by shift */
    u32 flagA;   /* SET_FLAGS_CMP operands giving C and V (N/Z are set later from r1) */
    u32 flagB;
} DistPanelResult;

/* ARM ASR by register: amounts of 32 or more fill with the sign bit. */
static u32 asr_by_reg(u32 value, u32 amount) {
    return (s32)value >> (amount > 31 ? 31 : amount);
}

/* ARM LSR by register: amounts of 32 or more give zero. */
static u32 lsr_by_reg(u32 value, u32 amount) {
    return amount > 31 ? 0 : value >> amount;
}

static DistPanelResult calc_dist_panel_between(u32 relArg, u32 r5) {
    DistPanelResult res;
    call_table_GetCurrentEntryHeader_8031760_result entry;
    u32 relPos, shift, doubled, scaled, diff;
    bool overflow, carry;

    relPos = call_battle_calcRelPosToTarget_803172E_battle_calcDistPanelBetween_8031852(relArg, r5).r0;
    entry = call_table_GetCurrentEntryHeader_8031760(1);

    shift = entry.r3 & 0xFF;
    doubled = (entry.r0 + entry.r1) << 1;
    scaled = asr_by_reg(LD32(relPos + 4), shift);
    diff = doubled - scaled;

    /* V from the subtraction: signed overflow of doubled - scaled. */
    overflow = (((doubled ^ scaled) & (doubled ^ diff)) >> 31) != 0;

    /* C from the LSR by register; a zero shift keeps the carry left by ASR #1. */
    if (shift == 0)
        carry = (diff & 1) != 0;
    else
        carry = shift <= 32 && ((2u >> (shift - 1)) & 1) != 0;

    res.r0 = (s32)diff >> 1;
    res.r1 = lsr_by_reg(2, shift);
    res.r2 = scaled;

    /* CMP operands whose flags give C = carry and V = overflow. */
    if (overflow) {
        res.flagA = carry ? 0x80000000u : 0x7FFFFFFFu;
        res.flagB = carry ? 1u : 0xFFFFFFFFu;
    } else {
        res.flagA = carry ? 1u : 0u;
        res.flagB = carry ? 0u : 1u;
    }
    return res;
}

Next battle_calcDistPanelBetween_8031852(void) {
    DistPanelResult res = calc_dist_panel_between(R0, R5);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_CMP(res.flagA, res.flagB);
    SET_FLAGS_NZ(res.r1);
    RETURN_TO_CALLER();
}

/* ── chatbox_loadScriptWordAndResetScroll_803189C ── */
enum {
    CHATBOX_SCRIPT_WORD_SIZE = 4,
    CHATBOX_SCROLL_RESET = 0xFE
};

/* Latch the low halfword of the next script word and reset both scroll positions. */
static void chatbox_loadScriptWordAndResetScroll(const u32 *scriptWord, u32 scriptPtr,
                                                u8 *secondScrollPosition) {
    word_2013944 = *scriptWord;
    dword_2013940 = scriptPtr + CHATBOX_SCRIPT_WORD_SIZE;
    byte_2013946 = CHATBOX_SCROLL_RESET;
    *secondScrollPosition = CHATBOX_SCROLL_RESET;
}

/* chatbox_loadScriptWordAndResetScroll_803189C(r0 = script pointer) */
Next chatbox_loadScriptWordAndResetScroll_803189C(void) {
    chatbox_loadScriptWordAndResetScroll(G(u32, R0), R0, G(u8, A_byte_2013947));
    RETURN_TO_CALLER();
}

/* ── battle_aiIndexToActorCount_8031980 ── */
/* Actor counts for an AI sub-state. */
enum {
    ACTOR_COUNT_AI_SUBSTATE_ONE = 3,   /* AI index 1 */
    ACTOR_COUNT_AI_SUBSTATE_OTHER = 2, /* every other AI index */
};

/* battle_aiIndexToActorCount_8031980: maps an AI index to an actor count.
 * Returns 3 when the index is 1, otherwise 2. */
static u32 actor_count_for_ai_index(u32 aiIndex) {
    if (aiIndex == 1)
        return ACTOR_COUNT_AI_SUBSTATE_ONE;
    return ACTOR_COUNT_AI_SUBSTATE_OTHER;
}

/* battle_aiIndexToActorCount_8031980(r0 = aiIndex) -> r0 = actor count, r5 = &dword_2013940.
 * Flags: C and V come from cmp r0, #1; N and Z come from the final MOV of the result. */
Next battle_aiIndexToActorCount_8031980(void) {
    u32 aiIndex = R0;
    R0 = actor_count_for_ai_index(aiIndex);
    SET_FLAGS_CMP(aiIndex, 1);   /* the cmp r0, #1 sets C and V (its N/Z are overwritten below) */
    SET_FLAGS_NZ(R0);            /* the MOV of the result sets N and Z only */
    R5 = A_dword_2013940;
    RETURN_TO_CALLER();
}

/* ── battle_aiActorCountForTargetSide ── */
/* Directed edge of the half-plane test that splits the target's position into two sides. */
enum {
    AI_SIDE_EDGE_START_X = 4,
    AI_SIDE_EDGE_START_Y = 4,
    AI_SIDE_EDGE_END_X = 0,
    AI_SIDE_EDGE_END_Y = 0x10,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPos; } call_battle_calcRelPosToTarget_803172E_result_battle_aiActorCountForTargetSide;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_aiActorCountForTargetSide call_battle_calcRelPosToTarget_803172E_battle_aiActorCountForTargetSide(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_aiActorCountForTargetSide){ R0 };
}

typedef struct { u32 side, scratch1, scratch2, scratch3, scratch4, scratch5; } call_math_pointCrossHalfPlaneTest_8031594_result_battle_aiActorCountForTargetSide;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result_battle_aiActorCountForTargetSide call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountForTargetSide(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result_battle_aiActorCountForTargetSide){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 actorCount, clobberedInput; bool z, n, c, v; } call_battle_aiIndexToActorCount_8031980_result_battle_aiActorCountForTargetSide;
/* register form: generated wrapper: battle_aiIndexToActorCount_8031980 has no typed C interface yet */
static inline call_battle_aiIndexToActorCount_8031980_result_battle_aiActorCountForTargetSide call_battle_aiIndexToActorCount_8031980_battle_aiActorCountForTargetSide(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_aiIndexToActorCount_8031980);
    return (call_battle_aiIndexToActorCount_8031980_result_battle_aiActorCountForTargetSide){ R0, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Count the AI actors on the side where the target lies: take the target's position relative
 * to the actor, classify it with a half-plane test, and look up the actor count for the
 * resulting index. */
static u32 count_actors_on_target_side(u32 target, u32 actor) {
    u32 relPos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountForTargetSide(target, actor).relPos;
    u32 sideIndex = call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountForTargetSide(
        relPos,
        AI_SIDE_EDGE_START_X,
        AI_SIDE_EDGE_START_Y,
        AI_SIDE_EDGE_END_X,
        AI_SIDE_EDGE_END_Y).side;

    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountForTargetSide(sideIndex).actorCount;
}

/* battle_aiActorCountForTargetSide(r0 = target, r5 = actor) -> r0 = actor count */
Next battle_aiActorCountForTargetSide(void) {
    R0 = count_actors_on_target_side(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiActorCountByTargetSide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 rel_pos; } call_battle_calcRelPosToTarget_803172E_result_battle_aiActorCountByTargetSide;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_aiActorCountByTargetSide call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByTargetSide(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_aiActorCountByTargetSide){ R0 };
}

typedef struct { u32 side_index, scratch_a, scratch_b, scratch_c, scratch_d, scratch_e; } call_math_pointCrossHalfPlaneTest_8031594_result_battle_aiActorCountByTargetSide;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result_battle_aiActorCountByTargetSide call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountByTargetSide(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result_battle_aiActorCountByTargetSide){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 actor_count, leftover_arg; bool z, n, c, v; } call_battle_aiIndexToActorCount_8031980_result_battle_aiActorCountByTargetSide;
/* register form: generated wrapper: battle_aiIndexToActorCount_8031980 has no typed C interface yet */
static inline call_battle_aiIndexToActorCount_8031980_result_battle_aiActorCountByTargetSide call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByTargetSide(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_aiIndexToActorCount_8031980);
    return (call_battle_aiIndexToActorCount_8031980_result_battle_aiActorCountByTargetSide){ R0, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Rectangle-style limits passed to the half-plane test as its extra arguments. */
enum {
    HALF_PLANE_ARG_X_MIN = 0,
    HALF_PLANE_ARG_Y_MIN = 0x10,
    HALF_PLANE_ARG_X_MAX = 0xC,
    HALF_PLANE_ARG_Y_MAX = 0xC
};

/* AI query: work out where the target is relative to the acting object,
 * classify that offset with the half-plane test, and return the actor count
 * for the resulting index. */
static u32 count_actors_by_target_side(u32 target, u32 actor) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiActorCountByTargetSide(target, actor).rel_pos;

    u32 side_index = call_math_pointCrossHalfPlaneTest_8031594_battle_aiActorCountByTargetSide(
        rel_pos,
        HALF_PLANE_ARG_X_MIN,
        HALF_PLANE_ARG_Y_MIN,
        HALF_PLANE_ARG_X_MAX,
        HALF_PLANE_ARG_Y_MAX).side_index;

    return call_battle_aiIndexToActorCount_8031980_battle_aiActorCountByTargetSide(side_index).actor_count;
}

/* battle_aiActorCountByTargetSide: target and acting object come in as the first two arguments, actor count goes out */
Next battle_aiActorCountByTargetSide(void) {
    R0 = count_actors_by_target_side(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiTargetInRangeActorCount ── */
/* Panel-rectangle check size (width and height passed to the hit test). */
enum { AI_RANGE_RECT_SIZE = 0x10 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 rel_pos; } call_battle_calcRelPosToTarget_803172E_result_battle_aiTargetInRangeActorCount;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_aiTargetInRangeActorCount call_battle_calcRelPosToTarget_803172E_battle_aiTargetInRangeActorCount(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_aiTargetInRangeActorCount){ R0 };
}

typedef struct { u32 hit, x_out, width_out, height_out, col_out, row_out; } call_battleObject_isHitByPanelRectangle_8031570_result;
/* register form: generated wrapper: battleObject_isHitByPanelRectangle_8031570 has no typed C interface yet */
static inline call_battleObject_isHitByPanelRectangle_8031570_result call_battleObject_isHitByPanelRectangle_8031570(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_isHitByPanelRectangle_8031570);
    return (call_battleObject_isHitByPanelRectangle_8031570_result){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 actor_count, aux; bool z, n, c, v; } call_battle_aiIndexToActorCount_8031980_result;
/* register form: generated wrapper: battle_aiIndexToActorCount_8031980 has no typed C interface yet */
static inline call_battle_aiIndexToActorCount_8031980_result call_battle_aiIndexToActorCount_8031980(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_aiIndexToActorCount_8031980);
    return (call_battle_aiIndexToActorCount_8031980_result){ R0, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Returns the actor count for the AI target when its panel-rectangle check hits.
 * The target and rel_pos_mode are forwarded unchanged into the relative-position calculation.
 * The rectangle check uses offset (0, 0) with an AI_RANGE_RECT_SIZE x AI_RANGE_RECT_SIZE size. */
static u32 ai_target_in_range_actor_count(u32 target, u32 rel_pos_mode) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiTargetInRangeActorCount(target, rel_pos_mode).rel_pos;
    u32 ai_index = call_battleObject_isHitByPanelRectangle_8031570(rel_pos, 0, AI_RANGE_RECT_SIZE, AI_RANGE_RECT_SIZE, 0).hit;
    return call_battle_aiIndexToActorCount_8031980(ai_index).actor_count;
}

/* battle_aiTargetInRangeActorCount(r0 = target, r5 = rel_pos_mode) -> r0 */
Next battle_aiTargetInRangeActorCount(void) {
    R0 = ai_target_in_range_actor_count(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_getChipLockColourOne_8031A5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 actor_count, aux_result; bool z, n, c, v; } call_battle_aiIndexToActorCount_8031980_result_battleObject_getChipLockColourOne_8031A5E;
/* register form: generated wrapper: battle_aiIndexToActorCount_8031980 has no typed C interface yet */
static inline call_battle_aiIndexToActorCount_8031980_result_battleObject_getChipLockColourOne_8031A5E call_battle_aiIndexToActorCount_8031980_battleObject_getChipLockColourOne_8031A5E(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_aiIndexToActorCount_8031980);
    return (call_battle_aiIndexToActorCount_8031980_result_battleObject_getChipLockColourOne_8031A5E){ R0, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_getChipLockColourOne_8031A5E: returns the chip-lockout palette
 * index for the locked state. It asks the AI index lookup for entry 1 and
 * returns that lookup's actor count unchanged (the original tail-returns the
 * callee's result). */
static u32 battleObject_getChipLockColourOne(void) {
    return call_battle_aiIndexToActorCount_8031980_battleObject_getChipLockColourOne_8031A5E(1).actor_count;
}

/* battleObject_getChipLockColourOne_8031A5E(lr) -> r0 */
Next battleObject_getChipLockColourOne_8031A5E(void) {
    R0 = battleObject_getChipLockColourOne();
    RETURN_TO_CALLER();
}

/* ── overworldObject55_ReadStreamEntry_8031A68 ── */
enum {
    STREAM_ENTRY_SIZE = sizeof(u32),
    STREAM_END_MARKER = 0xFE
};

/* Save the entry's low half, advance the stream, and reset both sentinels. */
static void read_stream_entry(u32 stream_addr, const u32 *stream,
                              u16 *last_value, u8 *first_marker,
                              u8 *second_marker) {
    u32 entry = *stream;
    *last_value = entry;
    dword_2013920 = stream_addr + STREAM_ENTRY_SIZE;
    *first_marker = STREAM_END_MARKER;
    *second_marker = STREAM_END_MARKER;
}

Next overworldObject55_ReadStreamEntry_8031A68(void) {
    read_stream_entry(R0, G(u32, R0), G(u16, A_word_2013924),
                      G(u8, A_byte_2013926), G(u8, A_byte_2013927));
    RETURN_TO_CALLER();
}

/* ── checkCoordinateTrigger_8031a7a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_getOWObjectGridCellIndex_80316F8_result;
/* register form: generated wrapper: getOWObjectGridCellIndex_80316F8 has no typed C interface yet */
static inline call_getOWObjectGridCellIndex_80316F8_result call_getOWObjectGridCellIndex_80316F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(getOWObjectGridCellIndex_80316F8);
    return (call_getOWObjectGridCellIndex_80316F8_result){ R1, R3 };
}

typedef struct { u32 r2; } call_findFirstEntryWithId_8030B1E_result_checkCoordinateTrigger_8031a7a;
/* register form: generated wrapper: findFirstEntryWithId_8030B1E has no typed C interface yet */
static inline call_findFirstEntryWithId_8030B1E_result_checkCoordinateTrigger_8031a7a call_findFirstEntryWithId_8030B1E_checkCoordinateTrigger_8031a7a(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(findFirstEntryWithId_8030B1E);
    return (call_findFirstEntryWithId_8030B1E_result_checkCoordinateTrigger_8031a7a){ R2 };
}

typedef struct { bool z, n; } call_TestEventFlag_result_checkCoordinateTrigger_8031a7a;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_checkCoordinateTrigger_8031a7a call_TestEventFlag_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_checkCoordinateTrigger_8031a7a){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

#define TRIGGER_X_OFFSET      0xA     /* s16 coordinate in the caller's position data that is range-checked */
#define TRIGGER_LAST_FLAGGED  0xE     /* results up to this one also need their event flag set */
#define TRIGGER_FLAG_BASE     0x16EF  /* event flag of result N is TRIGGER_FLAG_BASE + N */

typedef struct {
    u32 id;      /* trigger that fired, or 0 if none (or its event flag is clear) */
    u32 result;  /* what the trigger's shape test returned */
    u32 type;    /* the trigger's shape type */
} CoordinateTrigger;

/* register form: a call through a jump-table address, whose shape tests receive the
 * lookup state in fixed registers (r0-r7 and r12), which no typed wrapper covers.
 * A nonzero result means "hit". */
static u32 run_trigger_test(u32 handler, u32 coords, u32 cell, u32 entry, u32 width,
                            u32 triggers, u32 table_offset, u32 record, u32 type) {
    R0 = coords;
    R1 = cell;
    R2 = entry;
    R3 = width;
    R4 = handler;
    R5 = triggers;
    R6 = table_offset;
    R7 = record;
    R12 = type;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Find the first trigger in the grid cell under `coords` that the position hits. */
static CoordinateTrigger find_coordinate_trigger(u32 coords) {
    CoordinateTrigger trigger = { 0, 0, 0 };
    u32 cell, entry;

    dword_200F3D0 = coords;
    cell = call_getOWObjectGridCellIndex_80316F8(coords, A_dword_2013920).r1;
    entry = call_findFirstEntryWithId_8030B1E_checkCoordinateTrigger_8031a7a(cell, A_dword_2013920).r2;
    if (entry == 0)
        return trigger;

    /* entries are { u16 cell; u16 record offset }, grouped by cell */
    for (; LD16(entry) == cell; entry += 4) {
        u32 record = LD16(entry + 2) + dword_2013920;
        s32 start = LDS8(record);
        s32 position = LDS16(coords + TRIGGER_X_OFFSET);
        u32 width, type, table_offset, handler, result;

        if (position < start)
            continue;
        width = LD8(record + 2);
        if (position > (s32)(start + width))
            continue;

        /* run the shape test for this record's type */
        dword_2013934 = record;
        type = LD8(record + 3);
        table_offset = type * 4;
        handler = jt_8031B10[table_offset / sizeof(*jt_8031B10)];
        result = run_trigger_test(handler, coords, cell, entry, width,
                                  A_dword_2013920, table_offset, record, type);
        if (result == 0)
            continue;

        trigger.id = result;
        trigger.result = result;
        trigger.type = type;
        /* TestEventFlag: Z set when the flag is clear */
        if ((s32)result <= TRIGGER_LAST_FLAGGED &&
            call_TestEventFlag_checkCoordinateTrigger_8031a7a(result + TRIGGER_FLAG_BASE).z)
            trigger.id = 0;
        return trigger;
    }
    return trigger;
}

/* checkCoordinateTrigger_8031a7a(r0 = coords) -> r0 = trigger id, r1 = test result, r2 = type */
/* register form: the lookup and the trigger tests overwrite r4-r9 and r12, which must be
 * restored for the caller, and the original also returns the entry value of r8 in r3 */
Next checkCoordinateTrigger_8031a7a(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r12 = R12;

    CoordinateTrigger trigger = find_coordinate_trigger(R0);

    R0 = trigger.id;
    R1 = trigger.result;
    R2 = trigger.type;
    R3 = saved_r8;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── chatbox_getCursorBlinkState_8031B7C ── */
/* chatbox_getCursorBlinkState_8031B7C: 08031B7C-08031B94 THUMB, bn6f asm03_0.s:26408
 * Returns the blink state byte when mode == 1, else 0.
 * r5 always holds the chatbox state base (dword_2013920) on return. */
typedef struct {
    u32 blink_state;   /* r0 */
    u32 state_base;    /* r5 */
} ChatboxBlinkResult;

static ChatboxBlinkResult chatbox_getCursorBlinkState(u32 mode) {
    ChatboxBlinkResult result;

    result.state_base = A_dword_2013920;
    if (mode != 1) {
        result.blink_state = 0;
        return result;
    }
    /* Follow the state pointer stored at +0x14 and read the blink byte at +1. */
    u32 blink_state_ptr = dword_2013934;
    result.blink_state = LD8(blink_state_ptr + 1);
    return result;
}

/* chatbox_getCursorBlinkState_8031B7C(r0 = mode) -> r0, r5 */
Next chatbox_getCursorBlinkState_8031B7C(void) {
    ChatboxBlinkResult result = chatbox_getCursorBlinkState(R0);
    R0 = result.blink_state;
    R5 = result.state_base;
    RETURN_TO_CALLER();
}

/* ── battleObject_checkCollisionWithTarget_8031B9A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPos; } call_battle_calcRelPosToTarget_803172E_result;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result call_battle_calcRelPosToTarget_803172E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result){ R0 };
}

/* The first output is the half-plane side flag; the others are scratch values the caller ignores. */
typedef struct {
    u32 onNegativeSide;
    u32 edgeScratchA;
    u32 edgeScratchB;
    u32 pointScratchA;
    u32 pointScratchB;
    u32 pointScratchC;
} call_math_pointCrossHalfPlaneTest_8031594_result;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result call_math_pointCrossHalfPlaneTest_8031594(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result){ R0, R2, R3, R4, R6, R7 };
}

/* The first output is the blink state; the second is an auxiliary value left by the callee. */
typedef struct { u32 cursorBlinkState; u32 auxState; } call_chatbox_getCursorBlinkState_8031B7C_result;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result call_chatbox_getCursorBlinkState_8031B7C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result){ R0, R5 };
}

/* Half-plane test constants passed to math_pointCrossHalfPlaneTest_8031594
 * (values from the original's mov instructions; meanings not yet known). */
#define COLLISION_HALF_PLANE_R2  4
#define COLLISION_HALF_PLANE_R3  4
#define COLLISION_HALF_PLANE_R4  0
#define COLLISION_HALF_PLANE_R5  0x10

typedef struct {
    u32 cursorBlinkState;
    u32 auxState;
} CollisionResult;

/* Compute the target's relative position, test it against the half-plane,
 * then read the cursor blink state from the result. */
static CollisionResult battleObject_checkCollisionWithTarget(u32 object, u32 target) {
    u32 relPos = call_battle_calcRelPosToTarget_803172E(object, target).relPos;
    u32 halfPlaneResult = call_math_pointCrossHalfPlaneTest_8031594(
        relPos,
        COLLISION_HALF_PLANE_R2,
        COLLISION_HALF_PLANE_R3,
        COLLISION_HALF_PLANE_R4,
        COLLISION_HALF_PLANE_R5).onNegativeSide;
    call_chatbox_getCursorBlinkState_8031B7C_result blink =
        call_chatbox_getCursorBlinkState_8031B7C(halfPlaneResult);

    CollisionResult result;
    result.cursorBlinkState = blink.cursorBlinkState;
    result.auxState = blink.auxState;
    return result;
}

/* battleObject_checkCollisionWithTarget_8031B9A: r0 r5 -> r0 r5 */
Next battleObject_checkCollisionWithTarget_8031B9A(void) {
    CollisionResult result = battleObject_checkCollisionWithTarget(R0, R5);
    R0 = result.cursorBlinkState;
    R5 = result.auxState;
    RETURN_TO_CALLER();
}

/* ── text_setupTextboxAndStartPrint_8031BB2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relative_pos; } call_battle_calcRelPosToTarget_803172E_result_text_setupTextboxAndStartPrint_8031BB2;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_text_setupTextboxAndStartPrint_8031BB2 call_battle_calcRelPosToTarget_803172E_text_setupTextboxAndStartPrint_8031BB2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_text_setupTextboxAndStartPrint_8031BB2){ R0 };
}

typedef struct { u32 advance_flag, aux_a, aux_b, aux_c, aux_d, aux_e; } call_textbox_computeCursorBlinkAdvance_80315B8_result_text_setupTextboxAndStartPrint_8031BB2;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_text_setupTextboxAndStartPrint_8031BB2 call_textbox_computeCursorBlinkAdvance_80315B8_text_setupTextboxAndStartPrint_8031BB2(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_text_setupTextboxAndStartPrint_8031BB2){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blink_state, cursor_aux; } call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2 call_chatbox_getCursorBlinkState_8031B7C_text_setupTextboxAndStartPrint_8031BB2(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2){ R0, R5 };
}

/* Fixed parameters of the cursor-blink textbox print. The names describe the
 * first, second and fifth arguments of the blink-advance call; their exact
 * meaning is inferred from the call and should be confirmed against the game. */
enum {
    TEXTBOX_BLINK_WIDTH  = 8,     /* first fixed argument after the object position */
    TEXTBOX_BLINK_HEIGHT = 8,     /* second fixed argument */
    TEXTBOX_BLINK_LIMIT  = 0x10   /* last fixed argument */
};

/* Result of the two-value return: the final blink state and the auxiliary value
 * the original leaves in the second return register. */
typedef struct {
    u32 blink_state;
    u32 cursor_aux;
} TextboxSetupResult;

/* Locate the target relative to the object, start the cursor-blink textbox
 * print with fixed parameters, then query the chatbox blink state. */
static TextboxSetupResult setup_textbox_and_start_print(u32 object, u32 target) {
    call_battle_calcRelPosToTarget_803172E_result_text_setupTextboxAndStartPrint_8031BB2 relative =
        call_battle_calcRelPosToTarget_803172E_text_setupTextboxAndStartPrint_8031BB2(object, target);

    call_textbox_computeCursorBlinkAdvance_80315B8_result_text_setupTextboxAndStartPrint_8031BB2 advance =
        call_textbox_computeCursorBlinkAdvance_80315B8_text_setupTextboxAndStartPrint_8031BB2(
            relative.relative_pos, TEXTBOX_BLINK_WIDTH, TEXTBOX_BLINK_HEIGHT, 0, TEXTBOX_BLINK_LIMIT);

    call_chatbox_getCursorBlinkState_8031B7C_result_text_setupTextboxAndStartPrint_8031BB2 state =
        call_chatbox_getCursorBlinkState_8031B7C_text_setupTextboxAndStartPrint_8031BB2(advance.advance_flag);

    TextboxSetupResult result = { state.blink_state, state.cursor_aux };
    return result;
}

/* text_setupTextboxAndStartPrint_8031BB2: r0 r5 -> r0 r5 */
Next text_setupTextboxAndStartPrint_8031BB2(void) {
    TextboxSetupResult result = setup_textbox_and_start_print(R0, R5);
    R0 = result.blink_state;
    R5 = result.cursor_aux;
    RETURN_TO_CALLER();
}

/* ── textbox_StepAndRefreshWindow_8031BCA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPos; } call_battle_calcRelPosToTarget_803172E_result_textbox_StepAndRefreshWindow_8031BCA;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_textbox_StepAndRefreshWindow_8031BCA call_battle_calcRelPosToTarget_803172E_textbox_StepAndRefreshWindow_8031BCA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_textbox_StepAndRefreshWindow_8031BCA){ R0 };
}

typedef struct { u32 advance, scratch2, scratch3, scratch4, scratch6, scratch7; } call_textbox_computeCursorBlinkAdvance_80315B8_result_textbox_StepAndRefreshWindow_8031BCA;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_textbox_StepAndRefreshWindow_8031BCA call_textbox_computeCursorBlinkAdvance_80315B8_textbox_StepAndRefreshWindow_8031BCA(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_textbox_StepAndRefreshWindow_8031BCA){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blinkState, blinkExtra; } call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA call_chatbox_getCursorBlinkState_8031B7C_textbox_StepAndRefreshWindow_8031BCA(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA){ R0, R5 };
}

/* Blink advance parameters passed by the textbox refresh (meaning of the values not yet known). */
enum {
    CURSOR_BLINK_ADVANCE_RANGE = 0x10,
    CURSOR_BLINK_ADVANCE_STEP_A = 8,
    CURSOR_BLINK_ADVANCE_STEP_B = 8,
};

/* textbox_StepAndRefreshWindow_8031BCA: 08031BCA-08031BE2 THUMB, bn6f asm03_0.s:26471
 * Steps the textbox cursor: derive the battle target's relative position, advance the
 * cursor blink with fixed parameters, then read back the blink state.
 * Returns the blink state and the extra value the original leaves in r0 and r5. */
typedef struct {
    u32 blinkState;
    u32 blinkExtra;
} CursorRefreshResult;

static CursorRefreshResult textbox_stepAndRefreshWindow(u32 targetArg, u32 refArg) {
    CursorRefreshResult result;
    u32 relPos = call_battle_calcRelPosToTarget_803172E_textbox_StepAndRefreshWindow_8031BCA(targetArg, refArg).relPos;
    u32 blinkAdvance = call_textbox_computeCursorBlinkAdvance_80315B8_textbox_StepAndRefreshWindow_8031BCA(
        relPos, 0, CURSOR_BLINK_ADVANCE_RANGE, CURSOR_BLINK_ADVANCE_STEP_A, CURSOR_BLINK_ADVANCE_STEP_B).advance;
    call_chatbox_getCursorBlinkState_8031B7C_result_textbox_StepAndRefreshWindow_8031BCA state = call_chatbox_getCursorBlinkState_8031B7C_textbox_StepAndRefreshWindow_8031BCA(blinkAdvance);
    result.blinkState = state.blinkState;
    result.blinkExtra = state.blinkExtra;
    return result;
}

/* Thin adapter: r0 and r5 in, r0 and r5 out. */
Next textbox_StepAndRefreshWindow_8031BCA(void) {
    CursorRefreshResult res = textbox_stepAndRefreshWindow(R0, R5);
    R0 = res.blinkState;
    R5 = res.blinkExtra;
    RETURN_TO_CALLER();
}

/* ── battleObject_checkInAttackRange_08031BE2 ── */
/* Attack-range bounds for the half-plane test: the edge offset is 0, and the
 * width and extent are fixed. */
enum {
    ATTACK_RANGE_WIDTH = 0x10,
    ATTACK_RANGE_EXTENT = 0xC,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPosition; } call_battle_calcRelPosToTarget_803172E_result_battleObject_checkInAttackRange_08031BE2;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battleObject_checkInAttackRange_08031BE2 call_battle_calcRelPosToTarget_803172E_battleObject_checkInAttackRange_08031BE2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battleObject_checkInAttackRange_08031BE2){ R0 };
}

typedef struct { u32 halfPlaneSide, edgeX, edgeY, pointX, crossHi, crossLo; } call_math_pointCrossHalfPlaneTest_8031594_result_battleObject_checkInAttackRange_08031BE2;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result_battleObject_checkInAttackRange_08031BE2 call_math_pointCrossHalfPlaneTest_8031594_battleObject_checkInAttackRange_08031BE2(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result_battleObject_checkInAttackRange_08031BE2){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blinkState, extent; } call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2 call_chatbox_getCursorBlinkState_8031B7C_battleObject_checkInAttackRange_08031BE2(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2){ R0, R5 };
}

/* Result of the check: the blink state, and the extent value the lookup left behind. */
typedef struct {
    u32 blinkState;
    u32 extent;
} CheckInRangeResult;

/* Relative position of the battle object to its target, then a half-plane test
 * against fixed bounds (offset 0, width ATTACK_RANGE_WIDTH, extent ATTACK_RANGE_EXTENT),
 * then the chatbox cursor blink lookup on the test result. */
static CheckInRangeResult battleObject_checkInAttackRange(u32 battleObject, u32 target) {
    u32 relPos = call_battle_calcRelPosToTarget_803172E_battleObject_checkInAttackRange_08031BE2(battleObject, target).relPosition;
    u32 halfPlaneResult = call_math_pointCrossHalfPlaneTest_8031594_battleObject_checkInAttackRange_08031BE2(relPos, 0, ATTACK_RANGE_WIDTH, ATTACK_RANGE_EXTENT, ATTACK_RANGE_EXTENT).halfPlaneSide;
    call_chatbox_getCursorBlinkState_8031B7C_result_battleObject_checkInAttackRange_08031BE2 blink =
        call_chatbox_getCursorBlinkState_8031B7C_battleObject_checkInAttackRange_08031BE2(halfPlaneResult);

    CheckInRangeResult result;
    result.blinkState = blink.blinkState;
    result.extent = blink.extent;
    return result;
}

/* battleObject_checkInAttackRange_08031BE2(r0 = battleObject, r5 = target) -> r0, r5 */
Next battleObject_checkInAttackRange_08031BE2(void) {
    CheckInRangeResult result = battleObject_checkInAttackRange(R0, R5);
    R0 = result.blinkState;
    R5 = result.extent;
    RETURN_TO_CALLER();
}

/* ── battle_aiUpdate_8031BFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPos; } call_battle_calcRelPosToTarget_803172E_result_battle_aiUpdate_8031BFA;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_aiUpdate_8031BFA call_battle_calcRelPosToTarget_803172E_battle_aiUpdate_8031BFA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_aiUpdate_8031BFA){ R0 };
}

typedef struct { u32 hit, scratchX, scratchY, scratchSize, scratchCell, scratchCount; } call_battleObject_isHitByPanelRectangle_8031570_result_battle_aiUpdate_8031BFA;
/* register form: generated wrapper: battleObject_isHitByPanelRectangle_8031570 has no typed C interface yet */
static inline call_battleObject_isHitByPanelRectangle_8031570_result_battle_aiUpdate_8031BFA call_battleObject_isHitByPanelRectangle_8031570_battle_aiUpdate_8031BFA(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battleObject_isHitByPanelRectangle_8031570);
    return (call_battleObject_isHitByPanelRectangle_8031570_result_battle_aiUpdate_8031BFA){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blinkState, blinkAux; } call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA call_chatbox_getCursorBlinkState_8031B7C_battle_aiUpdate_8031BFA(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA){ R0, R5 };
}

/* Panel rectangle used by the hit test: x = 0, y = 0x10, size 0x10. */
static const u32 PANEL_RECT_X = 0;
static const u32 PANEL_RECT_Y = 0x10;
static const u32 PANEL_RECT_SIZE = 0x10;

/* Result of battle_aiUpdate_8031BFA: the chatbox cursor blink state and the
 * second value the blink read leaves behind. */
typedef struct {
    u32 blinkState;
    u32 blinkAux;
} AiUpdateResult;

/* Find the target-relative position, test whether that position hits the
 * panel rectangle, then read the chatbox cursor blink state using the hit
 * result. Only the hit flag of the rectangle test is kept; its other outputs
 * are scratch values. */
static AiUpdateResult battle_aiUpdate(u32 targetArg, u32 entityArg) {
    AiUpdateResult res;
    u32 relPos = call_battle_calcRelPosToTarget_803172E_battle_aiUpdate_8031BFA(targetArg, entityArg).relPos;
    u32 hit = call_battleObject_isHitByPanelRectangle_8031570_battle_aiUpdate_8031BFA(relPos, PANEL_RECT_X, PANEL_RECT_Y, PANEL_RECT_SIZE, 0).hit;
    call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiUpdate_8031BFA blink = call_chatbox_getCursorBlinkState_8031B7C_battle_aiUpdate_8031BFA(hit);
    res.blinkState = blink.blinkState;
    res.blinkAux = blink.blinkAux;
    return res;
}

/* battle_aiUpdate_8031BFA(r0, r5) -> r0, r5 */
Next battle_aiUpdate_8031BFA(void) {
    AiUpdateResult res = battle_aiUpdate(R0, R5);
    R0 = res.blinkState;
    R5 = res.blinkAux;
    RETURN_TO_CALLER();
}

/* ── sub_8031C12 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 rel_pos; } call_battle_calcRelPosToTarget_803172E_result_sub_8031C12;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_sub_8031C12 call_battle_calcRelPosToTarget_803172E_sub_8031C12(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_sub_8031C12){ R0 };
}

typedef struct { u32 side, temp_a, temp_b, temp_c, temp_d, temp_e; } call_math_pointCrossHalfPlaneTest_8031594_result_sub_8031C12;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result_sub_8031C12 call_math_pointCrossHalfPlaneTest_8031594_sub_8031C12(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result_sub_8031C12){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blink_state, caller_state; } call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C12;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C12 call_chatbox_getCursorBlinkState_8031B7C_sub_8031C12(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C12){ R0, R5 };
}

/* Half-width of the box at the origin that the side test checks against. */
static const u32 SIDE_TEST_BOX_SIZE = 0x10;

/* Chain three calls: the target's position relative to the caller, a half-plane
 * test of that position against a box at the origin, then the chatbox
 * cursor blink state of the test result. Returns the blink state. */
static u32 target_side_then_cursor_blink(u32 target, u32 caller_state) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_sub_8031C12(target, caller_state).rel_pos;
    u32 side = call_math_pointCrossHalfPlaneTest_8031594_sub_8031C12(rel_pos, 0, SIDE_TEST_BOX_SIZE, 0, SIDE_TEST_BOX_SIZE).side;
    return call_chatbox_getCursorBlinkState_8031B7C_sub_8031C12(side).blink_state;
}

/* sub_8031C12(r0 = target, r5 = caller state) -> r0 */
Next sub_8031C12(void) {
    R0 = target_side_then_cursor_blink(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_calcRelPosAndAdvanceTextboxBlink_8031C2A ── */
/* Cursor blink period in frames, passed to the textbox blink advance. */
enum { CURSOR_BLINK_PERIOD = 0x10 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPos; } call_battle_calcRelPosToTarget_803172E_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A call_battle_calcRelPosToTarget_803172E_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A){ R0 };
}

typedef struct { u32 blinkAdvance, scratchA, scratchB, scratchC, scratchD, scratchE; } call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A call_textbox_computeCursorBlinkAdvance_80315B8_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blinkState, blinkStateExtra; } call_chatbox_getCursorBlinkState_8031B7C_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A call_chatbox_getCursorBlinkState_8031B7C_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A){ R0, R5 };
}

/* Relative position of `target` from `entity`, then advance the textbox cursor blink
 * with fixed parameters (advance step 1, period CURSOR_BLINK_PERIOD). The blink state
 * from the final call is left in the guest registers, as the original leaves it. */
static void calc_rel_pos_and_advance_textbox_blink(u32 entity, u32 target) {
    u32 relPos = call_battle_calcRelPosToTarget_803172E_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(entity, target).relPos;
    u32 blinkAdvance = call_textbox_computeCursorBlinkAdvance_80315B8_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(relPos, 1, CURSOR_BLINK_PERIOD, 1, CURSOR_BLINK_PERIOD).blinkAdvance;
    /* Its results stay in the guest registers, so they are not read here. */
    call_chatbox_getCursorBlinkState_8031B7C_battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(blinkAdvance);
}

/* battle_calcRelPosAndAdvanceTextboxBlink_8031C2A: 08031C2A-08031C42 THUMB
 * entity, target -> blink state (from the blink state call) */
Next battle_calcRelPosAndAdvanceTextboxBlink_8031C2A(void) {
    calc_rel_pos_and_advance_textbox_blink(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiPointLeftOfLineSideTest_8031C42 ── */
/* battle_aiPointLeftOfLineSideTest_8031C42(r0, r5): thin wrapper that chains three battle-helper calls.
 *
 * The caller's r0/r5 are passed straight through to battle_calcRelPosToTarget_803172E; afterwards
 * a fixed parameter block (r2 = 0, r3 = 14, r4 = 14, r5 = 0) is set up for
 * math_pointLeftOfLineTest_80315DC, and whatever it leaves in r0/r2/r3/r4/r5 is handed on to
 * chatbox_getCursorBlinkState_8031B7C, whose results (registers and flags) become this function's
 * results. */
Next battle_aiPointLeftOfLineSideTest_8031C42(void) {
    GUEST_CALL(battle_calcRelPosToTarget_803172E);

    R2 = 0;
    R3 = 0xE;
    R4 = 0xE;
    R5 = 0;

    GUEST_CALL(math_pointLeftOfLineTest_80315DC);
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);

    RETURN_TO_CALLER();
}


/* FreeOWPlayerObject(r5 = player object header):
 * Releases the overworld player object. Clears its slot bit
 * (0x80000000 >> listIndex) in the active-overworld-player bitmask,
 * clears the object's flags byte, and makes its sprite unscalable.
 * Leaves r0..r3 and the flags as sprite_makeUnscalable leaves them. */
Next FreeOWPlayerObject(void) {
    u32 obj = R5;

    /* push {lr}: the callee runs with SP four bytes below entry SP,
     * and the saved value becomes the final LR (pop {pc}). */
    u32 returnAddr = LR;
    SP -= 4;
    ST32(SP, returnAddr);

    /* Each active player object owns one bit of the shared bitmask,
     * selected by its position in the object list. A register LSR with
     * a count of 32 or more produces 0 on ARM, i.e. no bit is cleared. */
    u32 listIndex = LD8(obj + oObjectHeader_ListIndex);
    u32 bit = (listIndex < 32) ? (0x80000000u >> listIndex) : 0;

    u32 bitfieldAddr = A_eActiveOWPlayerObjectBitfield;
    u32 cleared = LD32(bitfieldAddr) & ~bit;
    ST32(bitfieldAddr, cleared);

    ST8(obj + oObjectHeader_Flags, 0);

    /* Match the register state the original has at the call site
     * (r0 = the shifted bit, r1 = 0 from the flags store,
     *  r2 = the new bitmask value). */
    R0 = bit;
    R1 = 0;
    R2 = cleared;
    GUEST_CALL(sprite_makeUnscalable);

    /* pop {pc} */
    returnAddr = LD32(SP);
    SP += 4;
    LR = returnAddr;

    RETURN_TO_CALLER();
}

/* ── sub_8031C5A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 blink_visible, blink_state; } call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C5A;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C5A call_chatbox_getCursorBlinkState_8031B7C_sub_8031C5A(u32 mode) {
    R0 = mode;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C5A){ R0, R5 };
}

/* chatbox_queryCursorBlinkVisible(): asks the chatbox for the cursor blink
 * state of cursor slot 1. The original saves and restores its return address
 * around the call, so the caller's return is left unchanged, which
 * RETURN_TO_CALLER() already does. */

typedef struct {
    u32 blink_visible;
    u32 blink_state;
} ChatboxBlinkResult_sub_8031C5A;

/* Ask the chatbox for the cursor blink state of cursor slot 1. */
static ChatboxBlinkResult_sub_8031C5A get_chatbox_cursor_blink_state_slot1(void) {
    call_chatbox_getCursorBlinkState_8031B7C_result_sub_8031C5A res =
        call_chatbox_getCursorBlinkState_8031B7C_sub_8031C5A(1);
    ChatboxBlinkResult_sub_8031C5A out;
    out.blink_visible = res.blink_visible;
    out.blink_state = res.blink_state;
    return out;
}

/* sub_8031C5A() -> blink_visible, blink_state (return address left unchanged) */
Next sub_8031C5A(void) {
    ChatboxBlinkResult_sub_8031C5A res = get_chatbox_cursor_blink_state_slot1();
    R0 = res.blink_visible;
    R5 = res.blink_state;
    RETURN_TO_CALLER();
}

/* ── battle_getCursorBlinkIfTargetOnNegativeSide ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 rel_pos; } call_battle_calcRelPosToTarget_803172E_result_battle_getCursorBlinkIfTargetOnNegativeSide;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_getCursorBlinkIfTargetOnNegativeSide call_battle_calcRelPosToTarget_803172E_battle_getCursorBlinkIfTargetOnNegativeSide(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_getCursorBlinkIfTargetOnNegativeSide){ R0 };
}

typedef struct { u32 side, edge_start_x, edge_start_y, edge_end_x, cross_a, cross_b; } call_math_pointCrossHalfPlaneTest_8031594_result_battle_getCursorBlinkIfTargetOnNegativeSide;
/* register form: generated wrapper: math_pointCrossHalfPlaneTest_8031594 has no typed C interface yet */
static inline call_math_pointCrossHalfPlaneTest_8031594_result_battle_getCursorBlinkIfTargetOnNegativeSide call_math_pointCrossHalfPlaneTest_8031594_battle_getCursorBlinkIfTargetOnNegativeSide(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    return (call_math_pointCrossHalfPlaneTest_8031594_result_battle_getCursorBlinkIfTargetOnNegativeSide){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blink_state, chatbox_aux; } call_chatbox_getCursorBlinkState_8031B7C_result_battle_getCursorBlinkIfTargetOnNegativeSide;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_getCursorBlinkIfTargetOnNegativeSide call_chatbox_getCursorBlinkState_8031B7C_battle_getCursorBlinkIfTargetOnNegativeSide(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_getCursorBlinkIfTargetOnNegativeSide){ R0, R5 };
}

/* Half-plane test edge: runs from the start point to the end point. */
enum {
    HALF_PLANE_EDGE_START_X = 2,
    HALF_PLANE_EDGE_START_Y = 2,
    HALF_PLANE_EDGE_END_X = 0,
    HALF_PLANE_EDGE_END_Y = 0x10,
};

/* Cursor blink for a target on the negative side: relative position of the target,
 * a half-plane test against a fixed edge, then the blink state.
 * Returns the blink state. The chatbox call's second value is passed through
 * by the wrapper and is not returned here. */
static u32 cursor_blink_on_negative_side(u32 target, u32 position) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_getCursorBlinkIfTargetOnNegativeSide(target, position).rel_pos;
    u32 on_negative_side = call_math_pointCrossHalfPlaneTest_8031594_battle_getCursorBlinkIfTargetOnNegativeSide(
        rel_pos,
        HALF_PLANE_EDGE_START_X,
        HALF_PLANE_EDGE_START_Y,
        HALF_PLANE_EDGE_END_X,
        HALF_PLANE_EDGE_END_Y).side;
    return call_chatbox_getCursorBlinkState_8031B7C_battle_getCursorBlinkIfTargetOnNegativeSide(on_negative_side).blink_state;
}

/* battle_getCursorBlinkIfTargetOnNegativeSide (0x08031C64): target and position -> blink state */
Next battle_getCursorBlinkIfTargetOnNegativeSide(void) {
    R0 = cursor_blink_on_negative_side(R0, R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_renderBattleCursorStep_8031C7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 relPos; } call_battle_calcRelPosToTarget_803172E_result_chatbox_renderBattleCursorStep_8031C7C;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_chatbox_renderBattleCursorStep_8031C7C call_battle_calcRelPosToTarget_803172E_chatbox_renderBattleCursorStep_8031C7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_chatbox_renderBattleCursorStep_8031C7C){ R0 };
}

/* blinkMode: 1 if the blink advances this step, else 0. The scratch fields are
 * values the callee leaves in working registers; this step does not use them. */
typedef struct { u32 blinkMode; u32 scratchA, scratchB, scratchC, scratchD, scratchE; } call_textbox_computeCursorBlinkAdvance_80315B8_result_chatbox_renderBattleCursorStep_8031C7C;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_chatbox_renderBattleCursorStep_8031C7C call_textbox_computeCursorBlinkAdvance_80315B8_chatbox_renderBattleCursorStep_8031C7C(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_chatbox_renderBattleCursorStep_8031C7C){ R0, R2, R3, R4, R6, R7 };
}

/* blinkState: the blink visibility/state byte. blinkStateRef: the second value
 * the callee returns alongside it. */
typedef struct { u32 blinkState; u32 blinkStateRef; } call_chatbox_getCursorBlinkState_8031B7C_result_chatbox_renderBattleCursorStep_8031C7C;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_chatbox_renderBattleCursorStep_8031C7C call_chatbox_getCursorBlinkState_8031B7C_chatbox_renderBattleCursorStep_8031C7C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_chatbox_renderBattleCursorStep_8031C7C){ R0, R5 };
}

/* Fixed cursor geometry passed to the blink-advance step: size and span. */
enum {
    CURSOR_BLINK_SIZE = 0xE,
    CURSOR_BLINK_SPAN = 0x10,
};

/* Battle cursor step: position the cursor, advance its blink timer with fixed
 * cursor geometry, then read back the blink state. Returns that blink state. */
static call_chatbox_getCursorBlinkState_8031B7C_result_chatbox_renderBattleCursorStep_8031C7C chatbox_render_battle_cursor_step(u32 target, u32 cursorArg) {
    u32 relPos = call_battle_calcRelPosToTarget_803172E_chatbox_renderBattleCursorStep_8031C7C(target, cursorArg).relPos;
    /* Cursor geometry: size, size, unused offset, span */
    u32 blinkMode = call_textbox_computeCursorBlinkAdvance_80315B8_chatbox_renderBattleCursorStep_8031C7C(relPos, CURSOR_BLINK_SIZE, CURSOR_BLINK_SIZE, 0, CURSOR_BLINK_SPAN).blinkMode;
    return call_chatbox_getCursorBlinkState_8031B7C_chatbox_renderBattleCursorStep_8031C7C(blinkMode);
}

/* chatbox_renderBattleCursorStep_8031C7C: r0 r5 -> r0 r5 */
Next chatbox_renderBattleCursorStep_8031C7C(void) {
    call_chatbox_getCursorBlinkState_8031B7C_result_chatbox_renderBattleCursorStep_8031C7C blink = chatbox_render_battle_cursor_step(R0, R5);
    R0 = blink.blinkState;
    R5 = blink.blinkStateRef;
    RETURN_TO_CALLER();
}

/* ── battle_aiStorySub3_8031C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 rel_pos; } call_battle_calcRelPosToTarget_803172E_result_battle_aiStorySub3_8031C94;
/* register form: generated wrapper: battle_calcRelPosToTarget_803172E has no typed C interface yet */
static inline call_battle_calcRelPosToTarget_803172E_result_battle_aiStorySub3_8031C94 call_battle_calcRelPosToTarget_803172E_battle_aiStorySub3_8031C94(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_calcRelPosToTarget_803172E);
    return (call_battle_calcRelPosToTarget_803172E_result_battle_aiStorySub3_8031C94){ R0 };
}

typedef struct { u32 advanced, cursor_scratch_a, cursor_scratch_b, cursor_scratch_c, cursor_scratch_d, cursor_scratch_e; } call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_aiStorySub3_8031C94;
/* register form: generated wrapper: textbox_computeCursorBlinkAdvance_80315B8 has no typed C interface yet */
static inline call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_aiStorySub3_8031C94 call_textbox_computeCursorBlinkAdvance_80315B8_battle_aiStorySub3_8031C94(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(textbox_computeCursorBlinkAdvance_80315B8);
    return (call_textbox_computeCursorBlinkAdvance_80315B8_result_battle_aiStorySub3_8031C94){ R0, R2, R3, R4, R6, R7 };
}

typedef struct { u32 blink_state, blink_flag; } call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94;
/* register form: generated wrapper: chatbox_getCursorBlinkState_8031B7C has no typed C interface yet */
static inline call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94 call_chatbox_getCursorBlinkState_8031B7C_battle_aiStorySub3_8031C94(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);
    return (call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94){ R0, R5 };
}

/* battle_aiStorySub3_8031C94: runs the relative-position calculation, advances the
 * textbox cursor blink with fixed parameters (mode 0, step 0x10, rate 2, count 2),
 * then reads the chatbox cursor blink state. The result is the chatbox's state and flag. */
typedef struct {
    u32 blink_state;
    u32 blink_flag;
} StoryBlinkResult;

static StoryBlinkResult ai_story_sub3_cursor_update(u32 target, u32 rel_arg) {
    u32 rel_pos = call_battle_calcRelPosToTarget_803172E_battle_aiStorySub3_8031C94(target, rel_arg).rel_pos;

    /* Fixed blink parameters passed to the textbox routine. */
    const u32 blink_mode = 0;
    const u32 blink_step = 0x10;
    const u32 blink_rate = 2;
    const u32 blink_count = 2;
    u32 advanced = call_textbox_computeCursorBlinkAdvance_80315B8_battle_aiStorySub3_8031C94(
        rel_pos, blink_mode, blink_step, blink_rate, blink_count).advanced;

    call_chatbox_getCursorBlinkState_8031B7C_result_battle_aiStorySub3_8031C94 state =
        call_chatbox_getCursorBlinkState_8031B7C_battle_aiStorySub3_8031C94(advanced);
    StoryBlinkResult result = { state.blink_state, state.blink_flag };
    return result;
}

/* battle_aiStorySub3_8031C94(r0 = target, r5 = rel_arg) -> r0, r5 */
Next battle_aiStorySub3_8031C94(void) {
    StoryBlinkResult result = ai_story_sub3_cursor_update(R0, R5);
    R0 = result.blink_state;
    R5 = result.blink_flag;
    RETURN_TO_CALLER();
}

/* ── sub_8031CAC ── */
/* sub_8031CAC(r0, r5):
 * Compute the relative position to the battle target, run a half-plane test against
 * a point, then perform chatbox_getCursorBlinkState_8031B7C. Acts as a thin wrapper that prepares the
 * arguments for math_pointCrossHalfPlaneTest_8031594. */
Next sub_8031CAC(void) {
    /* Calculate the relative position from r0 toward the current battle target. */
    GUEST_CALL(battle_calcRelPosToTarget_803172E);

    /* Half-plane test arguments:
     *   r2 = 0 (unused/zero)
     *   r4 = 0xE, r3 = 0x10, r5 = 0xE — point/normal used by the test. */
    R2 = 0;
    R4 = 0xE;
    R3 = 0x10;
    R5 = 0xE;

    GUEST_CALL(math_pointCrossHalfPlaneTest_8031594);
    GUEST_CALL(chatbox_getCursorBlinkState_8031B7C);

    RETURN_TO_CALLER();
}
