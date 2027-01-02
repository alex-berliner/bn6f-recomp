/*
 * battle/hud_panels.c
 * The second half of the battle display: scene setup by request bits, gauge, enemy names, messages and result
 * tiles.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_sceneFrameSetup_801DA24 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 queue_gfx_list_returning_last(u32 *list, u32 entry_value);

PlayerLookupResult find_player_object(void);
/* generated wrapper: battle_preUpdateAndGetPlayerObject_80103EC calls its typed function find_player_object directly (C values, no guest registers) */
static inline u32 call_battle_preUpdateAndGetPlayerObject_80103EC_battle_sceneFrameSetup_801DA24(void) {
    return (u32)(uintptr_t)find_player_object().object;
}

enum {
    BATTLE_SCENE_BG3_CONTROL = 0x1F09 /* BG3 control value of the battle scene */
};

/* eStruct2035280 layout as this function uses it: the player's battle object, kept for later frames. */
typedef struct {
    u8 pad_00[0x48];
    u32 PlayerObject;
} BattleScenePlayerRecord;

/* Set the battle scene's BG3 control value, queue its GFX transfers, and
 * store the player object pointer in the battle struct for later frames.
 * Returns the result of the last queueing. */
static u32 setup_scene_frame(u32 entry_value) {
    RenderInfo *renderInfo = eToolkit.RenderInfoPtr;
    renderInfo->BG3Control = BATTLE_SCENE_BG3_CONTROL;

    u32 last_queue_value = queue_gfx_list_returning_last(battleSceneGfxTransferList, entry_value);

    u32 playerObject = call_battle_preUpdateAndGetPlayerObject_80103EC_battle_sceneFrameSetup_801DA24();
    ((BattleScenePlayerRecord *)&eStruct2035280)->PlayerObject = playerObject;
    return last_queue_value;
}

void battle_setupSceneFrame(void) {
    setup_scene_frame(0);
}

/* battle_sceneFrameSetup_801DA24: inputs r10; outputs r3 r5 (left by the GFX queue call) */
Next battle_sceneFrameSetup_801DA24(void) {
    R3 = setup_scene_frame(R3);
    RETURN_TO_CALLER();
}

/* ── dispatch_801DA48 ── */
/* Size of the dispatcher's stack frame (r5-r7 and lr). */
#define DISPATCH_FRAME_SIZE 16

/* Run one routine from the table. Each routine expects eStruct2035280 in r5. */
/* register form: the routines take their context in r5 (with the table cursor and
 * remaining mask live in r6/r7), and the dispatcher must leave r5-r7 as it found them.
 * They also run below the dispatcher's stack frame: some leave stack addresses in
 * registers that are returned to the caller, so SP must match.
 * The routine address is read from the table here (no struct: routine address table). */
static void call_table_routine(u32 *entry, u32 remaining_mask) {
    u32 routine = LD32((u32)(uintptr_t)entry);
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    SP -= DISPATCH_FRAME_SIZE;
    R0 = routine;
    R5 = A_eStruct2035280;
    R6 = (u32)(uintptr_t)entry;
    R7 = remaining_mask;
    /* routines see the flags of the mask shift: C set, Z if no bits remain, N and V clear */
    SET_FLAGS_CMP(remaining_mask, 0);
    GUEST_CALL_ADDR(routine);
    SP += DISPATCH_FRAME_SIZE;

    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
}

/* Run every routine of off_801DA6C whose bit is set in the mask, from bit 0 upward. */
void run_selected_routines(u32 mask) {
    const u32 *entry = off_801DA6C;

    while (mask != 0) {
        bool selected = mask & 1;
        mask >>= 1;
        if (selected) {
            call_table_routine((u32 *)&*entry, mask);
        }
        entry += 1;
    }
}

/* dispatch_801DA48(r0 = routine bit mask) */
Next dispatch_801DA48(void) {
    run_selected_routines(R0);
    SET_FLAGS_ADD(0, 0); /* the loop always ends with Z set, N, C and V clear */
    RETURN_TO_CALLER();
}

/* ── dispatch_801DACC ── */

/* register form: the handlers take the HUD state in r5, and the dispatcher's
 * table cursor and remaining bits are live in r6/r7; r5-r7 are restored afterwards.
 * They are entered with the flags of the bit test: C set, Z/N from the remaining bits. */
static u32 call_update_handler_dispatch_801DACC(u32 handler, u32 table_entry, u32 remaining, bool overflow) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    R0 = handler;
    R5 = A_eStruct2035280;
    R6 = table_entry;
    R7 = remaining;
    if (overflow) {
        SET_FLAGS_CMP(0x80000000, 1); /* C = 1, V = 1 */
    } else {
        SET_FLAGS_CMP(0, 0); /* C = 1, V = 0 */
    }
    SET_FLAGS_NZ(remaining);
    GUEST_CALL_ADDR(handler);

    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return R0;
}

/* Run the update handler for every requested bit that is also enabled in
 * eStruct2035280's flags, lowest bit first (these redraw parts of the battle
 * and custom-screen graphics). */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow) {
    u32 pending = eStruct2035280.UnkFlags_44 & requested;
    DispatchResult_dispatch_801DACC result;

    result.last_value = requested;
    /* V is untouched when nothing is pending, and cleared otherwise.
     * 0x7FFFFFFF + 1 overflows without carry; 0 + 0 does neither. */
    result.overflow_seed = (pending == 0 && entry_overflow) ? 0x7FFFFFFF : 0;

    for (u32 entry = A_off_801DAF0; pending != 0; entry += 4) {
        bool wanted = (pending & 1) != 0;

        pending >>= 1;
        if (wanted) {
            /* only the first table entry still sees the caller's V; advancing the cursor clears it */
            bool overflow = entry == A_off_801DAF0 && entry_overflow;

            result.last_value = call_update_handler_dispatch_801DACC(LD32(entry), entry, pending, overflow);
        }
    }
    return result;
}

/* dispatch_801DACC(r0 = flags) */
Next dispatch_801DACC(void) {
    DispatchResult_dispatch_801DACC result = run_update_handlers_dispatch_801DACC(R0, OVERFLOW_FLAG());
    R0 = result.last_value;
    SET_FLAGS_ADD(result.overflow_seed, result.overflow_seed & 1); /* C = 0, V */
    RETURN_TO_CALLER();
}

/* ── flags_clearBitMaskOne_801DB54 ── */
u32 clear_flag_bits(u32 clear_mask);

enum {
    BATTLE_FLAG_BIT_ONE = 1, /* the battle flag bit that this function turns off */
};

/* Turn off bit 0x1 of the battle flag word. Returns what clear_flag_bits returns. */
static u32 clear_battle_flag_bit_one(void) {
    return clear_flag_bits(BATTLE_FLAG_BIT_ONE);
}

/* flags_clearBitMaskOne_801DB54: no arguments. Besides the callee's result, the original
 * leaves the mask and the address of the flag struct behind for its caller. */
Next flags_clearBitMaskOne_801DB54(void) {
    R2 = clear_battle_flag_bit_one();
    R0 = BATTLE_FLAG_BIT_ONE;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_setUnkFlagBit0_eStruct2035280_801DB60 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum { STORY_BATTLE_UNK_FLAG_BIT0 = 1 };

/* Set bit 0 of the story-battle related flag word in eStruct2035280.
 * Returns the updated flag word. */
static u32 set_unk_flag_bit0_eStruct2035280(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(STORY_BATTLE_UNK_FLAG_BIT0);
}

/* battle_setUnkFlagBit0_eStruct2035280_801DB60: lr -> r0, r1, r2 */
Next battle_setUnkFlagBit0_eStruct2035280_801DB60(void) {
    R2 = set_unk_flag_bit0_eStruct2035280();
    R0 = STORY_BATTLE_UNK_FLAG_BIT0;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── flags_clearBitMaskTwo_801DB6C ── */
/* Bit 1 (value 0x2) of the battle flag word at eStruct2035280+0x44. */
enum { FLAG_BIT1_MASK = 0x2 };

/* Results of flags_clearBits_20352C4_801BEC2: the mask it was given, and the two
 * values it leaves behind (their game meaning is not known yet). */
typedef struct {
    u32 mask_result;
    u32 result_word;
    u32 result_extra;
} FlagsClearResult_flags_clearBitMaskTwo_801DB6C;

u32 clear_flag_bits(u32 clear_mask);
/* generated wrapper: flags_clearBits_20352C4_801BEC2 calls its typed function clear_flag_bits directly (C values, no guest registers) */
static inline FlagsClearResult_flags_clearBitMaskTwo_801DB6C call_clear_flags_mask(u32 mask) {
    u32 outcome = clear_flag_bits(mask);
    FlagsClearResult_flags_clearBitMaskTwo_801DB6C result = {mask, A_eStruct2035280, outcome};
    return result;
}

/* Clear bit 1 in the battle flag word. The callee leaves the mask unchanged. */
static FlagsClearResult_flags_clearBitMaskTwo_801DB6C clear_battle_flag_bit1(void) {
    return call_clear_flags_mask(FLAG_BIT1_MASK);
}

/* flags_clearBitMaskTwo_801DB6C: clears bit 1, writes the callee's results back to
 * the registers, then returns to the caller (the original pops LR into PC). */
Next flags_clearBitMaskTwo_801DB6C(void) {
    FlagsClearResult_flags_clearBitMaskTwo_801DB6C result = clear_battle_flag_bit1();
    R0 = result.mask_result;
    R1 = result.result_word;
    R2 = result.result_extra;
    RETURN_TO_CALLER();
}

/* ── flags_setBitMaskTwo_801DB78 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

typedef struct {
    u32 flag_bits;
    u32 flag_word;
} SetBitMaskTwoResult;

/* Set bit 1 in the battle flag word. Returns the mask that was set and the updated word. */
static SetBitMaskTwoResult set_flag_bits_bit1(void) {
    SetBitMaskTwoResult result;
    result.flag_bits = 1u << 1;
    result.flag_word = set_status_bits_flagSetBits_eStruct2035280_801BEB8(result.flag_bits);
    return result;
}

/* flags_setBitMaskTwo_801DB78() -> (r0 = mask, r1 = flag struct address, r2 = updated flag word) */
Next flags_setBitMaskTwo_801DB78(void) {
    SetBitMaskTwoResult result = set_flag_bits_bit1();
    R0 = result.flag_bits;
    R1 = A_eStruct2035280;
    R2 = result.flag_word;
    RETURN_TO_CALLER();
}

/* ── battleObject_registerCustomArm_801DB84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
InvertResult battle_network_invert(u32 value);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_battleObject_registerCustomArm_801DB84(u32 value) {
    return battle_network_invert(value).result;
}

ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);

/* battleObject_registerCustomArm_801DB84: 0801DB84-0801DBD4 THUMB, bn6f asm00_2.s:31640 */

enum {
    ARM_SLOT_COUNT = 6,  /* entries in the custom-arm table */
    CUSTOM_ARM_POSE = 3, /* pose whose arm attachment point is looked up */
    ARM_HEIGHT_BIAS = 8  /* added to the attachment height before it is negated */
};

/* Register the battle object in the custom-arm table, unless it is already there.
 * searchResult receives the number of slots left in the search if the object is
 * already registered, or 0 if the table is full. When a slot is claimed it is the
 * table offset that the position lookup reports. */
void register_custom_arm(BattleObject *battleObject, u32 *searchResult) {
    u32 invert;
    u32 index;
    Rec_dword_20352E0 *slot;
    ArmPosition_getBattleArmPositionMaybe_8018810 position;

    invert = call_battle_networkInvert_battleObject_registerCustomArm_801DB84(battleObject->Alliance);

    /* Already registered: report where the search stopped. */
    for (index = 0; index < ARM_SLOT_COUNT; index++) {
        slot = &dword_20352E0[index];
        if (slot->unk_00_u8 != 0 && slot->unk_04 == battleObject) {
            *searchResult = ARM_SLOT_COUNT - index;
            return;
        }
    }

    /* Not registered: claim the first free slot. */
    for (index = 0; index < ARM_SLOT_COUNT; index++) {
        slot = &dword_20352E0[index];
        if (slot->unk_00_u8 == 0) {
            slot->unk_03 = invert;
            position = get_battle_arm_position(battleObject->NameID, CUSTOM_ARM_POSE, battleObject->Alliance,
                                               battleObject->DirectionFlip);
            *searchResult = position.table_offset;
            slot->unk_01 = position.x;
            slot->unk_02 = -position.y - ARM_HEIGHT_BIAS;
            slot->unk_04 = battleObject;
            slot->unk_00_u8 = 1; /* slot in use */
            return;
        }
    }

    /* Table full. */
    *searchResult = 0;
}

Next battleObject_registerCustomArm_801DB84(void) {
    u32 savedR4 = R4;
    register_custom_arm(G(BattleObject, R5), &R3);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleRefreshTrackedObjectArmPos_801DBD4 ── */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);

/* battleRefreshTrackedObjectArmPos_801DBD4: 0801DBD4-0801DC06 THUMB, bn6f asm00_2.s:31691
 *
 * Looks up the object in the 6-slot arm-tracking table (8 bytes per slot:
 * u8 in_use at +0, u32 object at +4, arm bytes written at +1 and +2).
 * If found, recomputes the arm position for that slot. If not, leaves the slot table alone.
 */
enum {
    ARM_TRACK_SLOT_COUNT = 6,
    TRACKED_ARM_POSE = 3,
    TRACKED_ARM_RAISE = 8 /* pixels */
};

/* unchanged is handed back as the result's arm_y when no slot tracks the object. */
ArmRefreshResult refresh_tracked_arm_pos(BattleObject *object, u32 unchanged) {
    for (u32 slot = 0; slot < ARM_TRACK_SLOT_COUNT; slot++) {
        Rec_dword_20352E0 *entry = &dword_20352E0[slot];

        if (entry->unk_00_u8 == 0 || entry->unk_04 != object) {
            continue;
        }

        ArmPosition_getBattleArmPositionMaybe_8018810 position =
            get_battle_arm_position(object->NameID, TRACKED_ARM_POSE, object->Alliance, object->DirectionFlip);
        u32 arm_y = -position.y - TRACKED_ARM_RAISE;

        entry->unk_01 = position.x;
        entry->unk_02 = arm_y;
        return (ArmRefreshResult){arm_y, position.table_offset};
    }

    return (ArmRefreshResult){unchanged, 0};
}

Next battleRefreshTrackedObjectArmPos_801DBD4(void) {
    ArmRefreshResult res = refresh_tracked_arm_pos(G(BattleObject, R5), R1);
    R1 = res.arm_y;
    R3 = res.table_offset;
    RETURN_TO_CALLER();
}

/* ── battleObject_setCustomGaugeBarAnimate_801DC06 ── */
/* Custom-gauge bar animation slots: a small table searched by the battle object that owns a slot. */
enum {
    GAUGE_ANIM_SLOT_COUNT = 6,
    GAUGE_ANIM_PANEL_INDEX_BIAS = 8 /* subtracted from the panel index before it is stored */
};

/* Find the slot in use for `key`. If found, store param A and the biased param B
 * into it. If not found, change nothing.
 * The result is filled in declaration order: the adapter's second, third and fourth
 * outputs, then the two operands of the last compare. */
GaugeAnimResult set_gauge_anim_for_key(u32 param_a, u32 param_b, u32 key) {
    u8 in_use = 0;
    u32 i;

    for (i = 0; i < GAUGE_ANIM_SLOT_COUNT; i++) {
        in_use = dword_20352E0[i].unk_00_u8;
        if (in_use != 0 && dword_20352E0[i].unk_04 == key) {
            u32 panel_index = param_b - GAUGE_ANIM_PANEL_INDEX_BIAS;
            u32 slots_left = GAUGE_ANIM_SLOT_COUNT - i;

            dword_20352E0[i].unk_01 = param_a;
            dword_20352E0[i].unk_02 = panel_index;
            /* The flags come from removing the bias from param B. */
            return (GaugeAnimResult){panel_index, in_use, slots_left, param_b, GAUGE_ANIM_PANEL_INDEX_BIAS};
        }
    }

    /* The flags come from the loop count reaching zero (1 - 1). */
    return (GaugeAnimResult){param_b, in_use, 0, 1, 1};
}

/* battleObject_setCustomGaugeBarAnimate_801DC06(r0 = param A, r1 = param B, r5 = key) -> r1, r2, r3
 * r0 is clobbered and r4, r6, r7 are restored by the original's pop. */
Next battleObject_setCustomGaugeBarAnimate_801DC06(void) {
    GaugeAnimResult res = set_gauge_anim_for_key(R0, R1, R5);
    R1 = res.panel_index_or_param_b;
    R2 = res.in_use;
    R3 = res.slots_left;
    RETURN_TO_CALLER();
}

/* ── releaseSlotByValue_801DC36 ── */
enum { SLOT_COUNT = 6 };

/* Free the first occupied slot with a matching value. */
SlotReleaseResult release_slot_by_value(u32 value) {
    Rec_dword_20352E0 *slot = dword_20352E0;
    u32 remaining = SLOT_COUNT;
    u32 flag = 0;

    while (remaining != 0) {
        flag = slot->unk_00_u8;
        if (flag != 0 && slot->unk_04 == value) {
            /* Clear both words of the occupied slot. */
            slot->unk_00 = 0;
            slot->unk_04 = 0;
            return (SlotReleaseResult){.status = 0, .last_flag = flag, .remaining = remaining};
        }
        ++slot;
        --remaining;
    }

    return (SlotReleaseResult){.status = 1, .last_flag = flag, .remaining = 0};
}

Next releaseSlotByValue_801DC36(void) {
    SlotReleaseResult result = release_slot_by_value(R5);
    R2 = result.last_flag;
    R3 = result.remaining;
    RETURN_TO_CALLER();
}

/* ── battleClearFlagBit2 ── */
/* Values left in the guest result registers by the flag routine, as the adapter hands them back. */
typedef struct {
    u32 cleared_mask; /* the value the flag routine leaves as its first result */
    u32 flag_out_1;   /* second result of the flag routine */
    u32 flag_out_2;   /* third result of the flag routine */
} FlagClearResult;

u32 clear_flag_bits(u32 clear_mask);
/* generated wrapper: flags_clearBits_20352C4_801BEC2 calls its typed function clear_flag_bits directly (C values, no guest registers) */
static inline FlagClearResult call_clear_flag_bits_raw(u32 mask) {
    u32 result = clear_flag_bits(mask);
    return (FlagClearResult){mask, A_eStruct2035280, result};
}

#define BATTLE_FLAG_BIT2 (1u << 2)

/* Clear bit 2 of the battle flags and return what the flag routine left behind. */
static FlagClearResult clear_battle_flag_bit2(void) {
    return call_clear_flag_bits_raw(BATTLE_FLAG_BIT2);
}

/* battleClearFlagBit2() -> r0 = cleared mask; r1, r2 as left by the flag routine */
Next battleClearFlagBit2(void) {
    FlagClearResult result = clear_battle_flag_bit2();
    R0 = result.cleared_mask;
    R1 = result.flag_out_1;
    R2 = result.flag_out_2;
    RETURN_TO_CALLER();
}

/* ── battle_setFlag0x04_eStruct2035280_801DC6E ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    /* the flag this function raises in the flag word of eStruct2035280 */
    STATUS_FLAG_801DC6E = 1 << 2
};

/* Raises this function's flag in the eStruct2035280 flag word.
 * Returns the updated flag word. */
static u32 set_status_flag_801DC6E(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(STATUS_FLAG_801DC6E);
}

/* battle_setFlag0x04_eStruct2035280_801DC6E: 0801DC6E-0801DC7C THUMB
 *   inputs:  c lr
 *   outputs: r0 r1 r2 lr
 *   clobbers: nz c
 *   preserved: - */
Next battle_setFlag0x04_eStruct2035280_801DC6E(void) {
    R2 = set_status_flag_801DC6E();
    R0 = STATUS_FLAG_801DC6E;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_statusListClaimSlot_801DC7C ── */
/* ---------------------------------------------------------------------------
 * Object status list: four slots at byte_203EB50.  A slot is free when its
 * kind byte is zero; a claimed slot caches a battle object's name ID and HP
 * (shown by the battle UI) together with the object pointer.
 *
 * Slot fields: unk_00 kind, unk_02 HP, unk_04 and unk_05 the two caller bytes,
 * offset 6 name ID, unk_08 and unk_09 cleared on claim, unk_0C owning object,
 * unk_10 claim stamp.
 * ------------------------------------------------------------------------- */
enum {
    STATUS_SLOTS = 4,
    STATUS_KIND_FREE = 0,
    STATUS_KIND_NORMAL = 3,
    STATUS_KIND_SPECIAL = 0x1B,
    STATUS_CLAIM_STAMP = 0x0B0B0B0B, /* written to a slot when it is claimed */
    STATUS_UI_REQUEST = 4            /* request bit that refreshes the status readouts */
};

/* Status slot layout as this function uses it: the name ID, which the record type leaves as a gap. */
typedef struct {
    u8 pad_00[6];
    u16 NameID;
    u8 pad_08[12];
} StatusSlotNameRecord;

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

/* The claim's result, plus the address the UI request leaves behind. */

/* Claim a status slot for `object`, storing the two caller bytes beside it.
 * The first free slot wins; if the object already owns a slot, or all four
 * slots are taken, nothing is written.  A successful claim pokes the request
 * bit so the UI rebuilds.
 * The status holds, in order: 1 if nothing was claimed (else 0); the last
 * owner scanned (on a claim, the request word); the number of slots left to
 * scan (on a claim, the slot kind); and the two sides of the last compare. */
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object) {
    u32 slot = 0;
    BattleObject *owner = NULL; /* owner of the last occupied slot looked at */
    bool duplicate = false;

    while (byte_203EB50[slot].unk_00 != STATUS_KIND_FREE) {
        owner = (BattleObject *)byte_203EB50[slot].unk_0C;
        if (owner == object) { /* the object already has a slot */
            duplicate = true;
            break;
        }
        slot++;
        if (slot == STATUS_SLOTS) { /* all slots are in use */
            break;
        }
    }

    if (duplicate || slot == STATUS_SLOTS) {
        /* the last compare on these paths was between equal values */
        StatusSlotClaim refused = {{1, (uintptr_t)owner, STATUS_SLOTS - slot, 0, 0}, param1};
        return refused;
    }

    u16 name_id = object->NameID;
    u8 kind = STATUS_KIND_NORMAL;
    if (name_id == BATTLE_OBJECT_NAME_ID_STATUS_LIST_MEMBER ||
        (name_id >= BATTLE_OBJECT_NAME_ID_BLOCK_FIRST && name_id <= BATTLE_OBJECT_NAME_ID_BLOCK_LAST)) {
        kind = STATUS_KIND_SPECIAL; /* a few special name IDs use the other kind */
    }

    ((StatusSlotNameRecord *)&byte_203EB50[slot])->NameID = name_id;
    byte_203EB50[slot].unk_00 = kind;
    byte_203EB50[slot].unk_04 = param0;
    byte_203EB50[slot].unk_05 = param1;
    byte_203EB50[slot].unk_02 = object->HP;
    byte_203EB50[slot].unk_10 = STATUS_CLAIM_STAMP;
    byte_203EB50[slot].unk_0C = (Rec_update_hp_meters_object *)object;
    byte_203EB50[slot].unk_08 = 0;
    byte_203EB50[slot].unk_09 = 0;

    SetRequestBitsResult request = set_request_bits_eStruct2035280_SetRequestBits_801BECC(STATUS_UI_REQUEST);

    /* the name ID compares are the last to set carry and overflow */
    StatusSlotClaim claimed = {{0, request.bits, kind, name_id, BATTLE_OBJECT_NAME_ID_BLOCK_LAST}, request.base};
    return claimed;
}

AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object) {
    return claim_status_slot(param0, param1, object).status;
}

