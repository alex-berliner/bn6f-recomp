/*
 * battle/hud.c
 * The battle display: HP boxes, chip icons and names, timer, custom gauge ticks and opponent readouts.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── resetBattleBuffers_801BE70 ── */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_zero_fill_by_word_sub_801BE70(u32 addr, u32 num_bytes) {
    zero_fill_by_word(addr, num_bytes);
}

/* The start of eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x22];
    u16 unk_22;
    u8 pad_24[2];
    u16 unk_26;
} ResetBattleBuffersRecord;

enum { DWORD_20352E0_BYTES = 0x30, BYTE_203EB50_BYTES = 0x50, UNK_22_INITIAL = 0x20, UNK_26_INITIAL = 0xFFFF };

/* Zero a battery of battle-related RAM blocks and initialise their first fields. */
void reset_battle_buffers(void) {
    ResetBattleBuffersRecord *battle_struct = (ResetBattleBuffersRecord *)&eStruct2035280;

    /* Zero the main battle state struct. */
    call_zero_fill_by_word_sub_801BE70(A_eStruct2035280, sizeof(eStruct2035280));

    /* Initialise its two non-zero fields. */
    battle_struct->unk_22 = UNK_22_INITIAL;
    battle_struct->unk_26 = UNK_26_INITIAL;

    /* Zero the two sibling buffers. */
    call_zero_fill_by_word_sub_801BE70(A_dword_20352E0, DWORD_20352E0_BYTES);
    call_zero_fill_by_word_sub_801BE70(A_byte_203EB50, BYTE_203EB50_BYTES);

    /* Clear the two dword slots. */
    dword_203CA48.unk_00 = 0;
    dword_203CA48.unk_04 = 0;
    dword_20367E0.unk_00_u32 = 0;
}

Next resetBattleBuffers_801BE70(void) {
    reset_battle_buffers();
    RETURN_TO_CALLER();
}

/* ── flagSetBits_eStruct2035280_801BEB8 ── */
/* Sets the bits in `flag_bits` in eStruct2035280.UnkFlags_44 (dword_20352C4).
 * Returns the updated word. */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits) {
    u32 updated_flags = eStruct2035280.UnkFlags_44 | flag_bits;
    eStruct2035280.UnkFlags_44 = updated_flags;
    return updated_flags;
}

/* flagSetBits_eStruct2035280_801BEB8(r0 = bits) -> r1 = eStruct2035280 address, r2 = updated flags
 * word */
Next flagSetBits_eStruct2035280_801BEB8(void) {
    R2 = set_status_bits_flagSetBits_eStruct2035280_801BEB8(R0);
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── flags_clearBits_20352C4_801BEC2 ── */
/* Clear the bits in `clear_mask` from the flag word of eStruct2035280.
 * Returns the updated word. */
u32 clear_flag_bits(u32 clear_mask) {
    u32 flags = eStruct2035280.UnkFlags_44 & ~clear_mask;
    eStruct2035280.UnkFlags_44 = flags;
    return flags;
}

Next flags_clearBits_20352C4_801BEC2(void) {
    R2 = clear_flag_bits(R0);
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── eStruct2035280_SetRequestBits_801BECC ── */
/* eStruct2035280 keeps a request-bit word that the header struct leaves as
 * padding. Sets the bits in request_bits in that word and returns the struct's
 * address and the updated word. */

/* eStruct2035280's layout as this function uses it */
typedef struct {
    u8 pad_00[0x40];
    u32 RequestBits;
} Struct2035280Requests;

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits) {
    Struct2035280Requests *requests = (Struct2035280Requests *)&eStruct2035280;
    SetRequestBitsResult result;
    result.base = A_eStruct2035280;
    result.bits = requests->RequestBits | request_bits;
    requests->RequestBits = result.bits;
    return result;
}

/* eStruct2035280_SetRequestBits_801BECC(r0 = request bits) -> r1 = base, r2 = updated word */
Next eStruct2035280_SetRequestBits_801BECC(void) {
    SetRequestBitsResult result = set_request_bits_eStruct2035280_SetRequestBits_801BECC(R0);
    R1 = result.base;
    R2 = result.bits;
    RETURN_TO_CALLER();
}

/* ── flags_clearBits_eStruct2035280_801BED6 ── */

/* The flags word of eStruct2035280, layout as this function uses it
 * (the header struct has only padding there). */
typedef struct {
    u8 pad_00[0x40];
    u32 Flags;
} Struct2035280FlagsLayout;

/* Clear the bits in `mask` in the eStruct2035280 flags word and store it back.
 * Returns the struct address and the updated flags value. */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask) {
    FlagsClearResult result;
    Struct2035280FlagsLayout *block = (Struct2035280FlagsLayout *)&eStruct2035280;
    u32 flags = block->Flags;

    flags &= ~mask;
    block->Flags = flags;

    result.struct_addr = A_eStruct2035280;
    result.new_flags = flags;
    return result;
}

