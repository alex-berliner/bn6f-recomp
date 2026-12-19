/*
 * asm00_2_8012BA2.c: readable functions of bn6f asm00_2.s, 0x08012BA2-0x0801728E, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_decidePowerAttack_8012BA2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_decidePowerAttack_8012BA2;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_decidePowerAttack_8012BA2 call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_decidePowerAttack_8012BA2(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_decidePowerAttack_8012BA2){ R0, R1, R6 };
}

typedef struct { u32 r0; } call_getChip8021DA8_result_ai_decidePowerAttack_8012BA2;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_ai_decidePowerAttack_8012BA2 call_getChip8021DA8_ai_decidePowerAttack_8012BA2(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_ai_decidePowerAttack_8012BA2){ R0 };
}

typedef struct {
    bool usePowerAttack;
    u32 chipFlagMask;
} PowerAttackDecision;

static PowerAttackDecision decide_power_attack(u32 chipId, bool skipButtonCheck,
                                                BattleObject *battleObject, u32 chipFlagMask) {
    PowerAttackDecision decision = { false, chipFlagMask };

    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_decidePowerAttack_8012BA2(0x29, (u32)(uintptr_t)battleObject).r0 != 0xB)
        return decision;

    /* Check whether this chip supports the power attack. */
    u32 chip = call_getChip8021DA8_ai_decidePowerAttack_8012BA2(chipId).r0;
    u8 flags = LD8(chip + 9);

    decision.chipFlagMask = 2;
    if (!(flags & 2))
        return decision;

    decision.chipFlagMask = 1;
    if ((flags & 1) || LD8(chip + 6) != 5)
        return decision;

    if (!skipButtonCheck) {
        AIData *ai = G(AIData, battleObject->AIDataPtr);
        if (ai->PwrAtkState != 2 ||
            ai->PwrAtkButton != 1)
            return decision;
    }

    decision.usePowerAttack = true;
    return decision;
}

Next ai_decidePowerAttack_8012BA2(void) {
    u32 savedR6 = R6;
    PowerAttackDecision decision = decide_power_attack(R0, R1 != 0, G(BattleObject, R5), R2);
    R0 = decision.usePowerAttack;
    R2 = decision.chipFlagMask;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── sub_8012C34 ── */
/* Selector bits and the control-value bits they set. */
enum {
    LAYER_SELECT_FIRST_BIT = 0x2,    /* selector bit 1 */
    LAYER_SELECT_SECOND_BIT = 0x4,   /* selector bit 2 */
    LAYER_ENABLE_FIRST_FLAG = 0x4000,
    LAYER_ENABLE_SECOND_FLAG = 0x2000,
};

/* Set BG layer enable bits in the control value from the selector:
 * bit 1 of selector sets 0x4000, bit 2 of selector sets 0x2000.
 * Returns the updated value. */
static u32 apply_layer_enable_bits(u32 value, u32 selector) {
    if (selector & LAYER_SELECT_FIRST_BIT)
        value |= LAYER_ENABLE_FIRST_FLAG;
    if (selector & LAYER_SELECT_SECOND_BIT)
        value |= LAYER_ENABLE_SECOND_FLAG;
    return value;
}

/* sub_8012C34(r0 = value, r1 = selector) -> r0, r3 = 4 (the original always leaves r3 = 4) */
Next sub_8012C34(void) {
    R0 = apply_layer_enable_bits(R0, R1);
    R3 = 4;
    RETURN_TO_CALLER();
}

/* ── battle_orChipCrossNaviFlag_8012C4A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ R0 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_orChipCrossNaviFlag_8012C4A;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_orChipCrossNaviFlag_8012C4A call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_orChipCrossNaviFlag_8012C4A(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_orChipCrossNaviFlag_8012C4A){ R0, R6 };
}

/* Chip data field offsets and flag bits used by this function. */
#define CHIP_OFFSET_FLAGS      9     /* byte: bit 1 must be set, bit 0 must be clear */
#define CHIP_OFFSET_CODE       6     /* byte: must equal 0x0A */
#define CHIP_FLAG_REQUIRED     0x02
#define CHIP_FLAG_EXCLUDED     0x01
#define CHIP_CODE_CROSS_NAVI   0x0A
#define NAVI_STAT_CROSS_ID     0x2C  /* stat index passed to the alliance lookup */
#define ALLIANCE_CODE_A        4
#define ALLIANCE_CODE_B        0x10
#define CROSS_NAVI_FLAG        0x1000

/* Adds CROSS_NAVI_FLAG to navi_flags when the chip is a cross-navi chip
 * whose owner belongs to an accepted alliance. Otherwise returns navi_flags
 * unchanged. */
static u32 or_cross_navi_flag(u32 chip_id, u32 navi_flags, u32 battle_object) {
    u32 chip = call_getChip8021DA8(chip_id).r0;

    u32 chip_flags = LD8(chip + CHIP_OFFSET_FLAGS);
    if ((chip_flags & CHIP_FLAG_REQUIRED) == 0)
        return navi_flags;
    if ((chip_flags & CHIP_FLAG_EXCLUDED) != 0)
        return navi_flags;

    if (LD8(chip + CHIP_OFFSET_CODE) != CHIP_CODE_CROSS_NAVI)
        return navi_flags;

    u32 alliance = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_orChipCrossNaviFlag_8012C4A(
                       NAVI_STAT_CROSS_ID, battle_object).r0;
    if (alliance == ALLIANCE_CODE_A || alliance == ALLIANCE_CODE_B)
        return navi_flags | CROSS_NAVI_FLAG;

    return navi_flags;
}

/* battle_orChipCrossNaviFlag_8012C4A(r0 = chip id, r1 = navi flags, r5 = battle object)
 * -> r0 = resulting flags.
 * The original saves r4 on entry and restores it with pop {r4,pc}, so r4 leaves
 * unchanged; the adapter therefore does not write R4. r6 is left by the callee. */
Next battle_orChipCrossNaviFlag_8012C4A(void) {
    R0 = or_cross_navi_flag(R0, R1, R5);
    RETURN_TO_CALLER();
}

/* ── battle_getNaviTypeFamilyConstant_8012C7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 stat_byte; u32 aux_result; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviTypeFamilyConstant_8012C7C;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviTypeFamilyConstant_8012C7C call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_getNaviTypeFamilyConstant_8012C7C(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviTypeFamilyConstant_8012C7C){ R0, R6 };
}

/* Offset of the navi-type byte in the battle object's alliance stats. */
enum { NAVI_TYPE_STAT_OFFSET = 0x2C };
/* Family constants returned for the two navi-type families. */
enum { FAMILY_CONSTANT_LARGE = 0x4000, FAMILY_CONSTANT_SMALL = 0x28 };
/* Navi-type IDs that belong to each family (two IDs per family). */
enum {
    LARGE_FAMILY_TYPE_FIRST = 2,
    LARGE_FAMILY_TYPE_SECOND = 0xE,
    SMALL_FAMILY_TYPE_FIRST = 3,
    SMALL_FAMILY_TYPE_SECOND = 0xF,
};

/* Family constant for a Navi's alliance-type stat byte (offset NAVI_TYPE_STAT_OFFSET of the battle object).
 * Navi types in the large family give FAMILY_CONSTANT_LARGE, types in the small family give
 * FAMILY_CONSTANT_SMALL, anything else gives 0. The 0 result is also returned when family_requested is zero. */
static u32 navi_family_constant(u32 family_requested, u32 battle_object) {
    u32 navi_type = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_getNaviTypeFamilyConstant_8012C7C(NAVI_TYPE_STAT_OFFSET, battle_object).stat_byte;

    /* large family: navi type ids 2 and 0xE */
    if (navi_type == LARGE_FAMILY_TYPE_FIRST || navi_type == LARGE_FAMILY_TYPE_SECOND)
        return family_requested != 0 ? FAMILY_CONSTANT_LARGE : 0;

    /* small family: navi type ids 3 and 0xF */
    if (navi_type == SMALL_FAMILY_TYPE_FIRST || navi_type == SMALL_FAMILY_TYPE_SECOND)
        return family_requested != 0 ? FAMILY_CONSTANT_SMALL : 0;

    return 0;
}

/* battle_getNaviTypeFamilyConstant_8012C7C(r0 = first_arg, r5 = battle_object) -> r0 */
Next battle_getNaviTypeFamilyConstant_8012C7C(void) {
    R0 = navi_family_constant(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtkHitEnemies ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_object_getEnemyByNameRange_result;
/* register form: generated wrapper: object_getEnemyByNameRange has no typed C interface yet */
static inline call_object_getEnemyByNameRange_result call_object_getEnemyByNameRange(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_getEnemyByNameRange);
    return (call_object_getEnemyByNameRange_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r3, r5, r6; } call_battle_sortPanelCoords_result;
/* register form: generated wrapper: battle_sortPanelCoords has no typed C interface yet */
static inline call_battle_sortPanelCoords_result call_battle_sortPanelCoords(u32 r0, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_sortPanelCoords);
    return (call_battle_sortPanelCoords_result){ R3, R5, R6 };
}

typedef struct { u32 r0, r4, r5; } call_battle_beastPwrAtk_addScaledBase_8012642_result;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result call_battle_beastPwrAtk_addScaledBase_8012642(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result){ R0, R4, R5 };
}

typedef struct { u32 r3, r4, r5; } call_sub_80C7F20_result;
/* register form: generated wrapper: battleObject_spawnType3OnPanel_80C7F20 has no typed C interface yet */
static inline call_sub_80C7F20_result call_sub_80C7F20(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battleObject_spawnType3OnPanel_80C7F20);
    return (call_sub_80C7F20_result){ R3, R4, R5 };
}

typedef struct { u32 r2; } call_camera_initShakeEffect_80302a8_result;
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline call_camera_initShakeEffect_80302a8_result call_camera_initShakeEffect_80302a8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
    return (call_camera_initShakeEffect_80302a8_result){ R2 };
}

enum {
    PANEL_LIST_OFFSET   = 0x10,      /* in the stack buffer: sorted panel coordinates, one byte each,
                                        after the list of up to 4 enemy pointers */
    HIT_BUFFER_SIZE     = 0x14,
    SAVED_REGS_SIZE_battle_beastPwrAtkHitEnemies     = 0x10,      /* the original's push {r4,r6,r7,lr} sits above the buffer */
    PANELS_TO_HIT       = 3,
    BEAST_ATTACK_PARAMS = 0x8A << 16 /* upper half of the attack's damage word */
};

/* Beast-mode power attack: collect the opposing enemies, sort the panels they
 * stand on, spawn a hit on three of those panels and shake the camera.
 * `buffer` is the guest address of a HIT_BUFFER_SIZE byte stack buffer.
 * r0 and r5 are left as the last callee leaves them. */
static void beast_power_attack_hit_enemies(u32 buffer, u32 object_addr, u32 entry_r4, u32 entry_r7) {
    BattleObject *object = G(BattleObject, object_addr);
    /* Gather enemies from two name ranges into one list. */
    call_object_getEnemyByNameRange_result first = call_object_getEnemyByNameRange(
        buffer, 0, 0xBA, object->Alliance ^ 1,
        entry_r4, object_addr, buffer, entry_r7);
    call_object_getEnemyByNameRange_result second = call_object_getEnemyByNameRange(
        first.r6 + first.r0 * 4, 0x100, 0x1C3, LD8(first.r5 + oBattleObject_Alliance) ^ 1,
        first.r0, first.r5, first.r6, first.r7);

    u32 enemy_count = second.r4 + second.r0;
    if (enemy_count == 0)
        return;

    call_battle_sortPanelCoords_result sorted = call_battle_sortPanelCoords(
        second.r6 + PANEL_LIST_OFFSET, enemy_count, second.r5, second.r6);

    u32 user = sorted.r5;
    u32 spawn_r3 = sorted.r3; /* carried from one spawn into the next */
    u32 cursor = sorted.r6 + PANEL_LIST_OFFSET;
    u32 remaining = PANELS_TO_HIT;
    do {
        u32 coords = LD8(cursor);
        u32 panel_x = coords & 7;
        u32 panel_y = coords >> 4;

        call_battle_beastPwrAtk_addScaledBase_8012642_result damage =
            call_battle_beastPwrAtk_addScaledBase_8012642(0x1E, 0x14, user);
        call_sub_80C7F20_result spawned = call_sub_80C7F20(
            panel_x, panel_y, 0x10, spawn_r3,
            remaining, damage.r5, BEAST_ATTACK_PARAMS | damage.r0, 0);

        spawn_r3 = spawned.r3;
        user = spawned.r5;
        cursor++;
        remaining = spawned.r4 - 1;
    } while (remaining != 0);

    call_camera_initShakeEffect_80302a8(2, 0x14);
}

/* battle_beastPwrAtkHitEnemies(r5 = attacking battle object) */
/* register form: the enemy and panel lists live in a guest stack buffer passed to callees */
Next battle_beastPwrAtkHitEnemies(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    SP -= SAVED_REGS_SIZE_battle_beastPwrAtkHitEnemies + HIT_BUFFER_SIZE;
    beast_power_attack_hit_enemies(SP, R5, saved_r4, saved_r7);
    SP += SAVED_REGS_SIZE_battle_beastPwrAtkHitEnemies + HIT_BUFFER_SIZE;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_sortPanelCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sortThreeEntries_result;
/* register form: generated wrapper: sortThreeEntries has no typed C interface yet */
static inline call_sortThreeEntries_result call_sortThreeEntries(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sortThreeEntries);
    return (call_sortThreeEntries_result){ R3 };
}

/* Pack the panel position of each of `count` battle objects into a byte list
 * (Y in the high nibble, X in the low one), pad the list to three entries and
 * sort it. `objects` points to an array of battle object pointers. */
static void sort_panel_coords(u32 coords, u32 count, u32 r5, u32 objects) {
    u32 out = coords;
    u32 remaining = count;

    ST32(coords, 0);
    do {
        BattleObject *object = G(BattleObject, LD32(objects));
        u32 panelX = object->PanelX;
        u32 panelY = object->PanelY;
        ST8(out, panelX | (panelY << 4));
        out++;
        objects += 4;
        remaining--;
    } while (remaining != 0);

    /* Step back to the start of the list, repeating the last entry into any unused slots */
    if (count == 3) {
        out -= 3;
    } else if (count == 2) {
        out -= 2;
        u32 last = LD8(out + 1);
        ST8(out + 2, last);
    } else {
        out -= 1;
        u32 last = LD8(out);
        ST8(out + 1, last);
        ST8(out + 2, last);
    }

    call_sortThreeEntries(r5, out);
}

/* battle_sortPanelCoords(r0 = coord buffer, r4 = object count, r5, r6 = object pointer list)
 * -> r3 (0, or whatever sortThreeEntries leaves there); r5, r6 and r7 unchanged */
Next battle_sortPanelCoords(void) {
    u32 savedR7 = R7;
    R3 = 0; /* the original's loop counter has run down to 0 when the sort starts */
    sort_panel_coords(R0, R4, R5, R6);
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sortThreeEntries ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 reservedPanel, record; } call_object_transferPanelReserve_result;
/* register form: generated wrapper: object_transferPanelReserve has no typed C interface yet */
static inline call_object_transferPanelReserve_result call_object_transferPanelReserve(u32 r0, u32 r1, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_transferPanelReserve);
    return (call_object_transferPanelReserve_result){ R3, R7 };
}

/* Entries of the three-entry list being sorted. */
enum {
    ENTRY_FIRST = 0,
    ENTRY_SECOND = 1,
    ENTRY_THIRD = 2
};

/* Reserve three panels for a transfer: (first, second), (first, third) and (second, third).
 * The record is carried from each reservation into the next.
 * Returns the acting object, which the reservations leave unchanged. */
static u32 reserve_three_panels(u32 object, u32 record) {
    record = call_object_transferPanelReserve(ENTRY_FIRST, ENTRY_SECOND, object, record).record;
    record = call_object_transferPanelReserve(ENTRY_FIRST, ENTRY_THIRD, object, record).record;
    call_object_transferPanelReserve(ENTRY_SECOND, ENTRY_THIRD, object, record);
    return object;
}

/* sortThreeEntries(r5 = object, r7 = record) -> r5 (object, unchanged), r3 (from the last callee) */
Next sortThreeEntries(void) {
    R5 = reserve_three_panels(R5, R7);
    RETURN_TO_CALLER();
}

/* ── object_transferPanelReserve ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 reserved, flagged; } call_object_reservePanel_result_object_transferPanelReserve;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_object_transferPanelReserve call_object_reservePanel_object_transferPanelReserve(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_object_transferPanelReserve){ R0, R1 };
}

u32 query_alliance_panels(u32 object);
typedef struct { u32 packed_panel; u32 object; } call_sub_8012DB8_result;
/* generated wrapper: battle_pickRandomAlliancePanel_8012DB8 calls its typed function query_alliance_panels directly (C values, no guest registers) */
static inline call_sub_8012DB8_result call_sub_8012DB8(u32 object) {
    u32 result = query_alliance_panels(object);
    return (call_sub_8012DB8_result){ result, object };
}

typedef struct { u32 result; } call_object_removePanelReserve_result_object_transferPanelReserve;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_object_transferPanelReserve call_object_removePanelReserve_object_transferPanelReserve(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_object_transferPanelReserve){ R3 };
}

/* A packed panel position: X in the low 3 bits, Y in the high nibble. */
#define PANEL_X(packed) ((packed) & 7)
#define PANEL_Y(packed) ((packed) >> 4)

/* If the two panel slots of the record hold the same position, reserve that
 * panel, put the position picked for the object's alliance into the second slot, then
 * remove the reservation for the position in the first slot.
 * Does nothing if the two slots differ.
 * Returns the object as the panel picker leaves it (unchanged if nothing was done). */
static u32 transfer_panel_reserve(u8 *record, u32 first_slot, u32 second_slot, u32 object) {
    u32 panel = record[first_slot];
    if (panel != record[second_slot])
        return object;

    call_object_reservePanel_object_transferPanelReserve(PANEL_X(panel), PANEL_Y(panel), object);
    call_sub_8012DB8_result picked = call_sub_8012DB8(object);
    record[second_slot] = picked.packed_panel;

    /* read again: the slot is reloaded after the store above */
    panel = record[first_slot];
    call_object_removePanelReserve_object_transferPanelReserve(PANEL_X(panel), PANEL_Y(panel), object);
    return picked.object;
}

/* object_transferPanelReserve(r0 = first slot offset, r1 = second slot offset,
 *                             r5 = battle object, r7 = record)
 * r3 is left as object_removePanelReserve leaves it; r7 is unchanged. */
Next object_transferPanelReserve(void) {
    R5 = transfer_panel_reserve(G(u8, R7), R0, R1, R5);
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomAlliancePanel_8012DB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 param_word, args_ptr; } call_GetAllianceDependentPanelParamArgs_result;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result call_GetAllianceDependentPanelParamArgs(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result){ R2, R3 };
}

/* panel_x and panel_y are the packed panel coordinates; extra_a..extra_c are
 * values sub_8015C94 leaves in registers that this part does not use. */
typedef struct { u32 panel_x, panel_y, extra_a, extra_b, extra_c; } call_sub_8015C94_result;
/* register form: generated wrapper: sub_8015C94 has no typed C interface yet */
static inline call_sub_8015C94_result call_sub_8015C94(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_8015C94);
    return (call_sub_8015C94_result){ R0, R1, R4, R6, R7 };
}

/* Run the random panel picker with the panel parameters that suit this object's
 * alliance (taken from the table at byte_8012DD4).
 * Returns 0 if no panel was picked (panel_x is 0), otherwise panel_x combined with
 * panel_y shifted up by 4 bits. `object` is the battle object. */
u32 query_alliance_panels(u32 object) {
    call_GetAllianceDependentPanelParamArgs_result params =
        call_GetAllianceDependentPanelParamArgs(A_byte_8012DD4, object);
    call_sub_8015C94_result picked =
        call_sub_8015C94(params.param_word, params.args_ptr, object);

    if (picked.panel_x == 0)
        return 0;
    return picked.panel_x | (picked.panel_y << 4);
}

/* battle_pickRandomAlliancePanel_8012DB8(r5 = object) -> r0 (r4, r6, r7 as left by sub_8015C94) */
Next battle_pickRandomAlliancePanel_8012DB8(void) {
    R0 = query_alliance_panels(R5);
    RETURN_TO_CALLER();
}

/* ── battle_updateNaviAIJoypad_8012DFC ── */
/* Register offsets in the per-navi joypad table (stride 8, based at dword_2036820). */
#define NAVI_JOYPAD_STRIDE  8
#define NAVI_JOYPAD_OFFSET  2

/* register form: calls battle_getPlayerAIData_8010022 outside this file, which has no typed C interface yet */
static u32 get_player_ai_data(u32 *callee_r2) {
    GUEST_CALL(battle_getPlayerAIData_8010022);
    *callee_r2 = R2;
    return R0;
}

/* register form: calls battle_isBattleOver outside this file, which has no typed C interface yet.
 * After the GUEST_CALL the caller does tst r0,r0 which clears C,V and sets N,Z from the result. */
static bool battle_is_over(u32 *callee_r3) {
    GUEST_CALL(battle_isBattleOver);
    *callee_r3 = R3;
    SET_FLAGS_NZ(R0);   /* reproduces tst r0, r0: N,Z from value, C=V=0 */
    return R0 != 0;
}

/* register form: calls GetBattleNaviStatsByte outside this file, which has no typed C interface yet.
 * The caller's next flag-setting instruction is cmp r0,#0x18 (SUBS stats,0x18). */
static u32 get_navi_stats_byte(u32 navi, u32 field, u32 *callee_r1) {
    R0 = navi;
    R1 = field;
    GUEST_CALL(GetBattleNaviStatsByte);
    *callee_r1 = R1;
    SET_FLAGS_CMP(R0, 0x18);  /* stats,0x18: live for the early-exit path */
    return R0;
}

/* register form: calls battle_isTimeStop outside this file, which has no typed C interface yet.
 * The callee's flags (NZ) are read by the caller's bne; C,V persist to the return. */
static bool time_stop_active(u32 *callee_r1) {
    GUEST_CALL(battle_isTimeStop);
    *callee_r1 = R1;
    return !ZERO_FLAG();   /* Z clear ⇒ time stop active */
}

typedef struct {
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r7;
} JoypadResult;

/* Advance one AI navi's virtual joypad for a frame.
 * Updates held / released / pressed / up fields from the navi's button state
 * stored in the per-navi table at dword_2036820.  A secondary mirror of the
 * joypad fields (Unk_2a..Unk_30) is zeroed when time-stop is inactive and
 * updated identically when it is active. */
static JoypadResult update_navi_ai_joypad(u32 navi) {
    u32 r2_get;
    AIData *ai_data = G(AIData, get_player_ai_data(&r2_get));

    u32 r3_over;
    if (battle_is_over(&r3_over)) {
        ai_data->JoypadHeld = 0;
        ai_data->JoypadReleased = 0;
        ai_data->JoypadPressed = 0;
        ai_data->JoypadUp = 0;
        return (JoypadResult){ 0, r2_get, r3_over, navi };
    }

    u32 r1_stats;
    u32 stats = get_navi_stats_byte(navi, 0x2C, &r1_stats);
    if (stats >= 0x17 && stats <= 0x18)
        return (JoypadResult){ r1_stats, r2_get, r3_over, navi };

    /* Read the navi's current button state from the per-navi table */
    u32 navi_buttons = LD16(A_dword_2036820 + NAVI_JOYPAD_STRIDE * navi + NAVI_JOYPAD_OFFSET);

    /* Main joypad: shift held→released, install new held, derive pressed/up */
    u32 prev_held = ai_data->JoypadHeld;
    ai_data->JoypadReleased = prev_held;
    ai_data->JoypadHeld = navi_buttons;
    ai_data->JoypadPressed = (~prev_held) & navi_buttons;
    ai_data->JoypadUp = (~navi_buttons) & prev_held;

    u32 r1_ts;
    if (!time_stop_active(&r1_ts)) {
        /* Time stop inactive: clear the secondary joypad mirror */
        ai_data->JoypadFrozen = 0;
        ai_data->FrozenJoypadReleased = 0;
        ai_data->TimeStopMirrorHeld = 0;
        ai_data->JoypadHeldPrev = 0;
        return (JoypadResult){ r1_ts, prev_held, navi_buttons, navi };
    }

    /* Time stop active: update secondary joypad mirror with the same edge logic */
    u32 old_unk = ai_data->FrozenJoypadReleased;
    ai_data->JoypadFrozen = old_unk;
    ai_data->FrozenJoypadReleased = navi_buttons;
    ai_data->TimeStopMirrorHeld = (~old_unk) & navi_buttons;
    ai_data->JoypadHeldPrev = (~navi_buttons) & old_unk;
    return (JoypadResult){ r1_ts, old_unk, navi_buttons, navi };
}

/* battle_updateNaviAIJoypad_8012DFC(r0 = navi_index) -> r1, r2, r3, r7, c, v
 * Flags are produced by the last register-form helper on each path
 * (tst-equivalent, cmp-equivalent, or the callee's own flags). */
Next battle_updateNaviAIJoypad_8012DFC(void) {
    JoypadResult r = update_navi_ai_joypad(R0);
    R1 = r.r1;
    R2 = r.r2;
    R3 = r.r3;
    R7 = r.r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_playerAIUpdate_8012E74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 Result, Aux; } call_battle_isBattleOver_result_battleObject_playerAIUpdate_8012E74;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battleObject_playerAIUpdate_8012E74 call_battle_isBattleOver_battleObject_playerAIUpdate_8012E74(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battleObject_playerAIUpdate_8012E74){ R0, R3 };
}

typedef struct { u32 PausedFlag; bool z, n; } call_battle_isPaused_result_battleObject_playerAIUpdate_8012E74;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_battleObject_playerAIUpdate_8012E74 call_battle_isPaused_battleObject_playerAIUpdate_8012E74(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_battleObject_playerAIUpdate_8012E74){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 Object, Scratch8, Scratch9, Toolkit, Scratch11, Scratch12; } call_battle_runPwrAtkRelated_8012EA0_result;
/* register form: generated wrapper: battle_runPwrAtkRelated_8012EA0 has no typed C interface yet */
static inline call_battle_runPwrAtkRelated_8012EA0_result call_battle_runPwrAtkRelated_8012EA0(u32 battleObject) {
    R5 = battleObject;
    GUEST_CALL(battle_runPwrAtkRelated_8012EA0);
    return (call_battle_runPwrAtkRelated_8012EA0_result){ R5, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: battle_ai_updatePowerAttackCharge_8012EBC has no typed C interface yet */
static inline void call_battle_ai_updatePowerAttackCharge_8012EBC(u32 battleObject) {
    R5 = battleObject;
    GUEST_CALL(battle_ai_updatePowerAttackCharge_8012EBC);
}

/* Clear the four joypad latches (held, released, pressed, up) in the AI data. */
static void clear_ai_joypad_state(AIData *aiData) {
    aiData->JoypadHeld = 0;
    aiData->JoypadReleased = 0;
    aiData->JoypadPressed = 0;
    aiData->JoypadUp = 0;
}

/* Per-frame AI update for the player's battle object.
 * If the battle-over check's result is nonzero, clear the AI joypad latches.
 * Otherwise, unless the battle is paused, run the power-attack update
 * and then the power-attack charge update.
 * Returns the battle object, which the power-attack update may have passed on. */
static u32 player_ai_update(u32 battleObject) {
    u32 aiDataPtr = G(BattleObject, battleObject)->AIDataPtr;

    if (call_battle_isBattleOver_battleObject_playerAIUpdate_8012E74().Result != 0) {
        clear_ai_joypad_state(G(AIData, aiDataPtr));
        return battleObject;
    }
    if (!call_battle_isPaused_battleObject_playerAIUpdate_8012E74().z)  /* isPaused: Z clear when paused */
        return battleObject;

    battleObject = call_battle_runPwrAtkRelated_8012EA0(battleObject).Object;
    call_battle_ai_updatePowerAttackCharge_8012EBC(battleObject);      /* leaves the battle object unchanged */
    return battleObject;
}

/* battleObject_playerAIUpdate_8012E74: battle object in, battle object out */
Next battleObject_playerAIUpdate_8012E74(void) {
    u32 returnAddr = LR;                /* the wrapper calls below overwrite LR */
    R5 = player_ai_update(R5);
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── battle_runPwrAtkRelated_8012EA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r8, r9, r10, r11, r12; } call_pwrAtkRelated_readsFromJoypad_8012FC8_result;
/* register form: generated wrapper: pwrAtkRelated_readsFromJoypad_8012FC8 has no typed C interface yet */
static inline call_pwrAtkRelated_readsFromJoypad_8012FC8_result call_pwrAtkRelated_readsFromJoypad_8012FC8(u32 r5) {
    R5 = r5;
    GUEST_CALL(pwrAtkRelated_readsFromJoypad_8012FC8);
    return (call_pwrAtkRelated_readsFromJoypad_8012FC8_result){ R5, R8, R9, R10, R11, R12 };
}

/* battle_runPwrAtkRelated_8012EA0 is a pure tail forward: push lr; bl readsFromJoypad; pop pc.
 * Its registers come straight from the callee, so the port only passes r5 through and
 * copies the callee's results back. r10 is returned as the callee left it. */

typedef struct {
    u32 r5, r8, r9, r10, r11, r12;
} PwrAtkRegs;

static PwrAtkRegs run_pwrAtkRelated_readsFromJoypad(u32 input_r5) {
    call_pwrAtkRelated_readsFromJoypad_8012FC8_result res =
        call_pwrAtkRelated_readsFromJoypad_8012FC8(input_r5);
    PwrAtkRegs out = { res.r5, res.r8, res.r9, res.r10, res.r11, res.r12 };
    return out;
}

/* battle_runPwrAtkRelated_8012EA0 (08012EA0): inputs r5 r10 lr; outputs r5 r8 r9 r10 r11 r12 */
Next battle_runPwrAtkRelated_8012EA0(void) {
    PwrAtkRegs out = run_pwrAtkRelated_readsFromJoypad(R5);
    R5 = out.r5;
    R8 = out.r8;
    R9 = out.r9;
    R10 = out.r10;
    R11 = out.r11;
    R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearPwrAtkState_8012EA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_ClearAIData_Unk_44_Flag_result_battleObject_clearPwrAtkState_8012EA8;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result_battleObject_clearPwrAtkState_8012EA8 call_ClearAIData_Unk_44_Flag_battleObject_clearPwrAtkState_8012EA8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result_battleObject_clearPwrAtkState_8012EA8){ R1, R3 };
}

/* Argument for ClearAIData_Unk_44_Flag (the literal at dword_8012FAC). */
#define AI_UNK_44_FLAG_ARG 0x60000

/* Clears the power-attack state fields of a battle object's AI data,
 * then calls ClearAIData_Unk_44_Flag on the same battle object. */
void clear_pwr_atk_state(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    AIData *ai_data = G(AIData, battle_object->AIDataPtr);

    ai_data->PwrAtkState = 0;
    ai_data->PwrAtkCurChargeTime = 0;
    ai_data->PwrAtkButton = 0;

    call_ClearAIData_Unk_44_Flag_battleObject_clearPwrAtkState_8012EA8(AI_UNK_44_FLAG_ARG, battle_object_addr);
}

/* battleObject_clearPwrAtkState_8012EA8: r5 = battle object.
 * R3 is left as ClearAIData_Unk_44_Flag returns it. */
Next battleObject_clearPwrAtkState_8012EA8(void) {
    clear_pwr_atk_state(R5);
    RETURN_TO_CALLER();
}

/* ── battle_ai_updatePowerAttackCharge_8012EBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_battle_isTimeStop_result_battle_ai_updatePowerAttackCharge_8012EBC;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_ai_updatePowerAttackCharge_8012EBC call_battle_isTimeStop_battle_ai_updatePowerAttackCharge_8012EBC(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_ai_updatePowerAttackCharge_8012EBC){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool z, n; } call_returnBoolIfAIDataFlagsAreSet_8012F3E_result_battle_ai_updatePowerAttackCharge_8012EBC;
/* register form: generated wrapper: returnBoolIfAIDataFlagsAreSet_8012F3E has no typed C interface yet */
static inline call_returnBoolIfAIDataFlagsAreSet_8012F3E_result_battle_ai_updatePowerAttackCharge_8012EBC call_returnBoolIfAIDataFlagsAreSet_8012F3E_battle_ai_updatePowerAttackCharge_8012EBC(u32 r5) {
    R5 = r5;
    GUEST_CALL(returnBoolIfAIDataFlagsAreSet_8012F3E);
    return (call_returnBoolIfAIDataFlagsAreSet_8012F3E_result_battle_ai_updatePowerAttackCharge_8012EBC){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r4; } call_DeterminePowerAttackChargeTime_result;
/* register form: generated wrapper: DeterminePowerAttackChargeTime has no typed C interface yet */
static inline call_DeterminePowerAttackChargeTime_result call_DeterminePowerAttackChargeTime(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(DeterminePowerAttackChargeTime);
    return (call_DeterminePowerAttackChargeTime_result){ R0, R4 };
}

typedef struct { u32 r0; } call_GetAIData_Unk_44_Flag_result_battle_ai_updatePowerAttackCharge_8012EBC;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_battle_ai_updatePowerAttackCharge_8012EBC call_GetAIData_Unk_44_Flag_battle_ai_updatePowerAttackCharge_8012EBC(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_battle_ai_updatePowerAttackCharge_8012EBC){ R0 };
}

/* battle_ai_updatePowerAttackCharge_8012EBC: advances the power attack charge
 * of a battle object's AI data each frame. Takes the battle object in r5.
 * Returns nothing; the original's register contract lists no outputs. */

/* Stop charging: clear the button, charge time and state. */
static void clear_power_attack(u32 aiData_addr) {
    AIData *aiData = G(AIData, aiData_addr);
    aiData->PwrAtkButton = 0;
    aiData->PwrAtkCurChargeTime = 0;
    aiData->PwrAtkState = 0;
}

/* Restart the charge counter and state, keeping the button value. */
static void reset_charge_and_state(u32 aiData_addr) {
    AIData *aiData = G(AIData, aiData_addr);
    aiData->PwrAtkCurChargeTime = 0;
    aiData->PwrAtkState = 0;
}

void update_power_attack_charge(u32 battleObject_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    u32 aiData = battleObject->AIDataPtr;

    /* Nothing advances while time is stopped. */
    if (!call_battle_isTimeStop_battle_ai_updatePowerAttackCharge_8012EBC().z)
        return;

    /* Not a power attack state for this object: clear everything. */
    if (call_returnBoolIfAIDataFlagsAreSet_8012F3E_battle_ai_updatePowerAttackCharge_8012EBC(battleObject_addr).z) {
        clear_power_attack(aiData);
        return;
    }

    /* The callee returns the maximum charge time and also leaves r4 set;
     * the original keeps using that r4 as the AI data pointer afterwards. */
    call_DeterminePowerAttackChargeTime_result charge =
        call_DeterminePowerAttackChargeTime(G(AIData, aiData)->PwrAtkButton, battleObject_addr);
    u32 maxChargeTime = charge.r0;
    aiData = charge.r4;

    u32 flags = call_GetAIData_Unk_44_Flag_battle_ai_updatePowerAttackCharge_8012EBC(battleObject_addr).r0;

    /* Neither charge flag is set: clear everything. */
    if ((flags & 0x60000) == 0) {
        clear_power_attack(aiData);
        return;
    }

    /* Button press handling. A previous button value other than the new
     * one (and other than 0) restarts the charge. */
    if (flags & 0x20000) {
        u8 previousButton = G(AIData, aiData)->PwrAtkButton;
        G(AIData, aiData)->PwrAtkButton = 1;
        if (previousButton != 0 && previousButton != 1)
            reset_charge_and_state(aiData);
    } else if (flags & 0x40000) {
        u8 previousButton = G(AIData, aiData)->PwrAtkButton;
        G(AIData, aiData)->PwrAtkButton = 2;
        if (previousButton != 0 && previousButton != 2)
            reset_charge_and_state(aiData);
    }

    /* Advance the charge counter by one frame. The comparisons use the
     * unwrapped sum, as the original does before the byte store. */
    u32 chargeTime = (u32)G(AIData, aiData)->PwrAtkCurChargeTime + 1;
    G(AIData, aiData)->PwrAtkCurChargeTime = chargeTime;

    s32 state = 0;  /* 0: not charged yet */
    if (chargeTime < 10) {
        state = 0;
    } else if ((s32)chargeTime < (s32)maxChargeTime) {
        state = 1;  /* charging, past the minimum */
    } else {
        /* Fully charged: clamp the counter to the maximum. */
        G(AIData, aiData)->PwrAtkCurChargeTime = maxChargeTime;
        state = 2;
    }
    G(AIData, aiData)->PwrAtkState = state;
}

/* battle_ai_updatePowerAttackCharge_8012EBC: r5 = battle object */
Next battle_ai_updatePowerAttackCharge_8012EBC(void) {
    update_power_attack_charge(R5);
    RETURN_TO_CALLER();
}

/* ── returnBoolIfAIDataFlagsAreSet_8012F3E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flags; u32 aux; } call_GetAIData_Unk_44_Flag_result_returnBoolIfAIDataFlagsAreSet_8012F3E;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_returnBoolIfAIDataFlagsAreSet_8012F3E call_GetAIData_Unk_44_Flag_returnBoolIfAIDataFlagsAreSet_8012F3E(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_returnBoolIfAIDataFlagsAreSet_8012F3E){ R0, R3 };
}

typedef struct { u32 flags; u32 ai_data; } call_GetAIDataUnk0x48Flag_result_returnBoolIfAIDataFlagsAreSet_8012F3E;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result_returnBoolIfAIDataFlagsAreSet_8012F3E call_GetAIDataUnk0x48Flag_returnBoolIfAIDataFlagsAreSet_8012F3E(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result_returnBoolIfAIDataFlagsAreSet_8012F3E){ R0, R3 };
}

/* AI flag masks checked by ai_data_flags_are_set */
static const u32 AI_FLAGS_44_BLOCK_MASK = 0x1000002Fu; /* any of these set in the first flag word rejects */
static const u32 AI_FLAGS_48_BLOCK_BIT  = 0x200u;      /* set in the second flag word rejects */
static const u32 AI_FLAGS_48_NEEDED_BIT = 0x10u;       /* must be set in the second flag word (A button held) */

/* Returns 1 if the AI data flags that gate this action are all in the expected
 * state, else 0. Checks the block mask on the first flag word, then the block bit
 * and the needed bit on the second. Any set bit in the first two checks rejects. */
static u32 ai_data_flags_are_set(u32 ai_data) {
    u32 flags_44 = call_GetAIData_Unk_44_Flag_returnBoolIfAIDataFlagsAreSet_8012F3E(ai_data).flags;
    if (flags_44 & AI_FLAGS_44_BLOCK_MASK)
        return 0;

    u32 flags_48 = call_GetAIDataUnk0x48Flag_returnBoolIfAIDataFlagsAreSet_8012F3E(ai_data).flags;
    if (flags_48 & AI_FLAGS_48_BLOCK_BIT)
        return 0;
    if (!(flags_48 & AI_FLAGS_48_NEEDED_BIT))
        return 0;

    return 1;
}

/* returnBoolIfAIDataFlagsAreSet_8012F3E(r5 = AI data) -> r0, flags from r0.
 * r3 is left as the last callee set it. */
Next returnBoolIfAIDataFlagsAreSet_8012F3E(void) {
    R0 = ai_data_flags_are_set(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── DeterminePowerAttackChargeTime ── */
/*
 * DeterminePowerAttackChargeTime (0x08012F62)
 *
 * Works out how many frames the navi's charged power attack takes, based on
 * the battle object's AI data. Entry r0 selects the AIData charge field:
 * JOYPAD_B picks oAIData_BPwrAtk directly, anything else picks
 * oAIData_APwrAtk and additionally consults the navi's transformation -- a
 * Beast Over transformation whose current chip is elementless switches to
 * oAIData_BeastOutAPwrAtk instead. r5 holds the battle object whose AIData
 * pointer is read.
 *
 * The original also leaves the charge-table index in r1 (or 0xFF on the
 * "no data" early return) and the powerAttackChargeTimes base address in r2
 * on the paths that load from it; both are part of the register contract, so
 * they are reproduced exactly -- see the register-form helpers below.
 */

/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which has no typed C interface yet */
static u32 get_navi_stats_byte_DeterminePowerAttackChargeTime(u32 battleObject, u32 statsOffset) {
    R0 = battleObject;
    R1 = statsOffset;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

/* register form: calls getCurChipInBattleHand_8010004 and getChip8021DA8 outside this file, which have no typed C interface yet.
 * The original branches on the Z flag getCurChipInBattleHand_8010004 leaves
 * behind (the disassembly notes that branch can never succeed, since the
 * hand lookup does not set the control codes it seems to test) and feeds its
 * r0 result straight into getChip8021DA8; both behaviours are kept here. */
static u32 current_chip_data(u32 transformation) {
    R0 = transformation;
    GUEST_CALL(getCurChipInBattleHand_8010004);
    if (!ZERO_FLAG())
        GUEST_CALL(getChip8021DA8);   /* r0 still holds the hand chip id */
    return R0;
}

/* register form: the contract lists r2 as an output. On the paths that read
 * the table the original leaves the powerAttackChargeTimes base address in
 * guest r2, while on the 0xFF early return r2 must keep whatever the last
 * callee left behind -- a value that only exists in the guest register file,
 * so the table address has to be placed in r2 exactly where the original's
 * ldr sits, and only on the paths that reach it. */
static u32 load_charge_time(u32 tableIndex) {
    R2 = A_powerAttackChargeTimes_8020404;
    return LD16(R2 + tableIndex);
}

typedef struct {
    u32 chargeTime; /* -> r0: charge frames, or 0xFF when there is no entry */
    u32 r1Value;    /* -> r1: charge-table index, or 0xFF on the early return */
} PowerAttackChargeResult;

static PowerAttackChargeResult determine_power_attack_charge_time(u32 selector, BattleObject *battleObject) {
    PowerAttackChargeResult result;
    AIData *aiData = G(AIData, battleObject->AIDataPtr);
    u32 pwrAtkOffset;
    u32 currentR0 = selector; /* tracks the original's r0 through the lookup chain */

    if (currentR0 == JOYPAD_B) {
        pwrAtkOffset = 7; /* oAIData_BPwrAtk */
    } else {
        pwrAtkOffset = 5; /* oAIData_APwrAtk */

        /* Beast Out transformations may switch to the Beast-Out field,
         * provided the chip currently in the battle hand is elementless. */
        u32 transformation = get_navi_stats_byte_DeterminePowerAttackChargeTime(currentR0, oNaviStats_Transformation);
        currentR0 = transformation;
        if (transformation >= TF_GREGARBEAST
                && transformation <= TF_FALZARBEASTOVER) {
            u32 chipPtr = current_chip_data(transformation);
            u32 chipElement = LD8(chipPtr + 6 /* oChipData_ChipElement */);
            currentR0 = chipElement;
            if (chipElement == CHIP_ELEM_NONE)
                pwrAtkOffset = oAIData_BeastOutAPwrAtk;
        }
    }

    /* Charge level (navi stats byte 3) picks the row of the charge table. */
    u32 chargeLevelTimes2 = get_navi_stats_byte_DeterminePowerAttackChargeTime(currentR0, 3) * 2;

    u32 pwrAtkStat = LD8((u32)(uintptr_t)aiData + pwrAtkOffset);
    if (pwrAtkStat == 0xFF) {
        /* No power-attack data: report the maximum charge time. r2 keeps
         * whatever the last callee left behind, as in the original. */
        result.chargeTime = 0xFF;
        result.r1Value = 0xFF;
    } else {
        result.r1Value = pwrAtkStat * 10 + chargeLevelTimes2;
        result.chargeTime = load_charge_time(result.r1Value);
    }
    return result;
}

Next DeterminePowerAttackChargeTime(void) {
    PowerAttackChargeResult out = determine_power_attack_charge_time(R0, G(BattleObject, R5));
    R0 = out.chargeTime;
    R1 = out.r1Value;
    RETURN_TO_CALLER();
}

/* ── pwrAtkRelated_readsFromJoypad_8012FC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetAIData_Unk_44_Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8 call_GetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8){ R0, R3 };
}

typedef struct { bool z, n; } call_battle_isTimeStop_result_pwrAtkRelated_readsFromJoypad_8012FC8;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_pwrAtkRelated_readsFromJoypad_8012FC8 call_battle_isTimeStop_pwrAtkRelated_readsFromJoypad_8012FC8(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_pwrAtkRelated_readsFromJoypad_8012FC8){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2; } call_battle_canAllianceAct_800A772_result;
/* register form: generated wrapper: battle_canAllianceAct_800A772 has no typed C interface yet */
static inline call_battle_canAllianceAct_800A772_result call_battle_canAllianceAct_800A772(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_canAllianceAct_800A772);
    return (call_battle_canAllianceAct_800A772_result){ R0, R2 };
}

typedef struct { u32 r0, r2; } call_getCurChipInBattleHand_8010004_result_pwrAtkRelated_readsFromJoypad_8012FC8;
/* register form: generated wrapper: getCurChipInBattleHand_8010004 has no typed C interface yet */
static inline call_getCurChipInBattleHand_8010004_result_pwrAtkRelated_readsFromJoypad_8012FC8 call_getCurChipInBattleHand_8010004_pwrAtkRelated_readsFromJoypad_8012FC8(u32 r5) {
    R5 = r5;
    GUEST_CALL(getCurChipInBattleHand_8010004);
    return (call_getCurChipInBattleHand_8010004_result_pwrAtkRelated_readsFromJoypad_8012FC8){ R0, R2 };
}

typedef struct { u32 r1, r3; } call_SetAIData_Unk_44_Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8;
/* register form: generated wrapper: SetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_SetAIData_Unk_44_Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8 call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIData_Unk_44_Flag);
    return (call_SetAIData_Unk_44_Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8){ R1, R3 };
}

typedef struct { u32 r1, r4; bool z, n, v; } call_battle_testFlag0x40_800A8F8_result;
/* register form: generated wrapper: battle_testFlag0x40_800A8F8 has no typed C interface yet */
static inline call_battle_testFlag0x40_800A8F8_result call_battle_testFlag0x40_800A8F8(void) {
    GUEST_CALL(battle_testFlag0x40_800A8F8);
    return (call_battle_testFlag0x40_800A8F8_result){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; } call_getEntryPtr_2036120_1D0_802E070_result;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result call_getEntryPtr_2036120_1D0_802E070(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result){ R0 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_pwrAtkRelated_readsFromJoypad_8012FC8;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_pwrAtkRelated_readsFromJoypad_8012FC8 call_PlaySoundEffect_pwrAtkRelated_readsFromJoypad_8012FC8(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_pwrAtkRelated_readsFromJoypad_8012FC8){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_hudQueueGfxLoadAndStartTimer_result;
/* register form: generated wrapper: battle_hudQueueGfxLoadAndStartTimer has no typed C interface yet */
static inline call_battle_hudQueueGfxLoadAndStartTimer_result call_battle_hudQueueGfxLoadAndStartTimer(void) {
    GUEST_CALL(battle_hudQueueGfxLoadAndStartTimer);
    return (call_battle_hudQueueGfxLoadAndStartTimer_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode_pwrAtkRelated_readsFromJoypad_8012FC8(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r0, r3; } call_GetAIDataUnk0x48Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8 call_GetAIDataUnk0x48Flag_pwrAtkRelated_readsFromJoypad_8012FC8(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8){ R0, R3 };
}

/* register form: generated wrapper: battle_getFlags has no typed C interface yet */
static inline u32 call_battle_getFlags(void) {
    GUEST_CALL(battle_getFlags);
    return R0;
}

typedef struct { u32 r2; } call_battle_setFlags_result;
/* register form: generated wrapper: battle_setFlags has no typed C interface yet */
static inline call_battle_setFlags_result call_battle_setFlags(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setFlags);
    return (call_battle_setFlags_result){ R2 };
}

typedef struct { u32 r1, r3; } call_ClearAIData_Unk_44_Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8 call_ClearAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result_pwrAtkRelated_readsFromJoypad_8012FC8){ R1, R3 };
}

typedef struct { u32 r4, r6, r7; bool z, n; } call_aiTrySelectChipFromHand_801336C_result;
/* register form: generated wrapper: aiTrySelectChipFromHand_801336C has no typed C interface yet */
static inline call_aiTrySelectChipFromHand_801336C_result call_aiTrySelectChipFromHand_801336C(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(aiTrySelectChipFromHand_801336C);
    return (call_aiTrySelectChipFromHand_801336C_result){ R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; bool z, n; } call_aiAttackingBuster_8013396_result;
/* register form: generated wrapper: aiAttackingBuster_8013396 has no typed C interface yet */
static inline call_aiAttackingBuster_8013396_result call_aiAttackingBuster_8013396(u32 r5) {
    R5 = r5;
    GUEST_CALL(aiAttackingBuster_8013396);
    return (call_aiAttackingBuster_8013396_result){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_pwrAtkRelated_readsFromJoypad_8012FC8;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_pwrAtkRelated_readsFromJoypad_8012FC8 call_GetBattleNaviStatsByte_AllianceFromBattleObject_pwrAtkRelated_readsFromJoypad_8012FC8(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_pwrAtkRelated_readsFromJoypad_8012FC8){ R0, R1, R6 };
}

/* AIData_Unk_44 action-request bits raised by this input reader. */
#define ACT_B_ATTACK          0x1u          /* B attack / buster */
#define ACT_B_CHARGED         0x2u          /* B released with a charged power attack */
#define ACT_USE_CHIP          0x4u          /* A: use current chip */
#define ACT_USE_CHIP_CHARGED  0x8u          /* A with a charged power attack */
#define ACT_BURST_SHOT        0x10u
#define ACT_TIMESTOP_MIRROR   0x800u
#define ACT_FACE_LEFT         0x1000u
#define ACT_FACE_RIGHT        0x2000u
#define ACT_CHIP_HOLD         0x20000u      /* holding A on a chip */
#define ACT_BUSTER_HOLD       0x40000u      /* holding B on the buster */
#define ACT_HOLD_MASK         (ACT_CHIP_HOLD | ACT_BUSTER_HOLD)
#define ACT_NO_B_ATTACK       0x10000u
#define ACT_DUSTMAN_GAME_A    0x10000000u

#define BATTLE_MODE_1         1
#define BATTLE_MODE_DUSTMAN   9

/* During time stop: only the mirror-hold request can be raised. */
static void read_joypad_time_stop(u32 obj_addr, u32 ai_addr, u32 flags) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIData *ai = G(AIData, ai_addr);
    if (call_battle_canAllianceAct_800A772(obj->Alliance, obj_addr).r0 == 0)
        return;
    if (flags & ACT_TIMESTOP_MIRROR)
        return;
    u32 chip = call_getCurChipInBattleHand_8010004_pwrAtkRelated_readsFromJoypad_8012FC8(obj_addr).r0;
    if (((chip + 1) & 0xFFFF) == 0)                  /* no chip (0xFFFF) */
        return;
    if (ai->TimeStopMirrorHeld & 1)
        call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_TIMESTOP_MIRROR, obj_addr);
}

/* Start, continue or cancel the "hold A on a chip" / "hold B on the buster" states. */
static void update_hold_states(u32 obj, u32 ai_addr, u32 flags, u32 held) {
    AIData *ai = G(AIData, ai_addr);
    u32 state = call_GetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(obj).r0;

    if (!(state & ACT_HOLD_MASK)) {
        if (!call_aiTrySelectChipFromHand_801336C(ai_addr, obj, flags, held).z && (held & 1)) {
            call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_CHIP_HOLD, obj);
            return;
        }
        call_aiAttackingBuster_8013396_result buster = call_aiAttackingBuster_8013396(obj);
        if (!buster.z) {
            if (held & 2)
                call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_BUSTER_HOLD, obj);
            return;
        }
        state = buster.r0;
    }

    if (state & ACT_CHIP_HOLD) {
        if (ai->JoypadPressed & 2) {
            /* switch from chip hold to buster hold */
            call_ClearAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_CHIP_HOLD, obj);
            call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_BUSTER_HOLD, obj);
            return;
        }
        if (!call_aiTrySelectChipFromHand_801336C(ai_addr, obj, flags, held).z && (held & 1))
            return;                                  /* still holding */
        call_ClearAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_HOLD_MASK, obj);
    } else if (state & ACT_BUSTER_HOLD) {
        if (!call_aiTrySelectChipFromHand_801336C(ai_addr, obj, flags, held).z
            && (ai->JoypadPressed & 1)) {
            /* switch from buster hold to chip hold */
            call_ClearAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_BUSTER_HOLD, obj);
            call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_CHIP_HOLD, obj);
            return;
        }
        if (!call_aiAttackingBuster_8013396(obj).z && (held & 2))
            return;                                  /* still holding */
        call_ClearAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_HOLD_MASK, obj);
    }
}

/* Burst shot (B-left ability): B starts an 8-frame window for B + forward. */
static void update_burst_shot(u32 obj_addr, u32 ai_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIData *ai = G(AIData, ai_addr);
    if (ai->BLeftAbility == 0xFF)
        return;
    if (ai->ChipUseDelayAlt != 0)
        return;

    u32 pressed = ai->JoypadPressed;
    u32 timer = ai->BurstShotTimer;
    if (timer == 0) {
        if (!(pressed & 2))
            return;
        timer = 8;
        ai->BurstShotTimer = timer;
    }

    u32 forward = obj->DirectionFlip ? 0x10 : 0x20;
    if ((pressed & forward) && (ai->JoypadHeld & 2)) {
        call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_BURST_SHOT, obj_addr);
        ai->BurstShotTimer = 0;
    } else {
        ai->BurstShotTimer = timer - 1;
    }
}

/* B button attack request. */
static void update_b_attack(u32 obj, u32 ai_addr, u32 flags) {
    AIData *ai = G(AIData, ai_addr);
    u32 bButton = ai->BButton;
    if (bButton == 0xFF)
        return;
    if (flags & 3)
        return;

    u32 buttons;
    if (bButton == 4 || bButton == 0x2C || bButton == 3) {
        u32 form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_pwrAtkRelated_readsFromJoypad_8012FC8(oNaviStats_Transformation, obj).r0;
        if ((form == TF_TENGUBEAST || form == TF_DUSTBEAST)
            && (call_GetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(obj).r0 & ACT_BURST_SHOT))
            return;
        if (call_GetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(obj).r0 & ACT_NO_B_ATTACK)
            return;
        buttons = ai->JoypadHeld;
    } else if (ai->BPwrAtk != 0xFF) {
        buttons = ai->JoypadUp;       /* charge: fire on release */
    } else {
        buttons = ai->JoypadPressed;
    }

    if (!(buttons & JOYPAD_B))
        return;
    u32 request = ACT_B_ATTACK;
    if (ai->PwrAtkButton == JOYPAD_B && ai->PwrAtkState == 2)
        request = ACT_B_CHARGED;
    call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(request, obj);
}

/* A button chip-use request. */
static void update_chip_use(u32 obj_addr, u32 ai_addr, u32 flags, u32 held) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIData *ai = G(AIData, ai_addr);
    if (call_battle_canAllianceAct_800A772(obj->Alliance, obj_addr).r0 == 0)
        return;
    if (flags & 0xC)
        return;
    if (call_getCurChipInBattleHand_8010004_pwrAtkRelated_readsFromJoypad_8012FC8(obj_addr).r0 == 0xFFFF)
        return;

    u32 buttons;
    if (!call_aiTrySelectChipFromHand_801336C(ai_addr, obj_addr, flags, held).z)
        buttons = ai->JoypadUp;
    else
        buttons = ai->JoypadPressed;
    if (!(buttons & 1))
        return;

    u32 request = ACT_USE_CHIP;
    if (ai->PwrAtkButton == 1 && ai->PwrAtkState == 2)
        request = ACT_USE_CHIP_CHARGED;
    call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(request, obj_addr);
}

/* Translate this battle object's joypad state into AI action request flags. */
static void read_joypad_actions(u32 obj_addr, u32 toolkit_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    AIData *ai = G(AIData, obj->AIDataPtr);
    u32 flags = call_GetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(obj_addr).r0;

    if (!call_battle_isTimeStop_pwrAtkRelated_readsFromJoypad_8012FC8().z) {
        read_joypad_time_stop(obj_addr, (u32)(uintptr_t)ai, flags);
        return;
    }

    /* Select pressed: try to cross/jack out */
    if (!call_battle_testFlag0x40_800A8F8().z && (ai->JoypadPressed & 4)) {
        u32 entry = call_getEntryPtr_2036120_1D0_802E070(obj->Alliance).r0;
        if (LD16(entry + 0x28) >= 0x1500) {
            call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(A_timer_2000000, obj_addr);
            return;
        }
        BattleState *battleState = G(BattleState, toolkit->BattleStatePtr);
        if (battleState->PlayerSide == obj->Alliance) {
            call_PlaySoundEffect_pwrAtkRelated_readsFromJoypad_8012FC8(SOUND_CANT_JACK_IN, 4);
            call_battle_hudQueueGfxLoadAndStartTimer();
        }
    }

    /* L/R: turn around, or open the custom screen */
    if (call_GetBattleMode_pwrAtkRelated_readsFromJoypad_8012FC8() != BATTLE_MODE_1) {
        if (call_GetAIDataUnk0x48Flag_pwrAtkRelated_readsFromJoypad_8012FC8(obj_addr).r0 & 0x400) {
            if (ai->JoypadPressed & 0x300) {
                if (obj->DirectionFlip) {
                    call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_FACE_LEFT, obj_addr);
                    call_ClearAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_FACE_RIGHT, obj_addr);
                } else {
                    call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_FACE_RIGHT, obj_addr);
                    call_ClearAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_FACE_LEFT, obj_addr);
                }
            }
        } else if ((call_battle_getFlags() & 2) && (ai->JoypadPressed & 0x300)) {
            call_battle_setFlags(0x10);
            return;
        }
    }

    u32 held = ai->JoypadHeld;
    update_hold_states(obj_addr, (u32)(uintptr_t)ai, flags, held);
    update_burst_shot(obj_addr, (u32)(uintptr_t)ai);
    update_b_attack(obj_addr, (u32)(uintptr_t)ai, flags);

    if (call_GetBattleMode_pwrAtkRelated_readsFromJoypad_8012FC8() == BATTLE_MODE_DUSTMAN && (ai->JoypadPressed & 1))
        call_SetAIData_Unk_44_Flag_pwrAtkRelated_readsFromJoypad_8012FC8(ACT_DUSTMAN_GAME_A, obj_addr);

    update_chip_use(obj_addr, (u32)(uintptr_t)ai, flags, held);
}

/* pwrAtkRelated_readsFromJoypad_8012FC8(r5 = battle object, r10 = toolkit)
 * The original pushes/pops r4, r6, r7; callees' wrappers write them, so restore. */
Next pwrAtkRelated_readsFromJoypad_8012FC8(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    read_joypad_actions(R5, R10);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiTrySelectChipFromHand_801336C ── */
/* Note: the three callees (returnBoolIfAIDataFlagsAreSet_8012F3E, getCurChipInBattleHand_8010004,
 * ai_tryUseChipFromHand_8013236) have no typed C interface, so their wrappers below remain the only
 * register-form calls. They are the one part of the register-free request this rewrite cannot remove. */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flagsCheckResult; bool z, n; } call_returnBoolIfAIDataFlagsAreSet_8012F3E_result;
/* register form: generated wrapper: returnBoolIfAIDataFlagsAreSet_8012F3E has no typed C interface yet */
static inline call_returnBoolIfAIDataFlagsAreSet_8012F3E_result call_returnBoolIfAIDataFlagsAreSet_8012F3E(u32 r5) {
    R5 = r5;
    GUEST_CALL(returnBoolIfAIDataFlagsAreSet_8012F3E);
    return (call_returnBoolIfAIDataFlagsAreSet_8012F3E_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 chipId, chipIdAux; } call_getCurChipInBattleHand_8010004_result;
/* register form: generated wrapper: getCurChipInBattleHand_8010004 has no typed C interface yet */
static inline call_getCurChipInBattleHand_8010004_result call_getCurChipInBattleHand_8010004(u32 r5) {
    R5 = r5;
    GUEST_CALL(getCurChipInBattleHand_8010004);
    return (call_getCurChipInBattleHand_8010004_result){ R0, R2 };
}

typedef struct { u32 scratch2, scratch3, ctx4, ctx6, ctx7; bool z, n, c, v; } call_ai_tryUseChipFromHand_8013236_result;
/* register form: generated wrapper: ai_tryUseChipFromHand_8013236 has no typed C interface yet */
static inline call_ai_tryUseChipFromHand_8013236_result call_ai_tryUseChipFromHand_8013236(u32 r0, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ai_tryUseChipFromHand_8013236);
    return (call_ai_tryUseChipFromHand_8013236_result){ R2, R3, R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* aiTrySelectChipFromHand_801336C: 0801336C-08013396 THUMB, bn6f asm00_2.s:10607 */

/* What the routine leaves behind: the pass-through values, the battle object and a flags word.
 * SET_FLAGS_NZ(flags_word) reproduces the Z and N flags the original leaves. */
typedef struct {
    u32 ctx4, battleObject, ctx6, ctx7;
    u32 flags_word;
} ChipSelectResult;

/* Encode the callee's Z and N flags as a word with the same zero-ness and sign. */
static u32 flags_word_from_zn(bool z, bool n) {
    if (z)
        return 0;
    if (n)
        return 0x80000000u;
    return 1;
}

/* battleObject is the guest address of the BattleObject that the AI controls. */
static ChipSelectResult try_select_chip_from_hand(u32 ctx4, u32 battleObject, u32 ctx6, u32 ctx7) {
    /* No chip selected: the pass-through values and the battle object stay, and the flags
     * are those of a zero result (Z set, N clear), which is the same as a zero flags word. */
    ChipSelectResult none = { ctx4, battleObject, ctx6, ctx7, 0 };

    /* Skip the AI when both attack power fields are unset (0xFF). */
    u32 aiData = G(BattleObject, battleObject)->AIDataPtr;
    bool hasAttackPower = G(AIData, aiData)->APwrAtk != 0xFF;
    if (!hasAttackPower && G(AIData, aiData)->BeastOutAPwrAtk == 0xFF)
        return none;

    /* The AI's flag check must pass. */
    call_returnBoolIfAIDataFlagsAreSet_8012F3E_result flagsCheck =
        call_returnBoolIfAIDataFlagsAreSet_8012F3E(battleObject);
    if (flagsCheck.z)
        return none;

    /* Look up the current chip in hand; 0xFFFF means there is none. */
    call_getCurChipInBattleHand_8010004_result hand =
        call_getCurChipInBattleHand_8010004(battleObject);
    if (hand.chipId == 0xFFFF)
        return none;

    /* Try to use that chip. Its flags are the routine's final flags. */
    call_ai_tryUseChipFromHand_8013236_result used =
        call_ai_tryUseChipFromHand_8013236(hand.chipId, flagsCheck.flagsCheckResult, ctx4, battleObject, ctx6, ctx7);
    ChipSelectResult result = { used.ctx4, battleObject, used.ctx6, used.ctx7, flags_word_from_zn(used.z, used.n) };
    return result;
}

/* Adapter: reads the entry values, makes one call and writes back the results and flags. */
Next aiTrySelectChipFromHand_801336C(void) {
    ChipSelectResult res = try_select_chip_from_hand(R4, R5, R6, R7);
    R4 = res.ctx4;
    R5 = res.battleObject;
    R6 = res.ctx6;
    R7 = res.ctx7;
    SET_FLAGS_NZ(res.flags_word);
    RETURN_TO_CALLER();
}

/* ── aiAttackingBuster_8013396 ── */
/* register form: calls returnBoolIfAIDataFlagsAreSet_8012F3E outside this file,
 * which has no typed C interface yet. Z set => AI data flags are set. */
static bool ai_flags_set(u32 battle_object) {
    R0 = battle_object;
    GUEST_CALL(returnBoolIfAIDataFlagsAreSet_8012F3E);
    return !ZERO_FLAG();
}

/* True when the battle object's AI is using its buster BP/atk:
 * the BPwrAtk slot is not 0xFF (no override) AND the AI buster flags are set.
 * Returns 1 on a buster attack, 0 otherwise. */
static u32 ai_attacking_buster(BattleObject *battle_object) {
    AIData *ai_data = G(AIData, battle_object->AIDataPtr);
    if (ai_data->BPwrAtk == 0xFF)
        return 0;
    return ai_flags_set((uintptr_t)battle_object) ? 1 : 0;
}

/* aiAttackingBuster_8013396: r5 = battle object, lr = return -> nz c v r0 */
Next aiAttackingBuster_8013396(void) {
    R0 = ai_attacking_buster(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initSlotsOrderPhaseB_80133EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_init_8013B4E_result;
/* register form: generated wrapper: init_8013B4E has no typed C interface yet */
static inline call_init_8013B4E_result call_init_8013B4E(u32 r0, u32 r1, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(init_8013B4E);
    return (call_init_8013B4E_result){ R4, R6, R7 };
}

/* battle_initSlotsOrderPhaseB_80133EC: 080133EC-08013422 THUMB, bn6f asm00_2.s:10686
 *   inputs:  r4 r7 r10 lr
 *   outputs: -
 *   clobbers (unused by callers): nz c v r0 r1 r2 r4 r7 lr
 *   preserved: r3 r5 r6 */

#define SLOT_ORDER_COUNT 7

/* Calls init_8013B4E once for each slot. The slot's byte comes from the table
 * whose address is stored at off_8013410. r4 and r7 are passed in, and each
 * call's returned r4, r6 and r7 feed the next call, as the original's registers do. */
static void init_slot_order_phase_b(u32 r4, u32 r7) {
    u32 table = off_8013410;   /* table pointer loaded from the word at 0x8013410 */
    u32 r6 = table;

    for (s32 slot = 0; slot < SLOT_ORDER_COUNT; slot++) {
        u32 entry = LD8(r6 + slot);
        call_init_8013B4E_result res = call_init_8013B4E(slot, entry, r4, r6, r7);
        r4 = res.r4;
        r6 = res.r6;
        r7 = res.r7;
    }
}

/* Thin adapter. The wrapper calls leave r6 with the callee's value, but the
 * original pops its saved r6 back on return, so restore the entry value.
 * register form: pop {r5,r6,pc} restores the caller's r6, which the wrapper calls overwrite. */
Next battle_initSlotsOrderPhaseB_80133EC(void) {
    u32 entry_r6 = R6;
    init_slot_order_phase_b(R4, R7);
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battle_InitNaviStatsByIndex_8013422 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_navi_stats(u32 stats);
/* generated wrapper: initNaviStats_WithDefaultStatsMaybe_8013438 calls its typed function init_navi_stats directly (C values, no guest registers) */
static inline void call_initNaviStats_WithDefaultStatsMaybe_8013438(u32 stats) {
    init_navi_stats(stats);
}

/* Size in bytes of one Navi battle-stats record. */
#define NAVI_STATS_RECORD_SIZE 0x64

/* Navi stats records are NAVI_STATS_RECORD_SIZE bytes each, starting at eBattleNaviStats0.
 * Initialize the record at the given index with default stats.
 * The wrapper takes a guest address, so the record address is computed as a guest address too. */
static void init_navi_stats_by_index(u32 index) {
    u32 navi_stats = A_eBattleNaviStats0 + index * NAVI_STATS_RECORD_SIZE;
    call_initNaviStats_WithDefaultStatsMaybe_8013438(navi_stats);
}

/* battle_InitNaviStatsByIndex_8013422(r0 = index) -> no results */
Next battle_InitNaviStatsByIndex_8013422(void) {
    init_navi_stats_by_index(R0);
    RETURN_TO_CALLER();
}

/* ── initNaviStats_WithDefaultStatsMaybe_8013438 ── */
/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word(u32 mem, u32 size) {
    R0 = mem;
    R1 = size;
    GUEST_CALL(ZeroFillByWord);
}

/* Initialize a 0x64-byte Navi battle-stats block with default values. */
void init_navi_stats(u32 stats) {
    zero_fill_by_word(stats, 0x64);

    /* Core battle / alliance flags */
    ST8(stats + 0x05, 1);       /* active */
    ST8(stats + 0x07, 0xFF);    /* sentinel: no alliance override */
    ST8(stats + 0x08, 0);
    ST8(stats + 0x09, 4);       /* element type */
    ST8(stats + 0x0A, 5);       /* attack pattern */
    ST8(stats + 0x0B, 5);       /* defense pattern */
    ST8(stats + 0x0C, 1);
    ST8(stats + 0x0D, 0);
    ST8(stats + 0x0E, 0x99);    /* default attack power */
    ST8(stats + 0x12, 0xFF);    /* unassigned support flag */
    ST8(stats + 0x18, 0);
    ST8(stats + 0x19, 0);

    /* Custom chip slot area */
    ST8(stats + 0x20, 1);       /* slot enabled */
    ST8(stats + 0x21, 3);       /* slot count */
    ST8(stats + 0x26, 0);       /* extra chip count */
    ST8(stats + 0x27, 0x1F);    /* HP cap per chip */
    ST8(stats + 0x28, 0);
    ST8(stats + 0x2C, 0);
    ST8(stats + 0x2D, 0);

    /* Ranged-element slots (0x2E–0x30): 0xFF = none */
    for (u32 off = 0x2E; off <= 0x30; off++)
        ST8(stats + off, 0xFF);

    /* HP (halfword): max = current = remaining = 100 */
    ST16(stats + 0x3E, 0x64);
    ST16(stats + 0x40, 0x64);
    ST16(stats + 0x42, 0x64);

    /* Support-chip IDs (0x56–0x5B): 0xFF = none */
    for (u32 off = 0x56; off <= 0x5B; off++)
        ST8(stats + off, 0xFF);

    /* Re-set slot count after loop (original writes 0x21 last) */
    ST8(stats + 0x21, 3);
}

/* initNaviStats_WithDefaultStatsMaybe_8013438(r0 = Navi stats block address) */
Next initNaviStats_WithDefaultStatsMaybe_8013438(void) {
    init_navi_stats(R0);
    RETURN_TO_CALLER();
}

/* ── initBattleNaviData_8013554 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

u32 get_navi_stats_hword(u32 record, u32 field_offset);
/* generated wrapper: GetNaviStatsHword calls its typed function get_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsHword(u32 record, u32 field_offset) {
    return get_navi_stats_hword(record, field_offset);
}

/* Initialize a Navi/battle-object struct: zero-fill 100 bytes, write default
 * byte fields, query a Navi stat hword into three adjacent slots, then fill
 * two byte ranges with 0xFF sentinel markers.
 * All writes target the block at 'base' (originally r0 held into r4). */
static void init_navi_struct(u32 base) {
    call_ZeroFillByWord(base, ZERO_FILL_NAVI_DATA);

    /* Fixed byte fields */
    ST8(base + 0x04, 0x46);   /* navi identity */
    ST8(base + 0x05, 0xFF);
    ST8(base + 0x07, 0xFF);
    ST8(base + 0x08, 0x00);
    ST8(base + 0x09, 0x04);
    ST8(base + 0x0A, 0x05);
    ST8(base + 0x0B, 0x05);
    ST8(base + 0x0C, 0x01);
    ST8(base + 0x0D, 0x00);
    ST8(base + 0x0E, 0x99);
    ST8(base + 0x12, 0xFF);
    ST8(base + 0x18, 0x00);
    ST8(base + 0x19, 0x00);
    ST8(base + 0x26, 0x00);
    ST8(base + 0x27, 0x1F);
    ST8(base + 0x28, 0x00);

    /* One stat query fills three hword slots */
    u32 stat = call_GetNaviStatsHword(1, 0x42);
    ST16(base + 0x40, stat);
    ST16(base + 0x42, stat);
    ST16(base + 0x3E, stat);

    /* Remaining byte fields */
    ST8(base + 0x29, 0x07);
    ST8(base + 0x2C, 0x00);
    ST8(base + 0x2D, 0x00);

    /* Sentinel range 0x2E..0x30 = 0xFF */
    for (u32 off = 0x2E; off <= 0x30; off++)
        ST8(base + off, 0xFF);

    /* Sentinel range 0x56..0x5B = 0xFF */
    for (u32 off = 0x56; off <= 0x5B; off++)
        ST8(base + off, 0xFF);
}

/* initBattleNaviData_8013554(r0 = navi struct base, r10 for stats call) -> preserved r4 */
Next initBattleNaviData_8013554(void) {
    init_navi_struct(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initChipSelectState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord_battle_initChipSelectState(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

u32 get_navi_stats_hword(u32 record, u32 field_offset);
/* generated wrapper: GetNaviStatsHword calls its typed function get_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsHword_battle_initChipSelectState(u32 record, u32 field_offset) {
    return get_navi_stats_hword(record, field_offset);
}

enum {
    CHIP_SELECT_STATE_SIZE = 0x64,
    CHIP_SELECT_NAVI_INDEX = 1,
    CHIP_SELECT_NAVI_STAT  = 0x42
};

/* Reset the battle chip select (Custom screen) state block to its starting values. */
static void init_chip_select_state(u32 state) {
    call_ZeroFillByWord_battle_initChipSelectState(state, CHIP_SELECT_STATE_SIZE);

    ST8(state + 0x04, 0x4C);
    ST8(state + 0x44, 0x4B);
    ST8(state + 0x05, 0xFF);
    ST8(state + 0x07, 0xFF);
    ST8(state + 0x18, 0);
    ST8(state + 0x19, 0);
    ST8(state + 0x08, 0);
    ST8(state + 0x09, 4);
    ST8(state + 0x0A, 5);
    ST8(state + 0x0B, 5);
    ST8(state + 0x0C, 1);
    ST8(state + 0x0D, 0);
    ST8(state + 0x26, 0);
    ST8(state + 0x12, 0xFF);
    ST8(state + 0x27, 0x1F);
    ST8(state + 0x28, 0);
    ST8(state + 0x0E, 0x99);

    /* The same navi stat seeds three halfword fields. */
    u32 navi_stat = call_GetNaviStatsHword_battle_initChipSelectState(CHIP_SELECT_NAVI_INDEX, CHIP_SELECT_NAVI_STAT);
    ST16(state + 0x40, navi_stat);
    ST16(state + 0x42, navi_stat);
    ST16(state + 0x3E, navi_stat);

    ST8(state + 0x2C, 0);
    ST8(state + 0x29, 0x0A);
    ST8(state + 0x2D, 0);

    /* Mark both slot lists as empty (0xFF). */
    for (u32 offset = 0x2E; offset <= 0x30; offset++)
        ST8(state + offset, 0xFF);
    for (u32 offset = 0x56; offset <= 0x5B; offset++)
        ST8(state + offset, 0xFF);
}

/* battle_initChipSelectState(r0 = state block); r4 is left as on entry */
Next battle_initChipSelectState(void) {
    init_chip_select_state(R0);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsAddr ── */
/* GetBattleNaviStatsAddr: returns the address of a navi's stats entry.
 * The index is multiplied by the entry size and offset by the table base.
 * The flags come from the final add (scaled + base), as in the original. */
typedef struct {
    u32 entry_address;  /* stats entry address (r0) */
    u32 entry_offset;   /* navi index * entry size */
    u32 table_base;     /* table base address (r1) */
} NaviStatsAddr;

static NaviStatsAddr navi_stats_addr(u32 navi_index) {
    NaviStatsAddr s;
    s.entry_offset = navi_index * sizeof(NaviStats);
    s.table_base = A_eBattleNaviStats0;
    s.entry_address = s.entry_offset + s.table_base;
    return s;
}

/* GetBattleNaviStatsAddr(r0 = index) -> r0 = entry address, r1 = table base */
Next GetBattleNaviStatsAddr(void) {
    NaviStatsAddr s = navi_stats_addr(R0);
    R0 = s.entry_address;
    R1 = s.table_base;
    SET_FLAGS_ADD(s.entry_offset, s.table_base);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStats2034A60Addr ── */
/* Address of the NaviStats record with the given index in the battle table.
 * Returns eBattleNaviStats2034A60 + index * sizeof(NaviStats). */
u32 battle_navi_stats_addr(u32 index) {
    return A_eBattleNaviStats2034A60 + index * sizeof(NaviStats);
}

/* GetBattleNaviStats2034A60Addr(r0 = record index) -> r0 (address of that record) */
Next GetBattleNaviStats2034A60Addr(void) {
    R0 = battle_navi_stats_addr(R0);
    RETURN_TO_CALLER();
}

/* ── SetBattleNaviStatsByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetBattleNaviStatsAddr_result_SetBattleNaviStatsByte;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_SetBattleNaviStatsByte call_GetBattleNaviStatsAddr_SetBattleNaviStatsByte(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_SetBattleNaviStatsByte){ R0 };
}

/* Store the low byte of `value` at byte offset `offset` inside the NaviStats block
 * for the given alliance. The original's pop restores r6 and r7 to their entry
 * values, so this routine leaves them alone. */
static void store_navi_stats_byte(u32 alliance, u32 offset, u32 value) {
    u32 stats = call_GetBattleNaviStatsAddr_SetBattleNaviStatsByte(alliance).r0;
    ST8(stats + offset, value);
}

/* SetBattleNaviStatsByte(r0 = alliance, r1 = offset, r2 = value) */
Next SetBattleNaviStatsByte(void) {
    store_navi_stats_byte(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    NaviStats *stats;   /* the navi's entry in the battle navi stats table */
    u32 second_result;  /* second result of the call, not used here */
    bool carry;
    bool overflow;
} call_GetBattleNaviStatsAddr_result_GetBattleNaviStatsByte;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_GetBattleNaviStatsByte call_GetBattleNaviStatsAddr_GetBattleNaviStatsByte(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_GetBattleNaviStatsByte){ G(NaviStats, R0), R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Returns one byte of a Navi's stats block: the byte at `offset` within the
 * NaviStats record for `alliance`. The offset is chosen by the caller at run
 * time, so there is no field name for it; the byte is indexed from the record. */
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    NaviStats *stats = call_GetBattleNaviStatsAddr_GetBattleNaviStatsByte(alliance).stats;
    return ((u8 *)stats)[offset];
}

/* Adapter: alliance and offset arrive in the first two argument registers,
 * the stats byte is returned in the first. The second register and the flags
 * are left as the stats-address call leaves them. */
Next GetBattleNaviStatsByte(void) {
    R0 = get_navi_stats_byte_GetBattleNaviStatsByte(R0, R1);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsSignedByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetBattleNaviStatsAddr_result;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result call_GetBattleNaviStatsAddr(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result){ R0 };
}

/* Read one signed byte from a NaviStats record.
 * r0 selects which alliance record GetBattleNaviStatsAddr returns,
 * r1 is the byte offset within that record. The value is sign-extended.
 * The original borrows r6 only as scratch and restores it with the pop,
 * so r6 ends the call exactly as it began. */
static s32 get_navi_stats_s8(u32 alliance, u32 offset) {
    u32 stats = call_GetBattleNaviStatsAddr(alliance).r0;
    return LDS8(stats + offset);
}

/* GetBattleNaviStatsSignedByte(r0 = alliance, r1 = offset) -> r0 */
Next GetBattleNaviStatsSignedByte(void) {
    R0 = (u32)get_navi_stats_s8(R0, R1);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsHword ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetBattleNaviStatsAddr_result_GetBattleNaviStatsHword;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_GetBattleNaviStatsHword call_GetBattleNaviStatsAddr_GetBattleNaviStatsHword(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_GetBattleNaviStatsHword){ R0 };
}

/* GetBattleNaviStatsHword: returns the halfword at (NaviStats + offset) for the given alliance.
 * r0 = alliance (bool), r1 = byte offset into the NaviStats struct. Result is zero-extended into r0. */
u32 get_navi_stats_hword_GetBattleNaviStatsHword(u32 alliance, u32 offset) {
    u32 navi_stats = call_GetBattleNaviStatsAddr_GetBattleNaviStatsHword(alliance).r0;
    return LD16(navi_stats + offset);
}

/* GetBattleNaviStatsHword(r0 = alliance, r1 = offset) -> r0 */
Next GetBattleNaviStatsHword(void) {
    R0 = get_navi_stats_hword_GetBattleNaviStatsHword(R0, R1);
    RETURN_TO_CALLER();
}

/* ── SetNaviStatsByte ── */
/* Writes the low byte of `value` into the navi-stats record at `field`.
 * `flag` is normalized to 0 or 1 and selects which record is used
 * (records are oNaviStats_Size bytes apart). Returns that record's address. */
static u32 set_navi_stats_byte(u32 flag, u32 field, u8 value) {
    u32 record_index = (flag != 0);
    u32 record = (uintptr_t)eToolkit.NaviStatsPtr + record_index * sizeof(NaviStats);
    ST8(record + field, value);
    return record;
}

/* SetNaviStatsByte(r0 = flag, r1 = field, r2 = value) -> r3 = record address */
Next SetNaviStatsByte(void) {
    R3 = set_navi_stats_byte(R0, R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsByte ── */
/* Result of looking up a NaviStats record: the byte at the field offset, and the record's address. */
typedef struct {
    u32 record_addr;
    u32 value;
} NaviStatsLookup;

/* Picks the navi stats record (0 = first, nonzero = second), then reads the byte at field_offset. */
static NaviStatsLookup navi_stats_lookup(u32 record_flag, u32 field_offset) {
    NaviStatsLookup out;
    u32 record_index;
    NaviStats *navi_stats_base;

    if (record_flag != 0)
        record_index = 1;
    else
        record_index = 0;

    navi_stats_base = G(NaviStats, eToolkit.NaviStatsPtr);
    out.record_addr = (uintptr_t)navi_stats_base + record_index * sizeof(NaviStats);
    out.value = LD8(out.record_addr + field_offset);
    return out;
}

/* GetNaviStatsByte: 08013704-08013718 THUMB, bn6f asm00_2.s:11192
 * inputs: r0 r1 r10 lr   outputs: r0 r3   clobbers: nz c v   preserved: - */
Next GetNaviStatsByte(void) {
    NaviStatsLookup lookup = navi_stats_lookup(R0, R1);
    R0 = lookup.value;
    R3 = lookup.record_addr;
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsHword ── */
/* Read a halfword from one of the two Navi stats records.
 * A nonzero selector means the second record. The records are located through
 * the active toolkit's NaviStatsPtr. Returns the halfword at
 * [base + selector*size + field_offset]. */
u32 get_navi_stats_hword(u32 record, u32 field_offset) {
    if (record != 0)
        record = 1;                       /* any nonzero selector means the second record */

    NaviStats *base = G(NaviStats, eToolkit.NaviStatsPtr);
    return LD16((uintptr_t)base + record * sizeof(NaviStats) + field_offset);
}

Next GetNaviStatsHword(void) {
    R0 = get_navi_stats_hword(R0, R1);
    RETURN_TO_CALLER();
}

/* ── SetBattleNaviStatsByte_AllianceFromBattleObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n, c, v; } call_GetBattleNaviStatsAddr_result_SetBattleNaviStatsByte_AllianceFromBattleObject;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_SetBattleNaviStatsByte_AllianceFromBattleObject call_GetBattleNaviStatsAddr_SetBattleNaviStatsByte_AllianceFromBattleObject(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_SetBattleNaviStatsByte_AllianceFromBattleObject){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Store the low byte of `value` at NaviStats[offset], where NaviStats belongs to
 * the alliance byte of the battle object at `battle_object`.
 * GetBattleNaviStatsAddr returns the NaviStats pointer in r0, and its r1 and flags
 * are left in place by the call. */
static void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value) {
    u8 alliance = battle_object->Alliance;
    call_GetBattleNaviStatsAddr_result_SetBattleNaviStatsByte_AllianceFromBattleObject navi = call_GetBattleNaviStatsAddr_SetBattleNaviStatsByte_AllianceFromBattleObject(alliance);
    ST8(navi.r0 + offset, value);
}

/* SetBattleNaviStatsByte_AllianceFromBattleObject(r1 = offset, r2 = value, r5 = battle object) */
Next SetBattleNaviStatsByte_AllianceFromBattleObject(void) {
    set_navi_stats_byte_for_object(G(BattleObject, R5), R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── SetBattleNaviStatsHword_AllianceFromBattleObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetBattleNaviStatsAddr_result_SetBattleNaviStatsHword_AllianceFromBattleObject;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_SetBattleNaviStatsHword_AllianceFromBattleObject call_GetBattleNaviStatsAddr_SetBattleNaviStatsHword_AllianceFromBattleObject(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_SetBattleNaviStatsHword_AllianceFromBattleObject){ R0 };
}

/* Write one halfword field of the NaviStats belonging to the battle object's side
 * (its alliance picks which navi's stats are changed). */
static void set_navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset, u16 value) {
    u8 alliance = battle_object->Alliance;
    u32 navi_stats = call_GetBattleNaviStatsAddr_SetBattleNaviStatsHword_AllianceFromBattleObject(alliance).r0;

    ST16(navi_stats + stat_offset, value);
}

/* SetBattleNaviStatsHword_AllianceFromBattleObject(r5 = battle object,
 *                                                  r1 = NaviStats field offset,
 *                                                  r2 = value)
 * r6 and r7 are left as they were on entry. */
Next SetBattleNaviStatsHword_AllianceFromBattleObject(void) {
    set_navi_stats_hword_for_object(G(BattleObject, R5), R1, (u16)R2);
    RETURN_TO_CALLER();
}

/* ── GetBattleNaviStatsHword_AllianceFromBattleObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool c, v; } call_GetBattleNaviStatsAddr_result_GetBattleNaviStatsHword_AllianceFromBattleObject;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_GetBattleNaviStatsHword_AllianceFromBattleObject call_GetBattleNaviStatsAddr_GetBattleNaviStatsHword_AllianceFromBattleObject(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_GetBattleNaviStatsHword_AllianceFromBattleObject){ R0, R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Read the 16-bit NaviStats field at byte offset `stat_offset` within the
 * stats block of the battle object's alliance. */
static u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset) {
    u8 alliance = battle_object->Alliance;
    call_GetBattleNaviStatsAddr_result_GetBattleNaviStatsHword_AllianceFromBattleObject stats = call_GetBattleNaviStatsAddr_GetBattleNaviStatsHword_AllianceFromBattleObject(alliance);
    return LD16(stats.r0 + stat_offset);
}

/* r0 = halfword at (NaviStats for the object's alliance) + r1.
 * r1 and the flags c/v are left as the GetBattleNaviStatsAddr call left them. */
Next GetBattleNaviStatsHword_AllianceFromBattleObject(void) {
    R0 = navi_stats_hword_for_object(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── SetCurPETNaviStatsByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi_SetCurPETNaviStatsByte(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

/* Navi stat record addressed by a PET-navi index: the scaled index and the record's address. */
typedef struct {
    u32 base;   /* Toolkit->NaviStatsPtr */
    u32 scaled; /* navi index * oNaviStats_Size */
    u32 entry;  /* base + scaled: address of the navi's stats record */
} NaviStatsSlot;

/* Look up the current PET navi's stats record and store one byte at the given offset into it.
 * Returns the addresses involved so the adapter can set the flags and registers. */
static NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value) {
    NaviStatsSlot slot;
    u32 navi_index = call_GetNaviStatsIndexGivenCurPETNavi_SetCurPETNaviStatsByte(navi_arg);

    slot.scaled = navi_index * sizeof(NaviStats);
    slot.base = (uintptr_t)eToolkit.NaviStatsPtr;
    slot.entry = slot.base + slot.scaled;
    ST8(slot.entry + offset, value);
    return slot;
}

/* SetCurPETNaviStatsByte: the navi arg, byte offset and value arrive as the adapter's inputs;
 * the toolkit is always A_eToolkit.
 * Outputs: the scaled index, the record address, and flags from base + scaled.
 * The offset and value are preserved. */
Next SetCurPETNaviStatsByte(void) {
    NaviStatsSlot slot = store_cur_pet_navi_stats_byte(R0, R1, (u8)R2);
    R0 = slot.scaled;
    R3 = slot.entry;
    SET_FLAGS_ADD(slot.base, slot.scaled);
    RETURN_TO_CALLER();
}

/* ── GetCurPETNaviStatsByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

/* GetCurPETNaviStatsByte: returns the byte at byte_offset inside the NaviStats entry
 * of the PET's current navi, along with the entry address and the operands of the
 * final table + entry_offset addition, which set the condition flags. */

typedef struct {
    u32 value;         /* the byte read from the entry */
    u32 entry;         /* address of the NaviStats entry */
    u32 table;         /* NaviStats table pointer (first operand of the flag-setting add) */
    u32 entry_offset;  /* index * size of one entry (second operand of the flag-setting add) */
} NaviStatsByteResult;

static NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset) {
    NaviStatsByteResult res;

    /* The index lookup runs first and may change memory, so the table pointer is read after it. */
    u32 stats_index = call_GetNaviStatsIndexGivenCurPETNavi(pet_navi);
    NaviStats *stats_table = eToolkit.NaviStatsPtr;
    NaviStats *stats = &stats_table[stats_index];
    /* The caller picks the field by its byte position, so view the entry as bytes. */
    const u8 *stats_bytes = (const u8 *)stats;

    res.entry_offset = stats_index * sizeof(NaviStats);
    res.table = (uintptr_t)stats_table;
    res.entry = (uintptr_t)stats;
    res.value = stats_bytes[byte_offset];
    return res;
}

/* GetCurPETNaviStatsByte(navi arg, byte offset) -> value, entry address, flags */
Next GetCurPETNaviStatsByte(void) {
    NaviStatsByteResult res = find_curpet_navi_stats_byte(R0, R1);
    R0 = res.value;
    R3 = res.entry;
    SET_FLAGS_ADD(res.table, res.entry_offset);
    RETURN_TO_CALLER();
}

/* ── SetCurPETNaviStatsHword ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi_SetCurPETNaviStatsHword(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

/* Result of locating a PET navi's stats entry: the byte offset of the entry
 * within the stats table, the table base, and the resulting entry address. */
typedef struct {
    u32 byte_offset;  /* navi stats slot * size of one entry */
    u32 stats_base;   /* Toolkit->NaviStatsPtr */
    u32 entry_addr;   /* stats_base + byte_offset */
} NaviStatsEntryAddr;

/* Store the low halfword of value at field_offset inside the current PET navi's stats entry.
 * Returns the entry's offset and addresses, which the original leaves behind for its caller. */
static NaviStatsEntryAddr set_cur_pet_navi_stats_hword(u32 navi, u32 field_offset, u32 value) {
    NaviStatsEntryAddr loc;

    u32 navi_index = call_GetNaviStatsIndexGivenCurPETNavi_SetCurPETNaviStatsHword(navi);
    NaviStats *stats_table = eToolkit.NaviStatsPtr;
    NaviStats *entry = &stats_table[navi_index];

    loc.byte_offset = navi_index * sizeof(NaviStats);
    loc.stats_base = (uintptr_t)stats_table;
    loc.entry_addr = (uintptr_t)entry;

    /* the caller chooses which field, as a byte offset into the entry */
    u8 *entry_bytes = (u8 *)entry;
    *(u16 *)&entry_bytes[field_offset] = value;
    return loc;
}

/* SetCurPETNaviStatsHword(r0 = navi, r1 = field offset, r2 = value)
 * Flags come from the final ADDS (stats_base + byte_offset); r1 and r2 are preserved. */
Next SetCurPETNaviStatsHword(void) {
    NaviStatsEntryAddr loc = set_cur_pet_navi_stats_hword(R0, R1, R2);
    R0 = loc.byte_offset;
    R3 = loc.entry_addr;
    SET_FLAGS_ADD(loc.stats_base, loc.byte_offset);
    RETURN_TO_CALLER();
}

/* ── GetCurPETNaviStatsHword ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi_GetCurPETNaviStatsHword(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

/* Result of get_cur_pet_navi_stats_hword: the stat value and the address of the
 * selected stat entry (stats block base + navi index * entry size). */
typedef struct {
    u32 value;
    u32 entry_addr;
} NaviStatHword;

/* Returns Toolkit->NaviStatsPtr[navi_index * oNaviStats_Size + which_stat],
 * where navi_index comes from the current PET navi. */
static NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat) {
    NaviStatHword result;
    u32 navi_index = call_GetNaviStatsIndexGivenCurPETNavi_GetCurPETNaviStatsHword(which_navi);
    NaviStats *stats_base = G(NaviStats, eToolkit.NaviStatsPtr);

    result.entry_addr = (uintptr_t)stats_base + navi_index * sizeof(NaviStats);
    result.value = LD16(result.entry_addr + which_stat);
    return result;
}

/* GetCurPETNaviStatsHword: which_navi and which_stat come in; the stat value
 * and the entry address go out. */
Next GetCurPETNaviStatsHword(void) {
    NaviStatHword lookup = get_cur_pet_navi_stats_hword(R0, R1);
    R0 = lookup.value;
    R3 = lookup.entry_addr;
    RETURN_TO_CALLER();
}

/* ── battle_applyNaviStartupState_8013892 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetBattleNaviStatsAddr_result_sub_8013892;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_sub_8013892 call_GetBattleNaviStatsAddr_sub_8013892(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_sub_8013892){ R0 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_sub_8013892(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013892;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013892 call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013892(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013892){ R0, R1, R6 };
}

u32 get_constant_0x80(void);
/* generated wrapper: sub_8015C2C calls its typed function get_constant_0x80 directly (C values, no guest registers) */
static inline u32 call_sub_8015C2C(void) {
    return get_constant_0x80();
}

typedef struct { u32 r6, r7; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013892;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013892 call_SetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013892(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013892){ R6, R7 };
}

typedef struct { u32 r1, r3; } call_battle_installBarrier_result;
/* register form: generated wrapper: battle_installBarrier has no typed C interface yet */
static inline call_battle_installBarrier_result call_battle_installBarrier(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_installBarrier);
    return (call_battle_installBarrier_result){ R1, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6; } call_sub_80E0D98_result;
/* register form: generated wrapper: sub_80E0D98 has no typed C interface yet */
static inline call_sub_80E0D98_result call_sub_80E0D98(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_80E0D98);
    return (call_sub_80E0D98_result){ R2, R3, R4, R5, R6 };
}

typedef struct { u32 r3; } call_ai_clearCounterHitChainFlag_result_sub_8013892;
/* register form: generated wrapper: ai_clearCounterHitChainFlag has no typed C interface yet */
static inline call_ai_clearCounterHitChainFlag_result_sub_8013892 call_ai_clearCounterHitChainFlag_sub_8013892(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearCounterHitChainFlag);
    return (call_ai_clearCounterHitChainFlag_result_sub_8013892){ R3 };
}

/* NaviStats byte indices used here */
enum {
    NAVI_STAT_STARTING_BARRIER = 0x06,
    NAVI_STAT_0E = 0x0E,
    NAVI_STAT_0F = 0x0F,
    NAVI_STAT_KEEP_COUNTER_CHAIN = 0x21
};

#define BATTLE_EFFECTS_REFRESH_STAT_0E (0x8 | 0x10000)

/* register form: ends by branching into loc_8013918 (shared with the following function), which
 * expects the NaviStats pointer in r6, the AI data in r7 and pops this function's {r6, r7, lr}
 * frame, so the frame and those registers must be set up as in the original. */
static void init_navi_battle_state(u32 object, u32 r2) {
    u32 return_address = LR;

    SP -= 12;
    ST32(SP, R6);
    ST32(SP + 4, R7);
    ST32(SP + 8, return_address);

    R6 = call_GetBattleNaviStatsAddr_sub_8013892(LD8(object + oBattleObject_Alliance)).r0;
    R7 = LD32(object + oBattleObject_AIDataPtr);
    ST16(object + oBattleObject_StaminaDamageCounterDisabler, 10);

    /* Refresh stat 0x0E if the battle effects ask for it or it is not 0xFF */
    u32 effects = call_GetBattleEffects_sub_8013892();
    bool refresh = (effects & BATTLE_EFFECTS_REFRESH_STAT_0E) != 0;
    if (!refresh) {
        u32 current = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013892(NAVI_STAT_0E, object).r0;
        refresh = current != 0xFF;
    }
    if (refresh) {
        (void)call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013892(NAVI_STAT_0F, object); /* result unused */
        r2 = call_sub_8015C2C();
        (void)call_SetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013892(NAVI_STAT_0E, r2, object);
    }

    /* Install the navi's starting barrier and spawn its visual */
    u32 barrier = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013892(NAVI_STAT_STARTING_BARRIER, object).r0;
    if (barrier != 0) {
        SP -= 4;
        ST32(SP, barrier);
        call_battle_installBarrier_result installed = call_battle_installBarrier(barrier, object);

        /* the same stack slot now saves r7 around the visual's spawn */
        ST32(SP, R7);
        u32 visual_slot = LD32(object + oBattleObject_AIDataPtr) + 0x60;
        (void)call_sub_80E0D98(installed.r1, r2, installed.r3, barrier, object, visual_slot);
        R7 = LD32(SP);
        SP += 4;
    }

    u32 keep_chain = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013892(NAVI_STAT_KEEP_COUNTER_CHAIN, object).r0;
    if (keep_chain == 0)
        (void)call_ai_clearCounterHitChainFlag_sub_8013892(object);

    /* Shared tail: finishes the setup and pops the frame */
    GUEST_CALL(loc_8013918);
    LR = return_address;
}

/* battle_applyNaviStartupState_8013892(r2, r5 = battle object) -> r3, r4, r6, r7 as left by the callees and shared tail */
Next battle_applyNaviStartupState_8013892(void) {
    init_navi_battle_state(R5, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_playerCounterSpawnPinkRingIfReady_80139C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_playerCounterSpawnPinkRingIfReady_80139C4;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_playerCounterSpawnPinkRingIfReady_80139C4 call_callPossiblyGetBattleEmotion_8015B54_battleObject_playerCounterSpawnPinkRingIfReady_80139C4(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_playerCounterSpawnPinkRingIfReady_80139C4){ R0, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r5; } call_SpawnCounterPinkRingMaybe_80C4C12_result;
/* register form: generated wrapper: SpawnCounterPinkRingMaybe_80C4C12 has no typed C interface yet */
static inline call_SpawnCounterPinkRingMaybe_80C4C12_result call_SpawnCounterPinkRingMaybe_80C4C12(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(SpawnCounterPinkRingMaybe_80C4C12);
    return (call_SpawnCounterPinkRingMaybe_80C4C12_result){ R5 };
}

/* If the player's battle object is alive, is a player-type actor with a low AI index,
 * its emotion state is 2, and its AI script offset is 0, spawn the counter pink ring.
 * Returns the object pointer (r5): the spawned result, or obj unchanged if nothing spawns. */
static u32 player_counter_spawn_pink_ring_if_ready(u32 r4, BattleObject *obj) {
    AIData *aiData = G(AIData, obj->AIDataPtr);

    if (obj->HP == 0)
        return (u32)(uintptr_t)obj;
    if (aiData->ActorType != ACTOR_TYPE_PLAYER)
        return (u32)(uintptr_t)obj;
    if (aiData->AIIndex > 0xB)
        return (u32)(uintptr_t)obj;

    call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_playerCounterSpawnPinkRingIfReady_80139C4 emotion =
        call_callPossiblyGetBattleEmotion_8015B54_battleObject_playerCounterSpawnPinkRingIfReady_80139C4(obj->Alliance);
    if (emotion.r0 != 2)
        return emotion.r5;

    u32 scriptOffsetPtr = (uintptr_t)aiData + oAIData_AIScriptOffset;
    if (LD32(scriptOffsetPtr) != 0)
        return emotion.r5;

    return call_SpawnCounterPinkRingMaybe_80C4C12(4, emotion.r2, 0x10, emotion.r4,
                                                  emotion.r5, scriptOffsetPtr).r5;
}

/* r4 = unused by callers' state, r5 = battle object -> r5; r7 is saved/restored like the original's push/pop */
Next battleObject_playerCounterSpawnPinkRingIfReady_80139C4(void) {
    u32 savedR7 = R7;
    R5 = player_counter_spawn_pink_ring_if_ready(R4, G(BattleObject, R5));
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_applyStatusEffectOnTurnEnd_80139F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_applyStatusEffectOnTurnEnd_80139F6;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_applyStatusEffectOnTurnEnd_80139F6 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_applyStatusEffectOnTurnEnd_80139F6(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_applyStatusEffectOnTurnEnd_80139F6){ R0, R6 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_battleObject_applyStatusEffectOnTurnEnd_80139F6;
/* register form: generated wrapper: GetBattleNaviStatsHword_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_battleObject_applyStatusEffectOnTurnEnd_80139F6 call_GetBattleNaviStatsHword_AllianceFromBattleObject_battleObject_applyStatusEffectOnTurnEnd_80139F6(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsHword_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_battleObject_applyStatusEffectOnTurnEnd_80139F6){ R0, R6 };
}

typedef struct { u32 r6, r7; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_applyStatusEffectOnTurnEnd_80139F6;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_applyStatusEffectOnTurnEnd_80139F6 call_SetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_applyStatusEffectOnTurnEnd_80139F6(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_applyStatusEffectOnTurnEnd_80139F6){ R6, R7 };
}

typedef struct { u32 r2, r3, r4, r6, r7; } call_battle_resetNaviBattleState_result;
/* register form: generated wrapper: battle_resetNaviBattleState has no typed C interface yet */
static inline call_battle_resetNaviBattleState_result call_battle_resetNaviBattleState(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetNaviBattleState);
    return (call_battle_resetNaviBattleState_result){ R2, R3, R4, R6, R7 };
}

typedef struct { u32 r5, r7, r8, r9, r10, r11, r12; } call_sub_80140EE_result;
/* register form: generated wrapper: sub_80140EE has no typed C interface yet */
static inline call_sub_80140EE_result call_sub_80140EE(u32 r4, u32 r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_80140EE);
    return (call_sub_80140EE_result){ R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_object_spawnRelatedChildEffect_80E08C4_result;
/* register form: generated wrapper: object_spawnRelatedChildEffect_80E08C4 has no typed C interface yet */
static inline call_object_spawnRelatedChildEffect_80E08C4_result call_object_spawnRelatedChildEffect_80E08C4(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(object_spawnRelatedChildEffect_80E08C4);
    return (call_object_spawnRelatedChildEffect_80E08C4_result){ R1, R2, R3, R5, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleObject_applyStatusEffectOnTurnEnd_80139F6;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_applyStatusEffectOnTurnEnd_80139F6 call_PlaySoundEffect_battleObject_applyStatusEffectOnTurnEnd_80139F6(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_applyStatusEffectOnTurnEnd_80139F6){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r4, r6, r7; } call_sub_801393A_result;
/* register form: generated wrapper: sub_801393A has no typed C interface yet */
static inline call_sub_801393A_result call_sub_801393A(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_801393A);
    return (call_sub_801393A_result){ R2, R3, R4, R6, R7 };
}

typedef struct { u32 r5, r7, r8, r9, r10, r11, r12; } call_sub_801469C_result;
/* register form: generated wrapper: sub_801469C has no typed C interface yet */
static inline call_sub_801469C_result call_sub_801469C(u32 r2, u32 r3, u32 r4, u32 r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_801469C);
    return (call_sub_801469C_result){ R5, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: ai_refreshNaviAiDataFromStats_800FF5E has no typed C interface yet */
static inline void call_sub_800FF5E(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_refreshNaviAiDataFromStats_800FF5E);
}

/* Status IDs read from the collision data at turn end (oCollisionData + 0xA4). */
#define STATUS_NONE              0x00
#define STATUS_STAT_ADD_CAPPED_A 0x18   /* add to a byte stat, capped at 7 */
#define STATUS_STAT_ADD_CAPPED_B 0x19
#define STATUS_STAT_ADD_HWORD    0x54   /* add to a halfword stat */
#define STATUS_FIRST_UNAPPLIED   0x64   /* stat IDs >= this are not written back */
#define STATUS_SET_STAT_14       0xFF
#define STATUS_SET_12_4_13_4     0xFE
#define STATUS_RESET_NAVI        0xFB
#define STATUS_SET_12_4_13_2     0xFA
#define STATUS_SET_12_4_13_1     0xF9
#define STATUS_SPAWN_EFFECT      0xF8
#define STATUS_SET_12_3_13_1     0xF5

#define COLLISION_STATUS_ID      0xA4
#define COLLISION_STATUS_AMOUNT  0xA5
#define NAVI_STAT_12             0x12
#define NAVI_STAT_13             0x13
#define NAVI_STAT_14             0x14

/* Sets navi stats 0x12 and 0x13 of the object's side. */
static void set_navi_stats_12_13(u32 obj, u32 value12, u32 value13) {
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_applyStatusEffectOnTurnEnd_80139F6(NAVI_STAT_12, value12, obj);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_applyStatusEffectOnTurnEnd_80139F6(NAVI_STAT_13, value13, obj);
}

/* At turn end, apply the pending status effect stored in the object's collision
 * data to the navi stats of its side, then run the common follow-up. */
static void apply_status_effect_on_turn_end(u32 obj, u32 r7, u32 r8, u32 r9,
                                            u32 r11, u32 r12) {
    CollisionData *collision = G(CollisionData, G(BattleObject, obj)->CollisionDataPtr);
    u32 status = LD8((u32)(uintptr_t)collision + COLLISION_STATUS_ID);

    if (status != STATUS_NONE) {
        u32 amount = LD8((u32)(uintptr_t)collision + COLLISION_STATUS_AMOUNT);
        u32 stat = status;          /* stat written back at the end */
        u32 new_value = amount;
        bool write_stat = true;

        if (status == STATUS_STAT_ADD_CAPPED_A || status == STATUS_STAT_ADD_CAPPED_B) {
            u32 current = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_applyStatusEffectOnTurnEnd_80139F6(status, obj).r0;
            new_value = amount + current;
            if ((s32)new_value > 7)
                new_value = 7;
        } else if (status == STATUS_STAT_ADD_HWORD) {
            u32 current = call_GetBattleNaviStatsHword_AllianceFromBattleObject_battleObject_applyStatusEffectOnTurnEnd_80139F6(status, obj).r0;
            new_value = amount + current;
        } else if (status == STATUS_SET_STAT_14) {
            stat = NAVI_STAT_14;
            u32 current = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_applyStatusEffectOnTurnEnd_80139F6(NAVI_STAT_14, obj).r0;
            /* adds/ble: keep current+4 only if that sum is <= 0, else 4 */
            if ((s64)(s32)current + 4 <= 0)
                new_value = current + 4;
            else
                new_value = 4;
        } else if (status == STATUS_SET_12_4_13_4) {
            set_navi_stats_12_13(obj, 4, 4);
            write_stat = false;
        } else if (status == STATUS_RESET_NAVI) {
            call_battle_resetNaviBattleState(obj);
            write_stat = false;
        } else if (status == STATUS_SET_12_4_13_2) {
            set_navi_stats_12_13(obj, 4, 2);
            write_stat = false;
        } else if (status == STATUS_SET_12_4_13_1) {
            set_navi_stats_12_13(obj, 4, 1);
            write_stat = false;
        } else if (status == STATUS_SPAWN_EFFECT) {
            obj = call_sub_80140EE((u32)(uintptr_t)collision, obj, r7, r8, r9, r11, r12).r5;
            u32 x = LD32(obj + 0x34);
            u32 y = LD32(obj + 0x38);
            u32 z = LD32(obj + 0x3C) + 0x100000;
            obj = call_object_spawnRelatedChildEffect_80E08C4(x, y, z, 0xE, obj).r5;
            obj = call_PlaySoundEffect_battleObject_applyStatusEffectOnTurnEnd_80139F6(0x8E, y).r5;
            write_stat = false;
        } else if (status == STATUS_SET_12_3_13_1) {
            set_navi_stats_12_13(obj, 3, 1);
            write_stat = false;
        }

        if (write_stat && stat < STATUS_FIRST_UNAPPLIED) {
            call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_applyStatusEffectOnTurnEnd_80139F6 set =
                call_SetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_applyStatusEffectOnTurnEnd_80139F6(stat, new_value, obj);
            call_sub_801393A_result upd = call_sub_801393A(obj, set.r6, set.r7);
            obj = call_sub_801469C(upd.r2, upd.r3, upd.r4, obj, upd.r7,
                                   r8, r9, r11, r12).r5;
        }
    }

    call_sub_800FF5E(obj);
}

/* battleObject_applyStatusEffectOnTurnEnd_80139F6(r5 = battle object, r7..r12 passed on).
 * The original pushes/pops r4; the callees clobber it, so it is restored here. */
Next battleObject_applyStatusEffectOnTurnEnd_80139F6(void) {
    u32 saved_r4 = R4;
    apply_status_effect_on_turn_end(R5, R7, R8, R9, R11, R12);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── applyChipAllianceEffect_8013AE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_applyChipAllianceEffect_8013AE4;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_applyChipAllianceEffect_8013AE4 call_GetBattleNaviStatsByte_AllianceFromBattleObject_applyChipAllianceEffect_8013AE4(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_applyChipAllianceEffect_8013AE4){ R0, R6 };
}

typedef struct { u32 r6, r7; bool c, v; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result call_SetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result){ R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Collision-data bytes read by the chip-alliance effect. */
#define COLLISION_EFFECT_KIND    0xA4  /* u8: 0 = no effect, 0x18/0x19 = alliance chip */
#define COLLISION_EFFECT_AMOUNT  0xA5  /* u8: amount to add to the alliance */
#define ALLIANCE_MAX             7

/* Adds the collision amount to the battle object's alliance, capped at ALLIANCE_MAX.
 * Only alliance-chip effects (kind 0x18 or 0x19) apply. */
void apply_chip_alliance_effect(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    CollisionData *collision = G(CollisionData, battle_object->CollisionDataPtr);
    u32 effect_kind = LD8((u32)(uintptr_t)collision + COLLISION_EFFECT_KIND);

    if (effect_kind == 0)
        return;
    if (effect_kind != 0x18 && effect_kind != 0x19)
        return;

    /* Read the amount before the call, as the original does. */
    u32 amount = LD8((u32)(uintptr_t)collision + COLLISION_EFFECT_AMOUNT);
    u32 current_alliance =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_applyChipAllianceEffect_8013AE4(effect_kind, battle_object_addr).r0;

    s32 new_alliance = amount + current_alliance;
    if (new_alliance > ALLIANCE_MAX)
        new_alliance = ALLIANCE_MAX;

    /* effect_kind is 0x18 or 0x19, always below the original's 0x64 check, so the store is unconditional here. */
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(effect_kind, new_alliance, battle_object_addr);
}

/* applyChipAllianceEffect_8013AE4(r5 = battle object) */
Next applyChipAllianceEffect_8013AE4(void) {
    apply_chip_alliance_effect(R5);
    RETURN_TO_CALLER();
}

/* ── battle_aiAddCounterFromCollision_8013B20 ── */
/* Counter-hit chain from a collision: if the collision kind byte is 0x18,
 * add the collision's chain value to the AI's counter-hit chain, capped at 7.
 * The original spills the loaded bytes to a stack scratch slot; that is only a
 * temporary and is not reproduced here. The saved r4/lr are handled by RETURN_TO_CALLER. */
#define COLLISION_KIND_OFFSET     0xA4
#define COLLISION_CHAIN_OFFSET    0xA5
#define COLLISION_KIND_COUNTER_HIT 0x18
#define COUNTER_HIT_CHAIN_MAX     7

void add_counter_from_collision(u32 battle_obj_addr) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    CollisionData *collision_data = G(CollisionData, battle_obj->CollisionDataPtr);
    AIData *ai_data = G(AIData, battle_obj->AIDataPtr);

    u8 collision_kind = LD8((uintptr_t)collision_data + COLLISION_KIND_OFFSET);
    if (collision_kind != COLLISION_KIND_COUNTER_HIT)
        return;

    u32 chain_add = LD8((uintptr_t)collision_data + COLLISION_CHAIN_OFFSET);
    u32 chain_now = ai_data->CounterHitChain;
    u32 chain = chain_now + chain_add;

    /* Signed compare, as the original's ble does; both operands are non-negative bytes. */
    if (chain > COUNTER_HIT_CHAIN_MAX)
        chain = COUNTER_HIT_CHAIN_MAX;

    ai_data->CounterHitChain = chain;
}

/* battle_aiAddCounterFromCollision_8013B20(r5 = battle object) -> r4 unchanged */
Next battle_aiAddCounterFromCollision_8013B20(void) {
    add_counter_from_collision(R5);
    RETURN_TO_CALLER();
}

/* ── init_8013B4E ── */
/* register form: init_8013B4E has no epilogue of its own. It branches into the shared tail
 * loc_8013B6E, which pops the {r4,r6,r7,lr} frame pushed here, so that frame must exist on
 * the guest stack and the tail's arguments must be in its registers. */
static void run_shared_navi_init(u32 statsOffset, u32 arg, u32 naviStats) {
    SP -= 16;
    ST32(SP, R4);
    ST32(SP + 4, R6);
    ST32(SP + 8, R7);
    ST32(SP + 12, LR);

    R0 = statsOffset;
    R2 = oNaviStats_Size;
    R4 = arg;
    R7 = naviStats;
    GUEST_CALL(loc_8013B6E);
}

/* Any nonzero side selects the second navi's stats block. */
static void init_navi_by_side(u32 side, u32 arg) {
    u32 statsIndex = side != 0 ? 1 : 0;
    u32 statsOffset = statsIndex * sizeof(NaviStats);
    NaviStats *naviStats = &eToolkit.NaviStatsPtr[statsIndex];

    run_shared_navi_init(statsOffset, arg, (uintptr_t)naviStats);
}

/* init_8013B4E(r0 = navi selector, r1 = value handed on in r4) */
Next init_8013B4E(void) {
    init_navi_by_side(R0, R1);
    RETURN_TO_CALLER();
}

/* ── naviAi_changePanel_8013CC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_naviAi_changePanel_8013CC4;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_naviAi_changePanel_8013CC4 call_GetBattleNaviStatsByte_AllianceFromBattleObject_naviAi_changePanel_8013CC4(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_naviAi_changePanel_8013CC4){ R0, R6 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_naviAi_changePanel_8013CC4;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_naviAi_changePanel_8013CC4 call_GetPositiveSignedRNG_naviAi_changePanel_8013CC4(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_naviAi_changePanel_8013CC4){ R0, R2, R3, R7 };
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelDataOffset_result_naviAi_changePanel_8013CC4;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_naviAi_changePanel_8013CC4 call_object_getPanelDataOffset_naviAi_changePanel_8013CC4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_naviAi_changePanel_8013CC4){ R0, R2, R3 };
}

typedef struct { u32 r2, r3, r10; } call_object_breakPanel_dup2_result;
/* register form: generated wrapper: object_breakPanel_dup2 has no typed C interface yet */
static inline call_object_breakPanel_dup2_result call_object_breakPanel_dup2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_breakPanel_dup2);
    return (call_object_breakPanel_dup2_result){ R2, R3, R10 };
}

typedef struct { u32 r2, r3, r10; } call_object_crackPanelDup1_result;
/* register form: generated wrapper: object_crackPanelDup1 has no typed C interface yet */
static inline call_object_crackPanelDup1_result call_object_crackPanelDup1(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_crackPanelDup1);
    return (call_object_crackPanelDup1_result){ R2, R3, R10 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_object_setPanelType_result;
/* register form: generated wrapper: object_setPanelType has no typed C interface yet */
static inline call_object_setPanelType_result call_object_setPanelType(u32 r0, u32 r1, u32 r2, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    GUEST_CALL(object_setPanelType);
    return (call_object_setPanelType_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r10; } call_PlaySoundEffect_result_naviAi_changePanel_8013CC4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_naviAi_changePanel_8013CC4 call_PlaySoundEffect_naviAi_changePanel_8013CC4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_naviAi_changePanel_8013CC4){ R2, R3, R10 };
}

static void try_change_navi_panel(u32 x, u32 y, u32 battleObject_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    AIData *aiData = G(AIData, battleObject->AIDataPtr);
    if (aiData->ActorType != ACTOR_TYPE_PLAYER)
        return;

    /* The Navi's panel change chance is measured in eighths. */
    u32 chance = call_GetBattleNaviStatsByte_AllianceFromBattleObject_naviAi_changePanel_8013CC4(
        0x13, battleObject_addr).r0;
    if (chance == 0)
        return;

    u32 roll = call_GetPositiveSignedRNG_naviAi_changePanel_8013CC4().r0 & 7;
    if (roll >= chance)
        return;

    u32 newType = call_GetBattleNaviStatsByte_AllianceFromBattleObject_naviAi_changePanel_8013CC4(
        0x12, battleObject_addr).r0;
    u32 panel = call_object_getPanelDataOffset_naviAi_changePanel_8013CC4(x, y).r0;
    u32 oldType = G(PanelData, panel)->Type;

    /* Skip missing and broken panels. */
    if (oldType == 0 || oldType == 1)
        return;

    switch (newType) {
    case 1:
        call_object_breakPanel_dup2(x, y);
        return;
    case 3:
        call_object_crackPanelDup1(x, y);
        return;
    }

    u32 soundArg = call_object_setPanelType(x, y, newType, y).r2;

    /* Play the new panel's sound only when its type changes. */
    if (newType != oldType) {
        u32 sound = byte_8013D44[newType];
        if (sound != 0)
            call_PlaySoundEffect_naviAi_changePanel_8013CC4(sound, soundArg);
    }
}

Next naviAi_changePanel_8013CC4(void) {
    u32 savedR7 = R7;
    try_change_navi_panel(R0, R1, R5);
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_rollChargeShotOutcome_8013D5E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013D5E;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013D5E call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013D5E(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013D5E){ R0, R6 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetRNG_result_sub_8013D5E;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_sub_8013D5E call_GetRNG_sub_8013D5E(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_sub_8013D5E){ R0, R2, R3, R7 };
}

#define PICK_TABLE_SIZE 16
#define SAVED_REGS_SIZE 20   /* r4-r7 and lr */

/* Navi stat indices that set how many table slots each result gets */
enum {
    NAVI_STAT_PICK_1_SLOTS = 0x14,
    NAVI_STAT_PICK_2_SLOTS = 0x15
};

/* Roll 0, 1 or 2 for a battle object's navi. Each point of the first stat gives
 * result 1 one chance in 16, each point of the second does the same for result 2,
 * and the remaining slots give 0.
 *
 * register form: the table is a stack buffer with no bounds check. Stats adding up
 * to more than 16 overwrite the saved r4-r7 and return address just above it, and
 * those overwritten values are what get restored. */
static u32 roll_navi_stat_pick(u32 battle_object) {
    u32 table;
    u32 filled = 0;
    s32 slots;
    u32 pick;
    u32 offset;

    SP -= SAVED_REGS_SIZE;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);

    SP -= PICK_TABLE_SIZE;
    table = SP;
    for (offset = 0; offset < PICK_TABLE_SIZE; offset += 4)
        ST32(table + offset, 0);

    R4 = filled;
    R7 = table;
    slots = (s32)call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013D5E(
        NAVI_STAT_PICK_1_SLOTS, battle_object).r0;
    for (; slots > 0; slots--) {
        ST8(table + filled, 1);
        filled++;
    }

    R4 = filled;
    slots = (s32)call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013D5E(
        NAVI_STAT_PICK_2_SLOTS, battle_object).r0;
    for (; slots > 0; slots--) {
        ST8(table + filled, 2);
        filled++;
    }

    R4 = filled;
    pick = LD8(table + (call_GetRNG_sub_8013D5E().r0 & (PICK_TABLE_SIZE - 1)));

    SP += PICK_TABLE_SIZE;
    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    LR = LD32(SP + 16);
    SP += SAVED_REGS_SIZE;

    return pick;
}

/* battle_rollChargeShotOutcome_8013D5E(r5 = battle object) -> r0 = 0, 1 or 2 */
Next battle_rollChargeShotOutcome_8013D5E(void) {
    R0 = roll_navi_stat_pick(R5);
    RETURN_TO_CALLER();
}

/* ── battle_naviAI_tick_8013DA0 ── */
/* register form: calls battle_isPaused outside this file, which has no typed C interface yet */
static bool is_battle_paused(void) {
    GUEST_CALL(battle_isPaused);
    return !ZERO_FLAG();
}

/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which has no typed C interface yet */
static u32 get_navi_stat(u32 battle_obj, u32 field) {
    R0 = battle_obj;
    R1 = field;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

/* register form: calls battleObject_markUsedAction_80143A6 outside this file, which has no typed C interface yet */
static void ai_action_a(u32 r0_val, u32 r1_val) {
    R0 = r0_val;
    R1 = r1_val;
    GUEST_CALL(battleObject_markUsedAction_80143A6);
}

/* register form: calls ai_clearCounterHitChain outside this file, which has no typed C interface yet */
static void ai_action_b(void) {
    GUEST_CALL(ai_clearCounterHitChain);
}

/* register form: calls GetPositiveSignedRNG outside this file, which has no typed C interface yet */
static u32 get_positive_rng(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return R0;
}

/* register form: SWI 6 computes value % modulus, result left in R1 */
static u32 swi6_mod(u32 value, u32 modulus) {
    R0 = value;
    R1 = modulus;
    swi_call(6);
    return R1;
}

/* register form: calls battle_setPlayerNaviStatsField0E_8015BEC outside this file, which has no typed C interface yet */
static void set_player_navi_field0e(u32 alliance, u32 value) {
    R0 = alliance;
    R1 = value;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
}

/* register form: calls battle_naviAISetFlag2Default outside this file, which has no typed C interface yet */
static void ai_action_c(void) {
    GUEST_CALL(battle_naviAISetFlag2Default);
}

/* register form: calls ai_clearCounterHitChainFlag outside this file, which has no typed C interface yet */
static void ai_action_d(void) {
    GUEST_CALL(ai_clearCounterHitChainFlag);
}

/* AI tick for a battle navi.  Builds a 16-slot probability table from a
 * weight array, picks a new decision state via RNG, and dispatches. */
static void ai_navi_update(u32 battle_obj_addr) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    if (is_battle_paused())
        return;

    /* Require navis to have three stats present before acting */
    if (!get_navi_stat(battle_obj_addr, 0x24))
        return;
    if (!get_navi_stat(battle_obj_addr, 0x21))
        return;

    u32 stat_2c = get_navi_stat(battle_obj_addr, 0x2C);
    if (stat_2c != 0) {
        /* All stats present and 0x2C non-zero: fire immediate action pair */
        ai_action_a(stat_2c, 0x2C);
        ai_action_b();
        return;
    }

    /* Timer-based decision: increment tick, wait for 60 frames */
    AIData *ai_data = G(AIData, battle_obj->AIDataPtr);
    u32 timer = (u16)ai_data->ActionRerollFrameCounter + 1;
    ai_data->ActionRerollFrameCounter = timer;

    if (timer < 0x3C)
        return;

    /* Timer expired – reset and run action pair before deciding */
    ai_data->ActionRerollFrameCounter = 0;
    ai_action_a(0, 0x2C);
    ai_action_b();

    u32 current_state = ai_data->AIScratchByte;

    /* Build 16-entry mark table:
     *  - weight[i] == current_state && state==0 → mark 1 (stay)
     *  - weight[i] == current_state && state!=0 → mark 0 (stay)
     *  - weight[i] != current_state            → mark = weight (transition) */
    u8 mark[16];
    for (int i = 0; i < 16; i++) {
        u32 weight = LD8(A_byte_8013E44 + i);
        if (weight != current_state) {
            mark[i] = weight;
        } else {
            mark[i] = (current_state == 0) ? 1 : 0;
        }
    }

    /* Random selection via RNG modulo table size */
    u32 rng_val = get_positive_rng();
    u32 index = swi6_mod(rng_val, 16);
    u32 new_state = mark[index];
    ai_data->AIScratchByte = new_state;

    /* Dispatch based on chosen state */
    if (new_state == 2) {
        ai_action_c();
    } else if (new_state == 1) {
        ai_action_d();
    } else {
        /* state 0 or 3+: set player navi field 0E from lookup table */
        u32 field_val = LD8(A_dword_8013E54 + new_state);
        u32 alliance = battle_obj->Alliance;
        set_player_navi_field0e(alliance, field_val);
    }
}

/* battle_naviAI_tick_8013DA0(r5 = battle object) – AI tick */
Next battle_naviAI_tick_8013DA0(void) {
    ai_navi_update(R5);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchNaviBattleEffectHandler_8013E58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode_sub_8013E58(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013E58;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013E58 call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013E58(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8013E58){ R0, R6 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){ R0, R2, R3, R7 };
}

/* Battle-effect dispatcher (battle_dispatchNaviBattleEffectHandler_8013E58).
 * Picks a handler from the battle-effect table, based on the NAVI's alliance, and calls it.
 * Input: r5 = battle object. */

/* Index for the handler table. Alliance 9 maps to a random handler in 1..4,
 * alliance 10 to one in 5..8, and any other value is used as the index directly. */
static u32 pick_handler_index(u32 alliance) {
    if (alliance == 9)
        return (call_GetRNG().r0 & 3) + 1;
    if (alliance == 10)
        return (call_GetRNG().r0 & 3) + 5;
    return alliance;
}

/* Calls the handler at table entry `entry`, with r1 = table base as the original sets it.
 * r4 (0 or 4 in the original) is not forwarded here. */
static void call_table_handler(u32 entry, u32 table_base) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(entry);
}

static void run_battle_effect_handler(u32 battle_object) {
    u32 effects = call_GetBattleEffects();
    /* Effect bit 8 skips the mode check. Both paths lead to the same call either way. */
    if ((effects & 8) == 0)
        call_GetBattleMode_sub_8013E58();

    u32 alliance = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8013E58(0x1A, battle_object).r0;
    u32 index = pick_handler_index(alliance);

    /* Table entries are 4-byte code addresses. */
    u32 entry = off_8013E9C[index];
    call_table_handler(entry, A_off_8013E9C);
}

/* battle_dispatchNaviBattleEffectHandler_8013E58(r5 = battle object) -> handler's results (no results of its own) */
Next battle_dispatchNaviBattleEffectHandler_8013E58(void) {
    run_battle_effect_handler(R5);
    RETURN_TO_CALLER();
}

/* ── nullsub_45 ── */
/* nullsub_45 (08013EC0): empty routine. Does nothing and returns to the caller.
 * Original: mov pc, lr. No registers are read, written, or preserved. */
static void nullsub_45_body(void) {
    /* Intentionally empty. */
}

/* nullsub_45(lr = return address) -> no results */
Next nullsub_45(void) {
    nullsub_45_body();
    RETURN_TO_CALLER();
}

/* ── battle_applyNaviInvisibilityEffect_8013EC2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* battle_startObjectInvisible has no typed C interface yet, so its generated wrapper stays. */
typedef struct { u32 result, scratch1, scratch2, scratch3, object, scratch5, scratch6, toolkit; bool z, n, c, v; } call_battle_startObjectInvisible_result;
/* register form: generated wrapper: battle_startObjectInvisible has no typed C interface yet */
static inline call_battle_startObjectInvisible_result call_battle_startObjectInvisible(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_startObjectInvisible);
    return (call_battle_startObjectInvisible_result){ R0, R1, R2, R3, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Parameter word handed to the new invisible battle object. */
#define INVISIBLE_OBJECT_PARAM 0x12C

/* Start an invisible battle object with a fixed parameter, on behalf of the given object.
 * Returns the object as battle_startObjectInvisible leaves it. */
static u32 start_invisible_object_12c(u32 object) {
    return call_battle_startObjectInvisible(INVISIBLE_OBJECT_PARAM, object).object;
}

/* Makes the current battle object invisible for a fixed length of time (navi battle effect).
 * The adapter writes the returned object back to the caller and keeps the saved parameter word. */
Next battle_applyNaviInvisibilityEffect_8013EC2(void) {
    u32 saved_r4 = R4;
    R5 = start_invisible_object_12c(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_giveInvulnerability5sec ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; bool z, n; } call_object_setInvulnerableTime_result;
/* register form: generated wrapper: object_setInvulnerableTime has no typed C interface yet */
static inline call_object_setInvulnerableTime_result call_object_setInvulnerableTime(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setInvulnerableTime);
    return (call_object_setInvulnerableTime_result){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* 300 frames: five seconds at 60 frames per second. */
#define INVULNERABLE_5_SEC_FRAMES 300

/* Make the battle object (r5) invulnerable for five seconds. */
static void give_invulnerability_5sec(u32 battle_object) {
    call_object_setInvulnerableTime(INVULNERABLE_5_SEC_FRAMES, battle_object);
}

/* object_giveInvulnerability5sec(r5 = battle object) */
Next object_giveInvulnerability5sec(void) {
    give_invulnerability_5sec(R5);
    RETURN_TO_CALLER();
}

/* ── battle_applyBlindStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_object_setFlag2_result_battle_applyBlindStatus;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_battle_applyBlindStatus call_object_setFlag2_battle_applyBlindStatus(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_battle_applyBlindStatus){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

#define BLIND_DURATION_FRAMES 300  /* 5 seconds at 60 fps */
#define BLIND_STATUS_FLAG     0x20

/* Blind a battle object: start its blind timer, then raise the matching status flag. */
static void apply_blind_status(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    CollisionData *collision = G(CollisionData, object->CollisionDataPtr);

    collision->BlindTimer = BLIND_DURATION_FRAMES;
    call_object_setFlag2_battle_applyBlindStatus(BLIND_STATUS_FLAG, object_addr);
}

/* battle_applyBlindStatus(r5 = battle object) */
Next battle_applyBlindStatus(void) {
    apply_blind_status(R5);
    RETURN_TO_CALLER();
}

/* ── battle_setStatusEffectTimer_8013EE6 ── */
#define STATUS_EFFECT_DURATION 0x12C /* 300 frames */

/* Set the timer for the object's current status effect to 300 frames. */
static void set_status_effect_timer(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    CollisionData *collision = G(CollisionData, object->CollisionDataPtr);
    collision->StatusEffectTimer = STATUS_EFFECT_DURATION;
}

/* battle_setStatusEffectTimer_8013EE6(r5 = battle object) */
Next battle_setStatusEffectTimer_8013EE6(void) {
    set_status_effect_timer(R5);
    RETURN_TO_CALLER();
}

/* ── battle_spawnInvisibleObjectForOwner_8013EF0 ── */
/* The register-free request is not applied in this part. battle_startObjectInvisible returns
 * its results and flags only in registers (r0-r3, r5-r7, r10, nz, c, v), and the entry must
 * leave them for its caller. A typed start_object_invisible(timer, object_addr) returns void,
 * so the generated wrapper stays until the callee has a typed interface that returns them.
 * Only the wrapper's field and parameter names changed. */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value0, value1, value2, value3, value5, value6, value7, value10; bool zero, negative, carry, overflow; } call_battle_startObjectInvisible_result_sub_8013EF0;
/* register form: generated wrapper: battle_startObjectInvisible has no typed C interface yet */
static inline call_battle_startObjectInvisible_result_sub_8013EF0 call_battle_startObjectInvisible_sub_8013EF0(u32 timer, u32 object_addr) {
    R4 = timer;
    R5 = object_addr;
    GUEST_CALL(battle_startObjectInvisible);
    return (call_battle_startObjectInvisible_result_sub_8013EF0){ R0, R1, R2, R3, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn parameter word handed to the invisible object: the invisibility countdown (600 frames). */
#define INVISIBLE_OBJECT_PARAM_sub_8013EF0 0x258

/* Start an invisible battle object on behalf of the object in `owner`.
 * The result registers and flags are whatever battle_startObjectInvisible leaves. */
static void spawn_invisible_object_600(u32 owner) {
    call_battle_startObjectInvisible_sub_8013EF0(INVISIBLE_OBJECT_PARAM_sub_8013EF0, owner);
}

/* battle_spawnInvisibleObjectForOwner_8013EF0(owner object); the saved spawn parameter is preserved */
Next battle_spawnInvisibleObjectForOwner_8013EF0(void) {
    u32 saved_r4 = R4;
    spawn_invisible_object_600(R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── handlePanelDamage_8013F1E ── */
/* Jump table at off_8013F70, indexed by the result of
 * GetBattleNaviStatsByte_AllianceFromBattleObject(r5, 0x16). */
enum {
    DAMAGE_HANDLER_NULL    = 0,  /* nullsub_46  */
    DAMAGE_HANDLER_F82     = 1,  /* object_applyStatusEffect50  */
    DAMAGE_HANDLER_F8C     = 2,  /* battle_setCollisionStatusEffect22  */
    DAMAGE_HANDLER_F96     = 3,  /* battle_incrementNaviStatsCounter  */
};

/* register form: calls object_getFlag2 outside this file, which has no typed C interface yet */
static u32 object_getFlag2_g(u32 obj) {
    R0 = obj;
    GUEST_CALL(object_getFlag2);
    return R0;
}

/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file,
 * which has no typed C interface yet */
static u32 get_navi_stats_byte_alliance_g(u32 obj, u32 index) {
    R0 = obj;
    R1 = index;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

/* register form: calls object_applyStatusEffect50 outside this file, which has no typed C interface yet */
static void call_sub_8013F82(void)  { GUEST_CALL(object_applyStatusEffect50); }
/* register form: calls battle_setCollisionStatusEffect22 outside this file, which has no typed C interface yet */
static void call_sub_8013F8C(void)  { GUEST_CALL(battle_setCollisionStatusEffect22); }
/* register form: calls battle_incrementNaviStatsCounter outside this file, which has no typed C interface yet */
static void call_sub_8013F96(void)  { GUEST_CALL(battle_incrementNaviStatsCounter); }

/* Run the per-team damage handler selected by the alliance byte of the attacker. */
static void dispatch_damage_handler(u32 handler_index) {
    switch (handler_index) {
        case DAMAGE_HANDLER_NULL: break;
        case DAMAGE_HANDLER_F82:  call_sub_8013F82(); break;
        case DAMAGE_HANDLER_F8C:  call_sub_8013F8C(); break;
        case DAMAGE_HANDLER_F96:  call_sub_8013F96(); break;
        default: break;
    }
}

/* If this navi dealt panel damage this hit, run its per-team damage handler
 * (and stamp the AI "did damage" latch). Called once per successful hit. */
void handle_panel_damage(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* Bit 0x104 in object_getFlag2 marks "this object can be damaged". */
    if (!(object_getFlag2_g(obj_addr) & 0x104))
        return;

    CollisionData *collision = G(CollisionData, obj->CollisionDataPtr);
    if (collision->FlagsFromCollision == 0)
        return;

    /* Sum the three panel-damage slots (each holds two targets' damage). */
    u32 dmg_base = (u32)(uintptr_t)collision + oCollisionData_PanelDamage1;
    s32 total = LD32(dmg_base + 0)
              + LD32(dmg_base + 4)
              + LD32(dmg_base + 8);
    if (total == 0)
        return;

    AIData *ai = G(AIData, obj->AIDataPtr);
    u8 prevent_anim = obj->PreventAnim;

    /* Update the AI's "we hit something" latch:
     *   normal path  -> reset to 0
     *   anim-locked  -> set to 1, unless it's already 1 (then bail) */
    if (prevent_anim == 0) {
        ai->PanelDamageReactionFlag = 0;
    } else {
        if (ai->PanelDamageReactionFlag != 0)
            return;
        ai->PanelDamageReactionFlag = 1;
    }

    dispatch_damage_handler(
        get_navi_stats_byte_alliance_g(obj_addr, 0x16));
}

Next handlePanelDamage_8013F1E(void) {
    handle_panel_damage(R5);
    RETURN_TO_CALLER();
}

/* ── nullsub_46 ── */
/* nullsub_46: 08013F80-08013F82 THUMB, bn6f asm00_2.s:12495
 * Empty stub. Callers use it as a no-op hook; it does nothing and returns to its caller. */
static void nullsub_46_body(void) {
}

/* nullsub_46(void): returns to the caller. Inputs: lr. Outputs: none. */
Next nullsub_46(void) {
    nullsub_46_body();
    RETURN_TO_CALLER();
}

/* ── battle_incrementNaviStatsCounter ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsCounter;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsCounter call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementNaviStatsCounter(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsCounter){ R0, R1, R6 };
}

typedef struct { u32 r0, r1, r6, r7; bool z, n, c, v; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsCounter;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsCounter call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementNaviStatsCounter(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsCounter){ R0, R1, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Navi stats byte that this routine counts up, and the highest value it may reach. */
#define NAVI_STAT_COUNTER_OFFSET 0x18
#define NAVI_STAT_COUNTER_MAX    7

/* Add 1 to the counter in the battle navi stats of the object's alliance, capped at
 * NAVI_STAT_COUNTER_MAX. Returns the incremented value if it was over the cap (nothing
 * is stored), else whatever the stats setter leaves in r0. */
/* register form: the caller-visible flags are those of the cap compare when nothing is
 * stored, but those of the setter when it runs, so the compare's flags must be set here,
 * before the branch, for the setter to overwrite them. */
static u32 increment_navi_stats_counter(u32 battle_object) {
    u32 count = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementNaviStatsCounter(
                    NAVI_STAT_COUNTER_OFFSET, battle_object).r0 + 1;

    SET_FLAGS_CMP(count, NAVI_STAT_COUNTER_MAX);
    if ((s32)count > NAVI_STAT_COUNTER_MAX)
        return count;

    return call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementNaviStatsCounter(
               NAVI_STAT_COUNTER_OFFSET, count, battle_object).r0;
}

/* battle_incrementNaviStatsCounter(r5 = battle object) -> r0, flags */
Next battle_incrementNaviStatsCounter(void) {
    R0 = increment_navi_stats_counter(R5);
    RETURN_TO_CALLER();
}

/* ── battle_RollNaviStatChance_8013FAE ── */
/* Navi stat chance: the NaviStats byte read for the roll (chance), and the
 * mask that turns the GetRNG value into a d8 roll (0..7). */
enum {
    NAVI_STAT_CHANCE_BYTE = 0x11,   /* NaviStats byte: chance stat */
    NAVI_STAT_ROLL_MASK = 7,        /* d8: roll 0..7 */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 alliance; u32 unused_1; u32 unused_2; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_RollNaviStatChance_8013FAE;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_RollNaviStatChance_8013FAE call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_RollNaviStatChance_8013FAE(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_RollNaviStatChance_8013FAE){ R0, R1, R6 };
}

typedef struct { u32 rng_value; u32 unused_1; u32 unused_2; u32 unused_3; } call_GetRNG_result_battle_RollNaviStatChance_8013FAE;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result_battle_RollNaviStatChance_8013FAE call_GetRNG_battle_RollNaviStatChance_8013FAE(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result_battle_RollNaviStatChance_8013FAE){ R0, R2, R3, R7 };
}

/* battle_RollNaviStatChance_8013FAE: 08013FAE-08013FD0 THUMB, bn6f asm00_2.s:12545
 *
 * Looks up the chance stat of the battle object's side. A stat of 0 gives no
 * chance (result 0). Otherwise roll 0..7 and succeed (result 1) when the roll
 * is at most stat - 1, compared as signed values. */
static u32 navi_stat_chance_roll(u32 battle_object) {
    u32 alliance = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_RollNaviStatChance_8013FAE(
        NAVI_STAT_CHANCE_BYTE, battle_object).alliance;

    /* No alliance: the roll never succeeds. */
    if (alliance == 0)
        return 0;

    s32 roll = call_GetRNG_battle_RollNaviStatChance_8013FAE().rng_value & NAVI_STAT_ROLL_MASK;
    s32 limit = alliance - 1;

    return (roll <= limit) ? 1 : 0;
}

/* 08013FAE: push {r4,lr} ... pop {r4,pc}
 * Input: the battle object. Output: the result. The saved register is never written. */
Next battle_RollNaviStatChance_8013FAE(void) {
    R0 = navi_stat_chance_roll(R5);
    RETURN_TO_CALLER();
}

/* ── battle_damagePlayerLeave1HP_8013FD0 ── */
typedef struct {
    u32 playerAddress, soundContext, searchState, searchData;
    BattleObject *player;
} call_battle_findPlayer_result_battle_damagePlayerLeave1HP_8013FD0;

/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battle_damagePlayerLeave1HP_8013FD0 call_battle_findPlayer_battle_damagePlayerLeave1HP_8013FD0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_damagePlayerLeave1HP_8013FD0){
        R0, R2, R4, R6, R0 ? G(BattleObject, R0) : NULL
    };
}

typedef struct {
    u32 value, statData;
} call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_battle_damagePlayerLeave1HP_8013FD0;

/* register form: generated wrapper: GetBattleNaviStatsHword_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_battle_damagePlayerLeave1HP_8013FD0 call_GetBattleNaviStatsHword_AllianceFromBattleObject_battle_damagePlayerLeave1HP_8013FD0(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsHword_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_battle_damagePlayerLeave1HP_8013FD0){ R0, R6 };
}

typedef struct {
    u32 hpResult, damageState;
} call_object_subtractHP_result_battle_damagePlayerLeave1HP_8013FD0;

/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result_battle_damagePlayerLeave1HP_8013FD0 call_object_subtractHP_battle_damagePlayerLeave1HP_8013FD0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result_battle_damagePlayerLeave1HP_8013FD0){ R1, R4 };
}

typedef struct {
    u32 soundContext, soundData, playbackState, audioData, audioState, toolkit;
} call_PlaySoundEffect_result_battle_damagePlayerLeave1HP_8013FD0;

/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_damagePlayerLeave1HP_8013FD0 call_PlaySoundEffect_battle_damagePlayerLeave1HP_8013FD0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_damagePlayerLeave1HP_8013FD0){ R2, R3, R4, R6, R7, R10 };
}

#define BATTLE_STAT_HWORD_INDEX 0x54

/* Apply the alliance's damage stat while leaving the player with at least 1 HP. */
void damage_player_leave_1hp(u32 alliance) {
    call_battle_findPlayer_result_battle_damagePlayerLeave1HP_8013FD0 found =
        call_battle_findPlayer_battle_damagePlayerLeave1HP_8013FD0(alliance);
    BattleObject *player = found.player;
    if (player == NULL)
        return;

    u32 damage = call_GetBattleNaviStatsHword_AllianceFromBattleObject_battle_damagePlayerLeave1HP_8013FD0(
        BATTLE_STAT_HWORD_INDEX, found.playerAddress).value;
    if (damage == 0)
        return;

    u32 current_hp = player->HP;
    if ((s32)current_hp <= (s32)damage)
        damage = current_hp - 1;

    call_object_subtractHP_battle_damagePlayerLeave1HP_8013FD0(damage, found.playerAddress);
    call_PlaySoundEffect_battle_damagePlayerLeave1HP_8013FD0(SOUND_HIT_6B, found.soundContext);
}

Next battle_damagePlayerLeave1HP_8013FD0(void) {
    u32 saved_r5 = R5;
    damage_player_leave_1hp(R0);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_applyNaviStatDamageTick_8013FF8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 statValue, statField, naviStats; bool c, v; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_applyNaviStatDamageTick_8013FF8;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_applyNaviStatDamageTick_8013FF8 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_applyNaviStatDamageTick_8013FF8(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_applyNaviStatDamageTick_8013FF8){ R0, R1, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 remainingHP; bool c, v; } call_object_subtractHP_result;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result call_object_subtractHP(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum { NAVI_STAT_DAMAGE_TICK = 0x3D };

/* Apply the damage tick configured for the object's alliance. */
static void navi_stat_damage_tick(BattleObject *object, u32 object_addr) {
    u32 tickDamage =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_applyNaviStatDamageTick_8013FF8(
            NAVI_STAT_DAMAGE_TICK, object_addr).statValue;
    if (tickDamage == 0)
        return;

    s32 hp = object->HP;
    if (hp == 1)
        return;

    /* Only reduce the damage when it strictly exceeds current HP. */
    s32 damageThreshold = tickDamage - 1;
    u32 damage;
    if (hp > damageThreshold)
        damage = tickDamage;
    else
        damage = hp - 1;

    call_object_subtractHP(damage, object_addr);
}

Next battle_applyNaviStatDamageTick_8013FF8(void) {
    navi_stat_damage_tick(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsIndexGivenCurPETNavi ── */
/* Index into CurPETNaviToNaviStatsIndexTable for the given PET navi.
 * Megaman maps to stats index 0; every other navi maps to index 1. */
u32 get_navi_stats_index(u32 pet_navi) {
    /* ROM byte table indexed by PET navi (bn6f declares no typed array for it) */
    return CurPETNaviToNaviStatsIndexTable[pet_navi];
}

/* GetNaviStatsIndexGivenCurPETNavi(r0 = pet navi) -> r0 = stats index */
Next GetNaviStatsIndexGivenCurPETNavi(void) {
    R0 = get_navi_stats_index(R0);
    RETURN_TO_CALLER();
}

/* ── GetNaviStatsAddrGivenCurPETNavi ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi_GetNaviStatsAddrGivenCurPETNavi(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

/* Each CurPET Navi's stats entry is 100 bytes, indexed through the NaviStatsIndex lookup. */
#define NAVI_STATS_ENTRY_SIZE 100u

/* Returns &Toolkit->NaviStatsPtr[100 * index], where index is the stats index for the
 * current PET Navi. The index lookup runs first, then the pointer is read from the Toolkit. */
u32 navi_stats_addr_for_cur_pet_navi(u32 cur_pet_navi) {
    u32 stats_index = call_GetNaviStatsIndexGivenCurPETNavi_GetNaviStatsAddrGivenCurPETNavi(cur_pet_navi);
    u32 navi_stats_base = LD32(A_eToolkit + oToolkit_NaviStatsPtr);
    return navi_stats_base + stats_index * NAVI_STATS_ENTRY_SIZE;
}

/* GetNaviStatsAddrGivenCurPETNavi(r0 = cur PET Navi) -> r0 */
Next GetNaviStatsAddrGivenCurPETNavi(void) {
    R0 = navi_stats_addr_for_cur_pet_navi(R0);
    RETURN_TO_CALLER();
}

/* ── battle_playerHPRegenTick_8014040 ── */
/* Battle-side constants used by the HP regeneration tick. */
enum {
    BATTLE_EFFECT_NO_HP_REGEN = 0x8,        /* effect bit: regeneration is blocked */
    NAVI_STAT_REGEN_ENABLED_OFFSET = 0x36,  /* navi stat byte: regeneration enabled flag */
    NAVI_STAT_HP_OFFSET = 0x3E,             /* navi stat halfword: HP */
    HP_REGEN_ENABLED = 1,                   /* enabled-flag value that allows regeneration */
    HP_REGEN_DIVISOR = 10,                  /* heal is ceil(HP / 10) */
    HEAL_EFFECT_SPAWN_PARAM = 6,            /* spawn parameter for the heal effect */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 objectAddr, aux2, aux4, aux6; } call_battle_findPlayer_result;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result call_battle_findPlayer(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result){ R0, R2, R4, R6 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_playerHPRegenTick_8014040(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 value, aux6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_playerHPRegenTick_8014040;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_playerHPRegenTick_8014040 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_playerHPRegenTick_8014040(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_playerHPRegenTick_8014040){ R0, R6 };
}

typedef struct { u32 value, aux6; } call_GetBattleNaviStatsHword_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsHword_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsHword_AllianceFromBattleObject_result call_GetBattleNaviStatsHword_AllianceFromBattleObject(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsHword_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsHword_AllianceFromBattleObject_result){ R0, R6 };
}

/* register form: generated wrapper: object_addHP has no typed C interface yet */
static inline void call_object_addHP(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_addHP);
}

typedef struct { u32 aux1, spawnValue, aux3, aux4, aux5, aux6, aux7; } call_spawn_t1_0x0_EffectObject_result_battle_playerHPRegenTick_8014040;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_playerHPRegenTick_8014040 call_spawn_t1_0x0_EffectObject_battle_playerHPRegenTick_8014040(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_playerHPRegenTick_8014040){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 aux2, aux3, aux6, aux7, aux10; bool carryOut, overflowOut; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R3, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_tryPlayerHPRegen: the player heals a little HP each tick unless the
 * no-regen effect bit is set or the navi's regen-enabled stat is not 1.
 * Heal amount = ceil(HP stat / 10). Then the heal effect and sound play.
 * The caller has already found the player object; playerAddr is its address
 * for the game calls that take an address. */
static void battle_tryPlayerHPRegen(BattleObject *player, u32 playerAddr) {
    if (call_GetBattleEffects_battle_playerHPRegenTick_8014040() & BATTLE_EFFECT_NO_HP_REGEN)
        return;

    u32 regenEnabled = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_playerHPRegenTick_8014040(NAVI_STAT_REGEN_ENABLED_OFFSET, playerAddr).value;
    if (regenEnabled != HP_REGEN_ENABLED)
        return;

    u32 hpStat = call_GetBattleNaviStatsHword_AllianceFromBattleObject(NAVI_STAT_HP_OFFSET, playerAddr).value;
    /* round up: (hp + divisor - 1) / divisor, signed as the BIOS Div does */
    s32 healAmount = (s32)(hpStat + HP_REGEN_DIVISOR - 1) / HP_REGEN_DIVISOR;
    call_object_addHP((u32)healAmount, playerAddr);

    /* the heal effect spawns at the player's position */
    u32 effectX = player->X;
    u32 effectY = player->Y;
    u32 effectZ = player->Z;
    u32 spawnValue = call_spawn_t1_0x0_EffectObject_battle_playerHPRegenTick_8014040(effectX, effectY, effectZ, HEAL_EFFECT_SPAWN_PARAM).spawnValue;

    call_PlaySoundEffect(SOUND_UNK_8A, spawnValue);
}

/* battle_playerHPRegenTick_8014040(alliance): finds the player object, then runs
 * the regen tick. Restores the saved registers as the original's pop does. */
Next battle_playerHPRegenTick_8014040(void) {
    u32 savedR4 = R4, savedR5 = R5;
    u32 playerAddr = call_battle_findPlayer(R0).objectAddr;
    battle_tryPlayerHPRegen(G(BattleObject, playerAddr), playerAddr);
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── getCurNaviStatTier_8014150 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 navi, gameState; } call_GetCurPETNavi_result_getCurNaviStatTier_8014150;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_getCurNaviStatTier_8014150 call_GetCurPETNavi_getCurNaviStatTier_8014150(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_getCurNaviStatTier_8014150){ R0, R3 };
}

typedef struct { u32 statValue, naviStats; bool carry, overflow; } call_GetCurPETNaviStatsByte_result;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result call_GetCurPETNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Stat IDs passed to GetCurPETNaviStatsByte. */
#define NAVI_STAT_TIER_HIGH 0x38
#define NAVI_STAT_TIER_MID  0x37

enum {
    NAVI_TIER_BASE = 0,
    NAVI_TIER_MID  = 1,
    NAVI_TIER_HIGH = 2,
};

/* Return the highest unlocked stat tier for the current PET Navi. */
static u32 current_navi_stat_tier(void) {
    u32 navi = call_GetCurPETNavi_getCurNaviStatTier_8014150().navi;
    if (call_GetCurPETNaviStatsByte(navi, NAVI_STAT_TIER_HIGH).statValue != 0)
        return NAVI_TIER_HIGH;

    navi = call_GetCurPETNavi_getCurNaviStatTier_8014150().navi;
    if (call_GetCurPETNaviStatsByte(navi, NAVI_STAT_TIER_MID).statValue != 0)
        return NAVI_TIER_MID;

    return NAVI_TIER_BASE;
}

Next getCurNaviStatTier_8014150(void) {
    R0 = current_navi_stat_tier();
    RETURN_TO_CALLER();
}

/* ── battle_applyNaviStatTableEntry_8014178 ── */
/* Typed function of GetBattleNaviStatsByte: returns the stat byte. */
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);

/* generated wrapper of the game function it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_setEnemyCountFromNaviStats_801DF8C has no typed C interface yet */
static inline void call_battle_setEnemyCountFromNaviStats_801DF8C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setEnemyCountFromNaviStats_801DF8C);
}

enum {
    NAVI_STAT_SLOT_KIND = 8,      /* NaviStats offset read for both stat slots */
    ENEMY_COUNT_TABLE_COLUMNS = 3 /* row width of the enemy count table */
};

/* Looks up the enemy count for the current Navi stat pair in a 3-column table
 * and passes it to battle_setEnemyCountFromNaviStats_801DF8C.
 * Index = row_stat * 3 + column_stat, where column_stat is the stat byte of
 * side 0 and row_stat the stat byte of side 1. */
void apply_navi_stat_table_entry(void) {
    u32 column_stat = get_navi_stats_byte_GetBattleNaviStatsByte(0, NAVI_STAT_SLOT_KIND);
    u32 row_stat = get_navi_stats_byte_GetBattleNaviStatsByte(1, NAVI_STAT_SLOT_KIND);
    u32 table_index = row_stat * ENEMY_COUNT_TABLE_COLUMNS + column_stat;
    /* ROM table of enemy counts (0x10/0x20/0x40), bn6f has no typed array for it */
    u32 enemy_count = byte_80141A0[table_index];
    call_battle_setEnemyCountFromNaviStats_801DF8C(enemy_count);
}

Next battle_applyNaviStatTableEntry_8014178(void) {
    apply_navi_stat_table_entry();
    RETURN_TO_CALLER();
}

/* ── SetBeastOutCounterTo3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 navi, state; } call_GetCurPETNavi_result;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result call_GetCurPETNavi(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result){ R0, R3 };
}

typedef struct { u32 first, second, third; } call_SetCurPETNaviStatsByte_result;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result call_SetCurPETNaviStatsByte(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result){ R1, R2, R3 };
}

/* Beast Out turn limit: the counter is re-armed to this many turns. */
enum { BEAST_OUT_TURN_LIMIT = 3 };

/* SetBeastOutCounterTo3 (080141AC): set the current PET navi's beast-out counter to 3.
 * Returns the results of SetCurPETNaviStatsByte: first, second, third. */
typedef struct {
    u32 first, second, third;
} BeastOutCounterResult;

static BeastOutCounterResult set_beast_out_counter_to_3(void) {
    /* offsetof names the BeastOutCounter member of the NaviStats record */
    u32 current_navi = call_GetCurPETNavi().navi;
    call_SetCurPETNaviStatsByte_result stored = call_SetCurPETNaviStatsByte(
        current_navi, offsetof(NaviStats, BeastOutCounter), BEAST_OUT_TURN_LIMIT);
    BeastOutCounterResult result = { stored.first, stored.second, stored.third };
    return result;
}

/* SetBeastOutCounterTo3: r10 = current context; outputs r1, r2, r3; lr is preserved. */
Next SetBeastOutCounterTo3(void) {
    BeastOutCounterResult result = set_beast_out_counter_to_3();
    R1 = result.first;
    R2 = result.second;
    R3 = result.third;
    RETURN_TO_CALLER();
}

/* ── battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_panel_column_pattern(u32 toolkit);
/* generated wrapper: GetBattlePanelColumnPattern calls its typed function get_battle_panel_column_pattern directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPattern(void) {
    return get_battle_panel_column_pattern(A_eToolkit);
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r1, r3; } call_SetAIDataUnk0x48Flag_result_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4;
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_SetAIDataUnk0x48Flag_result_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4 call_SetAIDataUnk0x48Flag_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    return (call_SetAIDataUnk0x48Flag_result_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4){ R1, R3 };
}

/* Panel patterns that leave the AI flag alone (the default, disadvantaged and advantaged boards). */
#define PANEL_PATTERN_DEFAULT      0x38
#define PANEL_PATTERN_DISADVANTAGED 0x30
#define PANEL_PATTERN_ADVANTAGED   0x3C

/* AI data flag 0x48 (value 0x400), set on boards that need the nonstandard AI behaviour. */
#define AI_DATA_FLAG_UNK_0X48      0x400

/* Enable the AI's 0x48 flag unless the panel pattern is standard or the battle is a Dustman mini-game.
 * ai_data is the AI data pointer the original passes in r5. */
static void enable_ai_flag_for_nonstandard_board(u32 ai_data) {
    u32 pattern = call_GetBattlePanelColumnPattern();
    if (pattern == PANEL_PATTERN_DEFAULT ||
        pattern == PANEL_PATTERN_DISADVANTAGED ||
        pattern == PANEL_PATTERN_ADVANTAGED)
        return;
    if (call_GetBattleMode_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4() == BATTLE_MODE_DUSTMAN_MINI_GAME)
        return;
    call_SetAIDataUnk0x48Flag_battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(AI_DATA_FLAG_UNK_0X48, ai_data);
}

/* battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(r5 = ai_data) -> r1, r3 (left by the callee) */
Next battle_EnableAIUnk0x48FlagForNonstandardBoard_80141F4(void) {
    enable_ai_flag_for_nonstandard_board(R5);
    RETURN_TO_CALLER();
}

/* ── battle_applyStatusTickDamage_80142B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_applyStatusTickDamage_80142B0(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* Battle effects bit set while a damage-over-time status is active. */
#define BATTLE_EFFECT_DAMAGE_OVER_TIME (1u << 3)

/* Pending damage a damage-over-time status tick deals. This is its own name:
 * AI_ATTACK_DAMAGE_BASE belongs to AIAttackVars.Damage, not to status ticks. */
enum { STATUS_TICK_DAMAGE = 10 };

/* Status tick: when the battle effects word has the damage-over-time bit set,
 * the battle object takes a pending damage of STATUS_TICK_DAMAGE. */
static void apply_status_tick_damage(BattleObject *battleObject) {
    u32 battleEffects = call_GetBattleEffects_battle_applyStatusTickDamage_80142B0();
    if (battleEffects & BATTLE_EFFECT_DAMAGE_OVER_TIME)
        battleObject->Damage = STATUS_TICK_DAMAGE;
}

/* battle_applyStatusTickDamage_80142B0: r5 = battle object. No outputs. */
Next battle_applyStatusTickDamage_80142B0(void) {
    apply_status_tick_damage(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applySelfDamageFromBattleEffect_80142C2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_applySelfDamageFromBattleEffect_80142C2(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* battle_applySelfDamageFromBattleEffect_80142C2 (080142C2): if the battle object's
 * current effects include the self-damage bit (0x8), set its collision data's
 * self-damage amount to 10.
 *   inputs:  r5 (battle object), lr
 *   outputs: nz r0 r1 lr
 */

#define BATTLE_EFFECT_SELF_DAMAGE_MASK  0x8u
#define SELF_DAMAGE_AMOUNT              10u

typedef struct {
    u32 r0;          /* value left in r0 */
    u32 r1;          /* value left in r1 */
    u32 flagResult;  /* result of the last flag-setting instruction (for N/Z) */
} SelfDamageResult;

static SelfDamageResult apply_self_damage_from_battle_effect(u32 battleObject_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    SelfDamageResult result;
    u32 effects = call_GetBattleEffects_battle_applySelfDamageFromBattleEffect_80142C2();
    u32 masked = effects & BATTLE_EFFECT_SELF_DAMAGE_MASK;

    if (masked == 0) {
        /* No self-damage effect: r0 keeps the effects value, r1 = mask, flags from the TST. */
        result.r0 = effects;
        result.r1 = BATTLE_EFFECT_SELF_DAMAGE_MASK;
        result.flagResult = masked;
        return result;
    }

    /* Self-damage effect active: store the damage amount into the collision data. */
    {
        CollisionData *collisionData = G(CollisionData, battleObject->CollisionDataPtr);
        collisionData->SelfDamage = SELF_DAMAGE_AMOUNT;
        result.r0 = SELF_DAMAGE_AMOUNT;
        result.r1 = (uintptr_t)collisionData;
        result.flagResult = SELF_DAMAGE_AMOUNT;  /* flags come from the MOV r0, #0xA */
    }
    return result;
}

/* battle_applySelfDamageFromBattleEffect_80142C2(r5 = battle object) -> r0, r1, nz */
Next battle_applySelfDamageFromBattleEffect_80142C2(void) {
    SelfDamageResult result = apply_self_damage_from_battle_effect(R5);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(result.flagResult);
    RETURN_TO_CALLER();
}

/* ── battleObject_checkAngerTrigger_80142DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode_battleObject_checkAngerTrigger_80142DC(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_checkAngerTrigger_80142DC;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_checkAngerTrigger_80142DC call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_checkAngerTrigger_80142DC(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_checkAngerTrigger_80142DC){ R0, R6 };
}

u32 object_read_flags(u32 object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_checkAngerTrigger_80142DC(u32 object_addr) {
    return object_read_flags(object_addr);
}

u32 get_ai_script_counter(u32 battleObject_addr);
/* generated wrapper: battleObject_aiGetUnk4cPtr_801442C calls its typed function get_ai_script_counter directly (C values, no guest registers) */
static inline u32 call_battleObject_aiGetUnk4cPtr_801442C(u32 battleObject_addr) {
    return get_ai_script_counter(battleObject_addr);
}

typedef struct { u32 r2; } call_object_setFlag2_result;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result call_object_setFlag2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result){ R2 };
}

/* battleObject_checkAngerTrigger_80142DC: 080142DC-08014326 THUMB, bn6f asm00_2.s:13027
 *
 * Sets flag 0x200 on a battle object when its AI value is high enough, or when its
 * collision box is tall enough, unless the battle mode or the object's flags/alliance
 * rule the check out. r2 is returned unchanged on every path that sets nothing. */

#define ANGER_SKIP_BATTLE_MODE   1          /* GetBattleMode value that skips the check */
#define NAVI_STATS_BYTE_29       0x29       /* first NaviStats byte checked (must be 0) */
#define NAVI_STATS_BYTE_2C       0x2C       /* second NaviStats byte checked (must be 0) */
#define ANGER_BLOCK_FLAG         (1u << 21) /* object flag that blocks the trigger */
#define ANGER_AI_THRESHOLD       0x78       /* AI value at or above which anger triggers */
#define ANGER_HEIGHT_THRESHOLD   0x96       /* collision height (halved) at or above which it triggers */
#define ANGER_SET_FLAG           (1u << 9)  /* flag set when anger triggers */

/* Returns the r2 to output: object_setFlag2's result if the flag was set,
 * otherwise r2_in unchanged. */
u32 check_anger_trigger(u32 battle_object_addr, u32 r2_in) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    if (call_GetBattleMode_battleObject_checkAngerTrigger_80142DC() == ANGER_SKIP_BATTLE_MODE)
        return r2_in;

    /* Both alliance checks must read zero to continue. */
    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_checkAngerTrigger_80142DC(NAVI_STATS_BYTE_29, battle_object_addr).r0 != 0)
        return r2_in;
    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_checkAngerTrigger_80142DC(NAVI_STATS_BYTE_2C, battle_object_addr).r0 != 0)
        return r2_in;

    if (call_object_getFlag_battleObject_checkAngerTrigger_80142DC(battle_object_addr) & ANGER_BLOCK_FLAG)
        return r2_in;

    /* A high AI value triggers directly; otherwise check the collision height. */
    s32 ai_value = call_battleObject_aiGetUnk4cPtr_801442C(battle_object_addr);
    bool trigger = ai_value >= ANGER_AI_THRESHOLD;
    if (!trigger) {
        CollisionData *collision_data = G(CollisionData, battle_object->CollisionDataPtr);
        u16 height = collision_data->FinalDamage;
        trigger = (height >> 1) >= ANGER_HEIGHT_THRESHOLD;
    }

    if (!trigger)
        return r2_in;
    return call_object_setFlag2(ANGER_SET_FLAG, battle_object_addr).r2;
}

/* battleObject_checkAngerTrigger_80142DC(r5 = battle object, r2 = passed through) -> r2 */
Next battleObject_checkAngerTrigger_80142DC(void) {
    R2 = check_anger_trigger(R5, R2);
    RETURN_TO_CALLER();
}

/* ── battle_updatePlayerAngerState_8014326 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result call_unpackVerActorTyAndAIIdx_800F29C(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result){ R0, R2 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result_battle_updatePlayerAngerState_8014326;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_battle_updatePlayerAngerState_8014326 call_callPossiblyGetBattleEmotion_8015B54_battle_updatePlayerAngerState_8014326(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_battle_updatePlayerAngerState_8014326){ R0, R2, R3, R4, R5, R6 };
}

u32 object_read_flags(u32 object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_updatePlayerAngerState_8014326(u32 object_addr) {
    return object_read_flags(object_addr);
}

u32 get_object_flags2(u32 object_addr);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2_battle_updatePlayerAngerState_8014326(u32 object_addr) {
    return get_object_flags2(object_addr);
}

typedef struct { u32 r2; } call_object_clearFlag2_result;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result call_object_clearFlag2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result){ R2 };
}

typedef struct { u32 r2; } call_object_setFlag1_result_battle_updatePlayerAngerState_8014326;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battle_updatePlayerAngerState_8014326 call_object_setFlag1_battle_updatePlayerAngerState_8014326(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battle_updatePlayerAngerState_8014326){ R2 };
}

typedef struct { u32 r2, r5, r6; bool c, v; } call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_updatePlayerAngerState_8014326;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_updatePlayerAngerState_8014326 call_battle_setPlayerNaviStatsField0E_8015BEC_battle_updatePlayerAngerState_8014326(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_updatePlayerAngerState_8014326){ R2, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_battleObject_markUsedAction_80143A6_result_battle_updatePlayerAngerState_8014326;
/* register form: generated wrapper: battleObject_markUsedAction_80143A6 has no typed C interface yet */
static inline call_battleObject_markUsedAction_80143A6_result_battle_updatePlayerAngerState_8014326 call_battleObject_markUsedAction_80143A6_battle_updatePlayerAngerState_8014326(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_markUsedAction_80143A6);
    return (call_battleObject_markUsedAction_80143A6_result_battle_updatePlayerAngerState_8014326){ R2 };
}

typedef struct { u32 r2; } call_object_clearFlag_result_battle_updatePlayerAngerState_8014326;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_battle_updatePlayerAngerState_8014326 call_object_clearFlag_battle_updatePlayerAngerState_8014326(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_battle_updatePlayerAngerState_8014326){ R2 };
}

/* Anger bookkeeping for a player-side battle object (bn6f 08014326).
 * Only acts when the object's actor type is 2. Emotion 1 or 5 clears the
 * anger flags. Otherwise, if the "anger" flag is set, anger counts down and
 * marks the used action when it runs out. If not, a pending flag starts anger. */
static void update_player_anger_state(u32 battle_obj_addr) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    u32 actor_type = call_unpackVerActorTyAndAIIdx_800F29C(
        battle_obj->NameID).r0;
    if (actor_type != 2)
        return;

    AIData *ai_data = G(AIData, battle_obj->AIDataPtr);
    u32 emotion = call_callPossiblyGetBattleEmotion_8015B54_battle_updatePlayerAngerState_8014326(
        battle_obj->Alliance).r0;
    if (emotion == 5 || emotion == 1) {
        call_object_clearFlag2(0x200, battle_obj_addr);
        call_object_clearFlag_battle_updatePlayerAngerState_8014326(0x200000, battle_obj_addr);
        return;
    }

    if (call_object_getFlag_battle_updatePlayerAngerState_8014326(battle_obj_addr) & 0x200000) {
        /* Anger flag set: drain anger; mark the action used when it hits zero. */
        call_object_clearFlag2(0x200, battle_obj_addr);
        u32 anger = ai_data->Anger;
        if (anger != 0) {
            anger -= 1;
            ai_data->Anger = anger;
            if (anger != 0)
                return;
        }
        call_battleObject_markUsedAction_80143A6_battle_updatePlayerAngerState_8014326(battle_obj_addr);
        return;
    }

    /* Anger flag clear: only start anger if the trigger flag is set. */
    if ((call_object_getFlag2_battle_updatePlayerAngerState_8014326(battle_obj_addr) & 0x200) == 0)
        return;
    call_object_clearFlag2(0x200, battle_obj_addr);
    call_object_setFlag1_battle_updatePlayerAngerState_8014326(0x200000, battle_obj_addr);
    ai_data->Anger = 0x96 << 2;
    call_battle_setPlayerNaviStatsField0E_8015BEC_battle_updatePlayerAngerState_8014326(
        battle_obj->Alliance, 0x80);
}

/* r5 = battle object; r10 is passed through unchanged by the wrappers.
 * No results are computed here, so r4/r5 are left as the callees leave them. */
Next battle_updatePlayerAngerState_8014326(void) {
    update_player_anger_state(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_markUsedAction_80143A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool v; } call_GetBattleNaviStatsAddr_result_battleObject_markUsedAction_80143A6;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_battleObject_markUsedAction_80143A6 call_GetBattleNaviStatsAddr_battleObject_markUsedAction_80143A6(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_battleObject_markUsedAction_80143A6){ R0, OVERFLOW_FLAG() };
}

/* Clear the transient action flags on a battle object: Flags1 bit 0x200000 (1 << 0x15)
 * and Flags2 bit 0x200. Both helpers set R0 and make one call to the game routine. */
static void object_clearFlag_call(u32 flagBits) { /* register form: calls object_clearFlag, which has no typed C interface yet (noted by the tool) */
    R0 = flagBits;
    GUEST_CALL(object_clearFlag);
}

static void object_clearFlag2_call(u32 flagBits) { /* register form: calls object_clearFlag2, which has no typed C interface yet (noted by the tool) */
    R0 = flagBits;
    GUEST_CALL(object_clearFlag2);
}

/* Mark the battle object's navi stats as having used its action (byte +0xE = 0x80). */
static void markNaviActionUsed(u32 battleObject_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    u8 alliance = battleObject->Alliance;
    call_GetBattleNaviStatsAddr_result_battleObject_markUsedAction_80143A6 navi = call_GetBattleNaviStatsAddr_battleObject_markUsedAction_80143A6(alliance);
    ST8(navi.r0 + 0xE, 0x80);
}

/* End-of-AI-step cleanup: clear the transient action flags, then zero the
 * AI anger and AI script counter. */
static void resetAIState(u32 battleObject_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    object_clearFlag_call(0x200000);
    object_clearFlag2_call(0x200);
    AIData *aiData = G(AIData, battleObject->AIDataPtr);
    aiData->Anger = 0;
    aiData->AIScriptCounter = 0;
}

void battleObject_markUsedAction(u32 battleObject) {
    markNaviActionUsed(battleObject);
    resetAIState(battleObject);
}

/* Thin adapter. R2 is not written here: it is left as the callees leave it. */
Next battleObject_markUsedAction_80143A6(void) {
    battleObject_markUsedAction(R5);
    RETURN_TO_CALLER();
}

/* ── battle_naviAISetFlag2Default ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_battle_aiAIDataUnk32IsZero_801445C_result_battle_naviAISetFlag2Default;
/* register form: generated wrapper: battle_aiAIDataUnk32IsZero_801445C has no typed C interface yet */
static inline call_battle_aiAIDataUnk32IsZero_801445C_result_battle_naviAISetFlag2Default call_battle_aiAIDataUnk32IsZero_801445C_battle_naviAISetFlag2Default(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_aiAIDataUnk32IsZero_801445C);
    return (call_battle_aiAIDataUnk32IsZero_801445C_result_battle_naviAISetFlag2Default){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n, c, v; } call_battle_checkAIDataUnk36IsNonZero_8014490_result_battle_naviAISetFlag2Default;
/* register form: generated wrapper: battle_checkAIDataUnk36IsNonZero_8014490 has no typed C interface yet */
static inline call_battle_checkAIDataUnk36IsNonZero_8014490_result_battle_naviAISetFlag2Default call_battle_checkAIDataUnk36IsNonZero_8014490_battle_naviAISetFlag2Default(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkAIDataUnk36IsNonZero_8014490);
    return (call_battle_checkAIDataUnk36IsNonZero_8014490_result_battle_naviAISetFlag2Default){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_object_setFlag2_result_battle_naviAISetFlag2Default;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_battle_naviAISetFlag2Default call_object_setFlag2_battle_naviAISetFlag2Default(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_battle_naviAISetFlag2Default){ R2 };
}

/* Object flag set on a navi whose AI data fields are both clear */
#define NAVI_AI_DEFAULT_FLAG2 0x200

/* Sets the default flag2 bit on the battle object, but only while its AI data
 * reports Unk32 as zero and Unk36 is not non-zero. */
static void navi_ai_set_default_flag2(u32 object) {
    if (!call_battle_aiAIDataUnk32IsZero_801445C_battle_naviAISetFlag2Default(object).z)
        return;
    if (!call_battle_checkAIDataUnk36IsNonZero_8014490_battle_naviAISetFlag2Default(object).z)
        return;
    call_object_setFlag2_battle_naviAISetFlag2Default(NAVI_AI_DEFAULT_FLAG2, object);
}

/* battle_naviAISetFlag2Default(r5 = battle object) */
Next battle_naviAISetFlag2Default(void) {
    navi_ai_set_default_flag2(R5);
    RETURN_TO_CALLER();
}

/* ── battle_updateAngerTint_80143E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool c, v; } call_sprite_setColorShader_result_battle_updateAngerTint_80143E4;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_battle_updateAngerTint_80143E4 call_sprite_setColorShader_battle_updateAngerTint_80143E4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_battle_updateAngerTint_80143E4){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tint a battle object's sprite with the anger shader when its anger meter is nonzero.
 * Shader index 0xF is the anger tint. Does nothing when anger is 0. */
#define ANGER_TINT_SHADER 0xF

static void update_anger_tint(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    AIData *ai_data = G(AIData, battle_object->AIDataPtr);
    u16 anger = ai_data->Anger;

    if (anger != 0)
        call_sprite_setColorShader_battle_updateAngerTint_80143E4(ANGER_TINT_SHADER, battle_object_addr);
}

/* battle_updateAngerTint_80143E4: r5 = battle object. No results. */
Next battle_updateAngerTint_80143E4(void) {
    update_anger_tint(R5);
    RETURN_TO_CALLER();
}

/* ── battle_runObjectAI_80143FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 time_stop_flag; bool z, n; } call_battle_isTimeStop_result;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result call_battle_isTimeStop_battle_runObjectAI_80143FC(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 paused_flag; bool z, n; } call_battle_isPaused_result_battle_runObjectAI_80143FC;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_battle_runObjectAI_80143FC call_battle_isPaused_battle_runObjectAI_80143FC(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_battle_runObjectAI_80143FC){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 object_read_flags(u32 object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_runObjectAI_80143FC(u32 object) {
    return object_read_flags(object);
}

void increment_ai_script_counter(u32 battle_object_addr);
/* generated wrapper: battle_incrementAIDataUnk4c_8014432 calls its typed function increment_ai_script_counter directly (C values, no guest registers) */
static inline void call_battle_incrementAIDataUnk4c_8014432(u32 battle_object_addr) {
    increment_ai_script_counter(battle_object_addr);
}

void clear_ai_script_counter(u32 battle_object_addr);
/* generated wrapper: battle_clearAIDataField4c_8014424 calls its typed function clear_ai_script_counter directly (C values, no guest registers) */
static inline void call_battle_clearAIDataField4c_8014424(u32 battle_object_addr) {
    clear_ai_script_counter(battle_object_addr);
}

/* battle_runObjectAI_80143FC (080143FC): per-object AI tick.
 * Does nothing while time is stopped or the battle is paused. Otherwise it
 * increments the AI counter if the object's flags have either bit 0xC00 set,
 * or clears the AI data field if they don't. Returns the object, which is
 * the value the object pointer register holds after the tick. */
#define AI_FLAG_MASK 0xC00

static u32 tick_object_ai(u32 object) {
    /* Z clear means time is stopped (same convention as TestEventFlag). */
    if (!call_battle_isTimeStop_battle_runObjectAI_80143FC().z)
        return object;
    if (!call_battle_isPaused_battle_runObjectAI_80143FC().z)
        return object;

    u32 flags = call_object_getFlag_battle_runObjectAI_80143FC(object);
    if (flags & AI_FLAG_MASK)
        call_battle_incrementAIDataUnk4c_8014432(object);
    else
        call_battle_clearAIDataField4c_8014424(object);
    return object;
}

void run_object_ai(u32 object) {
    tick_object_ai(object);
}

/* battle_runObjectAI_80143FC: object AI tick, object pointer in r5. */
Next battle_runObjectAI_80143FC(void) {
    R5 = tick_object_ai(R5);
    RETURN_TO_CALLER();
}

/* ── battle_clearAIDataField4c_8014424 ── */
/* Reset a battle object's AI script counter to 0 (the script restarts from the top).
 * battle_object: pointer to the battle object whose AI data is cleared. */
void clear_ai_script_counter(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    AIData *ai_data = G(AIData, battle_object->AIDataPtr);
    ai_data->AIScriptCounter = 0;
}

/* battle_clearAIDataField4c_8014424(r5 = battle object) */
Next battle_clearAIDataField4c_8014424(void) {
    clear_ai_script_counter(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_aiGetUnk4cPtr_801442C ── */
/* Get the battle object's current AI script counter. */
u32 get_ai_script_counter(u32 battleObject_addr) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    AIData *aiData = G(AIData, battleObject->AIDataPtr);
    return aiData->AIScriptCounter;
}

Next battleObject_aiGetUnk4cPtr_801442C(void) {
    R0 = get_ai_script_counter(R5);
    RETURN_TO_CALLER();
}

/* ── battle_incrementAIDataUnk4c_8014432 ── */
/* Advance the AI script counter of a battle object's AI data block. */
void increment_ai_script_counter(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    AIData *ai_data = G(AIData, battle_object->AIDataPtr);
    u32 script_counter = ai_data->AIScriptCounter;
    ai_data->AIScriptCounter = script_counter + 1;
}

/* battle_incrementAIDataUnk4c_8014432: r5 = battle object. Clobbers r0, r1 and flags. */
Next battle_incrementAIDataUnk4c_8014432(void) {
    increment_ai_script_counter(R5);
    RETURN_TO_CALLER();
}

/* ── ai_clearCounterHitChainFlag ── */
/* Clear the counter-hit chain flag of an AI battle object.
 * Loads the object's AIData pointer (which the original leaves behind in r3),
 * then writes 0xFFFF to its CounterHitChainFlag field.
 *
 * ai_clear_counter_hit_chain_flag(r5 = battle object) -> r3 = AIData pointer */
u32 ai_clear_counter_hit_chain_flag(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    AIData *ai_data = G(AIData, battle_object->AIDataPtr);
    ai_data->CounterHitChainFlag = 0xFFFF;
    return (uintptr_t)ai_data;
}

/* ai_clearCounterHitChainFlag(r5 = battle object) -> r3 = AIData pointer */
Next ai_clearCounterHitChainFlag(void) {
    R3 = ai_clear_counter_hit_chain_flag(R5);
    RETURN_TO_CALLER();
}

/* ── ai_clearCounterHitChain ── */
/* Reset the object's counter-hit chain flag in its AI data.
 * Returns the AI data pointer, which callers expect to find in r3. */
static u32 clear_counter_hit_chain(BattleObject *battle_object) {
    AIData *ai_data = G(AIData, battle_object->AIDataPtr);

    ai_data->CounterHitChainFlag = 0;
    return (uintptr_t)ai_data;
}

/* ai_clearCounterHitChain(r5 = battle object) -> r3 = AI data */
Next ai_clearCounterHitChain(void) {
    R3 = clear_counter_hit_chain(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiAIDataUnk32IsZero_801445C ── */
/* Reads the counter-hit chain flag from the AI data of a battle object.
 * Returns the halfword zero-extended to 32 bits. */
static u32 counter_hit_chain_flag(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    AIData *ai_data = G(AIData, battle_object->AIDataPtr);
    return ai_data->CounterHitChainFlag;
}

/* battle_aiAIDataUnk32IsZero_801445C(r5 = battle object) -> r0 = flag; flags from CMP r0, #0 */
Next battle_aiAIDataUnk32IsZero_801445C(void) {
    R0 = counter_hit_chain_flag(R5);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── nullsub_6 ── */
/* nullsub_6: 08014464-08014466 THUMB, bn6f asm00_2.s:13306
 * A do-nothing routine: it just returns to its caller. */
static void nullsub_6_body(void) {
    /* Intentionally empty. */
}

/* inputs: lr; outputs: none */
Next nullsub_6(void) {
    nullsub_6_body();
    RETURN_TO_CALLER();
}

/* ── battle_setPoisonDamagePerTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_setPoisonDamagePerTick;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_setPoisonDamagePerTick call_battle_setPlayerNaviStatsField0E_8015BEC_battle_setPoisonDamagePerTick(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_setPoisonDamagePerTick){ R4, R5, R6 };
}

/* Value stored as the battle object's poison damage per tick (0x3C0 = 960). */
#define POISON_DAMAGE_PER_TICK 0x3C0

/* Set the object's poison damage per tick, then clear field 0x0E of the
 * navi stats for the object's side. */
void set_poison_damage_per_tick(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    AIData *ai_data = G(AIData, battle_object->AIDataPtr);

    ai_data->PoisonDamagePerTick = POISON_DAMAGE_PER_TICK;

    /* r4-r6 are left as the callee returns them */
    call_battle_setPlayerNaviStatsField0E_8015BEC_battle_setPoisonDamagePerTick(
        battle_object->Alliance, 0);
}

/* battle_setPoisonDamagePerTick(r5 = battle object) */
Next battle_setPoisonDamagePerTick(void) {
    set_poison_damage_per_tick(R5);
    RETURN_TO_CALLER();
}

/* ── battle_checkAIDataUnk36IsNonZero_8014490 ── */
/* Returns the poison damage-per-tick value (zero-extended halfword) from a
 * battle object's AI data. */
static u32 get_poison_damage_per_tick(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    AIData *ai_data = G(AIData, battle_object->AIDataPtr);
    return ai_data->PoisonDamagePerTick;
}

/* battle_checkAIDataUnk36IsNonZero_8014490(r5 = battle object) -> r0 = value,
 * flags as from CMP r0, #0. */
Next battle_checkAIDataUnk36IsNonZero_8014490(void) {
    R0 = get_poison_damage_per_tick(R5);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_tickPoisonHpLoss_8014498 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battle_isBattleOver_result;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result call_battle_isBattleOver(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result){ R0, R3 };
}

/* Poison damage: each battle tick, a poisoned object loses 1 HP.
 * Nothing happens once the battle is over, when the AI data sets no
 * poison damage, or when HP is already 1 (poison never kills). */
static void tick_poison_hp_loss(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    if (call_battle_isBattleOver().r0 != 0)
        return;

    AIData *aiData = G(AIData, object->AIDataPtr);
    u32 poisonDamage = aiData->PoisonDamagePerTick;
    if (poisonDamage == 0)
        return;

    u32 hp = object->HP;
    if (hp == 1)
        return;

    object->HP = hp - 1;
}

/* battle_tickPoisonHpLoss_8014498: r5 = battle object. No results. */
Next battle_tickPoisonHpLoss_8014498(void) {
    tick_poison_hp_loss(R5);
    RETURN_TO_CALLER();
}

/* ── battle_beginTurnOpenProcess_80144C0 ── */
/* Turn-open constants: the chip-hand bytes cleared at turn open, the AI data flag
 * it clears, and the battle effect bit that inverts control. */
enum {
    CHIP_HAND_CLEAR_START = 0x26,
    CHIP_HAND_CLEAR_SIZE = 0xC,
    AI_DATA_FLAG_UNK48 = 0x20,
    BATTLE_EFFECT_INVERT_CONTROL_BIT = 8,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 status, result_word, combat_flags, skip_ai_init; } call_battle_beginTurnResetObject_result;
/* register form: generated wrapper: battle_beginTurnResetObject has no typed C interface yet */
static inline call_battle_beginTurnResetObject_result call_battle_beginTurnResetObject(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_beginTurnResetObject);
    return (call_battle_beginTurnResetObject_result){ R3, R4, R6, R7 };
}

/* register form: no generated wrapper covers this callee; r0 = alliance, returns the hand address */
u32 get_battle_hand_addr(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(getBattleHandAddr_8010018);
    return R0;
}

/* register form: no generated wrapper covers this callee; r0 = destination, r1 = size */
static void zero_fill_by_halfword(u32 dest, u32 size) {
    R0 = dest;
    R1 = size;
    GUEST_CALL(ZeroFillByHalfword);
}

/* register form: no generated wrapper covers this callee; r0 = flag bits */
static void clear_ai_data_flag(u32 flags) {
    R0 = flags;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
}

/* register form: no generated wrapper covers this callee; returns the battle effect bits */
u32 get_battle_effects(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* register form: no generated wrapper covers this callee; r0 = alliance */
u32 network_invert(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(battle_networkInvert);
    return R0;
}

/* register form: no generated wrapper covers this callee; r0 = alliance, returns the player object or 0 */
static u32 find_player(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(battle_findPlayer);
    return R0;
}

/* register form: no generated wrapper covers this callee; it takes its object in r5 */
static void release_slot_of(u32 object) {
    u32 caller_object = R5;
    R5 = object;
    GUEST_CALL(releaseSlotByValue_801DC36);
    R5 = caller_object;
}

/* register form: no generated wrapper covers this callee; its result is in r3 */
static u32 no_custom_plus_modifier(void) {
    GUEST_CALL(battle_IsNoCustomPlusActive_80107C0);
    return R3;
}

/* register form: no generated wrapper covers this callee; r0 = hit modifier */
void set_object_hit_modifier(u32 modifier) {
    R0 = modifier;
    GUEST_CALL(battle_SetObjectHitModifier_8019F86);
}

/* register form: no generated wrapper covers this callee; r0 = region */
void set_collision_region(u32 region) {
    R0 = region;
    GUEST_CALL(object_setCollisionRegion);
}

/* register form: no generated wrapper covers this callee; no explicit arguments */
static void clear_power_attack_state(void) {
    GUEST_CALL(battleObject_clearPwrAtkState_8012EA8);
}

/* register form: no generated wrapper covers this callee; no explicit arguments */
static void init_ai_data(void) {
    GUEST_CALL(battleObject_initAIData_800FEEC);
}

/* register form: no generated wrapper covers these callees; no explicit arguments */
static void finish_turn_open_setup(void) {
    GUEST_CALL(battle_dispatchTransformationAiHandler_8014536);
    GUEST_CALL(battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C);
    GUEST_CALL(battle_applySelfDamageFromBattleEffect_80142C2);
}

/* Per-turn setup of a battle object.
 * A nonzero skip_ai_init leaves the AI data as it is. */
static void run_turn_open_setup(BattleObject *object, u32 skip_ai_init) {
    u32 hand = get_battle_hand_addr(object->Alliance);
    zero_fill_by_halfword(hand + CHIP_HAND_CLEAR_START, CHIP_HAND_CLEAR_SIZE);
    clear_ai_data_flag(AI_DATA_FLAG_UNK48);

    /* Under the control-invert battle effect, release the opposing player's slot */
    if (get_battle_effects() & BATTLE_EFFECT_INVERT_CONTROL_BIT) {
        if (network_invert(object->Alliance) == 0) {
            u32 opponent = find_player(object->Alliance ^ 1);
            if (opponent != 0)
                release_slot_of(opponent);
        }
    }

    set_object_hit_modifier(no_custom_plus_modifier());
    set_collision_region(1);
    clear_power_attack_state();
    if (!skip_ai_init)
        init_ai_data();
    finish_turn_open_setup();
}

typedef struct {
    u32 caller_scratch, caller_flags;
} TurnOpenSavedRegs;

/* Reset the battle object for a new turn, then run the turn-open setup.
 * The caller's scratch and flags values are handed back unchanged. */
static TurnOpenSavedRegs begin_turn_open_process(BattleObject *object, u32 object_addr,
                                                 u32 caller_scratch, u32 reset_arg,
                                                 u32 caller_flags) {
    TurnOpenSavedRegs saved = { caller_scratch, caller_flags };
    call_battle_beginTurnResetObject_result reset =
        call_battle_beginTurnResetObject(object_addr, reset_arg, 0);

    run_turn_open_setup(object, reset.skip_ai_init);
    return saved;
}

/* battle_beginTurnOpenProcess_80144C0(the battle object) */
Next battle_beginTurnOpenProcess_80144C0(void) {
    TurnOpenSavedRegs saved = begin_turn_open_process(G(BattleObject, R5), R5, R4, R6, R7);
    R4 = saved.caller_scratch;
    R7 = saved.caller_flags;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchTransformationAiHandler_8014536 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 stat_value, scratch; bool overflow; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8014536;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8014536 call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8014536(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8014536){ R0, R6, OVERFLOW_FLAG() };
}

/* Calls a handler through its jump-table code address. The handler reads and
 * writes the guest registers (r4, r5, r10 in; r3, r5, r6, r8-r12 out) directly. */
void run_guest_handler(u32 handler_addr) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler_addr);
}

enum {
    NAVI_STAT_TRANSFORMATION = 0x2C /* navi stat byte that selects the AI handler */
};

/* Reads the transformation stat for this battle object's side and runs the
 * matching AI handler. The original also loads the AI data pointer here, but
 * that value is overwritten by the stat getter before any use. */
static void run_object_ai_handler(u32 battle_object) {
    u32 transformation = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8014536(NAVI_STAT_TRANSFORMATION, battle_object).stat_value;
    /* ROM jump table of AI handler code addresses, one word per transformation. */
    u32 handler = JumpTable8014550[transformation];
    run_guest_handler(handler);
}

/* register form: the bl to the stats getter and the handler call both overwrite lr,
 * and the handler may overwrite r6. The original saves and restores lr and r6 with
 * push {r6,lr} / pop {r6,pc}, so the adapter saves them on entry and restores them
 * before returning. */
Next battle_dispatchTransformationAiHandler_8014536(void) {
    u32 caller_lr = LR;
    u32 entry_r6 = R6;
    run_object_ai_handler(R5);
    R6 = entry_r6;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── nullsub_51 ── */
/* nullsub_51 (0x080145B4): an empty routine. Callers rely only on the return. */
static void nullsub_51_body(void) {
}

/* nullsub_51(lr = return address). Does nothing and returns to the caller. */
Next nullsub_51(void) {
    nullsub_51_body();
    RETURN_TO_CALLER();
}

/* ── nullsub_56 ── */
/* nullsub_56: an empty placeholder function (a no-op hook point).
 * It takes no arguments, changes nothing, and simply returns to its caller. */
static void nullsub_56_body(void) {
    /* nothing to do */
}

/* sub_080145C0(nullsub_56) */
Next nullsub_56(void) {
    nullsub_56_body();
    RETURN_TO_CALLER();
}

/* ── battle_clearObjectStatusUnlessPhase1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n; } call_battle_clearObjectStatusFlagsAndTimers_801A264_result;
/* register form: generated wrapper: battle_clearObjectStatusFlagsAndTimers_801A264 has no typed C interface yet */
static inline call_battle_clearObjectStatusFlagsAndTimers_801A264_result call_battle_clearObjectStatusFlagsAndTimers_801A264(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearObjectStatusFlagsAndTimers_801A264);
    return (call_battle_clearObjectStatusFlagsAndTimers_801A264_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Skips the per-object status cleanup while the battle is in phase 1;
 * otherwise runs battle_clearObjectStatusFlagsAndTimers on the current object.
 * Returns the outgoing r3: the callee's result, or the incoming r3 untouched
 * when the phase-1 check skips the call (the original leaves r3 alone there). */
static u32 clear_object_status_unless_phase1(u32 object_r5, u32 toolkit_addr, u32 r3) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    BattleState *battleState = G(BattleState, toolkit->BattleStatePtr);
    u32 battlePhase = battleState->BattlePhase;

    if (battlePhase == 1)
        return r3;

    return call_battle_clearObjectStatusFlagsAndTimers_801A264(object_r5).r3;
}

/* battle_clearObjectStatusUnlessPhase1(r5 = battle object, r10 = toolkit, lr = return)
 * -> r3; nz/c/v and r0-r2/lr are clobbered, callers ignore them. */
Next battle_clearObjectStatusUnlessPhase1(void) {
    R3 = clear_object_status_unless_phase1(R5, R10, R3);
    RETURN_TO_CALLER();
}

/* ── SetObjectAirshoeFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_object_setFlag1_result_SetObjectAirshoeFlag;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_SetObjectAirshoeFlag call_object_setFlag1_SetObjectAirshoeFlag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_SetObjectAirshoeFlag){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Give the object the AirShoe flag, letting it stand over holes. */
static void set_object_airshoe_flag(u32 battle_object) {
    call_object_setFlag1_SetObjectAirshoeFlag(OBJECT_FLAGS_AIRSHOE, battle_object);
}

/* SetObjectAirshoeFlag(r5 = battle object) */
Next SetObjectAirshoeFlag(void) {
    set_object_airshoe_flag(R5);
    RETURN_TO_CALLER();
}

/* ── SetObjectSuperArmorFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_object_setFlag1_result_SetObjectSuperArmorFlag;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_SetObjectSuperArmorFlag call_object_setFlag1_SetObjectSuperArmorFlag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_SetObjectSuperArmorFlag){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Give the battle object super armor by setting its super armor object flag. */
static void set_object_super_armor(u32 battle_object) {
    call_object_setFlag1_SetObjectSuperArmorFlag(1u << OBJECT_FLAGS_SUPERARMOR_BIT, battle_object);
}

/* SetObjectSuperArmorFlag(r5 = battle object) */
Next SetObjectSuperArmorFlag(void) {
    set_object_super_armor(R5);
    RETURN_TO_CALLER();
}

/* ── nullsub_4 ── */
/* An unused hook: does nothing. */
static void do_nothing_nullsub_4(void) {
}

/* nullsub_4() */
Next nullsub_4(void) {
    do_nothing_nullsub_4();
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionAndResolveCleared_8014606 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_setFlag1_result;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result call_object_setFlag1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result){ R2 };
}

typedef struct { u32 r3; } call_battle_IsNoCustomPlusActive_80107C0_result;
/* register form: generated wrapper: battle_IsNoCustomPlusActive_80107C0 has no typed C interface yet */
static inline call_battle_IsNoCustomPlusActive_80107C0_result call_battle_IsNoCustomPlusActive_80107C0(void) {
    GUEST_CALL(battle_IsNoCustomPlusActive_80107C0);
    return (call_battle_IsNoCustomPlusActive_80107C0_result){ R3 };
}

typedef struct { u32 r1, r2, r3, r4, r6; } call_object_updateCollisionData_result;
/* register form: generated wrapper: object_updateCollisionData has no typed C interface yet */
static inline call_object_updateCollisionData_result call_object_updateCollisionData(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_updateCollisionData);
    return (call_object_updateCollisionData_result){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool z, n, c, v; } call_battle_spawnAndLinkTypeF_80E1620_result;
/* register form: generated wrapper: battle_spawnAndLinkTypeF_80E1620 has no typed C interface yet */
static inline call_battle_spawnAndLinkTypeF_80E1620_result call_battle_spawnAndLinkTypeF_80E1620(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_spawnAndLinkTypeF_80E1620);
    return (call_battle_spawnAndLinkTypeF_80E1620_result){ R0, R1, R2, R3, R4, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    COLLISION_OBJECT_FLAGS = 0x30,   /* flags set through object_setFlag1 */
    COLLISION_UPDATE_ARG1  = 0x10,
    COLLISION_UPDATE_ARG2  = 2,
    COLLISION_DATA_PENDING = 0x40    /* word in the collision data; zero once cleared */
};

/* Refresh the object's collision data. If the word at +0x40 of that data is
 * clear, spawn and link the follow-up type F object.
 * Returns that word, or the spawn routine's r0 when it was called. */
/* register form: callers branch on the flags, which come from the compare with
 * zero on one path and from the spawn routine (all of N, Z, C, V) on the other */
static u32 update_collision_and_resolve_cleared(u32 object) {
    call_object_setFlag1(COLLISION_OBJECT_FLAGS, object);

    u32 noCustomPlus = call_battle_IsNoCustomPlusActive_80107C0().r3;
    call_object_updateCollisionData_result collision = call_object_updateCollisionData(
        COLLISION_UPDATE_ARG1, COLLISION_UPDATE_ARG2, noCustomPlus, object);

    u32 pendingAddr = collision.r6 + COLLISION_DATA_PENDING;
    u32 pending = LD32(pendingAddr);

    SET_FLAGS_CMP(pending, 0);
    if (pending != 0)
        return pending;

    return call_battle_spawnAndLinkTypeF_80E1620(
        collision.r1, collision.r2, collision.r3, collision.r4, object, pendingAddr).r0;
}

/* object_updateCollisionAndResolveCleared_8014606(r5 = object) -> r0, flags */
Next object_updateCollisionAndResolveCleared_8014606(void) {
    u32 callerR7 = R7;   /* r7 is passed on to the spawn routine, so restore it */
    R0 = update_collision_and_resolve_cleared(R5);
    R7 = callerR7;
    RETURN_TO_CALLER();
}

/* ── battle_clearStatusAndUpdateCollision_801462A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_battle_clearObjectStatusFlagsAndTimers_801A264_result_sub_801462A;
/* register form: generated wrapper: battle_clearObjectStatusFlagsAndTimers_801A264 has no typed C interface yet */
static inline call_battle_clearObjectStatusFlagsAndTimers_801A264_result_sub_801462A call_battle_clearObjectStatusFlagsAndTimers_801A264_sub_801462A(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearObjectStatusFlagsAndTimers_801A264);
    return (call_battle_clearObjectStatusFlagsAndTimers_801A264_result_sub_801462A){ R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_object_updateCollisionAndResolveCleared_8014606_result_sub_801462A;
/* register form: generated wrapper: object_updateCollisionAndResolveCleared_8014606 has no typed C interface yet */
static inline call_object_updateCollisionAndResolveCleared_8014606_result_sub_801462A call_object_updateCollisionAndResolveCleared_8014606_sub_801462A(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(object_updateCollisionAndResolveCleared_8014606);
    return (call_object_updateCollisionAndResolveCleared_8014606_result_sub_801462A){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-frame object step: outside battle phase 1, first reset the object's status flags
 * and timers; then update its collision and resolve it if cleared.
 * Registers and flags left for the caller come straight from the last callee. */
static void clear_status_and_update_collision(u32 toolkit_addr, u32 r4, u32 object, u32 r6) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    BattleState *battle_state = G(BattleState, toolkit->BattleStatePtr);

    if (battle_state->BattlePhase != 1)
        call_battle_clearObjectStatusFlagsAndTimers_801A264_sub_801462A(object);

    call_object_updateCollisionAndResolveCleared_8014606_sub_801462A(r4, object, r6);
}

/* battle_clearStatusAndUpdateCollision_801462A(r4, r5 = object, r6, r10 = toolkit) */
Next battle_clearStatusAndUpdateCollision_801462A(void) {
    clear_status_and_update_collision(R10, R4, R5, R6);
    RETURN_TO_CALLER();
}

/* ── object_enableSuperArmorCollision ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_object_enableSuperArmorCollision(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_object_updateCollisionAndResolveCleared_8014606_result;
/* register form: generated wrapper: object_updateCollisionAndResolveCleared_8014606 has no typed C interface yet */
static inline call_object_updateCollisionAndResolveCleared_8014606_result call_object_updateCollisionAndResolveCleared_8014606(u32 r4, u32 r5, u32 r6) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(object_updateCollisionAndResolveCleared_8014606);
    return (call_object_updateCollisionAndResolveCleared_8014606_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Give the object super armor, then update its collision data to match.
 * `object` is the battle object (r5). r4 and r6 are not used here; they are
 * only handed on to the collision update. */
static void enable_super_armor(u32 r4_value, u32 object, u32 r6_value) {
    call_object_setFlag1_object_enableSuperArmorCollision(1u << OBJECT_FLAGS_SUPERARMOR_BIT, object);
    call_object_updateCollisionAndResolveCleared_8014606(r4_value, object, r6_value);
}

/* object_enableSuperArmorCollision(r4, r5 = battle object, r6)
 * The r3 and r5 outputs are whatever the collision update leaves in them. */
Next object_enableSuperArmorCollision(void) {
    enable_super_armor(R4, R5, R6);
    RETURN_TO_CALLER();
}

/* ── battle_initObjectCollisionAndLink_8014674 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_object_setFlag1_result_sub_8014674;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_8014674 call_object_setFlag1_sub_8014674(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_8014674){ R2 };
}

typedef struct { u32 r3; } call_battle_IsNoCustomPlusActive_80107C0_result_sub_8014674;
/* register form: generated wrapper: battle_IsNoCustomPlusActive_80107C0 has no typed C interface yet */
static inline call_battle_IsNoCustomPlusActive_80107C0_result_sub_8014674 call_battle_IsNoCustomPlusActive_80107C0_sub_8014674(void) {
    GUEST_CALL(battle_IsNoCustomPlusActive_80107C0);
    return (call_battle_IsNoCustomPlusActive_80107C0_result_sub_8014674){ R3 };
}

typedef struct { u32 r1, r2, r3, r4, r6; } call_object_updateCollisionData_result_sub_8014674;
/* register form: generated wrapper: object_updateCollisionData has no typed C interface yet */
static inline call_object_updateCollisionData_result_sub_8014674 call_object_updateCollisionData_sub_8014674(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_updateCollisionData);
    return (call_object_updateCollisionData_result_sub_8014674){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r2, r3, r4, r5, r6; } call_battle_spawnAndLinkTypeF_80E1620_result_sub_8014674;
/* register form: generated wrapper: battle_spawnAndLinkTypeF_80E1620 has no typed C interface yet */
static inline call_battle_spawnAndLinkTypeF_80E1620_result_sub_8014674 call_battle_spawnAndLinkTypeF_80E1620_sub_8014674(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_spawnAndLinkTypeF_80E1620);
    return (call_battle_spawnAndLinkTypeF_80E1620_result_sub_8014674){ R2, R3, R4, R5, R6 };
}

typedef struct { u32 r0, r1; bool z, n, c, v; } call_battle_clearAIDataStateBlock_result;
/* register form: generated wrapper: battle_clearAIDataStateBlock has no typed C interface yet */
static inline call_battle_clearAIDataStateBlock_result call_battle_clearAIDataStateBlock(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearAIDataStateBlock);
    return (call_battle_clearAIDataStateBlock_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object flag bits set here (the disassembly shows this literal as "=GameHeader") */
#define SUB_8014674_OBJECT_FLAGS 0x08000030

/* Set up the object's collision, spawn its linked type-F object if the word at +0x40 of the
 * block left in r6 is still empty, then clear the object's AI state block.
 * r7 is returned unchanged: it is only borrowed to pass the slot's address to the spawner. */
static u32 init_object_collision(u32 object, u32 saved_r7) {
    call_object_setFlag1_sub_8014674(SUB_8014674_OBJECT_FLAGS, object);

    u32 no_custom_plus = call_battle_IsNoCustomPlusActive_80107C0_sub_8014674().r3;
    call_object_updateCollisionData_result_sub_8014674 collision =
        call_object_updateCollisionData_sub_8014674(0x10, 2, no_custom_plus, object);

    u32 linked_slot = collision.r6 + 0x40;
    if (LD32(linked_slot) == 0) {
        call_battle_spawnAndLinkTypeF_80E1620_sub_8014674(collision.r1, collision.r2, collision.r3,
                                              collision.r4, object, linked_slot);
    }

    /* r0, r1 and the flags the caller sees are the ones this call leaves behind */
    call_battle_clearAIDataStateBlock(object);
    return saved_r7;
}

/* battle_initObjectCollisionAndLink_8014674(r5 = battle object) */
Next battle_initObjectCollisionAndLink_8014674(void) {
    R7 = init_object_collision(R5, R7);
    RETURN_TO_CALLER();
}

/* ── chatbox_installDescriptorBlocks_80147E4 ── */
/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void copy_words(const u32 *src, u32 *dest, u32 size) {
    R0 = (u32)src;
    R1 = (u32)dest;
    R2 = size;
    GUEST_CALL(CopyWords);
}

/* Install the two 0x10-byte descriptor blocks: copy each block into both the
 * live state at A_dword_20367F0 (at offsets 8 and 0x18) and the cached copies
 * at A_unk_203A980 / A_unk_203A990, then zero the state's word counter and
 * mark it active.
 */
static void install_descriptor_blocks(const u32 *src0, const u32 *src1) {
    u32 *state_base = (u32 *)A_dword_20367F0;

    copy_words(src0, state_base + 2,          0x10);
    copy_words(src0, (u32 *)A_unk_203A980,    0x10);
    copy_words(src1, (u32 *)(A_dword_20367F0 + 0x18), 0x10);
    copy_words(src1, (u32 *)A_unk_203A990,    0x10);

    ST32(state_base, 0);
    dword_20367F0.unk_04 = 1;
}

/* chatbox_installDescriptorBlocks_80147E4(r0 = src0 = byte_203F558,
 *             r1 = src1 = byte_203F658) */
Next chatbox_installDescriptorBlocks_80147E4(void) {
    install_descriptor_blocks((const u32 *)R0, (const u32 *)R1);
    RETURN_TO_CALLER();
}

/* ── timer_resetAndStart_801482C ── */
/* Zero the timer counter at dword_20367F0 and set the byte at +4 to 1 (start the timer). */
void timer_reset_and_start(void) {
    dword_20367F0.unk_00 = 0; /* Timer counter */
    byte_20367F4 = 1;   /* Timer active flag */
}

/* timer_resetAndStart_801482C: no register inputs or outputs beyond the return address. */
Next timer_resetAndStart_801482C(void) {
    timer_reset_and_start();
    RETURN_TO_CALLER();
}

/* ── battle_runControllerStep_801483C ── */
/* Calls the controller handler selected by the state byte at dword_20367F0.
 * The handler reads its context from r5-r7, which the original sets before the
 * jump and restores afterwards via pop, so the caller's values are kept. */

/* register form: the handler takes its context in r5-r7 (r0 = state byte, r5 =
 * dword_20367F0, r6 = +8, r7 = +0x18). C cannot pass these through the table call,
 * so they are set here and the caller's r5-r7 are restored before returning. */
static u32 call_controller_handler(u32 handler, u32 state) {
    u32 saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = state;
    R5 = A_dword_20367F0;
    R6 = A_dword_20367F0 + 8;
    R7 = A_dword_20367F0 + 0x18;
    GUEST_CALL_ADDR(handler);
    u32 result = R0;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    return result;
}

/* Runs the handler for the current controller state and returns the
 * controller's status byte afterwards. */
static u32 run_controller_step(void) {
    u32 state = dword_20367F0.unk_00_u8; /* Controller state byte */
    /* The index is the raw state byte, not scaled by 4, as the original indexes the table. */
    u32 handler = off_8014860[state / sizeof(*off_8014860)]; /* Controller handler table in ROM */
    call_controller_handler(handler, state);
    return byte_20367F4; /* Controller status byte */
}

/* battle_runControllerStep_801483C: 0801483C-0801486C THUMB */
Next battle_runControllerStep_801483C(void) {
    R0 = run_controller_step();
    RETURN_TO_CALLER();
}

/* ── battle_stepSlotsAndCheckBeastGate_801486C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r5; } call_sub_802DCDE_result;
/* register form: generated wrapper: battle_setBeastGateFlagIfSet_802DCDE has no typed C interface yet */
static inline call_sub_802DCDE_result call_sub_802DCDE(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setBeastGateFlagIfSet_802DCDE);
    return (call_sub_802DCDE_result){ R1, R3, R5 };
}

typedef struct { u32 r3, r5, r6; bool z, n; } call_canBattleObjectBeastOut_80159C6_result;
/* register form: generated wrapper: canBattleObjectBeastOut_80159C6 has no typed C interface yet */
static inline call_canBattleObjectBeastOut_80159C6_result call_canBattleObjectBeastOut_80159C6(u32 r0) {
    R0 = r0;
    GUEST_CALL(canBattleObjectBeastOut_80159C6);
    return (call_canBattleObjectBeastOut_80159C6_result){ R3, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3, r5; } call_sub_8015994_result;
/* register form: generated wrapper: battle_raiseAiFlag40IfPresent_8015994 has no typed C interface yet */
static inline call_sub_8015994_result call_sub_8015994(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_raiseAiFlag40IfPresent_8015994);
    return (call_sub_8015994_result){ R3, R5 };
}

/* Check two BattleObject slots (pointed to by r6 and r7) for a pending
 * transition and step any running action.  Writes 4 to [r5] when either
 * slot carries a type (offset 0 != 0xFF) without a running action
 * (offset 4 == 0xFF); otherwise writes 8.  For slots that are running
 * or fully empty, queries the beast-out gate and, if the gate allows
 * (Z clear from canBattleObjectBeastOut), calls battle_raiseAiFlag40IfPresent_8015994. */

static void inspect_battle_slots(u32 slot_a, u32 slot_b, u32 result_ptr) {
    u32 has_pending = 0;
    call_canBattleObjectBeastOut_80159C6_result beast;

    /* --- first slot --- */
    if (LD8(slot_a + 4) != 0xFF) {
        /* action running: step it, then query beast-out */
        call_sub_802DCDE(LD32(slot_a + 8));
        beast = call_canBattleObjectBeastOut_80159C6(LD32(slot_a + 8));
        if (!beast.z)
            call_sub_8015994(LD32(slot_a + 8));
    } else if (LD8(slot_a) != 0xFF) {
        /* type present but no action started: mark pending */
        has_pending = 1;
    } else {
        /* fully empty: only query beast-out */
        beast = call_canBattleObjectBeastOut_80159C6(LD32(slot_a + 8));
        if (!beast.z)
            call_sub_8015994(LD32(slot_a + 8));
    }

    /* --- second slot --- */
    if (LD8(slot_b + 4) != 0xFF) {
        call_sub_802DCDE(LD32(slot_b + 8));
        beast = call_canBattleObjectBeastOut_80159C6(LD32(slot_b + 8));
        if (!beast.z)
            call_sub_8015994(LD32(slot_b + 8));
    } else if (LD8(slot_b) != 0xFF) {
        has_pending = 1;
    } else {
        beast = call_canBattleObjectBeastOut_80159C6(LD32(slot_b + 8));
        if (!beast.z)
            call_sub_8015994(LD32(slot_b + 8));
    }

    ST32(result_ptr, has_pending ? 4u : 8u);
}

/* battle_stepSlotsAndCheckBeastGate_801486C(r5 = result ptr, r6 = slot A, r7 = slot B; r10, lr in) -> writes [r5] */
Next battle_stepSlotsAndCheckBeastGate_801486C(void) {
    inspect_battle_slots(R6, R7, R5);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBeastOutEvent_80148CC ── */
/* Calls a stage handler through its code address. */
/* register form: calls through a code address read from a table */
static void call_beast_out_stage(u32 stage, u32 handler) {
    R0 = stage;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* The actor's index is a byte offset into the Beast Out handler table. */
static void dispatch_beast_out_stage(ObjectHeader *actor, const u8 *handlers) {
    u32 stage = actor->Index;
    u32 handler = *(const u32 *)&handlers[stage];
    call_beast_out_stage(stage, handler);
}

Next battle_dispatchBeastOutEvent_80148CC(void) {
    u32 return_address = LR;
    dispatch_beast_out_stage(G(ObjectHeader, R5), G(u8, A_off_80148E0));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── activateCrossHappensHere_8014944 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5; } call_battle_clearAIFlag4000_801596E_result;
/* register form: generated wrapper: battle_clearAIFlag4000_801596E has no typed C interface yet */
static inline call_battle_clearAIFlag4000_801596E_result call_battle_clearAIFlag4000_801596E(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_clearAIFlag4000_801596E);
    return (call_battle_clearAIFlag4000_801596E_result){ R3, R5 };
}

typedef struct { u32 r0, r2, r3, r5; } call_battleObject_checkAIUnk0x48Flag0x80_801597C_result;
/* register form: generated wrapper: battleObject_checkAIUnk0x48Flag0x80_801597C has no typed C interface yet */
static inline call_battleObject_checkAIUnk0x48Flag0x80_801597C_result call_battleObject_checkAIUnk0x48Flag0x80_801597C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_checkAIUnk0x48Flag0x80_801597C);
    return (call_battleObject_checkAIUnk0x48Flag0x80_801597C_result){ R0, R2, R3, R5 };
}

/* activateCrossHappensHere_8014944: the callees return r5 (the controller block) in
 * their results, so ctrl is refreshed after each call. */
static void activate_cross_happens_here(u32 ctrl, u32 slot_a, u32 slot_b) {
    if (LD8(ctrl + 3) == 0) {
        /* Phase 0: clear the AI flag on each live slot's object, then advance to phase 4. */
        if (LD8(slot_a) != 0xFF) {
            ctrl = call_battle_clearAIFlag4000_801596E(LD32(slot_a + 8)).r5;
        }
        if (LD8(slot_b) != 0xFF) {
            ctrl = call_battle_clearAIFlag4000_801596E(LD32(slot_b + 8)).r5;
        }
        ST8(ctrl + 3, 4);
        return;
    }

    /* Phase 1: wait until neither object still carries the AI flag, then reset both slots. */
    call_battleObject_checkAIUnk0x48Flag0x80_801597C_result res;

    res = call_battleObject_checkAIUnk0x48Flag0x80_801597C(LD32(slot_a + 8));
    ctrl = res.r5;
    if (res.r0 != 0) {
        return;
    }

    res = call_battleObject_checkAIUnk0x48Flag0x80_801597C(LD32(slot_b + 8));
    ctrl = res.r5;
    if (res.r0 != 0) {
        return;
    }

    ST8(slot_a, 0xFF);     /* 0xFF marks the slot empty */
    ST8(slot_b, 0xFF);
    ST8(ctrl + 1, 8);
    ST16(ctrl + 2, 0);
}

/* activateCrossHappensHere_8014944: r5 = controller, r6/r7 = slot records */
Next activateCrossHappensHere_8014944(void) {
    activate_cross_happens_here(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_runBeastOutIntro_801498E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r2, r5; } call_SetScreenFade_result_battle_runBeastOutIntro_801498E;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_runBeastOutIntro_801498E call_SetScreenFade_battle_runBeastOutIntro_801498E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_runBeastOutIntro_801498E){ R2, R5 };
}

typedef struct { u32 r0, r1, r3; bool c, v; } call_IsScreenFadeActive_result_battle_runBeastOutIntro_801498E;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_runBeastOutIntro_801498E call_IsScreenFadeActive_battle_runBeastOutIntro_801498E(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_runBeastOutIntro_801498E){ R0, R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; } call_battle_IsBattleEnding_800A97A_result;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result call_battle_IsBattleEnding_800A97A(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result){ R0, R1, R3 };
}

typedef struct { bool z, n; } call_TestBattleFlag_0x40_result;
/* register form: generated wrapper: TestBattleFlag_0x40 has no typed C interface yet */
static inline call_TestBattleFlag_0x40_result call_TestBattleFlag_0x40(void) {
    GUEST_CALL(TestBattleFlag_0x40);
    return (call_TestBattleFlag_0x40_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result call_dispatch_801DA48(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Beast-Out battle intro: kicks off a screen fade, then once the fade finishes,
 * dispatches to the appropriate intro step and advances the battle-object state. */

/* Screen-fade kind selected by battle mode. */
#define FADE_KIND_MODE1   0x6C
#define FADE_KIND_DEFAULT 0x40

/* dispatch_801DA48 parameters for each intro variant. */
#define DISPATCH_MODE1      0x40A0
#define DISPATCH_NO_FLAG    0x4090
#define DISPATCH_FLAG_SET   0x24080
#define DISPATCH_ENDING     0x4080

/* Field offsets in the battle-object (r5 pointer). */
#define oBattleObject_state 0   /* u32, advanced to 8 when intro dispatches */
#define oBattleObject_step  3   /* u8,  → 0 idle, 4 fade-in-progress */

/* Run one tick of the beast-out battle-intro state machine. */
static void run_battle_intro(u32 obj) {
    /* First call (step == 0): start the screen fade and mark progress. */
    if (LD8(obj + oBattleObject_step) == 0) {
        u32 fade_kind = (call_GetBattleMode() == 1) ? FADE_KIND_MODE1 : FADE_KIND_DEFAULT;
        call_SetScreenFade_battle_runBeastOutIntro_801498E(fade_kind, 0x10);
        ST8(obj + oBattleObject_step, 4);
    }

    /* If the fade is still running, wait for next tick. */
    if (call_IsScreenFadeActive_battle_runBeastOutIntro_801498E().r0 != 0)
        return;

    /* Fade finished – choose the dispatch parameter based on mode, flag, and ending. */
    u32 ending_flag = call_battle_IsBattleEnding_800A97A().r0;
    u32 param;

    if (call_GetBattleMode() == 1) {
        param = DISPATCH_MODE1;
    } else if (call_TestBattleFlag_0x40().z) {
        param = DISPATCH_NO_FLAG;
    } else {
        param = DISPATCH_FLAG_SET;
    }

    /* Battle ending overrides all other choices. */
    if (ending_flag != 0)
        param = DISPATCH_ENDING;

    call_dispatch_801DA48(param);

    /* Advance the battle-object state machine to phase 8. */
    ST32(obj + oBattleObject_state, 8);
}

/* battle_runBeastOutIntro_801498E(r5 = battle object, r10 preserved)
 * outputs: r2 r3 r4 r5 r8 r9 r10 r11 r12 (set by callees) */
Next battle_runBeastOutIntro_801498E(void) {
    run_battle_intro(R5);
    RETURN_TO_CALLER();
}

/* ── battle_clearObjectActionIfNoAiFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r5, r7; } call_battle_isObjectInSpecialAiState_80159A2_result;
/* register form: generated wrapper: battle_isObjectInSpecialAiState_80159A2 has no typed C interface yet */
static inline call_battle_isObjectInSpecialAiState_80159A2_result call_battle_isObjectInSpecialAiState_80159A2(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_isObjectInSpecialAiState_80159A2);
    return (call_battle_isObjectInSpecialAiState_80159A2_result){ R0, R3, R5, R7 };
}

typedef struct { u32 r0, r3, r5, r7; } call_ai_CheckSpecialFlagPair_802DCEC_result;
/* register form: generated wrapper: ai_CheckSpecialFlagPair_802DCEC has no typed C interface yet */
static inline call_ai_CheckSpecialFlagPair_802DCEC_result call_ai_CheckSpecialFlagPair_802DCEC(u32 r0) {
    R0 = r0;
    GUEST_CALL(ai_CheckSpecialFlagPair_802DCEC);
    return (call_ai_CheckSpecialFlagPair_802DCEC_result){ R0, R3, R5, R7 };
}

/* Guest-side notes: the object pointers are in r6 (obj_a), r7 (obj_b) and r5 (obj_c).
 * The +8 field of an object is the pointer that the AI checks read, and the +4 byte
 * is the object's pending action. Callees may return new r5/r7, so the latest values
 * are kept for the later loads and stores. */
#define NO_ACTION 0xFF

static void clear_object_action_if_no_ai_flags(u32 obj_a, u32 obj_b, u32 obj_c) {
    u32 b = obj_b, c = obj_c;
    call_battle_isObjectInSpecialAiState_80159A2_result s;
    call_ai_CheckSpecialFlagPair_802DCEC_result f;

    /* Leave everything alone if either object is in a special AI state. */
    s = call_battle_isObjectInSpecialAiState_80159A2(LD32(obj_a + 8));
    b = s.r7; c = s.r5;
    if (s.r0 != 0)
        return;

    s = call_battle_isObjectInSpecialAiState_80159A2(LD32(b + 8));
    b = s.r7; c = s.r5;
    if (s.r0 != 0)
        return;

    /* Object A must also pass the flag-pair check before its action is cleared. */
    f = call_ai_CheckSpecialFlagPair_802DCEC(LD32(obj_a + 8));
    b = f.r7; c = f.r5;
    if (f.r0 != 0)
        return;
    ST8(obj_a + 4, NO_ACTION);

    /* Object B must pass the same check; then clear B's action and C's action byte. */
    f = call_ai_CheckSpecialFlagPair_802DCEC(LD32(b + 8));
    b = f.r7; c = f.r5;
    if (f.r0 != 0)
        return;
    ST8(b + 4, NO_ACTION);
    ST8(c + 4, 0);
}

Next battle_clearObjectActionIfNoAiFlags(void) {
    clear_object_action_if_no_ai_flags(R6, R7, R5);
    RETURN_TO_CALLER();
}

/* ── battle_runBeastTransformationAction_8014A38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battle_ai_getActorInfo_801595E_result_battle_runBeastTransformationAction_8014A38;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_battle_runBeastTransformationAction_8014A38 call_battle_ai_getActorInfo_801595E_battle_runBeastTransformationAction_8014A38(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_battle_runBeastTransformationAction_8014A38){ R0, R3 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result call_GetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result){ R0, R6 };
}

typedef struct { u32 r0, r3; } call_GetAIDataUnk0x48Flag_result;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result call_GetAIDataUnk0x48Flag(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result){ R0, R3 };
}

typedef struct { u32 r1, r2, r3, r5; bool z, n, c, v; } call_battleObject_updateSpriteAnimIfChanged_801BCD0_result;
/* register form: generated wrapper: battleObject_updateSpriteAnimIfChanged_801BCD0 has no typed C interface yet */
static inline call_battleObject_updateSpriteAnimIfChanged_801BCD0_result call_battleObject_updateSpriteAnimIfChanged_801BCD0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_updateSpriteAnimIfChanged_801BCD0);
    return (call_battleObject_updateSpriteAnimIfChanged_801BCD0_result){ R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; bool z, n; } call_ClearAIDataUnk0x48Flag_result_battle_runBeastTransformationAction_8014A38;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_battle_runBeastTransformationAction_8014A38 call_ClearAIDataUnk0x48Flag_battle_runBeastTransformationAction_8014A38(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_battle_runBeastTransformationAction_8014A38){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* battle_runBeastTransformationAction_8014A38 */

/* AI step handlers reached via a jump table have no generated wrappers;
 * call them through their code address with GUEST_CALL_ADDR.
 * register form: jump-table dispatch to per-alliance AI step routines */
static void call_ai_table_handler(u32 target, u32 hit_elem, u32 battle_obj, u32 attack_vars) {
    R0 = hit_elem;
    R5 = battle_obj;
    R7 = attack_vars;
    GUEST_CALL_ADDR(target);
}

/* Dispatch the per-type AI step for a beast-transformation attack, then update the
 * sprite animation unless the AI-data flag bit 0x80000 says to skip it.
 * Out-of-range actor types clear flag 0x80 and return. */
static void beast_transformation_ai_step(u32 battle_obj_addr, u32 attack_vars_addr) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    AIAttackVars *attack_vars = G(AIAttackVars, attack_vars_addr);
    u32 alliance = battle_obj->Alliance;
    u32 actor_type = call_battle_ai_getActorInfo_801595E_battle_runBeastTransformationAction_8014A38(alliance).r0;

    if (actor_type < 1 || actor_type > 0x18) {
        call_ClearAIDataUnk0x48Flag_battle_runBeastTransformationAction_8014A38(0x80, battle_obj_addr);
        return;
    }

    /* Select the handler table based on actor type */
    u32 table_base;
    if (actor_type >= 0x17) {
        table_base = A_off_8014AF0;
    } else if (actor_type >= 0x0D) {
        u32 stat_val = call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x2C, battle_obj_addr).r0; /* asm: r5 stays the battle object (callee reads its Alliance); passing the alliance byte read the wrong navi's stat */
        table_base = ((s32)stat_val > 0x0A) ? A_off_8014B04 : A_off_8014ADC;
    } else if (actor_type >= 0x0B) {
        table_base = A_off_8014AC8;
    } else {
        table_base = A_off_8014AB4;
    }

    /* Index the table by hit element and call the selected handler */
    u32 hit_elem = attack_vars->HitElement;
    u32 target = LD32(table_base + hit_elem);
    call_ai_table_handler(target, hit_elem, battle_obj_addr, attack_vars_addr);

    /* After the step returns, refresh sprite animation if not suppressed */
    u32 ai_flag = call_GetAIDataUnk0x48Flag(battle_obj_addr).r0;
    if (!(ai_flag & 0x80000))
        call_battleObject_updateSpriteAnimIfChanged_801BCD0(battle_obj_addr);
}

/* r5 = battle object, r7 = AI attack vars -> r5 r8 r9 r10 r11 r12 (via callees) */
Next battle_runBeastTransformationAction_8014A38(void) {
    beast_transformation_ai_step(R5, R7);
    RETURN_TO_CALLER();
}

/* ── aiAttack_windUpAndFlashTick_8014B98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battle_ai_getActorInfo_801595E_result_sub_8014B98;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_sub_8014B98 call_battle_ai_getActorInfo_801595E_sub_8014B98(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_sub_8014B98){ R0 };
}

typedef struct { u32 r5, r7; } call_battle_spawnLinkedType1b_result;
/* register form: generated wrapper: battle_spawnLinkedType1b has no typed C interface yet */
static inline call_battle_spawnLinkedType1b_result call_battle_spawnLinkedType1b(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnLinkedType1b);
    return (call_battle_spawnLinkedType1b_result){ R5, R7 };
}

typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result_sub_8014B98;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_sub_8014B98 call_sprite_forceWhitePalette_sub_8014B98(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_sub_8014B98){ R1, R2, R3 };
}

/* ai_attack_tick: one frame of the attack's wind-up and flash phases.
 * entry_r2 is passed through to battle_spawnLinkedType1b unchanged.
 * Returns the battle object pointer (r5) to keep for the caller. */
static u32 ai_attack_tick(u32 entry_r2, u32 battle_obj, u32 vars) {
    u32 obj = battle_obj;

    if (G(AIAttackVars, vars)->AttackElement == 0) {
        /* Wind-up: count StepTimer down; it goes negative when it was already 0. */
        s32 timer = (u32)G(AIAttackVars, vars)->StepTimer - 1;
        G(AIAttackVars, vars)->StepTimer = timer;
        if (timer >= 0)
            return obj;

        /* Wind-up finished: spawn the linked attack object at the actor's panel. */
        u32 alliance = G(BattleObject, obj)->Alliance;
        u32 actor_info = call_battle_ai_getActorInfo_801595E_sub_8014B98(alliance).r0;
        u32 panel_x = G(BattleObject, obj)->PanelX;
        u32 panel_y = G(BattleObject, obj)->PanelY;
        call_battle_spawnLinkedType1b_result spawned =
            call_battle_spawnLinkedType1b(panel_x, panel_y, entry_r2, 0x14, actor_info, obj);
        obj = spawned.r5;
        vars = spawned.r7;

        /* Enter the flash phase. */
        G(AIAttackVars, vars)->StepTimer = 0x28 + 8;
        ST32(vars + oAIAttackVars_ScratchVar, 0);
        G(AIAttackVars, vars)->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    }

    /* Flash phase: advance the counter and flash white for the first 6 steps. */
    u32 flash_step = LD32(vars + oAIAttackVars_ScratchVar) + 1;
    if ((s32)flash_step <= 6) {
        ST32(vars + oAIAttackVars_ScratchVar, flash_step);
        call_sprite_forceWhitePalette_sub_8014B98(obj);
    }

    /* Count StepTimer down again; when it reaches 0, set up the hit phase. */
    s32 timer = (u32)G(AIAttackVars, vars)->StepTimer - 1;
    G(AIAttackVars, vars)->StepTimer = timer;
    if (timer >= 0)
        return obj;

    G(AIAttackVars, vars)->StepTimer = AI_ATTACK_STEP_TIMER_WINDUP_STEP;
    ST16(vars + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
    ST32(vars + oAIAttackVars_ScratchVar, 0);
    return obj;
}

/* aiAttack_windUpAndFlashTick_8014B98(r2, r5 = battle object, r7 = attack vars) -> r5
 * register form: the wrapper for battle_spawnLinkedType1b loads r4 as an argument
 * and the callee leaves it changed; the original's pop {r4,...} restores the entry
 * value, so the adapter saves r4 on entry and restores it before returning. */
Next aiAttack_windUpAndFlashTick_8014B98(void) {
    u32 saved_r4 = R4;
    R5 = ai_attack_tick(R2, R5, R7);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_runTransformationIntroStep_8014BEE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battle_runTransformationIntroStep_8014BEE call_sprite_forceWhitePalette_battle_runTransformationIntroStep_8014BEE(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battle_runTransformationIntroStep_8014BEE){ R1, R2, R3 };
}

typedef struct { u32 r0, r6; bool v; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_runTransformationIntroStep_8014BEE(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE){ R0, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchDetachRelatedObject_8011384_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: battle_dispatchDetachRelatedObject_8011384 has no typed C interface yet */
static inline call_battle_dispatchDetachRelatedObject_8011384_result_battle_runTransformationIntroStep_8014BEE call_battle_dispatchDetachRelatedObject_8011384_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_dispatchDetachRelatedObject_8011384);
    return (call_battle_dispatchDetachRelatedObject_8011384_result_battle_runTransformationIntroStep_8014BEE){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3; } call_battle_ai_getActorInfo_801595E_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_battle_runTransformationIntroStep_8014BEE call_battle_ai_getActorInfo_801595E_battle_runTransformationIntroStep_8014BEE(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_battle_runTransformationIntroStep_8014BEE){ R0, R3 };
}

typedef struct { u32 r1, r2; } call_chip_class_lookup_800FC9E_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result_battle_runTransformationIntroStep_8014BEE call_chip_class_lookup_800FC9E_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result_battle_runTransformationIntroStep_8014BEE){ R1, R2 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_runTransformationIntroStep_8014BEE call_sprite_load_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_runTransformationIntroStep_8014BEE){ R4, R5 };
}

typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_sprite_loadAnimationData_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_runTransformationIntroStep_8014BEE call_sprite_loadAnimationData_battle_runTransformationIntroStep_8014BEE(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_runTransformationIntroStep_8014BEE){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_sprite_hasShadow_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline call_sprite_hasShadow_result_battle_runTransformationIntroStep_8014BEE call_sprite_hasShadow_battle_runTransformationIntroStep_8014BEE(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
    return (call_sprite_hasShadow_result_battle_runTransformationIntroStep_8014BEE){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_runTransformationIntroStep_8014BEE call_object_getFlip_battle_runTransformationIntroStep_8014BEE(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_runTransformationIntroStep_8014BEE){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r2; } call_object_setCoordinatesFromPanels_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result_battle_runTransformationIntroStep_8014BEE call_object_setCoordinatesFromPanels_battle_runTransformationIntroStep_8014BEE(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result_battle_runTransformationIntroStep_8014BEE){ R2 };
}

typedef struct { u32 r6, r7; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_runTransformationIntroStep_8014BEE(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE){ R6, R7 };
}

/* register form: generated wrapper: battle_setObjectTextId_8015B22 has no typed C interface yet */
static inline void call_battle_setObjectTextId_8015B22_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_setObjectTextId_8015B22);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8011268_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_sub_8011268_result_battle_runTransformationIntroStep_8014BEE call_sub_8011268_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_sub_8011268_result_battle_runTransformationIntroStep_8014BEE){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r4, r6; } call_battleObject_computeAIStepForwardDeltaX_8018856_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: battleObject_computeAIStepForwardDeltaX_8018856 has no typed C interface yet */
static inline call_battleObject_computeAIStepForwardDeltaX_8018856_result_battle_runTransformationIntroStep_8014BEE call_battleObject_computeAIStepForwardDeltaX_8018856_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_computeAIStepForwardDeltaX_8018856);
    return (call_battleObject_computeAIStepForwardDeltaX_8018856_result_battle_runTransformationIntroStep_8014BEE){ R0, R1, R4, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r6, r7; } call_battleObject_setCustomGaugeBarAnimate_801DC06_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: battleObject_setCustomGaugeBarAnimate_801DC06 has no typed C interface yet */
static inline call_battleObject_setCustomGaugeBarAnimate_801DC06_result_battle_runTransformationIntroStep_8014BEE call_battleObject_setCustomGaugeBarAnimate_801DC06_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_setCustomGaugeBarAnimate_801DC06);
    return (call_battleObject_setCustomGaugeBarAnimate_801DC06_result_battle_runTransformationIntroStep_8014BEE){ R1, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_runTransformationIntroStep_8014BEE call_PlaySoundEffect_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_runTransformationIntroStep_8014BEE){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_beginTurnOpenProcess_80144C0_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: battle_beginTurnOpenProcess_80144C0 has no typed C interface yet */
static inline call_battle_beginTurnOpenProcess_80144C0_result_battle_runTransformationIntroStep_8014BEE call_battle_beginTurnOpenProcess_80144C0_battle_runTransformationIntroStep_8014BEE(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_beginTurnOpenProcess_80144C0);
    return (call_battle_beginTurnOpenProcess_80144C0_result_battle_runTransformationIntroStep_8014BEE){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; } call_battleObject_markUsedAction_80143A6_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: battleObject_markUsedAction_80143A6 has no typed C interface yet */
static inline call_battleObject_markUsedAction_80143A6_result_battle_runTransformationIntroStep_8014BEE call_battleObject_markUsedAction_80143A6_battle_runTransformationIntroStep_8014BEE(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_markUsedAction_80143A6);
    return (call_battleObject_markUsedAction_80143A6_result_battle_runTransformationIntroStep_8014BEE){ R2 };
}

typedef struct { u32 r4, r5, r6; bool c, v; } call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_runTransformationIntroStep_8014BEE call_battle_setPlayerNaviStatsField0E_8015BEC_battle_runTransformationIntroStep_8014BEE(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_runTransformationIntroStep_8014BEE){ R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_clearInvulnerableTime_result_battle_runTransformationIntroStep_8014BEE;
/* register form: generated wrapper: object_clearInvulnerableTime has no typed C interface yet */
static inline call_object_clearInvulnerableTime_result_battle_runTransformationIntroStep_8014BEE call_object_clearInvulnerableTime_battle_runTransformationIntroStep_8014BEE(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearInvulnerableTime);
    return (call_object_clearInvulnerableTime_result_battle_runTransformationIntroStep_8014BEE){ R1, R2 };
}

/* battle_runTransformationIntroStep_8014BEE: 08014BEE-08014CC0 THUMB, bn6f asm00_2.s:14496
 *
 * Transformation intro step. On the first pass (AI attack element clear) it sets the
 * transformed object up: clears its related-object links, loads and positions the sprite,
 * re-registers the alliance stat, and plays the transformation sounds. On every pass it
 * counts the step timer down, and when the timer runs out it opens the next turn.
 *
 * Values the next call needs from r4/r5/r6/r7 are kept current as each call returns them.
 * The outputs (r5, r8-r12) are left in the guest registers by the calls themselves. */
static void run_transformation_intro_step(u32 turn_r4, u32 obj, u32 turn_r6, u32 ai) {
    call_sprite_forceWhitePalette_battle_runTransformationIntroStep_8014BEE(obj);

    if (G(AIAttackVars, ai)->AttackElement == 0) {
        G(BattleObject, obj)->RelatedObject1Ptr = 0;
        G(AIData, G(BattleObject, obj)->AIDataPtr)->TempAttackObjectPtr = 0;

        /* Detach the related object */
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE stat =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_runTransformationIntroStep_8014BEE(0x2C, obj);
        turn_r6 = stat.r6;
        call_battle_dispatchDetachRelatedObject_8011384_result_battle_runTransformationIntroStep_8014BEE detach =
            call_battle_dispatchDetachRelatedObject_8011384_battle_runTransformationIntroStep_8014BEE(stat.r0, obj);
        turn_r4 = detach.r4;
        turn_r6 = detach.r6;
        obj = detach.r5;
        ai = detach.r7;

        /* Load and set up the transformed sprite */
        call_battle_ai_getActorInfo_801595E_result_battle_runTransformationIntroStep_8014BEE actor =
            call_battle_ai_getActorInfo_801595E_battle_runTransformationIntroStep_8014BEE(G(BattleObject, obj)->Alliance);
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE stat29 =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_runTransformationIntroStep_8014BEE(0x29, obj);
        turn_r6 = stat29.r6;
        call_chip_class_lookup_800FC9E_result_battle_runTransformationIntroStep_8014BEE chip =
            call_chip_class_lookup_800FC9E_battle_runTransformationIntroStep_8014BEE(stat29.r0, actor.r0);
        call_sprite_load_result_battle_runTransformationIntroStep_8014BEE loaded = call_sprite_load_battle_runTransformationIntroStep_8014BEE(0x80, chip.r1, chip.r2, obj);
        turn_r4 = loaded.r4;
        obj = loaded.r5;

        call_sprite_loadAnimationData_result_battle_runTransformationIntroStep_8014BEE anim = call_sprite_loadAnimationData_battle_runTransformationIntroStep_8014BEE(obj);
        turn_r4 = anim.r4;
        obj = anim.r5;
        call_sprite_hasShadow_battle_runTransformationIntroStep_8014BEE(obj);
        call_object_setAnimation_battle_runTransformationIntroStep_8014BEE(0, obj);
        call_sprite_setAnimation_battle_runTransformationIntroStep_8014BEE(G(BattleObject, obj)->CurAnim, obj);
        anim = call_sprite_loadAnimationData_battle_runTransformationIntroStep_8014BEE(obj);
        turn_r4 = anim.r4;
        obj = anim.r5;

        call_object_getFlip_result_battle_runTransformationIntroStep_8014BEE flip = call_object_getFlip_battle_runTransformationIntroStep_8014BEE(obj);
        call_sprite_setFlip_battle_runTransformationIntroStep_8014BEE(flip.r0, obj);
        call_sprite_forceWhitePalette_battle_runTransformationIntroStep_8014BEE(obj);
        call_object_setCoordinatesFromPanels_battle_runTransformationIntroStep_8014BEE(obj);
        G(AIAttackVars, ai)->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;

        /* Re-register the alliance stat; show its text if it is in range 1..24 */
        call_battle_ai_getActorInfo_801595E_result_battle_runTransformationIntroStep_8014BEE actor2 =
            call_battle_ai_getActorInfo_801595E_battle_runTransformationIntroStep_8014BEE(G(BattleObject, obj)->Alliance);
        call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE setStat =
            call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_runTransformationIntroStep_8014BEE(0x2C, actor2.r0, obj);
        turn_r6 = setStat.r6;
        ai = setStat.r7;

        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE stat2 =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_runTransformationIntroStep_8014BEE(0x2C, obj);
        turn_r6 = stat2.r6;
        if (stat2.r0 >= 1 && stat2.r0 <= 0x18)
            call_battle_setObjectTextId_8015B22_battle_runTransformationIntroStep_8014BEE(stat2.r0, obj);

        /* Update the object's sub-state, then move it forward */
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_runTransformationIntroStep_8014BEE stat3 =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_runTransformationIntroStep_8014BEE(0x2C, obj);
        turn_r6 = stat3.r6;
        /* actor2.r3 is r3 as the last getActorInfo left it */
        call_sub_8011268_result_battle_runTransformationIntroStep_8014BEE sub = call_sub_8011268_battle_runTransformationIntroStep_8014BEE(stat3.r0, actor2.r3, obj);
        turn_r4 = sub.r4;
        turn_r6 = sub.r6;
        obj = sub.r5;
        ai = sub.r7;

        call_battleObject_computeAIStepForwardDeltaX_8018856_result_battle_runTransformationIntroStep_8014BEE step =
            call_battleObject_computeAIStepForwardDeltaX_8018856_battle_runTransformationIntroStep_8014BEE(3, obj);
        turn_r4 = step.r4;
        turn_r6 = step.r6;
        call_battleObject_setCustomGaugeBarAnimate_801DC06_result_battle_runTransformationIntroStep_8014BEE gauge =
            call_battleObject_setCustomGaugeBarAnimate_801DC06_battle_runTransformationIntroStep_8014BEE(step.r0, 0u - step.r1, obj);
        turn_r4 = gauge.r4;
        turn_r6 = gauge.r6;
        ai = gauge.r7;

        /* Transformation sounds; the second call takes r2 from the first */
        call_PlaySoundEffect_result_battle_runTransformationIntroStep_8014BEE snd = call_PlaySoundEffect_battle_runTransformationIntroStep_8014BEE(0x8D, gauge.r2);
        turn_r4 = snd.r4;
        turn_r6 = snd.r6;
        obj = snd.r5;
        ai = snd.r7;
        call_PlaySoundEffect_result_battle_runTransformationIntroStep_8014BEE snd2 = call_PlaySoundEffect_battle_runTransformationIntroStep_8014BEE(SOUND_LOG_IN_77, snd.r2);
        turn_r4 = snd2.r4;
        turn_r6 = snd2.r6;
        obj = snd2.r5;
        ai = snd2.r7;

        G(AIAttackVars, ai)->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    }

    /* Count the step timer down. While it has not run out, this step is done. */
    s32 timer = (s32)G(AIAttackVars, ai)->StepTimer - 1;
    G(AIAttackVars, ai)->StepTimer = timer;
    if (timer > 0)
        return;

    /* Timer ran out: open the next turn and close out this action */
    call_battle_beginTurnOpenProcess_80144C0_result_battle_runTransformationIntroStep_8014BEE turn =
        call_battle_beginTurnOpenProcess_80144C0_battle_runTransformationIntroStep_8014BEE(turn_r4, obj, turn_r6, ai);
    obj = turn.r5;
    ai = turn.r7;
    call_battleObject_markUsedAction_80143A6_battle_runTransformationIntroStep_8014BEE(obj);
    call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_runTransformationIntroStep_8014BEE player =
        call_battle_setPlayerNaviStatsField0E_8015BEC_battle_runTransformationIntroStep_8014BEE(G(BattleObject, obj)->Alliance, 0x80);
    obj = player.r5;
    call_object_clearInvulnerableTime_battle_runTransformationIntroStep_8014BEE(obj);
    /* asm: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(ai + oAIAttackVars_HitElement, AI_ATTACK_STEP_INTRO);
}

/* Thin adapter: the typed function above does all the work. */
Next battle_runTransformationIntroStep_8014BEE(void) {
    run_transformation_intro_step(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackTickBeastSp_8014CC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: setIndexedTableByte has no typed C interface yet */
static inline void call_setIndexedTableByte_battle_aiAttackTickBeastSp_8014CC0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(setIndexedTableByte);
}

typedef struct { u32 r3; } call_ClearAIDataUnk0x48Flag_result_battle_aiAttackTickBeastSp_8014CC0;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_battle_aiAttackTickBeastSp_8014CC0 call_ClearAIDataUnk0x48Flag_battle_aiAttackTickBeastSp_8014CC0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_battle_aiAttackTickBeastSp_8014CC0){ R3 };
}

u32 battle_clear_flags(u32 flags_to_clear, u32 toolkit);
/* generated wrapper: battle_clearFlags calls its typed function battle_clear_flags directly (C values, no guest registers) */
static inline void call_battle_clearFlags_battle_aiAttackTickBeastSp_8014CC0(u32 flags_to_clear) {
    battle_clear_flags(flags_to_clear, A_eToolkit);
}

typedef struct { u32 r3; } call_ClearAIData_Unk_44_Flag_result_battle_aiAttackTickBeastSp_8014CC0;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result_battle_aiAttackTickBeastSp_8014CC0 call_ClearAIData_Unk_44_Flag_battle_aiAttackTickBeastSp_8014CC0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result_battle_aiAttackTickBeastSp_8014CC0){ R3 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_battle_aiAttackTickBeastSp_8014CC0;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_battle_aiAttackTickBeastSp_8014CC0 call_object_exitAttackState_battle_aiAttackTickBeastSp_8014CC0(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_battle_aiAttackTickBeastSp_8014CC0){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Beast SP attack tick: on first use, arms the step timer and sets the attack element to 4.
 * Each tick counts the timer down. When it passes zero, the attack clears its AI flags,
 * resets the battle object's alliance table entry, and exits the attack state.
 * battleObj = r5, attackVars = r7, exitArg = r6 (forwarded unchanged to object_exitAttackState). */
static void battle_aiAttackTickBeastSp(u32 battleObj_addr, u32 exitArg, u32 attackVars) {
    BattleObject *battleObj = G(BattleObject, battleObj_addr);
    u32 elementAddr = attackVars + oAIAttackVars_AttackElement;
    u32 timerAddr = attackVars + oAIAttackVars_StepTimer;

    if (LD8(elementAddr) == 0) {
        ST16(timerAddr, 0x14);
        ST8(elementAddr, 4);
    }

    /* Count down. The stored timer is 16-bit, so it wraps to 0xFFFF after reaching zero.
     * The attack fires only when the value just before this tick was zero. */
    s32 remaining = LD16(timerAddr) - 1;
    ST16(timerAddr, remaining);
    if (remaining >= 0)
        return;

    call_setIndexedTableByte_battle_aiAttackTickBeastSp_8014CC0(battleObj->Alliance, 0xB, 1);
    call_ClearAIDataUnk0x48Flag_battle_aiAttackTickBeastSp_8014CC0(0x80, battleObj_addr);
    call_battle_clearFlags_battle_aiAttackTickBeastSp_8014CC0(0x20);
    call_ClearAIDataUnk0x48Flag_battle_aiAttackTickBeastSp_8014CC0(0x80000, battleObj_addr);
    call_ClearAIData_Unk_44_Flag_battle_aiAttackTickBeastSp_8014CC0(0x80008600, battleObj_addr);
    call_object_exitAttackState_battle_aiAttackTickBeastSp_8014CC0(battleObj_addr, exitArg, attackVars);
}

/* battle_aiAttackTickBeastSp_8014CC0: r5 = battle object, r6 = exit argument, r7 = attack vars. */
Next battle_aiAttackTickBeastSp_8014CC0(void) {
    battle_aiAttackTickBeastSp(R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackFireStep_8014D70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_SetAIDataUnk0x48Flag_result;
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_SetAIDataUnk0x48Flag_result call_SetAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    return (call_SetAIDataUnk0x48Flag_result){ R1, R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_8014D70;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8014D70 call_PlaySoundEffect_sub_8014D70(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8014D70){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: setIndexedTableByte has no typed C interface yet */
static inline void call_setIndexedTableByte(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(setIndexedTableByte);
}

typedef struct { u32 r0, r3; } call_battle_ai_getActorInfo_801595E_result;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result call_battle_ai_getActorInfo_801595E(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result){ R0, R3 };
}

u32 camera_set_shake(u32 shake_index, u32 shake_frames);
/* generated wrapper: cameraSetShake calls its typed function camera_set_shake directly (C values, no guest registers) */
static inline void call_cameraSetShake(u32 shake_index, u32 shake_frames) {
    camera_set_shake(shake_index, shake_frames);
}

/* battle_aiAttackFireStep_8014D70 -- AI attack-step handler for one battle actor.
 *
 * r7 points at the actor's AI attack variables, r5 at its battle object,
 * r2 is an untouched argument the first sound call needs.
 *
 * While AttackElement is clear, StepTimer counts down once per call; when
 * that decrement underflows, the attack fires: an AI-data flag is set, a
 * charge-up sound plays, an effect object is spawned from the battle
 * object's state, the attacker is lifted by 0xC00000, the alliance's table
 * slot is marked used, the attack cry plays and the camera shakes.  The
 * timer then reloads to 54 and AttackElement is set to 4, and the shared
 * tail decrements the reloaded timer once more.  Whenever a tail decrement
 * underflows, HitElement is set to 8 (the hit lands next).
 *
 * Both decrements compare the zero-extended 32-bit subtraction result (the
 * 16-bit field is loaded into a full register), so a timer value of
 * 0x8000..0xFFFF still counts as non-negative.
 *
 * On exit r5/r10 hold whatever the callees left behind (they are the
 * function's outputs); r4/r6 are preserved exactly as the original's
 * push {r4,r6} / pop {r4,r6} does.
 */

/* Shared tail: one more decrement of the step timer; underflow (negative
 * 32-bit result) arms the hit by writing 8 to HitElement. */
static void countdown_step_timer(u32 ai_vars_addr) {
    AIAttackVars *ai_vars = G(AIAttackVars, ai_vars_addr);
    u32 dec = (u32)ai_vars->StepTimer - 1;
    ai_vars->StepTimer = dec;
    if ((s32)dec < 0)
        ST16(ai_vars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
}

/* The attack itself: flag, charge-up sound, effect object spawn, lift,
 * table marking, attack cry and camera shake.  Returns without touching
 * the AI variables when the effect object could not be spawned; the caller
 * reloads the timer and marks the element either way, as the original's
 * shared loc_8014DDE does. */
static void fire_attack_step(u32 battle_obj_addr, u32 sound_r2) {
    BattleObject *battle_obj = G(BattleObject, battle_obj_addr);
    call_SetAIDataUnk0x48Flag(0x80000, battle_obj_addr);
    call_PlaySoundEffect_sub_8014D70(0xF7, sound_r2);

    /* Spawn parameters: three consecutive words at +0x34 of the battle
     * object, plus a type word carrying the owner's alliance in bits 8-15. */
    u32 type = 0x2E | ((u32)battle_obj->Alliance << 8);
    call_spawn_t1_0x0_EffectObject_result effect =
        call_spawn_t1_0x0_EffectObject(LD32(battle_obj_addr + 0x34),
                                       LD32(battle_obj_addr + 0x38),
                                       LD32(battle_obj_addr + 0x3C),
                                       type);

    u32 obj = effect.r0;
    if (obj == 0)
        return;                          /* spawn pool exhausted */

    /* Initialise the spawned effect object: 54-frame timer, flag bit 2. */
    G(BattleObject, obj)->Timer = 0x36;
    G(ObjectHeader, obj)->Flags = G(ObjectHeader, obj)->Flags | OBJECT_FLAG_PAUSE_UPDATE;

    /* Lift the attacker by 0xC00000 (one tile up in fixed point). */
    ST32(battle_obj_addr + oBattleObject_Y,
         LD32(battle_obj_addr + oBattleObject_Y) + 0xC00000);

    /* Mark this alliance's slot in the indexed table as used. */
    call_setIndexedTableByte(battle_obj->Alliance, 2, 1);

    /* Attack cry: actor identity 0xB uses sound 0x1CC, everyone else 0x1CD. */
    call_battle_ai_getActorInfo_801595E_result actor =
        call_battle_ai_getActorInfo_801595E(
            battle_obj->Alliance);
    call_PlaySoundEffect_sub_8014D70(actor.r0 == 0xB ? 0x1CC : 0x1CD, 1);

    /* Impact feedback: strength 2 for 60 frames. */
    call_cameraSetShake(2, 0x3C);
}

static void ai_attack_step(u32 battle_obj, u32 ai_vars, u32 sound_r2) {
    /* register form: the original pushes r4/r6 and pops them on the way out,
     * because PlaySoundEffect and the effect-object spawner clobber both;
     * no wrapper returns them, so they must be saved and restored here. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;

    if (LD8(ai_vars + oAIAttackVars_AttackElement) != 0) {
        /* Attack already fired: only the tail decrement runs. */
        countdown_step_timer(ai_vars);
    } else {
        u32 dec = LD16(ai_vars + oAIAttackVars_StepTimer) - 1;
        ST16(ai_vars + oAIAttackVars_StepTimer, dec);
        if ((s32)dec < 0) {
            /* Timer ran out: perform the attack, then reload the timer to
             * 54 and mark the attack element as fired (4). */
            fire_attack_step(battle_obj, sound_r2);
            ST16(ai_vars + oAIAttackVars_StepTimer, 0x36);
            ST8(ai_vars + oAIAttackVars_AttackElement, 4);
            countdown_step_timer(ai_vars);
        }
        /* else: still counting down, nothing else happens this call. */
    }

    R4 = saved_r4; /* register form: original pop {r4,r6}, see note above */
    R6 = saved_r6;
}

/* battle_aiAttackFireStep_8014D70(r2 = sound-call argument, r5 = battle object, r7 = AI attack
 * vars, r10 = passed through to cameraSetShake) -> r5, r10 (left in place
 * by the callees; the adapter writes nothing). */
Next battle_aiAttackFireStep_8014D70(void) {
    ai_attack_step(R5, R7, R2);
    RETURN_TO_CALLER();
}

/* ── battle_ai_attackVars_step3_8014E08 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result_battle_ai_attackVars_step3_8014E08;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battle_ai_attackVars_step3_8014E08 call_sprite_forceWhitePalette_battle_ai_attackVars_step3_8014E08(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battle_ai_attackVars_step3_8014E08){ R1, R2, R3 };
}

typedef struct { u32 r0, r6; bool v; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_ai_attackVars_step3_8014E08;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_ai_attackVars_step3_8014E08 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_ai_attackVars_step3_8014E08(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_ai_attackVars_step3_8014E08){ R0, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchDetachRelatedObject_8011384_result;
void detach_related_object_dispatch(u32 type_index);
/* register form: generated wrapper: battle_dispatchDetachRelatedObject_8011384 runs its typed function detach_related_object_dispatch directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_dispatchDetachRelatedObject_8011384_result call_battle_dispatchDetachRelatedObject_8011384(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    detach_related_object_dispatch(R0);
    return (call_battle_dispatchDetachRelatedObject_8011384_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3; } call_battle_ai_getActorInfo_801595E_result_battle_ai_attackVars_step3_8014E08;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_battle_ai_attackVars_step3_8014E08 call_battle_ai_getActorInfo_801595E_battle_ai_attackVars_step3_8014E08(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_battle_ai_attackVars_step3_8014E08){ R0, R3 };
}

typedef struct { u32 r1, r2; } call_chip_class_lookup_800FC9E_result;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result call_chip_class_lookup_800FC9E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result){ R1, R2 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result call_sprite_load(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result){ R4, R5 };
}

typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData_battle_ai_attackVars_step3_8014E08(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_sprite_hasShadow_result;
/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline call_sprite_hasShadow_result call_sprite_hasShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
    return (call_sprite_hasShadow_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_ai_attackVars_step3_8014E08(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_ai_attackVars_step3_8014E08;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_ai_attackVars_step3_8014E08 call_object_getFlip_battle_ai_attackVars_step3_8014E08(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_ai_attackVars_step3_8014E08){ R0 };
}

typedef struct { u32 r3; } call_sprite_setFlip_result_battle_ai_attackVars_step3_8014E08;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_ai_attackVars_step3_8014E08 call_sprite_setFlip_battle_ai_attackVars_step3_8014E08(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_ai_attackVars_step3_8014E08){ R3 };
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 r1, r6, r7; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_ai_attackVars_step3_8014E08;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_ai_attackVars_step3_8014E08 call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_ai_attackVars_step3_8014E08(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_ai_attackVars_step3_8014E08){ R1, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_spawnExtraVarsObject_result;
/* register form: generated wrapper: battle_spawnExtraVarsObject has no typed C interface yet */
static inline call_battle_spawnExtraVarsObject_result call_battle_spawnExtraVarsObject(u32 r1, u32 r2, u32 r3, u32 r4, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R7 = r7;
    GUEST_CALL(battle_spawnExtraVarsObject);
    return (call_battle_spawnExtraVarsObject_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_ai_attackVars_step3_8014E08;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_ai_attackVars_step3_8014E08 call_PlaySoundEffect_battle_ai_attackVars_step3_8014E08(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_ai_attackVars_step3_8014E08){ R2, R3, R4, R5, R6, R7, R10 };
}

void set_object_text_id(u32 battleObject, u32 textId);
/* generated wrapper: battle_setObjectTextId_8015B22 calls its typed function set_object_text_id directly (C values, no guest registers) */
static inline void call_battle_setObjectTextId_8015B22(u32 textId, u32 battleObject) {
    set_object_text_id(battleObject, textId);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8011268_result;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_sub_8011268_result call_sub_8011268(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_sub_8011268_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r4, r6; } call_battleObject_computeAIStepForwardDeltaX_8018856_result;
/* register form: generated wrapper: battleObject_computeAIStepForwardDeltaX_8018856 has no typed C interface yet */
static inline call_battleObject_computeAIStepForwardDeltaX_8018856_result call_battleObject_computeAIStepForwardDeltaX_8018856(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_computeAIStepForwardDeltaX_8018856);
    return (call_battleObject_computeAIStepForwardDeltaX_8018856_result){ R0, R1, R4, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r6, r7; } call_battleObject_setCustomGaugeBarAnimate_801DC06_result;
/* register form: generated wrapper: battleObject_setCustomGaugeBarAnimate_801DC06 has no typed C interface yet */
static inline call_battleObject_setCustomGaugeBarAnimate_801DC06_result call_battleObject_setCustomGaugeBarAnimate_801DC06(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_setCustomGaugeBarAnimate_801DC06);
    return (call_battleObject_setCustomGaugeBarAnimate_801DC06_result){ R1, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result;
void forward_battle_emotion(u32 alliance);
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 runs its typed function forward_battle_emotion directly (the adapter's statements, no GUEST_CALL) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    R0 = r0;
    forward_battle_emotion(R0);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){ R0, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_beginTurnOpenProcess_80144C0_result;
/* register form: generated wrapper: battle_beginTurnOpenProcess_80144C0 has no typed C interface yet */
static inline call_battle_beginTurnOpenProcess_80144C0_result call_battle_beginTurnOpenProcess_80144C0(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_beginTurnOpenProcess_80144C0);
    return (call_battle_beginTurnOpenProcess_80144C0_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void battleObject_markUsedAction(u32 battleObject);
/* register form: generated wrapper: battleObject_markUsedAction_80143A6 runs its typed function battleObject_markUsedAction directly (the adapter's statements, no GUEST_CALL) */
static inline void call_battleObject_markUsedAction_80143A6(u32 r5) {
    R5 = r5;
    battleObject_markUsedAction(R5);
}

typedef struct { u32 r4, r5, r6; bool c, v; } call_battle_setPlayerNaviStatsField0E_8015BEC_result;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result call_battle_setPlayerNaviStatsField0E_8015BEC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result){ R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void clear_invulnerable_time(u32 object);
/* generated wrapper: object_clearInvulnerableTime calls its typed function clear_invulnerable_time directly (C values, no guest registers) */
static inline void call_object_clearInvulnerableTime(u32 object) {
    clear_invulnerable_time(object);
}

typedef struct { u32 r1, r3; bool c, v; } call_sprite_clearFinalPalette_result;
/* register form: generated wrapper: sprite_clearFinalPalette has no typed C interface yet */
static inline call_sprite_clearFinalPalette_result call_sprite_clearFinalPalette(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearFinalPalette);
    return (call_sprite_clearFinalPalette_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define NAVI_STAT_29           0x29
#define NAVI_STAT_PENDING_FORM 0x2C    /* form/cross being changed into */
#define FORM_CHANGE_FRAMES     10
#define FORM_CHANGE_SOUND      0x100
#define FORM_CHANGE_EFFECT     0x30E00
#define EMOTION_RESULT_2       2

/* Step 3 of the navi's form-change attack.
 * First frame: swap in the new form's sprite (flashed white), spawn the effect and
 * play the sound. Then count down the step timer, and when it expires, finish the
 * change and advance the attack.
 * Returns the battle object pointer as the original leaves it in r5. */
static u32 form_change_step3(u32 obj, u32 attack_vars) {
    call_sprite_forceWhitePalette_battle_ai_attackVars_step3_8014E08(obj);

    /* AttackElement doubles as this step's "already initialised" marker */
    if (G(AIAttackVars, attack_vars)->AttackElement == 0) {
        /* detach what belongs to the pending form value */
        u32 old_form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_ai_attackVars_step3_8014E08(NAVI_STAT_PENDING_FORM, obj).r0;
        call_battle_dispatchDetachRelatedObject_8011384_result detached =
            call_battle_dispatchDetachRelatedObject_8011384(old_form, obj);
        obj = detached.r5;
        attack_vars = detached.r7;

        /* load the new form's sprite */
        u32 new_form = call_battle_ai_getActorInfo_801595E_battle_ai_attackVars_step3_8014E08(G(BattleObject, obj)->Alliance).r0;
        u32 stat_29 = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_ai_attackVars_step3_8014E08(NAVI_STAT_29, obj).r0;
        call_chip_class_lookup_800FC9E_result sprite_id = call_chip_class_lookup_800FC9E(stat_29, new_form);
        obj = call_sprite_load(0x80, sprite_id.r1, sprite_id.r2, obj).r5;
        obj = call_sprite_loadAnimationData_battle_ai_attackVars_step3_8014E08(obj).r5;
        call_sprite_hasShadow(obj);
        call_object_setAnimation(0, obj);
        call_sprite_setAnimation_battle_ai_attackVars_step3_8014E08(G(BattleObject, obj)->CurAnim, obj);
        obj = call_sprite_loadAnimationData_battle_ai_attackVars_step3_8014E08(obj).r5;
        u32 flip = call_object_getFlip_battle_ai_attackVars_step3_8014E08(obj).r0;
        call_sprite_setFlip_battle_ai_attackVars_step3_8014E08(flip, obj);
        call_object_setCoordinatesFromPanels(obj);
        G(AIAttackVars, attack_vars)->StepTimer = FORM_CHANGE_FRAMES;
        call_sprite_forceWhitePalette_battle_ai_attackVars_step3_8014E08(obj);

        /* record the new form, then spawn the effect and play its sound */
        call_battle_ai_getActorInfo_801595E_result_battle_ai_attackVars_step3_8014E08 actor =
            call_battle_ai_getActorInfo_801595E_battle_ai_attackVars_step3_8014E08(G(BattleObject, obj)->Alliance);
        call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_ai_attackVars_step3_8014E08 stored =
            call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_ai_attackVars_step3_8014E08(NAVI_STAT_PENDING_FORM, actor.r0, obj);
        call_battle_spawnExtraVarsObject_result effect =
            call_battle_spawnExtraVarsObject(stored.r1, actor.r0, actor.r3, FORM_CHANGE_EFFECT, stored.r7);
        obj = effect.r5;
        call_PlaySoundEffect_result_battle_ai_attackVars_step3_8014E08 sound = call_PlaySoundEffect_battle_ai_attackVars_step3_8014E08(FORM_CHANGE_SOUND, effect.r2);
        obj = sound.r5;
        attack_vars = sound.r7;

        s32 form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_ai_attackVars_step3_8014E08(NAVI_STAT_PENDING_FORM, obj).r0;
        if (form >= 1 && form <= 0x18)
            call_battle_setObjectTextId_8015B22(form, obj);

        u32 form_again = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_ai_attackVars_step3_8014E08(NAVI_STAT_PENDING_FORM, obj).r0;
        call_sub_8011268_result applied = call_sub_8011268(form_again, sound.r3, obj);
        obj = applied.r5;
        attack_vars = applied.r7;

        u32 related = G(BattleObject, obj)->RelatedObject2Ptr;
        if (related != 0)
            G(BattleObject, related)->Param3 = 0;

        call_battleObject_computeAIStepForwardDeltaX_8018856_result delta =
            call_battleObject_computeAIStepForwardDeltaX_8018856(3, obj);
        call_battleObject_setCustomGaugeBarAnimate_801DC06(delta.r0, 0u - delta.r1, obj);
        G(AIAttackVars, attack_vars)->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    }

    u32 timer = (u32)G(AIAttackVars, attack_vars)->StepTimer - 1;
    G(AIAttackVars, attack_vars)->StepTimer = timer;
    if ((s32)timer > 0)
        return obj;

    /* timer expired: finish the change */
    call_callPossiblyGetBattleEmotion_8015B54_result emotion =
        call_callPossiblyGetBattleEmotion_8015B54(G(BattleObject, obj)->Alliance);
    bool reset_field_0E = emotion.r0 == EMOTION_RESULT_2;   /* checked before the turn opens */

    call_battle_beginTurnOpenProcess_80144C0_result turn =
        call_battle_beginTurnOpenProcess_80144C0(emotion.r4, emotion.r5, emotion.r6, attack_vars);
    obj = turn.r5;
    attack_vars = turn.r7;
    call_battleObject_markUsedAction_80143A6(obj);

    if (reset_field_0E)
        obj = call_battle_setPlayerNaviStatsField0E_8015BEC(G(BattleObject, obj)->Alliance, 0xFF).r5;

    call_object_clearInvulnerableTime(obj);

    u32 related = G(BattleObject, obj)->RelatedObject2Ptr;
    if (related != 0)
        call_sprite_clearFinalPalette(related);

    ST16(attack_vars + oAIAttackVars_HitElement, AI_ATTACK_STEP_INTRO);
    return obj;
}

/* battle_ai_attackVars_step3_8014E08(r5 = battle object, r7 = AI attack vars) -> r5; r4 preserved */
Next battle_ai_attackVars_step3_8014E08(void) {
    u32 entry_r4 = R4;
    R5 = form_change_step3(R5, R7);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── object_aiAttackVarsExitState_8014F04 ── */
/* AI flag bits and battle flag bit cleared when an attack ends. */
#define AI_UNK48_FLAG_ATTACK_END_A  0x80
#define AI_UNK48_FLAG_ATTACK_END_B  0x80000
#define AI_UNK44_FLAG_ATTACK_END    0x80008600
#define BATTLE_FLAG_ATTACK_END      0x20

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 new_flags; } call_ClearAIDataUnk0x48Flag_result;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result call_ClearAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result){ R3 };
}

u32 battle_clear_flags(u32 flags_to_clear, u32 toolkit);
/* generated wrapper: battle_clearFlags calls its typed function battle_clear_flags directly (C values, no guest registers) */
static inline void call_battle_clearFlags(u32 flags_to_clear) {
    battle_clear_flags(flags_to_clear, A_eToolkit);
}

typedef struct { u32 new_flags; } call_ClearAIData_Unk_44_Flag_result;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result call_ClearAIData_Unk_44_Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result){ R3 };
}

typedef struct { u32 out_a, out_b, out_c, out_d, out_e, out_f; bool z, n, c, v; } call_object_exitAttackState_result;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result call_object_exitAttackState(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Exit the AI's attack state for one object.
 *   ai_data         = the AI data block (passed through to the flag-clearing helpers)
 *   object          = the battle object
 *   attack_vars_addr = guest address of the AI attack vars block (passed through)
 *   attack_vars     = the same attack vars block, as a pointer
 *
 * A freshly started attack (element 0) first gets its countdown set up:
 * a step timer of 20 and attack element 4. Each call then ticks the timer
 * down; while it is still non-negative nothing else happens. Once it goes
 * negative (it was 0 and wrapped), the AI's queued flag bits are cleared
 * and the object is handed back to its normal state machine.
 */
static void ai_attack_vars_exit_state(u32 ai_data, u32 object, u32 attack_vars_addr,
                                      AIAttackVars *attack_vars) {
    /* First entry with no element assigned: initialize the attack countdown. */
    if (attack_vars->AttackElement == 0) {
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attack_vars->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    }

    /* Tick the step timer; the 32-bit decrement wraps to a negative value
     * when the 16-bit timer was zero, which is what ends the attack. */
    u32 timer = (u32)attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if ((s32)timer >= 0)
        return;

    /* Timer expired: clear this AI's pending flag bits and exit the attack. */
    call_ClearAIDataUnk0x48Flag(AI_UNK48_FLAG_ATTACK_END_A, ai_data);
    call_battle_clearFlags(BATTLE_FLAG_ATTACK_END);
    call_ClearAIDataUnk0x48Flag(AI_UNK48_FLAG_ATTACK_END_B, ai_data);
    call_ClearAIData_Unk_44_Flag(AI_UNK44_FLAG_ATTACK_END, ai_data);
    call_object_exitAttackState(ai_data, object, attack_vars_addr);
}

Next object_aiAttackVarsExitState_8014F04(void) {
    ai_attack_vars_exit_state(R5, R6, R7, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackStepRiseUp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_SetAIDataUnk0x48Flag_result_ai_attackStepRiseUp;
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_SetAIDataUnk0x48Flag_result_ai_attackStepRiseUp call_SetAIDataUnk0x48Flag_ai_attackStepRiseUp(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
    return (call_SetAIDataUnk0x48Flag_result_ai_attackStepRiseUp){ R1, R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_ai_attackStepRiseUp;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_attackStepRiseUp call_PlaySoundEffect_ai_attackStepRiseUp(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_attackStepRiseUp){ R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_ai_attackStepRiseUp;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_ai_attackStepRiseUp call_spawn_t1_0x0_EffectObject_ai_attackStepRiseUp(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_ai_attackStepRiseUp){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: setIndexedTableByte has no typed C interface yet */
static inline void call_setIndexedTableByte_ai_attackStepRiseUp(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(setIndexedTableByte);
}

typedef struct { u32 r0, r3; } call_battle_ai_getActorInfo_801595E_result_ai_attackStepRiseUp;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_ai_attackStepRiseUp call_battle_ai_getActorInfo_801595E_ai_attackStepRiseUp(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_ai_attackStepRiseUp){ R0, R3 };
}

u32 camera_set_shake(u32 shake_index, u32 shake_frames);
/* generated wrapper: cameraSetShake calls its typed function camera_set_shake directly (C values, no guest registers) */
static inline void call_cameraSetShake_ai_attackStepRiseUp(u32 shake_index, u32 shake_frames) {
    camera_set_shake(shake_index, shake_frames);
}

enum {
    ATTACK_PHASE_RISE = 0,      /* waiting for the delay before the effect appears */
    ATTACK_PHASE_HOLD = 4,      /* effect is out, counting down to the hit */
    RISE_HOLD_FRAMES = 0x36,
    RISE_HEIGHT = 0xC00000,
    RISE_EFFECT_ID = 0x2E,
};

/* Attack step: after a delay, spawn the rise-up effect, lift the user, play the
 * sounds and shake the camera. Then count down and set up the hit.
 * (AttackElement is used here as the step's phase.) */
static void attack_step_rise_up(BattleObject *user, AIAttackVars *attack, u32 sound_arg) {
    u32 timer;

    if (attack->AttackElement == ATTACK_PHASE_RISE) {
        timer = attack->StepTimer;
        attack->StepTimer = timer - 1;
        if (timer != 0)
            return;

        call_SetAIDataUnk0x48Flag_ai_attackStepRiseUp(0x80000, (u32)(uintptr_t)user);
        call_PlaySoundEffect_ai_attackStepRiseUp(0xF7, sound_arg);

        /* spawn the effect at the user's position */
        u32 effect_params = RISE_EFFECT_ID | (user->Alliance << 8);
        u32 x = LD32((u32)(uintptr_t)user + oBattleObject_X);
        u32 y = LD32((u32)(uintptr_t)user + oBattleObject_X + 4);
        u32 z = LD32((u32)(uintptr_t)user + oBattleObject_X + 8);
        u32 effect = call_spawn_t1_0x0_EffectObject_ai_attackStepRiseUp(x, y, z, effect_params).r0;

        if (effect != 0) {
            G(BattleObject, effect)->Timer = RISE_HOLD_FRAMES;
            G(ObjectHeader, effect)->Flags = G(ObjectHeader, effect)->Flags | OBJECT_FLAG_PAUSE_UPDATE;

            /* lift the user */
            ST32((u32)(uintptr_t)user + oBattleObject_Y, LD32((u32)(uintptr_t)user + oBattleObject_Y) + RISE_HEIGHT);
            call_setIndexedTableByte_ai_attackStepRiseUp(user->Alliance, 2, 1);

            u32 actor = call_battle_ai_getActorInfo_801595E_ai_attackStepRiseUp(user->Alliance).r0;
            u32 sound = ((s32)actor < 0x12) ? 0x1CC : 0x1CD;
            call_PlaySoundEffect_ai_attackStepRiseUp(sound, 1);
            call_cameraSetShake_ai_attackStepRiseUp(2, 0x3C);
        }

        attack->StepTimer = RISE_HOLD_FRAMES;
        attack->AttackElement = ATTACK_PHASE_HOLD;
    }

    /* count down; once the timer runs out, set up the hit */
    timer = attack->StepTimer;
    attack->StepTimer = timer - 1;
    if (timer == 0)
        ST16((u32)(uintptr_t)attack + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
}

/* ai_attackStepRiseUp(r5 = user object, r7 = attack vars, r2 = passed to the first sound call) */
Next ai_attackStepRiseUp(void) {
    u32 saved_r4 = R4;   /* the callees' arguments overwrite r4; r4 and r6 are preserved */
    u32 saved_r6 = R6;
    attack_step_rise_up(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_stepForwardAttackUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline void call_sprite_forceWhitePalette_ai_stepForwardAttackUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
}

typedef struct { u32 value; u32 aux; bool overflow; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_stepForwardAttackUpdate call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_stepForwardAttackUpdate(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_stepForwardAttackUpdate){ R0, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 context; u32 object; u32 aux; u32 vars; u32 scratch_8; u32 scratch_9; u32 scratch_10; u32 scratch_11; u32 scratch_12; } call_battle_dispatchDetachRelatedObject_8011384_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: battle_dispatchDetachRelatedObject_8011384 has no typed C interface yet */
static inline call_battle_dispatchDetachRelatedObject_8011384_result_ai_stepForwardAttackUpdate call_battle_dispatchDetachRelatedObject_8011384_ai_stepForwardAttackUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_dispatchDetachRelatedObject_8011384);
    return (call_battle_dispatchDetachRelatedObject_8011384_result_ai_stepForwardAttackUpdate){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 actor_type; u32 unk_03; } call_battle_ai_getActorInfo_801595E_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_ai_stepForwardAttackUpdate call_battle_ai_getActorInfo_801595E_ai_stepForwardAttackUpdate(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_ai_stepForwardAttackUpdate){ R0, R3 };
}

typedef struct { u32 class_byte; u32 table_index; } call_chip_class_lookup_800FC9E_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result_ai_stepForwardAttackUpdate call_chip_class_lookup_800FC9E_ai_stepForwardAttackUpdate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result_ai_stepForwardAttackUpdate){ R1, R2 };
}

typedef struct { u32 context; u32 object; } call_sprite_load_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ai_stepForwardAttackUpdate call_sprite_load_ai_stepForwardAttackUpdate(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_ai_stepForwardAttackUpdate){ R4, R5 };
}

/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline void call_sprite_loadAnimationData_ai_stepForwardAttackUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow_ai_stepForwardAttackUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_ai_stepForwardAttackUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_ai_stepForwardAttackUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline u32 call_object_getFlip_ai_stepForwardAttackUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return R0;
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_ai_stepForwardAttackUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_stepForwardAttackUpdate(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 spawn_arg; u32 scratch_6; u32 vars; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_stepForwardAttackUpdate call_SetBattleNaviStatsByte_AllianceFromBattleObject_ai_stepForwardAttackUpdate(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_stepForwardAttackUpdate){ R1, R6, R7 };
}

typedef struct { u32 scratch_1; u32 spawn_out; u32 scratch_3; u32 scratch_4; u32 scratch_5; u32 scratch_6; u32 scratch_7; } call_battle_spawnExtraVarsObject_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: battle_spawnExtraVarsObject has no typed C interface yet */
static inline call_battle_spawnExtraVarsObject_result_ai_stepForwardAttackUpdate call_battle_spawnExtraVarsObject_ai_stepForwardAttackUpdate(u32 r1, u32 r2, u32 r3, u32 r4, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R7 = r7;
    GUEST_CALL(battle_spawnExtraVarsObject);
    return (call_battle_spawnExtraVarsObject_result_ai_stepForwardAttackUpdate){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 scratch_2; u32 dispatch_arg; u32 scratch_4; u32 scratch_5; u32 scratch_6; u32 vars; u32 scratch_10; } call_PlaySoundEffect_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_stepForwardAttackUpdate call_PlaySoundEffect_ai_stepForwardAttackUpdate(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_stepForwardAttackUpdate){ R2, R3, R4, R5, R6, R7, R10 };
}

void set_object_text_id(u32 battleObject_addr, u32 textId);
/* generated wrapper: battle_setObjectTextId_8015B22 calls its typed function set_object_text_id directly (C values, no guest registers) */
static inline u32 call_battle_setObjectTextId_8015B22_ai_stepForwardAttackUpdate(u32 textId, u32 battleObject_addr) {
    set_object_text_id(battleObject_addr, textId);
    return battleObject_addr;
}

typedef struct { u32 scratch_4; u32 object; u32 scratch_6; u32 vars; u32 scratch_8; u32 scratch_9; u32 scratch_10; u32 scratch_11; u32 scratch_12; } call_dispatchMode_8011268_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_dispatchMode_8011268_result_ai_stepForwardAttackUpdate call_dispatchMode_8011268_ai_stepForwardAttackUpdate(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_dispatchMode_8011268_result_ai_stepForwardAttackUpdate){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 delta_x; u32 delta_y; u32 scratch_4; u32 scratch_6; } call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: battleObject_computeAIStepForwardDeltaX_8018856 has no typed C interface yet */
static inline call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_stepForwardAttackUpdate call_battleObject_computeAIStepForwardDeltaX_8018856_ai_stepForwardAttackUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_computeAIStepForwardDeltaX_8018856);
    return (call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_stepForwardAttackUpdate){ R0, R1, R4, R6 };
}

typedef struct { u32 scratch_1; u32 scratch_2; u32 scratch_3; u32 context; u32 aux; u32 vars; } call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: battleObject_setCustomGaugeBarAnimate_801DC06 has no typed C interface yet */
static inline call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_stepForwardAttackUpdate call_battleObject_setCustomGaugeBarAnimate_801DC06_ai_stepForwardAttackUpdate(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_setCustomGaugeBarAnimate_801DC06);
    return (call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_stepForwardAttackUpdate){ R1, R2, R3, R4, R6, R7 };
}

typedef struct { u32 scratch_3; u32 context; u32 object; u32 aux; u32 vars; u32 scratch_8; u32 scratch_9; u32 scratch_10; u32 scratch_11; u32 scratch_12; } call_battle_beginTurnOpenProcess_80144C0_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: battle_beginTurnOpenProcess_80144C0 has no typed C interface yet */
static inline call_battle_beginTurnOpenProcess_80144C0_result_ai_stepForwardAttackUpdate call_battle_beginTurnOpenProcess_80144C0_ai_stepForwardAttackUpdate(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_beginTurnOpenProcess_80144C0);
    return (call_battle_beginTurnOpenProcess_80144C0_result_ai_stepForwardAttackUpdate){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 scratch_2; u32 object; } call_battleObject_markUsedAction_80143A6_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: battleObject_markUsedAction_80143A6 has no typed C interface yet */
static inline call_battleObject_markUsedAction_80143A6_result_ai_stepForwardAttackUpdate call_battleObject_markUsedAction_80143A6_ai_stepForwardAttackUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_markUsedAction_80143A6);
    return (call_battleObject_markUsedAction_80143A6_result_ai_stepForwardAttackUpdate){ R2, R5 };
}

typedef struct { u32 context; u32 object; u32 aux; bool carry; bool overflow; } call_battle_setPlayerNaviStatsField0E_8015BEC_result_ai_stepForwardAttackUpdate;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result_ai_stepForwardAttackUpdate call_battle_setPlayerNaviStatsField0E_8015BEC_ai_stepForwardAttackUpdate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result_ai_stepForwardAttackUpdate){ R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void clear_invulnerable_time(u32 object);
/* generated wrapper: object_clearInvulnerableTime calls its typed function clear_invulnerable_time directly (C values, no guest registers) */
static inline void call_object_clearInvulnerableTime_ai_stepForwardAttackUpdate(u32 object) {
    clear_invulnerable_time(object);
}

enum {
    STAT_STEP_SPRITE      = 0x29,  /* navi stats byte used to pick the sprite */
    STAT_STEP_ATTACK      = 0x2C,  /* navi stats byte holding the attack/form being used */
    STEP_SPRITE_LOAD_MODE = 0x80,
    STEP_FRAMES           = 10,
    STEP_VARS_PARAMS      = 0x30E00,
    STEP_SOUND            = 0x100,
    STEP_SETUP_DONE       = 4,
};

/* Update for an attack where the navi steps forward.
 * The first frame sets up the stepping sprite and effects; every frame then counts
 * down the step timer and finishes the action when it runs out.
 *
 * The object and vars arguments are guest addresses (the wrappers take addresses).
 * context and aux are the callees' leftover values, handed on to the turn-open call.
 * Returns context unchanged; the object the attack leaves behind is written to object_out. */
static u32 step_forward_attack_update(u32 entry_context, u32 obj, u32 incoming_aux, u32 vars, u32 *object_out) {
    u32 context = entry_context;
    u32 aux = incoming_aux;

    call_sprite_forceWhitePalette_ai_stepForwardAttackUpdate(obj);

    /* AttackElement doubles as the "setup done" marker */
    if (G(AIAttackVars, vars)->AttackElement == 0) {
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_stepForwardAttackUpdate stat =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_stepForwardAttackUpdate(STAT_STEP_ATTACK, obj);

        call_battle_dispatchDetachRelatedObject_8011384_result_ai_stepForwardAttackUpdate detached =
            call_battle_dispatchDetachRelatedObject_8011384_ai_stepForwardAttackUpdate(stat.value, obj);
        context = detached.context;
        obj = detached.object;
        aux = detached.aux;
        vars = detached.vars;

        /* load the sprite for this actor and restart its current animation */
        u32 actor = call_battle_ai_getActorInfo_801595E_ai_stepForwardAttackUpdate(G(BattleObject, obj)->Alliance).actor_type;
        stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_stepForwardAttackUpdate(STAT_STEP_SPRITE, obj);
        aux = stat.aux;

        call_chip_class_lookup_800FC9E_result_ai_stepForwardAttackUpdate sprite =
            call_chip_class_lookup_800FC9E_ai_stepForwardAttackUpdate(stat.value, actor);
        call_sprite_load_result_ai_stepForwardAttackUpdate loaded =
            call_sprite_load_ai_stepForwardAttackUpdate(STEP_SPRITE_LOAD_MODE, sprite.class_byte, sprite.table_index, obj);
        context = loaded.context;
        obj = loaded.object;

        call_sprite_loadAnimationData_ai_stepForwardAttackUpdate(obj);
        call_sprite_hasShadow_ai_stepForwardAttackUpdate(obj);
        call_object_setAnimation_ai_stepForwardAttackUpdate(0, obj);
        call_sprite_setAnimation_ai_stepForwardAttackUpdate(G(BattleObject, obj)->CurAnim, obj);
        call_sprite_loadAnimationData_ai_stepForwardAttackUpdate(obj);
        call_sprite_setFlip_ai_stepForwardAttackUpdate(call_object_getFlip_ai_stepForwardAttackUpdate(obj), obj);
        call_object_setCoordinatesFromPanels_ai_stepForwardAttackUpdate(obj);

        G(AIAttackVars, vars)->StepTimer = STEP_FRAMES;
        call_sprite_forceWhitePalette_ai_stepForwardAttackUpdate(obj);

        /* record the actor info in the navi stats, spawn the effect and play its sound */
        call_battle_ai_getActorInfo_801595E_result_ai_stepForwardAttackUpdate info =
            call_battle_ai_getActorInfo_801595E_ai_stepForwardAttackUpdate(G(BattleObject, obj)->Alliance);
        call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_stepForwardAttackUpdate stored =
            call_SetBattleNaviStatsByte_AllianceFromBattleObject_ai_stepForwardAttackUpdate(STAT_STEP_ATTACK, info.actor_type, obj);
        vars = stored.vars;

        call_battle_spawnExtraVarsObject_result_ai_stepForwardAttackUpdate spawned =
            call_battle_spawnExtraVarsObject_ai_stepForwardAttackUpdate(stored.spawn_arg, info.actor_type, info.unk_03, STEP_VARS_PARAMS, vars);

        call_PlaySoundEffect_result_ai_stepForwardAttackUpdate sound =
            call_PlaySoundEffect_ai_stepForwardAttackUpdate(STEP_SOUND, spawned.spawn_out);
        vars = sound.vars;

        stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_stepForwardAttackUpdate(STAT_STEP_ATTACK, obj);
        if (stat.value >= 1 && stat.value <= 0x18)
            obj = call_battle_setObjectTextId_8015B22_ai_stepForwardAttackUpdate(stat.value, obj);

        stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_stepForwardAttackUpdate(STAT_STEP_ATTACK, obj);
        call_dispatchMode_8011268_result_ai_stepForwardAttackUpdate mode =
            call_dispatchMode_8011268_ai_stepForwardAttackUpdate(stat.value, sound.dispatch_arg, obj);
        obj = mode.object;
        vars = mode.vars;

        /* reset the second related object's animation, if there is one */
        u32 related_object = G(BattleObject, obj)->RelatedObject2Ptr;
        if (related_object != 0) {
            G(BattleObject, related_object)->CurAnim = 0;
            G(BattleObject, related_object)->Param3 = 0;
            G(ObjectHeader, related_object)->Flags |= (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);
        }

        call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_stepForwardAttackUpdate delta =
            call_battleObject_computeAIStepForwardDeltaX_8018856_ai_stepForwardAttackUpdate(3, obj);
        call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_stepForwardAttackUpdate gauge =
            call_battleObject_setCustomGaugeBarAnimate_801DC06_ai_stepForwardAttackUpdate(delta.delta_x, 0 - delta.delta_y, obj);
        context = gauge.context;
        aux = gauge.aux;
        vars = gauge.vars;

        G(AIAttackVars, vars)->AttackElement = STEP_SETUP_DONE;
    }

    /* count down the step */
    s32 timer = G(AIAttackVars, vars)->StepTimer - 1;
    G(AIAttackVars, vars)->StepTimer = timer;

    if (timer <= 0) {
        /* step finished: reopen the turn, mark the action as used and end invulnerability */
        call_battle_beginTurnOpenProcess_80144C0_result_ai_stepForwardAttackUpdate turn =
            call_battle_beginTurnOpenProcess_80144C0_ai_stepForwardAttackUpdate(context, obj, aux, vars);
        obj = turn.object;
        vars = turn.vars;

        call_battleObject_markUsedAction_80143A6_result_ai_stepForwardAttackUpdate used =
            call_battleObject_markUsedAction_80143A6_ai_stepForwardAttackUpdate(obj);
        obj = used.object;

        call_battle_setPlayerNaviStatsField0E_8015BEC_result_ai_stepForwardAttackUpdate field =
            call_battle_setPlayerNaviStatsField0E_8015BEC_ai_stepForwardAttackUpdate(G(BattleObject, obj)->Alliance, 0x80);
        obj = field.object;
        call_object_clearInvulnerableTime_ai_stepForwardAttackUpdate(obj);

        /* the original stores HitElement = 0xC and AttackElement = 0 in one 16-bit write */
        G(AIAttackVars, vars)->HitElement = AI_ATTACK_STEP_INTRO;
        G(AIAttackVars, vars)->AttackElement = 0;
    }

    *object_out = obj;
    return entry_context;
}

/* ai_stepForwardAttackUpdate(r4, r5 = battle object, r6, r7 = AI attack vars) */
Next ai_stepForwardAttackUpdate(void) {
    u32 final_object;
    R4 = step_forward_attack_update(R4, R5, R6, R7, &final_object);
    R5 = final_object;
    RETURN_TO_CALLER();
}

/* ── battle_beastTransformEffectStep_80151D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SetAIDataUnk0x48Flag has no typed C interface yet */
static inline void call_SetAIDataUnk0x48Flag_sub_80151D4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIDataUnk0x48Flag);
}

typedef struct { u32 r0, r3; } call_battle_ai_getActorInfo_801595E_result_sub_80151D4;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_sub_80151D4 call_battle_ai_getActorInfo_801595E_sub_80151D4(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_sub_80151D4){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_sub_80151D4;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_80151D4 call_spawn_t1_0x0_EffectObject_sub_80151D4(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_80151D4){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80151D4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80151D4 call_PlaySoundEffect_sub_80151D4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80151D4){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* register form: generated wrapper: setIndexedTableByte has no typed C interface yet */
static inline void call_setIndexedTableByte_sub_80151D4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(setIndexedTableByte);
}

typedef struct { u32 r2; } call_cameraSetShake_result_sub_80151D4;
/* register form: generated wrapper: cameraSetShake has no typed C interface yet */
static inline call_cameraSetShake_result_sub_80151D4 call_cameraSetShake_sub_80151D4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(cameraSetShake);
    return (call_cameraSetShake_result_sub_80151D4){ R2 };
}

typedef struct { u32 r1, r2, r3, r5, r7; } call_battle_spawnLinkedType4Object_result;
/* register form: generated wrapper: battle_spawnLinkedType4Object has no typed C interface yet */
static inline call_battle_spawnLinkedType4Object_result call_battle_spawnLinkedType4Object(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnLinkedType4Object);
    return (call_battle_spawnLinkedType4Object_result){ R1, R2, R3, R5, R7 };
}

#define SOUND_CHARGE_PULSE (0x9B + 0xFF)

typedef struct {
    u32 r0;      /* value left in r0 */
    u32 timer;   /* step timer before its last decrement (for C/V) */
} AttackStepResult;

/* First frame of the attack: spawn the two charge effects, lift the object,
 * play the transformation sound and shake the camera.
 * Returns r2 as left by the last call, which the following sound call takes. */
static u32 start_attack(u32 obj_addr, u32 attackVars_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 navi, effectVariant, effectParam, effect, arg1, arg2, arg3;

    call_SetAIDataUnk0x48Flag_sub_80151D4(0x80000, obj_addr);
    navi = call_battle_ai_getActorInfo_801595E_sub_80151D4(obj->Alliance).r0 - 0x17;
    effectVariant = navi << 17;

    effectParam = (0x3F + navi) | (obj->Alliance << 8);
    call_spawn_t1_0x0_EffectObject_result_sub_80151D4 first = call_spawn_t1_0x0_EffectObject_sub_80151D4(
        LD32(obj_addr + oBattleObject_X),
        LD32(obj_addr + oBattleObject_X + 4),
        LD32(obj_addr + oBattleObject_X + 8) + 0x200000,
        effectParam);
    effect = first.r0;
    arg1 = first.r1;
    arg2 = first.r2;
    arg3 = first.r3;

    if (effect != 0) {
        G(BattleObject, effect)->Timer = BATTLE_OBJECT_TIMER_ATTACK_STEP_START;
        G(ObjectHeader, effect)->Flags = G(ObjectHeader, effect)->Flags | OBJECT_FLAG_PAUSE_UPDATE;
        call_PlaySoundEffect_sub_80151D4(SOUND_CHARGE_PULSE, 4);

        effectParam = 0x3E | effectVariant | (obj->Alliance << 8);
        call_spawn_t1_0x0_EffectObject_result_sub_80151D4 second = call_spawn_t1_0x0_EffectObject_sub_80151D4(
            LD32(obj_addr + oBattleObject_X),
            LD32(obj_addr + oBattleObject_X + 4),
            LD32(obj_addr + oBattleObject_X + 8) + 0x200000,
            effectParam);
        effect = second.r0;
        arg1 = second.r1;
        arg2 = second.r2;
        arg3 = second.r3;

        if (effect != 0) {
            u32 actor, sound;

            G(BattleObject, effect)->Timer = 0x45;
            G(ObjectHeader, effect)->Flags = G(ObjectHeader, effect)->Flags | OBJECT_FLAG_PAUSE_UPDATE;
            ST32(obj_addr + oBattleObject_Y, LD32(obj_addr + oBattleObject_Y) + 0xC00000);

            call_setIndexedTableByte_sub_80151D4(obj->Alliance, 2, 1);
            actor = call_battle_ai_getActorInfo_801595E_sub_80151D4(obj->Alliance).r0;
            sound = (actor == 0x17) ? 0x1CC : 0x1CD;
            arg3 = call_PlaySoundEffect_sub_80151D4(sound, 1).r3;

            arg1 = 0x4B;
            arg2 = call_cameraSetShake_sub_80151D4(2, arg1).r2;
        }
    }

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BEAST_TRANSFORM_START;
    arg2 = call_battle_spawnLinkedType4Object(arg1, arg2, arg3, effectParam, obj_addr).r2;
    attackVars->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;   /* attack is now running */
    return arg2;
}

/* One frame of the attack: wait out the initial delay, start the effects once,
 * then count down, pulsing a sound twice, and finish when the timer runs out. */
static AttackStepResult update_attack(u32 r2, u32 obj, u32 attackVars_addr) {
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    AttackStepResult result;
    u32 timer, frame;

    if (attackVars->AttackElement == 0) {
        /* not started yet: count down the delay */
        timer = attackVars->StepTimer;
        attackVars->StepTimer = timer - 1;
        if (timer != 0) {
            result.r0 = timer - 1;
            result.timer = timer;
            return result;
        }
        r2 = start_attack(obj, attackVars_addr);
    }

    frame = LD32(attackVars_addr + oAIAttackVars_StepTimer);
    if (frame == AI_ATTACK_STEP_TIMER_BEAST_TRANSFORM_FRAME || frame == 0x25)
        call_PlaySoundEffect_sub_80151D4(SOUND_CHARGE_PULSE, r2);

    timer = attackVars->StepTimer;
    attackVars->StepTimer = timer - 1;
    result.r0 = timer - 1;
    result.timer = timer;
    if (timer == 0) {
        ST16(attackVars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
        result.r0 = 8;
    }
    return result;
}

/* battle_beastTransformEffectStep_80151D4(r2, r5 = battle object, r7 = AI attack vars) -> r0, flags */
Next battle_beastTransformEffectStep_80151D4(void) {
    u32 savedR4 = R4;   /* the effect spawns use r4; the caller's value is kept */
    AttackStepResult result = update_attack(R2, R5, R7);
    R4 = savedR4;
    R0 = result.r0;
    SET_FLAGS_CMP(result.timer, 1);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── battle_beastFormChangeReloadStep_80152C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result_sub_80152C8;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_sub_80152C8 call_sprite_forceWhitePalette_sub_80152C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_sub_80152C8){ R1, R2, R3 };
}

typedef struct { u32 r0, r6; bool v; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80152C8;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80152C8 call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_80152C8(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80152C8){ R0, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchDetachRelatedObject_8011384_result_sub_80152C8;
/* register form: generated wrapper: battle_dispatchDetachRelatedObject_8011384 has no typed C interface yet */
static inline call_battle_dispatchDetachRelatedObject_8011384_result_sub_80152C8 call_battle_dispatchDetachRelatedObject_8011384_sub_80152C8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_dispatchDetachRelatedObject_8011384);
    return (call_battle_dispatchDetachRelatedObject_8011384_result_sub_80152C8){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3; } call_battle_ai_getActorInfo_801595E_result_sub_80152C8;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_sub_80152C8 call_battle_ai_getActorInfo_801595E_sub_80152C8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_sub_80152C8){ R0, R3 };
}

typedef struct { u32 r1, r2; } call_chip_class_lookup_800FC9E_result_sub_80152C8;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result_sub_80152C8 call_chip_class_lookup_800FC9E_sub_80152C8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result_sub_80152C8){ R1, R2 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_sub_80152C8;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_sub_80152C8 call_sprite_load_sub_80152C8(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_sub_80152C8){ R4, R5 };
}

typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_sprite_loadAnimationData_result_sub_80152C8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_80152C8 call_sprite_loadAnimationData_sub_80152C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_80152C8){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_sprite_hasShadow_result_sub_80152C8;
/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline call_sprite_hasShadow_result_sub_80152C8 call_sprite_hasShadow_sub_80152C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
    return (call_sprite_hasShadow_result_sub_80152C8){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_sub_80152C8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_80152C8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r0; } call_object_getFlip_result_sub_80152C8;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_sub_80152C8 call_object_getFlip_sub_80152C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_sub_80152C8){ R0 };
}

typedef struct { u32 r3; } call_sprite_setFlip_result_sub_80152C8;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_sub_80152C8 call_sprite_setFlip_sub_80152C8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_sub_80152C8){ R3 };
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80152C8(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

/* register form: generated wrapper: battle_clearObjectStatusFlagsAndTimers_801A264 has no typed C interface yet */
static inline void call_battle_clearObjectStatusFlagsAndTimers_801A264_sub_80152C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearObjectStatusFlagsAndTimers_801A264);
}

typedef struct { u32 r1, r6, r7; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80152C8;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80152C8 call_SetBattleNaviStatsByte_AllianceFromBattleObject_sub_80152C8(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80152C8){ R1, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_spawnExtraVarsObject_result_sub_80152C8;
/* register form: generated wrapper: battle_spawnExtraVarsObject has no typed C interface yet */
static inline call_battle_spawnExtraVarsObject_result_sub_80152C8 call_battle_spawnExtraVarsObject_sub_80152C8(u32 r1, u32 r2, u32 r3, u32 r4, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R7 = r7;
    GUEST_CALL(battle_spawnExtraVarsObject);
    return (call_battle_spawnExtraVarsObject_result_sub_80152C8){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_80152C8;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_80152C8 call_PlaySoundEffect_sub_80152C8(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_80152C8){ R2, R3, R4, R5, R6, R7, R10 };
}

void set_object_text_id(u32 battleObject, u32 textId);
/* generated wrapper: battle_setObjectTextId_8015B22 calls its typed function set_object_text_id directly (C values, no guest registers) */
static inline void call_battle_setObjectTextId_8015B22_sub_80152C8(u32 textId, u32 battleObject) {
    set_object_text_id(battleObject, textId);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatchMode_8011268_result_sub_80152C8;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_dispatchMode_8011268_result_sub_80152C8 call_dispatchMode_8011268_sub_80152C8(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_dispatchMode_8011268_result_sub_80152C8){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r4, r6; } call_battleObject_computeAIStepForwardDeltaX_8018856_result_sub_80152C8;
/* register form: generated wrapper: battleObject_computeAIStepForwardDeltaX_8018856 has no typed C interface yet */
static inline call_battleObject_computeAIStepForwardDeltaX_8018856_result_sub_80152C8 call_battleObject_computeAIStepForwardDeltaX_8018856_sub_80152C8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_computeAIStepForwardDeltaX_8018856);
    return (call_battleObject_computeAIStepForwardDeltaX_8018856_result_sub_80152C8){ R0, R1, R4, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r6, r7; } call_battleObject_setCustomGaugeBarAnimate_801DC06_result_sub_80152C8;
/* register form: generated wrapper: battleObject_setCustomGaugeBarAnimate_801DC06 has no typed C interface yet */
static inline call_battleObject_setCustomGaugeBarAnimate_801DC06_result_sub_80152C8 call_battleObject_setCustomGaugeBarAnimate_801DC06_sub_80152C8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_setCustomGaugeBarAnimate_801DC06);
    return (call_battleObject_setCustomGaugeBarAnimate_801DC06_result_sub_80152C8){ R1, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_beginTurnOpenProcess_80144C0_result_sub_80152C8;
/* register form: generated wrapper: battle_beginTurnOpenProcess_80144C0 has no typed C interface yet */
static inline call_battle_beginTurnOpenProcess_80144C0_result_sub_80152C8 call_battle_beginTurnOpenProcess_80144C0_sub_80152C8(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_beginTurnOpenProcess_80144C0);
    return (call_battle_beginTurnOpenProcess_80144C0_result_sub_80152C8){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void battleObject_markUsedAction(u32 battleObject);
/* register form: generated wrapper: battleObject_markUsedAction_80143A6 runs its typed function battleObject_markUsedAction directly (the adapter's statements, no GUEST_CALL) */
static inline void call_battleObject_markUsedAction_80143A6_sub_80152C8(u32 r5) {
    R5 = r5;
    battleObject_markUsedAction(R5);
}

typedef struct { u32 r1, r2, r4, r5, r6; } call_battle_setPlayerNaviStatsField0E_8015BEC_result_sub_80152C8;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result_sub_80152C8 call_battle_setPlayerNaviStatsField0E_8015BEC_sub_80152C8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result_sub_80152C8){ R1, R2, R4, R5, R6 };
}

typedef struct { u32 r1, r3; bool c, v; } call_sprite_clearFinalPalette_result_sub_80152C8;
/* register form: generated wrapper: sprite_clearFinalPalette has no typed C interface yet */
static inline call_sprite_clearFinalPalette_result_sub_80152C8 call_sprite_clearFinalPalette_sub_80152C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearFinalPalette);
    return (call_sprite_clearFinalPalette_result_sub_80152C8){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define ATTACK_PHASE_RUNNING 4      /* stored in AttackElement once the setup has run */
#define STEP_TIMER_FRAMES    0xA
#define SPAWN_PARAMS         0x30E00
#define SOUND_ID             0x100

/* The callee-saved registers that the callees hand back and later calls read. */
typedef struct {
    u32 r4, r5, r6, r7;
} AttackRegs;

typedef struct {
    u32 r0;             /* remaining step timer, or 0xC when the attack ended */
    u32 r5;
    u32 cmpA, cmpB;     /* operands of a compare that yields the final C and V flags */
} AttackResult;

/* Pick compare operands (a - b) that produce the given carry and overflow flags. */
static void compare_operands_for(bool c, bool v, AttackResult *out) {
    if (!v) {
        out->cmpA = 0;
        out->cmpB = c ? 0 : 1;
    } else if (c) {
        out->cmpA = 0x80000000;
        out->cmpB = 1;
    } else {
        out->cmpA = 0x7FFFFFFF;
        out->cmpB = 0xFFFFFFFF;
    }
}

/* First frame: swap in the new navi form (sprite, stats, extra-vars object, sound, text). */
static void begin_form_change(AttackRegs *regs) {
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80152C8 form;
    call_battle_dispatchDetachRelatedObject_8011384_result_sub_80152C8 detach;

    form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_80152C8(0x2C, regs->r5);
    regs->r6 = form.r6;
    detach = call_battle_dispatchDetachRelatedObject_8011384_sub_80152C8(form.r0, regs->r5);
    regs->r4 = detach.r4;
    regs->r5 = detach.r5;
    regs->r6 = detach.r6;
    regs->r7 = detach.r7;

    /* Load the sprite for this actor and restart its animation. */
    u32 alliance = LD8(regs->r5 + oBattleObject_Alliance);
    u32 actorInfo = call_battle_ai_getActorInfo_801595E_sub_80152C8(alliance).r0;
    form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_80152C8(0x29, regs->r5);
    regs->r6 = form.r6;
    call_chip_class_lookup_800FC9E_result_sub_80152C8 sprite = call_chip_class_lookup_800FC9E_sub_80152C8(form.r0, actorInfo);

    call_sprite_load_result_sub_80152C8 loaded = call_sprite_load_sub_80152C8(0x80, sprite.r1, sprite.r2, regs->r5);
    regs->r4 = loaded.r4;
    regs->r5 = loaded.r5;
    call_sprite_loadAnimationData_result_sub_80152C8 anim = call_sprite_loadAnimationData_sub_80152C8(regs->r5);
    regs->r4 = anim.r4;
    regs->r5 = anim.r5;
    call_sprite_hasShadow_sub_80152C8(regs->r5);
    call_object_setAnimation_sub_80152C8(0, regs->r5);
    call_sprite_setAnimation_sub_80152C8(LD8(regs->r5 + oBattleObject_CurAnim), regs->r5);
    anim = call_sprite_loadAnimationData_sub_80152C8(regs->r5);
    regs->r4 = anim.r4;
    regs->r5 = anim.r5;
    u32 flip = call_object_getFlip_sub_80152C8(regs->r5).r0;
    call_sprite_setFlip_sub_80152C8(flip, regs->r5);
    call_object_setCoordinatesFromPanels_sub_80152C8(regs->r5);

    ST16(regs->r7 + oAIAttackVars_StepTimer, STEP_TIMER_FRAMES);
    call_battle_clearObjectStatusFlagsAndTimers_801A264_sub_80152C8(regs->r5);
    call_sprite_forceWhitePalette_sub_80152C8(regs->r5);

    /* Record the actor info in the navi stats and spawn the extra-vars object. */
    alliance = LD8(regs->r5 + oBattleObject_Alliance);
    call_battle_ai_getActorInfo_801595E_result_sub_80152C8 actor = call_battle_ai_getActorInfo_801595E_sub_80152C8(alliance);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80152C8 stored =
        call_SetBattleNaviStatsByte_AllianceFromBattleObject_sub_80152C8(0x2C, actor.r0, regs->r5);
    regs->r6 = stored.r6;
    regs->r7 = stored.r7;

    call_battle_spawnExtraVarsObject_result_sub_80152C8 spawned =
        call_battle_spawnExtraVarsObject_sub_80152C8(stored.r1, actor.r0, actor.r3, SPAWN_PARAMS, regs->r7);
    regs->r4 = spawned.r4;
    regs->r5 = spawned.r5;
    regs->r6 = spawned.r6;
    regs->r7 = spawned.r7;

    call_PlaySoundEffect_result_sub_80152C8 sound = call_PlaySoundEffect_sub_80152C8(SOUND_ID, spawned.r2);
    regs->r4 = sound.r4;
    regs->r5 = sound.r5;
    regs->r6 = sound.r6;
    regs->r7 = sound.r7;

    form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_80152C8(0x2C, regs->r5);
    regs->r6 = form.r6;
    if (form.r0 >= 1 && form.r0 <= 0x18)
        call_battle_setObjectTextId_8015B22_sub_80152C8(form.r0, regs->r5);

    form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_80152C8(0x2C, regs->r5);
    regs->r6 = form.r6;
    call_dispatchMode_8011268_result_sub_80152C8 mode = call_dispatchMode_8011268_sub_80152C8(form.r0, sound.r3, regs->r5);
    regs->r4 = mode.r4;
    regs->r5 = mode.r5;
    regs->r6 = mode.r6;
    regs->r7 = mode.r7;

    BattleObject *related = G(BattleObject, LD32(regs->r5 + oBattleObject_RelatedObject2Ptr));
    if (related != 0)
        related->Param3 = 0;

    call_battleObject_computeAIStepForwardDeltaX_8018856_result_sub_80152C8 step =
        call_battleObject_computeAIStepForwardDeltaX_8018856_sub_80152C8(3, regs->r5);
    regs->r4 = step.r4;
    regs->r6 = step.r6;
    call_battleObject_setCustomGaugeBarAnimate_801DC06_result_sub_80152C8 gauge =
        call_battleObject_setCustomGaugeBarAnimate_801DC06_sub_80152C8(step.r0, 0 - step.r1, regs->r5);
    regs->r4 = gauge.r4;
    regs->r6 = gauge.r6;
    regs->r7 = gauge.r7;

    ST8(regs->r7 + oAIAttackVars_AttackElement, ATTACK_PHASE_RUNNING);
}

/* Form-change attack: set up on the first frame, count down the step timer,
 * then open the next turn and clear the related object's palette. */
static AttackResult update_form_change(u32 r4, u32 r5, u32 r6, u32 r7) {
    AttackRegs regs = { r4, r5, r6, r7 };
    AttackResult result;

    call_sprite_forceWhitePalette_sub_80152C8(regs.r5);
    if (LD8(regs.r7 + oAIAttackVars_AttackElement) == 0)
        begin_form_change(&regs);

    u32 timer = LD16(regs.r7 + oAIAttackVars_StepTimer);
    ST16(regs.r7 + oAIAttackVars_StepTimer, timer - 1);
    if (timer > 1) {
        result.r0 = timer - 1;
        result.r5 = regs.r5;
        result.cmpA = timer;
        result.cmpB = 1;
        return result;
    }

    call_battle_beginTurnOpenProcess_80144C0_result_sub_80152C8 turn =
        call_battle_beginTurnOpenProcess_80144C0_sub_80152C8(regs.r4, regs.r5, regs.r6, regs.r7);
    regs.r5 = turn.r5;
    regs.r7 = turn.r7;
    call_battleObject_markUsedAction_80143A6_sub_80152C8(regs.r5);
    u32 alliance = LD8(regs.r5 + oBattleObject_Alliance);
    regs.r5 = call_battle_setPlayerNaviStatsField0E_8015BEC_sub_80152C8(alliance, 0x80).r5;

    /* Flags of "cmp related, #0", unless the palette call replaces them. */
    bool carry = true;
    bool overflow = false;
    u32 related = LD32(regs.r5 + oBattleObject_RelatedObject2Ptr);
    if (related != 0) {
        call_sprite_clearFinalPalette_result_sub_80152C8 cleared = call_sprite_clearFinalPalette_sub_80152C8(related);
        carry = cleared.c;
        overflow = cleared.v;
    }

    ST16(regs.r7 + oAIAttackVars_HitElement, AI_ATTACK_STEP_INTRO);
    result.r0 = 0xC;
    result.r5 = regs.r5;
    compare_operands_for(carry, overflow, &result);
    return result;
}

/* battle_beastFormChangeReloadStep_80152C8(r4, r5 = battle object, r6, r7 = AI attack vars) */
Next battle_beastFormChangeReloadStep_80152C8(void) {
    u32 savedR4 = R4;
    AttackResult result = update_form_change(R4, R5, R6, R7);
    R0 = result.r0;
    R4 = savedR4;
    R5 = result.r5;
    SET_FLAGS_CMP(result.cmpA, result.cmpB);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── ai_attackStateTimeout ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 newFlags; } call_ClearAIDataUnk0x48Flag_result_ai_attackStateTimeout;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_ai_attackStateTimeout call_ClearAIDataUnk0x48Flag_ai_attackStateTimeout(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_ai_attackStateTimeout){ R3 };
}

typedef struct { u32 flagsAfter; } call_ClearAIData_Unk_44_Flag_result_ai_attackStateTimeout;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result_ai_attackStateTimeout call_ClearAIData_Unk_44_Flag_ai_attackStateTimeout(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result_ai_attackStateTimeout){ R3 };
}

typedef struct { u32 exitStatus, exitInfo1, exitAux, exitInfo3, exitInfo6, exitInfo7; bool z, n, c, v; } call_object_exitAttackState_result_ai_attackStateTimeout;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_attackStateTimeout call_object_exitAttackState_ai_attackStateTimeout(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_attackStateTimeout){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_clearFlags as a typed function: clears the given bits in the battle state's flag field. */
u32 battle_clear_flags(u32 flags_to_clear, u32 toolkit);

/* AI flag masks cleared when an attack's timer runs out. */
#define ATTACK_END_UNK48_FLAG_A    0x80u
#define ATTACK_END_UNK48_FLAG_B    0x80000u
#define ATTACK_END_BATTLE_FLAG     0x20u
#define ATTACK_END_UNK44_FLAGS     0x80008600u

/* Bit patterns used to build the flags of a compare and of a signed value. */
#define S32_MAX_VALUE              0x7FFFFFFFu
#define ATTACK_SIGN_BIT            0x80000000u

/* What the timeout step leaves behind: the first output value, the second output value
 * (the one the exit path leaves, or the caller's value when the attack goes on),
 * plus operands that reproduce its condition flags (a compare that yields C and V,
 * then a value that yields N and Z). */
typedef struct {
    u32 returnValue;
    u32 auxValue;
    u32 cvLeft;
    u32 cvRight;
    u32 nzValue;
} AttackTimeoutResult;

/* Compare operands that produce each C/V combination, indexed by [carry][overflow]. */
static const u32 sCompareLeft[2][2]  = { { 0, S32_MAX_VALUE }, { 1, ATTACK_SIGN_BIT } };
static const u32 sCompareRight[2][2] = { { 1, 0xFFFFFFFFu }, { 0, 1 } };

/* Wait 20 frames in an attack state, then drop the attack's AI flags and leave the state. */
static AttackTimeoutResult run_attack_timeout(u32 battleObject, u32 exitMode, u32 passthroughValue, AIAttackVars *attackVars) {
    AttackTimeoutResult result;

    /* AttackElement doubles as the "timer started" marker here */
    if (attackVars->AttackElement == 0) {
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attackVars->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    }

    u32 timer = attackVars->StepTimer;
    u32 timeLeft = timer - 1;
    attackVars->StepTimer = timeLeft;

    if ((s32)timeLeft >= 0) {
        /* still waiting: flags are those of the decrement, the second value is unchanged */
        result.returnValue = timeLeft;
        result.auxValue = passthroughValue;
        result.cvLeft = timer;
        result.cvRight = 1;
        result.nzValue = timeLeft;
        return result;
    }

    call_ClearAIDataUnk0x48Flag_ai_attackStateTimeout(ATTACK_END_UNK48_FLAG_A, battleObject);
    call_ClearAIDataUnk0x48Flag_ai_attackStateTimeout(ATTACK_END_UNK48_FLAG_B, battleObject);
    /* the return value of this call is overwritten by the exit call below, so it is not kept */
    battle_clear_flags(ATTACK_END_BATTLE_FLAG, A_eToolkit);
    call_ClearAIData_Unk_44_Flag_ai_attackStateTimeout(ATTACK_END_UNK44_FLAGS, battleObject);

    /* flags and the second value are whatever leaving the attack state produced */
    call_object_exitAttackState_result_ai_attackStateTimeout exitState = call_object_exitAttackState_ai_attackStateTimeout(battleObject, exitMode, (uintptr_t)attackVars);
    result.returnValue = exitState.exitStatus;
    result.auxValue = exitState.exitAux;
    result.cvLeft = sCompareLeft[exitState.c][exitState.v];
    result.cvRight = sCompareRight[exitState.c][exitState.v];
    result.nzValue = exitState.z ? 0 : (exitState.n ? ATTACK_SIGN_BIT : 1);
    return result;
}

/* ai_attackStateTimeout(battle object, exit mode, attack vars) -> return value, second value, flags */
Next ai_attackStateTimeout(void) {
    AttackTimeoutResult result = run_attack_timeout(R5, R6, R2, G(AIAttackVars, R7));
    R0 = result.returnValue;
    R2 = result.auxValue;
    SET_FLAGS_CMP(result.cvLeft, result.cvRight);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackWhiteFlashUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battle_ai_getActorInfo_801595E_result_battle_aiAttackWhiteFlashUpdate;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_battle_aiAttackWhiteFlashUpdate call_battle_ai_getActorInfo_801595E_battle_aiAttackWhiteFlashUpdate(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_battle_aiAttackWhiteFlashUpdate){ R0 };
}

typedef struct { u32 r5, r7; } call_battle_spawnLinkedType1b_result_battle_aiAttackWhiteFlashUpdate;
/* register form: generated wrapper: battle_spawnLinkedType1b has no typed C interface yet */
static inline call_battle_spawnLinkedType1b_result_battle_aiAttackWhiteFlashUpdate call_battle_spawnLinkedType1b_battle_aiAttackWhiteFlashUpdate(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_spawnLinkedType1b);
    return (call_battle_spawnLinkedType1b_result_battle_aiAttackWhiteFlashUpdate){ R5, R7 };
}

typedef struct { u32 r0, r1, r2, r3; } call_sprite_forceWhitePalette_result_battle_aiAttackWhiteFlashUpdate;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battle_aiAttackWhiteFlashUpdate call_sprite_forceWhitePalette_battle_aiAttackWhiteFlashUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battle_aiAttackWhiteFlashUpdate){ R0, R1, R2, R3 };
}

typedef struct { u32 r1, r3; } call_sprite_clearFinalPalette_result_battle_aiAttackWhiteFlashUpdate;
/* register form: generated wrapper: sprite_clearFinalPalette has no typed C interface yet */
static inline call_sprite_clearFinalPalette_result_battle_aiAttackWhiteFlashUpdate call_sprite_clearFinalPalette_battle_aiAttackWhiteFlashUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearFinalPalette);
    return (call_sprite_clearFinalPalette_result_battle_aiAttackWhiteFlashUpdate){ R1, R3 };
}

enum {
    FLASH_WARMUP_DONE = 4,      /* AttackElement value once the linked effect is spawned */
    FLASH_WHITE_FRAMES = 6,     /* frames the sprites are held white in each cycle */
    FLASH_CYCLE_FRAMES = 6,     /* StepTimer reload between flash cycles */
    FLASH_FIRST_CYCLE = 0x30
};

/* Count StepTimer down by one; true once it has run below zero. */
static bool tick_step_timer(u32 attackVars_addr) {
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    return timer < 0;
}

/* After the initial delay, spawn the linked effect and start the flashing. */
static void spawn_flash_effect(u32 obj_addr, u32 attackVars_addr, u32 spawnArg2) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 actorInfo = call_battle_ai_getActorInfo_801595E_battle_aiAttackWhiteFlashUpdate(obj->Alliance).r0;

    call_battle_spawnLinkedType1b_battle_aiAttackWhiteFlashUpdate(obj->PanelX,
                                  obj->PanelY,
                                  spawnArg2, 0x14, actorInfo - 0xC, obj_addr);

    attackVars->StepTimer = FLASH_FIRST_CYCLE;
    ST32(attackVars_addr + oAIAttackVars_ScratchVar, 0);
    attackVars->AttackElement = FLASH_WARMUP_DONE;
}

/* White-flash attack update: flashes the object (and its second related object) white
 * for the first frames of each cycle. Returns the object pointer, unchanged. */
static u32 white_flash_update(u32 obj_addr, u32 attackVars_addr, u32 spawnArg2) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIAttackVars *attackVars = G(AIAttackVars, attackVars_addr);
    u32 flashFrame;
    BattleObject *related;

    if (attackVars->AttackElement == 0) {
        if (!tick_step_timer(attackVars_addr))
            return obj_addr;
        spawn_flash_effect(obj_addr, attackVars_addr, spawnArg2);
    }

    /* flashFrame is also what the original compares with 7 below: past the white frames it
     * is the frame count, otherwise the related object pointer (0) or the result of
     * whitening that object. */
    flashFrame = LD32(attackVars_addr + oAIAttackVars_ScratchVar) + 1;
    if ((s32)flashFrame <= FLASH_WHITE_FRAMES) {
        ST32(attackVars_addr + oAIAttackVars_ScratchVar, flashFrame);
        call_sprite_forceWhitePalette_battle_aiAttackWhiteFlashUpdate(obj_addr);

        related = G(BattleObject, obj->RelatedObject2Ptr);
        flashFrame = (uintptr_t)related;
        if (related != 0)
            flashFrame = call_sprite_forceWhitePalette_battle_aiAttackWhiteFlashUpdate((uintptr_t)related).r0;
    }

    if (flashFrame == FLASH_WHITE_FRAMES + 1) {
        related = G(BattleObject, obj->RelatedObject2Ptr);
        if (related != 0)
            call_sprite_clearFinalPalette_battle_aiAttackWhiteFlashUpdate((uintptr_t)related);
    }

    /* End of the cycle: restart the flash. */
    if (tick_step_timer(attackVars_addr)) {
        attackVars->StepTimer = FLASH_CYCLE_FRAMES;
        ST16(attackVars_addr + oAIAttackVars_HitElement, AI_ATTACK_STEP_NEXT_STEP);
        ST32(attackVars_addr + oAIAttackVars_ScratchVar, 0);
    }
    return obj_addr;
}

/* battle_aiAttackWhiteFlashUpdate(r5 = battle object, r7 = AI attack vars,
 * r2 = passed through to the effect spawn) -> r5 unchanged */
Next battle_aiAttackWhiteFlashUpdate(void) {
    u32 savedR4 = R4;   /* the effect spawn's wrapper loads r4; the caller's value is kept */
    R5 = white_flash_update(R5, R7, R2);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_naviAttackIntroStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battle_naviAttackIntroStep call_sprite_forceWhitePalette_battle_naviAttackIntroStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battle_naviAttackIntroStep){ R1, R2, R3 };
}

typedef struct { u32 r0, r6; bool v; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviAttackIntroStep call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviAttackIntroStep(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviAttackIntroStep){ R0, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchDetachRelatedObject_8011384_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: battle_dispatchDetachRelatedObject_8011384 has no typed C interface yet */
static inline call_battle_dispatchDetachRelatedObject_8011384_result_battle_naviAttackIntroStep call_battle_dispatchDetachRelatedObject_8011384_battle_naviAttackIntroStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_dispatchDetachRelatedObject_8011384);
    return (call_battle_dispatchDetachRelatedObject_8011384_result_battle_naviAttackIntroStep){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r3; } call_battle_ai_getActorInfo_801595E_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: battle_ai_getActorInfo_801595E has no typed C interface yet */
static inline call_battle_ai_getActorInfo_801595E_result_battle_naviAttackIntroStep call_battle_ai_getActorInfo_801595E_battle_naviAttackIntroStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ai_getActorInfo_801595E);
    return (call_battle_ai_getActorInfo_801595E_result_battle_naviAttackIntroStep){ R0, R3 };
}

typedef struct { u32 r1, r2; } call_chip_class_lookup_800FC9E_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result_battle_naviAttackIntroStep call_chip_class_lookup_800FC9E_battle_naviAttackIntroStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result_battle_naviAttackIntroStep){ R1, R2 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_battle_naviAttackIntroStep call_sprite_load_battle_naviAttackIntroStep(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_battle_naviAttackIntroStep){ R4, R5 };
}

typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_sprite_loadAnimationData_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_naviAttackIntroStep call_sprite_loadAnimationData_battle_naviAttackIntroStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_naviAttackIntroStep){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_sprite_hasShadow_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline call_sprite_hasShadow_result_battle_naviAttackIntroStep call_sprite_hasShadow_battle_naviAttackIntroStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
    return (call_sprite_hasShadow_result_battle_naviAttackIntroStep){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_battle_naviAttackIntroStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_naviAttackIntroStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r0; } call_object_getFlip_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battle_naviAttackIntroStep call_object_getFlip_battle_naviAttackIntroStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battle_naviAttackIntroStep){ R0 };
}

typedef struct { u32 r3; } call_sprite_setFlip_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battle_naviAttackIntroStep call_sprite_setFlip_battle_naviAttackIntroStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battle_naviAttackIntroStep){ R3 };
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_naviAttackIntroStep(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 r6, r7; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviAttackIntroStep call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviAttackIntroStep(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviAttackIntroStep){ R6, R7 };
}

void set_object_text_id(u32 battleObject, u32 textId);
/* generated wrapper: battle_setObjectTextId_8015B22 calls its typed function set_object_text_id directly (C values, no guest registers) */
static inline void call_battle_setObjectTextId_8015B22_battle_naviAttackIntroStep(u32 textId, u32 battleObject) {
    set_object_text_id(battleObject, textId);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatchMode_8011268_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_dispatchMode_8011268_result_battle_naviAttackIntroStep call_dispatchMode_8011268_battle_naviAttackIntroStep(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_dispatchMode_8011268_result_battle_naviAttackIntroStep){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r4, r6; } call_battleObject_computeAIStepForwardDeltaX_8018856_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: battleObject_computeAIStepForwardDeltaX_8018856 has no typed C interface yet */
static inline call_battleObject_computeAIStepForwardDeltaX_8018856_result_battle_naviAttackIntroStep call_battleObject_computeAIStepForwardDeltaX_8018856_battle_naviAttackIntroStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_computeAIStepForwardDeltaX_8018856);
    return (call_battleObject_computeAIStepForwardDeltaX_8018856_result_battle_naviAttackIntroStep){ R0, R1, R4, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r6, r7; } call_battleObject_setCustomGaugeBarAnimate_801DC06_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: battleObject_setCustomGaugeBarAnimate_801DC06 has no typed C interface yet */
static inline call_battleObject_setCustomGaugeBarAnimate_801DC06_result_battle_naviAttackIntroStep call_battleObject_setCustomGaugeBarAnimate_801DC06_battle_naviAttackIntroStep(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_setCustomGaugeBarAnimate_801DC06);
    return (call_battleObject_setCustomGaugeBarAnimate_801DC06_result_battle_naviAttackIntroStep){ R1, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_naviAttackIntroStep call_PlaySoundEffect_battle_naviAttackIntroStep(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_naviAttackIntroStep){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_beginTurnOpenProcess_80144C0_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: battle_beginTurnOpenProcess_80144C0 has no typed C interface yet */
static inline call_battle_beginTurnOpenProcess_80144C0_result_battle_naviAttackIntroStep call_battle_beginTurnOpenProcess_80144C0_battle_naviAttackIntroStep(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_beginTurnOpenProcess_80144C0);
    return (call_battle_beginTurnOpenProcess_80144C0_result_battle_naviAttackIntroStep){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void battleObject_markUsedAction(u32 battleObject);
/* register form: generated wrapper: battleObject_markUsedAction_80143A6 runs its typed function battleObject_markUsedAction directly (the adapter's statements, no GUEST_CALL) */
static inline void call_battleObject_markUsedAction_80143A6_battle_naviAttackIntroStep(u32 r5) {
    R5 = r5;
    battleObject_markUsedAction(R5);
}

typedef struct { u32 r4, r5, r6; bool c, v; } call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_naviAttackIntroStep call_battle_setPlayerNaviStatsField0E_8015BEC_battle_naviAttackIntroStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result_battle_naviAttackIntroStep){ R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void clear_invulnerable_time(u32 object);
/* generated wrapper: object_clearInvulnerableTime calls its typed function clear_invulnerable_time directly (C values, no guest registers) */
static inline void call_object_clearInvulnerableTime_battle_naviAttackIntroStep(u32 object) {
    clear_invulnerable_time(object);
}

typedef struct { u32 r1, r3; bool c, v; } call_sprite_clearFinalPalette_result_battle_naviAttackIntroStep;
/* register form: generated wrapper: sprite_clearFinalPalette has no typed C interface yet */
static inline call_sprite_clearFinalPalette_result_battle_naviAttackIntroStep call_sprite_clearFinalPalette_battle_naviAttackIntroStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearFinalPalette);
    return (call_sprite_clearFinalPalette_result_battle_naviAttackIntroStep){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Flag bits set on the navi's second related object when the intro starts. */
/* BattleNaviStats byte indices used here. */
#define NAVI_STAT_29_battle_naviAttackIntroStep 0x29
#define NAVI_STAT_2C 0x2C

/* Intro step of a navi chip attack.
 * First frame: swap the object's sprite to the attacking navi, place it on its panel, run the
 * navi's setup and play the log-in sounds. Every frame: count down the step timer, and when it
 * runs out, finish the intro and advance the attack.
 *
 * self is the battle object (r5) and vars its attack variables (r7). reg4 and reg6 are values the
 * callees leave behind that are handed on to battle_beginTurnOpenProcess.
 * Returns the battle object, which the caller gets back in r5. */
static u32 navi_attack_intro_step(u32 self, u32 vars, u32 reg4, u32 reg6) {
    call_sprite_forceWhitePalette_battle_naviAttackIntroStep(self);

    /* AttackElement doubles as the "intro already set up" marker */
    if (G(AIAttackVars, vars)->AttackElement == 0) {
        u32 related = G(BattleObject, self)->RelatedObject2Ptr;
        if (related != 0) {
            G(ObjectHeader, related)->Flags = G(ObjectHeader, related)->Flags | (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);
        }

        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviAttackIntroStep stat =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviAttackIntroStep(NAVI_STAT_2C, self);
        call_battle_dispatchDetachRelatedObject_8011384_result_battle_naviAttackIntroStep detach =
            call_battle_dispatchDetachRelatedObject_8011384_battle_naviAttackIntroStep(stat.r0, self);
        reg4 = detach.r4;
        self = detach.r5;
        reg6 = detach.r6;
        vars = detach.r7;

        G(BattleObject, self)->RelatedObject1Ptr = 0;
        G(AIData, G(BattleObject, self)->AIDataPtr)->TempAttackObjectPtr = 0;

        /* load and set up the attacking navi's sprite */
        u32 actorInfo = call_battle_ai_getActorInfo_801595E_battle_naviAttackIntroStep(G(BattleObject, self)->Alliance).r0;
        stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviAttackIntroStep(NAVI_STAT_29_battle_naviAttackIntroStep, self);
        reg6 = stat.r6;
        call_chip_class_lookup_800FC9E_result_battle_naviAttackIntroStep sprite =
            call_chip_class_lookup_800FC9E_battle_naviAttackIntroStep(stat.r0, actorInfo);
        call_sprite_load_result_battle_naviAttackIntroStep loaded = call_sprite_load_battle_naviAttackIntroStep(0x80, sprite.r1, sprite.r2, self);
        reg4 = loaded.r4;
        self = loaded.r5;
        call_sprite_loadAnimationData_result_battle_naviAttackIntroStep anim = call_sprite_loadAnimationData_battle_naviAttackIntroStep(self);
        reg4 = anim.r4;
        self = anim.r5;
        call_sprite_hasShadow_battle_naviAttackIntroStep(self);
        call_object_setAnimation_battle_naviAttackIntroStep(0, self);
        call_sprite_setAnimation_battle_naviAttackIntroStep(G(BattleObject, self)->CurAnim, self);
        anim = call_sprite_loadAnimationData_battle_naviAttackIntroStep(self);
        reg4 = anim.r4;
        self = anim.r5;
        call_sprite_setFlip_battle_naviAttackIntroStep(call_object_getFlip_battle_naviAttackIntroStep(self).r0, self);
        call_object_setCoordinatesFromPanels_battle_naviAttackIntroStep(self);

        G(AIAttackVars, vars)->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        call_sprite_forceWhitePalette_battle_naviAttackIntroStep(self);

        /* remember the actor in the navi stats and show its text */
        call_battle_ai_getActorInfo_801595E_result_battle_naviAttackIntroStep actor =
            call_battle_ai_getActorInfo_801595E_battle_naviAttackIntroStep(G(BattleObject, self)->Alliance);
        call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviAttackIntroStep stored =
            call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviAttackIntroStep(NAVI_STAT_2C, actor.r0, self);
        vars = stored.r7;

        stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviAttackIntroStep(NAVI_STAT_2C, self);
        if (stat.r0 >= 1 && stat.r0 <= 0x18)
            call_battle_setObjectTextId_8015B22_battle_naviAttackIntroStep(stat.r0, self);

        /* navi-specific setup */
        stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviAttackIntroStep(NAVI_STAT_2C, self);
        call_dispatchMode_8011268_result_battle_naviAttackIntroStep mode =
            call_dispatchMode_8011268_battle_naviAttackIntroStep(stat.r0, actor.r3, self);
        self = mode.r5;
        vars = mode.r7;

        related = G(BattleObject, self)->RelatedObject2Ptr;
        if (related != 0) {
            G(BattleObject, related)->CurAnim = 0;
            G(BattleObject, related)->Param3 = 0;
        }

        call_battleObject_computeAIStepForwardDeltaX_8018856_result_battle_naviAttackIntroStep step =
            call_battleObject_computeAIStepForwardDeltaX_8018856_battle_naviAttackIntroStep(3, self);
        call_battleObject_setCustomGaugeBarAnimate_801DC06_result_battle_naviAttackIntroStep gauge =
            call_battleObject_setCustomGaugeBarAnimate_801DC06_battle_naviAttackIntroStep(step.r0, 0 - step.r1, self);
        vars = gauge.r7;

        call_PlaySoundEffect_result_battle_naviAttackIntroStep sound = call_PlaySoundEffect_battle_naviAttackIntroStep(0x8D, gauge.r2);
        sound = call_PlaySoundEffect_battle_naviAttackIntroStep(SOUND_LOG_IN_77, sound.r2);
        reg4 = sound.r4;
        self = sound.r5;
        reg6 = sound.r6;
        vars = sound.r7;

        G(AIAttackVars, vars)->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    }

    /* wait out the step timer */
    s32 timer = (s32)G(AIAttackVars, vars)->StepTimer - 1;
    G(AIAttackVars, vars)->StepTimer = timer;
    if (timer > 0)
        return self;

    call_battle_beginTurnOpenProcess_80144C0_result_battle_naviAttackIntroStep turn =
        call_battle_beginTurnOpenProcess_80144C0_battle_naviAttackIntroStep(reg4, self, reg6, vars);
    self = turn.r5;
    vars = turn.r7;
    call_battleObject_markUsedAction_80143A6_battle_naviAttackIntroStep(self);
    self = call_battle_setPlayerNaviStatsField0E_8015BEC_battle_naviAttackIntroStep(G(BattleObject, self)->Alliance, 0x80).r5;
    call_object_clearInvulnerableTime_battle_naviAttackIntroStep(self);

    u32 related = G(BattleObject, self)->RelatedObject2Ptr;
    if (related != 0)
        call_sprite_clearFinalPalette_battle_naviAttackIntroStep(related);

    ST16(vars + oAIAttackVars_HitElement, AI_ATTACK_STEP_INTRO);
    return self;
}

/* battle_naviAttackIntroStep(r5 = battle object, r7 = attack vars) -> r5; r4 is preserved */
Next battle_naviAttackIntroStep(void) {
    u32 savedR4 = R4;
    R5 = navi_attack_intro_step(R5, R7, savedR4, R6);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── ai_attackTimerFinishStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: setIndexedTableByte has no typed C interface yet */
static inline void call_setIndexedTableByte_ai_attackTimerFinishStep(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(setIndexedTableByte);
}

typedef struct { u32 r3; } call_ClearAIDataUnk0x48Flag_result_ai_attackTimerFinishStep;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_ai_attackTimerFinishStep call_ClearAIDataUnk0x48Flag_ai_attackTimerFinishStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_ai_attackTimerFinishStep){ R3 };
}

u32 battle_clear_flags(u32 flags_to_clear, u32 toolkit);
/* generated wrapper: battle_clearFlags calls its typed function battle_clear_flags directly (C values, no guest registers) */
static inline void call_battle_clearFlags_ai_attackTimerFinishStep(u32 flags_to_clear) {
    battle_clear_flags(flags_to_clear, A_eToolkit);
}

typedef struct { u32 r3; } call_ClearAIData_Unk_44_Flag_result_ai_attackTimerFinishStep;
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline call_ClearAIData_Unk_44_Flag_result_ai_attackTimerFinishStep call_ClearAIData_Unk_44_Flag_ai_attackTimerFinishStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
    return (call_ClearAIData_Unk_44_Flag_result_ai_attackTimerFinishStep){ R3 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_ai_attackTimerFinishStep;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_attackTimerFinishStep call_object_exitAttackState_ai_attackTimerFinishStep(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_attackTimerFinishStep){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Value written to the AttackElement byte once the finishing timer has been started.
 * This step reuses that byte as its "already initialised" marker. */
enum {
    FINISH_STEP_FRAMES = 0x14,
    FINISH_STEP_STARTED = 4
};

/* Final step of an AI attack: wait out a short delay, then clear the attack's state flags
 * and leave the attack state.
 *   obj    - the attacking battle object
 *   r6     - passed through to object_exitAttackState
 *   attack - the object's AI attack variables */
static void finish_attack_after_delay(BattleObject *obj, u32 r6, AIAttackVars *attack) {
    /* First frame: start the delay. */
    if (attack->AttackElement == 0) {
        attack->StepTimer = FINISH_STEP_FRAMES;
        attack->AttackElement = FINISH_STEP_STARTED;
    }

    s32 timeLeft = (u32)attack->StepTimer - 1;
    attack->StepTimer = timeLeft;
    if (timeLeft >= 0)
        return;

    call_setIndexedTableByte_ai_attackTimerFinishStep(obj->Alliance, 0xB, 1);
    call_ClearAIDataUnk0x48Flag_ai_attackTimerFinishStep(0x80, (u32)(uintptr_t)obj);
    call_ClearAIDataUnk0x48Flag_ai_attackTimerFinishStep(0x80000, (u32)(uintptr_t)obj);
    call_battle_clearFlags_ai_attackTimerFinishStep(0x20);
    call_ClearAIData_Unk_44_Flag_ai_attackTimerFinishStep(0x80008600, (u32)(uintptr_t)obj);
    call_object_exitAttackState_ai_attackTimerFinishStep((u32)(uintptr_t)obj, r6, (u32)(uintptr_t)attack);
}

/* ai_attackTimerFinishStep(r5 = battle object, r6, r7 = AI attack vars) */
Next ai_attackTimerFinishStep(void) {
    finish_attack_after_delay(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchHitElementHandler ── */
/* Call a hit-element handler through its code address. The handlers get the
 * element offset in r0 and their own address in r1, as in the original. */
static void call_hit_element_handler(u32 element, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the attack AI routine selected by the attack's hit element.
 * HitElement is used directly as a byte offset into the handler table
 * (the table's first entry is ai_attackEmergeAtTargetPanel). */
static void dispatch_hit_element_handler(u32 attack_vars_addr) {
    AIAttackVars *attack_vars = G(AIAttackVars, attack_vars_addr);
    u32 element = attack_vars->HitElement;
    u32 handler = LD32(A_off_8015628 + element);

    call_hit_element_handler(element, handler);
}

/* ai_dispatchHitElementHandler(r7 = AI attack vars); r5, r6 and r10 pass through to the handler */
Next ai_dispatchHitElementHandler(void) {
    dispatch_hit_element_handler(R7);
    RETURN_TO_CALLER();
}

/* ── ai_attackEmergeAtTargetPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_a, sound_arg, scratch_b; } call_sprite_forceWhitePalette_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_ai_attackEmergeAtTargetPanel call_sprite_forceWhitePalette_ai_attackEmergeAtTargetPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_ai_attackEmergeAtTargetPanel){ R1, R2, R3 };
}

typedef struct { u32 scratch_a, object, scratch_b, vars, toolkit; } call_PlaySoundEffect_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_attackEmergeAtTargetPanel call_PlaySoundEffect_ai_attackEmergeAtTargetPanel(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_attackEmergeAtTargetPanel){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 scratch; } call_object_removePanelReserve_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_attackEmergeAtTargetPanel call_object_removePanelReserve_ai_attackEmergeAtTargetPanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_attackEmergeAtTargetPanel){ R3 };
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackEmergeAtTargetPanel(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 scratch_a, scratch_b, scratch_c, scratch_d, scratch_e; } call_object_updateCollisionPanels_result;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result call_object_updateCollisionPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result){ R1, R2, R3, R4, R6 };
}

u32 check_emerge_direction_flip(u32 battleObject);
/* generated wrapper: battle_checkEmergeDirectionFlip calls its typed function check_emerge_direction_flip directly (C values, no guest registers) */
static inline u32 call_battle_checkEmergeDirectionFlip(u32 battleObject) {
    return check_emerge_direction_flip(battleObject);
}

typedef struct { u32 object, scratch, vars; } call_battleObject_refreshSpriteAndArm_800F2C6_result;
void refresh_sprite_and_arm(u32 object);
/* register form: generated wrapper: battleObject_refreshSpriteAndArm_800F2C6 runs its typed function refresh_sprite_and_arm directly (the adapter's statements, no GUEST_CALL) */
static inline call_battleObject_refreshSpriteAndArm_800F2C6_result call_battleObject_refreshSpriteAndArm_800F2C6(u32 r5) {
    R5 = r5;
    refresh_sprite_and_arm(R5);
    return (call_battleObject_refreshSpriteAndArm_800F2C6_result){ R5, R6, R7 };
}

typedef struct { u32 effect, scratch_a, scratch_b, object, scratch_c, vars; bool c, v; } call_spawn_t1_0x0_EffectObject_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_ai_attackEmergeAtTargetPanel call_spawn_t1_0x0_EffectObject_ai_attackEmergeAtTargetPanel(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_ai_attackEmergeAtTargetPanel){ R0, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_ai_attackEmergeAtTargetPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 scratch; } call_object_clearFlag2_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_ai_attackEmergeAtTargetPanel call_object_clearFlag2_ai_attackEmergeAtTargetPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_ai_attackEmergeAtTargetPanel){ R2 };
}

typedef struct { u32 value, scratch; bool v; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackEmergeAtTargetPanel call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackEmergeAtTargetPanel(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackEmergeAtTargetPanel){ R0, R6, OVERFLOW_FLAG() };
}

typedef struct { u32 scratch_a, object, scratch_b, vars, scratch_c, scratch_d, scratch_e, scratch_f, scratch_g; } call_battle_dispatchDetachRelatedObject_8011384_result_ai_attackEmergeAtTargetPanel;
void detach_related_object_dispatch(u32 type_index);
/* register form: generated wrapper: battle_dispatchDetachRelatedObject_8011384 runs its typed function detach_related_object_dispatch directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_dispatchDetachRelatedObject_8011384_result_ai_attackEmergeAtTargetPanel call_battle_dispatchDetachRelatedObject_8011384_ai_attackEmergeAtTargetPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    detach_related_object_dispatch(R0);
    return (call_battle_dispatchDetachRelatedObject_8011384_result_ai_attackEmergeAtTargetPanel){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 sprite_category, sprite_index; } call_chip_class_lookup_800FC9E_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result_ai_attackEmergeAtTargetPanel call_chip_class_lookup_800FC9E_ai_attackEmergeAtTargetPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result_ai_attackEmergeAtTargetPanel){ R1, R2 };
}

typedef struct { u32 scratch, object; } call_sprite_load_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ai_attackEmergeAtTargetPanel call_sprite_load_ai_attackEmergeAtTargetPanel(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_ai_attackEmergeAtTargetPanel){ R4, R5 };
}

typedef struct { u32 scratch_a, scratch_b, scratch_c, object; bool c, v; } call_sprite_loadAnimationData_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ai_attackEmergeAtTargetPanel call_sprite_loadAnimationData_ai_attackEmergeAtTargetPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ai_attackEmergeAtTargetPanel){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 scratch; } call_sprite_hasShadow_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline call_sprite_hasShadow_result_ai_attackEmergeAtTargetPanel call_sprite_hasShadow_ai_attackEmergeAtTargetPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
    return (call_sprite_hasShadow_result_ai_attackEmergeAtTargetPanel){ R3 };
}

/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_ai_attackEmergeAtTargetPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_ai_attackEmergeAtTargetPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 flip; } call_object_getFlip_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_ai_attackEmergeAtTargetPanel call_object_getFlip_ai_attackEmergeAtTargetPanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_ai_attackEmergeAtTargetPanel){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_ai_attackEmergeAtTargetPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 turn_arg, object, scratch; } call_ai_attackEmergeSetNaviStatsFlag_result;
void attack_emerge_set_navi_stats_flag(u32 object);
/* register form: generated wrapper: ai_attackEmergeSetNaviStatsFlag runs its typed function attack_emerge_set_navi_stats_flag directly (the adapter's statements, no GUEST_CALL) */
static inline call_ai_attackEmergeSetNaviStatsFlag_result call_ai_attackEmergeSetNaviStatsFlag(u32 r5) {
    R5 = r5;
    attack_emerge_set_navi_stats_flag(R5);
    return (call_ai_attackEmergeSetNaviStatsFlag_result){ R4, R5, R6 };
}

typedef struct { u32 turn_arg_a, turn_arg_b; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackEmergeAtTargetPanel call_SetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackEmergeAtTargetPanel(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackEmergeAtTargetPanel){ R6, R7 };
}

void set_object_text_id(u32 battleObject, u32 textId);
/* generated wrapper: battle_setObjectTextId_8015B22 calls its typed function set_object_text_id directly (C values, no guest registers) */
static inline void call_battle_setObjectTextId_8015B22_ai_attackEmergeAtTargetPanel(u32 textId, u32 battleObject) {
    set_object_text_id(battleObject, textId);
}

typedef struct { u32 mode_arg, scratch_a, object, scratch_b, scratch_c, scratch_d, scratch_e, scratch_f, scratch_g, scratch_h; } call_battle_beginTurnOpenProcess_80144C0_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: battle_beginTurnOpenProcess_80144C0 has no typed C interface yet */
static inline call_battle_beginTurnOpenProcess_80144C0_result_ai_attackEmergeAtTargetPanel call_battle_beginTurnOpenProcess_80144C0_ai_attackEmergeAtTargetPanel(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_beginTurnOpenProcess_80144C0);
    return (call_battle_beginTurnOpenProcess_80144C0_result_ai_attackEmergeAtTargetPanel){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: ai_resetAIState has no typed C interface yet */
static inline void call_ai_resetAIState(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_resetAIState);
}

void clear_invulnerable_time(u32 object);
/* generated wrapper: object_clearInvulnerableTime calls its typed function clear_invulnerable_time directly (C values, no guest registers) */
static inline void call_object_clearInvulnerableTime_ai_attackEmergeAtTargetPanel(u32 object) {
    clear_invulnerable_time(object);
}

typedef struct { u32 scratch_a, object, scratch_b, scratch_c, scratch_d, scratch_e, scratch_f, scratch_g, scratch_h; } call_dispatchMode_8011268_result;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_dispatchMode_8011268_result call_dispatchMode_8011268(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_dispatchMode_8011268_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 gauge_arg, step_delta, scratch_a, scratch_b; } call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: battleObject_computeAIStepForwardDeltaX_8018856 has no typed C interface yet */
static inline call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_attackEmergeAtTargetPanel call_battleObject_computeAIStepForwardDeltaX_8018856_ai_attackEmergeAtTargetPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_computeAIStepForwardDeltaX_8018856);
    return (call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_attackEmergeAtTargetPanel){ R0, R1, R4, R6 };
}

typedef struct { u32 scratch_a, scratch_b, scratch_c, exit_arg, vars; } call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: battleObject_setCustomGaugeBarAnimate_801DC06 has no typed C interface yet */
static inline call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_attackEmergeAtTargetPanel call_battleObject_setCustomGaugeBarAnimate_801DC06_ai_attackEmergeAtTargetPanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_setCustomGaugeBarAnimate_801DC06);
    return (call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_attackEmergeAtTargetPanel){ R2, R3, R4, R6, R7 };
}

/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline void call_ClearAIData_Unk_44_Flag_ai_attackEmergeAtTargetPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
}

typedef struct { u32 scratch_a, scratch_b; } call_ClearAIDataUnk0x48Flag_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_ai_attackEmergeAtTargetPanel call_ClearAIDataUnk0x48Flag_ai_attackEmergeAtTargetPanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_ai_attackEmergeAtTargetPanel){ R1, R3 };
}

typedef struct { u32 scratch_a, scratch_b, scratch_c, scratch_d, scratch_e, scratch_f; bool z, n, c, v; } call_object_exitAttackState_result_ai_attackEmergeAtTargetPanel;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_ai_attackEmergeAtTargetPanel call_object_exitAttackState_ai_attackEmergeAtTargetPanel(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_ai_attackEmergeAtTargetPanel){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AttackElement doubles as this attack's phase byte once it has started. */
enum {
    EMERGE_NOT_STARTED = 0,
    EMERGE_THEN_EXIT_ATTACK = 1,
    EMERGE_THEN_RESUME_PENDING = 2
};

/* Values the callees may move, which the countdown still needs. */
typedef struct {
    u32 self;     /* battle object */
    u32 exit_arg; /* handed on to the attack-state exit */
    u32 vars;     /* AI attack vars */
} EmergeState;

/* First frame: appear on the target panel, spawn the emerge effect, reload the
 * sprite and reset the navi's battle/AI state. */
static EmergeState attack_emerge_at_panel(EmergeState state, u32 sound_arg) {
    u32 self = state.self;
    u32 vars = state.vars;

    u32 related = G(BattleObject, self)->RelatedObject2Ptr;
    if (related != 0) {
        sound_arg = 0x14;
        G(ObjectHeader, related)->Flags |= sound_arg;
    }

    /* Pending actions 4, 6 and 7 are resumed after emerging. */
    u32 pending_action = (G(BattleObject, self)->PendingStateAction >> 8) & 0xFF;
    u32 phase = EMERGE_THEN_EXIT_ATTACK;
    if (pending_action == 4 || pending_action == 6 || pending_action == 7)
        phase = EMERGE_THEN_RESUME_PENDING;
    G(AIAttackVars, vars)->AttackElement = phase;

    call_PlaySoundEffect_result_ai_attackEmergeAtTargetPanel sound = call_PlaySoundEffect_ai_attackEmergeAtTargetPanel(0x8E, sound_arg);
    self = sound.object;
    vars = sound.vars;

    /* Move to the reserved panel. */
    u32 panel_x = G(BattleObject, self)->FuturePanelX;
    G(BattleObject, self)->PanelX = panel_x;
    u32 panel_y = G(BattleObject, self)->FuturePanelY;
    G(BattleObject, self)->PanelY = panel_y;
    call_object_removePanelReserve_ai_attackEmergeAtTargetPanel(panel_x, panel_y, self);
    call_object_setCoordinatesFromPanels_ai_attackEmergeAtTargetPanel(self);
    call_object_updateCollisionPanels(self);
    u32 direction_flip = call_battle_checkEmergeDirectionFlip(self);
    G(BattleObject, self)->DirectionFlip = direction_flip;

    call_battleObject_refreshSpriteAndArm_800F2C6_result refreshed =
        call_battleObject_refreshSpriteAndArm_800F2C6(self);
    self = refreshed.object;
    vars = refreshed.vars;

    /* Effect at the object's X/Y, raised in Z. Each coordinate is copied as a
     * whole 16.16 fixed-point word. */
    u32 x = *(u32 *)&G(BattleObject, self)->X;
    u32 y = *(u32 *)&G(BattleObject, self)->Y;
    u32 z = *(u32 *)&G(BattleObject, self)->Z + (0x14 << 16);
    call_spawn_t1_0x0_EffectObject_result_ai_attackEmergeAtTargetPanel spawned = call_spawn_t1_0x0_EffectObject_ai_attackEmergeAtTargetPanel(x, y, z, 3);
    self = spawned.object;
    vars = spawned.vars;
    G(ObjectHeader, spawned.effect)->Flags |= OBJECT_FLAG_PAUSE_UPDATE;

    call_object_clearFlag_ai_attackEmergeAtTargetPanel(0x8001440, self);
    call_object_clearFlag2_ai_attackEmergeAtTargetPanel(0x10, self);
    G(BattleObject, self)->AIType = 0;

    u32 stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackEmergeAtTargetPanel(0x2C, self).value;
    call_battle_dispatchDetachRelatedObject_8011384_result_ai_attackEmergeAtTargetPanel detached =
        call_battle_dispatchDetachRelatedObject_8011384_ai_attackEmergeAtTargetPanel(stat, self);
    self = detached.object;
    vars = detached.vars;

    /* Reload the navi sprite. */
    call_chip_class_lookup_800FC9E_result_ai_attackEmergeAtTargetPanel sprite_id = call_chip_class_lookup_800FC9E_ai_attackEmergeAtTargetPanel(0, 0);
    self = call_sprite_load_ai_attackEmergeAtTargetPanel(0x80, sprite_id.sprite_category, sprite_id.sprite_index, self).object;
    self = call_sprite_loadAnimationData_ai_attackEmergeAtTargetPanel(self).object;
    call_sprite_hasShadow_ai_attackEmergeAtTargetPanel(self);
    if (G(AIAttackVars, vars)->AttackElement != EMERGE_THEN_RESUME_PENDING)
        call_object_setAnimation_ai_attackEmergeAtTargetPanel(0, self);
    call_sprite_setAnimation_ai_attackEmergeAtTargetPanel(G(BattleObject, self)->CurAnim, self);
    self = call_sprite_loadAnimationData_ai_attackEmergeAtTargetPanel(self).object;
    call_sprite_setFlip_ai_attackEmergeAtTargetPanel(call_object_getFlip_ai_attackEmergeAtTargetPanel(self).flip, self);
    call_sprite_forceWhitePalette_ai_attackEmergeAtTargetPanel(self);

    /* Reset battle and AI state. */
    call_ai_attackEmergeSetNaviStatsFlag_result flagged = call_ai_attackEmergeSetNaviStatsFlag(self);
    self = flagged.object;
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackEmergeAtTargetPanel stored =
        call_SetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackEmergeAtTargetPanel(0x2C, 0, self);
    call_battle_setObjectTextId_8015B22_ai_attackEmergeAtTargetPanel(0, self);

    call_battle_beginTurnOpenProcess_80144C0_result_ai_attackEmergeAtTargetPanel turn =
        call_battle_beginTurnOpenProcess_80144C0_ai_attackEmergeAtTargetPanel(flagged.turn_arg, self, stored.turn_arg_a, stored.turn_arg_b);
    self = turn.object;
    call_ai_resetAIState(self);
    call_object_clearInvulnerableTime_ai_attackEmergeAtTargetPanel(self);

    stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackEmergeAtTargetPanel(0x2C, self).value;
    call_dispatchMode_8011268_result mode = call_dispatchMode_8011268(stat, turn.mode_arg, self);
    self = mode.object;

    call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_attackEmergeAtTargetPanel step =
        call_battleObject_computeAIStepForwardDeltaX_8018856_ai_attackEmergeAtTargetPanel(3, self);
    call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_attackEmergeAtTargetPanel gauge =
        call_battleObject_setCustomGaugeBarAnimate_801DC06_ai_attackEmergeAtTargetPanel(step.gauge_arg, 0 - step.step_delta, self);
    vars = gauge.vars;

    /* Forget any attack objects and targets. */
    G(BattleObject, self)->RelatedObject1Ptr = 0;
    u32 ai_data = G(BattleObject, self)->AIDataPtr;
    G(AIData, ai_data)->TempAttackObjectPtr = 0;
    G(AIData, ai_data)->TargetObjectPtr = 0;
    G(BattleObject, self)->NameID = 0xA1 + 0xFF;
    G(AIAttackVars, vars)->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;

    EmergeState result = { self, gauge.exit_arg, vars };
    return result;
}

/* Runs one frame of the emerge step and returns the battle object. */
static u32 attack_emerge_at_target_panel(u32 self, u32 exit_arg, u32 vars) {
    u32 sound_arg = call_sprite_forceWhitePalette_ai_attackEmergeAtTargetPanel(self).sound_arg;
    EmergeState state = { self, exit_arg, vars };

    if (G(AIAttackVars, vars)->AttackElement == EMERGE_NOT_STARTED)
        state = attack_emerge_at_panel(state, sound_arg);

    /* Wait out the step timer. */
    s32 timer = G(AIAttackVars, state.vars)->StepTimer - 1;
    G(AIAttackVars, state.vars)->StepTimer = timer;
    if (timer > 0)
        return state.self;

    call_ClearAIData_Unk_44_Flag_ai_attackEmergeAtTargetPanel(0x1000863D, state.self);
    call_ClearAIDataUnk0x48Flag_ai_attackEmergeAtTargetPanel(0x200900, state.self);

    if (G(AIAttackVars, state.vars)->AttackElement != EMERGE_THEN_RESUME_PENDING) {
        call_object_exitAttackState_ai_attackEmergeAtTargetPanel(state.self, state.exit_arg, state.vars);
    } else {
        /* Switch straight to the pending state/action. */
        BattleObject *object = G(BattleObject, state.self);
        object->CurStateActionPhaseAndPhaseInitialized = object->PendingStateAction;
        object->PendingStateAction = 0;
    }
    return state.self;
}

/* ai_attackEmergeAtTargetPanel: takes the battle object and AI attack vars; r4 is preserved */
Next ai_attackEmergeAtTargetPanel(void) {
    u32 saved_r4 = R4;
    R5 = attack_emerge_at_target_panel(R5, R6, R7);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackRushForward ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_forceWhitePalette_result_ai_attackRushForward;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_ai_attackRushForward call_sprite_forceWhitePalette_ai_attackRushForward(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_ai_attackRushForward){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 flagsScratch, soundArg; } call_battle_setFlags_result_ai_attackRushForward;
/* register form: generated wrapper: battle_setFlags has no typed C interface yet */
static inline call_battle_setFlags_result_ai_attackRushForward call_battle_setFlags_ai_attackRushForward(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setFlags);
    return (call_battle_setFlags_result_ai_attackRushForward){ R1, R2 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_ai_attackRushForward;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ai_attackRushForward call_PlaySoundEffect_ai_attackRushForward(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ai_attackRushForward){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_ai_attackRushForward;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_ai_attackRushForward call_object_removePanelReserve_ai_attackRushForward(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_ai_attackRushForward){ R3 };
}

void set_coordinates_from_panels(u32 battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackRushForward(u32 battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct { u32 r3, r4, r6; } call_object_updateCollisionPanels_result_ai_attackRushForward;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_ai_attackRushForward call_object_updateCollisionPanels_ai_attackRushForward(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_ai_attackRushForward){ R3, R4, R6 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_8011450_result;
/* register form: generated wrapper: battle_RunObjectActorEndHandler_8011450 has no typed C interface yet */
static inline call_sub_8011450_result call_sub_8011450(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_RunObjectActorEndHandler_8011450);
    return (call_sub_8011450_result){ R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 check_emerge_direction_flip(u32 battleObject);
/* generated wrapper: battle_checkEmergeDirectionFlip calls its typed function check_emerge_direction_flip directly (C values, no guest registers) */
static inline u32 call_battle_checkEmergeDirectionFlip_ai_attackRushForward(u32 battleObject) {
    return check_emerge_direction_flip(battleObject);
}

void refresh_sprite_and_arm(u32 object);
/* generated wrapper: battleObject_refreshSpriteAndArm_800F2C6 calls its typed function refresh_sprite_and_arm directly (C values, no guest registers) */
static inline void call_battleObject_refreshSpriteAndArm_800F2C6_ai_attackRushForward(u32 object) {
    refresh_sprite_and_arm(object);
}

typedef struct { u32 effectObject, r3, r4, r5, r6, r7; bool c, v; } call_spawn_t1_0x0_EffectObject_result_ai_attackRushForward;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_ai_attackRushForward call_spawn_t1_0x0_EffectObject_ai_attackRushForward(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_ai_attackRushForward){ R0, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_ai_attackRushForward(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r2; } call_object_clearFlag2_result_ai_attackRushForward;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_ai_attackRushForward call_object_clearFlag2_ai_attackRushForward(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_ai_attackRushForward){ R2 };
}

typedef struct { u32 statValue, r6; bool v; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackRushForward;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackRushForward call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackRushForward(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackRushForward){ R0, R6, OVERFLOW_FLAG() };
}

void detach_related_object_dispatch(u32 type_index);
/* register form: generated wrapper: battle_dispatchDetachRelatedObject_8011384 runs its typed function detach_related_object_dispatch directly (the adapter's statements, no GUEST_CALL) */
static inline void call_battle_dispatchDetachRelatedObject_8011384_ai_attackRushForward(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    detach_related_object_dispatch(R0);
}

typedef struct { u32 spriteCategory, spriteIndex; } call_chip_class_lookup_800FC9E_result_ai_attackRushForward;
/* register form: generated wrapper: chip_class_lookup_800FC9E has no typed C interface yet */
static inline call_chip_class_lookup_800FC9E_result_ai_attackRushForward call_chip_class_lookup_800FC9E_ai_attackRushForward(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chip_class_lookup_800FC9E);
    return (call_chip_class_lookup_800FC9E_result_ai_attackRushForward){ R1, R2 };
}

typedef struct { u32 r4, r5; } call_sprite_load_result_ai_attackRushForward;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result_ai_attackRushForward call_sprite_load_ai_attackRushForward(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result_ai_attackRushForward){ R4, R5 };
}

typedef struct { u32 r2, r3, r4, r5; bool c, v; } call_sprite_loadAnimationData_result_ai_attackRushForward;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_ai_attackRushForward call_sprite_loadAnimationData_ai_attackRushForward(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_ai_attackRushForward){ R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_sprite_hasShadow_result_ai_attackRushForward;
/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline call_sprite_hasShadow_result_ai_attackRushForward call_sprite_hasShadow_ai_attackRushForward(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
    return (call_sprite_hasShadow_result_ai_attackRushForward){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setAnimation has no typed C interface yet */
static inline void call_object_setAnimation_ai_attackRushForward(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAnimation);
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_ai_attackRushForward(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 flip; } call_object_getFlip_result_ai_attackRushForward;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_ai_attackRushForward call_object_getFlip_ai_attackRushForward(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_ai_attackRushForward){ R0 };
}

/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline void call_sprite_setFlip_ai_attackRushForward(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
}

typedef struct { u32 r6, r7; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackRushForward;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackRushForward call_SetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackRushForward(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackRushForward){ R6, R7 };
}

void set_object_text_id(u32 battleObject, u32 textId);
/* generated wrapper: battle_setObjectTextId_8015B22 calls its typed function set_object_text_id directly (C values, no guest registers) */
static inline void call_battle_setObjectTextId_8015B22_ai_attackRushForward(u32 textId, u32 battleObject) {
    set_object_text_id(battleObject, textId);
}

typedef struct { u32 r2, turnOpenArg, r5, r6; } call_battle_setPlayerNaviStatsField0E_8015BEC_result_ai_attackRushForward;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result_ai_attackRushForward call_battle_setPlayerNaviStatsField0E_8015BEC_ai_attackRushForward(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result_ai_attackRushForward){ R2, R4, R5, R6 };
}

typedef struct { u32 modeArg, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_beginTurnOpenProcess_80144C0_result_ai_attackRushForward;
/* register form: generated wrapper: battle_beginTurnOpenProcess_80144C0 has no typed C interface yet */
static inline call_battle_beginTurnOpenProcess_80144C0_result_ai_attackRushForward call_battle_beginTurnOpenProcess_80144C0_ai_attackRushForward(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_beginTurnOpenProcess_80144C0);
    return (call_battle_beginTurnOpenProcess_80144C0_result_ai_attackRushForward){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; } call_ai_resetAIState_result;
/* register form: generated wrapper: ai_resetAIState has no typed C interface yet */
static inline call_ai_resetAIState_result call_ai_resetAIState_ai_attackRushForward(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_resetAIState);
    return (call_ai_resetAIState_result){ R2 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatchMode_8011268_result_ai_attackRushForward;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_dispatchMode_8011268_result_ai_attackRushForward call_dispatchMode_8011268_ai_attackRushForward(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_dispatchMode_8011268_result_ai_attackRushForward){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 deltaX, gaugeParam, r4, r6; } call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_attackRushForward;
/* register form: generated wrapper: battleObject_computeAIStepForwardDeltaX_8018856 has no typed C interface yet */
static inline call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_attackRushForward call_battleObject_computeAIStepForwardDeltaX_8018856_ai_attackRushForward(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_computeAIStepForwardDeltaX_8018856);
    return (call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_attackRushForward){ R0, R1, R4, R6 };
}

typedef struct { u32 r3, r4, r6, r7; bool c, v; } call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_attackRushForward;
/* register form: generated wrapper: battleObject_setCustomGaugeBarAnimate_801DC06 has no typed C interface yet */
static inline call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_attackRushForward call_battleObject_setCustomGaugeBarAnimate_801DC06_ai_attackRushForward(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_setCustomGaugeBarAnimate_801DC06);
    return (call_battleObject_setCustomGaugeBarAnimate_801DC06_result_ai_attackRushForward){ R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void clear_invulnerable_time(u32 object);
/* generated wrapper: object_clearInvulnerableTime calls its typed function clear_invulnerable_time directly (C values, no guest registers) */
static inline void call_object_clearInvulnerableTime_ai_attackRushForward(u32 object) {
    clear_invulnerable_time(object);
}

typedef struct { u32 r1; } call_object_clearCollisionRegion_result;
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline call_object_clearCollisionRegion_result call_object_clearCollisionRegion_ai_attackRushForward(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
    return (call_object_clearCollisionRegion_result){ R1 };
}

typedef struct { u32 r3; } call_ClearAIDataUnk0x48Flag_result_ai_attackRushForward;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_ai_attackRushForward call_ClearAIDataUnk0x48Flag_ai_attackRushForward(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_ai_attackRushForward){ R3 };
}

u32 battle_clear_flags(u32 flags_to_clear, u32 toolkit);
/* generated wrapper: battle_clearFlags calls its typed function battle_clear_flags directly (C values, no guest registers) */
static inline void call_battle_clearFlags_ai_attackRushForward(u32 flags_to_clear) {
    battle_clear_flags(flags_to_clear, A_eToolkit);
}

typedef struct { u32 r1; } call_object_setCollisionRegion_result;
/* register form: generated wrapper: object_setCollisionRegion has no typed C interface yet */
static inline call_object_setCollisionRegion_result call_object_setCollisionRegion(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCollisionRegion);
    return (call_object_setCollisionRegion_result){ R1 };
}

/* Highlight object attached to the attacker: tell it to finish and flag it for update. */
void dismiss_related_object2(u32 self) {
    u32 related = G(BattleObject, self)->RelatedObject2Ptr;
    if (related != 0) {
        G(BattleObject, related)->Param3 = 1;
        G(ObjectHeader, related)->Flags |= (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);
    }
}

/* The rush lands: move onto the destination panel, spawn the effect, and switch the
 * navi over to the form picked by its stats byte 0x2C. Then start the recovery timer.
 * Returns the attacking object. */
static u32 rush_forward_arrive(u32 self, u32 attackVarsAddr) {
    BattleObject *attacker = G(BattleObject, self);
    AIAttackVars *attackVars = G(AIAttackVars, attackVarsAddr);

    u32 soundArg = call_battle_setFlags_ai_attackRushForward(4).soundArg;
    call_PlaySoundEffect_ai_attackRushForward(0x8E, soundArg);

    /* Take the reserved destination panel. */
    u32 panelX = attacker->FuturePanelX;
    attacker->PanelX = panelX;
    u32 panelY = attacker->FuturePanelY;
    attacker->PanelY = panelY;
    call_object_removePanelReserve_ai_attackRushForward(panelX, panelY, self);
    call_object_setCoordinatesFromPanels_ai_attackRushForward(self);
    call_object_updateCollisionPanels_ai_attackRushForward(self);

    attacker->CurAnim = CUR_ANIM_SETTLE;
    attacker->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    call_sub_8011450(self);
    attacker->DirectionFlip = call_battle_checkEmergeDirectionFlip_ai_attackRushForward(self);
    call_battleObject_refreshSpriteAndArm_800F2C6_ai_attackRushForward(self);

    /* Effect at the attacker's coordinates, raised in Z. Each coordinate is read
     * as the whole 32-bit fixed-point word, fraction and integer part. */
    u32 x = *(u32 *)&attacker->X;
    u32 y = *(u32 *)&attacker->Y;
    u32 z = *(u32 *)&attacker->Z;
    u32 effect = call_spawn_t1_0x0_EffectObject_ai_attackRushForward(x, y, z + (0x14 << 16), 3).effectObject;
    G(ObjectHeader, effect)->Flags |= OBJECT_FLAG_PAUSE_UPDATE;

    call_object_clearFlag_ai_attackRushForward(0x80111C40, self);
    call_object_clearFlag2_ai_attackRushForward(0x10, self);
    attacker->AIType = 0;
    dismiss_related_object2(self);

    u32 statByte = call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackRushForward(0x2C, self).statValue;
    call_battle_dispatchDetachRelatedObject_8011384_ai_attackRushForward(statByte, self);

    /* Map the stats byte to the new value: 0..10 -> 0, 11..17 -> 11, 18+ -> 12. */
    u32 newForm = 0;
    if ((s32)statByte > 0xA)
        newForm = ((s32)statByte <= 0x11) ? 0xB : 0xC;

    /* Reload the sprite for the new value. */
    call_chip_class_lookup_800FC9E_result_ai_attackRushForward sprite = call_chip_class_lookup_800FC9E_ai_attackRushForward(0, newForm);
    call_sprite_load_ai_attackRushForward(0x80, sprite.spriteCategory, sprite.spriteIndex, self);
    call_sprite_loadAnimationData_ai_attackRushForward(self);
    call_sprite_hasShadow_ai_attackRushForward(self);
    call_object_setAnimation_ai_attackRushForward(0, self);
    call_sprite_setAnimation_ai_attackRushForward(attacker->CurAnim, self);
    call_sprite_loadAnimationData_ai_attackRushForward(self);
    call_sprite_setFlip_ai_attackRushForward(call_object_getFlip_ai_attackRushForward(self).flip, self);
    call_sprite_forceWhitePalette_ai_attackRushForward(self);

    call_SetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackRushForward(0x2C, newForm, self);
    call_battle_setObjectTextId_8015B22_ai_attackRushForward(newForm, self);
    u32 alliance = attacker->Alliance;
    u32 turnOpenArg = call_battle_setPlayerNaviStatsField0E_8015BEC_ai_attackRushForward(alliance, 0x80).turnOpenArg;
    /* 1 = still running; the attack vars go along as held by this attack */
    u32 modeArg = call_battle_beginTurnOpenProcess_80144C0_ai_attackRushForward(turnOpenArg, self, 1, attackVarsAddr).modeArg;
    call_ai_resetAIState_ai_attackRushForward(self);
    u32 modeByte = call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackRushForward(0x2C, self).statValue;
    call_dispatchMode_8011268_ai_attackRushForward(modeByte, modeArg, self);
    dismiss_related_object2(self);

    call_battleObject_computeAIStepForwardDeltaX_8018856_result_ai_attackRushForward step =
        call_battleObject_computeAIStepForwardDeltaX_8018856_ai_attackRushForward(3, self);
    call_battleObject_setCustomGaugeBarAnimate_801DC06_ai_attackRushForward(step.deltaX, 0 - step.gaugeParam, self);
    call_object_clearInvulnerableTime_ai_attackRushForward(self);
    attacker->RelatedObject1Ptr = 0;
    u32 aiData = attacker->AIDataPtr;
    G(AIData, aiData)->TempAttackObjectPtr = 0;
    call_object_clearCollisionRegion_ai_attackRushForward(self);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    attackVars->AttackElement = AI_ATTACK_ELEMENT_DEFAULT;
    return self;
}

/* Rush-forward attack step. Returns 1 while the attack is running, 0 when it has ended.
 * The attacking object is handed back through attackerOut. */
static u32 attack_rush_forward(u32 self, u32 *attackerOut) {
    u32 attackVarsAddr = G(BattleObject, self)->AIDataPtr + 0xA0; /* attack vars inside the AI data */
    AIAttackVars *attackVars = G(AIAttackVars, attackVarsAddr);
    u32 attacker = self;

    call_sprite_forceWhitePalette_ai_attackRushForward(self);

    /* AttackElement doubles as the phase: 0 until the arrival has been processed. */
    if (attackVars->AttackElement == 0)
        attacker = rush_forward_arrive(self, attackVarsAddr);
    *attackerOut = attacker;

    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0)
        return 1;

    /* Recovery over: restore the attacker's normal state. */
    call_ClearAIDataUnk0x48Flag_ai_attackRushForward(0x240800, self);
    u32 related = G(BattleObject, self)->RelatedObject2Ptr;
    if (related != 0)
        G(BattleObject, related)->Param3 = 0;
    call_battle_clearFlags_ai_attackRushForward(4);
    call_object_setCollisionRegion(1, self);
    *(u16 *)&attackVars->HitElement = 0; /* clears HitElement and AttackElement together */
    return 0;
}

Next ai_attackRushForward(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;   /* preserved registers: some callees take arguments in r4 */
    u32 attacker;
    R0 = attack_rush_forward(R5, &attacker);
    R4 = savedR4;
    R5 = attacker;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackEmergeSetNaviStatsFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 address; bool overflow; } call_GetBattleNaviStatsAddr_result_ai_attackEmergeSetNaviStatsFlag;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_ai_attackEmergeSetNaviStatsFlag call_GetBattleNaviStatsAddr_ai_attackEmergeSetNaviStatsFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_ai_attackEmergeSetNaviStatsFlag){ R0, OVERFLOW_FLAG() };
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode_ai_attackEmergeSetNaviStatsFlag(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 value, extra_first, extra_second; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackEmergeSetNaviStatsFlag;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackEmergeSetNaviStatsFlag call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackEmergeSetNaviStatsFlag(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_ai_attackEmergeSetNaviStatsFlag){ R0, R1, R6 };
}

u32 ai_clear_counter_hit_chain_flag(u32 battle_object_addr);
/* generated wrapper: ai_clearCounterHitChainFlag calls its typed function ai_clear_counter_hit_chain_flag directly (C values, no guest registers) */
static inline void call_ai_clearCounterHitChainFlag_ai_attackEmergeSetNaviStatsFlag(u32 battle_object_addr) {
    ai_clear_counter_hit_chain_flag(battle_object_addr);
}

void set_poison_damage_per_tick(u32 battle_object);
/* generated wrapper: battle_setPoisonDamagePerTick calls its typed function set_poison_damage_per_tick directly (C values, no guest registers) */
static inline void call_battle_setPoisonDamagePerTick(u32 battle_object) {
    set_poison_damage_per_tick(battle_object);
}

/* Run as an attack emerges: set the NaviStats mood for the object's alliance, then,
 * outside battle mode 1, apply a follow-up that depends on NaviStats byte 0x2C. */
void attack_emerge_set_navi_stats_flag(u32 object) {
    u32 alliance = G(BattleObject, object)->Alliance;
    u32 navi_stats = call_GetBattleNaviStatsAddr_ai_attackEmergeSetNaviStatsFlag(alliance).address;

    G(NaviStats, navi_stats)->Mood = 0x80;

    if (call_GetBattleMode_ai_attackEmergeSetNaviStatsFlag() == 1)
        return;

    s32 stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_ai_attackEmergeSetNaviStatsFlag(0x2C, object).value;
    if (stat < 0xB)
        return;

    if (stat <= 0x16)
        call_ai_clearCounterHitChainFlag_ai_attackEmergeSetNaviStatsFlag(object);      /* values 0x0B..0x16 */
    else
        call_battle_setPoisonDamagePerTick(object);    /* values above 0x16 */
}

/* ai_attackEmergeSetNaviStatsFlag(r5 = battle object); r4-r6 are left as on entry */
Next ai_attackEmergeSetNaviStatsFlag(void) {
    u32 object = R5;
    attack_emerge_set_navi_stats_flag(object);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearStatusAndTimers_80158FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_sub_80158FA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r2; } call_object_clearFlag2_result_sub_80158FA;
/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_sub_80158FA call_object_clearFlag2_sub_80158FA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_sub_80158FA){ R2 };
}

typedef struct { u32 r3; } call_ClearAIDataUnk0x48Flag_result_sub_80158FA;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_sub_80158FA call_ClearAIDataUnk0x48Flag_sub_80158FA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_sub_80158FA){ R3 };
}

/* Bitfields passed to the flag-clearing helpers when a battle object is reset. */
#define OBJ_FLAGS_CLEAR_A     0x80111C40u   /* object_clearFlag bitfield */
#define OBJ_FLAG_CLEAR_B      0x10u         /* object_clearFlag2 bitfield */
#define AI_DATA_FLAGS_CLEAR   0x200800u     /* ClearAIDataUnk0x48Flag bitfield */

/* Reset a battle object's AI type, AI flags and collision hit/stun timers. */
static void reset_object_ai_and_timers(BattleObject *obj) {
    call_object_clearFlag_sub_80158FA(OBJ_FLAGS_CLEAR_A, (u32)(uintptr_t)obj);
    call_object_clearFlag2_sub_80158FA(OBJ_FLAG_CLEAR_B, (u32)(uintptr_t)obj);
    obj->AIType = 0;
    call_ClearAIDataUnk0x48Flag_sub_80158FA(AI_DATA_FLAGS_CLEAR, (u32)(uintptr_t)obj);

    /* Load the collision data pointer after the calls above, as the original does. */
    CollisionData *collision = G(CollisionData, obj->CollisionDataPtr);
    collision->HitStunTimer = 0;
    collision->HitInvulTimer = 0;
    collision->StatusEffectTimer1 = 0;
    collision->Unk_58 = 0;
    collision->StunSubTimer = 0;
}

/* battleObject_clearStatusAndTimers_80158FA(r5 = battle object) -> no results */
Next battleObject_clearStatusAndTimers_80158FA(void) {
    reset_object_ai_and_timers(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8015940 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 player_object, leftover_first, leftover_second, leftover_third; } call_battle_preUpdateAndGetPlayerObject_80103EC_result;
/* register form: generated wrapper: battle_preUpdateAndGetPlayerObject_80103EC has no typed C interface yet */
static inline call_battle_preUpdateAndGetPlayerObject_80103EC_result call_battle_preUpdateAndGetPlayerObject_80103EC(void) {
    GUEST_CALL(battle_preUpdateAndGetPlayerObject_80103EC);
    return (call_battle_preUpdateAndGetPlayerObject_80103EC_result){ R0, R4, R5, R6 };
}

/* Mark the two battle player slots as empty, then store the player object
 * returned by battle_preUpdateAndGetPlayerObject_80103EC. */
void update_player_object_slot(void) {
    enum { PLAYER_SLOT_EMPTY = 0xFF };

    byte_203CED0.unk_00 = PLAYER_SLOT_EMPTY;
    dword_203CED4 = PLAYER_SLOT_EMPTY;
    u32 player_object = call_battle_preUpdateAndGetPlayerObject_80103EC().player_object;
    byte_203CED8 = player_object;
}

/* sub_8015940(): no register outputs. */
Next sub_8015940(void) {
    update_player_object_slot();
    RETURN_TO_CALLER();
}

/* ── storeRequestBytes_8015952 ── */
/* Record three bytes of request state at byte_203CED0 (offsets 0, 1 and 3; the
 * byte at offset 2 is left untouched). */
void store_request_bytes(u32 value0, u32 value1, u32 value2) {
    byte_203CED0.unk_00 = value0;
    byte_203CED0.unk_01 = value1;
    byte_203CED0.unk_03 = value2;
}

/* storeRequestBytes_8015952(r0, r1, r2 = bytes to store) -> nothing */
Next storeRequestBytes_8015952(void) {
    store_request_bytes(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_ai_getActorInfo_801595E ── */
/* Actor info records are 16 bytes each, laid out from unk_203A980.
 * Each record is read as AIData: the actor type and the version variant.
 * The AI index is loaded by the original but callers ignore it, so it is not
 * read. */
#define ACTOR_INFO_RECORD_SIZE 0x10

typedef struct {
    u32 actor_type;
    u32 version_variant;
} ActorInfoBytes;

/* Returns the actor type and version variant held in an actor info record. */
static ActorInfoBytes battle_ai_actor_info_bytes(const AIData *record) {
    ActorInfoBytes info;
    info.actor_type = record->ActorType;
    info.version_variant = record->VersionVariant;
    return info;
}

/* battle_ai_getActorInfo_801595E(actor index in R0) -> actor type in R0, version variant in R3 */
Next battle_ai_getActorInfo_801595E(void) {
    ActorInfoBytes info = battle_ai_actor_info_bytes(
        G(AIData, A_unk_203A980 + R0 * ACTOR_INFO_RECORD_SIZE));
    R0 = info.actor_type;
    R3 = info.version_variant;
    RETURN_TO_CALLER();
}

/* ── battle_clearAIFlag4000_801596E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Flag bit that battle_clearAIFlag4000_801596E clears from an AI object's data. */
enum { AI_FLAG_CLEAR_MASK = 0x4000 };

typedef struct { u32 new_flags, extra_result; } call_SetAIData_Unk_44_Flag_result;
/* register form: generated wrapper: SetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_SetAIData_Unk_44_Flag_result call_SetAIData_Unk_44_Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetAIData_Unk_44_Flag);
    return (call_SetAIData_Unk_44_Flag_result){ R1, R3 };
}

/* If the AI object is non-null, clear AI_FLAG_CLEAR_MASK in its AI data by calling
 * SetAIData_Unk_44_Flag(AI_FLAG_CLEAR_MASK, object); otherwise do nothing.
 *
 * The caller's value is handed back unchanged, because the original restores the
 * caller's saved value on return, and the callee leaves the object argument intact. */
static u32 clear_ai_flag(u32 object, u32 caller_value) {
    if (object != 0)
        call_SetAIData_Unk_44_Flag(AI_FLAG_CLEAR_MASK, object);
    return caller_value;
}

/* battle_clearAIFlag4000_801596E(r0 = AI object pointer) -> r3, r5 preserved */
Next battle_clearAIFlag4000_801596E(void) {
    u32 object = R0;
    u32 caller_value = R5;
    R5 = clear_ai_flag(object, caller_value);
    RETURN_TO_CALLER();
}

/* ── battleObject_checkAIUnk0x48Flag0x80_801597C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 ai_flags, ai_data; } call_GetAIDataUnk0x48Flag_result_battleObject_checkAIUnk0x48Flag0x80_801597C;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result_battleObject_checkAIUnk0x48Flag0x80_801597C call_GetAIDataUnk0x48Flag_battleObject_checkAIUnk0x48Flag0x80_801597C(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result_battleObject_checkAIUnk0x48Flag0x80_801597C){ R0, R3 };
}

/* Flag bit tested on the AI data word returned by GetAIDataUnk0x48Flag. */
#define AI_UNK0X48_FLAG_80 0x80

/* Result for both outputs: 1 if the flag bit is set, else 0.
 * For a null object, primary is the null pointer and secondary is the entry value. */
typedef struct {
    u32 primary;
    u32 secondary;
} ai_flag_check_result;

static ai_flag_check_result check_ai_unk0x48_flag0x80(u32 battle_object, u32 entry_value) {
    ai_flag_check_result out;

    /* Null-safe: no object, so no flag, and the second value is left unchanged. */
    if (battle_object == 0) {
        out.primary = battle_object;
        out.secondary = entry_value;
        return out;
    }

    {
        u32 ai_flags = call_GetAIDataUnk0x48Flag_battleObject_checkAIUnk0x48Flag0x80_801597C(battle_object).ai_flags;
        u32 has_flag = (ai_flags & AI_UNK0X48_FLAG_80) != 0;
        out.primary = has_flag;
        out.secondary = has_flag;
    }
    return out;
}

/* battleObject_checkAIUnk0x48Flag0x80_801597C(r0 = battle object) -> r0, r2 */
Next battleObject_checkAIUnk0x48Flag0x80_801597C(void) {
    u32 entry_r5 = R5;
    ai_flag_check_result res = check_ai_unk0x48_flag0x80(R0, R2);
    R0 = res.primary;
    R2 = res.secondary;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_raiseAiFlag40IfPresent_8015994 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 new_ai_flags; /* the object's AI flags after the OR */
    u32 other_result; /* the second result word; the caller does not use it */
} call_SetAIData_Unk_44_Flag_result_sub_8015994;

/* register form: generated wrapper: SetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_SetAIData_Unk_44_Flag_result_sub_8015994 call_SetAIData_Unk_44_Flag_sub_8015994(u32 flag_bits, u32 object) {
    R0 = flag_bits;
    R5 = object;
    GUEST_CALL(SetAIData_Unk_44_Flag);
    return (call_SetAIData_Unk_44_Flag_result_sub_8015994){ R1, R3 };
}

/* AI flag raised on a battle object when it is present (flag bit 0x40). */
enum { AI_FLAG_OBJECT_PRESENT = 0x40 };

/* Raise flag 0x40 in the object's AI data (field Unk_44), if there is an object. */
static void set_ai_flag_40_if_present(u32 object) {
    if (object != 0)
        call_SetAIData_Unk_44_Flag_sub_8015994(AI_FLAG_OBJECT_PRESENT, object);
}

/* battle_raiseAiFlag40IfPresent_8015994(r0 = battle object or 0); r5 is preserved, r3 is left as
 * SetAIData_Unk_44_Flag leaves it */
Next battle_raiseAiFlag40IfPresent_8015994(void) {
    u32 saved_r5 = R5;
    set_ai_flag_40_if_present(R0);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_isObjectInSpecialAiState_80159A2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flags_word, ai_data_ptr; } call_GetAIDataUnk0x48Flag_result_battle_isObjectInSpecialAiState_80159A2;
/* register form: generated wrapper: GetAIDataUnk0x48Flag has no typed C interface yet */
static inline call_GetAIDataUnk0x48Flag_result_battle_isObjectInSpecialAiState_80159A2 call_GetAIDataUnk0x48Flag_battle_isObjectInSpecialAiState_80159A2(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIDataUnk0x48Flag);
    return (call_GetAIDataUnk0x48Flag_result_battle_isObjectInSpecialAiState_80159A2){ R0, R3 };
}

typedef struct { u32 flag, ai_data_ptr; } call_GetAIData_Unk_44_Flag_result;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result call_GetAIData_Unk_44_Flag(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result){ R0, R3 };
}

#define AI_FLAG_48_SPECIAL 0x100
#define AI_FLAG_44_SPECIAL 0x40

/* Returns 1 if the battle object's AI data has either "special state" flag set,
 * else 0. A null object is never in a special state. */
static u32 is_object_in_special_ai_state(u32 object) {
    call_GetAIDataUnk0x48Flag_result_battle_isObjectInSpecialAiState_80159A2 ai_flags_48;
    call_GetAIData_Unk_44_Flag_result ai_flags_44;

    if (object == 0)
        return 0;

    ai_flags_48 = call_GetAIDataUnk0x48Flag_battle_isObjectInSpecialAiState_80159A2(object);
    if (ai_flags_48.flags_word & AI_FLAG_48_SPECIAL)
        return 1;

    ai_flags_44 = call_GetAIData_Unk_44_Flag(object);
    if (ai_flags_44.flag & AI_FLAG_44_SPECIAL)
        return 1;

    return 0;
}

/* battle_isObjectInSpecialAiState_80159A2(r0 = battle object or null) -> r0 */
Next battle_isObjectInSpecialAiState_80159A2(void) {
    u32 caller_r5 = R5;   /* the AI flag getters take the object in r5 */
    R0 = is_object_in_special_ai_state(R0);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── canBattleObjectBeastOut_80159C6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode_canBattleObjectBeastOut_80159C6(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_canBattleObjectBeastOut_80159C6;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_canBattleObjectBeastOut_80159C6 call_GetBattleNaviStatsByte_AllianceFromBattleObject_canBattleObjectBeastOut_80159C6(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_canBattleObjectBeastOut_80159C6){ R0, R1, R6 };
}

typedef struct { u32 r3; } call_ai_clearCounterHitChainFlag_result;
/* register form: generated wrapper: ai_clearCounterHitChainFlag has no typed C interface yet */
static inline call_ai_clearCounterHitChainFlag_result call_ai_clearCounterHitChainFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearCounterHitChainFlag);
    return (call_ai_clearCounterHitChainFlag_result){ R3 };
}

/* canBattleObjectBeastOut_80159C6 (080159C6-08015A16).
 * Returns 1 if the battle object may Beast Out now, else 0.
 * Leaves the battle object's BeastOut lockout timer at 2 when it proceeds
 * past the lockout check (non-crossover battles only). */
static u32 can_battle_object_beast_out(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    if (battle_object_addr == 0)
        return 0;

    /* Outside crossover battles, consume the lockout and check the counter. */
    if (call_GetBattleMode_canBattleObjectBeastOut_80159C6() != 1) {
        AIData *ai_data = G(AIData, battle_object->AIDataPtr);

        if (ai_data->BeastOutLockoutTimer != 0)
            return 0;
        ai_data->BeastOutLockoutTimer = 2;

        if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_canBattleObjectBeastOut_80159C6(
                oNaviStats_BeastOutCounter, battle_object_addr).r0 != 0)
            return 0;

        call_ai_clearCounterHitChainFlag(battle_object_addr);
    }

    /* The transformation value must be in the signed range [0x0B, 0x18]. */
    s32 transformation = call_GetBattleNaviStatsByte_AllianceFromBattleObject_canBattleObjectBeastOut_80159C6(
        oNaviStats_Transformation, battle_object_addr).r0;
    if (transformation < 0xB || transformation > 0x18)
        return 0;

    /* Crossover battles always allow it; otherwise the counter must be zero. */
    if (call_GetBattleMode_canBattleObjectBeastOut_80159C6() == 1)
        return 1;
    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_canBattleObjectBeastOut_80159C6(
            oNaviStats_BeastOutCounter, battle_object_addr).r0 != 0)
        return 0;
    return 1;
}

/* r0 = battle object; returns 0 or 1 in r0 with NZ set from it.
 * r5 and r6 are saved on entry and restored on exit, matching the original's
 * push/pop. r3 is left as the ai_clearCounterHitChainFlag call leaves it. */
Next canBattleObjectBeastOut_80159C6(void) {
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    R0 = can_battle_object_beast_out(R0);
    R5 = saved_r5;
    R6 = saved_r6;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_TickAIDataTimer0f_8015A16 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_TickAIDataTimer0f_8015A16;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_TickAIDataTimer0f_8015A16 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_TickAIDataTimer0f_8015A16(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_TickAIDataTimer0f_8015A16){ R0, R1, R6 };
}

/* Ticks down a battle object's beast-out lockout timer. Does nothing if the object is
 * null, if GetBattleNaviStatsByte_AllianceFromBattleObject(0x29) returns nonzero, or if
 * the timer is 0xFF (permanent lockout) or already 0. Returns the timer byte when it was
 * read, otherwise the caller's r2 unchanged. */
static u32 tick_beast_out_lockout(u32 battle_object_addr, u32 r2_entry) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    if (battle_object_addr == 0)
        return r2_entry;

    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_TickAIDataTimer0f_8015A16 alliance =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_TickAIDataTimer0f_8015A16(0x29, battle_object_addr);
    if (alliance.r0 != 0)
        return r2_entry;

    AIData *ai_data = G(AIData, battle_object->AIDataPtr);
    u32 timer = ai_data->BeastOutLockoutTimer;
    if (timer == 0xFF || timer == 0)
        return timer;

    timer -= 1;
    ai_data->BeastOutLockoutTimer = timer;
    return timer;
}

/* battle_TickAIDataTimer0f_8015A16(r0 = battle object, r2 = r2 on entry) -> r2, r5 preserved */
Next battle_TickAIDataTimer0f_8015A16(void) {
    u32 saved_r5 = R5;   /* the callee wrapper overwrites r5; the original restores it on return */
    R2 = tick_beast_out_lockout(R0, R2);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_tickNaviCountdownTimer_8015A38 ── */
/* Navi stat-byte indices (Get/SetBattleNaviStatsByte_AllianceFromBattleObject). */
enum {
    NAVI_STAT_0x17 = 0x17, /* navi state: 0x0B and 0x0C pause the countdown */
    NAVI_STAT_0x21 = 0x21, /* the countdown timer itself */
    NAVI_STAT_0x29 = 0x29, /* gate flag: must be clear for the countdown to run */
    NAVI_STAT_0x2C = 0x2C, /* status kind: must be 0x0B..0x18 for it to run */
};

/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which
 * has no typed C interface yet. It takes the battle object in r5 (the original parks it there
 * with "mov r5, r0" and never reloads it), r1 is the stat index, and r0 carries no argument of
 * its own -- the original simply leaves the previous call's result there, so we pass that
 * leftover through. r7 is 0 at every call in the original ("mov r7, #0" up top). */
static u32 get_navi_stat_byte(u32 battleObject, u32 r0_prev, u32 statIndex) {
    u32 savedR5 = R5, savedR7 = R7;
    R0 = r0_prev;
    R1 = statIndex;
    R5 = battleObject; /* the object lives in r5 for this callee */
    R7 = 0;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    R5 = savedR5;
    R7 = savedR7;
    return R0;
}

/* register form: calls SetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which
 * has no typed C interface yet; same r5-object convention as the getter, new value in r2, and
 * the getter's last result still sitting in r0. */
static void set_navi_stat_byte(u32 battleObject, u32 r0_prev, u32 statIndex, u32 value) {
    u32 savedR5 = R5, savedR7 = R7;
    R0 = r0_prev;
    R1 = statIndex;
    R2 = value;
    R5 = battleObject;
    R7 = 0;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    R5 = savedR5;
    R7 = savedR7;
}

/* Tick the navi's stat-0x21 countdown down by one, but only while it may run: the gate flag
 * (stat 0x29) is clear, the navi state (stat 0x17) is neither 0x0B nor 0x0C, and the status
 * kind (stat 0x2C) is in 0x0B..0x18.  A NULL battle object, or an already-empty timer, does
 * nothing.  Always answers 0 (the original returns its zeroed r7). */
static u32 tick_navi_stat_0x21_countdown(u32 battleObject) {
    if (battleObject == 0)
        return 0;

    /* The original never reloads r0 between the stat calls, so each call sees the previous
     * call's result there; thread it along to keep every call bit-identical. */
    u32 r0_prev = battleObject; /* r0 still holds the object for the first read */

    r0_prev = get_navi_stat_byte(battleObject, r0_prev, NAVI_STAT_0x29);
    if (r0_prev != 0)
        return 0; /* gate flag set: countdown paused */

    u32 state = get_navi_stat_byte(battleObject, r0_prev, NAVI_STAT_0x17);
    if (state == 0x0B || state == 0x0C)
        return 0; /* these navi states pause the countdown */

    u32 kind = get_navi_stat_byte(battleObject, state, NAVI_STAT_0x2C);
    if (kind < 0x0B || kind > 0x18)
        return 0; /* only this status-kind range ticks */

    u32 timer = get_navi_stat_byte(battleObject, kind, NAVI_STAT_0x21);
    if (timer != 0)
        set_navi_stat_byte(battleObject, timer, NAVI_STAT_0x21, timer - 1);

    return 0;
}

/* battle_tickNaviCountdownTimer_8015A38(r0 = battle object) -> r0 = 0.
 * r2 keeps whatever the last stat call left behind; r5/r6/r7 are preserved. */
Next battle_tickNaviCountdownTimer_8015A38(void) {
    R0 = tick_navi_stat_0x21_countdown(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_findPanelTwoAhead_8015B00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 front_direction; } call_object_getFrontDirection_result;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result call_object_getFrontDirection(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result){ R0 };
}

typedef struct {
    u32 matches;                 /* 1 if the panel has the required flags and none of the forbidden ones */
    u32 scratch_a, scratch_b, scratch_c, scratch_d;   /* values the check leaves behind; unused here */
    bool carry, overflow;
} call_object_checkPanelParameters_result_sub_8015B00;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_8015B00 call_object_checkPanelParameters_sub_8015B00(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_8015B00){ R0, R2, R3, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel flag masks passed to object_checkPanelParameters */
#define TWO_AHEAD_REQUIRED_PANEL_FLAGS  0x10000
#define TWO_AHEAD_FORBIDDEN_PANEL_FLAGS 0x0F800000

typedef struct {
    u32 panel_x;    /* X of the checked panel, or 0 if it failed the check */
    u32 panel_y;
} PanelTwoAhead;

/* Check the panel two columns in front of the object, in its own row,
 * against the required/forbidden panel flags. */
static PanelTwoAhead find_panel_two_ahead(BattleObject *object, u32 object_addr) {
    u32 front_direction = call_object_getFrontDirection(object_addr).front_direction;
    u32 x = front_direction + front_direction + object->PanelX;
    u32 y = object->PanelY;

    bool panel_ok = call_object_checkPanelParameters_sub_8015B00(
        x, y, TWO_AHEAD_REQUIRED_PANEL_FLAGS, TWO_AHEAD_FORBIDDEN_PANEL_FLAGS).matches != 0;

    PanelTwoAhead result;
    result.panel_x = panel_ok ? x : 0;
    result.panel_y = y;
    return result;
}

/* battleObject_findPanelTwoAhead_8015B00(battle object) -> panel X (0 if rejected), panel Y.
 * The flags are left as the panel check set them. */
Next battleObject_findPanelTwoAhead_8015B00(void) {
    PanelTwoAhead panel = find_panel_two_ahead(G(BattleObject, R5), R5);
    R0 = panel.panel_x;
    R1 = panel.panel_y;
    RETURN_TO_CALLER();
}

/* ── battle_setObjectTextId_8015B22 ── */
/* Object name ids are text ids plus 0x1AB. Text id 0 selects the default name 0x1A0. */
#define DEFAULT_NAME_ID        0x1A0
#define TEXT_ID_NAME_OFFSET    0x1AB

/* Stores the name id for a battle object's text id (the original's r0 = text id, r5 = object). */
void set_object_text_id(u32 battleObject_addr, u32 textId) {
    BattleObject *battleObject = G(BattleObject, battleObject_addr);
    u16 nameId;
    if (textId == 0)
        nameId = DEFAULT_NAME_ID;
    else
        nameId = textId + TEXT_ID_NAME_OFFSET;
    battleObject->NameID = nameId;
}

/* battle_setObjectTextId_8015B22(r0 = text id, r5 = battle object); no results, r1 is clobbered. */
Next battle_setObjectTextId_8015B22(void) {
    set_object_text_id(R5, R0);
    RETURN_TO_CALLER();
}

/* ── callPossiblyGetBattleEmotion_8015B54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_possiblyGetBattleEmotion_8015B64_result;
/* register form: generated wrapper: possiblyGetBattleEmotion_8015B64 has no typed C interface yet */
static inline call_possiblyGetBattleEmotion_8015B64_result call_possiblyGetBattleEmotion_8015B64(u32 r0) {
    R0 = r0;
    GUEST_CALL(possiblyGetBattleEmotion_8015B64);
    return (call_possiblyGetBattleEmotion_8015B64_result){ R0, R1, R2, R3, R4, R5, R6 };
}

/* Forwards the alliance flag to possiblyGetBattleEmotion_8015B64. That callee
 * leaves its results (r0-r6) in the guest registers, so nothing is computed here. */
void forward_battle_emotion(u32 alliance) {
    call_possiblyGetBattleEmotion_8015B64(alliance);
}

/* callPossiblyGetBattleEmotion_8015B54(r0 = alliance) -> r0..r6 as left by the callee */
Next callPossiblyGetBattleEmotion_8015B54(void) {
    forward_battle_emotion(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerEmotionPriorityThunk_8015B5C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_sub_8015BA8_result;
/* register form: generated wrapper: battle_getPlayerEmotionPriority has no typed C interface yet */
static inline call_sub_8015BA8_result call_sub_8015BA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getPlayerEmotionPriority);
    return (call_sub_8015BA8_result){ R0, R1, R2, R3, R4, R5, R6 };
}

/* battle_getPlayerEmotionPriorityThunk_8015B5C is nothing but a tail call: it forwards r0 (r10 is untouched)
 * to battle_getPlayerEmotionPriority and lets its results stand as its own. The wrapper call
 * already leaves r4-r6 holding the callee's outputs, so only r0-r3 need
 * to be written here. */

/* Forwarding body: run battle_getPlayerEmotionPriority with the incoming argument. */
static call_sub_8015BA8_result sub_8015B5C_forward(u32 arg)
{
    return call_sub_8015BA8(arg);
}

/* battle_getPlayerEmotionPriorityThunk_8015B5C(r0 = argument, r10 = context) -> r0-r6 from battle_getPlayerEmotionPriority */
Next battle_getPlayerEmotionPriorityThunk_8015B5C(void)
{
    call_sub_8015BA8_result res = sub_8015B5C_forward(R0);

    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── possiblyGetBattleEmotion_8015B64 ── */
/* register form: calls GetBattleNaviStatsAddr outside this file, which has no typed C interface yet */
static u32 get_battle_navi_stats_addr(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return R0;
}

/* register form: calls battle_findPlayer outside this file, which has no typed C interface yet */
static u32 battle_find_player(u32 alliance) {
    R0 = alliance;
    GUEST_CALL(battle_findPlayer);
    return R0;
}

/* Everything the caller consumes: the chosen emotion plus the NaviStats fields
 * it reads alongside it. The carry-out pair lets the adapter reproduce the
 * original's C flag without branching (see read_battle_emotion). */
struct BattleEmotion {
    u32 emotion;         /* r0: 0..5 picked from AI state and mood */
    u32 transformation;  /* r1: NaviStats.Transformation */
    u32 mood;            /* r2: NaviStats.Mood */
    u32 beastOutCounter; /* r3: NaviStats.BeastOutCounter */
    u32 carryOne;        /* SET_FLAGS_CMP(carryOne, carryZero) -> the original's C */
    u32 carryZero;
};

/* Decide the player's battle emotion: Beast Out / anger / chip-related AI
 * flags override the mood-based default, and mood 0 always reports "normal".
 *
 * The C flag out mirrors which of the original's comparisons was the last one
 * executed. The only unconditional flag setter is the "adds r5, r0, #0" behind
 * "mov r5, player", which clears C; the TSTs leave C alone; each CMP sets it
 * to "no borrow". So C ends up 1 exactly when a CMP ran and the final
 * CMP mood,#0xFF didn't see mood below 0xFF. */
static struct BattleEmotion read_battle_emotion(u32 alliance) {
    NaviStats *stats = G(NaviStats, get_battle_navi_stats_addr(alliance));
    BattleObject *player = G(BattleObject, battle_find_player(alliance));
    AIData *ai = G(AIData, player->AIDataPtr);

    u32 transformation = stats->Transformation;
    u32 mood = stats->Mood;

    u32 emotion;
    u32 carry;
    u32 unk36 = ai->PoisonDamagePerTick;
    if (unk36 != 0) {
        /* Branch taken right after the first TST: no CMP ever ran, so C is
         * still the 0 left by "adds r5, r0, #0". */
        emotion = 5;
        carry = 0;
    } else if (mood == 0) {
        emotion = 5;
        carry = 1;          /* last CMP: mood, #0 */
    } else if (ai->Anger != 0) {
        emotion = 3;
        carry = 1;          /* last CMP: mood, #0 (mood != 0); TST leaves C */
    } else if (ai->CounterHitChainFlag != 0) {
        emotion = 1;
        carry = 1;
    } else if (mood == 0xFF) {
        emotion = 2;
        carry = 1;          /* last CMP: mood, #0xFF — equal, no borrow */
    } else {
        emotion = 0;
        carry = 0;          /* last CMP: mood, #0xFF — mood < 0xFF borrows */
    }

    struct BattleEmotion res;
    res.emotion = emotion;
    res.transformation = transformation;
    res.mood = mood;
    res.beastOutCounter = stats->BeastOutCounter;
    res.carryOne = carry;
    res.carryZero = 1 - carry;   /* CMP x, 1-x yields C = x and V = 0 */
    return res;
}

/* possiblyGetBattleEmotion_8015B64(r0 = alliance) ->
 *   c: set unless the decision fell through to "emotion 0" or bailed out on
 *      AIData.Unk_36 before any CMP, v: always clear,
 *   r0 = emotion, r1 = transformation, r2 = mood, r3 = beast out counter
 *   (r4-r6 preserved) */
Next possiblyGetBattleEmotion_8015B64(void) {
    struct BattleEmotion res = read_battle_emotion(R0);
    R0 = res.emotion;
    R1 = res.transformation;
    R2 = res.mood;
    R3 = res.beastOutCounter;
    SET_FLAGS_CMP(res.carryOne, res.carryZero);
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerEmotionPriority ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_navi_stats_addr(u32 index);
/* generated wrapper: GetBattleNaviStats2034A60Addr calls its typed function battle_navi_stats_addr directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStats2034A60Addr(u32 index) {
    return battle_navi_stats_addr(index);
}

typedef struct { u32 r0, r6; } call_battle_findPlayer_result_battle_getPlayerEmotionPriority;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battle_getPlayerEmotionPriority call_battle_findPlayer_battle_getPlayerEmotionPriority(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_getPlayerEmotionPriority){ R0, R6 };
}

/* battle_getPlayerEmotionPriority (0x08015BA8): emotion priority for the player
 * on the given alliance. Returns 5 by default, then 3, 1, 2 or 0 depending on
 * the player's AI data. The state bytes at +0x2C, +0x0E and +0x21 are returned
 * in r1..r3, and r4..r6 are restored to their entry values as the original's
 * pop does. */

typedef struct {
    u32 priority;     /* r0 */
    u32 field_2c;     /* r1: byte at state+0x2C */
    u32 field_0e;     /* r2: byte at state+0x0E */
    u32 field_21;     /* r3: byte at state+0x21 */
    u32 saved_r4;     /* r4: entry value, restored by the original's pop */
    u32 saved_r5;     /* r5: entry value, restored by the original's pop */
    u32 saved_r6;     /* r6: entry value, restored by the original's pop */
} EmotionPriorityResult;

static EmotionPriorityResult player_emotion_priority(u32 alliance, u32 entry_r4,
                                                     u32 entry_r5, u32 entry_r6) {
    EmotionPriorityResult out;

    /* The state pointer comes from GetBattleNaviStats. The original keeps it
     * in r6 across the battle_findPlayer call, so that call's r6 is not used. */
    u32 state = call_GetBattleNaviStats2034A60Addr(alliance);
    u32 object = call_battle_findPlayer_battle_getPlayerEmotionPriority(alliance).r0;
    u32 ai_data = LD32(object + oBattleObject_AIDataPtr);

    out.field_2c = LD8(state + 0x2C);
    out.field_0e = LD8(state + 0x0E);
    out.field_21 = LD8(state + 0x21);

    out.saved_r4 = entry_r4;
    out.saved_r5 = entry_r5;
    out.saved_r6 = entry_r6;

    /* Default priority, lowered or raised by the AI data flags. */
    out.priority = 5;
    if (LD16(ai_data + oAIData_PoisonDamagePerTick) != 0 && out.field_0e != 0) {
        out.priority = 3;
        if (LD16(ai_data + oAIData_Anger) == 0) {
            out.priority = 1;
            if (LD16(ai_data + oAIData_CounterHitChainFlag) != 0) {
                out.priority = 2;
                if (out.field_0e != 0xFF)
                    out.priority = 0;
            }
        }
    }
    return out;
}

/* battle_getPlayerEmotionPriority: r0 = alliance, r4..r6 preserved
 * -> r0 priority, r1, r2, r3, r4..r6 unchanged */
Next battle_getPlayerEmotionPriority(void) {
    EmotionPriorityResult res = player_emotion_priority(R0, R4, R5, R6);
    R0 = res.priority;
    R1 = res.field_2c;
    R2 = res.field_0e;
    R3 = res.field_21;
    R4 = res.saved_r4, R5 = res.saved_r5, R6 = res.saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_setPlayerNaviStatsField0E_8015BEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r4, r6; } call_battle_findPlayer_result_battle_setPlayerNaviStatsField0E_8015BEC;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battle_setPlayerNaviStatsField0E_8015BEC call_battle_findPlayer_battle_setPlayerNaviStatsField0E_8015BEC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_setPlayerNaviStatsField0E_8015BEC){ R0, R1, R2, R4, R6 };
}

typedef struct { u32 r0; bool z, n, c, v; } call_battle_aiAIDataUnk32IsZero_801445C_result;
/* register form: generated wrapper: battle_aiAIDataUnk32IsZero_801445C has no typed C interface yet */
static inline call_battle_aiAIDataUnk32IsZero_801445C_result call_battle_aiAIDataUnk32IsZero_801445C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_aiAIDataUnk32IsZero_801445C);
    return (call_battle_aiAIDataUnk32IsZero_801445C_result){ R0, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; bool z, n, c, v; } call_battle_checkAIDataUnk36IsNonZero_8014490_result;
/* register form: generated wrapper: battle_checkAIDataUnk36IsNonZero_8014490 has no typed C interface yet */
static inline call_battle_checkAIDataUnk36IsNonZero_8014490_result call_battle_checkAIDataUnk36IsNonZero_8014490(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_checkAIDataUnk36IsNonZero_8014490);
    return (call_battle_checkAIDataUnk36IsNonZero_8014490_result){ R0, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; bool z, n, c, v; } call_GetBattleNaviStatsAddr_result_battle_setPlayerNaviStatsField0E_8015BEC;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_battle_setPlayerNaviStatsField0E_8015BEC call_GetBattleNaviStatsAddr_battle_setPlayerNaviStatsField0E_8015BEC(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_battle_setPlayerNaviStatsField0E_8015BEC){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for SET_FLAGS_CMP(lhs, rhs), which sets N, Z, C, V from lhs - rhs. */
typedef struct {
    u32 lhs;
    u32 rhs;
} CmpOperands;

/* Result of the function: r0, the flags the original leaves behind, and the
 * registers the original restores from its push/pop (r4, r5, r6). */
typedef struct {
    u32 r0;
    CmpOperands flags;
    u32 r4;
    u32 r5;
    u32 r6;
} NaviFieldResult;

/* Returns CMP operands that reproduce the given N, Z, C, V.
 * Combinations that no subtraction can produce (N=0 C=0 V=1, and N=C=V=1) fall
 * back to 0 - 0 and are not expected on real paths. */
static CmpOperands cmp_operands_for_flags(bool z, bool n, bool c, bool v) {
    CmpOperands op;
    if (z) {                                   /* 0 - 0: Z=1 N=0 C=1 V=0 */
        op.lhs = 0;
        op.rhs = 0;
    } else if (n) {
        if (!c && !v) {                        /* N=1 only */
            op.lhs = 0; op.rhs = 1;
        } else if (c && !v) {                  /* N=1 C=1 */
            op.lhs = 0x80000001u; op.rhs = 1;
        } else if (!c && v) {                  /* N=1 V=1 */
            op.lhs = 1; op.rhs = 0x80000000u;
        } else {
            op.lhs = 0; op.rhs = 0;            /* unreachable */
        }
    } else {
        if (!c && !v) {                        /* all clear */
            op.lhs = 0; op.rhs = 0x80000001u;
        } else if (c && !v) {                  /* C=1 only */
            op.lhs = 1; op.rhs = 0;
        } else if (c && v) {                   /* C=1 V=1 */
            op.lhs = 0x80000000u; op.rhs = 1;
        } else {
            op.lhs = 0; op.rhs = 0;            /* unreachable */
        }
    }
    return op;
}

/* Records a callee's r0 and flags as this function's outcome. */
static void set_callee_outcome(NaviFieldResult *res, u32 r0, bool z, bool n, bool c, bool v) {
    res->r0 = r0;
    res->flags = cmp_operands_for_flags(z, n, c, v);
}

/* Sets the navi stats byte at offset 0xE for the player on the given side,
 * but only if that player exists and is not busy with AI data.
 * The original restores r4, r5 and r6 from its stack on every path, so the
 * entry values are passed in and returned unchanged. */
static NaviFieldResult set_player_navi_field_0e(u32 alliance, u32 value,
                                                u32 entry_r4, u32 entry_r5, u32 entry_r6) {
    NaviFieldResult res;
    u32 player;
    call_battle_aiAIDataUnk32IsZero_801445C_result ai;
    call_battle_checkAIDataUnk36IsNonZero_8014490_result check;
    call_GetBattleNaviStatsAddr_result_battle_setPlayerNaviStatsField0E_8015BEC navi;

    res.r4 = entry_r4;
    res.r5 = entry_r5;
    res.r6 = entry_r6;

    player = call_battle_findPlayer_battle_setPlayerNaviStatsField0E_8015BEC(alliance).r0;
    if (player == 0) {
        /* cmp r0, #0 is the last flag-setting instruction on this path */
        res.r0 = player;
        res.flags.lhs = player;
        res.flags.rhs = 0;
        return res;
    }

    ai = call_battle_aiAIDataUnk32IsZero_801445C(player);
    if (!ai.z) {
        set_callee_outcome(&res, ai.r0, ai.z, ai.n, ai.c, ai.v);
        return res;
    }

    check = call_battle_checkAIDataUnk36IsNonZero_8014490(player);
    if (!check.z) {
        set_callee_outcome(&res, check.r0, check.z, check.n, check.c, check.v);
        return res;
    }

    navi = call_GetBattleNaviStatsAddr_battle_setPlayerNaviStatsField0E_8015BEC(alliance);
    ST8(navi.r0 + 0xE, value);
    set_callee_outcome(&res, navi.r0, navi.z, navi.n, navi.c, navi.v);
    return res;
}

/* battle_setPlayerNaviStatsField0E_8015BEC(r0 = alliance, r1 = value) -> r0, flags */
Next battle_setPlayerNaviStatsField0E_8015BEC(void) {
    NaviFieldResult res = set_player_navi_field_0e(R0, R1, R4, R5, R6);
    R0 = res.r0;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    SET_FLAGS_CMP(res.flags.lhs, res.flags.rhs);
    RETURN_TO_CALLER();
}

/* ── navi_DecreaseMood_8015C12 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool c, v; } call_GetBattleNaviStatsAddr_result_navi_DecreaseMood_8015C12;
/* register form: generated wrapper: GetBattleNaviStatsAddr has no typed C interface yet */
static inline call_GetBattleNaviStatsAddr_result_navi_DecreaseMood_8015C12 call_GetBattleNaviStatsAddr_navi_DecreaseMood_8015C12(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetBattleNaviStatsAddr);
    return (call_GetBattleNaviStatsAddr_result_navi_DecreaseMood_8015C12){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* navi_DecreaseMood_8015C12: 08015C12-08015C2C THUMB, bn6f asm00_2.s:16612.
 * Lowers the mood of the battle navi on the given side by `amount`. Mood is
 * left alone when it is already 0, and it never drops below 1 otherwise. */
void decrease_navi_mood(u32 alliance, u32 amount) {
    u32 stats = call_GetBattleNaviStatsAddr_navi_DecreaseMood_8015C12(alliance).r0;
    u8 mood = G(NaviStats, stats)->Mood;

    if (mood == 0)
        return;

    /* The original compares the full 32-bit difference as a signed value. */
    u32 new_mood = mood - amount;
    if ((s32)new_mood < 1)
        new_mood = 1;

    G(NaviStats, stats)->Mood = new_mood;
}

/* navi_DecreaseMood_8015C12(r0 = alliance, r1 = amount) -> no results */
Next navi_DecreaseMood_8015C12(void) {
    decrease_navi_mood(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sub_8015C2C ── */
/* Value the stub returns. Its meaning in the game is not known yet; the symbols database
 * only records that the routine always returns 128. */
#define STUB_RETURN_VALUE 0x80

/* sub_8015C2C: returns a fixed value to its caller.
 * The original's push {lr} / pop {pc} is only the return mechanism, so it is not reproduced. */
u32 get_constant_0x80(void) {
    return STUB_RETURN_VALUE;
}

/* sub_8015C2C(-> r0 = 0x80) */
Next sub_8015C2C(void) {
    R0 = get_constant_0x80();
    RETURN_TO_CALLER();
}

/* ── ZeroAllNaviStatsMood ── */
/* Number of NAVI stat entries (NAVI indices 0..6). */
#define NAVI_STATS_COUNT 7

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result; } call_SetNaviStatsByte_result;
/* register form: generated wrapper: SetNaviStatsByte has no typed C interface yet */
static inline call_SetNaviStatsByte_result call_SetNaviStatsByte(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetNaviStatsByte);
    return (call_SetNaviStatsByte_result){ R3 };
}

/* Clear the Mood byte of all seven NAVI stat entries (indices 0..6).
 * SetNaviStatsByte takes the byte's offset within a NaviStats record, so the
 * offset comes from the struct definition rather than a separate constant.
 * Note: SetNaviStatsByte still receives a field offset as a number. Removing
 * that needs its wrapper to take a field reference, which is an ABI change. */
static void zero_all_navi_mood_stats(void) {
    for (u32 navi = 0; navi < NAVI_STATS_COUNT; navi++)
        call_SetNaviStatsByte(navi, offsetof(NaviStats, Mood), 0);
}

/* ZeroAllNaviStatsMood: no register inputs beyond lr. The outputs r2/r3 are left
 * by the last SetNaviStatsByte call, so the adapter writes no result registers. */
Next ZeroAllNaviStatsMood(void) {
    zero_all_navi_mood_stats();
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomAllianceFilteredPanel_8015C48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r6; bool c, v; } call_object_getPanelsExceptCurrentFiltered_result_sub_8015C48;
/* register form: generated wrapper: object_getPanelsExceptCurrentFiltered has no typed C interface yet */
static inline call_object_getPanelsExceptCurrentFiltered_result_sub_8015C48 call_object_getPanelsExceptCurrentFiltered_sub_8015C48(u32 r2, u32 r3, u32 r5, u32 r7) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_getPanelsExceptCurrentFiltered);
    return (call_object_getPanelsExceptCurrentFiltered_result_sub_8015C48){ R0, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_8015C48;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_8015C48 call_GetPositiveSignedRNG_sub_8015C48(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_8015C48){ R0, R2, R3, R7 };
}

#define PANEL_BUFFER_SIZE 0x18
#define SAVED_REGS_SIZE_sub_8015C48   8   /* room taken by the original's push {r7,lr} */

typedef struct {
    u32 x;
    u32 y;
    /* operands of an addition that yields the original's final N, Z, C and V flags */
    u32 flagsLhs;
    u32 flagsRhs;
} PickedPanel_sub_8015C48;

/* BIOS Div: returns number / divisor */
static u32 bios_div(u32 number, u32 divisor) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = number;
    R1 = divisor;
    swi_call(6);
    return R0;
}

/* Pick a random panel, other than the object's current one, that passes the filter for its alliance.
 * Falls back to the object's current panel if none qualifies. */
/* register form: the panel list is a stack buffer whose guest address is passed to the callee in r7 */
static PickedPanel_sub_8015C48 pickRandomPanel(u32 object) {
    PickedPanel_sub_8015C48 picked;
    u32 savedR7 = R7;

    SP -= SAVED_REGS_SIZE_sub_8015C48 + PANEL_BUFFER_SIZE;
    u32 panelList = SP;

    /* required and forbidden panel flags, one pair per alliance */
    u32 filter = A_byte_8015C84 + (LD8(object + oBattleObject_Alliance) << 3);
    call_object_getPanelsExceptCurrentFiltered_result_sub_8015C48 search =
        call_object_getPanelsExceptCurrentFiltered_sub_8015C48(LD32(filter), LD32(filter + 4), object, panelList);
    u32 count = search.r0;

    if (count != 0) {
        R7 = count;   /* the original holds the count in r7 across the RNG call */
        u32 random = call_GetPositiveSignedRNG_sub_8015C48().r0;
        u32 index = random - bios_div(random, count) * count;   /* random % count */

        /* each entry packs the panel as (y << 4) | x */
        u32 panel = LD8(panelList + index);
        picked.x = panel & 7;
        picked.y = panel >> 4;

        /* N/Z from x, C and V clear */
        picked.flagsLhs = picked.x;
        picked.flagsRhs = 0;
    } else {
        picked.x = LD8(object + oBattleObject_PanelX);
        picked.y = LD8(object + oBattleObject_PanelY);

        /* Z set, C and V as the panel search left them */
        if (!search.c) {
            picked.flagsLhs = 0;
            picked.flagsRhs = 0;
        } else if (!search.v) {
            picked.flagsLhs = 0xFFFFFFFF;
            picked.flagsRhs = 1;
        } else {
            picked.flagsLhs = 0x80000000;
            picked.flagsRhs = 0x80000000;
        }
    }

    SP += SAVED_REGS_SIZE_sub_8015C48 + PANEL_BUFFER_SIZE;
    R7 = savedR7;
    return picked;
}

/* battle_pickRandomAllianceFilteredPanel_8015C48(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_pickRandomAllianceFilteredPanel_8015C48(void) {
    PickedPanel_sub_8015C48 picked = pickRandomPanel(R5);
    R0 = picked.x;
    R1 = picked.y;
    SET_FLAGS_ADD(picked.flagsLhs, picked.flagsRhs);
    RETURN_TO_CALLER();
}

/* ── sub_8015C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 entry_count;   /* number of panels collected into the list */
    u32 scan_cursor;   /* left behind by the callee; meaning not known */
    u32 scan_limit;    /* left behind by the callee; meaning not known */
    u32 scan_tag;      /* left behind by the callee; meaning not known */
    u32 scan_saved;    /* left behind by the callee; meaning not known */
    bool c, v;
} call_object_getPanelsExceptCurrentFiltered_result;
/* register form: generated wrapper: object_getPanelsExceptCurrentFiltered has no typed C interface yet */
static inline call_object_getPanelsExceptCurrentFiltered_result call_object_getPanelsExceptCurrentFiltered(u32 r2, u32 r3, u32 r5, u32 r7) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(object_getPanelsExceptCurrentFiltered);
    return (call_object_getPanelsExceptCurrentFiltered_result){ R0, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 positive_seed;   /* new RNG seed with the sign bit cleared */
    u32 rng_scratch_a;   /* left behind by the callee */
    u32 rng_scratch_b;   /* left behind by the callee */
    u32 rng_scratch_c;   /* left behind by the callee */
} call_GetPositiveSignedRNG_result_sub_8015C94;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_8015C94 call_GetPositiveSignedRNG_sub_8015C94(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_8015C94){ R0, R2, R3, R7 };
}

/* sub_8015C94: 08015C94-08015CC0 THUMB, bn6f asm00_2.s:16701
 *
 * Picks a panel for the object at r5. If object_getPanelsExceptCurrentFiltered
 * finds candidates, one is chosen at random and its panel nibble is returned.
 * Otherwise the object's own PanelX/PanelY are returned.
 *
 * Flags: C and V are set first with SET_FLAGS_CMP, using operands that give
 * the required carry and overflow. N and Z are then set with SET_FLAGS_NZ,
 * which leaves C and V alone, as THUMB TST/MOVS/ANDS do.
 */

/* Panel-entry byte layout: low 3 bits hold the panel X, high nibble the panel Y. */
enum { PANEL_X_MASK = 0x7 };

/* Operand values for carry/overflow setup: the most negative and most positive 32-bit patterns. */
static const u32 INT32_MIN_BITS = 0x80000000u;
static const u32 INT32_MAX_BITS = 0x7fffffffu;

typedef struct {
    u32 a;
    u32 b;
} cmp_operands;

typedef struct {
    u32 panel_x;        /* list path: panel X from the picked byte; fallback: PanelX */
    u32 panel_y;        /* list path: panel Y from the picked byte; fallback: PanelY */
    u32 aux_value;      /* list path: abs(quotient) from Div; fallback: value left by the scan */
    cmp_operands cmp;   /* SET_FLAGS_CMP operands that give the required C and V */
    u32 nz_src;         /* value N and Z are set from: picked byte on list path, 0 otherwise */
} panel_result;

/* Operands for SET_FLAGS_CMP(a, b) whose subtraction a - b leaves C = c and V = v. */
static cmp_operands carry_overflow_operands(bool c, bool v) {
    cmp_operands p;
    if (c && v) {
        p.a = INT32_MIN_BITS; p.b = 1;
    } else if (c) {
        p.a = 1; p.b = 0;
    } else if (v) {
        p.a = INT32_MAX_BITS; p.b = INT32_MIN_BITS;
    } else {
        p.a = 0; p.b = 1;
    }
    return p;
}

/* register form: the candidate list lives in a 0x20-byte stack reservation (the
 * original's push slot plus the 0x18-byte buffer), and its guest address is
 * passed to object_getPanelsExceptCurrentFiltered. That wrapper takes r7 as the
 * buffer pointer and clobbers it, so the caller's r7 is saved here and restored
 * before returning. SP is restored to its entry value too. */
static panel_result pick_panel_from_list(u32 attr_mask_a, u32 attr_mask_b, BattleObject *obj) {
    u32 saved_list_reg = R7;    /* register form: caller's r7 (restored below) */
    SP -= 0x20;                 /* register form: reserve the list buffer */
    u32 list_buf = SP;          /* register form: buffer guest address */

    call_object_getPanelsExceptCurrentFiltered_result found =
        call_object_getPanelsExceptCurrentFiltered(attr_mask_a, attr_mask_b, (u32)(uintptr_t)obj, list_buf);

    panel_result out;
    if (found.entry_count == 0) {
        /* No other panel to pick: fall back to the object's own panel.
         * Testing the count for zero leaves N=0, Z=1; C and V stay as the callee left them. */
        out.panel_x = obj->PanelX;
        out.panel_y = obj->PanelY;
        out.aux_value = found.scan_limit;
        out.cmp = carry_overflow_operands(found.c, found.v);
        out.nz_src = 0;
    } else {
        /* Pick a random index in [0, count) with the signed Div semantics of BIOS SWI 6 */
        u32 count = found.entry_count;
        call_GetPositiveSignedRNG_result_sub_8015C94 rng = call_GetPositiveSignedRNG_sub_8015C94();
        s32 quotient = (s32)rng.positive_seed / (s32)count;
        s32 remainder = (s32)rng.positive_seed % (s32)count;
        if (quotient < 0)
            quotient = -quotient;

        u32 entry = LD8(list_buf + (u32)remainder);
        out.panel_x = entry & PANEL_X_MASK;
        out.panel_y = entry >> 4;
        out.aux_value = (u32)quotient;
        /* The original's final flag setter is the masked lsr: C = 0, V = 0
         * (the mov before the Div clears V), N = 0 since the value is 0..7. */
        out.cmp = carry_overflow_operands(false, false);
        out.nz_src = out.panel_x;
    }

    R7 = saved_list_reg;        /* register form: restore caller's r7 */
    SP += 0x20;                 /* register form: release the list buffer */
    return out;
}

Next sub_8015C94(void) {
    panel_result res = pick_panel_from_list(R2, R3, G(BattleObject, R5));
    R0 = res.panel_x;
    R1 = res.panel_y;
    R3 = res.aux_value;
    SET_FLAGS_CMP(res.cmp.a, res.cmp.b);   /* sets C and V (N and Z are overwritten next) */
    SET_FLAGS_NZ(res.nz_src);              /* sets N and Z */
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelAlongRow ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_object_getAllianceDirection_result_battle_pickRandomPanelAlongRow;
/* register form: generated wrapper: object_getAllianceDirection has no typed C interface yet */
static inline call_object_getAllianceDirection_result_battle_pickRandomPanelAlongRow call_object_getAllianceDirection_battle_pickRandomPanelAlongRow(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_getAllianceDirection);
    return (call_object_getAllianceDirection_result_battle_pickRandomPanelAlongRow){ R0 };
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelParameters_result;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result call_object_getPanelParameters(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result){ R0, R2, R3 };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result_battle_pickRandomPanelAlongRow;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_battle_pickRandomPanelAlongRow call_object_checkPanelParameters_battle_pickRandomPanelAlongRow(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_battle_pickRandomPanelAlongRow){ R0, R2, R3, R4, R5 };
}

typedef struct { u32 r0, r1; } call_object_isValidPanel_result;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result call_object_isValidPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result){ R0, R1 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_battle_pickRandomPanelAlongRow;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_battle_pickRandomPanelAlongRow call_GetPositiveSignedRNG_battle_pickRandomPanelAlongRow(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_battle_pickRandomPanelAlongRow){ R0, R2, R3, R7 };
}

typedef struct {
    u32 x; /* r0: chosen panel X, or 0 if no panel qualified */
    u32 y; /* r1: chosen panel Y (leftover scan value if no panel qualified) */
} PickedPanel;

#define ROW_CANDIDATE_MAX 8

/* Scan panel row y, starting one step from startX and moving against the object's
 * facing direction. Panels owned by the side selected through byte_8015D78 are
 * counted. While exactly `ownedToSkip` of them have been passed, every panel that
 * satisfies the parameter filter is a candidate; the scan stops at the next owned
 * panel or at the edge of the field. One candidate is then picked at random. */
static PickedPanel pick_random_panel_along_row(u32 startX, u32 y, u32 requiredFlags,
                                               u32 forbiddenFlags, s32 ownedToSkip, u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u8 candidates[ROW_CANDIDATE_MAX]; /* packed as x | (y << 4) */
    u32 candidateCount = 0;
    s32 ownedCount = 0;
    PickedPanel result;

    u32 step = 0 - call_object_getAllianceDirection_battle_pickRandomPanelAlongRow(obj->Alliance).r0;
    u32 x = startX + step;
    u32 ownerMask = LD32(A_byte_8015D78 + ((u32)obj->Alliance << 2));

    for (;;) {
        call_object_getPanelParameters_result panelInfo = call_object_getPanelParameters(x, y);
        if (panelInfo.r0 & ownerMask) {
            ownedCount++;
            if (ownedCount > ownedToSkip) {
                result.y = ownedToSkip;
                break;
            }
        }

        if (ownedCount == ownedToSkip) {
            call_object_checkPanelParameters_result_battle_pickRandomPanelAlongRow match;
            match = call_object_checkPanelParameters_battle_pickRandomPanelAlongRow(x, y, requiredFlags, forbiddenFlags);
            if (match.r0 != 0) {
                candidates[candidateCount] = x | (y << 4);
                candidateCount++;
            }
        }

        x += step;
        call_object_isValidPanel_result valid = call_object_isValidPanel(x, y);
        if (valid.r0 == 0) {
            result.y = valid.r1;
            break;
        }
    }

    result.x = candidateCount;
    if (candidateCount != 0) {
        call_GetPositiveSignedRNG_result_battle_pickRandomPanelAlongRow rng = call_GetPositiveSignedRNG_battle_pickRandomPanelAlongRow();
        u32 panel = candidates[(s32)rng.r0 % (s32)candidateCount];
        result.x = panel & 7;
        result.y = panel >> 4;
    }
    return result;
}

/* battle_pickRandomPanelAlongRow(r0 = X, r1 = Y, r2 = required panel flags,
 * r3 = forbidden panel flags, r4 = owned panels to skip, r5 = battle object)
 * -> r0 = X, r1 = Y */
Next battle_pickRandomPanelAlongRow(void) {
    PickedPanel picked = pick_random_panel_along_row(R0, R1, R2, R3, (s32)R4, R5);
    R0 = picked.x;
    R1 = picked.y;
    RETURN_TO_CALLER();
}

/* ── panelFlagCheck_8015D80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 direction; } call_object_getEnemyDirection_result;
/* register form: generated wrapper: object_getEnemyDirection has no typed C interface yet */
static inline call_object_getEnemyDirection_result call_object_getEnemyDirection(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getEnemyDirection);
    return (call_object_getEnemyDirection_result){ R0 };
}

typedef struct { u32 accepted, panelY, panelArg2, panelArg3, tablePtr, objectPtr; } call_object_checkPanelParameters_result_panelFlagCheck_8015D80;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_panelFlagCheck_8015D80 call_object_checkPanelParameters_panelFlagCheck_8015D80(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_panelFlagCheck_8015D80){ R0, R1, R2, R3, R4, R5 };
}

typedef struct { u32 randomValue, scratchA, scratchB, savedCounter; bool overflow; } call_GetPositiveSignedRNG_result_panelFlagCheck_8015D80;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_panelFlagCheck_8015D80 call_GetPositiveSignedRNG_panelFlagCheck_8015D80(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_panelFlagCheck_8015D80){ R0, R2, R3, R7, OVERFLOW_FLAG() };
}

/* panelFlagCheck_8015D80 (bn6f 0x08015D80): walk a table of (dx, dy) signed byte
 * pairs ending at a terminator. Each offset is scaled by the enemy's direction (dx only),
 * added to the panel position, and kept if object_checkPanelParameters accepts it.
 * One accepted entry is picked at random with the RNG modulo the count, and its
 * low 3 bits become the result, with the high nibble as y.
 *
 * Notes:
 *   - When no entry is accepted, the second result and the quotient keep whatever
 *     the last callee left. The adapter selects those via keepMask instead of branching.
 *   - Flags: the empty case reproduces N0 Z1 C1 V0 (from the loop's final compare),
 *     and the picked case reproduces N0 Z(bits==0) C0 with V=0.
 *     Known gap: the original leaves V as the RNG call's V. If that is
 *     ever 1, this port differs, because no flag-setting macro can produce N0 C0 V1.
 *   - The packed-entry buffer mirrors the 24 bytes the original keeps below its
 *     locals; tables longer than that are not supported. */

enum {
    PANEL_TABLE_END = 0x7F,        /* terminator of the relative panel table */
    PANEL_TABLE_ENTRY_SIZE = 2,    /* one (dx, dy) pair of signed bytes */
    MAX_PACKED_ENTRIES = 24,       /* size of the accepted-panel buffer */
    PACKED_BITS_MASK = 7           /* low bits of the picked entry returned as the result */
};

typedef struct {
    u32 resultBits;   /* result: low 3 bits of the picked entry, or 0 */
    u32 pickedY;      /* y nibble of the picked entry */
    u32 quotient;     /* |quotient| of random value / count */
    u32 keepMask;     /* all-ones: write pickedY/quotient from this struct; zero: keep callee leftovers */
    u32 flagA;        /* SET_FLAGS_ADD operands that reproduce the original N/Z/C/V */
    u32 flagB;
} PanelFlagResult;

static PanelFlagResult panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3,
                                        const s8 *table, u32 enemy_object) {
    PanelFlagResult result;
    u32 direction = call_object_getEnemyDirection(enemy_object).direction;
    u8 packed[MAX_PACKED_ENTRIES];
    u32 count = 0;
    const s8 *entry = table;

    while (entry[0] != PANEL_TABLE_END) {
        s32 dx = entry[0];          /* relative x offset */
        s32 dy = entry[1];          /* relative y offset */
        u32 x = dx * direction + panel_x;
        u32 y = dy + panel_y;

        if (call_object_checkPanelParameters_panelFlagCheck_8015D80(x, y, arg2, arg3).accepted != 0)
            packed[count++] = x | (y << 4);

        entry += PANEL_TABLE_ENTRY_SIZE;
    }

    if (count == 0) {
        /* Nothing accepted: result 0, the rest stays as the callees left it. */
        result.resultBits = 0;
        result.pickedY = 0;
        result.quotient = 0;
        result.keepMask = 0;
        result.flagA = ~0u;          /* ADD(-1, 1): N0 Z1 C1 V0 */
        result.flagB = 1;
        return result;
    }

    /* Pick one accepted entry: index = random % count, quotient magnitude is returned. */
    {
        u32 roll = call_GetPositiveSignedRNG_panelFlagCheck_8015D80().randomValue;
        s32 quotient = (s32)roll / (s32)count;
        s32 remainder = (s32)roll % (s32)count;
        u8 picked = packed[remainder];

        result.resultBits = picked & PACKED_BITS_MASK;
        result.pickedY = picked >> 4;
        result.quotient = quotient < 0 ? -quotient : quotient;
        result.keepMask = ~0u;
        result.flagA = result.resultBits;    /* ADD(bits, 0): N0 Z(bits==0) C0 V0 */
        result.flagB = 0;
        return result;
    }
}

/* panelFlagCheck_8015D80(panel x, panel y, arg2, arg3, table, enemy object) -> result bits */
Next panelFlagCheck_8015D80(void) {
    PanelFlagResult res = panel_flag_check(R0, R1, R2, R3, G(s8, R4), R5);
    u32 leftR1 = R1;   /* left by the last callee; used when nothing was accepted */
    u32 leftR3 = R3;

    R0 = res.resultBits;
    R1 = (res.pickedY & res.keepMask) | (leftR1 & ~res.keepMask);
    R3 = (res.quotient & res.keepMask) | (leftR3 & ~res.keepMask);
    SET_FLAGS_ADD(res.flagA, res.flagB);
    RETURN_TO_CALLER();
}

/* ── GetRandomRelativePanelFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 panel_x, panel_y, required_flags, forbidden_flags, scratch; bool z, n, c, v; } call__GetRandomRelativePanelFiltered_result;
/* register form: generated wrapper: _GetRandomRelativePanelFiltered has no typed C interface yet */
static inline call__GetRandomRelativePanelFiltered_result call__GetRandomRelativePanelFiltered(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(_GetRandomRelativePanelFiltered);
    return (call__GetRandomRelativePanelFiltered_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* GetRandomRelativePanelFiltered (0x08015E46)
 *
 * Picks a random panel relative to the given one.  The caller names a list of
 * candidate panel offsets by index; the list is looked up in
 * PanelOffsetListsPointerTable and handed to the filtered picker.  The
 * caller's list index survives the call, while the picker's results and
 * condition flags pass straight through to the caller. */

/* Look up the offset list and run the filtered picker on it.  The picker's
 * results are already where the caller expects them, so nothing is returned. */
static void pick_random_panel_from_offset_list(u32 panel_x, u32 panel_y,
                                               u32 required_flags, u32 forbidden_flags,
                                               u32 list_index, u32 direction)
{
    u32 offset_list = PanelOffsetListsPointerTable[list_index];
    call__GetRandomRelativePanelFiltered(panel_x, panel_y, required_flags, forbidden_flags,
                                         offset_list, direction);
}

Next GetRandomRelativePanelFiltered(void) {
    u32 caller_r4 = R4;
    pick_random_panel_from_offset_list(R0, R1, R2, R3, R4, R6);
    R4 = caller_r4;    /* the original pops r4 back off the stack on the way out */
    RETURN_TO_CALLER();
}

/* ── _GetRandomRelativePanelFiltered ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 direction; } call_object_getAllianceDirection_result;
/* register form: generated wrapper: object_getAllianceDirection has no typed C interface yet */
static inline call_object_getAllianceDirection_result call_object_getAllianceDirection(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_getAllianceDirection);
    return (call_object_getAllianceDirection_result){ R0 };
}

typedef struct { u32 matched, left_y, left_clear_params, left_list, left_extra; } call_object_checkPanelParameters_result;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result call_object_checkPanelParameters(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result){ R0, R1, R3, R4, R5 };
}

typedef struct { u32 value, left_first, left_second; } call_GetPositiveSignedRNG_result;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result call_GetPositiveSignedRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result){ R0, R2, R3 };
}

/* Entries of the list are (dx, dy) signed byte pairs, ended by 0x7F. */
#define RELATIVE_PANEL_LIST_END 0x7F
#define RELATIVE_PANEL_ENTRY_BYTES 2

/* A matching panel is packed into one byte: y in the high nibble, x in the low bits. */
#define PACKED_PANEL_X_MASK 0x7
#define PACKED_PANEL_Y_SHIFT 4

/* Word indices of the scratch values in the frame on the guest stack.
 * The byte buffer of matching panels starts at the base of the frame. */
#define FRAME_PANEL_X       7
#define FRAME_PANEL_Y       8
#define FRAME_SET_PARAMS    9
#define FRAME_CLEAR_PARAMS  10
#define FRAME_DIRECTION     11
#define FRAME_REL_PANEL_X   12
#define FRAME_REL_PANEL_Y   13

/* Size of the frame, including the room for the values the original saves on entry. */
#define FRAME_BYTES 0x44

/* What the picker leaves for its caller. The match count also sets the flags:
 * the original's last flag-setting instruction is a move of the count. */
typedef struct {
    u32 panel_x;       /* picked panel x, or the count (zero) if nothing matched */
    u32 panel_y;       /* picked panel y, or what the last panel check left */
    u32 match_count;
    u32 abs_quotient;  /* |RNG / count|, or what the last panel check left */
} RelativePanelResult;

/* Check every panel in the list, mirrored to the alliance's facing direction,
 * and pick one of the matching panels at random. */
static RelativePanelResult pick_random_relative_panel(u32 panel_x, u32 panel_y, u32 set_params,
                                                      u32 clear_params, const s8 *offsets,
                                                      u32 alliance, u32 *frame) {
    u8 *matches = (u8 *)frame;
    u32 match_count = 0;
    /* Values the last panel check leaves behind, returned when nothing matched. */
    u32 left_y = panel_y;
    u32 left_clear_params = clear_params;

    /* Scratch copies the original leaves on the guest stack. */
    frame[FRAME_PANEL_X] = panel_x;
    frame[FRAME_PANEL_Y] = panel_y;
    frame[FRAME_SET_PARAMS] = set_params;
    frame[FRAME_CLEAR_PARAMS] = clear_params;

    u32 direction = call_object_getAllianceDirection(alliance).direction;   /* +1 or -1 */
    frame[FRAME_DIRECTION] = direction;

    s32 dx = offsets[0];
    while (dx != RELATIVE_PANEL_LIST_END) {
        s32 dy = offsets[1];
        u32 rel_x = panel_x + dx * direction;
        u32 rel_y = panel_y + dy;
        frame[FRAME_REL_PANEL_X] = rel_x;
        frame[FRAME_REL_PANEL_Y] = rel_y;

        call_object_checkPanelParameters_result check =
            call_object_checkPanelParameters(rel_x, rel_y, set_params, clear_params);
        left_y = check.left_y;
        left_clear_params = check.left_clear_params;

        if (check.matched != 0) {
            matches[match_count] = (rel_y << PACKED_PANEL_Y_SHIFT) | rel_x;
            match_count++;
        }

        offsets += RELATIVE_PANEL_ENTRY_BYTES;
        dx = offsets[0];
    }

    if (match_count == 0) {
        RelativePanelResult none;
        none.panel_x = match_count;
        none.panel_y = left_y;
        none.match_count = match_count;
        none.abs_quotient = left_clear_params;
        return none;
    }

    /* Pick one match: RNG divided by the count, as the BIOS Div does it
     * (quotient and remainder truncate toward zero). */
    s32 rng = call_GetPositiveSignedRNG().value;
    s32 quotient = rng / (s32)match_count;
    s32 remainder = rng % (s32)match_count;

    u32 packed = matches[remainder];

    RelativePanelResult picked;
    picked.panel_x = packed & PACKED_PANEL_X_MASK;
    picked.panel_y = packed >> PACKED_PANEL_Y_SHIFT;
    picked.match_count = match_count;
    picked.abs_quotient = quotient < 0 ? -quotient : quotient;
    return picked;
}

/* sub_8015E58(r0 = panel x, r1 = panel y, r2 = set params, r3 = clear params, r4 = list, r6 = alliance) */
Next _GetRandomRelativePanelFiltered(void) {
    /* register form: the original keeps its scratch frame on the guest stack, so the
     * frame is placed at SP - FRAME_BYTES during the call and SP is restored after it. */
    RelativePanelResult res = pick_random_relative_panel(R0, R1, R2, R3, G(const s8, R4), R6,
                                                         G(u32, (SP -= FRAME_BYTES)));
    SP += FRAME_BYTES;
    R0 = res.panel_x;
    R1 = res.panel_y;
    R2 = res.match_count;
    R3 = res.abs_quotient;
    SET_FLAGS_ADD(res.match_count, 0);
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomOpposingPanel_8016004 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r4, r5, r6; } call_sub_801632C_result;
/* register form: generated wrapper: sub_801632C has no typed C interface yet */
static inline call_sub_801632C_result call_sub_801632C(u32 r0, u32 r7) {
    R0 = r0;
    R7 = r7;
    GUEST_CALL(sub_801632C);
    return (call_sub_801632C_result){ R0, R1, R2, R4, R5, R6 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result_sub_8016004;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_8016004 call_GetPositiveSignedRNG_sub_8016004(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_8016004){ R0, R2, R3, R7 };
}

#define PANEL_LIST_SIZE 0x18
#define PANEL_FRAME_SIZE (PANEL_LIST_SIZE + 8)  /* list + the original's pushed r7/lr */

typedef struct {
    u32 x;      /* panel column, or 0 if the list was empty */
    u32 y;      /* panel row */
    u32 side;   /* opponent/own side value derived from the column */
    u32 notPast;/* 1 if the object's column is >= the chosen column */
} RandomPanel;

/* Pick a random panel from the list sub_801632C builds for the opposing alliance.
 * Each list byte is a packed panel: column in bits 0-2, row in the high nibble.
 * With an empty list, x is 0 and y/side are whatever the list builder left behind. */
static RandomPanel pick_random_panel(u32 obj_addr, u32 listAddr, u32 notPastIn) {
    BattleObject *obj = G(BattleObject, obj_addr);
    RandomPanel result;
    call_sub_801632C_result list =
        call_sub_801632C(obj->Alliance ^ 1, listAddr);
    u32 count = list.r0;

    result.x = count;
    result.y = list.r1;
    result.side = list.r2;
    result.notPast = notPastIn;
    if (count == 0)
        return result;

    u32 index = (s32)call_GetPositiveSignedRNG_sub_8016004().r0 % (s32)count;
    u32 panel = LD8(listAddr + index);
    result.x = panel & 7;
    result.y = panel >> 4;
    result.notPast = obj->PanelX >= result.x;
    result.side = obj->Alliance ^ result.notPast;
    return result;
}

/* battle_pickRandomOpposingPanel_8016004(r5 = battle object) -> r0 = panel x (0 if none), r1 = panel y, r2, r3 */
/* register form: the panel list is a stack buffer whose guest address is passed to
 * sub_801632C, and r7 (used to pass it) must be restored. */
Next battle_pickRandomOpposingPanel_8016004(void) {
    u32 savedR7 = R7;
    u32 savedSp = SP;
    SP -= PANEL_FRAME_SIZE;
    RandomPanel panel = pick_random_panel(R5, SP, R3);
    SP = savedSp;
    R0 = panel.x, R1 = panel.y, R2 = panel.side, R3 = panel.notPast;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_801632C ── */
enum { OBJECT_LIST_SLOTS = 4 };

typedef struct {
    u32 count;      /* number of positions written to the output buffer */
    u32 slotsSeen;  /* loop index at exit (left in r1) */
    u32 lastPanelY; /* left in r2: Y of the last object found, else the table address */
} PanelList;

/* Write the packed panel position (x | y << 4) of every object present in one of
 * the battle state's 4-slot object lists to `out`, with no gaps.
 * `list` selects the list through the offset table at byte_801636C. */
static PanelList collect_object_panels(u32 list, u32 out, u32 toolkit_addr) {
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    BattleState *battleState = G(BattleState, toolkit->BattleStatePtr);
    u32 objectList = (uintptr_t)battleState + LD32(A_byte_801636C + list * 4);
    PanelList result;
    u32 slot;

    result.count = 0;
    result.lastPanelY = A_byte_801636C;

    for (slot = 0; slot < OBJECT_LIST_SLOTS; slot++) {
        BattleObject *object = G(BattleObject, LD32(objectList + slot * 4));
        u32 panelX, panelY;

        if (object == 0)
            continue;

        panelX = object->PanelX;
        panelY = object->PanelY;
        ST8(out + result.count, panelX | (panelY << 4));
        result.count++;
        result.lastPanelY = panelY;
    }

    result.slotsSeen = slot;
    return result;
}

/* sub_801632C(r0 = list index, r7 = output buffer, r10 = toolkit) -> r0 = count */
Next sub_801632C(void) {
    PanelList panels = collect_object_panels(R0, R7, R10);
    R0 = panels.count;
    R1 = panels.slotsSeen;
    R2 = panels.lastPanelY;
    RETURN_TO_CALLER();
}

/* ── RunSpawnAnimationMaybe_8016380 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r5, r8, r9, r10, r11, r12; } call_battle_object_runPhaseHandler_8016396_result;
/* register form: generated wrapper: battle_object_runPhaseHandler_8016396 has no typed C interface yet */
static inline call_battle_object_runPhaseHandler_8016396_result call_battle_object_runPhaseHandler_8016396(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_object_runPhaseHandler_8016396);
    return (call_battle_object_runPhaseHandler_8016396_result){ R1, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r3, r5, r8, r9, r10, r11, r12; } call_object_spawnAnimPhaseDispatch_result;
/* register form: generated wrapper: object_spawnAnimPhaseDispatch has no typed C interface yet */
static inline call_object_spawnAnimPhaseDispatch_result call_object_spawnAnimPhaseDispatch(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(object_spawnAnimPhaseDispatch);
    return (call_object_spawnAnimPhaseDispatch_result){ R1, R3, R5, R8, R9, R10, R11, R12 };
}

/* Registers the spawn-animation step hands back to its caller. */
typedef struct {
    u32 r1, r3, r5, r8, r9, r10, r11, r12;
} SpawnAnimRegs;

/* Spawn animation step for battle object r5. While the object's AI
 * disable-counter-decrement flag is clear, run its phase handler; otherwise
 * run the spawn-animation phase dispatcher. Both paths return the registers
 * the caller reads. */
static SpawnAnimRegs run_spawn_animation(u32 r2, u32 r3, u32 r4, BattleObject *r5,
                                         u32 r6, u32 r7, u32 r8, u32 r9,
                                         u32 r11, u32 r12) {
    SpawnAnimRegs out;
    u8 disable_counter = G(AIData, r5->AIDataPtr)->DisableCounterDecrement;

    if (disable_counter == 0) {
        call_battle_object_runPhaseHandler_8016396_result res =
            call_battle_object_runPhaseHandler_8016396((uintptr_t)r5);
        out.r1 = res.r1;
        out.r3 = res.r3;
        out.r5 = res.r5;
        out.r8 = res.r8;
        out.r9 = res.r9;
        out.r10 = res.r10;
        out.r11 = res.r11;
        out.r12 = res.r12;
    } else {
        call_object_spawnAnimPhaseDispatch_result res =
            call_object_spawnAnimPhaseDispatch(r2, r3, r4, (uintptr_t)r5, r6, r7, r8, r9, r11, r12);
        out.r1 = res.r1;
        out.r3 = res.r3;
        out.r5 = res.r5;
        out.r8 = res.r8;
        out.r9 = res.r9;
        out.r10 = res.r10;
        out.r11 = res.r11;
        out.r12 = res.r12;
    }
    return out;
}

/* RunSpawnAnimationMaybe_8016380: thin adapter. */
Next RunSpawnAnimationMaybe_8016380(void) {
    SpawnAnimRegs out = run_spawn_animation(R2, R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R11, R12);
    R1 = out.r1, R3 = out.r3, R5 = out.r5, R8 = out.r8,
    R9 = out.r9, R10 = out.r10, R11 = out.r11, R12 = out.r12;
    RETURN_TO_CALLER();
}

/* ── battle_object_runPhaseHandler_8016396 ── */
/* battle_object_runPhaseHandler_8016396: 08016396-080163B4 THUMB.
 * Looks up the handler for the battle object's current phase in a table of
 * handler addresses and calls it with the phase in r0 and the handler address
 * in r1. The table is indexed by the raw phase byte, not a scaled index. */

/* register form: the handler is reached through a guest code address (mov lr, pc; bx r1).
 * It is entered with r0 = phase and r1 = its own address, as in the original. */
static void call_phase_handler_battle_object_runPhaseHandler_8016396(u32 phase, u32 handler) {
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Runs the phase handler selected by the object's CurPhase byte. */
static void run_phase_handler(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    u32 phase = battle_object->CurPhase;
    u32 handler = LD32(A_off_80163A8 + phase);
    call_phase_handler_battle_object_runPhaseHandler_8016396(phase, handler);
}

/* battle_object_runPhaseHandler_8016396(r5 = battle object) */
Next battle_object_runPhaseHandler_8016396(void) {
    /* The handler call overwrites LR, so keep the caller's return address for the return. */
    u32 return_addr = LR;
    run_phase_handler(R5);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_joinAlly_80163B4 ── */
/* register form: calls list_tryAddUniqueEntry_800AA1A outside this file, which has no typed C interface yet */
static void list_tryAddUniqueEntry(u32 arg) {
    R0 = arg;
    GUEST_CALL(list_tryAddUniqueEntry_800AA1A);
}

/* register form: calls battle_getStateUnk5c_800139A outside this file, which has no typed C interface yet */
static u32 battle_getStateUnk5c(void) {
    GUEST_CALL(battle_getStateUnk5c_800139A);
    return R0;
}

/* register form: calls battleObject_isCurrentTurnBattleObject_800AA06 outside this file, which has no typed C interface yet */
static u32 sub_800AA06_query(u32 arg) {
    R0 = arg;
    GUEST_CALL(battleObject_isCurrentTurnBattleObject_800AA06);
    return R0;
}

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound(u32 id) {
    R0 = id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls sprite_setAlpha_8002c7a outside this file, which has no typed C interface yet.
 * Sprite alpha sets R1; the original returns immediately after, leaving whatever the callee put in R1. */
static u32 sprite_setAlpha_capture(u32 arg) {
    R0 = arg;
    GUEST_CALL(sprite_setAlpha_8002c7a);
    return R1;
}

/* On the "join same alliance" path the ORR sets r0 = oldFlags | 2, with r1 preloaded to 2.
 * The original's pop path leaves r0 = 8 (the value just written) and r1 = 2. */
static u8 join_same_alliance(BattleObject *obj) {
    u8 flags = obj->Flags | 2;
    obj->Flags = flags;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
    return 8;
}

/* Common fall-through path: clear bit 1 of oObjectHeader_Flags. The original sets r1 = 2
 * before the BIC, so the function exits with r1 = 2 regardless of r0. */
static u8 clear_flag_bit1(BattleObject *obj) {
    u8 flags = obj->Flags;
    u8 cleared = flags & ~2;
    obj->Flags = cleared;
    return cleared;
}

typedef struct { u32 r0; u32 r1; } R0R1;

/* Phase-initialization step for a battle object.
 *
 * - phaseInitialized == 0 (first entry):
 *     - if the object's alliance differs from the opposing side (`oBattleState_PlayerSide`),
 *       try to add a unique entry to the battle list, store 4 into phaseInitialized,
 *       and fall through to the common BIC path;
 *     - else set bit 1 of oObjectHeader_Flags, write 8 to
 *       oBattleObject_CurPhaseAndPhaseInitialized, and return.
 * - phaseInitialized != 0 (ongoing handling):
 *     - if battle-state bit 0 is set and battleObject_isCurrentTurnBattleObject_800AA06(0) is nonzero, play the join
 *       sound effect (0x94), set Timer = 2, Timer2 = 0x10, sprite alpha = 0,
 *       set CurPhase = 4, and return (r1 left as sprite_setAlpha left it).
 *     - otherwise fall through to the common BIC path.
 *
 * On the fall-through paths, r1 is 2 (set by `mov r1, #2` before the BIC). On the
 * same-alliance path, r1 is also 2 (set by `mov r1, #2` before the ORR). The
 * final returns mirror those immediate-r1 setups. */
static R0R1 sub_80163B4_typed(BattleObject *obj, Toolkit *toolkit) {
    u8 phaseInit = obj->PhaseInitialized;
    R0R1 out;

    if (phaseInit == 0) {
        BattleState *battleState = G(BattleState, toolkit->BattleStatePtr);
        u8 allianceObj      = obj->Alliance;
        u8 opposingAlliance = battleState->PlayerSide;

        if (allianceObj == opposingAlliance) {
            out.r0 = join_same_alliance(obj);
            out.r1 = 2;
            return out;
        }
        list_tryAddUniqueEntry(0);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
        /* fall through to common BIC path */
    } else {
        if ((battle_getStateUnk5c() & 1u) != 0 && sub_800AA06_query(0) != 0) {
            play_sound(0x94);
            obj->Timer = BATTLE_OBJECT_TIMER_BRIEF_WAIT;
            obj->Timer2 = 0x10;
            out.r1 = sprite_setAlpha_capture(0);
            obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
            out.r0 = 4;
            return out;
        }
        /* fall through to common BIC path */
    }

    /* Common fall-through: clear bit 1 of oObjectHeader_Flags; r1 was set to 2
     * immediately before the BIC, so the function exits with r1 = 2. */
    out.r0 = clear_flag_bit1(obj);
    out.r1 = 2;
    return out;
}

Next battleObject_joinAlly_80163B4(void) {
    R0R1 result = sub_80163B4_typed(G(BattleObject, R5), G(Toolkit, R10));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_object_tickHitFlashAlpha_801641A ── */
/* register form: calls sprite_setMosaicSize outside this file, which has no typed C interface yet */
static void sprite_setMosaicSize_guest(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_setMosaicSize);
}

/* register form: calls sprite_setAlpha_8002c7a outside this file, which has no typed C interface yet */
static void sprite_setAlpha_8002c7a_guest(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_setAlpha_8002c7a);
}

/* register form: calls sprite_disableAlpha outside this file, which has no typed C interface yet */
static void sprite_disableAlpha_guest(void) {
    GUEST_CALL(sprite_disableAlpha);
}

/* register form: calls sprite_clearMosaic outside this file, which has no typed C interface yet */
static void sprite_clearMosaic_guest(void) {
    GUEST_CALL(sprite_clearMosaic);
}

/* register form: calls battleObject_removeFromNextList_800AA40 outside this file, which has no typed C interface yet.
 * Original captures this callee's final C/V (they survive to the end of
 * battle_object_tickHitFlashAlpha_801641A because MOV/STRH don't touch flags), so forward them. */
static u32 sub_800AA40_guest(u32 r0, bool *out_c, bool *out_v) {
    R0 = r0;
    GUEST_CALL(battleObject_removeFromNextList_800AA40);
    *out_c = CARRY_FLAG();
    *out_v = OVERFLOW_FLAG();
    return R1;
}

struct sub_801641A_out {
    u32 r0;
    u32 r1;
    bool c;
    bool v;
};

/* Per-tick update for a battle object. Decrements the frame timer; when
 * it elapses, plays the hit-flash (mosaic + alpha) for `timer2` frames
 * with the in-flash flag set, then on expiry clears the flash effects,
 * runs battleObject_removeFromNextList_800AA40(0), and advances the phase word to 8. */
static struct sub_801641A_out sub_801641A_impl(u32 r5_addr, u32 in_r1) {
    BattleObject *r5 = G(BattleObject, r5_addr);
    struct sub_801641A_out res;
    res.r1 = in_r1;

    u16 timer    = r5->Timer;
    u16 old_time = timer;
    timer -= 1;
    r5->Timer = timer;

    if (timer != 0) {
        /* SUBS r0, #1: r0 = old_time - 1 = timer.
         * C = NOT borrow = (old_time >= 1 unsigned).
         * V = 0 (old_time came from a u16, can't hit INT_MIN). */
        res.r0 = timer;
        res.c  = (old_time >= 1);
        res.v  = false;
        return res;
    }

    /* Frame timer elapsed: reload it and tick the flash duration. */
    r5->Timer = BATTLE_OBJECT_TIMER_BRIEF_WAIT;
    u16 timer2 = r5->Timer2;
    timer2 -= 1;
    r5->Timer2 = timer2;

    if (timer2 == 0) {
        /* Flash done: clear visual effects, run battleObject_removeFromNextList_800AA40(0), then
         * store 8 into the phase word. Final flags = battleObject_removeFromNextList_800AA40's. */
        sprite_disableAlpha_guest();
        sprite_clearMosaic_guest();
        res.r1 = sub_800AA40_guest(0, &res.c, &res.v);
        r5->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
        res.r0 = 8;
        return res;
    }

    /* Mid-flash frame: mosaic = timer2, alpha = 0x10 - timer2.
     *   sub r0, #0x10 ; neg r0, r0  =>  r0 = -(timer2 - 0x10).
     * Final ORR r0, r1 sets NZ from result and clears C, V. */
    sprite_setMosaicSize_guest(timer2, timer2);
    u32 alpha = -(timer2 - 0x10);
    sprite_setAlpha_8002c7a_guest(alpha);
    u8 flags = r5->Flags | OBJECT_FLAG_VISIBLE;
    r5->Flags = flags;
    res.r0 = flags;
    res.r1 = 2;
    res.c  = false;
    res.v  = false;
    return res;
}

Next battle_object_tickHitFlashAlpha_801641A(void) {
    struct sub_801641A_out res = sub_801641A_impl(R5, R1);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_NZ(R0);
    /* Original's tail differs per path: SUBS (C depends on old_time) for
     * the early return, ORR (C=V=0) mid-flash, or the callee's tail on
     * phase advance. SET_FLAGS_NZ fixes N/Z from R0; C/V are forwarded
     * from the typed function because no single SET_FLAGS_* macro can
     * reproduce all three paths' final flags. */
    cpu.c = res.c;
    cpu.v = res.v;
    RETURN_TO_CALLER();
}

/* ── battle_objectIntroEntryAndActedSetup_8016460 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_getStateUnk5c_800139A has no typed C interface yet */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    GUEST_CALL(battle_getStateUnk5c_800139A);
    return R0;
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode_battle_objectIntroEntryAndActedSetup_8016460(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r1, r2, r3, r4, r6, r7; bool c, v; } call_sub_801DC7C_result;
/* register form: generated wrapper: battle_statusListClaimSlot_801DC7C has no typed C interface yet */
static inline call_sub_801DC7C_result call_sub_801DC7C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_statusListClaimSlot_801DC7C);
    return (call_sub_801DC7C_result){ R1, R2, R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_objectIntroEntryAndActedSetup_8016460 (0x08016460)
 * Gate on the state bit, then (unless the object is on the player's side in a
 * normal battle mode) run the intro offset setup for this object, and mark it
 * as acted. r1 and r3 are returned as the original leaves them on each path. */

#define INTRO_NAME_ID_FIRST 0x49
#define INTRO_NAME_ID_LAST  0x4E
#define BATTLE_MODE_SPECIAL 6
#define INTRO_OFFSET_X      0xFFFFFFE0u  /* -0x20 */
#define INTRO_OFFSET_Y      3u

typedef struct {
    u32 r1;
    u32 r3;
} IntroSetupResult;

static IntroSetupResult battle_objectIntroEntryAndActedSetup(u32 battleObj_addr, u32 toolkit_addr,
                                                             u32 r1_in, u32 r3_in) {
    BattleObject *battleObj = G(BattleObject, battleObj_addr);
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    IntroSetupResult res = { r1_in, r3_in };

    /* Bit 1 of the state gates the whole setup. */
    u32 state = call_battle_getStateUnk5c_800139A();
    if (((state >> 1) & 1) == 0)
        return res;

    u32 mode = call_GetBattleMode_battle_objectIntroEntryAndActedSetup_8016460();
    bool run_intro_offset = true;

    if (mode != BATTLE_MODE_SPECIAL) {
        /* Normal battle: objects on the player's side skip the intro offset. */
        BattleState *battleState = G(BattleState, toolkit->BattleStatePtr);
        u8 playerSide = battleState->PlayerSide;
        u8 alliance = battleObj->Alliance;
        res.r1 = playerSide;
        if (alliance == playerSide)
            run_intro_offset = false;
    }

    if (run_intro_offset) {
        u32 offsetX = 0;
        u32 offsetY = 0;
        u16 nameId = battleObj->NameID;
        if (nameId >= INTRO_NAME_ID_FIRST && nameId <= INTRO_NAME_ID_LAST) {
            offsetX = INTRO_OFFSET_X;
            offsetY = INTRO_OFFSET_Y;
        }
        call_sub_801DC7C_result offsetResult = call_sub_801DC7C(offsetX, offsetY, battleObj_addr);
        res.r1 = offsetResult.r1;
        res.r3 = offsetResult.r3;
    }

    /* Mark the object as acted and reset its phase. */
    battleObj->CurAction = 1;
    battleObj->CurPhaseAndPhaseInitialized = 0;
    return res;
}

/* Entry point: r5 = battle object, r10 = toolkit. r1 and r3 pass through unchanged
 * on paths that do not write them. */
Next battle_objectIntroEntryAndActedSetup_8016460(void) {
    IntroSetupResult out = battle_objectIntroEntryAndActedSetup(R5, R10, R1, R3);
    R1 = out.r1;
    R3 = out.r3;
    RETURN_TO_CALLER();
}

/* ── battle_ResetObjectActionState_80165B8 ── */
/* Reset an object's current action to 8 (idle) and clear its phase and
 * phase-initialized halfword. Returns 0, which the original leaves in r0. */
static u32 reset_object_action_state(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

/* battle_ResetObjectActionState_80165B8(r5 = object) -> r0 = 0, nz from r0 */
Next battle_ResetObjectActionState_80165B8(void) {
    R0 = reset_object_action_state(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateDispatchPhase_80165C2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battle_objectUpdateDispatchPhase_80165C2(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r1; bool z, n; } call_battle_isPaused_result;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result call_battle_isPaused_battle_objectUpdateDispatchPhase_80165C2(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_defeatPhaseDispatch_result;
/* register form: generated wrapper: battle_defeatPhaseDispatch has no typed C interface yet */
static inline call_battle_defeatPhaseDispatch_result call_battle_defeatPhaseDispatch(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(battle_defeatPhaseDispatch);
    return (call_battle_defeatPhaseDispatch_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define OBJECT_FLAG_DEFEAT_DISPATCH 0x40000000u

/* Jumps to the Thumb handler at 'handler' the way the original does (mov lr, pc; bx r1).
 * r0 = phase, r1 = handler address, r5 = object. The handler leaves its own results in place. */
static void call_phase_handler(u32 handler, u32 phase, u32 object) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    R5 = object;
    GUEST_CALL_ADDR(handler);
}

/* Routes one battle object's update. Defeated objects go to the defeat dispatcher.
 * Otherwise, while the battle is not paused, the handler for the object's current
 * phase runs. */
static void update_object_dispatch_phase(u32 object_addr, u32 r2, u32 r3, u32 r4, u32 r6,
                                         u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    BattleObject *object = G(BattleObject, object_addr);
    if (call_object_getFlag_battle_objectUpdateDispatchPhase_80165C2(object_addr) & OBJECT_FLAG_DEFEAT_DISPATCH) {
        call_battle_defeatPhaseDispatch(r2, r3, r4, object_addr, r6, r7, r8, r9, r11, r12);
        return;
    }
    if (!call_battle_isPaused_battle_objectUpdateDispatchPhase_80165C2().z)
        return;

    /* CurPhase is a byte offset into the handler table, not an index. */
    u32 phase = object->CurPhase;
    u32 handler = LD32(A_off_80165F0 + phase);
    call_phase_handler(handler, phase, object_addr);
}

/* battle_objectUpdateDispatchPhase_80165C2: 080165C2-080165F8 THUMB */
Next battle_objectUpdateDispatchPhase_80165C2(void) {
    update_object_dispatch_phase(R5, R2, R3, R4, R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_teardownObject_80165F8 ── */
/* register form: calls object_clearCollisionRegion outside this file, which has no typed C interface yet */
static void clear_collision_region(void) {
    GUEST_CALL(object_clearCollisionRegion);
}

/* register form: calls battle_ClearObjectCollisionResult_801A5E2 outside this file, which has no typed C interface yet */
static void clear_object_collision_result(void) {
    GUEST_CALL(battle_ClearObjectCollisionResult_801A5E2);
}

/* register form: calls battle_resetCollisionState_80101C4 outside this file, which has no typed C interface yet */
static void reset_collision_state(void) {
    GUEST_CALL(battle_resetCollisionState_80101C4);
}

/* register form: calls releaseSlotByValue_801DC36 outside this file, which has no typed C interface yet */
static void release_slot_by_value(void) {
    GUEST_CALL(releaseSlotByValue_801DC36);
}

/* register form: calls battle_clearAIDataAndBarrier_801A7F4 outside this file, which has no typed C interface yet */
static void clear_ai_data_and_barrier(void) {
    GUEST_CALL(battle_clearAIDataAndBarrier_801A7F4);
}

/* register form: calls GetVerActorTyAndAIIdx_80182B4 outside this file, which has no typed C interface yet */
static const u8 *get_ver_actor_ty_and_ai_idx(u16 enemy_idx) {
    R0 = enemy_idx;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (const u8 *)(u32)R0;
}

/* register form: calls battleObject_incrementCollisionRegion_802D644 outside this file, which has no typed C interface yet */
static void dispatch_actor_init_low(u8 ai_index) {
    R0 = ai_index;
    GUEST_CALL(battleObject_incrementCollisionRegion_802D644);
}

/* register form: calls battle_clearObjectIndexedByte outside this file, which has no typed C interface yet */
static void dispatch_actor_init_high(u8 ai_index) {
    R0 = ai_index;
    GUEST_CALL(battle_clearObjectIndexedByte);
}

/* register form: calls relatedToIsBattleOver_800A11C outside this file, which has no typed C interface yet */
static void maybe_signal_battle_over(void) {
    GUEST_CALL(relatedToIsBattleOver_800A11C);
}

/* register form: calls battle_dispatchDestroyEvents_802EF5C outside this file, which has no typed C interface yet */
static void post_teardown_hook(void) {
    GUEST_CALL(battle_dispatchDestroyEvents_802EF5C);
}

/* Tear down one battle object (r5 = object ptr): clear collision region, drop slot,
 * blank chip/related-object state, clear AI and barrier, dispatch a version-specific
 * actor init based on the enemy's (version, actor_type, ai_index) record, optionally
 * signal the battle is over (when param2 < 1), then run a post-teardown hook and
 * set curPhaseAndPhaseInitialized = 4. Returns 4. */
static u32 teardown_battle_object(u32 obj_ptr_addr) {
    BattleObject *obj_ptr = G(BattleObject, obj_ptr_addr);
    clear_collision_region();
    clear_object_collision_result();
    reset_collision_state();
    release_slot_by_value();

    obj_ptr->ChipsHeld = 0;
    obj_ptr->Chip = 0 - 1;
    obj_ptr->RelatedObject1Ptr = 0;

    clear_ai_data_and_barrier();

    u16 name_id = obj_ptr->NameID;
    const u8 *rec = get_ver_actor_ty_and_ai_idx(name_id);

    u8 version = LD8(rec + 0);
    u8 actor_type = LD8(rec + 1);

    if (actor_type == 0) {
        u8 ai_index = LD8(rec + 2);
        if (version < 4) {
            dispatch_actor_init_low(ai_index);
        } else {
            dispatch_actor_init_high(ai_index);
        }
    }

    if ((u32)obj_ptr->Param2 < 1) {
        maybe_signal_battle_over();
    }

    post_teardown_hook();
    obj_ptr->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    return 4;
}

Next battle_teardownObject_80165F8(void) {
    R0 = teardown_battle_object(R5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_fadeOutAndDespawnSelfActor_801664E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battle_fadeOutAndDespawnSelfActor_801664E;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_fadeOutAndDespawnSelfActor_801664E call_battle_isTimeStop_battle_fadeOutAndDespawnSelfActor_801664E(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_fadeOutAndDespawnSelfActor_801664E){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 bump_message_delay_and_reload_timer(u32 toolkit_addr);
/* generated wrapper: battle_bumpTimerAndReloadSubcount_800AE44 calls its typed function bump_message_delay_and_reload_timer directly (C values, no guest registers) */
static inline u32 call_battle_bumpTimerAndReloadSubcount_800AE44(void) {
    return bump_message_delay_and_reload_timer(A_eToolkit);
}

typedef struct { u32 r1, r2, r3, r5, r6; } call_battle_spawnLinkedObject_80E1A6A_result_battle_fadeOutAndDespawnSelfActor_801664E;
/* register form: generated wrapper: battle_spawnLinkedObject_80E1A6A has no typed C interface yet */
static inline call_battle_spawnLinkedObject_80E1A6A_result_battle_fadeOutAndDespawnSelfActor_801664E call_battle_spawnLinkedObject_80E1A6A_battle_fadeOutAndDespawnSelfActor_801664E(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_spawnLinkedObject_80E1A6A);
    return (call_battle_spawnLinkedObject_80E1A6A_result_battle_fadeOutAndDespawnSelfActor_801664E){ R1, R2, R3, R5, R6 };
}

/* register form: generated wrapper: battle_ClearAllianceTargetSlotIfSelf_802CDD0 has no typed C interface yet */
static inline void call_battle_ClearAllianceTargetSlotIfSelf_802CDD0_battle_fadeOutAndDespawnSelfActor_801664E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ClearAllianceTargetSlotIfSelf_802CDD0);
}

/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline void call_object_removePanelReserve(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
}

typedef struct { u32 r2, r3; } call_RemoveGivenAliveBattleActorFromList_result_battle_fadeOutAndDespawnSelfActor_801664E;
/* register form: generated wrapper: RemoveGivenAliveBattleActorFromList has no typed C interface yet */
static inline call_RemoveGivenAliveBattleActorFromList_result_battle_fadeOutAndDespawnSelfActor_801664E call_RemoveGivenAliveBattleActorFromList_battle_fadeOutAndDespawnSelfActor_801664E(u32 r0) {
    R0 = r0;
    GUEST_CALL(RemoveGivenAliveBattleActorFromList);
    return (call_RemoveGivenAliveBattleActorFromList_result_battle_fadeOutAndDespawnSelfActor_801664E){ R2, R3 };
}

typedef struct { u32 r2, r3, r5, r6, r8, r9, r10, r11, r12; bool c, v; } call_battle_getObjectNameID_8011020_result_battle_fadeOutAndDespawnSelfActor_801664E;
/* register form: generated wrapper: battle_getObjectNameID_8011020 has no typed C interface yet */
static inline call_battle_getObjectNameID_8011020_result_battle_fadeOutAndDespawnSelfActor_801664E call_battle_getObjectNameID_8011020_battle_fadeOutAndDespawnSelfActor_801664E(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getObjectNameID_8011020);
    return (call_battle_getObjectNameID_8011020_result_battle_fadeOutAndDespawnSelfActor_801664E){ R2, R3, R5, R6, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_forceWhitePalette_result_battle_fadeOutAndDespawnSelfActor_801664E;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battle_fadeOutAndDespawnSelfActor_801664E call_sprite_forceWhitePalette_battle_fadeOutAndDespawnSelfActor_801664E(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battle_fadeOutAndDespawnSelfActor_801664E){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Results of one fade-out step: the values for r0, r1, r4 and r7, and the
 * operands the adapter uses to set the condition flags. */
typedef struct {
    u32 r0, r1;
    u32 r4, r7;             /* restored to their entry values */
    u32 flag_value;         /* N and Z come from this value */
    u32 add_lhs, add_rhs;   /* ADDS operands that give C and V */
} FadeOutResult;

/* Choose ADDS operands whose carry and overflow match the requested values. */
static void set_carry_overflow(FadeOutResult *out, bool carry, bool overflow) {
    if (carry) {
        out->add_lhs = overflow ? 0x80000000u : 0xFFFFFFFFu;
        out->add_rhs = overflow ? 0x80000000u : 1u;
    } else {
        out->add_lhs = overflow ? 0x40000000u : 0u;
        out->add_rhs = overflow ? 0x40000000u : 0u;
    }
}

/* Pick a value whose sign and zero-ness match the requested N and Z. */
static u32 value_with_flags(bool negative, bool zero) {
    if (zero)
        return 0;
    return negative ? 0x80000000u : 1u;
}

static void set_flags(FadeOutResult *out, u32 flag_value, bool carry, bool overflow) {
    out->flag_value = flag_value;
    set_carry_overflow(out, carry, overflow);
}

/* One frame of the fade-out and despawn of a self-despawning actor.
 * r1 is the entry value unless the spawn below replaces it.
 * Caveat: on the time-stop early exit the original keeps the caller's C and V.
 * They cannot be read here, so this port sets them to 0 on that path. */
static FadeOutResult fade_out_and_despawn(u32 r1_in, u32 r2_in, u32 r3_in,
                                          u32 r4_in, u32 actor, u32 r7_in) {
    FadeOutResult out = {0};
    out.r1 = r1_in;
    out.r4 = r4_in;
    out.r7 = r7_in;

    if (G(BattleObject, actor)->PhaseInitialized == 0) {
        /* First frame of the fade: wait out time stop, then start the timer. */
        call_battle_isTimeStop_result_battle_fadeOutAndDespawnSelfActor_801664E stop = call_battle_isTimeStop_battle_fadeOutAndDespawnSelfActor_801664E();
        if (!stop.z) {
            out.r0 = stop.r0;
            out.r1 = stop.r1;
            set_flags(&out, value_with_flags(stop.n, stop.z), false, false);
            return out;
        }

        u32 bump =
            call_battle_bumpTimerAndReloadSubcount_800AE44();
        AIData *aiData = G(AIData, G(BattleObject, actor)->AIDataPtr);
        call_battle_spawnLinkedObject_80E1A6A_result_battle_fadeOutAndDespawnSelfActor_801664E spawned =
            call_battle_spawnLinkedObject_80E1A6A_battle_fadeOutAndDespawnSelfActor_801664E(bump, r2_in, r3_in, 0, actor, (u32)(uintptr_t)aiData + 0x74);
        out.r1 = spawned.r1;
        actor = spawned.r5;

        G(BattleObject, actor)->Timer = BATTLE_OBJECT_TIMER_SPAWN_DELAY;        /* fade lasts 32 frames */
        G(BattleObject, actor)->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    }

    /* Count the fade timer down. Zero before this step means the fade is over. */
    u32 timer_before = G(BattleObject, actor)->Timer;
    u32 timer = timer_before - 1;
    G(BattleObject, actor)->Timer = timer;

    if (timer_before != 0) {
        /* Still fading. Flash white on frames where bit 1 of the timer is set. */
        if ((timer & 2) == 0) {
            u32 shifted = timer >> 2;
            out.r0 = shifted;
            set_flags(&out, shifted, false, false);
            return out;
        }
        call_sprite_forceWhitePalette_result_battle_fadeOutAndDespawnSelfActor_801664E flash = call_sprite_forceWhitePalette_battle_fadeOutAndDespawnSelfActor_801664E(actor);
        out.r0 = flash.r0;
        out.r1 = flash.r1;
        set_flags(&out, value_with_flags(flash.n, flash.z), flash.c, flash.v);
        return out;
    }

    /* Fade is over: leave the battle and mark the actor for destruction. */
    call_battle_ClearAllianceTargetSlotIfSelf_802CDD0_battle_fadeOutAndDespawnSelfActor_801664E(actor);
    call_object_removePanelReserve(G(BattleObject, actor)->FuturePanelX,
                                   G(BattleObject, actor)->FuturePanelY,
                                   actor);
    call_RemoveGivenAliveBattleActorFromList_battle_fadeOutAndDespawnSelfActor_801664E(actor);
    G(AIData, G(BattleObject, actor)->AIDataPtr)->SpawnedSourceObjectPtr = 0;

    call_battle_getObjectNameID_8011020_result_battle_fadeOutAndDespawnSelfActor_801664E name = call_battle_getObjectNameID_8011020_battle_fadeOutAndDespawnSelfActor_801664E(actor);
    actor = name.r5;
    G(ObjectHeader, actor)->Flags = G(ObjectHeader, actor)->Flags & ~2u;
    G(BattleObject, actor)->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    out.r0 = CUR_STATE_DESTROY;
    out.r1 = 2;
    set_flags(&out, CUR_STATE_DESTROY, name.c, name.v);
    return out;
}

Next battle_fadeOutAndDespawnSelfActor_801664E(void) {
    FadeOutResult out = fade_out_and_despawn(R1, R2, R3, R4, R5, R7);
    R0 = out.r0;
    R1 = out.r1;
    R4 = out.r4;
    R7 = out.r7;
    SET_FLAGS_ADD(out.add_lhs, out.add_rhs);
    SET_FLAGS_NZ(out.flag_value);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchAIDispatchByType_80166B6 ── */
/* battle_dispatchAIDispatchByType_80166B6: 080166B6-080166D0 THUMB, bn6f asm00_2.s:17955
 *
 * Calls the AI handler for this battle object's AI type. The handler table is
 * indexed by the AI type byte as a byte offset, as in the original's
 * `ldr r1, [r1, r0]`. The handler runs with r0 = AI type and r5 = battle
 * object, and its return ends this function.
 */

/* Calls the handler at `handler` through its code address, as the original's
 * `mov lr, pc; bx r1` does. The tool sets r0 and r1 from the parameters, and
 * r5 (the battle object) is left as the caller set it. */
static void call_ai_handler(u32 ai_type, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* Looks up the handler for the battle object's AI type and calls it. */
void dispatch_ai_handler_by_type(u32 battle_object_addr) {
    BattleObject *battle_object = G(BattleObject, battle_object_addr);
    u32 ai_type = battle_object->AIType;
    u32 handler = LD32(A_off_80166C8 + ai_type);
    call_ai_handler(ai_type, handler);
}

/* battle_dispatchAIDispatchByType_80166B6(r5 = battle object) */
Next battle_dispatchAIDispatchByType_80166B6(void) {
    dispatch_ai_handler_by_type(R5);
    RETURN_TO_CALLER();
}

/* ── battle_objectArriveAtFuturePanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_battle_objectArriveAtFuturePanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { bool z, n, c, v; } call_object_setCoordinatesFromPanels_result;
/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline call_object_setCoordinatesFromPanels_result call_object_setCoordinatesFromPanels_battle_objectArriveAtFuturePanel(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
    return (call_object_setCoordinatesFromPanels_result){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4; } call_object_setCollisionPanelsToCurrent_result;
/* register form: generated wrapper: object_setCollisionPanelsToCurrent has no typed C interface yet */
static inline call_object_setCollisionPanelsToCurrent_result call_object_setCollisionPanelsToCurrent(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCollisionPanelsToCurrent);
    return (call_object_setCollisionPanelsToCurrent_result){ R4 };
}

typedef struct { u32 r2, r3; bool v; } call_object_removePanelReserve_result_battle_objectArriveAtFuturePanel;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battle_objectArriveAtFuturePanel call_object_removePanelReserve_battle_objectArriveAtFuturePanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battle_objectArriveAtFuturePanel){ R2, R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r8, r9, r10, r11, r12; } call_battle_objectResolveContactOffset_800E468_result_battle_objectArriveAtFuturePanel;
/* register form: generated wrapper: battle_objectResolveContactOffset_800E468 has no typed C interface yet */
static inline call_battle_objectResolveContactOffset_800E468_result_battle_objectArriveAtFuturePanel call_battle_objectResolveContactOffset_800E468_battle_objectArriveAtFuturePanel(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battle_objectResolveContactOffset_800E468);
    return (call_battle_objectResolveContactOffset_800E468_result_battle_objectArriveAtFuturePanel){ R0, R1, R2, R3, R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_object_reservePanel_result;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result call_object_reservePanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool z, n; } call_object_clearFlag_result;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result call_object_clearFlag_battle_objectArriveAtFuturePanel(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Flag bit 12 of the object's flag word, set on arrival and cleared when it settles. */
#define OBJECT_ARRIVAL_FLAG (1u << 12)

/* The object has reached its future panel. If a panel shift is pending, reserve the
 * next panel and start moving there. Otherwise settle on the contact panel, freeze
 * the AI's collision timer if the object was in contact, and clear the arrival flag. */
static void arrive_at_future_panel(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    call_object_setFlag1_battle_objectArriveAtFuturePanel(OBJECT_ARRIVAL_FLAG, object_addr);
    object->PanelXY = object->FuturePanelXY;

    call_object_setCoordinatesFromPanels_battle_objectArriveAtFuturePanel(object_addr);
    call_object_setCollisionPanelsToCurrent(object_addr);

    {
        u32 futureX = object->FuturePanelX;
        u32 futureY = object->FuturePanelY;
        call_object_removePanelReserve_result_battle_objectArriveAtFuturePanel reserve =
            call_object_removePanelReserve_battle_objectArriveAtFuturePanel(futureX, futureY, object_addr);
        call_battle_objectResolveContactOffset_800E468_result_battle_objectArriveAtFuturePanel contact =
            call_battle_objectResolveContactOffset_800E468_battle_objectArriveAtFuturePanel(reserve.r2, object_addr);

        object->ContactPanelOffsetX = contact.r0;
        object->ContactOffsetY = contact.r1;
        object->PanelShiftCounter = contact.r2;

        if (contact.r2 != 0) {
            /* Panel shift pending: the next future panel is the contact offset
             * added to the current panel. Values are not truncated before the call. */
            u32 nextX = contact.r0 + object->PanelX;
            u32 nextY = contact.r1 + object->PanelY;
            object->FuturePanelX = nextX;
            object->FuturePanelY = nextY;
            call_object_reservePanel(nextX, nextY, object_addr);

            object->MoveToFuturePanelStepTimer = 4;
            object->AIType = 4;
            return;
        }
    }

    /* Settled on the contact panel. */
    if (object->ContactState == 3) {
        AIData *aiData = G(AIData, object->AIDataPtr);
        aiData->CollisionFreezeTimer = 5;
    }
    object->ContactState = 0;
    call_object_clearFlag_battle_objectArriveAtFuturePanel(OBJECT_ARRIVAL_FLAG, object_addr);
}

/* battle_objectArriveAtFuturePanel: 080166D0 (r5 = object) */
Next battle_objectArriveAtFuturePanel(void) {
    arrive_at_future_panel(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepMoveToFuturePanel_8016730 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_object_removePanelReserve_result_battleObject_stepMoveToFuturePanel_8016730;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battleObject_stepMoveToFuturePanel_8016730 call_object_removePanelReserve_battleObject_stepMoveToFuturePanel_8016730(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battleObject_stepMoveToFuturePanel_8016730){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_battleObject_stepMoveToFuturePanel_8016730(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r0, r2, r3; } call_object_getPanelDataOffset_result;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result call_object_getPanelDataOffset(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result){ R0, R2, R3 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battleObject_stepMoveToFuturePanel_8016730(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r3; } call_battle_getDirFromDelta_result;
/* register form: generated wrapper: battle_getDirFromDelta has no typed C interface yet */
static inline call_battle_getDirFromDelta_result call_battle_getDirFromDelta(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_getDirFromDelta);
    return (call_battle_getDirFromDelta_result){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r8, r9, r10, r11, r12; bool v; } call_battle_objectResolveContactOffset_800E468_result;
/* register form: generated wrapper: battle_objectResolveContactOffset_800E468 has no typed C interface yet */
static inline call_battle_objectResolveContactOffset_800E468_result call_battle_objectResolveContactOffset_800E468(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battle_objectResolveContactOffset_800E468);
    return (call_battle_objectResolveContactOffset_800E468_result){ R0, R1, R2, R3, R4, R5, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r6, r7; bool z, n, v; } call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_stepMoveToFuturePanel_8016730;
/* register form: generated wrapper: battle_objectCheckPanelByAlliance_800E5AC has no typed C interface yet */
static inline call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_stepMoveToFuturePanel_8016730 call_battle_objectCheckPanelByAlliance_800E5AC_battleObject_stepMoveToFuturePanel_8016730(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_objectCheckPanelByAlliance_800E5AC);
    return (call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_stepMoveToFuturePanel_8016730){ R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_reservePanel_result_battleObject_stepMoveToFuturePanel_8016730;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_battleObject_stepMoveToFuturePanel_8016730 call_object_reservePanel_battleObject_stepMoveToFuturePanel_8016730(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_battleObject_stepMoveToFuturePanel_8016730){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battleObject_stepMoveToFuturePanel_8016730(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1; } call_object_setCollisionPanelsToCurrent_result_battleObject_stepMoveToFuturePanel_8016730;
/* register form: generated wrapper: object_setCollisionPanelsToCurrent has no typed C interface yet */
static inline call_object_setCollisionPanelsToCurrent_result_battleObject_stepMoveToFuturePanel_8016730 call_object_setCollisionPanelsToCurrent_battleObject_stepMoveToFuturePanel_8016730(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCollisionPanelsToCurrent);
    return (call_object_setCollisionPanelsToCurrent_result_battleObject_stepMoveToFuturePanel_8016730){ R1 };
}

typedef struct { u32 r3, r5, r6; bool z, n, c, v; } call_object_setPanelsFromCoordinates_result_battleObject_stepMoveToFuturePanel_8016730;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battleObject_stepMoveToFuturePanel_8016730 call_object_setPanelsFromCoordinates_battleObject_stepMoveToFuturePanel_8016730(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battleObject_stepMoveToFuturePanel_8016730){ R3, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sub-pixel movement per panel step (X = 0xA0000, Y = 0x60000). */
#define SUBPIXEL_X_PER_PANEL  0xA0000u
#define SUBPIXEL_Y_PER_PANEL  0x60000u

#define DELTA_X_OFFSET  0x1C
#define DELTA_Y_OFFSET  0x1D

#define PANEL_TYPE_HOLE     7
#define PANEL_TYPE_MIN      9
#define PANEL_TYPE_MAX      0xC
#define FLAG_SHIFT_MASK     0x24
#define MOVE_STEP_TIMER     4
#define CONTACT_FREEZE      5
#define MOVE_COMPLETE_FLAG  (1u << 12)

/* Advance the object one sub-pixel frame and refresh panel/collision state. */
static void stepSubpixel(BattleObject *obj) {
    s32 dx = (s8)obj->ContactPanelOffsetX;
    s32 dy = (s8)obj->ContactOffsetY;
    ST32((u32)(uintptr_t)obj + oBattleObject_X, LD32((u32)(uintptr_t)obj + oBattleObject_X) + (SUBPIXEL_X_PER_PANEL * dx));
    ST32((u32)(uintptr_t)obj + oBattleObject_Y, LD32((u32)(uintptr_t)obj + oBattleObject_Y) + (SUBPIXEL_Y_PER_PANEL * dy));
    call_object_setPanelsFromCoordinates_battleObject_stepMoveToFuturePanel_8016730((u32)(uintptr_t)obj);
    call_object_setCollisionPanelsToCurrent_battleObject_stepMoveToFuturePanel_8016730((u32)(uintptr_t)obj);
}

/* Finalize the move: compute direction, reset AI/contact, clear the move-complete flag. */
static void finishMove(BattleObject *obj) {
    s32 dx = (s8)obj->ContactPanelOffsetX;
    s32 dy = (s8)obj->ContactOffsetY;
    u8 alliance = obj->Alliance;
    u32 dir = call_battle_getDirFromDelta(dx, dy, alliance).r0;

    G(CollisionData, obj->CollisionDataPtr)->Direction = dir;
    obj->AIType = 0;
    call_object_clearFlag_battleObject_stepMoveToFuturePanel_8016730(MOVE_COMPLETE_FLAG, (u32)(uintptr_t)obj);
    obj->ContactState = 0;
    call_object_setCollisionPanelsToCurrent_battleObject_stepMoveToFuturePanel_8016730((u32)(uintptr_t)obj);
}

/* Decrement the shift counter and try to reserve the next panel.
 * Returns 1 if a panel was reserved (caller should return early),
 * 0 if the shift budget ran out or the panel was invalid (caller should finalize). */
static int attemptShiftPanel(u32 *obj) {
    u32 counter = LD8(*obj + oBattleObject_PanelShiftCounter) - 1;
    ST8(*obj + oBattleObject_PanelShiftCounter, counter);
    if ((s32)counter <= 0)
        return 0;

    s32 dx = LDS8(*obj + DELTA_X_OFFSET);
    s32 dy = LDS8(*obj + DELTA_Y_OFFSET);
    u32 nextX = LD8(*obj + oBattleObject_FuturePanelX) + dx;
    u32 nextY = LD8(*obj + oBattleObject_FuturePanelY) + dy;

    call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_stepMoveToFuturePanel_8016730 chk =
        call_battle_objectCheckPanelByAlliance_800E5AC_battleObject_stepMoveToFuturePanel_8016730(nextX, nextY, *obj);
    if (chk.z)
        return 0;

    *obj = chk.r5;
    ST8(*obj + oBattleObject_MoveToFuturePanelStepTimer, MOVE_STEP_TIMER);
    /* The original keeps nextX/nextY in r6/r7 across the check (mov r6, r0; mov r7, r1) and the callee
     * restores them; chk.r6/r7 would be the caller's stale R6/R7, since the C never sets them. */
    ST8(*obj + oBattleObject_FuturePanelX, nextX);
    ST8(*obj + oBattleObject_FuturePanelY, nextY);
    call_object_reservePanel_battleObject_stepMoveToFuturePanel_8016730(nextX, nextY, *obj);
    return 1;
}

/* One frame of the staged move-to-future-panel sequence.
 * obj (r5) is the battle object; all effects are memory/register side-effects. */
static void stepMoveToFuturePanel(u32 obj) {
    /* Tick the step timer down by 1. */
    u32 timer = (u32)G(BattleObject, obj)->MoveToFuturePanelStepTimer - 1;
    G(BattleObject, obj)->MoveToFuturePanelStepTimer = timer;

    /* Still walking: advance sub-pixels and refresh. */
    if ((s32)timer > 0) {
        stepSubpixel(G(BattleObject, obj));
        return;
    }

    /* Timer expired – arrived at the future panel. Remove old reserve, snap position. */
    call_object_removePanelReserve_battleObject_stepMoveToFuturePanel_8016730(
        G(BattleObject, obj)->FuturePanelX,
        G(BattleObject, obj)->FuturePanelY,
        obj);
    G(BattleObject, obj)->PanelXY = G(BattleObject, obj)->FuturePanelXY;
    call_object_setCoordinatesFromPanels_battleObject_stepMoveToFuturePanel_8016730(obj);

    /* Read panel type at the future panel. */
    u32 panelPtr = call_object_getPanelDataOffset(
        G(BattleObject, obj)->FuturePanelX,
        G(BattleObject, obj)->FuturePanelY).r0;
    u32 ptype = G(PanelData, panelPtr)->Type;

    /* Determine whether to shift, contact, or finalize.
     * The assembly's fall-through structure:
     *   type == 7 → check element → (≠2: inc counter, goto shift) or (==2: goto loc_8016768)
     *   loc_8016768: type < 9 → shift;  type > 0xC → shift;  9 ≤ type ≤ 0xC → flag/contact check */

    int goShift = 0;
    int goContact = 0;

    if (ptype == PANEL_TYPE_HOLE) {
        CollisionData *colPtr = G(CollisionData, G(BattleObject, obj)->CollisionDataPtr);
        if (colPtr->PrimaryElement != 2) {
            /* Non-liquid hole: grant one extra shift and go to shift. */
            G(BattleObject, obj)->PanelShiftCounter = (u32)G(BattleObject, obj)->PanelShiftCounter + 1;
            goShift = 1;
        }
        /* element == 2 falls through to loc_8016768; type 7 < 9 → shift (no extra increment). */
    }

    if (!goShift) {
        /* loc_8016768 logic: check type range. */
        if (ptype < PANEL_TYPE_MIN || ptype > PANEL_TYPE_MAX) {
            goShift = 1;
        } else {
            /* 9 ≤ type ≤ 0xC: check the "no-shift" object flags. */
            u32 flags = call_object_getFlag_battleObject_stepMoveToFuturePanel_8016730(obj);
            if (flags & FLAG_SHIFT_MASK) {
                goShift = 1;
            } else {
                goContact = 1;
            }
        }
    }

    if (goShift) {
        if (attemptShiftPanel(&obj))
            return;
        finishMove(G(BattleObject, obj));
        return;
    }

    /* goContact: panel type 9–0xC with no shift flags – handle contact. */
    u8 contactState = G(BattleObject, obj)->ContactState;

    if (contactState == 3) {
        /* Already in contact: freeze AI, then finalize. */
        G(AIData, G(BattleObject, obj)->AIDataPtr)->CollisionFreezeTimer = CONTACT_FREEZE;
        finishMove(G(BattleObject, obj));
        return;
    }

    /* First contact: record direction, set state, resolve offset. */
    s32 cdx = LDS8(obj + DELTA_X_OFFSET);
    s32 cdy = LDS8(obj + DELTA_Y_OFFSET);
    u8 alliance = G(BattleObject, obj)->Alliance;
    u32 dir = call_battle_getDirFromDelta(cdx, cdy, alliance).r0;

    G(CollisionData, G(BattleObject, obj)->CollisionDataPtr)->Direction = dir;
    G(BattleObject, obj)->ContactState = 3;

    call_battle_objectResolveContactOffset_800E468_result off =
        call_battle_objectResolveContactOffset_800E468(alliance, obj);
    obj = off.r5;
    G(BattleObject, obj)->ContactPanelOffsetX = off.r0;
    G(BattleObject, obj)->ContactOffsetY = off.r1;

    if (off.r2 != 0) {
        /* Resolve produced a non-zero offset: grant shift budget and try next panel. */
        G(BattleObject, obj)->PanelShiftCounter = (u32)G(BattleObject, obj)->PanelShiftCounter + 1;
        if (attemptShiftPanel(&obj))
            return;
        /* Shift failed (counter exhausted or panel invalid): finalize. */
        finishMove(G(BattleObject, obj));
    } else {
        finishMove(G(BattleObject, obj));
    }
}

/* battleObject_stepMoveToFuturePanel_8016730 – thin adapter. */
Next battleObject_stepMoveToFuturePanel_8016730(void) {
    stepMoveToFuturePanel(R5);
    RETURN_TO_CALLER();
}

/* ── battle_getDirFromDelta ── */
/* Direction codes returned by battle_dirFromDelta, named by the delta they describe. */
enum {
    DIR_POS_Y = 2,  /* dx == 0 and dy > 0 */
    DIR_NEG_Y = 1,  /* dx == 0 and dy < 0 */
    DIR_NONE = 5,   /* dx == 0 and dy == 0 */
    DIR_NEG_X = 3,  /* dx < 0 */
    DIR_POS_X = 4,  /* dx > 0 */
};

/* Direction index from a signed delta pair. dx (r0) is negated first when flip (r2) is nonzero.
 * Returns DIR_POS_X if dx > 0, DIR_NEG_X if dx < 0, and when dx == 0: DIR_NONE if dy == 0,
 * DIR_NEG_Y if dy < 0, else DIR_POS_Y. */
static u32 battle_dirFromDelta(s32 dx, s32 dy, bool flip) {
    if (flip)
        dx = 0u - dx;
    if (dx > 0)
        return DIR_POS_X;
    if (dx < 0)
        return DIR_NEG_X;
    if (dy == 0)
        return DIR_NONE;
    if (dy < 0)
        return DIR_NEG_Y;
    return DIR_POS_Y;
}

/* battle_getDirFromDelta(r0 = dx, r1 = dy, r2 = flip) -> r0, r3 = direction */
Next battle_getDirFromDelta(void) {
    R0 = battle_dirFromDelta((s32)R0, (s32)R1, R2 != 0);
    R3 = R0;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateColorShader_8016860 ── */
/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which has no typed C interface yet */
static u32 get_battle_navi_stats_byte(u32 field) {
    R1 = field;    /* r0 is handed to the callee untouched, exactly as the original does */
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

/* register form: calls object_getFlag outside this file, which has no typed C interface yet */
static u32 object_get_flag(void) {
    GUEST_CALL(object_getFlag);
    return R0;
}

/* register form: calls GetBattleMode outside this file, which has no typed C interface yet */
static u32 get_battle_mode_sub_8016860(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

/* register form: calls battle_getStateUnk40_800A704 outside this file, which has no typed C interface yet */
static u32 battle_get_state_unk40(void) {
    GUEST_CALL(battle_getStateUnk40_800A704);
    return R0;
}

/* register form: calls sprite_setColorShader outside this file, which has no typed C interface yet */
static void sprite_set_color_shader(u32 value) {
    R0 = value;
    GUEST_CALL(sprite_setColorShader);
}

/* Per-frame battle object update: pulse the object's sprite color shader.
 * The shader value is a byte from a 32-entry triangular ramp table
 * (0, 2, ..., 0x1E, ..., 0) indexed by battle state unk40 & 0x1F, shifted
 * left 5 bits -- or used unshifted in battle mode 1.  The pulse is skipped
 * for alliances 0x17..0x18, for actions 0 and 0x56, and when the object's
 * flag bit 0x8 is clear. */
void pulse_object_color_shader(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    s32 alliance = get_battle_navi_stats_byte(0x2C /* alliance field */);
    if (alliance >= 0x17 && alliance <= 0x18)
        return;                        /* these alliances never pulse */

    u8 action = obj->CurAction;
    if (action == 0 || action == 0x56)
        return;                        /* no action / action 0x56 */

    if ((object_get_flag() & 0x8) == 0)
        return;                        /* needs object flag bit 3 */

    u32 shift = 5;
    if (get_battle_mode_sub_8016860() == 1)
        shift = 0;                     /* battle mode 1 uses the byte unshifted */

    u32 ramp_step = battle_get_state_unk40() & 0x1F;
    u32 brightness = LD8(A_byte_80168A8 + ramp_step);  /* the ramp table in ROM */
    sprite_set_color_shader(brightness << shift);
}

/* battleObject_updateColorShader_8016860(r5 = battle object) */
Next battleObject_updateColorShader_8016860(void) {
    pulse_object_color_shader(R5);
    RETURN_TO_CALLER();
}

/* ── battle_applyStatusSpriteTint_80168C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(u32 object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_applyStatusSpriteTint_80168C8(u32 object) {
    return object_read_flags(object);
}

u32 battle_get_chip_use_frame_counter(u32 toolkit);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    return battle_get_chip_use_frame_counter(A_eToolkit);
}

typedef struct { u32 sprite_slot; bool c, v; } call_sprite_setColorShader_result;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result call_sprite_setColorShader(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Status-tint flag: bit 11 of the object's flags (0x08 << 8). */
#define STATUS_TINT_FLAG 0x800u

/* Bit of the battle state value that selects the tint colour; it doubles as the
 * byte offset into the two-entry halfword colour table. */
#define TINT_COLOUR_SELECT_BIT 2u

/* Tints the sprite with the status colour when the object has the status-tint flag set.
 * Returns the object, which the entry point hands back to its caller. */
static u32 tint_sprite_for_status(u32 object) {
    if ((call_object_getFlag_battle_applyStatusSpriteTint_80168C8(object) & STATUS_TINT_FLAG) == 0)
        return object;

    u32 colour_offset = call_battle_getStateUnk40_800A704() & TINT_COLOUR_SELECT_BIT;
    u32 colour = dword_80168EC[colour_offset / sizeof(*dword_80168EC)]; /* no struct or typed array for the status tint colour table */

    call_sprite_setColorShader(colour, object);
    return object;
}

void apply_status_sprite_tint(u32 object) {
    tint_sprite_for_status(object);
}

/* battle_applyStatusSpriteTint_80168C8(r5 = object); leaves the object in r5. */
Next battle_applyStatusSpriteTint_80168C8(void) {
    R5 = tint_sprite_for_status(R5);
    RETURN_TO_CALLER();
}

/* ── object_applyTintIfFlag16_80168F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(u32 object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_object_applyTintIfFlag16_80168F0(u32 object) {
    return object_read_flags(object);
}

typedef struct { u32 leftover; bool c, v; } call_sprite_setColorShader_result_object_applyTintIfFlag16_80168F0;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_object_applyTintIfFlag16_80168F0 call_sprite_setColorShader_object_applyTintIfFlag16_80168F0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_object_applyTintIfFlag16_80168F0){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_getFlag returns a flag word; bit 16 selects the tint. */
#define OBJECT_FLAG_TINT  (1u << 16)

/* Fixed palette color shader used for the tint. */
#define TINT_SHADER_ID  0x7E94

/* Apply the tint shader to the object's sprites if its bit-16 flag is set.
 * Returns the object, which the caller keeps using. */
static u32 apply_tint_if_flag16(u32 object) {
    u32 flags = call_object_getFlag_object_applyTintIfFlag16_80168F0(object);
    if (flags & OBJECT_FLAG_TINT)
        call_sprite_setColorShader_object_applyTintIfFlag16_80168F0(TINT_SHADER_ID, object);
    return object;
}

/* object_applyTintIfFlag16_80168F0(r5 = object) -> r5 = object */
Next object_applyTintIfFlag16_80168F0(void) {
    R5 = apply_tint_if_flag16(R5);
    RETURN_TO_CALLER();
}

/* ── battle_applyStateSpriteColorShader_801690A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(u32 object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_applyStateSpriteColorShader_801690A(u32 object) {
    return object_read_flags(object);
}

u32 battle_get_chip_use_frame_counter(u32 toolkit);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_applyStateSpriteColorShader_801690A(void) {
    return battle_get_chip_use_frame_counter(A_eToolkit);
}

typedef struct { u32 scratch_value; } call_sprite_setColorShader_result_battle_applyStateSpriteColorShader_801690A;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_battle_applyStateSpriteColorShader_801690A call_sprite_setColorShader_battle_applyStateSpriteColorShader_801690A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_battle_applyStateSpriteColorShader_801690A){ R3 };
}

/* battle_applyStateSpriteColorShader_801690A: 0801690A-08016934 THUMB, bn6f asm00_2.s:18287
 *
 * If the object's shader flag (bit 0x4000) is set, pick a color-shader value from a
 * two-entry table using one bit of the battle state, then apply it to the sprite.
 */
#define OBJECT_SHADER_FLAG 0x4000u

enum {
    /* Battle state bit that picks the shader. It doubles as the byte offset into the halfword table. */
    STATE_SHADER_SELECT_BIT = 2
};

/* Returns the battle object, which the caller keeps using. */
static u32 apply_state_sprite_color_shader(u32 battle_object) {
    /* Only objects with the shader flag set are recolored. */
    if (call_object_getFlag_battle_applyStateSpriteColorShader_801690A(battle_object) & OBJECT_SHADER_FLAG) {
        u32 table_offset = call_battle_getStateUnk40_800A704_battle_applyStateSpriteColorShader_801690A()
                           & STATE_SHADER_SELECT_BIT;
        u32 shader_value = word_8016930[table_offset / sizeof(*word_8016930)];

        call_sprite_setColorShader_battle_applyStateSpriteColorShader_801690A(shader_value, battle_object);
    }
    return battle_object;
}

/* battle_applyStateSpriteColorShader_801690A(r5 = object, r10 = toolkit) */
Next battle_applyStateSpriteColorShader_801690A(void) {
    R5 = apply_state_sprite_color_shader(R5);
    RETURN_TO_CALLER();
}

/* ── blindVisualHandledHere_8016934 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_battle_isTimeStop_result_blindVisualHandledHere_8016934;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_blindVisualHandledHere_8016934 call_battle_isTimeStop_blindVisualHandledHere_8016934(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_blindVisualHandledHere_8016934){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 object_read_flags(u32 object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_blindVisualHandledHere_8016934(u32 object) {
    return object_read_flags(object);
}

typedef struct { u32 r0, r1, r2, r4, r5, r6; bool c, v; } call_battle_findPlayer_result_blindVisualHandledHere_8016934;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_blindVisualHandledHere_8016934 call_battle_findPlayer_blindVisualHandledHere_8016934(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_blindVisualHandledHere_8016934){ R0, R1, R2, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result_blindVisualHandledHere_8016934;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_blindVisualHandledHere_8016934 call_dispatch_801DA48_blindVisualHandledHere_8016934(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_blindVisualHandledHere_8016934){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* blindVisualHandledHere_8016934 (0x08016934). Applies the blind/invisible visual
 * state to one battle object.
 *
 * The original is not a pure function of its inputs: the callees return new
 * values for r5 (the object pointer), r10 (the toolkit) and r1 (a scratch that
 * is an output), and later writes go through the returned r5. So the typed
 * function tracks those values and the adapter writes them back. */
typedef struct {
    u32 obj;      /* r5 on return */
    u32 r1;       /* r1 on return */
    u32 toolkit;  /* r10 on return */
} blind_result;

static blind_result blind_visual_handled_here(u32 obj_addr, u32 toolkit_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    Toolkit *toolkit = G(Toolkit, toolkit_addr);
    blind_result out;
    u32 flags;
    u32 alliance;
    u32 side;

    out.obj = obj_addr;
    out.toolkit = toolkit_addr;
    out.r1 = 0;

    /* Outside of time stop, mark the object as blinded (flag bit 1). */
    if (call_battle_isTimeStop_blindVisualHandledHere_8016934().z)
        obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    flags = call_object_getFlag_blindVisualHandledHere_8016934(obj_addr);
    out.r1 = 0x100;
    if (flags & 0x100)
        return out;

    out.r1 = 0x202;
    if (flags & 0x202) {
        /* Flashing timer bit 1 set: hide the object. */
        CollisionData *collision = G(CollisionData, obj->CollisionDataPtr);
        u16 timer = collision->FlashingInvisTimer;
        if (timer & 2) {
            obj->Flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;
            out.r1 = OBJECT_FLAG_VISIBLE;
        }
    }

    {
        BattleState *battle_state = G(BattleState, toolkit->BattleStatePtr);
        side = battle_state->PlayerSide;
    }
    alliance = obj->Alliance;
    out.r1 = alliance;

    if (side != alliance) {
        /* Opposing side: look up the opposing player. Its call leaves r5 and r1 changed. */
        call_battle_findPlayer_result_blindVisualHandledHere_8016934 fp = call_battle_findPlayer_blindVisualHandledHere_8016934(alliance ^ 1);
        out.obj = fp.r5;
        out.r1 = fp.r1;
        if (fp.r0 == 0)
            return out;

        /* If the player has flag 0x2000, hide the object at the (callee-returned) r5. */
        flags = call_object_getFlag_blindVisualHandledHere_8016934(fp.r0);
        out.r1 = 0x2000;
        if (flags & 0x2000) {
            ST8(out.obj + oObjectHeader_Flags,
                LD8(out.obj + oObjectHeader_Flags) & ~OBJECT_FLAG_VISIBLE);
            out.r1 = OBJECT_FLAG_VISIBLE;
        }
        return out;
    }

    /* Same side: an active actor of type 2 runs the dispatch pair when flag 0x2000 is set. */
    if (obj->CurAction == 0)
        return out;
    if (G(AIData, obj->AIDataPtr)->ActorType != 2)
        return out;

    {
        call_dispatch_801DA48_result_blindVisualHandledHere_8016934 da = call_dispatch_801DA48_blindVisualHandledHere_8016934(5);
        out.obj = da.r5;
        out.toolkit = da.r10;
    }

    flags = call_object_getFlag_blindVisualHandledHere_8016934(out.obj);
    out.r1 = 0x2000;
    if (!(flags & 0x2000))
        return out;

    {
        call_dispatch_801DACC_result dacc = call_dispatch_801DACC(5);
        out.obj = dacc.r5;
        out.toolkit = dacc.r10;
        out.r1 = dacc.r1;
    }
    return out;
}

/* blindVisualHandledHere_8016934: r5 = object, r10 = toolkit. */
Next blindVisualHandledHere_8016934(void) {
    blind_result r = blind_visual_handled_here(R5, R10);
    R5 = r.obj;
    R1 = r.r1;
    R10 = r.toolkit;
    RETURN_TO_CALLER();
}

/* ── handleRenderBlindForSpecificObjectsMaybe_80169BE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_battle_isTimeStop_result_handleRenderBlindForSpecificObjectsMaybe_80169BE;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_handleRenderBlindForSpecificObjectsMaybe_80169BE call_battle_isTimeStop_handleRenderBlindForSpecificObjectsMaybe_80169BE(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_handleRenderBlindForSpecificObjectsMaybe_80169BE){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6; bool c, v; } call_battle_findPlayer_result_handleRenderBlindForSpecificObjectsMaybe_80169BE;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_handleRenderBlindForSpecificObjectsMaybe_80169BE call_battle_findPlayer_handleRenderBlindForSpecificObjectsMaybe_80169BE(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_handleRenderBlindForSpecificObjectsMaybe_80169BE){ R0, R1, R2, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 object_read_flags(u32 object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_handleRenderBlindForSpecificObjectsMaybe_80169BE(u32 object) {
    return object_read_flags(object);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result_handleRenderBlindForSpecificObjectsMaybe_80169BE;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_handleRenderBlindForSpecificObjectsMaybe_80169BE call_dispatch_801DA48_handleRenderBlindForSpecificObjectsMaybe_80169BE(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_handleRenderBlindForSpecificObjectsMaybe_80169BE){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DACC_result_handleRenderBlindForSpecificObjectsMaybe_80169BE;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_handleRenderBlindForSpecificObjectsMaybe_80169BE call_dispatch_801DACC_handleRenderBlindForSpecificObjectsMaybe_80169BE(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_handleRenderBlindForSpecificObjectsMaybe_80169BE){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* handleRenderBlindForSpecificObjectsMaybe_80169BE: 080169BE-08016A38 THUMB.
 * Flags: the adapter sets C and V with a CMP whose operands give them, then sets N and Z
 * with a flag-only update. That update leaves C and V alone, as TST and MOVS do. */

#define OBJ_HEADER_BLIND_BIT 0x02u    /* object header bit: drawn blind */
#define OBJ_STATE_BLIND_BIT  0x2000u  /* object flag tested by this function */
#define ACTOR_TYPE_SPECIAL   2u       /* AI actor type this function checks */
#define BLIND_DISPATCH_ARG   5u       /* argument for both dispatch calls */

typedef struct {
    u32 r0;
    u32 r1;
    u32 r5;
    u32 cmpA;     /* CMP cmpA, cmpB gives the final C and V */
    u32 cmpB;
    u32 nzValue;  /* the final N and Z are those of this value */
} RenderBlindResult;

/* The original ends with CMP a, b: its N and Z are those of a - b. */
static RenderBlindResult compare_result(u32 r0, u32 r1, u32 r5, u32 a, u32 b) {
    RenderBlindResult res;
    res.r0 = r0;
    res.r1 = r1;
    res.r5 = r5;
    res.cmpA = a;
    res.cmpB = b;
    res.nzValue = a - b;
    return res;
}

/* The original ends with a TST or a callee: C and V are c and v, N and Z those of nzValue. */
static RenderBlindResult carry_overflow_result(u32 r0, u32 r1, u32 r5,
                                               bool c, bool v, u32 nzValue) {
    RenderBlindResult res;
    res.r0 = r0;
    res.r1 = r1;
    res.r5 = r5;
    if (c) {
        if (v) { res.cmpA = 0x80000000u; res.cmpB = 1u; }          /* C=1 V=1 */
        else   { res.cmpA = 0u;          res.cmpB = 0u; }          /* C=1 V=0 */
    } else {
        if (v) { res.cmpA = 0x7FFFFFFFu; res.cmpB = 0xFFFFFFFFu; } /* C=0 V=1 */
        else   { res.cmpA = 0u;          res.cmpB = 1u; }          /* C=0 V=0 */
    }
    res.nzValue = nzValue;
    return res;
}

/* N and Z of a flag-setting result: Z if zero, else N from the sign. */
static u32 nz_value_for(bool z, bool n) {
    if (z)
        return 0;
    return n ? 0x80000000u : 1u;
}

/* The object is on the same side as the player: react to its current action. */
static RenderBlindResult same_side_result(u32 obj_addr, u32 alliance) {
    BattleObject *obj = G(BattleObject, obj_addr);
    u32 curAction = obj->CurAction;
    u32 actorType;
    call_dispatch_801DA48_result_handleRenderBlindForSpecificObjectsMaybe_80169BE d48;
    u32 flags;
    call_dispatch_801DACC_result_handleRenderBlindForSpecificObjectsMaybe_80169BE d;

    if (curAction == 0)
        return compare_result(curAction, alliance, obj_addr, curAction, 0);

    actorType = G(AIData, obj->AIDataPtr)->ActorType;
    if (actorType != ACTOR_TYPE_SPECIAL)
        return compare_result(actorType, alliance, obj_addr, actorType, ACTOR_TYPE_SPECIAL);

    d48 = call_dispatch_801DA48_handleRenderBlindForSpecificObjectsMaybe_80169BE(BLIND_DISPATCH_ARG);
    flags = call_object_getFlag_handleRenderBlindForSpecificObjectsMaybe_80169BE(d48.r5);
    if ((flags & OBJ_STATE_BLIND_BIT) == 0)
        return carry_overflow_result(flags, OBJ_STATE_BLIND_BIT, d48.r5,
                                     d48.c, d48.v, flags & OBJ_STATE_BLIND_BIT);

    d = call_dispatch_801DACC_handleRenderBlindForSpecificObjectsMaybe_80169BE(BLIND_DISPATCH_ARG);
    return carry_overflow_result(d.r0, d.r1, d.r5, d.c, d.v, nz_value_for(d.z, d.n));
}

/* The object is on the other side: look up the player of the opposite alliance. */
static RenderBlindResult other_side_result(u32 obj_addr, u32 alliance) {
    ObjectHeader *obj = G(ObjectHeader, obj_addr);
    call_battle_findPlayer_result_handleRenderBlindForSpecificObjectsMaybe_80169BE found = call_battle_findPlayer_handleRenderBlindForSpecificObjectsMaybe_80169BE(alliance ^ 1u);
    u32 flags;
    u32 cleared;

    /* No such player: r5 keeps the value findPlayer left, since nothing restores it. */
    if (found.r0 == 0)
        return carry_overflow_result(found.r0, found.r1, found.r5,
                                     found.c, found.v, found.r0);

    flags = call_object_getFlag_handleRenderBlindForSpecificObjectsMaybe_80169BE(found.r0);
    if ((flags & OBJ_STATE_BLIND_BIT) == 0)
        return carry_overflow_result(flags, OBJ_STATE_BLIND_BIT, obj_addr,
                                     found.c, found.v, flags & OBJ_STATE_BLIND_BIT);

    /* Clear the blind bit on the object itself (r5 is restored to obj). */
    cleared = obj->Flags & ~OBJ_HEADER_BLIND_BIT;
    obj->Flags = cleared;
    return carry_overflow_result(cleared, OBJ_HEADER_BLIND_BIT, obj_addr,
                                 found.c, found.v, cleared);
}

static RenderBlindResult render_blind_for_object(u32 obj_addr, u32 battleToolkit_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    Toolkit *battleToolkit = G(Toolkit, battleToolkit_addr);
    BattleState *battleState;
    u32 playerSide;
    u32 alliance;

    /* Set the blind bit when the time-stop check reports Z set. */
    if (call_battle_isTimeStop_handleRenderBlindForSpecificObjectsMaybe_80169BE().z)
        obj->Flags = obj->Flags | OBJ_HEADER_BLIND_BIT;

    battleState = G(BattleState, battleToolkit->BattleStatePtr);
    playerSide = battleState->PlayerSide;
    alliance = obj->Alliance;
    if (playerSide == alliance)
        return same_side_result(obj_addr, alliance);
    return other_side_result(obj_addr, alliance);
}

Next handleRenderBlindForSpecificObjectsMaybe_80169BE(void) {
    RenderBlindResult res = render_blind_for_object(R5, R10);
    R0 = res.r0;
    R1 = res.r1;
    R5 = res.r5;
    SET_FLAGS_CMP(res.cmpA, res.cmpB);  /* final C and V */
    SET_FLAGS_NZ(res.nzValue);          /* final N and Z; keeps C and V */
    RETURN_TO_CALLER();
}

/* ── battle_applyFormColorCyclingShader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_getStateUnk40_800A704 has no typed C interface yet */
static inline u32 call_battle_getStateUnk40_800A704_battle_applyFormColorCyclingShader(void) {
    GUEST_CALL(battle_getStateUnk40_800A704);
    return R0;
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setColorShader_result_battle_applyFormColorCyclingShader;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_battle_applyFormColorCyclingShader call_sprite_setColorShader_battle_applyFormColorCyclingShader(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_battle_applyFormColorCyclingShader){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Length of each form's colour cycle, in halfword shader colours. */
#define FORM_SHADER_CYCLE_LENGTH 26
/* The one form that uses its own colour cycle (byte_8016A9C). */
#define FORM_WITH_ALTERNATE_CYCLE 0x18

/* Tint the sprite with the current step of its form's colour cycle.
 * Returns the byte offset of that step in the table (the original leaves it in r1). */
static u32 apply_form_color_cycle(u32 form, u32 r5) {
    u32 colorTable = A_byte_8016A68;
    if (form == FORM_WITH_ALTERNATE_CYCLE)
        colorTable = A_byte_8016A9C;

    s32 counter = call_battle_getStateUnk40_800A704_battle_applyFormColorCyclingShader();
    u32 colorOffset = (counter % FORM_SHADER_CYCLE_LENGTH) * 2;

    /* r3 and the flags are left as sprite_setColorShader sets them */
    call_sprite_setColorShader_battle_applyFormColorCyclingShader(LD16(colorTable + colorOffset), r5);
    return colorOffset;
}

/* battle_applyFormColorCyclingShader(r0 = form, r5 = object) */
Next battle_applyFormColorCyclingShader(void) {
    R1 = apply_form_color_cycle(R0, R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_initAndRunAI_8016B02 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct {
    u32 handlerResult;      /* first result word of the dispatcher, unused here */
    u32 actorTypeOut;       /* dispatcher result word, unused here */
    u32 objectOut;          /* dispatcher result word, unused here */
    u32 handlerStateOut;    /* dispatcher result word, unused here */
    u32 aiIndexOut;         /* dispatcher result word, unused here */
    u32 handlerTableOut;    /* dispatcher result word, unused here */
    u32 handlerDataOut;     /* dispatcher result word, unused here */
    u32 toolkitOut;         /* dispatcher result word, unused here */
    u32 extraOut11;         /* dispatcher result word, unused here */
    u32 extraOut12;         /* dispatcher result word, unused here */
    bool overflowed;        /* overflow flag left by the dispatcher */
} call_battle_dispatchActorAIByTypeAndAIIdx_800F394_result;

/* register form: generated wrapper: battle_dispatchActorAIByTypeAndAIIdx_800F394 has no typed C interface yet */
static inline call_battle_dispatchActorAIByTypeAndAIIdx_800F394_result call_battle_dispatchActorAIByTypeAndAIIdx_800F394(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_dispatchActorAIByTypeAndAIIdx_800F394);
    return (call_battle_dispatchActorAIByTypeAndAIIdx_800F394_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct {
    u32 resetResult;        /* second result word of the collision reset, unused here */
} call_battle_resetCollisionState_80101C4_result_battleObject_initAndRunAI_8016B02;

void battle_resetCollisionState(u32 battleObject);
/* generated wrapper: battle_resetCollisionState_80101C4 calls its typed function battle_resetCollisionState directly (C values, no guest registers) */
static inline void call_battle_resetCollisionState_80101C4_battleObject_initAndRunAI_8016B02(u32 battleObject) {
    battle_resetCollisionState(battleObject);
}

u32 object_read_flags(u32 object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_initAndRunAI_8016B02(u32 object) {
    return object_read_flags(object);
}

/* battleObject_initAndRunAI_8016B02, 08016B02-08016B36 THUMB (bn6f asm00_2.s:18518).
 * Runs the object's AI once after it is first initialized, then promotes the pending
 * state action unless the gate bit is still set. */

#define OBJECT_CLEAR_FLAG_MASK  0x100000u  /* flag cleared on first init */
#define OBJECT_FLAG_GATE_BIT    0x800u     /* (1 << 11): while set, the pending action waits */
#define PHASE_INIT_DONE         4u         /* stored into PhaseInitialized after init */

typedef struct {
    u32 returnValue;   /* value returned to the caller */
    u32 flagTest;      /* object flags & OBJECT_FLAG_GATE_BIT, source of the N/Z flags */
    u32 objectAddr;    /* the object's address, still in place after the calls */
} AiInitResult;

static AiInitResult battleObject_initAndRunAI(u32 objAddr, u32 actorType, u32 aiIndex, u32 dispatchExtra) {
    BattleObject *obj = G(BattleObject, objAddr);
    AiInitResult res;

    res.objectAddr = objAddr;

    /* First call for this object: clear its flag, run its AI dispatch, reset collision. */
    if (obj->PhaseInitialized == 0) {
        call_object_clearFlag(OBJECT_CLEAR_FLAG_MASK, objAddr);
        call_battle_dispatchActorAIByTypeAndAIIdx_800F394(actorType, objAddr, aiIndex, dispatchExtra);
        call_battle_resetCollisionState_80101C4_battleObject_initAndRunAI_8016B02(objAddr);
        obj->RelatedObject1Ptr = 0;
        obj->PhaseInitialized = PHASE_INIT_DONE;
    }

    res.returnValue = call_object_getFlag_battleObject_initAndRunAI_8016B02(objAddr);
    res.flagTest = res.returnValue & OBJECT_FLAG_GATE_BIT;

    /* Gate bit set: leave the pending action where it is. */
    if (res.flagTest != 0)
        return res;

    /* Gate clear: promote the pending action to the current one and clear the pending slot. */
    {
        u32 pendingAction = obj->PendingStateAction;
        obj->CurStateActionPhaseAndPhaseInitialized = pendingAction;
    }
    obj->PendingStateAction = 0;
    res.returnValue = 0;
    return res;
}

/* Thin adapter. C is always 0 on the original path (shifted-out bit), and N/Z come from
 * the final test. SET_FLAGS_ADD(x, 0) reproduces N, Z and C here. */
Next battleObject_initAndRunAI_8016B02(void) {
    AiInitResult res = battleObject_initAndRunAI(R5, R4, R7, R8);
    R0 = res.returnValue;
    R1 = OBJECT_FLAG_GATE_BIT;
    R5 = res.objectAddr;
    SET_FLAGS_ADD(res.flagTest, 0);
    RETURN_TO_CALLER();
}

/* ── battle_objectStatePendingCommit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battle_objectStatePendingCommit(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_800F3B0_result;
/* register form: generated wrapper: battleObject_dispatchAiHandler_800F3B0 has no typed C interface yet */
static inline call_sub_800F3B0_result call_sub_800F3B0(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battleObject_dispatchAiHandler_800F3B0);
    return (call_sub_800F3B0_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; } call_battle_resetCollisionState_80101C4_result_battle_objectStatePendingCommit;
/* register form: generated wrapper: battle_resetCollisionState_80101C4 has no typed C interface yet */
static inline call_battle_resetCollisionState_80101C4_result_battle_objectStatePendingCommit call_battle_resetCollisionState_80101C4_battle_objectStatePendingCommit(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetCollisionState_80101C4);
    return (call_battle_resetCollisionState_80101C4_result_battle_objectStatePendingCommit){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_objectStatePendingCommit;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_objectStatePendingCommit call_PlaySoundEffect_battle_objectStatePendingCommit(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_objectStatePendingCommit){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battle_objectStatePendingCommit(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* object flag cleared on first entry into the pending-commit phase */
#define PENDING_COMMIT_CLEARED_FLAG 0x100000
/* while this object flag is set, the pending state is not committed yet */
#define PENDING_COMMIT_HOLD_FLAG    0x10000
#define PENDING_COMMIT_SOUND        0x118
#define PENDING_COMMIT_PHASE_DONE   4

/* On first entry: reset the object's collision, drop its related object and play a sound.
 * Then, unless the hold flag is set, make the pending state/action the current one.
 * Returns the object flags while held, or 0 once committed. */
static u32 commit_pending_state(u32 r4, u32 object_addr, u32 r7, u32 r8) {
    BattleObject *object = G(BattleObject, object_addr);
    u32 object_flags;

    if (object->PhaseInitialized == 0) {
        call_object_clearFlag_battle_objectStatePendingCommit(PENDING_COMMIT_CLEARED_FLAG, object_addr);
        call_sub_800F3B0(r4, object_addr, r7, r8);
        u32 sound_r2 = call_battle_resetCollisionState_80101C4_battle_objectStatePendingCommit(object_addr).r2;
        object->RelatedObject1Ptr = 0;
        call_PlaySoundEffect_battle_objectStatePendingCommit(PENDING_COMMIT_SOUND, sound_r2);
        object->PhaseInitialized = PENDING_COMMIT_PHASE_DONE;
    }

    object_flags = call_object_getFlag_battle_objectStatePendingCommit(object_addr);
    if (object_flags & PENDING_COMMIT_HOLD_FLAG)
        return object_flags;

    object->CurStateActionPhaseAndPhaseInitialized = object->PendingStateAction;
    object->PendingStateAction = 0;
    return 0;
}

/* battle_objectStatePendingCommit(r5 = battle object; r4, r7, r8 passed on to battleObject_dispatchAiHandler_800F3B0) */
Next battle_objectStatePendingCommit(void) {
    R0 = commit_pending_state(R4, R5, R7, R8);
    R1 = PENDING_COMMIT_HOLD_FLAG;
    /* C ends clear (from the shift that built the mask) and V is left as it was:
     * 0x40000000 + 0x40000000 overflows without carry, 0 + 0 does neither */
    u32 overflow_operand = (u32)OVERFLOW_FLAG() << 30;
    SET_FLAGS_ADD(overflow_operand, overflow_operand);
    SET_FLAGS_NZ(R0 & PENDING_COMMIT_HOLD_FLAG);
    RETURN_TO_CALLER();
}

/* ── battle_hoverBobObjectUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battle_hoverBobObjectUpdate(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchActorAIHandlers_result;
/* register form: generated wrapper: battle_dispatchActorAIHandlers has no typed C interface yet */
static inline call_battle_dispatchActorAIHandlers_result call_battle_dispatchActorAIHandlers(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_dispatchActorAIHandlers);
    return (call_battle_dispatchActorAIHandlers_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; } call_battle_resetCollisionState_80101C4_result_battle_hoverBobObjectUpdate;
/* register form: generated wrapper: battle_resetCollisionState_80101C4 has no typed C interface yet */
static inline call_battle_resetCollisionState_80101C4_result_battle_hoverBobObjectUpdate call_battle_resetCollisionState_80101C4_battle_hoverBobObjectUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_resetCollisionState_80101C4);
    return (call_battle_resetCollisionState_80101C4_result_battle_hoverBobObjectUpdate){ R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_hoverBobObjectUpdate;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_hoverBobObjectUpdate call_PlaySoundEffect_battle_hoverBobObjectUpdate(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_hoverBobObjectUpdate){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_battle_hoverBobObjectUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

enum {
    OBJECT_FLAG_HOVERING   = 0x100000,    /* cleared when the hover bob starts */
    HOVER_PHASE_BOBBING    = 4,
    SOUND_HOVER_START      = 0x12D,
    SOUND_HOVER_END        = 0x124,
    COLLISION_TIMER_OFFSET = 0x2C         /* s16 in the collision data; drives the bob */
};

/* Bit 31 of the object flags keeps the object hovering. */
#define HOVER_KEEP_FLAG 0x80000000u

typedef struct {
    u32 r0, r1, r2, r4;
    u32 flagResult;      /* value that gives the final N/Z flags */
    u32 addA, addB;      /* an addition that gives the final C/V flags */
} HoverBobResult;

/* Pick two addends whose sum produces the wanted carry and overflow flags. */
static void flag_addends(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry && overflow) {
        *a = 0x80000000u;
        *b = 0x80000000u;
    } else if (carry) {
        *a = 0xFFFFFFFFu;
        *b = 1;
    } else if (overflow) {
        *a = 0x7FFFFFFFu;
        *b = 1;
    } else {
        *a = 0;
        *b = 0;
    }
}

/* Bob a hovering object up and down around its saved height. When the object
 * loses its hover flag, switch to the pending action and restore the height. */
static HoverBobResult hover_bob_update(u32 entryR4, u32 object, u32 r7, u32 r8) {
    HoverBobResult result;
    u32 aiData = G(BattleObject, object)->AIDataPtr;

    result.r4 = entryR4;

    if (G(BattleObject, object)->PhaseInitialized == 0) {
        call_object_clearFlag_battle_hoverBobObjectUpdate(OBJECT_FLAG_HOVERING, object);

        call_battle_dispatchActorAIHandlers_result ai =
            call_battle_dispatchActorAIHandlers(aiData, object, r7, r8);
        aiData = ai.r4;
        object = ai.r5;

        u32 resetR2 = call_battle_resetCollisionState_80101C4_battle_hoverBobObjectUpdate(object).r2;
        G(BattleObject, object)->RelatedObject1Ptr = 0;
        call_PlaySoundEffect_battle_hoverBobObjectUpdate(SOUND_HOVER_START, resetR2);
        G(BattleObject, object)->PhaseInitialized = HOVER_PHASE_BOBBING;
    }

    /* Height = saved height + a 32-step wave, advancing every 4 timer ticks. */
    CollisionData *collision = G(CollisionData, G(BattleObject, object)->CollisionDataPtr);
    u32 timer = LDS16((u32)(uintptr_t)collision + COLLISION_TIMER_OFFSET);
    u32 step = (timer >> 2) & 0x1F;
    s32 bob = LDS8(A_byte_8016BDC + step);
    G(BattleObject, object)->Z16 = bob + (u32)G(AIData, aiData)->SavedZ16;

    u32 flags = call_object_getFlag_battle_hoverBobObjectUpdate(object);
    if (flags & HOVER_KEEP_FLAG) {
        result.r0 = flags;
        result.r1 = HOVER_KEEP_FLAG;
        result.r2 = COLLISION_TIMER_OFFSET;
        result.flagResult = HOVER_KEEP_FLAG;
        flag_addends(false, false, &result.addA, &result.addB);
        return result;
    }

    call_PlaySoundEffect_result_battle_hoverBobObjectUpdate sound =
        call_PlaySoundEffect_battle_hoverBobObjectUpdate(SOUND_HOVER_END, COLLISION_TIMER_OFFSET);

    G(BattleObject, object)->CurStateActionPhaseAndPhaseInitialized = G(BattleObject, object)->PendingStateAction;
    G(BattleObject, object)->PendingStateAction = 0;

    u32 savedZ = G(AIData, aiData)->SavedZ16;
    G(BattleObject, object)->Z16 = savedZ;

    result.r0 = savedZ;
    result.r1 = sound.r1;
    result.r2 = sound.r2;
    result.flagResult = 0;
    flag_addends(sound.c, sound.v, &result.addA, &result.addB);
    return result;
}

Next battle_hoverBobObjectUpdate(void) {
    HoverBobResult result = hover_bob_update(R4, R5, R7, R8);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R4 = result.r4;
    SET_FLAGS_ADD(result.addA, result.addB);   /* C and V */
    SET_FLAGS_NZ(result.flagResult);           /* N and Z */
    RETURN_TO_CALLER();
}

/* ── stepBattleObjectWobble_8016BFC ── */
/* register form: calls AddRandomVarianceToTwoCoords outside this file, which has no typed C interface yet */
static void apply_random_variance(u32 amplitude, u32 x16, u32 y, u32 z16,
                                  u32 *out_x, u32 *out_y, u32 *out_z) {
    R0 = amplitude;
    R1 = x16;
    R2 = y;
    R3 = z16;
    GUEST_CALL(AddRandomVarianceToTwoCoords);
    *out_x = R1;
    *out_y = R2;
    *out_z = R3;
}

/* Battle-object wobble tick.
 * - If no animation is already in flight, snapshot X16/Z16 into Unk_30/Unk_32 and
 *   arm a 4-frame guard (PreventAnim := 4, Unk_19 := 0).
 * - Read the halfword at collision-data+0x80; if non-zero, force the wobble
 *   counter (Unk_19) to 30.
 * - While the wobble counter is non-zero, decrement it and store a perturbed
 *   (X, Y, Z) triple into the block at offset 0x34.
 * - When the counter has expired, copy Unk_30/Unk_32 back into X16/Z16 (rest pose).
 * Returns the wobble counter value seen (used as the NZ flag source at exit).
 *
 * Register output mapping:
 *   wobble path: r1/r2/r3 = call results, r4 = preserved from entry.
 *   no-wobble:   r1 = LD16(collision-data+0x80), r2/r3/r4 = preserved from entry. */
static u32 step_battle_object_wobble(u32 obj_addr, u32 r1_in, u32 r2_in, u32 r3_in, u32 r4_in,
                                     u32 *out_r1, u32 *out_r2, u32 *out_r3, u32 *out_r4) {
    BattleObject *obj = G(BattleObject, obj_addr);
    if (!obj->PreventAnim) {
        obj->ChipID = obj->X16;
        obj->Z16Save = obj->Z16;
        obj->WobbleOrEffectTimer = 0;
        obj->PreventAnim = 4;
    }

    u32 coll_word = G(CollisionData, obj->CollisionDataPtr)->FinalDamage;
    if (coll_word)
        obj->WobbleOrEffectTimer = 0x1E;

    u32 wobble = obj->WobbleOrEffectTimer;
    if (wobble) {
        obj->WobbleOrEffectTimer = wobble - 1;
        u32 x16 = obj->ChipID << 16;
        u32 y   = LD32(obj_addr + oBattleObject_Y);
        u32 z16 = obj->Z16Save << 16;
        u32 vx = 0, vy = 0, vz = 0;
        apply_random_variance(3, x16, y, z16, &vx, &vy, &vz);
        u32 dst = obj_addr + 0x34;
        ST32(dst,     vx);
        ST32(dst + 4, vy);
        ST32(dst + 8, vz);
        *out_r1 = vx;
        *out_r2 = vy;
        *out_r3 = vz;
    } else {
        obj->X16 = obj->ChipID;
        obj->Z16 = obj->Z16Save;
        *out_r1 = coll_word;
        *out_r2 = r2_in;
        *out_r3 = r3_in;
    }
    *out_r4 = r4_in;
    return wobble;
}

Next stepBattleObjectWobble_8016BFC(void) {
    u32 out_r1, out_r2, out_r3, out_r4;
    u32 nz_src = step_battle_object_wobble(R5, R1, R2, R3, R4,
                                           &out_r1, &out_r2, &out_r3, &out_r4);
    SET_FLAGS_NZ(nz_src);
    R1 = out_r1;
    R2 = out_r2;
    R3 = out_r3;
    R4 = out_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_destroy_8016C4E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r6, r7; } call_RemoveBattleObjectPanelReserves_result;
/* register form: generated wrapper: RemoveBattleObjectPanelReserves has no typed C interface yet */
static inline call_RemoveBattleObjectPanelReserves_result call_RemoveBattleObjectPanelReserves(u32 r5) {
    R5 = r5;
    GUEST_CALL(RemoveBattleObjectPanelReserves);
    return (call_RemoveBattleObjectPanelReserves_result){ R6, R7 };
}

/* register form: generated wrapper: object_freeCollisionData has no typed C interface yet */
static inline void call_object_freeCollisionData(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_freeCollisionData);
}

void decrement_alliance_counter_slot4(u32 battle_object_addr, u32 toolkit_addr);
/* generated wrapper: battle_DecrementAllianceCounterSlot4_800A104 calls its typed function decrement_alliance_counter_slot4 directly (C values, no guest registers) */
static inline void call_battle_DecrementAllianceCounterSlot4_800A104(u32 battle_object_addr) {
    decrement_alliance_counter_slot4(battle_object_addr, A_eToolkit);
}

/* register form: generated wrapper: battle_freeAIDataBits_800ED80 has no typed C interface yet */
static inline void call_sub_800ED80(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_freeAIDataBits_800ED80);
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result_battleObject_destroy_8016C4E;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_battleObject_destroy_8016C4E call_object_freeMemory_battleObject_destroy_8016C4E(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_battleObject_destroy_8016C4E){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tear down a battle object whose phase was initialized: release its panel
 * reservations, collision data and alliance slot, detach it from its
 * subordinate AI slot, then free its memory (once per object). */
static void destroy_battle_object(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    AIData *ai_data;

    if (obj->PhaseInitialized != 0)
        return;

    ai_data = G(AIData, obj->AIDataPtr);

    call_RemoveBattleObjectPanelReserves(obj_addr);
    call_object_freeCollisionData(obj->CollisionDataPtr);
    call_battle_DecrementAllianceCounterSlot4_800A104(obj_addr);

    /* Clear the subordinate link if one is set. */
    if (ai_data->AISubordinateSlot != 0xFF)
        ai_data->AISubordinateSlot = 0xFF;

    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;

    if (ai_data->DisableCounterDecrement == 0)
        return;

    if (ai_data != 0)
        call_sub_800ED80((uintptr_t)ai_data);
    call_object_freeMemory_battleObject_destroy_8016C4E(obj_addr);
}

Next battleObject_destroy_8016C4E(void) {
    destroy_battle_object(R5);
    RETURN_TO_CALLER();
}

/* ── object_genericDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 panelColumn, panelRow;
} call_RemoveBattleObjectPanelReserves_result_object_genericDestroy;

/* register form: generated wrapper: RemoveBattleObjectPanelReserves has no typed C interface yet */
static inline call_RemoveBattleObjectPanelReserves_result_object_genericDestroy call_RemoveBattleObjectPanelReserves_object_genericDestroy(u32 r5) {
    R5 = r5;
    GUEST_CALL(RemoveBattleObjectPanelReserves);
    return (call_RemoveBattleObjectPanelReserves_result_object_genericDestroy){ R6, R7 };
}

/* register form: generated wrapper: object_freeCollisionData has no typed C interface yet */
static inline void call_object_freeCollisionData_object_genericDestroy(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_freeCollisionData);
}

typedef struct {
    u32 slotFlags, slotMask, slotIndex, slotBitmap, object;
    bool z, n, c, v;
} call_object_freeMemory_result_object_genericDestroy;

/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result_object_genericDestroy call_object_freeMemory_object_genericDestroy(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result_object_genericDestroy){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Release reserved panels and collision data before freeing the object's slot. */
static u32 release_battle_object_object_genericDestroy(BattleObject *object) {
    u32 objectAddress = (u32)(uintptr_t)object;

    call_RemoveBattleObjectPanelReserves_object_genericDestroy(objectAddress);
    call_object_freeCollisionData_object_genericDestroy(object->CollisionDataPtr);
    return call_object_freeMemory_object_genericDestroy(objectAddress).object;
}

/* Keep the existing interface for direct callers. */
void destroy_battle_object_object_genericDestroy(u32 battleObject_addr) {
    release_battle_object_object_genericDestroy((BattleObject *)(uintptr_t)battleObject_addr);
}

Next object_genericDestroy(void) {
    R5 = release_battle_object_object_genericDestroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeMemoryWrapper_8016C9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_freeMemory_result;
/* register form: generated wrapper: object_freeMemory has no typed C interface yet */
static inline call_object_freeMemory_result call_object_freeMemory(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_freeMemory);
    return (call_object_freeMemory_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_freeMemoryWrapper_8016C9C is a bare tail call: the caller passes the battle object to release
 * in r5, and this routine just forwards it to object_freeMemory. Everything the
 * callers see afterwards (r0-r3, r5, the flags) is exactly what the callee leaves
 * behind, so nothing needs to be copied or recomputed here. */
static void free_battle_object(u32 object) {
    call_object_freeMemory(object);
}

Next object_freeMemoryWrapper_8016C9C(void) {
    free_battle_object(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_applyEmotionShaderIfCounterReady_8016CA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_battle_isBattleOver_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4 call_battle_isBattleOver_battleObject_applyEmotionShaderIfCounterReady_8016CA4(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4 call_callPossiblyGetBattleEmotion_8015B54_battleObject_applyEmotionShaderIfCounterReady_8016CA4(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4){ R0, R1, R2, R3, R4, R5, R6 };
}

u32 battle_get_chip_use_frame_counter(u32 toolkit_addr);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battleObject_applyEmotionShaderIfCounterReady_8016CA4(void) {
    return battle_get_chip_use_frame_counter(A_eToolkit);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setColorShader_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4 call_sprite_setColorShader_battleObject_applyEmotionShaderIfCounterReady_8016CA4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Flash opposing objects during their counter window when the player's emotion is 2. */
static u32 apply_emotion_shader_if_counter_ready(u32 object_addr) {
    BattleObject *object = G(BattleObject, object_addr);
    call_battle_isBattleOver_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4 battle = call_battle_isBattleOver_battleObject_applyEmotionShaderIfCounterReady_8016CA4();
    if (battle.r0)
        return battle.r3;

    BattleState *battleState = G(BattleState, eToolkit.BattleStatePtr);
    u8 playerSide = battleState->PlayerSide;
    u8 alliance = object->Alliance;
    if (alliance == playerSide)
        return battle.r3;

    call_callPossiblyGetBattleEmotion_8015B54_result_battleObject_applyEmotionShaderIfCounterReady_8016CA4 emotion =
        call_callPossiblyGetBattleEmotion_8015B54_battleObject_applyEmotionShaderIfCounterReady_8016CA4(alliance ^ 1);
    if (emotion.r0 != 2)
        return emotion.r3;

    CollisionData *collisionData = G(CollisionData, object->CollisionDataPtr);
    if (!collisionData->CounterTimer)
        return (u32)(uintptr_t)collisionData;

    /* Alternate between the normal color and the counter highlight. */
    u32 shaderOffset = call_battle_getStateUnk40_800A704_battleObject_applyEmotionShaderIfCounterReady_8016CA4() & 2;
    u16 shader = LD16(A_dword_8016CE4 + shaderOffset);
    return call_sprite_setColorShader_battleObject_applyEmotionShaderIfCounterReady_8016CA4(shader, object_addr).r3;
}

Next battleObject_applyEmotionShaderIfCounterReady_8016CA4(void) {
    R3 = apply_emotion_shader_if_counter_ready(R5);
    RETURN_TO_CALLER();
}

/* ── battleObjectStateDispatcher_8016CE8 ── */
/* Call one movement-phase handler through its code address.
 * The handler receives r0 = table offset and r1 = its own address, as in the original. */
static void call_move_phase_handler(u32 table_offset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = table_offset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current phase of a battle object's movement.
 * MoveSubState is a byte offset into the handler table:
 *   0 = advance the object phase, 4 = land on the destination panel,
 *   8 = count down or reset. */
static void dispatch_move_phase(BattleObject *object) {
    u32 phase_offset = object->MoveSubState;
    u32 handler = off_8016CFC[phase_offset / sizeof(*off_8016CFC)]; /* Movement phase handler table (ROM code addresses) */

    call_move_phase_handler(phase_offset, handler);
}

/* battleObjectStateDispatcher_8016CE8(r5 = battle object) */
Next battleObjectStateDispatcher_8016CE8(void) {
    dispatch_move_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleAdvanceObjectPhase_8016D08 ── */
#define MOVE_FLAG_BIT     (1u << 20)   /* "this object is in motion" */
#define PHASE_CLEAR_BIT   0x1000u
#define X_VEL_PER_STEP    0xA0000u
#define Y_VEL_PER_STEP    0x60000u

/* register form: calls object_setFlag1 outside this file, which has no typed C interface yet */
static void call_set_flag1(u32 flag) {
    R0 = flag;
    GUEST_CALL(object_setFlag1);
}

/* register form: calls battle_dispatchActorTurnByTypeAndAIIdx_800F404 outside this file */
static void call_dispatch_actor_turn(void) {
    GUEST_CALL(battle_dispatchActorTurnByTypeAndAIIdx_800F404);
}

/* register form: calls object_setCoordinatesFromPanels outside this file */
static void call_set_coords_from_panels(void) {
    GUEST_CALL(object_setCoordinatesFromPanels);
}

/* register form: calls object_updateCollisionPanels outside this file */
static void call_update_collision_panels(void) {
    GUEST_CALL(object_updateCollisionPanels);
}

/* register form: calls object_clearFlag outside this file, which has no typed C interface yet */
static void call_clear_flag(u32 bit) {
    R0 = bit;
    GUEST_CALL(object_clearFlag);
}

/* register form: calls battle_resetCollisionState_80101C4 outside this file */
static void call_reset_collision_state(void) {
    GUEST_CALL(battle_resetCollisionState_80101C4);
}

/* register form: calls object_removePanelReserve outside this file */
static void call_remove_panel_reserve(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(object_removePanelReserve);
}

/* register form: calls sub_800E45E outside this file, which has no typed C interface yet */
static u32 call_sub_800E45E(u32 *dy_out, u32 *phase_out) {
    GUEST_CALL(sub_800E45E);
    *dy_out = R1;
    *phase_out = R2;
    return R0;
}

/* register form: calls object_reservePanel outside this file */
static void call_reserve_panel(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(object_reservePanel);
}

/* Advance a battle object through one phase tick.
 * Sets the "moving" flag, dispatches the actor's turn, resolves pending panel
 * movement and collisions, releases the old panel, queries the next-step routine,
 * then either queues a panel-advance (signed velocity + new reservation) or
 * resets the object to its idle phase.
 * Returns the phase-state byte that must appear in r0 at exit (4 or 8);
 * nz is derived from it by the adapter.  r1/r2 are left by the final callee. */
static u32 battle_phase_advance(BattleObject *obj) {
    /* Flag this object as moving and give it a turn in the dispatcher. */
    call_set_flag1(MOVE_FLAG_BIT);
    call_dispatch_actor_turn();

    /* Drop ally reference; promote the future panel to the current one. */
    obj->RelatedObject1Ptr = 0;
    obj->PanelXY = obj->FuturePanelXY;
    call_set_coords_from_panels();
    call_update_collision_panels();

    /* Clear the "phase complete" bit and reset per-frame collision state. */
    call_clear_flag(PHASE_CLEAR_BIT);
    call_reset_collision_state();

    /* Release the panel this object currently occupies. */
    call_remove_panel_reserve(obj->FuturePanelX,
                              obj->FuturePanelY);

    /* Query the phase-transition routine for next-step data. */
    u32 dy_raw, phase_raw;
    u32 dx_raw = call_sub_800E45E(&dy_raw, &phase_raw);

    obj->ContactPanelOffsetX = dx_raw;
    obj->ContactOffsetY = dy_raw;
    obj->PhaseInitialized = phase_raw;

    if (phase_raw != 0) {
        /* Signed displacement determines per-step velocity and target panel. */
        s32 dx = (s8)dx_raw;
        s32 dy = (s8)dy_raw;
        obj->XVelocity = X_VEL_PER_STEP * dx;
        obj->YVelocity = Y_VEL_PER_STEP * dy;

        u32 new_fx = (u32)obj->PanelX + dx;
        u32 new_fy = (s32)obj->PanelY + dy;
        obj->FuturePanelX = new_fx;
        obj->FuturePanelY = new_fy;
        call_reserve_panel(new_fx, new_fy);

        obj->MoveSubState = 4;
        return 4;
    }

    /* No pending phase step – return to idle. */
    obj->CurPhase = 0x18;
    obj->MoveSubState = 8;
    return 8;
}

/* battleAdvanceObjectPhase_8016D08(r5 = battle object ptr) -> r0 (4 or 8), r1/r2 from callee, nz */
Next battleAdvanceObjectPhase_8016D08(void) {
    R0 = battle_phase_advance(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_landOnDestinationPanel_8016D8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battleObject_landOnDestinationPanel_8016D8C;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battleObject_landOnDestinationPanel_8016D8C call_object_getCoordinatesForPanels_battleObject_landOnDestinationPanel_8016D8C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battleObject_landOnDestinationPanel_8016D8C){ R0, R1 };
}

typedef struct { u32 r0, r3; } call_IsR2BetweenR0AndR1_result_battleObject_landOnDestinationPanel_8016D8C;
/* register form: generated wrapper: IsR2BetweenR0AndR1 has no typed C interface yet */
static inline call_IsR2BetweenR0AndR1_result_battleObject_landOnDestinationPanel_8016D8C call_IsR2BetweenR0AndR1_battleObject_landOnDestinationPanel_8016D8C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(IsR2BetweenR0AndR1);
    return (call_IsR2BetweenR0AndR1_result_battleObject_landOnDestinationPanel_8016D8C){ R0, R3 };
}

/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline void call_object_removePanelReserve_battleObject_landOnDestinationPanel_8016D8C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
}

typedef struct { u32 r0, r3; } call_object_getPanelDataOffset_result_battleObject_landOnDestinationPanel_8016D8C;
/* register form: generated wrapper: object_getPanelDataOffset has no typed C interface yet */
static inline call_object_getPanelDataOffset_result_battleObject_landOnDestinationPanel_8016D8C call_object_getPanelDataOffset_battleObject_landOnDestinationPanel_8016D8C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelDataOffset);
    return (call_object_getPanelDataOffset_result_battleObject_landOnDestinationPanel_8016D8C){ R0, R3 };
}

typedef struct { u32 r3, r5, r6, r7; bool z, n; } call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_landOnDestinationPanel_8016D8C;
/* register form: generated wrapper: battle_objectCheckPanelByAlliance_800E5AC has no typed C interface yet */
static inline call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_landOnDestinationPanel_8016D8C call_battle_objectCheckPanelByAlliance_800E5AC_battleObject_landOnDestinationPanel_8016D8C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_objectCheckPanelByAlliance_800E5AC);
    return (call_battle_objectCheckPanelByAlliance_800E5AC_result_battleObject_landOnDestinationPanel_8016D8C){ R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_reservePanel_result_battleObject_landOnDestinationPanel_8016D8C;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_battleObject_landOnDestinationPanel_8016D8C call_object_reservePanel_battleObject_landOnDestinationPanel_8016D8C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_battleObject_landOnDestinationPanel_8016D8C){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_coordinates_from_panels(u32 battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_landOnDestinationPanel_8016D8C(u32 battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

typedef struct { u32 r0, r1, r2, r3, r6; bool z, n, c, v; } call_object_updateCollisionPanels_result_battleObject_landOnDestinationPanel_8016D8C;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_battleObject_landOnDestinationPanel_8016D8C call_object_updateCollisionPanels_battleObject_landOnDestinationPanel_8016D8C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_battleObject_landOnDestinationPanel_8016D8C){ R0, R1, R2, R3, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r5, r6; } call_object_setPanelsFromCoordinates_result_battleObject_landOnDestinationPanel_8016D8C;
/* register form: generated wrapper: object_setPanelsFromCoordinates has no typed C interface yet */
static inline call_object_setPanelsFromCoordinates_result_battleObject_landOnDestinationPanel_8016D8C call_object_setPanelsFromCoordinates_battleObject_landOnDestinationPanel_8016D8C(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setPanelsFromCoordinates);
    return (call_object_setPanelsFromCoordinates_result_battleObject_landOnDestinationPanel_8016D8C){ R5, R6 };
}

typedef struct {
    u32 nextX;
    u32 nextY;
} LandingResult;

static LandingResult land_on_destination_panel(u32 object_addr, u32 nextX, u32 nextY) {
    BattleObject *object = G(BattleObject, object_addr);
    call_object_getCoordinatesForPanels_result_battleObject_landOnDestinationPanel_8016D8C destination =
        call_object_getCoordinatesForPanels_battleObject_landOnDestinationPanel_8016D8C(
            object->FuturePanelX,
            object->FuturePanelY);

    /* Reaching the destination on either axis completes this step. */
    u32 oldX = LD32(object_addr + oBattleObject_X);
    u32 newX = oldX + object->XVelocity;
    ST32(object_addr + oBattleObject_X, newX);

    if (!call_IsR2BetweenR0AndR1_battleObject_landOnDestinationPanel_8016D8C(newX, oldX, destination.r0).r0) {
        u32 oldY = LD32(object_addr + oBattleObject_Y);
        u32 newY = oldY + object->YVelocity;
        ST32(object_addr + oBattleObject_Y, newY);

        if (!call_IsR2BetweenR0AndR1_battleObject_landOnDestinationPanel_8016D8C(newY, oldY, destination.r1).r0) {
            /* Still moving between panels. */
            call_object_setPanelsFromCoordinates_battleObject_landOnDestinationPanel_8016D8C(object_addr);
            call_object_updateCollisionPanels_battleObject_landOnDestinationPanel_8016D8C(object_addr);
            return (LandingResult){ nextX, nextY };
        }
    }

    call_object_removePanelReserve_battleObject_landOnDestinationPanel_8016D8C(
        object->FuturePanelX,
        object->FuturePanelY, object_addr);

    u32 panel = call_object_getPanelDataOffset_battleObject_landOnDestinationPanel_8016D8C(
        object->FuturePanelX,
        object->FuturePanelY).r0;

    /* Ice extends the slide unless the object is Aqua element. */
    if (G(PanelData, panel)->Type == 7) {
        CollisionData *collision = G(CollisionData, object->CollisionDataPtr);
        if (collision->PrimaryElement != 2) {
            u32 steps = object->PhaseInitialized;
            object->PhaseInitialized = steps + 1;
        }
    }

    s32 stepsLeft = (s32)object->PhaseInitialized - 1;
    object->PhaseInitialized = stepsLeft;

    if (stepsLeft > 0) {
        /* Continue in the same direction if the next panel is available. */
        nextX = (u32)object->FuturePanelX + (u32)(s8)object->ContactPanelOffsetX;
        nextY = (u32)object->FuturePanelY + (u32)(s8)object->ContactOffsetY;

        if (!call_battle_objectCheckPanelByAlliance_800E5AC_battleObject_landOnDestinationPanel_8016D8C(
                nextX, nextY, object_addr).z) {
            object->FuturePanelX = nextX;
            object->FuturePanelY = nextY;
            call_object_reservePanel_battleObject_landOnDestinationPanel_8016D8C(nextX, nextY, object_addr);
            return (LandingResult){ nextX, nextY };
        }
    }

    /* Finish movement at the center of the destination panel. */
    object->PanelXY = object->FuturePanelXY;
    call_object_setCoordinatesFromPanels_battleObject_landOnDestinationPanel_8016D8C(object_addr);
    call_object_updateCollisionPanels_battleObject_landOnDestinationPanel_8016D8C(object_addr);
    object->CurPhase = 0x14;
    object->MoveSubState = 8;

    return (LandingResult){ nextX, nextY };
}

Next battleObject_landOnDestinationPanel_8016D8C(void) {
    LandingResult result = land_on_destination_panel(R5, R6, R7);
    R6 = result.nextX;
    R7 = result.nextY;
    RETURN_TO_CALLER();
}

/* ── battle_objectCountdownPhaseOrReset_8016E3C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_battle_objectCountdownPhaseOrReset_8016E3C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct {
    u32 collision_data;
    u32 object_flags2;
} call_object_clearFlag2_result_battle_objectCountdownPhaseOrReset_8016E3C;

/* register form: generated wrapper: object_clearFlag2 has no typed C interface yet */
static inline call_object_clearFlag2_result_battle_objectCountdownPhaseOrReset_8016E3C call_object_clearFlag2_battle_objectCountdownPhaseOrReset_8016E3C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag2);
    return (call_object_clearFlag2_result_battle_objectCountdownPhaseOrReset_8016E3C){ R1, R2 };
}

enum {
    PHASE_RESET_OBJECT_FLAGS1 = 0x101000,
    PHASE_RESET_OBJECT_FLAGS2 = 0x10
};

static void battle_object_countdown_phase_or_reset(BattleObject *obj, u32 object_addr) {
    /* The phase expires when the countdown underflows. */
    if (obj->CurPhase-- != 0)
        return;

    call_object_clearFlag_battle_objectCountdownPhaseOrReset_8016E3C(
        PHASE_RESET_OBJECT_FLAGS1, object_addr);
    call_object_clearFlag2_battle_objectCountdownPhaseOrReset_8016E3C(
        PHASE_RESET_OBJECT_FLAGS2, object_addr);

    /* Reset the AI and resume the saved state. */
    obj->AIType = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = obj->PendingStateAction;
    obj->PendingStateAction = 0;
}

Next battle_objectCountdownPhaseOrReset_8016E3C(void) {
    battle_object_countdown_phase_or_reset(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSprite_8016E64 ── */
/* register form: calls sprite_update outside this file, which has no typed C interface yet */
static u32 call_sprite_update(void) {
    GUEST_CALL(sprite_update);
    return R0;
}

/* register form: calls sprite_setAnimation outside this file, which has no typed C interface yet */
static void call_sprite_setAnimation(u32 anim) {
    R0 = anim;
    GUEST_CALL(sprite_setAnimation);
}

/* register form: calls sprite_loadAnimationData outside this file, which has no typed C interface yet */
static void call_sprite_loadAnimationData(void) {
    GUEST_CALL(sprite_loadAnimationData);
}

/* register form: calls battle_isTimeStop outside this file, which has no typed C interface yet */
static bool call_battle_isTimeStop(void) {
    GUEST_CALL(battle_isTimeStop);
    return !ZERO_FLAG();
}

/* register form: calls battle_isPaused outside this file, which has no typed C interface yet */
static bool call_battle_isPaused(void) {
    GUEST_CALL(battle_isPaused);
    return !ZERO_FLAG();
}

/* register form: calls GetBattleMode outside this file, which has no typed C interface yet */
static u32 call_GetBattleMode_sub_8016E64(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

/* register form: calls object_getFlag outside this file, which has no typed C interface yet */
static u32 call_object_getFlag(void) {
    GUEST_CALL(object_getFlag);
    return R0;
}

/* register form: calls object_getFlag2 outside this file, which has no typed C interface yet */
static u32 call_object_getFlag2(void) {
    GUEST_CALL(object_getFlag2);
    return R0;
}

/* Drives one battle object's sprite animation, gated on several conditions.
 * Side effect: writes oBattleObject_CurAnimCopy, calls sprite_update. */
static void update_battle_object_sprite(u32 obj_addr) {
    BattleObject *obj = G(BattleObject, obj_addr);
    /* TST header_flags, #8  -> bne early-out (no r0/r1/flags change in adapter) */
    u8 header_flags = obj->Flags;
    if (header_flags & 8)
        return;

    if (call_battle_isTimeStop())                 /* bne early-out */
        return;

    u16 name_id = obj->NameID;
    if (name_id < BATTLE_OBJECT_NAME_ID_BLOCK_FIRST || name_id > BATTLE_OBJECT_NAME_ID_BLOCK_LAST) {
        u16 hp = obj->HP;
        if (hp == 0)                              /* TST hp,hp -> beq early-out */
            return;
    }

    u32 mode = call_GetBattleMode_sub_8016E64();
    if (mode != 1) {                              /* CMP #1 -> beq skip_pause */
        if (call_battle_isPaused())               /* bne early-out */
            return;
    }

    /* TST getFlag, #0x80110C00 */
    if (call_object_getFlag() & 0x80110C00)
        return;
    /* TST getFlag2, #8 */
    if (call_object_getFlag2() & 8)
        return;

    u8 cur_anim = obj->CurAnim;
    if (cur_anim != obj->CurAnimCopy) {
        call_sprite_setAnimation(cur_anim);
        call_sprite_loadAnimationData();
        obj->CurAnimCopy = cur_anim;
    }

    call_sprite_update();
}

Next battleObject_updateSprite_8016E64(void) {
    update_battle_object_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseByPaused_80170C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 paused, battle_state;
    bool z, n;
} call_battle_isPaused_result_battleObject_dispatchPhaseByPaused_80170C4;

/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_battleObject_dispatchPhaseByPaused_80170C4 call_battle_isPaused_battleObject_dispatchPhaseByPaused_80170C4(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_battleObject_dispatchPhaseByPaused_80170C4){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

static void call_phase_handler_battleObject_dispatchPhaseByPaused_80170C4(u32 phase_offset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase_offset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the object's current phase handler while the battle is unpaused. */
static void dispatch_phase_unless_paused(BattleObject *object, const u32 *phase_handlers) {
    if (!call_battle_isPaused_battleObject_dispatchPhaseByPaused_80170C4().z)
        return;

    /* CurPhase is a byte offset into the phase handler table. */
    u32 phase_offset = object->CurPhase;
    u32 handler = phase_handlers[phase_offset / sizeof(*phase_handlers)];
    call_phase_handler_battleObject_dispatchPhaseByPaused_80170C4(phase_offset, handler);
}

Next battleObject_dispatchPhaseByPaused_80170C4(void) {
    dispatch_phase_unless_paused(G(BattleObject, R5), G(u32, A_off_80170DC));
    RETURN_TO_CALLER();
}

/* ── battleObject_destroy_80170E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

/* register form: generated wrapper: battle_ClearObjectCollisionResult_801A5E2 has no typed C interface yet */
static inline void call_battle_ClearObjectCollisionResult_801A5E2(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ClearObjectCollisionResult_801A5E2);
}

void battle_resetCollisionState(u32 battleObject);
/* generated wrapper: battle_resetCollisionState_80101C4 calls its typed function battle_resetCollisionState directly (C values, no guest registers) */
static inline void call_battle_resetCollisionState_80101C4(u32 battleObject) {
    battle_resetCollisionState(battleObject);
}

void clear_pwr_atk_state(u32 battle_object);
/* generated wrapper: battleObject_clearPwrAtkState_8012EA8 calls its typed function clear_pwr_atk_state directly (C values, no guest registers) */
static inline void call_battleObject_clearPwrAtkState_8012EA8(u32 battle_object) {
    clear_pwr_atk_state(battle_object);
}

typedef struct { u32 scanCursor, searchValue, matchIndex, tableBase, loopCount; } call_releaseSlotByValue_801DC36_result;
/* register form: generated wrapper: releaseSlotByValue_801DC36 has no typed C interface yet */
static inline call_releaseSlotByValue_801DC36_result call_releaseSlotByValue_801DC36(u32 r5) {
    R5 = r5;
    GUEST_CALL(releaseSlotByValue_801DC36);
    return (call_releaseSlotByValue_801DC36_result){ R2, R3, R4, R6, R7 };
}

typedef struct { u32 facing; } call_object_getFlip_result;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result call_object_getFlip(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result){ R0 };
}

typedef struct { u32 spriteWork2, spriteWork3; bool carry, overflow; } call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void clear_AI_data_and_barrier(u32 battleObject);
/* generated wrapper: battle_clearAIDataAndBarrier_801A7F4 calls its typed function clear_AI_data_and_barrier directly (C values, no guest registers) */
static inline void call_battle_clearAIDataAndBarrier_801A7F4(u32 battleObject) {
    clear_AI_data_and_barrier(battleObject);
}

typedef struct { u32 allianceCount; } call_relatedToIsBattleOver_800A11C_result;
/* register form: generated wrapper: relatedToIsBattleOver_800A11C has no typed C interface yet */
static inline call_relatedToIsBattleOver_800A11C_result call_relatedToIsBattleOver_800A11C(u32 r5) {
    R5 = r5;
    GUEST_CALL(relatedToIsBattleOver_800A11C);
    return (call_relatedToIsBattleOver_800A11C_result){ R2 };
}

typedef struct { u32 eventArg1, eventArg2, eventArg4, eventArg5, eventArg6, eventArg7; bool carry, overflow; } call_battle_dispatchDestroyEvents_802EF5C_result;
/* register form: generated wrapper: battle_dispatchDestroyEvents_802EF5C has no typed C interface yet */
static inline call_battle_dispatchDestroyEvents_802EF5C_result call_battle_dispatchDestroyEvents_802EF5C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_dispatchDestroyEvents_802EF5C);
    return (call_battle_dispatchDestroyEvents_802EF5C_result){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tear down a battle object: clear its collision and attack state, release its
 * slot, clear its held chips and chip id, reapply its flip, clear AI data, fire
 * destroy events, and set its phase to 4. Returns the battle object as the last
 * callee (the destroy-events dispatch) leaves it; the reset and PwrAtk callees
 * leave it unchanged. */
static u32 destroy_battle_object_battleObject_destroy_80170E4(u32 battleObject) {
    BattleObject *obj = G(BattleObject, battleObject);
    u32 facing;
    u32 objectAfterDispatch;

    call_object_clearCollisionRegion(battleObject);
    call_battle_ClearObjectCollisionResult_801A5E2(battleObject);
    call_battle_resetCollisionState_80101C4(battleObject);
    call_battleObject_clearPwrAtkState_8012EA8(battleObject);
    call_releaseSlotByValue_801DC36(battleObject);

    /* No chips held; chip id becomes -1 (no chip selected). */
    obj->ChipsHeld = 0;
    obj->Chip = 0xFFFF;

    /* Reapply the object's current facing to its sprite. */
    facing = call_object_getFlip(battleObject).facing;
    call_sprite_setFlip(facing, battleObject);

    call_battle_clearAIDataAndBarrier_801A7F4(battleObject);

    /* Param2 == 0 (the original's bge skips for values >= 1): run the battle-over check. */
    if (obj->Param2 == 0)
        call_relatedToIsBattleOver_800A11C(battleObject);

    objectAfterDispatch = call_battle_dispatchDestroyEvents_802EF5C(battleObject).eventArg5;
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    return objectAfterDispatch;
}

/* Tear down a battle object (see destroy_battle_object_battleObject_destroy_80170E4). */
void battleObject_destroy(u32 battleObject) {
    destroy_battle_object_battleObject_destroy_80170E4(battleObject);
}

/* battleObject_destroy_80170E4(r5 = battle object) -> r0 = 4, r5 = the object */
Next battleObject_destroy_80170E4(void) {
    R5 = destroy_battle_object_battleObject_destroy_80170E4(R5);
    R0 = 4;
    RETURN_TO_CALLER();
}

/* ── battleObject_runWindRecoveryState_8017122 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battleObject_runWindRecoveryState_8017122;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battleObject_runWindRecoveryState_8017122 call_battle_isTimeStop_battleObject_runWindRecoveryState_8017122(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battleObject_runWindRecoveryState_8017122){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5, r6; } call_battle_spawnLinkedObject_80E1A6A_result;
/* register form: generated wrapper: battle_spawnLinkedObject_80E1A6A has no typed C interface yet */
static inline call_battle_spawnLinkedObject_80E1A6A_result call_battle_spawnLinkedObject_80E1A6A(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_spawnLinkedObject_80E1A6A);
    return (call_battle_spawnLinkedObject_80E1A6A_result){ R5, R6 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battleObject_runWindRecoveryState_8017122;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battleObject_runWindRecoveryState_8017122 call_spawn_t1_0x0_EffectObject_battleObject_runWindRecoveryState_8017122(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battleObject_runWindRecoveryState_8017122){ R0, R2, R3, R4, R5, R6, R7 };
}

void clear_alliance_target_slot_if_self(u32 battle_object);
/* generated wrapper: battle_ClearAllianceTargetSlotIfSelf_802CDD0 calls its typed function clear_alliance_target_slot_if_self directly (C values, no guest registers) */
static inline void call_battle_ClearAllianceTargetSlotIfSelf_802CDD0(u32 battle_object) {
    clear_alliance_target_slot_if_self(battle_object);
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_object_removePanelReserve_result;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result call_object_removePanelReserve_battleObject_runWindRecoveryState_8017122(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_notifySpawnerIfPresent_80E1A86 has no typed C interface yet */
static inline void call_sub_80E1A86(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_notifySpawnerIfPresent_80E1A86);
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_getObjectNameID_8011020_result;
/* register form: generated wrapper: battle_getObjectNameID_8011020 has no typed C interface yet */
static inline call_battle_getObjectNameID_8011020_result call_battle_getObjectNameID_8011020(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getObjectNameID_8011020);
    return (call_battle_getObjectNameID_8011020_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; bool c, v; } call_RemoveGivenAliveBattleActorFromList_result;
/* register form: generated wrapper: RemoveGivenAliveBattleActorFromList has no typed C interface yet */
static inline call_RemoveGivenAliveBattleActorFromList_result call_RemoveGivenAliveBattleActorFromList(u32 r0) {
    R0 = r0;
    GUEST_CALL(RemoveGivenAliveBattleActorFromList);
    return (call_RemoveGivenAliveBattleActorFromList_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_forceWhitePalette_result;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result call_sprite_forceWhitePalette(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Results of one frame of the wind-recovery state, as the original leaves them.
 * r4 and r7 are preserved registers: the callee wrappers leave them holding
 * their own values, so the entry values are carried through here. */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
    u32 r4;
    u32 r7;
} WindRecoveryRegs;

/* One frame of the wind-recovery state for battle object `object`.
 * entryR1 and entryR3 are what the original leaves in r1 and r3 on paths that
 * make no call that sets them; entryR4 and entryR7 are the preserved registers. */
static WindRecoveryRegs windRecovery_tick(u32 object, u32 entryR1, u32 entryR3,
                                          u32 entryR4, u32 entryR7) {
    WindRecoveryRegs out;
    AIData *aiData;
    s32 timer;

    out.r1 = entryR1;
    out.r3 = entryR3;
    out.r4 = entryR4;
    out.r7 = entryR7;

    /* First frame: start the recovery and spawn its effects. */
    if (G(BattleObject, object)->PhaseInitialized == 0) {
        call_battle_isTimeStop_result_battleObject_runWindRecoveryState_8017122 timeStop = call_battle_isTimeStop_battleObject_runWindRecoveryState_8017122();
        if (!timeStop.z) {
            /* Time is stopped: try again next frame. */
            out.r1 = timeStop.r1;
            out.r5 = object;
            return out;
        }

        G(BattleObject, object)->PreventAnim = 0;
        G(BattleObject, object)->RelatedObject1Ptr = 0;
        aiData = G(AIData, G(BattleObject, object)->AIDataPtr);
        aiData->TempAttackObjectPtr = 0;
        G(BattleObject, object)->CurAnim = CUR_ANIM_SETTLE;

        call_battle_spawnLinkedObject_80E1A6A_result linked =
            call_battle_spawnLinkedObject_80E1A6A(timeStop.r1, (u32)(uintptr_t)aiData, entryR3, 1,
                                                  object, (u32)(uintptr_t)aiData + 0x74);
        object = linked.r5;

        /* Spawn the wind effect from the three words at object+0x34,
         * with the third shifted up by 0x20 << 16. */
        u32 effectSrc = object + 0x34;
        call_spawn_t1_0x0_EffectObject_result_battleObject_runWindRecoveryState_8017122 effect =
            call_spawn_t1_0x0_EffectObject_battleObject_runWindRecoveryState_8017122(LD32(effectSrc),
                                           LD32(effectSrc + 4),
                                           LD32(effectSrc + 8) + (0x20u << 16),
                                           3);
        ST16(effect.r0 + oBattleObject_Timer, BATTLE_OBJECT_TIMER_TIMED_DESTROY_DELAY);
        object = effect.r5;
        G(BattleObject, object)->Timer = BATTLE_OBJECT_TIMER_TIMED_DESTROY_DELAY;
        G(BattleObject, object)->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
        out.r1 = 0x5A;
        out.r3 = effect.r3;
    }

    /* Count the timer down. */
    timer = (u32)G(BattleObject, object)->Timer - 1;
    G(BattleObject, object)->Timer = timer;

    if (timer < 0) {
        /* Time is up: release the panel and alliance links, then destroy the object. */
        call_battle_ClearAllianceTargetSlotIfSelf_802CDD0(object);
        call_object_removePanelReserve_battleObject_runWindRecoveryState_8017122(G(BattleObject, object)->FuturePanelX,
                                       G(BattleObject, object)->FuturePanelY,
                                       object);

        aiData = G(AIData, G(BattleObject, object)->AIDataPtr);
        call_sub_80E1A86(aiData->SpawnedSourceObjectPtr);
        object = call_battle_getObjectNameID_8011020(object).r5;

        call_RemoveGivenAliveBattleActorFromList_result removed =
            call_RemoveGivenAliveBattleActorFromList(object);

        u8 flags = G(ObjectHeader, object)->Flags;
        G(ObjectHeader, object)->Flags = flags & ~2u;
        G(BattleObject, object)->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

        out.r1 = 2;
        out.r3 = removed.r3;
        out.r5 = object;
        return out;
    }

    /* Still running: flash white when bit 1 of the timer is set. */
    out.r5 = object;
    if ((timer >> 1) & 1) {
        call_sprite_forceWhitePalette_result white = call_sprite_forceWhitePalette(object);
        out.r1 = white.r1;
        out.r3 = white.r3;
    }
    return out;
}

/* battleObject_runWindRecoveryState_8017122 (0x08017122) */
Next battleObject_runWindRecoveryState_8017122(void) {
    WindRecoveryRegs res = windRecovery_tick(R5, R1, R3, R4, R7);
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    /* register form: the wrappers leave r4/r7 holding their own values; the
     * original pops the entry values back from its stack, so restore them. */
    R4 = res.r4;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_runDestroyPhaseUnlessPaused_80171A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 pausedFlag, gameState; bool z, n; } call_battle_isPaused_result_sub_80171A6;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_sub_80171A6 call_battle_isPaused_sub_80171A6(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_sub_80171A6){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Look up the phase handler in the jump table and call it. The handler is entered
 * with the phase offset in the first argument register and its own address in the
 * second, as the original leaves them. */
static void call_phase_handler_sub_80171A6(u32 phase) { /* register form: calls through a guest code address read from a jump table with no struct */
    u32 handler = LD32(A_off_80171C0 + phase);   /* no struct: destroy phase handler jump table */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Unless the battle is paused, run the handler for the object's current phase:
 * destroy and mute music, white flash vanish, or step once the fade ends. */
static void update_destroy_phase(BattleObject *object) {
    if (!call_battle_isPaused_sub_80171A6().z)          /* Z clear while paused */
        return;

    u32 phase = object->CurPhase;   /* byte offset into the table */
    call_phase_handler_sub_80171A6(phase);
}

/* battleObject_runDestroyPhaseUnlessPaused_80171A6(r5 = battle object) */
Next battleObject_runDestroyPhaseUnlessPaused_80171A6(void) {
    update_destroy_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_destroyAndMuteMusic ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first, second, object; } call_battleObject_destroy_80170E4_result;
/* register form: generated wrapper: battleObject_destroy_80170E4 has no typed C interface yet */
static inline call_battleObject_destroy_80170E4_result call_battleObject_destroy_80170E4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_destroy_80170E4);
    return (call_battleObject_destroy_80170E4_result){ R0, R2, R5 };
}

typedef struct { u32 out_a, out_b, out_c, out_d, out_e, out_f, out_g, out_h; bool z, n, c, v; } call_musicGameState_8000784_result;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result call_musicGameState_8000784(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result){ R0, R1, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tear down the battle object, then call the music routine that silences the battle track.
 * musicGameState_8000784 takes the two values the destroy routine leaves behind.
 * The output registers are all left behind by the two callees. */
static void destroy_battle_and_mute_music(u32 battle_object) {
    call_battleObject_destroy_80170E4_result destroyed = call_battleObject_destroy_80170E4(battle_object);

    call_musicGameState_8000784(destroyed.first, destroyed.second);
}

/* battle_destroyAndMuteMusic: battle object arrives in R5; the toolkit register is not used */
Next battle_destroyAndMuteMusic(void) {
    destroy_battle_and_mute_music(R5);
    RETURN_TO_CALLER();
}

/* ── battle_whiteFlashVanishHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battle_isTimeStop_result_battle_whiteFlashVanishHandler;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_whiteFlashVanishHandler call_battle_isTimeStop_battle_whiteFlashVanishHandler(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_whiteFlashVanishHandler){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r6; bool c, v; } call_battle_spawnLinkedObject_80E1A6A_result_battle_whiteFlashVanishHandler;
/* register form: generated wrapper: battle_spawnLinkedObject_80E1A6A has no typed C interface yet */
static inline call_battle_spawnLinkedObject_80E1A6A_result_battle_whiteFlashVanishHandler call_battle_spawnLinkedObject_80E1A6A_battle_whiteFlashVanishHandler(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r7) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_spawnLinkedObject_80E1A6A);
    return (call_battle_spawnLinkedObject_80E1A6A_result_battle_whiteFlashVanishHandler){ R1, R2, R3, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battle_whiteFlashVanishHandler;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_whiteFlashVanishHandler call_spawn_t1_0x0_EffectObject_battle_whiteFlashVanishHandler(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_whiteFlashVanishHandler){ R0, R2, R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: battle_ClearAllianceTargetSlotIfSelf_802CDD0 has no typed C interface yet */
static inline void call_battle_ClearAllianceTargetSlotIfSelf_802CDD0_battle_whiteFlashVanishHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_ClearAllianceTargetSlotIfSelf_802CDD0);
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_object_removePanelReserve_result_battle_whiteFlashVanishHandler;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_battle_whiteFlashVanishHandler call_object_removePanelReserve_battle_whiteFlashVanishHandler(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_battle_whiteFlashVanishHandler){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: battle_notifySpawnerIfPresent_80E1A86 has no typed C interface yet */
static inline void call_sub_80E1A86_battle_whiteFlashVanishHandler(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_notifySpawnerIfPresent_80E1A86);
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_getObjectNameID_8011020_result_battle_whiteFlashVanishHandler;
/* register form: generated wrapper: battle_getObjectNameID_8011020 has no typed C interface yet */
static inline call_battle_getObjectNameID_8011020_result_battle_whiteFlashVanishHandler call_battle_getObjectNameID_8011020_battle_whiteFlashVanishHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getObjectNameID_8011020);
    return (call_battle_getObjectNameID_8011020_result_battle_whiteFlashVanishHandler){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; } call_RemoveGivenAliveBattleActorFromList_result_battle_whiteFlashVanishHandler;
/* register form: generated wrapper: RemoveGivenAliveBattleActorFromList has no typed C interface yet */
static inline call_RemoveGivenAliveBattleActorFromList_result_battle_whiteFlashVanishHandler call_RemoveGivenAliveBattleActorFromList_battle_whiteFlashVanishHandler(u32 r0) {
    R0 = r0;
    GUEST_CALL(RemoveGivenAliveBattleActorFromList);
    return (call_RemoveGivenAliveBattleActorFromList_result_battle_whiteFlashVanishHandler){ R2 };
}

typedef struct { u32 r1, r2, r3, r5; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R3, R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_forceWhitePalette_result_battle_whiteFlashVanishHandler;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_battle_whiteFlashVanishHandler call_sprite_forceWhitePalette_battle_whiteFlashVanishHandler(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_battle_whiteFlashVanishHandler){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Frames between the vanish starting and the object being removed. */
#define VANISH_FRAMES 0x5A

/* NameIDs in this range keep their current animation while vanishing. */
#define KEEP_ANIM_NAME_FIRST 0x173
#define KEEP_ANIM_NAME_LAST  0x17E

/* Whatever ends up in r1 and r3, which callers read back. */
typedef struct {
    u32 r1;
    u32 r3;
} VanishRegs;

/* Vanish an object behind a white flash.
 * First frame (once time is not stopped): freeze its pose, spawn the effects and start the timer.
 * Every frame after: blink the sprite white. When the timer runs out, release the object's
 * target slot, panel reservation and actor list entry, fade the screen and advance the phase.
 * self is the battle object; r1 and r3 are the register values on entry. */
static VanishRegs white_flash_vanish(u32 self, u32 r1, u32 r3) {
    VanishRegs regs = { r1, r3 };

    if (G(BattleObject, self)->PhaseInitialized == 0) {
        call_battle_isTimeStop_result_battle_whiteFlashVanishHandler time_stop = call_battle_isTimeStop_battle_whiteFlashVanishHandler();
        regs.r1 = time_stop.r1;
        if (!time_stop.z)
            return regs;

        G(BattleObject, self)->PreventAnim = 0;
        G(BattleObject, self)->RelatedObject1Ptr = 0;
        u32 ai_data = G(BattleObject, self)->AIDataPtr;
        G(AIData, ai_data)->TempAttackObjectPtr = 0;

        u32 name_id = G(BattleObject, self)->NameID;
        /* The last bound compared against is still in r1 for the spawn call. */
        u32 name_bound = KEEP_ANIM_NAME_FIRST;
        bool keep_anim = false;
        if (name_id >= KEEP_ANIM_NAME_FIRST) {
            name_bound = KEEP_ANIM_NAME_LAST;
            keep_anim = name_id <= KEEP_ANIM_NAME_LAST;
        }
        if (!keep_anim)
            G(BattleObject, self)->CurAnim = CUR_ANIM_SETTLE;

        call_battle_spawnLinkedObject_80E1A6A_result_battle_whiteFlashVanishHandler linked =
            call_battle_spawnLinkedObject_80E1A6A_battle_whiteFlashVanishHandler(name_bound, ai_data, regs.r3, 1, self,
                                                  G(BattleObject, self)->AIDataPtr + 0x74);
        self = linked.r5;

        /* Effect at the object's position (three words from +0x34), with the third raised by 0x200000. */
        u32 position = self + 0x34;
        u32 x = LD32(position);
        u32 y = LD32(position + 4);
        u32 z = LD32(position + 8) + 0x200000;
        call_spawn_t1_0x0_EffectObject_result_battle_whiteFlashVanishHandler effect = call_spawn_t1_0x0_EffectObject_battle_whiteFlashVanishHandler(x, y, z, 3);
        self = effect.r5;
        regs.r1 = VANISH_FRAMES;
        regs.r3 = effect.r3;

        ST16(effect.r0 + oBattleObject_Timer, VANISH_FRAMES);
        G(BattleObject, self)->Timer = VANISH_FRAMES;
        G(BattleObject, self)->PhaseInitialized = BATTLE_OBJECT_PHASE_DESPAWN;
    }

    s32 timer = (u32)G(BattleObject, self)->Timer - 1;
    G(BattleObject, self)->Timer = timer;

    if (timer >= 0) {
        /* White on 2 frames out of every 4. */
        if (timer & 2) {
            call_sprite_forceWhitePalette_result_battle_whiteFlashVanishHandler palette = call_sprite_forceWhitePalette_battle_whiteFlashVanishHandler(self);
            regs.r1 = palette.r1;
            regs.r3 = palette.r3;
        }
        return regs;
    }

    call_battle_ClearAllianceTargetSlotIfSelf_802CDD0_battle_whiteFlashVanishHandler(self);

    u32 panel_x = G(BattleObject, self)->FuturePanelX;
    u32 panel_y = G(BattleObject, self)->FuturePanelY;
    call_object_removePanelReserve_battle_whiteFlashVanishHandler(panel_x, panel_y, self);

    u32 ai_data = G(BattleObject, self)->AIDataPtr;
    call_sub_80E1A86_battle_whiteFlashVanishHandler(G(AIData, ai_data)->SpawnedSourceObjectPtr);

    self = call_battle_getObjectNameID_8011020_battle_whiteFlashVanishHandler(self).r5;
    call_RemoveGivenAliveBattleActorFromList_battle_whiteFlashVanishHandler(self);

    call_SetScreenFade_result fade = call_SetScreenFade(4, 4);

    call_battle_spawnLinkedObject_80E1A6A_result_battle_whiteFlashVanishHandler linked =
        call_battle_spawnLinkedObject_80E1A6A_battle_whiteFlashVanishHandler(fade.r1, fade.r2, fade.r3, 1, self,
                                              G(BattleObject, self)->AIDataPtr + 0x74);
    regs.r1 = linked.r1;
    regs.r3 = linked.r3;

    ST16(linked.r5 + oBattleObject_CurPhaseAndPhaseInitialized, BATTLE_OBJ_PHASE_VANISH);
    return regs;
}

/* battle_whiteFlashVanishHandler(r5 = battle object, r3) -> r1, r3 */
Next battle_whiteFlashVanishHandler(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    VanishRegs regs = white_flash_vanish(R5, R1, R3);
    R1 = regs.r1;
    R3 = regs.r3;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_stepOnFadeEnd ── */
/* Fade status bit that makes the object flash white. */
enum { FADE_STATUS_WHITE_FLASH_MASK = 2 };

/* Fade status is the first result; the other two are kept for the callee's contract. */
typedef struct { u32 fade_status, aux1, aux3; bool c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R0, R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 result, aux1, aux2, aux3; bool z, n, c, v; } call_sprite_forceWhitePalette_result_object_stepOnFadeEnd;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result_object_stepOnFadeEnd call_sprite_forceWhitePalette_object_stepOnFadeEnd(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result_object_stepOnFadeEnd){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* While the screen fade is running, make the sprite flicker white. Once the fade
 * has ended, move the object into its destroy state. object_addr is the guest
 * address of the same object, which the palette helper takes as a number. */
static void step_on_fade_end(BattleObject *object, u32 object_addr) {
    u32 fade_status = call_IsScreenFadeActive().fade_status;

    if (fade_status == 0) {
        /* Sets the state and clears action, phase and phase-initialized in one write. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* The flash-white bit of the fade status gates the white palette. */
    if (fade_status & FADE_STATUS_WHITE_FLASH_MASK)
        call_sprite_forceWhitePalette_object_stepOnFadeEnd(object_addr);
}

/* object_stepOnFadeEnd(battle object); the callees' results are left as they set them. */
Next object_stepOnFadeEnd(void) {
    step_on_fade_end(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}