/* battle_statusListClaimSlot_801DC7C(r0 = param0, r1 = param1, r5 = battle object) -> r0 */
Next battle_statusListClaimSlot_801DC7C(void) {
    StatusSlotClaim out = claim_status_slot(R0, R1, G(BattleObject, R5));
    R0 = out.status.added;
    R1 = out.request_base;
    R3 = out.status.slots_left_or_new_kind;
    SET_FLAGS_CMP(out.status.cmp_a, out.status.cmp_b);
    RETURN_TO_CALLER();
}

/* ── battle_setOwnedSlotValues_801DCCC ── */
/* Table of 4 records at byte_203EB50, 0x14 bytes each. */
#define OWNED_SLOT_COUNT  4
#define OWNED_SLOT_ACTIVE 1

/* Set the two value bytes of the active slot belonging to `owner`. */
SetSlotResult set_owned_slot_values(u32 value4, u32 value5, u32 owner) {
    SetSlotResult result;
    Rec_byte_203EB50 *slot = byte_203EB50;
    u32 slotsLeft;

    result.activeMask = OWNED_SLOT_ACTIVE;
    for (slotsLeft = OWNED_SLOT_COUNT; slotsLeft != 0; slotsLeft--) {
        if ((slot->unk_00 & OWNED_SLOT_ACTIVE) && slot->unk_0C == owner) {
            slot->unk_04 = value4;
            slot->unk_05 = value5;
            result.notFound = 0;
            result.slot = (uintptr_t)slot;
            result.slotsLeft = slotsLeft;
            return result;
        }
        slot += 1;
    }

    result.notFound = 1;
    result.slot = (uintptr_t)slot;
    result.slotsLeft = 0;
    return result;
}

Next battle_setOwnedSlotValues_801DCCC(void) {
    SetSlotResult result = set_owned_slot_values(R0, R1, R5);
    RETURN_TO_CALLER();
}

/* ── sub_801DCFC ── */
/*
 * sub_801DCFC: Proposed name: battle_storeTwoBytesInMatchingSlot_801DCFC. Scans four active entries for one
 * whose key matches a register value, stores two byte arguments in it, and flags it, returning 0 on success or
 * 1 if none matched.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DCFC-0801DD34 THUMB, bn6f asm00_2.s:32539). Contract: inputs r0 r1 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801DCFC_typed) */
static Next L_sub_801DCFC(void) {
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
    /* 0801DCFC: sub sp, sp, #8 */
    SP = SP - 8;
    /* 0801DCFE: str r0, [sp] */
    ST32(SP, r0);
    /* 0801DD00: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 0801DD02: ldr r2, off_801DD58 // =byte_203EB50 */
    r2 = A_byte_203EB50;
    /* 0801DD04: mov r3, #4 */
    r3 = 4;
    /* 0801DD06: mov r1, #1 */
    r1 = 1;
L_0801DD08:;
    /* 0801DD08: ldrb r0, [r2] */
    r0 = LD8(r2);
    /* 0801DD0A: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_0801DD28;
    }
    /* 0801DD0C: beq loc_801DD28 */
    /* 0801DD0E: ldr r0, [r2,#0xc] */
    r0 = LD32(r2 + 0xC);
    /* 0801DD10: cmp r0, r5 */
    if (r0 != r5) {
        goto L_0801DD28;
    }
    /* 0801DD12: bne loc_801DD28 */
    /* 0801DD14: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0801DD16: strb r0, [r2,#4] */
    ST8(r2 + 4, r0);
    /* 0801DD18: ldr r0, [sp,#4] */
    r0 = LD32(SP + 4);
    /* 0801DD1A: strb r0, [r2,#5] */
    ST8(r2 + 5, r0);
    /* 0801DD1C: ldrb r0, [r2] */
    r0 = LD8(r2);
    /* 0801DD1E: mov r1, #4 */
    r1 = 4;
    /* 0801DD20: orr r0, r1 */
    r0 = r0 | r1;
    /* 0801DD22: strb r0, [r2] */
    ST8(r2, r0);
    /* 0801DD24: mov r0, #0 */
    r0 = 0;
    /* 0801DD26: b loc_801DD30 */
    goto L_0801DD30;
L_0801DD28:;
    /* 0801DD28: add r2, #0x14 */
    r2 = r2 + 0x14;
    /* 0801DD2A: sub r3, #1 */
    {
        u32 a = r3, b = 1;
        r3 = a - b;
        if (a != b) {
            goto L_0801DD08;
        }
    }
    /* 0801DD2C: bne loc_801DD08 */
    /* 0801DD2E: mov r0, #1 */
    r0 = 1;
L_0801DD30:;
    /* 0801DD30: add sp, sp, #8 */
    SP = SP + 8;
    /* 0801DD32: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_801DCFC_typed(u32 a0, u32 a1, u32 a5) {
    R0 = a0;
    R1 = a1;
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_801DCFC);
    LR = return_address;
}

/*
 * sub_801DCFC(r0 = a0, r1 = a1, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next sub_801DCFC(void) {
    sub_801DCFC_typed(R0, R1, R5);
    return DONE;
}

/* ── battle_statusListReleaseSlot_801DD34 ── */
enum { STATUS_SLOT_COUNT = 4, STATUS_SLOT_ACTIVE = 1 };

/* Release the first active slot with the requested ID.
 * On failure, the slot pointer ends just past the table. */
u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out) {
    Rec_byte_203EB50 *slot = byte_203EB50;
    u32 remaining = STATUS_SLOT_COUNT;

    while (remaining != 0) {
        if ((slot->unk_00 & STATUS_SLOT_ACTIVE) && slot->unk_0C == target) {
            slot->unk_00 = 0;
            *slot_out = (uintptr_t)slot;
            *remaining_out = remaining;
            return 0;
        }
        ++slot;
        --remaining;
    }

    *slot_out = (uintptr_t)slot;
    *remaining_out = 0;
    return 1;
}

Next battle_statusListReleaseSlot_801DD34(void) {
    u32 slot, remaining;
    release_matching_slot(R5, &slot, &remaining);
    R1 = 1;
    R2 = slot;
    RETURN_TO_CALLER();
}

/* ── battle_clearFlag8AndCall3005EBA_801DD60 ── */
/*
 * battle_clearFlag8AndCall3005EBA_801DD60: Proposed name: battle_clearFlagAndDrawBgTiles_801DD60. Clears one battle flag bit and then draws
 * a block of background tiles through the shared BG tile routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DD60-0801DD7C THUMB, bn6f asm00_2.s:32609). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801DD60_typed) */
static Next L_battle_clearFlag8AndCall3005EBA_801DD60(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.c = c;                                                                                                     \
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
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801DD60:;
    /* 0801DD60: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0801DD62: mov r0, #1 */
    r0 = 1;
    /* 0801DD64: lsl r0, r0, #3 */
    {
        u32 t = (r0 << 3);
        c = ((r0 >> 29) & 1);
        r0 = t;
    }
    /* 0801DD66: bl flags_clearBits_20352C4_801BEC2 */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5) LR = (u32)0x801DD6A | 1u;
        CALL_LEAF(flags_clearBits_20352C4_801BEC2, 0x801DD6A);
        SYNC_CHECK(0x801DD6A, R3, R4, R5);
        lr = LR;
        RET_ASSERT(0x801DD6A);
    }
    /* 0801DD6A: mov r0, #0x11 */
    r0 = 0x11;
    /* 0801DD6C: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801DD6E: mov r2, #0 */
    r2 = 0;
    /* 0801DD70: mov r3, #0 */
    r3 = 0;
    /* 0801DD72: mov r4, #0xc */
    r4 = 0xC;
    /* 0801DD74: mov r5, #2 */
    r5 = 2;
    /* 0801DD76: bl call_sub_3005EBA */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x801DD7A | 1u;
        CALL_LEAF(call_sub_3005EBA, 0x801DD7A);
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        RET_ASSERT(0x801DD7A);
    }
    /* 0801DD7A: pop {r4,r5,pc} */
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
static u32 sub_801DD60_typed(void) {
    u32 return_address = LR;
    run(L_battle_clearFlag8AndCall3005EBA_801DD60);
    LR = return_address;
    return R0;
}

/*
 * battle_clearFlag8AndCall3005EBA_801DD60() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_clearFlag8AndCall3005EBA_801DD60(void) {
    R0 = sub_801DD60_typed();
    return DONE;
}

/* ── battle_setSceneFlagBit3_801DD7C ── */
/*
 * battle_setSceneFlagBit3_801DD7C: Proposed name: battle_setSceneFlagBit3_801DD7C. Sets flag bit 3 (0x8) in the
 * battle flag word at eStruct2035280+0x44 by calling flagSetBits, as one step of the scene setup routines run
 * by dispatch_801DA48.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DD7C-0801DD88 THUMB, bn6f asm00_2.s:32627). Contract: inputs lr; outputs nz c r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setSceneFlagBit3_801DD7C_typed) */
static Next L_battle_setSceneFlagBit3_801DD7C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, lr = LR, c = cpu.c;
L_0801DD7C:;
    /* 0801DD7C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801DD7E: mov r0, #1 */
    r0 = 1;
    /* 0801DD80: lsl r0, r0, #3 */
    {
        u32 t = (r0 << 3);
        c = ((r0 >> 29) & 1);
        r0 = t;
    }
    /* 0801DD82: bl flagSetBits_eStruct2035280_801BEB8 */
    {
        R0 = r0;
        LR = (u32)0x801DD86 | 1u;
        CALL_LEAF(flagSetBits_eStruct2035280_801BEB8, 0x801DD86);
        lr = LR;
        RET_ASSERT(0x801DD86);
    }
    /* 0801DD86: pop {pc} */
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
static u32 battle_setSceneFlagBit3_801DD7C_typed(void) {
    u32 return_address = LR;
    run(L_battle_setSceneFlagBit3_801DD7C);
    LR = return_address;
    return R0;
}

/*
 * battle_setSceneFlagBit3_801DD7C() -> r0. The other results its contract lists (nz c r1 r2 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setSceneFlagBit3_801DD7C(void) {
    R0 = battle_setSceneFlagBit3_801DD7C_typed();
    return DONE;
}

/* ── sprite_queueGfxBatchAndDispatch ── */
/*
 * sprite_queueGfxBatchAndDispatch: Queues a fixed batch of four graphics transfer requests (two VRAM tiles
 * blocks, one palette/buffer block, one small block), sets request bit 8 in the eStruct2035280 request dword,
 * and dispatches pending transfers.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DD88-0801DDD8 THUMB, bn6f asm00_2.s:32639). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_queueGfxBatchAndDispatch_typed) */
static Next L_sprite_queueGfxBatchAndDispatch(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, lr = LR;
    /* 0801DD88: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801DD8A: ldr r0, off_801DDA0 // =off_801DDA4 */
    r0 = A_off_801DDA4;
    /* 0801DD8C: bl QueueGFXTransfersInList // (u32 *dataRefs) -> void */
    {
        R0 = r0;
        LR = (u32)0x801DD90 | 1u;
        CALL_LEAF(QueueGFXTransfersInList, 0x801DD90);
        lr = LR;
        RET_ASSERT(0x801DD90);
    }
    /* 0801DD90: mov r0, #8 */
    r0 = 8;
    /* 0801DD92: bl eStruct2035280_SetRequestBits_801BECC */
    {
        R0 = r0;
        LR = (u32)0x801DD96 | 1u;
        CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801DD96);
        lr = LR;
        RET_ASSERT(0x801DD96);
    }
    /* 0801DD96: mov r0, #8 */
    r0 = 8;
    /* 0801DD98: bl dispatch_801DA48 */
    {
        R0 = r0;
        LR = (u32)0x801DD9C | 1u;
        CALL_LEAF(dispatch_801DA48, 0x801DD9C);
        lr = LR;
        RET_ASSERT(0x801DD9C);
    }
    /* 0801DD9C: pop {pc} */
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
static void sprite_queueGfxBatchAndDispatch_typed(void) {
    u32 return_address = LR;
    run(L_sprite_queueGfxBatchAndDispatch);
    LR = return_address;
}

/*
 * sprite_queueGfxBatchAndDispatch() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sprite_queueGfxBatchAndDispatch(void) {
    sprite_queueGfxBatchAndDispatch_typed();
    return DONE;
}

/* ── battle_call3005EBAAndClearFlag10_801DDD8 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

/* The rectangle of the battle screen that is filled, and the tile used to fill it. */
enum { AREA_X = 6, AREA_Y = 0, AREA_BACKGROUND = 3, AREA_FILL_TILE = 0, AREA_WIDTH = 18, AREA_HEIGHT = 2 };

typedef struct {
    u32 flag_mask;
    u32 clear_result;
    u32 fill_tile;
} AreaClearResult;

/* Fill the area of the background with the blank tile, then clear bit 4 of the flag word. */
static AreaClearResult fill_area_and_clear_flag(void) {
    fill_background_rect(AREA_X, AREA_Y, AREA_BACKGROUND, AREA_FILL_TILE, AREA_WIDTH, AREA_HEIGHT);
    u32 flag_mask = 1u << 4;
    u32 clear_result = clear_flag_bits(flag_mask);
    return (AreaClearResult){flag_mask, clear_result, AREA_FILL_TILE};
}

/* battle_call3005EBAAndClearFlag10_801DDD8: besides the mask, leaves behind the flag struct's address, the flag clear's result
 * and the fill tile, as the original's calls do. */
Next battle_call3005EBAAndClearFlag10_801DDD8(void) {
    AreaClearResult result = fill_area_and_clear_flag();
    R0 = result.flag_mask;
    R1 = A_eStruct2035280;
    R2 = result.clear_result;
    R3 = result.fill_tile;
    RETURN_TO_CALLER();
}

/* ── setupBattleBackground_801DDF6 ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    BATTLE_BG_GFX_SIZE = 0x20,
    BATTLE_BG_STAMP_X = 6,
    BATTLE_BG_STAMP_Y = 0,
    BATTLE_BG_STAMP_BLOCK = 3,
    BATTLE_BG_STAMP_WIDTH = 18,
    BATTLE_BG_STAMP_HEIGHT = 2,
    BATTLE_BG_ENABLE_FLAG = 1 << 4
};

/* What the battle background setup hands back to its caller. */
typedef struct {
    u32 enable_flag;   /* the flag bit that was set */
    u32 status_addr;   /* structure that holds the flag word */
    u32 status_flags;  /* flag word after the bit was set */
    u32 tile_ids_end;  /* tile id source position after the stamp */
    u32 caller_first;  /* caller's value, handed back unchanged */
    u32 caller_second; /* caller's value, handed back unchanged */
} BattleBackgroundResult;

/* Queue the battle background graphics, stamp the tilemap, and enable the background. */
static BattleBackgroundResult setup_battle_background(u32 caller_first, u32 caller_second) {
    BattleBackgroundResult result;
    CopyTilesResult stamp;

    queue_eight_word_transfer(A_dword_86E1C78, A_iGfxTransferBuffer, BATTLE_BG_GFX_SIZE);
    stamp = copy_background_tile_block(BATTLE_BG_STAMP_X, BATTLE_BG_STAMP_Y, BATTLE_BG_STAMP_BLOCK,
                                       battleBgStampTileIds_801ED6C, BATTLE_BG_STAMP_WIDTH, BATTLE_BG_STAMP_HEIGHT);
    result.status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(BATTLE_BG_ENABLE_FLAG);

    result.enable_flag = BATTLE_BG_ENABLE_FLAG;
    result.status_addr = A_eStruct2035280;
    result.tile_ids_end = stamp.tile_ptr;
    result.caller_first = caller_first;
    result.caller_second = caller_second;
    return result;
}

Next setupBattleBackground_801DDF6(void) {
    BattleBackgroundResult result = setup_battle_background(R4, R5);
    R0 = result.enable_flag;
    R1 = result.status_addr;
    R2 = result.status_flags;
    R3 = result.tile_ids_end;
    R4 = result.caller_first;
    R5 = result.caller_second;
    RETURN_TO_CALLER();
}

/* ── battle_runSetupAndClearFlag_801DE64 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

/* The background rectangle that is filled: 18 by 2 tiles of tile 0, from column 6 of row 0. */
enum {
    FILL_X = 6,
    FILL_Y = 0,
    FILL_BACKGROUND = 3,
    FILL_TILE = 0,
    FILL_WIDTH = 0x12,
    FILL_HEIGHT = 2,
};

/* Battle flag bit cleared once the rectangle has been filled. */
#define SUB_801DE64_CLEARED_FLAG (1u << 0x11)

/* Fill a fixed rectangle of a background, then clear battle flag bit 17.
 * Returns what clearing the flag bit returns. */
static u32 fill_rect_and_clear_flag(void) {
    fill_background_rect(FILL_X, FILL_Y, FILL_BACKGROUND, FILL_TILE, FILL_WIDTH, FILL_HEIGHT);
    return clear_flag_bits(SUB_801DE64_CLEARED_FLAG);
}

Next battle_runSetupAndClearFlag_801DE64(void) {
    u32 saved_first = R4, saved_second = R5;
    R2 = fill_rect_and_clear_flag();
    R0 = SUB_801DE64_CLEARED_FLAG;
    R1 = A_eStruct2035280;
    R3 = FILL_TILE;
    R4 = saved_first;
    R5 = saved_second;
    RETURN_TO_CALLER();
}

/* ── battle_loadBgTileset_801DE82 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    PAGE_ZERO_STEP_BACK = 2,    /* extra step back applied to page 0 */
    TILE_ID_BLOCK_BYTES = 0x20, /* size of one page's entry in the tile id block table */

    STAMP_START_COLUMN = 6, /* rectangle of the stamp tiles inside the background block */
    STAMP_START_ROW = 0,
    STAMP_TILE_BLOCK = 3,
    STAMP_WIDTH = 0x12,
    STAMP_HEIGHT = 2,

    TILESET_LOADED_FLAG = 1 << 0x11 /* status bit: the battle background tileset is loaded */
};

typedef struct {
    u32 flag_bits;    /* status bit that was set */
    u32 status_flags; /* status flag word after setting it */
    u32 tile_ids_end; /* tile id source pointer after the stamp copy */
} TilesetLoadResult;

/* Load the battle background tileset graphics and mark it as loaded.
 * The tileset page (counted from 1) is selected by the scene's byte at 0x18. */
static TilesetLoadResult load_background_tileset(Rec_load_background_tileset_scene *scene) {
    u32 page = scene->unk_18;

    /* Page 0 is invalid: stepping back makes the table offset below wrap negative. */
    if (page == 0) {
        page -= PAGE_ZERO_STEP_BACK;
    }

    /* Queue the page's tile id block into the graphics transfer buffer. */
    u32 src = (page - 1) * TILE_ID_BLOCK_BYTES + A_battleOrderBgTileIdBlocks;
    queue_eight_word_transfer(src, A_iGfxTransferBuffer, TILE_ID_BLOCK_BYTES);

    /* Stamp the tile rectangle into the background tile block. */
    CopyTilesResult copy = copy_background_tile_block(STAMP_START_COLUMN, STAMP_START_ROW, STAMP_TILE_BLOCK,
                                                      battleBgStampTileIdsAlt_801EDB4, STAMP_WIDTH, STAMP_HEIGHT);

    TilesetLoadResult result;
    result.flag_bits = TILESET_LOADED_FLAG;
    result.status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(result.flag_bits);
    result.tile_ids_end = copy.tile_ptr;
    return result;
}

/* battle_loadBgTileset_801DE82(r5 = scene struct pointer) -> preserves r4, r5;
 * leaves the flag bit, status struct address, flag word and tile id pointer in r0-r3 */
Next battle_loadBgTileset_801DE82(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    TilesetLoadResult result = load_background_tileset(G(Rec_load_background_tileset_scene, R5));
    R0 = result.flag_bits;
    R1 = A_eStruct2035280;
    R2 = result.status_flags;
    R3 = result.tile_ids_end;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── custGauge_Init_801DED0 ── */
/* Customization gauge constants. */
#define CUST_GAUGE_VRAM_ADDR     0x0600C440 /* VRAM address of the gauge tiles */
#define CUST_GAUGE_TILES_BYTES   0x380      /* size of the gauge tile data in bytes */
#define CUST_GAUGE_REQUEST_BITS  0x10       /* request bit that marks the gauge for update */
#define CUST_GAUGE_DISPATCH_MASK 0x10       /* setup-routine mask for the gauge scene */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_cust_gauge(void);
/* generated wrapper: ClearCustGauge calls its typed function clear_cust_gauge directly (C values, no guest registers) */
static inline void call_ClearCustGauge_custGauge_Init_801DED0(void) {
    clear_cust_gauge();
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_custGauge_Init_801DED0(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline void call_eStruct2035280_SetRequestBits_801BECC_custGauge_Init_801DED0(u32 request_bits) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(request_bits);
}

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_custGauge_Init_801DED0(u32 mask) {
    run_selected_routines(mask);
}

/* Reload the customization gauge: clear its state, upload its tiles to VRAM,
 * then request the gauge update and dispatch it. */
void custGauge_Init(void) {
    call_ClearCustGauge_custGauge_Init_801DED0();

    /* Copy the gauge tiles into VRAM. */
    call_QueueEightWordAlignedGFXTransfer_custGauge_Init_801DED0(A_custGaugeGfxTiles, CUST_GAUGE_VRAM_ADDR,
                                                                 CUST_GAUGE_TILES_BYTES);

    call_eStruct2035280_SetRequestBits_801BECC_custGauge_Init_801DED0(CUST_GAUGE_REQUEST_BITS);
    call_dispatch_801DA48_custGauge_Init_801DED0(CUST_GAUGE_DISPATCH_MASK);
}

/* custGauge_Init_801DED0: no register results. The callees leave r4-r12 as the
 * original does, so this adapter only needs to run the typed function and return. */
Next custGauge_Init_801DED0(void) {
    custGauge_Init();
    RETURN_TO_CALLER();
}

/* ── battle_customGaugeResetGfxAndRequest ── */
void clear_cust_gauge(void);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);

enum {
    LINK_GAUGE_VRAM = 0x0600C440,
    LINK_GAUGE_TILES_BYTES = 0x380,
    LINK_GAUGE_PART = 0x20 /* the gauge of a link battle */
};

/* Empty the gauge, load its tiles and show it, in a link battle. */
void reset_custom_gauge_for_link(void) {
    clear_cust_gauge();
    queue_eight_word_transfer(A_custGaugeGfxTiles, LINK_GAUGE_VRAM, LINK_GAUGE_TILES_BYTES);
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(LINK_GAUGE_PART);
    run_selected_routines(LINK_GAUGE_PART);
}

/* battle_customGaugeResetGfxAndRequest() */
Next battle_customGaugeResetGfxAndRequest(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reset_custom_gauge_for_link();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_customGaugeResetForNewTurn ── */
void clear_cust_gauge(void);

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

void run_selected_routines(u32 mask);

enum { GAUGE_REDRAW_REQUEST = 1 << 17 };

/* The two per-turn gauge bytes of eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x18];
    u8 unk_18;
    u8 unk_19;
} CustomGaugeTurnState;

/* Start-of-turn reset of the custom gauge: empty it, queue the transfers that
 * redraw its GUI, raise the gauge request bit and run the setup routine it
 * selects, then clear the two per-turn gauge bytes. */
void reset_custom_gauge_for_new_turn(void) {
    CustomGaugeTurnState *gauge = (CustomGaugeTurnState *)&eStruct2035280;

    clear_cust_gauge();

    /* Data list that redraws the gauge display. */
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(gaugeRedrawTransfers_801DF60);

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(GAUGE_REDRAW_REQUEST);
    run_selected_routines(GAUGE_REDRAW_REQUEST);

    gauge->unk_18 = 0;
    gauge->unk_19 = 0;
}

Next battle_customGaugeResetForNewTurn(void) {
    reset_custom_gauge_for_new_turn();
    RETURN_TO_CALLER();
}

/* ── battle_loadCustGaugeGfx ── */
/*
 * battle_loadCustGaugeGfx: Resets the in-battle custom gauge and loads its tile graphics and 16-color palette,
 * then flags the palette for upload.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801DF32-0801DF8C THUMB, bn6f asm00_2.s:32898). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_loadCustGaugeGfx_typed) */
static Next L_battle_loadCustGaugeGfx(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR, c = cpu.c;
    /* 0801DF32: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801DF34: bl ClearCustGauge */
    {
        LR = (u32)0x801DF38 | 1u;
        CALL_LEAF(ClearCustGauge, 0x801DF38);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801DF38);
    }
    /* 0801DF38: ldr r0, off_801DF5C // =off_801DF60 */
    r0 = A_off_801DF60;
    /* 0801DF3A: bl QueueGFXTransfersInList // (u32 *dataRefs) -> void */
    {
        R0 = r0;
        LR = (u32)0x801DF3E | 1u;
        CALL_LEAF(QueueGFXTransfersInList, 0x801DF3E);
        lr = LR;
        RET_ASSERT(0x801DF3E);
    }
    /* 0801DF3E: ldr r0, off_801DF80 // =dword_86E1C78 */
    r0 = A_dword_86E1C78;
    /* 0801DF40: ldr r1, off_801DF84 // =byte_3001B00 */
    r1 = A_byte_3001B00;
    /* 0801DF42: ldr r2, dword_801DF88 // =0x20 */
    r2 = 0x20;
    /* 0801DF44: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x801DF48 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801DF48);
        lr = LR;
        RET_ASSERT(0x801DF48);
    }
    /* 0801DF48: mov r0, #1 */
    r0 = 1;
    /* 0801DF4A: lsl r0, r0, #0x11 */
    {
        u32 t = (r0 << 17);
        c = ((r0 >> 15) & 1);
        r0 = t;
    }
    /* 0801DF4C: bl eStruct2035280_SetRequestBits_801BECC */
    {
        R0 = r0;
        LR = (u32)0x801DF50 | 1u;
        CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801DF50);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801DF50);
    }
    /* 0801DF50: mov r0, #1 */
    r0 = 1;
    /* 0801DF52: lsl r0, r0, #0x11 */
    r0 = (r0 << 17);
    /* 0801DF54: bl dispatch_801DA48 */
    {
        R0 = r0;
        LR = (u32)0x801DF58 | 1u;
        CALL_LEAF(dispatch_801DA48, 0x801DF58);
        lr = LR;
        RET_ASSERT(0x801DF58);
    }
    /* 0801DF58: pop {pc} */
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
static void battle_loadCustGaugeGfx_typed(void) {
    u32 return_address = LR;
    run(L_battle_loadCustGaugeGfx);
    LR = return_address;
}