/* flags_clearBits_eStruct2035280_801BED6(r0 = mask) -> r1 = struct address, r2 = new flags; NZ from r2 */
Next flags_clearBits_eStruct2035280_801BED6(void) {
    FlagsClearResult result = flags_clear_bits_eStruct2035280(R0);
    R1 = result.struct_addr;
    R2 = result.new_flags;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchFlaggedUpdates_801BEE0 ── */
/* Offset in eStruct2035280 of the bitmask of battle updates to run this frame. */
#define BATTLE_UPDATE_FLAGS_OFFSET 0x40

/* Call one update handler through its code address (r0 holds that address, as in the original). */
static void call_update_handler(
    u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler in off_801BF04 for every set bit of the update mask, lowest bit first. */
/* register form: the handlers are entered with r5 = eStruct2035280, and r5-r7 stay live from one
 * handler to the next (r6 = current table entry, r7 = remaining mask bits). */
void dispatch_flagged_updates(void) {
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R5 = A_eStruct2035280;
    R6 = A_off_801BF04;
    R7 = LD32(R5 + BATTLE_UPDATE_FLAGS_OFFSET);

    while (R7 != 0) {
        bool requested = (R7 & 1) != 0;
        R7 >>= 1;
        if (requested) {
            call_update_handler(LD32(R6));
        }
        R6 += 4;
    }

    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* battle_dispatchFlaggedUpdates_801BEE0(r4, r10 are passed on to the handlers) */
Next battle_dispatchFlaggedUpdates_801BEE0(void) {
    dispatch_flagged_updates();
    RETURN_TO_CALLER();
}

/* ── runFlaggedCallbacks_801BF64 ── */
/* Calls one callback through its Thumb code address. The original keeps the loop
 * cursor in r6 and the remaining mask in r7 across the call, and the callback may read
 * them, so they are set for the call. The original's pop restores the caller's r5-r7
 * and lr, so they are saved and put back here.
 * register form: the callee reads r5-r7 and lr as the original leaves them, so the
 * guest registers are set and restored around GUEST_CALL_ADDR. */
static void call_callback(u32 code_address, u32 eStruct, u32 cursor, u32 mask_bits) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_lr = LR;
    R5 = eStruct;
    R6 = cursor;
    R7 = mask_bits;
    GUEST_CALL_ADDR(code_address);
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    LR = saved_lr;
}

/* Walks the flag mask at eStruct2035280+0x44 from bit 0 upward. Each set bit calls the
 * callback at entry i of the table at off_801BF88. The walk stops once the remaining
 * mask is zero. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void run_flagged_callbacks(u32 entry_r4) {
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    u32 mask = eStruct2035280.UnkFlags_44;
    const u32 *entry = off_801BF88;

    for (;;) {
        u32 bit = mask & 1u;
        mask >>= 1;
        if (bit) {
            call_callback(*entry, A_eStruct2035280, (u32)(uintptr_t)entry, mask);
            entry += 1;
        } else if (mask == 0) {
            return;
        } else {
            entry += 1;
        }
    }
}

/* V is whatever the last callback left in the original. */
Next runFlaggedCallbacks_801BF64(void) {
    run_flagged_callbacks(R4);
    RETURN_TO_CALLER();
}

/* ── nullsub_58 ── */
/* nullsub_58 (0801BFEC): empty stub. Does nothing; callers rely on it returning. */
static void nullsub_58_body(void) {
}

/* nullsub_58(lr) -> nothing. Just returns to the caller. */
Next nullsub_58(void) {
    nullsub_58_body();
    RETURN_TO_CALLER();
}

/* ── battle_loadChipPreviewGfxInit_801BFEE ── */
void load_chip_preview_gfx_from_hand_table(u32 alliance);

/* Loads the chip icon graphics for the chip-selection preview from the hand table of alliance 1. */
static void load_chip_preview_gfx_init(void) {
    load_chip_preview_gfx_from_hand_table(1);
}

/* battle_loadChipPreviewGfxInit_801BFEE: no arguments of its own and no computed results. */
Next battle_loadChipPreviewGfxInit_801BFEE(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    load_chip_preview_gfx_init();
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_loadChipPreviewGfxDefault_801BFF8 ── */
void load_chip_preview_gfx_from_hand_table(u32 alliance);

/* Load the chip preview graphics from the default hand table, that of alliance 0. */
static void load_chip_preview_gfx_default(void) {
    load_chip_preview_gfx_from_hand_table(0);
}

/* battle_loadChipPreviewGfxDefault_801BFF8: 0801BFF8-0801C002 THUMB
 * inputs: r4 r6 r7 r10 lr; outputs: r4 r5 r6 r7 */
Next battle_loadChipPreviewGfxDefault_801BFF8(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    load_chip_preview_gfx_default();
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_loadChipPreviewGfxFromHandTable_801C002 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_loadChipPreviewGfxFromHandTable_801C002(void) {
    return get_battle_mode();
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_loadChipPreviewGfxFromHandTable_801C002(void) {
    return get_battle_effects_GetBattleEffects();
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_load_chip_preview_gfx_from_hand_table_chipData *
call_getChip8021DA8_battle_loadChipPreviewGfxFromHandTable_801C002(u32 which_chip) {
    return G(Rec_load_chip_preview_gfx_from_hand_table_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_battle_loadChipPreviewGfxFromHandTable_801C002(u32 src,
                                                                                                        u32 dest,
                                                                                                        u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

enum {
    HAND_TABLE_ENTRIES = 6,
    PREVIEW_GFX_VRAM = 0x06016A00,
    PREVIEW_GFX_SIZE = 0x80,
    OPPOSING_ALLIANCE = 1,
    BATTLE_MODE_ALWAYS_SHOWS_PREVIEW = 1,
    BATTLE_EFFECT_HIDES_OPPOSING_PREVIEW = 8,
    SELECTED_CHIP_NONE = 0xFFFF,
    SELECTED_CHIP_ID_MASK = 0x1FF
};

/* Each hand slot has its own preview graphics area in VRAM. */
void load_chip_preview_gfx_from_hand_table(u32 alliance) {
    Rec_dword_20352E0 *entry = dword_20352E0;
    u32 dest = PREVIEW_GFX_VRAM;

    for (u32 remaining = HAND_TABLE_ENTRIES; remaining != 0; --remaining, entry += 1, dest += PREVIEW_GFX_SIZE) {
        if (!entry->unk_00_u8 || entry->unk_03 != alliance) {
            continue;
        }

        /* no window state is handed to the chip selection */
        ChipSelection_battle_getSelectedChipForUse_800ED90 selected =
            select_chip_for_use(entry->unk_04, (uintptr_t)entry, NULL, remaining, dest);
        if (!selected.chips_held) {
            continue;
        }

        u32 gfx;
        if (alliance == OPPOSING_ALLIANCE &&
            call_GetBattleMode_battle_loadChipPreviewGfxFromHandTable_801C002() != BATTLE_MODE_ALWAYS_SHOWS_PREVIEW &&
            (call_GetBattleEffects_battle_loadChipPreviewGfxFromHandTable_801C002() &
             BATTLE_EFFECT_HIDES_OPPOSING_PREVIEW)) {
            /* Hide the opposing side's chip preview. */
            gfx = A_dword_872CE94;
        } else {
            u32 chipId = selected.chip == SELECTED_CHIP_NONE ? 0 : selected.chip & SELECTED_CHIP_ID_MASK;
            Rec_load_chip_preview_gfx_from_hand_table_chipData *chipData =
                call_getChip8021DA8_battle_loadChipPreviewGfxFromHandTable_801C002(chipId);
            gfx = chipData->unk_20;
        }

        call_QueueEightWordAlignedGFXTransfer_battle_loadChipPreviewGfxFromHandTable_801C002(gfx, dest,
                                                                                             PREVIEW_GFX_SIZE);
    }
}

Next battle_loadChipPreviewGfxFromHandTable_801C002(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    load_chip_preview_gfx_from_hand_table(R0);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_RequestEndBattle_801C06E ── */
void draw_chip_counts_oam(u32 side);

/* Request the end of battle by running the chip-count OAM drawing routine for side 1. */
static void request_end_battle(void) {
    draw_chip_counts_oam(1);
}

/* battle_RequestEndBattle_801C06E: no own results. The caller's values that must
 * survive the call are held across it. */
Next battle_RequestEndBattle_801C06E(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    request_end_battle();
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipCountsOAMWithRetvalZero_801C078 ── */
void draw_chip_counts_oam(u32 side);

/* Queue the OAM entries for the selected-chip counts, always passing side 0. */
static void draw_chip_counts_oam_side_zero(void) {
    draw_chip_counts_oam(0);
}

/* 0801C078: calls the chip-count OAM drawer with a zero argument and returns */
Next battle_drawChipCountsOAMWithRetvalZero_801C078(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    draw_chip_counts_oam_side_zero();
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_drawChipCountsOAM_801C082 ── */
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
u32 alliance_direction_offset(u32 alliance);
u32 flip_direction(u32 a, u32 b);
ScreenProjection project_object_to_screen(Rec_draw_and_refresh_hp_gauges_position *object);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    ACTOR_SLOTS = 6,
    FIRST_SLOT_ICON_ATTR2 = 0xAB50, /* tile and palette of the first slot's chip icon */
    ICON_ATTR2_PER_SLOT = 4,        /* each slot has its own icon tiles */
    AI_FLAG_HIDE_CHIP_ICONS = 0x100000,
    ICON_CENTER_OFFSET_X = 8,
    ICON_STACK_STEP_X = 2,
    ICON_STACK_STEP_Y = 2,
    OAM_X_MASK = 0x1FF,
    ICON_OAM_ATTR01 = 0x40000000, /* size bits of the icon sprite */
    ICON_OAM_LAYER = 2,
    ICON_OAM_ORDER_BASE = 0xD0,
};

/* Draw a stack of chip icons for each active object on the requested side. */
void draw_chip_counts_oam(u32 side) {
    Rec_dword_20352E0 *entry = dword_20352E0;
    u32 attr2 = FIRST_SLOT_ICON_ATTR2;

    for (u32 remaining = ACTOR_SLOTS; remaining != 0; --remaining, entry += 1, attr2 += ICON_ATTR2_PER_SLOT) {
        if (!entry->unk_00_u8 || entry->unk_03 != side) {
            continue;
        }

        if (read_ai_data_flags_GetAIDataUnk0x48Flag(entry->unk_04).flags & AI_FLAG_HIDE_CHIP_ICONS) {
            continue;
        }

        u32 count = select_chip_for_use(entry->unk_04, (uintptr_t)entry, &eStruct2035280, remaining, attr2).chips_held;
        if (count == 0) {
            continue;
        }

        BattleState *battleState = eToolkit.BattleStatePtr;
        u32 direction = 0u - alliance_direction_offset(battleState->PlayerSide);

        BattleObject *object = entry->unk_04;
        u32 flip = flip_direction(object->Alliance, object->DirectionFlip);

        ScreenProjection screen =
            project_object_to_screen((Rec_draw_and_refresh_hp_gauges_position *)&entry->unk_04->X);
        if (!screen.visible) {
            continue;
        }

        /* Mirror the horizontal offset for the player's side. */
        u32 x = (screen.x + ((s8)entry->unk_01 - 1) * direction - ICON_CENTER_OFFSET_X) & OAM_X_MASK;
        u32 y = (screen.y + (s8)entry->unk_02) & 0xFF;
        u32 xStep = ICON_STACK_STEP_X * direction * flip;

        /* Stack the icons diagonally, wrapping Y independently of X. */
        for (; count != 0; --count) {
            u32 attr01 = ICON_OAM_ATTR01 + (x << 16) + y;
            queue_sprite_oam_entry(attr01, attr2, ICON_OAM_LAYER, ICON_OAM_ORDER_BASE + count);
            x -= xStep;
            y = (y - ICON_STACK_STEP_Y) & 0xFF;
        }
    }
}

Next battle_drawChipCountsOAM_801C082(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    draw_chip_counts_oam(R0);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateHPMeters_801C168 ── */
u32 step_toward_target_easeStepTowardTarget_801C1D0(u32 value, u32 target, BattleObject *object);
u32 ease_value_toward_target(u32 value, u32 target, BattleObject *object);

/* The actor an HP meter follows; layout as this function uses it. */
typedef struct HpMeterOwner {
    u8 pad_00[0x24];
    u16 HP;
    u8 pad_26[0x2E];
    Rec_update_hp_meters_state *State;
} HpMeterOwner;

enum {
    HP_METER_COUNT = 4,
    HP_METER_ACTIVE = 1,
    /* byte offsets into the HP adjustment handler table */
    HP_STEP_RISING = 0,
    HP_STEP_FALLING = 4,
    METER_EFFECT_HOLD_FRAMES = 2,
    HP_METER_RESET = 0x0B0B0B0B
};

/* Update the four battle HP meters and their display timers. */
static void update_hp_meters(void) {
    Rec_byte_203EB50 *meter = byte_203EB50;

    for (u32 remaining = HP_METER_COUNT; remaining != 0; --remaining, meter++) {
        if (!(meter->unk_00 & HP_METER_ACTIVE)) {
            continue;
        }

        HpMeterOwner *owner = (HpMeterOwner *)meter->unk_0C;
        u32 displayedHP = meter->unk_02;
        u32 actualHP = owner->HP;

        if (actualHP == 0) {
            /* Disable the meter when its owner runs out of HP. */
            displayedHP = 0;
            meter->unk_00 = 0;
        } else if (displayedHP != actualHP) {
            /* Ease the shown HP up or down toward the real HP. */
            u32 step = displayedHP < actualHP ? HP_STEP_RISING : HP_STEP_FALLING;

            switch (step) {
            case HP_STEP_RISING:
                displayedHP =
                    step_toward_target_easeStepTowardTarget_801C1D0(displayedHP, actualHP, (BattleObject *)meter);
                break;
            case HP_STEP_FALLING:
                displayedHP = ease_value_toward_target(displayedHP, actualHP, (BattleObject *)meter);
                break;
            default: /* no other table entries */
                break;
            }
            meter->unk_10 = HP_METER_RESET;
        } else {
            Rec_update_hp_meters_state *state = owner->State;

            if (state->unk_08 != 0) {
                /* Keep the meter effect active for two more frames. */
                meter->unk_08 = 1;
                meter->unk_09 = METER_EFFECT_HOLD_FRAMES;
            } else {
                if (meter->unk_09 == 0) {
                    continue;
                }

                if (--meter->unk_09 == 0) {
                    meter->unk_08 = 0;
                    meter->unk_10 = HP_METER_RESET;
                }
            }
        }

        meter->unk_02 = displayedHP;
    }
}

Next battleObject_updateHPMeters_801C168(void) {
    update_hp_meters();
    RETURN_TO_CALLER();
}

/* ── easeStepTowardTarget_801C1D0 ── */
enum { EASING_STEP_BONUS = 2 };

/* Advance by one eighth of the remaining gap plus a fixed bonus,
 * clamping the result at the target. */
u32 step_toward_target_easeStepTowardTarget_801C1D0(u32 value, u32 target, BattleObject *object) {
    /* Enter the easing state and set its counter. */
    object->CurState = BATTLE_OBJECT_CUR_STATE_EASING_TOWARD_TARGET;
    object->CurAction = CUR_ACTION_STEP_TOWARD;

    s32 gap = target - value;
    u32 result = value + ((gap >> 3) + EASING_STEP_BONUS);

    if ((s32)result > (s32)target) {
        result = target;
    }
    return result;
}

/* easeStepTowardTarget_801C1D0(value, target, object) -> adjusted value */
Next easeStepTowardTarget_801C1D0(void) {
    R0 = step_toward_target_easeStepTowardTarget_801C1D0(R0, R1, G(BattleObject, R4));
    RETURN_TO_CALLER();
}

/* ── easeValueTowardTarget_801C1EA ── */
/* Minimum amount the value moves toward the target each call. */
enum { EASE_FIXED_STEP = 2 };

/* Moves value one eighth of the way toward target, plus a fixed step,
 * without ever going below target. Also sets the object's state and action
 * to 1. Returns the new value. */
u32 ease_value_toward_target(u32 value, u32 target, BattleObject *object) {
    object->CurState = 1;
    object->CurAction = 1;

    s32 distance = value - target;
    s32 step = (distance >> 3) + EASE_FIXED_STEP;
    u32 eased = value - step;

    if ((s32)eased >= (s32)target) {
        return eased;
    }
    return target;
}

/* easeValueTowardTarget_801C1EA(r0 = value, r1 = target, r4 = object) -> r0 */
Next easeValueTowardTarget_801C1EA(void) {
    R0 = ease_value_toward_target(R0, R1, G(BattleObject, R4));
    RETURN_TO_CALLER();
}

/* ── battle_renderHpOverlays_801C202 ── */
void render_hp_digits(Rec_render_hp_digits_r4 *source, u32 *readout);
void decompress_portrait_tiles(Rec_decompress_portrait_tiles_r4 *r4, u32 r5, u8 *r7);
ScreenProjection project_object_to_screen(Rec_draw_and_refresh_hp_gauges_position *object);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

enum {
    HP_OVERLAY_ACTIVE = 0x02,
    HP_OVERLAY_FIXED_POSITION = 0x04,
    HP_OVERLAY_NO_X_ADJUSTMENT = 0x08,
    HP_OVERLAY_COUNT = 4,
    HP_TILES_PER_OVERLAY = 8,
    HP_TILE_VRAM_STRIDE = 0x100,
    HP_SPRITE_LAYER = 2,
    HP_SPRITE_ORDER = 0xDF
};

#define HP_TILE_VRAM_START       0x06016600
#define HP_SPRITE_POSITION_MASK  0x01FF00FF
#define HP_SPRITE_SHAPE_AND_SIZE 0x80004000 /* wide 32x16 sprite */
#define HP_SPRITE_ATTR2_BASE     0xEB30     /* first HP tile, priority and palette */

/* Scratch readout, layout as this function uses it: four digit slots and an x adjustment. */
typedef union {
    u32 words[2];
    struct {
        u8 digits[4];
        u32 xOffset;
    };
} HpReadout;

/* Queue the sprite of one HP readout, unless the object it follows is off screen. */
static void queue_hp_overlay(Rec_queue_hp_overlay_overlay *overlay, Rec_render_hp_digits_r4 *source,
                             const HpReadout *readout, u32 tileOffset) {
    u32 x, y;

    if (overlay->unk_00 & HP_OVERLAY_FIXED_POSITION) {
        Camera *camera = eToolkit.CameraPtr;
        s32 cameraY = (s32)camera->Y >> 16;

        x = overlay->unk_04 + readout->xOffset;
        y = overlay->unk_05 - cameraY;
    } else {
        /* Follow the battle object using signed pixel offsets. */
        BattleObject *object = (BattleObject *)source->unk_0C;
        ScreenProjection position = project_object_to_screen((Rec_draw_and_refresh_hp_gauges_position *)&object->X);

        if (!position.visible) {
            return;
        }

        x = position.x + (s8)overlay->unk_04 + readout->xOffset;
        y = position.y + (s8)overlay->unk_05;
    }

    u32 attr01 = (((x << 16) | y) & HP_SPRITE_POSITION_MASK) | HP_SPRITE_SHAPE_AND_SIZE;
    queue_sprite_oam_entry(attr01, HP_SPRITE_ATTR2_BASE + tileOffset, HP_SPRITE_LAYER, HP_SPRITE_ORDER);
}

/* Draw the floating HP readouts of all active slots. */
static void render_hp_overlays(void) {
    u32 tileVram = HP_TILE_VRAM_START;
    u32 tileOffset = 0;
    HpReadout readout;

    /* Each overlay reserves eight tiles, even when inactive. */
    for (u32 i = 0; i < HP_OVERLAY_COUNT; i++) {
        Rec_queue_hp_overlay_overlay *overlay = (Rec_queue_hp_overlay_overlay *)&byte_203EB50[i];

        if (overlay->unk_00 & HP_OVERLAY_ACTIVE) {
            Rec_render_hp_digits_r4 *source = (Rec_render_hp_digits_r4 *)&byte_203EB50[i];

            render_hp_digits(source, readout.words);
            decompress_portrait_tiles((Rec_decompress_portrait_tiles_r4 *)&byte_203EB50[i], tileVram, readout.digits);

            if (overlay->unk_00 & HP_OVERLAY_NO_X_ADJUSTMENT) {
                readout.xOffset = 0;
            }

            queue_hp_overlay(overlay, source, &readout, tileOffset);
        }

        tileVram += HP_TILE_VRAM_STRIDE;
        tileOffset += HP_TILES_PER_OVERLAY;
    }
}

Next battle_renderHpOverlays_801C202(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    render_hp_overlays();
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── renderHpDigits_801C296 ── */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_bcd_convert(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_count_hex_digits(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

enum {
    HP_FLAG_SHOW_MISSING = 0x10, /* show max HP minus current HP */
    HP_DIGIT_COUNT = 4,
    HP_DIGIT_BITS = 4,
    HP_DIGIT_MASK = 0xF,
    HP_X_OFFSET_BASE = 0x20, /* pixels; each digit adds 4 */
    HP_GLYPH_BLANK = 0xA,
    HP_GLYPH_UNCHANGED = 0xB,
};

/* word indices of the readout buffer */
enum {
    HP_READOUT_GLYPHS_WORD = 0,   /* four glyph bytes */
    HP_READOUT_X_OFFSET_WORD = 1, /* x-pixel offset */
};

/* Render a 4-digit HP readout for `source`.
 * Leading positions are blanked, and digits that match the previous
 * render are marked as unchanged. */
void render_hp_digits(Rec_render_hp_digits_r4 *source, u32 *readout) {
    u8 *glyphs = (u8 *)&readout[HP_READOUT_GLYPHS_WORD];
    u32 flags = source->unk_00;
    u32 current_hp = source->unk_02;

    u32 shown_hp = current_hp;
    if (flags & HP_FLAG_SHOW_MISSING) {
        Rec_render_hp_digits_ref *max_hp_ref = source->unk_0C;
        u32 max_hp = max_hp_ref->unk_26;
        shown_hp = max_hp - current_hp;
    }

    u32 bcd = call_bcd_convert(shown_hp);

    /* one glyph per digit, lowest digit first */
    for (u32 i = 0; i < HP_DIGIT_COUNT; i++) {
        glyphs[i] = (bcd >> (i * HP_DIGIT_BITS)) & HP_DIGIT_MASK;
    }

    u32 digit_count = call_count_hex_digits(bcd);
    s32 x_offset = (digit_count << 2) - HP_X_OFFSET_BASE;
    readout[HP_READOUT_X_OFFSET_WORD] = x_offset;

    /* Right-justify: blank the positions above the highest digit. */
    for (u32 i = digit_count; i < HP_DIGIT_COUNT; i++) {
        glyphs[i] = HP_GLYPH_BLANK;
    }

    /* Read the previous render, save the new one, then compare them. */
    u32 previous = source->unk_10;
    u32 current = readout[HP_READOUT_GLYPHS_WORD];
    source->unk_10 = current;

    for (u32 i = 0; i < HP_DIGIT_COUNT; i++) {
        u32 new_digit = current & HP_DIGIT_MASK;
        u32 old_digit = previous & HP_DIGIT_MASK;
        u32 glyph = (new_digit == old_digit) ? HP_GLYPH_UNCHANGED : new_digit;
        glyphs[i] = glyph;
        current >>= 8;
        previous >>= 8;
    }
}

/* renderHpDigits_801C296(r3, r4=source object, r6, r7=destination readout) */
Next renderHpDigits_801C296(void) {
    render_hp_digits(G(Rec_render_hp_digits_r4, R4), G(u32, R7));
    RETURN_TO_CALLER();
}

/* ── chatbox_uploadFrameTileGFX_801C304 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum {
    DIGIT_COUNT_chatbox_uploadFrameTileGFX_801C304 = 4,
    BLANK_DIGIT = 0xB,                                    /* digit slot that draws nothing */
    TILE_BYTES_chatbox_uploadFrameTileGFX_801C304 = 0x20, /* one 4bpp tile */
    LOWER_TILE_OFFSET = 0x80                              /* VRAM distance to a digit's second tile */
};

/* Queue a digit's two consecutive source tiles: one at the destination, the other
 * further into VRAM. */
static void queue_two_tiles(u32 src, u32 dst) {
    queue_eight_word_transfer(src, dst, TILE_BYTES_chatbox_uploadFrameTileGFX_801C304);
    queue_eight_word_transfer(src + TILE_BYTES_chatbox_uploadFrameTileGFX_801C304, dst + LOWER_TILE_OFFSET,
                              TILE_BYTES_chatbox_uploadFrameTileGFX_801C304);
}

/* Upload the tiles of a four-digit battle overlay to VRAM.
 * The record's style byte selects one of the tile source tables. The digits are
 * walked from the last to the first; each non-blank one queues its two tiles.
 * The destination advances by one tile per digit slot, blank or not. */
void decompress_portrait_tiles(Rec_decompress_portrait_tiles_r4 *overlay, u32 tile_vram, u8 *digits) {
    u8 style = overlay->unk_08;
    u32 *tile_sources = off_801C34C[style];
    u32 dest = tile_vram;
    for (s32 i = DIGIT_COUNT_chatbox_uploadFrameTileGFX_801C304 - 1; i >= 0; i--) {
        u8 digit = digits[i];
        if (digit != BLANK_DIGIT) {
            u32 digit_source = tile_sources[digit];
            queue_two_tiles(digit_source, dest);
        }
        dest += TILE_BYTES_chatbox_uploadFrameTileGFX_801C304;
    }
}

Next chatbox_uploadFrameTileGFX_801C304(void) {
    /* R3-R7 are preserved by the original (push/pop restores them). */
    u32 r3 = R3;
    decompress_portrait_tiles(G(Rec_decompress_portrait_tiles_r4, R4), R5, G(u8, R7));
    R3 = r3;
    RETURN_TO_CALLER();
}

/* ── battle_drawSideCounters ── */
/*
 * battle_drawSideCounters: Renders two right-aligned 3-digit counters (one per slot 0/1) for the current battle
 * side into VRAM tile buffers and records them in work-RAM digit buffers.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801C368-0801C3A4 THUMB, bn6f asm00_2.s:28971). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_drawSideCounters_typed) */
static Next L_battle_drawSideCounters(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r10 = R10, lr = LR;
L_0801C368:;
    /* 0801C368: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801C36A: mov r0, r10 */
    r0 = r10;
    /* 0801C36C: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0801C36E: ldrb r0, [r0,#oBattleState_PlayerSide] */
    r0 = LD8(r0 + oBattleState_PlayerSide);
    /* 0801C370: bl battle_getSideCounterValue_802D1B4 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R10) LR = (u32)0x801C374 | 1u;
        CALL_LEAF(battle_getSideCounterValue_802D1B4, 0x801C374);
        SYNC_CHECK(0x801C374, R2, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801C374);
    }
    /* 0801C374: ldr r1, dword_801C444 // =0x600c980 */
    r1 = 0x600C980;
    /* 0801C376: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0801C378: bl sprite_drawRightAligned3DigitNumber */
    {
        R1 = r1;
        SYNC_SNAP(R10) LR = (u32)0x801C37C | 1u;
        CALL_LEAF(sprite_drawRightAligned3DigitNumber, 0x801C37C);
        SYNC_CHECK(0x801C37C, R10);
        lr = LR;
        RET_ASSERT(0x801C37C);
    }
    /* 0801C37C: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0801C37E: ldr r1, off_801C454 // =byte_3001670 */
    r1 = A_byte_3001670;
    /* 0801C380: mov r2, #0 */
    r2 = 0;
    /* 0801C382: bl battle_queueGfxByThreshold_801C3EE */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R10) LR = (u32)0x801C386 | 1u;
        CALL_LEAF(battle_queueGfxByThreshold_801C3EE, 0x801C386);
        SYNC_CHECK(0x801C386, R10);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801C386);
    }
    /* 0801C386: mov r0, r10 */
    r0 = r10;
    /* 0801C388: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0801C38A: ldrb r0, [r0,#oBattleState_PlayerSide] */
    r0 = LD8(r0 + oBattleState_PlayerSide);
    /* 0801C38C: bl getBattleSideCounter */
    {
        R0 = r0;
        SYNC_SNAP(R2, R10) LR = (u32)0x801C390 | 1u;
        CALL_LEAF(getBattleSideCounter, 0x801C390);
        SYNC_CHECK(0x801C390, R2, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801C390);
    }
    /* 0801C390: ldr r1, dword_801C448 // =0x600ca40 */
    r1 = 0x600CA40;
    /* 0801C392: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0801C394: bl sprite_drawRightAligned3DigitNumber */
    {
        R1 = r1;
        SYNC_SNAP(R10) LR = (u32)0x801C398 | 1u;
        CALL_LEAF(sprite_drawRightAligned3DigitNumber, 0x801C398);
        SYNC_CHECK(0x801C398, R10);
        lr = LR;
        RET_ASSERT(0x801C398);
    }
    /* 0801C398: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0801C39A: ldr r1, off_801C458 // =word_3001684 */
    r1 = A_word_3001684;
    /* 0801C39C: mov r2, #1 */
    r2 = 1;
    /* 0801C39E: bl battle_queueGfxByThreshold_801C3EE */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R10) LR = (u32)0x801C3A2 | 1u;
        CALL_LEAF(battle_queueGfxByThreshold_801C3EE, 0x801C3A2);
        SYNC_CHECK(0x801C3A2, R10);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801C3A2);
    }
    /* 0801C3A2: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_drawSideCounters_typed(void) {
    u32 return_address = LR;
    run(L_battle_drawSideCounters);
    LR = return_address;
    return R0;
}

/*
 * battle_drawSideCounters() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_drawSideCounters(void) {
    R0 = battle_drawSideCounters_typed();
    return DONE;
}

/* ── sprite_drawRightAligned3DigitNumber ── */
/*
 * sprite_drawRightAligned3DigitNumber: Renders a value (0–100) as a right-aligned 3-digit number of 8x16 tiles
 * into a graphics buffer, with leading blank tiles.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801C3A4-0801C3EE THUMB, bn6f asm00_2.s:29003). Contract: inputs r0 r1 lr; outputs r4 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_drawRightAligned3DigitNumber_typed) */
static Next L_sprite_drawRightAligned3DigitNumber(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, lr = LR, c = cpu.c, v = cpu.v;
    /* 0801C3A4: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801C3A6: mov r6, r1 */
    r6 = r1;
    /* 0801C3A8: cmp r0, #0x64 */
    if (r0 != 0x64) {
        goto L_0801C3B2;
    }
    /* 0801C3AA: bne loc_801C3B2 */
    /* 0801C3AC: mov r0, #1 */
    r0 = 1;
    /* 0801C3AE: lsl r0, r0, #8 */
    r0 = (r0 << 8);
    /* 0801C3B0: b loc_801C3C8 */
    goto L_0801C3C8;
L_0801C3B2:;
    /* 0801C3B2: cmp r0, #0xa */
    if ((s32)r0 >= (s32)0xA) {
        goto L_0801C3BE;
    }
    /* 0801C3B4: bge loc_801C3BE */
    /* 0801C3B6: mov r1, #0xaa */
    r1 = 0xAA;
    /* 0801C3B8: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 0801C3BA: orr r0, r1 */
    r0 = r0 | r1;
    /* 0801C3BC: b loc_801C3C8 */
    goto L_0801C3C8;
L_0801C3BE:;
    /* 0801C3BE: bl memory_bcdConvert */
    {
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801C3C2 | 1u;
        CALL_LEAF(memory_bcdConvert, 0x801C3C2);
        SYNC_CHECK(0x801C3C2, R4, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801C3C2);
    }
    /* 0801C3C2: mov r1, #0xa */
    r1 = 0xA;
    /* 0801C3C4: lsl r1, r1, #8 */
    r1 = (r1 << 8);
    /* 0801C3C6: orr r0, r1 */
    r0 = r0 | r1;
L_0801C3C8:;
    /* 0801C3C8: mov r4, r0 */
    r4 = r0;
    /* 0801C3CA: mov r7, #3 */
    r7 = 3;
L_0801C3CC:;
    /* 0801C3CC: sub r1, r7, #1 */
    r1 = r7 - 1;
    /* 0801C3CE: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 0801C3D0: mov r0, r4 */
    r0 = ADDS(r4, 0);
    /* 0801C3D2: lsr r0, r1 */
    r0 = LSR_REG(r0, (r1 & 0xFF));
    /* 0801C3D4: mov r1, #0xf */
    r1 = 0xF;
    /* 0801C3D6: and r0, r1 */
    r0 = r0 & r1;
    /* 0801C3D8: ldr r1, off_801C44C // =off_801D8D8 */
    r1 = A_off_801D8D8;
    /* 0801C3DA: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0801C3DC: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 0801C3DE: mov r1, r6 */
    r1 = r6;
    /* 0801C3E0: mov r2, #0x40 */
    r2 = 0x40;
    /* 0801C3E2: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        LR = (u32)0x801C3E6 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801C3E6);
        lr = LR;
        RET_ASSERT(0x801C3E6);
    }
    /* 0801C3E6: add r6, #0x40 */
    r6 = r6 + 0x40;
    /* 0801C3E8: sub r7, #1 */
    {
        u32 a = r7, b = 1;
        r7 = a - b;
        if (a != b) {
            goto L_0801C3CC;
        }
    }
    /* 0801C3EA: bne loc_801C3CC */
    /* 0801C3EC: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, and LR is kept as GUEST_CALL keeps it
 */
static void sprite_drawRightAligned3DigitNumber_typed(u32 value, u32 dest_tile_buffer) {
    R0 = value;
    R1 = dest_tile_buffer;
    u32 return_address = LR;
    run(L_sprite_drawRightAligned3DigitNumber);
    LR = return_address;
}

/*
 * sprite_drawRightAligned3DigitNumber(r0 = value, r1 = dest_tile_buffer) -> nothing. The other results its
 * contract lists (r4 r5 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next sprite_drawRightAligned3DigitNumber(void) {
    sprite_drawRightAligned3DigitNumber_typed(R0, R1);
    return DONE;
}

/* ── battle_queueGfxByThreshold_801C3EE ── */
/*
 * battle_queueGfxByThreshold_801C3EE: Proposed name: battle_queueCounterDigitGfxTransfer_801C3EE. Picks a counter digit tile graphic
 * from a table by value and queues its word-aligned VRAM transfer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801C3EE-0801C416 THUMB, bn6f asm00_2.s:29048). Contract: inputs r0 r1 r2 lr; outputs nz c v r0 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801C3EE_typed) */
static Next L_battle_queueGfxByThreshold_801C3EE(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r2 = R2, r3 = R3, r4 = R4, r6 = R6, r7 = R7, lr = LR;
    /* 0801C3EE: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801C3F0: mov r3, #0 */
    r3 = 0;
    /* 0801C3F2: cmp r0, #0x3c */
    if ((s32)r0 > (s32)0x3C) {
        goto L_0801C3FE;
    }
    /* 0801C3F4: bgt loc_801C3FE */
    /* 0801C3F6: add r3, #4 */
    r3 = r3 + 4;
    /* 0801C3F8: cmp r0, #0x19 */
    if ((s32)r0 > (s32)0x19) {
        goto L_0801C3FE;
    }
    /* 0801C3FA: bgt loc_801C3FE */
    /* 0801C3FC: add r3, #4 */
    r3 = r3 + 4;
L_0801C3FE:;
    /* 0801C3FE: mov r0, #0xc */
    r0 = 0xC;
    /* 0801C400: mul r0, r2 */
    r0 = r0 * r2;
    /* 0801C402: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 0801C404: ldr r0, off_801C46C // =off_801D92C */
    r0 = A_off_801D92C;
    /* 0801C406: ldr r0, [r0,r3] */
    r0 = LD32(r0 + r3);
    /* 0801C408: mov r2, #0x14 */
    r2 = 0x14;
    /* 0801C40A: cmp r3, #0xc */
    if ((s32)r3 < (s32)0xC) {
        goto L_0801C410;
    }
    /* 0801C40C: blt loc_801C410 */
    /* 0801C40E: sub r2, #8 */
    r2 = r2 - 8;
L_0801C410:;
    /* 0801C410: bl QueueWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801C414 | 1u;
        CALL_DIRECT(QueueWordAlignedGFXTransfer);
        SYNC_CHECK(0x801C414, R4, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801C414);
    }
    /* 0801C414: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801C3EE_typed(u32 a0, u32 a1, u32 a2) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    u32 return_address = LR;
    run(L_battle_queueGfxByThreshold_801C3EE);
    LR = return_address;
    return R0;
}

/*
 * battle_queueGfxByThreshold_801C3EE(r0 = a0, r1 = a1, r2 = a2) -> r0. The other results its contract lists (nz c v r2 r3 r4 r5 r6 r7
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_queueGfxByThreshold_801C3EE(void) {
    R0 = sub_801C3EE_typed(R0, R1, R2);
    return DONE;
}

/* ── battle_initStripTilesAndOam_801C416 ── */
/*
 * battle_initStripTilesAndOam_801C416: Proposed name: battle_initStripTilesAndOam_801C416. Copies a fixed 10 by
 * 2 block of background tiles from a fixed tile id table, then queues two fixed OAM sprite entries for the
 * battle screen.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801C416-0801C470 THUMB, bn6f asm00_2.s:29075). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initStripTilesAndOam_801C416_typed) */
static Next L_battle_initStripTilesAndOam_801C416(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR;
L_0801C416:;
    /* 0801C416: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0801C418: mov r0, #0x11 */
    r0 = 0x11;
    /* 0801C41A: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801C41C: mov r2, #0 */
    r2 = 0;
    /* 0801C41E: ldr r3, tileIds // =byte_801D904 */
    r3 = A_byte_801D904;
    /* 0801C420: mov r4, #0xa */
    r4 = 0xA;
    /* 0801C422: mov r5, #2 */
    r5 = 2;
    /* 0801C424: bl CopyBackgroundTiles // (j: u32, i: u32, which_tile_block_32x32: u32, tile_ids: *const u16, j_size: u32, i_size: u32 ) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x801C428 | 1u;
        CALL_LEAF(CopyBackgroundTiles, 0x801C428);
        r4 = R4;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x801C428);
    }
    /* 0801C428: ldr r0, dword_801C45C // =0x40780090 */
    r0 = 0x40780090;
    /* 0801C42A: ldr r1, dword_801C460 // =0x9768 */
    r1 = 0x9768;
    /* 0801C42C: mov r2, #1 */
    r2 = 1;
    /* 0801C42E: mov r3, #0 */
    r3 = 0;
    /* 0801C430: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5) LR = (u32)0x801C434 | 1u;
        CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801C434);
        SYNC_CHECK(0x801C434, R4, R5);
        lr = LR;
        RET_ASSERT(0x801C434);
    }
    /* 0801C434: ldr r0, dword_801C464 // =0x40a80090 */
    r0 = 0x40A80090;
    /* 0801C436: ldr r1, dword_801C468 // =0x976c */
    r1 = 0x976C;
    /* 0801C438: mov r2, #1 */
    r2 = 1;
    /* 0801C43A: mov r3, #0 */
    r3 = 0;
    /* 0801C43C: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5) LR = (u32)0x801C440 | 1u;
        CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801C440);
        SYNC_CHECK(0x801C440, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801C440);
    }
    /* 0801C440: pop {r4,r5,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_initStripTilesAndOam_801C416_typed(void) {
    u32 return_address = LR;
    run(L_battle_initStripTilesAndOam_801C416);
    LR = return_address;
    return R0;
}

/*
 * battle_initStripTilesAndOam_801C416() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6
 * r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_initStripTilesAndOam_801C416(void) {
    R0 = battle_initStripTilesAndOam_801C416_typed();
    return DONE;
}

/* ── battleObject_tickCustomGauge_801C470 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battleObject_tickCustomGauge_801C470(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battleObject_tickCustomGauge_801C470(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags(void) {
    return battle_get_flags();
}

BattleEndingCheck check_battle_ending(u32 carried_value);
/* generated wrapper: battle_IsBattleEnding_800A97A calls its typed function check_battle_ending directly (C values, no guest registers) */
static inline u32 call_battle_IsBattleEnding_800A97A(void) {
    return check_battle_ending(0).is_ending;
}

BattleFlagsResult set_battle_flags(u32 flagBits);
/* generated wrapper: battle_setFlags calls its typed function set_battle_flags directly (C values, no guest registers) */
static inline u32 call_battle_setFlags(u32 flagBits) {
    return set_battle_flags(flagBits).flags;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Battle object custom gauge tick (0x801C470).
 * Each tick adds the rate in the object's Timer2 field to the gauge in its Timer
 * field. Once the sum reaches GAUGE_MAX the gauge is clamped there, and unless the
 * battle is ending, flag GAUGE_FLAG is set and the gauge-full sound plays. Nothing
 * happens while the battle is paused, time-stopped, or GAUGE_FLAG is already set. */

#define GAUGE_MAX      0x4000
#define GAUGE_FLAG     2
#define SFX_GAUGE_FULL 0x8F /* sound ID: gauge full (no name yet) */

static void tick_custom_gauge(BattleObject *obj) {
    /* Z is set while the battle is not paused: return while it is. */
    if (!call_battle_isPaused_battleObject_tickCustomGauge_801C470()) {
        return;
    }
    /* Z is set while the battle is not time-stopped: return while it is. */
    if (!call_battle_isTimeStop_battleObject_tickCustomGauge_801C470()) {
        return;
    }
    if (call_battle_getFlags() & GAUGE_FLAG) {
        return;
    }

    u32 rate = obj->Timer2;
    u32 gauge = obj->Timer;
    u32 sum = rate + gauge;
    obj->Timer = sum;

    /* The comparison uses the unclamped sum, as the original does. */
    if (sum < GAUGE_MAX) {
        return;
    }

    obj->Timer = GAUGE_MAX;

    /* Nonzero while the battle is in its end sequence. */
    if (call_battle_IsBattleEnding_800A97A() != 0) {
        return;
    }

    u32 flags = call_battle_setFlags(GAUGE_FLAG);
    call_PlaySoundEffect(SFX_GAUGE_FULL, flags);
}

/* battleObject_tickCustomGauge_801C470: r5 = battle object -> (no results) */
Next battleObject_tickCustomGauge_801C470(void) {
    tick_custom_gauge(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_drawTimerTiles_801C4E4 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
BattleEndingCheck check_battle_ending(u32 carried_value);
BgRowWrite bg_write_tile_row(u32 startColumn, u32 row, u32 layer, u16 *src, s32 count);
TileIdWriteResult write_tile_id_at_block(u32 column, u32 row, u32 screen, u32 tile_id);

/* The gauge is 16 tiles wide on BG map 3, starting at block (7, 1).
 * Each tile holds 0x400 units, in 8 steps of 0x80. */
#define GAUGE_X     7
#define GAUGE_Y     1
#define GAUGE_BG    3
#define GAUGE_WIDTH 16
#define GAUGE_FULL  0x4000

#define GAUGE_TILE_PARTIAL 0x9222 /* +0..7: partly filled tile (+0 = empty) */
#define GAUGE_TILE_FILLED  0x922A /* completely filled tile */
#define GAUGE_TILE_FLASH   0x9232 /* +0..3: flashing colours of a full gauge */

#define FULL_ANIM_FRAMES                          0x70
#define FLASH_COLOUR_FRAMES                       7  /* frames each flash colour is shown */
#define FLASH_COLOUR_MASK                         3  /* four flash colours */
#define LABEL_X                                   13 /* column of the label on a full gauge */
#define LABEL_WIDTH_battle_drawTimerTiles_801C4E4 4  /* tiles in each of the two labels */
#define LABEL_SWITCH_FRAMES                       8  /* frame bit that selects the second label */
#define PARTIAL_STEP_MASK                         7  /* eight fill steps per tile */

/* Full gauge: cycle its colour every 7 frames and switch the 4-tile
 * label in the middle every 8 frames. */
static void draw_full_gauge(Rec_draw_full_gauge_gauge *gauge, u16 *labels) {
    u32 frame = (u32)gauge->unk_00 + 1;
    if (frame >= FULL_ANIM_FRAMES) {
        frame = 0;
    }
    gauge->unk_00 = frame;

    u32 colour = bios_divide(frame, FLASH_COLOUR_FRAMES).quotient & FLASH_COLOUR_MASK;
    fill_background_rect(GAUGE_X, GAUGE_Y, GAUGE_BG, GAUGE_TILE_FLASH + colour, GAUGE_WIDTH, 1);

    u16 *label = (frame & LABEL_SWITCH_FRAMES) != 0 ? labels + LABEL_WIDTH_battle_drawTimerTiles_801C4E4 : labels;
    bg_write_tile_row(LABEL_X, GAUGE_Y, GAUGE_BG, label, LABEL_WIDTH_battle_drawTimerTiles_801C4E4);
}

/* Filling gauge: clear the bar, draw the whole filled tiles, then the
 * partly filled tile that follows them. */
static void draw_filling_gauge(u32 value) {
    fill_background_rect(GAUGE_X, GAUGE_Y, GAUGE_BG, GAUGE_TILE_PARTIAL, GAUGE_WIDTH, 1);

    u32 filled_tiles = value >> 10;
    if (filled_tiles != 0) {
        fill_background_rect(GAUGE_X, GAUGE_Y, GAUGE_BG, GAUGE_TILE_FILLED, filled_tiles, 1);
    }

    u32 partial_step = (value >> 7) & PARTIAL_STEP_MASK;
    write_tile_id_at_block(GAUGE_X + filled_tiles, GAUGE_Y, GAUGE_BG, GAUGE_TILE_PARTIAL + partial_step);
}

/* Draw the battle's timer gauge, unless the battle is ending.
 * gauge: byte 0 = full-gauge animation frame, halfword 0x20 = gauge value.
 * labels: tile ids of the two labels shown on a full gauge. */
static void draw_timer_tiles(Rec_draw_full_gauge_gauge *gauge, u16 *labels) {
    /* the argument only affects a result field that is not used here */
    if (check_battle_ending(0).is_ending != 0) {
        return;
    }

    u32 value = gauge->unk_20;
    if (value >= GAUGE_FULL) {
        draw_full_gauge(gauge, labels);
    } else {
        draw_filling_gauge(value);
    }
}

/* battle_drawTimerTiles_801C4E4(r5 = gauge state); r4-r6 are preserved */
Next battle_drawTimerTiles_801C4E4(void) {
    u32 saved_r4 = R4, gauge = R5, saved_r6 = R6;
    draw_timer_tiles(G(Rec_draw_full_gauge_gauge, gauge), G(u16, A_byte_801C6C0));
    R4 = saved_r4;
    R5 = gauge;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_playCounterHitSound_801C5F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_testFlag0x40_800A8F8(void) {
    return is_battle_flag_0x40_set();
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_playCounterHitSound_801C5F4(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    /* Hit counter values at which each sound level is reached. */
    HIT_COUNTER_LV1 = 0x1500,
    HIT_COUNTER_LV2 = 0x2A00,
    HIT_COUNTER_LV3 = 0x4000,

    /* Sound levels derived from the hit counter. */
    HIT_SFX_LEVEL_NONE = 0,
    HIT_SFX_LEVEL_1 = 1,
    HIT_SFX_LEVEL_2 = 2,
    HIT_SFX_LEVEL_3 = 3,

    /* Main jump-table index during which no level update or sound happens. */
    JUMP_INDEX_COUNTER = 0x50
};

/*
 * Play a counter-hit sound when the hit counter has crossed into a higher
 * threshold than the previous call.  The level (0–3) is stored in the battle
 * object; a sound ID is selected from a u16 table only when the level
 * actually increased and battle flag 0x40 is set.
 */
static void playCounterHitSound(Rec_playCounterHitSound_battleObj *battleObj) {
    /* Bail out while the main jump table is at the excluded index. */
    u8 *indexPtr = eToolkit.MainJumptableIndexPtr;
    if (*indexPtr == JUMP_INDEX_COUNTER) {
        return;
    }

    /* Shift current level → previous level slot. */
    u32 prevLevel = battleObj->unk_18;
    battleObj->unk_19 = prevLevel;

    /* Map the 16-bit hit counter to a new level 0–3. */
    u32 counter = battleObj->unk_20;
    u32 level = HIT_SFX_LEVEL_NONE;
    if (counter >= HIT_COUNTER_LV1) {
        level = HIT_SFX_LEVEL_1;
        if (counter >= HIT_COUNTER_LV2) {
            level = HIT_SFX_LEVEL_2;
            if (counter == HIT_COUNTER_LV3) {
                level = HIT_SFX_LEVEL_3;
            }
        }
    }
    battleObj->unk_18 = level;

    /* Proceed only when battle flag 0x40 reads back as set. */
    if (call_battle_testFlag0x40_800A8F8() != 1) {
        return;
    }

    /* Play a sound only when the level went up compared to the saved previous. */
    u32 newLevel = battleObj->unk_18;
    u32 oldLevel = battleObj->unk_19;
    if (newLevel <= oldLevel) {
        return;
    }

    /* Look up the sound ID: one u16 table entry per level, starting at level 1. */
    u32 soundId = byte_801C6E8[(newLevel - 1)];
    call_PlaySoundEffect_battle_playCounterHitSound_801C5F4(soundId, level);
}

/* battle_playCounterHitSound_801C5F4: update the hit sound level and play its sound if it rose */
Next battle_playCounterHitSound_801C5F4(void) {
    playCounterHitSound(G(Rec_playCounterHitSound_battleObj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_drawOrderBGSelectionArrows_801C640 ── */
BattleEndingCheck check_battle_ending(u32 carried_value);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

TileIdWriteResult write_tile_id_at_block(u32 column, u32 row, u32 screen, u32 tile_id);
/* generated wrapper: bgmap_WriteTileIdAtBlock_800187C calls its typed function write_tile_id_at_block directly (C values, no guest registers) */
static inline void call_bgmap_WriteTileIdAtBlock_800187C(u32 column, u32 row, u32 screen, u32 tile_id) {
    write_tile_id_at_block(column, row, screen, tile_id);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_battle_drawOrderBGSelectionArrows_801C640(u32 src, u32 dest,
                                                                                                   u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

enum {
    GAUGE_COLUMN = 7, /* leftmost tile of the gauge bar */
    GAUGE_ROW = 1,
    GAUGE_BACKGROUND = 3,
    GAUGE_WIDTH_TILES = 16,
    GAUGE_HEIGHT_TILES = 1,
    GAUGE_TILE_EMPTY = 0x9222, /* the partial end tiles follow this one */
    GAUGE_TILE_FULL = 0x922A,
    GAUGE_VALUE_FULL = 0x4000,
    GAUGE_FULL_TILE_SHIFT = 10,   /* value units per whole tile, as a shift */
    GAUGE_PARTIAL_STEP_SHIFT = 7, /* value units per partial step, as a shift */
    GAUGE_PARTIAL_STEP_MASK = 7,
    ORDER_ENTRY_NONE_BLOCK = -2, /* stands in for an order entry of 0 */
    ORDER_TILE_BLOCK_SIZE = 0x20
};

/* Gauge data of the object, layout as this function uses it (padding in Struct2035280). */
typedef struct {
    u8 pad_00[0x18];
    u8 OrderEntry; /* 0x18: selects the tile block to transfer */
    u8 pad_19[0x07];
    u16 GaugeValue; /* 0x20: full at GAUGE_VALUE_FULL */
} OrderGaugeRecord;

/* Draws the gauge bar on the battle background and queues the tile block of the current order entry. */
static void draw_order_bg_selection_arrows(Struct2035280 *object) {
    OrderGaugeRecord *gauge;
    u32 value;
    u32 full_tiles;
    s32 block_index;

    /* Nothing to draw while the battle is ending. */
    if (check_battle_ending(0).is_ending != 0) {
        return;
    }

    /* Lay down the empty bar. */
    fill_background_rect(GAUGE_COLUMN, GAUGE_ROW, GAUGE_BACKGROUND, GAUGE_TILE_EMPTY, GAUGE_WIDTH_TILES,
                         GAUGE_HEIGHT_TILES);

    /* Fill the whole tiles covered by the value. */
    gauge = (OrderGaugeRecord *)object;
    value = gauge->GaugeValue;
    full_tiles = value >> GAUGE_FULL_TILE_SHIFT;
    if (full_tiles != 0) {
        fill_background_rect(GAUGE_COLUMN, GAUGE_ROW, GAUGE_BACKGROUND, GAUGE_TILE_FULL, full_tiles,
                             GAUGE_HEIGHT_TILES);
    }

    /* A gauge at exactly full has no partial end tile. */
    if (value != GAUGE_VALUE_FULL) {
        u32 partial_step = GAUGE_PARTIAL_STEP_MASK & (value >> GAUGE_PARTIAL_STEP_SHIFT);
        u32 end_column = GAUGE_COLUMN + (value >> GAUGE_FULL_TILE_SHIFT);
        call_bgmap_WriteTileIdAtBlock_800187C(end_column, GAUGE_ROW, GAUGE_BACKGROUND, GAUGE_TILE_EMPTY + partial_step);
    }

    /* Pick the tile block for the current order entry. */
    block_index = gauge->OrderEntry;
    if (block_index == 0) {
        block_index = ORDER_ENTRY_NONE_BLOCK;
    }
    block_index -= 1;

    call_QueueEightWordAlignedGFXTransfer_battle_drawOrderBGSelectionArrows_801C640(
        A_battleOrderBgTileIdBlocks + (block_index * ORDER_TILE_BLOCK_SIZE), A_iGfxTransferBuffer,
        ORDER_TILE_BLOCK_SIZE);
}

Next battle_drawOrderBGSelectionArrows_801C640(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6;
    draw_order_bg_selection_arrows(G(Struct2035280, object));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_drawSelectedChipNameAndDamage_801C6EE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);

NameTextTableSelection select_name_text_table(u32 chip_id);

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

BgRowWrite bg_write_tile_row(u32 startColumn, u32 row, u32 layer, u16 *src, s32 count);
/* generated wrapper: bg_writeTileIdRow_80018E0 calls its typed function bg_write_tile_row directly (C values, no guest registers) */
static inline void call_bg_writeTileIdRow_80018E0(u32 startColumn, u32 row, u32 layer, u16 *src, u32 r4) {
    bg_write_tile_row(startColumn, row, layer, src, (s32)r4);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_draw_selected_chip_text_chipData *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_draw_selected_chip_text_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
/* generated wrapper: memory_bcdConvert calls its typed function bcd_convert_memory_bcdConvert directly (C values, no guest registers) */
static inline u32 call_memory_bcdConvert(u32 value) {
    return bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
}

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

ChipCategoryResult classify_chip_category(BattleObject *battleObject, u32 chipId, u32 flags, u32 extra);

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

#define CHIP_FLAG_SHOW_DAMAGE 2

enum {
    CHIP_TEXT_ROW = 0x12,     /* top tile row of the chip text */
    CHIP_TEXT_BG = 3,         /* background block the chip text is drawn in */
    CHIP_TEXT_COLUMNS = 0x11, /* width of the cleared chip text area */
    CHIP_TEXT_ROWS = 2,
    NAME_VRAM = 0x600CB00, /* where the name glyphs are rendered */
    NAME_RENDER_WIDTH = 8,
    NAME_RENDER_LINES = 1,
    DAMAGE_COLUMNS = 9, /* size of the damage text's tile buffer */
    TILE_TOP = 0,       /* each glyph is a top tile and a bottom tile */
    TILE_BOTTOM = 1,
    TILES_PER_DIGIT = 2,
    BCD_DIGIT_MASK = 0xF,
    TILE_DIGIT_0 = 0xD1B8,
    TILE_PLUS_TOP = 0xD1CE,
    TILE_PLUS_BOTTOM = 0xD1CF,
    TILE_MARK_LEFT_TOP = 0xD1D2, /* the mark is two glyph columns wide */
    TILE_MARK_LEFT_BOTTOM = 0xD1D3,
    TILE_MARK_RIGHT_TOP = 0xD1D4,
    TILE_MARK_RIGHT_BOTTOM = 0xD1D5
};

/* layout as this function uses it: the battle actor whose selected chip is shown */
typedef struct {
    u8 pad_00[0x48];
    BattleObject *actor;
} ChipTextBattleRecord;

/* Write a BCD number's glyphs right to left, ending at lastColumn. */
static void write_damage_digits(u16 tiles[CHIP_TEXT_ROWS][DAMAGE_COLUMNS], u32 lastColumn, u32 bcd, u32 digitCount) {
    u32 column = lastColumn;

    do {
        u32 tile = TILE_DIGIT_0 + (bcd & BCD_DIGIT_MASK) * TILES_PER_DIGIT;
        tiles[TILE_TOP][column] = tile;
        tiles[TILE_BOTTOM][column] = tile + 1;
        column--;
        bcd >>= 4;
    } while (--digitCount != 0);
}

/* Build the "damage + bonus" tiles and copy them to the background at the
 * given column. */
static void draw_chip_damage(u32 chipId, u32 damage, u32 bonus, u32 column) {
    u16 tiles[CHIP_TEXT_ROWS][DAMAGE_COLUMNS] = {{0}};

    u32 damageBcd = call_memory_bcdConvert(damage);
    u32 cellCount = call_countHexDigits_8000C5C(damageBcd);
    write_damage_digits(tiles, cellCount - 1, damageBcd, cellCount);

    if (bonus != 0) {
        u32 bonusBcd = call_memory_bcdConvert(bonus);
        u32 bonusDigits = call_countHexDigits_8000C5C(bonusBcd);

        tiles[TILE_TOP][cellCount] = TILE_PLUS_TOP;
        tiles[TILE_BOTTOM][cellCount] = TILE_PLUS_BOTTOM;
        write_damage_digits(tiles, cellCount + bonusDigits, bonusBcd, bonusDigits);
        cellCount += bonusDigits + 1;
    }

    u32 category = classify_chip_category(((ChipTextBattleRecord *)&eStruct2035280)->actor, chipId, 0, 0).category;
    if (category != 0) {
        tiles[TILE_TOP][cellCount] = TILE_MARK_LEFT_TOP;
        tiles[TILE_BOTTOM][cellCount] = TILE_MARK_LEFT_BOTTOM;
        tiles[TILE_TOP][cellCount + 1] = TILE_MARK_RIGHT_TOP;
        tiles[TILE_BOTTOM][cellCount + 1] = TILE_MARK_RIGHT_BOTTOM;
    }

    copy_background_tile_block(column, CHIP_TEXT_ROW, CHIP_TEXT_BG, &tiles[TILE_TOP][0], DAMAGE_COLUMNS,
                               CHIP_TEXT_ROWS);
}

/* Clear the chip text area, then draw the selected chip's name and, for
 * damaging chips, its damage. */
static void draw_selected_chip_text(u32 callerContext, u32 callerAddress) {
    fill_background_rect(0, CHIP_TEXT_ROW, CHIP_TEXT_BG, 0, CHIP_TEXT_COLUMNS, CHIP_TEXT_ROWS);

    ChipSelection_battle_getSelectedChipForUse_800ED90 selection = select_chip_for_use(
        ((ChipTextBattleRecord *)&eStruct2035280)->actor, CHIP_TEXT_COLUMNS, NULL, callerContext, callerAddress);
    if (selection.chips_held == 0) {
        return;
    }

    u32 chipId = selection.chip;
    u32 damage = selection.chip_stat;
    u32 bonus = selection.damage;

    /* render the name; the result is its width in tiles */
    NameTextTableSelection name = select_name_text_table(chipId);
    u32 nameWidth = render_text_entry(name.text_table, name.index, A_byte_203EBA0, NAME_VRAM, NAME_RENDER_WIDTH,
                                      NAME_RENDER_LINES, A_dword_86B7AE0, 0)
                        .glyph_count;

    call_bg_writeTileIdRow_80018E0(0, CHIP_TEXT_ROW, CHIP_TEXT_BG, chip_text_top_row_tiles, nameWidth);
    call_bg_writeTileIdRow_80018E0(0, CHIP_TEXT_ROW + 1, CHIP_TEXT_BG, chip_text_bottom_row_tiles, nameWidth);

    Rec_draw_selected_chip_text_chipData *chipData = call_getChip8021DA8(chipId);
    if (chipData->unk_09 & CHIP_FLAG_SHOW_DAMAGE) {
        draw_chip_damage(chipId, damage, bonus, nameWidth);
    }
}

/* battle_drawSelectedChipNameAndDamage_801C6EE(): r4-r7 preserved */
Next battle_drawSelectedChipNameAndDamage_801C6EE(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    draw_selected_chip_text(R6, R7);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── battle_tickLowHpWarning_801C840 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_tickLowHpWarning_801C840(void) {
    return get_battle_mode();
}

BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_battle_tickLowHpWarning_801C840(void) {
    return check_battle_over().result;
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battle_tickLowHpWarning_801C840(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_tickLowHpWarning_801C840(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    BATTLE_MODE_SHOW_ALIVE_PLAYER_HP = 6, /* the gauge follows the first alive player actor */
    LOW_HP_WARNING_INTERVAL_FRAMES = 45,
    HP_OVERRIDE_NONE = 0xFFFF,
    HP_STYLE_NORMAL = 0,
    HP_STYLE_RISING = 1,
    HP_STYLE_FALLING_OR_LOW = 2,
    HP_COUNT_MIN_STEP = 4,
    HP_CHANGE_INDICATOR_FRAMES = 15
};

/* Per-frame HP gauge update: low-HP warning sound, HP count animation and gauge style. */
static void tick_low_hp_warning(Rec_tick_low_hp_warning_hpDisplay *hpDisplay) {
    Rec_tick_low_hp_warning_actor *actor = hpDisplay->unk_48;

    if (call_GetBattleMode_battle_tickLowHpWarning_801C840() == BATTLE_MODE_SHOW_ALIVE_PLAYER_HP) {
        BattleState *battleState = eToolkit.BattleStatePtr;
        /* The first alive-player slot holds a pointer to the actor. */
        actor = *(Rec_tick_low_hp_warning_actor **)battleState->AlivePlayerActors;
        if (!actor) {
            return;
        }
    }

    /* Sound the warning every 45 active ticks at or below one-quarter HP. */
    if (!call_battle_isBattleOver_battle_tickLowHpWarning_801C840() &&
        call_battle_isPaused_battle_tickLowHpWarning_801C840()) {
        u32 hp = actor->unk_24;
        u32 lowHpThreshold = actor->unk_26 >> 2;

        if (hp <= lowHpThreshold) {
            u32 warningTimer = hpDisplay->unk_06 + 1;
            hpDisplay->unk_06 = warningTimer;
            if (warningTimer >= LOW_HP_WARNING_INTERVAL_FRAMES) {
                hpDisplay->unk_06 = 0;
                call_PlaySoundEffect_battle_tickLowHpWarning_801C840(SOUND_LOW_HP, lowHpThreshold);
            }
        }
    }

    /* Snap to the actor's HP when requested. */
    if (hpDisplay->unk_1C) {
        hpDisplay->unk_24 = actor->unk_24;
    }

    /* An explicit HP override bypasses the counting animation. */
    s32 targetHp = hpDisplay->unk_26;
    s32 displayedHp;
    if (targetHp != HP_OVERRIDE_NONE) {
        displayedHp = hpDisplay->unk_26;
        hpDisplay->unk_24 = displayedHp;
    } else {
        targetHp = actor->unk_24;
        displayedHp = hpDisplay->unk_24;
    }

    /* Count toward the target faster when the HP difference is larger. */
    if (targetHp != displayedHp) {
        if (targetHp < displayedHp) {
            hpDisplay->unk_03 = HP_STYLE_FALLING_OR_LOW;
            displayedHp -= ((displayedHp - targetHp) >> 3) + HP_COUNT_MIN_STEP;
            if (displayedHp < targetHp) {
                displayedHp = targetHp;
            }
        } else {
            hpDisplay->unk_03 = HP_STYLE_RISING;
            displayedHp += ((targetHp - displayedHp) >> 3) + HP_COUNT_MIN_STEP;
            if (displayedHp > targetHp) {
                displayedHp = targetHp;
            }
        }

        hpDisplay->unk_24 = displayedHp;
        hpDisplay->unk_05 = HP_CHANGE_INDICATOR_FRAMES;
        return;
    }

    /* Keep the HP change indicator for 15 ticks after counting stops. */
    u32 changeTimer = hpDisplay->unk_05;
    if (changeTimer) {
        --changeTimer;
        hpDisplay->unk_05 = changeTimer;
        if (changeTimer) {
            return;
        }
    }

    /* Keep the low-HP indicator active unless HP is overridden. */
    if (hpDisplay->unk_26 == HP_OVERRIDE_NONE && targetHp <= actor->unk_26 >> 2) {
        hpDisplay->unk_03 = HP_STYLE_FALLING_OR_LOW;
    } else {
        hpDisplay->unk_03 = HP_STYLE_NORMAL;
    }
}

Next battle_tickLowHpWarning_801C840(void) {
    tick_low_hp_warning(G(Rec_tick_low_hp_warning_hpDisplay, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_drawHPNumber_801C906 ── */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum {
    HP_DIGITS = 4,
    HP_DIGIT_TILES = 0xD1A0, /* tile and palette of the digit 0; its lower half is the next tile */
    HP_BLANK_DIGITS = 0xAAAA,
    HP_DIGIT_MASK_chatbox_drawHPNumber_801C906 = 0xF,
    HP_DIGIT_BITS_chatbox_drawHPNumber_801C906 = 4,
    HP_ROWS = 2,
    HP_TILE_BLOCK = 3,
    HP_PALETTE_BYTES = 32
};

/* The HP window; layout as this function uses it. */
typedef struct {
    u8 pad_00;
    u8 Column;
    u8 Row;
    u8 Palette;
    u8 pad_04[0x20];
    u16 ShownHP;
} HPWindow;

/* Write the HP into the background, with blanks in front of a short number, and load the palette of its state. */
static void draw_hp_number(const HPWindow *window) {
    u16 tiles[HP_ROWS][HP_DIGITS];
    u32 digits = bcd_convert_memory_bcdConvert(window->ShownHP, 0, 0).packed_digits;

    digits |=
        HP_BLANK_DIGITS << count_hex_digits_countHexDigits_8000C5C(digits) * HP_DIGIT_BITS_chatbox_drawHPNumber_801C906;
    for (s32 column = HP_DIGITS - 1; column >= 0; column--) {
        u32 tile = HP_DIGIT_TILES + (digits & HP_DIGIT_MASK_chatbox_drawHPNumber_801C906) * HP_ROWS;
        tiles[0][column] = tile;
        tiles[1][column] = tile + 1;
        digits >>= HP_DIGIT_BITS_chatbox_drawHPNumber_801C906;
    }
    copy_background_tile_block(window->Column + 1, window->Row, HP_TILE_BLOCK, tiles[0], HP_DIGITS, HP_ROWS);
    queue_eight_word_transfer(off_801C970.unk_00 + window->Palette * HP_PALETTE_BYTES, off_801C970.unk_04,
                              off_801C970.unk_08);
}

/* chatbox_drawHPNumber_801C906(r5 = HP window) */
Next chatbox_drawHPNumber_801C906(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_hp_number(G(HPWindow, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initObjectStoryFlags_801C984 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u16 story_flag_from_battle_state(u32 caller_value);
/* generated wrapper: battle_getStoryFlagFromBattleState_802CE60 calls its typed function story_flag_from_battle_state directly (C values, no guest registers) */
static inline u32 call_battle_getStoryFlagFromBattleState_802CE60(u32 caller_value) {
    return story_flag_from_battle_state(caller_value);
}

/* battle_initObjectStoryFlags_801C984: sets the AI data's first story-flag byte
 * to 1 if battle story flag 0 is set, else 0, then does the same for flag 1
 * into the second byte. */
static void init_object_story_flags(AIData *aiData) {
    u32 firstFlag = call_battle_getStoryFlagFromBattleState_802CE60(0);
    aiData->BPwrAtk = (firstFlag != 0) ? 1 : 0;

    u32 secondFlag = call_battle_getStoryFlagFromBattleState_802CE60(1);
    aiData->PoisonTickCounter = (secondFlag != 0) ? 1 : 0;
}

/* battle_initObjectStoryFlags_801C984(r5 = AI data) -> no registers or flags */
Next battle_initObjectStoryFlags_801C984(void) {
    init_object_story_flags(G(AIData, R5));
    RETURN_TO_CALLER();
}

/* ── syncCurrentFieldsAndNotify_801C9A4 ── */
/* syncCurrentFieldsAndNotify_801C9A4: 0801C9A4-0801C9C8 THUMB, bn6f asm00_2.s:29262.
 * Keeps two preset tile blocks on the background in step with their latest
 * preset indices: when an index differs from the one last drawn, it is
 * remembered and that block is redrawn at its column. */

enum { FIRST_PRESET_COLUMN = 6, SECOND_PRESET_COLUMN = 0x1A };

/* layout as this function uses it; lies in a gap of Struct2035280 */
typedef struct {
    u8 pad_00[0x07];
    u8 FirstPreset;
    u8 FirstPresetDrawn;
    u8 SecondPreset;
    u8 SecondPresetDrawn;
} PresetSyncRecord;

DrawPresetTileBlockResult draw_preset_tile_block(u32 column, u32 preset_index, u32 caller_value_a,
                                                 Struct2035280 *caller_value_b);

static void sync_current_fields_and_notify(Struct2035280 *record, u32 copy_end_ptr, u32 caller_value) {
    PresetSyncRecord *presets = (PresetSyncRecord *)record;

    u8 first_preset = presets->FirstPreset;
    if (presets->FirstPresetDrawn != first_preset) {
        presets->FirstPresetDrawn = first_preset;
        copy_end_ptr = draw_preset_tile_block(FIRST_PRESET_COLUMN, first_preset, caller_value, record).copy_end_ptr;
    }

    u8 second_preset = presets->SecondPreset;
    if (presets->SecondPresetDrawn != second_preset) {
        presets->SecondPresetDrawn = second_preset;
        copy_end_ptr = draw_preset_tile_block(SECOND_PRESET_COLUMN, second_preset, caller_value, record).copy_end_ptr;
    }
}

/* Thin adapter: registers in, one typed call, registers out. */
Next syncCurrentFieldsAndNotify_801C9A4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    sync_current_fields_and_notify(G(Struct2035280, R5), R3, R4);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── background_drawPresetTileBlock_801C9C8 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

/* Preset tile block layout: drawn in one fixed tile row, in one tile block,
 * and 4 tiles wide by 2 tiles tall. */
enum {
    PRESET_BLOCK_ROW = 2,
    PRESET_BLOCK_TILE_BLOCK = 3,
    PRESET_BLOCK_WIDTH_TILES = 4,
    PRESET_BLOCK_HEIGHT_TILES = 2,
};

/* Draws one preset block of 4x2 tiles at the given column. Each preset is a
 * 16-byte record in the tile-id table; preset_index selects the record. The
 * two caller values come back as they went in. The kept values of the result
 * are not produced here: drawing leaves them untouched. */
DrawPresetTileBlockResult draw_preset_tile_block(u32 column, u32 preset_index, u32 caller_value_a,
                                                 Struct2035280 *caller_value_b) {
    u16 *tile_ids = (u16 *)(byte_801D964 + (preset_index << 4));
    CopyTilesResult copied = copy_background_tile_block(column, PRESET_BLOCK_ROW, PRESET_BLOCK_TILE_BLOCK, tile_ids,
                                                        PRESET_BLOCK_WIDTH_TILES, PRESET_BLOCK_HEIGHT_TILES);

    DrawPresetTileBlockResult out = {0};
    out.copy_end_ptr = copied.tile_ptr;
    out.caller_value_a = caller_value_a;
    out.caller_value_b = caller_value_b;
    return out;
}

/* Adapter: column and preset index in; copy end, caller values and kept values out. */
Next background_drawPresetTileBlock_801C9C8(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    DrawPresetTileBlockResult out = draw_preset_tile_block(R0, R1, R4, G(Struct2035280, R5));
    R4 = out.caller_value_a;
    R5 = (u32)(uintptr_t)out.caller_value_b;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sprite_queueOamPair ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Queue the two OAM entries that make up the pair. The entry attributes are fixed
 * constants, and both entries use the same layer and list position. */
#define OAM_PAIR_FIRST_ATTR01  0x8064403Fu
#define OAM_PAIR_FIRST_ATTR2   0xE370u
#define OAM_PAIR_SECOND_ATTR01 0x0084803Fu
#define OAM_PAIR_SECOND_ATTR2  0xE378u
#define OAM_PAIR_LAYER         0u
#define OAM_PAIR_POSITION      6

static void queue_oam_pair(void) {
    queue_sprite_oam_entry(OAM_PAIR_FIRST_ATTR01, OAM_PAIR_FIRST_ATTR2, OAM_PAIR_LAYER, OAM_PAIR_POSITION);
    queue_sprite_oam_entry(OAM_PAIR_SECOND_ATTR01, OAM_PAIR_SECOND_ATTR2, OAM_PAIR_LAYER, OAM_PAIR_POSITION);
}

Next sprite_queueOamPair(void) {
    queue_oam_pair();
    RETURN_TO_CALLER();
}

/* ── object_countdownTimer_801CA0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_flags_clearBits_eStruct2035280_801BED6_object_countdownTimer_801CA0C(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_object_countdownTimer_801CA0C(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

/* object_countdownTimer_801CA0C: 0801CA0C-0801CA28 THUMB, bn6f asm00_2.s:29337
 *
 * Counts down the object's timer byte. While it is still above zero, nothing
 * else happens. When it reaches zero, clears the expiry bit in the flags word
 * and dispatches the battle screen update for that same bit. */
#define TIMER_EXPIRED_UPDATE_BIT 0x100

static void tick_countdown_timer(BattleObject *obj) {
    /* this byte serves as the countdown here */
    if (--obj->PhaseInitialized != 0) {
        return;
    }

    /* the condition flags left by the clear are not needed: the dispatch
     * overwrites them, and callers of this function do not read them */
    call_flags_clearBits_eStruct2035280_801BED6_object_countdownTimer_801CA0C(TIMER_EXPIRED_UPDATE_BIT);
    call_dispatch_801DACC_object_countdownTimer_801CA0C(TIMER_EXPIRED_UPDATE_BIT);
}

/* object_countdownTimer_801CA0C: r5 = object; the object pointer is preserved */
Next object_countdownTimer_801CA0C(void) {
    tick_countdown_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_advanceCounterMod64_801CA28 ── */
/* Mask that wraps the counter back to 0 after 63: the original keeps the value in 6 bits. */
#define COUNTER_WRAP_MASK 0x3F

/* Advance a byte frame counter by one, wrapping at 64. */
static void advance_wrapping_counter(u8 *counter) {
    u32 next = (*counter + 1) & COUNTER_WRAP_MASK;
    *counter = next;
}

Next battle_advanceCounterMod64_801CA28(void) {
    advance_wrapping_counter(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── ow_drawTilePatchByState ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);

/* ow_drawTilePatchByState (0801CA34): when an overworld object's state byte is on a
 * 32-step boundary, redraws a two-row patch of background tiles: state 0 copies the
 * patch graphic, any later boundary fills the patch with tile 0. */

enum {
    STATE_BOUNDARY_MASK = 0x1F, /* the patch changes only when these state bits are clear */
    STATE_ERASE_START = 0x20,   /* from this state on, the patch is filled with the blank tile */
    PATCH_RIGHT_COLUMN = 0x16,  /* start column of a patch with no extra width */
    PATCH_BASE_WIDTH = 8,
    PATCH_ROW_ow_drawTilePatchByState = 4,
    PATCH_HEIGHT_ow_drawTilePatchByState = 2,
    PATCH_TILE_BLOCK_ow_drawTilePatchByState = 3,
    PATCH_BLANK_TILE = 0
};

typedef struct {
    u32 column;   /* patch start column; the state byte when nothing is drawn */
    u32 row;      /* row after the drawing loop; the state's low bits when nothing is drawn */
    u32 offset;   /* offset of the last cell drawn */
    u32 tiles;    /* tile source pointer after the copy, or the fill tile */
    u32 nz_value; /* value that gives the final N and Z flags */
    bool carry;
    bool overflow;
} TilePatchResult;

static TilePatchResult draw_tile_patch(Rec_draw_tile_patch_obj *obj, u32 prior_offset, u32 prior_tiles,
                                       bool prior_carry, bool prior_overflow) {
    u8 state = obj->unk_00;
    /* Each patch variant widens the patch to the left by a number of columns. */
    u8 extra_width = dword_801CA7C[obj->unk_0B];
    u32 column = PATCH_RIGHT_COLUMN - extra_width;
    u32 width = PATCH_BASE_WIDTH + extra_width;
    TilePatchResult result;

    if ((state & STATE_BOUNDARY_MASK) != 0) {
        /* Between boundaries: nothing is drawn. */
        result.column = state;
        result.row = state & STATE_BOUNDARY_MASK;
        result.offset = prior_offset;
        result.tiles = prior_tiles;
        result.nz_value = result.row;
        result.carry = prior_carry;
        result.overflow = prior_overflow;
        return result;
    }

    result.column = column;

    if (state < STATE_ERASE_START) {
        CopyTilesResult copy = copy_background_tile_block(column, PATCH_ROW_ow_drawTilePatchByState,
                                                          PATCH_TILE_BLOCK_ow_drawTilePatchByState, byte_801D984, width,
                                                          PATCH_HEIGHT_ow_drawTilePatchByState);
        result.row = copy.row;
        result.offset = copy.offset;
        result.tiles = copy.tile_ptr;
        /* Flags of the copy loop's last row compare. */
        result.nz_value = copy.row - copy.end_row;
        result.carry = copy.row >= copy.end_row;
        result.overflow = (((copy.row ^ copy.end_row) & (copy.row ^ (copy.row - copy.end_row))) >> 31) != 0;
        return result;
    }

    result.offset =
        fill_background_rect(column, PATCH_ROW_ow_drawTilePatchByState, PATCH_TILE_BLOCK_ow_drawTilePatchByState,
                             PATCH_BLANK_TILE, width, PATCH_HEIGHT_ow_drawTilePatchByState);
    result.row = PATCH_ROW_ow_drawTilePatchByState + PATCH_HEIGHT_ow_drawTilePatchByState;
    result.tiles = PATCH_BLANK_TILE;
    /* The fill loop ends on an equal row compare. */
    result.nz_value = 0;
    result.carry = true;
    result.overflow = false;
    return result;
}

Next ow_drawTilePatchByState(void) {
    u32 saved_r4 = R4, object = R5;
    TilePatchResult res = draw_tile_patch(G(Rec_draw_tile_patch_obj, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = res.column, R1 = res.row, R2 = res.offset, R3 = res.tiles;
    R4 = saved_r4, R5 = object;
    SET_FLAGS_NZ(res.nz_value);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── background_drawTileStrips_801CA80 ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

#define NAME_ROWS_END    8 /* screen row after the last label (4 labels, 2 rows each) */
#define LABEL_WIDTH      9 /* tiles per label row */
#define LABEL_HEIGHT     2
#define LABEL_LIST_END   0xFF
#define LABEL_FIRST_TILE 0xD1DA /* tilemap entry of the first label's top-left tile */
#define SCREEN_COLUMNS   0x1E

/* The object that owns the labels; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x28];
    u16 ColumnsFromRight[NAME_ROWS_END / LABEL_HEIGHT]; /* one per label */
} LabelStripObject;

/* Draw up to four 9x2-tile labels, stacked from the top of the background. Each
 * list entry says how many columns from the right screen edge its label starts;
 * 0xFF ends the list. tile_pointer receives what each tile copy leaves. */
static void draw_right_aligned_labels(const LabelStripObject *object, u32 *tile_pointer) {
    u16 tile_ids[LABEL_HEIGHT][LABEL_WIDTH];

    for (u32 row = 0; row != NAME_ROWS_END; row += LABEL_HEIGHT) {
        u32 columns_from_right = object->ColumnsFromRight[row / LABEL_HEIGHT];
        if (columns_from_right == LABEL_LIST_END) {
            break;
        }

        /* each label's tiles are stored column by column: top, then bottom */
        u32 tile = LABEL_FIRST_TILE + LABEL_WIDTH * row;
        for (u32 x = 0; x != LABEL_WIDTH; x++) {
            tile_ids[0][x] = tile++;
            tile_ids[1][x] = tile++;
        }

        *tile_pointer = copy_background_tile_block(SCREEN_COLUMNS - columns_from_right, row, 0, &tile_ids[0][0],
                                                   LABEL_WIDTH, LABEL_HEIGHT)
                            .tile_ptr;
    }
}

/* background_drawTileStrips_801CA80(r5 = object); r4-r6 are preserved, r3 is left as the last tile copy left it */
Next background_drawTileStrips_801CA80(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6;
    draw_right_aligned_labels(G(LabelStripObject, object), &R3);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateAnimAndState_801CADC ── */
NaviStatsByte read_navi_stats_byte(u32 alliance, u32 offset);
u32 load_beast_outform_gfx(u32 form, Rec_load_beast_outform_gfx_r5 *obj);
void update_emotion_window(EmotionWindow *window);
void tick_pwr_atk_presses(Rec_tick_pwr_atk_presses_obj *obj);

/* battleObject_updateAnimAndState_801CADC: 0801CADC-0801CB38 THUMB, bn6f asm00_2.s:29480 */

enum {
    FORM_FROM_NAVI_STATS = 0xFF,   /* requested form: take the one in the player navi's stats */
    NAVI_STATS_FORM_OFFSET = 0x29, /* NaviStats byte holding the navi's form */
    SHOWN_FORM_NONE = 0xFF,        /* shown form that never starts a change countdown */
    FORM_CHANGE_FRAMES = 10,
    FORM_BLINK_BIT = 2 /* countdown bit that switches to the blink form */
};

/* Bytes of the battle display record that Struct2035280 leaves as padding; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    u8 FormChangeTimer; /* 0x14: frames left in a change of form */
    u8 ShownForm;       /* 0x15 */
    u8 pad_16[0x9];
    u8 BlinkForm; /* 0x1F: form drawn on part of the change countdown */
} FormDisplayRecord;

/* Per-frame form graphics update of the battle display record, then the Power Attack press tick. */
static void battleObject_updateAnimAndState(Struct2035280 *record) {
    FormDisplayRecord *display = (FormDisplayRecord *)record;
    u32 form_id = record->NaviStatusGfxIdx;
    u32 drawn_form;
    u32 shown_result;

    /* No form requested: fall back to the player navi's stats byte. */
    if (form_id == FORM_FROM_NAVI_STATS) {
        BattleState *battle_state = eToolkit.BattleStatePtr;
        form_id = read_navi_stats_byte(battle_state->PlayerSide, NAVI_STATS_FORM_OFFSET).value;
    }

    drawn_form = form_id;
    if (display->FormChangeTimer == 0) {
        /* Idle: when the requested form differs from the shown one, start the countdown. */
        u32 shown_form = display->ShownForm;
        if (form_id != shown_form && shown_form != SHOWN_FORM_NONE) {
            display->FormChangeTimer = FORM_CHANGE_FRAMES;
        }
    } else {
        u32 frames_left = --display->FormChangeTimer;
        if (frames_left == 0) {
            /* Countdown finished: show the requested form now. */
            display->ShownForm = form_id;
        } else if (frames_left & FORM_BLINK_BIT) {
            drawn_form = display->BlinkForm;
        }
    }

    /* A form loads its graphics; form 0 runs the plain animation update. */
    if (drawn_form != 0) {
        shown_result = load_beast_outform_gfx(drawn_form, (Rec_load_beast_outform_gfx_r5 *)record);
    } else {
        update_emotion_window((EmotionWindow *)record);
        shown_result = drawn_form;
    }
    display->ShownForm = shown_result;

    tick_pwr_atk_presses((Rec_tick_pwr_atk_presses_obj *)record);
}

/* Thin adapter: registers in, typed function. */
Next battleObject_updateAnimAndState_801CADC(void) {
    u32 saved_r5 = R5;
    battleObject_updateAnimAndState(G(Struct2035280, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_updateObjectAnim_801CB38 ── */
EmotionPaletteResult resolve_priority_emotion_palette(const EmotionPaletteRecord *record);
EmotionPaletteResult resolve_emotion_palette_for_object(Rec_load_beast_outform_gfx_r5 *battleObject);
u32 battle_should_use_simple_anim_mode(void);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum {
    EMOTION_TIMER_RESTART = 0xFF,
    EMOTION_CHANGE_FRAMES = 12,
    EMOTION_BLINK_BIT = 2, /* of the timer: show the emotion from before the change */
    EMOTION_3 = 3,         /* blinks with a palette, not with a picture */
    EMOTION_BLINK_END = 5, /* from here on the emotions do not blink */
    EMOTION_PICTURE_VRAM = 0x06017680,
    EMOTION_PICTURE_BYTES = 0x100,
    MOOD_PICTURE_BYTES = 0x80,
    MOOD_MAX = 10,
    EMOTION_PALETTE_BYTES_battle_updateObjectAnim_801CB38 = 0x20
};

/* Take over the emotion and the mood of the object. Returns the emotion to show. */
static u32 read_emotion(EmotionWindow *window) {
    EmotionPaletteResult now;

    if (window->BlinkTimer == EMOTION_TIMER_RESTART) {
        window->BlinkTimer = 0;
        now = resolve_emotion_palette_for_object((Rec_load_beast_outform_gfx_r5 *)window);
        window->Emotion = window->LastEmotion = now.palette;
        window->Mood = window->LastMood = now.mood;
        return now.palette;
    }
    if (window->ForcedEmotion != 0) {
        return window->ForcedEmotion;
    }

    if (window->Unk_17 != 0 && window->Unk_16 == 0) {
        now = resolve_emotion_palette_for_object((Rec_load_beast_outform_gfx_r5 *)window);
    } else {
        now = resolve_priority_emotion_palette((const EmotionPaletteRecord *)window);
    }
    if (window->NoBlink) {
        window->Emotion = now.palette;
    } else if (now.palette != window->Emotion) {
        window->LastEmotion = window->Emotion;
        window->LastMood = window->Mood;
        window->Emotion = now.palette;
        window->Mood = now.mood;
        window->BlinkTimer = EMOTION_CHANGE_FRAMES;
    } else if (now.mood != window->Mood) {
        window->LastMood = window->Mood;
        window->Mood = now.mood;
    }
    return now.palette;
}

/* Count the blink timer down. Returns true in the frames that show what was there before. */
static bool tick_emotion_blink(EmotionWindow *window) {
    if (window->BlinkTimer == 0) {
        return false;
    }
    return window->BlinkTimer-- & EMOTION_BLINK_BIT;
}

/* One frame of the emotion window: blink after a change, and load the picture of the emotion, the one of the mood and the
 * palette. */
void update_emotion_window(EmotionWindow *window) {
    u32 emotion = read_emotion(window);
    bool show_last = false;

    if (emotion < EMOTION_BLINK_END && emotion != EMOTION_3) {
        show_last = tick_emotion_blink(window);
        if (show_last) {
            emotion = window->LastEmotion;
        }
    }
    queue_eight_word_transfer(off_801CD08[emotion], EMOTION_PICTURE_VRAM, EMOTION_PICTURE_BYTES);

    u32 mood_picture = A_gfxData_872D914;
    if (battle_should_use_simple_anim_mode()) {
        u32 mood = show_last ? window->LastMood : window->Mood;
        mood_picture = A_blankBattleObjectGFXTransferChunks + (MOOD_MAX - mood) * MOOD_PICTURE_BYTES;
    }
    queue_eight_word_transfer(mood_picture, EMOTION_PICTURE_VRAM + EMOTION_PICTURE_BYTES, MOOD_PICTURE_BYTES);

    u32 palette = A_battleObjectAnimPalettes_872F114 + emotion * EMOTION_PALETTE_BYTES_battle_updateObjectAnim_801CB38;
    if (window->Emotion == EMOTION_3 && tick_emotion_blink(window)) {
        palette = A_byte_801CD80;
    }
    queue_eight_word_transfer(palette, A_byte_30016D0, EMOTION_PALETTE_BYTES_battle_updateObjectAnim_801CB38);
}

/* battle_updateObjectAnim_801CB38(r5 = emotion window); keeps r0 */
Next battle_updateObjectAnim_801CB38(void) {
    u32 saved_r0 = R0, saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_emotion_window(G(EmotionWindow, R5));
    R0 = saved_r0, R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_loadBeastOutFormGfx_801CC34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(u32 src, u32 dest,
                                                                                                  u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

EmotionPaletteResult resolve_emotion_palette_for_object(Rec_load_beast_outform_gfx_r5 *battleObject);

enum {
    FORM_TILE_BYTES = 0x100,    /* tile data of one Beast Out form */
    FORM_TILE_VRAM = 0x6017680, /* where the form's tiles go; its sprite palette follows them */
    FORM_SPRITE_PALETTE_BYTES = 0x80,
    ANIM_REFRESH_REQUEST = 0xFF, /* marks the object's GFX as needing a refresh */
    STATUS_GFX_PENDING = 0xFF,
    ALTERNATE_PALETTE_EMOTION = 3, /* emotion that can select the second sub-palette */
    EMOTION_PALETTE_BYTES = 0x20,
    EMOTION_PALETTES_PER_FORM = 2
};

/* Queue the tile, sprite-palette and emotion-palette GFX of a Beast Out form.
 * The tiles and sprite palette are only queued when the object does not show this form yet.
 * Returns the form unchanged. */
u32 load_beast_outform_gfx(u32 form, Rec_load_beast_outform_gfx_r5 *obj) {
    u32 gfx_index = byte_801CDDC[form - 1];

    if (form != obj->unk_15) {
        u32 tile_src = A_beastOutFormTiles_872D094 + gfx_index * FORM_TILE_BYTES;
        call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(tile_src, FORM_TILE_VRAM,
                                                                                       FORM_TILE_BYTES);
        call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(
            A_gfxData_872D014, FORM_TILE_VRAM + FORM_TILE_BYTES, FORM_SPRITE_PALETTE_BYTES);
        obj->unk_10 = ANIM_REFRESH_REQUEST;
    }

    EmotionPaletteResult emotion = resolve_emotion_palette_for_object(obj);

    /* A pending status GFX together with that emotion selects the second sub-palette */
    u32 sub_palette = 0;
    if (((Struct2035280 *)obj)->NaviStatusGfxIdx == STATUS_GFX_PENDING &&
        emotion.palette == ALTERNATE_PALETTE_EMOTION) {
        sub_palette = 1;
    }

    /* The old value is loaded and not used before it is replaced */
    (void)obj->unk_10;
    obj->unk_10 = sub_palette;

    u32 palette_src = A_beastOutEmotionPaletteGfx_872D694 +
                      gfx_index * (EMOTION_PALETTES_PER_FORM * EMOTION_PALETTE_BYTES) +
                      sub_palette * EMOTION_PALETTE_BYTES;
    call_QueueEightWordAlignedGFXTransfer_battleObject_loadBeastOutFormGfx_801CC34(palette_src, A_byte_30016D0,
                                                                                   EMOTION_PALETTE_BYTES);

    return form;
}

/* battleObject_loadBeastOutFormGfx_801CC34:
 *   in: r0 r4 r5 r6 r10   out: r0 r4 r5 r6 r7 */
Next battleObject_loadBeastOutFormGfx_801CC34(void) {
    R0 = load_beast_outform_gfx(R0, G(Rec_load_beast_outform_gfx_r5, R5));
    RETURN_TO_CALLER();
}

/* ── battle_ai_tickPwrAtkPresses_801CC94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PlayerLookupResult find_player_object(void);
/* generated wrapper: battle_preUpdateAndGetPlayerObject_80103EC calls its typed function find_player_object directly (C values, no guest registers) */
static inline BattleObject *call_battle_preUpdateAndGetPlayerObject_80103EC(void) {
    return find_player_object().object;
}

u32 count_active_navi_bonuses(BattleObject *r5_in);
/* generated wrapper: countActiveNaviBonuses_800FE52 calls its typed function count_active_navi_bonuses directly (C values, no guest registers) */
static inline u32 call_countActiveNaviBonuses_800FE52(BattleObject *r5_in) {
    return count_active_navi_bonuses(r5_in);
}

u32 advance_secondary_rng(void);
/* generated wrapper: GetPositiveSignedRNGSecondary calls its typed function advance_secondary_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNGSecondary(void) {
    return advance_secondary_rng();
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

#define PWRATK_PRESS_FRAMES    0x0C /* frames per press */
#define PWRATK_CHECK_INTERVAL  0x14 /* frames between "start pressing?" checks */
#define PWRATK_UNK17_NONE      0xFF /* the only unk_17 value that lets the bonus check run when unk_15 is set */
#define PWRATK_FLASH_TIMER_BIT 2    /* the blank GFX is queued on frames where the press timer has this bit */
#define PWRATK_BLANK_GFX_SIZE  0x20 /* bytes of blank GFX queued */

/* Battle AI: simulate the 1-2 button presses of a power attack.
 * While idle, every PWRATK_CHECK_INTERVAL frames decide whether to start pressing
 * (always when charge allowed, or when the player has navi bonuses), choosing
 * 1 or 2 presses at random. While pressing, count down each press and flash
 * a palette slot via a blank GFX transfer. */
void tick_pwr_atk_presses(Rec_tick_pwr_atk_presses_obj *obj) {
    u8 pressesLeft = obj->unk_1D;

    if (pressesLeft == 0) {
        u16 timer = obj->unk_38 - 1;
        if (timer == 0) {
            bool startPressing;
            if (obj->unk_15 != 0) {
                startPressing =
                    (obj->unk_17 == PWRATK_UNK17_NONE) &&
                    call_countActiveNaviBonuses_800FE52(call_battle_preUpdateAndGetPlayerObject_80103EC()) != 0;
            } else if (obj->unk_1E != 0) {
                startPressing = true;
            } else {
                startPressing =
                    call_countActiveNaviBonuses_800FE52(call_battle_preUpdateAndGetPlayerObject_80103EC()) != 0;
            }
            if (startPressing) {
                u32 rng = call_GetPositiveSignedRNGSecondary();
                obj->unk_1D = (rng & 1) + 1;
                obj->unk_0F = PWRATK_PRESS_FRAMES;
            }
            timer = PWRATK_CHECK_INTERVAL;
        }
        obj->unk_38 = timer;
        return;
    }

    /* Currently pressing: count down this press */
    u8 pressTimer = obj->unk_0F;
    obj->unk_0F = pressTimer - 1;
    if (pressTimer == 1) {
        obj->unk_1D = pressesLeft - 1;
        obj->unk_0F = PWRATK_PRESS_FRAMES;
    }
    if (pressTimer & PWRATK_FLASH_TIMER_BIT) {
        queue_eight_word_transfer(A_byte_801CDA4, A_byte_30016D0, PWRATK_BLANK_GFX_SIZE);
    }
}

/* battle_ai_tickPwrAtkPresses_801CC94(r5 = battle object) */
Next battle_ai_tickPwrAtkPresses_801CC94(void) {
    u32 object = R5;
    tick_pwr_atk_presses(G(Rec_tick_pwr_atk_presses_obj, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── palette_QueueObjectPalettePair_801CDEC ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* Object contact states that get no sprite entries. */
static const u8 PALETTE_SKIP_CONTACT_STATE_A = 5;
static const u8 PALETTE_SKIP_CONTACT_STATE_B = 6;

/* Packed attribute words and attribute2 values for the two sprite entries. */
static const u32 PALETTE_PAIR_ATTR01_A = 0x80004012;
static const u32 PALETTE_PAIR_ATTR01_B = 0x40200012;
static const u32 PALETTE_PAIR_ATTR2_A = 0xCBB4;
static const u32 PALETTE_PAIR_ATTR2_B = 0xCBBC;

/* Queue the pair of sprite entries for an object, unless its contact state is 5 or 6. The object's
 * panel X, shifted into bits 16..23, is added to the horizontal position of both. */
static void queue_object_palette_pair(BattleObject *object) {
    u8 contactState = object->ContactState;
    if (contactState == PALETTE_SKIP_CONTACT_STATE_B || contactState == PALETTE_SKIP_CONTACT_STATE_A) {
        return;
    }

    u32 xOffset = object->PanelX << 16;
    queue_sprite_oam_entry(PALETTE_PAIR_ATTR01_A + xOffset, PALETTE_PAIR_ATTR2_A, 0, 0);
    queue_sprite_oam_entry(PALETTE_PAIR_ATTR01_B + xOffset, PALETTE_PAIR_ATTR2_B, 0, 0);
}

Next palette_QueueObjectPalettePair_801CDEC(void) {
    queue_object_palette_pair(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── stateMachine_stepDispatch_801CE28 ── */
/* stateMachine_stepDispatch_801CE28: 0801CE28-0801CE6C THUMB, bn6f asm00_2.s:29901 */

void screen_fade_out_step_tick(Rec_screen_fade_out_step_tick_fade *fade);
void chatbox_step_text_printer(Rec_chatbox_step_text_printer_chatbox *chatbox);
void clear_word_slices_step(Rec_clear_word_slices_step_task *task);
void raise_flag_8000_and_dispatch(void);

enum {
    /* state byte: byte offset of the handler in the handler table */
    STEP_FADE_OUT = 0x0,
    STEP_TEXT_PRINTER = 0x4,
    STEP_CLEAR_FLAG_SLICES = 0x8,
    STEP_RAISE_FLAG = 0xC,

    /* the step counter stops short of this value while the text printer holds it */
    STEP_COUNT_HOLD = 5,

    /* phases of byte_2036848 in which the text printer holds the counter */
    PRINTER_PHASE_HOLD_EARLY = 2,
    PRINTER_PHASE_HOLD_LATE = 4
};

/* Advances the step counter at byte_2036847, then runs the handler for the state byte at
 * byte_2036840 on that state block. The counter is not advanced to 5 while the text printer
 * state is in phase 2 or 4. */
static void step_state_and_run_handler(void) {
    u32 state = byte_2036840.unk_00;
    u32 next_count = byte_2036847 + 1;

    bool hold = false;
    if (next_count == STEP_COUNT_HOLD && state == STEP_TEXT_PRINTER) {
        u32 phase = byte_2036848;
        hold = (phase == PRINTER_PHASE_HOLD_EARLY || phase == PRINTER_PHASE_HOLD_LATE);
    }
    if (!hold) {
        byte_2036847 = next_count;
    }

    switch (state) {
    case STEP_FADE_OUT:
        screen_fade_out_step_tick((Rec_screen_fade_out_step_tick_fade *)&byte_2036840);
        break;
    case STEP_TEXT_PRINTER:
        chatbox_step_text_printer((Rec_chatbox_step_text_printer_chatbox *)&byte_2036840);
        break;
    case STEP_CLEAR_FLAG_SLICES:
        clear_word_slices_step((Rec_clear_word_slices_step_task *)&byte_2036840);
        break;
    case STEP_RAISE_FLAG:
        raise_flag_8000_and_dispatch();
        break;
    default:
        break; /* outside the handler table: not a valid state */
    }
}

/* stateMachine_stepDispatch_801CE28: no arguments are used. Preserves r5 and returns to the caller. */
Next stateMachine_stepDispatch_801CE28(void) {
    u32 saved_object = R5;
    step_state_and_run_handler();
    R5 = saved_object;
    RETURN_TO_CALLER();
}

/* ── screenFadeOutStepTick_801CE6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y);
/* generated wrapper: sprite_setAffineTransform_802FE7A calls its typed function set_affine_entries directly (C values, no guest registers) */
static inline void call_sprite_setAffineTransform_802FE7A_screenFadeOutStepTick_801CE6C(u32 tag, u32 raw_x, u32 raw_y,
                                                                                        u32 index) {
    set_affine_entries(tag, raw_x, index, raw_y);
}

/* Fade-out tuning values. */
enum {
    FADE_SCROLL_START = 0xE0, /* vertical position at step 0 */
    FADE_SCROLL_STEP = 0x20,  /* vertical position change per step */
    FADE_AFFINE_RAW_X = 0x40, /* raw x passed to the affine setup */
    FADE_STEPS_TO_FINISH = 5, /* step count at which the fade is complete */
    FADE_STATE_DONE = 4       /* work block state after the fade completes */
};

/* screenFadeOutStepTick_801CE6C: advance a screen fade-out by one step.
 * `fade` is the fade object: byte +7 is the step counter, byte +6 is a
 * parameter passed to the affine setup. The callee's register results are
 * left in the guest registers by the wrapper, so nothing is returned here. */
void screen_fade_out_step_tick(Rec_screen_fade_out_step_tick_fade *fade) {
    u32 step = fade->unk_07;
    u32 scroll = FADE_SCROLL_START - step * FADE_SCROLL_STEP; /* vertical position shrinks with each step */
    u32 param = fade->unk_06;

    call_sprite_setAffineTransform_802FE7A_screenFadeOutStepTick_801CE6C(0, FADE_AFFINE_RAW_X, scroll, param);

    /* Re-read the step counter: the call may have changed memory. */
    if (fade->unk_07 < FADE_STEPS_TO_FINISH) {
        return;
    }

    /* Fade finished: move to the done state and restart the step counter. */
    fade->unk_00 = FADE_STATE_DONE;
    fade->unk_07 = 0;
}

Next screenFadeOutStepTick_801CE6C(void) {
    screen_fade_out_step_tick(G(Rec_screen_fade_out_step_tick_fade, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_stepTextPrinter_801CE92 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y);
/* generated wrapper: sprite_setAffineTransform_802FE7A calls its typed function set_affine_entries directly (C values, no guest registers) */
static inline void call_sprite_setAffineTransform_802FE7A_chatbox_stepTextPrinter_801CE92(u32 tag, u32 raw_x, u32 raw_y,
                                                                                          u32 index) {
    set_affine_entries(tag, raw_x, index, raw_y);
}

/* Affine sprite sizes used for the cursor while the text printer runs. */
enum {
    CURSOR_SIZE_SMALL = 0x34,
    CURSOR_SIZE_MEDIUM = 0x38,
    CURSOR_SIZE_LARGE = 0x40,
};

/* Text printer states (chatbox byte +7). Each group of states selects one cursor size. */
enum {
    PRINTER_STATE_SMALL_A = 1,
    PRINTER_STATE_MEDIUM_A = 2,
    PRINTER_STATE_LARGE_A = 3,
    PRINTER_STATE_SMALL_B = 0x2F,
    PRINTER_STATE_MEDIUM_B = 0x2E,
    /* At or above this state the printer is finished. */
    PRINTER_STATE_FINISHED = 0x30,
};

/* Chatbox object state (chatbox byte +0) that means idle. */
enum {
    CHATBOX_STATE_IDLE = 8,
};

/* Raw x passed to the cursor's affine setup. */
#define CURSOR_AFFINE_RAW_X 0x40

/* Maps the text printer state (byte +7 of the chatbox) to the affine sprite size
 * it uses. Returns 0 when the state has no sprite. */
static u32 printer_sprite_size(u8 printer_state) {
    switch (printer_state) {
    case PRINTER_STATE_SMALL_A:
    case PRINTER_STATE_SMALL_B:
        return CURSOR_SIZE_SMALL;
    case PRINTER_STATE_MEDIUM_A:
    case PRINTER_STATE_MEDIUM_B:
        return CURSOR_SIZE_MEDIUM;
    case PRINTER_STATE_LARGE_A:
    case PRINTER_STATE_FINISHED:
        return CURSOR_SIZE_LARGE;
    default:
        return 0;
    }
}

/* One step of the chatbox text printer. Refreshes the cursor's affine sprite for
 * the current printer state; once the state reaches PRINTER_STATE_FINISHED or above,
 * the printer finishes and the chatbox returns to idle. */
void chatbox_step_text_printer(Rec_chatbox_step_text_printer_chatbox *chatbox) {
    u32 sprite_size = printer_sprite_size(chatbox->unk_07);

    if (sprite_size != 0) {
        call_sprite_setAffineTransform_802FE7A_chatbox_stepTextPrinter_801CE92(0, CURSOR_AFFINE_RAW_X, sprite_size,
                                                                               chatbox->unk_06);
    }

    /* Re-read the state: the sprite call may have changed it. */
    if (chatbox->unk_07 >= PRINTER_STATE_FINISHED) {
        chatbox->unk_00 = CHATBOX_STATE_IDLE;
        chatbox->unk_07 = 0;
    }
}

/* Entry point. r4, r6 and r7 are left as the sprite call leaves them. */
Next chatbox_stepTextPrinter_801CE92(void) {
    chatbox_step_text_printer(G(Rec_chatbox_step_text_printer_chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── flags_clearWordSlicesTaskStep_801CED2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
AffineSetup set_affine_entries(u32 tag, u32 raw_x, u32 index, u32 raw_y);
/* generated wrapper: sprite_setAffineTransform_802FE7A calls its typed function set_affine_entries directly (C values, no guest registers) */
static inline void call_sprite_setAffineTransform_802FE7A_flags_clearWordSlicesTaskStep_801CED2(u32 tag, u32 raw_x,
                                                                                                u32 raw_y, u32 index) {
    set_affine_entries(tag, raw_x, index, raw_y);
}

ClearFlagBitResult clear_flag_word_bit(u32 bit_index);
/* generated wrapper: flags_clearFlagWordBit_802FE6A calls its typed function clear_flag_word_bit directly (C values, no guest registers) */
static inline void call_flags_clearFlagWordBit_802FE6A(u32 bit_index) {
    clear_flag_word_bit(bit_index);
}

enum {
    SLICE_AFFINE_X = 0x40,          /* horizontal affine input, the same on every step */
    SLICE_AFFINE_Y_BASE = 0x40,     /* vertical affine input at step 0 */
    SLICE_AFFINE_Y_PER_STEP = 0x20, /* growth of the vertical input per step */
    SLICE_LAST_STEP = 5,            /* from this step on, the task is done */
    SLICE_TASK_FINISHED = 0x0C      /* task state once the flag bit is cleared */
};

/* Set the affine transform for the current step of the task's slot. From the last
 * step on, also clear the slot's flag word bit and mark the task as finished. */
void clear_word_slices_step(Rec_clear_word_slices_step_task *task) {
    u32 step = task->unk_07;
    u32 slot = task->unk_06;

    call_sprite_setAffineTransform_802FE7A_flags_clearWordSlicesTaskStep_801CED2(
        0, SLICE_AFFINE_X, SLICE_AFFINE_Y_BASE + step * SLICE_AFFINE_Y_PER_STEP, slot);

    /* Both bytes are read again: the call above may have changed memory. */
    if (task->unk_07 >= SLICE_LAST_STEP) {
        call_flags_clearFlagWordBit_802FE6A(task->unk_06);
        task->unk_00 = SLICE_TASK_FINISHED;
    }
}

/* flags_clearWordSlicesTaskStep_801CED2(r5 = task). The adapter writes no results. */
Next flags_clearWordSlicesTaskStep_801CED2(void) {
    clear_word_slices_step(G(Rec_clear_word_slices_step_task, R5));
    RETURN_TO_CALLER();
}

/* ── event_raiseFlag8000AndDispatch_801CEFA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_flags_clearBits_eStruct2035280_801BED6_event_raiseFlag8000AndDispatch_801CEFA(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_event_raiseFlag8000AndDispatch_801CEFA(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

/* Event flag 0x8000 (bit 15 of the 32-bit event flags word). */
#define EVENT_FLAG_8000 (1u << 15)

/* Clear the flag bit, then run the event dispatcher with the same bit.
 * Neither call's results are used here: the wrappers leave the callee's
 * registers in place, which is what the caller expects. */
void raise_flag_8000_and_dispatch(void) {
    call_flags_clearBits_eStruct2035280_801BED6_event_raiseFlag8000AndDispatch_801CEFA(EVENT_FLAG_8000);
    call_dispatch_801DACC_event_raiseFlag8000AndDispatch_801CEFA(EVENT_FLAG_8000);
}

/* event_raiseFlag8000AndDispatch_801CEFA: no arguments of its own, and it
 * returns to the caller (LR) when done. */
Next event_raiseFlag8000AndDispatch_801CEFA(void) {
    raise_flag_8000_and_dispatch();
    RETURN_TO_CALLER();
}

/* ── state_dispatchHandler_801CF0E ── */
u32 queue_map_fills(Rec_queue_map_fills_r7 *block);
void queue_object_sprites(const Rec_queue_object_sprites_obj *obj);
void draw_bg_counter_step(BgCounter *counter);

/* Selectors of off_801CF28 (an index; the ROM words, in order: 0x0801cf3d, 0x0801cf3d, 0x0801cf3d, 0x0801cf9f, 0x0801d049). */
enum {
    RUN_DMA_FILL_MAP_TILES = 0,
    RUN_DMA_FILL_MAP_TILES_1 = 1,
    RUN_DMA_FILL_MAP_TILES_2 = 2,
    RUN_SPRITE_QUEUE_OBJECT_OAM_PARTS = 3,
    RUN_E_BG_COUNTER_DRAW_STEP = 4,
};

/* Draw the counter in the style that is set (an index into the handler table). */
static void dispatch_current_state(void) {
    switch (byte_2036848) {
    case RUN_DMA_FILL_MAP_TILES:
    case RUN_DMA_FILL_MAP_TILES_1:
    case RUN_DMA_FILL_MAP_TILES_2:
        queue_map_fills((Rec_queue_map_fills_r7 *)&byte_2036840);
        break;
    case RUN_SPRITE_QUEUE_OBJECT_OAM_PARTS:
        queue_object_sprites((Rec_queue_object_sprites_obj *)&byte_2036840);
        break;
    case RUN_E_BG_COUNTER_DRAW_STEP:
        draw_bg_counter_step((BgCounter *)&byte_2036840);
        break;
    default: /* past the handler table */
        break;
    }
}

/* state_dispatchHandler_801CF0E(no arguments) */
Next state_dispatchHandler_801CF0E(void) {
    u32 saved_r7 = R7, saved_r11 = R11, saved_sp = SP;
    dispatch_current_state();
    R7 = saved_r7, R11 = saved_r11, SP = saved_sp;
    RETURN_TO_CALLER();
}

/* ── dmaFillMapTiles_801CF3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);
/* generated wrapper: sprite_queueOamEntryThunk_802FE28 calls its typed function queue_sprite_oam_entry directly (C values, no guest registers) */
static inline void call_sub_802FE28_sub_801CF3C(u32 attr01, u32 attr2, u32 layer, u32 order) {
    queue_sprite_oam_entry(attr01, attr2, layer, order);
}

/* Parameter block of the sprite strip and its extra sprite, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 stripX;
    u8 stripY;
    u8 extraX;
    u8 extraY;
    u8 affineMatrix;
} MapFillParams;

/* OAM attributes 0/1: affine sprites, 32x16 for the strip and 16x16 for the extra one. */
#define STRIP_SPRITE_ATTR01 0x80004100u
#define EXTRA_SPRITE_ATTR01 0x40000100u
/* OAM attribute 2: first tile and palette. */
#define STRIP_SPRITE_ATTR2 0xB370u
/* The original loads a whole word here, so the upper halfword comes along with attribute 2. */
#define EXTRA_SPRITE_ATTR2 0xB570B398u

enum { STRIP_SPRITE_COUNT = 5, STRIP_SPRITE_WIDTH = 32, STRIP_SPRITE_TILES = 8 };

/* Add the position and affine matrix index to a sprite's base attributes 0/1. */
static u32 build_sprite_attr01(u32 base, u32 x, u32 y, u32 matrix) {
    return base | (x << 16) | y | (matrix << 25);
}

/* Queue a strip of five sprites side by side and, if enabled, one extra sprite.
 * Returns the attribute 2 value left over at exit. */
u32 queue_map_fills(Rec_queue_map_fills_r7 *block) {
    const MapFillParams *params = (const MapFillParams *)block;
    u32 attr01 = build_sprite_attr01(STRIP_SPRITE_ATTR01, params->stripX, params->stripY, params->affineMatrix);
    u32 attr2 = STRIP_SPRITE_ATTR2;

    for (int i = 0; i < STRIP_SPRITE_COUNT; i++) {
        call_sub_802FE28_sub_801CF3C(attr01, attr2, 0, 0);
        attr01 += STRIP_SPRITE_WIDTH << 16;
        attr2 += STRIP_SPRITE_TILES;
    }

    if (block->unk_08 != 1) {
        return attr2;
    }

    u32 extra_attr01 = build_sprite_attr01(EXTRA_SPRITE_ATTR01, params->extraX, params->extraY, params->affineMatrix);
    call_sub_802FE28_sub_801CF3C(extra_attr01, EXTRA_SPRITE_ATTR2, 0, 0);
    return EXTRA_SPRITE_ATTR2;
}

Next dmaFillMapTiles_801CF3C(void) {
    queue_map_fills(G(Rec_queue_map_fills_r7, R7));
    RETURN_TO_CALLER();
}

/* ── sprite_queueObjectOamParts_801CF9E ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* OAM attribute words of the parts: attribute 0 in the low half, attribute 1 in the high half. */
#define BASE_PART_SHAPE_ATTR 0x8100u     /* affine, vertical shape */
#define WIDE_PART_SHAPE_ATTR 0x80004100u /* affine, horizontal shape, size 2 */
#define END_PART_SHAPE_MASK  0xC000C000u /* shape and size bits */
#define END_PART_SHAPE_ATTR  0x40000100u /* affine, square shape, size 1 */
#define BASE_PART_STEP_X     0x00080000u /* 8 pixels in the X field */
#define WIDE_PART_WIDTH_X    0x00200000u /* 32 pixels in the X field */

/* Attribute 2 (palette and tile) of each kind of part. */
#define BASE_PART_ATTR2        0xB370u
#define FIRST_WIDE_PART_ATTR2  0xB380u
#define SECOND_WIDE_PART_ATTR2 0xB388u
#define END_PART_ATTR2         0xB390u

enum {
    PART_LAYER = 0,
    PART_LIST_POSITION = 6,
    BASE_PART_TILES = 2,
    WIDE_PART_CELLS = 4 /* 8-pixel cells covered by a full wide part */
};

/* Queues the sprite parts of an object: a run of narrow parts stepping 8 pixels to the right, then up
 * to two wide parts and an end part, chosen by the bytes at +0xA, +0xB and +0xC. A wide part with a
 * count below a full one is moved left by the missing cells. */
void queue_object_sprites(const Rec_queue_object_sprites_obj *obj) {
    u32 x = obj->unk_02;
    u32 affine_index = obj->unk_06;
    u32 attr01 = (BASE_PART_SHAPE_ATTR + (x << 16) + obj->unk_03) | (affine_index << 25);
    u32 attr2 = BASE_PART_ATTR2;
    u32 parts_left = obj->unk_09;
    u32 cells;

    /* Base run: one entry per part. */
    do {
        queue_sprite_oam_entry(attr01, attr2, PART_LAYER, PART_LIST_POSITION);
        attr01 += BASE_PART_STEP_X;
        attr2 += BASE_PART_TILES;
    } while (--parts_left != 0);

    /* First wide part; without it, no further parts are queued. */
    cells = obj->unk_0A;
    if (cells == 0) {
        return;
    }

    attr01 = attr01 - BASE_PART_SHAPE_ATTR - (WIDE_PART_CELLS - cells) * BASE_PART_STEP_X + WIDE_PART_SHAPE_ATTR;
    queue_sprite_oam_entry(attr01, FIRST_WIDE_PART_ATTR2, PART_LAYER, PART_LIST_POSITION);
    attr01 += WIDE_PART_WIDTH_X;

    /* Second wide part, placed by the same rule. */
    cells = obj->unk_0B;
    if (cells != 0) {
        attr01 -= (WIDE_PART_CELLS - cells) * BASE_PART_STEP_X;
        queue_sprite_oam_entry(attr01, SECOND_WIDE_PART_ATTR2, PART_LAYER, PART_LIST_POSITION);
        attr01 += WIDE_PART_WIDTH_X;
    }

    /* End part: same position, with its own shape and size. */
    if (obj->unk_0C != 0) {
        attr01 = (attr01 & ~END_PART_SHAPE_MASK) | END_PART_SHAPE_ATTR;
        queue_sprite_oam_entry(attr01, END_PART_ATTR2, PART_LAYER, PART_LIST_POSITION);
    }
}

Next sprite_queueObjectOamParts_801CF9E(void) {
    queue_object_sprites(G(Rec_queue_object_sprites_obj, R7));
    RETURN_TO_CALLER();
}

/* ── eBgCounterDrawStep ── */
void build_hex_tile_ids(u32 value, HexTileIds *tiles);
u32 queue_map_fills(Rec_queue_map_fills_r7 *block);
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 count_hex_digits_countHexDigits_8000C5C(u32 value);

enum {
    COUNTER_STATE_HIDDEN = 8, /* from this state on */
    COUNTER_TILE_BLOCK = 3,
    COUNTER_LEFT = 9,
    COUNTER_SEPARATOR_LEFT = 14,
    COUNTER_LIMIT_LEFT = 17,
    COUNTER_TOP = 5,
    COUNTER_COLUMNS = 12,
    COUNTER_DIGITS_eBgCounterDrawStep = 4,
    COUNTER_ROWS_eBgCounterDrawStep = 2,
    COUNTER_SEPARATOR_COLUMNS = 2,
    COUNTER_TEXT = 2,
    COUNTER_TEXT_WIDTH = 2,
    COUNTER_TEXT_VRAM = 0x06009360
};

/* Move the digits of a number to the left, over its leading blanks. */
static void align_digits_left(HexTileIds *tiles, u32 digits) {
    u32 blanks = digits == 0 ? COUNTER_DIGITS_eBgCounterDrawStep - 1 : COUNTER_DIGITS_eBgCounterDrawStep - digits;

    for (u32 i = 0; i < COUNTER_DIGITS_eBgCounterDrawStep; i++) {
        bool used = i + blanks < COUNTER_DIGITS_eBgCounterDrawStep;
        tiles->Top[i] = used ? tiles->Top[i + blanks] : 0;
        tiles->Bottom[i] = used ? tiles->Bottom[i + blanks] : 0;
    }
}

/* One frame of a counter of the form "count / limit" on the background. Once it is hidden, its tiles are cleared. */
void draw_bg_counter_step(BgCounter *counter) {
    HexTileIds count, limit;
    const BgCounter *shown = (const BgCounter *)&byte_2036840;

    queue_map_fills((Rec_queue_map_fills_r7 *)counter);
    if (counter->State >= COUNTER_STATE_HIDDEN) {
        if (!counter->Cleared) {
            counter->Cleared = true;
            fill_background_rect(COUNTER_LEFT, COUNTER_TOP, COUNTER_TILE_BLOCK, 0, COUNTER_COLUMNS,
                                 COUNTER_ROWS_eBgCounterDrawStep);
        }
        return;
    }

    render_text_entry((u16 *)(uintptr_t)A_TextScript86F0374, COUNTER_TEXT, A_byte_203C4E0, COUNTER_TEXT_VRAM,
                      COUNTER_TEXT_WIDTH, 1, A_dword_86B7AE0, 0);
    copy_background_tile_block(COUNTER_SEPARATOR_LEFT, COUNTER_TOP, COUNTER_TILE_BLOCK,
                               (u16 *)(uintptr_t)A_byte_801D190, COUNTER_SEPARATOR_COLUMNS,
                               COUNTER_ROWS_eBgCounterDrawStep);
    build_hex_tile_ids(counter->Limit, &limit);
    align_digits_left(&limit, count_hex_digits_countHexDigits_8000C5C(shown->Limit));
    build_hex_tile_ids(shown->Count, &count);
    copy_background_tile_block(COUNTER_LEFT, COUNTER_TOP, COUNTER_TILE_BLOCK, count.Top,
                               COUNTER_DIGITS_eBgCounterDrawStep, COUNTER_ROWS_eBgCounterDrawStep);
    copy_background_tile_block(COUNTER_LIMIT_LEFT, COUNTER_TOP, COUNTER_TILE_BLOCK, limit.Top,
                               COUNTER_DIGITS_eBgCounterDrawStep, COUNTER_ROWS_eBgCounterDrawStep);
}

/* eBgCounterDrawStep(r7 = counter) */
Next eBgCounterDrawStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    draw_bg_counter_step(G(BgCounter, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── eBgCounterBuildHexTileIds ── */
u32 count_hex_digits_countHexDigits_8000C5C(u32 value);

enum {
    HEX_TILE_DIGITS = 4,
    HEX_TILE_DIGIT_BITS = 4,
    HEX_TILE_DIGIT_MASK = 0xF,
    HEX_TILE_TOP_ROW = 0xD1B8, /* tile 0x1B8 in palette 13: the upper half of 0, its lower half comes next */
    HEX_TILE_ROWS = 2,
    HEX_TILE_BLANK = 0
};

/* The tiles of a number with up to four hex digits, right-aligned, two rows high. */
void build_hex_tile_ids(u32 value, HexTileIds *tiles) {
    s32 blanks = HEX_TILE_DIGITS - count_hex_digits_countHexDigits_8000C5C(value);

    for (s32 i = HEX_TILE_DIGITS - 1; i >= 0; i--) {
        u32 top = HEX_TILE_TOP_ROW + (value & HEX_TILE_DIGIT_MASK) * HEX_TILE_ROWS;
        tiles->Top[i] = i < blanks ? HEX_TILE_BLANK : top;
        tiles->Bottom[i] = i < blanks ? HEX_TILE_BLANK : top + 1;
        value >>= HEX_TILE_DIGIT_BITS;
    }
}

/* eBgCounterBuildHexTileIds(r0 = value): leaves the tiles on the guest stack, where eBgCounterDrawStep takes them */
Next eBgCounterBuildHexTileIds(void) {
    SP -= sizeof(HexTileIds);
    build_hex_tile_ids(R0, G(HexTileIds, SP));
    RETURN_TO_CALLER();
}

/* ── req_countdownDispatch ── */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

#define COUNTDOWN_EVENT_BIT (1u << 16)

/* Decrement the countdown byte at byte_2036857. When it reaches zero, clear its event bit and
 * dispatch with that bit set. Returns the frames that were left; dispatched receives the
 * dispatcher's last value. */
static u32 countdown_tick_and_dispatch(u32 *dispatched) {
    u32 remaining = --byte_2036857;

    if (remaining == 0) {
        flags_clear_bits_eStruct2035280(COUNTDOWN_EVENT_BIT);
        *dispatched = run_update_handlers_dispatch_801DACC(COUNTDOWN_EVENT_BIT, false).last_value;
    }
    return remaining;
}

/* req_countdownDispatch() -> r0 = frames left, or the dispatcher's last value, with the flags of the count */
Next req_countdownDispatch(void) {
    u32 value = 0;
    u32 remaining = countdown_tick_and_dispatch(&value);
    R3 = A_unk_2036850;
    SET_FLAGS_CMP(remaining + 1, 1);
    R0 = remaining + value;
    RETURN_TO_CALLER();
}

/* ── sprite_queueSegmentedStrip_801D1F6 ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* OAM attr0 | attr1 << 16 fields */
#define ATTR01_TALL            0x8000u     /* shape of a body sprite */
#define ATTR01_BAR_SHAPE_SIZE  0x80004000u /* wide, size 2 (32x8) */
#define ATTR01_SHAPE_SIZE_MASK 0xC000C000u
#define ATTR01_CAP_SHAPE_SIZE  0x40000000u /* square, size 1 (16x16) */
#define ATTR01_X(px)           ((u32)(px) << 16)

#define GAUGE_BODY_ATTR2 0xB394
#define GAUGE_BAR1_ATTR2 0xB3A4
#define GAUGE_BAR2_ATTR2 0xB3AC
#define GAUGE_CAP_ATTR2  0xB390

enum {
    GAUGE_LAYER = 0,
    GAUGE_LIST_POS = 6,
    BODY_WIDTH_PX = 8,  /* each body sprite is one 8px column */
    BODY_TILE_STEP = 2, /* tiles used by one 8x16 body sprite */
    BAR_UNITS = 4,      /* a full bar shows this many units */
    BAR_UNIT_PX = 8,
    BAR_WIDTH_PX = 32
};

/* What drawing the gauge leaves for the caller. */

/* Queue the gauge's sprites from left to right: body tiles, up to two
 * partially visible bars, then the end cap.
 * When it stops before the cap, nextAttr01 receives the position and shape reached;
 * after the cap, it keeps what queuing the cap left there. */
static bool draw_gauge(u32 *nextAttr01) {
    u32 attr01 = ATTR01_TALL + ATTR01_X(unk_2036850.unk_02) + unk_2036850.unk_03;
    u32 attr2 = GAUGE_BODY_ATTR2;
    u32 tilesLeft = unk_2036850.unk_09; /* body sprite count, at least 1 */
    u32 units;

    do {
        queue_sprite_oam_entry(attr01, attr2, GAUGE_LAYER, GAUGE_LIST_POS);
        attr01 += ATTR01_X(BODY_WIDTH_PX);
        attr2 += BODY_TILE_STEP;
        tilesLeft--;
    } while (tilesLeft != 0);

    units = unk_2036850.unk_0A; /* visible units of the first bar */
    if (units == 0) {
        *nextAttr01 = attr01;
        return true;
    }

    /* switch to the bar shape; the hidden part of a bar is shifted left, under what precedes it */
    attr01 = attr01 - ATTR01_TALL - ATTR01_X((BAR_UNITS - units) * BAR_UNIT_PX) + ATTR01_BAR_SHAPE_SIZE;
    queue_sprite_oam_entry(attr01, GAUGE_BAR1_ATTR2, GAUGE_LAYER, GAUGE_LIST_POS);
    attr01 += ATTR01_X(BAR_WIDTH_PX);

    units = unk_2036850.unk_0B; /* visible units of the second bar */
    if (units != 0) {
        attr01 -= ATTR01_X((BAR_UNITS - units) * BAR_UNIT_PX);
        queue_sprite_oam_entry(attr01, GAUGE_BAR2_ATTR2, GAUGE_LAYER, GAUGE_LIST_POS);
        attr01 += ATTR01_X(BAR_WIDTH_PX);
    }

    units = unk_2036850.unk_0C; /* nonzero: draw the end cap */
    if (units == 0) {
        *nextAttr01 = attr01;
        return true;
    }

    attr01 = (attr01 & ~ATTR01_SHAPE_SIZE_MASK) | ATTR01_CAP_SHAPE_SIZE;
    queue_sprite_oam_entry(attr01, GAUGE_CAP_ATTR2, GAUGE_LAYER, GAUGE_LIST_POS);
    return false;
}

/* An early stop gives the flags of comparing an empty count with 0; after the cap, the flags stay as
 * queuing it left them. */
Next sprite_queueSegmentedStrip_801D1F6(void) {
    bool result = draw_gauge(&R0);
    SET_FLAGS_NZ(!result * (((u32)NEGATIVE_FLAG() << 31) | !ZERO_FLAG()));
    cpu.c = result || CARRY_FLAG();
    cpu.v = !result && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── battle_noopFlaggedUpdate_801D2A0 ── */
/*
 * battle_noopFlaggedUpdate_801D2A0: Proposed name: battle_skipFlaggedUpdate_801D2A0. Does nothing and returns at once. It acts as an
 * empty slot in the battle flagged update dispatch.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D2A0-0801D2A4 THUMB, bn6f asm00_2.s:31173). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801D2A0_typed) */
static Next L_battle_noopFlaggedUpdate_801D2A0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0801D2A0:;
    /* 0801D2A0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801D2A2: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_801D2A0_typed(void) {
    u32 return_address = LR;
    run(L_battle_noopFlaggedUpdate_801D2A0);
    LR = return_address;
}

/*
 * battle_noopFlaggedUpdate_801D2A0() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_noopFlaggedUpdate_801D2A0(void) {
    sub_801D2A0_typed();
    return DONE;
}

/* ── copy_updateAnimatedStrip ── */
/*
 * copy_updateAnimatedStrip: Loads context via [caller_r5+0x48]; copies a 28x2 tile strip from byte_801D9B4 into
 * BG block 0 at (0,0x12), then uploads three tilemap chunks (0,0x280→0x200,0x500→0x400) bracketed by
 * bg_getParam0/44A/454 calls. Increments a frame counter and every 32 frames redraws a 9x2 segment at y=0x12
 * using segment index (state-1)*10+1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D2A4-0801D344 THUMB, bn6f asm00_2.s:31183). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is copy_updateAnimatedStrip_typed) */
static Next L_copy_updateAnimatedStrip(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
L_0801D2A4:;
    /* 0801D2A4: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801D2A6: sub sp, sp, #4 */
    SP = SP - 4;
    /* 0801D2A8: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 0801D2AA: mov r0, #1 */
    r0 = 1;
    /* 0801D2AC: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801D2AE: mov r2, #0 */
    r2 = 0;
    /* 0801D2B0: ldr r3, off_801D340 // =byte_801D9B4 */
    r3 = A_byte_801D9B4;
    /* 0801D2B2: mov r4, #0x1c */
    r4 = 0x1C;
    /* 0801D2B4: mov r5, #2 */
    r5 = 2;
    /* 0801D2B6: bl CopyBackgroundTiles // (j: u32, i: u32, which_tile_block_32x32: u32, tile_ids: *const u16, j_size: u32, i_size: u32 ) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        SYNC_SNAP(R6, R7) LR = (u32)0x801D2BA | 1u;
        CALL_LEAF(CopyBackgroundTiles, 0x801D2BA);
        SYNC_CHECK(0x801D2BA, R6, R7);
        r2 = R2;
        r3 = R3;
        r4 = R4;
        lr = LR;
        RET_ASSERT(0x801D2BA);
    }
    /* 0801D2BA: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 0801D2BC: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2BE: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2C0: bl copy_readEntryHalfword28_802E066 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2C4 | 1u;
        CALL_LEAF(copy_readEntryHalfword28_802E066, 0x801D2C4);
        SYNC_CHECK(0x801D2C4, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D2C4);
    }
    /* 0801D2C4: str r0, [sp] */
    ST32(SP, r0);
    /* 0801D2C6: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2C8: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2CA: bl bg_getParam0 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2CE | 1u;
        CALL_LEAF(bg_getParam0, 0x801D2CE);
        SYNC_CHECK(0x801D2CE, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D2CE);
    }
    /* 0801D2CE: mov r1, #0 */
    r1 = 0;
    /* 0801D2D0: mov r2, #0 */
    r2 = 0;
    /* 0801D2D2: ldr r3, [sp] */
    r3 = LD32(SP);
    /* 0801D2D4: bl battle_uploadChipNameTextGfx_801D344 */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R5 = r5;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801D2D8 | 1u;
        CALL_LEAF(battle_uploadChipNameTextGfx_801D344, 0x801D2D8);
        SYNC_CHECK(0x801D2D8, R4, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D2D8);
    }
    /* 0801D2D8: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2DA: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2DC: bl bg_getParam1 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2E0 | 1u;
        CALL_LEAF(bg_getParam1, 0x801D2E0);
        SYNC_CHECK(0x801D2E0, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D2E0);
    }
    /* 0801D2E0: ldr r1, dword_801D330 // =0x280 */
    r1 = 0x280;
    /* 0801D2E2: ldr r2, dword_801D334 // =0x200 */
    r2 = 0x200;
    /* 0801D2E4: ldr r3, [sp] */
    r3 = LD32(SP);
    /* 0801D2E6: bl battle_uploadChipNameTextGfx_801D344 */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D2EA | 1u;
        CALL_LEAF(battle_uploadChipNameTextGfx_801D344, 0x801D2EA);
        SYNC_CHECK(0x801D2EA, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D2EA);
    }
    /* 0801D2EA: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D2EC: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D2EE: bl battle_readRecordHalfword4_802E454 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D2F2 | 1u;
        CALL_LEAF(battle_readRecordHalfword4_802E454, 0x801D2F2);
        SYNC_CHECK(0x801D2F2, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D2F2);
    }
    /* 0801D2F2: ldr r1, dword_801D338 // =0x500 */
    r1 = 0x500;
    /* 0801D2F4: ldr r2, dword_801D33C // =0x400 */
    r2 = 0x400;
    /* 0801D2F6: ldr r3, [sp] */
    r3 = LD32(SP);
    /* 0801D2F8: bl battle_uploadChipNameTextGfx_801D344 */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D2FC | 1u;
        CALL_LEAF(battle_uploadChipNameTextGfx_801D344, 0x801D2FC);
        SYNC_CHECK(0x801D2FC, R4, R5, R6, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D2FC);
    }
    /* 0801D2FC: ldrb r0, [r5,#0x1a] */
    r0 = LD8(r5 + 0x1A);
    /* 0801D2FE: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 0801D300: beq loc_801D32A */
    if (COND_EQ) {
        goto L_0801D32A;
    }
    /* 0801D302: ldrh r0, [r5,#0x30] */
    r0 = LD16(r5 + 0x30);
    /* 0801D304: add r0, #1 */
    r0 = ADDS(r0, 1);
    /* 0801D306: strh r0, [r5,#0x30] */
    ST16(r5 + 0x30, r0);
    /* 0801D308: mov r1, #0x20 */
    r1 = 0x20;
    /* 0801D30A: and r0, r1 */
    r0 = r0 & r1;
    nz = r0;
    /* 0801D30C: beq loc_801D32A */
    if (COND_EQ) {
        goto L_0801D32A;
    }
    /* 0801D30E: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 0801D310: ldrb r0, [r5,#0x1a] */
    r0 = LD8(r5 + 0x1A);
    /* 0801D312: sub r0, #1 */
    r0 = r0 - 1;
    /* 0801D314: mov r1, #0xa */
    r1 = 0xA;
    /* 0801D316: mul r0, r1 */
    r0 = r0 * r1;
    /* 0801D318: add r0, #1 */
    r0 = r0 + 1;
    /* 0801D31A: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801D31C: mov r2, #0 */
    r2 = 0;
    /* 0801D31E: mov r3, #0 */
    r3 = 0;
    /* 0801D320: mov r4, #9 */
    r4 = 9;
    /* 0801D322: mov r5, #2 */
    r5 = 2;
    /* 0801D324: bl call_sub_3005EBA */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        SYNC_SNAP(R6, R7) LR = (u32)0x801D328 | 1u;
        CALL_LEAF(call_sub_3005EBA, 0x801D328);
        SYNC_CHECK(0x801D328, R6, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x801D328);
    }
    /* 0801D328: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
L_0801D32A:;
    /* 0801D32A: add sp, sp, #4 */
    SP = SP + 4;
    /* 0801D32C: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 copy_updateAnimatedStrip_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_copy_updateAnimatedStrip);
    LR = return_address;
    return R0;
}

/*
 * copy_updateAnimatedStrip(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8
 * r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next copy_updateAnimatedStrip(void) {
    R0 = copy_updateAnimatedStrip_typed(R5);
    return DONE;
}

/* ── battle_uploadChipNameTextGfx_801D344 ── */
/*
 * battle_uploadChipNameTextGfx_801D344: Proposed name: battle_uploadChipNameTextGfx_801D344. Uploads a battle
 * chip's icon graphics (0x280 bytes) and renders its name text into VRAM, or uploads a blank icon and a fixed
 * text script when the chip id is 0x1FF.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D344-0801D3F8 THUMB, bn6f asm00_2.s:31265). Contract: inputs r0 r1 r2 r3 r10 lr; outputs r1 r2 r3 r5 r8
 * r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_uploadChipNameTextGfx_801D344_typed) */
static Next L_battle_uploadChipNameTextGfx_801D344(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0801D344: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0801D346: sub sp, sp, #0x10 */
    SP = SP - 0x10;
    /* 0801D348: lsl r0, r0, #0x17 */
    r0 = (r0 << 23);
    /* 0801D34A: lsr r0, r0, #0x17 */
    r0 = (r0 >> 23);
    /* 0801D34C: str r0, [sp] */
    ST32(SP, r0);
    /* 0801D34E: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 0801D350: str r2, [sp,#8] */
    ST32(SP + 8, r2);
    /* 0801D352: str r3, [sp,#0xc] */
    ST32(SP + 0xC, r3);
    /* 0801D354: ldr r1, dword_801D3E4 // =0x1ff */
    r1 = 0x1FF;
    /* 0801D356: cmp r0, r1 */
    if (r0 != r1) {
        goto L_0801D36C;
    }
    /* 0801D358: bne loc_801D36C */
    /* 0801D35A: ldr r1, dword_801D3D0 // =0x600c940 */
    r1 = 0x600C940;
    /* 0801D35C: ldr r2, [sp,#4] */
    r2 = LD32(SP + 4);
    /* 0801D35E: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 0801D360: mov r3, #0xa */
    r3 = 0xA;
    /* 0801D362: bl sprite_queueZeroedGfxBlocks */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D366 | 1u;
        CALL_LEAF(sprite_queueZeroedGfxBlocks, 0x801D366);
        SYNC_CHECK(0x801D366, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x801D366);
    }
    /* 0801D366: ldr r0, off_801D3F4 // =TextScript86F0300 */
    r0 = A_TextScript86F0300;
    /* 0801D368: mov r1, #0x1c */
    r1 = 0x1C;
    /* 0801D36A: b loc_801D3A2 */
    goto L_0801D3A2;
L_0801D36C:;
    /* 0801D36C: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x801D370 | 1u;
        CALL_LEAF(getChip8021DA8, 0x801D370);
        SYNC_CHECK(0x801D370, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D370);
    }
    /* 0801D370: ldrb r3, [r0,#7] */
    r3 = LD8(r0 + 7);
    /* 0801D372: cmp r3, #2 */
    if ((s32)r3 <= (s32)2) {
        goto L_0801D378;
    }
    /* 0801D374: ble loc_801D378 */
    /* 0801D376: mov r3, #0 */
    r3 = 0;
L_0801D378:;
    /* 0801D378: lsl r3, r3, #2 */
    r3 = (r3 << 2);
    /* 0801D37A: ldr r0, off_801D3BC // =off_801D3C0 */
    r0 = A_off_801D3C0;
    /* 0801D37C: ldr r0, [r0,r3] */
    r0 = LD32(r0 + r3);
    /* 0801D37E: ldr r1, off_801D3D4 // =off_801D3D8 */
    r1 = A_off_801D3D8;
    /* 0801D380: ldr r1, [r1,r3] */
    r1 = LD32(r1 + r3);
    /* 0801D382: ldr r2, [sp,#0xc] */
    r2 = LD32(SP + 0xC);
    /* 0801D384: cmp r2, r1 */
    if ((s32)r2 >= (s32)r1) {
        goto L_0801D390;
    }
    /* 0801D386: bge loc_801D390 */
    /* 0801D388: mov r1, #0x20 */
    r1 = 0x20;
    /* 0801D38A: mov r2, #0x14 */
    r2 = 0x14;
    /* 0801D38C: mul r1, r2 */
    r1 = r1 * r2;
    /* 0801D38E: add r0, r0, r1 */
    r0 = r0 + r1;
L_0801D390:;
    /* 0801D390: ldr r1, dword_801D3D0 // =0x600c940 */
    r1 = 0x600C940;
    /* 0801D392: ldr r2, [sp,#4] */
    r2 = LD32(SP + 4);
    /* 0801D394: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 0801D396: ldr r2, off_801D3CC // =0x280 */
    r2 = 0x280;
    /* 0801D398: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D39C | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D39C);
        SYNC_CHECK(0x801D39C, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D39C);
    }
    /* 0801D39C: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0801D39E: bl chip_SelectNameTextTable_8027D10 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D3A2 | 1u;
        CALL_LEAF(chip_SelectNameTextTable_8027D10, 0x801D3A2);
        SYNC_CHECK(0x801D3A2, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x801D3A2);
    }
L_0801D3A2:;
    /* 0801D3A2: ldr r2, off_801D3E8 // =unk_203A380 */
    r2 = A_unk_203A380;
    /* 0801D3A4: ldr r3, dword_801D3EC // =0x600d0c0 */
    r3 = 0x600D0C0;
    /* 0801D3A6: ldr r4, [sp,#8] */
    r4 = LD32(SP + 8);
    /* 0801D3A8: add r2, r2, r4 */
    r2 = r2 + r4;
    /* 0801D3AA: add r3, r3, r4 */
    r3 = r3 + r4;
    /* 0801D3AC: mov r4, #8 */
    r4 = 8;
    /* 0801D3AE: mov r5, #1 */
    r5 = 1;
    /* 0801D3B0: ldr r6, off_801D3F0 // =dword_86B7AE0 */
    r6 = A_dword_86B7AE0;
    /* 0801D3B2: mov r7, #0 */
    r7 = 0;
    /* 0801D3B4: bl renderTextGfx_8045F8C */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        R6 = r6;
        R7 = r7;
        LR = (u32)0x801D3B8 | 1u;
        CALL_LEAF(renderTextGfx_8045F8C, 0x801D3B8);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D3B8);
    }
    /* 0801D3B8: add sp, sp, #0x10 */
    SP = SP + 0x10;
    /* 0801D3BA: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, and LR is kept as GUEST_CALL keeps it
 */
static void battle_uploadChipNameTextGfx_801D344_typed(u32 a0, u32 a1, u32 a2, u32 a3) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    u32 return_address = LR;
    run(L_battle_uploadChipNameTextGfx_801D344);
    LR = return_address;
}

/*
 * battle_uploadChipNameTextGfx_801D344(r0 = a0, r1 = a1, r2 = a2, r3 = a3) -> nothing. The other results its
 * contract lists (r1 r2 r3 r5 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them.
 * The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_uploadChipNameTextGfx_801D344(void) {
    battle_uploadChipNameTextGfx_801D344_typed(R0, R1, R2, R3);
    return DONE;
}

/* ── sprite_queueZeroedGfxBlocks ── */
/*
 * sprite_queueZeroedGfxBlocks: Queues repeated 0x40-byte transfers of zeros from a static buffer, clearing
 * consecutive blocks of palette/GFX memory.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D3F8-0801D450 THUMB, bn6f asm00_2.s:31359). Contract: inputs r1 r3 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_queueZeroedGfxBlocks_typed) */
static Next L_sprite_queueZeroedGfxBlocks(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, lr = LR;
    /* 0801D3F8: push {r0-r4,lr} */
    {
        u32 a = SP - 24;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r3);
        ST32(a + 16, r4);
        ST32(a + 20, lr);
    }
    /* 0801D3FA: ldr r0, off_801D40C // =byte_801D410 */
    r0 = A_byte_801D410;
    /* 0801D3FC: mov r4, r3 */
    r4 = r3;
    /* 0801D3FE: mov r2, #0x40 */
    r2 = 0x40;
L_0801D400:;
    /* 0801D400: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R4 = r4;
        LR = (u32)0x801D404 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D404);
        lr = LR;
        RET_ASSERT(0x801D404);
    }
    /* 0801D404: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 0801D406: sub r4, #1 */
    {
        u32 a = r4, b = 1;
        r4 = a - b;
        if (a != b) {
            goto L_0801D400;
        }
    }
    /* 0801D408: bne loc_801D400 */
    /* 0801D40A: pop {r0-r4,pc} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        r3 = LD32(a + 12);
        r4 = LD32(a + 16);
        u32 t = LD32(a + 20);
        SP = a + 24;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r3, and LR is kept as GUEST_CALL keeps it
 */
static void sprite_queueZeroedGfxBlocks_typed(u32 destination_address, u32 block_count) {
    R1 = destination_address;
    R3 = block_count;
    u32 return_address = LR;
    run(L_sprite_queueZeroedGfxBlocks);
    LR = return_address;
}

/*
 * sprite_queueZeroedGfxBlocks(r1 = destination_address, r3 = block_count) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next sprite_queueZeroedGfxBlocks(void) {
    sprite_queueZeroedGfxBlocks_typed(R1, R3);
    return DONE;
}

/* ── battle_advanceAnimCounters ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
typedef struct {
    u32 paused;
    u32 value;
} call_battle_isPaused_result_battle_advanceAnimCounters;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result_battle_advanceAnimCounters call_battle_isPaused_battle_advanceAnimCounters(
    void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result_battle_advanceAnimCounters){result.paused, (u32)(uintptr_t)result.game_state};
}

u32 battle_time_stop_flag(void);
typedef struct {
    u32 result;
    u32 value;
    bool z;
    bool n;
} call_battle_isTimeStop_result_battle_advanceAnimCounters;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battle_advanceAnimCounters
call_battle_isTimeStop_battle_advanceAnimCounters(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battle_advanceAnimCounters){result, 4, result == 0, (s32)result < 0};
}

enum {
    TICKS_PER_FRAME = 6, /* active battle ticks before the frame advances */
    FRAMES_PER_CYCLE = 6 /* frames in the animation cycle */
};

/* layout as this function uses it: the two counters lie in a gap of Struct2035280 */
typedef struct {
    u8 pad_00[0x34];
    u16 Ticks;
    u16 Frame;
} AnimCounterRecord;

typedef struct {
    bool carry;
    bool overflow;
} AnimCounterResult;

/* Advance the six-frame animation cycle every six active battle ticks.
 * Frozen while the battle is paused or time-stopped. Carry and overflow stay as passed in
 * unless a counter is compared with its limit. */
static AnimCounterResult advance_anim_counters(Struct2035280 *battle, bool carry, bool overflow) {
    call_battle_isPaused_result_battle_advanceAnimCounters paused = call_battle_isPaused_battle_advanceAnimCounters();
    if (paused.paused != 0) {
        return (AnimCounterResult){carry, overflow};
    }

    call_battle_isTimeStop_result_battle_advanceAnimCounters time_stop =
        call_battle_isTimeStop_battle_advanceAnimCounters();
    if (!time_stop.z) {
        return (AnimCounterResult){carry, overflow};
    }

    AnimCounterRecord *counters = (AnimCounterRecord *)battle;
    u32 ticks = counters->Ticks + 1;
    if (ticks < TICKS_PER_FRAME) {
        counters->Ticks = ticks;
        u32 difference = ticks - TICKS_PER_FRAME;
        return (AnimCounterResult){ticks >= TICKS_PER_FRAME,
                                   (((ticks ^ TICKS_PER_FRAME) & (ticks ^ difference)) >> 31) != 0};
    }

    u32 next_frame = counters->Frame + 1;
    u32 frame = next_frame;
    if (frame >= FRAMES_PER_CYCLE) {
        frame = 0;
    }

    counters->Frame = frame;
    counters->Ticks = 0;
    u32 difference = next_frame - FRAMES_PER_CYCLE;
    return (AnimCounterResult){next_frame >= FRAMES_PER_CYCLE,
                               (((next_frame ^ FRAMES_PER_CYCLE) & (next_frame ^ difference)) >> 31) != 0};
}

Next battle_advanceAnimCounters(void) {
    AnimCounterResult result = advance_anim_counters(G(Struct2035280, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_drawPlayerSideSpriteSet ── */
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline Rec_draw_player_side_sprite_set_entry *call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return G(Rec_draw_player_side_sprite_set_entry, entry_slot_address(index, (u8 *)&unk_2036120).sum);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

#define TILE_FRAME_BYTES      0x40        /* size of one two-tile frame */
#define SPRITE_TILES_VRAM     0x06017900  /* OBJ VRAM destination of the frame */
#define PLAYER_SIDE_X_SPACING 0x50        /* horizontal shift per unit of the entry's side value */
#define PHASE_COUNT           3           /* length of the vertical bobbing cycle */
#define CENTER_ATTR01         0x80044080u /* OAM attributes 0/1 of the middle sprite */
#define CENTER_X_ADJUST       0x14u       /* extra X of the middle sprite */
#define CENTER_ATTR2          0xC3C0
#define END_ATTR01            0x8090u /* OAM attributes 0/1 of the left end */
#define RIGHT_END_X_DISTANCE  0x48u   /* X distance from the left end to the right end */
#define END_ATTR2             0xC3C8
#define ATTR01_X_SHIFT        16 /* X position within attributes 0/1 */
#define ATTR01_HFLIP          (1u << 28)
#define SPRITE_LAYER          3
#define SPRITE_ORDER          0

/* The queueing arguments of the last sprite, which the caller finds afterwards. */

static void draw_player_side_sprite_set(Rec_draw_player_side_sprite_set_spriteSet *spriteSet) {
    /* Alternate between the two tile frames. */
    u32 frame = spriteSet->unk_36 & 1u;
    queue_eight_word_transfer(A_playerSideSpriteTiles + frame * TILE_FRAME_BYTES, SPRITE_TILES_VRAM, TILE_FRAME_BYTES);

    BattleState *battleState = eToolkit.BattleStatePtr;
    u32 playerSide = battleState->PlayerSide;
    Rec_draw_player_side_sprite_set_entry *entry = call_getEntryPtr_2036120_1D0_802E070(playerSide);
    u32 xOffset = (PLAYER_SIDE_X_SPACING * entry->unk_3E) << ATTR01_X_SHIFT;

    /* Wrap the animation counter into the vertical offset table. */
    u32 phase = spriteSet->unk_36;
    if (phase >= PHASE_COUNT) {
        phase -= PHASE_COUNT;
    }

    u32 yOffset = dword_801D510[phase];
    u32 center = CENTER_ATTR01 + yOffset + xOffset + (CENTER_X_ADJUST << ATTR01_X_SHIFT);
    queue_sprite_oam_entry(center, CENTER_ATTR2, SPRITE_LAYER, SPRITE_ORDER);

    /* Draw the two ends, flipping the right one horizontally. */
    u32 left = END_ATTR01 + xOffset;
    u32 right = (left + (RIGHT_END_X_DISTANCE << ATTR01_X_SHIFT)) | ATTR01_HFLIP;
    queue_sprite_oam_entry(left, END_ATTR2, SPRITE_LAYER, SPRITE_ORDER);
    queue_sprite_oam_entry(right, END_ATTR2, SPRITE_LAYER, SPRITE_ORDER);
}

Next battle_drawPlayerSideSpriteSet(void) {
    draw_player_side_sprite_set(G(Rec_draw_player_side_sprite_set_spriteSet, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tickBlinkTimer_801D514 ── */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
void run_selected_routines(u32 mask);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

enum {
    BLINKING_ROUTINE = 0x100000, /* bit of the interface routine that blinks */
    BLINK_PHASE_FRAMES = 0x10    /* shown this long, then hidden this long; a power of two */
};

/* The blink timer in the state of the battle interface. */
typedef struct {
    u8 pad_00[0x32];
    u16 FramesLeft; /* 0x32 */
} InterfaceBlinkTimer;

/* Show and hide the blinking part of the interface in turn until the timer runs out; then switch it off. */
static void update_timed_effect(InterfaceBlinkTimer *timer) {
    u32 frames_left = --timer->FramesLeft;
    if (frames_left == 0) {
        flags_clear_bits_eStruct2035280(BLINKING_ROUTINE);
    } else if (frames_left % BLINK_PHASE_FRAMES != 0) {
        return;
    } else if (frames_left & BLINK_PHASE_FRAMES) {
        run_selected_routines(BLINKING_ROUTINE);
        return;
    }
    run_update_handlers_dispatch_801DACC(BLINKING_ROUTINE, false);
}

Next battle_tickBlinkTimer_801D514(void) {
    u32 timer = R5;
    update_timed_effect(G(InterfaceBlinkTimer, timer));
    R5 = timer;
    RETURN_TO_CALLER();
}

/* ── object_countdownDispatch ── */
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);

/* Count down the object's timer; when it expires, clear the countdown flag and run its update handlers. */
static void tick_object_countdown(Rec_tick_object_countdown_object *object) {
    const u32 countdown_flag = 1u << 21;

    if (--object->unk_1B != 0) {
        return;
    }

    flags_clear_bits_eStruct2035280(countdown_flag);
    run_update_handlers_dispatch_801DACC(countdown_flag, false);
}

Next object_countdownDispatch(void) {
    tick_object_countdown(G(Rec_tick_object_countdown_object, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_queueFixedOamPair ── */
void queue_sprite_oam_entry(u32 attr01, u32 attr2, u32 layer, u32 order);

/* The two fixed sprites, side by side at the top of the screen: OAM attributes 0 and 1 (attr01)
 * and attribute 2 (tile and palette). */
enum {
    SQUARE_SPRITE_ATTR01 = 0x406C0000,
    SQUARE_SPRITE_ATTR2 = 0xD368,
    TALL_SPRITE_ATTR01 = 0x007C8000,
    TALL_SPRITE_ATTR2 = 0xD36C,
    FIXED_PAIR_LAYER = 0,
    FIXED_PAIR_ORDER = 0 /* front of the OAM list */
};

/* Queue both fixed sprites on layer 0 at the front of the OAM list. */
static void queue_fixed_oam_pair(void) {
    queue_sprite_oam_entry(SQUARE_SPRITE_ATTR01, SQUARE_SPRITE_ATTR2, FIXED_PAIR_LAYER, FIXED_PAIR_ORDER);
    queue_sprite_oam_entry(TALL_SPRITE_ATTR01, TALL_SPRITE_ATTR2, FIXED_PAIR_LAYER, FIXED_PAIR_ORDER);
}

Next sprite_queueFixedOamPair(void) {
    u32 return_address = LR;
    queue_fixed_oam_pair();
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_queueCounterDigitGfx ── */
/*
 * battle_queueCounterDigitGfx: Queues VRAM tile graphics rendering a 3-digit BCD counter from the player's
 * battle entity into the battle UI tile area.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D590-0801D61A THUMB, bn6f asm00_2.s:31577). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_queueCounterDigitGfx_typed) */
static Next L_battle_queueCounterDigitGfx(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0801D590:;
    /* 0801D590: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801D592: mov r0, r10 */
    r0 = r10;
    /* 0801D594: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0801D596: ldrb r0, [r0,#oBattleState_PlayerSide] */
    r0 = LD8(r0 + oBattleState_PlayerSide);
    /* 0801D598: bl getEntryPtr_2036120_1D0_802E070 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R6, R7, R10) LR = (u32)0x801D59C | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x801D59C);
        SYNC_CHECK(0x801D59C, R2, R4, R6, R7, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D59C);
    }
    /* 0801D59C: ldrh r1, [r0,#0x36] */
    r1 = LD16(r0 + 0x36);
    /* 0801D59E: cmp r1, #0 */
    if (r1 != 0) {
        goto L_0801D5AC;
    }
    /* 0801D5A0: bne loc_801D5AC */
    /* 0801D5A2: ldrh r1, [r0,#0x38] */
    r1 = LD16(r0 + 0x38);
    /* 0801D5A4: cmp r1, #0 */
    nz = SUBS(r1, 0);
    /* 0801D5A6: beq locret_801D618 */
    if (COND_EQ) {
        goto L_0801D618;
    }
    /* 0801D5A8: ldr r0, off_801D630 // =dword_86E960C */
    r0 = A_dword_86E960C;
    /* 0801D5AA: b loc_801D5BA */
    goto L_0801D5BA;
L_0801D5AC:;
    /* 0801D5AC: ldr r0, off_801D62C // =gfxData_86E958C */
    r0 = A_gfxData_86E958C;
    /* 0801D5AE: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 0801D5B0: ldr r1, dword_801D638 // =0x6017680 */
    r1 = 0x6017680;
    /* 0801D5B2: mov r2, #0x80 */
    r2 = 0x80;
    /* 0801D5B4: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5B8 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5B8);
        SYNC_CHECK(0x801D5B8, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x801D5B8);
    }
    /* 0801D5B8: b loc_801D5CE */
    goto L_0801D5CE;
L_0801D5BA:;
    /* 0801D5BA: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 0801D5BC: ldr r1, dword_801D638 // =0x6017680 */
    r1 = 0x6017680;
    /* 0801D5BE: mov r2, #0x60 */
    r2 = 0x60;
    /* 0801D5C0: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5C4 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5C4);
        SYNC_CHECK(0x801D5C4, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x801D5C4);
    }
    /* 0801D5C4: ldr r0, off_801D650 // =textFontGlyphTiles_86A5D60 */
    r0 = A_textFontGlyphTiles_86A5D60;
    /* 0801D5C6: ldr r1, dword_801D63C // =0x60176e0 */
    r1 = 0x60176E0;
    /* 0801D5C8: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D5CA: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5CE | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5CE);
        SYNC_CHECK(0x801D5CE, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x801D5CE);
    }
L_0801D5CE:;
    /* 0801D5CE: ldr r0, off_801D654 // =battleCounterDigitTileBase_86E966C */
    r0 = A_battleCounterDigitTileBase_86E966C;
    /* 0801D5D0: ldr r1, dword_801D640 // =0x6017700 */
    r1 = 0x6017700;
    /* 0801D5D2: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D5D4: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D5D8 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D5D8);
        SYNC_CHECK(0x801D5D8, R4, R6, R7, R10);
        lr = LR;
        RET_ASSERT(0x801D5D8);
    }
    /* 0801D5D8: mov r4, #0 */
    r4 = 0;
    /* 0801D5DA: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 0801D5DC: bl memory_bcdConvert */
    {
        R0 = r0;
        R4 = r4;
        SYNC_SNAP(R6, R7, R10) LR = (u32)0x801D5E0 | 1u;
        CALL_LEAF(memory_bcdConvert, 0x801D5E0);
        SYNC_CHECK(0x801D5E0, R6, R7, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D5E0);
    }
    /* 0801D5E0: mov r7, #0xf */
    r7 = 0xF;
    /* 0801D5E2: and r7, r0 */
    r7 = r7 & r0;
    /* 0801D5E4: lsr r0, r0, #4 */
    r0 = (r0 >> 4);
    /* 0801D5E6: mov r6, #0xf */
    r6 = 0xF;
    /* 0801D5E8: and r6, r0 */
    r6 = r6 & r0;
    /* 0801D5EA: lsr r0, r0, #4 */
    r0 = (r0 >> 4);
    /* 0801D5EC: ldr r1, dword_801D644 // =0x6017720 */
    r1 = 0x6017720;
    /* 0801D5EE: cmp r0, #0 */
    if (r0 == 0) {
        goto L_0801D5FA;
    }
    /* 0801D5F0: beq loc_801D5FA */
    /* 0801D5F2: add r4, #1 */
    r4 = r4 + 1;
    /* 0801D5F4: bl battle_queueDigitTileGfx */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R10) LR = (u32)0x801D5F8 | 1u;
        CALL_LEAF(battle_queueDigitTileGfx, 0x801D5F8);
        SYNC_CHECK(0x801D5F8, R10);
        lr = LR;
        RET_ASSERT(0x801D5F8);
    }
    /* 0801D5F8: add r1, #0x20 */
    r1 = r1 + 0x20;
L_0801D5FA:;
    /* 0801D5FA: mov r0, r6 */
    r0 = r6;
    /* 0801D5FC: bl battle_queueDigitTileGfx */
    {
        R0 = r0;
        R1 = r1;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R4, R10) LR = (u32)0x801D600 | 1u;
        CALL_LEAF(battle_queueDigitTileGfx, 0x801D600);
        SYNC_CHECK(0x801D600, R4, R10);
        lr = LR;
        RET_ASSERT(0x801D600);
    }
    /* 0801D600: add r1, #0x20 */
    r1 = r1 + 0x20;
    /* 0801D602: mov r0, r7 */
    r0 = r7;
    /* 0801D604: bl battle_queueDigitTileGfx */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D608 | 1u;
        CALL_LEAF(battle_queueDigitTileGfx, 0x801D608);
        SYNC_CHECK(0x801D608, R4, R6, R7, R10);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801D608);
    }
    /* 0801D608: add r1, #0x20 */
    r1 = r1 + 0x20;
    /* 0801D60A: cmp r4, #0 */
    nz = SUBS(r4, 0);
    /* 0801D60C: bne locret_801D618 */
    if (COND_NE) {
        goto L_0801D618;
    }
    /* 0801D60E: ldr r0, off_801D650 // =textFontGlyphTiles_86A5D60 */
    r0 = A_textFontGlyphTiles_86A5D60;
    /* 0801D610: ldr r1, dword_801D64C // =0x6017760 */
    r1 = 0x6017760;
    /* 0801D612: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D614: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7, R10) LR = (u32)0x801D618 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D618);
        SYNC_CHECK(0x801D618, R4, R6, R7, R10);
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x801D618);
    }
L_0801D618:;
    /* 0801D618: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_queueCounterDigitGfx_typed(void) {
    u32 return_address = LR;
    run(L_battle_queueCounterDigitGfx);
    LR = return_address;
    return R0;
}

/*
 * battle_queueCounterDigitGfx() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_queueCounterDigitGfx(void) {
    R0 = battle_queueCounterDigitGfx_typed();
    return DONE;
}

/* ── battle_queueDigitTileGfx ── */
/*
 * battle_queueDigitTileGfx: Queues a single 32-byte (one 8x8 4bpp tile) graphics copy from a ROM tile table
 * into VRAM, used to render one digit of the battle counter UI.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D61A-0801D65C THUMB, bn6f asm00_2.s:31649). Contract: inputs r0 r1 lr; outputs r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_queueDigitTileGfx_typed) */
static Next L_battle_queueDigitTileGfx(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 0801D61A: push {r1,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r1);
        ST32(a + 4, lr);
    }
    /* 0801D61C: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801D61E: mul r0, r2 */
    r0 = r0 * r2;
    /* 0801D620: ldr r3, off_801D634 // =battleCounterDigitTiles_86E968C */
    r3 = A_battleCounterDigitTiles_86E968C;
    /* 0801D622: add r0, r0, r3 */
    r0 = r0 + r3;
    /* 0801D624: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R2 = r2;
        SYNC_SNAP(R1) LR = (u32)0x801D628 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801D628);
        SYNC_CHECK(0x801D628, R1);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D628);
    }
    /* 0801D628: pop {r1,pc} */
    {
        u32 a = SP;
        r1 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_queueDigitTileGfx_typed(u32 tile_index, u32 vram_destination_pointer) {
    R0 = tile_index;
    R1 = vram_destination_pointer;
    u32 return_address = LR;
    run(L_battle_queueDigitTileGfx);
    LR = return_address;
    return R0;
}

/*
 * battle_queueDigitTileGfx(r0 = tile_index, r1 = vram_destination_pointer) -> r0. The other results its
 * contract lists (r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_queueDigitTileGfx(void) {
    R0 = battle_queueDigitTileGfx_typed(R0, R1);
    return DONE;
}

/* ── battle_drawHandEmptySlotMarker ── */
/*
 * battle_drawHandEmptySlotMarker: Draws a fixed two-tile OAM marker at the object's projected screen position
 * when its battle hand slot is empty (0xFFFF) and the linked 0x2036120 record has either of two marker
 * halfwords set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D65C-0801D6D8 THUMB, bn6f asm00_2.s:31687). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_drawHandEmptySlotMarker_typed) */
static Next L_battle_drawHandEmptySlotMarker(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
L_0801D65C:;
    /* 0801D65C: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0801D65E: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D660: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D662: bl getBattleHandAddr_8010018 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D666 | 1u;
        CALL_LEAF(getBattleHandAddr_8010018, 0x801D666);
        SYNC_CHECK(0x801D666, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D666);
    }
    /* 0801D666: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 0801D668: add r1, #1 */
    r1 = r1 + 1;
    /* 0801D66A: lsl r1, r1, #1 */
    r1 = (r1 << 1);
    /* 0801D66C: ldrh r0, [r0,r1] */
    r0 = LD16(r0 + r1);
    /* 0801D66E: ldr r1, dword_801D6D4 // =0xffff */
    r1 = 0xFFFF;
    /* 0801D670: cmp r0, r1 */
    nz = SUBS(r0, r1);
    /* 0801D672: bne locret_801D6C8 */
    if (COND_NE) {
        goto L_0801D6C8;
    }
    /* 0801D674: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D676: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D678: bl getEntryPtr_2036120_1D0_802E070 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x801D67C | 1u;
        CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x801D67C);
        SYNC_CHECK(0x801D67C, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D67C);
    }
    /* 0801D67C: ldrh r1, [r0,#0x36] */
    r1 = LD16(r0 + 0x36);
    /* 0801D67E: cmp r1, #0 */
    if (r1 != 0) {
        goto L_0801D688;
    }
    /* 0801D680: bne loc_801D688 */
    /* 0801D682: ldrh r1, [r0,#0x38] */
    r1 = LD16(r0 + 0x38);
    /* 0801D684: cmp r1, #0 */
    nz = SUBS(r1, 0);
    /* 0801D686: beq locret_801D6C8 */
    if (COND_EQ) {
        goto L_0801D6C8;
    }
L_0801D688:;
    /* 0801D688: ldr r1, [r5,#0x48] */
    r1 = LD32(r5 + 0x48);
    /* 0801D68A: mov r0, #0x34 */
    r0 = 0x34;
    /* 0801D68C: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0801D68E: bl projectObjectToScreen_800362C */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D692 | 1u;
        CALL_LEAF(projectObjectToScreen_800362C, 0x801D692);
        SYNC_CHECK(0x801D692, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x801D692);
    }
    /* 0801D692: cmp r2, #0 */
    nz = SUBS(r2, 0);
    /* 0801D694: beq locret_801D6C8 */
    if (COND_EQ) {
        goto L_0801D6C8;
    }
    /* 0801D696: bl battle_applyNaviStatsXYOffset */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D69A | 1u;
        CALL_LEAF(battle_applyNaviStatsXYOffset, 0x801D69A);
        SYNC_CHECK(0x801D69A, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x801D69A);
    }
    /* 0801D69A: mov r2, #0xff */
    r2 = 0xFF;
    /* 0801D69C: add r2, r2, r2 */
    r2 = r2 + r2;
    /* 0801D69E: add r2, #1 */
    r2 = r2 + 1;
    /* 0801D6A0: and r0, r2 */
    r0 = r0 & r2;
    /* 0801D6A2: lsl r0, r0, #0x10 */
    r0 = (r0 << 16);
    /* 0801D6A4: mov r2, #0xff */
    r2 = 0xFF;
    /* 0801D6A6: and r1, r2 */
    r1 = r1 & r2;
    /* 0801D6A8: add r6, r0, r1 */
    r6 = r0 + r1;
    /* 0801D6AA: ldr r1, dword_801D6D0 // =0xc7b4 */
    r1 = 0xC7B4;
    /* 0801D6AC: ldr r0, dword_801D6CC // =0x40004000 */
    r0 = 0x40004000;
    /* 0801D6AE: add r0, r0, r6 */
    r0 = r0 + r6;
    /* 0801D6B0: mov r2, #2 */
    r2 = 2;
    /* 0801D6B2: mov r3, #0 */
    r3 = 0;
    /* 0801D6B4: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 0801D6B6: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R6 = r6;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801D6BA | 1u;
        CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801D6BA);
        SYNC_CHECK(0x801D6BA, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x801D6BA);
    }
    /* 0801D6BA: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 0801D6BC: add r0, #9 */
    r0 = r0 + 9;
    /* 0801D6BE: add r1, #4 */
    r1 = r1 + 4;
    /* 0801D6C0: mov r2, #2 */
    r2 = 2;
    /* 0801D6C2: mov r3, #0 */
    r3 = 0;
    /* 0801D6C4: bl sprite_queueOamEntryThunk_802FE28 // (u32 a1, u16 a2, int notUsed, int a4) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801D6C8 | 1u;
        CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x801D6C8);
        SYNC_CHECK(0x801D6C8, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x801D6C8);
    }
L_0801D6C8:;
    /* 0801D6C8: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_drawHandEmptySlotMarker_typed(u32 context_struct) {
    R5 = context_struct;
    u32 return_address = LR;
    run(L_battle_drawHandEmptySlotMarker);
    LR = return_address;
    return R0;
}

/*
 * battle_drawHandEmptySlotMarker(r5 = context_struct) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_drawHandEmptySlotMarker(void) {
    R0 = battle_drawHandEmptySlotMarker_typed(R5);
    return DONE;
}

/* ── battle_applyNaviStatsXYOffset ── */
/*
 * battle_applyNaviStatsXYOffset: Adjusts an (x,y) coordinate pair by a per-entry offset selected from a small
 * table using byte 0x16 of the battle NaviStats record.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801D6D8-0801D71A THUMB, bn6f asm00_2.s:31753). Contract: inputs r0 r1 r5 lr; outputs r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_applyNaviStatsXYOffset_typed) */
static Next L_battle_applyNaviStatsXYOffset(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR;
    /* 0801D6D8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801D6DA: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 0801D6DC: ldr r0, [r5,#0x48] */
    r0 = LD32(r5 + 0x48);
    /* 0801D6DE: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 0801D6E0: mov r1, #0x29 */
    r1 = 0x29;
    /* 0801D6E2: bl GetBattleNaviStatsByte */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R3, R5) LR = (u32)0x801D6E6 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte, 0x801D6E6);
        SYNC_CHECK(0x801D6E6, R2, R3, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801D6E6);
    }
    /* 0801D6E6: add r0, r0, r0 */
    r0 = r0 + r0;
    /* 0801D6E8: ldr r3, off_801D6FC // =dword_801D700 */
    r3 = A_dword_801D700;
    /* 0801D6EA: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 0801D6EC: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 0801D6EE: mov r2, #0 */
    r2 = 0;
    /* 0801D6F0: ldrsb r2, [r3,r2] */
    r2 = LDS8(r3 + r2);
    /* 0801D6F2: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 0801D6F4: mov r2, #1 */
    r2 = 1;
    /* 0801D6F6: ldrsb r2, [r3,r2] */
    r2 = LDS8(r3 + r2);
    /* 0801D6F8: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 0801D6FA: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_applyNaviStatsXYOffset_typed(u32 base_x, u32 base_y, u32 battle_side_struct) {
    R0 = base_x;
    R1 = base_y;
    R5 = battle_side_struct;
    u32 return_address = LR;
    run(L_battle_applyNaviStatsXYOffset);
    LR = return_address;
    return R0;
}

/*
 * battle_applyNaviStatsXYOffset(r0 = base_x, r1 = base_y, r5 = battle_side_struct) -> r0. The other results its
 * contract lists (r1) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_applyNaviStatsXYOffset(void) {
    R0 = battle_applyNaviStatsXYOffset_typed(R0, R1, R5);
    return DONE;
}

/* ── battle_stepOpponentHpReadout_801D71A ── */

enum {
    HP_COLOR_NORMAL = 0,
    HP_COLOR_RISING = 1,
    HP_COLOR_FALLING = 2, /* also used for low HP */
    HP_HOLD_FRAMES = 15,
    HP_STEP_SHIFT = 3, /* each frame covers an eighth of the gap... */
    HP_MIN_STEP = 4    /* ...plus this much */
};

/* Roll the displayed HP of the first living opponent toward its real HP, and
 * pick the colour of the number. The incoming opponentHp, change and shownHp
 * are handed back unchanged on paths that do not compute them. */
static void update_opponent_hp_readout(Rec_update_opponent_hp_readout_readout *readout) {
    BattleState *battleState = eToolkit.BattleStatePtr;
    /* The list of living opponents holds object pointers. */
    BattleObject **aliveOpponents = (BattleObject **)battleState->AliveOpponentActors;
    BattleObject *opponent = aliveOpponents[0];

    if (opponent == NULL) {
        offsetof(BattleState, AliveOpponentActors);
        return;
    }

    u32 hp = opponent->HP;
    u32 shown = readout->unk_50;

    if (hp != shown) {
        u32 step, next;
        bool overshot;

        if (hp < shown) {
            readout->unk_52 = HP_COLOR_FALLING;
            step = ((s32)(shown - hp) >> HP_STEP_SHIFT) + HP_MIN_STEP;
            next = shown - step;
            overshot = (s32)next < (s32)hp;
        } else {
            readout->unk_52 = HP_COLOR_RISING;
            step = ((s32)(hp - shown) >> HP_STEP_SHIFT) + HP_MIN_STEP;
            next = shown + step;
            overshot = (s32)next > (s32)hp;
        }

        if (overshot) {
            next = hp;
        }

        readout->unk_50 = next;
        readout->unk_54 = HP_HOLD_FRAMES;
        return;
    }

    u32 hold = readout->unk_54;
    if (hold != 0) {
        /* Only count down; the colour settles on a later frame. */
        readout->unk_54 = hold - 1;
        return;
    }

    u32 lowHp = opponent->MaxHP >> 2;
    u32 color = hp <= lowHp ? HP_COLOR_FALLING : HP_COLOR_NORMAL;
    readout->unk_52 = color;
}

Next battle_stepOpponentHpReadout_801D71A(void) {
    update_opponent_hp_readout(G(Rec_update_opponent_hp_readout_readout, R5));
    RETURN_TO_CALLER();
}

/* ── ui_drawNumericCounter_801D792 ── */
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);
u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

enum {
    COUNTER_DIGITS = 4,
    COUNTER_DIGIT_BITS = 4,
    COUNTER_DIGIT_MASK = 0xF,
    COUNTER_ROWS = 2,
    COUNTER_DIGIT_TILE = 0xC1A0,   /* upper tile of the digit 0; the lower one comes next */
    COUNTER_BLANK_DIGITS = 0xAAAA, /* the blank digit in every position */
    COUNTER_COLUMN = 0x19,
    COUNTER_LAYER = 3,
    COUNTER_ICON_BYTES = 0x20
};

/* The object that shows the counter; layout as this function uses it. */
typedef struct {
    u8 pad_00[80];
    u16 Value;
    u8 Icon;
} NumericCounterObject;

/* Draw the object's number in the corner of the screen and load the icon next to it. */
static void draw_counter(const NumericCounterObject *counter) {
    u16 tiles[COUNTER_ROWS * COUNTER_DIGITS];
    u16 *upper = tiles;
    u16 *lower = tiles + COUNTER_DIGITS;
    u32 digits = bcd_convert_memory_bcdConvert(counter->Value, 0, 0).packed_digits;
    digits |= COUNTER_BLANK_DIGITS << (count_hex_digits_countHexDigits_8000C5C(digits) * COUNTER_DIGIT_BITS);

    for (s32 column = COUNTER_DIGITS - 1; column >= 0; column--) {
        u32 tile = COUNTER_DIGIT_TILE + (digits & COUNTER_DIGIT_MASK) * COUNTER_ROWS;
        upper[column] = tile;
        lower[column] = tile + 1;
        digits >>= COUNTER_DIGIT_BITS;
    }
    copy_background_tile_block(COUNTER_COLUMN, 0, COUNTER_LAYER, tiles, COUNTER_DIGITS, COUNTER_ROWS);
    queue_eight_word_transfer(A_dword_86E1C78 + counter->Icon * COUNTER_ICON_BYTES, A_unk_3001AE0, COUNTER_ICON_BYTES);
}

/* ui_drawNumericCounter_801D792(r5 = object that shows the counter) */
Next ui_drawNumericCounter_801D792(void) {
    draw_counter(G(NumericCounterObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_shouldUseSimpleAnimMode_801D814 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_shouldUseSimpleAnimMode_801D814(void) {
    return get_battle_mode();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

FlagTestResult test_battle_flag_mask(u32 mask);
/* generated wrapper: TestBattleFlag_0x40 calls its typed function test_battle_flag_mask directly (C values, no guest registers) */
static inline bool call_TestBattleFlag_0x40(void) {
    FlagTestResult result = test_battle_flag_mask(0x40u);
    return result.masked == 0;
}

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

enum {
    ALWAYS_SIMPLE_BATTLE_MODE = 5,
    NORMAL_ANIM_EVENT_LOW = 0x63, /* low byte of event flag 0x163 */
    SIMPLE_ANIM_EVENT_LOW = 0xE0, /* low byte of event flag 0xE0 */
    NORMAL_ANIM_BATTLE_EFFECT = 0x200000
};

/* Decide whether battle animations should use the simple mode.
 * Returns 1 for simple mode, 0 otherwise. */
u32 battle_should_use_simple_anim_mode(void) {
    u32 mode = call_GetBattleMode_battle_shouldUseSimpleAnimMode_801D814();

    if (mode == 1) {
        return 0;
    }
    if (mode == ALWAYS_SIMPLE_BATTLE_MODE) {
        return 1;
    }

    if (!call_TestEventFlagFromImmediate(1, NORMAL_ANIM_EVENT_LOW)) { /* event 0x163 set: normal mode */
        return 0;
    }
    if (!call_TestBattleFlag_0x40()) { /* battle flag 0x40 set: normal mode */
        return 0;
    }
    if (call_GetBattleEffects() & NORMAL_ANIM_BATTLE_EFFECT) { /* this battle effect is active: normal mode */
        return 0;
    }

    /* event 0xE0 must be set for simple mode */
    if (call_TestEventFlagFromImmediate(0, SIMPLE_ANIM_EVENT_LOW)) {
        return 0;
    }
    return 1;
}

/* battle_shouldUseSimpleAnimMode_801D814() -> r0 (r4 is saved and restored by the original) */
Next battle_shouldUseSimpleAnimMode_801D814(void) {
    R0 = battle_should_use_simple_anim_mode();
    RETURN_TO_CALLER();
}