/*
 * battle_loadCustGaugeGfx() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_loadCustGaugeGfx(void) {
    battle_loadCustGaugeGfx_typed();
    return DONE;
}

/* ── battle_setEnemyCountFromNaviStats_801DF8C ── */
/* eStruct2035280 layout as this function uses it: the header struct has only padding here. */
typedef struct {
    u8 pad_00[0x22];
    u16 EnemyCount;
} EnemyCountRecord;

/* Store the enemy count for the battle. */
void battle_setEnemyCount(u16 enemyCount) {
    ((EnemyCountRecord *)&eStruct2035280)->EnemyCount = enemyCount;
}

/* battle_setEnemyCountFromNaviStats_801DF8C(r0 = enemy count) -> nothing */
Next battle_setEnemyCountFromNaviStats_801DF8C(void) {
    battle_setEnemyCount((u16)R0);
    RETURN_TO_CALLER();
}

/* ── ClearCustGauge ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_clear_flags(u32 flags_to_clear);
/* generated wrapper: battle_clearFlags calls its typed function battle_clear_flags directly (C values, no guest registers) */
static inline void call_battle_clearFlags(u32 flags_to_clear) {
    battle_clear_flags(flags_to_clear);
}

/* layout as this function uses it: eStruct2035280 has only padding here in the header */
typedef struct {
    u8 pad_00[0x20];
    u16 CustGaugeProgress;
} CustGaugeRecord;

enum {
    CUST_GAUGE_BATTLE_FLAGS = 0x12 /* battle flag bits tied to the custom gauge */
};

/* ClearCustGauge: reset the in-battle custom gauge's progress,
 * then clear its battle flags. */
void clear_cust_gauge(void) {
    ((CustGaugeRecord *)&eStruct2035280)->CustGaugeProgress = 0;
    call_battle_clearFlags(CUST_GAUGE_BATTLE_FLAGS);
}

/* Entry point. Takes no arguments and returns nothing; the original leaves
 * no outputs or flags for callers. */
Next ClearCustGauge(void) {
    clear_cust_gauge();
    RETURN_TO_CALLER();
}

/* ── SetCustGauge ── */
/* The custom gauge is capped at CUST_GAUGE_CAPACITY. */
enum { CUST_GAUGE_CAPACITY = 0x4000 };

/* The part of eStruct2035280 that holds the custom gauge, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x20];
    u16 CustGauge;
} CustGaugeRecord_SetCustGauge;

/* Cap the requested custom gauge value (signed compare) and store it as a halfword. */
SetCustGaugeResult set_cust_gauge(u32 requested) {
    SetCustGaugeResult result;

    if ((s32)requested > CUST_GAUGE_CAPACITY) {
        result.gauge = CUST_GAUGE_CAPACITY;
        /* capping leaves C and V clear, as comparing the cap with one above it does */
        result.comparedValue = CUST_GAUGE_CAPACITY;
        result.comparedLimit = CUST_GAUGE_CAPACITY + 1;
    } else {
        result.gauge = requested;
        result.comparedValue = requested;
        result.comparedLimit = CUST_GAUGE_CAPACITY;
    }
    ((CustGaugeRecord_SetCustGauge *)&eStruct2035280)->CustGauge = result.gauge;
    return result;
}

/* r1 is left as the original leaves it (restored from the stack). */
Next SetCustGauge(void) {
    SetCustGaugeResult result = set_cust_gauge(R0);
    SET_FLAGS_CMP(result.comparedValue, result.comparedLimit);
    RETURN_TO_CALLER();
}

/* ── AddCustGauge ── */
/* The Custom Gauge lives in eStruct2035280 */
enum { CUST_GAUGE_FULL = 0x4000 };

/* eStruct2035280, layout as this function uses it */
typedef struct {
    u8 pad_00[0x20];
    u16 CustGauge;
} CustGaugeRecord_AddCustGauge;

/* Add amount to the Custom Gauge, capping it at full. There is no lower clamp:
 * the limit check is signed, and only the low halfword of the sum is stored.
 * Returns the address of the gauge's struct, which callers receive. */
u32 add_cust_gauge(u32 amount) {
    CustGaugeRecord_AddCustGauge *record = (CustGaugeRecord_AddCustGauge *)&eStruct2035280;
    s32 gauge = amount + record->CustGauge;

    if (gauge > CUST_GAUGE_FULL) {
        gauge = CUST_GAUGE_FULL;
    }

    record->CustGauge = gauge;
    return A_eStruct2035280;
}

/* AddCustGauge(r0 = amount) -> r2 = eStruct2035280 */
Next AddCustGauge(void) {
    R2 = add_cust_gauge(R0);
    RETURN_TO_CALLER();
}

/* ── SubtractCustGauge ── */
/*
 * SubtractCustGauge: Subtracts r0 from the custom gauge (eStruct2035280+0x20), clamping at zero.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801DFD0-0801DFE4
 * THUMB, bn6f asm00_2.s:33006). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is SubtractCustGauge_typed) */
static Next L_SubtractCustGauge(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0801DFD0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801DFD2: ldr r2, off_801E0D8 // =eStruct2035280 */
    r2 = A_eStruct2035280;
    /* 0801DFD4: ldrh r1, [r2,#0x20] // (word_20352A0 - 0x2035280) */
    r1 = LD16(r2 + 0x20);
    /* 0801DFD6: sub r1, r1, r0 */
    {
        u32 a = r1, b = r0;
        r1 = a - b;
        if ((s32)a >= (s32)b) {
            goto L_0801DFDC;
        }
    }
    /* 0801DFD8: bge loc_801DFDC */
    /* 0801DFDA: mov r1, #0 */
    r1 = 0;
L_0801DFDC:;
    /* 0801DFDC: strh r1, [r2,#0x20] // (word_20352A0 - 0x2035280) */
    ST16(r2 + 0x20, r1);
    /* 0801DFDE: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void SubtractCustGauge_typed(u32 amount) {
    R0 = amount;
    u32 return_address = LR;
    run(L_SubtractCustGauge);
    LR = return_address;
}

/*
 * SubtractCustGauge(r0 = amount) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next SubtractCustGauge(void) {
    SubtractCustGauge_typed(R0);
    return DONE;
}

/* ── GetCustGauge ── */
/* The battle HUD struct eStruct2035280, layout as this function uses it: the
 * header struct has only padding where the custom gauge is. */
typedef struct {
    u8 pad_00[0x20];
    u16 CustGauge;
} CustGaugeRecord_GetCustGauge;

/* The custom gauge (0 to 0x4000), kept in the battle HUD struct. */
u16 getCustGauge(void) {
    return ((CustGaugeRecord_GetCustGauge *)&eStruct2035280)->CustGauge;
}

/* getCustGauge() -> r0 */
Next GetCustGauge(void) {
    R0 = getCustGauge();
    RETURN_TO_CALLER();
}

/* ── chatbox_openMessageWindow_801DFEA ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

/* The message window's cell rectangle and the flag bit that is cleared with it. */
enum {
    MESSAGE_RECT_COLUMN = 0,
    MESSAGE_RECT_ROW = 18,
    MESSAGE_RECT_WIDTH_CELLS = 17,
    MESSAGE_RECT_HEIGHT_CELLS = 2,
    MESSAGE_RECT_BACKGROUND = 3,
    MESSAGE_RECT_TILE = 0,
    /* Bit 6 of the flag word. */
    MESSAGE_WINDOW_FLAG = 1u << 6,
};

/* Fill the message window's rectangle with tile 0, then clear its bit in the flag word.
 * Returns what clearing the flag bit returns. */
static u32 open_message_window(void) {
    fill_background_rect(MESSAGE_RECT_COLUMN, MESSAGE_RECT_ROW, MESSAGE_RECT_BACKGROUND, MESSAGE_RECT_TILE,
                         MESSAGE_RECT_WIDTH_CELLS, MESSAGE_RECT_HEIGHT_CELLS);
    return clear_flag_bits(MESSAGE_WINDOW_FLAG);
}

/* 0801DFEA: besides the flag result, the original leaves the cleared mask, the flag
 * struct's address and the tile number behind, and keeps r4/r5. */
Next chatbox_openMessageWindow_801DFEA(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    R2 = open_message_window();
    R0 = MESSAGE_WINDOW_FLAG;
    R1 = A_eStruct2035280;
    R3 = MESSAGE_RECT_TILE;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_setUnkFlags44_0x40_801E006 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    BATTLE_FLAG_UNK_40 = 1 << 6, /* bit in the battle flag word, meaning not known */
};

/* Set bit 6 in the battle flag word and return the updated word. */
static u32 battle_set_unk_flag_0x40(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(BATTLE_FLAG_UNK_40);
}

/* battle_setUnkFlags44_0x40_801E006: inputs lr; outputs r0 r1 r2 lr; clobbers nz c */
Next battle_setUnkFlags44_0x40_801E006(void) {
    R2 = battle_set_unk_flag_0x40();
    R0 = BATTLE_FLAG_UNK_40;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── eStruct2035280_requestBit40AndDispatch ── */
/*
 * eStruct2035280_requestBit40AndDispatch: Sets request bit 0x40 in the eStruct2035280 request dword and
 * immediately dispatches pending requests.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801E012-0801E022 THUMB, bn6f asm00_2.s:33066). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is eStruct2035280_requestBit40AndDispatch_typed) */
static Next L_eStruct2035280_requestBit40AndDispatch(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r4 = R4, r6 = R6, r7 = R7, lr = LR;
    /* 0801E012: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801E014: mov r0, #0x40 */
    r0 = 0x40;
    /* 0801E016: bl eStruct2035280_SetRequestBits_801BECC */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801E01A | 1u;
        CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801E01A);
        SYNC_CHECK(0x801E01A, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x801E01A);
    }
    /* 0801E01A: mov r0, #0x40 */
    r0 = 0x40;
    /* 0801E01C: bl dispatch_801DA48 */
    {
        R0 = r0;
        SYNC_SNAP(R6, R7) LR = (u32)0x801E020 | 1u;
        CALL_LEAF(dispatch_801DA48, 0x801E020);
        SYNC_CHECK(0x801E020, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801E020);
    }
    /* 0801E020: pop {r4,r6,r7,pc} */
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
static u32 eStruct2035280_requestBit40AndDispatch_typed(void) {
    u32 return_address = LR;
    run(L_eStruct2035280_requestBit40AndDispatch);
    LR = return_address;
    return R0;
}

/*
 * eStruct2035280_requestBit40AndDispatch() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next eStruct2035280_requestBit40AndDispatch(void) {
    R0 = eStruct2035280_requestBit40AndDispatch_typed();
    return DONE;
}

/* ── battle_spawnObjectFromRecord_801E022 ── */
/* battle_spawnObjectFromRecord_801E022: 0801E022-0801E03E THUMB, bn6f asm00_2.s:32435
 * Fills a small background rectangle with tile 0 at the position held in bytes 1 and 2
 * of the record, then clears flag bit 0x80 in the flag word of eStruct2035280. */

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

enum { RECT_BACKGROUND = 3, RECT_TILE = 0, RECT_WIDTH = 6, RECT_HEIGHT = 2, RECT_PRESENT_FLAG = 0x80 };

/* What this function leaves behind for its callers. */
typedef struct {
    u32 cleared_mask;
    u32 flags_struct_address;
    u32 flags_result;
    u32 fill_tile;
} SpawnObjectResult;

static SpawnObjectResult spawn_object_from_record(const Rec_spawn_object_from_record_record *record) {
    /* Rectangle position taken from the record. */
    u32 x = record->unk_01;
    u32 y = record->unk_02;

    fill_background_rect(x, y, RECT_BACKGROUND, RECT_TILE, RECT_WIDTH, RECT_HEIGHT);

    u32 flags_result = clear_flag_bits(RECT_PRESENT_FLAG);

    SpawnObjectResult result = {RECT_PRESENT_FLAG, A_eStruct2035280, flags_result, RECT_TILE};
    return result;
}

/* Thin adapter: the record pointer comes in r5. */
Next battle_spawnObjectFromRecord_801E022(void) {
    SpawnObjectResult result = spawn_object_from_record(G(Rec_spawn_object_from_record_record, R5));
    R0 = result.cleared_mask;
    R1 = result.flags_struct_address;
    R2 = result.flags_result;
    R3 = result.fill_tile;
    RETURN_TO_CALLER();
}

/* ── background_applyFixedTilePatch_801E03E ── */
/* background_applyFixedTilePatch_801E03E: 0801E03E-0801E060 THUMB, bn6f asm00_2.s:32455
 * Copies the fixed 6x2 tile patch from hudFixedTileBlock_801EDFC into background tile block 3,
 * at the position stored in eStruct2035280, then flags the background update. */

enum {
    PATCH_TILE_BLOCK_background_applyFixedTilePatch_801E03E = 3,
    PATCH_WIDTH_TILES = 6,
    PATCH_HEIGHT_TILES = 2,
    PATCH_UPDATE_FLAG = 1 << 7
};

/* Start of eStruct2035280, layout as this function uses it: where the tile patch goes. */
typedef struct {
    u8 unk_00;
    u8 PatchColumn;
    u8 PatchRow;
} TilePatchPosition;

typedef struct {
    u32 flag_bits;       /* bits that were set in the flag word */
    u32 status_flags;    /* flag word after setting them */
    u32 tile_source_end; /* tile id source pointer after the copy */
    u32 kept_first;      /* caller's values, handed back unchanged */
    u32 kept_second;
} TilePatchResult_background_applyFixedTilePatch_801E03E;

CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

static TilePatchResult_background_applyFixedTilePatch_801E03E apply_fixed_tile_patch(u32 kept_first, u32 kept_second) {
    const TilePatchPosition *position = (const TilePatchPosition *)&eStruct2035280;
    u32 column = position->PatchColumn;
    u32 row = position->PatchRow;

    CopyTilesResult copy =
        copy_background_tile_block(column, row, PATCH_TILE_BLOCK_background_applyFixedTilePatch_801E03E,
                                   hudFixedTileBlock_801EDFC, PATCH_WIDTH_TILES, PATCH_HEIGHT_TILES);

    u32 status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(PATCH_UPDATE_FLAG);

    TilePatchResult_background_applyFixedTilePatch_801E03E result = {PATCH_UPDATE_FLAG, status_flags, copy.tile_ptr,
                                                                     kept_first, kept_second};
    return result;
}

Next background_applyFixedTilePatch_801E03E(void) {
    TilePatchResult_background_applyFixedTilePatch_801E03E patch = apply_fixed_tile_patch(R4, R5);
    R0 = patch.flag_bits;
    R1 = A_eStruct2035280;
    R2 = patch.status_flags;
    R3 = patch.tile_source_end;
    R4 = patch.kept_first;
    R5 = patch.kept_second;
    RETURN_TO_CALLER();
}

/* ── battle_hudRedrawClearFlag_801E060 ── */
/* battle_hudRedrawClearFlag_801E060 (0x0801E060)
 * Fills a small HUD rectangle on a background with tile 0, then clears
 * battle flag bit 23. */

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

enum {
    HUD_RECT_X = 0x18,
    HUD_RECT_Y = 0,
    HUD_RECT_BACKGROUND = 3,
    HUD_RECT_TILE = 0,
    HUD_RECT_WIDTH = 6,
    HUD_RECT_HEIGHT = 2,
    HUD_REDRAW_FLAG = 1 << 23 /* battle flag bit 23 */
};

/* Fill the HUD rectangle and clear the flag; returns what clear_flag_bits returns. */
static u32 redraw_hud_and_clear_flag(void) {
    fill_background_rect(HUD_RECT_X, HUD_RECT_Y, HUD_RECT_BACKGROUND, HUD_RECT_TILE, HUD_RECT_WIDTH, HUD_RECT_HEIGHT);
    return clear_flag_bits(HUD_REDRAW_FLAG);
}

Next battle_hudRedrawClearFlag_801E060(void) {
    R2 = redraw_hud_and_clear_flag();
    R0 = HUD_REDRAW_FLAG;
    R1 = A_eStruct2035280;
    R3 = HUD_RECT_TILE;
    RETURN_TO_CALLER();
}

/* ── e_copyHudTiles ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

#define HUD_FLAG_TILES_DRAWN 0x800000u /* bit 23 of the eStruct2035280 flags */

/* Top-left corner of the HUD block in background block 3, and its size in tiles. */
#define HUD_TILE_COLUMN 24
#define HUD_TILE_ROW    0
#define HUD_BG_BLOCK    3
#define HUD_TILE_WIDTH  6
#define HUD_TILE_HEIGHT 2

/* What drawing the HUD block leaves for the caller. */
typedef struct {
    u32 flag_bits;    /* the HUD flag that was set */
    u32 flags_struct; /* address of the structure holding the HUD flags */
    u32 flags;        /* HUD flag word after setting the bit */
    u32 tile_ids_end; /* tile id source pointer after the copy */
} HudTilesResult;

/* Draw the fixed 6x2 HUD tile block at column 24, row 0 of background block 3,
 * then mark it in the HUD flags. */
static HudTilesResult copy_hud_tiles(void) {
    CopyTilesResult copy = copy_background_tile_block(HUD_TILE_COLUMN, HUD_TILE_ROW, HUD_BG_BLOCK,
                                                      hudFixedTileBlock_801EDFC, HUD_TILE_WIDTH, HUD_TILE_HEIGHT);
    u32 flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(HUD_FLAG_TILES_DRAWN);
    return (HudTilesResult){HUD_FLAG_TILES_DRAWN, A_eStruct2035280, flags, copy.tile_ptr};
}

Next e_copyHudTiles(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    HudTilesResult hud = copy_hud_tiles();
    R0 = hud.flag_bits;
    R1 = hud.flags_struct;
    R2 = hud.flags;
    R3 = hud.tile_ids_end;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_eStruct2035280_postEvent_801E0A0 ── */
/* eStruct2035280 where the header struct has only padding; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 EventKind;
    u8 EventArg;
    u8 pad_03[0x21];
    u16 unk_24;
    u8 pad_26[0x22];
    Rec_post_battle_event_linked *Linked;
} BattleEventRecord;

enum {
    BATTLE_EVENT_REQUEST_BIT = 0x80 /* request bit and setup routine mask for a posted event */
};

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_battle_eStruct2035280_postEvent_801E0A0(u32 mask) {
    run_selected_routines(mask);
}

/* Stores the two event parameters into the battle event struct, copies
 * a halfword from the linked block into the struct, then posts the event's
 * request bit and runs its setup routine. */
void post_battle_event(u32 event_kind, u32 event_arg) {
    BattleEventRecord *event = (BattleEventRecord *)&eStruct2035280;

    /* Copy the linked block's halfword into the struct's own field. */
    event->unk_24 = event->Linked->unk_24;

    event->EventKind = event_kind;
    event->EventArg = event_arg;

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(BATTLE_EVENT_REQUEST_BIT);
    call_dispatch_801DA48_battle_eStruct2035280_postEvent_801E0A0(BATTLE_EVENT_REQUEST_BIT);
}

/* battle_eStruct2035280_postEvent_801E0A0(r0 = event kind, r1 = event arg) */
Next battle_eStruct2035280_postEvent_801E0A0(void) {
    post_battle_event(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_syncHudShownHp ── */
/* Battle HUD state at eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x24];
    u16 ShownHP; /* HP value the HUD displays */
    u8 pad_26[0x22];
    BattleObject *TrackedObject; /* battle object whose HP is shown */
} BattleHudHpRecord;

/* Snap the HUD's displayed HP to the tracked battle object's current HP. */
void sync_hud_shown_hp(void) {
    BattleHudHpRecord *hud = (BattleHudHpRecord *)&eStruct2035280;

    hud->ShownHP = hud->TrackedObject->HP;
}

Next battle_syncHudShownHp(void) {
    sync_hud_shown_hp();
    RETURN_TO_CALLER();
}

/* ── setStruct2035280Field26_801E0C8 ── */
/* eStruct2035280 layout as this function uses it: a halfword in a gap of the header struct. */
typedef struct {
    u8 pad_00[0x26];
    u16 unk_26;
} Struct2035280Field26;

/* Store a halfword into eStruct2035280 at +0x26 (word_20352A6). */
void set_struct2035280_field26(u16 value) {
    ((Struct2035280Field26 *)&eStruct2035280)->unk_26 = value;
}

/* setStruct2035280Field26_801E0C8(r0 = value) -> nothing (r5 preserved) */
Next setStruct2035280Field26_801E0C8(void) {
    set_struct2035280_field26((u16)R0);
    RETURN_TO_CALLER();
}

/* ── battle_setByte203529C_801E0D0 ── */
/* eStruct2035280, layout as this function uses it (padding in the shared header). */
typedef struct {
    u8 pad_00[0x1C];
    u8 unk_1C;
} Struct2035280Byte1C;

/* Set the battle byte at unk_1C of eStruct2035280. */
void set_struct2035280_byte_1c(u8 value) {
    ((Struct2035280Byte1C *)&eStruct2035280)->unk_1C = value;
}

Next battle_setByte203529C_801E0D0(void) {
    set_struct2035280_byte_1c((u8)R0);
    RETURN_TO_CALLER();
}

/* ── event_markStepDoneAndPlayFinishEffects_801E0DC ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

/* The two tile rectangles filled when the step finishes, and the done marker. */
enum {
    FINISH_RECT_LEFT_X = 6,
    FINISH_RECT_RIGHT_X = 0x1A,
    FINISH_RECT_Y = 2,
    FINISH_RECT_BACKGROUND = 3,
    FINISH_RECT_TILE = 0,
    FINISH_RECT_WIDTH = 4,
    FINISH_RECT_HEIGHT = 2,
    STEP_DONE_MARK = 0xFF,
    CLEAR_FLAG_EVENT_BIT = 10,
};

/* Bytes in the padding at the start of Struct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x8];
    u8 State;
    u8 pad_09[1];
    u8 Phase;
} FinishStepRecord;

typedef struct {
    u32 clear_mask;   /* event flag bits that were cleared */
    u32 flags_result; /* what the flag-clearing call returned */
    u32 fill_tile;    /* tile used by the last rectangle fill */
} FinishStepResult;

/* Fills one finish rectangle on the background, starting at the given column. */
static void fill_finish_rect(u32 x) {
    fill_background_rect(x, FINISH_RECT_Y, FINISH_RECT_BACKGROUND, FINISH_RECT_TILE, FINISH_RECT_WIDTH,
                         FINISH_RECT_HEIGHT);
}

/* Marks the step as done (state and phase set to the done mark), fills the
 * two finish rectangles, then clears the event flag bit. */
static FinishStepResult mark_step_done_and_play_finish_effects(Struct2035280 *event) {
    FinishStepRecord *step = (FinishStepRecord *)event;
    FinishStepResult result;

    step->State = STEP_DONE_MARK;
    step->Phase = STEP_DONE_MARK;
    fill_finish_rect(FINISH_RECT_LEFT_X);
    fill_finish_rect(FINISH_RECT_RIGHT_X);

    result.clear_mask = 1u << CLEAR_FLAG_EVENT_BIT;
    result.flags_result = clear_flag_bits(result.clear_mask);
    result.fill_tile = FINISH_RECT_TILE;
    return result;
}

/* Entry point. */
Next event_markStepDoneAndPlayFinishEffects_801E0DC(void) {
    FinishStepResult res = mark_step_done_and_play_finish_effects(G(Struct2035280, R5));
    R0 = res.clear_mask;
    R1 = A_eStruct2035280;
    R2 = res.flags_result;
    R3 = res.fill_tile;
    RETURN_TO_CALLER();
}

/* ── battle_loadModeGfx_801E10E ── */
/* Battle mode ID whose GFX is not queued, the transfer size, and the flag bit used below. */
enum {
    BATTLE_MODE_NO_GFX_QUEUE = 6,   /* battle mode ID 6: its GFX is not queued */
    MODE_GFX_TRANSFER_BYTES = 0x20, /* size of the GFX transfer: 32 bytes */
    GFX_PREPARED_FLAG = 0x400       /* flag bit 10: GFX prepared */
};

u32 get_battle_mode(void);
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

typedef struct {
    u32 flag_word;                                            /* flag word after the GFX-prepared bit is set */
    GfxQueueResult_QueueEightWordAlignedGFXTransfer transfer; /* what the GFX queue call left behind */
} LoadModeGfxResult;

/* Queue the 32-byte GFX transfer unless the battle is in the no-GFX mode, then set
 * the GFX-prepared flag bit. If nothing is queued, the incoming leftover value of
 * the queue call passes through unchanged. */
static LoadModeGfxResult load_mode_gfx(u32 queue_leftover) {
    LoadModeGfxResult result = {0, {queue_leftover, 0, 0}};

    if (get_battle_mode() != BATTLE_MODE_NO_GFX_QUEUE) {
        result.transfer = queue_eight_word_transfer(A_dword_86E1C78, A_iGfxTransferBuffer, MODE_GFX_TRANSFER_BYTES);
    }
    result.flag_word = set_status_bits_flagSetBits_eStruct2035280_801BEB8(GFX_PREPARED_FLAG);
    return result;
}

/* battle_loadModeGfx_801E10E (0x0801E10E): besides the queued transfer and the flag bit,
 * leaves the bit, the flag struct's address, the updated flag word and the queue's leftover. */
Next battle_loadModeGfx_801E10E(void) {
    LoadModeGfxResult result = load_mode_gfx(R3);
    R0 = GFX_PREPARED_FLAG;
    R1 = A_eStruct2035280;
    R2 = result.flag_word;
    R3 = result.transfer.count_address_or_queue_word;
    RETURN_TO_CALLER();
}

/* ── engineFlags_clearBit9Request_801E138 ── */
/* Clear bit 9 (0x200) of the engine flag word at 0x20352C4, then return to the caller.
 *
 * Caveat: flags_clearBits_20352C4_801BEC2 has no typed C interface, so the guest call
 * below stays in one register-form helper. The generated wrapper is removed, and the
 * helper returns the callee's r0, r1 and r2 so the adapter can write them. The meanings
 * of r1 and r2 are not in the symbols database, so FlagWord and Status are provisional. */

#define CLEAR_FLAG_BIT_MASK 0x200

typedef struct {
    u32 ReturnValue; /* r0 after the callee */
    u32 FlagWord;    /* r1 after the callee: flag word state (provisional name) */
    u32 Status;      /* r2 after the callee (provisional name) */
} ClearFlagBitsResult;

u32 clear_flag_bits(u32 clear_mask);
/* generated wrapper: flags_clearBits_20352C4_801BEC2 calls its typed function clear_flag_bits directly (C values, no guest registers) */
static inline ClearFlagBitsResult call_clear_engine_flag_bits(u32 mask) {
    u32 result = clear_flag_bits(mask);
    return (ClearFlagBitsResult){mask, A_eStruct2035280, result};
}

/* Clears the bit-9 engine flag and returns the callee's results. */
static ClearFlagBitsResult clear_bit9_flag(void) {
    return call_clear_engine_flag_bits(CLEAR_FLAG_BIT_MASK);
}

/* engineFlags_clearBit9Request_801E138 (engineFlags_clearBit9Request_801E138): clears bit 9 of the flags word, then returns. */
Next engineFlags_clearBit9Request_801E138(void) {
    ClearFlagBitsResult cleared = clear_bit9_flag();
    R0 = cleared.ReturnValue;
    R1 = cleared.FlagWord;
    R2 = cleared.Status;
    RETURN_TO_CALLER();
}

/* ── battle_setFlagBits200_801E144 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

/* Bit 9 of the flag word in the battle-state flag structure. */
enum { BATTLE_FLAG_BITS_200 = 1 << 9 };

/* Turn on flag bit group 0x200 in the battle-state flag set.
 * Returns the updated flag word. */
static u32 set_battle_flag_bits_200(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(BATTLE_FLAG_BITS_200);
}

Next battle_setFlagBits200_801E144(void) {
    R2 = set_battle_flag_bits_200();
    R1 = A_eStruct2035280;
    R0 = BATTLE_FLAG_BITS_200;
    RETURN_TO_CALLER();
}

/* ── battle_playBeastOutSequence_801E15C ── */
/* battle_playBeastOutSequence_801E15C: 0801E15C-0801E1A4 THUMB.
 * Takes no arguments; returns to LR. */

FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
void run_selected_routines(u32 mask);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_battle_playBeastOutSequence_801E15C(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

u32 queue_gfx_list_returning_last(u32 *list, u32 entry_value);

enum {
    BEAST_OUT_UPDATE_FLAG = 1u << 16,  /* flag cleared, then requested from the screen update handlers */
    BEAST_OUT_SCENE_ROUTINE = 1u << 9, /* battle scene setup routine to run */
    SOUND_BEAST_OUT = 0x9F,            /* sound effect played as a beast comes out */
    SOUND_PARAM_NONE = 0
};

/* Starts the beast-out sequence: clears the update flag and runs its handler, queues
 * the GFX transfers, runs the scene setup routine, then plays the beast-out sound.
 * Returns the result of the last queueing. */
static u32 beast_out_sequence(u32 entry_value) {
    flags_clear_bits_eStruct2035280(BEAST_OUT_UPDATE_FLAG);
    call_dispatch_801DACC_battle_playBeastOutSequence_801E15C(BEAST_OUT_UPDATE_FLAG);
    u32 last_queue_value = queue_gfx_list_returning_last(beastOutTransfers_801E188, entry_value);
    run_selected_routines(BEAST_OUT_SCENE_ROUTINE);

    /* The original passes on whatever the scene setup left over as the sound
     * parameter; it is not a value of this sequence, so none is given here. */
    play_sound_effect(SOUND_BEAST_OUT, SOUND_PARAM_NONE);
    return last_queue_value;
}

u32 play_beast_out_sequence(void) {
    return beast_out_sequence(0);
}

/* battle_playBeastOutSequence_801E15C adapter: takes no arguments; returns to LR. */
Next battle_playBeastOutSequence_801E15C(void) {
    R3 = beast_out_sequence(R3);
    RETURN_TO_CALLER();
}

/* ── battle_redrawCommandMenuWindow_801E1A4 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);
BattleOverResult check_battle_over(void);
void run_selected_routines(u32 mask);

enum {
    MENU_STATE_NARROW = 2,   /* menu state that selects the narrow window */
    NARROW_COLUMN_SHIFT = 6, /* columns trimmed from the window in that state */

    COMMAND_WINDOW_X = 7, /* left column of the full-width area */
    COMMAND_WINDOW_Y = 2,
    COMMAND_WINDOW_BACKGROUND = 3,
    COMMAND_WINDOW_WIDTH = 0x11, /* width of the full-width area */
    COMMAND_WINDOW_HEIGHT = 2,

    COMMAND_WINDOW_CLEARED_FLAG = 0x100,  /* battle flag turned off by the redraw */
    COMMAND_WINDOW_SETUP_ROUTINES = 0x400 /* battle scene setup routines to run afterwards */
};

/* Redraw the area of the battle command menu window. In the narrow menu state
 * the area is 6 tiles narrower and starts 3 tiles further right.
 * The four out-parameters receive what the function leaves behind: the battle-over
 * check's results and the value from clearing the flag. They are stored before the
 * setup routines run, so that anything those routines leave there stays. */
static void redraw_command_menu_window(const Rec_redraw_command_menu_window_menu *menu, u32 *battle_running,
                                       u32 *last_tested_byte, u32 *flag_clear_value, u32 *battle_state_address) {
    u32 trim = (menu->unk_0C == MENU_STATE_NARROW) ? NARROW_COLUMN_SHIFT : 0;

    fill_background_rect(COMMAND_WINDOW_X + (trim >> 1), COMMAND_WINDOW_Y, COMMAND_WINDOW_BACKGROUND, 0,
                         COMMAND_WINDOW_WIDTH - trim, COMMAND_WINDOW_HEIGHT);
    u32 cleared = clear_flag_bits(COMMAND_WINDOW_CLEARED_FLAG);
    BattleOverResult check = check_battle_over();

    *battle_running = check.result;
    *last_tested_byte = check.lastByte;
    *flag_clear_value = cleared;
    *battle_state_address = (uintptr_t)check.battleState;

    /* Only the full-width window needs the extra update, and only mid-battle */
    if (check.result != 1 && trim == 0) {
        *battle_running = COMMAND_WINDOW_SETUP_ROUTINES;
        run_selected_routines(COMMAND_WINDOW_SETUP_ROUTINES);
    }
}

/* battle_redrawCommandMenuWindow_801E1A4(r5 = menu struct); r4 and r5 are preserved */
Next battle_redrawCommandMenuWindow_801E1A4(void) {
    u32 saved_r4 = R4;
    u32 menu = R5;
    redraw_command_menu_window(G(Rec_redraw_command_menu_window_menu, menu), &R0, &R1, &R2, &R3);
    R4 = saved_r4;
    R5 = menu;
    RETURN_TO_CALLER();
}

/* ── drawWindowBackdrop_801E1E4 ── */
/* drawWindowBackdrop_801E1E4: redraw the two-row backdrop strip of an on-screen window object.
 * The layout byte of the object selects a narrow or a full-width strip; only the full-width one
 * first requests a battle screen update. Afterwards a status flag marks the backdrop as drawn. */

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    BACKDROP_LAYOUT_NARROW = 2,
    BACKDROP_FULL_UPDATE_REQUEST = 1 << 10, /* update handler bit requested by the full-width layout */
    BACKDROP_DRAWN_FLAG = 1 << 8,
    BACKDROP_LEFT_COLUMN = 7,
    BACKDROP_TOP_ROW = 2,
    BACKDROP_TILE_BLOCK = 3,       /* which 32x32 background tile block */
    BACKDROP_FULL_WIDTH = 17,      /* in tiles */
    BACKDROP_NARROW_TILES_CUT = 9, /* tiles the narrow strip drops from the full one */
    BACKDROP_HEIGHT = 2            /* in tiles */
};

typedef struct {
    u32 drawn_flag;   /* the flag bit that was set */
    u32 status_flags; /* the flag word after setting it */
    u32 tile_ids_end; /* tile id source pointer after the copy */
} WindowBackdropResult;

/* Draw the backdrop strip for the window object. The narrow strip is centred within the
 * full-width one and uses its own tile table. */
static WindowBackdropResult draw_window_backdrop(const Rec_draw_window_backdrop_self *window) {
    u16 *tile_ids;
    u32 tiles_cut = BACKDROP_NARROW_TILES_CUT;

    if (window->unk_0C != BACKDROP_LAYOUT_NARROW) {
        tiles_cut = 0;
        /* the layout compare cannot overflow on a byte, so overflow is clear here */
        run_update_handlers_dispatch_801DACC(BACKDROP_FULL_UPDATE_REQUEST, false);
        tile_ids = windowBackdropFullTileIds_801EE14;
    } else {
        tile_ids = windowBackdropNarrowTileIds_801EE58;
    }

    /* half of the cut tiles come off the left side */
    CopyTilesResult copy =
        copy_background_tile_block(BACKDROP_LEFT_COLUMN + (tiles_cut >> 1), BACKDROP_TOP_ROW, BACKDROP_TILE_BLOCK,
                                   tile_ids, BACKDROP_FULL_WIDTH - tiles_cut, BACKDROP_HEIGHT);

    WindowBackdropResult result;
    result.drawn_flag = BACKDROP_DRAWN_FLAG;
    result.status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(BACKDROP_DRAWN_FLAG);
    result.tile_ids_end = copy.tile_ptr;
    return result;
}

/* drawWindowBackdrop_801E1E4(r5 = window object) -> r0-r3 as the last callees leave them;
 * r4-r7 are returned unchanged. */
Next drawWindowBackdrop_801E1E4(void) {
    u32 saved_r4 = R4;
    WindowBackdropResult result = draw_window_backdrop(G(Rec_draw_window_backdrop_self, R5));
    R0 = result.drawn_flag;
    R1 = A_eStruct2035280;
    R2 = result.status_flags;
    R3 = result.tile_ids_end;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── eStruct2035280_DrawMessageMode_801E228 ── */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC(u32 flags) {
    run_update_handlers_dispatch_801DACC(flags, false);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48(u32 bits) {
    run_selected_routines(bits);
}

enum {
    MESSAGE_ENTRY_REPLACED = 2,      /* message the caller may ask for ... */
    MESSAGE_ENTRY_SUBSTITUTE = 0x13, /* ... drawn as this entry instead */
    MESSAGE_WINDOW_REQUEST = 1 << 8, /* update/setup bit of the message window */
    MESSAGE_DISPLAY_FRAMES = 60,
    MESSAGE_TEXT_VRAM = 0x6009560, /* tile memory that receives the text */
    MESSAGE_TEXT_WIDTH = 17,
    MESSAGE_TEXT_LINES = 1,
    MESSAGE_PALETTE_OFFSET = 0
};

/* layout of eStruct2035280 as this function uses it */
typedef struct {
    u8 pad_00[0xB];
    u8 MessageTimer;
    u8 unk_0C;
    u8 pad_0D[0x33];
    u32 RequestBits;
} MessageWindowState;

/* Draw one entry of the battle message script into the message window.
 * The preserved values are only kept by the adapter; they are not used here. */
u32 sub_801E228_logic(u32 mode, u32 preserved_a) {
    MessageWindowState *window = (MessageWindowState *)&eStruct2035280;

    if (mode == MESSAGE_ENTRY_REPLACED) {
        mode = MESSAGE_ENTRY_SUBSTITUTE;
    }

    /* a message window is already requested: run its update handler first */
    if (window->RequestBits & MESSAGE_WINDOW_REQUEST) {
        call_dispatch_801DACC(MESSAGE_WINDOW_REQUEST);
    }

    window->MessageTimer = MESSAGE_DISPLAY_FRAMES;
    window->unk_0C = 0;

    /* the text script is a ROM label with no typed declaration, so its address is converted here */
    render_text_entry(TextScript86F0374, mode, A_byte_203C4E0, MESSAGE_TEXT_VRAM, MESSAGE_TEXT_WIDTH,
                      MESSAGE_TEXT_LINES, A_dword_86B7AE0, MESSAGE_PALETTE_OFFSET);

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(MESSAGE_WINDOW_REQUEST);
    call_dispatch_801DA48(MESSAGE_WINDOW_REQUEST);

    return 0;
}

Next eStruct2035280_DrawMessageMode_801E228(void) {
    u32 r4_save = R4, r5_save = R5, r6_save = R6, r7_save = R7;
    sub_801E228_logic(R0, r4_save);
    R4 = r4_save;
    R5 = r5_save;
    R6 = r6_save;
    R7 = r7_save;
    RETURN_TO_CALLER();
}

/* ── window_updatePanelTimerAndText_801E270 ── */
/* layout as this function uses it: the window panel bytes and request word of eStruct2035280 */
typedef struct {
    u8 pad_00[0x0B];
    u8 PanelTimer;
    u8 PanelVisible;
    u8 pad_0D[0x33];
    u32 RequestBits;
} WindowPanelRecord;

enum {
    PANEL_REQUEST = 1 << 8, /* request/handler bit of the window panel */
    PANEL_TIMER_FRAMES = 0x3C,
    PANEL_TEXT_ENTRY = 0xE,      /* entry of TextScript86F0374 shown in the panel */
    PANEL_TEXT_VRAM = 0x6009560, /* tile destination of the panel text */
    PANEL_TEXT_WIDTH = 0x11,
    PANEL_TEXT_LINES = 1,
    PANEL_TEXT_PALETTE_OFFSET = 0
};

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);

/* Window panel update: handle a pending panel request, restart the panel timer,
 * draw the panel text into VRAM and run the panel's setup routine.
 * Returns 0 if a request is pending but the panel was already dismissed,
 * else the panel request mask. */
u32 handle_window_panel(void) {
    WindowPanelRecord *panel = (WindowPanelRecord *)&eStruct2035280;

    if (panel->RequestBits & PANEL_REQUEST) {
        if (panel->PanelVisible == 0) {
            return 0;
        }
        run_update_handlers_dispatch_801DACC(PANEL_REQUEST, false);
    }

    panel->PanelTimer = PANEL_TIMER_FRAMES;
    panel->PanelVisible = 1;

    render_text_entry(TextScript86F0374, PANEL_TEXT_ENTRY, A_byte_203C4E0, PANEL_TEXT_VRAM, PANEL_TEXT_WIDTH,
                      PANEL_TEXT_LINES, A_dword_86B7AE0, PANEL_TEXT_PALETTE_OFFSET);

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(PANEL_REQUEST);
    run_selected_routines(PANEL_REQUEST);

    return PANEL_REQUEST;
}

/* window_updatePanelTimerAndText_801E270() – window panel update, called from the main loop.
 * Preserves r4-r7 (the original push/pop). */
Next window_updatePanelTimerAndText_801E270(void) {
    u32 sv4 = R4, sv5 = R5, sv6 = R6, sv7 = R7;
    u32 result = handle_window_panel();
    R0 = result;
    R4 = sv4;
    R5 = sv5;
    R6 = sv6;
    R7 = sv7;
    RETURN_TO_CALLER();
}

/* ── battle_showTextWithValue_801E2BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_sub_801E2BA(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_sub_801E2BA(u32 mask) {
    run_selected_routines(mask);
}

enum {
    REQUEST_TIMED_MESSAGE = 1 << 8,
    TIMED_MESSAGE_FRAMES = 60,
    MESSAGE_TYPE_VALUE = 2, /* a type 0 message cannot be interrupted */
    TEXT_ENTRY_NONZERO_VALUE = 0xF,
    TEXT_ENTRY_ZERO_VALUE = 0x10,
    MESSAGE_TILES_VRAM = 0x06009560,
    MESSAGE_WIDTH = 10
};

/* The message fields of eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xB];
    u8 MessageTimer;
    u8 MessageType;
    u8 pad_0D[0x33];
    u32 RequestFlags;
} BattleMessageState;

/* Show a timed battle message about a value, unless a type 0 message is already requested. */
void show_timed_message(u16 *text_archive, u32 value) {
    BattleMessageState *state = (BattleMessageState *)&eStruct2035280;

    if (state->RequestFlags & REQUEST_TIMED_MESSAGE) {
        if (state->MessageType == 0) {
            return;
        }
        call_dispatch_801DACC_sub_801E2BA(REQUEST_TIMED_MESSAGE);
    }

    state->MessageTimer = TIMED_MESSAGE_FRAMES;
    state->MessageType = MESSAGE_TYPE_VALUE;

    S200A220 *messageData = eToolkit.Unk200a220_Ptr;
    messageData->Unk_08 = value;

    u32 entry = value != 0 ? TEXT_ENTRY_NONZERO_VALUE : TEXT_ENTRY_ZERO_VALUE;
    render_text_entry(text_archive, entry, A_byte_203C4E0, MESSAGE_TILES_VRAM, MESSAGE_WIDTH, 1, A_dword_86B7AE0, 0);

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(REQUEST_TIMED_MESSAGE);
    call_dispatch_801DA48_sub_801E2BA(REQUEST_TIMED_MESSAGE);
}

Next battle_showTextWithValue_801E2BA(void) {
    u32 value = R0, saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    show_timed_message(G(u16, A_TextScript86F0374), value);
    R0 = value;
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_bgTileCallThenClearFlag800_801E35A ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);

enum {
    HUD_RECT_X_sub_801E35A = 11,
    HUD_RECT_Y_sub_801E35A = 0,
    HUD_RECT_BACKGROUND_sub_801E35A = 3,
    HUD_RECT_BLANK_TILE = 0,
    HUD_RECT_WIDTH_sub_801E35A = 8,
    HUD_RECT_HEIGHT_sub_801E35A = 2,
    HUD_RECT_SHOWN_FLAG = 1 << 11
};

/* Blank the 8x2 tile rectangle at column 11, row 0 of background 3, then clear
 * its flag in the eStruct2035280 flags word. */
static FlagsClearResult erase_hud_rect(void) {
    fill_background_rect(HUD_RECT_X_sub_801E35A, HUD_RECT_Y_sub_801E35A, HUD_RECT_BACKGROUND_sub_801E35A,
                         HUD_RECT_BLANK_TILE, HUD_RECT_WIDTH_sub_801E35A, HUD_RECT_HEIGHT_sub_801E35A);
    return flags_clear_bits_eStruct2035280(HUD_RECT_SHOWN_FLAG);
}

Next battle_bgTileCallThenClearFlag800_801E35A(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    FlagsClearResult cleared = erase_hud_rect();
    R0 = HUD_RECT_SHOWN_FLAG;
    R1 = cleared.struct_addr;
    R2 = cleared.new_flags;
    R3 = HUD_RECT_BLANK_TILE;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_drawBgTilesSetDrawnFlag ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    PATCH_COLUMN = 11,
    PATCH_ROW = 0,
    PATCH_TILE_BLOCK = 3,
    PATCH_WIDTH = 8,
    PATCH_HEIGHT = 2,
    PATCH_DRAWN_BIT = 11
};

typedef struct {
    u32 drawn_flag;   /* bit that marks the patch as drawn */
    u32 status_word;  /* flag word after the bit was set */
    u32 tile_ids_end; /* tile source pointer after the copy */
    u32 held_first;   /* caller's first value, handed back unchanged */
    u32 held_second;  /* caller's second value, handed back unchanged */
} DrawPatchResult;

/* Draw the 8x2 overworld tilemap patch and mark it as drawn. */
static DrawPatchResult draw_bg_tiles_and_set_drawn_flag(u32 held_first, u32 held_second) {
    DrawPatchResult result;
    CopyTilesResult copy = copy_background_tile_block(PATCH_COLUMN, PATCH_ROW, PATCH_TILE_BLOCK,
                                                      owBgTilemapPatchA_801EE78, PATCH_WIDTH, PATCH_HEIGHT);

    result.drawn_flag = 1u << PATCH_DRAWN_BIT;
    result.status_word = set_status_bits_flagSetBits_eStruct2035280_801BEB8(result.drawn_flag);
    result.tile_ids_end = copy.tile_ptr;
    result.held_first = held_first;
    result.held_second = held_second;
    return result;
}

Next ow_drawBgTilesSetDrawnFlag(void) {
    DrawPatchResult result = draw_bg_tiles_and_set_drawn_flag(R4, R5);
    R0 = result.drawn_flag;
    R1 = A_eStruct2035280;
    R2 = result.status_word;
    R3 = result.tile_ids_end;
    R4 = result.held_first;
    R5 = result.held_second;
    RETURN_TO_CALLER();
}

/* ── req_sendTextScriptGfx800 ── */
void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_req_sendTextScriptGfx800(u32 mask) {
    run_selected_routines(mask);
}

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);

enum {
    FIRST_TEXT_ENTRY = 3,        /* entry of the script that text index 0 selects */
    TEXT_VRAM_DEST = 0x06009560, /* VRAM tiles that receive the rendered text */
    TEXT_WIDTH = 8,
    TEXT_LINES = 1,
    TEXT_PALETTE_OFFSET = 0,
    TEXT_GFX_REQUEST_BIT = 0x800,
};

/* Render the selected text into VRAM, then request and run its graphics update. */
void send_text_script_gfx(u16 *textBase, u32 textIndex) {
    render_text_entry(textBase, textIndex + FIRST_TEXT_ENTRY, A_byte_203C4E0, TEXT_VRAM_DEST, TEXT_WIDTH, TEXT_LINES,
                      A_dword_86B7AE0, TEXT_PALETTE_OFFSET);
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(TEXT_GFX_REQUEST_BIT);
    call_dispatch_801DA48_req_sendTextScriptGfx800(TEXT_GFX_REQUEST_BIT);
}

Next req_sendTextScriptGfx800(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    send_text_script_gfx(G(u16, A_TextScript86F0374), R0);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_bgTileCallThenClearFlag100000_801E3C4 ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

enum {
    REGION_X = 11,
    REGION_Y = 16,
    REGION_BACKGROUND = 3,
    REGION_TILE = 0,
    REGION_WIDTH = 8,
    REGION_HEIGHT = 2,
    REGION_SHOWN_FLAG = 0x100000, /* bit cleared along with the region */
};

/* The values the region clear leaves for its caller. */
typedef struct {
    u32 cleared_mask;
    u32 flag_result;
    u32 fill_tile;
} ClearRegionResult;

/* Fill the small battle background rectangle with tile 0 and clear its flag bit. */
static ClearRegionResult clear_battle_display_region(void) {
    fill_background_rect(REGION_X, REGION_Y, REGION_BACKGROUND, REGION_TILE, REGION_WIDTH, REGION_HEIGHT);
    u32 flag_result = clear_flag_bits(REGION_SHOWN_FLAG);
    return (ClearRegionResult){REGION_SHOWN_FLAG, flag_result, REGION_TILE};
}

Next battle_bgTileCallThenClearFlag100000_801E3C4(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    ClearRegionResult result = clear_battle_display_region();
    R0 = result.cleared_mask;
    R1 = A_eStruct2035280;
    R2 = result.flag_result;
    R3 = result.fill_tile;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ow_drawBackgroundTilePatch ── */
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    PATCH_COLUMN_ow_drawBackgroundTilePatch = 11,
    PATCH_ROW_ow_drawBackgroundTilePatch = 16,
    PATCH_TILE_BLOCK_ow_drawBackgroundTilePatch = 3,
    PATCH_WIDTH_ow_drawBackgroundTilePatch = 8,
    PATCH_HEIGHT_ow_drawBackgroundTilePatch = 2,
    PATCH_STATUS_BIT = 0x100000 /* set in the status word once the patch is drawn */
};

typedef struct {
    u32 status_bit;   /* bit that was set in the status word */
    u32 status_flags; /* status word after setting the bit */
    u32 tile_ptr;     /* tile id source pointer after the copy */
} TilePatchResult_ow_drawBackgroundTilePatch;

/* Draw the 8x2 overworld tile patch and mark the background for refresh. */
static TilePatchResult_ow_drawBackgroundTilePatch draw_background_tile_patch(void) {
    CopyTilesResult copy =
        copy_background_tile_block(PATCH_COLUMN_ow_drawBackgroundTilePatch, PATCH_ROW_ow_drawBackgroundTilePatch,
                                   PATCH_TILE_BLOCK_ow_drawBackgroundTilePatch, owBgTilemapPatchB_801EF10,
                                   PATCH_WIDTH_ow_drawBackgroundTilePatch, PATCH_HEIGHT_ow_drawBackgroundTilePatch);
    u32 status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(PATCH_STATUS_BIT);
    return (TilePatchResult_ow_drawBackgroundTilePatch){PATCH_STATUS_BIT, status_flags, copy.tile_ptr};
}

Next ow_drawBackgroundTilePatch(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    TilePatchResult_ow_drawBackgroundTilePatch patch = draw_background_tile_patch();
    R0 = patch.status_bit;
    R1 = A_eStruct2035280;
    R2 = patch.status_flags;
    R3 = patch.tile_ptr;
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_hudDrawTextScript ── */
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);

/* layout as this function uses it: a halfword of eStruct2035280 that the header leaves as padding */
typedef struct {
    u8 pad_00[0x32];
    u16 unk_32;
} HudTextRecord;

enum {
    HUD_TEXT_UNK_32_START = 0x32,   /* stored in the record before the text is drawn */
    HUD_TEXT_SCRIPT_ENTRY = 0x12,   /* entry of TextScript86F0374 shown on the battle HUD */
    HUD_TEXT_VRAM_DEST = 0x60098E0, /* HUD text tile area in VRAM */
    HUD_TEXT_WIDTH = 10,
    HUD_TEXT_LINES = 1,
    HUD_TEXT_PALETTE_OFFSET = 0,
    HUD_TEXT_REQUEST_BIT = 1 << 20 /* HUD redraw request */
};

/* Draw the fixed battle HUD text, then request and run the HUD redraw.
 * Returns the request word as it is after the redraw bit is set. */
u32 draw_hud_text_script(u16 *text_script) {
    SetRequestBitsResult request;

    ((HudTextRecord *)&eStruct2035280)->unk_32 = HUD_TEXT_UNK_32_START;

    render_text_entry(text_script, HUD_TEXT_SCRIPT_ENTRY, A_byte_203C4E0, HUD_TEXT_VRAM_DEST, HUD_TEXT_WIDTH,
                      HUD_TEXT_LINES, A_dword_86B7AE0, HUD_TEXT_PALETTE_OFFSET);

    request = set_request_bits_eStruct2035280_SetRequestBits_801BECC(HUD_TEXT_REQUEST_BIT);
    run_selected_routines(HUD_TEXT_REQUEST_BIT);
    return request.bits;
}

Next battle_hudDrawTextScript(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R2 = draw_hud_text_script(G(u16, A_TextScript86F0374));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_call3005EBAAndClearFlag1000_801E44C ── */
u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

/* The background rectangle that is filled, and the flag that is cleared afterwards. */
enum {
    BLOCK_X = 0x13,
    BLOCK_Y = 4,
    BLOCK_BACKGROUND = 3,
    BLOCK_TILE = 0,
    BLOCK_WIDTH = 0xB,
    BLOCK_HEIGHT = 2,
    /* Bit cleared in the flag word handled by clear_flag_bits. */
    SUB_801E44C_FLAG = 1 << 12
};

/* Fill the fixed background rectangle, then clear the flag.
 * Returns what clear_flag_bits returns. */
static u32 refresh_block_and_clear_flag(void) {
    fill_background_rect(BLOCK_X, BLOCK_Y, BLOCK_BACKGROUND, BLOCK_TILE, BLOCK_WIDTH, BLOCK_HEIGHT);
    return clear_flag_bits(SUB_801E44C_FLAG);
}

/* battle_call3005EBAAndClearFlag1000_801E44C() */
Next battle_call3005EBAAndClearFlag1000_801E44C(void) {
    /* The caller's r4 and r5 must survive the calls. */
    u32 saved_r4 = R4, saved_r5 = R5;
    R2 = refresh_block_and_clear_flag();
    R0 = SUB_801E44C_FLAG;
    R1 = A_eStruct2035280;
    R3 = BLOCK_TILE;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_setFlag1000_801E468 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

/* flagSetBits_eStruct2035280_801BEB8 takes a bit mask; this is bit 12. */
#define STRUCT2035280_FLAG_BIT12 (1u << 12)

/* Set flag bit 12 in eStruct2035280 and return the updated flag word. */
static u32 set_struct2035280_flag_bit12(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(STRUCT2035280_FLAG_BIT12);
}

/* battle_setFlag1000_801E468() -> r0 = the mask, r1 = eStruct2035280, r2 = the updated flag word */
Next battle_setFlag1000_801E468(void) {
    R2 = set_struct2035280_flag_bit12();
    R0 = STRUCT2035280_FLAG_BIT12;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_setHudVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_QueueGFXTransfersInList_battle_setHudVariant(u32 list) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(G(u32, list));
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline void call_eStruct2035280_SetRequestBits_801BECC_battle_setHudVariant(u32 request_bits) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(request_bits);
}

void run_selected_routines(u32 mask);
/* generated wrapper: dispatch_801DA48 calls its typed function run_selected_routines directly (C values, no guest registers) */
static inline void call_dispatch_801DA48_battle_setHudVariant(u32 mask) {
    run_selected_routines(mask);
}

/* battle_setHudVariant (0801E474): select a HUD variant.
 * Stores the variant index, queues that variant's GFX transfer list,
 * marks the HUD dirty, then requests and dispatches the update. */

#define HUD_STATE_DIRTY  0x3F      /* HUD state byte: redraw needed */
#define HUD_REQUEST_BITS (1 << 12) /* scene setup routine to request and run */

/* Start of eStruct2035280, layout as this function uses it. */
typedef struct {
    u8 State;
    u8 pad_01[0x0A];
    u8 HudVariant;
} HudStateHeader;

void set_hud_variant(u32 variant) {
    HudStateHeader *hud = (HudStateHeader *)&eStruct2035280;
    u32 gfx_list;

    hud->HudVariant = variant;

    /* Each variant indexes a 4-byte pointer in the table of GFX transfer lists. */
    gfx_list = off_801E4A0[variant];
    call_QueueGFXTransfersInList_battle_setHudVariant(gfx_list);

    hud->State = HUD_STATE_DIRTY;

    call_eStruct2035280_SetRequestBits_801BECC_battle_setHudVariant(HUD_REQUEST_BITS);
    call_dispatch_801DA48_battle_setHudVariant(HUD_REQUEST_BITS);
}

/* battle_setHudVariant(r0 = variant) */
Next battle_setHudVariant(void) {
    set_hud_variant(R0);
    RETURN_TO_CALLER();
}

/* ── sub_801E4B0 ── */
/* Erases the right-aligned labels listed in the owner's four halfword slots
 * (0xFF ends the list, values above 8 count as 8): each label's rectangle is
 * blanked on two backgrounds, then the flag that marks the labels as shown is
 * cleared. */

u32 fill_background_rect(u32 x, u32 y, u32 background, u32 tile, u32 width, u32 height);
u32 clear_flag_bits(u32 clear_mask);

enum {
    LABEL_SLOTS_OFFSET = 0x28, /* position of the slot list in the owner */
    LABEL_SLOT_COUNT = 4,
    LABEL_SLOT_END = 0xFF, /* first unused slot */
    LABEL_MAX_VALUE = 8,
    LABEL_RIGHT_COLUMN = 0x1D,    /* every label ends at this tile column */
    LABEL_HEIGHT_sub_801E4B0 = 2, /* tiles; labels are stacked from row 0 */
    LABEL_FIRST_BACKGROUND = 0,
    LABEL_SECOND_BACKGROUND = 3,
    BLANK_TILE = 0,
    SLOT_LABELS_SHOWN_FLAG = 1 << 13
};

/* layout as this function uses it */
typedef struct {
    u8 pad_00[LABEL_SLOTS_OFFSET];
    u16 LabelValues[LABEL_SLOT_COUNT];
} CustomSlotLabels;

typedef struct {
    u32 cleared_mask;
    u32 flag_result;
    u32 last_tile;
} EraseLabelsResult;

/* last_tile is returned unchanged when no label is listed. */
static EraseLabelsResult erase_slot_labels(const Struct2035280 *owner, u32 last_tile) {
    const CustomSlotLabels *labels = (const CustomSlotLabels *)owner;

    for (u32 slot = 0; slot < LABEL_SLOT_COUNT; slot++) {
        u32 value = labels->LabelValues[slot];
        if (value == LABEL_SLOT_END) {
            break;
        }
        if (value > LABEL_MAX_VALUE) {
            value = LABEL_MAX_VALUE;
        }

        u32 column = LABEL_RIGHT_COLUMN - value;
        u32 row = slot * LABEL_HEIGHT_sub_801E4B0;
        u32 width = value + 1;

        last_tile = BLANK_TILE;
        fill_background_rect(column, row, LABEL_FIRST_BACKGROUND, last_tile, width, LABEL_HEIGHT_sub_801E4B0);
        fill_background_rect(column, row, LABEL_SECOND_BACKGROUND, last_tile, width, LABEL_HEIGHT_sub_801E4B0);
    }

    EraseLabelsResult result;
    result.cleared_mask = SLOT_LABELS_SHOWN_FLAG;
    result.flag_result = clear_flag_bits(result.cleared_mask);
    result.last_tile = last_tile;
    return result;
}

/* sub_801E4B0(r5 = owner of the label slots) -> r0 = cleared mask, r1 = flag struct,
 * r2 = flag helper's result, r3 = tile of the last fill (else unchanged) */
Next sub_801E4B0(void) {
    EraseLabelsResult result = erase_slot_labels(G(Struct2035280, R5), R3);
    R0 = result.cleared_mask;
    R1 = A_eStruct2035280;
    R2 = result.flag_result;
    R3 = result.last_tile;
    RETURN_TO_CALLER();
}

/* ── submenuDrawHpGauges ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);
CopyTilesResult copy_background_tile_block(u32 start_col, u32 start_row, u32 block_index, u16 *tile_ids_addr, u32 width,
                                           u32 height);

enum {
    HP_GAUGE_SLOTS = 4,
    HP_GAUGE_LIST_END = 0xFF,
    HP_GAUGE_MAX_LENGTH = 8,
    HP_GAUGE_RIGHT_COLUMN = 0x1D,  /* tile column where every gauge ends */
    HP_GAUGE_TILE_BLOCK = 3,       /* background tile block drawn into */
    HP_GAUGE_HEIGHT = 2,           /* tile rows per gauge, also the spacing between gauges */
    HP_GAUGE_DRAWN_FLAG = 1 << 13, /* submenu status bit set after drawing */
    HP_GAUGE_STACK_BYTES = 0x3C,   /* stack space down to the gauge tile buffer */

    HP_GAUGE_CAP_TOP = 0xD1D6,
    HP_GAUGE_CAP_BOTTOM = 0xD1D7,
    HP_GAUGE_BODY_TOP = 0xD1D8,
    HP_GAUGE_BODY_BOTTOM = 0xD1D9
};

/* The submenu's gauge length list; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x28];
    Rec_draw_hp_gauges_entry HpGauges[HP_GAUGE_SLOTS];
} HpGaugeSubmenu;

typedef struct {
    u32 flag_bits;          /* status bit that was set */
    u32 status_struct_addr; /* struct holding the status flags */
    u32 status_flags;       /* status flags after setting the bit */
    u32 tile_source_end;    /* source pointer after the last tile copy */
} HpGaugeDrawResult;

/* Build a two-row gauge tilemap. Lengths up to 8 get an end cap followed by
 * `length` body tiles per row; longer ones are 9 body tiles with no cap. */
static void build_hp_gauge_tiles(u16 *tiles, u32 length) {
    u16 *top = tiles;
    u16 *bottom;
    u32 body_count;

    if (length > HP_GAUGE_MAX_LENGTH) {
        body_count = HP_GAUGE_MAX_LENGTH + 1;
        bottom = tiles + body_count;
    } else {
        body_count = length;
        bottom = tiles + length + 1;
        *top++ = HP_GAUGE_CAP_TOP;
        *bottom++ = HP_GAUGE_CAP_BOTTOM;
    }

    for (u32 i = 0; i < body_count; i++) {
        top[i] = HP_GAUGE_BODY_TOP;
        bottom[i] = HP_GAUGE_BODY_BOTTOM;
    }
}

/* Draw the submenu's HP gauges, right-aligned, one every two tile rows.
 * `tiles` is the scratch tilemap each gauge is built in. If no gauge is drawn,
 * the tile source pointer is returned as it was passed in. */
static HpGaugeDrawResult draw_hp_gauges(Struct2035280 *submenu, u16 *tiles, u32 tile_source_end) {
    HpGaugeSubmenu *gauge_list = (HpGaugeSubmenu *)submenu;

    for (u32 slot = 0; slot < HP_GAUGE_SLOTS; slot++) {
        Rec_draw_hp_gauges_entry *entry = &gauge_list->HpGauges[slot];
        u32 length = entry->unk_00;

        if (length == HP_GAUGE_LIST_END) {
            break;
        }
        if (length == 0) {
            continue;
        }

        build_hp_gauge_tiles(tiles, length);

        /* the on-screen width is taken from the low byte of the entry */
        u32 shown = entry->unk_00_u8;
        if (shown > HP_GAUGE_MAX_LENGTH) {
            shown = HP_GAUGE_MAX_LENGTH;
        }

        CopyTilesResult copy = copy_background_tile_block(HP_GAUGE_RIGHT_COLUMN - shown, slot * HP_GAUGE_HEIGHT,
                                                          HP_GAUGE_TILE_BLOCK, tiles, shown + 1, HP_GAUGE_HEIGHT);
        tile_source_end = copy.tile_ptr;
    }

    u32 status_flags = set_status_bits_flagSetBits_eStruct2035280_801BEB8(HP_GAUGE_DRAWN_FLAG);

    return (HpGaugeDrawResult){HP_GAUGE_DRAWN_FLAG, A_eStruct2035280, status_flags, tile_source_end};
}

/* submenuDrawHpGauges(r5 = submenu struct) */
Next submenuDrawHpGauges(void) {
    SP -= HP_GAUGE_STACK_BYTES;
    HpGaugeDrawResult result = draw_hp_gauges(G(Struct2035280, R5), G(u16, SP), R3);
    SP += HP_GAUGE_STACK_BYTES;
    R0 = result.flag_bits;
    R1 = result.status_struct_addr;
    R2 = result.status_flags;
    R3 = result.tile_source_end;
    RETURN_TO_CALLER();
}

/* ── RetrieveAndRenderEnemyVirusNamesInBattle_801E574 ── */
u32 load_virus_name_ids(u16 *name_id_arr);
ChipNameSelection select_chip_name_table(u32 selector);
RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);
void run_selected_routines(u32 mask);

enum {
    ENEMY_NAME_SLOTS = 4,
    ENEMY_NAME_NONE = 0xFF,
    ENEMY_NAME_TILES = 0x600BB40, /* video memory of the first name */
    ENEMY_NAME_BYTES = 0x240,     /* one name in the work buffer and in video memory */
    ENEMY_NAME_TILE_WIDTH = 9,
    ENEMY_NAME_LINES = 1,
    ENEMY_NAMES_ROUTINE = 0x2000 /* bit of the interface routine that shows the names */
};

/* Draw the names of the enemies in this battle and show them. Each slot of enemy_name_ids then holds the length of its
 * name instead of the id. */
static void retrieve_and_render_enemy_virus_names(void) {
    u16 *slots = enemy_name_ids;
    for (u32 slot = 0; slot < ENEMY_NAME_SLOTS; slot++) {
        slots[slot] = ENEMY_NAME_NONE;
    }
    u32 name_count = load_virus_name_ids(slots);
    u32 offset = 0;
    u32 slot = 0;
    do {
        ChipNameSelection name = select_chip_name_table(slots[slot]);
        slots[slot] =
            render_text_entry((u16 *)(uintptr_t)name.textScript, name.chipIndex, A_byte_203EBA0 + offset,
                              ENEMY_NAME_TILES + offset, ENEMY_NAME_TILE_WIDTH, ENEMY_NAME_LINES, A_dword_86B7AE0, 0)
                .glyph_count;
        offset += ENEMY_NAME_BYTES;
        slot++;
    } while (slot != name_count);
    run_selected_routines(ENEMY_NAMES_ROUTINE);
}

Next RetrieveAndRenderEnemyVirusNamesInBattle_801E574(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    retrieve_and_render_enemy_virus_names();
    R4 = saved_r4, R5 = saved_r5, R6 = A_dword_86B7AE0, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── flags_clearBit14Thunk_801E5E0 ── */
/* Result of clearing flag bits: the mask that was passed in, plus the two
 * values the flag-clearing routine leaves behind. */
typedef struct {
    u32 mask;
    u32 flags_after;
    u32 secondary;
} ClearBitsResult;

u32 clear_flag_bits(u32 clear_mask);
/* generated wrapper: flags_clearBits_20352C4_801BEC2 calls its typed function clear_flag_bits directly (C values, no guest registers) */
static inline ClearBitsResult call_clear_flag_bits_raw_flags_clearBit14Thunk_801E5E0(u32 mask) {
    u32 result = clear_flag_bits(mask);
    return (ClearBitsResult){mask, A_eStruct2035280, result};
}

/* Clears bit 14 (0x4000) in the flag word and returns the routine's results. */
static ClearBitsResult clear_flag_bit_14(void) {
    return call_clear_flag_bits_raw_flags_clearBit14Thunk_801E5E0(1u << 14);
}

/* flags_clearBit14Thunk_801E5E0(lr) -> r0 r1 r2: clears bit 14 of the flag word and returns. */
Next flags_clearBit14Thunk_801E5E0(void) {
    ClearBitsResult res = clear_flag_bit_14();
    R0 = res.mask;
    R1 = res.flags_after;
    R2 = res.secondary;
    RETURN_TO_CALLER();
}

/* ── flags_setBit14Thunk_801E5EC ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

/* Flag bit 14 (0x4000) of the flag word in eStruct2035280. */
#define FLAG_BIT_14 0x4000

/* Sets FLAG_BIT_14 in the flag word of eStruct2035280 and returns the updated word. */
static u32 set_flag_bit_14(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(FLAG_BIT_14);
}

/* flags_setBit14Thunk_801E5EC: sets flag bit 14, then returns to the caller.
 * Callers also find the bit that was set, the address of eStruct2035280 and the updated flag word. */
Next flags_setBit14Thunk_801E5EC(void) {
    R2 = set_flag_bit_14();
    R0 = FLAG_BIT_14;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_initSceneStart_801E5F8 ── */
/* ------------------------------------------------------------------ *
 * Battle scene start-up (battle_initSceneStart_801E5F8)
 *
 * Resets the per-battle work area at eStruct2035280 and hands control
 * to the scene dispatcher: the navi-status fields are cleared, the
 * "special rule" flag is decided from the battle effects, the battle
 * mode and a helper check, and then request bit 0x4000 is raised and
 * dispatched.
 * ------------------------------------------------------------------ */

#define SCENE_REQUEST_BIT       (1u << 14) /* 0x4000: (re)start the battle scene */
#define EFFECTS_NO_SPECIAL_RULE 0x200000   /* effects bit that forces the plain path */

enum {
    FIRST_PLAIN_BATTLE_MODE = 1, /* battle modes in this range take the plain path */
    LAST_PLAIN_BATTLE_MODE = 5,
    OTHER_PLAIN_BATTLE_MODE = 8, /* and so does this one */
    SCENE_BYTE_NONE = 0xFF,      /* reset value of the work area's "nothing yet" bytes */
    SCENE_UNK_38_START = 0x78    /* reset value of the halfword at 0x38 */
};

/* Start of the eStruct2035280 work area, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x12];
    u8 unk_12;
    u8 unk_13;
    u8 pad_14[1];
    u8 unk_15;
    u8 pad_16[0x08];
    u8 SpecialRule;
    u8 pad_1F[0x19];
    u16 unk_38;
} BattleSceneWork;

u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_read_battle_effects(void) {
    return get_battle_effects_GetBattleEffects();
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_read_battle_mode(void) {
    return get_battle_mode();
}

u32 check_gate_flag(void);
/* generated wrapper: eventFlag1720IsSet_813BF1C calls its typed function check_gate_flag directly (C values, no guest registers) */
static inline u32 call_sub_813BF1C_result_zero(void) {
    u32 result = check_gate_flag();
    return (result == 0);
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline void call_set_request_bits(u32 bits) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(bits);
}

void run_selected_routines(u32 mask);

/* Battle modes 1-5 and 8 (the multiplayer / special battle modes) skip the
 * extra rule check and always take the plain path. */
static u32 mode_forces_plain_path(u32 mode) {
    return (mode >= FIRST_PLAIN_BATTLE_MODE && mode <= LAST_PLAIN_BATTLE_MODE) || mode == OTHER_PLAIN_BATTLE_MODE;
}

/* Reset the battle state block and start the battle scene. */
void init_battle_scene_battle_initSceneStart_801E5F8(void) {
    BattleSceneWork *work = (BattleSceneWork *)&eStruct2035280;

    work->unk_12 = 0;
    work->unk_13 = SCENE_BYTE_NONE;
    eStruct2035280.NaviStatusGfxIdx = SCENE_BYTE_NONE;
    work->unk_15 = SCENE_BYTE_NONE;
    work->unk_38 = SCENE_UNK_38_START;

    /* The special rule is on only when none of the "plain battle" conditions
     * hold: the effects bit being set, a special battle mode, or the
     * eventFlag1720IsSet_813BF1C check answering zero each force it off.  The
     * checks must run in this order and stop as soon as one succeeds (they
     * have side effects), so each is nested instead of merged into one
     * condition. */
    u32 special_rule = 0;
    if ((call_read_battle_effects() & EFFECTS_NO_SPECIAL_RULE) == 0) {
        u32 mode = call_read_battle_mode();
        if (!mode_forces_plain_path(mode)) {
            if (!call_sub_813BF1C_result_zero()) {
                special_rule = 1;
            }
        }
    }
    work->SpecialRule = special_rule;

    call_set_request_bits(SCENE_REQUEST_BIT);
    run_selected_routines(SCENE_REQUEST_BIT);
}

/* battle_initSceneStart_801E5F8(): takes no arguments and computes no result;
 * what the scene dispatcher leaves behind is passed on as it is. */
Next battle_initSceneStart_801E5F8(void) {
    u32 kept_r4 = R4;
    init_battle_scene_battle_initSceneStart_801E5F8();
    R4 = kept_r4;
    RETURN_TO_CALLER();
}

/* ── battle_clearHudFlag ── */
/* The HUD flag byte is at 0x1E of eStruct2035280, which is inside pad_18
 * (pad_18 starts at 0x18), so it is index 6 of that array. */
#define HUD_FLAG_INDEX (0x1E - 0x18)

/* Clear the battle HUD flag. */
void clear_battle_hud_flag(void) {
    eStruct2035280.pad_18[HUD_FLAG_INDEX] = 0;
}

/* battle_clearHudFlag() */
Next battle_clearHudFlag(void) {
    clear_battle_hud_flag();
    RETURN_TO_CALLER();
}

/* ── battle_getEmotionAdjustedBaseValue_801E660 ── */
BattleEmotion forward_battle_emotion(u32 alliance);

/* Base value slots that can receive an emotion bonus, and the bonus sizes. */
enum {
    FIRST_LARGE_BONUS_SLOT = 1,
    LAST_LARGE_BONUS_SLOT = 10,
    SMALL_BONUS_SLOT_A = 0x0B,
    SMALL_BONUS_SLOT_B = 0x0C,

    /* entries of the emotion table byte_801E6F4 */
    EMOTION_GROUP_LARGE_BONUS = 2,
    EMOTION_GROUP_SMALL_BONUS = 3,

    LARGE_EMOTION_BONUS = 5
};

/* Emotion bonus on the slot's base value. Slots 0x0B and 0x0C add 1 when the emotion table entry is 3.
 * Slots 1..10 add 5 when the entry is 2. Other slots add nothing. The bonus depends on the alliance's
 * current emotion. Also hands back the Beast Out counter that the emotion query reports. */
EmotionAdjustedValue adjust_value_for_emotion(u32 slot, Rec_emotion_bonus_object *object) {
    /* Base value for this slot, taken from the lookup table. */
    u32 value = byte_801E700[slot];

    /* Look up the alliance from the object and query its emotion state. */
    u32 alliance = object->unk_48->unk_16;
    BattleEmotion state = forward_battle_emotion(alliance);

    if (slot == SMALL_BONUS_SLOT_A || slot == SMALL_BONUS_SLOT_B) {
        if (byte_801E6F4[state.emotion] == EMOTION_GROUP_SMALL_BONUS) {
            value += 1;
        }
    } else if (slot >= FIRST_LARGE_BONUS_SLOT && slot <= LAST_LARGE_BONUS_SLOT) {
        if (byte_801E6F4[state.emotion] == EMOTION_GROUP_LARGE_BONUS) {
            value += LARGE_EMOTION_BONUS;
        }
    }

    return (EmotionAdjustedValue){value, state.beastOutCounter};
}

/* The slot's base value with the emotion bonus applied. */
u32 emotion_bonus(u32 slot, Rec_emotion_bonus_object *object) {
    return adjust_value_for_emotion(slot, object).value;
}

Next battle_getEmotionAdjustedBaseValue_801E660(void) {
    EmotionAdjustedValue result = adjust_value_for_emotion(R0, G(Rec_emotion_bonus_object, R5));
    R0 = result.value;
    R3 = result.beastOutCounter;
    RETURN_TO_CALLER();
}

/* ── battleObject_resolveEmotionPaletteAltEntry ── */
call_sub_8015BA8_result sub_8015B5C_forward(u32 arg);
EmotionPaletteResult resolve_emotion_palette(u32 emotion, u32 transformation, u32 beastOutCounter);

/* The palette for the priority emotion of the player on the battle object's side. */
EmotionPaletteResult resolve_priority_emotion_palette(const EmotionPaletteRecord *record) {
    call_sub_8015BA8_result priority = sub_8015B5C_forward(record->Object->Alliance);
    return resolve_emotion_palette(priority.emotion, priority.transformation, priority.beast_out_counter);
}

/* battleObject_resolveEmotionPaletteAltEntry(r5 = record) -> r0 = palette, r1 = Beast Out counter */
Next battleObject_resolveEmotionPaletteAltEntry(void) {
    EmotionPaletteResult out = resolve_priority_emotion_palette(G(EmotionPaletteRecord, R5));
    R0 = out.palette;
    R1 = out.mood;
    RETURN_TO_CALLER();
}

/* ── battleObject_resolveEmotionPalette_801E6A8 ── */
/* Result of the emotion palette lookup: the palette index, and in `mood` the Beast Out counter,
 * which passes through unchanged. */

BattleEmotion forward_battle_emotion(u32 alliance);

enum {
    TRANSFORMATION_NONE = 0,
    FIRST_CROSS_FORM = 1,
    LAST_CROSS_FORM = 0xA,
    BEAST_OUT_FORM_FIRST = 0xB,
    BEAST_OUT_FORM_SECOND = 0xC,

    CROSS_ALTERNATE_EMOTION_INDEX = 2, /* mapped emotion that changes a cross form's palette */
    CROSS_ALTERNATE_PALETTE_OFFSET = 5,
    BEAST_OUT_ALTERNATE_EMOTION_INDEX = 3 /* mapped emotion that moves a Beast Out palette up by one */
};

/* Palette for a base emotion, from the ROM table byte_801E6F4. */
static u32 palette_for_emotion(u32 emotion) {
    return byte_801E6F4[emotion];
}

/* Shared tail of battleObject_resolveEmotionPalette_801E6A8 (entered at loc_801E6B2):
 * pick the palette for the current emotion and transformation. */
EmotionPaletteResult resolve_emotion_palette(u32 emotion, u32 transformation, u32 beastOutCounter) {
    EmotionPaletteResult out;
    out.mood = beastOutCounter;

    /* No transformation: palette comes straight from the emotion. */
    if (transformation == TRANSFORMATION_NONE) {
        out.palette = palette_for_emotion(emotion);
        return out;
    }

    /* Transformed: start from the per-transformation palette, then adjust it. */
    u32 palette = byte_801E700[transformation];
    if (transformation == BEAST_OUT_FORM_FIRST || transformation == BEAST_OUT_FORM_SECOND) {
        if (palette_for_emotion(emotion) == BEAST_OUT_ALTERNATE_EMOTION_INDEX) {
            palette += 1;
        }
    } else if (transformation >= FIRST_CROSS_FORM && transformation <= LAST_CROSS_FORM) {
        if (palette_for_emotion(emotion) == CROSS_ALTERNATE_EMOTION_INDEX) {
            palette += CROSS_ALTERNATE_PALETTE_OFFSET;
        }
    }
    out.palette = palette;
    return out;
}

/* Head of battleObject_resolveEmotionPalette_801E6A8: look up the battle object's
 * alliance, ask for its current emotion, then resolve the palette. */
EmotionPaletteResult resolve_emotion_palette_for_object(Rec_load_beast_outform_gfx_r5 *battleObject) {
    u32 alliance = battleObject->unk_48->Alliance;
    BattleEmotion current = forward_battle_emotion(alliance);
    return resolve_emotion_palette(current.emotion, current.transformation, current.beastOutCounter);
}

/* battleObject_resolveEmotionPalette_801E6A8 entry: r5 = battle object.
 * Returns r0 = palette, r1 = Beast Out counter. */
Next battleObject_resolveEmotionPalette_801E6A8(void) {
    EmotionPaletteResult out = resolve_emotion_palette_for_object(G(Rec_load_beast_outform_gfx_r5, R5));
    R0 = out.palette;
    R1 = out.mood;
    RETURN_TO_CALLER();
}

/* loc_801E6B2 entry: r0, r1, r3 are the callPossiblyGetBattleEmotion results.
 * The caller's {r4,r6,lr} are on the guest stack and are popped here. */
Next loc_801E6B2(void) {
    EmotionPaletteResult out = resolve_emotion_palette(R0, R1, R3);
    R0 = out.palette;
    R1 = out.mood;
    RETURN_POP_FRAME(1u << 4 | 1u << 6);
}

/* ── battle_setNaviStatusGfx_801E71C ── */
/* Start of eStruct2035280, layout as this function uses it: the shared header
 * leaves this byte inside a gap. */
typedef struct {
    u8 pad_00[0x12];
    u8 NaviStatusGfx;
} NaviStatusGfxRecord;

/* Store the navi status graphics byte in eStruct2035280. */
void set_navi_status_gfx(u8 status_gfx) {
    NaviStatusGfxRecord *record = (NaviStatusGfxRecord *)&eStruct2035280;

    record->NaviStatusGfx = status_gfx;
}

/* battle_setNaviStatusGfx_801E71C(r0 = status gfx) -> no outputs; r1 is preserved */
Next battle_setNaviStatusGfx_801E71C(void) {
    set_navi_status_gfx((u8)R0);
    RETURN_TO_CALLER();
}

/* ── naviStatus_SetGfxAndStatus_801E724 ── */
/* Bytes of the navi status block that the header leaves as padding;
 * layout as this function uses it. */
typedef struct {
    u8 pad_00[0x13];
    u8 UpdateFlag;
    u8 pad_14[1];
    u8 SavedGfxIdx;
    u8 Status;
    u8 pad_17[8];
    u8 PreviousGfxIdx;
} NaviStatusRecord;

enum { NAVI_GFX_NONE = 0xFF, NAVI_STATUS_UPDATE_PENDING = 0xFF };

/* Stores the navi's new graphics index and status, flags a pending update and
 * returns the graphics index that was on display before. If the current index
 * is "none", the saved index is used instead. That previous index is also
 * recorded in the status block. */
u8 set_navi_gfx_and_status(u8 gfx_idx, u8 status) {
    NaviStatusRecord *record = (NaviStatusRecord *)&eStruct2035280;
    u8 shown_gfx = eStruct2035280.NaviStatusGfxIdx;

    if (shown_gfx == NAVI_GFX_NONE) {
        shown_gfx = record->SavedGfxIdx;
    }

    record->PreviousGfxIdx = shown_gfx;
    record->Status = status;
    eStruct2035280.NaviStatusGfxIdx = gfx_idx;
    record->UpdateFlag = NAVI_STATUS_UPDATE_PENDING;
    return shown_gfx;
}

/* naviStatus_SetGfxAndStatus_801E724(r0 = gfx index, r1 = status) -> r2
 * r5 is preserved: the original saves and restores it. */
Next naviStatus_SetGfxAndStatus_801E724(void) {
    R2 = set_navi_gfx_and_status((u8)R0, (u8)R1);
    RETURN_TO_CALLER();
}

/* ── sub_801E73C ── */
/* Flag bit 15 in the flag word of eStruct2035280. */
enum { FLAG_BIT15_MASK = 0x8000u };

u32 clear_flag_bits(u32 clear_mask);

/* Clears flag bit 15 in the flag word; hands back what the clearing routine returns. */
static u32 clear_flag_bit15(void) {
    return clear_flag_bits(FLAG_BIT15_MASK);
}

/* sub_801E73C(): no inputs beyond lr. Clears flag bit 15 and returns to the caller. */
Next sub_801E73C(void) {
    R2 = clear_flag_bit15();
    R0 = FLAG_BIT15_MASK;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── flags_setBit15_801E748 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum { FLAG_MASK_BIT15 = 0x8000 };

/* Sets bit 15 in the flag word of eStruct2035280 and returns the updated word. */
static u32 set_flag_bit_15(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(FLAG_MASK_BIT15);
}

/* flags_setBit15_801E748: set flag bit 15, then return to the caller.
 * Callers also get the bit mask, the flag struct's address and the updated flag word.
 * inputs: lr, outputs: r0 r1 r2 lr, clobbers: nz c */
Next flags_setBit15_801E748(void) {
    R2 = set_flag_bit_15();
    R0 = FLAG_MASK_BIT15;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── comm_checkCrossNetBattleReady_801E754 ── */
#define CROSS_NET_ACTIVE_FLAG (1u << 15)
/* left operand of a compare that sets V when the right operand is -1 */
#define LARGEST_POSITIVE_S32 0x7FFFFFFFu

enum {
    CROSS_NET_INACTIVE = 0, /* the cross-net flag is clear */
    CROSS_NET_NOT_READY = 1,
    CROSS_NET_READY = 2
};

/* link session modes checked before the battle can start */
enum {
    SESSION_MODE_PARTNER_ALTERNATE = 2, /* also accepted from the partner */
    SESSION_MODE_EXPECTED = 4
};

/* Start of eStruct2035280, layout as this function uses it: only the flag word is known. */
typedef struct {
    u8 pad_00[0x40];
    u32 Flags;
} CrossNetFlagsRecord;

/* Report whether a cross-net battle is ready to start. */
CrossNetCheck check_cross_net_battle_ready(bool overflow_in) {
    CrossNetCheck result;
    const CrossNetFlagsRecord *cross_net = (const CrossNetFlagsRecord *)&eStruct2035280;

    if (!(cross_net->Flags & CROSS_NET_ACTIVE_FLAG)) {
        /* This path ends with carry clear and overflow as it was on entry,
         * so pick comparison operands that produce exactly that. */
        result.status = CROSS_NET_INACTIVE;
        result.cmp_lhs = overflow_in ? LARGEST_POSITIVE_S32 : 0;
        result.cmp_rhs = overflow_in ? -1 : 1;
        return result;
    }

    result.status = CROSS_NET_NOT_READY;

    u32 remote_state = byte_2036840.unk_08;
    if (remote_state != SESSION_MODE_EXPECTED && remote_state != SESSION_MODE_PARTNER_ALTERNATE) {
        result.cmp_lhs = remote_state;
        result.cmp_rhs = SESSION_MODE_PARTNER_ALTERNATE;
        return result;
    }

    u32 local_state = byte_2036840.unk_00;
    if (local_state == SESSION_MODE_EXPECTED) {
        result.status = CROSS_NET_READY;
    }
    result.cmp_lhs = local_state;
    result.cmp_rhs = SESSION_MODE_EXPECTED;
    return result;
}

/* comm_checkCrossNetBattleReady_801E754() -> r0 = status */
Next comm_checkCrossNetBattleReady_801E754(void) {
    CrossNetCheck result = check_cross_net_battle_ready(OVERFLOW_FLAG());
    R0 = result.status;
    RETURN_TO_CALLER();
}

/* ── object_readStateSetMarker_801E780 ── */
/* Block states that get the marker (2 and 4). Their game meaning is not named yet. */
enum {
    MARKED_STATE_A = 2,
    MARKED_STATE_B = 4,
};

/* Marker value written to the byte just before the block (block + 7). */
#define STATE_MARKER_VALUE 0x2D

/* If the state byte of the block at byte_2036840 is MARKED_STATE_A or MARKED_STATE_B, set the byte
 * just before it (unk_07) to STATE_MARKER_VALUE. */
void set_byte_2036847_for_state(Rec_set_byte_2036847_for_state_block *block) {
    u8 state = block->unk_08;

    if (state == MARKED_STATE_A || state == MARKED_STATE_B) {
        block->unk_07 = STATE_MARKER_VALUE;
    }
}

Next object_readStateSetMarker_801E780(void) {
    set_byte_2036847_for_state(G(Rec_set_byte_2036847_for_state_block, A_byte_2036840));
    R2 = A_byte_2036840;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchKindEffect_801E792 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3;
} call_battle_allocateActorIndex_802FE48_result;
/* register form: generated wrapper: battle_allocateActorIndex_802FE48 has no typed C interface yet */
static inline call_battle_allocateActorIndex_802FE48_result call_battle_allocateActorIndex_802FE48(void) {
    GUEST_CALL(battle_allocateActorIndex_802FE48);
    return (call_battle_allocateActorIndex_802FE48_result){R0, R1, R2, R3};
}

typedef struct {
    u32 r5, r7;
} call_sprite_setAffineTransform_802FE7A_result;
/* register form: generated wrapper: sprite_setAffineTransform_802FE7A has no typed C interface yet */
static inline call_sprite_setAffineTransform_802FE7A_result call_sprite_setAffineTransform_802FE7A(u32 r0, u32 r1,
                                                                                                   u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_setAffineTransform_802FE7A);
    return (call_sprite_setAffineTransform_802FE7A_result){R5, R7};
}

typedef struct {
    u32 r1, r2;
} call_eStruct2035280_SetRequestBits_801BECC_result_battle_dispatchKindEffect_801E792;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_dispatchKindEffect_801E792
call_eStruct2035280_SetRequestBits_801BECC_battle_dispatchKindEffect_801E792(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_dispatchKindEffect_801E792){R1, R2};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792
call_dispatch_801DA48_battle_dispatchKindEffect_801E792(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792){R1, R2, R3, R4,  R5,  R6,
                                                                            R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2, r3, r8, r9, r10, r11, r12;
    bool c, v;
} call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC_battle_dispatchKindEffect_801E792(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){R1, R2, R3, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

#define KIND_EFFECT_BUSY_BIT  (1u << 15) /* set while a kind effect is already running */
#define KIND_EFFECT_NO_ACTOR  0xFF
#define KIND_WITH_EXTRA_FLAGS 0x24

/* Run the setup handler for this effect kind. The handlers also expect the
 * kind's data record in r4 and the effect state block in r5. */
static void call_kind_setup_handler(
    u32 handler, u32 kind, u32 arg1, u32 arg2, u32 arg3, u32 record,
    u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = kind;
    R1 = arg1;
    R2 = arg2;
    R3 = arg3;
    R4 = record;
    R5 = state;
    R6 = handler;
    GUEST_CALL_ADDR(handler);
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
}

/* register form: dispatch_801DACC can pass V through to its caller, so it must
 * see the flags of the kind comparison that precedes it. */
static void set_kind_compare_flags(u32 kind) {
    SET_FLAGS_CMP(kind, KIND_WITH_EXTRA_FLAGS);
}

/* Pick compare operands that yield the given carry and overflow flags. */
static KindEffectResult kind_effect_result(u32 status, u32 effect_arg2, u32 effect_arg3, bool carry, bool overflow) {
    KindEffectResult result;
    result.status = status;
    result.effect_arg2 = effect_arg2;
    result.effect_arg3 = effect_arg3;
    if (overflow) {
        result.cmpA = carry ? 0x80000000u : 0x7FFFFFFFu;
        result.cmpB = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result.cmpA = 0;
        result.cmpB = carry ? 0u : 1u;
    }
    return result;
}

/* Start the battle effect of the given kind, unless one is already running or
 * no actor slot is free. */
KindEffectResult dispatch_kind_effect(u32 kind, u32 arg1, u32 arg2, u32 arg3, bool entryOverflow) {
    u32 state = A_byte_2036840;
    u32 requestFlags = LD32(A_eStruct2035280 + 0x40);

    if (requestFlags & KIND_EFFECT_BUSY_BIT) {
        return kind_effect_result(1, arg2, requestFlags, false, entryOverflow);
    }

    ST8(state + (A_byte_2036847 - A_byte_2036840), 0);
    ST8(state, 0);

    call_battle_allocateActorIndex_802FE48_result actor = call_battle_allocateActorIndex_802FE48();
    if (actor.r0 == KIND_EFFECT_NO_ACTOR) {
        return kind_effect_result(1, actor.r2, actor.r3, true, false);
    }

    ST8(state + (A_byte_2036846 - A_byte_2036840), actor.r0);
    call_sprite_setAffineTransform_802FE7A(0, 0x40, 0xE0, actor.r0);

    /* kind 0 with a nonzero second argument is treated as kind 0x30 */
    if (kind == 0 && arg1 != 0) {
        kind = 0x30;
    }
    ST8(state + (A_byte_2036841 - A_byte_2036840), kind);

    /* the kind is a byte offset into the table of effect records */
    Rec_dispatch_kind_effect_record *record = battleBannerTable_801EF84[kind / sizeof(*battleBannerTable_801EF84)];
    ST16(state + (A_word_2036842 - A_byte_2036840), record->unk_00);
    u32 handlerIndex = record->unk_02;
    ST8(state + (A_byte_2036848 - A_byte_2036840), handlerIndex);

    u32 handler = off_801E944[handlerIndex];
    call_kind_setup_handler(handler, kind, arg1, arg2, arg3, (uintptr_t)record, state);

    call_eStruct2035280_SetRequestBits_801BECC_battle_dispatchKindEffect_801E792(KIND_EFFECT_BUSY_BIT);
    call_dispatch_801DA48_result_battle_dispatchKindEffect_801E792 shown =
        call_dispatch_801DA48_battle_dispatchKindEffect_801E792(KIND_EFFECT_BUSY_BIT);

    u32 storedKind = LD8(state + (A_byte_2036841 - A_byte_2036840));
    if (storedKind == KIND_WITH_EXTRA_FLAGS) {
        set_kind_compare_flags(storedKind);
        call_dispatch_801DACC_result extra = call_dispatch_801DACC_battle_dispatchKindEffect_801E792(1u << 8);
        return kind_effect_result(0, extra.r2, extra.r3, extra.c, extra.v);
    }
    return kind_effect_result(0, shown.r2, shown.r3, storedKind >= KIND_WITH_EXTRA_FLAGS, false);
}

/* battle_dispatchKindEffect_801E792(r0 = kind, r1, r2, r3 = handler arguments) -> r0 */
Next battle_dispatchKindEffect_801E792(void) {
    /* r5-r7 are preserved; r4 comes back as the entry r3, because the original
     * stores r3 over its own saved r4 slot */
    u32 arg3 = R3, saved5 = R5, saved6 = R6, saved7 = R7;
    KindEffectResult result = dispatch_kind_effect(R0, R1, R2, arg3, OVERFLOW_FLAG());
    R0 = result.status;
    R2 = result.effect_arg2;
    R3 = result.effect_arg3;
    R4 = arg3, R5 = saved5, R6 = saved6, R7 = saved7;
    SET_FLAGS_CMP(result.cmpA, result.cmpB);
    RETURN_TO_CALLER();
}

/* ── setByteFieldCapped99_801E828 ── */
/* typed function of the game this part calls directly (battle_queueScoreAndTiles_801E838) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_score_tiles(
    const TileListEntry *tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state);

/* Largest value stored in the object's score-related byte field. */
enum { BYTE_FIELD_CAP = 99 };

/* Store value into object->unk_09, capped at BYTE_FIELD_CAP (signed compare), then
 * queue the score and tile transfers for the object. The original leaves r4 unchanged
 * through the callee, so the tile list is returned for the adapter to write back.
 * count_address_or_queue_word is set from the last queue_tile_and_score call. */
const TileListEntry *set_byte_field_capped99(u32 value, Rec_prepare_and_queue_score_tiles_entry *object,
                                             const TileListEntry *tile_list, u32 *count_address_or_queue_word) {
    s32 capped = value;
    if (capped > BYTE_FIELD_CAP) {
        capped = BYTE_FIELD_CAP;
    }
    object->unk_09 = capped;
    *count_address_or_queue_word = queue_score_tiles(tile_list, object).count_address_or_queue_word;
    return tile_list;
}

/* setByteFieldCapped99_801E828(r1 = value, r4 = tile list, r5 = object) -> r4; r3 r5 left by the callee */
Next setByteFieldCapped99_801E828(void) {
    R4 = (uintptr_t)set_byte_field_capped99(R1, G(Rec_prepare_and_queue_score_tiles_entry, R5), G(TileListEntry, R4),
                                            &R3);
    RETURN_TO_CALLER();
}

/* ── battle_queueScoreAndTiles_801E838 ── */
#define TILE_SIZE             0x20
#define VRAM_OBJ_TILE_BASE    0x6016E00
#define VRAM_SCORE_DIGIT_BASE 0x6017300
#define OBJ_TILE_STRIDE       0x80
#define BG_TILE_SIZE          0x20

/* External data symbols */
#define NULL_TILE_MARKER A_byte_801FDC0
#define DIGIT_TILE_TABLE digitTileGfxTable
#define FIXED_BG_SRC     A_beastOutPaletteSet_86F2900
#define FIXED_BG_DST     A_gfxIWRAMTransferBuffer

enum {
    TILE_GROUPS = 5,
    TILES_PER_GROUP = 4,
    SHOW_SCORE_MODE = 1,
    BCD_DIGIT_MASK_battle_queueScoreAndTiles_801E838 = 0xF,
    BLANK_DIGIT_battle_queueScoreAndTiles_801E838 = 10, /* digit table index used for an absent tens digit */
    SINGLE_DIGIT_SHIFT = 4                              /* pixels the score graphic moves left with one digit */
};

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);

/* Queue the 5x4 OBJ tiles of the source list, optionally the 2-digit score,
 * and always a fixed background tile. Returns the last transfer's result. */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_score_tiles(
    const TileListEntry *tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state) {
    const TileListEntry *cursor = tile_list + 1; /* the first word is skipped */
    u32 vram = VRAM_OBJ_TILE_BASE;

    for (s32 group = TILE_GROUPS; group != 0; group--) {
        for (s32 tile = TILES_PER_GROUP; tile != 0; tile--) {
            u32 src = cursor->tile_src;

            /* the null marker is used in place: the cursor stays on it */
            if (src != NULL_TILE_MARKER) {
                cursor++;
            }

            /* top and bottom halves of the tile pair */
            queue_eight_word_transfer(src, vram, TILE_SIZE);
            queue_eight_word_transfer(src + TILE_SIZE, vram + OBJ_TILE_STRIDE, TILE_SIZE);

            vram += TILE_SIZE;
        }

        /* skip the bottom row of this group */
        vram += OBJ_TILE_STRIDE;
    }

    if (battle_state->unk_08 == SHOW_SCORE_MODE) {
        /* step over the null marker if the tile list ended here */
        if (cursor->tile_src == NULL_TILE_MARKER) {
            cursor++;
        }

        battle_state->unk_04 = cursor->score_data;

        /* the score byte as BCD, split into its two decimal digits */
        u32 score_bcd = bcd_convert_memory_bcdConvert(battle_state->unk_09, 0, 0).packed_digits;
        u32 ones = score_bcd & BCD_DIGIT_MASK_battle_queueScoreAndTiles_801E838;
        u32 tens = score_bcd >> 4;

        if (tens == 0) {
            tens = BLANK_DIGIT_battle_queueScoreAndTiles_801E838;
            battle_state->unk_04_u8 -= SINGLE_DIGIT_SHIFT;
        }

        u32 tens_src = DIGIT_TILE_TABLE[tens];
        u32 ones_src = DIGIT_TILE_TABLE[ones];

        /* tens top, ones top, tens bottom, ones bottom */
        u32 digit_vram = VRAM_SCORE_DIGIT_BASE;
        queue_eight_word_transfer(tens_src, digit_vram, TILE_SIZE);
        digit_vram += TILE_SIZE;
        queue_eight_word_transfer(ones_src, digit_vram, TILE_SIZE);
        digit_vram += TILE_SIZE;
        queue_eight_word_transfer(tens_src + TILE_SIZE, digit_vram, TILE_SIZE);
        digit_vram += TILE_SIZE;
        queue_eight_word_transfer(ones_src + TILE_SIZE, digit_vram, TILE_SIZE);
    }

    /* fixed background tile, always queued */
    return queue_eight_word_transfer(FIXED_BG_SRC, FIXED_BG_DST, BG_TILE_SIZE);
}

/* The same for other files, which do not need the transfer's result. */
void queue_tile_and_score(const TileListEntry *tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state) {
    queue_score_tiles(tile_list, battle_state);
}

/* battle_queueScoreAndTiles_801E838(r4 = tile_list, r5 = battle_state)
 * r3 and the carry flag come from the last GFX transfer. */
Next battle_queueScoreAndTiles_801E838(void) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer last =
        queue_score_tiles(G(const TileListEntry, R4), G(Rec_prepare_and_queue_score_tiles_entry, R5));
    R3 = last.count_address_or_queue_word;
    SET_FLAGS_ADD(last.flag_a, last.flag_b);
    RETURN_TO_CALLER();
}

/* ── chip_renderEntryAndDecrementCounter_801E8CC ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer render_chip_list_entry(u32 value, u32 second_value, u32 chip_id,
                                                                       u32 list_pos, Rec_render_list_entry_chip *chip);

enum {
    FIRST_LIST_POS = 0,        /* list position this caller always draws at */
    LOWERED_ENTRY_CODE = 0x50, /* entry code whose drawn entry gets adjusted */
    ENTRY_DROP_AMOUNT = 0x10   /* amount taken off the entry's byte at 0x02 */
};

/* chip_renderEntryAndDecrementCounter_801E8CC: 0801E8CC-0801E8EA THUMB, bn6f asm00_2.s:33831
 *
 * Draws one chip list entry. Then, for the entry code 0x50 and only if the
 * entry's byte at 0x0C is nonzero, lowers its byte at 0x02 by 0x10.
 * Returns the word the graphics queueing of the draw left behind. */
u32 adjust_object_after_render(u32 entry_code, u32 value, u32 second_value, u32 chip_id,
                               Rec_render_list_entry_chip *chip) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
        render_chip_list_entry(value, second_value, chip_id, FIRST_LIST_POS, chip);

    if (entry_code == LOWERED_ENTRY_CODE && chip->unk_0C != 0) {
        chip->unk_02 -= ENTRY_DROP_AMOUNT;
    }

    return queued.count_address_or_queue_word;
}

/* chip_renderEntryAndDecrementCounter_801E8CC(r0 = entry code, r1, r2, r3, r5 = object) -> r3 */
Next chip_renderEntryAndDecrementCounter_801E8CC(void) {
    u32 caller_r4 = R4, object = R5, held_a = R6, held_b = R7;
    R3 = adjust_object_after_render(R0, R1, R2, R3, G(Rec_render_list_entry_chip, object));
    R4 = caller_r4;
    R5 = object;
    R6 = held_a;
    R7 = held_b;
    RETURN_TO_CALLER();
}

/* ── battle_storeNumberPairAndQueueTiles_801E8EA ── */
void store_bcd_fields(u32 first, u32 second, Rec_prepare_and_queue_score_tiles_entry *display);

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_score_tiles(
    const TileListEntry *tile_list, Rec_prepare_and_queue_score_tiles_entry *battle_state);
/* Reset the entry, store the number pair in it as capped BCD, then queue its score and tiles.
 * Returns the result of the last tile transfer. */
GfxQueueResult_QueueEightWordAlignedGFXTransfer prepare_and_queue_score_tiles(
    u32 first_number, u32 second_number, const TileListEntry *tile_list,
    Rec_prepare_and_queue_score_tiles_entry *entry) {
    entry->unk_0E = 0;

    store_bcd_fields(first_number, second_number, entry);
    return queue_score_tiles(tile_list, entry);
}

/* r3 and the carry flag come from the last tile transfer */
Next battle_storeNumberPairAndQueueTiles_801E8EA(void) {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer last =
        prepare_and_queue_score_tiles(R1, R2, G(TileListEntry, R4), G(Rec_prepare_and_queue_score_tiles_entry, R5));
    R3 = last.count_address_or_queue_word;
    SET_FLAGS_ADD(last.flag_a, last.flag_b);
    RETURN_TO_CALLER();
}

/* ── digits_storeCappedPairBcd_801E8FA ── */
CappedValues cap_four_digit_values(s32 first, s32 second);
BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);

/* Cap both numbers at 9999, convert them to BCD and store their display fields.
 * Returns the second number's conversion. */
BcdResult store_capped_pair_bcd(u32 first, u32 second, Rec_prepare_and_queue_score_tiles_entry *display) {
    CappedValues capped = cap_four_digit_values(first, second);
    BcdResult first_bcd;
    BcdResult second_bcd;

    first_bcd = bcd_convert_memory_bcdConvert(capped.first, capped.second, capped.limit);
    display->unk_0A = first_bcd.packed_digits;

    second_bcd = bcd_convert_memory_bcdConvert(capped.second, first_bcd.digits_or_passthrough_a,
                                               first_bcd.counter_or_passthrough_b);
    display->unk_0C = second_bcd.digits_or_passthrough_a;
    return second_bcd;
}

/* Convert the two values to BCD and store their display fields. */
void store_bcd_fields(u32 first, u32 second, Rec_prepare_and_queue_score_tiles_entry *display) {
    store_capped_pair_bcd(first, second, display);
}

Next digits_storeCappedPairBcd_801E8FA(void) {
    BcdResult second_bcd = store_capped_pair_bcd(R1, R2, G(Rec_prepare_and_queue_score_tiles_entry, R5));
    R2 = second_bcd.digits_or_passthrough_a;
    R3 = second_bcd.counter_or_passthrough_b;
    RETURN_TO_CALLER();
}

/* ── digits_storePairInByte2036840_801E914 ── */
BcdResult store_capped_pair_bcd(u32 first, u32 second, Rec_prepare_and_queue_score_tiles_entry *display);

/* Store a pair of numbers (the first as BCD) in the digit buffer at byte_2036840.
 * Returns capped_pair_bcd_value, from store_capped_pair_bcd().
 * capped_pair_bcd_value is set from the last store_capped_pair_bcd call. */
u32 update_shared_field_with_capped_pair_bcd_value(u32 first, u32 second, u32 *capped_pair_bcd_value) {
    BcdResult bcd_result =
        store_capped_pair_bcd(first, second, (Rec_prepare_and_queue_score_tiles_entry *)&byte_2036840);
    *capped_pair_bcd_value = bcd_result.counter_or_passthrough_b;
    return bcd_result.digits_or_passthrough_a;
}

/* The same for callers that do not need capped_pair_bcd_value. */
u32 update_shared_field(u32 first, u32 second) {
    u32 capped_pair_bcd_value = 0;
    return update_shared_field_with_capped_pair_bcd_value(first, second, &capped_pair_bcd_value);
}

Next digits_storePairInByte2036840_801E914(void) {
    u32 saved_r5 = R5;
    R2 = R1; /* the second number is left here unless the callee overwrites it */
    R2 = update_shared_field_with_capped_pair_bcd_value(R0, R1, &R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── chip_renderListEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NameTextTableSelection select_name_text_table(u32 chip_id);
typedef struct {
    u16 *text_table;
    u32 index;
} call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry;
/* generated wrapper: chip_SelectNameTextTable_8027D10 calls its typed function select_name_text_table directly (C values, no guest registers) */
static inline call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry
call_chip_SelectNameTextTable_8027D10_chip_renderListEntry(u32 chip_id) {
    NameTextTableSelection result = select_name_text_table(chip_id);
    return (call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry){result.text_table, result.index};
}

PlayerSideBases select_player_side(const u32 *side_flag);

RenderedText render_text_entry(u16 *text_base, u32 entry_index, u32 work_buffer, u32 vram_dest, u32 width, u32 lines,
                               u32 glyph_tiles, u32 palette_offset);

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline ChipRecord *call_getChip8021DA8_chip_renderListEntry(u32 which_chip) {
    return chip_data_ptr_getChip8021DA8(which_chip).addr;
}

BcdResult bcd_convert_memory_bcdConvert(u32 value, u32 passthrough_a, u32 passthrough_b);

u32 count_hex_digits_countHexDigits_8000C5C(u32 value);
/* generated wrapper: countHexDigits_8000C5C calls its typed function count_hex_digits_countHexDigits_8000C5C directly (C values, no guest registers) */
static inline u32 call_countHexDigits_8000C5C_chip_renderListEntry(u32 value) {
    return count_hex_digits_countHexDigits_8000C5C(value);
}

void queue_four_digit_gfx(u32 dest, u32 packed_digits);
/* generated wrapper: chip_queueFourDigitGlyphTransfers_801EA34 calls its typed function queue_four_digit_gfx directly (C values, no guest registers) */
static inline void call_sub_801EA34(u32 dest, u32 packed_digits) {
    queue_four_digit_gfx(dest, packed_digits);
}

GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_QueueGFXTransfersInList_chip_renderListEntry(u32 *list) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(list);
}

/* chip_renderListEntry: 0801E95C-0801EA34 THUMB, bn6f asm00_2.s:33913 */

enum {
    CHIP_FLAG_DRAWS_NUMBERS = 0x2,  /* chip data flag: the entry shows its numbers */
    VALUE_MARK_BIT = 0x8000,        /* bit of the first number that marks the entry */
    VALUE_NON_NUMBER_BITS = 0x7800, /* bits removed from both numbers before drawing */
    NAME_TEXT_WIDTH = 8,
    NAME_TEXT_LINES = 1,
    FIRST_NUMBER_FILL = 0xAAAA,  /* glyph pattern above the first number's digits */
    SECOND_NUMBER_FILL = 0xAAAB, /* glyph pattern above the second number's digits */
    LINE_WIDTH_CHARS = 15,
    GLYPH_TRANSFER_BYTES = 0x20,
    WORD_BITS = 32
};

/* ARM LSL by register: uses the shift amount as given; a word or more gives 0. */
static u32 rle_lsl_by_register(u32 value, u32 shift) {
    if (shift >= WORD_BITS) {
        return 0;
    }
    return value << shift;
}

/* BCD value combined with a glyph pattern shifted by the digit count. */
static u32 rle_glyph_word(u32 bcd, u32 digits, u32 pattern) {
    u32 shift = (digits << 2) & 0xFF; /* register shifts use the low byte */
    return bcd | rle_lsl_by_register(pattern, shift);
}

/* Build and queue the display line of one chip-list entry: the chip name, then its numbers.
 * Returns the result of the last fixed glyph transfer. */
GfxQueueResult_QueueEightWordAlignedGFXTransfer render_chip_list_entry(u32 value, u32 second_value, u32 chip_id,
                                                                       u32 list_pos, Rec_render_list_entry_chip *chip) {
    /* Reset the entry and store the chip id. */
    chip->unk_07 = 0;
    chip->unk_00 = 0;
    chip->unk_01 = 0;
    chip->unk_0A = 0;
    chip->unk_0C = 0;
    chip->unk_04 = chip_id;

    /* Draw the chip name and keep the glyph count. The list position picks the player side. */
    call_chip_SelectNameTextTable_8027D10_result_chip_renderListEntry name_table =
        call_chip_SelectNameTextTable_8027D10_chip_renderListEntry(chip->unk_04);
    u32 side_flag = list_pos;
    PlayerSideBases side = select_player_side(&side_flag);
    /* the selector hands back the name table address as a number */
    RenderedText name_text = render_text_entry(name_table.text_table, name_table.index, side.ram_base, side.vram_base,
                                               NAME_TEXT_WIDTH, NAME_TEXT_LINES, A_dword_86B7AE0, 0);
    chip->unk_09 = name_text.glyph_count;

    /* Numbers are drawn only when the chip's data enables them. */
    ChipRecord *chip_data = call_getChip8021DA8_chip_renderListEntry(chip->unk_04);
    if (chip_data->Flags & CHIP_FLAG_DRAWS_NUMBERS) {
        /* The mark bit flags the entry and is then removed from the value. */
        if (value & VALUE_MARK_BIT) {
            value &= ~VALUE_MARK_BIT;
            chip->unk_0C = 1;
        }
        value &= ~VALUE_NON_NUMBER_BITS;

        if (value != 0) {
            /* Table index for the glyph destination tables. */
            u32 table_offset = list_pos << 2;

            /* First number. Only the packed digits of the conversion are used. */
            u32 first_bcd = bcd_convert_memory_bcdConvert(value, 0, 0).packed_digits;
            u32 first_digits = call_countHexDigits_8000C5C_chip_renderListEntry(first_bcd);
            chip->unk_0A_u8 = first_digits;
            call_sub_801EA34(dword_801EA7C[table_offset / sizeof(*dword_801EA7C)],
                             rle_glyph_word(first_bcd, first_digits, FIRST_NUMBER_FILL));

            /* Second number. */
            u32 second_number = second_value & ~VALUE_NON_NUMBER_BITS;
            if (second_number != 0) {
                u32 second_bcd = bcd_convert_memory_bcdConvert(second_number, 0, 0).packed_digits;
                u32 second_digits = call_countHexDigits_8000C5C_chip_renderListEntry(second_bcd);
                chip->unk_0B = second_digits + 1;
                call_sub_801EA34(dword_801EA88[table_offset / sizeof(*dword_801EA88)],
                                 rle_glyph_word(second_bcd, second_digits, SECOND_NUMBER_FILL));
            }
        }
    }

    /* Layout offset from the total digit width and the mark. */
    u32 digit_total = chip->unk_09 + chip->unk_0A_u8 + chip->unk_0B;
    u32 layout = ((LINE_WIDTH_CHARS - digit_total) << 2) - ((chip->unk_0C << 4) * list_pos) + chip->unk_02;
    chip->unk_02 = layout;

    /* Queue the glyph graphics. */
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
        queue_eight_word_transfer(A_dword_86E1C78, A_gfxIWRAMTransferBuffer, GLYPH_TRANSFER_BYTES);
    call_QueueGFXTransfersInList_chip_renderListEntry(off_801EAB0);

    return queued;
}

Next chip_renderListEntry(void) {
    u32 list_pos = R4, object = R5, held_a = R6, held_b = R7;
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
        render_chip_list_entry(R1, R2, R3, list_pos, G(Rec_render_list_entry_chip, object));
    R3 = queued.count_address_or_queue_word;
    R4 = list_pos;
    R5 = object;
    R6 = held_a;
    R7 = held_b;
    RETURN_TO_CALLER();
}

/* ── chip_queueFourDigitGlyphTransfers_801EA34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
/* generated wrapper: QueueEightWordAlignedGFXTransfer calls its typed function queue_eight_word_transfer directly (C values, no guest registers) */
static inline void call_QueueEightWordAlignedGFXTransfer_sub_801EA34(u32 src, u32 dest, u32 size) {
    queue_eight_word_transfer(src, dest, size);
}

#define DIGIT_COUNT       4    /* nibbles taken from the packed value */
#define DIGIT_NIBBLE_MASK 0xF  /* one digit per nibble */
#define TILE_BYTES        0x20 /* one 8x8 4bpp tile */
#define TILE_ROW_BYTES    0x80 /* VRAM offset from a digit's top tile to its bottom tile */

/* Queue the graphics for a four-digit number packed one digit per nibble.
 * Each digit is two tiles (top and bottom). The lowest digit goes at `dest`,
 * and each higher digit goes one tile to the left. */
void queue_four_digit_gfx(u32 dest, u32 packed_digits) {
    for (int i = 0; i < DIGIT_COUNT; i++) {
        /* ROM table of digit glyph graphics pointers */
        u32 glyph = fourDigitGlyphGfxTable_801FD90[(packed_digits & DIGIT_NIBBLE_MASK)];

        call_QueueEightWordAlignedGFXTransfer_sub_801EA34(glyph, dest, TILE_BYTES);
        call_QueueEightWordAlignedGFXTransfer_sub_801EA34(glyph + TILE_BYTES, dest + TILE_ROW_BYTES, TILE_BYTES);

        dest -= TILE_BYTES;
        packed_digits >>= 4;
    }
}

/* chip_queueFourDigitGlyphTransfers_801EA34(r1 = VRAM destination of the lowest digit, r4 = packed digits) */
Next chip_queueFourDigitGlyphTransfers_801EA34(void) {
    queue_four_digit_gfx(R1, R4);
    RETURN_TO_CALLER();
}

/* ── selectPlayerSide_801EA5A ── */
/* VRAM destinations of the two player sides. */
enum {
    PLAYER_1_VRAM_BASE = 0x6016E00,
    PLAYER_2_VRAM_BASE = 0x6017280,
};

/* The pair of guest addresses that belongs to one player side. */

/* Pick the RAM and VRAM bases of a player side: the second side's when the
 * side flag is 1, otherwise the first side's. */
PlayerSideBases select_player_side(const u32 *side_flag) {
    PlayerSideBases bases;
    if (*side_flag == 1) {
        bases.ram_base = A_eBattleState_PanelDamage;
        bases.vram_base = PLAYER_2_VRAM_BASE;
    } else {
        bases.ram_base = A_byte_203EDA0;
        bases.vram_base = PLAYER_1_VRAM_BASE;
    }
    return bases;
}

Next selectPlayerSide_801EA5A(void) {
    /* the side flag is a stack argument left by the caller */
    PlayerSideBases bases = select_player_side(G(u32, SP + 8));
    R2 = bases.ram_base;
    R3 = bases.vram_base;
    RETURN_TO_CALLER();
}

/* ── digits_capPairAt9999_801EAEC ── */

/* Cap both values at 9999, leaving negative values unchanged. */
CappedValues cap_four_digit_values(s32 first, s32 second) {
    const s32 limit = 9999;

    if (first > limit) {
        first = limit;
    }
    if (second > limit) {
        second = limit;
    }

    return (CappedValues){first, second, limit};
}

Next digits_capPairAt9999_801EAEC(void) {
    CappedValues result = cap_four_digit_values((s32)R1, (s32)R2);
    R1 = result.first;
    R2 = result.second;
    R3 = result.limit;
    RETURN_TO_CALLER();
}

/* ── battle_clearFlagBit16_801EB00 ── */
u32 clear_flag_bits(u32 clear_mask);

/* Event-flag style bit mask: bit 16 is the one this function clears. */
#define CLEARED_FLAG_BIT (1u << 16)

/* Clear bit 16 of the flag word at eStruct2035280+0x44; returns what the clearing routine returns. */
static u32 clear_flag_bit16(void) {
    return clear_flag_bits(CLEARED_FLAG_BIT);
}

/* battle_clearFlagBit16_801EB00() -> r0 = cleared mask, r1 = eStruct2035280, r2 = result of the clear */
Next battle_clearFlagBit16_801EB00(void) {
    R2 = clear_flag_bit16();
    R0 = CLEARED_FLAG_BIT;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── e_setFlagBit16 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

#define STRUCT2035280_FLAG_BIT16 (1u << 16)

/* Set flag bit 16 in eStruct2035280 and return the updated flag word. */
static u32 set_flag_bit16(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(STRUCT2035280_FLAG_BIT16);
}

/* e_setFlagBit16() -> r0 = bit mask, r1 = eStruct2035280 address, r2 = updated flag word; C clear */
Next e_setFlagBit16(void) {
    u32 flag_word = set_flag_bit16();
    R0 = STRUCT2035280_FLAG_BIT16;
    R1 = A_eStruct2035280;
    R2 = flag_word;
    cpu.c = 0; /* carry out of the original's 1 << 16; V is not written */
    RETURN_TO_CALLER();
}

/* ── submenu_refreshChipListLine ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer render_chip_list_entry(u32 value, u32 second_value, u32 chip_id,
                                                                       u32 list_pos, Rec_render_list_entry_chip *chip);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);

enum {
    CHIP_LINE_RECORD_SLOT = 20,      /* pointer to the line record, just past the banner table (pt_801EFD4) */
    CHIP_LINE_LIST_POS = 1,          /* list position the chip entry is rendered at */
    CHIP_LINE_INITIAL_UNK_07 = 0x3C, /* written to the line state after rendering */
    CHIP_LINE_REQUEST_BIT = 1 << 16  /* requested and then dispatched */
};

/* Loads the line's starting values from its ROM record, renders the list entry
 * for the chip, then requests and runs the matching battle setup routine.
 * Returns the value the chip renderer hands back to the caller. */
u32 refresh_chip_list_line(u32 chip_id, u32 value, u32 second_value) {
    const Rec_refresh_chip_list_line_recordPtr *record =
        ((Rec_refresh_chip_list_line_recordPtr *)battleBannerTable_801EF84[CHIP_LINE_RECORD_SLOT]);

    word_2036852 = record->unk_00;
    byte_2036858 = record->unk_02;

    /* The line state buffer is also the renderer's chip entry. */
    Rec_render_list_entry_chip *line = (Rec_render_list_entry_chip *)&unk_2036850;
    GfxQueueResult_QueueEightWordAlignedGFXTransfer queued =
        render_chip_list_entry(value, second_value, chip_id, CHIP_LINE_LIST_POS, line);
    line->unk_07 = CHIP_LINE_INITIAL_UNK_07;

    set_request_bits_eStruct2035280_SetRequestBits_801BECC(CHIP_LINE_REQUEST_BIT);
    run_selected_routines(CHIP_LINE_REQUEST_BIT);

    return queued.count_address_or_queue_word;
}

/* submenu_refreshChipListLine (0x0801EB18): thin adapter. */
Next submenu_refreshChipListLine(void) {
    u32 held_a = R4, held_b = R5, held_c = R6, held_d = R7;
    R3 = refresh_chip_list_line(R0, R1, R2);
    R4 = held_a;
    R5 = held_b;
    R6 = held_c;
    R7 = held_d;
    RETURN_TO_CALLER();
}

/* ── battle_drawTilesTwiceAndClearFlag40000_801EB50 ── */
/*
 * battle_drawTilesTwiceAndClearFlag40000_801EB50: Proposed name: battle_clearBgTileRegionAndFlag_801EB50. Clears a background tile region twice
 * with the tile drawing routine, then clears the 0x40000 redraw flag bit.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801EB50-0801EB7C THUMB, bn6f asm00_2.s:34871). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EB50_typed) */
static Next L_battle_drawTilesTwiceAndClearFlag40000_801EB50(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.c = c;                                                                                                     \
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
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EB50:;
    /* 0801EB50: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0801EB52: mov r0, #0 */
    r0 = 0;
    /* 0801EB54: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801EB56: mov r2, #3 */
    r2 = 3;
    /* 0801EB58: mov r3, #0 */
    r3 = 0;
    /* 0801EB5A: mov r4, #0x1e */
    r4 = 0x1E;
    /* 0801EB5C: mov r5, #2 */
    r5 = 2;
    /* 0801EB5E: bl call_sub_3005EBA */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x801EB62 | 1u;
        CALL_LEAF(call_sub_3005EBA, 0x801EB62);
        lr = LR;
        RET_ASSERT(0x801EB62);
    }
    /* 0801EB62: mov r0, #0 */
    r0 = 0;
    /* 0801EB64: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801EB66: mov r2, #0 */
    r2 = 0;
    /* 0801EB68: mov r3, #0 */
    r3 = 0;
    /* 0801EB6A: mov r4, #0x1e */
    r4 = 0x1E;
    /* 0801EB6C: mov r5, #2 */
    r5 = 2;
    /* 0801EB6E: bl call_sub_3005EBA */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x801EB72 | 1u;
        CALL_LEAF(call_sub_3005EBA, 0x801EB72);
        r4 = R4;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x801EB72);
    }
    /* 0801EB72: mov r0, #1 */
    r0 = 1;
    /* 0801EB74: lsl r0, r0, #0x12 */
    {
        u32 t = (r0 << 18);
        c = ((r0 >> 14) & 1);
        r0 = t;
    }
    /* 0801EB76: bl flags_clearBits_20352C4_801BEC2 */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5) LR = (u32)0x801EB7A | 1u;
        CALL_LEAF(flags_clearBits_20352C4_801BEC2, 0x801EB7A);
        SYNC_CHECK(0x801EB7A, R3, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801EB7A);
    }
    /* 0801EB7A: pop {r4,r5,pc} */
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
static u32 sub_801EB50_typed(void) {
    u32 return_address = LR;
    run(L_battle_drawTilesTwiceAndClearFlag40000_801EB50);
    LR = return_address;
    return R0;
}

/*
 * battle_drawTilesTwiceAndClearFlag40000_801EB50() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_drawTilesTwiceAndClearFlag40000_801EB50(void) {
    R0 = sub_801EB50_typed();
    return DONE;
}

/* ── ow_patchBackgroundStrip ── */
/*
 * ow_patchBackgroundStrip: Draws a fixed 30x2 tile strip (tile block 3) into the background map at (0,0x12) and
 * sets the matching bit 18 in the area flags word, marking that region changed.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801EB7C-0801EB9C THUMB, bn6f asm00_2.s:34897). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ow_patchBackgroundStrip_typed) */
static Next L_ow_patchBackgroundStrip(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.c = c;                                                                                                     \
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
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EB7C:;
    /* 0801EB7C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801EB7E: mov r0, #0 */
    r0 = 0;
    /* 0801EB80: mov r1, #0x12 */
    r1 = 0x12;
    /* 0801EB82: mov r2, #3 */
    r2 = 3;
    /* 0801EB84: ldr r3, off_801EB98 // =owBgTilemapStrip30x2_801EE98 */
    r3 = A_owBgTilemapStrip30x2_801EE98;
    /* 0801EB86: mov r4, #0x1e */
    r4 = 0x1E;
    /* 0801EB88: mov r5, #2 */
    r5 = 2;
    /* 0801EB8A: bl CopyBackgroundTiles // (j: u32, i: u32, which_tile_block_32x32: u32, tile_ids: *const u16, j_size: u32, i_size: u32 ) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R5 = r5;
        LR = (u32)0x801EB8E | 1u;
        CALL_LEAF(CopyBackgroundTiles, 0x801EB8E);
        r3 = R3;
        r4 = R4;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x801EB8E);
    }
    /* 0801EB8E: mov r0, #1 */
    r0 = 1;
    /* 0801EB90: lsl r0, r0, #0x12 */
    {
        u32 t = (r0 << 18);
        c = ((r0 >> 14) & 1);
        r0 = t;
    }
    /* 0801EB92: bl flagSetBits_eStruct2035280_801BEB8 */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5) LR = (u32)0x801EB96 | 1u;
        CALL_LEAF(flagSetBits_eStruct2035280_801BEB8, 0x801EB96);
        SYNC_CHECK(0x801EB96, R3, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801EB96);
    }
    /* 0801EB96: pop {pc} */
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
static u32 ow_patchBackgroundStrip_typed(void) {
    u32 return_address = LR;
    run(L_ow_patchBackgroundStrip);
    LR = return_address;
    return R0;
}

/*
 * ow_patchBackgroundStrip() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next ow_patchBackgroundStrip(void) {
    R0 = ow_patchBackgroundStrip_typed();
    return DONE;
}

/* ── battle_queueGfxRunSetupBit18_801EB9C ── */
/*
 * battle_queueGfxRunSetupBit18_801EB9C: Proposed name: battle_loadPaletteAndDispatchSetup_801EB9C. Copies 32 bytes of graphics into a
 * work buffer, sets the 0x40000 request bit, runs its battle setup routine, and resets a state byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801EB9C-0801EBC8
 * THUMB, bn6f asm00_2.s:34923). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EB9C_typed) */
static Next L_battle_queueGfxRunSetupBit18_801EB9C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.c = c;                                                                                                     \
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
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, lr = LR, c = cpu.c;
    /* 0801EB9C: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 0801EB9E: ldr r0, off_801EBC0 // =gfxData_86EA92C */
    r0 = A_gfxData_86EA92C;
    /* 0801EBA0: ldr r1, off_801EBC4 // =unk_3001AC0 */
    r1 = A_unk_3001AC0;
    /* 0801EBA2: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801EBA4: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801EBA8 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801EBA8);
        SYNC_CHECK(0x801EBA8, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x801EBA8);
    }
    /* 0801EBA8: mov r0, #1 */
    r0 = 1;
    /* 0801EBAA: lsl r0, r0, #0x12 */
    {
        u32 t = (r0 << 18);
        c = ((r0 >> 14) & 1);
        r0 = t;
    }
    /* 0801EBAC: bl eStruct2035280_SetRequestBits_801BECC */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x801EBB0 | 1u;
        CALL_LEAF(eStruct2035280_SetRequestBits_801BECC, 0x801EBB0);
        SYNC_CHECK(0x801EBB0, R4, R6, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801EBB0);
    }
    /* 0801EBB0: mov r0, #1 */
    r0 = 1;
    /* 0801EBB2: lsl r0, r0, #0x12 */
    r0 = (r0 << 18);
    /* 0801EBB4: bl dispatch_801DA48 */
    {
        R0 = r0;
        SYNC_SNAP(R6, R7) LR = (u32)0x801EBB8 | 1u;
        CALL_LEAF(dispatch_801DA48, 0x801EBB8);
        SYNC_CHECK(0x801EBB8, R6, R7);
        lr = LR;
        RET_ASSERT(0x801EBB8);
    }
    /* 0801EBB8: mov r0, #0 */
    r0 = 0;
    /* 0801EBBA: ldr r1, off_801ECB0 // =eStruct2035280 */
    r1 = A_eStruct2035280;
    /* 0801EBBC: strb r0, [r1,#0x1a] // (byte_203529A - 0x2035280) */
    ST8(r1 + 0x1A, r0);
    /* 0801EBBE: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_801EB9C_typed(void) {
    u32 return_address = LR;
    run(L_battle_queueGfxRunSetupBit18_801EB9C);
    LR = return_address;
}

/*
 * battle_queueGfxRunSetupBit18_801EB9C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_queueGfxRunSetupBit18_801EB9C(void) {
    sub_801EB9C_typed();
    return DONE;
}

/* ── battle_setByte1AClearHalf30_801EBC8 ── */
/*
 * battle_setByte1AClearHalf30_801EBC8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801EBC8-0801EBD2
 * THUMB, bn6f asm00_2.s:34949). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EBC8_typed) */
static Next L_battle_setByte1AClearHalf30_801EBC8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0801EBC8: ldr r1, off_801ECB0 // =eStruct2035280 */
    r1 = A_eStruct2035280;
    /* 0801EBCA: strb r0, [r1,#0x1a] // (byte_203529A - 0x2035280) */
    ST8(r1 + 0x1A, r0);
    /* 0801EBCC: mov r0, #0 */
    r0 = 0;
    /* 0801EBCE: strh r0, [r1,#0x30] // (word_20352B0 - 0x2035280) */
    ST16(r1 + 0x30, r0);
    /* 0801EBD0: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_801EBC8_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_setByte1AClearHalf30_801EBC8);
    LR = return_address;
}

/*
 * battle_setByte1AClearHalf30_801EBC8(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setByte1AClearHalf30_801EBC8(void) {
    sub_801EBC8_typed(R0);
    return DONE;
}

/* ── battle_clearFlagBit19_801EBD2 ── */
u32 clear_flag_bits(u32 clear_mask);

enum { BATTLE_FLAG_19_MASK = 1u << 19 };

/* Clear bit 19 of the battle flag word; returns what clearing the bit yields. */
static u32 clear_battle_flag_19(void) {
    return clear_flag_bits(BATTLE_FLAG_19_MASK);
}

Next battle_clearFlagBit19_801EBD2(void) {
    R2 = clear_battle_flag_19();
    R0 = BATTLE_FLAG_19_MASK;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_queueGfxAndSetFlagBit19_801EBDE ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum {
    SPRITE_GFX_VRAM_DEST = 0x06017800, /* sprite tile slot in VRAM */
    SPRITE_GFX_SIZE = 0x100,           /* bytes to copy */
    SPRITE_GFX_FLAG_SHIFT = 19         /* battle flag bit set once the graphics are queued */
};

typedef struct {
    GfxQueueResult_QueueEightWordAlignedGFXTransfer transfer; /* what the transfer queue hands back */
    u32 flag_bit;                                             /* the bit that was set */
    u32 flag_word;                                            /* the battle flag word after setting it */
} QueueSpriteGraphicsResult;

/* Queue the sprite graphics for VRAM and set their corresponding flag. */
static QueueSpriteGraphicsResult queue_sprite_graphics(void) {
    QueueSpriteGraphicsResult result;

    result.transfer = queue_eight_word_transfer(A_gfxData_86E97CC, SPRITE_GFX_VRAM_DEST, SPRITE_GFX_SIZE);
    result.flag_bit = 1u << SPRITE_GFX_FLAG_SHIFT;
    result.flag_word = set_status_bits_flagSetBits_eStruct2035280_801BEB8(result.flag_bit);
    return result;
}

Next battle_queueGfxAndSetFlagBit19_801EBDE(void) {
    QueueSpriteGraphicsResult result = queue_sprite_graphics();
    R0 = result.flag_bit;
    R1 = A_eStruct2035280;
    R2 = result.flag_word;
    R3 = result.transfer.count_address_or_queue_word;
    RETURN_TO_CALLER();
}

/* ── battle_clearFlagBit21_801EC2C ── */
u32 clear_flag_bits(u32 clear_mask);

#define FLAG_BIT_21 (1u << 21)

/* Clear bit 21 in the battle flag word of eStruct2035280.
 * Returns what clear_flag_bits returns. */
static u32 clear_flag_bit_21(void) {
    return clear_flag_bits(FLAG_BIT_21);
}

/* battle_clearFlagBit21_801EC2C() -> r0, r1, r2 as left by the flag-clearing call */
Next battle_clearFlagBit21_801EC2C(void) {
    R2 = clear_flag_bit_21();
    R0 = FLAG_BIT_21;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_setSceneFlagBit21_801EC38 ── */
u32 set_status_bits_flagSetBits_eStruct2035280_801BEB8(u32 flag_bits);

enum { BATTLE_SCENE_FLAG_BIT21 = 1u << 21 };

/* Set bit 21 in the battle state flag word and return the updated word. */
static u32 set_battle_scene_flag_bit21(void) {
    return set_status_bits_flagSetBits_eStruct2035280_801BEB8(BATTLE_SCENE_FLAG_BIT21);
}

Next battle_setSceneFlagBit21_801EC38(void) {
    R2 = set_battle_scene_flag_bit21();
    R0 = BATTLE_SCENE_FLAG_BIT21;
    R1 = A_eStruct2035280;
    RETURN_TO_CALLER();
}

/* ── battle_hudQueueGfxLoadAndStartTimer ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
void run_selected_routines(u32 mask);

enum {
    HUD_TILES_VRAM_DEST = 0x06016D00,
    HUD_TILES_SIZE = 0xC0,
    HUD_WORK_DATA_SIZE = 0x20,
    HUD_REQUEST_BIT = 21,
    HUD_TIMER_FRAMES = 60
};

/* eStruct2035280, layout as this function uses it: the HUD request timer. */
typedef struct {
    u8 pad_00[0x1B];
    u8 HudTimer;
} BattleHudTimerRecord;

void queue_battle_hud_gfx_and_start_timer(void) {
    const u32 hud_request = 1u << HUD_REQUEST_BIT;

    /* Queue the HUD tiles and supporting graphics data. */
    queue_eight_word_transfer(A_battleHudGfxTiles, HUD_TILES_VRAM_DEST, HUD_TILES_SIZE);
    queue_eight_word_transfer(A_gfxData_86E9A0C, A_gfxDecompressWorkBuffer, HUD_WORK_DATA_SIZE);

    /* Activate the HUD request and start its timer. */
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(hud_request);
    run_selected_routines(hud_request);
    ((BattleHudTimerRecord *)&eStruct2035280)->HudTimer = HUD_TIMER_FRAMES;
}

Next battle_hudQueueGfxLoadAndStartTimer(void) {
    u32 saved_value = R4;
    queue_battle_hud_gfx_and_start_timer();
    R4 = saved_value;
    RETURN_TO_CALLER();
}

/* ── battle_clearFlagBit22_801EC84 ── */
/*
 * battle_clearFlagBit22_801EC84: Proposed name: battle_hudClearRefreshFlagBit22_801EC84. Clears battle flag bit 22 so the HUD
 * refresh request it stands for is marked as done.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801EC84-0801EC90 THUMB, bn6f asm00_2.s:35070). Contract: inputs lr; outputs nz c r0 r1 r2 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801EC84_typed) */
static Next L_battle_clearFlagBit22_801EC84(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EC84:;
    /* 0801EC84: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0801EC86: mov r0, #1 */
    r0 = 1;
    /* 0801EC88: lsl r0, r0, #0x16 */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 0801EC8A: bl flags_clearBits_20352C4_801BEC2 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x801EC8E | 1u;
        CALL_LEAF(flags_clearBits_20352C4_801BEC2, 0x801EC8E);
        SYNC_CHECK(0x801EC8E, R4, R5);
        lr = LR;
        RET_ASSERT(0x801EC8E);
    }
    /* 0801EC8E: pop {r4,r5,pc} */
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
static u32 sub_801EC84_typed(void) {
    u32 return_address = LR;
    run(L_battle_clearFlagBit22_801EC84);
    LR = return_address;
    return R0;
}

/*
 * battle_clearFlagBit22_801EC84() -> r0. The other results its contract lists (nz c r1 r2 r4 r5 lr) stay in the guest registers
 * as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_clearFlagBit22_801EC84(void) {
    R0 = sub_801EC84_typed();
    return DONE;
}

/* ── e_requestPaletteLoad ── */
/*
 * e_requestPaletteLoad: Queues a 32-byte palette for copy into an IWRAM buffer and sets a flag word bit to
 * trigger the actual upload.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801EC90-0801FE00 THUMB, bn6f asm00_2.s:35082). Contract: inputs lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is e_requestPaletteLoad_typed) */
static Next L_e_requestPaletteLoad(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, lr = LR, c = cpu.c;
L_0801EC90:;
    /* 0801EC90: push {r4,r5,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, lr);
    }
    /* 0801EC92: ldr r0, off_801ECA8 // =gfxData_86E9A0C */
    r0 = A_gfxData_86E9A0C;
    /* 0801EC94: ldr r1, off_801ECAC // =byte_30016D0 */
    r1 = A_byte_30016D0;
    /* 0801EC96: mov r2, #0x20 */
    r2 = 0x20;
    /* 0801EC98: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5) LR = (u32)0x801EC9C | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x801EC9C);
        SYNC_CHECK(0x801EC9C, R4, R5);
        lr = LR;
        RET_ASSERT(0x801EC9C);
    }
    /* 0801EC9C: mov r0, #1 */
    r0 = 1;
    /* 0801EC9E: lsl r0, r0, #0x16 */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 0801ECA0: bl flagSetBits_eStruct2035280_801BEB8 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5) LR = (u32)0x801ECA4 | 1u;
        CALL_LEAF(flagSetBits_eStruct2035280_801BEB8, 0x801ECA4);
        SYNC_CHECK(0x801ECA4, R4, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801ECA4);
    }
    /* 0801ECA4: pop {r4,r5,pc} */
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
static u32 e_requestPaletteLoad_typed(void) {
    u32 return_address = LR;
    run(L_e_requestPaletteLoad);
    LR = return_address;
    return R0;
}

/*
 * e_requestPaletteLoad() -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next e_requestPaletteLoad(void) {
    R0 = e_requestPaletteLoad_typed();
    return DONE;
}
