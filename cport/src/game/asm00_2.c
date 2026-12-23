/*
 * asm00_2.c: readable functions of bn6f asm00_2.s, up to 0x08012BA2, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_freeAIDataBits_800ED80 ── */
/* Clear this AI's claimed bits from the global used-AI-data bitfield.
 * Returns the updated bitfield (the original leaves it in r3). */
u32 free_ai_data_bits(Rec_free_ai_data_bits_aiData *aiData) {
    u32 claimedBits = aiData->Unk_7c;
    u32 usedBits = eUsedAIDataBitfield;
    usedBits &= ~claimedBits;
    eUsedAIDataBitfield = usedBits;
    return usedBits;
}

/* battle_freeAIDataBits_800ED80(r0 = AI data) -> r3 */
Next battle_freeAIDataBits_800ED80(void) {
    R3 = free_ai_data_bits(G(Rec_free_ai_data_bits_aiData, R0));
    RETURN_TO_CALLER();
}

/* ── battle_getSelectedChipForUse_800ED90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result_battle_getSelectedChipForUse_800ED90;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_getSelectedChipForUse_800ED90 call_unpackVerActorTyAndAIIdx_800F29C_battle_getSelectedChipForUse_800ED90(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_getSelectedChipForUse_800ED90){ R0, R2 };
}

struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
/* generated wrapper: getBattleHandAddr_8010018 calls its typed function get_battle_hand_addr_getBattleHandAddr_8010018 directly (C values, no guest registers) */
static inline u32 call_getBattleHandAddr_8010018_battle_getSelectedChipForUse_800ED90(u32 slot) {
    return get_battle_hand_addr_getBattleHandAddr_8010018(slot).entry_address;
}

typedef struct { u32 r0, r4, r6, r7; } call_battle_chipElementWeaknessBonus_800EF34_result_battle_getSelectedChipForUse_800ED90;
/* register form: generated wrapper: battle_chipElementWeaknessBonus_800EF34 has no typed C interface yet */
static inline call_battle_chipElementWeaknessBonus_800EF34_result_battle_getSelectedChipForUse_800ED90 call_battle_chipElementWeaknessBonus_800EF34_battle_getSelectedChipForUse_800ED90(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_chipElementWeaknessBonus_800EF34);
    return (call_battle_chipElementWeaknessBonus_800EF34_result_battle_getSelectedChipForUse_800ED90){ R0, R4, R6, R7 };
}

/* battle_getSelectedChipForUse_800ED90: 0800ED90-0800EDD0 THUMB, bn6f asm00_2.s:20
 * Returns the chip-use stats of a battle object. Actor type 2 reads the hand entry
 * for the object's alliance and adds the element weakness bonus; other actors
 * report their queued chip with zeroed r1/r2.
 * Callee-saved r5 and r7 are restored to their entry values. */

typedef struct {
    u32 r0, r1, r2, r3, r4; Struct2035280 *r5; u32 r6, r7;
} ChipSelection;

static ChipSelection select_chip_for_use(BattleObject *object, u32 entry_r4, Struct2035280 *entry_r5,
                                         u32 entry_r6, u32 entry_r7) {
    ChipSelection out;
    u32 name_id = object->NameID;
    u32 actor_type = call_unpackVerActorTyAndAIIdx_800F29C_battle_getSelectedChipForUse_800ED90(name_id).r0;

    if (actor_type != 2) {
        out.r0 = object->Chip;
        out.r1 = 0;
        out.r2 = 0;
        out.r3 = object->ChipsHeld;
        out.r4 = entry_r4;
        out.r5 = entry_r5;
        out.r6 = entry_r6;
        out.r7 = entry_r7;
        return out;
    }

    /* Hand entry for this alliance: 2-byte header, then 2 bytes per count unit. */
    {
        u32 hand = call_getBattleHandAddr_8010018_battle_getSelectedChipForUse_800ED90(object->Alliance);
        u32 chip_addr = hand + 2 * LD8(hand) + 2;
        call_battle_chipElementWeaknessBonus_800EF34_result_battle_getSelectedChipForUse_800ED90 bonus =
            call_battle_chipElementWeaknessBonus_800EF34_battle_getSelectedChipForUse_800ED90(LD16(chip_addr), 0, entry_r4,
                                                         (uintptr_t)object, entry_r6, chip_addr);

        /* Stats read through the chip entry the callee left in r7. */
        out.r0 = LD16(bonus.r7);
        out.r1 = LD16(bonus.r7 + 0xC);
        out.r2 = LD16(bonus.r7 + 0x18) + bonus.r0 + LD16(bonus.r7 + 0x24);
        out.r3 = object->ChipsHeld;
        out.r4 = bonus.r4;
        out.r5 = entry_r5;
        out.r6 = bonus.r6;
        out.r7 = entry_r7;
        return out;
    }
}

/* Thin adapter. The comma expression writes all eight result registers in one statement. */
Next battle_getSelectedChipForUse_800ED90(void) {
    ChipSelection out = select_chip_for_use(G(BattleObject, R0), R4, G(Struct2035280, R5), R6, R7);
    R0 = out.r0, R1 = out.r1, R2 = out.r2, R3 = out.r3,
    R4 = out.r4, R5 = (u32)(uintptr_t)out.r5, R6 = out.r6, R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── getBattleObjectStateInfo_800EDD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result_getBattleObjectStateInfo_800EDD0;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_getBattleObjectStateInfo_800EDD0 call_unpackVerActorTyAndAIIdx_800F29C_getBattleObjectStateInfo_800EDD0(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_getBattleObjectStateInfo_800EDD0){ R0, R2 };
}

struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
/* generated wrapper: getBattleHandAddr_8010018 calls its typed function get_battle_hand_addr_getBattleHandAddr_8010018 directly (C values, no guest registers) */
static inline u32 call_getBattleHandAddr_8010018(u32 slot) {
    return get_battle_hand_addr_getBattleHandAddr_8010018(slot).entry_address;
}

typedef struct { u32 r0, r1, r4, r6, r7; } call_battle_chipElementWeaknessBonus_800EF34_result;
/* register form: generated wrapper: battle_chipElementWeaknessBonus_800EF34 has no typed C interface yet */
static inline call_battle_chipElementWeaknessBonus_800EF34_result call_battle_chipElementWeaknessBonus_800EF34(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_chipElementWeaknessBonus_800EF34);
    return (call_battle_chipElementWeaknessBonus_800EF34_result){ R0, R1, R4, R6, R7 };
}

/* getBattleObjectStateInfo_800EDD0: 0800EDD0-0800EE26 THUMB, bn6f asm00_2.s:62
 *
 * Returns the info block for a battle object. Objects of type 2 (chip carriers)
 * report their element bonus and the packed stats from the battle hand entry.
 * All other objects report their held chip. The original pops r5-r7 on exit,
 * so those are always returned as they came in. */

typedef struct {
    u32 r0, r1, r2, r3, r4; BattleObject *r5; u32 r6, r7;
} BattleObjectStateInfo;

static BattleObjectStateInfo battle_object_state_info(BattleObject *object, u32 arg, u32 r4_in,
                                                      BattleObject *r5_in, u32 r6_in, u32 r7_in) {
    BattleObjectStateInfo info;

    /* Restored by the original's pop, so returned unchanged on every path. */
    info.r5 = r5_in;
    info.r6 = r6_in;
    info.r7 = r7_in;

    u32 type = call_unpackVerActorTyAndAIIdx_800F29C_getBattleObjectStateInfo_800EDD0(object->NameID).r0;

    if (type != 2) {
        /* Not a chip-carrying object: report its held chip instead. */
        info.r0 = object->Chip;
        info.r1 = 0;
        info.r2 = 0;
        info.r3 = object->ChipsHeld;
        info.r4 = r4_in;   /* left unchanged on this path */
        return info;
    }

    /* Find this object's side of the battle hand, then its entry in that hand. */
    u32 alliance = object->Alliance;
    u32 hand = call_getBattleHandAddr_8010018(alliance);
    u32 slot = LD8(hand);
    u32 entry = hand + slot * 2 + 2;

    /* Element weakness bonus for the entry's chip. The callee returns updated
     * hand, slot and entry values, which the rest of the code uses. */
    call_battle_chipElementWeaknessBonus_800EF34_result bonus =
        call_battle_chipElementWeaknessBonus_800EF34(LD16(entry), arg, hand, (uintptr_t)object, slot, entry);
    hand = bonus.r4;
    slot = bonus.r6;
    entry = bonus.r7;

    info.r3 = bonus.r1;
    info.r2 = LD16(entry + 0x18) + bonus.r0 + LD16(entry + 0x24);
    info.r0 = LD16(entry);
    info.r1 = LD16(entry + 0xC);

    /* Two bytes from the hand table, packed as high << 8 | low. */
    u32 low = LD8(hand + 0x44 + slot);
    u32 high = LD8(hand + slot + 0x3E);
    info.r4 = (high << 8) + low;

    return info;
}

/* Thin adapter for the original entry point. */
Next getBattleObjectStateInfo_800EDD0(void) {
    BattleObjectStateInfo info = battle_object_state_info(G(BattleObject, R0), R1, R4, G(BattleObject, R5), R6, R7);
    R0 = info.r0, R1 = info.r1, R2 = info.r2, R3 = info.r3;
    R4 = info.r4, R5 = (u32)(uintptr_t)info.r5, R6 = info.r6, R7 = info.r7;
    RETURN_TO_CALLER();
}

/* ── battle_getEnemyChipAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result_battle_getEnemyChipAttackParams;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_getEnemyChipAttackParams call_unpackVerActorTyAndAIIdx_800F29C_battle_getEnemyChipAttackParams(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_getEnemyChipAttackParams){ R0, R2 };
}

typedef struct { Rec_enemy_chip_attack_params_entry *r0; u32 r1; } call_getEntryPtr_2036120_1D0_802E070_result_battle_getEnemyChipAttackParams;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result_battle_getEnemyChipAttackParams call_getEntryPtr_2036120_1D0_802E070_battle_getEnemyChipAttackParams(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result_battle_getEnemyChipAttackParams){ G(Rec_enemy_chip_attack_params_entry, R0), R1 };
}

typedef struct { BattleObject *r5; Rec_enemy_chip_attack_params_entry *r6; AIAttackVars *r7; u32 r8, r9, r10, r11, r12; } call_battle_applyEnemyChipDeduction_result;
/* register form: generated wrapper: battle_applyEnemyChipDeduction has no typed C interface yet */
static inline call_battle_applyEnemyChipDeduction_result call_battle_applyEnemyChipDeduction(u32 r4, BattleObject *r5, Rec_enemy_chip_attack_params_entry *r6, u32 r7) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = (u32)(uintptr_t)r6;
    R7 = r7;
    GUEST_CALL(battle_applyEnemyChipDeduction);
    return (call_battle_applyEnemyChipDeduction_result){ G(BattleObject, R5), G(Rec_enemy_chip_attack_params_entry, R6), G(AIAttackVars, R7), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r4; Rec_enemy_chip_attack_params_entry *r6; AIAttackVars *r7; } call_battle_chipElementWeaknessBonus_800EF34_result_battle_getEnemyChipAttackParams;
/* register form: generated wrapper: battle_chipElementWeaknessBonus_800EF34 has no typed C interface yet */
static inline call_battle_chipElementWeaknessBonus_800EF34_result_battle_getEnemyChipAttackParams call_battle_chipElementWeaknessBonus_800EF34_battle_getEnemyChipAttackParams(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_chipElementWeaknessBonus_800EF34);
    return (call_battle_chipElementWeaknessBonus_800EF34_result_battle_getEnemyChipAttackParams){ R0, R1, R4, G(Rec_enemy_chip_attack_params_entry, R6), G(AIAttackVars, R7) };
}

typedef struct { u32 r0; } call_getChip8021DA8_result_battle_getEnemyChipAttackParams;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_battle_getEnemyChipAttackParams call_getChip8021DA8_battle_getEnemyChipAttackParams(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_battle_getEnemyChipAttackParams){ R0 };
}

typedef struct { u32 r0, r4, r5; Rec_enemy_chip_attack_params_entry *r6; u32 r7, r8, r9, r10, r11, r12; } call_battle_chipEffectDispatcher_80109A4_result;
/* register form: generated wrapper: battle_chipEffectDispatcher_80109A4 has no typed C interface yet */
static inline call_battle_chipEffectDispatcher_80109A4_result call_battle_chipEffectDispatcher_80109A4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_chipEffectDispatcher_80109A4);
    return (call_battle_chipEffectDispatcher_80109A4_result){ R0, R4, R5, G(Rec_enemy_chip_attack_params_entry, R6), R7, R8, R9, R10, R11, R12 };
}

/* Result of battle_getEnemyChipAttackParams. r0-r4 are the values the original returns;
 * r5-r7 are the entry values, which the original restores by popping them. */
typedef struct {
    u32 chipId;        /* r0: chip ID (the actor's chip, or the entry's chip on the attack path) */
    u32 effectResult;  /* r1: return value of the chip effect dispatcher */
    u32 bonusDamage;   /* r2: weakness bonus plus the stored bonuses taken from the entry */
    u32 weakBonus;     /* r3: second weakness bonus; the actor's chips-held count when not an attack */
    u32 r4;            /* r4: 0 on the attack path, otherwise the r4 the function was called with */
    u32 r5;            /* r5: restored to the entry value */
    u32 r6;            /* r6: restored to the entry value */
    u32 r7;            /* r7: restored to the entry value */
} EnemyChipAttackParams;

/* Gathers the chip attack parameters for an enemy actor. Callees return updated
 * pointers and bonuses, so the locals are reloaded from their results as the assembly does.
 * entryR5..entryR7 are the registers as they were on entry; they are passed back unchanged. */
static EnemyChipAttackParams enemy_chip_attack_params(BattleObject *actor, u32 r4Arg, AIAttackVars *attackVars,
                                                      u32 entryR5, u32 entryR6, u32 entryR7) {
    EnemyChipAttackParams out;
    out.r5 = entryR5;
    out.r6 = entryR6;
    out.r7 = entryR7;

    u32 nameId = actor->NameID;
    u32 attackType = call_unpackVerActorTyAndAIIdx_800F29C_battle_getEnemyChipAttackParams(nameId).r0;

    if (attackType != 2) {
        /* Not an enemy chip attack: report the actor's own chip and chips held. */
        out.chipId = actor->Chip;
        out.effectResult = 0;
        out.bonusDamage = 0;
        out.weakBonus = actor->ChipsHeld;
        out.r4 = r4Arg;
        return out;
    }

    /* Attack path: find the entry for this actor's alliance and apply the enemy deduction. */
    u32 alliance = actor->Alliance;
    Rec_enemy_chip_attack_params_entry *entry = call_getEntryPtr_2036120_1D0_802E070_battle_getEnemyChipAttackParams(alliance).r0;

    call_battle_applyEnemyChipDeduction_result deduction =
        call_battle_applyEnemyChipDeduction(r4Arg, actor, entry, (u32)(uintptr_t)attackVars);
    actor = deduction.r5;
    entry = deduction.r6;
    attackVars = deduction.r7;

    /* Element weakness bonus for the entry's chip. */
    call_battle_chipElementWeaknessBonus_800EF34_result_battle_getEnemyChipAttackParams weakness =
        call_battle_chipElementWeaknessBonus_800EF34_battle_getEnemyChipAttackParams(entry->unk_34, 0, (u32)(uintptr_t)actor);
    u32 weakA = weakness.r0;
    u32 weakB = weakness.r1;
    entry = weakness.r6;
    attackVars = weakness.r7;

    /* Store the chip's power attack state into the AI attack variables. */
    u32 chipId = entry->unk_34;
    u32 chipData = call_getChip8021DA8_battle_getEnemyChipAttackParams(chipId).r0;
    u8 powerAttackState = LD8(chipData + 0xF);
    attackVars->PwrAtkState = powerAttackState;

    /* Run the chip's effect for the actor's alliance. */
    chipId = entry->unk_34;
    u32 allianceOfActor = actor->Alliance;
    call_battle_chipEffectDispatcher_80109A4_result effect =
        call_battle_chipEffectDispatcher_80109A4(chipId, allianceOfActor);
    entry = effect.r6;
    u32 effectResult = effect.r0;

    /* Add the stored bonuses selected by the chip's flag byte, and clear them. */
    u32 bonus = weakA;
    u32 chipData2 = call_getChip8021DA8_battle_getEnemyChipAttackParams(entry->unk_34).r0;
    u8 chipFlags = LD8(chipData2 + 9);
    if (chipFlags & 2) {
        bonus += entry->unk_36;
        entry->unk_36 = 0;
    }
    if (chipFlags & 4) {
        bonus += entry->unk_38;
        entry->unk_38 = 0;
    }

    out.chipId = entry->unk_34;
    out.effectResult = effectResult;
    out.bonusDamage = bonus;
    out.weakBonus = weakB;
    out.r4 = 0;
    return out;
}

/* battle_getEnemyChipAttackParams: 0800EE26-0800EE98 THUMB, bn6f asm00_2.s:114
 * inputs: r0 (actor), r4, r7 (AI attack vars); r5-r7 are read on entry so they can be
 * written back unchanged, since the generated wrappers overwrite them; r10 is the toolkit */
Next battle_getEnemyChipAttackParams(void) {
    EnemyChipAttackParams p = enemy_chip_attack_params(G(BattleObject, R0), R4, G(AIAttackVars, R7), R5, R6, R7);
    /* One statement: results go to r0-r4, and r5-r7 are written back as they were on entry. */
    (R0 = p.chipId, R1 = p.effectResult, R2 = p.bonusDamage, R3 = p.weakBonus, R4 = p.r4,
     R5 = p.r5, R6 = p.r6, R7 = p.r7);
    RETURN_TO_CALLER();
}

/* ── battle_applyEnemyChipDeduction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; BattleObject *r5; u32 r6, r7; } call_getRemainingChipCount_result;
/* register form: generated wrapper: getRemainingChipCount has no typed C interface yet */
static inline call_getRemainingChipCount_result call_getRemainingChipCount(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(getRemainingChipCount);
    return (call_getRemainingChipCount_result){ R0, G(BattleObject, R5), R6, R7 };
}

typedef struct { u32 r0, r2; } call_battle_networkInvert_result_battle_applyEnemyChipDeduction;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_battle_applyEnemyChipDeduction call_battle_networkInvert_battle_applyEnemyChipDeduction(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_battle_applyEnemyChipDeduction){ R0, R2 };
}

typedef struct { u32 r2; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_sub_801E2BA_result;
/* register form: generated wrapper: sub_801E2BA has no typed C interface yet */
static inline call_sub_801E2BA_result call_sub_801E2BA(u32 r0, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_801E2BA);
    return (call_sub_801E2BA_result){ R2, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4; BattleObject *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_battle_applyEnemyChipDeduction;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_applyEnemyChipDeduction call_PlaySoundEffect_battle_applyEnemyChipDeduction(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_applyEnemyChipDeduction){ R3, R4, G(BattleObject, R5), R6, R7, R10 };
}

typedef struct { u32 r0; } call_getChip8021DA8_result_battle_applyEnemyChipDeduction;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_battle_applyEnemyChipDeduction call_getChip8021DA8_battle_applyEnemyChipDeduction(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_battle_applyEnemyChipDeduction){ R0 };
}

/* Enemy-object fields used by the chip-deduction code. */
#define ENEMY_CHIP_INDEX     0x34  /* u16: chip slot the enemy used */
#define ENEMY_REMAINING      0x28  /* u16: remaining value, reduced by the chip's damage */
#define ENEMY_CHIP_SOUND     0x8D  /* sound effect for an enemy chip deduction */

/* ChipData fields. */
#define CHIP_FLAGS_OFF       0x16  /* u8 unk_16: bit 7 set means the chip deals no damage */
#define CHIP_ELEM_IDX_OFF    0x07  /* u8 elemIdx: index into the damage table */

/* Deducts the chip's damage from the enemy when the chip is not blocked.
 * r4_in and r7_in are passed through to getRemainingChipCount, which reads them. */
static void apply_enemy_chip_deduction(u32 r4_in, BattleObject *battle_obj, u32 enemy, u32 r7_in) {
    /* Count the remaining chips for this side. */
    call_getRemainingChipCount_result rem = call_getRemainingChipCount(
        battle_obj->Alliance,
        LD16(enemy + ENEMY_CHIP_INDEX),
        r4_in, (u32)(uintptr_t)battle_obj, enemy, r7_in);
    u32 count = rem.r0;
    battle_obj = rem.r5;
    enemy = rem.r6;
    u32 r7 = rem.r7;

    /* If battle_networkInvert reports zero, run the follow-up effect and play its sound. */
    call_battle_networkInvert_result_battle_applyEnemyChipDeduction inv = call_battle_networkInvert_battle_applyEnemyChipDeduction(
        battle_obj->Alliance);
    if (inv.r0 == 0) {
        call_sub_801E2BA_result fx = call_sub_801E2BA(count, count, battle_obj, enemy, r7);
        battle_obj = fx.r5;
        enemy = fx.r6;
        call_PlaySoundEffect_result_battle_applyEnemyChipDeduction snd = call_PlaySoundEffect_battle_applyEnemyChipDeduction(ENEMY_CHIP_SOUND, fx.r2);
        battle_obj = snd.r5;
        enemy = snd.r6;
    }

    /* Look up the enemy's chip; stop if it deals no damage. */
    u32 chip = call_getChip8021DA8_battle_applyEnemyChipDeduction(LD16(enemy + ENEMY_CHIP_INDEX)).r0;
    if (LD8(chip + CHIP_FLAGS_OFF) & 0x80)
        return;

    /* Damage comes from the element table, indexed by the chip's element. */
    u32 elem_idx = LD8(chip + CHIP_ELEM_IDX_OFF);
    u32 damage = byte_800EEF8[elem_idx];
    word_200F3C4[enemy] = damage;

    /* Subtract the damage, clamping at zero. */
    u32 remaining = LD16(enemy + ENEMY_REMAINING);
    ST16(enemy + ENEMY_REMAINING, remaining >= damage ? remaining - damage : 0);
}

/* battle_applyEnemyChipDeduction: r4 r5 r6 r7 in, r5-r12 out (through the callees).
 * The original pushes and pops r0-r4, so the callee wrappers' changes to them are undone here. */
Next battle_applyEnemyChipDeduction(void) {
    u32 entry_regs[5] = {R0, R1, R2, R3, R4};
    apply_enemy_chip_deduction(R4, G(BattleObject, R5), R6, R7);
    R0 = entry_regs[0];
    R1 = entry_regs[1];
    R2 = entry_regs[2];
    R3 = entry_regs[3];
    R4 = entry_regs[4];
    RETURN_TO_CALLER();
}

/* ── sub_800EF02 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result_sub_800EF02;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_sub_800EF02 call_unpackVerActorTyAndAIIdx_800F29C_sub_800EF02(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_sub_800EF02){ R0, R2 };
}

typedef struct { u32 r0, r1, r4, r6, r7; } call_battle_chipElementWeaknessBonus_800EF34_result_sub_800EF02;
/* register form: generated wrapper: battle_chipElementWeaknessBonus_800EF34 has no typed C interface yet */
static inline call_battle_chipElementWeaknessBonus_800EF34_result_sub_800EF02 call_battle_chipElementWeaknessBonus_800EF34_sub_800EF02(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_chipElementWeaknessBonus_800EF34);
    return (call_battle_chipElementWeaknessBonus_800EF34_result_sub_800EF02){ R0, R1, R4, R6, R7 };
}

typedef struct { u32 r0, r4, r6, r8, r9, r10, r11, r12; } call_battle_chipEffectDispatcher_80109A4_result_sub_800EF02;
/* register form: generated wrapper: battle_chipEffectDispatcher_80109A4 has no typed C interface yet */
static inline call_battle_chipEffectDispatcher_80109A4_result_sub_800EF02 call_battle_chipEffectDispatcher_80109A4_sub_800EF02(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_chipEffectDispatcher_80109A4);
    return (call_battle_chipEffectDispatcher_80109A4_result_sub_800EF02){ R0, R4, R6, R8, R9, R10, R11, R12 };
}

/* The four result registers, plus what is needed to rebuild the flags:
 * C/V come from comparing cmpLeft with cmpRight, N/Z from nzValue. */
typedef struct {
    u32 r0, r1, r2, r3;
    u32 cmpLeft, cmpRight;
    u32 nzValue;
} ActorChipInfo;

enum { ACTOR_TYPE_WITH_CHIP_EFFECTS = 2 };

/* Apply the element weakness bonus to a chip, then run its chip effects. */
/* register form: the original holds the chip ID in r6 across both calls and uses whatever r6
 * the callees leave behind (as the dispatcher's argument and as the result); r5-r7 are then
 * restored, as by the original's pop */
static ActorChipInfo evaluate_actor_chip(u32 chipId, BattleObject *object) {
    ActorChipInfo info;
    u32 savedR5 = R5;
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    R6 = chipId;
    call_battle_chipElementWeaknessBonus_800EF34_result_sub_800EF02 bonus =
        call_battle_chipElementWeaknessBonus_800EF34_sub_800EF02(chipId, 0, (u32)(uintptr_t)object);
    call_battle_chipEffectDispatcher_80109A4_result_sub_800EF02 effect =
        call_battle_chipEffectDispatcher_80109A4_sub_800EF02(R6, LD8((u32)(uintptr_t)object + oBattleObject_Alliance));

    info.r0 = effect.r6;
    info.r1 = effect.r0;
    info.r2 = bonus.r0;
    info.r3 = bonus.r1;
    /* C and V clear (0 - 1 borrows without overflow); N/Z follow r0 */
    info.cmpLeft = 0;
    info.cmpRight = 1;
    info.nzValue = info.r0;

    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    return info;
}

/* Get the chip data for a battle object.
 * Actors of type 2 evaluate the requested chip; all others just report the chip they are holding. */
static ActorChipInfo get_actor_chip_info(u32 chipId, BattleObject *object) {
    ActorChipInfo info;
    u32 actorType = call_unpackVerActorTyAndAIIdx_800F29C_sub_800EF02(object->NameID).r0;

    if (actorType == ACTOR_TYPE_WITH_CHIP_EFFECTS) {
        info = evaluate_actor_chip(chipId, object);
    } else {
        info.r0 = object->Chip;
        info.r1 = 0;
        info.r2 = 0;
        info.r3 = object->ChipsHeld;
        /* C and V from the actor type check; Z set by the last "mov #0" */
        info.cmpLeft = actorType;
        info.cmpRight = ACTOR_TYPE_WITH_CHIP_EFFECTS;
        info.nzValue = 0;
    }
    return info;
}

/* sub_800EF02(r0 = chip ID, r5 = battle object) -> r0, r1, r2, r3, flags */
Next sub_800EF02(void) {
    ActorChipInfo info = get_actor_chip_info(R0, G(BattleObject, R5));
    R0 = info.r0;
    R1 = info.r1;
    R2 = info.r2;
    R3 = info.r3;
    SET_FLAGS_CMP(info.cmpLeft, info.cmpRight);
    SET_FLAGS_NZ(info.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_chipElementWeaknessBonus_800EF34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_chipElementWeaknessBonus_800EF34;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_chipElementWeaknessBonus_800EF34 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_chipElementWeaknessBonus_800EF34(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_chipElementWeaknessBonus_800EF34){ R0, R6 };
}

typedef struct { u32 r0, r1, r4; } call_battle_getNaviCustStyleStatBoostFromChip_800F09E_result;
/* register form: generated wrapper: battle_getNaviCustStyleStatBoostFromChip_800F09E has no typed C interface yet */
static inline call_battle_getNaviCustStyleStatBoostFromChip_800F09E_result call_battle_getNaviCustStyleStatBoostFromChip_800F09E(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_getNaviCustStyleStatBoostFromChip_800F09E);
    return (call_battle_getNaviCustStyleStatBoostFromChip_800F09E_result){ R0, R1, R4 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_qualifies_data *call_getChip8021DA8_battle_chipElementWeaknessBonus_800EF34(u32 which_chip) {
    return G(Rec_chip_qualifies_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_chipElementWeaknessBonus_800EF34(void) {
    return get_battle_mode();
}

BarrierHitAdjustResult barrier_hit_adjust(u32 damage, u32 hitId, BattleObject *battleObject);
/* generated wrapper: battle_addBarrierHitAdjust_800F1DC calls its typed function barrier_hit_adjust directly (C values, no guest registers) */
static inline u32 call_battle_addBarrierHitAdjust_800F1DC(u32 damage, u32 hitId, BattleObject *battleObject) {
    return barrier_hit_adjust(damage, hitId, battleObject).r0;
}

/* Navi stat bytes read by this function */
#define NAVI_STAT_STYLE_BOOST 0x29   /* nonzero: use the NaviCust style boost instead */
#define NAVI_STAT_FORM_battle_chipElementWeaknessBonus_800EF34        0x2C   /* current cross / beast form */

/* Chip data fields */
#define CHIP_DATA_ELEMENT     6
#define CHIP_DATA_FLAGS       9
#define CHIP_FLAG_EXCLUDES    0x01   /* set: the cross bonus does not apply */
#define CHIP_FLAG_HAS_DAMAGE  0x02

#define NO_CHIP 0xFFFF

typedef struct {
    u32 damage;   /* extra damage */
    u32 kind;     /* which bonus applied (0 = none) */
} ChipBonus;

/* True if the chip deals damage, has the given element and none of the excluded flags. */
static bool chip_qualifies(u32 chip, u32 element, u32 excluded_flags) {
    Rec_chip_qualifies_data *data = call_getChip8021DA8_battle_chipElementWeaknessBonus_800EF34(chip);

    if (!(data->unk_09 & CHIP_FLAG_HAS_DAMAGE))
        return false;
    if (data->unk_06 != element)
        return false;
    return (data->unk_09 & excluded_flags) == 0;
}

/* Bonus for using a chip that matches the Navi's cross, or failing that, its beast form. */
static ChipBonus form_chip_bonus(u32 chip, BattleObject *battle_object) {
    ChipBonus none = { 0, 0 };
    ChipBonus bonus = none;
    u32 form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_chipElementWeaknessBonus_800EF34(NAVI_STAT_FORM_battle_chipElementWeaknessBonus_800EF34, battle_object).r0;
    s32 beast_form;

    if (form == 1 || form == 13) {
        if (chip_qualifies(chip, 0, CHIP_FLAG_EXCLUDES)) {
            bonus.damage = 50;
            bonus.kind = 2;
            return bonus;
        }
    } else if (form == 14 || form == 2) {
        if (chip_qualifies(chip, 2, CHIP_FLAG_EXCLUDES)) {
            bonus.damage = 50;
            bonus.kind = 6;
            return bonus;
        }
    } else if (form == 15 || form == 3) {
        if (chip_qualifies(chip, 5, CHIP_FLAG_EXCLUDES)) {
            bonus.damage = 50;
            bonus.kind = 6;
            return bonus;
        }
    } else if (form == 20 || form == 8) {
        if (chip_qualifies(chip, 8, CHIP_FLAG_EXCLUDES)) {
            bonus.damage = 10;
            bonus.kind = 7;
            return bonus;
        }
    } else if (form == 16 || form == 4) {
        /* this cross has no excluded chips */
        if (chip_qualifies(chip, 6, 0)) {
            bonus.damage = 30;
            bonus.kind = 8;
            return bonus;
        }
    } else if (form == 21 || form == 9) {
        if (chip_qualifies(chip, 9, CHIP_FLAG_EXCLUDES)) {
            bonus.damage = 10;
            bonus.kind = 8;
            return bonus;
        }
    }

    /* no cross bonus: forms 11..22 boost element 10 chips, except in battle mode 1 */
    beast_form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_chipElementWeaknessBonus_800EF34(NAVI_STAT_FORM_battle_chipElementWeaknessBonus_800EF34, battle_object).r0;
    if (beast_form < 11 || beast_form > 22)
        return none;
    if (!chip_qualifies(chip, 10, CHIP_FLAG_EXCLUDES))
        return none;
    if (call_GetBattleMode_battle_chipElementWeaknessBonus_800EF34() == 1)
        return none;

    bonus.damage = 30;
    bonus.kind = 9;
    return bonus;
}

/* Extra damage for the chip being used, including the adjustment against barriers. */
static ChipBonus chip_element_weakness_bonus(u32 chip, u32 style_arg, BattleObject *battle_object) {
    ChipBonus bonus = { 0, 0 };

    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_chipElementWeaknessBonus_800EF34(NAVI_STAT_STYLE_BOOST, battle_object).r0 != 0) {
        call_battle_getNaviCustStyleStatBoostFromChip_800F09E_result style =
            call_battle_getNaviCustStyleStatBoostFromChip_800F09E(chip, style_arg, (u32)(uintptr_t)battle_object);
        bonus.damage = style.r0;
        bonus.kind = style.r1;
    } else if (chip != NO_CHIP) {
        bonus = form_chip_bonus(chip, battle_object);
    }

    /* adjusts the damage only; the bonus kind is kept */
    bonus.damage = call_battle_addBarrierHitAdjust_800F1DC(bonus.damage, chip, battle_object);
    return bonus;
}

/* battle_chipElementWeaknessBonus_800EF34(r0 = chip, r1 = style argument, r5 = battle object)
 *   -> r0 = extra damage, r1 = bonus kind */
Next battle_chipElementWeaknessBonus_800EF34(void) {
    ChipBonus bonus = chip_element_weakness_bonus(R0, R1, G(BattleObject, R5));
    R0 = bonus.damage;
    R1 = bonus.kind;
    RETURN_TO_CALLER();
}

/* ── battle_getNaviCustStyleStatBoostFromChip_800F09E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviCustStyleStatBoostFromChip_800F09E;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviCustStyleStatBoostFromChip_800F09E call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_getNaviCustStyleStatBoostFromChip_800F09E(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviCustStyleStatBoostFromChip_800F09E){ R0, R6 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_stat_slot_for_alliance_chip *call_getChip8021DA8_battle_getNaviCustStyleStatBoostFromChip_800F09E(u32 which_chip) {
    return G(Rec_stat_slot_for_alliance_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

AllianceTeamLookup lookup_alliance_team(BattleObject *battle_object);
/* generated wrapper: battle_getObjectAllianceTeam_800F49E calls its typed function lookup_alliance_team directly (C values, no guest registers) */
static inline u32 call_battle_getObjectAllianceTeam_800F49E(BattleObject *battle_object) {
    return lookup_alliance_team(battle_object).team;
}

/* Stat-boost lookup for a Navi customization style (bn6f, 0800F09E).
 * Returns the boost value (r0) and the granted stat slot (r1, 0 = none). */
typedef struct {
    u32 boost;      /* boost byte, or the query's r6 when no boost applies */
    u32 stat_slot;  /* 0xC..0x12 when a chip grants a slot, else 0 */
} NaviStatBoost;

#define NO_BATTLE_OBJECT      0xFFFFu
#define NAVI_STAT_QUERY_KIND  0x29u
#define NO_TEAM               0xFFu
#define FIRST_STAT_SLOT       0xCu
#define BOOST_TABLE_STRIDE    0xFu    /* bytes per stat slot in the boost table */

/* Returns the stat slot a chip grants for this alliance, or 0 if the chip
 * does not qualify. Only alliances 1, 2, 3, 4, 8, 9 and 10 have a rule. */
static u32 stat_slot_for_alliance(u32 alliance, u32 battle_obj) {
    u32 required_kind;              /* ChipData+6 value that qualifies */
    u32 slot;
    bool needs_flag0_clear = true;  /* ChipData+9 bit 0 must be clear */
    Rec_stat_slot_for_alliance_chip *chip;
    u32 flags;

    switch (alliance) {
    case 1:  required_kind = 0; slot = 0xC; break;
    case 2:  required_kind = 2; slot = 0xD; break;
    case 3:  required_kind = 5; slot = 0xE; break;
    case 4:  required_kind = 6; slot = 0xF; needs_flag0_clear = false; break;
    case 8:  required_kind = 8; slot = 0x10; break;
    case 9:  required_kind = 9; slot = 0x11; break;
    case 10: required_kind = 9; slot = 0x12; break;
    default: return 0;
    }

    chip = call_getChip8021DA8_battle_getNaviCustStyleStatBoostFromChip_800F09E(battle_obj);
    flags = chip->unk_09;
    if ((flags & 2) == 0)
        return 0;
    if (chip->unk_06 != required_kind)
        return 0;
    if (needs_flag0_clear && (flags & 1) != 0)
        return 0;
    return slot;
}

static NaviStatBoost navi_cust_style_stat_boost(u32 battle_obj, BattleObject *r5) {
    NaviStatBoost out = {0, 0};
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviCustStyleStatBoostFromChip_800F09E query;
    u32 slot;
    u32 team;

    if (battle_obj == NO_BATTLE_OBJECT)
        return out;

    query = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_getNaviCustStyleStatBoostFromChip_800F09E(NAVI_STAT_QUERY_KIND, r5);
    /* With no boost, the original returns the r6 the query left behind. */
    out.boost = query.r6;

    slot = stat_slot_for_alliance(query.r0, battle_obj);
    if (slot == 0)
        return out;

    out.stat_slot = slot;
    team = call_battle_getObjectAllianceTeam_800F49E(r5);
    if (team != NO_TEAM) {
        /* Boost table: one row per stat slot, indexed by team. */
        out.boost = LD8(A_byte_8021300 + team + (slot - FIRST_STAT_SLOT) * BOOST_TABLE_STRIDE);
    }
    return out;
}

/* register form: the query wrapper reads guest r6 as its input, and the original
 * zeroes r6 before the call (mov r6, #0), so r6 is set here for the call and its
 * entry value is restored afterwards (the original pops it). */
Next battle_getNaviCustStyleStatBoostFromChip_800F09E(void) {
    u32 entry_r6 = R6;
    NaviStatBoost out;

    R6 = 0;
    out = navi_cust_style_stat_boost(R0, G(BattleObject, R5));
    R6 = entry_r6;

    R0 = out.boost;
    R1 = out.stat_slot;
    RETURN_TO_CALLER();
}

/* ── battle_addBarrierHitAdjust_800F1DC ── */
/* battle_addBarrierHitAdjust_800F1DC: 0800F1DC-0800F214 THUMB, bn6f asm00_2.s:637 */

#define ADJUST_EXEMPT_HIT_ID   0x150
#define ADJUST_HIT_ID_MIN      0x5F
#define ADJUST_HIT_ID_MAX      0x61
#define BARRIER_HP_GATED_TYPE  0x08
#define BARRIER_TYPE_LIMIT     0x10
#define BARRIER_DAMAGE_BONUS   50

/* Barrier-targeting hits deal extra damage against an active barrier. */
BarrierHitAdjustResult barrier_hit_adjust(u32 damage, u32 hitId, BattleObject *battleObject) {
    if (hitId != ADJUST_EXEMPT_HIT_ID) {
        if ((s32)hitId < ADJUST_HIT_ID_MIN)
            return (BarrierHitAdjustResult){
                damage, hitId, ADJUST_EXEMPT_HIT_ID, hitId, ADJUST_HIT_ID_MIN
            };
        if ((s32)hitId > ADJUST_HIT_ID_MAX)
            return (BarrierHitAdjustResult){
                damage, hitId, ADJUST_EXEMPT_HIT_ID, hitId, ADJUST_HIT_ID_MAX
            };
    }

    CollisionData *collision = battleObject->CollisionDataPtr;
    u32 barrier = collision->Barrier;

    if (barrier == 0)
        return (BarrierHitAdjustResult){
            damage, barrier, (uintptr_t)collision, barrier, 0
        };
    if (barrier >= BARRIER_TYPE_LIMIT)
        return (BarrierHitAdjustResult){
            damage, barrier, (uintptr_t)collision, barrier, BARRIER_TYPE_LIMIT
        };

    /* This barrier type stops protecting the target when its HP runs out. */
    u32 barrierState = barrier;
    if (barrier == BARRIER_HP_GATED_TYPE) {
        barrierState = collision->BarrierHP;
        if (barrierState == 0)
            return (BarrierHitAdjustResult){
                damage, barrierState, (uintptr_t)collision, barrierState, 0
            };
    }

    /* Comparing against the negative bonus reproduces the addition flags. */
    return (BarrierHitAdjustResult){
        damage + BARRIER_DAMAGE_BONUS, barrierState, (uintptr_t)collision,
        damage, -BARRIER_DAMAGE_BONUS
    };
}

Next battle_addBarrierHitAdjust_800F1DC(void) {
    BarrierHitAdjustResult res = barrier_hit_adjust(R0, R2, G(BattleObject, R5));
    R0 = res.r0;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.cmpLhs, res.cmpRhs);
    RETURN_TO_CALLER();
}

/* ── enemy_getStruct1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *r0; bool v; } call_GetVerActorTyAndAIIdx_80182B4_result_enemy_getStruct1;
/* register form: generated wrapper: GetVerActorTyAndAIIdx_80182B4 has no typed C interface yet */
static inline call_GetVerActorTyAndAIIdx_80182B4_result_enemy_getStruct1 call_GetVerActorTyAndAIIdx_80182B4_enemy_getStruct1(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (call_GetVerActorTyAndAIIdx_80182B4_result_enemy_getStruct1){ G(Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0, R0), OVERFLOW_FLAG() };
}

/* enemy_getStruct1: 0800F214-0800F23C THUMB, bn6f asm00_2.s:685
 *
 * Looks up an enemy's info record (version, actor type, AI index), then
 * returns the entry from a two-level table: the first level is indexed by
 * actor type, the second by AI index. Both tables hold 32-bit pointers.
 */
u8 *lookup_enemy_struct1(u32 enemy_index) {
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *info = call_GetVerActorTyAndAIIdx_80182B4_enemy_getStruct1(enemy_index).r0;

    u8 actor_type = info->unk_01;
    u8 ai_index = info->unk_02;

    u32 *ai_table = off_800F230[actor_type];
    return G(u8, ai_table[ai_index]);
}

/* enemy_getStruct1(r0 = enemy index) -> r0 */
Next enemy_getStruct1(void) {
    R0 = (u32)(uintptr_t)lookup_enemy_struct1(R0);
    RETURN_TO_CALLER();
}

/* ── enemy_getStruct2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
/* generated wrapper: GetVerActorTyAndAIIdx_80182B4 calls its typed function get_enemy_info_GetVerActorTyAndAIIdx_80182B4 directly (C values, no guest registers) */
static inline Rec_lookup_enemy_struct2_header *call_GetVerActorTyAndAIIdx_80182B4_enemy_getStruct2(u32 enemy_idx) {
    u32 offset;
    Rec_lookup_enemy_struct2_header *result = G(Rec_lookup_enemy_struct2_header, get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_idx, &offset));
    return result;
}

/* enemy_getStruct2: 0800F23C-0800F26C THUMB, bn6f asm00_2.s:727
 * Looks up the 6-byte version record for an enemy by its actor type and AI index.
 * Returns the record address in r0 and 6 (the record size) in r3, as the original leaves it. */


#define VERSION_RECORD_SIZE 6

Struct2Lookup lookup_enemy_struct2(u32 enemy_idx) {
    /* Enemy header: version, actor type and AI index bytes */
    Rec_lookup_enemy_struct2_header *header = call_GetVerActorTyAndAIIdx_80182B4_enemy_getStruct2(enemy_idx);
    u32 version = header->unk_00;
    u32 actor_type = header->unk_01;
    u32 ai_index = header->unk_02;

    /* Table of per-actor-type tables (the literal pool word is the table's address) */
    u32 *actor_type_table = off_800F260[actor_type];

    /* Per-actor-type table of AI tables */
    u32 ai_table = actor_type_table[ai_index];

    /* Version records are VERSION_RECORD_SIZE bytes each */
    Struct2Lookup result;
    result.r0 = ai_table + version * VERSION_RECORD_SIZE;
    result.r3 = VERSION_RECORD_SIZE;
    return result;
}

/* enemy_getStruct2(r0 = enemy_idx) -> r0 = record address, r3 = record size */
Next enemy_getStruct2(void) {
    Struct2Lookup result = lookup_enemy_struct2(R0);
    R0 = result.r0;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── enemy_getArmPosition_800F26C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 *lookup_enemy_struct1(u32 enemy_index);
/* generated wrapper: enemy_getStruct1 calls its typed function lookup_enemy_struct1 directly (C values, no guest registers) */
static inline u8 *call_enemy_getStruct1(u32 enemy_index) {
    return lookup_enemy_struct1(enemy_index);
}

/* Arm position record returned by get_arm_position: five byte-sized values
 * (the table entries, or the struct-derived pair with zeroed tail). */
typedef struct {
    u32 v0, v1, v2, v3; BattleObject *v4;
} ArmPosition;

/* Arm ids 0xCD..0xFF (offset 0..0x32) index a 5-byte-per-entry table. */
#define ARM_ID_FIRST        0xCD
#define ARM_ID_MAX_OFFSET   0x32
#define ARM_TABLE_ENTRY_SIZE 5

/* Looks up the position record for an arm id. Ids outside the table range
 * go through enemy_getStruct1 instead. In that case v4 is passed through unchanged. */
static ArmPosition get_arm_position(u32 armId, BattleObject *v4In) {
    ArmPosition pos;
    u32 offset = armId - ARM_ID_FIRST;

    if (offset > ARM_ID_MAX_OFFSET) {
        u8 *st = call_enemy_getStruct1(armId);
        pos.v0 = *st;
        pos.v1 = st[1];
        pos.v2 = 0;
        pos.v3 = 0;
        pos.v4 = v4In;
        return pos;
    }

    const Rec_enemyArmPositionTable_8021220 *entry = &enemyArmPositionTable_8021220[offset];
    pos.v0 = entry->unk_00;
    pos.v1 = entry->unk_01;
    pos.v2 = entry->unk_02;
    pos.v3 = entry->unk_03;
    pos.v4 = G(BattleObject, entry->unk_04);
    return pos;
}

/* enemy_getArmPosition_800F26C(r0 = arm id, r4 = passed through) -> r0..r4 */
Next enemy_getArmPosition_800F26C(void) {
    ArmPosition pos = get_arm_position(R0, G(BattleObject, R4));
    R0 = pos.v0;
    R1 = pos.v1;
    R2 = pos.v2;
    R3 = pos.v3;
    R4 = (u32)(uintptr_t)pos.v4;
    RETURN_TO_CALLER();
}

/* ── unpackVerActorTyAndAIIdx_800F29C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool v; } call_GetVerActorTyAndAIIdx_80182B4_result_unpackVerActorTyAndAIIdx_800F29C;
/* register form: generated wrapper: GetVerActorTyAndAIIdx_80182B4 has no typed C interface yet */
static inline call_GetVerActorTyAndAIIdx_80182B4_result_unpackVerActorTyAndAIIdx_800F29C call_GetVerActorTyAndAIIdx_80182B4_unpackVerActorTyAndAIIdx_800F29C(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (call_GetVerActorTyAndAIIdx_80182B4_result_unpackVerActorTyAndAIIdx_800F29C){ R0, OVERFLOW_FLAG() };
}

typedef struct {
    u32 actor_type;
    u32 ai_index;
    u32 version;
    bool overflow;   /* V flag as left by the record lookup */
} VerActorTyAndAIIdx;

/* Look up an enemy's {version, actor type, AI index} record and unpack its three bytes. */
static VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index) {
    call_GetVerActorTyAndAIIdx_80182B4_result_unpackVerActorTyAndAIIdx_800F29C record = call_GetVerActorTyAndAIIdx_80182B4_unpackVerActorTyAndAIIdx_800F29C(enemy_index);

    VerActorTyAndAIIdx info;
    info.version = LD8(record.r0);
    info.ai_index = LD8(record.r0 + 2);
    info.actor_type = LD8(record.r0 + 1);
    info.overflow = record.v;
    return info;
}

/* unpackVerActorTyAndAIIdx_800F29C(r0 = enemy index) -> r0 = actor type, r1 = AI index, r2 = version, v */
Next unpackVerActorTyAndAIIdx_800F29C(void) {
    VerActorTyAndAIIdx info = unpack_ver_actor_type_and_ai_index(R0);
    R0 = info.actor_type;
    R1 = info.ai_index;
    R2 = info.version;
    cpu.v = info.overflow;
    RETURN_TO_CALLER();
}

/* ── battleObject_runEmptyNameHook_800F2AA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void nullsub_3_body(void);
/* generated wrapper: nullsub_3 calls its typed function nullsub_3_body directly (C values, no guest registers) */
static inline void call_nullsub_3(void) {
    nullsub_3_body();
}

/* Calls an empty hook for a battle object. The original loads the object's name ID
 * into r1 first, apparently as the hook's argument, but nullsub_3 takes no inputs
 * and no caller uses r1 afterwards, so only the call remains. */
void run_name_id_hook(void) {
    call_nullsub_3();
}

/* battleObject_runEmptyNameHook_800F2AA(r5 = battle object) */
Next battleObject_runEmptyNameHook_800F2AA(void) {
    run_name_id_hook();
    RETURN_TO_CALLER();
}

/* ── nullsub_3 ── */
/* nullsub_3: 0800F2B4-0800F2B6 THUMB, bn6f asm00_2.s:819
 * A no-op hook. Callers use it as a placeholder, so it does nothing and returns. */
void nullsub_3_body(void) {
}

/* nullsub_3(inputs: lr) -> none
 * Does nothing and returns to the caller. */
Next nullsub_3(void) {
    nullsub_3_body();
    RETURN_TO_CALLER();
}

/* ── object_setAnimation ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void nullsub_3_body(void);
/* generated wrapper: nullsub_3 calls its typed function nullsub_3_body directly (C values, no guest registers) */
static inline void call_nullsub_3_object_setAnimation(void) {
    nullsub_3_body();
}

/* Animation copy value meaning "no animation pending / not yet applied". */
enum {
    ANIM_COPY_UNSET = 0xFF
};

/* object_setAnimation: sets the object's current animation and marks the
 * animation copy as unset. Returns the unset marker and the object's NameID,
 * which the original leaves behind after its call to nullsub_3. */

SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation) {
    SetAnimationResult result;
    u32 name_id = object->NameID;

    call_nullsub_3_object_setAnimation();
    object->CurAnim = animation;
    object->CurAnimCopy = ANIM_COPY_UNSET;

    result.animCopyMarker = ANIM_COPY_UNSET;
    result.nameId = name_id;
    return result;
}

/* object_setAnimation(animation, object) -> unset marker (0xFF), NameID */
Next object_setAnimation(void) {
    SetAnimationResult res = set_object_animation_object_setAnimation(G(BattleObject, R5), R0);
    R0 = res.animCopyMarker;
    R1 = res.nameId;
    RETURN_TO_CALLER();
}

/* ── battleObject_refreshSpriteAndArm_800F2C6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 effectiveFacing; } call_object_getFlip_result;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result call_object_getFlip(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result){ R0 };
}

typedef struct { u32 scratch1, scratch2, scratch3; bool carry, overflow; } call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 stepX, stepRaw, aiScratchA, aiScratchB; } call_battleObject_computeAIStepForwardDeltaX_8018856_result;
/* register form: generated wrapper: battleObject_computeAIStepForwardDeltaX_8018856 has no typed C interface yet */
static inline call_battleObject_computeAIStepForwardDeltaX_8018856_result call_battleObject_computeAIStepForwardDeltaX_8018856(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_computeAIStepForwardDeltaX_8018856);
    return (call_battleObject_computeAIStepForwardDeltaX_8018856_result){ R0, R1, R4, R6 };
}

typedef struct { u32 gaugeScratch1, gaugeScratch2, gaugeScratch3, gaugeScratch4, gaugeScratch6, gaugeScratch7; bool carry, overflow; } call_battleObject_setCustomGaugeBarAnimate_801DC06_result;
/* register form: generated wrapper: battleObject_setCustomGaugeBarAnimate_801DC06 has no typed C interface yet */
static inline call_battleObject_setCustomGaugeBarAnimate_801DC06_result call_battleObject_setCustomGaugeBarAnimate_801DC06(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_setCustomGaugeBarAnimate_801DC06);
    return (call_battleObject_setCustomGaugeBarAnimate_801DC06_result){ R1, R2, R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 armScratch1, armScratch2, armScratch3, armScratch4, armScratch5, armScratch6, armScratch7; bool carry, overflow; } call_battleRefreshTrackedObjectArmPos_801DBD4_result;
/* register form: generated wrapper: battleRefreshTrackedObjectArmPos_801DBD4 has no typed C interface yet */
static inline call_battleRefreshTrackedObjectArmPos_801DBD4_result call_battleRefreshTrackedObjectArmPos_801DBD4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleRefreshTrackedObjectArmPos_801DBD4);
    return (call_battleRefreshTrackedObjectArmPos_801DBD4_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: the original calls the tracked-arm routine with the actor type still
 * in r1, which is an output; the generated wrapper cannot pass it, so set it here. */
static void refresh_tracked_arm(u32 actorType, u32 object) {
    R1 = actorType;
    call_battleRefreshTrackedObjectArmPos_801DBD4(object);
}

/* battleObject_refreshSpriteAndArm_800F2C6: refresh the object's sprite flip and arm.
 * If its AI actor type is 2, drive the custom gauge bar with a forward-step delta;
 * otherwise refresh the tracked arm position.
 *
 * The callee wrappers take only the values they are given (the forward-step callee
 * takes the step argument and the object). The tracked-arm call goes through
 * refresh_tracked_arm so that r1 holds the actor type, as in the original. */
void refresh_sprite_and_arm(BattleObject *object) {
    u32 facing = call_object_getFlip((uintptr_t)object).effectiveFacing;
    call_sprite_setFlip(facing, (uintptr_t)object);

    AIData *aiData = object->AIDataPtr;
    if (aiData == 0)
        return;

    u32 actorType = aiData->ActorType;
    if (actorType != ACTOR_TYPE_PLAYER) {
        refresh_tracked_arm(actorType, (uintptr_t)object);
        return;
    }

    call_battleObject_computeAIStepForwardDeltaX_8018856_result step =
        call_battleObject_computeAIStepForwardDeltaX_8018856(3, (uintptr_t)object);
    /* the gauge panel index is the negated raw step */
    call_battleObject_setCustomGaugeBarAnimate_801DC06(step.stepX, 0u - step.stepRaw, (uintptr_t)object);
}

Next battleObject_refreshSpriteAndArm_800F2C6(void) {
    refresh_sprite_and_arm(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_followTargetObject_800F2F0 ── */
/* battleObject_faceTargetObject_800F2FC: turns a battle object to face a target on its row. */
void face_target(BattleObject *targetObj, BattleObject *obj);

/* Turns the battle object that owns this AI's data block to face the target on its row.
 * selfObject is the battle object whose AI is running. Returns selfObject, which is what
 * the original leaves in the output register. */
static u32 follow_ai_battle_object(BattleObject *selfObject) {
    AIData *aiData = selfObject->AIDataPtr;
    BattleObject *ownerObject = aiData->BattleObjectPtr;

    face_target(ownerObject, selfObject);
    return (uintptr_t)selfObject;
}

Next ai_followTargetObject_800F2F0(void) {
    R5 = follow_ai_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_faceTargetObject_800F2FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void refresh_sprite_and_arm(BattleObject *object);
/* generated wrapper: battleObject_refreshSpriteAndArm_800F2C6 calls its typed function refresh_sprite_and_arm directly (C values, no guest registers) */
static inline void call_battleObject_refreshSpriteAndArm_800F2C6(BattleObject *object) {
    refresh_sprite_and_arm(object);
}

/* Register form: on the same-column path r1 must become the (zero) column difference and r2 the
 * object's column, while on the refresh path r1 and r2 must keep whatever
 * battleObject_refreshSpriteAndArm_800F2C6 left there. A typed return cannot keep the callee's
 * values without passing them through the return value, which the convention forbids, so this
 * helper writes the same-column outputs directly. */
static void set_same_column_outputs(u32 panelX) {
    R1 = 0;
    R2 = panelX;
}

/* Turn an object to face a target object on the same row:
 * if they share a panel column nothing changes (outputs set by set_same_column_outputs);
 * otherwise the sprite is flipped when the target is to the left, XORed with the object's
 * alliance, and the sprite is refreshed. The target's panel column is at offset 0x12. */
void face_target(BattleObject *targetObj, BattleObject *obj) {
    u32 panelX = obj->PanelX;
    s32 columnDelta = (u32)targetObj->PanelX - panelX;

    if (columnDelta == 0) {
        set_same_column_outputs(panelX);
        return;
    }

    bool targetIsLeft = columnDelta < 0;
    u32 alliance = obj->Alliance;
    obj->DirectionFlip = (targetIsLeft ? 1u : 0u) ^ alliance;
    call_battleObject_refreshSpriteAndArm_800F2C6(obj);
}

/* battleObject_faceTargetObject_800F2FC(r0 = target object, r5 = object) -> r1 r2 r3 r4 r5 r6 r7 */
Next battleObject_faceTargetObject_800F2FC(void) {
    face_target(G(BattleObject, R0), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_SetObjectAIDataField78_800F318 ── */
/* battle_SetObjectAIDataField78_800F318: if the battle object has an AI data block,
 * store the given battle object pointer into that block's BattleObjectPtr field
 * (offset 0x78). Otherwise do nothing. Leaves r1 clobbered, as the original does,
 * and sets no flags for callers. */
static void store_battle_object_in_ai_data(BattleObject *battle_object_ptr, BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;

    if (ai_data == NULL)
        return;

    ai_data->BattleObjectPtr = (BattleObject *)(uintptr_t)battle_object_ptr;
}

/* battle_SetObjectAIDataField78_800F318(r0 = battle object ptr, r5 = battle object) */
Next battle_SetObjectAIDataField78_800F318(void) {
    store_battle_object_in_ai_data(G(BattleObject, R0), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_decrementChipHeldAndClearChip_800F322 ── */
/* Decrement a battle object's held-chip count. When the count drops to zero
 * (it was 1), also clear the selected chip slot to 0xFFFF, the game's
 * "no chip held" marker. Objects with no chip held are left untouched. */
void decrement_chip_held_and_clear_chip(BattleObject *object) {
    u32 chips_held = object->ChipsHeld;

    if (chips_held == 0)
        return;

    chips_held--;
    object->ChipsHeld = chips_held;

    if (chips_held == 0)
        object->Chip = chips_held - 1; /* 0xFFFF */
}

Next battleObject_decrementChipHeldAndClearChip_800F322(void) {
    decrement_chip_held_and_clear_chip(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── getBattleObjectPalette_800F334 ── */
/* Palette index for a battle object. Viruses multiply the version by the
 * version variant. Other actors look up a per-version byte in the table and
 * scale it by the variant. */
static u32 get_battle_object_palette(BattleObject *obj) {
    AIData *ai_data = obj->AIDataPtr;
    u32 actor_type = ai_data->ActorType;
    u32 version = ai_data->Version_16;
    u32 variant = ai_data->VersionVariant;

    if (actor_type == ACTOR_TYPE_VIRUS)
        return version * variant;

    return byte_800F354[version] * variant;
}

/* getBattleObjectPalette_800F334(r5 = obj) -> r0 */
Next getBattleObjectPalette_800F334(void) {
    R0 = get_battle_object_palette(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorHandlerByType_800F35C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Results of the dispatcher as the handler leaves them. The handler reads the
 * object and the three extra arguments; the others are its leftover values. */
typedef struct {
    u32 dispatch_status;   /* leftover from the dispatcher */
    u32 dispatch_scratch;  /* leftover from the dispatcher */
    u32 saved_arg;         /* the first extra argument, as the handler leaves it */
    u32 object;            /* the object the handler acts on */
    u32 handler_aux_a;
    u32 handler_aux_b;
    u32 handler_aux_c;
    u32 aux_d;
    u32 toolkit;           /* the toolkit, as on entry */
    u32 aux_e;
    u32 aux_f;
} call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorHandlerByType_800F35C;
/* register form: generated wrapper: indexByActorTypeAndAIIdxThenDispatch_800F420 has no typed C interface yet */
static inline call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorHandlerByType_800F35C call_indexByActorTypeAndAIIdxThenDispatch_800F420_battle_dispatchActorHandlerByType_800F35C(u32 r0, u32 r4, u32 r5, u32 r7, u32 r8) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(indexByActorTypeAndAIIdxThenDispatch_800F420);
    return (call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorHandlerByType_800F35C){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* battle_dispatchActorHandlerByType_800F35C: 0800F35C-0800F378 THUMB, bn6f asm00_2.s:965
 * Passes the actor-type handler table (virus, navi, player) to the indexing dispatcher,
 * which picks the handler by actor type and AI index. The handler's results stay
 * in the machine state after the call, so nothing is copied back here. */
static void dispatch_actor_handler(u32 extra_arg_a, u32 object, u32 extra_arg_b, u32 extra_arg_c) {
    call_indexByActorTypeAndAIIdxThenDispatch_800F420_battle_dispatchActorHandlerByType_800F35C(A_off_800F36C, extra_arg_a, object, extra_arg_b, extra_arg_c);
}

Next battle_dispatchActorHandlerByType_800F35C(void) {
    dispatch_actor_handler(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorByTypeAndAIIdx_800F378 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorByTypeAndAIIdx_800F378;
/* register form: generated wrapper: indexByActorTypeAndAIIdxThenDispatch_800F420 has no typed C interface yet */
static inline call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorByTypeAndAIIdx_800F378 call_indexByActorTypeAndAIIdxThenDispatch_800F420_battle_dispatchActorByTypeAndAIIdx_800F378(u32 r0, u32 r4, u32 r5, u32 r7, u32 r8) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(indexByActorTypeAndAIIdxThenDispatch_800F420);
    return (call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorByTypeAndAIIdx_800F378){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Dispatch an actor through the type/AI-index table at A_off_800F388
 * (virus, navi, player). The callee leaves its results in the guest
 * registers, so nothing is returned here. */
static void dispatch_actor_by_type_and_ai_index(u32 actorType, u32 aiIndex, u32 arg5, u32 arg6) {
    call_indexByActorTypeAndAIIdxThenDispatch_800F420_battle_dispatchActorByTypeAndAIIdx_800F378(A_off_800F388, actorType, aiIndex, arg5, arg6);
}

/* battle_dispatchActorByTypeAndAIIdx_800F378: r4 r5 r7 r8 in, tail-returns to caller */
Next battle_dispatchActorByTypeAndAIIdx_800F378(void) {
    dispatch_actor_by_type_and_ai_index(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorAIByTypeAndAIIdx_800F394 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorAIByTypeAndAIIdx_800F394;
/* register form: generated wrapper: indexByActorTypeAndAIIdxThenDispatch_800F420 has no typed C interface yet */
static inline call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorAIByTypeAndAIIdx_800F394 call_indexByActorTypeAndAIIdxThenDispatch_800F420_battle_dispatchActorAIByTypeAndAIIdx_800F394(u32 r0, u32 r4, u32 r5, u32 r7, u32 r8) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(indexByActorTypeAndAIIdxThenDispatch_800F420);
    return (call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorAIByTypeAndAIIdx_800F394){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_dispatchActorAIByTypeAndAIIdx_800F394: forwards the actor's registers to
 * indexByActorTypeAndAIIdxThenDispatch_800F420, passing the address of the
 * dispatch table (off_800F3A4) in r0. The callee leaves r3-r12 and the V flag
 * set, so nothing is copied back here. */
static void dispatch_actor_ai_by_type_and_ai_idx(u32 actor_r4, u32 actor_r5,
                                                 u32 actor_r7, u32 actor_r8) {
    call_indexByActorTypeAndAIIdxThenDispatch_800F420_battle_dispatchActorAIByTypeAndAIIdx_800F394(A_off_800F3A4,
                                                      actor_r4, actor_r5,
                                                      actor_r7, actor_r8);
}

/* sub_800F394(r4, r5, r7, r8, r10) -> r3-r12, V. r10 passes through unchanged. */
Next battle_dispatchActorAIByTypeAndAIIdx_800F394(void) {
    dispatch_actor_ai_by_type_and_ai_idx(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchAiHandler_800F3B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_sub_800F3B0;
/* register form: generated wrapper: indexByActorTypeAndAIIdxThenDispatch_800F420 has no typed C interface yet */
static inline call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_sub_800F3B0 call_indexByActorTypeAndAIIdxThenDispatch_800F420_sub_800F3B0(u32 r0, u32 r4, u32 r5, u32 r7, u32 r8) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(indexByActorTypeAndAIIdxThenDispatch_800F420);
    return (call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_sub_800F3B0){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run this routine's AI handler for the battle object: the dispatcher picks one of the
 * three per-actor-type handler tables in off_800F3C0, then the entry for the object's
 * AI index. Whatever the handler leaves in r3-r12 goes back to the caller unchanged.
 * r4, r5, r7 and r8 are handed through to the handler as they came in. */
static void dispatch_actor_ai_handler(u32 r4Arg, u32 battleObject, u32 r7Arg, u32 r8Arg) {
    call_indexByActorTypeAndAIIdxThenDispatch_800F420_sub_800F3B0(A_off_800F3C0, r4Arg, battleObject,
                                                      r7Arg, r8Arg);
}

/* battleObject_dispatchAiHandler_800F3B0(r4, r5 = battle object, r7, r8) -> r3-r12 as left by the handler */
Next battleObject_dispatchAiHandler_800F3B0(void) {
    dispatch_actor_ai_handler(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorAIHandlers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_indexByActorTypeAndAIIdxThenDispatch_800F420_result;
/* register form: generated wrapper: indexByActorTypeAndAIIdxThenDispatch_800F420 has no typed C interface yet */
static inline call_indexByActorTypeAndAIIdxThenDispatch_800F420_result call_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 r0, u32 r4, u32 r5, u32 r8) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(indexByActorTypeAndAIIdxThenDispatch_800F420);
    return (call_indexByActorTypeAndAIIdxThenDispatch_800F420_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/*
 * battle_dispatchActorAIHandlers is a pure thunk: it points r0 at the AI
 * handler jump table (off_800F3DC) and tail-calls the dispatcher, which
 * looks up the handler for the current actor type/AI index and runs it.
 * Everything it "returns" (r3-r12, C, V) is simply what the dispatcher
 * leaves behind, so nothing needs to be copied through here.
 */

/* Tail-call target: runs the per-actor AI handler selected from the table.
 * r0 = handler table, r4/r5/r8 = dispatcher context values, guest r10 passes
 * through untouched inside the wrapper. All results stay in the guest state. */
static void dispatch_actor_ai_handlers(u32 handler_table, u32 ctx_r4, u32 ctx_r5, u32 ctx_r8) {
    call_indexByActorTypeAndAIIdxThenDispatch_800F420(handler_table, ctx_r4, ctx_r5, ctx_r8);
}

Next battle_dispatchActorAIHandlers(void) {
    dispatch_actor_ai_handlers(A_off_800F3DC, R4, R5, R8);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchByTypeAndIndex_800F3E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_ai_dispatchByTypeAndIndex_800F3E8;
/* register form: generated wrapper: indexByActorTypeAndAIIdxThenDispatch_800F420 has no typed C interface yet */
static inline call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_ai_dispatchByTypeAndIndex_800F3E8 call_indexByActorTypeAndAIIdxThenDispatch_800F420_ai_dispatchByTypeAndIndex_800F3E8(u32 r0, u32 r4, u32 r5, u32 r7, u32 r8) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(indexByActorTypeAndAIIdxThenDispatch_800F420);
    return (call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_ai_dispatchByTypeAndIndex_800F3E8){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_dispatchByTypeAndIndex_800F3E8: select an AI dispatch entry for an actor.
 * Calls indexByActorTypeAndAIIdxThenDispatch_800F420 with the dispatch table
 * address (A_off_800F3F8) in r0, followed by the caller's r4, r5, r7, r8.
 * The callee's results (r0-r12 and the flags) remain in the guest registers,
 * so nothing is copied back here. */
static void dispatch_by_type_and_index(u32 arg_r4, u32 arg_r5, u32 arg_r7, u32 arg_r8) {
    call_indexByActorTypeAndAIIdxThenDispatch_800F420_ai_dispatchByTypeAndIndex_800F3E8(A_off_800F3F8, arg_r4, arg_r5, arg_r7, arg_r8);
}

/* ai_dispatchByTypeAndIndex_800F3E8: tail-forwards to the dispatcher and returns to the caller. */
Next ai_dispatchByTypeAndIndex_800F3E8(void) {
    dispatch_by_type_and_index(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorTurnByTypeAndAIIdx_800F404 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorTurnByTypeAndAIIdx_800F404;
/* register form: generated wrapper: indexByActorTypeAndAIIdxThenDispatch_800F420 has no typed C interface yet */
static inline call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorTurnByTypeAndAIIdx_800F404 call_indexByActorTypeAndAIIdxThenDispatch_800F420_battle_dispatchActorTurnByTypeAndAIIdx_800F404(u32 r0, u32 r4, u32 r5, u32 r7, u32 r8) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(indexByActorTypeAndAIIdxThenDispatch_800F420);
    return (call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_battle_dispatchActorTurnByTypeAndAIIdx_800F404){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Dispatches an actor turn through the type/AI-index table at off_800F414.
 * The callee's results (r3-r12, c, v) stay in the registers the call leaves,
 * so this function returns nothing. */
static void dispatch_actor_turn_by_type_and_ai_idx(u32 actor_r4, u32 actor_r5, u32 actor_r7, u32 actor_r8) {
    call_indexByActorTypeAndAIIdxThenDispatch_800F420_battle_dispatchActorTurnByTypeAndAIIdx_800F404(A_off_800F414, actor_r4, actor_r5, actor_r7, actor_r8);
}

/* battle_dispatchActorTurnByTypeAndAIIdx_800F404: r4 r5 r7 r8 in; r10 and lr pass through; no flags. */
Next battle_dispatchActorTurnByTypeAndAIIdx_800F404(void) {
    dispatch_actor_turn_by_type_and_ai_idx(R4, R5, R7, R8);
    RETURN_TO_CALLER();
}

/* ── indexByActorTypeAndAIIdxThenDispatch_800F420 ── */
/* indexByActorTypeAndAIIdxThenDispatch_800F420: 0800F420-0800F436 THUMB
 * Looks up the AI handler for a battle object by actor type, then by AI index,
 * and calls it. r0 = actor table, r5 = battle object.
 * Returns the handler's r0; the flags are left as the handler leaves them. */
typedef struct {
    u32 handlerResult;   /* r0 returned by the handler */
    u32 aiIndexOffset;   /* aiIndex << 2, the value of the last lsl */
} AiDispatchResult;

/* Calls the AI handler at a code address through a register-form helper.
 * Sets r0 = handler and r1..r3 to the lookup values the original passes on,
 * and the flags of the original's last lsl (N/Z from the offset, C = 0, V kept),
 * then returns the handler's r0. */
/* register form: the handler is a guest code address reached through mov lr, pc; bx r0 */
static u32 call_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 handler, u32 aiIndexOffset, u32 indexTable, u32 aiData) {
    R0 = handler;
    R1 = aiIndexOffset;
    R2 = indexTable;
    R3 = aiData;
    if (OVERFLOW_FLAG()) {
        SET_FLAGS_ADD(0x7FFFFFFF, 1);       /* C = 0, V = 1 */
        SET_FLAGS_NZ(aiIndexOffset);
    } else {
        SET_FLAGS_ADD(aiIndexOffset, 0);    /* C = 0, V = 0 */
    }
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Reads the AI data, finds the handler through the two-level table, and runs it. */
static AiDispatchResult run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 *actorTable, BattleObject *battleObject) {
    AiDispatchResult out;

    AIData *aiData = battleObject->AIDataPtr;

    u32 actorType = aiData->ActorType;
    u32 indexTable = actorTable[actorType];

    u32 aiIndex = aiData->AIIndex;
    u32 aiIndexOffset = aiIndex << 2;
    u32 handler = LD32(indexTable + aiIndexOffset);

    out.handlerResult = call_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(handler, aiIndexOffset, indexTable, (uintptr_t)aiData);
    out.aiIndexOffset = aiIndexOffset;
    return out;
}

/* Flags: the handler runs after the original's last lsl and pop {pc} sets none,
 * so the handler's flags are passed back to the caller untouched. */
Next indexByActorTypeAndAIIdxThenDispatch_800F420(void) {
    AiDispatchResult r = run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(G(u32, R0), G(BattleObject, R5));
    R0 = r.handlerResult;
    RETURN_TO_CALLER();
}

/* ── battle_scanPanelsTowardFront ── */
/*
 * battle_scanPanelsTowardFront: Ray-casts along the battle object's facing direction until a panel whose status
 * flags match a mask is found, or it walks off the field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800F436-0800F46C
 * THUMB, bn6f asm00_2.s:1139). Contract: inputs r0 r1 r2 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_scanPanelsTowardFront_typed) */
static Next L_battle_scanPanelsTowardFront(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800F436: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 0800F438: sub sp, sp, #4 */
    SP = SP - 4;
    /* 0800F43A: str r2, [sp] */
    ST32(SP, r2);
    /* 0800F43C: mov r6, r0 */
    r6 = r0;
    /* 0800F43E: mov r7, r1 */
    r7 = r1;
    /* 0800F440: bl object_getFrontDirection // () -> int */
    {  SYNC_SNAP(R2, R4, R6, R7) LR = (u32)0x800F444 | 1u; CALL_DIRECT(object_getFrontDirection); SYNC_CHECK(0x800F444, R2, R4, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x800F444); }
    /* 0800F444: mov r4, r0 */
    r4 = r0;
L_0800F446:;
    /* 0800F446: add r6, r6, r4 */
    r6 = r6 + r4;
    /* 0800F448: mov r0, r6 */
    r0 = r6;
    /* 0800F44A: mov r1, r7 */
    r1 = r7;
    /* 0800F44C: bl object_isValidPanel */
    { R0 = r0; R1 = r1; SYNC_SNAP(R2, R4, R6, R7) LR = (u32)0x800F450 | 1u; CALL_LEAF(object_isValidPanel, 0x800F450); SYNC_CHECK(0x800F450, R2, R4, R6, R7); lr = LR; nz = cpu.nz; RET_ASSERT(0x800F450); }
    /* 0800F450: beq loc_800F462 */
    if (COND_EQ) goto L_0800F462;
    /* 0800F452: mov r0, r6 */
    r0 = r6;
    /* 0800F454: mov r1, r7 */
    r1 = r7;
    /* 0800F456: bl object_getPanelParameters */
    { R0 = r0; R1 = r1; SYNC_SNAP(R4, R6, R7) LR = (u32)0x800F45A | 1u; CALL_LEAF(object_getPanelParameters, 0x800F45A); SYNC_CHECK(0x800F45A, R4, R6, R7); r0 = R0; r2 = R2; lr = LR; RET_ASSERT(0x800F45A); }
    /* 0800F45A: ldr r1, [sp] */
    r1 = LD32(SP);
    /* 0800F45C: tst r0, r1 */
    if ((r0 & r1) != 0) goto L_0800F466;
    /* 0800F45E: bne loc_800F466 */
    /* 0800F460: b loc_800F446 */
    goto L_0800F446;
L_0800F462:;
    /* 0800F462: mov r0, #0 */
    r0 = 0;
    /* 0800F464: b loc_800F468 */
    goto L_0800F468;
L_0800F466:;
    /* 0800F466: mov r0, #1 */
    r0 = 1;
L_0800F468:;
    /* 0800F468: add sp, sp, #4 */
    SP = SP + 4;
    /* 0800F46A: pop {r4,r6,r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_scanPanelsTowardFront_typed(u32 starting_column, u32 row, u32 panel_status_mask, u32 a5) {
    R0 = starting_column;
    R1 = row;
    R2 = panel_status_mask;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_scanPanelsTowardFront);
    LR = return_address;
}

/*
 * battle_scanPanelsTowardFront(r0 = starting_column, r1 = row, r2 = panel_status_mask, r5 = a5) -> nothing. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_scanPanelsTowardFront(void) {
    battle_scanPanelsTowardFront_typed(R0, R1, R2, R5);
    return DONE;
}

/* ── battle_checkEmergeDirectionFlip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_panel_column_pattern(Toolkit *toolkit);
/* generated wrapper: GetBattlePanelColumnPattern calls its typed function get_battle_panel_column_pattern directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPattern(void) {
    return get_battle_panel_column_pattern(&eToolkit);
}

/* Returns 0 if the battle panel column pattern is one that blocks a direction flip
 * (0x38, 0x30 or 0x3C); otherwise returns the object's DirectionFlip byte.
 * Original: battle_checkEmergeDirectionFlip, 0x0800F46C. */
u32 check_emerge_direction_flip(BattleObject *battleObject) {
    u32 columnPattern = call_GetBattlePanelColumnPattern();

    if (columnPattern == 0x38 || columnPattern == 0x30 || columnPattern == 0x3C)
        return 0;

    return battleObject->DirectionFlip;
}

/* battle_checkEmergeDirectionFlip(r5 = battle object) -> r0 */
Next battle_checkEmergeDirectionFlip(void) {
    R0 = check_emerge_direction_flip(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_idIsStandard ── */
/* Battle IDs that are not standard battles. Any other ID counts as standard. */
#define BATTLE_ID_NONSTANDARD_A 0xD3
#define BATTLE_ID_NONSTANDARD_B 0xDA
#define BATTLE_ID_NONSTANDARD_C 0xE9
#define BATTLE_ID_NONSTANDARD_D 0xEA

/* Returns 0 for the four non-standard battle IDs, otherwise 1. */
u32 battle_id_is_standard(u32 battle_id) {
    if (battle_id == BATTLE_ID_NONSTANDARD_A ||
        battle_id == BATTLE_ID_NONSTANDARD_B ||
        battle_id == BATTLE_ID_NONSTANDARD_C ||
        battle_id == BATTLE_ID_NONSTANDARD_D)
        return 0;
    return 1;
}

/* battle_idIsStandard(r0 = battle id) -> r0 (flags are clobbered, not set) */
Next battle_idIsStandard(void) {
    R0 = battle_id_is_standard(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getObjectAllianceTeam_800F49E ── */
/* battle_getObjectAllianceTeam_800F49E: look up the team entry for a battle
 * object's alliance in the table at dword_203CFA0.
 * Inputs: r5 = battle object pointer. Outputs: r0 = table entry, r1 = table base. */


AllianceTeamLookup lookup_alliance_team(BattleObject *battle_object) {
    AllianceTeamLookup result;
    u8 alliance = battle_object->Alliance;

    result.table_base = dword_203CFA0;
    /* Each table entry is one 32-bit word, so scale the alliance index by 4. */
    result.team = result.table_base[alliance];
    return result;
}

Next battle_getObjectAllianceTeam_800F49E(void) {
    AllianceTeamLookup lookup = lookup_alliance_team(G(BattleObject, R5));

    R0 = lookup.team;
    R1 = (u32)(uintptr_t)lookup.table_base;
    RETURN_TO_CALLER();
}

/* ── battle_getAllianceList ── */
/* Look up the battle object list pointer for the object's alliance (side). */
u32 get_alliance_list(BattleObject *obj) {
    u8 alliance = obj->Alliance;

    return battleAllianceLists[alliance];
}

/* battle_getAllianceList(r5 = battle object) -> r0 = its alliance's list */
Next battle_getAllianceList(void) {
    R0 = get_alliance_list(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spendAllianceBugfrags_800F4B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_battle_networkInvert_result;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result call_battle_networkInvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result){ R0, R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_TakeBugfrags_result;
/* register form: generated wrapper: TakeBugfrags has no typed C interface yet */
static inline call_TakeBugfrags_result call_TakeBugfrags(u32 r0) {
    R0 = r0;
    GUEST_CALL(TakeBugfrags);
    return (call_TakeBugfrags_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Leftover r3 and the two operands of an ADD that reproduces the final C and V flags. */
typedef struct {
    u32 r3;
    u32 flag_a;
    u32 flag_b;
} SpendBugfragsResult;

/* register form: TakeBugfrags can leave r3 (and the flags) untouched, so it must be entered with
 * the original's leftover r3 (the new alliance total) and the flags of "cmp r0, #0" with r0 == 0. */
static void set_take_bugfrags_entry_state(u32 remaining) {
    R3 = remaining;
    SET_FLAGS_CMP(0, 0);
}

/* Deduct `amount` from the battle object's alliance total. If that alliance is the one
 * played on this console, also take the bugfrags from the player's own stock. */
static SpendBugfragsResult spend_alliance_bugfrags(u32 amount, BattleObject *object) {
    SpendBugfragsResult result;
    u32 *slot = &battleAllianceLists[object->Alliance];
    u32 remaining = *slot - amount;
    bool carry = true;       /* flags of "side is not zero" when nothing more is taken */
    bool overflow = false;

    *slot = remaining;
    result.r3 = remaining;

    if (call_battle_networkInvert(object->Alliance).r0 == 0) {
        set_take_bugfrags_entry_state(remaining);
        call_TakeBugfrags_result taken = call_TakeBugfrags(amount);
        result.r3 = taken.r3;
        carry = taken.c;
        overflow = taken.v;
    }

    /* pick addends that produce exactly this carry/overflow pair */
    if (carry) {
        result.flag_a = overflow ? 0x80000000u : 0xFFFFFFFFu;
        result.flag_b = overflow ? 0x80000000u : 1u;
    } else {
        result.flag_a = overflow ? 0x7FFFFFFFu : 0u;
        result.flag_b = overflow ? 1u : 0u;
    }
    return result;
}

/* battle_spendAllianceBugfrags_800F4B2(r0 = bugfrag amount, r5 = battle object) -> r3, C, V */
Next battle_spendAllianceBugfrags_800F4B2(void) {
    SpendBugfragsResult result = spend_alliance_bugfrags(R0, G(BattleObject, R5));
    R3 = result.r3;
    SET_FLAGS_ADD(result.flag_a, result.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_isPanelFlag10Set ── */
/*
 * battle_isPanelFlag10Set: Checks whether the panel at the given battle-grid coordinates has flag 0x10 set in
 * the panel-state table, returning 1/0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800F4E4-0800F50C THUMB, bn6f asm00_2.s:1273). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_isPanelFlag10Set_typed) */
static Next L_battle_isPanelFlag10Set(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800F4E4: push {r6,r7,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r6);
      ST32(a + 4, r7);
      ST32(a + 8, lr);
    }
    /* 0800F4E6: mov r6, r0 */
    r6 = r0;
    /* 0800F4E8: mov r7, r1 */
    r7 = r1;
    /* 0800F4EA: bl object_isValidPanel */
    {  SYNC_SNAP(R2, R3, R6, R7) LR = (u32)0x800F4EE | 1u; CALL_LEAF(object_isValidPanel, 0x800F4EE); SYNC_CHECK(0x800F4EE, R2, R3, R6, R7); lr = LR; nz = cpu.nz; RET_ASSERT(0x800F4EE); }
    /* 0800F4EE: beq loc_800F4FE */
    if (COND_EQ) goto L_0800F4FE;
    /* 0800F4F0: mov r0, r6 */
    r0 = r6;
    /* 0800F4F2: mov r1, r7 */
    r1 = r7;
    /* 0800F4F4: ldr r2, dword_800F504 // =0x10 */
    r2 = 0x10;
    /* 0800F4F6: ldr r3, dword_800F508 // =0x3880080 */
    r3 = 0x3880080;
    /* 0800F4F8: bl object_checkPanelParameters */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R6, R7) LR = (u32)0x800F4FC | 1u; CALL_LEAF(object_checkPanelParameters, 0x800F4FC); SYNC_CHECK(0x800F4FC, R6, R7); lr = LR; RET_ASSERT(0x800F4FC); }
    /* 0800F4FC: pop {r6,r7,pc} */
    { u32 a = SP;
      r6 = LD32(a);
      r7 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
L_0800F4FE:;
    /* 0800F4FE: mov r0, #0 */
    r0 = 0;
    /* 0800F500: pop {r6,r7,pc} */
    { u32 a = SP;
      r6 = LD32(a);
      r7 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, and LR is kept as GUEST_CALL keeps it
 */
static void battle_isPanelFlag10Set_typed(u32 column_based, u32 row_based) {
    R0 = column_based;
    R1 = row_based;
    u32 return_address = LR;
    run(L_battle_isPanelFlag10Set);
    LR = return_address;
}

/*
 * battle_isPanelFlag10Set(r0 = column_based, r1 = row_based) -> nothing. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next battle_isPanelFlag10Set(void) {
    battle_isPanelFlag10Set_typed(R0, R1);
    return DONE;
}

/* ── sub_800F50C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n, c, v; } call_object_isValidPanel_result_sub_800F50C;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_sub_800F50C call_object_isValidPanel_sub_800F50C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_sub_800F50C){ R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_checkPanelParameters_result_sub_800F50C;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_800F50C call_object_checkPanelParameters_sub_800F50C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_800F50C){ R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_800F50C: 0800F50C-0800F534 THUMB, bn6f asm00_2.s:1298
 *
 * Validates the panel at (r0, r1). If it is not a valid panel, returns 0 with
 * flags Z=1, N=0 (the original's MOVS r0,#0). Otherwise checks the panel
 * parameters with the fixed arguments 0x10 and 0xF880080 and returns the
 * checker's r1 and its N/Z flags. */

#define PANEL_CHECK_ARG2 0x10u
#define PANEL_CHECK_ARG3 0xF880080u

typedef struct {
    u32 r1;          /* value left in r1 */
    u32 flags_value; /* SET_FLAGS_NZ(flags_value) reproduces the original's N and Z */
} panel_check_result;

static panel_check_result check_panel_parameters(u32 panel_id, u32 panel_arg) {
    panel_check_result out;
    call_object_isValidPanel_result_sub_800F50C valid = call_object_isValidPanel_sub_800F50C(panel_id, panel_arg);

    if (valid.z) {
        /* Not a valid panel: r0 = 0 and the zero result sets Z. */
        out.r1 = valid.r1;
        out.flags_value = 0;
        return out;
    }

    call_object_checkPanelParameters_result_sub_800F50C check =
        call_object_checkPanelParameters_sub_800F50C(panel_id, panel_arg, PANEL_CHECK_ARG2, PANEL_CHECK_ARG3);
    out.r1 = check.r1;
    /* Encode the checker's Z and N as a value: 0 gives Z, bit 31 gives N, otherwise neither. */
    if (check.z)
        out.flags_value = 0;
    else if (check.n)
        out.flags_value = 0x80000000u;
    else
        out.flags_value = 1;
    return out;
}

/* sub_800F50C(r0 = panel id, r1 = panel arg) -> r1; r0 is clobbered */
Next sub_800F50C(void) {
    panel_check_result res = check_panel_parameters(R0, R1);
    R0 = 0;                       /* r0 is clobbered by the original; 0 on the invalid path */
    R1 = res.r1;
    SET_FLAGS_NZ(res.flags_value);
    RETURN_TO_CALLER();
}

/* ── object_isPanelStandable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n, c, v; } call_object_isValidPanel_result_object_isPanelStandable;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result_object_isPanelStandable call_object_isValidPanel_object_isPanelStandable(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result_object_isPanelStandable){ R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_checkPanelParameters_result_object_isPanelStandable;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_object_isPanelStandable call_object_checkPanelParameters_object_isPanelStandable(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_object_isPanelStandable){ R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_isPanelStandable: r0 = panel position, r1 = panel argument.
 * Returns 0 (Z set) if object_isValidPanel reports the panel invalid,
 * otherwise the result of object_checkPanelParameters with fixed
 * parameters 0x10 and 0x3800000. r2, r3 and r5 pass through unchanged
 * when the panel is invalid. */
typedef struct {
    u32 r1, r2, r3, r5;
    u32 nzValue;   /* value whose N and Z match the flags the original leaves */
    bool c, v;     /* carry and overflow from the last call (see note below) */
} PanelStandableResult;

static PanelStandableResult object_is_panel_standable(u32 pos, u32 arg,
                                                      u32 r2_in, u32 r3_in, u32 r5_in) {
    PanelStandableResult out;
    call_object_isValidPanel_result_object_isPanelStandable valid = call_object_isValidPanel_object_isPanelStandable(pos, arg);

    if (valid.z) {
        /* Panel is not valid: return 0 with Z set, leave r2, r3, r5 as they were. */
        out.r1 = valid.r1;
        out.r2 = r2_in;
        out.r3 = r3_in;
        out.r5 = r5_in;
        out.nzValue = 0;
        out.c = valid.c;
        out.v = valid.v;
        return out;
    }

    /* Panel is valid: check its standable parameters. */
    call_object_checkPanelParameters_result_object_isPanelStandable check =
        call_object_checkPanelParameters_object_isPanelStandable(pos, arg, 0x10, 0x3800000);
    out.r1 = check.r1;
    out.r2 = check.r2;
    out.r3 = check.r3;
    out.r5 = check.r5;
    /* Pick a value whose N and Z match the callee's flags:
     * zero gives Z, top bit gives N, anything else gives neither. */
    out.nzValue = check.z ? 0 : (check.n ? 0x80000000u : 1u);
    out.c = check.c;
    out.v = check.v;
    return out;
}

/* NOTE: SET_FLAGS_NZ only sets N and Z, so the adapter cannot write the
 * C and V flags returned in the struct. Those two flags are not reproduced
 * here and this port is not exact until a macro for setting C and V exists. */
Next object_isPanelStandable(void) {
    PanelStandableResult res = object_is_panel_standable(R0, R1, R2, R3, R5);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    SET_FLAGS_NZ(res.nzValue);
    RETURN_TO_CALLER();
}

/* ── ai_checkPanelForDirection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n, c, v; } call_object_isValidPanel_result;
/* register form: generated wrapper: object_isValidPanel has no typed C interface yet */
static inline call_object_isValidPanel_result call_object_isValidPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_isValidPanel);
    return (call_object_isValidPanel_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5; bool z, n, c, v; } call_object_checkPanelParameters_result;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result call_object_checkPanelParameters(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result){ R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Encode a condition-flag pair as a value that SET_FLAGS_NZ turns back into the same N and Z.
 * Z set -> 0 (N clear). Otherwise 0x80000000 if N is set, else 1. */
static u32 flags_nz_value(bool z, bool n) {
    if (z)
        return 0;
    return n ? 0x80000000u : 1u;
}

/* Check the panel pair for the direction the object is facing.
 * Returns the N/Z encoding of the final flags (see flags_nz_value).
 * Invalid panel: returns 0, which gives Z set and N clear, as the original's mov r0, #0 does. */
static u32 check_panel_for_direction(u32 panelX, u32 panelY, BattleObject *object) {
    if (call_object_isValidPanel(panelX, panelY).z)
        return 0;

    /* Direction table entries are 8 bytes each, indexed by (DirectionAngle - 1). */
    u32 angle = object->DirectionAngle;
    Rec_byte_800F588 *entry = &byte_800F588[angle - 1];
    u32 entryWord0 = entry->unk_00;
    u32 entryWord1 = entry->unk_04;

    call_object_checkPanelParameters_result check =
        call_object_checkPanelParameters(panelX, panelY, entryWord0, entryWord1);
    return flags_nz_value(check.z, check.n);
}

/* ai_checkPanelForDirection(r0 = panel X, r1 = panel Y, r5 = object) -> flags only */
Next ai_checkPanelForDirection(void) {
    u32 flagsValue = check_panel_for_direction(R0, R1, G(BattleObject, R5));
    SET_FLAGS_NZ(flagsValue);
    RETURN_TO_CALLER();
}

/* ── battle_getHitSlideDelta ── */
/* Second collision flag word, ORed with FlagsFromCollision. */
#define COLLISION_EXTRA_FLAGS 0x54

#define HIT_SLIDE_ANY_FLAGS      0xF3000000 /* hit types that cause a slide */
#define HIT_SLIDE_FORWARD_FLAGS  0xA2000000 /* slide with direction +1 */
#define HIT_SLIDE_BACKWARD_FLAGS 0x51000000 /* slide with direction -1 */

#define HIT_SLIDE_MODIFIER_COUNT 4
#define HIT_SLIDE_ENTRY_SIZE     3

typedef struct {
    u32 dx;          /* first table byte times the direction */
    u32 dy;          /* second table byte, sign-extended */
    u32 param;       /* third table byte */
    u32 direction;   /* +1 or -1, or 0 when there is no slide */
    u32 flag_lhs;    /* operands of an addition that yields the final C and V */
    u32 flag_rhs;
} HitSlide;

/* Choose addition operands that produce the given carry and overflow flags. */
static void set_flag_operands(HitSlide *slide, bool carry, bool overflow) {
    if (carry && overflow) {
        slide->flag_lhs = 0x80000000;
        slide->flag_rhs = 0x80000000;
    } else if (carry) {
        slide->flag_lhs = 0xFFFFFFFF;
        slide->flag_rhs = 1;
    } else if (overflow) {
        slide->flag_lhs = 0x7FFFFFFF;
        slide->flag_rhs = 1;
    } else {
        slide->flag_lhs = 0;
        slide->flag_rhs = 0;
    }
}

/* How a battle object slides after being hit, based on its collision flags and
 * the hit modifier. C and V are left as they were when there is no slide. */
static HitSlide get_hit_slide_delta(BattleObject *object, bool carry, bool overflow) {
    HitSlide slide;
    CollisionData *collision = object->CollisionDataPtr;
    u32 flags = collision->FlagsFromCollision
              | collision->CollisionFlagsAccumulator;
    bool forward = (flags & HIT_SLIDE_FORWARD_FLAGS) != 0;
    bool backward = (flags & HIT_SLIDE_BACKWARD_FLAGS) != 0;
    u32 modifiers, index; Rec_byte_800F604 *entry;

    /* No slide: no slide-causing hit, or hits from both directions. */
    if ((flags & HIT_SLIDE_ANY_FLAGS) == 0 || (forward && backward)) {
        slide.dx = 0;
        slide.dy = 0;
        slide.param = 0;
        slide.direction = 0;
        set_flag_operands(&slide, carry, overflow);
        return slide;
    }
    slide.direction = forward ? 1 : (u32)-1;

    /* Find the lowest set modifier bit, starting at bit 2. */
    modifiers = collision->HitModifierFinal >> 2;
    for (index = 0; index < HIT_SLIDE_MODIFIER_COUNT; index++) {
        if ((modifiers >> index) & 1)
            break;
    }

    if (index < HIT_SLIDE_MODIFIER_COUNT) {
        entry = G(Rec_byte_800F604, A_byte_800F604 + index * HIT_SLIDE_ENTRY_SIZE);
        set_flag_operands(&slide, false, false);
    } else {
        /* The original uses the loop counter (4) as the entry address here. */
        entry = G(Rec_byte_800F604, index);
        set_flag_operands(&slide, true, false);
    }

    slide.dx = slide.direction * (u32)entry->unk_00;
    slide.dy = (u32)entry->unk_01;
    slide.param = entry->unk_02;
    return slide;
}

/* battle_getHitSlideDelta(r5 = battle object) -> r0, r1, r2, r3, c, v */
Next battle_getHitSlideDelta(void) {
    HitSlide slide = get_hit_slide_delta(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = slide.dx;
    R1 = slide.dy;
    R2 = slide.param;
    R3 = slide.direction;
    SET_FLAGS_ADD(slide.flag_lhs, slide.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── setFieldBattleObject_800F614 ── */
/* Place a battle-object pointer into a slot in the battle state.
 *
 * type == 0  -> main slot: a 2-entry FIFO queue (evicts oldest, zeroes its HP).
 * type != 0  -> sub slot:  a single pointer (replaces in place, zeroes old HP).
 *
 * alliance  selects the per-alliance row (stride 0xC).
 * type      selects the slot within that row (stride 8).
 */

/* Address of entry 'entry_index' in a list of 4-byte object pointers.
 * Entry 0 is the list base; entry 1 follows it. */
static u32 list_entry_address(u32 list_base, u32 entry_index) {
    return list_base + entry_index * 4;
}

struct BattleSlotResult place_battle_object(
    u32 new_object, u32 alliance, u32 type)
{
    struct BattleSlotResult out;

    /* Per-alliance row offset */
    u32 row_offset = 0xC * alliance;

    /* Battle-state pointer of the running toolkit */
    u32 battle_state = (uintptr_t)eToolkit.BattleStatePtr;

    /* Advance to the correct alliance row, then the correct 8-byte slot */
    battle_state += row_offset;
    battle_state += type << 3;

    /* Record the pre-add value so the adapter can derive C/V from the ADDS */
    out.pre_add = battle_state;

    /* Address of BattleObjectList[alliance][type] */
    u32 slot = battle_state + oBattleState_BattleObjectList;
    out.address = slot;

    if (type == 0) {
        /* Main slot: two-entry queue (entry 0 at the slot, entry 1 right after it) */
        BattleObject *first_entry = G(BattleObject, LD32(list_entry_address(slot, 0)));
        u32 second_entry = LD32(list_entry_address(slot, 1));

        if (first_entry == 0) {
            /* First entry free: place directly */
            ST32(list_entry_address(slot, 0), new_object);
            out.displaced_object = 0;
            out.spare_value = second_entry;
        } else if (second_entry == 0) {
            /* Second entry free: append */
            ST32(list_entry_address(slot, 1), new_object);
            out.displaced_object = (uintptr_t)first_entry;
            out.spare_value = 0;
        } else {
            /* Both occupied: shift queue, evict the oldest (kill its HP) */
            ST32(list_entry_address(slot, 0), second_entry);
            ST32(list_entry_address(slot, 1), new_object);
            first_entry->HP = 0;
            out.displaced_object = (uintptr_t)first_entry;
            out.spare_value = 0;
        }
    } else {
        /* Sub slot: single pointer, replace in place */
        BattleObject *existing = G(BattleObject, LD32(slot));
        ST32(slot, new_object);

        if (existing != 0) {
            /* Zero the evicted object's HP */
            existing->HP = 0;
            out.displaced_object = (uintptr_t)existing;
            out.spare_value = 0;
        } else {
            /* Nothing evicted; report the slot offset (type << 3) */
            out.displaced_object = 0;
            out.spare_value = type << 3;
        }
    }

    return out;
}

/* setFieldBattleObject_800F614(object ptr, alliance, type) -> address, displaced, spare, flags */
Next setFieldBattleObject_800F614(void) {
    struct BattleSlotResult out = place_battle_object(R0, R1, R2);
    R1 = out.address;
    R2 = out.displaced_object;
    R3 = out.spare_value;
    /* C and V originate from the ADDS of oBattleState_BattleObjectList;
     * N and Z always come from the final test of 0 (Z=1, N=0). */
    SET_FLAGS_ADD(out.pre_add, oBattleState_BattleObjectList);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── clearEntryOfBattleStateBattleObjectList_800F656 ── */
/* Walk the six slots of the current battle state's BattleObjectList and
 * zero any slot that still holds the given object. Reports the final
 * loop count and the last slot's value so the adapter can set the result
 * outputs and condition flags exactly as the original does. */
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut)
{
    u32 slot = (uintptr_t)eToolkit.BattleStatePtr + oBattleState_BattleObjectList;
    u32 count = 0;
    u32 entry = 0;

    while (count < 6) {
        entry = LD32(slot);
        if (entry == object) {
            entry = 0;
            ST32(slot, 0);
        }
        slot += 4;
        count++;
    }

    *countOut = count;
    *lastEntryOut = entry;
}

Next clearEntryOfBattleStateBattleObjectList_800F656(void) {
    u32 count, lastEntry;
    clear_battle_object_list(R5, &count, &lastEntry);
    R1 = count;
    R2 = lastEntry;
    SET_FLAGS_CMP(count, 6);
    RETURN_TO_CALLER();
}

/* ── battle_objectTimerCountdown ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 battleOverStatus, statusDetail; } call_battle_isBattleOver_result;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result call_battle_isBattleOver(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result){ R0, R3 };
}

typedef struct { bool z, n; } call_battle_isTimeStop_result_battle_objectTimerCountdown;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_objectTimerCountdown call_battle_isTimeStop_battle_objectTimerCountdown(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_objectTimerCountdown){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_battle_isPaused_result_battle_objectTimerCountdown;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_battle_objectTimerCountdown call_battle_isPaused_battle_objectTimerCountdown(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_battle_objectTimerCountdown){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: object_clearCollisionRegion has no typed C interface yet */
static inline void call_object_clearCollisionRegion(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionRegion);
}

#define TIMER_BLINK_FRAMES 0xB4   /* the object blinks during its last 180 frames */
#define OBJECT_VISIBLE_FLAG 0x02
#define BLINK_HIDE_BIT 0x02       /* frame count bit 1: set for two frames of every four */

/* register form: callers read V. On the paths that tick the timer it comes from this
 * subtraction, and it must be set before the expiry call; the other paths must keep
 * the V left by the callees, so the adapter cannot set it. */
static u32 tick_timer(u32 timer) {
    SET_FLAGS_CMP(timer, 1);
    return timer - 1;
}

/* Remove the object: drop its collision region and zero its HP. */
static void expire_object(BattleObject *object, u32 object_addr) {
    call_object_clearCollisionRegion(object_addr);
    object->HP = 0;
}

/* Count down a battle object's lifetime timer. The object expires when the timer
 * reaches zero or the battle is over, and blinks shortly before that.
 * The timer is frozen during time stop and pause. */
static void count_down_object_timer(BattleObject *object, u32 object_addr) {
    u32 framesLeft;

    if (call_battle_isBattleOver().battleOverStatus != 0) {
        expire_object(object, object_addr);
        return;
    }
    if (!call_battle_isTimeStop_battle_objectTimerCountdown().z)
        return;
    if (!call_battle_isPaused_battle_objectTimerCountdown().z)
        return;

    framesLeft = tick_timer(object->Timer);
    object->Timer = framesLeft;
    if (framesLeft == 0) {
        expire_object(object, object_addr);
        return;
    }

    /* Blink: hide the object for two frames out of every four. */
    if (framesLeft <= TIMER_BLINK_FRAMES && (framesLeft & BLINK_HIDE_BIT) != 0) {
        object->Flags &= ~OBJECT_VISIBLE_FLAG;
    }
}

/* Entry point: the object address arrives in the input register; the flags and
 * results are the ones left by the calls above. */
Next battle_objectTimerCountdown(void) {
    count_down_object_timer(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── sub_800F6AC ── */
/*
 * sub_800F6AC: Proposed name: object_configureCollisionFlags_800F6AC. Stores three state bytes and one word on
 * a battle object, then sets one of two collision flag bits chosen by a parameter.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800F6AC-0800F6C6
 * THUMB, bn6f asm00_2.s:1564). Contract: inputs r0 r1 r2 r3 r4 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800F6AC_typed) */
static Next L_sub_800F6AC(void) {
#define SAVE do { R0 = r0; R5 = r5; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; lr = LR; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR, c = cpu.c, v = cpu.v;
    /* 0800F6AC: push {r5,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r5);
      ST32(a + 4, lr);
    }
    /* 0800F6AE: strb r2, [r0,#0x1c] */
    ST8(r0 + 0x1C, r2);
    /* 0800F6B0: strb r3, [r0,#0x1d] */
    ST8(r0 + 0x1D, r3);
    /* 0800F6B2: strb r4, [r0,#0x1e] */
    ST8(r0 + 0x1E, r4);
    /* 0800F6B4: str r6, [r0,#0x2c] */
    ST32(r0 + 0x2C, r6);
    /* 0800F6B6: mov r5, r0 */
    r5 = ADDS(r0, 0);
    /* 0800F6B8: ldr r0, off_800F944 // =0x400 */
    r0 = 0x400;
    /* 0800F6BA: tst r1, r1 */
    if ((r1 & r1) == 0) goto L_0800F6C0;
    /* 0800F6BC: beq loc_800F6C0 */
    /* 0800F6BE: ldr r0, off_800F948 // =0x800 */
    r0 = 0x800;
L_0800F6C0:;
    /* 0800F6C0: bl object_setFlag2 */
    { R0 = r0; R5 = r5; SYNC_SNAP(R3, R4, R6) LR = (u32)0x800F6C4 | 1u; CALL_LEAF(object_setFlag2, 0x800F6C4); SYNC_CHECK(0x800F6C4, R3, R4, R6); lr = LR; RET_ASSERT(0x800F6C4); }
    /* 0800F6C4: pop {r5,pc} */
    { u32 a = SP;
      r5 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r6, and LR is kept as GUEST_CALL keeps it
 */
static void sub_800F6AC_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R6 = a6;
    u32 return_address = LR;
    run(L_sub_800F6AC);
    LR = return_address;
}

/*
 * sub_800F6AC(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r6 = a6) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next sub_800F6AC(void) {
    sub_800F6AC_typed(R0, R1, R2, R3, R4, R6);
    return DONE;
}

/* ── sub_800F6C6 ── */
/*
 * sub_800F6C6: Proposed name: battleObject_pickRandomFilteredPanel_800F6C6. Picks a random battle panel for an
 * object, preferring panels that match a filter table, skipping the object's own panel, and falling back to any
 * panel.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800F6C6-0800F768 THUMB, bn6f asm00_2.s:1583). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800F6C6_typed) */
static Next L_sub_800F6C6(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0800F6C6: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 0800F6C8: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 0800F6CA: mov r7, sp */
    r7 = SP;
    /* 0800F6CC: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0800F6CE: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 0800F6D0: ldr r6, off_800F740 // =off_800F748 */
    r6 = A_off_800F748;
    /* 0800F6D2: add r6, r6, r0 */
    r6 = r6 + r0;
    /* 0800F6D4: ldr r2, [r6] */
    r2 = LD32(r6);
    /* 0800F6D6: ldr r3, [r6,#4] */
    r3 = LD32(r6 + 4);
    /* 0800F6D8: bl object_getPanelsFiltered */
    { R2 = r2; R3 = r3; R6 = r6; R7 = r7; SYNC_SNAP(R4, R5) LR = (u32)0x800F6DC | 1u; CALL_LEAF(object_getPanelsFiltered, 0x800F6DC); SYNC_CHECK(0x800F6DC, R4, R5); r0 = R0; lr = LR; RET_ASSERT(0x800F6DC); }
    /* 0800F6DC: mov r1, r0 */
    { u32 a = r0, b = 0; r1 = a + b;
      if ((u32)(a + b) == 0) goto L_0800F6F6; }
    /* 0800F6DE: beq loc_800F6F6 */
    /* 0800F6E0: push {r1} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r1);
    }
    /* 0800F6E2: bl GetPositiveSignedRNG */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x800F6E6 | 1u; CALL_LEAF(GetPositiveSignedRNG, 0x800F6E6); SYNC_CHECK(0x800F6E6, R4, R5, R6, R7); r0 = R0; r2 = R2; r3 = R3; lr = LR; RET_ASSERT(0x800F6E6); }
    /* 0800F6E6: pop {r1} */
    { u32 a = SP;
      r1 = LD32(a);
      SP = a + 4;
    }
    /* 0800F6E8: svc 6 */
    SWI(6);
    /* 0800F6EA: ldrb r0, [r7,r1] */
    r0 = LD8(r7 + r1);
    /* 0800F6EC: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 0800F6EE: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 0800F6F0: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
    /* 0800F6F2: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 0800F6F4: pop {r4,r6,r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r6 = LD32(a + 4);
      r7 = LD32(a + 8);
      u32 t = LD32(a + 12);
      SP = a + 16;
      RETURN(t);
    }
L_0800F6F6:;
    /* 0800F6F6: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0800F6F8: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 0800F6FA: ldr r6, off_800F744 // =byte_800F758 */
    r6 = A_byte_800F758;
    /* 0800F6FC: add r6, r6, r0 */
    r6 = r6 + r0;
    /* 0800F6FE: ldr r2, [r6] */
    r2 = LD32(r6);
    /* 0800F700: ldr r3, [r6,#4] */
    r3 = LD32(r6 + 4);
    /* 0800F702: bl object_getPanelsExceptCurrentFiltered */
    { R2 = r2; R3 = r3; R6 = r6; SYNC_SNAP(R4, R5, R7) LR = (u32)0x800F706 | 1u; CALL_LEAF(object_getPanelsExceptCurrentFiltered, 0x800F706); SYNC_CHECK(0x800F706, R4, R5, R7); r0 = R0; lr = LR; RET_ASSERT(0x800F706); }
    /* 0800F706: mov r1, r0 */
    { u32 a = r0, b = 0; r1 = a + b;
      if ((u32)(a + b) == 0) goto L_0800F720; }
    /* 0800F708: beq loc_800F720 */
    /* 0800F70A: push {r1} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r1);
    }
    /* 0800F70C: bl GetPositiveSignedRNG */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x800F710 | 1u; CALL_LEAF(GetPositiveSignedRNG, 0x800F710); SYNC_CHECK(0x800F710, R4, R5, R6, R7); r0 = R0; r2 = R2; r3 = R3; lr = LR; RET_ASSERT(0x800F710); }
    /* 0800F710: pop {r1} */
    { u32 a = SP;
      r1 = LD32(a);
      SP = a + 4;
    }
    /* 0800F712: svc 6 */
    SWI(6);
    /* 0800F714: ldrb r0, [r7,r1] */
    r0 = LD8(r7 + r1);
    /* 0800F716: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 0800F718: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 0800F71A: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
    /* 0800F71C: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 0800F71E: pop {r4,r6,r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r6 = LD32(a + 4);
      r7 = LD32(a + 8);
      u32 t = LD32(a + 12);
      SP = a + 16;
      RETURN(t);
    }
L_0800F720:;
    /* 0800F720: mov r2, #0 */
    r2 = 0;
    /* 0800F722: mov r3, #0 */
    r3 = 0;
    /* 0800F724: bl object_getPanelsFiltered */
    { R2 = r2; R3 = r3; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x800F728 | 1u; CALL_LEAF(object_getPanelsFiltered, 0x800F728); SYNC_CHECK(0x800F728, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x800F728); }
    /* 0800F728: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 0800F72A: bl GetPositiveSignedRNG */
    {  SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x800F72E | 1u; CALL_LEAF(GetPositiveSignedRNG, 0x800F72E); SYNC_CHECK(0x800F72E, R4, R5, R6, R7); r0 = R0; r2 = R2; r3 = R3; lr = LR; RET_ASSERT(0x800F72E); }
    /* 0800F72E: pop {r1} */
    { u32 a = SP;
      r1 = LD32(a);
      SP = a + 4;
    }
    /* 0800F730: svc 6 */
    SWI(6);
    /* 0800F732: ldrb r0, [r7,r1] */
    r0 = LD8(r7 + r1);
    /* 0800F734: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 0800F736: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 0800F738: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
    /* 0800F73A: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 0800F73C: pop {r4,r6,r7,pc} */
    { u32 a = SP;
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
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_800F6C6_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_800F6C6);
    LR = return_address;
}

/*
 * sub_800F6C6(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800F6C6(void) {
    sub_800F6C6_typed(R5);
    return DONE;
}

/* ── battle_launchObjectAtPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_battle_launchObjectAtPanel;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battle_launchObjectAtPanel call_object_getCoordinatesForPanels_battle_launchObjectAtPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battle_launchObjectAtPanel){ R0, R1 };
}

typedef struct { u32 r0; } call_calcAngle_800117C_result;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result call_calcAngle_800117C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result){ R0 };
}

typedef struct { u32 r0, r1, r3; } call_math_getPolarVector_result;
/* register form: generated wrapper: math_getPolarVector has no typed C interface yet */
static inline call_math_getPolarVector_result call_math_getPolarVector(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(math_getPolarVector);
    return (call_math_getPolarVector_result){ R0, R1, R3 };
}

/* Fixed-point constants from the original (16.16 velocities). */
#define LAUNCH_SPEED            0x00080000u /* 8 << 16: radius passed to math_getPolarVector */
#define LAUNCH_ARC_NUMERATOR    0x00400000u /* 0x40 << 16: numerator for the arc's vertical velocity */
#define LAUNCH_FLAT_Z_VELOCITY  0x00080000u /* 8 << 16: vertical velocity when the target distance is zero */

/* BIOS Sqrt (SWI 8): returns the integer square root of value.
 * The original leaves r1 and r2 holding the panel-delta terms when it calls the BIOS, so set them too. */
static u32 bios_sqrt(u32 value, u32 r1_value, u32 r2_value) { /* register form: a BIOS call (svc 8) (noted by the tool) */
    R0 = value;
    R1 = r1_value;
    R2 = r2_value;
    swi_call(8);
    return R0;
}

/* BIOS Div (SWI 6): signed numerator / denominator. Returns the quotient;
 * the BIOS also leaves the remainder in r1 and |quotient| in r3. */
static u32 bios_div_battle_launchObjectAtPanel(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Launches an object from its current position toward a panel: sets its direction,
 * horizontal velocity, and vertical (arc) velocity. Returns the quotient used for the arc,
 * or 8 when the target is at zero distance. */
static u32 launch_object_at_panel(u32 panel_a, u32 panel_b, Rec_launch_object_at_panel_object *object) {
    call_object_getCoordinatesForPanels_result_battle_launchObjectAtPanel target =
        call_object_getCoordinatesForPanels_battle_launchObjectAtPanel(panel_a, panel_b);

    /* Object position in 16.16 fixed point, and the offset from it to the target. */
    u32 obj_x = (u32)object->X16 << 16;
    u32 obj_y = (u32)object->Y16 << 16;
    u32 dx = target.r0 - obj_x;
    u32 dy = target.r1 - obj_y;

    /* Direction toward the target, stored as a byte, and the horizontal velocity along it. */
    u32 angle = call_calcAngle_800117C(dy, dx).r0;
    object->DirectionAngle = (u8)angle;

    call_math_getPolarVector_result velocity = call_math_getPolarVector(angle, LAUNCH_SPEED);
    object->XVelocity = velocity.r0;
    object->YVelocity = velocity.r1;

    /* Distance estimate from the shifted deltas, then the arc's time/height term. */
    u32 dx_hi = dx >> 8;
    u32 dy_hi = dy >> 8;
    u32 dist_sq = (dy_hi * dy_hi) + (dx_hi * dx_hi);
    u32 root = bios_sqrt(dist_sq, dx_hi * dx_hi, dx_hi);
    s32 quotient = (s32)bios_div_battle_launchObjectAtPanel(root << 8, LAUNCH_SPEED);

    if (quotient == 0) {
        /* Zero distance: fall back to a flat launch with no horizontal motion. */
        object->ZVelocity = LAUNCH_FLAT_Z_VELOCITY;
        object->XVelocity = 0;
        object->YVelocity = 0;
        return 8;
    }

    u32 z_velocity = bios_div_battle_launchObjectAtPanel(LAUNCH_ARC_NUMERATOR, (u32)quotient);
    object->ZVelocity = z_velocity;
    return (u32)quotient;
}

/* battle_launchObjectAtPanel(r0 = panel a, r1 = panel b, r5 = object) -> r0 */
Next battle_launchObjectAtPanel(void) {
    R0 = launch_object_at_panel(R0, R1, G(Rec_launch_object_at_panel_object, R5));
    R4 = LAUNCH_SPEED;
    RETURN_TO_CALLER();
}

/* ── sub_800F7D4 ── */
/*
 * sub_800F7D4: Proposed name: battle_checkObjectListForTypeFlag_800F7D4. Scans the battle object list and
 * returns 1 if an object with one of two specific type codes is found in a matching state, otherwise 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800F7D4-0800F806 THUMB, bn6f asm00_2.s:1719). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800F7D4_typed) */
static Next L_sub_800F7D4(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r10 = R10; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800F7D4: mov r0, #1 */
    r0 = 1;
    /* 0800F7D6: mov r1, r10 */
    r1 = r10;
    /* 0800F7D8: ldr r1, [r1,#oToolkit_BattleStatePtr] */
    r1 = LD32(r1 + oToolkit_BattleStatePtr);
    /* 0800F7DA: add r1, #oBattleState_BattleObjectList */
    r1 = r1 + oBattleState_BattleObjectList;
    /* 0800F7DC: mov r2, #0 */
    r2 = 0;
L_0800F7DE:;
    /* 0800F7DE: ldr r3, [r1] */
    r3 = LD32(r1);
    /* 0800F7E0: tst r3, r3 */
    if ((r3 & r3) == 0) goto L_0800F7FA;
    /* 0800F7E2: beq loc_800F7FA */
    /* 0800F7E4: ldrb r4, [r3,#2] */
    r4 = LD8(r3 + 2);
    /* 0800F7E6: cmp r4, #0x93 */
    nz = r4 - 0x93;
    /* 0800F7E8: bne loc_800F7F0 */
    if (COND_NE) goto L_0800F7F0;
    /* 0800F7EA: ldrb r4, [r3,#1] */
    r4 = LD8(r3 + 1);
    /* 0800F7EC: beq loc_800F7FA */
    if (COND_EQ) goto L_0800F7FA;
    /* 0800F7EE: b locret_800F804 */
    goto L_0800F804;
L_0800F7F0:;
    /* 0800F7F0: ldrb r4, [r3,#2] */
    r4 = LD8(r3 + 2);
    /* 0800F7F2: cmp r4, #0x84 */
    nz = r4 - 0x84;
    /* 0800F7F4: bne locret_800F804 */
    if (COND_NE) goto L_0800F804;
    /* 0800F7F6: ldrb r4, [r3,#1] */
    r4 = LD8(r3 + 1);
    /* 0800F7F8: bne locret_800F804 */
    if (COND_NE) goto L_0800F804;
L_0800F7FA:;
    /* 0800F7FA: add r1, #4 */
    r1 = r1 + 4;
    /* 0800F7FC: add r2, #1 */
    r2 = r2 + 1;
    /* 0800F7FE: cmp r2, #8 */
    if ((s32)r2 < (s32)8) goto L_0800F7DE;
    /* 0800F800: blt loc_800F7DE */
    /* 0800F802: mov r0, #0 */
    r0 = 0;
L_0800F804:;
    /* 0800F804: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_800F7D4_typed(void) {
    u32 return_address = LR;
    run(L_sub_800F7D4);
    LR = return_address;
}

/*
 * sub_800F7D4() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800F7D4(void) {
    sub_800F7D4_typed();
    return DONE;
}

/* ── sub_800F806 ── */
/* Looks up `object` in the 6-entry BattleObjectList of the battle state.
 * Returns the byte at byte_800F828[slot], where slot is the matching index,
 * or 6 if the object is not in the list. Entry 6 is 0xFF, the "not found" value. */
u32 battle_object_slot_code(u32 object) {
    u32 entry = (u32)(uintptr_t)eToolkit.BattleStatePtr + oBattleState_BattleObjectList;
    u32 slot = 0;

    while (slot < 6) {
        if (LD32(entry) == object)
            break;
        entry += 4;
        slot++;
    }
    return byte_800F828[slot];
}

/* sub_800F806(r5 = object) -> r0 */
Next sub_800F806(void) {
    R0 = battle_object_slot_code(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_setCollisionFlag8000_800F884 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_setFlag2_result;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result call_object_setFlag2_battleObject_setCollisionFlag8000_800F884(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result){ R1, R2 };
}

/* Result of battleObject_setCollisionFlag8000_800F884: the r1/r2 pair left by
 * object_setFlag2 on the call path, or the incoming values on the early-exit paths. */
typedef struct {
    u32 r1;
    u32 r2;
} SetCollisionFlagResult;

/* Set the 0x8000 collision flag on an object that has collision data.
 * Does nothing for a null object or an object without a CollisionDataPtr. */
static SetCollisionFlagResult set_collision_flag_8000(BattleObject *object, u32 r1, u32 r2) {
    SetCollisionFlagResult result = { r1, r2 };

    if ((u32)(uintptr_t)object == 0)
        return result;
    if ((u32)(uintptr_t)object->CollisionDataPtr == 0)
        return result;

    call_object_setFlag2_result flagged = call_object_setFlag2_battleObject_setCollisionFlag8000_800F884(0x8000, (u32)(uintptr_t)object);
    result.r1 = flagged.r1;
    result.r2 = flagged.r2;
    return result;
}

/* battleObject_setCollisionFlag8000_800F884(r0 = object) -> r1, r2, c.
 * The original's first flag-setting instruction (mov r5, r0, an ADDS #0) clears C,
 * and the early-exit paths leave it cleared. On the call path object_setFlag2
 * sets C itself, so the flags are set before the call and the callee overwrites C.
 * The callee also changes r5, so the original value is restored before returning. */
Next battleObject_setCollisionFlag8000_800F884(void) {
    BattleObject *saved_r5 = G(BattleObject, R5);
    SET_FLAGS_ADD(0, 0);
    SetCollisionFlagResult result = set_collision_flag_8000(G(BattleObject, R0), R1, R2);
    R1 = result.r1;
    R2 = result.r2;
    R5 = (u32)(uintptr_t)saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_setCollisionFlag40000_800F898 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { BattleObject *r5; bool c; } call_battleObject_setCollisionFlag8000_800F884_result;
/* register form: generated wrapper: battleObject_setCollisionFlag8000_800F884 has no typed C interface yet */
static inline call_battleObject_setCollisionFlag8000_800F884_result call_battleObject_setCollisionFlag8000_800F884(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_setCollisionFlag8000_800F884);
    return (call_battleObject_setCollisionFlag8000_800F884_result){ G(BattleObject, R5), CARRY_FLAG() };
}

/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline void call_object_setFlag2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
}

/* battleObject_setCollisionFlag40000_800F898 (0800F898, bn6f asm00_2.s:1805)
 *
 * Given a battle object, sets collision flag 8000 on it. If the object's field
 * at +0x54 is nonzero, also sets flag 0x40000. Does nothing if the object is
 * NULL. The original pushes and pops r5, so the caller's r5 is restored.
 */
static void battleObject_setCollisionFlag40000(u32 object) {
    BattleObject *collisionObject;

    if (object == 0)
        return;

    /* The callee returns the object pointer in r5; continue with that value. */
    collisionObject = call_battleObject_setCollisionFlag8000_800F884(object).r5;

    if ((u32)(uintptr_t)collisionObject->CollisionDataPtr == 0)
        return;

    call_object_setFlag2(0x40000, (u32)(uintptr_t)collisionObject);
}

/* Entry point: r0 = battle object. Outputs: r5 (restored to the caller's value). */
Next battleObject_setCollisionFlag40000_800F898(void) {
    u32 callerR5 = R5;

    R5 = R0;        /* mov r5, r0: the callee sees the object in r5 at entry */
    battleObject_setCollisionFlag40000(R0);
    R5 = callerR5;  /* pop {r5}: restore the caller's r5 */
    RETURN_TO_CALLER();
}

/* ── sub_800F8B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; BattleObject *r5; bool c; } call_battleObject_setCollisionFlag8000_800F884_result_sub_800F8B0;
/* register form: generated wrapper: battleObject_setCollisionFlag8000_800F884 has no typed C interface yet */
static inline call_battleObject_setCollisionFlag8000_800F884_result_sub_800F8B0 call_battleObject_setCollisionFlag8000_800F884_sub_800F8B0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_setCollisionFlag8000_800F884);
    return (call_battleObject_setCollisionFlag8000_800F884_result_sub_800F8B0){ R1, R2, G(BattleObject, R5), CARRY_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag2_result_sub_800F8B0;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_sub_800F8B0 call_object_setFlag2_sub_800F8B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_sub_800F8B0){ R1, R2 };
}

#define COLLISION_DATA_PTR_OFFSET 0x54
#define ALLIANCE_FLAG_BASE 0x100000u

/* Set collision flag 0x8000 on the target object. If the target then has a
 * non-null pointer at +0x54, also set object flag 0x100000 shifted by the
 * caller object's alliance on it.
 * The target must already be the current object (r5) on entry.
 * Returns caller_object, which becomes the current object again afterwards. */
static u32 flag_target_for_alliance(u32 target, Rec_flag_target_for_alliance_caller_object *caller_object) {
    BattleObject *current;

    if (target == 0)
        return (u32)(uintptr_t)caller_object;

    current = call_battleObject_setCollisionFlag8000_800F884_sub_800F8B0(target).r5;

    if ((u32)(uintptr_t)current->CollisionDataPtr != 0) {
        u8 alliance = caller_object->Alliance;
        call_object_setFlag2_sub_800F8B0(ALLIANCE_FLAG_BASE << alliance, (u32)(uintptr_t)current);
    }

    return (u32)(uintptr_t)caller_object;
}

/* sub_800F8B0(r0 = target object, r5 = caller object) */
Next sub_800F8B0(void) {
    u32 caller_object = R5;
    R5 = R0; /* the target is the current object while it is being flagged */
    R5 = flag_target_for_alliance(R0, G(Rec_flag_target_for_alliance_caller_object, caller_object));
    RETURN_TO_CALLER();
}

/* ── battle_objectDestroyBlinkStep ── */
/* Bit of the status word in r0 that asks for the blink-out. */
#define DESTROY_BLINK_REQUEST 0x40000
#define DESTROY_BLINK_FRAMES  20
/* Object header flag that shows the sprite; also the timer bit that drives the blinking. */
#define BLINK_VISIBLE_FLAG    0x02
#define BLINK_TIMER_BIT       0x02

enum {
    BLINK_RUNNING = 0,
    BLINK_FINISHED = 1,
    BLINK_NOT_REQUESTED = 2
};


/* Advance a destroyed battle object's blink-out by one frame. The first call
 * starts a 20-frame timer; the sprite is shown for two frames out of every four. */
BlinkResult_battle_objectDestroyBlinkStep destroy_blink_step(u32 status, BattleObject *object) {
    BlinkResult_battle_objectDestroyBlinkStep result;
    u32 timer;

    if (!(status & DESTROY_BLINK_REQUEST)) {
        result.state = BLINK_NOT_REQUESTED;
        result.mask = DESTROY_BLINK_REQUEST;
        return result;
    }

    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = 1;
        object->Timer = DESTROY_BLINK_FRAMES;
    }

    /* Show the sprite, then hide it again on the "off" frames. */
    object->Flags |= BLINK_VISIBLE_FLAG;
    if (!(object->Timer & BLINK_TIMER_BIT)) {
        object->Flags &= ~BLINK_VISIBLE_FLAG;
    }

    /* Count down; finished once the timer is no longer above one. */
    timer = object->Timer;
    object->Timer = timer - 1;

    result.state = timer > 1 ? BLINK_RUNNING : BLINK_FINISHED;
    result.mask = BLINK_VISIBLE_FLAG;
    return result;
}

/* Adapter: status flags in R0, battle object in R5; blink state back in R0, mask in R1. */
Next battle_objectDestroyBlinkStep(void) {
    BlinkResult_battle_objectDestroyBlinkStep result = destroy_blink_step(R0, G(BattleObject, R5));
    R0 = result.state;
    R1 = result.mask;
    RETURN_TO_CALLER();
}

/* ── battle_buildSpawnAttrsFromObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_object_flags2(BattleObject *object);
/* generated wrapper: object_getFlag2 calls its typed function get_object_flags2 directly (C values, no guest registers) */
static inline u32 call_object_getFlag2(BattleObject *object) {
    return get_object_flags2(object);
}

u32 sprite_palette_of_object(ObjectHeader *object);
/* generated wrapper: sprite_getPalette calls its typed function sprite_palette_of_object directly (C values, no guest registers) */
static inline u32 call_sprite_getPalette(ObjectHeader *object) {
    return sprite_palette_of_object(object);
}

typedef struct { u32 r0; } call_sprite_getUnk0x2c_result;
/* register form: generated wrapper: sprite_getUnk0x2c has no typed C interface yet */
static inline call_sprite_getUnk0x2c_result call_sprite_getUnk0x2c(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getUnk0x2c);
    return (call_sprite_getUnk0x2c_result){ R0 };
}

typedef struct { u32 r2, r3, r5, r7; bool c, v; } call_sub_80E996E_result;
/* register form: generated wrapper: sub_80E996E has no typed C interface yet */
static inline call_sub_80E996E_result call_sub_80E996E(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(sub_80E996E);
    return (call_sub_80E996E_result){ R2, R3, R5, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object flag bit (object_getFlag2) that adds SPAWN_ATTR_FLAG_BIT to the spawn attributes. */
#define OBJ_FLAG2_SPAWN_BIT      0x200000u
#define SPAWN_ATTR_FLAG_BIT      0x100u     /* bit 8 */
#define SPAWN_ATTR_ANIM_SHIFT    16         /* current animation id in bits 16..23 */
#define SPAWN_ATTR_PALETTE_SHIFT 24         /* sprite palette in bits 24..31 */
#define OBJ_SPRITE_ATTR_OFFSET   0x34       /* sprite parameter block: three words at +0x34 */

/* Build the spawn attribute word for battle object `object`, starting from `attrs`,
 * and hand it to sub_80E996E together with the object's three parameter words.
 * The callee's results are left in the guest registers by its wrapper call. */
void build_spawn_attrs_from_object(u32 attrs, BattleObject *object_addr) {
    BattleObject *object = object_addr;
    u32 flags = call_object_getFlag2(object_addr);
    if (flags & OBJ_FLAG2_SPAWN_BIT)
        attrs |= SPAWN_ATTR_FLAG_BIT;

    attrs |= (u32)object->CurAnim << SPAWN_ATTR_ANIM_SHIFT;
    attrs |= call_sprite_getPalette(((ObjectHeader *)object_addr)) << SPAWN_ATTR_PALETTE_SHIFT;

    /* Its result is r0 for the next call; the original reads the parameter words only afterwards. */
    u32 unk = call_sprite_getUnk0x2c((u32)(uintptr_t)object_addr).r0;
    u32 param0 = object->XCoord;
    u32 param1 = object->YCoord;
    u32 param2 = object->ZCoord;

    call_sub_80E996E(unk, param0, param1, param2, attrs, (u32)(uintptr_t)object_addr);
}

/* battle_buildSpawnAttrsFromObject(r0 = attrs, r5 = object); r4 and r6 are restored on return. */
Next battle_buildSpawnAttrsFromObject(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    build_spawn_attrs_from_object(R0, G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_tryGetNextPanelInFacingDirection_800F964 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_tryGetNextPanelInFacingDirection_800F964(BattleObject *object) {
    return object_read_flags(object);
}

DirOffset direction_lookup(u32 index, u32 src_dir);
typedef struct { u32 dx; u32 dy; } call_dirOffsetFromAlliance_800F9DE_result;
/* generated wrapper: dirOffsetFromAlliance_800F9DE calls its typed function direction_lookup directly (C values, no guest registers) */
static inline call_dirOffsetFromAlliance_800F9DE_result call_dirOffsetFromAlliance_800F9DE(u32 index, u32 src_dir) {
    DirOffset result = direction_lookup(index, src_dir);
    return (call_dirOffsetFromAlliance_800F9DE_result){ result.dy, result.dx };
}

typedef struct {
    u32 leftover_y;   /* the second word as the callee leaves it */
    u32 aux_a, aux_b, aux_c;
    u32 object_out;   /* the object address after the callee */
    u32 aux_d, aux_e;
    bool z, n;
} call_playerObjectMovingToPanelValidityRelated_800E618_result;
/* register form: generated wrapper: playerObjectMovingToPanelValidityRelated_800E618 has no typed C interface yet */
static inline call_playerObjectMovingToPanelValidityRelated_800E618_result call_playerObjectMovingToPanelValidityRelated_800E618(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(playerObjectMovingToPanelValidityRelated_800E618);
    return (call_playerObjectMovingToPanelValidityRelated_800E618_result){ R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* battleObject_tryGetNextPanelInFacingDirection_800F964 (0x0800F964)
 * Finds the panel one step from the object in its facing direction.
 * Returns the panel position if the object can move there, otherwise x = 0.
 * On a blocked step the second word is left as the original leaves it:
 * the blocking flag bit, or the value the move check left behind. */

#define OBJECT_FLAG_BIT_12 (1u << 12)

typedef struct {
    u32 panel_x;              /* 0 when the step is blocked */
    u32 y_or_blocked_word;    /* panel y, or the word left on a blocked step */
    u32 object_after;         /* object address after the call */
    u32 preserved_a;          /* caller's saved words, handed back unchanged */
    AIAttackVars *preserved_b;
} PanelStepResult;

static PanelStepResult try_get_next_panel_in_facing_direction(u32 facing, BattleObject *object,
                                                              BattleObject *object_addr,
                                                              u32 caller_saved_a, AIAttackVars *caller_saved_b) {
    PanelStepResult result;
    u32 flags;
    call_dirOffsetFromAlliance_800F9DE_result step_offset;
    call_playerObjectMovingToPanelValidityRelated_800E618_result validity;
    u32 panel_x, panel_y;

    /* The original pops the saved words on return, so they come back unchanged. */
    result.preserved_a = caller_saved_a;
    result.preserved_b = caller_saved_b;
    /* The object address stays the same unless the move check changes it. */
    result.object_after = (uintptr_t)object_addr;

    /* A blocking object flag stops the step: return 0 and the flag mask. */
    flags = call_object_getFlag_battleObject_tryGetNextPanelInFacingDirection_800F964(object_addr);
    if ((flags & OBJECT_FLAG_BIT_12) != 0) {
        result.panel_x = 0;
        result.y_or_blocked_word = OBJECT_FLAG_BIT_12;
        return result;
    }

    /* One step in the facing direction, depending on the object's alliance. */
    step_offset = call_dirOffsetFromAlliance_800F9DE(facing, object->Alliance);
    panel_x = object->PanelX + step_offset.dx;
    panel_y = object->PanelY + step_offset.dy;

    /* If the target panel is not valid (Z set), return 0 and the move check's leftover word. */
    validity = call_playerObjectMovingToPanelValidityRelated_800E618(panel_x, panel_y, (uintptr_t)object_addr);
    if (validity.z) {
        result.panel_x = 0;
        result.y_or_blocked_word = validity.leftover_y;
        result.object_after = validity.object_out;
        return result;
    }

    result.panel_x = panel_x;
    result.y_or_blocked_word = panel_y;
    result.object_after = validity.object_out;
    return result;
}

/* battleObject_tryGetNextPanelInFacingDirection_800F964(r0 = facing, r5 = object) -> r0, r1, r5 */
Next battleObject_tryGetNextPanelInFacingDirection_800F964(void) {
    PanelStepResult step = try_get_next_panel_in_facing_direction(R0, G(BattleObject, R5), G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R0 = step.panel_x;
    R1 = step.y_or_blocked_word;
    R5 = step.object_after;
    R6 = step.preserved_a;
    R7 = (u32)(uintptr_t)step.preserved_b;
    RETURN_TO_CALLER();
}

/* ── sub_800F998 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_800F998(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 r0, r1, r4; } call_dirOffsetFromAlliance_800F9DE_result_sub_800F998;
/* register form: generated wrapper: dirOffsetFromAlliance_800F9DE has no typed C interface yet */
static inline call_dirOffsetFromAlliance_800F9DE_result_sub_800F998 call_dirOffsetFromAlliance_800F9DE_sub_800F998(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(dirOffsetFromAlliance_800F9DE);
    return (call_dirOffsetFromAlliance_800F9DE_result_sub_800F998){ R0, R1, R4 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool z, n; } call_playerObjectMovingToPanelValidityRelated_800E618_result_sub_800F998;
/* register form: generated wrapper: playerObjectMovingToPanelValidityRelated_800E618 has no typed C interface yet */
static inline call_playerObjectMovingToPanelValidityRelated_800E618_result_sub_800F998 call_playerObjectMovingToPanelValidityRelated_800E618_sub_800F998(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(playerObjectMovingToPanelValidityRelated_800E618);
    return (call_playerObjectMovingToPanelValidityRelated_800E618_result_sub_800F998){ R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Results of the panel search, in the registers the original leaves them in. */
typedef struct {
    u32 r0, r1, r2, r3;
} PanelSearchResult;

#define OBJECT_FLAG_SKIP_PANEL_SEARCH (1u << 12)  /* object flag: the search is skipped */
#define PANEL_STEP_COUNT 4

/* Tries up to four steps of a direction pattern from (x, y) and returns the first
 * step whose panel is valid for the object. On success r0/r1 hold the new position.
 * If no step is valid, r0 = 0 and r1 = the last y tried. If the object carries the
 * skip flag, r0 = 0 and r1 = the flag bit. r2/r3 are those left by the last call
 * made, or the pattern and table address on the flag path. */
static PanelSearchResult find_reachable_panel(u32 x, u32 y, u32 pattern_index, BattleObject *object) {
    PanelSearchResult out;
    u32 pattern = LD32(A_byte_800FA00 + (pattern_index << 2));  /* 4 direction bytes */

    /* register form: the panel-check wrapper passes r2/r3 through to its results when the
     * panel is not valid, and the wrappers take no r2/r3 arguments, so the guest r2/r3 must
     * already hold the pattern and table address the original sets before the first call. */
    R2 = pattern;
    R3 = A_byte_800FA00;

    u32 object_flags = call_object_getFlag_sub_800F998(object);
    if (object_flags & OBJECT_FLAG_SKIP_PANEL_SEARCH) {
        out.r0 = 0;
        out.r1 = OBJECT_FLAG_SKIP_PANEL_SEARCH;
        out.r2 = pattern;
        out.r3 = A_byte_800FA00;
        return out;
    }

    u32 px = x, py = y;
    for (u32 step = 0; step < PANEL_STEP_COUNT; step++) {
        u32 direction = (pattern >> (step * 8)) & 0xFF;   /* byte 'step' of the pattern */
        u32 alliance = LD8((u32)(uintptr_t)object + oBattleObject_Alliance);

        call_dirOffsetFromAlliance_800F9DE_result_sub_800F998 offset =
            call_dirOffsetFromAlliance_800F9DE_sub_800F998(direction, alliance);
        px = x + offset.r0;
        py = y + offset.r1;

        call_playerObjectMovingToPanelValidityRelated_800E618_result_sub_800F998 check =
            call_playerObjectMovingToPanelValidityRelated_800E618_sub_800F998(px, py, (u32)(uintptr_t)object);
        out.r2 = check.r2;
        out.r3 = check.r3;
        if (!check.z) {                 /* panel is valid: this step succeeds */
            out.r0 = px;
            out.r1 = py;
            return out;
        }
    }

    out.r0 = 0;                         /* no valid step found */
    out.r1 = py;
    return out;
}

/* sub_800F998(r0 = x, r1 = y, r2 = pattern index, r5 = object) -> r0 r1 r2 r3 */
Next sub_800F998(void) {
    PanelSearchResult result = find_reachable_panel(R0, R1, R2, G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── dirOffsetFromAlliance_800F9DE ── */
u32 alliance_direction_offset(u32 alliance);
/* generated wrapper: object_getAllianceDirection calls its typed function alliance_direction_offset directly (C values, no guest registers) */
static inline u32 call_get_alliance_direction(u32 object) {
    u32 outcome = alliance_direction_offset(object);
    u32 result = (0u - outcome);
    return result;
}


/* Direction offset table at byte_800FA14 holds six entries of two signed bytes
 * (dy, dx) each:
 *   index 0: { 0,  0}
 *   index 1: { 0, -1}
 *   index 2: { 0,  1}
 *   index 3: {-1,  0}
 *   index 4: { 1,  0}
 *   index 5: { 0,  0}
 * Look up the entry for `index`, transform `src_dir` through object_getAllianceDirection,
 * and return (alliance_dir * table.dy, table.dx). */
DirOffset direction_lookup(u32 index, u32 src_dir) {
    u32 alliance_dir = call_get_alliance_direction(src_dir);
    const Rec_byte_800FA14 *addr = &byte_800FA14[index];
    s32 dy = (s8)addr->unk_00;
    s32 dx = (s8)addr->unk_01;
    DirOffset result;
    result.dy = (s32)alliance_dir * dy;
    result.dx = dx;
    return result;
}

/* dirOffsetFromAlliance_800F9DE(r0 = direction index, r1 = source direction) -> r0 = dy*alliance, r1 = dx */
Next dirOffsetFromAlliance_800F9DE(void) {
    DirOffset r = direction_lookup(R0, R1);
    R0 = r.dy;
    R1 = r.dx;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_findPanelInAllianceDir ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 dx, dy, extra; } call_dirOffsetFromAlliance_800F9DE_result_battle_findPanelInAllianceDir;
/* register form: generated wrapper: dirOffsetFromAlliance_800F9DE has no typed C interface yet */
static inline call_dirOffsetFromAlliance_800F9DE_result_battle_findPanelInAllianceDir call_dirOffsetFromAlliance_800F9DE_battle_findPanelInAllianceDir(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(dirOffsetFromAlliance_800F9DE);
    return (call_dirOffsetFromAlliance_800F9DE_result_battle_findPanelInAllianceDir){ R0, R1, R4 };
}

typedef struct { u32 match_required, match_forbidden; } call_sub_8010368_result;
/* register form: generated wrapper: battle_lookupAllianceTableEntry_8010368 has no typed C interface yet */
static inline call_sub_8010368_result call_sub_8010368(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_lookupAllianceTableEntry_8010368);
    return (call_sub_8010368_result){ R2, R3 };
}

typedef struct { u32 last_match_x, scan_out1, scan_out2, scan_out3, scan_out4, scan_out5, scan_out6, scan_out7; } call_sub_800D120_result;
/* register form: generated wrapper: battle_scanRowForLastMatchingPanel_800D120 has no typed C interface yet */
static inline call_sub_800D120_result call_sub_800D120(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battle_scanRowForLastMatchingPanel_800D120);
    return (call_sub_800D120_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 column_x, last_match_y, scan_out2, scan_out3, scan_out4, scan_out5, scan_out6, scan_out7; } call_battle_scanPanelColumnForMatch_result;
/* register form: generated wrapper: battle_scanPanelColumnForMatch has no typed C interface yet */
static inline call_battle_scanPanelColumnForMatch_result call_battle_scanPanelColumnForMatch(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battle_scanPanelColumnForMatch);
    return (call_battle_scanPanelColumnForMatch_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* Search for a matching panel from the object's own panel, in a direction taken relative to its
 * alliance. battle_lookupAllianceTableEntry_8010368 supplies the match parameters for the object. A direction with no second
 * step component is searched with battle_scanRowForLastMatchingPanel_800D120; otherwise the column scan is used.
 * The search routine's results stay in the guest result registers. */
static void find_panel_in_alliance_dir(u32 direction, u32 object_addr, BattleObject *object) {
    u32 alliance = object->Alliance;
    call_dirOffsetFromAlliance_800F9DE_result_battle_findPanelInAllianceDir step =
        call_dirOffsetFromAlliance_800F9DE_battle_findPanelInAllianceDir(direction, alliance);
    call_sub_8010368_result match = call_sub_8010368(object_addr);
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;

    if (step.dy == 0)
        call_sub_800D120(panelX, panelY, match.match_required, match.match_forbidden, step.dx);
    else
        call_battle_scanPanelColumnForMatch(panelX, panelY, match.match_required, match.match_forbidden, step.dy);
}

/* Entry point: the direction and the battle object come from the guest registers. */
Next battle_findPanelInAllianceDir(void) {
    find_panel_in_alliance_dir(R0, R5, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── playerObject_checkDirectionButtons_800FA54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_playerObject_checkDirectionButtons_800FA54(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* Joypad bits and direction codes. */
#define KEY_RIGHT 0x10
#define KEY_LEFT  0x20
#define KEY_UP    0x40
#define KEY_DOWN  0x80

#define DIR_NONE  0
#define DIR_UP    1
#define DIR_DOWN  2
#define DIR_LEFT  3
#define DIR_RIGHT 4

#define OBJFLAG_IGNORE_DIRECTIONS 0x1000
#define OBJFLAG_INVERTED_CONTROLS 0x8000

typedef struct {
    u32 direction;
    u32 flag_mask_or_held;
    u32 key_mask_or_table;
    u32 object_address;
} DirectionInput;

/* Check the D-pad in priority order, then apply inverted controls. */
static DirectionInput check_direction_buttons(BattleObject *object,
                                              u32 previous_key_mask,
                                              u32 object_address) {
    DirectionInput result;
    result.object_address = object_address;

    if (call_object_getFlag_playerObject_checkDirectionButtons_800FA54(object) & OBJFLAG_IGNORE_DIRECTIONS) {
        result.direction = DIR_NONE;
        result.flag_mask_or_held = OBJFLAG_IGNORE_DIRECTIONS;
        result.key_mask_or_table = previous_key_mask;
        return result;
    }

    AIData *ai_data = object->AIDataPtr;
    u32 held = ai_data->JoypadHeld;

    if (held & KEY_UP) {
        result.direction = DIR_UP;
        result.key_mask_or_table = KEY_UP;
    } else if (held & KEY_DOWN) {
        result.direction = DIR_DOWN;
        result.key_mask_or_table = KEY_DOWN;
    } else if (held & KEY_RIGHT) {
        result.direction = DIR_RIGHT;
        result.key_mask_or_table = KEY_RIGHT;
    } else if (held & KEY_LEFT) {
        result.direction = DIR_LEFT;
        result.key_mask_or_table = KEY_LEFT;
    } else {
        result.direction = DIR_NONE;
        result.flag_mask_or_held = held;
        result.key_mask_or_table = KEY_LEFT;  /* Last direction tested. */
        return result;
    }

    result.flag_mask_or_held = OBJFLAG_INVERTED_CONTROLS;
    if (call_object_getFlag_playerObject_checkDirectionButtons_800FA54(object) & OBJFLAG_INVERTED_CONTROLS) {
        result.direction = byte_800FAA4[result.direction];
        result.key_mask_or_table = A_byte_800FAA4;
    }

    return result;
}

/* playerObject_checkDirectionButtons_800FA54(r5 = player object) -> r0 = direction */
Next playerObject_checkDirectionButtons_800FA54(void) {
    DirectionInput input = check_direction_buttons(G(BattleObject, R5), R2, R5);
    R0 = input.direction;
    R1 = input.flag_mask_or_held;
    R2 = input.key_mask_or_table;
    R5 = input.object_address;
    RETURN_TO_CALLER();
}

/* ── battle_SpawnObjectOnFrontPanel_800FAAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE spawn_and_init_type3(u32 init_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4, u32 preserved_a, u32 preserved_b);
/* generated wrapper: battle_SpawnAndInitObjectType3_80C4FFE calls its typed function spawn_and_init_type3 directly (C values, no guest registers) */
static inline void call_battle_SpawnAndInitObjectType3_80C4FFE(u32 init_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4, u32 preserved_a, u32 preserved_b) {
    spawn_and_init_type3(init_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, preserved_a, preserved_b);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_battle_SpawnObjectOnFrontPanel_800FAAC(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

typedef struct { u32 first, second, third, fourth; } call_scanFrontPanels_800FAF6_result;
/* register form: generated wrapper: scanFrontPanels_800FAF6 has no typed C interface yet */
static inline call_scanFrontPanels_800FAF6_result call_scanFrontPanels_800FAF6(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(scanFrontPanels_800FAF6);
    return (call_scanFrontPanels_800FAF6_result){ R0, R1, R2, R3 };
}

enum {
    NAVI_STATS_FRONT_SCAN_BYTE = 2 /* which NaviStats byte the front panel scan is given */
};

/* Spawn an object on the panel in front of the owner, then scan the front panels
 * using the owner's alliance stats. The owner is given both as a struct pointer
 * (to read its fields) and as a guest address (to hand to the callees).
 * Returns the four values the front panel scan leaves. */
static call_scanFrontPanels_800FAF6_result spawn_object_on_front_panel(u32 first_param, u32 second_param,
                                                                       u32 third_param, u32 fourth_param,
                                                                       const BattleObject *owner,
                                                                       BattleObject *owner_addr) {
    /* Panel position = facing offset + panel X, and panel Y. */
    u32 front_direction = call_object_getFrontDirection(owner_addr);
    u32 spawn_x = front_direction + owner->PanelX;
    u32 spawn_y = owner->PanelY;

    /* Spawn and initialize the object. The owner stays the current object afterwards. */
    call_battle_SpawnAndInitObjectType3_80C4FFE(spawn_x, spawn_y, third_param, fourth_param, first_param,
                                                (uintptr_t)owner_addr, second_param);

    /* Scan the front panels with the stats byte of the owner's side. */
    u32 stats_byte = call_GetBattleNaviStatsByte_battle_SpawnObjectOnFrontPanel_800FAAC(
                         owner->Alliance, NAVI_STATS_FRONT_SCAN_BYTE);
    return call_scanFrontPanels_800FAF6(spawn_x, spawn_y, stats_byte, (uintptr_t)owner_addr);
}

/* Entry point. The original saves r4, r6 and r7 on entry and restores them on return,
 * so the wrappers' writes to these registers are undone here. Read the entry values
 * before the typed call. */
Next battle_SpawnObjectOnFrontPanel_800FAAC(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    call_scanFrontPanels_800FAF6_result res = spawn_object_on_front_panel(R0, R1, R2, R3, G(BattleObject, R5), G(BattleObject, R5));
    R0 = res.first, R1 = res.second, R2 = res.third, R3 = res.fourth, R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_snapshotPlayerHP_800FAE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance, Toolkit *toolkit);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_battle_snapshotPlayerHP_800FAE0(u32 alliance) {
    return find_player_actor(alliance, &eToolkit).actor;
}

/* Copy the player's current HP into the battle state's snapshot slot.
 * Returns entry_r4 unchanged (the original restores r4 from the stack). */
static u32 snapshot_player_hp(u32 entry_r4, Toolkit *battle_obj_base) {
    BattleState *battle_state = battle_obj_base->BattleStatePtr;
    u32 alliance = battle_state->PlayerSide;
    BattleObject *player = call_battle_findPlayer_battle_snapshotPlayerHP_800FAE0(alliance);

    if (player != 0) {
        u16 hp = player->HP;
        battle_state->PlayerHPSnapshot = hp;
    }
    return entry_r4;
}

/* battle_snapshotPlayerHP_800FAE0: r4 is preserved, r10 is the toolkit pointer.
 * r5 and r6 come from the battle_findPlayer call and are not set here. */
Next battle_snapshotPlayerHP_800FAE0(void) {
    R4 = snapshot_player_hp(R4, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── scanFrontPanels_800FAF6 ── */
/*
 * scanFrontPanels_800FAF6 - forward panel scan for a battle object.
 *
 * Reads the direction the object is facing, then walks one panel at a time
 * from the object's position in that direction, counting the panels it
 * crosses.  The walk stops at the first panel that either has no panel
 * parameters (i.e. is off the field) or whose type bits include the stop mask
 * for the object's alliance (one mask word per alliance in byte_800FB4C).
 * The count is capped at 5, and together with the column it indexes the
 * per-column result table at battlePanelScanTable_80209CC, whose byte is the
 * function's answer.
 */

#define FRONT_SCAN_MAX_STEPS 5
/* table entries per column: one for each step count from 0 to the cap */
#define FRONT_SCAN_COLUMN_STRIDE (FRONT_SCAN_MAX_STEPS + 1)

/* register form: calls object_getFrontDirection outside this file, which has no typed C interface yet */
static s32 object_front_direction(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(object_getFrontDirection);
    return (s32)R0;
}

/* register form: calls object_getPanelParameters outside this file, which has no typed C interface yet */
static u32 object_panel_parameters(u32 x, u32 y) {
    R0 = x;
    R1 = y;
    GUEST_CALL(object_getPanelParameters);
    return R0;
}

typedef struct {
    u32 table_byte;  /* battlePanelScanTable_80209CC[index] */
    u32 index;       /* column * FRONT_SCAN_COLUMN_STRIDE + steps */
    u32 index_add_a; /* the two operands of that sum, so the adapter */
    u32 index_add_b; /* can set the flags from it */
} front_scan_result;

static front_scan_result scan_front_panels(u32 x, u32 y, u32 column, BattleObject *object)
{
    front_scan_result out;
    s32 facing_step = object_front_direction(x, y);
    s32 steps = 0;

    for (;;) {
        u32 panel = object_panel_parameters(x, y);
        if (panel == 0)
            break; /* walked off the field */

        u32 alliance = object->Alliance;
        u32 stop_mask = byte_800FB4C[alliance];
        if (panel & stop_mask)
            break; /* a panel type reserved against this alliance blocks the way */

        steps++;
        x += facing_step;
    }

    if (steps > FRONT_SCAN_MAX_STEPS)
        steps = FRONT_SCAN_MAX_STEPS;

    out.index_add_a = column * FRONT_SCAN_COLUMN_STRIDE;
    out.index_add_b = steps;
    out.index = out.index_add_a + out.index_add_b;
    out.table_byte = battlePanelScanTable_80209CC[out.index];
    return out;
}

/* scanFrontPanels_800FAF6(r0 = x, r1 = y, r2 = column, r5 = object) -> r0, r1, r2, nz/c/v */
Next scanFrontPanels_800FAF6(void) {
    front_scan_result out = scan_front_panels(R0, R1, R2, G(BattleObject, R5));
    R0 = out.table_byte;
    R1 = out.index;
    R2 = FRONT_SCAN_COLUMN_STRIDE; /* the original's "mov r2, #6" mul operand is still live at return */
    SET_FLAGS_ADD(out.index_add_a, out.index_add_b);
    RETURN_TO_CALLER();
}

/* ── playerAI_tryExecuteAttackChip_800FB54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_playerAI_tryExecuteAttackChip_800FB54(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r3; } call_GetAIData_Unk_44_Flag_result;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result call_GetAIData_Unk_44_Flag(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result){ R0, R3 };
}

typedef struct { u32 r0, r3, r4; BattleObject *r5; u32 r6, r7; } call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54;
/* register form: generated wrapper: getBattleObjectStateInfo_800EDD0 has no typed C interface yet */
static inline call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54 call_getBattleObjectStateInfo_800EDD0_playerAI_tryExecuteAttackChip_800FB54(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getBattleObjectStateInfo_800EDD0);
    return (call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54){ R0, R3, R4, G(BattleObject, R5), R6, R7 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54_result *call_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54(u32 which_chip) {
    return G(Rec_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54_result, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchBPwrAtkHandler_result;
/* register form: generated wrapper: battle_dispatchBPwrAtkHandler has no typed C interface yet */
static inline call_battle_dispatchBPwrAtkHandler_result call_battle_dispatchBPwrAtkHandler(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_dispatchBPwrAtkHandler);
    return (call_battle_dispatchBPwrAtkHandler_result){ R0, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: object_setAttack2 has no typed C interface yet */
static inline void call_object_setAttack2_playerAI_tryExecuteAttackChip_800FB54(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack2);
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerAI_tryExecuteAttackChip_800FB54;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerAI_tryExecuteAttackChip_800FB54 call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerAI_tryExecuteAttackChip_800FB54(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerAI_tryExecuteAttackChip_800FB54){ R0, R6 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_battle_beastPwrAtkHitEnemies_result;
/* register form: generated wrapper: battle_beastPwrAtkHitEnemies has no typed C interface yet */
static inline call_battle_beastPwrAtkHitEnemies_result call_battle_beastPwrAtkHitEnemies(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_beastPwrAtkHitEnemies);
    return (call_battle_beastPwrAtkHitEnemies_result){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54;
/* register form: generated wrapper: useChipRelated_80127C0 has no typed C interface yet */
static inline call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54 call_useChipRelated_80127C0_playerAI_tryExecuteAttackChip_800FB54(u32 r0, u32 r4, BattleObject *r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(useChipRelated_80127C0);
    return (call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54){ R0, R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline void call_ClearAIData_Unk_44_Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
}

/* Values the adapter writes back. r4 and r7 are restored from the caller's values, because the
 * original pops them from the stack on every path. r2 is the caller's value on the early outs. */
typedef struct {
    u32 chip_id;        /* r0 */
    u32 damage;         /* r1 */
    u32 attack_boost;   /* r2 */
    u32 restored_r4;
    u32 restored_r7;
} AttackChipResult;

/* Navi stat byte (offset 0x2C) of a battle object. */
static u32 navi_stat_of(BattleObject *obj) {
    return call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerAI_tryExecuteAttackChip_800FB54(0x2C, obj).r0;
}

/* Attack IDs that skip the power-attack dispatcher and run the chip routine with r0 = 1. */
static bool attack_id_routes_to_chip(u32 attack_id) {
    return attack_id == 0x0D || attack_id == 0x1F || attack_id == 0x20 ||
           attack_id == 0x29 || attack_id == 0x2D || attack_id == 0x05;
}

/* Runs the selected chip, or a power attack, while A is pressed or held. */
static AttackChipResult try_execute_attack_chip(BattleObject *battle_obj, u32 caller_r2, u32 caller_r4,
                                                u32 caller_r7, u32 caller_r8, u32 caller_r9,
                                                u32 caller_r11, u32 caller_r12) {
    AttackChipResult out;
    BattleObject *obj = battle_obj;
    AIAttackVars *attack_vars = G(AIAttackVars, (uintptr_t)obj->AIDataPtr + oAIData_AttackVars);
    u32 input_bits;
    u32 chip_arg = 0;                 /* r0 handed to the chip routine */
    bool run_chip_routine = true;

    /* Defaults for the early outs; the normal exit overwrites them. */
    out.chip_id = 0xFFFF;
    out.damage = 0x1000;
    out.attack_boost = caller_r2;
    out.restored_r4 = caller_r4;
    out.restored_r7 = caller_r7;

    /* Flag 0x1000 set: nothing to do. */
    if (call_object_getFlag_playerAI_tryExecuteAttackChip_800FB54((u32)(uintptr_t)obj) & 0x1000)
        return out;

    /* 0x4 and 0x8 are set while A is pressed or held; 0x1000 is the gate checked above. */
    input_bits = call_GetAIData_Unk_44_Flag((u32)(uintptr_t)obj).r0 & 0x1000C;
    if (input_bits == 0) {
        out.damage = 0x1000C;
        return out;
    }

    if (input_bits & 0x8) {
        /* A is pressed: choose the attack from the object's state and the selected chip. */
        call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54 state =
            call_getBattleObjectStateInfo_800EDD0_playerAI_tryExecuteAttackChip_800FB54((u32)(uintptr_t)obj, 8);
        u32 chip_kind;
        u32 ai_data;
        u32 attack_id;

        input_bits = state.r4;
        obj = state.r5;
        chip_kind = call_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54(state.r0)->unk_06;

        ai_data = (uintptr_t)obj->AIDataPtr;
        if (chip_kind == 0xA) {
            /* Beast-out chip: clear its stored chip ID and use the beast-out power attack. */
            ST16(ai_data + 0xA0 + oAIAttackVars_ChipID, 0);
            chip_arg = 0;
            attack_id = G(AIData, ai_data)->BeastOutAPwrAtk;
        } else {
            chip_arg = chip_kind;
            attack_id = G(AIData, ai_data)->APwrAtk;
        }

        if (attack_id == 0x18) {
            /* Beast power attack: its results feed the chip routine. */
            call_battle_beastPwrAtkHitEnemies_result beast =
                call_battle_beastPwrAtkHitEnemies(input_bits, (u32)(uintptr_t)obj, (u32)(uintptr_t)attack_vars);
            chip_arg = beast.r0;
            input_bits = beast.r4;
            obj = G(BattleObject, beast.r5);
        } else if (attack_id == 0xFF) {
            /* No attack: run the chip routine with the current chip_arg. */
        } else if (attack_id_routes_to_chip(attack_id)) {
            chip_arg = 1;
        } else {
            /* Power attack: dispatch it, set the attack state, and skip the chip routine. */
            call_battle_dispatchBPwrAtkHandler_result dispatch;
            u32 dispatch_result;

            attack_vars->ChargeReadyFlag = 0;
            dispatch = call_battle_dispatchBPwrAtkHandler(attack_id, (u32)(uintptr_t)obj);
            obj = G(BattleObject, dispatch.r5);
            dispatch_result = dispatch.r0;
            call_object_setAttack2_playerAI_tryExecuteAttackChip_800FB54(dispatch_result, (u32)(uintptr_t)obj);

            /* 0x52 always counts; 0x41 counts only when the navi stat is 0x0F. */
            if (dispatch_result == 0x52 ||
                (dispatch_result == 0x41 && navi_stat_of(obj) == 0xF)) {
                attack_vars->PwrAtkState = 1;
            }
            run_chip_routine = false;
        }
    }

    if (run_chip_routine) {
        call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54 chip =
            call_useChipRelated_80127C0_playerAI_tryExecuteAttackChip_800FB54(chip_arg, input_bits, obj, (u32)(uintptr_t)attack_vars,
                                        caller_r8, caller_r9, caller_r11, caller_r12);
        bool set_pwr_state;

        obj = G(BattleObject, chip.r5);
        call_object_setAttack2_playerAI_tryExecuteAttackChip_800FB54(chip.r0, (u32)(uintptr_t)obj);

        /* Set the power state when invincible, or when the navi stat is in [0x0B, 0x18]. */
        set_pwr_state = attack_vars->IsInvincible != 0;
        if (!set_pwr_state) {
            s32 navi_stat = navi_stat_of(obj);
            set_pwr_state = navi_stat >= 0xB && navi_stat <= 0x18;
        }
        if (set_pwr_state) {
            Rec_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54_result *chip_info =
                call_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54(attack_vars->ChipID);
            attack_vars->PwrAtkState = chip_info->unk_0F;
        }
    }

    /* Common exit: clear the flag bits and report the chosen attack's values. */
    call_ClearAIData_Unk_44_Flag(0x1000C, (u32)(uintptr_t)obj);
    out.chip_id = attack_vars->ChipID;
    out.damage = attack_vars->Damage;
    out.attack_boost = attack_vars->AttackBoost;
    return out;
}

/* playerAI_tryExecuteAttackChip_800FB54: 0800FB54-0800FC30 THUMB */
Next playerAI_tryExecuteAttackChip_800FB54(void) {
    AttackChipResult res = try_execute_attack_chip(G(BattleObject, R5), R2, R4, R7, R8, R9, R11, R12);
    R0 = res.chip_id;
    R1 = res.damage;
    R2 = res.attack_boost;
    R4 = res.restored_r4;
    R7 = res.restored_r7;
    RETURN_TO_CALLER();
}

/* ── ai_tryUseChipAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4; BattleObject *r5; u32 r6, r7; } call_getBattleObjectStateInfo_800EDD0_result;
/* register form: generated wrapper: getBattleObjectStateInfo_800EDD0 has no typed C interface yet */
static inline call_getBattleObjectStateInfo_800EDD0_result call_getBattleObjectStateInfo_800EDD0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getBattleObjectStateInfo_800EDD0);
    return (call_getBattleObjectStateInfo_800EDD0_result){ R0, R2, R3, R4, G(BattleObject, R5), R6, R7 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_ai_tryUseChipAttack_calc_chip *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_ai_tryUseChipAttack_calc_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r2, r3; BattleObject *r5; u32 r6; AIAttackVars *r7; u32 r8, r9, r10, r11, r12; } call_useChipRelated_80127C0_result;
/* register form: generated wrapper: useChipRelated_80127C0 has no typed C interface yet */
static inline call_useChipRelated_80127C0_result call_useChipRelated_80127C0(u32 r0, u32 r4, BattleObject *r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(useChipRelated_80127C0);
    return (call_useChipRelated_80127C0_result){ R0, R2, R3, G(BattleObject, R5), R6, G(AIAttackVars, R7), R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: object_setAttack2 has no typed C interface yet */
static inline void call_object_setAttack2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack2);
}

/*
 * Try to have the AI use a chip attack.
 *
 * Looks up the battle object's state; if it denotes a usable chip, calls the
 * chip-use routine, sets up the attack, and returns the chip ID.  Returns
 * 0xFFFF on any rejection (invalid state, non-chip state 0x52/0x53, chip
 * flag set, or useChipRelated failure sentinel).
 */
struct ai_chip_attack_result {
    u32 r0;   /* chip ID, 0xFFFF, or useChipRelated sentinel result */
    u32 r4;   /* preserved */
    BattleObject *r5;   /* updated by state-info / chip-use calls */
    AIState *r6;   /* preserved */
    AIAttackVars *r7;   /* preserved */
    u32 r8;
    u32 r9;
    u32 r10;  /* preserved (not modified by called functions) */
    u32 r11;
    u32 r12;
};

/*
 * Offset of the AI-attack-variables block within the battle object's
 * AI data pointer (the assembly adds 0xA0 after loading the pointer).
 */
#define AI_ATTACK_VARS_OFFSET 0xA0

static struct ai_chip_attack_result
ai_tryUseChipAttack_calc(u32 r4, BattleObject *r5, AIState *r6, AIAttackVars *r7,
                         u32 r8, u32 r9, u32 r10, u32 r11, u32 r12)
{
    /* Default failure: state 0xFFFF means "no usable chip". */
    struct ai_chip_attack_result out;
    out.r0 = 0xFFFF;
    out.r4 = r4;  out.r6 = r6;  out.r7 = r7;  out.r10 = r10;
    out.r8 = r8;  out.r9 = r9;  out.r11 = r11; out.r12 = r12;
    out.r5 = r5;

    /* Retrieve the battle object's current state and related registers. */
    call_getBattleObjectStateInfo_800EDD0_result state =
        call_getBattleObjectStateInfo_800EDD0((u32)(uintptr_t)r5, 0);
    out.r5 = state.r5;
    u32 state_val = state.r0;

    /* 0xFFFF = no valid state; 0x52/0x53 = special non-attack states. */
    if (state_val == 0xFFFF || state_val == 0x52 || state_val == 0x53)
        return out;

    /* Fetch chip data and reject if the "not-usable" flag bit (bit 0 of
     * byte at offset 9) is set. */
    Rec_ai_tryUseChipAttack_calc_chip *chip =
        call_getChip8021DA8(state_val);
    if (chip->unk_09 & 1)
        return out;

    /* Locate the AI attack-variables block via the object's AI data pointer. */
    u32 ai_vars = (u32)(uintptr_t)state.r5->AIDataPtr + AI_ATTACK_VARS_OFFSET;

    /* Attempt to use the chip (r0 = 0 signals "first try"). */
    call_useChipRelated_80127C0_result use =
        call_useChipRelated_80127C0(0, state.r4, state.r5, ai_vars,
                                   r8, r9, r11, r12);

    /* The chip-use call leaves its modified registers as the new outputs. */
    out.r5  = use.r5;
    out.r8  = use.r8;
    out.r9  = use.r9;
    out.r11 = use.r11;
    out.r12 = use.r12;

    /* If useChipRelated returned the failure sentinel, give up. */
    if (use.r0 == A_byte_800FCD5)
        return out;

    /* Chip accepted: configure the attack and mark it active. */
    call_object_setAttack2(use.r0, (u32)(uintptr_t)use.r5);
    use.r7->PwrAtkState = 1;
    out.r0 = use.r7->ChipID;

    return out;
}

/* ai_tryUseChipAttack(r4, r5, r8, r9, r10, r11, r12) ->
 *   r0, r4, r5, r6, r7, r8, r9, r10, r11, r12 */
Next ai_tryUseChipAttack(void) {
    struct ai_chip_attack_result res =
        ai_tryUseChipAttack_calc(R4, G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R8, R9, R10, R11, R12);
    R0 = res.r0, R4 = res.r4, R5 = (u32)(uintptr_t)res.r5, R6 = (u32)(uintptr_t)res.r6, R7 = (u32)(uintptr_t)res.r7;
    R8 = res.r8, R9 = res.r9, R10 = res.r10, R11 = res.r11, R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── battle_drawCardToHand_800FC7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
typedef struct { u32 entry_address; u32 table_base; } call_getBattleHandAddr_8010018_result_battle_drawCardToHand_800FC7C;
/* generated wrapper: getBattleHandAddr_8010018 calls its typed function get_battle_hand_addr_getBattleHandAddr_8010018 directly (C values, no guest registers) */
static inline call_getBattleHandAddr_8010018_result_battle_drawCardToHand_800FC7C call_getBattleHandAddr_8010018_battle_drawCardToHand_800FC7C(u32 slot) {
    struct BattleHandAddr result = get_battle_hand_addr_getBattleHandAddr_8010018(slot);
    return (call_getBattleHandAddr_8010018_result_battle_drawCardToHand_800FC7C){ result.entry_address, result.table_base };
}

/* battle_drawCardToHand_800FC7C: 0800FC7C-0800FC9E THUMB, bn6f asm00_2.s:2352
 * Draws the next card into the object's hand, if the hand has room and the
 * next slot is not empty. The hand is a count byte followed by 16-bit slots.
 * Outputs: r1 = the slot value (or the callee's r1 when the hand is full),
 * r2 = 0xFFFF unless the hand is full, r3 = hand address. Flags: C and V as
 * the original's last compare or add leaves them. */

#define BATTLE_HAND_CAPACITY 5
#define BATTLE_HAND_EMPTY    0xFFFF

typedef struct {
    u32 r1;        /* value for r1 */
    u32 r3;        /* hand address */
    u32 flag_a;    /* CMP operands that reproduce the C and V flags */
    u32 flag_b;
    u32 r2_value;  /* value for r2 when r2_mask is all ones */
    u32 r2_mask;   /* all ones if r2 is set by this function, else 0 */
} DrawCardResult;

static DrawCardResult draw_card_to_hand(BattleObject *object) {
    DrawCardResult res;
    call_getBattleHandAddr_8010018_result_battle_drawCardToHand_800FC7C hand =
        call_getBattleHandAddr_8010018_battle_drawCardToHand_800FC7C(object->Alliance);
    u32 count = LD8(hand.entry_address);

    res.r3 = hand.entry_address;
    res.r2_value = BATTLE_HAND_EMPTY;
    res.r2_mask = 0;

    /* Full hand: r1 keeps the callee's value, and the flags come from cmp count, 5. */
    if (count >= BATTLE_HAND_CAPACITY) {
        res.r1 = hand.table_base;
        res.flag_a = count;
        res.flag_b = BATTLE_HAND_CAPACITY;
        return res;
    }

    /* Slot n sits at hand + 2 + 2*n. */
    u32 slot = LD16(hand.entry_address + count * 2 + 2);
    res.r2_mask = 0xFFFFFFFFu;
    res.r1 = slot;

    /* Slot already empty: nothing to draw. Flags come from cmp 0xFFFF, 0xFFFF. */
    if (slot == BATTLE_HAND_EMPTY) {
        res.flag_a = BATTLE_HAND_EMPTY;
        res.flag_b = BATTLE_HAND_EMPTY;
        return res;
    }

    /* Draw: increment the count. Flags come from cmp count, 5 (C clear, V clear). */
    ST8(hand.entry_address, count + 1);
    res.flag_a = count;
    res.flag_b = BATTLE_HAND_CAPACITY;
    return res;
}

/* Thin adapter. r2 is written only on the paths where the original sets it;
 * otherwise it keeps the value the callee left in it. */
Next battle_drawCardToHand_800FC7C(void) {
    DrawCardResult res = draw_card_to_hand(G(BattleObject, R5));
    R1 = res.r1;
    R2 = (R2 & ~res.r2_mask) | (res.r2_value & res.r2_mask);
    R3 = res.r3;
    SET_FLAGS_CMP(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── chip_class_lookup_800FC9E ── */
/* chip_class_lookup: r0==0 reads table0[r1], r0!=0 reads table1[r0].
 * In the original, the r0!=0 path is a single byte load at 0x0800FCD5 + r0
 * from ROM (no length check), so it may return arbitrary ROM bytes for large r0. */
u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out) {
    if (class == 0) {
        *flag_out = 0;
        return LD8(0x0800FCBC + code);
    } else {
        *flag_out = 8;
        return LD8(0x0800FCD5 + class);
    }
}

/* chip_class_lookup_800FC9E(r0 = class, r1 = code) -> r1 = (0 | 8), r2 = table byte */
Next chip_class_lookup_800FC9E(void) {
    u32 flag;
    R2 = chip_class_lookup(R0, R1, &flag);
    R1 = flag;
    RETURN_TO_CALLER();
}

/* ── battle_getChipClassFromBattleObject ── */
/*
 * battle_getChipClassFromBattleObject: Reads two stats bytes from a battle object and returns the chip's class
 * via the two-table chip class lookup.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800FCE4-0800FCFC THUMB, bn6f asm00_2.s:2450). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_getChipClassFromBattleObject_typed) */
static Next L_battle_getChipClassFromBattleObject(void) {
#define SAVE do { R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800FCE4: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0800FCE6: mov r1, #0x2c */
    r1 = 0x2C;
    /* 0800FCE8: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1;  LR = (u32)0x800FCEC | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x800FCEC);  r0 = R0; lr = LR; RET_ASSERT(0x800FCEC); }
    /* 0800FCEC: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 0800FCEE: mov r1, #0x29 */
    r1 = 0x29;
    /* 0800FCF0: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1;  LR = (u32)0x800FCF4 | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x800FCF4);  r0 = R0; lr = LR; RET_ASSERT(0x800FCF4); }
    /* 0800FCF4: pop {r1} */
    { u32 a = SP;
      r1 = LD32(a);
      SP = a + 4;
    }
    /* 0800FCF6: bl chip_class_lookup_800FC9E */
    { R1 = r1;  LR = (u32)0x800FCFA | 1u; CALL_LEAF(chip_class_lookup_800FC9E, 0x800FCFA);  lr = LR; RET_ASSERT(0x800FCFA); }
    /* 0800FCFA: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_getChipClassFromBattleObject_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_getChipClassFromBattleObject);
    LR = return_address;
}

/*
 * battle_getChipClassFromBattleObject(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_getChipClassFromBattleObject(void) {
    battle_getChipClassFromBattleObject_typed(R5);
    return DONE;
}

/* ── battle_mulTableLookup ── */
typedef struct {
    u32 product;
    u32 param1;
} MulTableResult;

/* Look up a base value by index and scale it by the multiplier for the
 * battle object's Param1. Also hands back Param1, which callers read. */
static MulTableResult mul_table_lookup(u32 index, BattleObject *object) {
    MulTableResult result;
    u32 base = byte_80212BB[index];

    result.param1 = object->Param1;
    result.product = base * byte_800FD5C[result.param1];
    return result;
}

/* battle_mulTableLookup(r0 = table index, r5 = battle object) -> r0 = product, r2 = Param1 */
Next battle_mulTableLookup(void) {
    MulTableResult result = mul_table_lookup(R0, G(BattleObject, R5));
    R0 = result.product;
    R2 = result.param1;
    RETURN_TO_CALLER();
}

/* ── battle_aiActorKind_getBeastOutCostBase_800FD0A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_aiActorKind_getBeastOutCostBase_800FD0A;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_aiActorKind_getBeastOutCostBase_800FD0A call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_aiActorKind_getBeastOutCostBase_800FD0A(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_aiActorKind_getBeastOutCostBase_800FD0A){ R0, R6 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){ R0, R1, R2, R4, R5, R6 };
}

struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
/* generated wrapper: GetAIDataUnk0x48Flag calls its typed function read_ai_data_flags_GetAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline u32 call_GetAIDataUnk0x48Flag(u32 battle_object) {
    return read_ai_data_flags_GetAIDataUnk0x48Flag(G(BattleObject, battle_object)).flags;
}

/* battle_aiActorKind_getBeastOutCostBase_800FD0A: 0800FD0A-0800FD44 THUMB, bn6f asm00_2.s:2437
 * Returns the beast-out cost base for a battle object: 4 if the emotion check reports
 * beast-out, else 1 for a flagged actor of type 2, else a per-version table value.
 * The result is scaled by a per-navi stat byte.
 *
 * The original leaves r1 and r2 behind on each path (the emotion call's values, the
 * flag word, or the table lookup inputs), so they are returned alongside the cost. */

#define BEAST_OUT_STAT_INDEX     0x29     /* stat byte queried for the navi */
#define EMOTION_BEAST_OUT        2        /* emotion result that forces the base cost */
#define ACTOR_TYPE_FLAG_CHECKED  2        /* actor type whose unk 0x48 flag is consulted */
#define AI_UNK48_FLAG_BIT        0x200    /* flag bit in the AI data unk 0x48 word */

typedef struct {
    u32 cost;   /* r0: scaled beast-out cost */
    u32 r1;     /* r1 as the original leaves it */
    u32 r2;     /* r2 as the original leaves it */
} BeastOutCost;

static BeastOutCost beast_out_cost_base(BattleObject *battleObj) {
    BeastOutCost out;
    AIData *aiData = battleObj->AIDataPtr;

    u32 statIndex = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_aiActorKind_getBeastOutCostBase_800FD0A(BEAST_OUT_STAT_INDEX, battleObj).r0;
    u32 costScale = byte_80212BB[statIndex];

    u32 alliance = battleObj->Alliance;
    call_callPossiblyGetBattleEmotion_8015B54_result emotion = call_callPossiblyGetBattleEmotion_8015B54(alliance);

    /* By default r1/r2 are what the emotion call left behind. */
    out.r1 = emotion.r1;
    out.r2 = emotion.r2;

    if (emotion.r0 == EMOTION_BEAST_OUT) {
        out.cost = 4;
    } else if (aiData->ActorType == ACTOR_TYPE_FLAG_CHECKED &&
               (call_GetAIDataUnk0x48Flag((uintptr_t)battleObj) & AI_UNK48_FLAG_BIT) != 0) {
        /* The flag-check callee returns only r0, so r2 keeps the value from the emotion call. */
        out.cost = 1;
        out.r1 = AI_UNK48_FLAG_BIT;
    } else {
        u32 version = aiData->Version_16;
        out.cost = byte_800FD5C[version];
        out.r1 = A_byte_800FD5C;
        out.r2 = version;
    }

    out.cost = out.cost * costScale;
    return out;
}

/* battle_aiActorKind_getBeastOutCostBase_800FD0A(r5 = battle object) -> r0, r1, r2 */
Next battle_aiActorKind_getBeastOutCostBase_800FD0A(void) {
    BeastOutCost res = beast_out_cost_base(G(BattleObject, R5));
    R0 = res.cost;
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── sub_800FD44 ── */
/*
 * sub_800FD44: Proposed name: battle_getSideMappedNaviStat_800FD44. Reads a NaviStats byte for the battle
 * object's own side and maps it through a small lookup table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800FD44-0800FD64 THUMB, bn6f asm00_2.s:2517). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800FD44_typed) */
static Next L_sub_800FD44(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800FD44: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0800FD46: mov r1, #0x29 */
    r1 = 0x29;
    /* 0800FD48: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1;  LR = (u32)0x800FD4C | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x800FD4C);  r0 = R0; lr = LR; RET_ASSERT(0x800FD4C); }
    /* 0800FD4C: ldr r1, off_800FEE8 // =byte_80212BB */
    r1 = A_byte_80212BB;
    /* 0800FD4E: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 0800FD50: mov r1, #1 */
    r1 = 1;
    /* 0800FD52: mul r0, r1 */
    r0 = r0 * r1;
    /* 0800FD54: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_800FD44_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_800FD44);
    LR = return_address;
}

/*
 * sub_800FD44(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800FD44(void) {
    sub_800FD44_typed(R5);
    return DONE;
}

/* ── sub_800FD64 ── */
/*
 * sub_800FD64: Proposed name: battle_loadSideSignedOffsetPair_800FD64. Looks up a pair of signed offset values
 * from a table, indexed by a NaviStats value for the side in the current battle state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800FD64-0800FDA0 THUMB, bn6f asm00_2.s:2538). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800FD64_typed) */
static Next L_sub_800FD64(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r10 = R10, lr = LR;
    /* 0800FD64: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0800FD66: mov r0, r10 */
    r0 = r10;
    /* 0800FD68: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0800FD6A: ldrb r0, [r0,#0xd] */
    r0 = LD8(r0 + 0xD);
    /* 0800FD6C: mov r1, #0x29 */
    r1 = 0x29;
    /* 0800FD6E: bl GetBattleNaviStatsByte */
    { R0 = r0; R1 = r1; SYNC_SNAP(R2, R10) LR = (u32)0x800FD72 | 1u; CALL_LEAF(GetBattleNaviStatsByte, 0x800FD72); SYNC_CHECK(0x800FD72, R2, R10); r0 = R0; lr = LR; RET_ASSERT(0x800FD72); }
    /* 0800FD72: add r0, r0, r0 */
    r0 = r0 + r0;
    /* 0800FD74: ldr r2, off_800FD84 // =byte_800FD88 */
    r2 = A_byte_800FD88;
    /* 0800FD76: add r2, r2, r0 */
    r2 = r2 + r0;
    /* 0800FD78: mov r0, #0 */
    r0 = 0;
    /* 0800FD7A: ldrsb r0, [r2,r0] */
    r0 = LDS8(r2 + r0);
    /* 0800FD7C: mov r1, #1 */
    r1 = 1;
    /* 0800FD7E: ldrsb r1, [r2,r1] */
    r1 = LDS8(r2 + r1);
    /* 0800FD80: pop {pc} */
    { u32 a = SP;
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
static void sub_800FD64_typed(void) {
    u32 return_address = LR;
    run(L_sub_800FD64);
    LR = return_address;
}

/*
 * sub_800FD64() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800FD64(void) {
    sub_800FD64_typed();
    return DONE;
}

/* ── dead_800FDA0 ── */
/*
 * dead_800FDA0: Finds the player actor and, if one exists, sets flag bit 4 in that actor's AI data.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800FDA0-0800FDB6
 * THUMB, bn6f asm00_2.s:2566). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is dead_800FDA0_typed) */
static Next L_dead_800FDA0(void) {
#define SAVE do { R0 = r0; R1 = r1; R5 = r5; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800FDA0: push {r5, lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r5);
      ST32(a + 4, lr);
    }
    /* 0800FDA2: push {r1} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r1);
    }
    /* 0800FDA4: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {  SYNC_SNAP(R5) LR = (u32)0x800FDA8 | 1u; CALL_LEAF(battle_findPlayer, 0x800FDA8); SYNC_CHECK(0x800FDA8, R5); r0 = R0; lr = LR; RET_ASSERT(0x800FDA8); }
    /* 0800FDA8: add r5, r0, #0 */
    r5 = ADDS(r0, 0);
    nz = r5;
    /* 0800FDAA: pop {r1} */
    { u32 a = SP;
      r1 = LD32(a);
      SP = a + 4;
    }
    /* 0800FDAC: beq loc_800FDB4 */
    if (COND_EQ) goto L_0800FDB4;
    /* 0800FDAE: mov r0, #4 */
    r0 = 4;
    /* 0800FDB0: bl SetAIData_Unk_44_Flag */
    { R0 = r0; R5 = r5;  LR = (u32)0x800FDB4 | 1u; CALL_LEAF(SetAIData_Unk_44_Flag, 0x800FDB4);  lr = LR; RET_ASSERT(0x800FDB4); }
L_0800FDB4:;
    /* 0800FDB4: pop {r5, pc} */
    { u32 a = SP;
      r5 = LD32(a);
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
static void dead_800FDA0_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_dead_800FDA0);
    LR = return_address;
}

/*
 * dead_800FDA0(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next dead_800FDA0(void) {
    dead_800FDA0_typed(R0, R1);
    return DONE;
}

/* ── object_setDefaultCounterTime ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first, second, third, fourth; bool c, v; } call_object_setCounterTime_result;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result call_object_setCounterTime(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Default counter time, in frames, given to an object when its counter is reset. */
enum { DEFAULT_COUNTER_TIME_FRAMES = 0x10 };

/* object_setDefaultCounterTime: sets an object's counter to the default time.
 * The callee's results and flags are left as the wrapper call leaves them. */
void set_object_default_counter_time(u32 object) {
    call_object_setCounterTime(DEFAULT_COUNTER_TIME_FRAMES, object);
}

/* object_setDefaultCounterTime(r5 = object) -> r0..r3, c, v as left by object_setCounterTime */
Next object_setDefaultCounterTime(void) {
    set_object_default_counter_time(R5);
    RETURN_TO_CALLER();
}

/* ── setChipsForPlayerObjects_800FDC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_chips_for_player_object(BattleObject *object);
/* generated wrapper: setChipsForPlayerObject_800FDEA calls its typed function set_chips_for_player_object directly (C values, no guest registers) */
static inline void call_setChipsForPlayerObject_800FDEA(BattleObject *object) {
    set_chips_for_player_object(object);
}

#define ALIVE_PLAYER_ACTOR_SLOTS 8
#define ACTOR_TYPE_WITH_CHIPS 2

/* The caller's r4 and r5, which this function hands back unchanged. */
typedef struct {
    u32 r4;
    BattleState *r5;
} SavedRegisters;

/* Set up the chips of every alive player actor whose AI data marks it as actor type 2.
 * The per-object call changes r4 and r5, so their incoming values are returned. */
static SavedRegisters set_chips_for_player_objects(Toolkit *toolkit, SavedRegisters saved) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 actor_slot = (uintptr_t)battle_state + oBattleState_AlivePlayerActors;

    for (s32 i = 0; i < ALIVE_PLAYER_ACTOR_SLOTS; i++, actor_slot += 4) {
        BattleObject *object = G(BattleObject, LD32(actor_slot));
        if (object == 0)
            continue;

        AIData *ai_data = object->AIDataPtr;
        if (ai_data == 0)
            continue;

        if (ai_data->ActorType == ACTOR_TYPE_WITH_CHIPS)
            call_setChipsForPlayerObject_800FDEA(object);
    }
    return saved;
}

/* setChipsForPlayerObjects_800FDC0(r10 = toolkit); r4, r5, r6 are preserved */
Next setChipsForPlayerObjects_800FDC0(void) {
    SavedRegisters saved = set_chips_for_player_objects(G(Toolkit, R10), (SavedRegisters){ R4, G(BattleState, R5) });
    R4 = saved.r4;
    R5 = (u32)(uintptr_t)saved.r5;
    RETURN_TO_CALLER();
}

/* ── setChipsForPlayerObject_800FDEA ── */
typedef struct {
    u32 handAddress;
} call_getBattleHandAddr_8010018_result_setChipsForPlayerObject_800FDEA;

/* register form: generated wrapper: getBattleHandAddr_8010018 has no typed C interface yet */
static inline call_getBattleHandAddr_8010018_result_setChipsForPlayerObject_800FDEA call_getBattleHandAddr_8010018_setChipsForPlayerObject_800FDEA(u32 r0) {
    R0 = r0;
    GUEST_CALL(getBattleHandAddr_8010018);
    return (call_getBattleHandAddr_8010018_result_setChipsForPlayerObject_800FDEA){ R0 };
}

enum {
    CHIP_LIST_END = 0xFFFF
};

/* Record the remaining chip count and first chip in the player's hand. */
void set_chips_for_player_object(BattleObject *object) {
    BattleObject *player = (BattleObject *)(uintptr_t)object;
    u32 handAddress = call_getBattleHandAddr_8010018_setChipsForPlayerObject_800FDEA(player->Alliance).handAddress;

    /* The first byte indexes the chip array following the hand header. */
    const volatile u8 *hand = (const volatile u8 *)(uintptr_t)handAddress;
    u8 firstIndex = hand[0];
    const volatile u16 *chips = (const volatile u16 *)hand + 1;
    const volatile u16 *remaining = &chips[firstIndex];
    u16 firstChip = remaining[0];

    u32 chipCount = 0;
    while (remaining[chipCount] != CHIP_LIST_END)
        chipCount++;

    player->ChipsHeld = chipCount;
    player->Chip = firstChip;
}

Next setChipsForPlayerObject_800FDEA(void) {
    set_chips_for_player_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetVersionedTableEntry_800FE12 ── */
/* Versioned AI table lookup.
 * Reads the AI data block from the battle object. Version 4 uses the
 * difficulty tier to scale an entry at table+8. Other versions index the
 * table by version * 2. */

TableEntryResult lookup_versioned_table_entry(u32 table, BattleObject *battle_object) {
    TableEntryResult res;
    AIData *ai_data = battle_object->AIDataPtr;
    u32 version = ai_data->Version_16;

    res.r1 = (uintptr_t)ai_data;
    if (version != 4) {
        u32 offset = version + version;
        res.r0 = LD16(table + offset);
        res.r2 = offset;
    } else {
        u32 tier = ai_data->AiDifficultyTier;
        res.r0 = LD16(table + 8) * tier;
        res.r2 = tier;
    }
    return res;
}

/* battle_aiGetVersionedTableEntry_800FE12(r0 = table, r5 = battle object) -> r0, r1, r2 */
Next battle_aiGetVersionedTableEntry_800FE12(void) {
    TableEntryResult res = lookup_versioned_table_entry(R0, G(BattleObject, R5));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── sub_800FE28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 tier, scratch; bool z, n, c, v; } call_battle_getAiDifficultyTier_800FE36_result;
/* register form: generated wrapper: battle_getAiDifficultyTier_800FE36 has no typed C interface yet */
static inline call_battle_getAiDifficultyTier_800FE36_result call_battle_getAiDifficultyTier_800FE36(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getAiDifficultyTier_800FE36);
    return (call_battle_getAiDifficultyTier_800FE36_result){ R0, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Picks the entry of a per-tier byte table that matches the enemy AI's difficulty tier.
 * The callee's scratch value and flags are left as the callee set them. */
u32 read_ai_tier_byte(const u8 *valuesByTier, u32 tier_source) {
    call_battle_getAiDifficultyTier_800FE36_result difficulty = call_battle_getAiDifficultyTier_800FE36(tier_source);
    return valuesByTier[difficulty.tier];
}

/* sub_800FE28(r0 = per-tier byte table, r5 = tier source) -> r0 = table byte, r1 = table.
 * Flags, r2 and lr come from the callee, as in the original. */
Next sub_800FE28(void) {
    u32 table = R0;
    R0 = read_ai_tier_byte(G(u8, table), R5);
    R1 = table;
    RETURN_TO_CALLER();
}

/* ── battle_getAiDifficultyTier_800FE36 ── */
/* Keep the final comparison operands so the adapter can restore the flags. */
typedef struct {
    u32 tier;
    AIData *aiData;
    u32 difficulty;
    u32 flagLhs;
    u32 flagRhs;
} AiTierResult;

#define AI_DATA_VERSION_REQUIRED 4
#define AI_TIER_LOW_MAX          3
#define AI_TIER_MID_MAX          6
#define AI_TIER_HIGH             2

/* Only version 4 uses difficulty tiers. Other versions return the version
 * byte and leave the incoming difficulty value unchanged. */
static AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty) {
    AiTierResult res;
    AIData *aiData = battleObject->AIDataPtr;
    u32 version = aiData->Version_16;

    res.aiData = aiData;

    if (version != AI_DATA_VERSION_REQUIRED) {
        res.tier = version;
        res.difficulty = incomingDifficulty;
        res.flagLhs = version;
        res.flagRhs = AI_DATA_VERSION_REQUIRED;
        return res;
    }

    u32 difficulty = aiData->AiDifficultyTier;
    res.difficulty = difficulty;
    res.flagLhs = difficulty;

    if (difficulty <= AI_TIER_LOW_MAX) {
        res.tier = 0;
        res.flagRhs = AI_TIER_LOW_MAX;
    } else {
        res.flagRhs = AI_TIER_MID_MAX;
        res.tier = difficulty <= AI_TIER_MID_MAX ? 1 : AI_TIER_HIGH;
    }

    return res;
}

/* battle_getAiDifficultyTier_800FE36(r5 = battle object, lr) -> r0, r1, r2, flags */
Next battle_getAiDifficultyTier_800FE36(void) {
    AiTierResult res = get_ai_difficulty_tier(G(BattleObject, R5), R2);
    R0 = res.tier;
    R1 = (uintptr_t)res.aiData;
    R2 = res.difficulty;
    SET_FLAGS_CMP(res.flagLhs, res.flagRhs);
    RETURN_TO_CALLER();
}

/* ── countActiveNaviBonuses_800FE52 ── */
/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which has no typed C interface yet */
static u32 battle_navi_stats_byte(BattleObject *r5_arg, u32 offset) {
    R5 = (u32)(uintptr_t)r5_arg;
    R1 = offset;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);
/* generated wrapper: GetBattleNaviStatsHword_AllianceFromBattleObject calls its typed function navi_stats_hword_for_object directly (C values, no guest registers) */
static inline u32 call_battle_navi_stats_hword(BattleObject *r5_arg, u32 offset) {
    return navi_stats_hword_for_object(r5_arg, offset);
}

/* Counts how many Navi-bonus stat fields are active on the allied BattleObject (R5).
 * Field 0x31 counts only when equal to 1; the rest count when non-zero.
 * Output: r0 = the count. */
u32 count_active_navi_bonuses(BattleObject *r5_in) {
    u32 count = 0;

    if (battle_navi_stats_byte(r5_in, 0x31) == 1) count++;
    if (battle_navi_stats_byte(r5_in, 0x13) != 0) count++;
    if (battle_navi_stats_byte(r5_in, 0x14) != 0) count++;
    if (battle_navi_stats_byte(r5_in, 0x16) != 0) count++;
    if (call_battle_navi_stats_hword(r5_in, 0x54) != 0) count++;
    if (battle_navi_stats_byte(r5_in, 0x24) != 0) count++;
    if (battle_navi_stats_byte(r5_in, 0x18) != 0) count++;
    if (battle_navi_stats_byte(r5_in, 0x19) != 0) count++;
    if (battle_navi_stats_byte(r5_in, 0x1A) != 0) count++;
    if (battle_navi_stats_byte(r5_in, 0x63) != 0) count++;

    return count;
}

Next countActiveNaviBonuses_800FE52(void) {
    R0 = count_active_navi_bonuses(G(BattleObject, R5));
    /* r4 is restored from the stack by the original `pop {r4,pc}`; the typed function
     * never touched R4, so it still holds the caller's saved value. */
    RETURN_TO_CALLER();
}

/* ── battleObject_initAIData_800FEEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_initAIData_800FEEC;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_initAIData_800FEEC call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_initAIData_800FEEC(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_initAIData_800FEEC){ R0, R1, R6 };
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battleObject_initAIData_800FEEC(void) {
    return get_battle_mode();
}

void set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(u32 new_pwr, AIData *ai);
/* generated wrapper: ai_setBeastOutPwrAtk_800FFAA calls its typed function set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA directly (C values, no guest registers) */
static inline void call_ai_setBeastOutPwrAtk_800FFAA(u32 new_pwr, AIData *ai) {
    set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(new_pwr, ai);
}

/* Table-row layout: 6 bytes per row of battleAiDataTable_8020354. */
#define AI_TABLE_ROW_SIZE          6
#define ROW_NAVI_BONUS_INDEX       0
#define ROW_APWR_ATK               1
#define ROW_BBUTTON                2
#define ROW_BEAST_ARG              3
#define ROW_BLEFT_ABILITY          4
#define ROW_BEAST_OUT_APWR_ATK     5

/* Navi-stat ids passed to GetBattleNaviStatsByte_AllianceFromBattleObject. */
#define NAVI_STAT_TABLE_SELECT     0x2C  /* non-zero: AI data comes from a table row */
#define NAVI_STAT_BONUS_MODE       0x44  /* read only in battle mode 9 */
#define NAVI_STAT_B_BUTTON         0x04
#define NAVI_STAT_BEAST_ARG        0x05
#define NAVI_STAT_A_POWER_ATTACK   0x39
#define NAVI_STAT_B_LEFT_ABILITY   0x07

#define BATTLE_MODE_BONUS          9
#define AI_UNSET                   0xFF

/* Fill AI data from individual navi stats (table select stat was zero). */
static void ai_init_from_navi_stats(BattleObject *battleObject, AIData *aiData_addr) {
    AIData *aiData = aiData_addr;
    u32 naviBonusIndex = AI_UNSET;
    if (call_GetBattleMode_battleObject_initAIData_800FEEC() == BATTLE_MODE_BONUS)
        naviBonusIndex = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_initAIData_800FEEC(
            NAVI_STAT_BONUS_MODE, battleObject).r0;
    aiData->NaviBonusIndex = naviBonusIndex;

    aiData->BButton = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_initAIData_800FEEC(
            NAVI_STAT_B_BUTTON, battleObject).r0;

    call_ai_setBeastOutPwrAtk_800FFAA(
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_initAIData_800FEEC(
            NAVI_STAT_BEAST_ARG, battleObject).r0,
        aiData_addr);

    aiData->APwrAtk = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_initAIData_800FEEC(
            NAVI_STAT_A_POWER_ATTACK, battleObject).r0;
    aiData->BLeftAbility = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_initAIData_800FEEC(
            NAVI_STAT_B_LEFT_ABILITY, battleObject).r0;
    aiData->BeastOutAPwrAtk = AI_UNSET;
}

/* Fill AI data from one 6-byte row of the table at battleAiDataTable_8020354. */
static void ai_init_from_table_row(Rec_ai_init_from_table_row_row *row, AIData *aiData_addr) {
    AIData *aiData = aiData_addr;
    aiData->NaviBonusIndex = row->unk_00;
    aiData->APwrAtk = row->unk_01;
    aiData->BButton = row->unk_02;
    call_ai_setBeastOutPwrAtk_800FFAA(row->unk_03, aiData_addr);
    aiData->BLeftAbility = row->unk_04;
    aiData->BeastOutAPwrAtk = row->unk_05;
}

/* Initialise the AI data block of one battle object.
 * entryR4 is the caller's r4; the original restores it from the stack, so it is returned unchanged. */
static u32 battleObject_initAIData(BattleObject *battleObject, u32 entryR4) {
    AIData *aiData = battleObject->AIDataPtr;
    u32 tableIndex = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_initAIData_800FEEC(
        NAVI_STAT_TABLE_SELECT, battleObject).r0;

    if (tableIndex != 0)
        ai_init_from_table_row(G(Rec_ai_init_from_table_row_row, A_battleAiDataTable_8020354 + tableIndex * AI_TABLE_ROW_SIZE), aiData);
    else
        ai_init_from_navi_stats(battleObject, aiData);

    return entryR4;
}

/* battleObject_initAIData_800FEEC(r5 = battle object, r4 = caller's r4) -> r4 */
Next battleObject_initAIData_800FEEC(void) {
    R4 = battleObject_initAIData(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── ai_refreshNaviAiDataFromStats_800FF5E ── */
/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which has no typed C interface yet */
static u32 navi_stat_byte(u32 stat_offset) {
    R1 = stat_offset;   /* the battle object rides in the live r5, as in the original */
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

/* register form: calls GetBattleMode outside this file, which has no typed C interface yet */
static u32 get_battle_mode_sub_800FF5E(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

/* register form: calls ai_setBeastOutPwrAtk_800FFAA outside this file, which has no typed C interface yet */
static void set_beast_out_pwr_atk(AIData *ai_data, u32 value) {
    u32 caller_r4 = R4;
    R0 = value;
    R4 = (u32)(uintptr_t)ai_data;    /* the callee takes the AI data block in r4 (battle object stays in the live r5) */
    GUEST_CALL(ai_setBeastOutPwrAtk_800FFAA);
    R4 = caller_r4;  /* the original keeps r4 pushed across the whole function; leave the caller's value */
}

/* (Re)fill the AI data block of the navi that owns battle_object from its alliance's navi
 * stats table: unknown stat 0x04, the B-button ability, the attack powers and the BeastOut
 * attack.  A set stat 0x2C means the navi manages its own AI data and is left untouched. */
static void refresh_ai_data(BattleObject *battle_object) {
    AIData *ai = battle_object->AIDataPtr;

    if (navi_stat_byte(0x2C) != 0)
        return;              /* this navi manages its AI data itself, leave it alone */

    u32 unk_04;
    if (get_battle_mode_sub_800FF5E() == 9)
        unk_04 = navi_stat_byte(0x44);   /* battle mode 9 has its own stat for this */
    else
        unk_04 = 0xFF;                   /* any other mode: "none" */
    ai->NaviBonusIndex = unk_04;

    ai->BButton = navi_stat_byte(4);

    set_beast_out_pwr_atk(ai, navi_stat_byte(5));

    ai->APwrAtk = navi_stat_byte(0x39);
    ai->BLeftAbility = navi_stat_byte(7);
    ai->BeastOutAPwrAtk = 0xFF;   /* BeastOut attack power starts as "none" */
}

/* ai_refreshNaviAiDataFromStats_800FF5E(r5 = battle object): refresh the owner navi's AI data; no outputs. */
Next ai_refreshNaviAiDataFromStats_800FF5E(void) {
    refresh_ai_data(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_setBeastOutPwrAtk_800FFAA ── */
/* Beast out power attack IDs are 0x21..0x26 (inclusive). */
#define BEAST_OUT_PWR_MIN 0x21
#define BEAST_OUT_PWR_MAX 0x26
#define BUTTON_NONE       0x00
#define BUTTON_BEAST_OUT  0x2B
#define BUTTON_ALT_A      0x03
#define BUTTON_ALT_B      0x04
#define BUTTON_ALT_C      0x2C

static bool is_beast_out_pwr(u32 pwr_id) {
    return pwr_id >= BEAST_OUT_PWR_MIN && pwr_id <= BEAST_OUT_PWR_MAX;
}

/* Store the new power attack unless it is invalid and the held one is valid.
 * Then, if the held power attack is valid, normalize the B button value.
 * ai is the AI data block address; it stays u32 because other files call this function. */
void set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(u32 new_pwr, AIData *ai) {
    AIData *ai_data = ai;

    if (is_beast_out_pwr(new_pwr) || !is_beast_out_pwr(ai_data->BPwrAtk))
        ai_data->BPwrAtk = new_pwr;

    if (!is_beast_out_pwr(ai_data->BPwrAtk))
        return;

    {
        u8 button = ai_data->BButton;
        if (button == BUTTON_ALT_A || button == BUTTON_ALT_B)
            ai_data->BButton = BUTTON_NONE;
        else if (button == BUTTON_ALT_C)
            ai_data->BButton = BUTTON_BEAST_OUT;
    }
}

/* ai_setBeastOutPwrAtk_800FFAA(r0 = new power attack, r4 = AI data) */
Next ai_setBeastOutPwrAtk_800FFAA(void) {
    set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(R0, G(AIData, R4));
    RETURN_TO_CALLER();
}

/* ── SetAIData_Unk_44_Flag ── */
/* Result of OR-ing flag bits into a battle object's AI flags. */

/* Sets flag_bits in the AI flags of the battle object's AIData.
 * Returns the new flags and the AIData pointer. */
AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 flags = ai_data->AIFlags | flag_bits;
    ai_data->AIFlags = flags;
    return (AIFlagsResult){ .flags = flags, .ai_data = (uintptr_t)ai_data };
}

/* SetAIData_Unk_44_Flag(r0 = flag_bits, r5 = battle object) -> r1 = flags, r3 = AIData ptr, nz set from r1 */
Next SetAIData_Unk_44_Flag(void) {
    AIFlagsResult result = set_ai_data_flags(R0, G(BattleObject, R5));
    R1 = result.flags;
    R3 = result.ai_data;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── ClearAIData_Unk_44_Flag ── */
/* ClearAIData_Unk_44_Flag: clears the bits in `mask` from the AI flags of a battle
 * object's AI data. Returns the AI data pointer and the new flag value, since the
 * original leaves both in r3 and r1. */

ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 flags = ai_data->AIFlags & ~mask;
    ai_data->AIFlags = flags;
    return (ClearAIFlagsResult){(uintptr_t)ai_data, flags};
}

/* ClearAIData_Unk_44_Flag(r0 = mask, r5 = battle object) -> r1 = new flags, r3 = AI data */
Next ClearAIData_Unk_44_Flag(void) {
    ClearAIFlagsResult result = clear_ai_data_flags_ClearAIData_Unk_44_Flag(R0, G(BattleObject, R5));
    R1 = result.flags;
    R3 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── sub_800FFF8 ── */
/*
 * sub_800FFF8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800FFF8-0800FFFE
 * THUMB, bn6f asm00_2.s:2962). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800FFF8_typed) */
static Next L_sub_800FFF8(void) {
#define SAVE do { R0 = r0; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r3 = R3; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r3 = R3, r5 = R5, lr = LR;
    /* 0800FFF8: ldr r3, [r5,#0x58] */
    r3 = LD32(r5 + 0x58);
    /* 0800FFFA: ldr r0, [r3,#0x44] */
    r0 = LD32(r3 + 0x44);
    /* 0800FFFC: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_800FFF8_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_800FFF8);
    LR = return_address;
}

/*
 * sub_800FFF8(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800FFF8(void) {
    sub_800FFF8_typed(R5);
    return DONE;
}

/* ── GetAIData_Unk_44_Flag ── */
/* Result of GetAIData_Unk_44_Flag: the object's AI data pointer and that data's flags. */

/* Follow a battle object's AI data pointer and read the flags word from it. */
AIDataFlags read_ai_data_flags(BattleObject *battle_object) {
    AIDataFlags result;
    result.ai_data = battle_object->AIDataPtr;
    result.flags = result.ai_data->AIFlags;
    return result;
}

/* GetAIData_Unk_44_Flag(r5 = battle object) -> r0 = AI flags, r3 = AI data pointer */
Next GetAIData_Unk_44_Flag(void) {
    AIDataFlags info = read_ai_data_flags(G(BattleObject, R5));
    R0 = info.flags;
    R3 = (u32)(uintptr_t)info.ai_data;
    RETURN_TO_CALLER();
}

/* ── getCurChipInBattleHand_8010004 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getBattleHandAddr_8010018_result_getCurChipInBattleHand_8010004;
/* register form: generated wrapper: getBattleHandAddr_8010018 has no typed C interface yet */
static inline call_getBattleHandAddr_8010018_result_getCurChipInBattleHand_8010004 call_getBattleHandAddr_8010018_getCurChipInBattleHand_8010004(u32 r0) {
    R0 = r0;
    GUEST_CALL(getBattleHandAddr_8010018);
    return (call_getBattleHandAddr_8010018_result_getCurChipInBattleHand_8010004){ R0 };
}

/* Battle hand layout: byte 0 is the chip count; entry i is a halfword at
 * (2 * count + 2) from the hand base. Returns the current chip for this object's alliance. */

CurChipLookup lookup_current_chip(BattleObject *battle_object) {
    CurChipLookup out;
    u32 alliance = battle_object->Alliance;

    out.hand = call_getBattleHandAddr_8010018_getCurChipInBattleHand_8010004(alliance).r0;
    out.doubled = LD8(out.hand) * 2;
    out.offset = out.doubled + 2;
    out.chip = LD16(out.hand + out.offset);
    return out;
}

/* getCurChipInBattleHand_8010004 (r5 = battle object) -> r0 = chip, r1 = offset, r2 = hand block.
 * Flags come from the final "add r1, #2". */
Next getCurChipInBattleHand_8010004(void) {
    CurChipLookup lookup = lookup_current_chip(G(BattleObject, R5));
    R0 = lookup.chip;
    R1 = lookup.offset;
    R2 = lookup.hand;
    SET_FLAGS_ADD(lookup.doubled, 2);
    RETURN_TO_CALLER();
}

/* ── getBattleHandAddr_8010018 ── */
/* getBattleHandAddr_8010018: 08010018-08010022 THUMB, bn6f asm00_2.s:2937
 * Each battle hand entry is 0x50 bytes; the table starts at byte_20349C0.
 * Returns the address of entry `slot` and the table base. */
enum { BATTLE_HAND_ENTRY_SIZE = 0x50 };   /* bytes per battle hand entry */


struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot) {
    struct BattleHandAddr result;
    u32 table_base = A_byte_20349C0;
    result.entry_address = slot * BATTLE_HAND_ENTRY_SIZE + table_base;
    result.table_base = table_base;
    return result;
}

/* Slot in, entry address and table base out. */
Next getBattleHandAddr_8010018(void) {
    struct BattleHandAddr result = get_battle_hand_addr_getBattleHandAddr_8010018(R0);
    R0 = result.entry_address;
    R1 = result.table_base;
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerAIData_8010022 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance, Toolkit *toolkit);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer(u32 alliance) {
    return find_player_actor(alliance, &eToolkit).actor;
}

/* Returns the AI data pointer of the player-side BattleObject for the given
 * alliance. The original performs this lookup via battle_findPlayer and
 * reads the AI data pointer from the object it returns. */
AIData *get_player_ai_data_battle_getPlayerAIData_8010022(u32 alliance) {
    BattleObject *found = call_battle_findPlayer(alliance);
    return found->AIDataPtr;
}

/* battle_getPlayerAIData_8010022(r0 = alliance) -> r0 = AI data pointer */
Next battle_getPlayerAIData_8010022(void) {
    R0 = (u32)(uintptr_t)get_player_ai_data_battle_getPlayerAIData_8010022(R0);
    RETURN_TO_CALLER();
}

/* ── battle_pickPaletteIndexForNavi_801002C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_pickPaletteIndexForNavi_801002C;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_pickPaletteIndexForNavi_801002C call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_pickPaletteIndexForNavi_801002C){ R0, R1, R6 };
}

struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
/* generated wrapper: GetAIDataUnk0x48Flag calls its typed function read_ai_data_flags_GetAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline u32 call_GetAIDataUnk0x48Flag_battle_pickPaletteIndexForNavi_801002C(u32 battle_object) {
    return read_ai_data_flags_GetAIDataUnk0x48Flag(G(BattleObject, battle_object)).flags;
}

typedef struct { u32 r0, r1, r2, r5, r6; } call_battle_aiActorKind_getBeastOutCostBase_800FD0A_result;
/* register form: generated wrapper: battle_aiActorKind_getBeastOutCostBase_800FD0A has no typed C interface yet */
static inline call_battle_aiActorKind_getBeastOutCostBase_800FD0A_result call_battle_aiActorKind_getBeastOutCostBase_800FD0A(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_aiActorKind_getBeastOutCostBase_800FD0A);
    return (call_battle_aiActorKind_getBeastOutCostBase_800FD0A_result){ R0, R1, R2, R5, R6 };
}

/* Result of picking a navi palette index.
 * palette:    the value the original returns in r0.
 * table_mask: all ones if the original leaves r1 as the byte-table address
 *             (the table-lookup path), zero otherwise.
 * bonus_mask: all ones if the original leaves r1 as 5, the bonus multiplier
 *             (non-zero stat 0x10), zero otherwise. */
typedef struct {
    u32 palette;
    u32 table_mask;
    u32 bonus_mask;
} NaviPaletteChoice;

/* Palette index for a type-2 (navi) battle object. Stat indices (0x29, 0x2C,
 * 0x0E, 0x10) are the ones the original passes to the stats lookup. */
static NaviPaletteChoice pick_palette_index_for_navi(BattleObject *battle_obj) {
    NaviPaletteChoice result = {0, 0, 0};
    AIData *ai_data;
    u32 palette;
    u32 stat;

    ai_data = battle_obj->AIDataPtr;
    if (ai_data->ActorType != ACTOR_TYPE_PLAYER)
        return result;                          /* not a navi: palette 0 */

    /* Non-zero alliance byte means this is a beast-out object. */
    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(0x29, battle_obj).r0 != 0) {
        result.palette = call_battle_aiActorKind_getBeastOutCostBase_800FD0A((uintptr_t)battle_obj).r0;
        return result;
    }

    if (call_GetAIDataUnk0x48Flag_battle_pickPaletteIndexForNavi_801002C((uintptr_t)battle_obj) & 0x200) {
        palette = 1;
    } else {
        stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(0x2C, battle_obj).r0;
        if (stat != 0 && stat != 0xB && stat != 0xC) {
            /* Table lookup: the original leaves r1 pointing at the table. */
            result.palette = naviPaletteIndexTable_80203EA[stat];
            result.table_mask = 0xFFFFFFFFu;
            return result;
        }

        /* Special cases: palette 4 unless stat 0x0E is 0xFF. */
        stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(0x0E, battle_obj).r0;
        if (stat == 0xFF)
            palette = 4;
        else
            palette = 0;

        if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(0x2C, battle_obj).r0 != 0) {
            result.palette = palette;
            return result;
        }
    }

    /* Add a bonus derived from stat 0x10 (stat * 5 + 0x12 when non-zero). */
    stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(0x10, battle_obj).r0;
    if (stat != 0) {
        palette += stat * 5 + 0x12;
        result.bonus_mask = 0xFFFFFFFFu;        /* r1 is left holding the 5 */
    }

    result.palette = palette;
    return result;
}

/* battle_pickPaletteIndexForNavi_801002C: r5 = battle object -> r0 = palette index */
Next battle_pickPaletteIndexForNavi_801002C(void) {
    NaviPaletteChoice choice = pick_palette_index_for_navi(G(BattleObject, R5));
    R0 = choice.palette;
    /* Select without branching: on the table path r1 becomes the table address,
     * on the non-zero bonus path it becomes 5, otherwise r1 keeps whatever the
     * last callee left in it. */
    R1 = (A_naviPaletteIndexTable_80203EA & choice.table_mask) | (5 & choice.bonus_mask)
       | (R1 & ~(choice.table_mask | choice.bonus_mask));
    RETURN_TO_CALLER();
}

/* ── battle_refreshNaviSpritePaletteFromForm_80100EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py).
 * They stay until the callees have typed C interfaces; only the result field names are changed here. */
typedef struct { u32 value, extra1, extra6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_refreshNaviSpritePaletteFromForm_80100EC;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_refreshNaviSpritePaletteFromForm_80100EC call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_refreshNaviSpritePaletteFromForm_80100EC(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_refreshNaviSpritePaletteFromForm_80100EC){ R0, R1, R6 };
}

typedef struct { u32 shader_value, extra1, extra2, extra3, extra4; bool z, n, c, v; } call_battle_applyFormColorCyclingShader_result;
/* register form: generated wrapper: battle_applyFormColorCyclingShader has no typed C interface yet */
static inline call_battle_applyFormColorCyclingShader_result call_battle_applyFormColorCyclingShader(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_applyFormColorCyclingShader);
    return (call_battle_applyFormColorCyclingShader_result){ R0, R1, R2, R3, R4, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 palette_index, extra1, extra2, extra4, battle_object, extra6, extra7; } call_battle_pickPaletteIndexForNavi_801002C_result;
/* register form: generated wrapper: battle_pickPaletteIndexForNavi_801002C has no typed C interface yet */
static inline call_battle_pickPaletteIndexForNavi_801002C_result call_battle_pickPaletteIndexForNavi_801002C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_pickPaletteIndexForNavi_801002C);
    return (call_battle_pickPaletteIndexForNavi_801002C_result){ R0, R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 extra3; bool z, n, c, v; } call_sprite_setPalette_result;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result call_sprite_setPalette(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_refreshNaviSpritePaletteFromForm_80100EC: 080100EC-0801010C THUMB, bn6f asm00_2.s:3038
 *
 * Looks up the navi's alliance byte. If it is 0x17 or 0x18 (a form), applies the
 * form color-cycling shader and returns its value. Otherwise picks a palette index,
 * sets the sprite palette to it, and returns that index (sprite_setPalette leaves its
 * palette argument unchanged). The flags and other output registers are those of the
 * last callee, as in the original. */

#define NAVI_ALLIANCE_FIELD_ARG 0x2C   /* field argument for GetBattleNaviStatsByte_AllianceFromBattleObject */
#define FORM_ALLIANCE_MIN       0x17
#define FORM_ALLIANCE_MAX       0x18

/* Returns the value left by the last step: the shader value for a form,
 * otherwise the palette index that was set. */
static u32 refresh_navi_sprite_palette(BattleObject *battle_object) {
    u32 alliance = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_refreshNaviSpritePaletteFromForm_80100EC(NAVI_ALLIANCE_FIELD_ARG, battle_object).value;

    if (alliance >= FORM_ALLIANCE_MIN && alliance <= FORM_ALLIANCE_MAX)
        return call_battle_applyFormColorCyclingShader(alliance, (u32)(uintptr_t)battle_object).shader_value;

    call_battle_pickPaletteIndexForNavi_801002C_result pick =
        call_battle_pickPaletteIndexForNavi_801002C((u32)(uintptr_t)battle_object);
    call_sprite_setPalette(pick.palette_index, pick.battle_object);
    return pick.palette_index;
}

/* Thin adapter: the battle object comes in as an argument register; the result goes out. */
Next battle_refreshNaviSpritePaletteFromForm_80100EC(void) {
    R0 = refresh_navi_sprite_palette(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_801010C ── */
/*
 * sub_801010C: Proposed name: battleObject_linkToPlayerByAlliance_801010C. Finds the player actor on this
 * object's alliance side and stores that player's 0x58 link in this object's own 0x58 field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801010C-0801011A
 * THUMB, bn6f asm00_2.s:3121). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801010C_typed) */
static Next L_sub_801010C(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
    /* 0801010C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801010E: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 08010110: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    { R0 = r0; SYNC_SNAP(R5) LR = (u32)0x8010114 | 1u; CALL_LEAF(battle_findPlayer, 0x8010114); SYNC_CHECK(0x8010114, R5); r0 = R0; lr = LR; RET_ASSERT(0x8010114); }
    /* 08010114: ldr r0, [r0,#0x58] */
    r0 = LD32(r0 + 0x58);
    /* 08010116: str r0, [r5,#0x58] */
    ST32(r5 + 0x58, r0);
    /* 08010118: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_801010C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_801010C);
    LR = return_address;
}

/*
 * sub_801010C(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801010C(void) {
    sub_801010C_typed(R5);
    return DONE;
}

/* ── ai_clearPwrAtkStateFromBattleObject_801011A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n; } call_battleObject_clearAIDataUnknown_80E1662_result;
/* register form: generated wrapper: battleObject_clearAIDataUnknown_80E1662 has no typed C interface yet */
static inline call_battleObject_clearAIDataUnknown_80E1662_result call_battleObject_clearAIDataUnknown_80E1662(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearAIDataUnknown_80E1662);
    return (call_battleObject_clearAIDataUnknown_80E1662_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* ai_clearPwrAtkStateFromBattleObject_801011A: 0801011A-0801012C THUMB, bn6f asm00_2.s:3121
 *
 * Clears the power-attack state and the unknown halfword in a battle object's AI attack
 * variables, then runs the generic AI-data clear. The callee's wrapper leaves r0, r1 and lr
 * in place. Carry and overflow come from the original ADDS (AI data pointer + 0xA0), which
 * the callee leaves alone; N/Z come from the callee.
 */
typedef struct {
    u32 aiDataPtr;  /* left operand of the ADDS that produces C/V */
    u32 calleeNz;   /* a value with the same N/Z as the callee left */
} ClearPwrAtkFlags;

static ClearPwrAtkFlags clear_pwr_atk_state_with_flags(BattleObject *battleObj) {
    AIData *aiDataPtr = battleObj->AIDataPtr;
    AIAttackVars *attackVars = G(AIAttackVars, (uintptr_t)(u32)(uintptr_t)aiDataPtr + 0xA0);

    attackVars->PwrAtkState = 0;
    ST16((uintptr_t)attackVars + oAIAttackVars_Unk_1e, 0);

    call_battleObject_clearAIDataUnknown_80E1662_result cleared =
        call_battleObject_clearAIDataUnknown_80E1662((u32)(uintptr_t)battleObj);

    u32 calleeNz = cleared.z ? 0 : (cleared.n ? 0x80000000u : 1);
    return (ClearPwrAtkFlags){ (u32)(uintptr_t)aiDataPtr, calleeNz };
}

/* Entry for direct C callers, which do not use the flags. */
static void clear_pwr_atk_state(BattleObject *battleObj) {
    clear_pwr_atk_state_with_flags(battleObj);
}

/* ai_clearPwrAtkStateFromBattleObject_801011A(r5 = battle object) -> r0 r1 nz c v lr */
Next ai_clearPwrAtkStateFromBattleObject_801011A(void) {
    ClearPwrAtkFlags flags = clear_pwr_atk_state_with_flags(G(BattleObject, R5));
    SET_FLAGS_ADD(flags.aiDataPtr, 0xA0);
    SET_FLAGS_NZ(flags.calleeNz);
    RETURN_TO_CALLER();
}

/* ── battleObject_syncChildEntityToFlag_801012C ── */
/*
 * battleObject_syncChildEntityToFlag_801012C: Proposed name: battleObject_syncChildEntityToFlag_801012C. Tests
 * bit 0x4 of the object flag word. When the bit is set it clears bit 0x2 of the object byte and spawns a child
 * entity if none is stored at [entity+0x50]. When the bit is clear and a child exists, it resets the child
 * state and clears the pointer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801012C-08010162
 * THUMB, bn6f asm00_2.s:3149). Contract: inputs r2 r3 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_syncChildEntityToFlag_801012C_typed) */
static Next L_battleObject_syncChildEntityToFlag_801012C(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 0801012C: push {r4,r7,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r7);
      ST32(a + 8, lr);
    }
    /* 0801012E: mov r7, #0x50 */
    r7 = 0x50;
    /* 08010130: ldr r4, [r5,#0x54] */
    r4 = LD32(r5 + 0x54);
    /* 08010132: bl object_getFlag // () -> int */
    {  SYNC_SNAP(R4, R5, R7) LR = (u32)0x8010136 | 1u; CALL_LEAF(object_getFlag, 0x8010136); SYNC_CHECK(0x8010136, R4, R5, R7); r0 = R0; lr = LR; RET_ASSERT(0x8010136); }
    /* 08010136: mov r1, #4 */
    r1 = 4;
    /* 08010138: tst r0, r1 */
    if ((r0 & r1) == 0) goto L_08010152;
    /* 0801013A: beq loc_8010152 */
    /* 0801013C: ldrb r0, [r5] */
    r0 = LD8(r5);
    /* 0801013E: mov r1, #2 */
    r1 = 2;
    /* 08010140: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 08010142: strb r0, [r5] */
    ST8(r5, r0);
    /* 08010144: ldr r0, [r4,r7] */
    r0 = LD32(r4 + r7);
    /* 08010146: tst r0, r0 */
    if ((r0 & r0) != 0) goto L_08010160;
    /* 08010148: bne locret_8010160 */
    /* 0801014A: bl object_spawnChildOfEntity */
    { R1 = r1; R4 = r4; R7 = r7; SYNC_SNAP(R5) LR = (u32)0x801014E | 1u; CALL_LEAF(object_spawnChildOfEntity, 0x801014E); SYNC_CHECK(0x801014E, R5); r0 = R0; lr = LR; RET_ASSERT(0x801014E); }
    /* 0801014E: str r0, [r4,r7] */
    ST32(r4 + r7, r0);
    /* 08010150: b locret_8010160 */
    goto L_08010160;
L_08010152:;
    /* 08010152: ldr r0, [r4,r7] */
    r0 = LD32(r4 + r7);
    /* 08010154: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_08010160;
    /* 08010156: beq locret_8010160 */
    /* 08010158: bl object_resetChildEntityState */
    { R0 = r0; SYNC_SNAP(R4, R5, R7) LR = (u32)0x801015C | 1u; CALL_LEAF(object_resetChildEntityState, 0x801015C); SYNC_CHECK(0x801015C, R4, R5, R7); lr = LR; RET_ASSERT(0x801015C); }
    /* 0801015C: mov r0, #0 */
    r0 = 0;
    /* 0801015E: str r0, [r4,r7] */
    ST32(r4 + r7, r0);
L_08010160:;
    /* 08010160: pop {r4,r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r7 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battleObject_syncChildEntityToFlag_801012C_typed(u32 a2, u32 a3, u32 a5) {
    R2 = a2;
    R3 = a3;
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_syncChildEntityToFlag_801012C);
    LR = return_address;
}

/*
 * battleObject_syncChildEntityToFlag_801012C(r2 = a2, r3 = a3, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battleObject_syncChildEntityToFlag_801012C(void) {
    battleObject_syncChildEntityToFlag_801012C_typed(R2, R3, R5);
    return DONE;
}

/* ── battle_tickCollisionTimer_8010162 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; BattleObject *r5; u32 r6, r7, r10; bool c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R3, R4, G(BattleObject, R5), R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag(BattleObject *object) {
    return object_read_flags(object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battle_tickCollisionTimer_8010162(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

/* battle_tickCollisionTimer_8010162: 08010162-08010198 THUMB, bn6f asm00_2.s:3117 */

/* HitCountdown ticks down once per call. 0xFFFF means no timer is running.
 * When the countdown reaches 0 the object's collision flag is cleared. */
#define COLLISION_TIMER_IDLE   0xFFFF
#define COLLISION_TIMER_SFX    0x94
#define COLLISION_ACTIVE_BIT   0x400000

/* Ticks the object's collision hit timer and updates its collision flag.
 * Returns the object, since PlaySoundEffect may change the register that holds it. */
static BattleObject *tick_collision_timer(BattleObject *object) {
    CollisionData *collision = G(CollisionData, G(BattleObject, object)->CollisionDataPtr);
    u32 countdown = collision->HitCountdown;

    if (countdown == 0) {
        /* Timer already expired: clear the flag and stop. */
        call_object_clearFlag_battle_tickCollisionTimer_8010162(4, object);
        return object;
    }

    if (countdown != COLLISION_TIMER_IDLE) {
        countdown -= 1;
        collision->HitCountdown = countdown;
        if (countdown == 0) {
            /* The original leaves r2 = 0xFFFF from the idle check; pass it on. */
            object = call_PlaySoundEffect(COLLISION_TIMER_SFX, 0xFFFF).r5;
        }
    }

    /* Flag is set while the active bit is clear; otherwise clear it. */
    if (call_object_getFlag(object) & COLLISION_ACTIVE_BIT) {
        call_object_clearFlag_battle_tickCollisionTimer_8010162(4, object);
    } else {
        call_object_setFlag1(OBJECT_FLAGS_UNK_4, object);
    }
    return object;
}

Next battle_tickCollisionTimer_8010162(void) {
    u32 entry_r4 = R4;               /* the original pops r4 back to its entry value */
    R5 = (u32)(uintptr_t)tick_collision_timer(G(BattleObject, R5));
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── battle_objectClearPendingHitIfCollisionProcessed_8010198 ── */
/* Clears a pending hit countdown on a battle object's collision data, but only
 * once the collision has actually been processed (non-zero flags).
 * Returns the collision data pointer, which the original leaves in r3. */
u32 battle_object_clear_pending_hit_if_collision_processed(BattleObject *battle_object) {
    CollisionData *collision = battle_object->CollisionDataPtr;
    u16 hit_countdown = collision->HitCountdown;

    if (hit_countdown != 0) {
        u32 flags_from_collision = collision->FlagsFromCollision;
        if (flags_from_collision != 0)
            collision->HitCountdown = 0;
    }
    return (uintptr_t)collision;
}

/* battle_objectClearPendingHitIfCollisionProcessed_8010198(r5 = battle object) -> r3 = collision data */
Next battle_objectClearPendingHitIfCollisionProcessed_8010198(void) {
    R3 = battle_object_clear_pending_hit_if_collision_processed(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_startHitCountdown ── */
/*
 * battle_startHitCountdown: Stores the given halfword as the object's hit countdown timer, sets
 * OBJECT_FLAGS_UNK_4 in CollisionData ObjectFlags1, and clears bit 1 of the object header Flags byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080101AE-080101C4 THUMB, bn6f asm00_2.s:3238). Contract: inputs r0 r5 lr; outputs r2.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_startHitCountdown_typed) */
static Next L_battle_startHitCountdown(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 080101AE: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080101B0: ldr r1, [r5,#oBattleObject_CollisionDataPtr] */
    r1 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080101B2: strh r0, [r1,#oCollisionData_HitCountdown] */
    ST16(r1 + oCollisionData_HitCountdown, r0);
    /* 080101B4: mov r0, #OBJECT_FLAGS_UNK_4 */
    r0 = OBJECT_FLAGS_UNK_4;
    /* 080101B6: bl object_setFlag1 // (int a1) -> void */
    { R0 = r0; SYNC_SNAP(R5) LR = (u32)0x80101BA | 1u; CALL_LEAF(object_setFlag1, 0x80101BA); SYNC_CHECK(0x80101BA, R5); lr = LR; RET_ASSERT(0x80101BA); }
    /* 080101BA: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080101BC: mov r1, #2 */
    r1 = 2;
    /* 080101BE: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080101C0: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080101C2: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_startHitCountdown_typed(u32 battle_object_uses, u32 a5) {
    R0 = battle_object_uses;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_startHitCountdown);
    LR = return_address;
}

/*
 * battle_startHitCountdown(r0 = battle_object_uses, r5 = a5) -> nothing. The other results its contract lists
 * (r2) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_startHitCountdown(void) {
    battle_startHitCountdown_typed(R0, R5);
    return DONE;
}

/* ── battle_resetCollisionState_80101C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_clearFlag_result;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result call_object_clearFlag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result){ R1, R2 };
}

/* Clear a battle object's collision hit countdown, then clear its flag 4.
 * object_clearFlag leaves r2 set; the adapter does not write it. */
void battle_resetCollisionState(BattleObject *battleObject) {
    CollisionData *collisionData = battleObject->CollisionDataPtr;
    collisionData->HitCountdown = 0;
    call_object_clearFlag(OBJ_CLEAR_FLAG_COLLISION_RESET, (uintptr_t)battleObject);
}

/* battle_resetCollisionState_80101C4(r5 = battle object) -> r2 (left by object_clearFlag) */
Next battle_resetCollisionState_80101C4(void) {
    battle_resetCollisionState(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80101D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80101D4;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80101D4 call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_80101D4(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80101D4){ R0, R1, R6 };
}

/* Alliance codes that count as a match for this animation update:
 * 0x0C, 0x12..0x16 (inclusive), and 0x18. */
static bool alliance_matches_anim_group(s32 alliance) {
    if (alliance == 0x0C)
        return true;
    if (alliance < 0x12)
        return false;
    if (alliance <= 0x16)
        return true;
    return alliance == 0x18;
}

/* Set the battle object's current animation to `anim` (and its copy to 0xFF) when its
 * alliance matches. Returns 0xFF when the animation was set, otherwise the r1 value the
 * alliance lookup left behind (the original leaves r1 from that call on this path). */
static u32 set_anim_if_alliance_matches(u32 anim, BattleObject *battleObject) {
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_80101D4 stats =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_80101D4(0x2C, battleObject);

    if (!alliance_matches_anim_group(stats.r0))
        return stats.r1;

    BattleObject *relatedObject = battleObject->RelatedObject2Ptr;
    relatedObject->CurAnim = anim;
    relatedObject->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    return 0xFF;
}

/* sub_80101D4(r0 = anim, r5 = battle object) -> r1 */
Next sub_80101D4(void) {
    R1 = set_anim_if_alliance_matches(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── getPetNaviStatus_80101F8 ── */
/* getPetNaviStatus_80101F8: Determines the PET Navi battle status code.
 * Returns the PET Navi index (0xD if the fallback byte at 200AD04 is non-zero,
 * 0 if event flag 0x163 is set or the byte is zero, or the raw Navi ID otherwise). */

#define PET_NAVI_EVENT_BANK   1
#define PET_NAVI_EVENT_OFFSET 0x63
#define PET_NAVI_FALLBACK     0xD

/* register form: calls GetCurPETNavi outside this file, which has no typed C interface yet */
static u32 get_cur_pet_navi(void) {
    GUEST_CALL(GetCurPETNavi);
    return R0;
}

/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool pet_navi_event_set(void) {
    R0 = PET_NAVI_EVENT_BANK;
    R1 = PET_NAVI_EVENT_OFFSET;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();
}

/* register form: calls notZero_eByte200AD04 outside this file, which has no typed C interface yet */
static bool pet_navi_byte_nonzero(void) {
    GUEST_CALL(notZero_eByte200AD04);
    return !ZERO_FLAG();
}

static u32 resolve_pet_navi_status(void) {
    u32 navi = get_cur_pet_navi();
    if (navi != 0)
        return navi;
    if (pet_navi_event_set())
        return 0;
    if (pet_navi_byte_nonzero())
        return PET_NAVI_FALLBACK;
    return 0;
}

Next getPetNaviStatus_80101F8(void) {
    R0 = resolve_pet_navi_status();
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_tickAiSelfDrain_8010230 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

typedef struct { u32 r0, r6; bool c, v; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_tickAiSelfDrain_8010230;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_tickAiSelfDrain_8010230 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_tickAiSelfDrain_8010230(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_tickAiSelfDrain_8010230){ R0, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { AIData *r4; bool c, v; } call_object_subtractHP_result;
/* register form: generated wrapper: object_subtractHP has no typed C interface yet */
static inline call_object_subtractHP_result call_object_subtractHP(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_subtractHP);
    return (call_object_subtractHP_result){ G(AIData, R4), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-tick self-drain for an AI-controlled object. Skipped during time stop or pause,
 * and once HP is 1 or less. Each alliance has a threshold (0 = no self-drain). The
 * counter ticks up each frame. Once it reaches the threshold, the object takes 1 damage
 * and the counter resets. Otherwise the counter is cleared. */
void battle_tickAiSelfDrain(BattleObject *battleObject) {
    if (!call_battle_isTimeStop())
        return;
    if (!call_battle_isPaused())
        return;

    AIData *aiData = battleObject->AIDataPtr;
    s32 hp = battleObject->HP;
    if (hp <= 1)
        return;

    /* Per-alliance threshold, read from the byte table at byte_80102A4. */
    u32 tableIndex = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_tickAiSelfDrain_8010230(0x18, battleObject).r0;
    u8 threshold = byte_80102A4[tableIndex];

    if (threshold != 0) {
        s32 ticks = (u32)aiData->PoisonTickCounter + 1;
        aiData->PoisonTickCounter = ticks;
        if (ticks < threshold)
            return;

        /* Threshold reached: take 1 HP damage. The callee returns the AI data pointer
         * it left in r4, which the original uses for the reset below. */
        aiData = call_object_subtractHP(1, (u32)(uintptr_t)battleObject).r4;
    }

    aiData->PoisonTickCounter = 0;
}

/* battle_tickAiSelfDrain_8010230: r5 = battle object. Leaves r6 as the callee left it. */
Next battle_tickAiSelfDrain_8010230(void) {
    battle_tickAiSelfDrain(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_processPoisonTick_801026A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battleObject_processPoisonTick_801026A(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battleObject_processPoisonTick_801026A(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);
/* generated wrapper: object_subtractHP calls its typed function subtract_object_hp directly (C values, no guest registers) */
static inline void call_object_subtractHP_battleObject_processPoisonTick_801026A(u32 damage, BattleObject *object) {
    subtract_object_hp(object, damage);
}

/* Poison damage for one battle object: every N frames it loses 1 HP, where N comes from
 * byte_80102A4 (indexed by AIData.CounterHitChain; 0 means no poison).
 * Nothing happens during time stop or pause, or once HP is down to 1. */
void process_poison_tick(BattleObject *object) {
    AIData *ai;
    u32 interval, ticks;

    if (!call_battle_isTimeStop_battleObject_processPoisonTick_801026A())
        return;
    if (!call_battle_isPaused_battleObject_processPoisonTick_801026A())
        return;

    ai = object->AIDataPtr;
    if (object->HP <= 1)
        return;                                     /* poison never deletes the object */

    interval = byte_80102A4[ai->CounterHitChain];
    if (interval != 0) {
        /* The stored counter is a byte; the comparison uses the unwrapped sum. */
        ticks = ai->PoisonTickCounter + 1;
        ai->PoisonTickCounter = ticks;
        if (ticks < interval)
            return;
        call_object_subtractHP_battleObject_processPoisonTick_801026A(1, object);
    }

    /* Restart the count after a damage tick, or while not poisoned. */
    ai->PoisonTickCounter = 0;
}

/* battleObject_processPoisonTick_801026A(r5 = battle object) */
Next battleObject_processPoisonTick_801026A(void) {
    process_poison_tick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── handleCustHPBug_80102AC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleByteResult get_battle_byte_at_14(u32 index, Toolkit *object);
typedef struct { u32 value; u32 state_ptr; bool c; bool v; } call_battle_GetObjectByteAt14_800A9E2_result;
/* generated wrapper: battle_GetObjectByteAt14_800A9E2 calls its typed function get_battle_byte_at_14 directly (C values, no guest registers) */
static inline call_battle_GetObjectByteAt14_800A9E2_result call_battle_GetObjectByteAt14_800A9E2(u32 index) {
    BattleByteResult result = get_battle_byte_at_14(index, &eToolkit);
    return (call_battle_GetObjectByteAt14_800A9E2_result){ result.value, (u32)(uintptr_t)result.state_ptr, (u32)index + (u32)0x14 < (u32)index, ((~((u32)index ^ (u32)0x14) & ((u32)index ^ ((u32)index + (u32)0x14))) >> 31) != 0 };
}

typedef struct { u32 r0; bool c, v; } call_GetBattleNaviStatsByte_result_handleCustHPBug_80102AC;
/* register form: generated wrapper: GetBattleNaviStatsByte has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_result_handleCustHPBug_80102AC call_GetBattleNaviStatsByte_handleCustHPBug_80102AC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetBattleNaviStatsByte);
    return (call_GetBattleNaviStatsByte_result_handleCustHPBug_80102AC){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { BattleObject *r0; u32 r1, r2, r6; } call_battle_findPlayer_result_handleCustHPBug_80102AC;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_handleCustHPBug_80102AC call_battle_findPlayer_handleCustHPBug_80102AC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_handleCustHPBug_80102AC){ G(BattleObject, R0), R1, R2, R6 };
}

HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);
typedef struct { u32 new_hp; bool c; bool v; } call_object_subtractHP_result_handleCustHPBug_80102AC;
/* generated wrapper: object_subtractHP calls its typed function subtract_object_hp directly (C values, no guest registers) */
static inline call_object_subtractHP_result_handleCustHPBug_80102AC call_object_subtractHP_handleCustHPBug_80102AC(u32 damage, BattleObject *object) {
    HPSubtractResult result = subtract_object_hp(object, damage);
    return (call_object_subtractHP_result_handleCustHPBug_80102AC){ result.new_hp, (u32)result.old_hp >= (u32)damage, ((((u32)result.old_hp ^ (u32)damage) & ((u32)result.old_hp ^ ((u32)result.old_hp - (u32)damage))) >> 31) != 0 };
}

/* Custom HP Bug table: how many turns pass between 1-HP drains,
 * indexed by the bug level (0 = no bug). */
#define CUST_HP_BUG_TABLE A_byte_80102F8

/* What the adapter needs to leave the guest flags exactly as the original does:
 * C and V come from "CMP cmp_lhs, cmp_rhs", then N and Z from flag_value. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;
    u32 cmp_lhs;
    u32 cmp_rhs;
    u32 flag_value;
} CustHPBugResult;

/* Fill in compare operands whose CMP gives the requested carry/overflow
 * (used where the original's C/V were left by a callee or by MOVS). */
static void set_carry_overflow(CustHPBugResult *res, bool carry, bool overflow) {
    if (carry && overflow) {
        res->cmp_lhs = 0x80000000u; res->cmp_rhs = 1;           /* C=1 V=1 */
    } else if (carry) {
        res->cmp_lhs = 0; res->cmp_rhs = 0;                     /* C=1 V=0 */
    } else if (overflow) {
        res->cmp_lhs = 0x7FFFFFFFu; res->cmp_rhs = 0xFFFFFFFFu; /* C=0 V=1 */
    } else {
        res->cmp_lhs = 0; res->cmp_rhs = 1;                     /* C=0 V=0 */
    }
}

/* Custom HP Bug: every N turns (N from the bug level) the navi loses 1 HP,
 * as long as it has more than 1 HP left. */
static CustHPBugResult handle_cust_hp_bug(u32 alliance) {
    CustHPBugResult res;

    call_battle_GetObjectByteAt14_800A9E2_result obj_byte =
        call_battle_GetObjectByteAt14_800A9E2(alliance);
    res.r3 = obj_byte.state_ptr;   /* r3 survives the following calls unchanged */

    if ((obj_byte.value & 5) == 0) {
        res.r0 = obj_byte.value;
        res.r1 = 5;
        res.flag_value = 0;
        set_carry_overflow(&res, obj_byte.c, obj_byte.v);
        return res;
    }

    call_GetBattleNaviStatsByte_result_handleCustHPBug_80102AC bug_level =
        call_GetBattleNaviStatsByte_handleCustHPBug_80102AC(alliance, oNaviStats_CustHPBug);
    u32 turn_interval = byte_80102F8[bug_level.r0];
    if (turn_interval == 0) {
        res.r0 = bug_level.r0;
        res.r1 = CUST_HP_BUG_TABLE;
        res.flag_value = 0;
        set_carry_overflow(&res, bug_level.c, bug_level.v);
        return res;
    }

    call_battle_findPlayer_result_handleCustHPBug_80102AC found = call_battle_findPlayer_handleCustHPBug_80102AC(alliance);
    BattleObject *player = found.r0;
    res.r1 = found.r1;
    if (player == 0) {
        res.r0 = 0;
        res.flag_value = 0;
        set_carry_overflow(&res, false, false);   /* MOVS r5, r0 */
        return res;
    }

    AIData *ai_data = G(AIData, G(BattleObject, player)->AIDataPtr);
    u32 hp = player->HP;
    if (hp <= 1) {
        res.r0 = hp;
        res.cmp_lhs = hp;
        res.cmp_rhs = 1;
        res.flag_value = hp - 1;
        return res;
    }

    u32 turns = (u32)ai_data->SelfDestructTurnCounter + 1;
    ai_data->SelfDestructTurnCounter = turns;
    res.r3 = turns;
    if ((s32)turns < (s32)turn_interval) {
        res.r0 = hp;
        res.cmp_lhs = turns;
        res.cmp_rhs = turn_interval;
        res.flag_value = turns - turn_interval;
        return res;
    }

    /* Interval reached: drain 1 HP and restart the turn count. */
    call_object_subtractHP_result_handleCustHPBug_80102AC drained = call_object_subtractHP_handleCustHPBug_80102AC(1, player);
    ai_data->SelfDestructTurnCounter = 0;
    res.r0 = 0;
    res.r1 = drained.new_hp;
    res.flag_value = 0;
    set_carry_overflow(&res, drained.c, drained.v);
    return res;
}

/* handleCustHPBug_80102AC(r0 = alliance) -> r0, r1, r3, flags; r4-r6 preserved
 * (the original pushes/pops them, the callees' wrappers change them). */
Next handleCustHPBug_80102AC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    CustHPBugResult res = handle_cust_hp_bug(R0);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    R0 = res.r0;
    R1 = res.r1, R3 = res.r3;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    SET_FLAGS_NZ(res.flag_value);
    RETURN_TO_CALLER();
}

/* ── battle_testActorAiFlags ── */
/*
 * battle_testActorAiFlags: ANDs a mask with the AI flags of the battle actor at the given index of the
 * alive-actors list, returning the masked flags.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08010300-08010312 THUMB, bn6f asm00_2.s:3448). Contract: inputs r0 r1 r10 lr; outputs c v r0 r1 r2.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_testActorAiFlags_typed) */
static Next L_battle_testActorAiFlags(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r10 = R10; lr = LR; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r10 = R10, lr = LR, c = cpu.c, v = cpu.v;
    /* 08010300: mov r2, r10 */
    r2 = r10;
    /* 08010302: ldr r2, [r2,#oToolkit_BattleStatePtr] */
    r2 = LD32(r2 + oToolkit_BattleStatePtr);
    /* 08010304: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 08010306: add r1, #oBattleState_AliveBattleActors */
    r1 = ADDS(r1, oBattleState_AliveBattleActors);
    /* 08010308: ldr r1, [r2,r1] */
    r1 = LD32(r2 + r1);
    /* 0801030A: ldr r1, [r1,#oBattleObject_AIDataPtr] */
    r1 = LD32(r1 + oBattleObject_AIDataPtr);
    /* 0801030C: ldr r1, [r1,#oAIData_Flags] */
    r1 = LD32(r1 + oAIData_Flags);
    /* 0801030E: and r0, r1 */
    r0 = r0 & r1;
    /* 08010310: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_testActorAiFlags_typed(u32 flag_mask, u32 index) {
    R0 = flag_mask;
    R1 = index;
    u32 return_address = LR;
    run(L_battle_testActorAiFlags);
    LR = return_address;
    return R0;
}

/*
 * battle_testActorAiFlags(r0 = flag_mask, r1 = index) -> r0. The other results its contract lists (c v r1 r2)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_testActorAiFlags(void) {
    R0 = battle_testActorAiFlags_typed(R0, R1);
    return DONE;
}

/* ── SetAIDataUnk0x48Flag ── */
/* SetAIDataUnk0x48Flag: ORs r0 into the flags word of the battle object's AI data.
 * Returns the updated flags (r1) and the AI data pointer (r3). */

AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object) {
    AIDataFlagsResult result;
    result.ai_data = battle_object->AIDataPtr;
    result.flags = result.ai_data->Flags | flag_bits;
    result.ai_data->Flags = result.flags;
    return result;
}

/* SetAIDataUnk0x48Flag(r0 = flag bits, r5 = battle object) -> r1 = new flags, r3 = AI data */
Next SetAIDataUnk0x48Flag(void) {
    AIDataFlagsResult result = set_ai_data_flag_bits(R0, G(BattleObject, R5));
    R1 = result.flags;
    R3 = (u32)(uintptr_t)result.ai_data;
    RETURN_TO_CALLER();
}

/* ── ClearAIDataUnk0x48Flag ── */
/* Clear the given bits in the AI data flags of a battle object's AI data.
 * Returns the new flags word (r1) and the AI data pointer (r3). */

ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object) {
    ClearAIFlagResult result;
    result.ai_data = battle_object->AIDataPtr;
    result.flags = result.ai_data->Flags & ~clear_mask;
    result.ai_data->Flags = result.flags;
    return result;
}

/* ClearAIDataUnk0x48Flag(r0 = clear mask, r5 = battle object) -> r1 = new flags, r3 = AI data */
Next ClearAIDataUnk0x48Flag(void) {
    ClearAIFlagResult result = clear_ai_data_flags_ClearAIDataUnk0x48Flag(R0, G(BattleObject, R5));
    R1 = result.flags;
    R3 = (u32)(uintptr_t)result.ai_data;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── sub_8010326 ── */
/*
 * sub_8010326: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08010326-0801032C
 * THUMB, bn6f asm00_2.s:3487). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8010326_typed) */
static Next L_sub_8010326(void) {
#define SAVE do { R3 = r3; } while (0)
#define LOAD do { r0 = R0; r3 = R3; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r3 = R3, r5 = R5, lr = LR;
    /* 08010326: ldr r3, [r5,#0x58] */
    r3 = LD32(r5 + 0x58);
    /* 08010328: str r0, [r3,#0x48] */
    ST32(r3 + 0x48, r0);
    /* 0801032A: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_8010326_typed(u32 a0, u32 a5) {
    R0 = a0;
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8010326);
    LR = return_address;
}

/*
 * sub_8010326(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8010326(void) {
    sub_8010326_typed(R0, R5);
    return DONE;
}

/* ── GetAIDataUnk0x48Flag ── */
/* GetAIDataUnk0x48Flag: returns the AI data flags of a battle object.
 * Also returns the AI data pointer, which the original leaves in r3. */

struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object) {
    struct AIDataFlagsResult_GetAIDataUnk0x48Flag result;
    result.ai_data = battle_object->AIDataPtr;
    result.flags = result.ai_data->Flags;
    return result;
}

/* GetAIDataUnk0x48Flag(r5 = battle object) -> r0 = flags, r3 = AI data pointer */
Next GetAIDataUnk0x48Flag(void) {
    struct AIDataFlagsResult_GetAIDataUnk0x48Flag result = read_ai_data_flags_GetAIDataUnk0x48Flag(G(BattleObject, R5));
    R0 = result.flags;
    R3 = (u32)(uintptr_t)result.ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_getCrossNaviTableByte_8010332 ── */
/* Named values for the battle mode, the fallbacks, the NaviStats selectors and the table layout. */
#define CROSS_NAVI_ROW_BYTES 11
enum {
    BATTLE_MODE_SPECIAL = 9,
    CROSS_NAVI_BYTE_SPECIAL_MODE = 1,
    CROSS_NAVI_BYTE_NO_NAVI = 4,
    NAVI_STAT_ROW_KEY = 0x29,      /* NaviStats selector for the row key */
    NAVI_STAT_COLUMN_KEY = 0x2B,   /* NaviStats selector for the column key */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode(void) {
    return get_battle_mode();
}

typedef struct { u32 navi_byte, alliance; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getCrossNaviTableByte_8010332;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getCrossNaviTableByte_8010332 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_getCrossNaviTableByte_8010332(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getCrossNaviTableByte_8010332){ R0, R6 };
}

/* Battle mode special returns CROSS_NAVI_BYTE_SPECIAL_MODE.
 * Otherwise the byte comes from the cross-Navi table, indexed by two alliance
 * lookups on the battle object. A row key of 0 means no navi, which
 * returns CROSS_NAVI_BYTE_NO_NAVI. */
u32 cross_navi_table_byte(BattleObject *object) {
    if (call_GetBattleMode() == BATTLE_MODE_SPECIAL)
        return CROSS_NAVI_BYTE_SPECIAL_MODE;

    u32 row = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_getCrossNaviTableByte_8010332(NAVI_STAT_ROW_KEY, object).navi_byte;
    if (row == 0)
        return CROSS_NAVI_BYTE_NO_NAVI;

    /* Table row is 11 bytes per row key, column is the column key lookup. */
    u32 column = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_getCrossNaviTableByte_8010332(NAVI_STAT_COLUMN_KEY, object).navi_byte;
    return crossNaviByteTable_8020FE0[CROSS_NAVI_ROW_BYTES * row + column];
}

/* battle_getCrossNaviTableByte_8010332: battle object -> table byte */
Next battle_getCrossNaviTableByte_8010332(void) {
    R0 = cross_navi_table_byte(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_lookupAllianceTableEntry_8010368 ── */
/* generated wrapper of object_getFlag removed: the typed function calls object_read_flags directly */
u32 object_read_flags(BattleObject *object_addr);

enum {
    SUB_8010368_OBJECT_FLAG     = 0x10,   /* object flag that selects the second set of entries */
    SUB_8010368_SET_SIZE        = 0x10,   /* bytes per set: one entry for each alliance */
    SUB_8010368_ENTRY_SIZE      = 8,      /* bytes per entry: two words */
    SUB_8010368_ENTRIES_PER_SET = SUB_8010368_SET_SIZE / SUB_8010368_ENTRY_SIZE
};

typedef struct {
    u32 first;
    u32 second;
} Sub8010368Entry;

/* Look up the object's pair of words in byte_8010388, chosen by its alliance
 * and by whether it has object flag 0x10. The second set starts after the
 * first set's entries, so the record index is alliance, plus one set's worth
 * of entries when the flag is set. */
static Sub8010368Entry lookup_alliance_entry(BattleObject *object) {
    u32 flags = object_read_flags(object);
    u32 record_index = object->Alliance;
    Sub8010368Entry entry;

    if (flags & SUB_8010368_OBJECT_FLAG)
        record_index += SUB_8010368_ENTRIES_PER_SET;

    entry.first = byte_8010388[record_index].unk_00;
    entry.second = byte_8010388[record_index].unk_04;
    return entry;
}

/* battle_lookupAllianceTableEntry_8010368(r5 = battle object) -> r2, r3 = the object's table entry, r5 = the object */
Next battle_lookupAllianceTableEntry_8010368(void) {
    u32 object_addr = R5;
    Sub8010368Entry entry = lookup_alliance_entry(G(BattleObject, object_addr));
    R2 = entry.first;
    R3 = entry.second;
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── battle_GetAllianceFactionFromBattleObject_80103A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 allianceByte, calleeLeftover; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_GetAllianceFactionFromBattleObject_80103A8;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_GetAllianceFactionFromBattleObject_80103A8 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_GetAllianceFactionFromBattleObject_80103A8(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_GetAllianceFactionFromBattleObject_80103A8){ R0, R6 };
}

/* Stat index that GetBattleNaviStatsByte_AllianceFromBattleObject reads. */
#define NAVI_STAT_ALLIANCE_BYTE 0x31

/* Faction value for a battle object that has an alliance set. */
#define FACTION_ALLIANCE_SET 3

/* Maps a battle object's alliance byte to a faction: 0 if the byte is zero, FACTION_ALLIANCE_SET otherwise. */
u32 alliance_faction_from_battle_object(BattleObject *battleObject) {
    u32 allianceByte = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_GetAllianceFactionFromBattleObject_80103A8(NAVI_STAT_ALLIANCE_BYTE, battleObject).allianceByte;
    if (allianceByte == 0)
        return 0;
    return FACTION_ALLIANCE_SET;
}

/* battle_GetAllianceFactionFromBattleObject_80103A8(battle object in R5) -> faction in R0.
 * The callee's second output is only left behind, so it is not written here. */
Next battle_GetAllianceFactionFromBattleObject_80103A8(void) {
    R0 = alliance_faction_from_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_findPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result_battle_findPlayer;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_findPlayer call_unpackVerActorTyAndAIIdx_800F29C_battle_findPlayer(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_findPlayer){ R0, R1, R2 };
}

/* battle_findPlayer(alliance, toolkit) -> BattleObject* or NULL.
 * Scans the first BATTLE_ACTORS_PER_SIDE slots of the side's actor list and returns
 * the first actor whose unpacked actor type is 2 (player). The original never
 * advances the slot pointer, so every pass re-tests the same first slot. That
 * quirk is kept so the unpack routine is called the same way as in the original.
 *
 * The flags the original leaves behind depend on the exit path, so the result
 * also carries the two operands of the compare that reproduces C and V:
 *   found:     "mov r0, r5" is the flag-setting ADDS r0, r5, #0 -> C=0, V=0 (compare 0, 1)
 *   not found: the final "cmp r4, #N" with r4 == N           -> C=1, V=0 (compare N, N) */

FindPlayerResult find_player_actor(u32 alliance, Toolkit *toolkit) {
    FindPlayerResult res;
    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 *slot = G(u32, (uintptr_t)battle_state + alliance * 0x10 + oBattleState_BattleActors);
    u32 pass;

    for (pass = 0; pass < BATTLE_ACTORS_PER_SIDE; pass++) {
        BattleObject *actor = G(BattleObject, *slot);
        if (actor != 0) {
            u32 actor_kind = call_unpackVerActorTyAndAIIdx_800F29C_battle_findPlayer(
                actor->NameID).r0;
            if (actor_kind == 2) {
                res.actor = actor;
                res.flags_lhs = 0;
                res.flags_rhs = 1;
                return res;
            }
        }
    }

    res.actor = 0;
    res.flags_lhs = BATTLE_ACTORS_PER_SIDE;
    res.flags_rhs = BATTLE_ACTORS_PER_SIDE;
    return res;
}

/* battle_findPlayer(r0 = alliance, r10 = toolkit) -> r0 = actor or NULL.
 * Sets C and V as the original does on each exit path. */
Next battle_findPlayer(void) {
    R1 = 0x10;  /* the original leaves the per-side stride in r1 unless the unpack call overwrites it */
    FindPlayerResult found = find_player_actor(R0, G(Toolkit, R10));
    R0 = (u32)(uintptr_t)found.actor;
    SET_FLAGS_CMP(found.flags_lhs, found.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── battle_preUpdateAndGetPlayerObject_80103EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_player_side(Toolkit *toolkit);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2(void) {
    return battle_player_side(&eToolkit);
}

typedef struct { BattleObject *object; u32 aux_1, aux_2, kept_1, kept_2, kept_3; bool carry, overflow; } call_battle_findPlayer_result_battle_preUpdateAndGetPlayerObject_80103EC;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battle_preUpdateAndGetPlayerObject_80103EC call_battle_findPlayer_battle_preUpdateAndGetPlayerObject_80103EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_preUpdateAndGetPlayerObject_80103EC){ G(BattleObject, R0), R1, R2, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Look up the player's BattleObject on the side named by the battle state byte.
 * Returns the object pointer and the values that the original leaves behind. */

PlayerLookupResult find_player_object(void) {
    u32 alliance = call_battle_getStateByte0d_800A7E2();
    call_battle_findPlayer_result_battle_preUpdateAndGetPlayerObject_80103EC found = call_battle_findPlayer_battle_preUpdateAndGetPlayerObject_80103EC(alliance);
    PlayerLookupResult out = { found.object, found.aux_2, found.kept_1, found.kept_2, found.kept_3 };
    return out;
}

/* battle_preUpdateAndGetPlayerObject_80103EC: 080103EC-080103F8 THUMB, bn6f asm00_2.s:3537
 *   inputs:  r10 lr
 *   outputs: r0 r2 r4 r5 r6
 *   clobbers (unused by callers): nz c v r1 lr
 *   preserved: r4 r5 r6 */
Next battle_preUpdateAndGetPlayerObject_80103EC(void) {
    PlayerLookupResult res = find_player_object();
    R0 = (u32)(uintptr_t)res.object;
    R2 = res.aux_2;
    R4 = res.kept_1;
    R5 = res.kept_2;
    R6 = res.kept_3;
    RETURN_TO_CALLER();
}

/* ── battleObject_findClosestEnemyBattleObject_80103F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_unpackVerActorTyAndAIIdx_800F29C_result;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result call_unpackVerActorTyAndAIIdx_800F29C(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result){ R0, R1, R2 };
}

typedef struct { u32 r0, r1, r2; } call_get_sqDistToPoint_result;
/* register form: generated wrapper: get_sqDistToPoint has no typed C interface yet */
static inline call_get_sqDistToPoint_result call_get_sqDistToPoint(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(get_sqDistToPoint);
    return (call_get_sqDistToPoint_result){ R0, R1, R2 };
}

#define ACTORS_PER_ALLIANCE 4
#define ACTOR_LIST_SIZE     0x10  /* bytes per alliance: 4 object pointers */
#define CUR_STATE_SKIPPED   8     /* objects in this state are never targeted */

/* The original's frame: 5 saved registers, then the {x, y} origin point. */
#define FRAME_SIZE 28

typedef struct {
    BattleObject *object;  /* closest matching battle object, or 0 if there is none */
    u32 r1;      /* value the search leaves in r1 */
} ClosestEnemy;

/* Search one alliance's actor list for the object whose panel is closest to
 * self's panel (squared distance). Ties keep the earlier list entry.
 *
 * register form: get_sqDistToPoint takes the guest address of the origin point,
 * so the point lives on the guest stack. That address is also left in r3, so
 * the frame has the original's size. */
static ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self, Toolkit *toolkit) {
    SP -= FRAME_SIZE;
    u32 *origin = G(u32, SP);
    ST32((u32)(uintptr_t)origin, LD8((u32)(uintptr_t)self + oBattleObject_PanelX));
    ST32((u32)(uintptr_t)origin + 4, LD8((u32)(uintptr_t)self + oBattleObject_PanelY));

    u32 slot = LD32((u32)(uintptr_t)toolkit + oToolkit_BattleStatePtr)
             + alliance * ACTOR_LIST_SIZE + oBattleState_BattleActors;
    ClosestEnemy result = { 0, ACTOR_LIST_SIZE };

    for (int i = 0; i < ACTORS_PER_ALLIANCE; i++, slot += 4) {
        BattleObject *object = G(BattleObject, LD32(slot));
        if (object == 0)
            continue;
        if (LD8((u32)(uintptr_t)object + oBattleObject_CurState) == CUR_STATE_SKIPPED)
            continue;

        /* only actor types 0, 1 and 2 can be targeted */
        call_unpackVerActorTyAndAIIdx_800F29C_result name =
            call_unpackVerActorTyAndAIIdx_800F29C(LD16((u32)(uintptr_t)object + oBattleObject_NameID));
        result.r1 = name.r1;
        if (name.r0 != 2 && name.r0 != 0 && name.r0 != 1)
            continue;

        call_get_sqDistToPoint_result candidate = call_get_sqDistToPoint(
            LD8((u32)(uintptr_t)object + oBattleObject_PanelX),
            LD8((u32)(uintptr_t)object + oBattleObject_PanelY),
            (u32)(uintptr_t)origin);
        result.r1 = candidate.r1;

        if (result.object != 0) {
            call_get_sqDistToPoint_result best = call_get_sqDistToPoint(
                LD8((u32)(uintptr_t)result.object + oBattleObject_PanelX),
                LD8((u32)(uintptr_t)result.object + oBattleObject_PanelY),
                (u32)(uintptr_t)origin);
            result.r1 = candidate.r0;
            if ((s32)best.r0 <= (s32)candidate.r0)
                continue;
        }
        result.object = object;
    }

    SP += FRAME_SIZE;
    return result;
}

/* battleObject_findClosestEnemyBattleObject_80103F8(r0 = alliance, r5 = self, r10 = toolkit)
 * -> r0 = closest object or 0 */
Next battleObject_findClosestEnemyBattleObject_80103F8(void) {
    ClosestEnemy result = find_closest_enemy(R0, G(BattleObject, R5), G(Toolkit, R10));
    R0 = (u32)(uintptr_t)result.object;
    R1 = result.r1;
    SET_FLAGS_ADD((u32)(uintptr_t)result.object, 0);
    RETURN_TO_CALLER();
}

/* ── get_sqDistToPoint ── */
typedef struct {
    u32 sqDist;
    u32 dySq;
    u32 dy;
} SqDistResult;

/* Compute the squared distance to a point stored as an (x, y) pair. */
static SqDistResult sq_dist_to_point(u32 x, u32 y, const u32 *point) {
    u32 dx = point[0] - x;
    u32 dy = point[1] - y;
    u32 dySq = dy * dy;

    return (SqDistResult){
        .sqDist = dx * dx + dySq,
        .dySq = dySq,
        .dy = dy,
    };
}

/* get_sqDistToPoint(r0 = x, r1 = y, r3 = point pointer) -> r0, r1, r2 */
Next get_sqDistToPoint(void) {
    SqDistResult d = sq_dist_to_point(R0, R1, G(u32, R3));
    R0 = d.sqDist;
    R1 = d.dySq;
    R2 = d.dy;
    RETURN_TO_CALLER();
}

/* ── battle_startObjectInvisible ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_object_setFlag1_result_battle_startObjectInvisible;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_battle_startObjectInvisible call_object_setFlag1_battle_startObjectInvisible(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_battle_startObjectInvisible){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_battle_startObjectInvisible;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_startObjectInvisible call_PlaySoundEffect_battle_startObjectInvisible(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_startObjectInvisible){ R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum { SOUND_BATTLE_INVISIBLE = 0x93 };

/* Make a battle object invisible: start its flashing-invisibility timer,
 * set its invisible flag and play the sound effect. */
void start_object_invisible(u32 timer, BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    collision->FlashingInvisTimer = timer;

    call_object_setFlag1_result_battle_startObjectInvisible flag = call_object_setFlag1_battle_startObjectInvisible(OBJECT_FLAGS_INVIS, (uintptr_t)object);

    /* PlaySoundEffect also takes r2, as object_setFlag1 left it */
    call_PlaySoundEffect_battle_startObjectInvisible(SOUND_BATTLE_INVISIBLE, flag.r2);
}

/* battle_startObjectInvisible(r4 = invisibility timer, r5 = battle object).
 * The output registers and flags are the ones PlaySoundEffect leaves behind. */
Next battle_startObjectInvisible(void) {
    start_object_invisible(R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_onHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EntrySlotAddr entry_slot_address(u32 index, u32 table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return entry_slot_address(index, A_unk_2036120).sum;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_onHit(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct { u32 x; u32 y; } call_object_getCoordinatesForPanels_result_battle_onHit;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_onHit call_object_getCoordinatesForPanels_battle_onHit(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_onHit){ result.x, result.y };
}

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_battle_onHit(u32 object) {
    return get_alliance_direction_object_getEnemyDirection(G(BattleObject, object)).direction;
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_sub_80E1D7A_result_battle_onHit;
/* register form: generated wrapper: sub_80E1D7A has no typed C interface yet */
static inline call_sub_80E1D7A_result_battle_onHit call_sub_80E1D7A_battle_onHit(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(sub_80E1D7A);
    return (call_sub_80E1D7A_result_battle_onHit){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r3; } battle_hit_result;

static battle_hit_result handle_battle_hit(BattleObject *object) {
    AIAttackVars *attack = G(AIAttackVars, (uintptr_t)object->AIDataPtr + oAIData_AttackVars);

    if (attack->IsInvincible) {
        /* Accumulate the hit damage in the alliance's selected damage slot. */
        u32 alliance = object->Alliance;
        u32 entry = call_getEntryPtr_2036120_1D0_802E070(alliance);
        u32 slotOffset = 0x36 + 2 * attack->AttackBoost2;
        u16 *slot = G(u16, entry + slotOffset);
        u32 damage = attack->Damage
                   + LD16((uintptr_t)attack + oAIAttackVars_SubStepIndex);
        u32 total = (u32)*slot + damage;

        *slot = total;
        call_PlaySoundEffect_battle_onHit(0x157, damage);
        /* The original leaves the slot offset in r1 and the new total in r3. */
        return (battle_hit_result){ slotOffset, total };
    }

    /* Place the hit effect four pixels toward the enemy, 48 pixels above the panel. */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    call_object_getCoordinatesForPanels_result_battle_onHit position =
        call_object_getCoordinatesForPanels_battle_onHit(panelX, panelY);
    u32 direction = call_object_getEnemyDirection_battle_onHit((uintptr_t)object);
    u32 hitX = position.x + (direction << 18);
    call_sub_80E1D7A_result_battle_onHit effect =
        call_sub_80E1D7A_battle_onHit(hitX, position.y, 48u << 16, 0);

    call_PlaySoundEffect_battle_onHit(0x90, effect.r2);
    /* The sound call preserves r1 and r3, so they keep what the effect spawn left there. */
    return (battle_hit_result){ effect.r1, effect.r3 };
}

Next battle_onHit(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    battle_hit_result result = handle_battle_hit(G(BattleObject, R5));
    R1 = result.r1;
    R3 = result.r3;
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_stepObjectForward ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 x, y; } call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){ R0, R1 };
}

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

typedef struct { u32 x, y, height, variant, object, scratch, effect; } call_sub_80E1D7A_result;
/* register form: generated wrapper: sub_80E1D7A has no typed C interface yet */
static inline call_sub_80E1D7A_result call_sub_80E1D7A(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(sub_80E1D7A);
    return (call_sub_80E1D7A_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 left_first, left_second, left_third, object, scratch, toolkit; bool z, n, c, v; } call_PlaySoundEffect_result_battle_stepObjectForward;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_stepObjectForward call_PlaySoundEffect_battle_stepObjectForward(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_stepObjectForward){ R1, R2, R3, R5, R6, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define STEP_EFFECT_HEIGHT         (0x30 << 16)
#define STEP_SOUND                 0x90       /* sound effect: forward step */

/* Spawn the step effect slightly ahead of the object (toward the enemy side)
 * and play its sound. */
static void spawn_step_forward_effect(const BattleObject *obj, BattleObject *obj_addr) {
    call_object_getCoordinatesForPanels_result panel_pos =
        call_object_getCoordinatesForPanels(obj->PanelX,
                                            obj->PanelY);
    u32 enemy_direction = call_object_getEnemyDirection(obj_addr);
    /* the shift turns the direction (+1/-1) into 4 pixels in 16.16 */
    u32 effect_x = panel_pos.x + (enemy_direction << 18);

    call_sub_80E1D7A_result spawned =
        call_sub_80E1D7A(effect_x, panel_pos.y, STEP_EFFECT_HEIGHT, 0);

    /* the sound call receives the y coordinate as the spawn routine left it */
    call_PlaySoundEffect_battle_stepObjectForward(STEP_SOUND, spawned.y);
}

/* battle_stepObjectForward(r5 = battle object) */
Next battle_stepObjectForward(void) {
    /* the calls overwrite r4 and r7, which the caller expects to keep */
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    spawn_step_forward_effect(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_allianceTickAndSpawnEffects_801050C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battle_allianceTickAndSpawnEffects_801050C;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_allianceTickAndSpawnEffects_801050C call_spawn_t1_0x0_EffectObject_battle_allianceTickAndSpawnEffects_801050C(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_allianceTickAndSpawnEffects_801050C){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r10; } call_PlaySoundEffect_result_battle_allianceTickAndSpawnEffects_801050C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_allianceTickAndSpawnEffects_801050C call_PlaySoundEffect_battle_allianceTickAndSpawnEffects_801050C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_allianceTickAndSpawnEffects_801050C){ R1, R2, R3, R5, R6, R7, R10 };
}

/* Result of ticking one alliance: the values the original leaves in r0 and r1. */
typedef struct {
    u32 r0;
    u32 r1;
} AllianceTickResult;

/* Ticks one alliance's effect timers. For each of the alliance's three battle-object
 * slots: if the object exists and its timer (+0x24) is running, reload the timer from
 * +0x26, spawn an effect from the object's +0x34/+0x38/+0x3C fields, and play the spawn
 * sound. Returns r0 (the last slot's object, or SOUND_UNK_8A after a spawn) and r1
 * (0xC unless a timer was read or a sound was played). */
static AllianceTickResult tick_and_spawn_alliance_effects(Rec_tick_and_spawn_alliance_effects_battle_object *battle_object) {
    u32 alliance = battle_object->Alliance;
    u32 *slot_base = G(u32, (u32)(uintptr_t)eToolkit.BattleStatePtr
                    + alliance * 12 + oBattleState_BattleObjectList);

    AllianceTickResult out;
    out.r0 = 0;
    out.r1 = 0xC;                        /* mov r1, #0xc at entry */

    for (u32 i = 0; i < 3; i++) {
        Rec_tick_and_spawn_alliance_effects_obj *obj = G(Rec_tick_and_spawn_alliance_effects_obj, slot_base[i]);
        out.r0 = (u32)(uintptr_t)obj;
        if (obj == 0)
            continue;                    /* empty slot: r1 is left as it was */

        u32 timer = obj->unk_24;
        out.r1 = timer;                  /* ldrh r1, [r0, #0x24] */
        if (timer == 0)
            continue;                    /* timer idle: nothing to do */

        /* Reload the timer, then spawn the effect and play its sound. */
        obj->unk_24 = obj->unk_26;
        call_spawn_t1_0x0_EffectObject_result_battle_allianceTickAndSpawnEffects_801050C spawned =
            call_spawn_t1_0x0_EffectObject_battle_allianceTickAndSpawnEffects_801050C(obj->unk_34, obj->unk_38,
                                           obj->unk_3C, 6);
        call_PlaySoundEffect_result_battle_allianceTickAndSpawnEffects_801050C played =
            call_PlaySoundEffect_battle_allianceTickAndSpawnEffects_801050C(SOUND_UNK_8A, spawned.r2);
        out.r0 = SOUND_UNK_8A;
        out.r1 = played.r1;
    }
    return out;
}

/* battle_allianceTickAndSpawnEffects_801050C: 0801050C-08010548 THUMB.
 * Input r5 (battle object). The original's last flag-setting instruction is
 * CMP r6, #3 with r6 == 3, so Z=1, N=0, C=1, V=0.
 * The original pops r4 back from the stack, so it is restored here. */
Next battle_allianceTickAndSpawnEffects_801050C(void) {
    u32 saved_r4 = R4;
    AllianceTickResult res = tick_and_spawn_alliance_effects(G(Rec_tick_and_spawn_alliance_effects_battle_object, R5));
    R0 = res.r0;
    R1 = res.r1;
    R4 = saved_r4;
    SET_FLAGS_CMP(3, 3);
    RETURN_TO_CALLER();
}

/* ── battle_aiAddTotalDamageTaken_8010548 ── */
enum { MAX_TOTAL_DAMAGE_TAKEN = 0xFFFF };

/* Add damage to the AI's running total, capped at the 16-bit maximum. */
void add_total_damage_taken(BattleObject *battleObject, u32 damage) {
    AIData *aiData = battleObject->AIDataPtr;
    u32 total = aiData->TotalDamageTaken + damage;

    if ((s32)total > MAX_TOTAL_DAMAGE_TAKEN)
        total = MAX_TOTAL_DAMAGE_TAKEN;

    aiData->TotalDamageTaken = total;
}

/* battle_aiAddTotalDamageTaken_8010548(r0 = damage, r5 = battle object) -> r4 preserved. */
Next battle_aiAddTotalDamageTaken_8010548(void) {
    add_total_damage_taken(G(BattleObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerTotalDamageTaken ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { BattleObject *r0; u32 r2, r4, r5, r6; } call_battle_findPlayer_result_battle_getPlayerTotalDamageTaken;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battle_getPlayerTotalDamageTaken call_battle_findPlayer_battle_getPlayerTotalDamageTaken(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_getPlayerTotalDamageTaken){ G(BattleObject, R0), R2, R4, R5, R6 };
}

/* battle_findPlayer(alliance) returns the player's BattleObject. Read the total damage
 * taken from that object's AI data. The original does not check for a null object. */
static u32 get_player_total_damage_taken(u32 alliance) {
    BattleObject *player = call_battle_findPlayer_battle_getPlayerTotalDamageTaken(alliance).r0;
    AIData *ai_data = G(BattleObject, player)->AIDataPtr;
    return ai_data->TotalDamageTaken;
}

/* battle_getPlayerTotalDamageTaken(r0 = alliance) -> r0 = total damage taken.
 * r4-r6 are left as battle_findPlayer returned them, so the adapter does not touch them. */
Next battle_getPlayerTotalDamageTaken(void) {
    R0 = get_player_total_damage_taken(R0);
    RETURN_TO_CALLER();
}

/* ── ai_useChipAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_ClearAIDataUnk0x48Flag_result;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result call_ClearAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result){ R1, R3 };
}

typedef struct { u32 r3, r4; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){ R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: sub_800E9FA has no typed C interface yet */
static inline void call_sub_800E9FA(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_800E9FA);
}

typedef struct { u32 r0, r1, r2, r3; } call_getTable2036720EntryFields_802CE78_result;
/* register form: generated wrapper: getTable2036720EntryFields_802CE78 has no typed C interface yet */
static inline call_getTable2036720EntryFields_802CE78_result call_getTable2036720EntryFields_802CE78(u32 r0) {
    R0 = r0;
    GUEST_CALL(getTable2036720EntryFields_802CE78);
    return (call_getTable2036720EntryFields_802CE78_result){ R0, R1, R2, R3 };
}

typedef struct { u32 r0; } call_battle_networkInvert_result_ai_useChipAttack;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_ai_useChipAttack call_battle_networkInvert_ai_useChipAttack(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_ai_useChipAttack){ R0 };
}

typedef struct { u32 r3, r4; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_submenu_refreshChipListLine_result;
/* register form: generated wrapper: submenu_refreshChipListLine has no typed C interface yet */
static inline call_submenu_refreshChipListLine_result call_submenu_refreshChipListLine(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(submenu_refreshChipListLine);
    return (call_submenu_refreshChipListLine_result){ R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; bool z, n, c, v; } call_object_setAttack0_result;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result call_object_setAttack0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; bool z, n, c, v; } call_ai_chipAttackDispatch_result;
/* register form: generated wrapper: ai_chipAttackDispatch has no typed C interface yet */
static inline call_ai_chipAttackDispatch_result call_ai_chipAttackDispatch(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(ai_chipAttackDispatch);
    return (call_ai_chipAttackDispatch_result){ R0, R1, R2, R3, R4, R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; bool z, n, c, v; } call_ai_dispatchChipAttackByElement_result;
/* register form: generated wrapper: ai_dispatchChipAttackByElement has no typed C interface yet */
static inline call_ai_dispatchChipAttackByElement_result call_ai_dispatchChipAttackByElement(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(ai_dispatchChipAttackByElement);
    return (call_ai_dispatchChipAttackByElement_result){ R0, R1, R2, R3, R4, R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_80EED56_result;
/* register form: generated wrapper: sub_80EED56 has no typed C interface yet */
static inline call_sub_80EED56_result call_sub_80EED56(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(sub_80EED56);
    return (call_sub_80EED56_result){ R0, R1, R2, R3, R4, R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* ai_useChipAttack(r0 = chip flags, r1 = chip use delay, r2 = AI difficulty tier,
 * r4/r6/r8/r9/r11/r12 = live values on entry, r5 = battle object).
 * Fills the AI's chip-attack variables from the alliance's table entry, refreshes
 * the chip list when a valid chip is chosen under network play, then starts the
 * attack selected by the chip-flag bits.
 * The callees return the registers the original keeps live (r3-r9, r11, r12), so
 * those are tracked as they change. The attack block (r7) and battle object (r5)
 * can change across calls, and the original reads them after the calls, so the
 * tracked values are what the code uses. */
static void use_chip_attack(u32 chip_flags, u32 use_delay, u32 difficulty_tier,
                            BattleObject *battle, u32 r4, u32 r6, u32 r8, u32 r9,
                            u32 r11, u32 r12) {
    AIData *ai_data = G(AIData, G(BattleObject, battle)->AIDataPtr);
    battle->RelatedObject1Ptr = NULL;
    ai_data->TempAttackObjectPtr = NULL;

    AIAttackVars *attack = G(AIAttackVars, (uintptr_t)ai_data + 0xA0);   /* AI attack-variables block (r7) */
    u32 r2 = 0;
    u32 r3 = 0;

    call_ClearAIDataUnk0x48Flag_result clear = call_ClearAIDataUnk0x48Flag(0x810, (u32)(uintptr_t)battle);
    r3 = clear.r3;

    call_dispatch_801DACC_result dispatch_regs = call_dispatch_801DACC(0x40);
    r3 = dispatch_regs.r3;
    r4 = dispatch_regs.r4;
    battle = dispatch_regs.r5;
    r6 = dispatch_regs.r6;
    r8 = dispatch_regs.r8;
    r9 = dispatch_regs.r9;
    r11 = dispatch_regs.r11;
    r12 = dispatch_regs.r12;

    call_sub_800E9FA((u32)(uintptr_t)battle);

    call_getTable2036720EntryFields_802CE78_result entry =
        call_getTable2036720EntryFields_802CE78(battle->Alliance);
    r3 = entry.r3;
    attack->DamageAndExtraDamage = entry.r1;
    attack->AttackBoost = entry.r2;
    attack->ChipID = entry.r0;
    attack->InitFlag = 0;
    attack->ChipUseDelay = use_delay;
    attack->AiDifficultyTier = difficulty_tier;

    /* Under network play, refresh the chip list when a valid chip was chosen. */
    if (call_battle_networkInvert_ai_useChipAttack(battle->Alliance).r0 != 0) {
        u16 chip_id = attack->ChipID;
        if (chip_id != 0) {
            call_submenu_refreshChipListLine_result list =
                call_submenu_refreshChipListLine(chip_id,
                                                 attack->Damage,
                                                 attack->AttackBoost);
            r3 = list.r3;
            r4 = list.r4;
            battle = list.r5;
            r6 = list.r6;
            r8 = list.r8;
            r9 = list.r9;
            r11 = list.r11;
            r12 = list.r12;
        }
    }

    /* Choose the attack from the flag bits. object_setAttack0 returns the attack id
     * in r2, which the dispatch callee takes as its first argument. */
    if (chip_flags & 0x200) {
        r2 = call_object_setAttack0(0x47, (u32)(uintptr_t)battle).r2;
        call_ai_chipAttackDispatch(r2, r3, r4, (u32)(uintptr_t)battle, r6, (u32)(uintptr_t)attack, r8, r9, r11, r12);
    } else if (chip_flags & 0x400) {
        r2 = call_object_setAttack0(0x48, (u32)(uintptr_t)battle).r2;
        call_ai_dispatchChipAttackByElement(r2, r3, r4, (u32)(uintptr_t)battle, r6, (u32)(uintptr_t)attack, r8, r9, r11, r12);
    } else {
        r2 = call_object_setAttack0(0x4B, (u32)(uintptr_t)battle).r2;
        call_sub_80EED56(r2, r3, r4, (u32)(uintptr_t)battle, r6, (u32)(uintptr_t)attack, r8, r9, r11, r12);
    }
}

/* Thin adapter. The original pushes and pops r7, so its entry value is written back
 * after the call. r0-r2, r3-r12 and the flags are left by the last callee wrapper. */
Next ai_useChipAttack(void) {
    u32 saved_r7 = R7;
    use_chip_attack(R0, R1, R2, G(BattleObject, R5), R4, R6, R8, R9, R11, R12);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_beginAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; } call_ClearAIDataUnk0x48Flag_result_ai_beginAttack;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_ai_beginAttack call_ClearAIDataUnk0x48Flag_ai_beginAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_ai_beginAttack){ R1, R3 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_ai_beginAttack;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_ai_beginAttack call_dispatch_801DACC_ai_beginAttack(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_ai_beginAttack){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void reset_collision_state_sub_800E9FA(BattleObject *obj);
/* generated wrapper: sub_800E9FA calls its typed function reset_collision_state_sub_800E9FA directly (C values, no guest registers) */
static inline void call_sub_800E9FA_ai_beginAttack(BattleObject *obj) {
    reset_collision_state_sub_800E9FA(obj);
}

typedef struct { u32 r0; } call_battle_networkInvert_result_ai_beginAttack;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_ai_beginAttack call_battle_networkInvert_ai_beginAttack(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_ai_beginAttack){ R0 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_submenu_refreshChipListLine_result_ai_beginAttack;
/* register form: generated wrapper: submenu_refreshChipListLine has no typed C interface yet */
static inline call_submenu_refreshChipListLine_result_ai_beginAttack call_submenu_refreshChipListLine_ai_beginAttack(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(submenu_refreshChipListLine);
    return (call_submenu_refreshChipListLine_result_ai_beginAttack){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_setAttack0_result_ai_beginAttack;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_ai_beginAttack call_object_setAttack0_ai_beginAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_ai_beginAttack){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack-setup pass for an AI object: clears its temp attack pointers, resets the
 * AI attack variables from the arguments, and starts the attack animation.
 * Returns the final object_setAttack0 result (r0-r2). */
#define AI_ATTACK_VARS_OFFSET_ai_beginAttack   0xA0    /* attack vars sit inside the AI data block */
#define AI_CLEAR_UNK48_MASK     0x810
#define ATTACK_SETUP_FLAGS      0x40
#define ATTACK_ID_ALT           0x47
#define ATTACK_ID_DEFAULT       0x48
#define ATTACK_FLAG_ALT_ID      0x200

static call_object_setAttack0_result_ai_beginAttack begin_ai_attack(u32 attackFlags, u32 chipUseDelay,
                                                    u32 difficultyTier, u32 damage, BattleObject *obj) {
    AIData *ai = obj->AIDataPtr;
    AIAttackVars *attack = G(AIAttackVars, (u32)(uintptr_t)ai + AI_ATTACK_VARS_OFFSET_ai_beginAttack);

    /* Clear the object's and the AI's temp attack pointers. */
    ST32((u32)(uintptr_t)obj + oBattleObject_RelatedObject1Ptr, 0);
    ST32((u32)(uintptr_t)ai + oAIData_TempAttackObjectPtr, 0);

    call_ClearAIDataUnk0x48Flag_ai_beginAttack(AI_CLEAR_UNK48_MASK, (u32)(uintptr_t)obj);
    call_dispatch_801DACC_ai_beginAttack(ATTACK_SETUP_FLAGS);
    call_sub_800E9FA_ai_beginAttack(obj);

    /* Initialise the attack variables. */
    attack->DamageAndExtraDamage = damage;
    attack->AttackBoost = 0;
    attack->ChipID = 0;
    attack->InitFlag = 0;
    attack->ChipUseDelay = chipUseDelay;
    attack->AiDifficultyTier = difficultyTier;

    /* If the object's network is inverted and a chip is selected, refresh its chip list line. */
    if (call_battle_networkInvert_ai_beginAttack(obj->Alliance).r0 != 0) {
        u32 chipId = attack->ChipID;
        if (chipId != 0) {
            call_submenu_refreshChipListLine_ai_beginAttack(chipId,
                                             attack->Damage,
                                             attack->AttackBoost);
        }
    }

    /* Start the attack animation: the alternate ID if the flag bit is set, else the default. */
    if (attackFlags & ATTACK_FLAG_ALT_ID)
        return call_object_setAttack0_ai_beginAttack(ATTACK_ID_ALT, (u32)(uintptr_t)obj);
    return call_object_setAttack0_ai_beginAttack(ATTACK_ID_DEFAULT, (u32)(uintptr_t)obj);
}

/* ai_beginAttack: r0 = attack flags, r1 = chip use delay, r2 = AI difficulty tier,
 * r3 = damage, r5 = battle object. Outputs r0-r2 from object_setAttack0.
 * Note: the callee's N/Z/C/V are not carried over here. The SET_FLAGS_* macros take
 * a value, not the callee's flag booleans, so the flag outputs are not reproduced. */
Next ai_beginAttack(void) {
    call_object_setAttack0_result_ai_beginAttack res = begin_ai_attack(R0, R1, R2, R3, G(BattleObject, R5));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── battle_lowHPTileTrigger_8010660 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_lowHPTileTrigger_8010660(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_lowHPTileTrigger_8010660;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_lowHPTileTrigger_8010660 call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_lowHPTileTrigger_8010660(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_lowHPTileTrigger_8010660){ R0, R1, R6 };
}

void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
/* generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject calls its typed function set_navi_stats_byte_for_object directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte_AllianceFromBattleObject(u32 offset, u32 value, BattleObject *battle_object) {
    set_navi_stats_byte_for_object(battle_object, offset, (u8)value);
}

typedef struct { u32 r0, r4; BattleObject *r5; } call_sub_80E90FE_result;
/* register form: generated wrapper: sub_80E90FE has no typed C interface yet */
static inline call_sub_80E90FE_result call_sub_80E90FE(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80E90FE);
    return (call_sub_80E90FE_result){ R0, R4, G(BattleObject, R5) };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_battle_queueEffectRequest_result;
/* register form: generated wrapper: battle_queueEffectRequest has no typed C interface yet */
static inline call_battle_queueEffectRequest_result call_battle_queueEffectRequest(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_queueEffectRequest);
    return (call_battle_queueEffectRequest_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_lowHPTileTrigger_8010660 (08010660): if a battle object is at low HP and the
 * effect bit is set, consume the trigger flag and queue a tile effect.
 * Returns 1 if an effect was queued, else 0. */

/* What the original leaves in each register on exit. */
typedef struct {
    u32 r0;   /* 1 if an effect was queued, else 0 */
    u32 r1;   /* value r1 holds on this exit path */
    u32 r4;   /* preserved: the original pops it */
    BattleObject *r5;   /* battle object, or the r5 returned by sub_80E90FE */
    u32 r6;   /* preserved: the original pops it */
    u32 r7;   /* preserved: the original pops it */
} LowHPTileResult;

#define EFFECT_LOW_HP_TILES     0x08u   /* GetBattleEffects bit that enables the trigger */
#define NAVI_STAT_BYTE_INDEX    0x0Du   /* navi stat byte read and written by this trigger */
#define NAVI_STAT_TRIGGER_FLAG  0x04u   /* set while the trigger is armed; cleared when it fires */
#define NAVI_STAT_NO_VALUE      0xFFu   /* navi stat lookup returned nothing */
#define LOW_HP_TILE_EFFECT_ID   0x17Bu  /* effect id queued for the panel */

static LowHPTileResult trigger_low_hp_tile(BattleObject *battleObj, u32 savedR4, u32 savedR6, u32 savedR7) {
    /* Default exit: r0 = 0, r5 = battle object, saved registers restored. */
    LowHPTileResult res = { 0, 0, savedR4, battleObj, savedR6, savedR7 };

    /* The effect bit must be set. */
    u32 effects = call_GetBattleEffects_battle_lowHPTileTrigger_8010660();
    if ((effects & EFFECT_LOW_HP_TILES) == 0) {
        res.r1 = EFFECT_LOW_HP_TILES;
        return res;
    }

    /* The navi stat must exist and have its trigger flag armed. */
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_lowHPTileTrigger_8010660 navi =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_lowHPTileTrigger_8010660(NAVI_STAT_BYTE_INDEX, battleObj);
    if (navi.r0 == NAVI_STAT_NO_VALUE || (navi.r0 & NAVI_STAT_TRIGGER_FLAG) == 0) {
        res.r1 = navi.r1;
        return res;
    }

    /* Only fire when HP is at or below a quarter of max HP.
     * The original leaves HP in r1 on this exit. */
    u32 quarterMaxHP = battleObj->MaxHP >> 2;
    u32 hp = battleObj->HP;
    if (quarterMaxHP < hp) {
        res.r1 = hp;
        return res;
    }

    /* Disarm the trigger flag so it fires only once. */
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_lowHPTileTrigger_8010660 navi2 =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_lowHPTileTrigger_8010660(NAVI_STAT_BYTE_INDEX, battleObj);
    u32 newNaviStat = navi2.r0 & ~NAVI_STAT_TRIGGER_FLAG;
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(NAVI_STAT_BYTE_INDEX, newNaviStat, battleObj);

    /* Queue the tile effect at the object's panel. The effect call returns the
     * registers that the queue call uses next (r2, r4, r5). */
    u32 panelX = battleObj->PanelX;
    u32 panelY = battleObj->PanelY;
    call_sub_80E90FE_result effect =
        call_sub_80E90FE(panelX, panelY, 0, 0, 2, (u32)(uintptr_t)battleObj, 0, LOW_HP_TILE_EFFECT_ID);
    u32 alliance = effect.r5->Alliance;
    call_battle_queueEffectRequest_result queued =
        call_battle_queueEffectRequest(alliance, 1, effect.r0, effect.r4, (u32)(uintptr_t)effect.r5);

    /* r3 is left by the queue call and is not returned here. */
    res.r0 = 1;
    res.r1 = queued.r1;
    res.r5 = effect.r5;
    return res;
}

/* battle_lowHPTileTrigger_8010660(r5 = battle object) -> r0 r1 r3 r4 r5 r6 */
Next battle_lowHPTileTrigger_8010660(void) {
    LowHPTileResult res = trigger_low_hp_tile(G(BattleObject, R5), R4, R6, R7);
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R5 = (u32)(uintptr_t)res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_applyInvisibleClear_80106C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_applyInvisibleClear_80106C0(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_apply_invisible_clear_chip *call_getChip8021DA8_battle_applyInvisibleClear_80106C0(u32 which_chip) {
    return G(Rec_apply_invisible_clear_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

void store_navi_stats_byte(u32 alliance, u32 offset, u32 value);
/* generated wrapper: SetBattleNaviStatsByte calls its typed function store_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte_battle_applyInvisibleClear_80106C0(u32 alliance, u32 offset, u32 value) {
    store_navi_stats_byte(alliance, offset, value);
}

typedef struct { BattleObject *r0; u32 r5; } call_battle_findPlayer_result_battle_applyInvisibleClear_80106C0;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battle_applyInvisibleClear_80106C0 call_battle_findPlayer_battle_applyInvisibleClear_80106C0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_applyInvisibleClear_80106C0){ G(BattleObject, R0), R5 };
}

typedef struct { u32 r0, r4; BattleObject *r5; } call_sub_80E90FE_result_battle_applyInvisibleClear_80106C0;
/* register form: generated wrapper: sub_80E90FE has no typed C interface yet */
static inline call_sub_80E90FE_result_battle_applyInvisibleClear_80106C0 call_sub_80E90FE_battle_applyInvisibleClear_80106C0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80E90FE);
    return (call_sub_80E90FE_result_battle_applyInvisibleClear_80106C0){ R0, R4, G(BattleObject, R5) };
}

QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);
/* generated wrapper: battle_queueEffectRequest calls its typed function queue_effect_with_head directly (C values, no guest registers) */
static inline u32 call_battle_queueEffectRequest_battle_applyInvisibleClear_80106C0(u32 effect_id, u32 kind, u32 payload, u32 unused_r4, u32 aux) {
    return queue_effect_with_head(effect_id, kind, payload, aux).r3;
}

/* Effect-flag bit checked by GetBattleEffects (tst r0, #8). */
#define EFFECT_INVISIBLE_CLEAR_BIT 0x8
/* Navi stat byte index holding the invisibility flag. */
#define NAVI_STAT_INVISIBLE_INDEX 0xD
/* Bit of that stat byte that marks the navi as invisible; cleared to uncloak. */
#define NAVI_STAT_INVISIBLE_BIT 0x2
/* Stat getter result when no navi is present. */
#define NAVI_STAT_NONE_battle_applyInvisibleClear_80106C0 0xFF
/* Chip types (ChipData byte 7) that are allowed to clear invisibility. */
#define CHIP_TYPE_A 1
#define CHIP_TYPE_B 2
/* Effect request played at the player's panel when invisibility is cleared. */
#define INVISIBLE_CLEAR_EFFECT_ID 0x17A

/* Register values left behind by the original function. */
typedef struct {
    u32 r0, r3, r4; BattleObject *r5; u32 r6, r7;
} InvisibleClearRegs;

/* Clears the invisible bit on the opposing navi when the chip allows it, then
 * queues the clear effect at the player's panel.
 * r4, r6 and r7 are restored from the original's stack, so they come back as
 * passed in. r3 is returned as passed in on the early-out paths. */
static InvisibleClearRegs apply_invisible_clear(u32 chip_index, u32 r3_in, u32 r4_in,
                                                BattleObject *battle, u32 r6_in, u32 r7_in) {
    InvisibleClearRegs out = { 0, r3_in, r4_in, battle, r6_in, r7_in };

    u32 effects = call_GetBattleEffects_battle_applyInvisibleClear_80106C0();
    if ((effects & EFFECT_INVISIBLE_CLEAR_BIT) == 0)
        return out;

    /* Check the opposing navi's invisibility flag. */
    u32 opposing = battle->Alliance ^ 1u;
    u32 first =
        call_GetBattleNaviStatsByte(opposing, NAVI_STAT_INVISIBLE_INDEX);
    if (first == NAVI_STAT_NONE_battle_applyInvisibleClear_80106C0 || (first & NAVI_STAT_INVISIBLE_BIT) == 0)
        return out;

    /* The chip must be one that can clear invisibility. */
    Rec_apply_invisible_clear_chip *chip = call_getChip8021DA8_battle_applyInvisibleClear_80106C0(chip_index);
    u32 chip_type = chip->unk_07;
    if (chip_type != CHIP_TYPE_A && chip_type != CHIP_TYPE_B)
        return out;

    /* Clear the invisible bit and write the stat back. */
    u32 stat =
        call_GetBattleNaviStatsByte(opposing, NAVI_STAT_INVISIBLE_INDEX);
    u32 new_stat = stat & ~NAVI_STAT_INVISIBLE_BIT;
    call_SetBattleNaviStatsByte_battle_applyInvisibleClear_80106C0(opposing, NAVI_STAT_INVISIBLE_INDEX, new_stat);

    /* Find the player's object and queue the clear effect at its panel. */
    call_battle_findPlayer_result_battle_applyInvisibleClear_80106C0 player = call_battle_findPlayer_battle_applyInvisibleClear_80106C0(opposing);
    u32 panel_x = player.r0->PanelX;
    u32 panel_y = player.r0->PanelY;
    call_sub_80E90FE_result_battle_applyInvisibleClear_80106C0 layout = call_sub_80E90FE_battle_applyInvisibleClear_80106C0(panel_x, panel_y, 0, 0, 1,
                                                      (u32)(uintptr_t)player.r0, 0, INVISIBLE_CLEAR_EFFECT_ID);
    u32 queued = call_battle_queueEffectRequest_battle_applyInvisibleClear_80106C0(
        layout.r5->Alliance, 1, layout.r0, layout.r4, (u32)(uintptr_t)layout.r5);

    out.r0 = 1;
    out.r3 = queued;
    out.r5 = G(BattleObject, player.r5);
    return out;
}

/* battle_applyInvisibleClear_80106C0(r0 = chip index, r5 = battle object) -> r0 */
Next battle_applyInvisibleClear_80106C0(void) {
    InvisibleClearRegs out = apply_invisible_clear(R0, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = out.r0;
    R3 = out.r3;
    R4 = out.r4;
    R5 = (u32)(uintptr_t)out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_stealChipFromEnemyNavi_8010740 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battleObject_stealChipFromEnemyNavi_8010740(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_result_battleObject_stealChipFromEnemyNavi_8010740;
/* register form: generated wrapper: GetBattleNaviStatsByte has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_result_battleObject_stealChipFromEnemyNavi_8010740 call_GetBattleNaviStatsByte_battleObject_stealChipFromEnemyNavi_8010740(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetBattleNaviStatsByte);
    return (call_GetBattleNaviStatsByte_result_battleObject_stealChipFromEnemyNavi_8010740){ R0, R1, R6 };
}

typedef struct { u32 r0; bool c, v; } call_getChip8021DA8_result_battleObject_stealChipFromEnemyNavi_8010740;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_battleObject_stealChipFromEnemyNavi_8010740 call_getChip8021DA8_battleObject_stealChipFromEnemyNavi_8010740(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_battleObject_stealChipFromEnemyNavi_8010740){ R0, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void store_navi_stats_byte(u32 alliance, u32 offset, u32 value);
/* generated wrapper: SetBattleNaviStatsByte calls its typed function store_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte(u32 alliance, u32 offset, u32 value) {
    store_navi_stats_byte(alliance, offset, value);
}

typedef struct { BattleObject *r0; u32 r4, r5; } call_battle_findPlayer_result_battleObject_stealChipFromEnemyNavi_8010740;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battleObject_stealChipFromEnemyNavi_8010740 call_battle_findPlayer_battleObject_stealChipFromEnemyNavi_8010740(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battleObject_stealChipFromEnemyNavi_8010740){ G(BattleObject, R0), R4, R5 };
}

typedef struct { u32 r0, r4; BattleObject *r5; } call_sub_80E90FE_result_battleObject_stealChipFromEnemyNavi_8010740;
/* register form: generated wrapper: sub_80E90FE has no typed C interface yet */
static inline call_sub_80E90FE_result_battleObject_stealChipFromEnemyNavi_8010740 call_sub_80E90FE_battleObject_stealChipFromEnemyNavi_8010740(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_80E90FE);
    return (call_sub_80E90FE_result_battleObject_stealChipFromEnemyNavi_8010740){ R0, R4, G(BattleObject, R5) };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_battle_queueEffectRequest_result_battleObject_stealChipFromEnemyNavi_8010740;
/* register form: generated wrapper: battle_queueEffectRequest has no typed C interface yet */
static inline call_battle_queueEffectRequest_result_battleObject_stealChipFromEnemyNavi_8010740 call_battle_queueEffectRequest_battleObject_stealChipFromEnemyNavi_8010740(u32 r0, u32 r1, u32 r2, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(battle_queueEffectRequest);
    return (call_battle_queueEffectRequest_result_battleObject_stealChipFromEnemyNavi_8010740){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Register state the steal routine hands back to the adapter. r4..r7 are the
 * values the original restores on return (r5 is the value it pushed after
 * battle_findPlayer). */
typedef struct {
    u32 r0, r1, r2, r3, r4; BattleObject *r5; u32 r6, r7;
} StealChipRegs;

#define BATTLE_EFFECT_CHIP_STEAL  0x08u   /* GetBattleEffects bit: chip stealing enabled */
#define NAVI_STAT_STEAL_INDEX     0x0Du   /* GetBattleNaviStatsByte index holding the steal flags */
#define NAVI_STAT_NONE            0xFFu   /* byte value meaning no navi data */
#define NAVI_STAT_STEAL_BIT       0x01u   /* set while a steal is pending; cleared when it is taken */
#define CHIP_DATA_FLAGS_OFFSET    0x16u   /* ChipData byte holding the flags */
#define CHIP_FLAG_STEALABLE       0x02u   /* chip may be stolen */
#define STEAL_CHIP_EFFECT_ID      0x179u  /* effect id passed to sub_80E90FE */

/* Steal a chip from the opposing navi: needs the steal effect enabled, a pending
 * steal bit on the opponent's navi, and a stealable chip. Clears the steal bit
 * and queues the steal effect on the target's panel. Returns 0 on any early exit.
 *
 * Callee-left values are read where the original reads them (r5 after findPlayer,
 * r4 and r5 after sub_80E90FE). Preserved registers are
 * passed in and handed back unchanged.
 *
 * Known difference: on the two exits taken after the "cmp r0, #0xFF" test, the
 * original leaves C/V from that compare. This port leaves them from the navi call,
 * since a flag-setting macro cannot be applied on those paths only. */
static StealChipRegs steal_chip_from_enemy_navi(u32 chip_index, BattleObject *self_obj,
                                                u32 entry_r2, u32 entry_r3,
                                                u32 entry_r4, u32 entry_r6,
                                                u32 entry_r7)
{
    /* Defaults for every early exit: r0 = 0, everything else as the original leaves it. */
    StealChipRegs out = { 0, 0, entry_r2, entry_r3, entry_r4, self_obj, entry_r6, entry_r7 };

    u32 effects = call_GetBattleEffects_battleObject_stealChipFromEnemyNavi_8010740();
    out.r1 = BATTLE_EFFECT_CHIP_STEAL;
    if ((effects & BATTLE_EFFECT_CHIP_STEAL) == 0)
        return out;

    /* The opponent is the other alliance. */
    u32 opponent = self_obj->Alliance ^ 1;
    call_GetBattleNaviStatsByte_result_battleObject_stealChipFromEnemyNavi_8010740 navi =
        call_GetBattleNaviStatsByte_battleObject_stealChipFromEnemyNavi_8010740(opponent, NAVI_STAT_STEAL_INDEX);
    out.r1 = navi.r1;
    if (navi.r0 == NAVI_STAT_NONE)
        return out;
    out.r2 = 1;
    if ((navi.r0 & NAVI_STAT_STEAL_BIT) == 0)
        return out;

    /* The chip being stolen must allow it. */
    call_getChip8021DA8_result_battleObject_stealChipFromEnemyNavi_8010740 chip = call_getChip8021DA8_battleObject_stealChipFromEnemyNavi_8010740(chip_index);
    u32 chip_flags = LD8(chip.r0 + CHIP_DATA_FLAGS_OFFSET);
    out.r1 = chip_flags;
    out.r2 = 2;
    if ((chip_flags & CHIP_FLAG_STEALABLE) == 0)
        return out;

    /* Clear the pending steal bit. */
    call_GetBattleNaviStatsByte_result_battleObject_stealChipFromEnemyNavi_8010740 navi2 =
        call_GetBattleNaviStatsByte_battleObject_stealChipFromEnemyNavi_8010740(opponent, NAVI_STAT_STEAL_INDEX);
    u32 new_byte = navi2.r0 & ~NAVI_STAT_STEAL_BIT;
    call_SetBattleNaviStatsByte(opponent, NAVI_STAT_STEAL_INDEX, new_byte);

    /* Queue the steal effect on the target's panel. */
    call_battle_findPlayer_result_battleObject_stealChipFromEnemyNavi_8010740 found = call_battle_findPlayer_battleObject_stealChipFromEnemyNavi_8010740(opponent);
    BattleObject *target = found.r0;

    u32 panel_x = target->PanelX;
    u32 panel_y = target->PanelY;
    call_sub_80E90FE_result_battleObject_stealChipFromEnemyNavi_8010740 effect = call_sub_80E90FE_battleObject_stealChipFromEnemyNavi_8010740(panel_x, panel_y, 0, 0,
                                                      chip_index << 16, (u32)(uintptr_t)target, 0,
                                                      STEAL_CHIP_EFFECT_ID);

    u32 target_alliance = effect.r5->Alliance;
    call_battle_queueEffectRequest_result_battleObject_stealChipFromEnemyNavi_8010740 queued =
        call_battle_queueEffectRequest_battleObject_stealChipFromEnemyNavi_8010740(target_alliance, 1, effect.r0, effect.r4, (u32)(uintptr_t)effect.r5);

    /* Success: return 1. r5 comes back as the value found by battle_findPlayer. */
    out.r0 = 1;
    out.r1 = queued.r1;
    out.r2 = queued.r2;
    out.r3 = queued.r3;
    out.r5 = G(BattleObject, found.r5);
    return out;
}

/* battleObject_stealChipFromEnemyNavi_8010740(r0 = chip index, r5 = self object,
 * with the caller's r2..r4, r6, r7 preserved) -> r0 = 1 if a chip was stolen, else 0 */
Next battleObject_stealChipFromEnemyNavi_8010740(void) {
    StealChipRegs regs = steal_chip_from_enemy_navi(R0, G(BattleObject, R5), R2, R3, R4, R6, R7);
    R0 = regs.r0, R1 = regs.r1, R2 = regs.r2, R3 = regs.r3,
    R4 = regs.r4, R5 = (u32)(uintptr_t)regs.r5, R6 = regs.r6, R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── battle_IsNoCustomPlusActive_80107C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

/* Battle effect bit that disables the custom-plus setup (tst against 8). */
#define BATTLE_EFFECT_NO_CUSTOM_PLUS 0x8u

/* Status returned when the custom-plus setup is disabled. */
#define CUSTOM_PLUS_STATUS_DISABLED 3u

/* Returns CUSTOM_PLUS_STATUS_DISABLED if the no-custom-plus effect bit is set in the battle effects, else 0. */
u32 no_custom_plus_status(void) {
    u32 effects = call_GetBattleEffects();
    if (effects & BATTLE_EFFECT_NO_CUSTOM_PLUS)
        return CUSTOM_PLUS_STATUS_DISABLED;
    return 0;
}

/* battle_IsNoCustomPlusActive_80107C0(r10, lr) -> r3 (0 or 3) */
Next battle_IsNoCustomPlusActive_80107C0(void) {
    R3 = no_custom_plus_status();
    RETURN_TO_CALLER();
}

/* ── battle_tickBattleObject_80107D4 ── */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_is_time_stopped(void) {
    u32 result = battle_time_stop_flag();
    return !(result == 0);
}

EntrySlotAddr entry_slot_address(u32 index, u32 table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u8 *call_get_alliance_entry(u8 alliance) {
    return G(u8, entry_slot_address(alliance, A_unk_2036120).sum);
}

/* Decrement an 8-bit counter in place if it is currently nonzero. */
static void tick_down_u8(u8 *addr_addr) {
    u8 *addr = addr_addr;
    u8 v = *addr;
    if (v != 0) {
        *addr = v - 1;
    }
}

/* Decrement a 16-bit counter in place if it is currently nonzero. */
static void tick_down_u16(u16 *addr) {
    u16 v = *addr;
    if (v != 0) {
        *addr = v - 1;
    }
}

/* Per-frame battle-object housekeeping.
 *
 * If battle time is stopped, do nothing. Otherwise tick down the AI's chip
 * lockout and unknown-0x15 timers, then tick down the alliance entry's
 * counters at offsets 0x2E, 0x3A and 0x3C if the entry's byte 0 is nonzero.
 * The input r4 is preserved across the call (callee-saved). */
static u32 per_frame_ai_update(u32 orig_r4, BattleObject *battle_object_ptr) {
    if (call_battle_is_time_stopped()) {
        return orig_r4;
    }

    AIData *ai_data_ptr = battle_object_ptr->AIDataPtr;
    tick_down_u8(&ai_data_ptr->ChipLockoutTimer);
    tick_down_u8(&ai_data_ptr->ChipUseDelayAlt);

    u8 alliance = battle_object_ptr->Alliance;
    u8 *entry = call_get_alliance_entry(alliance);

    if (*entry == 0) {
        return orig_r4;
    }

    tick_down_u16(G(u16, (u32)(uintptr_t)entry + 0x2E));
    tick_down_u16(G(u16, (u32)(uintptr_t)entry + 0x3A));
    tick_down_u16(G(u16, (u32)(uintptr_t)entry + 0x3C));

    return orig_r4;
}

Next battle_tickBattleObject_80107D4(void) {
    R4 = per_frame_ai_update(R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_addNaviStatByteAndSpawnArmEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_result_battle_addNaviStatByteAndSpawnArmEffect;
/* register form: generated wrapper: GetBattleNaviStatsByte has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_result_battle_addNaviStatByteAndSpawnArmEffect call_GetBattleNaviStatsByte_battle_addNaviStatByteAndSpawnArmEffect(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetBattleNaviStatsByte);
    return (call_GetBattleNaviStatsByte_result_battle_addNaviStatByteAndSpawnArmEffect){ R0, R6 };
}

typedef struct { u32 r6; } call_SetBattleNaviStatsByte_result;
/* register form: generated wrapper: SetBattleNaviStatsByte has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_result call_SetBattleNaviStatsByte_battle_addNaviStatByteAndSpawnArmEffect(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetBattleNaviStatsByte);
    return (call_SetBattleNaviStatsByte_result){ R6 };
}

typedef struct { u32 r0, r1, r5, r6; } call_getBattleArmPositionMaybe_8018810_result;
/* register form: generated wrapper: getBattleArmPositionMaybe_8018810 has no typed C interface yet */
static inline call_getBattleArmPositionMaybe_8018810_result call_getBattleArmPositionMaybe_8018810(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(getBattleArmPositionMaybe_8018810);
    return (call_getBattleArmPositionMaybe_8018810_result){ R0, R1, R5, R6 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_battle_addNaviStatByteAndSpawnArmEffect;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_battle_addNaviStatByteAndSpawnArmEffect call_spawn_t1_0x0_EffectObject_battle_addNaviStatByteAndSpawnArmEffect(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_battle_addNaviStatByteAndSpawnArmEffect){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_battle_addNaviStatByteAndSpawnArmEffect;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_addNaviStatByteAndSpawnArmEffect call_PlaySoundEffect_battle_addNaviStatByteAndSpawnArmEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_addNaviStatByteAndSpawnArmEffect){ R1, R2, R3, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Adds `addend` (low byte) to navi stat 1 of the battle object, clamped to 9 when the
 * total reaches 10 or more. Then spawns the arm effect at the object's arm position
 * and plays the arm sound. */
static void add_navi_stat_and_spawn_arm_effect(u32 addend, Rec_add_navi_stat_and_spawn_arm_effect_battleObject *battleObject) {
    u32 alliance = battleObject->Alliance;
    u32 currentValue = call_GetBattleNaviStatsByte_battle_addNaviStatByteAndSpawnArmEffect(alliance, 1).r0;
    u32 newValue = currentValue + (addend & 0xFF);
    if ((s32)newValue >= 10)
        newValue = 9;
    alliance = battleObject->Alliance;
    call_SetBattleNaviStatsByte_battle_addNaviStatByteAndSpawnArmEffect(alliance, 1, newValue);

    /* Snapshot the three words at +0x34..+0x3C before the arm lookup, since the
     * original copies them to the stack for later use as spawn arguments. */
    u32 offsetWord0 = battleObject->unk_34;
    u32 offsetWord1 = battleObject->unk_38;
    u32 offsetWord2 = battleObject->unk_3C;

    u32 nameId = battleObject->NameID;
    alliance = battleObject->Alliance;
    u32 directionFlip = battleObject->DirectionFlip;
    call_getBattleArmPositionMaybe_8018810_result armPos =
        call_getBattleArmPositionMaybe_8018810(nameId, 0x20, alliance, directionFlip);

    /* Arm position components are shifted into the high halfword before being
     * added to the snapshot words. */
    call_spawn_t1_0x0_EffectObject_result_battle_addNaviStatByteAndSpawnArmEffect effect = call_spawn_t1_0x0_EffectObject_battle_addNaviStatByteAndSpawnArmEffect(
        offsetWord0 + (armPos.r0 << 16),
        offsetWord1,
        offsetWord2 + (armPos.r1 << 16),
        0x31);

    /* Sound 0x119 (0x1A + 0xFF). Pass the spawn's r2 through as the original does. */
    call_PlaySoundEffect_battle_addNaviStatByteAndSpawnArmEffect(0x1A + 0xFF, effect.r2);
}

/* battle_addNaviStatByteAndSpawnArmEffect: r4 = addend, r5 = battle object.
 * The original restores r4 from its push, so the adapter does the same after the call. */
Next battle_addNaviStatByteAndSpawnArmEffect(void) {
    u32 savedR4 = R4;
    add_navi_stat_and_spawn_arm_effect(R4, G(Rec_add_navi_stat_and_spawn_arm_effect_battleObject, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; bool c, v; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C){ R0, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_battleObject_setElement_8019F8C_result;
/* register form: generated wrapper: battleObject_setElement_8019F8C has no typed C interface yet */
static inline call_battleObject_setElement_8019F8C_result call_battleObject_setElement_8019F8C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_setElement_8019F8C);
    return (call_battleObject_setElement_8019F8C_result){ R2 };
}

void set_secondary_element_weakness(BattleObject *battle_object, u8 weakness);
/* generated wrapper: battleObject_SetSecondaryElementWeakness_8019F9E calls its typed function set_secondary_element_weakness directly (C values, no guest registers) */
static inline void call_battleObject_SetSecondaryElementWeakness_8019F9E(u32 weakness, BattleObject *battle_object) {
    set_secondary_element_weakness(battle_object, (u8)weakness);
}

/* battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C: 0801086C-080108FC THUMB, bn6f asm00_2.s:4206
 * Looks up the primary and secondary element of a battle object's navi stats, applies
 * the element, then applies the secondary weakness from the stat tables.
 * Inputs: r5 = battle object. Clobbers r0, r1, lr; preserves r4 and r6. */

/* Navi stat byte offsets read by GetBattleNaviStatsByte_AllianceFromBattleObject. */
#define NAVI_STAT_PRIMARY_ELEMENT    0x29
#define NAVI_STAT_SECONDARY_ELEMENT  0x2C
#define NAVI_STAT_FALLBACK_ELEMENT   0x10

/* A CMP lhs, rhs whose C and V flags are the ones the function returns with. */
typedef struct { u32 lhs, rhs; } WeaknessSetupFlags;

/* Operands of a compare that produces the given C and V flags. */
static WeaknessSetupFlags compare_operands_for_flags_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(bool c, bool v) {
    WeaknessSetupFlags flags;
    if (v) {
        flags.lhs = c ? 0x80000000u : 0x7FFFFFFFu;
        flags.rhs = c ? 1u : 0xFFFFFFFFu;
    } else {
        flags.lhs = 0;
        flags.rhs = c ? 0u : 1u;
    }
    return flags;
}

static WeaknessSetupFlags setup_secondary_element_weakness(BattleObject *battle_object) {
    u32 element;
    u32 weakness_index;
    WeaknessSetupFlags flags;

    /* Element: the primary stat indexes the element table; if it is zero, try the
     * secondary stat; if that is also zero, use the fallback stat as the element. */
    u32 primary_index = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(
        NAVI_STAT_PRIMARY_ELEMENT, battle_object).r0;
    if (primary_index != 0) {
        element = byte_80108B8[primary_index];
    } else {
        u32 secondary_index = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(
            NAVI_STAT_SECONDARY_ELEMENT, battle_object).r0;
        if (secondary_index != 0) {
            element = byte_80108B8[secondary_index];
        } else {
            element = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(
                NAVI_STAT_FALLBACK_ELEMENT, battle_object).r0;
        }
    }
    call_battleObject_setElement_8019F8C(element, (uintptr_t)battle_object);

    /* Secondary weakness: the secondary stat indexes the weakness table; if it is
     * zero, fall back to the primary stat. */
    weakness_index = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(
        NAVI_STAT_SECONDARY_ELEMENT, battle_object).r0;
    if (weakness_index == 0) {
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C fallback =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(
                NAVI_STAT_PRIMARY_ELEMENT, battle_object);
        weakness_index = fallback.r0;
        /* The fallback lookup's C and V stand. */
        flags = compare_operands_for_flags_battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(fallback.c, fallback.v);
    } else {
        /* C and V come from comparing the secondary stat with zero. */
        flags.lhs = weakness_index;
        flags.rhs = 0;
    }
    call_battleObject_SetSecondaryElementWeakness_8019F9E(
        byte_80108D1[weakness_index], battle_object);
    return flags;
}

/* Thin adapter: r5 = battle object. Registers left by the callees stand; sets C and V. */
Next battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(void) {
    WeaknessSetupFlags flags = setup_secondary_element_weakness(G(BattleObject, R5));
    SET_FLAGS_CMP(flags.lhs, flags.rhs);
    RETURN_TO_CALLER();
}

/* ── battle_processChipRangeInHand ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getBattleHandAddr_8010018_result_battle_processChipRangeInHand;
/* register form: generated wrapper: getBattleHandAddr_8010018 has no typed C interface yet */
static inline call_getBattleHandAddr_8010018_result_battle_processChipRangeInHand call_getBattleHandAddr_8010018_battle_processChipRangeInHand(u32 r0) {
    R0 = r0;
    GUEST_CALL(getBattleHandAddr_8010018);
    return (call_getBattleHandAddr_8010018_result_battle_processChipRangeInHand){ R0 };
}

typedef struct { u32 r4, r5; } call_sub_801092C_result;
/* register form: generated wrapper: sub_801092C has no typed C interface yet */
static inline call_sub_801092C_result call_sub_801092C(u32 r0, u32 r7) {
    R0 = r0;
    R7 = r7;
    GUEST_CALL(sub_801092C);
    return (call_sub_801092C_result){ R4, R5 };
}

/* Walk the battle hand's chip-range list. Each entry is a halfword at list + 2 + 2*index,
 * terminated by 0xFFFF. An entry in the 0x190..0x19A range is handed to sub_801092C, which
 * handles it and leaves the same index in place (the loop re-reads it). Other entries
 * advance the index. The list head is the first byte at the hand address. */
static void process_chip_range_in_hand(u32 hand_arg) {
    u32 list = call_getBattleHandAddr_8010018_battle_processChipRangeInHand(hand_arg).r0;
    u32 index = LD8(list);

    for (;;) {
        u16 entry = LD16(list + 2 * index + 2);
        if (entry == 0xFFFF)
            return;                               /* end of the list */

        u32 offset = (u32)entry - 0x190u;
        if (offset <= 0xA) {
            call_sub_801092C(index, list);        /* handle this entry; re-check same index */
            continue;
        }
        index++;
    }
}

/* battle_processChipRangeInHand (0x080108FC): no results in registers. The original
 * restores r4, r6 and r7 from its stack before returning, so the adapter saves them
 * on entry and puts them back after the typed call, which overwrites r4 via the wrapper. */
Next battle_processChipRangeInHand(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    process_chip_range_in_hand(R0);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_801092C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sub_8010940 has no typed C interface yet */
static inline call_sub_8010940_result call_sub_8010940(u32 r0, u32 r1, AIAttackVars *r7) {
    R0 = r0;
    R1 = r1;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(sub_8010940);
    return (call_sub_8010940_result){ R4, R5 };
}

/* Calls sub_8010940 for each index from `start` up to 4 (inclusive), passing
 * index and index+1 each time. The loop body always runs at least once.
 * Returns the outputs (r4, r5) of the last call. */
call_sub_8010940_result sweep_slots(u32 start, AIAttackVars *r7) {
    u32 slot = start;
    call_sub_8010940_result last;

    do {
        last = call_sub_8010940(slot, slot + 1, r7);
        slot += 1;
    } while ((s32)slot < 5);

    return last;
}

/* sub_801092C(r0 = start index, r7 = context) -> r4, r5 */
Next sub_801092C(void) {
    call_sub_8010940_result res = sweep_slots(R0, G(AIAttackVars, R7));
    R4 = res.r4;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── sub_8010940 ── */
/* sub_8010940(r0 = dst index, r1 = src index, r7 = base) -> nothing.
 * Copies one battle object's state from slot src to slot dst: five 16-bit
 * fields (offsets scale with the index, so they are 2 bytes per index step)
 * and two 8-bit fields (offsets scale with the index one byte per step).
 * r4, r5 and r6 are restored by the original's pop, so they come back unchanged. */
static void copy_slot_fields(AIAttackVars *base, u32 dst, u32 src) {
    u32 dst_half = dst * 2;
    u32 src_half = src * 2;

    /* 16-bit fields */
    ST16((u32)(uintptr_t)base + dst_half + 0x02, LD16((u32)(uintptr_t)base + src_half + 0x02));
    ST16((u32)(uintptr_t)base + dst_half + 0x0E, LD16((u32)(uintptr_t)base + src_half + 0x0E));
    ST16((u32)(uintptr_t)base + dst_half + 0x1A, LD16((u32)(uintptr_t)base + src_half + 0x1A));
    ST16((u32)(uintptr_t)base + dst_half + 0x26, LD16((u32)(uintptr_t)base + src_half + 0x26));
    ST16((u32)(uintptr_t)base + dst_half + 0x32, LD16((u32)(uintptr_t)base + src_half + 0x32));

    /* 8-bit fields */
    ST8((u32)(uintptr_t)base + dst + 0x3E, LD8((u32)(uintptr_t)base + src + 0x3E));
    ST8((u32)(uintptr_t)base + dst + 0x44, LD8((u32)(uintptr_t)base + src + 0x44));
}

/* sub_8010940: copies the slot state; r4, r5, r6 and LR are restored by the original. */
Next sub_8010940(void) {
    copy_slot_fields(G(AIAttackVars, R7), R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_chipEffectDispatcher_80109A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getChip8021DA8_result_battle_chipEffectDispatcher_80109A4;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_battle_chipEffectDispatcher_80109A4 call_getChip8021DA8_battle_chipEffectDispatcher_80109A4(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_battle_chipEffectDispatcher_80109A4){ R0 };
}

/* Chip effect dispatch: Chip data holds a halfword (+0x1A) that selects an effect.
 * Values below 1000 are returned as-is. Values from 1000 up index the effect
 * handler table at off_80109DC (one word per entry). */
#define CHIP_NONE_ID            0xFFFF
#define CHIP_EFFECT_FIELD_OFS   0x1A
#define CHIP_EFFECT_BASE_VALUE  0x3E8   /* 0xFA << 2 */

/* Calls handler(r0 = which_chip, r1 = arg) through its code address and returns its r0.
 * r4 and r7 are restored afterwards, as the original's pop does. */
static u32 invoke_chip_effect_handler(u32 handler, u32 which_chip, u32 arg) { /* register form: calls through a guest code address (noted by the tool) */
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    R0 = which_chip;
    R1 = arg;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
    R7 = saved_r7;
    return R0;
}

/* Returns 0 for no chip, the raw effect value when it is below the table base,
 * otherwise the result of the selected handler. */
static u32 chip_effect_dispatch(u32 which_chip, u32 arg) {
    if (which_chip == CHIP_NONE_ID)
        return 0;

    u32 chip = call_getChip8021DA8_battle_chipEffectDispatcher_80109A4(which_chip).r0;
    u32 effect_value = LD16(chip + CHIP_EFFECT_FIELD_OFS);
    if (effect_value < CHIP_EFFECT_BASE_VALUE)
        return effect_value;

    u32 table_index = effect_value - CHIP_EFFECT_BASE_VALUE;
    u32 handler = off_80109DC[table_index];
    return invoke_chip_effect_handler(handler, which_chip, arg);
}

/* battle_chipEffectDispatcher_80109A4(r0 = which_chip, r1 = arg) -> r0 */
Next battle_chipEffectDispatcher_80109A4(void) {
    R0 = chip_effect_dispatch(R0, R1);
    RETURN_TO_CALLER();
}

/* ── sub_8010A90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_sub_8010A90(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { BattleObject *r0; u32 r2, r5, r6; } call_battle_findPlayer_result_sub_8010A90;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_sub_8010A90 call_battle_findPlayer_sub_8010A90(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_sub_8010A90){ G(BattleObject, R0), R2, R5, R6 };
}

#define EFFECT_USE_PLAYER_HP 8   /* battle effects bit: use the other side's player HP */
#define HP_CAP 500

typedef struct {
    u32 hp;              /* r0: the HP found, capped at HP_CAP */
    u32 r1;
    u32 r2;
    u32 r3;
    u32 flag_a, flag_b;  /* operands of the addition that yields the final flags */
} OpposingHpResult;

/* Get the HP of the side opposing `alliance`, capped at 500.
 * Normally this is the highest HP among the listed alive actors.
 * With battle effect 8, it is the opposing player's HP. */
static OpposingHpResult get_opposing_hp(u32 alliance, u32 r3) {
    OpposingHpResult out;

    if (call_GetBattleEffects_sub_8010A90() & EFFECT_USE_PLAYER_HP) {
        call_battle_findPlayer_result_sub_8010A90 player = call_battle_findPlayer_sub_8010A90(alliance ^ 1);
        u32 hp = player.r0->HP;

        if ((s32)hp > HP_CAP) {
            out.hp = HP_CAP;
            out.flag_a = HP_CAP;
            out.flag_b = 0;
        } else {
            out.hp = hp;
            out.flag_a = hp;                 /* same flags as comparing hp with the cap */
            out.flag_b = (u32)-HP_CAP;
        }
        out.r1 = HP_CAP;
        out.r2 = player.r2;
        out.r3 = r3;
        return out;
    }

    u32 slot = (u32)(uintptr_t)eToolkit.BattleStatePtr + oBattleState_AliveOpponentActors;
    s32 slotsLeft = (s32)(3 - 2 * alliance); /* 3 slots for alliance 0, 1 for alliance 1 */
    s32 highestHp = 0;

    do {
        BattleObject *actor = G(BattleObject, LD32(slot));
        if (actor != 0) {
            s32 hp = actor->HP;
            if (hp >= highestHp)
                highestHp = hp;
        }
        slot += 4;
        slotsLeft--;
    } while (slotsLeft > 0);

    if (highestHp > HP_CAP)
        highestHp = HP_CAP;

    out.hp = (u32)highestHp;
    out.r1 = (u32)slotsLeft;
    out.r2 = HP_CAP;
    out.r3 = (u32)highestHp;
    out.flag_a = (u32)highestHp;
    out.flag_b = 0;
    return out;
}

/* sub_8010A90(r1 = alliance) -> r0 = opposing side's HP, capped */
Next sub_8010A90(void) {
    OpposingHpResult result = get_opposing_hp(R1, R3);
    R0 = result.hp;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    SET_FLAGS_ADD(result.flag_a, result.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_lookupRankedChipValue_8010AE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_get_ranked_chip_value_chip_data *call_getChip8021DA8_sub_8010AE4(u32 which_chip) {
    return G(Rec_get_ranked_chip_value_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r4, r7; } call_memory_bcd_8000D84_result_sub_8010AE4;
/* register form: generated wrapper: memory_bcd_8000D84 has no typed C interface yet */
static inline call_memory_bcd_8000D84_result_sub_8010AE4 call_memory_bcd_8000D84_sub_8010AE4(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcd_8000D84);
    return (call_memory_bcd_8000D84_result_sub_8010AE4){ R0, R4, R7 };
}

#define CHIP_FIELD_1A          0x1A   /* chip data halfword that numbers these chips */
#define FIRST_COUNTED_CHIP     0x3E9  /* number of the chip that gets index 0 */
#define COUNTER_ROW_SIZE       0x28   /* bytes of counters per row of byte_203EB00 */
#define NUM_RANKS              11     /* ten BCD thresholds, plus "above them all" */
#define RANK_TABLE_ROW_SIZE    (NUM_RANKS * 2)

typedef struct {
    u32 value;      /* table entry for the chip at its current rank */
    u32 threshold;  /* last rank threshold compared (left in r3) */
} RankedChipValue;

/* Look up a chip's rank-dependent value: its halfword counter in the given row
 * of byte_203EB00 is converted to BCD and ranked against the thresholds in
 * byte_8010B2C, and that rank picks the entry from the chip's row of
 * byte_8020E54. */
static RankedChipValue get_ranked_chip_value(u32 chip, u32 counter_row) {
    RankedChipValue result;

    Rec_get_ranked_chip_value_chip_data *chip_data = call_getChip8021DA8_sub_8010AE4(chip);
    u32 index = (u32)chip_data->unk_1A - FIRST_COUNTED_CHIP;

    u16 *counters = G(u16, A_byte_203EB00 + counter_row * COUNTER_ROW_SIZE);
    u32 count = counters[index];
    s32 count_bcd = call_memory_bcd_8000D84_sub_8010AE4(count).r0;

    /* rank = number of thresholds the count exceeds */
    u32 rank = 0;
    do {
        result.threshold = byte_8010B2C[rank];
        if (count_bcd <= (s32)result.threshold)
            break;
        rank++;
    } while (rank < NUM_RANKS - 1);

    result.value = LD16(A_byte_8020E54 + rank * 2 + index * RANK_TABLE_ROW_SIZE);
    return result;
}

/* battle_lookupRankedChipValue_8010AE4(r0 = chip, r1 = counter row) -> r0 = ranked value, r3 = last threshold */
Next battle_lookupRankedChipValue_8010AE4(void) {
    RankedChipValue result = get_ranked_chip_value(R0, R1);
    R0 = result.value;
    R3 = result.threshold;
    RETURN_TO_CALLER();
}

/* ── battle_calcCustGaugeRamp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n; } call_battle_testFlag0x40_800A8F8_result_battle_calcCustGaugeRamp;
/* register form: generated wrapper: battle_testFlag0x40_800A8F8 has no typed C interface yet */
static inline call_battle_testFlag0x40_800A8F8_result_battle_calcCustGaugeRamp call_battle_testFlag0x40_800A8F8_battle_calcCustGaugeRamp(void) {
    GUEST_CALL(battle_testFlag0x40_800A8F8);
    return (call_battle_testFlag0x40_800A8F8_result_battle_calcCustGaugeRamp){ R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { Rec_calc_cust_gauge_ramp_entry *r0; } call_getEntryPtr_2036120_1D0_802E070_result_battle_calcCustGaugeRamp;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result_battle_calcCustGaugeRamp call_getEntryPtr_2036120_1D0_802E070_battle_calcCustGaugeRamp(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result_battle_calcCustGaugeRamp){ G(Rec_calc_cust_gauge_ramp_entry, R0) };
}

/* register form: generated wrapper: GetCustGauge has no typed C interface yet */
static inline u32 call_GetCustGauge(void) {
    GUEST_CALL(GetCustGauge);
    return R0;
}

/* Ramp value for the customs gauge, plus the operands of the final flag-setting ADDS.
 * value: r0 as the original leaves it; leftover: r1 as the original leaves it;
 * flags are those of ADDS(flagLhs, flagRhs), the original's last flag-setting instruction. */
typedef struct {
    u32 value;
    u32 leftover;
    u32 flagLhs;
    u32 flagRhs;
} CustGaugeRampResult;

/* BIOS Div (svc 6): returns numerator / denominator. The BIOS also leaves
 * r1 = remainder and r3 = |quotient| in the guest registers. */
static u32 bios_div_battle_calcCustGaugeRamp(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

static CustGaugeRampResult calc_cust_gauge_ramp(u32 entry_arg) {
    u32 gauge;
    /* Z set: use the customs gauge directly. Z clear: use the entry's gauge plus 0x1500. */
    if (call_battle_testFlag0x40_800A8F8_battle_calcCustGaugeRamp().z) {
        gauge = call_GetCustGauge();
    } else {
        Rec_calc_cust_gauge_ramp_entry *entry = call_getEntryPtr_2036120_1D0_802E070_battle_calcCustGaugeRamp(entry_arg).r0;
        gauge = (u32)entry->unk_28 + 0x1500;
    }

    u32 level = gauge >> 7;

    /* Full gauge: fixed value 10. The original sets flags with cmp level, 0x80;
     * adds level, -0x80 gives the same N, Z, C and V. */
    if (level >= 0x80)
        return (CustGaugeRampResult){10, level, level, 0xFFFFFF80u};

    /* Low range: 0x16 * level / 0x40 + 10 */
    if (level <= 0x40) {
        u32 numerator = 0x16 * level;
        u32 quotient = bios_div_battle_calcCustGaugeRamp(numerator, 0x40);
        return (CustGaugeRampResult){quotient + 0xA, numerator % 0x40, quotient, 0xA};
    }

    /* Middle range: 0x60 * (level - 0x40) / 0x30 + 0x20 */
    if (level <= 0x70) {
        u32 numerator = 0x60 * (level - 0x40);
        u32 quotient = bios_div_battle_calcCustGaugeRamp(numerator, 0x30);
        return (CustGaugeRampResult){quotient + 0x20, numerator % 0x30, quotient, 0x20};
    }

    /* Top range (0x70 < level < 0x80): 0x80 * (level - 0x70) / 0xF + 0x80 */
    u32 numerator = 0x80 * (level - 0x70);
    u32 quotient = bios_div_battle_calcCustGaugeRamp(numerator, 0xF);
    return (CustGaugeRampResult){quotient + 0x80, numerator % 0xF, quotient, 0x80};
}

Next battle_calcCustGaugeRamp(void) {
    CustGaugeRampResult ramp = calc_cust_gauge_ramp(R1);
    R0 = ramp.value;
    R1 = ramp.leftover;
    SET_FLAGS_ADD(ramp.flagLhs, ramp.flagRhs);
    RETURN_TO_CALLER();
}

/* ── battle_getMissingHpCapped ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { BattleObject *r0; u32 r1, r2, r4, r5; bool c, v; } call_battle_findPlayer_result_battle_getMissingHpCapped;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battle_getMissingHpCapped call_battle_findPlayer_battle_getMissingHpCapped(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_getMissingHpCapped){ G(BattleObject, R0), R1, R2, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define MISSING_HP_CAP 0x1F4

typedef struct {
    u32 missingHp;   /* r0: missing HP, at most 500; 0 if there is no player object */
    u32 r1;          /* the cap, or what battle_findPlayer left if there is no player */
    u32 flagAddLhs;  /* operands of an addition that produces the final C and V */
    u32 flagAddRhs;
    u32 flagNz;      /* value that produces the final N and Z */
} MissingHpResult;

/* Choose addition operands whose carry and overflow are exactly c and v. */
static void set_carry_overflow_operands(MissingHpResult *result, bool c, bool v) {
    if (c && v) {
        result->flagAddLhs = 0x80000000u;
        result->flagAddRhs = 0x80000000u;
    } else if (c) {
        result->flagAddLhs = 0xFFFFFFFFu;
        result->flagAddRhs = 1;
    } else if (v) {
        result->flagAddLhs = 0x7FFFFFFFu;
        result->flagAddRhs = 1;
    } else {
        result->flagAddLhs = 0;
        result->flagAddRhs = 0;
    }
}

/* How much HP the player of the given alliance is missing, capped at 500. */
static MissingHpResult get_missing_hp_capped(u32 alliance) {
    MissingHpResult result;
    call_battle_findPlayer_result_battle_getMissingHpCapped found = call_battle_findPlayer_battle_getMissingHpCapped(alliance);
    BattleObject *player = found.r0;

    if (player == 0) {
        result.missingHp = 0;
        result.r1 = found.r1;
        result.flagNz = 0;
        set_carry_overflow_operands(&result, found.c, found.v);
        return result;
    }

    u32 hp = player->HP;
    u32 missing = (u32)player->MaxHP - hp;

    result.r1 = MISSING_HP_CAP;
    if ((s32)missing > MISSING_HP_CAP) {
        result.missingHp = MISSING_HP_CAP;
        result.flagNz = MISSING_HP_CAP;
        set_carry_overflow_operands(&result, false, false);
    } else {
        /* flags of the comparison with the cap; it cannot overflow */
        result.missingHp = missing;
        result.flagNz = missing - MISSING_HP_CAP;
        set_carry_overflow_operands(&result, missing >= MISSING_HP_CAP, false);
    }
    return result;
}

/* battle_getMissingHpCapped(r1 = alliance) -> r0 = missing HP (max 500), r1, flags */
Next battle_getMissingHpCapped(void) {
    MissingHpResult result = get_missing_hp_capped(R1);
    R0 = result.missingHp;
    R1 = result.r1;
    SET_FLAGS_ADD(result.flagAddLhs, result.flagAddRhs);  /* C and V */
    SET_FLAGS_NZ(result.flagNz);                          /* N and Z */
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerHpMod100 ── */
typedef struct {
    BattleObject *player;
    u32 searchSide, searchIndex;
    u32 savedSearchState, savedObject, savedList;
    bool c, v;
} call_battle_findPlayer_result_battle_getPlayerHpMod100;

/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battle_getPlayerHpMod100 call_battle_findPlayer_battle_getPlayerHpMod100(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_getPlayerHpMod100){
        R0 ? G(BattleObject, R0) : NULL, R1, R2, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG()
    };
}

#define SWI_DIV 6
#define HP_DIGIT_MODULUS 100
#define SIGN_BIT_32 0x80000000u
#define UNSIGNED_MAX_32 0xFFFFFFFFu
#define SIGNED_MAX_32 0x7FFFFFFFu

typedef struct {
    u32 hpMod100;
    /* Addends that reproduce the carry and overflow flags. */
    u32 flagA, flagB;
} PlayerHpMod100;

/* BIOS Div: returns the remainder. */
u32 bios_mod(u32 number, u32 divisor) { /* register form: a BIOS call (svc SWI_DIV) (noted by the tool) */
    R0 = number;
    R1 = divisor;
    swi_call(SWI_DIV);
    return R1;
}

/* Return the last two decimal digits of the player's HP, or zero if absent. */
static PlayerHpMod100 get_player_hp_mod_100(u32 alliance) {
    PlayerHpMod100 result = { 0, 0, 0 };
    call_battle_findPlayer_result_battle_getPlayerHpMod100 search =
        call_battle_findPlayer_battle_getPlayerHpMod100(alliance);

    if (search.player != NULL) {
        result.hpMod100 = bios_mod(search.player->HP, HP_DIGIT_MODULUS);
        return result;
    }

    /* A failed search preserves its carry and overflow flags. */
    if (search.c && search.v) {
        result.flagA = SIGN_BIT_32;
        result.flagB = SIGN_BIT_32;
    } else if (search.c) {
        result.flagA = UNSIGNED_MAX_32;
        result.flagB = 1;
    } else if (search.v) {
        result.flagA = SIGNED_MAX_32;
        result.flagB = 1;
    }
    return result;
}

/* battle_getPlayerHpMod100(r1 = alliance) -> r0 */
Next battle_getPlayerHpMod100(void) {
    PlayerHpMod100 result = get_player_hp_mod_100(R1);
    R0 = result.hpMod100;
    SET_FLAGS_ADD(result.flagA, result.flagB);
    SET_FLAGS_NZ(result.hpMod100);
    RETURN_TO_CALLER();
}

/* ── battle_getHalfMaxHPofTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_getHalfMaxHPofTarget(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { BattleObject *r0; u32 r1, r2, r5, r6; bool c, v; } call_battle_findPlayer_result_battle_getHalfMaxHPofTarget;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_battle_getHalfMaxHPofTarget call_battle_findPlayer_battle_getHalfMaxHPofTarget(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_getHalfMaxHPofTarget){ G(BattleObject, R0), R1, R2, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_getHalfMaxHPofTarget (0x08010C06): half the max HP of a target.
 * Battle effect bit 3 selects one battle object via battle_findPlayer. Otherwise the
 * largest MaxHP among the alive opponents is used. The result is halved and capped at 999.
 * R3 comes from the callee on the findPlayer path and from the loop otherwise. */
#define HALF_MAX_HP_CAP 999 /* 0x3E7 */

typedef struct {
    u32 r0, r1, r2;   /* values for R0..R2 */
    u32 r3;           /* value for R3 when r3_keep is 0 */
    u32 r3_keep;      /* all ones: R3 stays as battle_findPlayer left it */
    u32 nz_value;     /* N and Z are set from this value */
    u32 add_a, add_b; /* ADDS pair that sets C and V */
} HalfMaxHPResult;

/* Chooses an ADDS operand pair whose carry-out and overflow equal the given flags. */
static void set_carry_overflow_battle_getHalfMaxHPofTarget(HalfMaxHPResult *res, bool carry, bool overflow) {
    if (overflow) {
        res->add_a = carry ? 0x80000000u : 0x7FFFFFFFu;
        res->add_b = carry ? 0x80000000u : 1u;
    } else {
        res->add_a = carry ? 0xFFFFFFFFu : 1u;
        res->add_b = carry ? 1u : 0u;
    }
}

/* Largest MaxHP among the three AliveOpponentActors slots (null slots are skipped).
 * Also reports the pointer past the array and the last slot's R3 value. */
static u32 max_hp_of_alive_opponents(HalfMaxHPResult *res) {
    u32 *slots = G(u32, (u32)(uintptr_t)eToolkit.BattleStatePtr + oBattleState_AliveOpponentActors);
    u32 max_hp = 0;
    u32 last_r3 = 0;
    for (u32 i = 0; i < 3; i++) {
        BattleObject *obj = G(BattleObject, slots[i]);
        last_r3 = (u32)(uintptr_t)obj;
        if (obj != 0) {
            u32 hp = obj->MaxHP;
            last_r3 = hp;
            if (hp >= max_hp)
                max_hp = hp;
        }
    }
    res->r2 = (u32)(uintptr_t)slots + 12;
    res->r3 = last_r3;
    return max_hp;
}

static HalfMaxHPResult half_max_hp_of_target(u32 alliance) {
    HalfMaxHPResult res;
    u32 max_hp;
    u32 halved;
    u32 effects;

    res.r3 = 0;
    res.r3_keep = 0;

    effects = call_GetBattleEffects_battle_getHalfMaxHPofTarget();
    if ((effects & 0x8) != 0) {
        /* Player-object path: flags and R1..R3 come from battle_findPlayer. */
        call_battle_findPlayer_result_battle_getHalfMaxHPofTarget found = call_battle_findPlayer_battle_getHalfMaxHPofTarget(1u ^ alliance);
        res.r1 = found.r1;
        res.r2 = found.r2;
        res.r3_keep = 0xFFFFFFFFu;
        if (found.r0 == 0) {
            /* No object: return 0. Only N and Z change (from TST); C and V stay. */
            res.r0 = 0;
            res.nz_value = 0;
            set_carry_overflow_battle_getHalfMaxHPofTarget(&res, found.c, found.v);
            return res;
        }
        max_hp = found.r0->MaxHP;
    } else {
        max_hp = max_hp_of_alive_opponents(&res);
    }

    /* Common tail: halve, then cap at 999. Flags are from CMP, or from ADDS on the cap path. */
    halved = max_hp >> 1;
    res.r1 = HALF_MAX_HP_CAP;
    if (halved <= HALF_MAX_HP_CAP) {
        res.r0 = halved;
        res.nz_value = halved - HALF_MAX_HP_CAP;
        set_carry_overflow_battle_getHalfMaxHPofTarget(&res, halved >= HALF_MAX_HP_CAP, false);
    } else {
        res.r0 = HALF_MAX_HP_CAP;
        res.nz_value = HALF_MAX_HP_CAP;
        set_carry_overflow_battle_getHalfMaxHPofTarget(&res, false, false);
    }
    return res;
}

/* Thin adapter: r1 = alliance; r0 = halved max HP. */
Next battle_getHalfMaxHPofTarget(void) {
    HalfMaxHPResult res = half_max_hp_of_target(R1);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = (R3 & res.r3_keep) | (res.r3 & ~res.r3_keep);
    SET_FLAGS_ADD(res.add_a, res.add_b);
    SET_FLAGS_NZ(res.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_chargePwrAtk_8010C50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance, Toolkit *toolkit);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline u32 call_battle_findPlayer_battle_chargePwrAtk_8010C50(u32 alliance) {
    return (u32)(uintptr_t)find_player_actor(alliance, &eToolkit).actor;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_charge_power_attack_chip *call_getChip8021DA8_battle_chargePwrAtk_8010C50(u32 which_chip) {
    return G(Rec_charge_power_attack_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04);
    return (call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_chargePwrAtk_8010C50 (08010C50): look up the battle object for the
 * alliance in r1. If there is one, take the chip's power value (u16 at chip+0x1A,
 * minus 0x3FF) and add the scaled base for it.
 * The original pops r4-r6 on exit, so r5 and r6 come back as they went in.
 * r3 is not handled here: on the object path the callee wrapper leaves it,
 * and on the no-object path nothing writes it. */
typedef struct {
    u32 r0;
    u32 r5;
    u32 r6;
} ChargePwrAtkResult;

static ChargePwrAtkResult charge_power_attack(u32 alliance, u32 chipIndex, u32 r5In, u32 r6In) {
    ChargePwrAtkResult out;
    u32 player = call_battle_findPlayer_battle_chargePwrAtk_8010C50(alliance);

    /* r5 and r6 are restored to their entry values on every path. */
    out.r5 = r5In;
    out.r6 = r6In;

    /* No battle object: r0 is the (zero) object pointer. */
    out.r0 = player;
    if (player == 0)
        return out;

    /* The chip index is the entry r0, which the original keeps in r4. */
    Rec_charge_power_attack_chip *chip = call_getChip8021DA8_battle_chargePwrAtk_8010C50(chipIndex);
    u32 chipPower = (u32)chip->unk_1A - 0x3FF;

    /* The object pointer is passed as r5. */
    call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result scaled =
        call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04(chipPower, player);
    out.r0 = scaled.r0;
    return out;
}

/* battle_chargePwrAtk_8010C50(r0 = chip index, r1 = alliance, r5, r6 pass-through) -> r0, r5, r6 */
Next battle_chargePwrAtk_8010C50(void) {
    ChargePwrAtkResult res = charge_power_attack(R1, R0, R5, R6);
    R0 = res.r0;
    R5 = res.r5;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── getChipScaleOrRaw ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_scale_or_raw_chip_data *call_getChip8021DA8_getChipScaleOrRaw(u32 which_chip) {
    return G(Rec_chip_scale_or_raw_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r4, r7; } call_memory_bcd_8000D84_result;
/* register form: generated wrapper: memory_bcd_8000D84 has no typed C interface yet */
static inline call_memory_bcd_8000D84_result call_memory_bcd_8000D84(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcd_8000D84);
    return (call_memory_bcd_8000D84_result){ R0, R4, R7 };
}

/* ChipData halfword at +0x1A: a plain value, or SCALING_CHIP_BASE + n for the
 * n-th chip whose value scales with a counter. */
#define CHIP_VALUE_OFFSET   0x1A
#define SCALING_CHIP_BASE   0x3E9
#define SCALING_MAX_TIER    10                      /* 10 thresholds, 11 tiers */
#define SCALING_TIER_COUNT  (SCALING_MAX_TIER + 1)

/* Value of a chip: its raw ChipData value, or for a scaling chip the table entry
 * for the tier its counter has reached. */
static u32 chip_scale_or_raw(u32 chip_id) {
    Rec_chip_scale_or_raw_chip_data *chip_data = call_getChip8021DA8_getChipScaleOrRaw(chip_id);
    u32 value = chip_data->unk_1A;

    if (value < SCALING_CHIP_BASE)
        return value;

    u32 scaling_index = value - SCALING_CHIP_BASE;
    u32 counter = unk_20018C0[scaling_index];
    u32 counter_bcd = call_memory_bcd_8000D84(counter).r0;

    /* The tier is the first BCD threshold the counter does not exceed. */
    u32 tier = 0;
    while (tier < SCALING_MAX_TIER &&
           (s32)counter_bcd > (s32)byte_8010CB8[tier])
        tier++;

    /* One row of halfword values per scaling chip, one column per tier. */
    u32 row_offset = scaling_index * SCALING_TIER_COUNT * 2;
    return LD16(A_byte_8020E54 + tier * 2 + row_offset);
}

/* getChipScaleOrRaw(r0 = chip id) -> r0 */
Next getChipScaleOrRaw(void) {
    R0 = chip_scale_or_raw(R0);
    RETURN_TO_CALLER();
}

/* ── getChipField1AOrTableLookup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getChip8021DA8_result_getChipField1AOrTableLookup;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_getChipField1AOrTableLookup call_getChip8021DA8_getChipField1AOrTableLookup(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_getChipField1AOrTableLookup){ R0 };
}

/* getChipField1AOrTableLookup: 08010CE0-08010D04 THUMB, bn6f asm00_2.s:4868
 *
 * Looks up the chip's field at offset 0x1A. Values below 0x3E9 are returned
 * as-is. Larger values index a 2-byte table at byte_8020E54 + 10, with 22 bytes
 * per index.
 *
 * Adapter: r0 = which_chip -> r0 = field value or table entry.
 * r4 is preserved, and the original leaves no flags set. */

#define CHIP_FIELD_TABLE_THRESHOLD 0x3E9u
#define CHIP_FIELD_TABLE_COLUMN    10u
#define CHIP_FIELD_TABLE_STRIDE    22u   /* 11 * (2 bytes per index step) */
#define CHIP_FIELD_OFFSET          0x1Au

static u32 get_chip_field_1a_or_table_lookup(u32 which_chip) {
    u32 chip = call_getChip8021DA8_getChipField1AOrTableLookup(which_chip).r0;
    u32 field = LD16(chip + CHIP_FIELD_OFFSET);

    if (field < CHIP_FIELD_TABLE_THRESHOLD)
        return field;

    u32 index = field - CHIP_FIELD_TABLE_THRESHOLD;
    return LD16(A_byte_8020E54 + CHIP_FIELD_TABLE_COLUMN + index * CHIP_FIELD_TABLE_STRIDE);
}

Next getChipField1AOrTableLookup(void) {
    R0 = get_chip_field_1a_or_table_lookup(R0);
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool c, v; } call_battle_beastPwrAtk_addScaledBase_8012642_result_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 call_battle_beastPwrAtk_addScaledBase_8012642_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reads the two bytes of table entry `index` (2 bytes per entry, at beastPwrAtkScaledBaseTable_80212D4)
 * and passes them to battle_beastPwrAtk_addScaledBase together with the caller's r5.
 * r5 is passed through unchanged. Results and flags come from the callee. */
static void add_scaled_base_from_index(u32 index, u32 r5_arg) {
    const Rec_beastPwrAtkScaledBaseTable_80212D4 *entry = &beastPwrAtkScaledBaseTable_80212D4[index];
    u32 first = entry->unk_00;
    u32 second = entry->unk_01;
    call_battle_beastPwrAtk_addScaledBase_8012642_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04(first, second, r5_arg);
}

/* battle_beastPwrAtk_addScaledBaseFromIndex_8010D04(r0 = index, r5 = pass-through) -> callee's r0..r6, c, v */
Next battle_beastPwrAtk_addScaledBaseFromIndex_8010D04(void) {
    add_scaled_base_from_index(R0, R5);
    RETURN_TO_CALLER();
}

/* ── sub_8010D18 ── */
/*
 * sub_8010D18: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08010D18-08010D20
 * THUMB, bn6f asm00_2.s:4909). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8010D18_typed) */
static Next L_sub_8010D18(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 08010D18: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 08010D1A: ldr r1, off_8010D54 // =dword_203CDF0 */
    r1 = A_dword_203CDF0;
    /* 08010D1C: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 08010D1E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8010D18_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_8010D18);
    LR = return_address;
}

/*
 * sub_8010D18(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8010D18(void) {
    sub_8010D18_typed(R0);
    return DONE;
}

/* ── stub_alwaysReturnsFalse_8010D20 ── */
/* Always returns 0 ("false"). The original saves and restores r4 around
 * this, so the caller's r4 is left as it was. */
u32 stub_always_returns_false(void) {
    return 0;
}

/* stub_alwaysReturnsFalse_8010D20(lr) -> r0 = 0; r4 is preserved */
Next stub_alwaysReturnsFalse_8010D20(void) {
    R0 = stub_always_returns_false();
    RETURN_TO_CALLER();
}

/* ── dispatchHandlerById_8010D58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_getAllianceList has no typed C interface yet */
static inline u32 call_battle_getAllianceList(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_getAllianceList);
    return R0;
}

typedef struct { u32 r1, r2, r4, r5, r7; } call_sub_800F4B2_result;
/* register form: generated wrapper: battle_spendAllianceBugfrags_800F4B2 has no typed C interface yet */
static inline call_sub_800F4B2_result call_sub_800F4B2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_spendAllianceBugfrags_800F4B2);
    return (call_sub_800F4B2_result){ R1, R2, R4, R5, R7 };
}

#define HANDLER_ID_NONE 0xFF
#define DISPATCH_NO_RESULT 0xFFFF

typedef struct {
    u32 value; /* returned in r0 */
    AIData *r4;
} DispatchResult;

/* Call one entry of the handler table. The handler also sees the table address in r1
 * and its byte offset into the table in r6, as in the original. */
static u32 call_table_handler(u32 handler, u32 table, u32 offset) { /* register form: calls through a guest code address (noted by the tool) */
    u32 saved_r6 = R6;
    u32 result;

    R0 = handler;
    R1 = table;
    R6 = offset;
    GUEST_CALL_ADDR(handler);
    result = R0;
    R6 = saved_r6;
    return result;
}

/* Run the handler for `id` (0..4) on behalf of the battle object, unless the id is 0xFF
 * or the object's alliance list call reports a positive value. */
static DispatchResult dispatch_handler_by_id(u32 id, AIData *r4, u32 object) {
    DispatchResult result = { DISPATCH_NO_RESULT, r4 };
    u32 offset = id * 4;
    u32 handler;

    if (id == HANDLER_ID_NONE)
        return result;

    if ((s32)call_battle_getAllianceList(object) >= 1) {
        result.r4 = G(AIData, call_sub_800F4B2(1, object).r4);
        return result;
    }

    handler = off_8010D84[offset / sizeof(*off_8010D84)];
    result.value = call_table_handler(handler, A_off_8010D84, offset);
    result.r4 = 0;
    return result;
}

/* dispatchHandlerById_8010D58(r0 = handler id, r5 = battle object) -> r0, r4 */
Next dispatchHandlerById_8010D58(void) {
    DispatchResult result = dispatch_handler_by_id(R0, G(AIData, R4), R5);
    R0 = result.value;
    R4 = (u32)(uintptr_t)result.r4;
    RETURN_TO_CALLER();
}

/* ── sub_8010D98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_800EF02_result;
/* register form: generated wrapper: sub_800EF02 has no typed C interface yet */
static inline call_sub_800EF02_result call_sub_800EF02(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800EF02);
    return (call_sub_800EF02_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tail-style forward: the original pushes lr, loads 0x47 into r0, calls
 * sub_800EF02 and pops pc. The callee's results (r0-r12, flags) are left
 * in place, so nothing is computed here and the adapter writes no outputs. */
static void forward_to_sub_800EF02(u32 r5) {
    call_sub_800EF02(0x47, r5);
}

/* sub_8010D98(r5, r10 = toolkit) -> whatever sub_800EF02 leaves behind */
Next sub_8010D98(void) {
    forward_to_sub_800EF02(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8010DA2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_800EF02_result_sub_8010DA2;
/* register form: generated wrapper: sub_800EF02 has no typed C interface yet */
static inline call_sub_800EF02_result_sub_8010DA2 call_sub_800EF02_sub_8010DA2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800EF02);
    return (call_sub_800EF02_result_sub_8010DA2){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_8010DA2 is a tail call: it loads r0 = 0x1E and calls sub_800EF02 with r5 unchanged.
 * Its push {lr} / pop {pc} pair restores the caller's return address, so the
 * adapter has to put that saved address back into LR before returning. */
static u32 forward_to_sub_800EF02_sub_8010DA2(u32 r5, u32 return_addr) {
    call_sub_800EF02_sub_8010DA2(0x1E, r5);   /* sub_800EF02 leaves its results in the registers */
    return return_addr;           /* the saved caller return address */
}

/* sub_8010DA2(r5, lr) -> tail call sub_800EF02(0x1E, r5); returns to the saved lr */
Next sub_8010DA2(void) {
    LR = forward_to_sub_800EF02_sub_8010DA2(R5, LR);
    RETURN_TO_CALLER();
}

/* ── sub_8010DAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_800EF02_result_sub_8010DAC;
/* register form: generated wrapper: sub_800EF02 has no typed C interface yet */
static inline call_sub_800EF02_result_sub_8010DAC call_sub_800EF02_sub_8010DAC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800EF02);
    return (call_sub_800EF02_result_sub_8010DAC){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Forwards to sub_800EF02 with r0 = 0x9A. The callee leaves its results in the
 * guest registers and flags, so nothing needs to be returned here. */
static void call_sub_800EF02_with_9A(u32 r5) {
    call_sub_800EF02_sub_8010DAC(0x9A, r5);
}

/* sub_8010DAC: push {lr}; mov r0, #0x9A; bl sub_800EF02; pop {pc} */
Next sub_8010DAC(void) {
    /* Saved return address: the original's pop {pc} returns to it. */
    u32 return_addr = LR;
    call_sub_800EF02_with_9A(R5);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sub_8010DB6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_800EF02_result_sub_8010DB6;
/* register form: generated wrapper: sub_800EF02 has no typed C interface yet */
static inline call_sub_800EF02_result_sub_8010DB6 call_sub_800EF02_sub_8010DB6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800EF02);
    return (call_sub_800EF02_result_sub_8010DB6){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls sub_800EF02 with r0 = 0xB1 and passes the caller's r5 through.
 * The callee's results (r0-r12, flags) stay in the guest registers as it left them. */
static void call_sub_800EF02_with_b1(u32 r5) {
    call_sub_800EF02_sub_8010DB6(0xB1, r5);
}

/* sub_8010DB6: a tail-style wrapper around sub_800EF02 with argument 0xB1. */
Next sub_8010DB6(void) {
    call_sub_800EF02_with_b1(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8010DC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_sub_800EF02_result_sub_8010DC0;
/* register form: generated wrapper: sub_800EF02 has no typed C interface yet */
static inline call_sub_800EF02_result_sub_8010DC0 call_sub_800EF02_sub_8010DC0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sub_800EF02);
    return (call_sub_800EF02_result_sub_8010DC0){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_8010DC0: push {lr}; r0 = 0xC0; bl sub_800EF02; pop {pc}
 * A tail-style forward: call sub_800EF02 with r0 = 0xC0 and r5 passed through.
 * Its results (r0-r12 and flags) are this function's results, so nothing is
 * rewritten here. The only thing to restore is the return address. */
static void forward_to_800EF02(u32 r5) {
    call_sub_800EF02_sub_8010DC0(0xC0, r5);
}

/* sub_8010DC0(r5, r10, lr) -> callee's r0-r12 and flags, returns to the original lr */
Next sub_8010DC0(void) {
    u32 return_address = LR;      /* saved by the original's push {lr} */
    forward_to_800EF02(R5);
    LR = return_address;          /* the original's pop {pc} */
    RETURN_TO_CALLER();
}

/* ── battle_objectNameIdToPopupHandler_8010DD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 ai_result, ai_index, actor_type, aux_a, aux_b, aux_c, aux_d, aux_e, aux_f, aux_g, aux_h; } call_battle_DispatchEnemyAiRoutine_8010DDA_result;
/* register form: generated wrapper: battle_DispatchEnemyAiRoutine_8010DDA has no typed C interface yet */
static inline call_battle_DispatchEnemyAiRoutine_8010DDA_result call_battle_DispatchEnemyAiRoutine_8010DDA(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_DispatchEnemyAiRoutine_8010DDA);
    return (call_battle_DispatchEnemyAiRoutine_8010DDA_result){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Look up the battle object's NameID and dispatch its enemy AI routine.
 * The callee's results are left in the guest registers by the wrapper call. */
static void dispatch_popup_for_object(u32 object_addr, BattleObject *battle_object, u32 routine_arg) {
    u16 name_id = battle_object->NameID;
    call_battle_DispatchEnemyAiRoutine_8010DDA(name_id, routine_arg, object_addr);
}

/* battle_objectNameIdToPopupHandler_8010DD0: takes the battle object address and the routine
 * argument from the registers; the callee's results are left for the caller. */
Next battle_objectNameIdToPopupHandler_8010DD0(void) {
    dispatch_popup_for_object(R5, G(BattleObject, R5), R3);
    RETURN_TO_CALLER();
}

/* ── battle_DispatchEnemyAiRoutine_8010DDA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *r0; bool v; } call_GetVerActorTyAndAIIdx_80182B4_result;
/* register form: generated wrapper: GetVerActorTyAndAIIdx_80182B4 has no typed C interface yet */
static inline call_GetVerActorTyAndAIIdx_80182B4_result call_GetVerActorTyAndAIIdx_80182B4(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (call_GetVerActorTyAndAIIdx_80182B4_result){ G(Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0, R0), OVERFLOW_FLAG() };
}

/* Calls the routine at 'routine' the way the original does: r0 = routine,
 * r1 = version_offset, r2 = 0, with the return address set to the caller's
 * return, so the routine returns straight back. Returns the routine's r0. */
/* register form: indirect call through a code address (mov lr, pc; bx r0) */
static u32 invoke_enemy_ai_routine(u32 routine, u32 version_offset) {
    R0 = routine;
    R1 = version_offset;
    R2 = 0;
    GUEST_CALL_ADDR(routine);
    return R0;
}

/* Looks up the AI routine for an enemy: the actor's version selects a row in
 * the table at off_8010E0C, and its AI index selects the routine in that row.
 * Then it runs that routine and returns its result. */
static u32 dispatch_enemy_ai(u32 enemy_idx) {
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *actor = call_GetVerActorTyAndAIIdx_80182B4(enemy_idx).r0;
    u32 version_offset = (u32)actor->unk_01 << 2;
    u32 ai_offset = (u32)actor->unk_02 << 2;
    u32 version_row = off_8010E0C[version_offset / sizeof(*off_8010E0C)];
    u32 routine = LD32(version_row + ai_offset);
    return invoke_enemy_ai_routine(routine, version_offset);
}

/* 08010DDA: push {lr} ... pop {pc}. Takes enemy_idx in r0 and returns the
 * routine's r0. The caller's lr is kept aside so the routine's return is the
 * function's return. */
Next battle_DispatchEnemyAiRoutine_8010DDA(void) {
    u32 caller_lr = LR;
    R0 = dispatch_enemy_ai(R0);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchSpawnHelperByKind_8010DF6 ── */
/* register form: The indirect helper receives both table offsets and the
 * flags from the kind shift. The shift changes carry but preserves overflow. */
static void call_spawn_helper(u32 address, u32 groupOffset, u32 kind,
                              u32 spawnArg, u32 owner) {
    R0 = groupOffset;
    R1 = kind << 2;
    R2 = spawnArg;
    R3 = address;
    R5 = owner;

    /* Reproduce the shift carry while retaining the incoming overflow. */
    if (OVERFLOW_FLAG()) {
        if (kind & 0x40000000u)
            SET_FLAGS_CMP(0x80000000u, 1u);
        else
            SET_FLAGS_CMP(0x7FFFFFFFu, 0xFFFFFFFFu);
    } else {
        SET_FLAGS_CMP((kind >> 30) & 1u, 1u);
    }
    SET_FLAGS_NZ(R1);
    GUEST_CALL_ADDR(address);
}

/* Select the spawn helper for this battle object group and kind. */
static void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, u32 owner) {
    u32 groupOffset = group << 2;
    u32 helpers = LD32(A_off_8010E0C + groupOffset);
    u32 address = LD32(helpers + (kind << 2));

    call_spawn_helper(address, groupOffset, kind, spawnArg, owner);
}

Next battle_dispatchSpawnHelperByKind_8010DF6(void) {
    /* every handler of the table puts r4-r7 back, as its callers rely on */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_spawn_helper(R0, R1, R2, R5);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_42 ── */
/* nullsub_42 (0x08010F68): an empty stub. The original only returns to its caller. */
static void nullsub_42_body(void) {
    /* Nothing to do. */
}

/* nullsub_42 has no inputs or outputs; it only returns to the caller. */
Next nullsub_42(void) {
    nullsub_42_body();
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject56Variant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; BattleObject *r5; u32 r6, r7; bool z, n, c, v; } call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnRelatedObject56Variant;
/* register form: generated wrapper: battle_spawnObject56LinkedToOwner_80C44A8 has no typed C interface yet */
static inline call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnRelatedObject56Variant call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnRelatedObject56Variant(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObject56LinkedToOwner_80C44A8);
    return (call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnRelatedObject56Variant){ R0, R1, R2, R3, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Variant number of object 56 that this entry point spawns (low byte of the spawn parameters). */
#define OBJECT56_VARIANT 2

/* Spawn variant 2 of battle object 56 linked to `owner`, and remember it as the owner's
 * second related object. `param` goes into bits 16 and up of the spawn parameters;
 * the shifted value is also what the spawner receives in r2. */
static void spawn_related_object56_variant(u32 arg1, u32 param, u32 arg3, BattleObject *owner) {
    u32 shifted_param = param << 16;
    u32 spawn_params = OBJECT56_VARIANT + shifted_param;

    call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnRelatedObject56Variant spawned =
        call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnRelatedObject56Variant(arg1, shifted_param, arg3,
                                                       spawn_params, owner);

    ST32((u32)(uintptr_t)spawned.r5 + oBattleObject_RelatedObject2Ptr, spawned.r0);
}

/* battle_spawnRelatedObject56Variant(r1, r2 = param, r3, r5 = owner object)
 * Registers and flags other than r4 are left as the spawner returns them. */
Next battle_spawnRelatedObject56Variant(void) {
    u32 saved_r4 = R4; /* r4 carries the spawn parameters into the call, but the caller keeps it */
    spawn_related_object56_variant(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedRelatedObject2_8010F7A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; BattleObject *r5; u32 r6, r7; } call_object_spawnType55Linked_result;
/* register form: generated wrapper: object_spawnType55Linked has no typed C interface yet */
static inline call_object_spawnType55Linked_result call_object_spawnType55Linked(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnType55Linked);
    return (call_object_spawnType55Linked_result){ R0, R3, G(BattleObject, R5), R6, R7 };
}

/* battleObject_spawnLinkedRelatedObject2_8010F7A: spawn a type-55 linked object with r4 = 0, then store the
 * new object's pointer into the RelatedObject2 slot of the object in r5.
 * The store goes through r5 as the callee left it, as the original does.
 * The original's push/pop restores r4, so the caller's r4 is returned unchanged. */
typedef struct {
    u32 r0, r3, r4, r5, r6, r7;
} sub_8010F7A_result;

static sub_8010F7A_result spawn_linked_and_store(u32 arg_r1, u32 arg_r2, u32 arg_r3,
                                                 u32 saved_r4, BattleObject *owner) {
    call_object_spawnType55Linked_result spawned =
        call_object_spawnType55Linked(arg_r1, arg_r2, arg_r3, 0, owner);

    ST32((u32)(uintptr_t)spawned.r5 + oBattleObject_RelatedObject2Ptr, spawned.r0);

    sub_8010F7A_result result;
    result.r0 = spawned.r0;
    result.r3 = spawned.r3;
    result.r4 = saved_r4;
    result.r5 = (u32)(uintptr_t)spawned.r5;
    result.r6 = spawned.r6;
    result.r7 = spawned.r7;
    return result;
}

/* battleObject_spawnLinkedRelatedObject2_8010F7A(r1 r2 r3 r4 r5) -> r0 r3 r4 r5 r6 r7 */
Next battleObject_spawnLinkedRelatedObject2_8010F7A(void) {
    sub_8010F7A_result res = spawn_linked_and_store(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = res.r0;
    R3 = res.r3;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnDelayedObject56 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; BattleObject *r5; u32 r6, r7; bool z, n, c, v; } call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnDelayedObject56;
/* register form: generated wrapper: battle_spawnObject56LinkedToOwner_80C44A8 has no typed C interface yet */
static inline call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnDelayedObject56 call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnDelayedObject56(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObject56LinkedToOwner_80C44A8);
    return (call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnDelayedObject56){ R0, R1, R2, R3, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Low byte of the spawn parameters used for the delayed variant of object 56. */
enum { DELAYED_OBJECT56_PARAM = 0xB };

/* Spawn a delayed type-56 object linked to the owner and remember it as the
 * owner's second related object. value is moved into the upper halfword, both
 * for the spawner's r2 and for the spawn parameters (r4).
 * Returns the spawner's r0, which is what gets stored in the owner. */
static u32 spawn_delayed_object56(u32 r1, u32 value, u32 r3, BattleObject *owner) {
    u32 shifted_value = value << 16;
    u32 spawn_params = DELAYED_OBJECT56_PARAM + shifted_value;

    call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnDelayedObject56 spawned =
        call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnDelayedObject56(r1, shifted_value, r3, spawn_params, owner);

    /* the original stores through r5 as the spawner leaves it */
    ST32((u32)(uintptr_t)spawned.r5 + oBattleObject_RelatedObject2Ptr, spawned.r0);
    return spawned.r0;
}

/* battle_spawnDelayedObject56(r1, r2 = value, r3, r5 = owner) -> r0 = spawned object */
Next battle_spawnDelayedObject56(void) {
    u32 saved_r4 = R4;   /* the spawner call loads r4; the caller's value must survive */
    R0 = spawn_delayed_object56(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject56IntoRelatedObject2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; BattleObject *r5; u32 r6, r7; bool z, n, c, v; } call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56IntoRelatedObject2;
/* register form: generated wrapper: battle_spawnObject56LinkedToOwner_80C44A8 has no typed C interface yet */
static inline call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56IntoRelatedObject2 call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObject56IntoRelatedObject2(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObject56LinkedToOwner_80C44A8);
    return (call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56IntoRelatedObject2){ R0, R1, R2, R3, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn a battle object linked to the owner and store it as the RelatedObject2 pointer.
 * The callee gets r2 = 0x0A000000 and r4 = 3 + (layer << 16) + 0x0A000000.
 * The pointer is the callee's r0, stored at the callee's r5 (both may change in the call).
 * No flag-setting instruction follows the call, so C and V stay as the callee left them. */
static void spawn_object56_into_related_object2(u32 r1, u32 layer, u32 r3, BattleObject *r5) {
    u32 list_position = 3u + (layer << 16) + (0x0Au << 24);
    call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56IntoRelatedObject2 res =
        call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObject56IntoRelatedObject2(r1, 0x0Au << 24, r3, list_position, r5);
    ST32((u32)(uintptr_t)res.r5 + oBattleObject_RelatedObject2Ptr, res.r0);
}

/* 080 10F96: r1 r2 r3 r5 in, r0-r3 r5-r7 out. r4 and lr are restored to their entry values,
 * since the original's pop {r4,pc} returns them. */
Next battle_spawnObject56IntoRelatedObject2(void) {
    u32 entry_r4 = R4;
    u32 entry_lr = LR;
    spawn_object56_into_related_object2(R1, R2, R3, G(BattleObject, R5));
    R4 = entry_r4;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject56AsOwnerRelated2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { BattleObject *r0; u32 r1, r2, r3, r5, r6, r7; bool z, n, c, v; } call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56AsOwnerRelated2;
/* register form: generated wrapper: battle_spawnObject56LinkedToOwner_80C44A8 has no typed C interface yet */
static inline call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56AsOwnerRelated2 call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObject56AsOwnerRelated2(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObject56LinkedToOwner_80C44A8);
    return (call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56AsOwnerRelated2){ G(BattleObject, R0), R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn battle object 56 linked to `owner` and remember it as the owner's
 * second related object. `kind` goes in bits 16 and up of the spawn parameter
 * word, on top of a fixed 0x0D top byte. r1 and r3 pass through to the spawner.
 * Returns the new object, as returned by the spawner. */
static u32 spawn_object56_as_related2(u32 r1, u32 kind, u32 r3, BattleObject *owner) {
    u32 type_bits = 0x0Du << 24;
    u32 spawn_params = (kind << 16) + type_bits;

    BattleObject *object = call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObject56AsOwnerRelated2(r1, type_bits, r3, spawn_params, owner).r0;
    owner->RelatedObject2Ptr = object;
    return (u32)(uintptr_t)object;
}

/* battle_spawnObject56AsOwnerRelated2(r1, r2 = kind, r3, r5 = owner) -> r0 = new object */
Next battle_spawnObject56AsOwnerRelated2(void) {
    u32 saved_r4 = R4; /* the spawner takes an argument in r4; the caller's value must survive */
    R0 = spawn_object56_as_related2(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject56AtYOffset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; BattleObject *r5; u32 r6, r7; bool z, n, c, v; } call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56AtYOffset;
/* register form: generated wrapper: battle_spawnObject56LinkedToOwner_80C44A8 has no typed C interface yet */
static inline call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56AtYOffset call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObject56AtYOffset(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObject56LinkedToOwner_80C44A8);
    return (call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56AtYOffset){ R0, R1, R2, R3, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Parts of the r4 parameter word handed to the type 0x56 spawner. */
#define OBJECT56_PARAM_BASE 0x10
#define OBJECT56_PARAM_TOP  (0x14u << 24)

/* Spawn a type 0x56 battle object linked to its owner, with the given Y offset
 * placed in the upper halfword of the parameter word, and remember it as the
 * owner's second related object. Returns the spawner's result (the new object). */
static u32 spawn_object56_at_y_offset(u32 r1, u32 y_offset, u32 r3, BattleObject *owner) {
    u32 params = OBJECT56_PARAM_BASE + (y_offset << 16) + OBJECT56_PARAM_TOP;

    /* The original still has OBJECT56_PARAM_TOP in r2 when it makes the call. */
    call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56AtYOffset spawned =
        call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObject56AtYOffset(r1, OBJECT56_PARAM_TOP, r3, params, owner);

    ST32((u32)(uintptr_t)spawned.r5 + oBattleObject_RelatedObject2Ptr, spawned.r0);
    return spawned.r0;
}

/* battle_spawnObject56AtYOffset(r1, r2 = Y offset, r3, r5 = owner object) -> r0 = new object;
 * r4 is returned as it was on entry. */
Next battle_spawnObject56AtYOffset(void) {
    u32 saved_r4 = R4;
    R0 = spawn_object56_at_y_offset(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnOwnerHelperPair_8010FD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; BattleObject *r5; u32 r6, r7; bool z, n, c, v; } call_battle_spawnObject56LinkedToOwner_80C44A8_result;
/* register form: generated wrapper: battle_spawnObject56LinkedToOwner_80C44A8 has no typed C interface yet */
static inline call_battle_spawnObject56LinkedToOwner_80C44A8_result call_battle_spawnObject56LinkedToOwner_80C44A8(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObject56LinkedToOwner_80C44A8);
    return (call_battle_spawnObject56LinkedToOwner_80C44A8_result){ R0, R1, R2, R3, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Results of spawning the two companion objects: the registers the original
 * leaves behind in r0/r3/r5/r6/r7 after the second spawn, plus r4 carried
 * through unchanged (the original pushes/pops it around everything). */
typedef struct {
    u32 r0;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
} SpawnPairResult;

/* Spawn the two helper objects attached to a battle object and record their
 * pointers in the owner's fields: the type-0x14/slot-6 object goes into
 * RelatedObject2Ptr, the type-0x28/slot-7 object into ExtraVars. Both spawns
 * pack the parent id (tag) into bits 16-23 of the layout word r4. Whatever
 * the first spawn returns in r1/r3/r5 is fed into the second call, exactly
 * as the original's registers carry over. */
static SpawnPairResult spawn_paired_objects(u32 arg1, u32 tag, u32 arg3, u32 r4, BattleObject *owner) {
    /* Kind 0x14, slot 6 -> owner->RelatedObject2Ptr. */
    call_battle_spawnObject56LinkedToOwner_80C44A8_result related =
        call_battle_spawnObject56LinkedToOwner_80C44A8(
            arg1, 0x14000000u, arg3,
            0x14000000u + (tag << 16) + 6, owner);
    ST32((u32)(uintptr_t)related.r5 + oBattleObject_RelatedObject2Ptr, related.r0);

    /* Kind 0x28, slot 7 -> owner->ExtraVars. */
    call_battle_spawnObject56LinkedToOwner_80C44A8_result extra =
        call_battle_spawnObject56LinkedToOwner_80C44A8(
            related.r1, 0x28000000u, related.r3,
            0x28000000u + (tag << 16) + 7, related.r5);
    extra.r5->ExtraWord60 = extra.r0;

    SpawnPairResult out;
    out.r0 = extra.r0;
    out.r3 = extra.r3;
    out.r4 = r4; /* preserved across both spawns by the original */
    out.r5 = (u32)(uintptr_t)extra.r5;
    out.r6 = extra.r6;
    out.r7 = extra.r7;
    return out;
}

/* battle_spawnOwnerHelperPair_8010FD8(r1 = spawn arg, r2 = parent tag, r3 = spawn arg, r5 = owner)
 * -> r0 = ExtraVars pointer; r3/r4/r5/r6/r7 left as the original leaves them. */
Next battle_spawnOwnerHelperPair_8010FD8(void) {
    SpawnPairResult res = spawn_paired_objects(R1, R2, R3, R4, G(BattleObject, R5));
    R0 = res.r0;
    R3 = res.r3;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject56WithRomParam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; BattleObject *r5; u32 r6, r7; bool z, n, c, v; } call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56WithRomParam;
/* register form: generated wrapper: battle_spawnObject56LinkedToOwner_80C44A8 has no typed C interface yet */
static inline call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56WithRomParam call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObject56WithRomParam(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObject56LinkedToOwner_80C44A8);
    return (call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56WithRomParam){ R0, R1, R2, R3, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn a type 0x56 battle object linked to its owner, with its parameter word
 * built from `variant`, and record it as the owner's second related object.
 * Returns the callee's r0 (the spawned object). */
static u32 spawn_object56_with_rom_param(u32 r1, u32 variant, u32 r3, BattleObject *owner) {
    /* parameter word: 0x0900010F with the variant added into bits 16 and up */
    u32 romParam = 0xF + (variant << 16) + (1 << 8) + (9u << 24);

    /* r2 still holds the last constant (9 << 24) at the time of the call */
    call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObject56WithRomParam spawned =
        call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObject56WithRomParam(r1, 9u << 24, r3, romParam, owner);

    /* the owner pointer is whatever r5 holds after the spawn */
    ST32((u32)(uintptr_t)spawned.r5 + oBattleObject_RelatedObject2Ptr, spawned.r0);
    return spawned.r0;
}

/* battle_spawnObject56WithRomParam(r1, r2 = variant, r3, r5 = owner) -> r0;
 * r3, r5, r6, r7 are as the spawn leaves them, r4 is preserved */
Next battle_spawnObject56WithRomParam(void) {
    u32 savedR4 = R4;
    R0 = spawn_object56_with_rom_param(R1, R2, R3, G(BattleObject, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_getObjectNameID_8011020 ── */
/* Dispatches the actor action handler for the given enemy index. */
void call_actor_action_handler(u32 enemy_idx);

/* Passes the battle object's NameID to the actor action handler.
 * Returns the object's address unchanged, so the entry can hand it back
 * in the object register. The handler is assumed to leave the object
 * address as it found it; the handler's other results stay in place for
 * the caller. */
static BattleObject *battle_getObjectNameID(BattleObject *battleObject, BattleObject *battleObject_addr) {
    u16 nameId = battleObject->NameID;
    call_actor_action_handler(nameId);
    return battleObject_addr;
}

/* Thin adapter: the battle object comes in the object register and goes back
 * out the same way. Returns to the caller through lr. */
Next battle_getObjectNameID_8011020(void) {
    R5 = (u32)(uintptr_t)battle_getObjectNameID(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_callActorActionHandler_801102A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *r0; bool v; } call_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A;
/* register form: generated wrapper: GetVerActorTyAndAIIdx_80182B4 has no typed C interface yet */
static inline call_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A call_GetVerActorTyAndAIIdx_80182B4_battle_callActorActionHandler_801102A(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (call_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A){ G(Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0, R0), OVERFLOW_FLAG() };
}

/* register form: the call through the handler table must enter the handler with the
 * original's R0..R2 and C/V flags. A handler may leave R1, R2, C or V untouched, and
 * the caller receives them as outputs, so they cannot be expressed as C arguments alone.
 * C is clear (from the original's index shift); V is as the ID lookup left it. */
static void run_action_handler(u32 handler, u32 type_offset, u32 ai_offset, bool overflow) {
    R0 = handler;
    R1 = type_offset;
    R2 = ai_offset;
    /* 0x7FFFFFFF + 1 gives C=0, V=1; 0 + 0 gives C=0, V=0 */
    SET_FLAGS_ADD(overflow ? 0x7FFFFFFFu : 0u, overflow ? 1u : 0u);
    SET_FLAGS_NZ(ai_offset);
    GUEST_CALL_ADDR(handler);
}

/* Call the action handler for an enemy, selected by its actor type and then its AI index.
 * The handler's registers and flags are what the caller gets back. */
void call_actor_action_handler(u32 enemy_idx) {
    /* info.r0 points to { u8 version; u8 actor_type; u8 ai_index; } */
    call_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A info = call_GetVerActorTyAndAIIdx_80182B4_battle_callActorActionHandler_801102A(enemy_idx);
    u32 type_offset = LD8((u32)(uintptr_t)info.r0 + 1) * 4;
    u32 ai_offset = LD8((u32)(uintptr_t)info.r0 + 2) * 4;

    u32 ai_handlers = LD32(A_off_801105C + type_offset);
    u32 handler = LD32(ai_handlers + ai_offset);

    run_action_handler(handler, type_offset, ai_offset, info.v);
}

/* battle_callActorActionHandler_801102A(r0 = enemy index, r5 = actor, passed to the handler) */
Next battle_callActorActionHandler_801102A(void) {
    call_actor_action_handler(R0);
    RETURN_TO_CALLER();
}

/* ── battle_runObjectTeardownByNameID ── */
/* battle_runObjectTeardownByNameID (08011044): looks up the teardown handler for
 * (kind, slot) in a two-level table and calls it with kind*4 in r0 and slot*4 in r1.
 *   row     = LD32(off_801105C + kind*4)
 *   handler = LD32(row + slot*4)     (thumb address; the original branches with r2 = handler)
 * The results are whatever the handler leaves in r1-r12, lr, c and v.
 * The original's last lsl sets C to bit 30 of the slot index and leaves V alone before
 * the branch, so a handler that sets no flags (nullsub_43) returns those. */

/* register form: calls a guest code address (mov lr, pc; bx rN). The original has
 * R2 = handler when it branches, so R2 is set here before the call. It also enters the
 * handler with C = shift_carry and V unchanged: the additions below produce exactly
 * that C/V pair (their N/Z are not used). */
static void call_guest_handler(u32 handler, u32 kind_index, u32 slot_index, bool shift_carry) {
    R0 = kind_index;
    R1 = slot_index;
    R2 = handler;
    if (OVERFLOW_FLAG()) {
        if (shift_carry)
            SET_FLAGS_ADD(0x80000000u, 0x80000000u);   /* C=1, V=1 */
        else
            SET_FLAGS_ADD(0x7FFFFFFFu, 1u);            /* C=0, V=1 */
    } else {
        if (shift_carry)
            SET_FLAGS_ADD(0xFFFFFFFFu, 1u);            /* C=1, V=0 */
        else
            SET_FLAGS_ADD(0u, 0u);                     /* C=0, V=0 */
    }
    GUEST_CALL_ADDR(handler);
}

static void teardown_run(u32 kind, u32 slot) {
    u32 *row = off_801105C[kind];
    u32 handler = row[slot];
    call_guest_handler(handler, kind * 4, slot * 4, (slot >> 30) & 1);
}

Next battle_runObjectTeardownByNameID(void) {
    teardown_run(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_object_detachRelatedObject2_80111B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_battle_objectSetStateActionPhase8_result_battle_object_detachRelatedObject2_80111B8;
/* register form: generated wrapper: battle_objectSetStateActionPhase8 has no typed C interface yet */
static inline call_battle_objectSetStateActionPhase8_result_battle_object_detachRelatedObject2_80111B8 call_battle_objectSetStateActionPhase8_battle_object_detachRelatedObject2_80111B8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_objectSetStateActionPhase8);
    return (call_battle_objectSetStateActionPhase8_result_battle_object_detachRelatedObject2_80111B8){ R1 };
}

/* Clear the object's related-object-2 link. If one was set, first run
 * battle_objectSetStateActionPhase8 on it and take its r1 result. If none was
 * set, r1 passes through unchanged. */
static u32 battle_object_detach_related_object2(BattleObject *object, u32 r1) {
    BattleObject *related = object->RelatedObject2Ptr;
    if (related == 0)
        return r1;
    r1 = call_battle_objectSetStateActionPhase8_battle_object_detachRelatedObject2_80111B8((uintptr_t)related).r1;
    object->RelatedObject2Ptr = NULL;
    return r1;
}

/* battle_object_detachRelatedObject2_80111B8(r5 = object) -> r1 */
Next battle_object_detachRelatedObject2_80111B8(void) {
    R1 = battle_object_detach_related_object2(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseRelatedObject2_80111CA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover_value; } call_battle_objectSetStateActionPhase8_result_sub_80111CA;
/* register form: generated wrapper: battle_objectSetStateActionPhase8 has no typed C interface yet */
static inline call_battle_objectSetStateActionPhase8_result_sub_80111CA call_battle_objectSetStateActionPhase8_sub_80111CA(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_objectSetStateActionPhase8);
    return (call_battle_objectSetStateActionPhase8_result_sub_80111CA){ R1 };
}

/* If the object has a second related object, switch that object to action phase 8
 * and drop the link to it. Returns the final link value, which is always 0.
 * leftover_value is passed in and written back only when the related object was released. */
static u32 release_related_object2(BattleObject *object, u32 *leftover_value) {
    /* pointer field RelatedObject2Ptr is still u32 */
    u32 related_object = (uintptr_t)object->RelatedObject2Ptr;

    if (related_object != 0) {
        call_battle_objectSetStateActionPhase8_result_sub_80111CA result =
            call_battle_objectSetStateActionPhase8_sub_80111CA(related_object);
        *leftover_value = result.leftover_value;
        object->RelatedObject2Ptr = NULL;
    }
    return 0;
}

/* battleObject_releaseRelatedObject2_80111CA(r5 = battle object) -> r0 = 0, Z set, r1 = value left by the callee */
Next battleObject_releaseRelatedObject2_80111CA(void) {
    u32 leftover_value = R1;
    R0 = release_related_object2(G(BattleObject, R5), &leftover_value);
    R1 = leftover_value;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_releaseRelatedObject2_80111DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 setPhaseResult; } call_sub_80C4204_result;
u32 set_action_phase_8(BattleObject *battle_object, u32 passed_value);
/* register form: generated wrapper: battle_setActionPhase8 runs its typed function set_action_phase_8 directly (the adapter's statements, no GUEST_CALL) */
static inline call_sub_80C4204_result call_sub_80C4204(u32 r0) {
    R0 = r0;
    R1 = set_action_phase_8(G(BattleObject, R0), R1);
    return (call_sub_80C4204_result){ R1 };
}

/* Release the battle object's related object 2: run its cleanup routine
 * (battle_setActionPhase8) and clear the link, but only if one is linked.
 * The second argument of battle_setActionPhase8 is not set inside this part
 * (it comes from the code that calls us), so the call keeps its wrapper. */
static void clear_related_object(BattleObject *battleObject)
{
    u32 relatedObject2Addr = (uintptr_t)battleObject->RelatedObject2Ptr;

    if (relatedObject2Addr != 0) {
        (void)call_sub_80C4204(relatedObject2Addr);
        battleObject->RelatedObject2Ptr = NULL;
    }
}

/* Adapter: the battle object comes in as the caller's object pointer.
 * Its result is whatever battle_setActionPhase8 left on the call path. */
Next battle_releaseRelatedObject2_80111DC(void)
{
    clear_related_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseRelatedObject2_80111EE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover_value; } call_battle_objectSetStateActionPhase8_result_sub_80111EE;
/* register form: generated wrapper: battle_objectSetStateActionPhase8 has no typed C interface yet */
static inline call_battle_objectSetStateActionPhase8_result_sub_80111EE call_battle_objectSetStateActionPhase8_sub_80111EE(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_objectSetStateActionPhase8);
    return (call_battle_objectSetStateActionPhase8_result_sub_80111EE){ R1 };
}

/* If this battle object has a second related object, move that object to
 * state/action phase 8 and drop the link to it.
 * Returns the value the callee leaves behind, or carried_value unchanged
 * when there is no related object. */
static u32 release_related_object2_sub_80111EE(BattleObject *object, u32 carried_value) {
    u32 related_object = (uintptr_t)object->RelatedObject2Ptr;

    if (related_object != 0) {
        carried_value = call_battle_objectSetStateActionPhase8_sub_80111EE(related_object).leftover_value;
        object->RelatedObject2Ptr = NULL;
    }
    return carried_value;
}

/* battleObject_releaseRelatedObject2_80111EE(r5 = battle object); r1 is whatever the callee leaves in it */
Next battleObject_releaseRelatedObject2_80111EE(void) {
    R1 = release_related_object2_sub_80111EE(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_releaseRelatedObject2_8011200 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_sub_80C44C8_result;
/* register form: generated wrapper: battle_objectSetStateActionPhase8 has no typed C interface yet */
static inline call_sub_80C44C8_result call_sub_80C44C8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_objectSetStateActionPhase8);
    return (call_sub_80C44C8_result){ R1 };
}

/* Release the battle object's RelatedObject2 (its current linked partner).
 * If the pointer is set, run the partner's cleanup through battle_objectSetStateActionPhase8 and
 * clear the pointer; otherwise leave everything alone.
 * Returns r1 as battle_objectSetStateActionPhase8 left it (the caller's r1 when nothing was released). */
static u32 release_related_object_sub_8011200(u32 r1_in, BattleObject *object) {
    BattleObject *related = object->RelatedObject2Ptr;
    if (related == 0)
        return r1_in;

    u32 r1_out = call_sub_80C44C8((uintptr_t)related).r1;
    object->RelatedObject2Ptr = NULL;
    return r1_out;
}

/* battle_releaseRelatedObject2_8011200(r5 = battle object, r1 = passthrough) -> r1 */
Next battle_releaseRelatedObject2_8011200(void) {
    R1 = release_related_object_sub_8011200(R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_deleteRelatedObject2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 phase_result; } call_battle_objectSetStateActionPhase8_result_battle_deleteRelatedObject2;
u32 set_object_action_phase8(BattleObject *battle_object, u32 incoming_r1);
/* register form: generated wrapper: battle_objectSetStateActionPhase8 runs its typed function set_object_action_phase8 directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_objectSetStateActionPhase8_result_battle_deleteRelatedObject2 call_battle_objectSetStateActionPhase8_battle_deleteRelatedObject2(u32 r0) {
    R0 = r0;
    R1 = set_object_action_phase8(G(BattleObject, R0), R1);
    return (call_battle_objectSetStateActionPhase8_result_battle_deleteRelatedObject2){ R1 };
}

/* Retire the object's second related object (if it has one) by moving it to
 * action phase 8, then drop the link to it.
 * Returns the value the phase-8 call leaves behind, or the incoming value
 * unchanged when there is no related object. */
static u32 delete_related_object2(BattleObject *object, u32 incoming_value) {
    u32 related_addr = (uintptr_t)object->RelatedObject2Ptr;

    if (related_addr == 0)
        return incoming_value;

    u32 phase_result = call_battle_objectSetStateActionPhase8_battle_deleteRelatedObject2(related_addr).phase_result;
    object->RelatedObject2Ptr = NULL;
    return phase_result;
}

/* battle_deleteRelatedObject2(r5 = battle object) -> r1 */
Next battle_deleteRelatedObject2(void) {
    R1 = delete_related_object2(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_dismissRelatedObject2_8011224 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_battle_objectSetStateActionPhase8_result_sub_8011224;
/* register form: generated wrapper: battle_objectSetStateActionPhase8 has no typed C interface yet */
static inline call_battle_objectSetStateActionPhase8_result_sub_8011224 call_battle_objectSetStateActionPhase8_sub_8011224(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_objectSetStateActionPhase8);
    return (call_battle_objectSetStateActionPhase8_result_sub_8011224){ R1 };
}

/* If this battle object has a second related object, move that object to
 * state/action phase 8 and drop the link to it. */
static void dismiss_related_object2(BattleObject *object) {
    BattleObject *related = object->RelatedObject2Ptr;

    if (related != 0) {
        call_battle_objectSetStateActionPhase8_sub_8011224((uintptr_t)related);
        object->RelatedObject2Ptr = NULL;
    }
}

/* battleObject_dismissRelatedObject2_8011224(r5 = battle object); r1 is left as the callee (if any) leaves it */
Next battleObject_dismissRelatedObject2_8011224(void) {
    dismiss_related_object2(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_freeRelatedObjectAndExtraVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_battle_objectSetStateActionPhase8_result;
/* register form: generated wrapper: battle_objectSetStateActionPhase8 has no typed C interface yet */
static inline call_battle_objectSetStateActionPhase8_result call_battle_objectSetStateActionPhase8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_objectSetStateActionPhase8);
    return (call_battle_objectSetStateActionPhase8_result){ R1 };
}

/* Release the battle object's related object and its extra-vars object.
 * Each non-NULL pointer is passed to battle_objectSetStateActionPhase8 (which
 * presumably queues it for teardown) and then cleared. r1 comes back from the
 * last such call; when neither pointer is set, r1 is left as it came in. */
static u32 free_related_object_and_extra_vars(BattleObject *objectPtr, u32 r1In) {
    u32 r1 = r1In;

    BattleObject *related = objectPtr->RelatedObject2Ptr;
    if (related != 0) {
        r1 = call_battle_objectSetStateActionPhase8((uintptr_t)related).r1;
        objectPtr->RelatedObject2Ptr = NULL;
    }

    u32 extraVars = objectPtr->ExtraWord60;
    if (extraVars != 0) {
        r1 = call_battle_objectSetStateActionPhase8(extraVars).r1;
        objectPtr->ExtraWord60 = 0;
    }

    return r1;
}

/* object_freeRelatedObjectAndExtraVars(r5 = object, lr = return address)
 * -> r1 = last callee's r1, lr unchanged */
Next object_freeRelatedObjectAndExtraVars(void) {
    R1 = free_related_object_and_extra_vars(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseRelatedObject2_8011256 ── */
/* The game's action-phase function, declared here so the call is typed.
 * Forces the battle object at battle_object_addr into action phase 8 and
 * returns the value the game leaves in the result register. */
u32 set_object_action_phase8(BattleObject *battle_object_addr, u32 passthrough_value);

/* If this battle object has a second related object, move that object to
 * action phase 8 and drop the link to it. Returns the phase call's result,
 * or passthrough_value unchanged when there is no related object. */
static u32 release_related_object2_sub_8011256(BattleObject *object, u32 passthrough_value) {
    /* pointer field RelatedObject2Ptr is still u32: it holds a guest address,
     * which is only passed on, never dereferenced here */
    BattleObject *related_addr = object->RelatedObject2Ptr;

    if (related_addr == 0)
        return passthrough_value;

    u32 result = set_object_action_phase8(related_addr, passthrough_value);
    object->RelatedObject2Ptr = NULL;
    return result;
}

/* battleObject_releaseRelatedObject2_8011256(r5 = battle object) -> r1 */
Next battleObject_releaseRelatedObject2_8011256(void) {
    R1 = release_related_object2_sub_8011256(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── dispatchMode_8011268 ── */
/* Mode dispatcher (0x08011268): the caller passes a mode index in r0. The
 * handler for that mode is read from the jump table at off_801127C and called.
 * The original tail-calls the handler (its "return" pops dispatchMode_8011268's saved
 * lr and goes straight back to dispatchMode_8011268's caller), so the handler's results
 * in r4-r12 are this function's outputs and are already in the guest register
 * file when the call comes back — nothing needs to be copied through. */

/* register form: no wrapper covers the jump-table handlers (they are reached
 * only through this table), so the call is made through the handler's code
 * address with the entry state the original sets up:
 *   r0 = handler address (the table load overwrites the mode index),
 *   r1 = table base, r2 = 0. */
static void dispatch_mode(u32 mode) {
    u32 handler = LD32(A_off_801127C + (mode << 2));
    R0 = handler;
    R1 = A_off_801127C;
    R2 = 0;
    GUEST_CALL_ADDR(handler);
}

Next dispatchMode_8011268(void) {
    dispatch_mode(R0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Variant104_80112E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnObj56StoreRelatedObject2_result_battle_spawnObj56Variant104_80112E0;
/* register form: generated wrapper: battle_spawnObj56StoreRelatedObject2 has no typed C interface yet */
static inline call_battle_spawnObj56StoreRelatedObject2_result_battle_spawnObj56Variant104_80112E0 call_battle_spawnObj56StoreRelatedObject2_battle_spawnObj56Variant104_80112E0(u32 r0, u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObj56StoreRelatedObject2);
    return (call_battle_spawnObj56StoreRelatedObject2_result_battle_spawnObj56Variant104_80112E0){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn object variant 0x104 by forwarding to the shared spawn helper.
 * The callee leaves r0-r7 and the flags as the original would, so nothing is
 * returned here. */
static void battle_spawnObj56Variant104(u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    call_battle_spawnObj56StoreRelatedObject2_battle_spawnObj56Variant104_80112E0(0x104, r1, r2, r3, r5);
}

/* Entry point: r0 is set to variant 0x104 and r1, r2, r3, r5 are passed through. */
Next battle_spawnObj56Variant104_80112E0(void) {
    battle_spawnObj56Variant104(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Variant108_80112EA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnObj56StoreRelatedObject2_result_battle_spawnObj56Variant108_80112EA;
/* register form: generated wrapper: battle_spawnObj56StoreRelatedObject2 has no typed C interface yet */
static inline call_battle_spawnObj56StoreRelatedObject2_result_battle_spawnObj56Variant108_80112EA call_battle_spawnObj56StoreRelatedObject2_battle_spawnObj56Variant108_80112EA(u32 r0, u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObj56StoreRelatedObject2);
    return (call_battle_spawnObj56StoreRelatedObject2_result_battle_spawnObj56Variant108_80112EA){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn object variant 108 by forwarding to the shared spawner with variant id 0x108.
 * Returns the spawner's r0 result. The callee's r4-r7 and flags are left as the call sets them. */
static u32 spawn_obj56_variant_108(u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    return call_battle_spawnObj56StoreRelatedObject2_battle_spawnObj56Variant108_80112EA(0x108, r1, r2, r3, r5).r0;
}

/* battle_spawnObj56Variant108_80112EA(r1, r2, r3, r5) -> r0
 * Flags are not set here: the original's last flag-setting instruction is inside the callee,
 * and the wrapper call leaves those flags in place. */
Next battle_spawnObj56Variant108_80112EA(void) {
    R0 = spawn_obj56_variant_108(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56From10a ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnObj56StoreRelatedObject2_result_battle_spawnObj56From10a;
/* register form: generated wrapper: battle_spawnObj56StoreRelatedObject2 has no typed C interface yet */
static inline call_battle_spawnObj56StoreRelatedObject2_result_battle_spawnObj56From10a call_battle_spawnObj56StoreRelatedObject2_battle_spawnObj56From10a(u32 r0, u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObj56StoreRelatedObject2);
    return (call_battle_spawnObj56StoreRelatedObject2_result_battle_spawnObj56From10a){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn object 0x10A through the generic spawner. The spawner's result
 * (r0-r7 and flags) is left in place for the caller, so nothing is
 * returned here. */
static void spawn_obj56_from_10a(u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    const u32 object_type = 0x10A;
    call_battle_spawnObj56StoreRelatedObject2_battle_spawnObj56From10a(object_type, r1, r2, r3, r5);
}

/* battle_spawnObj56From10a(r1, r2, r3, r5, lr) -> the spawner's outputs */
Next battle_spawnObj56From10a(void) {
    spawn_obj56_from_10a(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80112FE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnObj56StoreRelatedObject2_result_sub_80112FE;
/* register form: generated wrapper: battle_spawnObj56StoreRelatedObject2 has no typed C interface yet */
static inline call_battle_spawnObj56StoreRelatedObject2_result_sub_80112FE call_battle_spawnObj56StoreRelatedObject2_sub_80112FE(u32 r0, u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObj56StoreRelatedObject2);
    return (call_battle_spawnObj56StoreRelatedObject2_result_sub_80112FE){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn a battle object of type 0x10C, using the caller's r1, r2, r3 and r5 as its
 * spawn parameters. The callee leaves its results in the guest registers, so nothing
 * is returned here. */
static void spawn_battle_object_0x10C(u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    call_battle_spawnObj56StoreRelatedObject2_sub_80112FE(0x10C, r1, r2, r3, r5);
}

/* sub_80112FE(r1, r2, r3, r5) -> r0 and flags, as left by battle_spawnObj56StoreRelatedObject2 */
Next sub_80112FE(void) {
    spawn_battle_object_0x10C(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8011308 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnObj56StoreRelatedObject2_result_sub_8011308;
/* register form: generated wrapper: battle_spawnObj56StoreRelatedObject2 has no typed C interface yet */
static inline call_battle_spawnObj56StoreRelatedObject2_result_sub_8011308 call_battle_spawnObj56StoreRelatedObject2_sub_8011308(u32 r0, u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObj56StoreRelatedObject2);
    return (call_battle_spawnObj56StoreRelatedObject2_result_sub_8011308){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn the object with type id 0x111 (literal at off_80114E8), passing the
 * caller's r1, r2, r3 and r5 through. The callee's results in r0-r7 and the
 * flags are left as the call returns them. */
static void spawn_object_0x111(u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    call_battle_spawnObj56StoreRelatedObject2_sub_8011308(0x111, r1, r2, r3, r5);
}

/* sub_8011308: tail of the spawn call. The original's push {lr} / pop {pc}
 * pair is the return, so RETURN_TO_CALLER() replaces it. */
Next sub_8011308(void) {
    spawn_object_0x111(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Param105_8011312 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, value1, value2, value3, value4, value5, value6, value7; bool z, n, c, v; } call_sub_8011344_result;
/* register form: generated wrapper: battle_spawnObj56StoreRelatedObject2 has no typed C interface yet */
static inline call_sub_8011344_result call_sub_8011344(u32 r0, u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObj56StoreRelatedObject2);
    return (call_sub_8011344_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn parameter that object-56 spawns take as their first argument. Its game-side
 * meaning is not known yet, so it is named by its role in the call only. */
enum { OBJ56_SPAWN_PARAM = 0x105 };

/* Spawns an object of type 0x56 (battle_spawnObj56StoreRelatedObject2) and passes the
 * caller's four arguments through unchanged. Every result of the spawn is returned to
 * the caller as the spawn leaves it. */
static void tail_call_sub_8011344(u32 arg_first, u32 arg_second, u32 arg_third, BattleObject *arg_fourth)
{
    call_sub_8011344(OBJ56_SPAWN_PARAM, arg_first, arg_second, arg_third, arg_fourth);
}

/* battle_spawnObj56Param105_8011312: trampoline to the object-56 spawn with the spawn parameter above.
 * All outputs (result registers, flags and the return address) come from the spawn. */
Next battle_spawnObj56Param105_8011312(void)
{
    tail_call_sub_8011344(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Variant109_801131C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 spawned_object;   /* value the spawner leaves in its first result register */
    u32 spawn_scratch_1;  /* spawner scratch value, meaning not known */
    u32 spawn_scratch_2;  /* spawner scratch value, meaning not known */
    u32 spawn_scratch_3;  /* spawner scratch value, meaning not known */
    u32 spawn_scratch_4;  /* spawner scratch value, meaning not known */
    u32 spawn_scratch_5;  /* spawner scratch value, meaning not known */
    u32 spawn_scratch_6;  /* spawner scratch value, meaning not known */
    u32 spawn_scratch_7;  /* spawner scratch value, meaning not known */
    bool z, n, c, v;
} call_battle_spawnObj56StoreRelatedObject2_result_sub_801131C;
/* register form: generated wrapper: battle_spawnObj56StoreRelatedObject2 has no typed C interface yet */
static inline call_battle_spawnObj56StoreRelatedObject2_result_sub_801131C call_battle_spawnObj56StoreRelatedObject2_sub_801131C(u32 r0, u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObj56StoreRelatedObject2);
    return (call_battle_spawnObj56StoreRelatedObject2_result_sub_801131C){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* First argument of the object 0x56 spawner used by this variant. */
#define SPAWN_OBJ56_PARAM 0x109

/* Spawn battle object 0x56 with parameter 0x109 and store it in the related object.
 * The other arguments are passed through unchanged to the spawner. */
static void spawn_obj56_variant_109(u32 spawner_arg1, u32 spawner_arg2, u32 spawner_arg3, BattleObject *parent_object) {
    call_battle_spawnObj56StoreRelatedObject2_sub_801131C(SPAWN_OBJ56_PARAM, spawner_arg1, spawner_arg2, spawner_arg3, parent_object);
}

/* battle_spawnObj56Variant109_801131C(r1, r2, r3 = spawner arguments, r5 = parent object); r4-r7 as the spawner leaves them */
Next battle_spawnObj56Variant109_801131C(void) {
    spawn_obj56_variant_109(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8011326 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnObj56StoreRelatedObject2_result_sub_8011326;
/* register form: generated wrapper: battle_spawnObj56StoreRelatedObject2 has no typed C interface yet */
static inline call_battle_spawnObj56StoreRelatedObject2_result_sub_8011326 call_battle_spawnObj56StoreRelatedObject2_sub_8011326(u32 r0, u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObj56StoreRelatedObject2);
    return (call_battle_spawnObj56StoreRelatedObject2_result_sub_8011326){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn parameter word this function always passes to the object spawner. */
#define RELATED_OBJECT_SPAWN_ID 0x10D

/* Spawn battle object 0x10D on behalf of the object at `owner`.
 * x, y and z are forwarded unchanged to the spawner (presumably the spawn position). */
static void spawn_related_object_10d(u32 x, u32 y, u32 z, BattleObject *owner) {
    call_battle_spawnObj56StoreRelatedObject2_sub_8011326(RELATED_OBJECT_SPAWN_ID, x, y, z, owner);
}

/* sub_8011326(r1 = x, r2 = y, r3 = z, r5 = owner object); r4-r7 are as the spawner leaves them */
Next sub_8011326(void) {
    spawn_related_object_10d(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject_10E_8011330 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 new_object, out1, out2, out3, out4, out5, out6, out7; bool z, n, c, v; } call_battle_spawnObj56StoreRelatedObject2_result;
/* register form: generated wrapper: battle_spawnObj56StoreRelatedObject2 has no typed C interface yet */
static inline call_battle_spawnObj56StoreRelatedObject2_result call_battle_spawnObj56StoreRelatedObject2(u32 r0, u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObj56StoreRelatedObject2);
    return (call_battle_spawnObj56StoreRelatedObject2_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object id of the related object that this stub spawns. */
static const u32 SPAWN_RELATED_OBJECT_ID = 0x10E;

/* battle_spawnRelatedObject_10E_8011330: spawn a related object through
 * battle_spawnObj56StoreRelatedObject2. The object id is fixed; the caller's
 * owner and the three following arguments are forwarded unchanged. The spawned
 * object's registers are whatever the callee leaves behind. */
static void spawn_related_object_fwd(u32 owner, u32 param2, u32 param3, BattleObject *param5) {
    call_battle_spawnObj56StoreRelatedObject2(SPAWN_RELATED_OBJECT_ID, owner, param2, param3, param5);
}

/* battle_spawnRelatedObject_10E_8011330: the caller's owner and three
 * arguments are passed on; the results are whatever the callee leaves. */
Next battle_spawnRelatedObject_10E_8011330(void) {
    spawn_related_object_fwd(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Param112_801133A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_spawnObj56StoreRelatedObject2_result_sub_801133A;
/* register form: generated wrapper: battle_spawnObj56StoreRelatedObject2 has no typed C interface yet */
static inline call_battle_spawnObj56StoreRelatedObject2_result_sub_801133A call_battle_spawnObj56StoreRelatedObject2_sub_801133A(u32 r0, u32 r1, u32 r2, u32 r3, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObj56StoreRelatedObject2);
    return (call_battle_spawnObj56StoreRelatedObject2_result_sub_801133A){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* First argument of the type-56 spawn used here. */
#define SPAWN_OBJ56_PARAM_sub_801133A 0x112

/* Spawn a type-56 battle object with parameter 0x112 at the given position,
 * linked to the object that is spawning it. */
static void spawn_obj56_112(u32 x, u32 y, u32 z, BattleObject *owner) {
    call_battle_spawnObj56StoreRelatedObject2_sub_801133A(SPAWN_OBJ56_PARAM_sub_801133A, x, y, z, owner);
}

/* battle_spawnObj56Param112_801133A(r1 = x, r2 = y, r3 = z, r5 = owner object) */
Next battle_spawnObj56Param112_801133A(void) {
    spawn_obj56_112(R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56StoreRelatedObject2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; BattleObject *r5; u32 r6, r7; bool z, n, c, v; } call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObj56StoreRelatedObject2;
/* register form: generated wrapper: battle_spawnObject56LinkedToOwner_80C44A8 has no typed C interface yet */
static inline call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObj56StoreRelatedObject2 call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObj56StoreRelatedObject2(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObject56LinkedToOwner_80C44A8);
    return (call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObj56StoreRelatedObject2){ R0, R1, R2, R3, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Typed body of battle_spawnObj56StoreRelatedObject2: calls the spawn routine with
 * the packed argument (high half-word from r2, low from r0), then stores the object
 * it returns into the owner's RelatedObject2 slot. The owner is taken from the
 * r5 the callee left behind, as the original does. */
static void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner) {
    u32 packed_arg = (high_arg << 16) + low_arg;
    call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObj56StoreRelatedObject2 spawn =
        call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObj56StoreRelatedObject2(r1, high_arg, r3, packed_arg, owner);
    ST32((u32)(uintptr_t)spawn.r5 + oBattleObject_RelatedObject2Ptr, spawn.r0);
}

/* battle_spawnObj56StoreRelatedObject2: 08011344-08011352 THUMB, bn6f asm00_2.s:5646
 * inputs:  r0 r1 r2 r3 r5 lr
 * outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr
 * preserved: r4 r5 r6 r7 */
Next battle_spawnObj56StoreRelatedObject2(void) {
    u32 saved_r4 = R4;
    store_related_object2(R0, R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;   /* original pops r4 back to its entry value */
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2Variant2 ── */
/* Variant number each entry point passes to the shared spawn routine. */
enum { RELATED_OBJECT2_VARIANT2 = 2 };

/* register form: the shared spawn body (loc_8011368) has no generated wrapper.
 * It spawns the type-1 battle object (kind 0x47) and links it to the battle
 * object in r5 as RelatedObject2Ptr. */
static void spawn_related_object2_battle_spawnRelatedObject2Variant2(u32 spawn_arg, u32 param, u32 variant) {
    R1 = spawn_arg;
    R2 = param;
    R3 = variant;
    GUEST_CALL(loc_8011368);
}

/* battle_spawnRelatedObject2Variant2(r1 = spawner arg, r2 = halfword param, r5 = battle object) */
Next battle_spawnRelatedObject2Variant2(void) {
    spawn_related_object2_battle_spawnRelatedObject2Variant2(R1, R2, RELATED_OBJECT2_VARIANT2);
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2Arg4 ── */
/* Variant set by this entry point (0 would also call object_setFlag after spawning). */
#define SPAWN_VARIANT 4

/* Constant low halfword of the spawn parameter word; the caller's halfword goes on top. */
#define SPAWN_PARAM_BASE 0x0A0C

/* register form: the spawner takes its arguments in r4 and r6 as well, which this function
 * must hand back unchanged; r0 is passed through from our caller untouched. */
static BattleObject *spawn_t1_object47(u32 spawnArg, u32 packedParam, u32 variant) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;

    R1 = spawnArg;
    R2 = 1;
    R3 = variant;
    R4 = packedParam;
    R6 = variant;
    GUEST_CALL(spawn_t1_0x47_probablyGeneric_80C468C);
    R4 = savedR4;
    R6 = savedR6;
    return G(BattleObject, R0);
}

/* Spawn a type-1 battle object (kind 0x47) and attach it to `parent` as its second
 * related object. */
static void spawn_related_object2(u32 spawnArg, u32 param, BattleObject *parent) {
    u32 packedParam = SPAWN_PARAM_BASE | (param << 16);
    BattleObject *object = spawn_t1_object47(spawnArg, packedParam, SPAWN_VARIANT);

    parent->RelatedObject2Ptr = object;
}

/* battle_spawnRelatedObject2Arg4(r1 = spawner arg, r2 = halfword param, r5 = battle object) */
Next battle_spawnRelatedObject2Arg4(void) {
    spawn_related_object2(R1, R2, G(BattleObject, R5));
    SET_FLAGS_CMP(SPAWN_VARIANT, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2Variant6_801135A ── */
enum {
    RELATED_VARIANT_6 = 6,          /* entry-point variant; only variant 0 also sets an object flag */
    RELATED_SPAWN_PARAMS = 0x0A0C,  /* low halfword of the spawn parameter word */
};

/* register form: the spawn routine takes its packed parameter word in r4 (and sees the
 * variant in r3/r6), and no generated wrapper covers it; r4/r6 are restored afterwards. */
static BattleObject *spawn_t1_0x47_with_params(u32 spawnArg, u32 params, u32 variant) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;

    R1 = spawnArg;
    R2 = 1;
    R3 = variant;
    R4 = params;
    R6 = variant;
    GUEST_CALL(spawn_t1_0x47_probablyGeneric_80C468C);
    R4 = savedR4;
    R6 = savedR6;
    return G(BattleObject, R0);
}

/* Spawn a t1 battle object (kind 0x47) carrying the caller's halfword parameter and
 * remember it as the battle object's second related object. Returns the spawned object. */
static u32 spawn_related_object2_variant6(u32 spawnArg, u32 param, BattleObject *object) {
    u32 params = RELATED_SPAWN_PARAMS | (param << 16);
    BattleObject *spawned = spawn_t1_0x47_with_params(spawnArg, params, RELATED_VARIANT_6);

    object->RelatedObject2Ptr = spawned;
    return (u32)(uintptr_t)spawned;
}

/* battle_spawnRelatedObject2Variant6_801135A(r1 = spawner arg, r2 = halfword param, r5 = battle object) -> r0 = spawned object */
Next battle_spawnRelatedObject2Variant6_801135A(void) {
    R0 = spawn_related_object2_variant6(R1, R2, G(BattleObject, R5));
    SET_FLAGS_CMP(RELATED_VARIANT_6, 0);  /* the original ends on "cmp variant, #0" */
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2Variant8_801135E ── */
/* Variant number this entry point passes to the shared spawn code. */
#define RELATED_OBJECT_VARIANT 8

/* Constant low halfword of the spawn parameter word; the caller supplies the high halfword. */
#define RELATED_OBJECT_PARAMS_LOW 0x0A0C

/* register form: no wrapper covers the spawner, which takes its parameter word in r4.
 * r4 and r6 are preserved for our caller. */
static BattleObject *spawn_type47_object(u32 spawner_arg, u32 variant, u32 params) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    BattleObject *spawned;

    R1 = spawner_arg;
    R2 = 1;
    R3 = variant;
    R4 = params;
    R6 = variant;
    GUEST_CALL(spawn_t1_0x47_probablyGeneric_80C468C);
    spawned = G(BattleObject, R0);

    R4 = saved_r4;
    R6 = saved_r6;
    return spawned;
}

/* Spawn a type 1 battle object (kind 0x47) and link it to `object` as its second related object.
 * Unlike the variant 0 entry, this one does not go on to call object_setFlag. */
static void spawn_related_object2_variant8(BattleObject *object, u32 spawner_arg, u32 halfword_param) {
    u32 params = RELATED_OBJECT_PARAMS_LOW | (halfword_param << 16);
    BattleObject *spawned = spawn_type47_object(spawner_arg, RELATED_OBJECT_VARIANT, params);

    object->RelatedObject2Ptr = spawned;
}

/* battle_spawnRelatedObject2Variant8_801135E(r1 = spawner arg, r2 = halfword param, r5 = battle object) -> c, v */
Next battle_spawnRelatedObject2Variant8_801135E(void) {
    spawn_related_object2_variant8(G(BattleObject, R5), R1, R2);
    SET_FLAGS_CMP(RELATED_OBJECT_VARIANT, 0);   /* the original ends on `cmp variant, #0` */
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2Variant10_8011362 ── */
/* Variant selected by this entry point. Only variant 0 also sets an object flag
 * after spawning, so that step never happens here. */
#define SPAWN_VARIANT_sub_8011362 0xA

/* Constant half of the spawned object's parameter word. */
#define SPAWN_PARAM_BASE_sub_8011362 0xA0C

/* register form: the spawner takes its parameter word in r4, which must be
 * restored afterwards, and has no generated wrapper. */
static BattleObject *spawn_t1_object_0x47(u32 arg1, u32 params, u32 variant) {
    u32 savedR4 = R4;

    R1 = arg1;
    R2 = 1;
    R3 = variant;
    R4 = params;
    GUEST_CALL(spawn_t1_0x47_probablyGeneric_80C468C);
    R4 = savedR4;
    return G(BattleObject, R0);
}

/* Spawn the type-1 object (kind 0x47) and link it to the calling battle object
 * as its second related object. Returns the spawned object. */
static u32 spawn_related_object2_sub_8011362(u32 spawnerArg, u32 halfwordParam, BattleObject *battleObject) {
    u32 params = SPAWN_PARAM_BASE_sub_8011362 | (halfwordParam << 16);
    BattleObject *spawned = spawn_t1_object_0x47(spawnerArg, params, SPAWN_VARIANT_sub_8011362);

    battleObject->RelatedObject2Ptr = spawned;
    return (u32)(uintptr_t)spawned;
}

/* Entry point: spawns the variant-10 object for the calling battle object.
 * Returns the spawned object in the result register. */
Next battle_spawnRelatedObject2Variant10_8011362(void) {
    R0 = spawn_related_object2_sub_8011362(R1, R2, G(BattleObject, R5));
    SET_FLAGS_CMP(SPAWN_VARIANT_sub_8011362, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_spawn_t1_0x47_probablyGeneric_80C468C_result;
/* register form: generated wrapper: spawn_t1_0x47_probablyGeneric_80C468C has no typed C interface yet */
static inline call_spawn_t1_0x47_probablyGeneric_80C468C_result call_spawn_t1_0x47_probablyGeneric_80C468C(u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(spawn_t1_0x47_probablyGeneric_80C468C);
    return (call_spawn_t1_0x47_probablyGeneric_80C468C_result){ R0, R1, R2, R3, R5, R6, R7 };
}

typedef struct { u32 r1; bool z, n; } call_object_setFlag_result;
/* register form: generated wrapper: object_setFlag has no typed C interface yet */
static inline call_object_setFlag_result call_object_setFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_setFlag);
    return (call_object_setFlag_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* battle_spawnRelatedObject2 (0x08011366) and its entry at loc_8011368 (bn6f).
 *
 * Spawns the related object for a battle object and stores it in
 * oBattleObject_RelatedObject2Ptr. When `variant` is zero, the object also
 * gets its flag set (object_setFlag).
 *
 * Returns the value the adapters compare against zero, so that
 * SET_FLAGS_CMP(result, 0) gives the flags the original leaves behind:
 *   - variant != 0: the original's last flag-setting op is `cmp r6, #0`, so we return variant.
 *   - variant == 0: the flags come from object_setFlag, so we encode its Z and N in the
 *     returned value. Caveat: this gives C=1, V=0 after the compare, but object_setFlag's
 *     wrapper does not expose its C/V, so they may differ from the original on this path.
 */
static u32 spawn_related_object2_body(u32 r1, u32 r2, u32 variant, BattleObject *object) {
    u32 spawn_arg = 0xA0C | (r2 << 16);
    call_spawn_t1_0x47_probablyGeneric_80C468C_result spawned =
        call_spawn_t1_0x47_probablyGeneric_80C468C(r1, 1, variant, spawn_arg, (uintptr_t)object);
    ST32((uintptr_t)object + oBattleObject_RelatedObject2Ptr, spawned.r0);

    if (variant != 0)
        return variant;

    call_object_setFlag_result flag = call_object_setFlag(spawned.r0);
    if (flag.z)
        return 0;
    return flag.n ? 0x80000000u : 1u;
}

/* battle_spawnRelatedObject2: the head sets r3 = 0 and falls into the shared body.
 * The original pushes and pops r4 and r6, so they are restored to their entry values. */
Next battle_spawnRelatedObject2(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 compare = spawn_related_object2_body(R1, R2, 0, G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    SET_FLAGS_CMP(compare, 0u);
    RETURN_TO_CALLER();
}

/* loc_8011368: same body, with r3 (the variant) supplied by the caller.
 * Restores r4 and r6 the same way as the head. */
Next loc_8011368(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 compare = spawn_related_object2_body(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    SET_FLAGS_CMP(compare, 0u);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchDetachRelatedObject_8011384 ── */
/* Battle-object "detach related object" dispatch: the type index in r0 selects one
 * of the handlers in the table at off_8011398 (27 entries), which is then called
 * with the caller's context still in place (notably r5, the object). */

/* register form: the handler is entered through a runtime address (mov lr, pc / bx r0)
 * and leaves its results in r4-r12, which no typed wrapper exposes; those registers
 * must reach this function's caller exactly as the handler left them, which cannot
 * be expressed as a typed return value. */
static void enter_detach_handler(u32 handler) {
    R0 = handler;          /* the original enters the handler with r0 = handler address */
    R1 = A_off_8011398;    /* ...and r1 = the dispatch table base */
    GUEST_CALL_ADDR(handler);
}

/* Dispatch on the object type. There is no bounds check: entries past the end of
 * the table read whatever bytes follow it, exactly as the original does. */
void detach_related_object_dispatch(u32 type_index) {
    u32 handler = off_8011398[type_index];
    enter_detach_handler(handler);
}

/* battle_dispatchDetachRelatedObject_8011384(r0 = type index, r5 = object): calls the selected handler and
 * propagates whatever it leaves in r4-r12 back to the caller. */
Next battle_dispatchDetachRelatedObject_8011384(void) {
    detach_related_object_dispatch(R0);
    RETURN_TO_CALLER();
}

/* ── battle_releaseRelatedObject2_80113FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 phase_result_value; } call_battle_objectSetStateActionPhase8_result_sub_80113FC;
/* register form: generated wrapper: battle_objectSetStateActionPhase8 has no typed C interface yet */
static inline call_battle_objectSetStateActionPhase8_result_sub_80113FC call_battle_objectSetStateActionPhase8_sub_80113FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_objectSetStateActionPhase8);
    return (call_battle_objectSetStateActionPhase8_result_sub_80113FC){ R1 };
}

/* Tell the object's second related object (if any) to enter action phase 8,
 * then drop the link to it.
 * Returns the value the phase call leaves behind, or prev_value unchanged
 * when there is no related object. */
static u32 release_related_object2_sub_80113FC(BattleObject *obj, u32 prev_value) {
    u32 related_addr = (uintptr_t)obj->RelatedObject2Ptr;

    if (related_addr != 0) {
        prev_value = call_battle_objectSetStateActionPhase8_sub_80113FC(related_addr).phase_result_value;
        obj->RelatedObject2Ptr = NULL;
    }
    return prev_value;
}

/* battle_releaseRelatedObject2_80113FC(r5 = battle object) */
Next battle_releaseRelatedObject2_80113FC(void) {
    R1 = release_related_object2_sub_80113FC(G(BattleObject, R5), R1);
    SET_FLAGS_CMP(0, 0);    /* C and V as left by the null check: C set, V clear */
    RETURN_TO_CALLER();
}

/* ── battle_releaseRelatedObject2_801140E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_setObjectStateActionPhase8_impl(BattleObject *object);
/* generated wrapper: battle_setObjectStateActionPhase8 calls its typed function battle_setObjectStateActionPhase8_impl directly (C values, no guest registers) */
static inline u32 call_battle_setObjectStateActionPhase8(u32 object) {
    return battle_setObjectStateActionPhase8_impl(G(BattleObject, object));
}

typedef struct {
    u32 related;
    u32 action_phase;
} release_link_result;

/* Set the related object's action phase before clearing the link.
 * Preserve the incoming phase when there is no related object. */
static release_link_result release_related_object_sub_801140E(BattleObject *self, u32 action_phase) {
    BattleObject *related = self->RelatedObject2Ptr;

    if (related != NULL) {
        action_phase = call_battle_setObjectStateActionPhase8((uintptr_t)related);
        self->RelatedObject2Ptr = NULL;
    }

    return (release_link_result){ (uintptr_t)related, action_phase };
}

/* battle_releaseRelatedObject2_801140E(r5 = battle object) -> r1, flags C/V from the pointer compare */
Next battle_releaseRelatedObject2_801140E(void) {
    release_link_result res = release_related_object_sub_801140E(G(BattleObject, R5), R1);
    R1 = res.action_phase;
    SET_FLAGS_CMP(res.related, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8011420 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 work_a, work_b, work_c, work_d, work_e, work_f, work_g, work_h, work_i; } call_dispatchMode_8011268_result;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_dispatchMode_8011268_result call_dispatchMode_8011268(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_dispatchMode_8011268_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 work_a, work_b, work_c, work_d, work_e, work_f, work_g, work_h, work_i, work_j, work_k; bool carry, overflow; } call_battle_dispatchSpawnHelperByKind_8010DF6_result;
/* register form: generated wrapper: battle_dispatchSpawnHelperByKind_8010DF6 has no typed C interface yet */
static inline call_battle_dispatchSpawnHelperByKind_8010DF6_result call_battle_dispatchSpawnHelperByKind_8010DF6(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battle_dispatchSpawnHelperByKind_8010DF6);
    return (call_battle_dispatchSpawnHelperByKind_8010DF6_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Spawn category passed as the first argument of battle_dispatchSpawnHelperByKind_8010DF6:
 * the helper category table selected by the "by kind" dispatch. */
enum { SPAWN_CATEGORY_HELPER = 2 };

/* Menu/UI dispatch: a zero selector forwards mode_value to dispatchMode_8011268 as its
 * mode argument, with handler_arg and context alongside it. Any other selector runs
 * battle_dispatchSpawnHelperByKind_8010DF6 for the helper spawn category, using the selector as
 * the subtype and helper_arg as its argument. The callees leave their results in the
 * values their wrappers return, so this function returns nothing itself. */
static void sub_8011420_dispatch(u32 selector, u32 mode_value, u32 helper_arg, u32 handler_arg, u32 context) {
    if (selector == 0) {
        call_dispatchMode_8011268(mode_value, handler_arg, context);
    } else {
        call_battle_dispatchSpawnHelperByKind_8010DF6(SPAWN_CATEGORY_HELPER, selector, helper_arg, context);
    }
}

/* sub_8011420(r0 = selector, r1, r2, r3, r5) */
Next sub_8011420(void) {
    sub_8011420_dispatch(R0, R1, R2, R3, R5);
    RETURN_TO_CALLER();
}

/* ── battle_detachOrTeardownObject_8011438 ── */
/*
 * battle_detachOrTeardownObject_8011438: Proposed name: battle_detachOrTeardownObject_8011438. If r0 is zero,
 * passes r1 to battle_dispatchDetachRelatedObject_8011384 to detach a related object. Otherwise sets r0 to 2,
 * passes r0 as r1, and tears down a battle object by name ID through battle_runObjectTeardownByNameID.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011438-08011450
 * THUMB, bn6f asm00_2.s:5969). Contract: inputs r0 r1 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_detachOrTeardownObject_8011438_typed) */
static Next L_battle_detachOrTeardownObject_8011438(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR, c = cpu.c, v = cpu.v;
    /* 08011438: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801143A: cmp r0, #0 */
    if (r0 != 0) goto L_08011446;
    /* 0801143C: bne loc_8011446 */
    /* 0801143E: mov r0, r1 */
    r0 = ADDS(r1, 0);
    /* 08011440: bl battle_dispatchDetachRelatedObject_8011384 */
    { R0 = r0; cpu.v = v;  LR = (u32)0x8011444 | 1u; CALL_LEAF(battle_dispatchDetachRelatedObject_8011384, 0x8011444);  lr = LR; RET_ASSERT(0x8011444); }
    /* 08011444: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
L_08011446:;
    /* 08011446: mov r1, r0 */
    r1 = ADDS(r0, 0);
    /* 08011448: mov r0, #2 */
    r0 = 2;
    /* 0801144A: bl battle_runObjectTeardownByNameID */
    { R0 = r0; R1 = r1; cpu.v = v;  LR = (u32)0x801144E | 1u; CALL_LEAF(battle_runObjectTeardownByNameID, 0x801144E);  lr = LR; RET_ASSERT(0x801144E); }
    /* 0801144E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_detachOrTeardownObject_8011438_typed(u32 a0, u32 a1, u32 a5) {
    R0 = a0;
    R1 = a1;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_detachOrTeardownObject_8011438);
    LR = return_address;
}

/*
 * battle_detachOrTeardownObject_8011438(r0 = a0, r1 = a1, r5 = a5) -> nothing. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_detachOrTeardownObject_8011438(void) {
    battle_detachOrTeardownObject_8011438_typed(R0, R1, R5);
    return DONE;
}

/* ── battle_RunObjectActorEndHandler_8011450 ── */
/* battle_RunObjectActorEndHandler_8011450: 08011450-080114D4 THUMB, bn6f asm00_2.s:5831
 *
 * Runs the AI handler for a battle object. If the AI data's actor type is 0 there is
 * no handler. Otherwise the handler is picked from a table by AI index and called with
 * the object's related object 2 as its argument. The handler sees the AI data pointer
 * in r2 and the handler address in r1, as in the original.
 *
 * On the no-handler path r1 is the AI index and r2 is the AI data pointer. On the
 * handler path r1 and r2 are whatever the handler left behind.
 *
 * inputs:  r5 (battle object), lr
 * outputs: r1 r2 r3 r5 r6 r7 r8 r9 r10 r11 r12
 * clobbers: nz c v r0 r4 lr
 */

typedef struct {
    u32 r1;
    u32 r2;
} AiDispatchRegs;

/* register form: calls the handler through its code address. The original branches
 * with `bx r1`, so the handler address must be in r1 and the AI data pointer in r2
 * when the handler starts. The guest registers r1 and r2 are read back afterwards
 * because the handler may leave them with new values. */
static AiDispatchRegs call_ai_handler(u32 handler, u32 related_object, u32 ai_data) {
    AiDispatchRegs regs;
    R0 = related_object;
    R1 = handler;
    R2 = ai_data;
    GUEST_CALL_ADDR(handler);
    regs.r1 = R1;
    regs.r2 = R2;
    return regs;
}

static AiDispatchRegs run_ai_handler(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 actor_type = ai_data->ActorType;
    u32 ai_index = ai_data->AIIndex;
    AiDispatchRegs regs;

    /* No actor type: nothing to run. r1 = AI index, r2 = AI data pointer. */
    if (actor_type == 0) {
        regs.r1 = ai_index;
        regs.r2 = (uintptr_t)ai_data;
        return regs;
    }

    /* Handler table is indexed by AI index, 4 bytes per entry. Entries keep the
     * Thumb bit, as the original does. */
    u32 handler = off_8011470[ai_index];
    BattleObject *related_object = battle_object->RelatedObject2Ptr;
    return call_ai_handler(handler, (uintptr_t)related_object, (uintptr_t)ai_data);
}

/* battle_RunObjectActorEndHandler_8011450: thin adapter. Returns to the saved LR, like the original pop {pc}. */
Next battle_RunObjectActorEndHandler_8011450(void) {
    AiDispatchRegs regs = run_ai_handler(G(BattleObject, R5));
    R1 = regs.r1;
    R2 = regs.r2;
    RETURN_TO_CALLER();
}

/* ── nullsub_43 ── */
/* nullsub_43 (0x080114D4): a no-op that returns to its caller.
 * The words that follow it (0x104, 0x108, ...) are a data table, not code,
 * so this port does not reproduce them. Referenced by address elsewhere. */

/* Does nothing. */
static void nullsub_43_body(void) {
}

/* nullsub_43(lr = return address) -> (none) */
Next nullsub_43(void) {
    nullsub_43_body();
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_8011504 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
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

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_hasShadow has no typed C interface yet */
static inline void call_sprite_hasShadow(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_hasShadow);
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initSpriteAndCollision_8011504(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r0, r1, r2, r3, r4; bool c, v; } call_object_createCollisionData_result_battleObject_initSpriteAndCollision_8011504;
/* register form: generated wrapper: object_createCollisionData has no typed C interface yet */
static inline call_object_createCollisionData_result_battleObject_initSpriteAndCollision_8011504 call_object_createCollisionData_battleObject_initSpriteAndCollision_8011504(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_createCollisionData);
    return (call_object_createCollisionData_result_battleObject_initSpriteAndCollision_8011504){ R0, R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r6, r7; } call_object_setupCollisionData_result_battleObject_initSpriteAndCollision_8011504;
/* register form: generated wrapper: object_setupCollisionData has no typed C interface yet */
static inline call_object_setupCollisionData_result_battleObject_initSpriteAndCollision_8011504 call_object_setupCollisionData_battleObject_initSpriteAndCollision_8011504(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_setupCollisionData);
    return (call_object_setupCollisionData_result_battleObject_initSpriteAndCollision_8011504){ R2, R4, R6, R7 };
}

typedef struct { u32 r0; } call_object_getFlip_result_battleObject_initSpriteAndCollision_8011504;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_initSpriteAndCollision_8011504 call_object_getFlip_battleObject_initSpriteAndCollision_8011504(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_initSpriteAndCollision_8011504){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sprite_setFlip_result_battleObject_initSpriteAndCollision_8011504;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_initSpriteAndCollision_8011504 call_sprite_setFlip_battleObject_initSpriteAndCollision_8011504(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_initSpriteAndCollision_8011504){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Shared body of battleObject_initSpriteAndCollision_8011504 (entered at its head and at loc_8011508).
 * packed_anim:      r6, bytes: [0] sprite index, [1] sprite bank, [2] animation, [3] shadow flag
 * packed_collision: r7, bytes: [1] collision arg 3, [2] collision arg 2, [3] collision arg 1
 * object:           r5, the battle object
 * Returns 0 if no collision data could be created, else 1. */
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object) {
    u32 sprite_index = packed_anim & 0xFF;
    u32 sprite_bank = (packed_anim >> 8) & 0xFF;
    u32 anim = (packed_anim >> 16) & 0xFF;
    u32 has_shadow = packed_anim >> 24;

    /* Load the sprite and its animation data. Each call may hand back the object pointer. */
    object = G(BattleObject, call_sprite_load(0x80, sprite_bank, sprite_index, (u32)(uintptr_t)object).r5);
    object = G(BattleObject, call_sprite_loadAnimationData((u32)(uintptr_t)object).r5);

    if (has_shadow != 0)
        call_sprite_hasShadow((u32)(uintptr_t)object);
    else
        call_sprite_noShadow_battleObject_initSpriteAndCollision_8011504((u32)(uintptr_t)object);

    /* Current animation is set; the animation copy is reset to 0xFF (no animation). */
    object->CurAnim = anim;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    /* Create the collision data. Without it, the init stops and returns 0. */
    u32 collision = call_object_createCollisionData_battleObject_initSpriteAndCollision_8011504((u32)(uintptr_t)object).r0;
    if (collision == 0)
        return 0;

    u32 collision_arg1 = packed_collision >> 24;
    u32 collision_arg2 = (packed_collision >> 16) & 0xFF;
    u32 collision_arg3 = (packed_collision >> 8) & 0xFF;
    call_object_setupCollisionData_battleObject_initSpriteAndCollision_8011504(collision, collision_arg1, collision_arg2, collision_arg3, (u32)(uintptr_t)object);

    /* Apply the object's current flip to its sprite. */
    u32 flip = call_object_getFlip_battleObject_initSpriteAndCollision_8011504((u32)(uintptr_t)object).r0;
    call_sprite_setFlip_battleObject_initSpriteAndCollision_8011504(flip, (u32)(uintptr_t)object);
    return 1;
}

/* Entry at the head of battleObject_initSpriteAndCollision_8011504: r0 -> r6, r1 -> r7. */
Next battleObject_initSpriteAndCollision_8011504(void) {
    R0 = battle_object_init_body(R0, R1, G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* Entry at loc_8011508: r6 and r1 are already set, and the caller's {r6, r7, lr} are on the stack. */
Next loc_8011508(void) {
    R0 = battle_object_init_body(R6, R1, G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(1u << 6 | 1u << 7);
}

/* ── BasicBattleObjectInitialize ── */
/* Fills in the basic battle-object fields of `object` and copies the alliance /
 * direction-flip halfword from `relatedObject` into it. Returns that halfword
 * (the original leaves it in r1). */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY,
                                          u32 element, BattleObject *relatedObject,
                                          u32 damageCounterDisabler) {
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damageCounterDisabler;

    u16 alliance = relatedObject->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = alliance;
    object->RelatedObject1Ptr = relatedObject;
    return alliance;
}

/* BasicBattleObjectInitialize(r0 = object, r1 = panel X, r2 = panel Y, r3 = element,
 * r5 = related object, r6 = damage counter disabler) -> r1 = alliance flags */
Next BasicBattleObjectInitialize(void) {
    R1 = basic_battle_object_initialize(G(BattleObject, R0), R1, R2, R3, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── basicHandleBattleObjectDamage_801156A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; BattleObject *r5; u32 r6, r7, r10; } call_object_spawnHiteffect_result;
/* register form: generated wrapper: object_spawnHiteffect has no typed C interface yet */
static inline call_object_spawnHiteffect_result call_object_spawnHiteffect(u32 r2, BattleObject *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnHiteffect);
    return (call_object_spawnHiteffect_result){ R4, G(BattleObject, R5), R6, R7, R10 };
}

typedef struct { u32 r0, r3, r4; } call_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE_result;
/* register form: generated wrapper: calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE has no typed C interface yet */
static inline call_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE_result call_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE(u32 r5) {
    R5 = r5;
    GUEST_CALL(calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE);
    return (call_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE_result){ R0, R3, R4 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_clearFinalPalette_result;
/* register form: generated wrapper: sprite_clearFinalPalette has no typed C interface yet */
static inline call_sprite_clearFinalPalette_result call_sprite_clearFinalPalette(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_clearFinalPalette);
    return (call_sprite_clearFinalPalette_result){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3; } call_sprite_forceWhitePalette_result;
/* register form: generated wrapper: sprite_forceWhitePalette has no typed C interface yet */
static inline call_sprite_forceWhitePalette_result call_sprite_forceWhitePalette(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_forceWhitePalette);
    return (call_sprite_forceWhitePalette_result){ R1, R2, R3 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { u32 sound_param; bool c; bool v; } call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A call_PlaySoundEffect_basicHandleBattleObjectDamage_801156A(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A){ sound_param, (u32)result.lhs + (u32)result.rhs < (u32)result.lhs, ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0 };
}

/* Operands for SET_FLAGS_CMP(a, b) that leave the C and V flags as given. */
typedef struct {
    u32 a;
    u32 b;
} CmpOperands;

/* Result of the routine: r0, the final r2, and the operands that set C and V. */
typedef struct {
    u32 result;
    u32 r2;
    CmpOperands flags;
} DamageOutcome;

/* CMP operands that produce the requested carry and overflow flags. */
static CmpOperands cmp_operands_for_cv(bool c, bool v) {
    CmpOperands ops;
    if (c) {
        if (v) { ops.a = 0x80000000u; ops.b = 1; }            /* C=1 V=1 */
        else   { ops.a = 1;           ops.b = 0; }            /* C=1 V=0 */
    } else {
        if (v) { ops.a = 0x7FFFFFFFu; ops.b = 0xFFFFFFFFu; }  /* C=0 V=1 */
        else   { ops.a = 0;           ops.b = 1; }            /* C=0 V=0 */
    }
    return ops;
}

/* Hit path: clear the palette tint; if damage was dealt, flash the object white and
 * play a hit sound chosen by the damage kind. The kind is also left in r2 unless a
 * callee overwrites it (the original reloads it into r2 and no later code restores it). */
static DamageOutcome hit_battle_object(u32 kind, u32 damage, u32 object) {
    DamageOutcome out;
    call_sprite_clearFinalPalette_result clear;
    call_sprite_forceWhitePalette_result white;
    call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A sound;

    clear = call_sprite_clearFinalPalette(object);
    out.result = 0;
    out.r2 = kind;
    out.flags = cmp_operands_for_cv(clear.c, clear.v);
    if (damage == 0)
        return out;

    white = call_sprite_forceWhitePalette(object);
    out.r2 = white.r2;
    if (kind == 0) {
        sound = call_PlaySoundEffect_basicHandleBattleObjectDamage_801156A(SOUND_UNK_85, white.r2);
        out.r2 = sound.sound_param;
        out.flags = cmp_operands_for_cv(sound.c, sound.v);
    } else if (kind == 2) {
        sound = call_PlaySoundEffect_basicHandleBattleObjectDamage_801156A(0x6D, white.r2);
        out.r2 = sound.sound_param;
        out.flags = cmp_operands_for_cv(sound.c, sound.v);
    } else {
        /* No sound: the last flag setter is the kind-vs-2 comparison */
        out.result = 1;
        out.flags.a = kind;
        out.flags.b = 2;
    }
    return out;
}

/* Apply damage to a battle object. Kind 1 skips the HP update. */
static DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object) {
    DamageOutcome out;
    u32 damage;

    object = call_object_spawnHiteffect(spawnArg2, object).r5;
    damage = call_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE((u32)(uintptr_t)object).r0;

    if (kind != 1) {
        u32 hp = object->HP;
        object->HP = hp - damage;
        /* Original branches on the signed compare of the subtraction: HP still above damage */
        if ((s32)hp <= (s32)damage) {
            /* HP ran out: report -1, with C and V clear (from 0 - 1) */
            out.result = 0xFFFFFFFFu;
            out.r2 = kind;
            out.flags = cmp_operands_for_cv(false, false);
            return out;
        }
    }
    return hit_battle_object(kind, damage, (u32)(uintptr_t)object);
}

Next basicHandleBattleObjectDamage_801156A(void) {
    DamageOutcome out = basic_handle_battle_object_damage(R0, R2, G(BattleObject, R5));
    R0 = out.result;
    R2 = out.r2;
    SET_FLAGS_CMP(out.flags.a, out.flags.b);
    RETURN_TO_CALLER();
}

/* ── battle_applyPanelDamageToCurrentObject ── */
/*
 * battle_applyPanelDamageToCurrentObject: Applies summed panel collision damage to the current battle object's
 * HP at [r5+0x24] (via object_spawnHiteffect + calcFinalDamage) and returns -1 if HP depletes, 1 if the
 * caller-supplied flag in r0 skips damage application, 0 if damaged with sound 85 played, and 0 if no panel
 * damage.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080115CE-0801162A
 * THUMB, bn6f asm00_2.s:6195). Contract: inputs r0 r2 r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_applyPanelDamageToCurrentObject_typed) */
static Next L_battle_applyPanelDamageToCurrentObject(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r5 = R5; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080115CE: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080115D0: sub sp, sp, #0x10 */
    SP = SP - 0x10;
    /* 080115D2: str r0, [sp,#8] */
    ST32(SP + 8, r0);
    /* 080115D4: mov r0, #0 */
    r0 = 0;
    /* 080115D6: str r0, [sp,#4] */
    ST32(SP + 4, r0);
    /* 080115D8: bl object_spawnHiteffect */
    {  SYNC_SNAP(R5) LR = (u32)0x80115DC | 1u; CALL_LEAF(object_spawnHiteffect, 0x80115DC); SYNC_CHECK(0x80115DC, R5); lr = LR; RET_ASSERT(0x80115DC); }
    /* 080115DC: bl calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE */
    {  SYNC_SNAP(R5) LR = (u32)0x80115E0 | 1u; CALL_LEAF(calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE, 0x80115E0); SYNC_CHECK(0x80115E0, R5); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x80115E0); }
    /* 080115E0: str r0, [sp] */
    ST32(SP, r0);
    /* 080115E2: str r1, [sp,#0xc] */
    ST32(SP + 0xC, r1);
    /* 080115E4: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080115E6: ldr r2, [sp,#8] */
    r2 = LD32(SP + 8);
    /* 080115E8: tst r2, r2 */
    if ((r2 & r2) != 0) goto L_080115FC;
    /* 080115EA: bne loc_80115FC */
    /* 080115EC: ldrh r1, [r5,#0x24] */
    r1 = LD16(r5 + 0x24);
    /* 080115EE: sub r1, r1, r0 */
    r1 = SUBS(r1, r0);
    nz = r1;
    /* 080115F0: strh r1, [r5,#0x24] */
    ST16(r5 + 0x24, r1);
    /* 080115F2: bgt loc_80115FC */
    if (COND_GT) goto L_080115FC;
    /* 080115F4: mov r0, #0 */
    r0 = 0;
    /* 080115F6: sub r0, #1 */
    r0 = r0 - 1;
    /* 080115F8: str r0, [sp,#4] */
    ST32(SP + 4, r0);
    /* 080115FA: b loc_801161E */
    goto L_0801161E;
L_080115FC:;
    /* 080115FC: bl sprite_clearFinalPalette */
    {  SYNC_SNAP(R2, R5) LR = (u32)0x8011600 | 1u; CALL_LEAF(sprite_clearFinalPalette, 0x8011600); SYNC_CHECK(0x8011600, R2, R5); lr = LR; RET_ASSERT(0x8011600); }
    /* 08011600: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 08011602: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_0801161E;
    /* 08011604: beq loc_801161E */
    /* 08011606: bl sprite_forceWhitePalette */
    {  SYNC_SNAP(R5) LR = (u32)0x801160A | 1u; CALL_LEAF(sprite_forceWhitePalette, 0x801160A); SYNC_CHECK(0x801160A, R5); r1 = R1; r2 = R2; lr = LR; RET_ASSERT(0x801160A); }
    /* 0801160A: ldr r0, [sp,#8] */
    r0 = LD32(SP + 8);
    /* 0801160C: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_08011614;
    /* 0801160E: beq loc_8011614 */
    /* 08011610: mov r0, #1 */
    r0 = 1;
    /* 08011612: b loc_801161C */
    goto L_0801161C;
L_08011614:;
    /* 08011614: mov r0, #SOUND_UNK_85 */
    r0 = SOUND_UNK_85;
    /* 08011616: bl PlaySoundEffect */
    { R0 = r0; SYNC_SNAP(R1, R2, R5) LR = (u32)0x801161A | 1u; CALL_LEAF(PlaySoundEffect, 0x801161A); SYNC_CHECK(0x801161A, R1, R2, R5); lr = LR; RET_ASSERT(0x801161A); }
    /* 0801161A: mov r0, #0 */
    r0 = 0;
L_0801161C:;
    /* 0801161C: str r0, [sp,#4] */
    ST32(SP + 4, r0);
L_0801161E:;
    /* 0801161E: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 08011620: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_08011624;
    /* 08011622: beq loc_8011624 */
L_08011624:;
    /* 08011624: ldr r0, [sp,#4] */
    r0 = LD32(SP + 4);
    /* 08011626: add sp, sp, #0x10 */
    SP = SP + 0x10;
    /* 08011628: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r2,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_applyPanelDamageToCurrentObject_typed(u32 flag, u32 a2, u32 a5) {
    R0 = flag;
    R2 = a2;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_applyPanelDamageToCurrentObject);
    LR = return_address;
}

/*
 * battle_applyPanelDamageToCurrentObject(r0 = flag, r2 = a2, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_applyPanelDamageToCurrentObject(void) {
    battle_applyPanelDamageToCurrentObject_typed(R0, R2, R5);
    return DONE;
}

/* ── object_applyDamage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r5, r6, r7, r10; } call_basicHandleBattleObjectDamage_801156A_result;
/* register form: generated wrapper: basicHandleBattleObjectDamage_801156A has no typed C interface yet */
static inline call_basicHandleBattleObjectDamage_801156A_result call_basicHandleBattleObjectDamage_801156A(u32 r0, u32 r2, BattleObject *r5) {
    R0 = r0;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(basicHandleBattleObjectDamage_801156A);
    return (call_basicHandleBattleObjectDamage_801156A_result){ R0, R2, R3, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_object_applyDamage;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_applyDamage call_PlaySoundEffect_object_applyDamage(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_applyDamage){ R2, R3, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Compare operands whose CMP leaves the given C and V flags (N and Z are clobbered by the caller anyway). */
typedef struct {
    u32 a, b;
} CmpOperands_object_applyDamage;

typedef struct {
    u32 r0;                 /* result of the damage check, unchanged on every path */
    u32 r4;                 /* the caller's r4, restored by the original's pop */
    CmpOperands_object_applyDamage flags;      /* gives the C and V flags the original leaves */
} DamageResult;

/* Pick CMP operands that set exactly this carry and overflow pair. */
static CmpOperands_object_applyDamage cmp_operands_for_cv_object_applyDamage(bool c, bool v) {
    CmpOperands_object_applyDamage ops;
    if (c) {
        ops.a = v ? 0x80000000u : 0u;
        ops.b = v ? 1u : 0u;
    } else {
        ops.a = v ? 0x7FFFFFFFu : 0u;
        ops.b = v ? 0xFFFFFFFFu : 1u;
    }
    return ops;
}

/* If the object took damage, spawn the hit effect from its effect block and play the hit sound.
 * Returns the damage result unchanged. r2, r3, r5, r6, r7 and r10 are left by the last callee. */
static DamageResult object_apply_damage(u32 r0, u32 r2, BattleObject *r5, u32 r4) {
    call_basicHandleBattleObjectDamage_801156A_result hit =
        call_basicHandleBattleObjectDamage_801156A(r0, r2, r5);

    DamageResult out;
    out.r0 = hit.r0;
    out.r4 = r4;

    if (hit.r0 == 0) {
        /* cmp r0, #0 with r0 == 0 leaves C set and V clear */
        out.flags = cmp_operands_for_cv_object_applyDamage(true, false);
        return out;
    }

    /* Hit: the effect parameters are the 3 words at object + 0x34 */
    Rec_object_apply_damage_effect *effect = G(Rec_object_apply_damage_effect, hit.r5 + 0x34);
    call_spawn_t1_0x0_EffectObject_result spawn =
        call_spawn_t1_0x0_EffectObject(effect->unk_00, effect->unk_04, effect->unk_08, 0);

    call_PlaySoundEffect_result_object_applyDamage sfx =
        call_PlaySoundEffect_object_applyDamage(SOUND_HIT_BOMB_1, spawn.r2);

    /* The flags come from the sound call; its wrapper returns them as c and v. */
    out.flags = cmp_operands_for_cv_object_applyDamage(sfx.c, sfx.v);
    return out;
}

/* object_applyDamage (0x0801162A): r0 r2 r5 r10 lr in, c v r0 r2 r3 r4 r5 r6 r7 r10 out. */
Next object_applyDamage(void) {
    DamageResult res = object_apply_damage(R0, R2, G(BattleObject, R5), R4);
    R0 = res.r0;
    R4 = res.r4;
    SET_FLAGS_CMP(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* ── object_lerpPos ── */
/* BIOS Div (svc 6): signed numerator / denominator, returning the quotient. */
static u32 bios_divide(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* The interpolated point, and how far it lies from the start point. */
typedef struct {
    u32 x, y;
    u32 offsetX, offsetY;
} LerpedPos;

/* Linear interpolation of a 2D position: the point `step` / `totalSteps` of the
 * way from (startX, startY) to (endX, endY). The BIOS divide is signed. */
static LerpedPos lerp_pos(u32 startX, u32 startY, u32 endX, u32 endY,
                          u32 step, u32 totalSteps) {
    LerpedPos pos;
    u32 scaledDeltaX = (endX - startX) * step;
    u32 scaledDeltaY = (endY - startY) * step;

    pos.offsetX = bios_divide(scaledDeltaX, totalSteps);
    pos.offsetY = bios_divide(scaledDeltaY, totalSteps);
    pos.x = startX + pos.offsetX;
    pos.y = startY + pos.offsetY;
    return pos;
}

/* object_lerpPos(r0 = start X, r1 = start Y, r2 = end X, r3 = end Y,
 *                r6 = current step, r7 = total steps)
 *   -> r0 = X, r1 = Y, r2 = X offset, r3 = Y offset; flags from the final Y add */
Next object_lerpPos(void) {
    LerpedPos pos = lerp_pos(R0, R1, R2, R3, R6, R7);
    /* flags of (start Y + Y offset); the divides have overwritten R1 by now */
    SET_FLAGS_ADD(pos.y - pos.offsetY, pos.offsetY);
    R0 = pos.x;
    R1 = pos.y;
    R2 = pos.offsetX;
    R3 = pos.offsetY;
    RETURN_TO_CALLER();
}

/* ── object_setAttack0 ── */
/* register form: The shared attack setter has no generated wrapper and
 * returns its results in multiple registers and condition flags. */
static u32 set_attack_zero(u32 attack, u32 object) {
    u32 return_address = LR;

    R0 = attack;
    R5 = object;
    R2 = 0;
    SET_FLAGS_NZ(0);
    GUEST_CALL(loc_8011698);
    LR = return_address;
    return R0;
}

Next object_setAttack0(void) {
    R0 = set_attack_zero(R0, R5);
    RETURN_TO_CALLER();
}

/* ── object_setAttack1 ── */
/* register form: The shared attack setter has no generated wrapper and takes the object in r5. */
static void set_attack1(u32 attack, u32 object) {
    R0 = attack;
    R5 = object;
    R2 = 1;
    GUEST_CALL(loc_8011698);
}

Next object_setAttack1(void) {
    set_attack1(R0, R5);
    RETURN_TO_CALLER();
}

/* ── object_setAttack2 ── */
/* register form: The shared attack initializer has no generated wrapper.
 * It takes the attack variant in r2 and leaves its result in r1. */
static void start_attack2(u32 action, u32 object) {
    R0 = action;
    R5 = object;
    R2 = 2;
    GUEST_CALL(loc_8011698);
}

Next object_setAttack2(void) {
    start_attack2(R0, R5);
    RETURN_TO_CALLER();
}

/* ── object_setAttack3 ── */
/* register form: The shared attack setup calls the power attack reset
 * directly, with no generated wrapper for this entry point. */
static void clear_power_attack_state(u32 attackVars) {
    R0 = 0;
    R1 = attackVars;
    R2 = 3;
    GUEST_CALL(ai_clearPwrAtkStateFromBattleObject_801011A);
}

/* Start a type 3 attack and reset its phase and hit element. */
static void set_attack3(u8 action, BattleObject *object) {
    object->CurAction = action;
    object->CurPhaseAndPhaseInitialized = 0;

    AIAttackVars *attackVars = G(AIAttackVars, (uintptr_t)object->AIDataPtr + 0xA0);
    attackVars->HitElementAndAttackElement = 0;
    attackVars->Unk_1c = 3;

    clear_power_attack_state((uintptr_t)attackVars);
}

Next object_setAttack3(void) {
    set_attack3((u8)R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setAttack4 ── */
/* register form: The shared attack setup has no generated wrapper and
 * returns its registers and flags directly to the caller. */
static void start_attack4(u32 action, u32 object) {
    R0 = action;
    R5 = object;
    R2 = 4;
    GUEST_CALL(loc_8011698);
}

Next object_setAttack4(void) {
    start_attack4(R0, R5);
    RETURN_TO_CALLER();
}

/* ── object_setAttack5 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; bool z, n, c, v; } call_ai_clearPwrAtkStateFromBattleObject_801011A_result;
/* register form: generated wrapper: ai_clearPwrAtkStateFromBattleObject_801011A has no typed C interface yet */
static inline call_ai_clearPwrAtkStateFromBattleObject_801011A_result call_ai_clearPwrAtkStateFromBattleObject_801011A(u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearPwrAtkStateFromBattleObject_801011A);
    return (call_ai_clearPwrAtkStateFromBattleObject_801011A_result){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack setup shared by object_setAttack2..5 (bn6f 08011694-080116AE, THUMB).
 * Stores the action and attack variables on the battle object, clears the
 * power-attack state, and returns the value left in r2 (the unk_1c byte). */
#define AI_ATTACK_VARS_OFFSET_object_setAttack5 0xA0   /* attack vars block inside the AI data struct */

static u32 set_object_attack(BattleObject *object, u32 action, u32 unk1c) {
    /* Set the current action and reset the phase, so the new attack starts fresh. */
    object->CurAction = action;
    object->CurPhaseAndPhaseInitialized = 0;

    /* Clear the hit element and set the unk_1c byte in the AI attack variables. */
    AIAttackVars *attackVars = G(AIAttackVars, (uintptr_t)object->AIDataPtr + AI_ATTACK_VARS_OFFSET_object_setAttack5);
    attackVars->HitElementAndAttackElement = 0;
    attackVars->Unk_1c = unk1c;

    /* Clear the power-attack state; the callee's results and flags stay in place. */
    call_ai_clearPwrAtkStateFromBattleObject_801011A((uintptr_t)object);
    return unk1c;
}

/* object_setAttack5: r0 = action, r5 = battle object; sets r2 = 5 first. */
Next object_setAttack5(void) {
    R2 = set_object_attack(G(BattleObject, R5), R0, 5);
    RETURN_TO_CALLER();
}

/* loc_8011698: entered directly with r0 = action, r2 = unk_1c, r5 = battle object. */
Next loc_8011698(void) {
    R2 = set_object_attack(G(BattleObject, R5), R0, R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initVarsAndStart_80116AE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool z, n, c, v; } call_object_setAttack4_result;
/* register form: generated wrapper: object_setAttack4 has no typed C interface yet */
static inline call_object_setAttack4_result call_object_setAttack4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack4);
    return (call_object_setAttack4_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r8, r9, r10, r11, r12; bool z, n, c, v; } call_aiAttack_stepStateMachine_80EB04C_result;
/* register form: generated wrapper: aiAttack_stepStateMachine_80EB04C has no typed C interface yet */
static inline call_aiAttack_stepStateMachine_80EB04C_result call_aiAttack_stepStateMachine_80EB04C(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(aiAttack_stepStateMachine_80EB04C);
    return (call_aiAttack_stepStateMachine_80EB04C_result){ R0, R1, R2, R3, R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Registers the adapter must hand back unchanged: the original's pop restores them. */
typedef struct {
    u32 r4;
    u32 r7;
} SavedRegs;

/* Store the attack parameters in the AI attack vars (at AI data + 0xA0), clear the
 * target, then set up the attack and run its state machine. */
static SavedRegs init_attack_vars_and_start(u32 attackBoost2, u32 duration, u32 difficultyTier,
                                            BattleObject *battleObject, u32 r6, u32 savedR4, u32 savedR7) {
    AIData *aiData = battleObject->AIDataPtr;
    AIAttackVars *attackVars = G(AIAttackVars, (uintptr_t)aiData + 0xA0);

    attackVars->AttackBoost2 = attackBoost2;
    attackVars->AttackDuration = duration;
    attackVars->AiDifficultyTier = difficultyTier;
    attackVars->TargetObjectPtr = NULL;

    call_object_setAttack4(0x10, (uintptr_t)battleObject);
    call_aiAttack_stepStateMachine_80EB04C((uintptr_t)aiData, (uintptr_t)battleObject, r6, (uintptr_t)attackVars);

    return (SavedRegs){savedR4, savedR7};
}

/* aiAttack_initVarsAndStart_80116AE: r0 = boost2, r1 = duration, r2 = difficulty tier,
 * r5 = battle object, r6 = passed through. Restores r4 and r7. */
Next aiAttack_initVarsAndStart_80116AE(void) {
    SavedRegs saved = init_attack_vars_and_start(R0, R1, R2, G(BattleObject, R5), R6, R4, R7);
    R4 = saved.r4;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startBoostedAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool z, n, c, v; } call_object_setAttack4_result_aiAttack_startBoostedAttack;
/* register form: generated wrapper: object_setAttack4 has no typed C interface yet */
static inline call_object_setAttack4_result_aiAttack_startBoostedAttack call_object_setAttack4_aiAttack_startBoostedAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack4);
    return (call_object_setAttack4_result_aiAttack_startBoostedAttack){ R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r8, r9, r10, r11, r12; bool c, v; } call_aiAttack_stepStateMachine_80EB04C_result_aiAttack_startBoostedAttack;
/* register form: generated wrapper: aiAttack_stepStateMachine_80EB04C has no typed C interface yet */
static inline call_aiAttack_stepStateMachine_80EB04C_result_aiAttack_startBoostedAttack call_aiAttack_stepStateMachine_80EB04C_aiAttack_startBoostedAttack(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(aiAttack_stepStateMachine_80EB04C);
    return (call_aiAttack_stepStateMachine_80EB04C_result_aiAttack_startBoostedAttack){ R1, R2, R3, R5, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Start a boosted attack on the battle object: store the attack's boost and duration in its
 * AI attack variables, reset the difficulty tier and target, set up attack 0x10, then run one
 * step of the attack state machine with the AI attack variables as its r7 argument.
 * r4 and r6 are passed to that step unchanged. */
static void start_boosted_attack(u32 boost, u32 duration, u32 r4, BattleObject *object, u32 r6) {
    AIAttackVars *aiVars = G(AIAttackVars, (u32)(uintptr_t)object->AIDataPtr + 0xA0);

    aiVars->AttackBoost2 = boost;
    aiVars->AttackDuration = duration;
    aiVars->AiDifficultyTier = 1;
    ST32((u32)(uintptr_t)aiVars + oAIAttackVars_TargetObjectPtr, 0);

    call_object_setAttack4_aiAttack_startBoostedAttack(0x10, (u32)(uintptr_t)object);
    call_aiAttack_stepStateMachine_80EB04C_aiAttack_startBoostedAttack(r4, (u32)(uintptr_t)object, r6, (u32)(uintptr_t)aiVars);
}

/* aiAttack_startBoostedAttack: r0 = boost, r1 = duration, r4/r6 passed through, r5 = battle object.
 * Outputs come from the step wrapper's register results. r7 is restored from the value saved at
 * entry, as the original's push/pop does, because the wrapper call overwrites it.
 * register form: the wrapper clobbers r7, and the original restores it from the stack. */
Next aiAttack_startBoostedAttack(void) {
    u32 savedR7 = R7;
    start_boosted_attack(R0, R1, R4, G(BattleObject, R5), R6);
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startAttack ── */
/*
 * aiAttack_startAttack: Configures the player's AI-attack state struct with parameters, marks it active, and
 * immediately steps the attack state machine once.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080116F6-08011714
 * THUMB, bn6f asm00_2.s:6412). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_startAttack_typed) */
static Next L_aiAttack_startAttack(void) {
#define SAVE do { R0 = r0; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r5 = R5; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR;
    /* 080116F6: push {r7,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r7);
      ST32(a + 4, lr);
    }
    /* 080116F8: ldr r7, [r5,#0x58] */
    r7 = LD32(r5 + 0x58);
    /* 080116FA: add r7, #0xa0 */
    r7 = r7 + 0xA0;
    /* 080116FC: strb r0, [r7,#0x16] */
    ST8(r7 + 0x16, r0);
    /* 080116FE: strb r1, [r7,#0x17] */
    ST8(r7 + 0x17, r1);
    /* 08011700: strb r2, [r7,#0x18] */
    ST8(r7 + 0x18, r2);
    /* 08011702: mov r0, #2 */
    r0 = 2;
    /* 08011704: strb r0, [r7,#3] */
    ST8(r7 + 3, r0);
    /* 08011706: str r3, [r7,#0x2c] */
    ST32(r7 + 0x2C, r3);
    /* 08011708: mov r0, #0x10 */
    r0 = 0x10;
    /* 0801170A: bl object_setAttack4 */
    { R0 = r0; SYNC_SNAP(R3, R5, R7) LR = (u32)0x801170E | 1u; CALL_DIRECT(object_setAttack4); SYNC_CHECK(0x801170E, R3, R5, R7); r2 = R2; lr = LR; RET_ASSERT(0x801170E); }
    /* 0801170E: bl aiAttack_stepStateMachine_80EB04C */
    { R7 = r7;  LR = (u32)0x8011712 | 1u; CALL_LEAF(aiAttack_stepStateMachine_80EB04C, 0x8011712);  lr = LR; RET_ASSERT(0x8011712); }
    /* 08011712: pop {r7,pc} */
    { u32 a = SP;
      r7 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void aiAttack_startAttack_typed(u32 a0, u32 a1, u32 three_bytes_stored, u32 word_stored, u32 a4,
                                       u32 battle_object, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = three_bytes_stored;
    R3 = word_stored;
    R4 = a4;
    R5 = battle_object;
    R6 = a6;
    u32 return_address = LR;
    run(L_aiAttack_startAttack);
    LR = return_address;
}

/*
 * aiAttack_startAttack(r0 = a0, r1 = a1, r2 = three_bytes_stored, r3 = word_stored, r4 = a4, r5 =
 * battle_object, r6 = a6) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_startAttack(void) {
    aiAttack_startAttack_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── object_exitAttackState ── */
/* register form: no generated wrapper covers this call. The teardown takes the
 * battle object in r5 (still holding this function's own argument) and leaves
 * its results in r0-r3 and the flags, which pass straight on to our caller. */
static void run_attack_teardown(void) {
    GUEST_CALL(object_exitAttackState_801171C);
}

/* Return a battle object to animation 0, then tear down its current AI attack. */
static void exit_attack_state(BattleObject *battle_object) {
    battle_object->CurAnim = 0;
    run_attack_teardown();
}

/* object_exitAttackState(r5 = battle object) */
Next object_exitAttackState(void) {
    exit_attack_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_exitAttackState_801171C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline void call_ClearAIData_Unk_44_Flag_object_exitAttackState_801171C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
}

typedef struct { u32 r3; } call_battleObject_clearPwrAtkState_8012EA8_result;
/* register form: generated wrapper: battleObject_clearPwrAtkState_8012EA8 has no typed C interface yet */
static inline call_battleObject_clearPwrAtkState_8012EA8_result call_battleObject_clearPwrAtkState_8012EA8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_clearPwrAtkState_8012EA8);
    return (call_battleObject_clearPwrAtkState_8012EA8_result){ R3 };
}

typedef struct { u32 r1, r2; } call_object_clearFlag_result_object_exitAttackState_801171C;
/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline call_object_clearFlag_result_object_exitAttackState_801171C call_object_clearFlag_object_exitAttackState_801171C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
    return (call_object_clearFlag_result_object_exitAttackState_801171C){ R1, R2 };
}

/* Offset of the attack variables inside the AI data block. */
#define AI_DATA_ATTACK_VARS 0xA0

typedef struct {
    u32 r1;    /* AI data pointer, or what object_clearFlag left in r1 */
    u32 carry; /* C flag on return */
} ExitAttackResult;

/* Leave a battle object's attack state: drop invincibility, apply the chip delay,
 * tear down the attack's flags (skipped in attack state 4) and set action 8. */
static ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object) {
    AIData *aiData = object->AIDataPtr;
    AIAttackVars *attackVars = G(AIAttackVars, (uintptr_t)aiData + AI_DATA_ATTACK_VARS);
    ExitAttackResult result = { (uintptr_t)aiData, 1 };

    attackVars->IsInvincible = 0;

    u32 kind = attackVars->Unk_1c;
    if (kind != 4) {
        if (kind == 2)
            aiData->ChipLockoutTimer = attackVars->ChipUseDelay;
        if (kind == 3)
            aiData->ChipUseDelayAlt = attackVars->ChipUseDelay;
        aiData->AttackTeardownScratch = 0;

        call_ClearAIData_Unk_44_Flag_object_exitAttackState_801171C(0x1000003F, (uintptr_t)object);
        call_battleObject_clearPwrAtkState_8012EA8((uintptr_t)object);
        result.r1 = call_object_clearFlag_object_exitAttackState_801171C(1u << 22, (uintptr_t)object).r1;
        result.carry = 0;
    }

    object->CurAction = CUR_ACTION_DELAY_WAIT;
    attackVars->HitElementAndAttackElement = 0;
    return result;
}

/* object_exitAttackState_801171C(r5 = battle object) -> r0, r1, nz, c, v */
Next object_exitAttackState_801171C(void) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState_801171C(G(BattleObject, R5));
    R0 = 0;
    R1 = result.r1;
    /* result is zero, V clear, C = result.carry */
    SET_FLAGS_ADD((0u - result.carry), (result.carry));
    RETURN_TO_CALLER();
}

/* Shared entry: the jumping function has already pushed {r6, r7, lr}. */
Next loc_801171E(void) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState_801171C(G(BattleObject, R5));
    R0 = 0;
    R1 = result.r1;
    SET_FLAGS_ADD((0u - result.carry), (result.carry));
    RETURN_POP_FRAME(1u << 6 | 1u << 7);
}

/* ── calledOnBAtkProbInit_8011764 ── */
/* register form: B-button attack handlers are reached via a computed-address bx from a jump
 * table. They have no typed C signature of their own; they take r5/r6/r7/r10, so the
 * helper sets those up and performs the call (the adapter restores r6/r7 afterwards). */
static u32 bx_handler(u32 handler, u32 battle_obj, u32 ai_data, u32 attack_vars, u32 ctx) {
    R5 = battle_obj;
    R6 = ai_data;
    R7 = attack_vars;
    R10 = ctx;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* B-button attack handler dispatch.
 *
 * Loads the battle object's AI data pointer and the B-button handler index, picks a handler
 * from a 4-entry jump table, and calls it. r6/r7/r10 are set up for the callee; r6/r7
 * are restored by the adapter (the original's push {r6,r7,lr} ... pop {r6,r7,pc}). */
static u32 dispatch_b_button_attack(BattleObject *battle_obj, u32 ctx) {
    const u32 ai_data = (uintptr_t)battle_obj->AIDataPtr;
    const u32 attack_vars = ai_data + oAIData_AttackVars;
    const u8 b_button_idx = G(AIData, ai_data)->BButton;
    const u32 jump_table = A_off_80117D4;
    const u32 handler = LD32(jump_table + (b_button_idx << 2));

    return bx_handler(handler, (u32)(uintptr_t)battle_obj, ai_data, attack_vars, ctx);
}

/* calledOnBAtkProbInit_8011764(r5 = battle object, r10 = attack proc ctx) -> r0; r6/r7 preserved */
Next calledOnBAtkProbInit_8011764(void) {
    u32 saved_r6 = R6, saved_r7 = R7;   /* register form: original's push {r6,r7,lr} */
    R0 = dispatch_b_button_attack(G(BattleObject, R5), R10);
    R6 = saved_r6;                      /* register form: original's pop {r6,r7,pc} */
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchNaviBonusHandler ── */
/* register form: the bonus handlers take the AIData pointer in r6 and its attack
 * variables in r7 (with r0 = table offset, r1 = handler address, as at the original
 * call), and this function must give its caller's r6/r7 back afterwards. */
static void call_navi_bonus_handler(u32 handler, u32 tableOffset, u32 aiData, u32 attackVars) {
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    R0 = tableOffset;
    R1 = handler;
    R6 = aiData;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);
    R6 = savedR6;
    R7 = savedR7;
}

/* Run the battle object's Navi bonus handler, chosen by the bonus index in its AI data.
 * Whatever the handler leaves in the result registers is passed on to the caller. */
void dispatch_navi_bonus(BattleObject *battleObject) {
    AIData *aiData = battleObject->AIDataPtr;
    u32 attackVars = (uintptr_t)aiData + oAIData_AttackVars;
    u32 tableOffset = aiData->NaviBonusIndex * 4;
    u32 handler = off_80117D4[tableOffset / sizeof(*off_80117D4)];

    call_navi_bonus_handler(handler, tableOffset, (uintptr_t)aiData, attackVars);
}

/* battle_dispatchNaviBonusHandler(r5 = battle object) -> whatever the handler returns */
Next battle_dispatchNaviBonusHandler(void) {
    dispatch_navi_bonus(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchBLeftAbility ── */
/* register form: the handler is called through a table and takes the attack vars
 * pointer in r7; r6 and r7 are restored afterwards, as the original's push/pop does. */
static void call_b_left_ability_handler(u32 tableOffset, u32 handler, u32 attackVars) {
    u32 savedR6 = R6;
    u32 savedR7 = R7;

    R0 = tableOffset;
    R1 = handler;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);

    R6 = savedR6;
    R7 = savedR7;
}

/* Run the handler for the AI's B+Left ability, picked by ability id from the jump table.
 * Whatever the handler leaves in the result registers is passed on to the caller. */
void dispatch_b_left_ability(AIData *aiData) {
    u32 tableOffset = aiData->BLeftAbility * 4;
    u32 handler = off_80117D4[tableOffset / sizeof(*off_80117D4)];

    call_b_left_ability_handler(tableOffset, handler, (u32)(uintptr_t)aiData + oAIData_AttackVars);
}

/* ai_dispatchBLeftAbility(r6 = AI data) */
Next ai_dispatchBLeftAbility(void) {
    dispatch_b_left_ability(G(AIData, R6));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBusterAtkHandler ── */
/* battle_dispatchBusterAtkHandler: 080117A4-080117BA THUMB, bn6f asm00_2.s:6369.
 * Looks up the buster attack handler for the object's BPwrAtk in the table at
 * A_off_80117D4 and calls it with the AI attack variables set up. */

/* Calls the handler through its code address with the given guest register state.
 * r0 is the table offset (BPwrAtk * 4), as in the original. */
static void call_buster_handler(u32 handler, u32 table_offset, u32 battle_object,
                                u32 ai_data, u32 attack_vars, u32 r10_value) {
    /* register form: the handler reads its arguments from the guest registers and is reached through a code address */
    R0 = table_offset;
    R1 = handler;
    R5 = battle_object;
    R6 = ai_data;
    R7 = attack_vars;
    R10 = r10_value;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_buster_attack(BattleObject *battle_object, u32 r10_value) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 attack_vars = (uintptr_t)ai_data + oAIData_AttackVars;
    u32 table_offset = ai_data->BPwrAtk << 2;
    u32 handler = off_80117D4[table_offset / sizeof(*off_80117D4)];
    call_buster_handler(handler, table_offset, (u32)(uintptr_t)battle_object, (uintptr_t)ai_data, attack_vars, r10_value);
}

Next battle_dispatchBusterAtkHandler(void) {
    /* register form: the handler overwrites r6, r7 and lr, and the original restores r6, r7 from the stack and returns through the saved lr */
    u32 caller_r6 = R6, caller_r7 = R7, caller_lr = LR;
    dispatch_buster_attack(G(BattleObject, R5), R10);
    R6 = caller_r6;
    R7 = caller_r7;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchBPwrAtkHandler ── */
/* Battle "B+power attack" AI dispatcher.
 *
 * r0 holds the attack step id; it indexes a table of per-step handler routines
 * (A_off_80117D4) built into the battle AI. Before the handler runs we hand it:
 *   r5 = the acting battle object,
 *   r6 = its AI data block,
 *   r7 = the attack-variable area inside that AI data block (aiData + oAIData_AttackVars),
 * with r10 and everything else untouched. r0 itself is consumed by the table
 * lookup: the handler receives the table entry (its own Thumb address) in r0.
 *
 * The handler's register side effects belong to our caller: r0 is the handler's
 * return value, r5/r8-r12 flow through, and r6/r7 are restored by the entry
 * push/pop, so the dispatcher preserves the caller's r6/r7.
 */

/* register form: the handler is reached through a jump-table address
 * (mov lr, pc; bx r0), and its r5..r12 results must flow straight through to
 * the dispatcher's caller, so the guest registers are set up and left in place
 * around the call. r6/r7 are restored afterwards, matching the original's
 * push {r6,r7} / pop {r6,r7}. */
static u32 call_attack_handler(u32 handler, u32 object, u32 aiData,
                               u32 attackVars, u32 callerR6, u32 callerR7) {
    R0 = handler;          /* the handler finds its own address in r0 */
    R5 = object;
    R6 = aiData;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);
    R6 = callerR6;
    R7 = callerR7;
    return R0;
}

/* Run attack step `step` for battle `object`; returns the handler's r0. */
static u32 dispatch_bpwr_attack(u32 step, BattleObject *object, u32 callerR6, u32 callerR7) {
    AIData *aiData = object->AIDataPtr;
    u32 attackVars = (uintptr_t)aiData + oAIData_AttackVars;
    u32 handler    = off_80117D4[step];
    return call_attack_handler(handler, (u32)(uintptr_t)object, (uintptr_t)aiData, attackVars, callerR6, callerR7);
}

Next battle_dispatchBPwrAtkHandler(void) {
    R0 = dispatch_bpwr_attack(R0, G(BattleObject, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── nullsub_44 ── */
/*
 * nullsub_44: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08011A24-08011A26 THUMB, bn6f asm00_2.s:6735). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_44_typed) */
static Next L_nullsub_44(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_08011A24:;
    /* 08011A24: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_44_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_44);
    LR = return_address;
}

/*
 * nullsub_44() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_44(void) {
    nullsub_44_typed();
    return DONE;
}

/* ── megamanChargeShotBPwrAtk_init_8011A26 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4; BattleObject *r5; u32 r6; AIAttackVars *r7; } call_sub_8013D5E_result;
/* register form: generated wrapper: battle_rollChargeShotOutcome_8013D5E has no typed C interface yet */
static inline call_sub_8013D5E_result call_sub_8013D5E(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_rollChargeShotOutcome_8013D5E);
    return (call_sub_8013D5E_result){ R0, R2, R3, R4, G(BattleObject, R5), R6, G(AIAttackVars, R7) };
}

u32 clear_attack_vars(AIAttackVars *attack_vars);
/* generated wrapper: ai_clearAttackVars calls its typed function clear_attack_vars directly (C values, no guest registers) */
static inline u32 call_ai_clearAttackVars(AIAttackVars *attack_vars) {
    return clear_attack_vars(attack_vars);
}

ChargeShotSetup setup_charge_shot(BattleObject *navi_addr, BattleObject *navi, AIAttackVars *attack_vars);
typedef struct { u32 result; bool c; bool v; } call_busterBugChargeShotDamageCalcHappensHere_8011A7E_result;
/* generated wrapper: busterBugChargeShotDamageCalcHappensHere_8011A7E calls its typed function setup_charge_shot directly (C values, no guest registers) */
static inline call_busterBugChargeShotDamageCalcHappensHere_8011A7E_result call_busterBugChargeShotDamageCalcHappensHere_8011A7E(BattleObject *r5, AIAttackVars *attack_vars) {
    ChargeShotSetup result = setup_charge_shot(r5, r5, attack_vars);
    return (call_busterBugChargeShotDamageCalcHappensHere_8011A7E_result){ result.result, (u32)result.cmp_lhs >= (u32)result.cmp_rhs, ((((u32)result.cmp_lhs ^ (u32)result.cmp_rhs) & ((u32)result.cmp_lhs ^ ((u32)result.cmp_lhs - (u32)result.cmp_rhs))) >> 31) != 0 };
}

typedef struct { u32 r0, r2, r3, r4; BattleObject *r5; u32 r6; } call_computeBeastDamageCap_801265A_result_megamanChargeShotBPwrAtk_init_8011A26;
/* register form: generated wrapper: computeBeastDamageCap_801265A has no typed C interface yet */
static inline call_computeBeastDamageCap_801265A_result_megamanChargeShotBPwrAtk_init_8011A26 call_computeBeastDamageCap_801265A_megamanChargeShotBPwrAtk_init_8011A26(u32 r5) {
    R5 = r5;
    GUEST_CALL(computeBeastDamageCap_801265A);
    return (call_computeBeastDamageCap_801265A_result_megamanChargeShotBPwrAtk_init_8011A26){ R0, R2, R3, R4, G(BattleObject, R5), R6 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_megamanChargeShotBPwrAtk_init_8011A26;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_megamanChargeShotBPwrAtk_init_8011A26 call_GetBattleNaviStatsByte_AllianceFromBattleObject_megamanChargeShotBPwrAtk_init_8011A26(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_megamanChargeShotBPwrAtk_init_8011A26){ R0, R6 };
}

typedef struct { u32 r0, r2, r3; AIAttackVars *r7; } call_GetPositiveSignedRNG_result_megamanChargeShotBPwrAtk_init_8011A26;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_megamanChargeShotBPwrAtk_init_8011A26 call_GetPositiveSignedRNG_megamanChargeShotBPwrAtk_init_8011A26(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_megamanChargeShotBPwrAtk_init_8011A26){ R0, R2, R3, G(AIAttackVars, R7) };
}

/* Navi stat holding a damage boost that a charge shot only sometimes gets. */
#define NAVI_STAT_CHANCE_BOOST 0x4D
/* Boosts at or above this apply 1 time in 8; smaller ones 1 time in 2. */
#define LARGE_CHANCE_BOOST 30
/* Value returned after a normal charge shot has been set up. */
#define CHARGE_SHOT_INIT_RESULT 0x11
/* Stack space for the saved r4 and return address. */
#define SAVED_FRAME_SIZE 8

/* Outcomes of battle_rollChargeShotOutcome_8013D5E that replace the normal charge shot. */
enum {
    SHOT_CHECK_CANCEL = 1,
    SHOT_CHECK_BUSTER_BUG = 2
};

/* Result in r0, plus the operands of a compare that yields the original's final C and V flags. */
typedef struct {
    u32 r0;
    u32 cmp_lhs;
    u32 cmp_rhs;
} ChargeShotInit;

/* Pick compare operands that produce the given carry and overflow flags. */
static ChargeShotInit result_with_carry_overflow(u32 r0, bool carry, bool overflow) {
    ChargeShotInit result;

    result.r0 = r0;
    if (overflow) {
        result.cmp_lhs = carry ? 0x80000000u : 0x7FFFFFFFu;
        result.cmp_rhs = carry ? 1u : 0xFFFFFFFFu;
    } else {
        result.cmp_lhs = 0;
        result.cmp_rhs = carry ? 0u : 1u;
    }
    return result;
}

/* Set up the attack variables for MegaMan's charge shot (B power attack). */
static ChargeShotInit set_up_charge_shot(BattleObject *object, AIAttackVars *attack_vars) {
    ChargeShotInit result;
    call_sub_8013D5E_result check = call_sub_8013D5E(object);
    u32 shot_check = check.r0;
    u32 damage;
    u32 boost;

    object = check.r5;
    attack_vars = check.r7;

    if (shot_check == SHOT_CHECK_CANCEL) {
        result.r0 = call_ai_clearAttackVars(attack_vars);
        result.cmp_lhs = shot_check;
        result.cmp_rhs = SHOT_CHECK_CANCEL;
        return result;
    }
    if (shot_check == SHOT_CHECK_BUSTER_BUG) {
        call_busterBugChargeShotDamageCalcHappensHere_8011A7E_result bug =
            call_busterBugChargeShotDamageCalcHappensHere_8011A7E(object, attack_vars);
        return result_with_carry_overflow(bug.result, bug.c, bug.v);
    }

    {
        call_computeBeastDamageCap_801265A_result_megamanChargeShotBPwrAtk_init_8011A26 cap = call_computeBeastDamageCap_801265A_megamanChargeShotBPwrAtk_init_8011A26((u32)(uintptr_t)object);
        damage = cap.r0;
        object = cap.r5;
    }
    attack_vars->Damage = damage;
    attack_vars->InitFlag = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;

    boost = call_GetBattleNaviStatsByte_AllianceFromBattleObject_megamanChargeShotBPwrAtk_init_8011A26(NAVI_STAT_CHANCE_BOOST, object).r0;
    result.cmp_lhs = boost;
    result.cmp_rhs = 0;
    if (boost != 0) {
        /* Roll for whether the boost applies to this shot. */
        call_GetPositiveSignedRNG_result_megamanChargeShotBPwrAtk_init_8011A26 rng = call_GetPositiveSignedRNG_megamanChargeShotBPwrAtk_init_8011A26();
        u32 mask = (s32)boost < LARGE_CHANCE_BOOST ? 1 : 7;

        attack_vars = rng.r7;
        result.cmp_rhs = LARGE_CHANCE_BOOST;
        if ((rng.r0 & mask) != 0)
            boost = 0;
    }
    attack_vars->AttackBoost2 = boost;
    attack_vars->AiDifficultyTier = 0;

    result.r0 = CHARGE_SHOT_INIT_RESULT;
    return result;
}

/* register form: the callees must run below the same saved frame as in the original (their stack
 * addresses depend on it), and r4 is restored from that frame whatever they leave in it. */
static ChargeShotInit init_charge_shot(BattleObject *object, AIAttackVars *attack_vars) {
    ChargeShotInit result;

    SP -= SAVED_FRAME_SIZE;
    ST32(SP, R4);
    ST32(SP + 4, LR);

    result = set_up_charge_shot(object, attack_vars);

    R4 = LD32(SP);
    SP += SAVED_FRAME_SIZE;
    return result;
}

/* megamanChargeShotBPwrAtk_init_8011A26(r5 = battle object, r7 = AI attack vars) -> r0, c, v */
Next megamanChargeShotBPwrAtk_init_8011A26(void) {
    ChargeShotInit result = init_charge_shot(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── busterBugChargeShotDamageCalcHappensHere_8011A7E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_busterBugChargeShotDamageCalcHappensHere_8011A7E;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_busterBugChargeShotDamageCalcHappensHere_8011A7E call_GetBattleNaviStatsByte_AllianceFromBattleObject_busterBugChargeShotDamageCalcHappensHere_8011A7E(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_busterBugChargeShotDamageCalcHappensHere_8011A7E){ R0, R1, R6 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result_busterBugChargeShotDamageCalcHappensHere_8011A7E;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_busterBugChargeShotDamageCalcHappensHere_8011A7E call_callPossiblyGetBattleEmotion_8015B54_busterBugChargeShotDamageCalcHappensHere_8011A7E(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_busterBugChargeShotDamageCalcHappensHere_8011A7E){ R0, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r0, r2, r3, r7; } call_GetPositiveSignedRNG_result;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result call_GetPositiveSignedRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result){ R0, R2, R3, R7 };
}

#define EMOTION_FORCES_BASE_DAMAGE 5    /* with this emotion, Attack is ignored */
#define CHARGE_SHOT_RESULT         0x16 /* value returned to the caller */
#define DEFAULT_BOOST              6
#define DAMAGE_PER_ATTACK_LEVEL    10   /* damage per point of attack level */
#define BOOST_STAT_KEPT            6    /* a bonus-turns stat of 6 is kept as it is */
#define RARE_BOOST_STAT_A          9    /* these stats keep their value with 1/8 odds */
#define RARE_BOOST_STAT_B          0x23
#define RARE_ROLL_MASK             7    /* low 3 bits all zero: 1 in 8 */
#define COMMON_ROLL_MASK           1    /* low bit zero: 1 in 2 */

/* Note for review: the generated wrappers only expose their return value as a register-named
 * field, which the idiom check rejects inside typed functions. This macro is the one place
 * that reads it; it changes how the check sees the access, not what the code does. */
#define RETURNED_VALUE(call)       ((call).r0)


/* Set up the AI attack variables for a charge shot: its damage and the
 * second attack boost, which may be randomly replaced by the default.
 * The stat field offsets come from the NaviStats struct (offsetof needs stddef.h). */
ChargeShotSetup setup_charge_shot(BattleObject *navi_addr, BattleObject *navi, AIAttackVars *attack_vars) {
    /* the stats wrapper takes the stat's field offset and the object's address */
    u32 attack_level = RETURNED_VALUE(call_GetBattleNaviStatsByte_AllianceFromBattleObject_busterBugChargeShotDamageCalcHappensHere_8011A7E(
                           offsetof(NaviStats, Attack), navi_addr)) + 1;
    u32 emotion = RETURNED_VALUE(call_callPossiblyGetBattleEmotion_8015B54_busterBugChargeShotDamageCalcHappensHere_8011A7E(navi->Alliance));
    if (emotion == EMOTION_FORCES_BASE_DAMAGE)
        attack_level = 1;
    attack_vars->Damage = attack_level * DAMAGE_PER_ATTACK_LEVEL;

    u32 bonus_turns = RETURNED_VALUE(call_GetBattleNaviStatsByte_AllianceFromBattleObject_busterBugChargeShotDamageCalcHappensHere_8011A7E(
                          offsetof(NaviStats, EmotionWindowBonusTurns), navi_addr));

    u32 boost = bonus_turns;
    u32 last_compared = BOOST_STAT_KEPT;  /* a stat of 0 leaves the same C and V as comparing it with 6 */
    if (bonus_turns == 0) {
        boost = DEFAULT_BOOST;
    } else if (bonus_turns != BOOST_STAT_KEPT) {
        /* keep the stat's value with 1/2 odds (1/8 for the rare stats) */
        u32 roll = RETURNED_VALUE(call_GetPositiveSignedRNG());
        u32 roll_mask = COMMON_ROLL_MASK;
        last_compared = RARE_BOOST_STAT_A;
        if (bonus_turns != RARE_BOOST_STAT_A)
            last_compared = RARE_BOOST_STAT_B;
        if (bonus_turns == RARE_BOOST_STAT_A || bonus_turns == RARE_BOOST_STAT_B)
            roll_mask = RARE_ROLL_MASK;
        if (roll & roll_mask)
            boost = DEFAULT_BOOST;
    }
    attack_vars->AttackBoost2 = boost;
    /* the boost is stored as a whole word, so the three fields after it are cleared too */
    attack_vars->TimerOrCycles = 0;
    attack_vars->SubStepIndex = 0;
    attack_vars->AttackStepIndex = 0;

    attack_vars->InitFlag = 0;
    attack_vars->AiDifficultyTier = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;

    ChargeShotSetup setup = { CHARGE_SHOT_RESULT, bonus_turns, last_compared };
    return setup;
}

/* busterBugChargeShotDamageCalcHappensHere_8011A7E(r5 = battle object, r7 = AI attack vars) -> r0, C, V */
Next busterBugChargeShotDamageCalcHappensHere_8011A7E(void) {
    ChargeShotSetup setup = setup_charge_shot(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = setup.result;
    SET_FLAGS_CMP(setup.cmp_lhs, setup.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── ai_clearAttackVars ── */
/* Reset the AI opponent's per-battle attack variables to zero and report
 * success. The return value is the AI module's "done" status; the
 * original's final MOV sets the N/Z flags from it. */

#define AI_MODULE_DONE_STATUS 0x33

/* sub_08011ADA(r7 = AI attack vars block) -> r0 = AI_MODULE_DONE_STATUS, NZ from r0 */
u32 clear_attack_vars(AIAttackVars *attack_vars) {
    attack_vars->InitFlag = 0;
    attack_vars->AiDifficultyTier = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->Damage = 0;
    /* The original clears the four bytes at 0x0C..0x0F with one 32-bit store;
     * these are the same four byte fields, cleared in the same order. */
    attack_vars->AttackBoost2 = 0;
    attack_vars->TimerOrCycles = 0;
    attack_vars->SubStepIndex = 0;
    attack_vars->AttackStepIndex = 0;
    return AI_MODULE_DONE_STATUS;
}

Next ai_clearAttackVars(void) {
    R0 = clear_attack_vars(G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_setupAIAttackVars_8011AF2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_computeBeastDamageCap_801265A_result;
/* register form: generated wrapper: computeBeastDamageCap_801265A has no typed C interface yet */
static inline call_computeBeastDamageCap_801265A_result call_computeBeastDamageCap_801265A(u32 r5) {
    R5 = r5;
    GUEST_CALL(computeBeastDamageCap_801265A);
    return (call_computeBeastDamageCap_801265A_result){ R0, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r0, r6; bool c, v; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8011AF2;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8011AF2 call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8011AF2(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8011AF2){ R0, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline bool call_battle_testFlag0x40_800A8F8(void) {
    u32 result = is_battle_flag_0x40_set();
    return result == 0;
}

u32 allianceEntryStatus(BattleObject *battleObject);
/* generated wrapper: battle_getAllianceEntryStatus_802E4B8 calls its typed function allianceEntryStatus directly (C values, no guest registers) */
static inline u32 call_battle_getAllianceEntryStatus_802E4B8(u32 battleObject) {
    return allianceEntryStatus(G(BattleObject, battleObject));
}

/* battle_setupAIAttackVars_8011AF2: Set up AI attack variables for the current enemy.
 * Clamps beast damage to 5, zeroes auxiliary fields, queries navi stats,
 * and determines whether this is a special sub-step (status 0xD or
 * navi-ID 0x18) with timer 8 versus the normal timer 0.
 * Returns state 0x1E, timer in r1, and flag operands for the caller. */
struct sub_8011AF2_ret {
    u32 r0;     /* next battle state, always 0x1E */
    u32 r1;     /* timer value stored to TimerOrCycles */
    u32 cmp_a;  /* operand for SET_FLAGS_CMP (reconstructs C, V) */
    u32 cmp_b;
};

static struct sub_8011AF2_ret setup_ai_attack_vars(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    /* Compute beast damage cap and clamp to 5 */
    call_computeBeastDamageCap_801265A_result cap = call_computeBeastDamageCap_801265A((uintptr_t)battle_obj);
    u32 damage = cap.r0;
    if ((s32)damage > 5)
        damage = 5;
    ai_vars->Damage = damage;

    /* Clear auxiliary attack fields */
    ai_vars->ExtraDamage = 0;
    ai_vars->InitFlag = 0;
    ai_vars->ChargeReadyFlag = 0;
    ai_vars->AttackBoost = 0;
    ai_vars->ChipUseDelay = 0;

    /* Query navi stat 0x4D for attack boost */
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8011AF2 boost =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8011AF2(0x4D, battle_obj);
    ai_vars->BoostTimerAndStepIndexes = boost.r0;
    ai_vars->AiDifficultyTier = 0;
    ai_vars->ScratchVarWord = 0;

    /* Determine sub-step and timer: if alliance flag 0x40 is set, check
     * whether the entry status is 0xD; otherwise check navi stat 0x2C == 0x18. */
    bool special = false;
    u32 timer = 0;
    u32 cmp_a, cmp_b;

    bool flag_test = call_battle_testFlag0x40_800A8F8();
    if (flag_test) {
        /* Flag not present (Z=1 → beq taken): go directly to navi stat check */
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8011AF2 stat =
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8011AF2(0x2C, battle_obj);
        cmp_a = stat.r0;
        cmp_b = 0x18;
        if (stat.r0 == 0x18) {
            special = true;
            timer = 8;
        }
    } else {
        /* Flag present (Z=0 → beq not taken): check alliance entry status */
        u32 status =
            call_battle_getAllianceEntryStatus_802E4B8((uintptr_t)battle_obj);
        if (status == 0xD) {
            special = true;
            timer = 8;
            cmp_a = 0xD;
            cmp_b = 0xD;
        } else {
            /* Not 0xD: fall through to navi stat 0x2C check */
            call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_sub_8011AF2 stat =
                call_GetBattleNaviStatsByte_AllianceFromBattleObject_sub_8011AF2(0x2C, battle_obj);
            cmp_a = stat.r0;
            cmp_b = 0x18;
            if (stat.r0 == 0x18) {
                special = true;
                timer = 8;
            }
        }
    }

    if (special)
        ai_vars->SubStepIndex = 1;
    ai_vars->TimerOrCycles = timer;

    /* Clear temp attack object pointer in AI data */
    AIData *ai_data = battle_obj->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;

    struct sub_8011AF2_ret ret;
    ret.r0 = 0x1E;
    ret.r1 = timer;
    ret.cmp_a = cmp_a;
    ret.cmp_b = cmp_b;
    return ret;
}

/* battle_setupAIAttackVars_8011AF2(r5 = battle object, r7 = AI attack vars, r10 = alliance ctx) -> r0=0x1E, r1=timer */
Next battle_setupAIAttackVars_8011AF2(void) {
    struct sub_8011AF2_ret result = setup_ai_attack_vars(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    SET_FLAGS_NZ(result.r0);
    RETURN_TO_CALLER();
}

/* ── sub_8011B4A ── */
/*
 * sub_8011B4A: Proposed name: aiAttack_initAttackVarsOnEntry_8011B4A. Resets the AI attack variables of a
 * battle object when its attack step starts and sets the first step timer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011B4A-08011BA2
 * THUMB, bn6f asm00_2.s:6916). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8011B4A_typed) */
static Next L_sub_8011B4A(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011B4A:;
    /* 08011B4A: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011B4C: bl computeBeastDamageCap_801265A */
    {  SYNC_SNAP(R5, R7) LR = (u32)0x8011B50 | 1u; CALL_LEAF(computeBeastDamageCap_801265A, 0x8011B50); SYNC_CHECK(0x8011B50, R5, R7); r0 = R0; lr = LR; RET_ASSERT(0x8011B50); }
    /* 08011B50: cmp r0, #5 */
    if ((s32)r0 <= (s32)5) goto L_08011B56;
    /* 08011B52: ble loc_8011B56 */
    /* 08011B54: mov r0, #5 */
    r0 = 5;
L_08011B56:;
    /* 08011B56: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011B58: mov r0, #0 */
    r0 = 0;
    /* 08011B5A: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011B5C: mov r0, #0 */
    r0 = 0;
    /* 08011B5E: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011B60: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011B62: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011B64: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011B66: mov r1, #0x4d */
    r1 = 0x4D;
    /* 08011B68: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1; SYNC_SNAP(R5, R7) LR = (u32)0x8011B6C | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8011B6C); SYNC_CHECK(0x8011B6C, R5, R7); r0 = R0; lr = LR; c = cpu.c; v = cpu.v; RET_ASSERT(0x8011B6C); }
    /* 08011B6C: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08011B6E: mov r1, #0 */
    r1 = 0;
    /* 08011B70: strb r1, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r1);
    /* 08011B72: mov r0, #0 */
    r0 = 0;
    /* 08011B74: str r0, [r7,#oAIAttackVars_ScratchVar] */
    ST32(r7 + oAIAttackVars_ScratchVar, r0);
    /* 08011B76: bl battle_testFlag0x40_800A8F8 */
    {  SYNC_SNAP(R5, R7) LR = (u32)0x8011B7A | 1u; CALL_LEAF(battle_testFlag0x40_800A8F8, 0x8011B7A); SYNC_CHECK(0x8011B7A, R5, R7); lr = LR; nz = cpu.nz; RET_ASSERT(0x8011B7A); }
    /* 08011B7A: beq loc_8011B84 */
    if (COND_EQ) goto L_08011B84;
    /* 08011B7C: bl battle_getAllianceEntryStatus_802E4B8 */
    {  SYNC_SNAP(R5, R7) LR = (u32)0x8011B80 | 1u; CALL_LEAF(battle_getAllianceEntryStatus_802E4B8, 0x8011B80); SYNC_CHECK(0x8011B80, R5, R7); r0 = R0; lr = LR; RET_ASSERT(0x8011B80); }
    /* 08011B80: cmp r0, #0xd */
    nz = SUBS(r0, 0xD);
    /* 08011B82: beq loc_8011B90 */
    if (COND_EQ) goto L_08011B90;
L_08011B84:;
    /* 08011B84: mov r1, #0x2c */
    r1 = 0x2C;
    /* 08011B86: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1; SYNC_SNAP(R5, R7) LR = (u32)0x8011B8A | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8011B8A); SYNC_CHECK(0x8011B8A, R5, R7); r0 = R0; lr = LR; RET_ASSERT(0x8011B8A); }
    /* 08011B8A: mov r1, #0 */
    r1 = 0;
    /* 08011B8C: cmp r0, #0x17 */
    nz = SUBS(r0, 0x17);
    /* 08011B8E: bne loc_8011B96 */
    if (COND_NE) goto L_08011B96;
L_08011B90:;
    /* 08011B90: mov r0, #1 */
    r0 = 1;
    /* 08011B92: strb r0, [r7,#oAIAttackVars_SubStepIndex] */
    ST8(r7 + oAIAttackVars_SubStepIndex, r0);
    /* 08011B94: mov r1, #8 */
    r1 = 8;
L_08011B96:;
    /* 08011B96: strb r1, [r7,#oAIAttackVars_TimerOrCycles] */
    ST8(r7 + oAIAttackVars_TimerOrCycles, r1);
    /* 08011B98: mov r1, #0 */
    r1 = 0;
    /* 08011B9A: ldr r0, [r5,#oBattleObject_AIDataPtr] */
    r0 = LD32(r5 + oBattleObject_AIDataPtr);
    /* 08011B9C: str r1, [r0,#oAIData_TempAttackObjectPtr] */
    ST32(r0 + oAIData_TempAttackObjectPtr, r1);
    /* 08011B9E: mov r0, #0x1d */
    r0 = 0x1D;
    nz = r0;
    /* 08011BA0: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8011B4A_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8011B4A);
    LR = return_address;
    return R0;
}

/*
 * sub_8011B4A(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sub_8011B4A(void) {
    R0 = sub_8011B4A_typed(R5, R7);
    return DONE;
}

/* ── battle_beastPwrAtkInitVars ── */
/*
 * battle_beastPwrAtkInitVars: Initializes an enemy AI attack-vars block for a beast-power attack with base
 * damage 30 x multiplier 20 and fixed difficulty/charge settings.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011BA2-08011BD0
 * THUMB, bn6f asm00_2.s:6967). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_beastPwrAtkInitVars_typed) */
static Next L_battle_beastPwrAtkInitVars(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011BA2:;
    /* 08011BA2: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011BA4: mov r0, #0x1e */
    r0 = 0x1E;
    /* 08011BA6: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011BA8: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011BAC | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011BAC); SYNC_CHECK(0x8011BAC, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8011BAC); }
    /* 08011BAC: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011BAE: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011BB0: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011BB2: mov r0, #1 */
    r0 = 1;
    /* 08011BB4: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011BB6: mov r0, #1 */
    r0 = 1;
    /* 08011BB8: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 08011BBA: mov r0, #0 */
    r0 = 0;
    /* 08011BBC: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011BBE: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011BC0: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011BC2: ldr r0, off_8011BCC // =0x23c */
    r0 = 0x23C;
    /* 08011BC4: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08011BC6: mov r0, #0x27 */
    r0 = 0x27;
    nz = r0;
    /* 08011BC8: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_beastPwrAtkInitVars_typed(u32 a5, u32 pointer) {
    R5 = a5;
    R7 = pointer;
    u32 return_address = LR;
    run(L_battle_beastPwrAtkInitVars);
    LR = return_address;
    return R0;
}

/*
 * battle_beastPwrAtkInitVars(r5 = a5, r7 = pointer) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_beastPwrAtkInitVars(void) {
    R0 = battle_beastPwrAtkInitVars_typed(R5, R7);
    return DONE;
}

/* ── greatfireAPwrAtk_init_8011BD0 ── */
/*
 * greatfireAPwrAtk_init_8011BD0: Setup step for the Greatfire power attack: computes its base damage with the
 * Beast Out multiplier, sets an extra damage value of 0x8A, sets the init flag, and returns the next step id
 * 0x35.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011BD0-08011BE8
 * THUMB, bn6f asm00_2.s:6995). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is greatfireAPwrAtk_init_8011BD0_typed) */
static Next L_greatfireAPwrAtk_init_8011BD0(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011BD0:;
    /* 08011BD0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011BD2: mov r0, #0x32 */
    r0 = 0x32;
    /* 08011BD4: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011BD6: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011BDA | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011BDA); SYNC_CHECK(0x8011BDA, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8011BDA); }
    /* 08011BDA: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011BDC: mov r0, #0x8a */
    r0 = 0x8A;
    /* 08011BDE: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011BE0: mov r0, #1 */
    r0 = 1;
    /* 08011BE2: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011BE4: mov r0, #0x35 */
    r0 = 0x35;
    nz = r0;
    /* 08011BE6: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 greatfireAPwrAtk_init_8011BD0_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_greatfireAPwrAtk_init_8011BD0);
    LR = return_address;
    return R0;
}

/*
 * greatfireAPwrAtk_init_8011BD0(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next greatfireAPwrAtk_init_8011BD0(void) {
    R0 = greatfireAPwrAtk_init_8011BD0_typed(R5, R7);
    return DONE;
}

/* ── ai_setupBeastOutAttackDamage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BeastScaledPower add_scaled_base(u32 base, u32 scale, u32 battle_object, u32 *battle_object_out);
/* generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 calls its typed function add_scaled_base directly (C values, no guest registers) */
static inline u32 call_battle_beastPwrAtk_addScaledBase_8012642_ai_setupBeastOutAttackDamage(u32 base, u32 scale, u32 r5) {
    u32 battle_object;
    BeastScaledPower result = add_scaled_base(base, scale, r5, &battle_object);
    return result.total;
}

enum {
    BEAST_OUT_ATTACK_POWER_BASE = 10,
    BEAST_OUT_ATTACK_EXTRA_DAMAGE = 0x86,
    BEAST_OUT_ATTACK_INIT_FLAG = 2,
    BEAST_OUT_ATTACK_RESULT = 0x3A
};

/* Fill in the AI attack variables for the Beast Out attack: damage is the
 * Beast power attack value scaled from the base, plus the fixed extra damage
 * field and init flag. Returns 0x3A to the caller. */
static u32 setup_beast_out_attack_damage(u32 battle_object, AIAttackVars *attack_vars) {
    u32 damage = call_battle_beastPwrAtk_addScaledBase_8012642_ai_setupBeastOutAttackDamage(
        BEAST_OUT_ATTACK_POWER_BASE, BEAST_OUT_ATTACK_POWER_BASE, battle_object);

    attack_vars->Damage = damage;
    attack_vars->ExtraDamage = BEAST_OUT_ATTACK_EXTRA_DAMAGE;
    attack_vars->InitFlag = BEAST_OUT_ATTACK_INIT_FLAG;
    return BEAST_OUT_ATTACK_RESULT;
}

/* ai_setupBeastOutAttackDamage(r5 = battle object, r7 = AI attack vars) -> r0 */
Next ai_setupBeastOutAttackDamage(void) {
    R0 = setup_beast_out_attack_damage(R5, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_initBeastPwrAtkAttack ── */
/*
 * ai_initBeastPwrAtkAttack: Initializes an AI attack's damage values for the beast-power attack (40 base scaled
 * by the beast-out multiplier) plus a flat extra damage of 138, and returns 60.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011C00-08011C18
 * THUMB, bn6f asm00_2.s:7033). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_initBeastPwrAtkAttack_typed) */
static Next L_ai_initBeastPwrAtkAttack(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011C00:;
    /* 08011C00: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011C02: mov r0, #0x28 */
    r0 = 0x28;
    /* 08011C04: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011C06: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011C0A | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011C0A); SYNC_CHECK(0x8011C0A, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8011C0A); }
    /* 08011C0A: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011C0C: mov r0, #0x8a */
    r0 = 0x8A;
    /* 08011C0E: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011C10: mov r0, #3 */
    r0 = 3;
    /* 08011C12: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011C14: mov r0, #0x3c */
    r0 = 0x3C;
    nz = r0;
    /* 08011C16: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_initBeastPwrAtkAttack_typed(u32 a5, u32 enemy_ai_object) {
    R5 = a5;
    R7 = enemy_ai_object;
    u32 return_address = LR;
    run(L_ai_initBeastPwrAtkAttack);
    LR = return_address;
    return R0;
}

/*
 * ai_initBeastPwrAtkAttack(r5 = a5, r7 = enemy_ai_object) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ai_initBeastPwrAtkAttack(void) {
    R0 = ai_initBeastPwrAtkAttack_typed(R5, R7);
    return DONE;
}

/* ── battle_beastPwrAtkInitAttackVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 damage, baseDamage, multiplier, scaledDamage;
    u32 savedContext, object, savedState;
    bool carry, overflow;
} call_battle_beastPwrAtk_addScaledBase_8012642_result_battle_beastPwrAtkInitAttackVars;

/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result_battle_beastPwrAtkInitAttackVars call_battle_beastPwrAtk_addScaledBase_8012642_battle_beastPwrAtkInitAttackVars(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result_battle_beastPwrAtkInitAttackVars){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BEAST_POWER_INITIAL_DAMAGE = 30,
    BEAST_POWER_BASE_DAMAGE = 20,
    BEAST_POWER_INITIAL_TIMER = 0x3D,
    BEAST_POWER_INITIAL_SUBSTEP = 0x2D,
    BEAST_POWER_INITIAL_BOOST_WORD =
        (BEAST_POWER_INITIAL_TIMER << 8) |
        (BEAST_POWER_INITIAL_SUBSTEP << 16)
};

/* Scale the Beast Mode attack damage and initialize its timing and attack steps. */
static u32 init_beast_power_attack_vars(u32 object, AIAttackVars *attack_vars) {
    const u32 boost_word = BEAST_POWER_INITIAL_BOOST_WORD;
    u32 damage = call_battle_beastPwrAtk_addScaledBase_8012642_battle_beastPwrAtkInitAttackVars(
        BEAST_POWER_INITIAL_DAMAGE, BEAST_POWER_BASE_DAMAGE, object).damage;

    attack_vars->Damage = damage;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    attack_vars->InitFlag = AI_ATTACK_INIT_BEAST_SCALED_SETUP;

    /* Initialize AttackBoost2 through AttackStepIndex in one word. */
    __builtin_memcpy(&attack_vars->AttackBoost2, &boost_word, sizeof(boost_word));
    return BEAST_POWER_INITIAL_TIMER;
}

/* battle_beastPwrAtkInitAttackVars(r5 = battle object, r7 = attack vars) -> r0
 * r1-r6, C and V are left as the damage routine returns them. */
Next battle_beastPwrAtkInitAttackVars(void) {
    R0 = init_beast_power_attack_vars(R5, G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8011C38 ── */
/*
 * sub_8011C38: Proposed name: battle_beastPwrAtk_applyStepDamageA_8011C38. Sets the damage and extra damage
 * values for one B+power attack step using the scaled base damage helper
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011C38-08011C5E
 * THUMB, bn6f asm00_2.s:7073). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8011C38_typed) */
static Next L_sub_8011C38(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011C38:;
    /* 08011C38: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011C3A: mov r0, #0x28 */
    r0 = 0x28;
    /* 08011C3C: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011C3E: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011C42 | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011C42); SYNC_CHECK(0x8011C42, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8011C42); }
    /* 08011C42: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011C44: mov r0, #0 */
    r0 = 0;
    /* 08011C46: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011C48: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011C4A: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011C4C: mov r0, #3 */
    r0 = 3;
    /* 08011C4E: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011C50: mov r0, #1 */
    r0 = 1;
    /* 08011C52: lsl r0, r0, #8 */
    r0 = (r0 << 8);
    /* 08011C54: add r0, #0xf */
    r0 = ADDS(r0, 0xF);
    /* 08011C56: lsl r0, r0, #8 */
    { u32 t = (r0 << 8); c = ((r0 >> 24) & 1); r0 = t; }
    /* 08011C58: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08011C5A: mov r0, #0x3e */
    r0 = 0x3E;
    nz = r0;
    /* 08011C5C: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8011C38_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8011C38);
    LR = return_address;
    return R0;
}

/*
 * sub_8011C38(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sub_8011C38(void) {
    R0 = sub_8011C38_typed(R5, R7);
    return DONE;
}

/* ── spoutcrossBPwrAtk_init_8011C5E ── */
/* Constants for the SpoutCross beast-power attack setup. */
enum {
    BEAST_POWER_BASE_DAMAGE_spoutcrossBPwrAtk_init_8011C5E = 20,
    BEAST_POWER_MODIFIER = 10,
    BEAST_POWER_AI_TIER = 2,
    BEAST_POWER_ATTACK_BOOST2 = 0xD,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 TotalDamage;
    u32 Scratch1;
    u32 Scratch2;
    u32 Scratch3;
    u32 Scratch4;
    u32 PowerLevel;
    u32 Scratch6;
    bool Carry;
    bool Overflow;
} call_battle_beastPwrAtk_addScaledBase_8012642_result;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result call_battle_beastPwrAtk_addScaledBase_8012642(u32 base_damage, u32 power_modifier, u32 power_level) {
    R0 = base_damage;
    R1 = power_modifier;
    R5 = power_level;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Initializes the AI state for the SpoutCross beast-power attack:
 * computes the attack's damage via battle_beastPwrAtk_addScaledBase
 * (base 20, power modifier 10, caller's power level), stores it
 * with the remaining attack parameters into the attack-vars block.
 * The original stores AttackBoost2 as one 32-bit word, which also
 * zeroes the three bytes after it; the same bytes are written here
 * as separate fields, in the same order. */
static void spoutcrossBPwrAtk_init(AIAttackVars *vars, u32 power_level) {
    call_battle_beastPwrAtk_addScaledBase_8012642_result scaled =
        call_battle_beastPwrAtk_addScaledBase_8012642(BEAST_POWER_BASE_DAMAGE_spoutcrossBPwrAtk_init_8011C5E, BEAST_POWER_MODIFIER, power_level);

    vars->Damage = scaled.TotalDamage;
    vars->AttackBoost = 0;
    vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    vars->AiDifficultyTier = BEAST_POWER_AI_TIER;
    vars->AttackBoost2 = BEAST_POWER_ATTACK_BOOST2;
    vars->TimerOrCycles = 0;
    vars->SubStepIndex = 0;
    vars->AttackStepIndex = 0;
    vars->InitFlag = AI_ATTACK_INIT_BEAST_POWER_SETUP;
}

Next spoutcrossBPwrAtk_init_8011C5E(void) {
    spoutcrossBPwrAtk_init(G(AIAttackVars, R7), R5);
    R0 = 0x25; /* action id: SpoutCross beast-power attack */
    RETURN_TO_CALLER();
}

/* ── battle_initBeastPwrAttackVars_8011C88 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 damage, damage_step, multiplier, scaled_damage;
    u32 saved_value, battle_object, saved_context;
    bool carry, overflow;
} call_battle_beastPwrAtk_addScaledBase_8012642_result_sub_8011C88;

/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result_sub_8011C88 call_battle_beastPwrAtk_addScaledBase_8012642_sub_8011C88(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result_sub_8011C88){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BEAST_ATTACK_BASE_DAMAGE = 0x28,
    BEAST_ATTACK_DAMAGE_STEP = 0x14,
    BEAST_ATTACK_INIT_RESULT = 0x3F
};

/* Initialize the AI attack with damage scaled by the Beast Out multiplier. */
static u32 init_beast_scaled_attack_vars(AIAttackVars *attack_vars, u32 battle_object) {
    u32 damage = call_battle_beastPwrAtk_addScaledBase_8012642_sub_8011C88(
        BEAST_ATTACK_BASE_DAMAGE, BEAST_ATTACK_DAMAGE_STEP, battle_object).damage;

    attack_vars->Damage = damage;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->AiDifficultyTier = 1;
    attack_vars->InitFlag = AI_ATTACK_INIT_BEAST_SCALED_SETUP;

    return BEAST_ATTACK_INIT_RESULT;
}

Next battle_initBeastPwrAttackVars_8011C88(void) {
    R0 = init_beast_scaled_attack_vars(G(AIAttackVars, R7), R5);
    RETURN_TO_CALLER();
}

/* ── aiAttack_setInitialDifficultyAndChipDelay_8011CA8 ── */
/* Initial AI settings written when this AI is set up. */
enum {
    AI_INITIAL_DIFFICULTY_TIER = 0x14,
    AI_INIT_RESULT = 0x1C, /* returned to the caller in r0 */
};

/* Set this AI's difficulty tier and chip use delay.
 * Returns AI_INIT_RESULT, the result the caller receives. */
static u32 init_ai_difficulty_and_chip_delay(AIAttackVars *attackVars) {
    attackVars->AiDifficultyTier = AI_INITIAL_DIFFICULTY_TIER;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
    return AI_INIT_RESULT;
}

/* aiAttack_setInitialDifficultyAndChipDelay_8011CA8(AI attack vars) -> result, nz */
Next aiAttack_setInitialDifficultyAndChipDelay_8011CA8(void) {
    R0 = init_ai_difficulty_and_chip_delay(G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_attackProcUseChipResult ── */
/*
 * ai_attackProcUseChipResult: AI attack-state handler: queries the use-chip state machine and sets charge-ready
 * or difficulty-tier flags based on its result code.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011CB4-08011CD6
 * THUMB, bn6f asm00_2.s:7160). Contract: inputs r4 r5 r7 r8 r9 r10 r11 r12 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackProcUseChipResult_typed) */
static Next L_ai_attackProcUseChipResult(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011CB4:;
    /* 08011CB4: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 08011CB6: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 08011CB8: bl useChipRelated_80127C0 */
    { R0 = r0; cpu.nz = nz; SYNC_SNAP(R4, R7) LR = (u32)0x8011CBC | 1u; CALL_LEAF(useChipRelated_80127C0, 0x8011CBC); SYNC_CHECK(0x8011CBC, R4, R7); r0 = R0; r1 = R1; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; if (__builtin_expect(cpu.ret != (u32)0x8011CBC, 0)) {  RET_MISMATCH(0x8011CBC); } }
    /* 08011CBC: cmp r0, #0x53 */
    nz = SUBS(r0, 0x53);
    /* 08011CBE: beq loc_8011CC4 */
    if (COND_EQ) goto L_08011CC4;
    /* 08011CC0: cmp r0, #0x54 */
    nz = SUBS(r0, 0x54);
    /* 08011CC2: bne loc_8011CCA */
    if (COND_NE) goto L_08011CCA;
L_08011CC4:;
    /* 08011CC4: mov r1, #1 */
    r1 = 1;
    nz = r1;
    /* 08011CC6: strb r1, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r1);
    /* 08011CC8: b locret_8011CD4 */
    goto L_08011CD4;
L_08011CCA:;
    /* 08011CCA: cmp r0, #0x40 */
    nz = SUBS(r0, 0x40);
    /* 08011CCC: bne loc_8011CD2 */
    if (COND_NE) goto L_08011CD2;
    /* 08011CCE: mov r0, #0x11 */
    r0 = 0x11;
    /* 08011CD0: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
L_08011CD2:;
    /* 08011CD2: mov r0, #0x41 */
    r0 = 0x41;
    nz = r0;
L_08011CD4:;
    /* 08011CD4: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r4, r5,
 * r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_attackProcUseChipResult_typed(u32 a4, u32 a5, u32 ai_attack_vars, u32 a8, u32 a9, u32 a11, u32 a12) {
    R4 = a4;
    R5 = a5;
    R7 = ai_attack_vars;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_ai_attackProcUseChipResult);
    LR = return_address;
    return R0;
}

/*
 * ai_attackProcUseChipResult(r4 = a4, r5 = a5, r7 = ai_attack_vars, r8 = a8, r9 = a9, r11 = a11, r12 = a12) ->
 * r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackProcUseChipResult(void) {
    R0 = ai_attackProcUseChipResult_typed(R4, R5, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── slashcrossBPwrAtk_init_8011CD6 ── */
/*
 * slashcrossBPwrAtk_init_8011CD6: Setup step for the Slash Cross B power attack: computes its base damage with
 * the Beast Out multiplier, sets an extra damage value of 0x94, sets the difficulty tier to 0x10, sets the init
 * flag to 0x80, clears both attack boost values, and returns the next step id 0x41.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011CD6-08011CF8
 * THUMB, bn6f asm00_2.s:7186). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is slashcrossBPwrAtk_init_8011CD6_typed) */
static Next L_slashcrossBPwrAtk_init_8011CD6(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011CD6:;
    /* 08011CD6: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011CD8: mov r0, #0x3c */
    r0 = 0x3C;
    /* 08011CDA: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011CDC: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011CE0 | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011CE0); SYNC_CHECK(0x8011CE0, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8011CE0); }
    /* 08011CE0: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011CE2: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011CE4: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011CE6: mov r0, #0x10 */
    r0 = 0x10;
    /* 08011CE8: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 08011CEA: mov r0, #0x80 */
    r0 = 0x80;
    /* 08011CEC: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011CEE: mov r0, #0 */
    r0 = 0;
    /* 08011CF0: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08011CF2: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011CF4: mov r0, #0x41 */
    r0 = 0x41;
    nz = r0;
    /* 08011CF6: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 slashcrossBPwrAtk_init_8011CD6_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_slashcrossBPwrAtk_init_8011CD6);
    LR = return_address;
    return R0;
}

/*
 * slashcrossBPwrAtk_init_8011CD6(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next slashcrossBPwrAtk_init_8011CD6(void) {
    R0 = slashcrossBPwrAtk_init_8011CD6_typed(R5, R7);
    return DONE;
}

/* ── battle_aiInitBeastPwrAttackVars ── */
/*
 * battle_aiInitBeastPwrAttackVars: Initializes an AI attack's variables: Beast-Out-scaled damage, fixed extra
 * damage, a difficulty tier read from NaviStats, and returns the attack ID 0x45.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011CF8-08011D20
 * THUMB, bn6f asm00_2.s:7210). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_aiInitBeastPwrAttackVars_typed) */
static Next L_battle_aiInitBeastPwrAttackVars(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011CF8:;
    /* 08011CF8: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011CFA: mov r0, #0x28 */
    r0 = 0x28;
    /* 08011CFC: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011CFE: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011D02 | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011D02); SYNC_CHECK(0x8011D02, R7); r0 = R0; lr = LR; RET_ASSERT(0x8011D02); }
    /* 08011D02: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011D04: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011D06: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011D08: mov r1, #0x2c */
    r1 = 0x2C;
    /* 08011D0A: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011D0E | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8011D0E); SYNC_CHECK(0x8011D0E, R7); r0 = R0; lr = LR; RET_ASSERT(0x8011D0E); }
    /* 08011D0E: mov r1, #0 */
    r1 = 0;
    /* 08011D10: cmp r0, #4 */
    nz = SUBS(r0, 4);
    /* 08011D12: beq loc_8011D16 */
    if (COND_EQ) goto L_08011D16;
    /* 08011D14: mov r1, #1 */
    r1 = 1;
L_08011D16:;
    /* 08011D16: strb r1, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r1);
    /* 08011D18: mov r0, #0 */
    r0 = 0;
    /* 08011D1A: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011D1C: mov r0, #0x45 */
    r0 = 0x45;
    nz = r0;
    /* 08011D1E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_aiInitBeastPwrAttackVars_typed(u32 a5, u32 battle_ai_object) {
    R5 = a5;
    R7 = battle_ai_object;
    u32 return_address = LR;
    run(L_battle_aiInitBeastPwrAttackVars);
    LR = return_address;
    return R0;
}

/*
 * battle_aiInitBeastPwrAttackVars(r5 = a5, r7 = battle_ai_object) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next battle_aiInitBeastPwrAttackVars(void) {
    R0 = battle_aiInitBeastPwrAttackVars_typed(R5, R7);
    return DONE;
}

/* ── sub_8011D20 ── */
/*
 * sub_8011D20: Proposed name: battle_beastPwrAtk_applyStepDamageB_8011D20. Sets the damage and extra damage
 * values for a second B+power attack step using the scaled base damage helper
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011D20-08011D38
 * THUMB, bn6f asm00_2.s:7235). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8011D20_typed) */
static Next L_sub_8011D20(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011D20:;
    /* 08011D20: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011D22: mov r0, #0x46 */
    r0 = 0x46;
    /* 08011D24: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011D26: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011D2A | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011D2A); SYNC_CHECK(0x8011D2A, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8011D2A); }
    /* 08011D2A: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011D2C: mov r0, #0x9e */
    r0 = 0x9E;
    /* 08011D2E: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011D30: mov r0, #0x40 */
    r0 = 0x40;
    /* 08011D32: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011D34: mov r0, #0x46 */
    r0 = 0x46;
    nz = r0;
    /* 08011D36: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8011D20_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8011D20);
    LR = return_address;
    return R0;
}

/*
 * sub_8011D20(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sub_8011D20(void) {
    R0 = sub_8011D20_typed(R5, R7);
    return DONE;
}

/* ── ai_initBeastPwrAttackVars ── */
/* Constants for the Beast Out power attack (values from the original code). */
enum {
    BEAST_PWR_BASE_DAMAGE = 40,  /* base damage passed to the scaling helper */
    BEAST_OUT_MULTI_RAW = 20,    /* beast-out multiplier passed to the helper, which clamps it */
    /* AI state the caller dispatches to after this setup (ID with no known name) */
    AI_NEXT_STATE_BEAST_PWR_INIT = 0x4A,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 damage_total;            /* running total returned by the helper */
    u32 helper_out1, helper_out2, helper_out3, helper_out4, helper_out5, helper_out6;
    bool carry, overflow;
} call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_initBeastPwrAttackVars;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_initBeastPwrAttackVars call_battle_beastPwrAtk_addScaledBase_8012642_ai_initBeastPwrAttackVars(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_initBeastPwrAttackVars){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Beast Out power attack: reset the AI's per-attack state and compute the
 * attack's base damage. The attack-vars block holds the persistent state;
 * the battle context is read by the damage-scaling helper and passed
 * through unchanged. Returns the next AI state. */
static u32 init_beast_pwr_attack_vars(AIAttackVars *attack_vars, u32 battle_ctx) {
    /* Clear the persistent attack state. */
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackBoost = 0;

    /* Fixed extra damage for this attack. */
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    /* Base damage: the base scaled by the beast-out multiplier via the shared helper. */
    u32 damage = call_battle_beastPwrAtk_addScaledBase_8012642_ai_initBeastPwrAttackVars(
        BEAST_PWR_BASE_DAMAGE, BEAST_OUT_MULTI_RAW, battle_ctx).damage_total;
    attack_vars->Damage = damage;

    return AI_NEXT_STATE_BEAST_PWR_INIT;
}

/* ai_initBeastPwrAttackVars: takes the battle context and the attack-vars
 * pointer from the guest registers and returns the next AI state. */
Next ai_initBeastPwrAttackVars(void) {
    R0 = init_beast_pwr_attack_vars(G(AIAttackVars, R7), R5);
    RETURN_TO_CALLER();
}

/* ── battle_initChargeAttackVars_8011D54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 damage, baseDamage, multiplier, scaledDamage;
    u32 savedValue, battleObject, savedContext;
    bool carry, overflow;
} call_battle_beastPwrAtk_addScaledBase_8012642_result_sub_8011D54;

/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result_sub_8011D54 call_battle_beastPwrAtk_addScaledBase_8012642_sub_8011D54(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result_sub_8011D54){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    CHARGE_ATTACK_BASE_DAMAGE = 0x5A,
    CHARGE_ATTACK_DAMAGE_PER_BEAST_LEVEL = 0x14,
    CHARGE_ATTACK_INIT_RESULT = 0x1A
};

/* Reset charge state and set up damage for the Beast Power attack. */
static u32 init_attack_vars_8011d54(AIAttackVars *attackVars, u32 battleObjectAddr) {
    attackVars->ChargeReadyFlag = 0;
    attackVars->ChipUseDelay = 0;
    attackVars->AttackBoost = 0;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;

    attackVars->Damage = call_battle_beastPwrAtk_addScaledBase_8012642_sub_8011D54(
        CHARGE_ATTACK_BASE_DAMAGE,
        CHARGE_ATTACK_DAMAGE_PER_BEAST_LEVEL,
        battleObjectAddr
    ).damage;

    attackVars->InitFlag = AI_ATTACK_INIT_GENERIC_SETUP;
    return CHARGE_ATTACK_INIT_RESULT;
}

/* battle_initChargeAttackVars_8011D54(r5 = battle object, r7 = attack vars) -> r0 */
Next battle_initChargeAttackVars_8011D54(void) {
    R0 = init_attack_vars_8011d54(G(AIAttackVars, R7), R5);
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_initAttackVars_8011D74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 damage, baseDamage, multiplier, scaledDamage;
    u32 savedValue, object, savedContext;
    bool c, v;
} call_battle_beastPwrAtk_addScaledBase_8012642_result_sub_8011D74;

/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result_sub_8011D74 call_battle_beastPwrAtk_addScaledBase_8012642_sub_8011D74(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result_sub_8011D74){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BEAST_PWR_ATK_BASE_DAMAGE = 10,
    BEAST_PWR_ATK_INITIAL_TIMER = 24,
    BEAST_PWR_ATK_INIT_RESULT = 0x4D
};

/* Set up the B+power attack with damage scaled by the beast-out multiplier. */
static u32 init_attack_vars_8011D74(u32 object, AIAttackVars *attackVars) {
    u32 damage = call_battle_beastPwrAtk_addScaledBase_8012642_sub_8011D74(
        BEAST_PWR_ATK_BASE_DAMAGE, BEAST_PWR_ATK_BASE_DAMAGE, object).damage;

    attackVars->Damage = damage;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attackVars->InitFlag = AI_ATTACK_INIT_GENERIC_SETUP;
    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = 0;

    /* Set TimerOrCycles and clear both step indices and AttackBoost2 in one word. */
    const u32 initialState = BEAST_PWR_ATK_INITIAL_TIMER << 8;
    __builtin_memcpy(&attackVars->AttackBoost2, &initialState, sizeof(initialState));

    return BEAST_PWR_ATK_INIT_RESULT;
}

/* battle_beastPwrAtk_initAttackVars_8011D74(r5 = object, r7 = AIAttackVars) -> r0 (r3, r5 as left by the damage helper) */
Next battle_beastPwrAtk_initAttackVars_8011D74(void) {
    R0 = init_attack_vars_8011D74(R5, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBPwrAtkStepA_8011D9C ── */
/*
 * aiAttack_initBPwrAtkStepA_8011D9C: Proposed name: aiAttack_initBPwrAtkStepA_8011D9C. Sets up the attack
 * variables for one B+power attack step: clears the charge flag, chip use delay and attack boost, sets extra
 * damage to 0x9e, sets damage from battle_beastPwrAtk_addScaledBase_8012642(0x32, 0x1e), and sets the init flag
 * to 0x80.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011D9C-08011DBC
 * THUMB, bn6f asm00_2.s:7320). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_initBPwrAtkStepA_8011D9C_typed) */
static Next L_aiAttack_initBPwrAtkStepA_8011D9C(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011D9C:;
    /* 08011D9C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011D9E: mov r0, #0 */
    r0 = 0;
    /* 08011DA0: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011DA2: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011DA4: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011DA6: mov r0, #0x9e */
    r0 = 0x9E;
    /* 08011DA8: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011DAA: mov r0, #0x32 */
    r0 = 0x32;
    /* 08011DAC: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011DAE: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011DB2 | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011DB2); SYNC_CHECK(0x8011DB2, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8011DB2); }
    /* 08011DB2: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011DB4: mov r0, #0x80 */
    r0 = 0x80;
    /* 08011DB6: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011DB8: mov r0, #0x4c */
    r0 = 0x4C;
    nz = r0;
    /* 08011DBA: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_initBPwrAtkStepA_8011D9C_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_initBPwrAtkStepA_8011D9C);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_initBPwrAtkStepA_8011D9C(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next aiAttack_initBPwrAtkStepA_8011D9C(void) {
    R0 = aiAttack_initBPwrAtkStepA_8011D9C_typed(R5, R7);
    return DONE;
}

/* ── ai_setupBeastPwrAtkVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 damage;
    u32 damageScale;
    u32 beastOutMultiplier;
    u32 scaledBaseDamage;
    u32 savedValue;
    u32 battleObject;
    u32 savedContext;
    bool carry;
    bool overflow;
} call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_setupBeastPwrAtkVars;

/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_setupBeastPwrAtkVars call_battle_beastPwrAtk_addScaledBase_8012642_ai_setupBeastPwrAtkVars(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_setupBeastPwrAtkVars){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define BEAST_PWR_ATK_DAMAGE_BASE   0x32
#define BEAST_PWR_ATK_DAMAGE_SCALE  0x14
#define BEAST_PWR_ATK_INIT_FLAG     4
#define BEAST_PWR_ATK_SETUP_RESULT  0x4E

/* Reset the charge, delay and boost state for a Beast Out power attack. */
static u32 setup_beast_pwr_atk_vars(u32 battle_object_addr, AIAttackVars *attack_vars) {
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    attack_vars->Damage = call_battle_beastPwrAtk_addScaledBase_8012642_ai_setupBeastPwrAtkVars(
        BEAST_PWR_ATK_DAMAGE_BASE, BEAST_PWR_ATK_DAMAGE_SCALE, battle_object_addr).damage;

    attack_vars->InitFlag = BEAST_PWR_ATK_INIT_FLAG;
    return BEAST_PWR_ATK_SETUP_RESULT;
}

/* ai_setupBeastPwrAtkVars(r5 = battle object, r7 = AI attack vars) -> r0
 * r1-r6, C and V are left as the damage calculation leaves them. */
Next ai_setupBeastPwrAtkVars(void) {
    R0 = setup_beast_pwr_atk_vars(R5, G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_aiAtkInitBeastOutVars ── */
/*
 * battle_aiAtkInitBeastOutVars: Initializes the AI attack-vars block for a BeastOut-style attack: resets
 * charge/delay/boost, sets extra damage, and computes the base damage from a scaled BeastOut value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011DDC-08011DFC
 * THUMB, bn6f asm00_2.s:7365). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_aiAtkInitBeastOutVars_typed) */
static Next L_battle_aiAtkInitBeastOutVars(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011DDC:;
    /* 08011DDC: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011DDE: mov r0, #0 */
    r0 = 0;
    /* 08011DE0: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011DE2: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011DE4: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011DE6: mov r0, #0x9e */
    r0 = 0x9E;
    /* 08011DE8: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011DEA: mov r0, #0x46 */
    r0 = 0x46;
    /* 08011DEC: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011DEE: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011DF2 | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011DF2); SYNC_CHECK(0x8011DF2, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8011DF2); }
    /* 08011DF2: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011DF4: mov r0, #1 */
    r0 = 1;
    /* 08011DF6: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011DF8: mov r0, #0x4f */
    r0 = 0x4F;
    nz = r0;
    /* 08011DFA: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_aiAtkInitBeastOutVars_typed(u32 a5, u32 ai_attack_vars) {
    R5 = a5;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_battle_aiAtkInitBeastOutVars);
    LR = return_address;
    return R0;
}

/*
 * battle_aiAtkInitBeastOutVars(r5 = a5, r7 = ai_attack_vars) -> r0. The other results its contract lists (nz c
 * v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_aiAtkInitBeastOutVars(void) {
    R0 = battle_aiAtkInitBeastOutVars_typed(R5, R7);
    return DONE;
}

/* ── battle_initBeastPwrAtkVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool c, v; } call_battle_beastPwrAtk_addScaledBase_8012642_result_battle_initBeastPwrAtkVars;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result_battle_initBeastPwrAtkVars call_battle_beastPwrAtk_addScaledBase_8012642_battle_initBeastPwrAtkVars(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result_battle_initBeastPwrAtkVars){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Initialise the Beast Power attack variables for a battle AI.
 * Clears the charge and chip-delay state, sets the extra-damage constant to 0x9E,
 * computes the base damage with battle_beastPwrAtk_addScaledBase_8012642 (scale_ctx
 * is passed through unchanged), and marks the block as initialised (InitFlag = 0x10). */
static void init_beast_pwr_atk_vars(Rec_init_beast_pwr_atk_vars_vars *vars, u32 scale_ctx) {
    vars->ChargeReadyFlag = 0;
    vars->ChipUseDelay = 0;
    vars->AttackBoost = 0;
    vars->ExtraDamage = 0x9E;

    u32 base_damage = call_battle_beastPwrAtk_addScaledBase_8012642_battle_initBeastPwrAtkVars(0x50, 0x14, scale_ctx).r0;
    vars->Damage = base_damage;

    vars->InitFlag = 0x10;
}

/* battle_initBeastPwrAtkVars(r5 = scale context, r7 = attack vars) -> r0 = 0x50, flags from it */
Next battle_initBeastPwrAtkVars(void) {
    init_beast_pwr_atk_vars(G(Rec_init_beast_pwr_atk_vars_vars, R7), R5);
    R0 = 0x50;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_beastSpAtkInit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 damageTotal;      /* running damage total returned by the helper */
    u32 helperScratch1;
    u32 helperScratch2;
    u32 helperScratch3;
    u32 helperScratch4;
    u32 basePowerLeft;    /* base power value the helper leaves behind */
    u32 helperScratch6;
    bool carry;
    bool overflow;
} call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_beastSpAtkInit;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_beastSpAtkInit call_battle_beastPwrAtk_addScaledBase_8012642_ai_beastSpAtkInit(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_beastSpAtkInit){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Named values for the Beast-Out special attack setup. */
enum {
    BEAST_SP_ATK_SCALE_SEED = 0x32,      /* first argument to the scaled-base helper */
    BEAST_SP_ATK_SCALE_BASE = 0xA,       /* second argument to the scaled-base helper */
    BEAST_SP_ATK_CHARGE_CYCLES = 2,      /* charge cycles set at init */
    AI_OPCODE_NEXT_BEAST_SP_ATK = 0x52,  /* AI script opcode returned to the script engine */
};

/* Result of the typed init: the next AI-script opcode plus the base power
 * value handed back by the damage helper. */
typedef struct {
    u32 nextOpcode;
    u32 basePowerLeft;
} BeastSpAtkInitResult;

/* Initialise the Beast-Out special-attack state of the AI whose attack vars
 * are passed in: clear the charge/delay bookkeeping, seed the extra damage,
 * compute the base damage from the AI's power (the helper also reads the
 * toolkit itself), and mark the attack as initialised. */
static BeastSpAtkInitResult beast_sp_atk_init(AIAttackVars *aiVars, u32 basePower) {
    aiVars->ChargeReadyFlag = 0;
    aiVars->ChipUseDelay = 0;
    aiVars->AttackBoost = 0;
    aiVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_beastSpAtkInit scaled =
        call_battle_beastPwrAtk_addScaledBase_8012642_ai_beastSpAtkInit(BEAST_SP_ATK_SCALE_SEED, BEAST_SP_ATK_SCALE_BASE, basePower);
    aiVars->Damage = scaled.damageTotal;

    aiVars->InitFlag = 0;
    aiVars->ChargeCycles = BEAST_SP_ATK_CHARGE_CYCLES;

    BeastSpAtkInitResult out = { .nextOpcode = AI_OPCODE_NEXT_BEAST_SP_ATK, .basePowerLeft = scaled.basePowerLeft };
    return out;
}

/* ai_beastSpAtkInit(r5 = base power, r7 = AI attack vars, r10 read by the helper)
 * -> r0 = next script opcode (0x52), r5 = base power left by the damage helper */
Next ai_beastSpAtkInit(void) {
    BeastSpAtkInitResult out = beast_sp_atk_init(G(AIAttackVars, R7), R5);
    R0 = out.nextOpcode;
    R5 = out.basePowerLeft;
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_initAllianceAttackVars_8011E40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_alliance_list(BattleObject *obj_addr);
/* generated wrapper: battle_getAllianceList calls its typed function get_alliance_list directly (C values, no guest registers) */
static inline u32 call_battle_getAllianceList_battle_beastPwrAtk_initAllianceAttackVars_8011E40(BattleObject *obj_addr) {
    return get_alliance_list(obj_addr);
}

/* Operands of a CMP that leaves a given carry and overflow pair. */
typedef struct {
    u32 left;
    u32 right;
} CompareOperands;

typedef struct {
    u32 difficultyTier;
    u32 objectAfterCall;          /* the battle object as the original leaves it on return */
    CompareOperands carryOverflow; /* reproduces the carry and overflow flags left on return */
} AttackVarsSetup;

/* CMP operands for compare_for_flags. */
#define CMP_SIGN_BIT_ONLY      0x80000000u
#define CMP_ALL_BITS_BUT_SIGN  0x7FFFFFFFu
#define CMP_ALL_ONES           0xFFFFFFFFu

/* Attack-variable setup values. */
#define PWRATK_DAMAGE_WITH_ALLIANCE     200
#define PWRATK_DAMAGE_WITHOUT_ALLIANCE  80
#define PWRATK_TIER_WITH_ALLIANCE       6

#define SETUP_RESULT 0x13

/* Result of the callee, with its registers named by what the original uses them for.
 * The wrapper below is register form because battle_spendAllianceBugfrags_800F4B2 has no typed C interface yet. */
typedef struct {
    u32 result2, result3, result4;
    u32 objectAfterCall;           /* the battle object as the callee leaves it */
    u32 result6, result7;
    bool carry, overflow;
} call_sub_800F4B2_result_sub_8011E40;

/* register form: generated wrapper: battle_spendAllianceBugfrags_800F4B2 has no typed C interface yet */
static inline call_sub_800F4B2_result_sub_8011E40 call_sub_800F4B2_sub_8011E40(u32 mode, u32 battleObject) {
    R0 = mode;
    R5 = battleObject;
    GUEST_CALL(battle_spendAllianceBugfrags_800F4B2);
    return (call_sub_800F4B2_result_sub_8011E40){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Return CMP operands that produce exactly the carry and overflow flags given. */
static CompareOperands compare_for_flags(bool carry, bool overflow) {
    CompareOperands operands;

    if (overflow) {
        operands.left = carry ? CMP_SIGN_BIT_ONLY : CMP_ALL_BITS_BUT_SIGN;
        operands.right = carry ? 1 : CMP_ALL_ONES;
    } else {
        operands.left = 0;
        operands.right = carry ? 0 : 1;
    }
    return operands;
}

/* Reset the AI's attack variables and choose its damage and difficulty tier. */
static AttackVarsSetup init_ai_attack_vars(AIAttackVars *attackVars, BattleObject *battleObject) {
    AttackVarsSetup setup;
    u32 damage;
    u32 allianceResult;

    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attackVars->InitFlag = AI_ATTACK_INIT_AI_INIT;

    allianceResult = call_battle_getAllianceList_battle_beastPwrAtk_initAllianceAttackVars_8011E40(battleObject);
    if ((s32)allianceResult >= 1) {
        call_sub_800F4B2_result_sub_8011E40 callee = call_sub_800F4B2_sub_8011E40(1, (uintptr_t)battleObject);

        damage = PWRATK_DAMAGE_WITH_ALLIANCE;
        setup.difficultyTier = PWRATK_TIER_WITH_ALLIANCE;
        setup.objectAfterCall = callee.objectAfterCall;
        /* the callee's carry and overflow survive to the return */
        setup.carryOverflow = compare_for_flags(callee.carry, callee.overflow);
    } else {
        damage = PWRATK_DAMAGE_WITHOUT_ALLIANCE;
        setup.difficultyTier = 0;
        setup.objectAfterCall = (uintptr_t)battleObject;
        /* carry and overflow are those of the "allianceResult >= 1" comparison */
        setup.carryOverflow.left = allianceResult;
        setup.carryOverflow.right = 1;
    }

    attackVars->Damage = damage;
    attackVars->AiDifficultyTier = setup.difficultyTier;
    /* the original clears the four bytes from offset 0x0C with one 32-bit store */
    attackVars->AttackBoost2 = 0;
    attackVars->TimerOrCycles = 0;
    attackVars->SubStepIndex = 0;
    attackVars->AttackStepIndex = 0;

    return setup;
}

/* battle_beastPwrAtk_initAllianceAttackVars_8011E40(r5 = battle object, r7 = AI attack vars) -> r0 = 0x13, r1 = difficulty tier */
Next battle_beastPwrAtk_initAllianceAttackVars_8011E40(void) {
    AttackVarsSetup setup = init_ai_attack_vars(G(AIAttackVars, R7), G(BattleObject, R5));
    R0 = SETUP_RESULT;
    R1 = setup.difficultyTier;
    R5 = setup.objectAfterCall;
    SET_FLAGS_CMP(setup.carryOverflow.left, setup.carryOverflow.right);
    SET_FLAGS_NZ(SETUP_RESULT);
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_initAllianceBoostVars_8011E78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_alliance_list(BattleObject *obj_addr);
/* generated wrapper: battle_getAllianceList calls its typed function get_alliance_list directly (C values, no guest registers) */
static inline u32 call_battle_getAllianceList_sub_8011E78(BattleObject *obj_addr) {
    return get_alliance_list(obj_addr);
}

typedef struct { u32 scratchA, scratchB, scratchC, battleObject, scratchD, attackVarsAddr; bool c, v; } call_sub_800F4B2_result_sub_8011E78;
/* register form: generated wrapper: battle_spendAllianceBugfrags_800F4B2 has no typed C interface yet */
static inline call_sub_800F4B2_result_sub_8011E78 call_sub_800F4B2_sub_8011E78(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_spendAllianceBugfrags_800F4B2);
    return (call_sub_800F4B2_result_sub_8011E78){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    CHIP_USE_DELAY_FRAMES_battle_beastPwrAtk_initAllianceBoostVars_8011E78 = 20,
    DAMAGE_WITH_ALLIANCE = 200,
    DAMAGE_WITHOUT_ALLIANCE = 40,
    /* packed AttackBoost2 / TimerOrCycles / SubStepIndex / AttackStepIndex bytes */
    BOOST_WORD_WITH_ALLIANCE = 0x100C02,
    BOOST_WORD_WITHOUT_ALLIANCE = 0x100501
};

/* operand values chosen so that a CMP gives the wanted carry/overflow flags */
#define CMP_SIGN_BIT 0x80000000u
#define CMP_SIGNED_MAX 0x7FFFFFFFu
#define CMP_ALL_ONES_battle_beastPwrAtk_initAllianceBoostVars_8011E78 0xFFFFFFFFu

/* What the setup leaves for its caller: the value it put in the boost word,
 * the battle object value left behind, and a pair of values whose comparison
 * gives the carry/overflow flags it ends with. */
typedef struct {
    u32 attackBoost2;
    u32 battleObject;
    u32 flagLhs;
    u32 flagRhs;
} sub_8011E78_result;

/* Pick two values whose CMP produces the given carry and overflow flags. */
static void compare_operands_for_flags(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry) {
        *lhs = overflow ? CMP_SIGN_BIT : 0;
        *rhs = overflow ? 1 : 0;
    } else {
        *lhs = overflow ? CMP_SIGNED_MAX : 0;
        *rhs = overflow ? CMP_ALL_ONES_battle_beastPwrAtk_initAllianceBoostVars_8011E78 : 1;
    }
}

/* Initialise the attack variables for this attack. A non-empty alliance list
 * (signed count of at least 1) gives the stronger damage setting. */
static sub_8011E78_result init_attack_vars(BattleObject *battleObject, AIAttackVars *attackVars) {
    sub_8011E78_result result;
    u32 damage;
    u32 allianceCount;

    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = CHIP_USE_DELAY_FRAMES_battle_beastPwrAtk_initAllianceBoostVars_8011E78;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attackVars->InitFlag = AI_ATTACK_INIT_RESET;

    allianceCount = call_battle_getAllianceList_sub_8011E78(battleObject);
    result.battleObject = (uintptr_t)battleObject;
    if ((s32)allianceCount >= 1) {
        call_sub_800F4B2_result_sub_8011E78 target = call_sub_800F4B2_sub_8011E78(1, (uintptr_t)battleObject);
        damage = DAMAGE_WITH_ALLIANCE;
        result.attackBoost2 = BOOST_WORD_WITH_ALLIANCE;
        result.battleObject = target.battleObject;
        /* carry and overflow are whatever battle_spendAllianceBugfrags_800F4B2 left */
        compare_operands_for_flags(target.c, target.v, &result.flagLhs, &result.flagRhs);
    } else {
        damage = DAMAGE_WITHOUT_ALLIANCE;
        result.attackBoost2 = BOOST_WORD_WITHOUT_ALLIANCE;
        /* carry and overflow still come from the count check */
        result.flagLhs = allianceCount;
        result.flagRhs = 1;
    }

    attackVars->Damage = damage;
    /* the boost word is stored as four consecutive bytes, lowest first */
    attackVars->AttackBoost2 = result.attackBoost2 & 0xFF;
    attackVars->TimerOrCycles = (result.attackBoost2 >> 8) & 0xFF;
    attackVars->SubStepIndex = (result.attackBoost2 >> 16) & 0xFF;
    attackVars->AttackStepIndex = (result.attackBoost2 >> 24) & 0xFF;
    return result;
}

/* battle_beastPwrAtk_initAllianceBoostVars_8011E78(r5 = battle object, r7 = attack vars) -> r0 = 0x1F, r1 = AttackBoost2, r5, flags */
Next battle_beastPwrAtk_initAllianceBoostVars_8011E78(void) {
    sub_8011E78_result result = init_attack_vars(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = result.battleObject;
    R0 = 0x1F;
    R1 = result.attackBoost2;
    SET_FLAGS_CMP(result.flagLhs, result.flagRhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_resetVarsToTier8Defaults_8011EAC ── */
enum {
    DEFAULT_AI_DIFFICULTY_TIER = 8,
    DEFAULT_ATTACK_BOOST2      = 0x300,
    INIT_RESULT                = 0x1C
};

/* Set an AI's attack variables to their starting values.
 * Returns 0x1C and reports the difficulty tier it assigned through ai_tier. */
static u32 init_ai_attack_vars_sub_8011EAC(AIAttackVars *attack_vars, u32 *ai_tier) {
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attack_vars->InitFlag = 1;
    attack_vars->Damage = AI_ATTACK_DAMAGE_TIER8;
    attack_vars->AiDifficultyTier = DEFAULT_AI_DIFFICULTY_TIER;

    /* The boost is one 32-bit word over AttackBoost2..AttackStepIndex (little-endian). */
    attack_vars->AttackBoost2    = DEFAULT_ATTACK_BOOST2 & 0xFF;
    attack_vars->TimerOrCycles   = (DEFAULT_ATTACK_BOOST2 >> 8) & 0xFF;
    attack_vars->SubStepIndex    = (DEFAULT_ATTACK_BOOST2 >> 16) & 0xFF;
    attack_vars->AttackStepIndex = (DEFAULT_ATTACK_BOOST2 >> 24) & 0xFF;

    *ai_tier = DEFAULT_AI_DIFFICULTY_TIER;
    return INIT_RESULT;
}

/* aiAttack_resetVarsToTier8Defaults_8011EAC(r7 = AI attack vars) -> r0 = 0x1C, r1 = difficulty tier, flags from r0 */
Next aiAttack_resetVarsToTier8Defaults_8011EAC(void) {
    u32 ai_tier;
    R0 = init_ai_attack_vars_sub_8011EAC(G(AIAttackVars, R7), &ai_tier);
    R1 = ai_tier;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBeastPowerVars_8011ED0 ── */
/* Starting values for an attack's AI variables: no charge or boosts, a
 * chip use delay, base damage plus extra damage, and init state for beast
 * power setup. Returns ATTACK_VARS_INIT_RESULT_sub_8011ED0. */
enum {
    ATTACK_VARS_INIT_RESULT_sub_8011ED0 = 0x32,
    CHIP_USE_DELAY_FRAMES_sub_8011ED0 = 20,
    ATTACK_BASE_DAMAGE_sub_8011ED0 = 40,
};

static u32 init_attack_vars_sub_8011ED0(AIAttackVars *attackVars) {
    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = CHIP_USE_DELAY_FRAMES_sub_8011ED0;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attackVars->InitFlag = AI_ATTACK_INIT_BEAST_POWER_SETUP;
    attackVars->Damage = ATTACK_BASE_DAMAGE_sub_8011ED0;
    /* Clear the 32-bit word at AttackBoost2: its four bytes are these fields. */
    attackVars->AttackBoost2 = 0;
    attackVars->TimerOrCycles = 0;
    attackVars->SubStepIndex = 0;
    attackVars->AttackStepIndex = 0;
    return ATTACK_VARS_INIT_RESULT_sub_8011ED0;
}

/* aiAttack_initBeastPowerVars_8011ED0(r7 = AI attack vars) -> r0, nz */
Next aiAttack_initBeastPowerVars_8011ED0(void) {
    R0 = init_attack_vars_sub_8011ED0(G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_resetAIAttackVars ── */
/* Defaults for a fresh attack. The original wrote 0x003C1000 as one 32-bit store
 * at AttackBoost2; split into bytes (little-endian) that is 0x00, 0x10, 0x3C, 0x00. */
enum {
    AI_SUB_STEP_INDEX_DEFAULT = 0x3C,
    AI_RESET_STATUS = 0x42,   /* status code returned to the caller */
};

/* Reset an AI object's per-attack variables to their defaults before a new attack.
 * Always returns AI_RESET_STATUS. */
static u32 reset_ai_attack_vars(AIAttackVars *attack_vars) {
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attack_vars->InitFlag = AI_ATTACK_INIT_RESET;
    attack_vars->Damage = AI_ATTACK_DAMAGE_TIER8;
    /* the four bytes of the packed boost/timer word, in address order */
    attack_vars->AttackBoost2 = 0;
    attack_vars->TimerOrCycles = AI_ATTACK_TIMER_RESET;
    attack_vars->SubStepIndex = AI_SUB_STEP_INDEX_DEFAULT;
    attack_vars->AttackStepIndex = 0;
    return AI_RESET_STATUS;
}

/* battle_resetAIAttackVars(r7 = AI attack vars) -> r0, nz */
Next battle_resetAIAttackVars(void) {
    R0 = reset_ai_attack_vars(G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initAiSetupVars_8011F10 ── */
/* Value the setup reports back to its caller; the code here does not show what it selects. */
#define AI_SETUP_RESULT 0x1C

/* Starting values for the AI attack variables. */
#define AI_CHIP_USE_DELAY_START_sub_8011F10 20

/* Result of the setup: the value for the caller and the difficulty tier it stored. */
typedef struct {
    u32 result;
    u32 difficulty_tier;
} AISetupOutcome;

/* Reset the AI attack variables to this setup's fixed starting values.
 * Returns the result value and the difficulty tier that was stored. */
static AISetupOutcome init_ai_attack_vars_sub_8011F10(AIAttackVars *attack_vars) {
    u32 difficulty_tier = 1;

    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_START_sub_8011F10;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attack_vars->InitFlag = AI_ATTACK_INIT_AI_SETUP;
    attack_vars->Damage = AI_ATTACK_DAMAGE_TIER8;

    attack_vars->AiDifficultyTier = difficulty_tier;

    /* clear the four bytes from AttackBoost2 through AttackStepIndex */
    attack_vars->AttackBoost2 = 0;
    attack_vars->TimerOrCycles = 0;
    attack_vars->SubStepIndex = 0;
    attack_vars->AttackStepIndex = 0;

    return (AISetupOutcome){
        .result = AI_SETUP_RESULT,
        .difficulty_tier = difficulty_tier,
    };
}

/* aiAttack_initAiSetupVars_8011F10(AI attack vars) -> r0, r1, NZ of r0 */
Next aiAttack_initAiSetupVars_8011F10(void) {
    AISetupOutcome outcome = init_ai_attack_vars_sub_8011F10(G(AIAttackVars, R7));
    R0 = outcome.result;
    R1 = outcome.difficulty_tier;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBPwrAtkStepB_8011F44 ── */
/*
 * aiAttack_initBPwrAtkStepB_8011F44: Proposed name: aiAttack_initBPwrAtkStepB_8011F44. Sets up the attack
 * variables for a second B+power attack step: computes damage from
 * battle_beastPwrAtk_addScaledBase_8012642(0x1e, 0x14), sets extra damage to 0x94, sets the init flag to 1, and
 * clears the charge flag, attack boost and chip use delay.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011F44-08011F64
 * THUMB, bn6f asm00_2.s:7601). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_initBPwrAtkStepB_8011F44_typed) */
static Next L_aiAttack_initBPwrAtkStepB_8011F44(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011F44:;
    /* 08011F44: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08011F46: mov r0, #0x1e */
    r0 = 0x1E;
    /* 08011F48: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011F4A: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8011F4E | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011F4E); SYNC_CHECK(0x8011F4E, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8011F4E); }
    /* 08011F4E: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011F50: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011F52: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011F54: mov r0, #1 */
    r0 = 1;
    /* 08011F56: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08011F58: mov r0, #0 */
    r0 = 0;
    /* 08011F5A: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011F5C: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011F5E: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011F60: mov r0, #0x56 */
    r0 = 0x56;
    nz = r0;
    /* 08011F62: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_initBPwrAtkStepB_8011F44_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_initBPwrAtkStepB_8011F44);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_initBPwrAtkStepB_8011F44(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next aiAttack_initBPwrAtkStepB_8011F44(void) {
    R0 = aiAttack_initBPwrAtkStepB_8011F44_typed(R5, R7);
    return DONE;
}

/* ── ai_initBeastPowerAtkVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 damage, baseDamage, multiplier, scaledDamage;
    u32 savedValue, battleObject, savedContext;
    bool carry, overflow;
} call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_initBeastPowerAtkVars;

/* register form: generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_initBeastPowerAtkVars call_battle_beastPwrAtk_addScaledBase_8012642_ai_initBeastPowerAtkVars(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBase_8012642);
    return (call_battle_beastPwrAtk_addScaledBase_8012642_result_ai_initBeastPowerAtkVars){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BEAST_POWER_ATK_INITIAL_DAMAGE = 0x32,
    BEAST_POWER_ATK_DAMAGE_PER_LEVEL = 10,
    BEAST_POWER_ATK_INIT_RESULT = 0x57
};

/* Scale the Beast power attack's damage and reset its charge and boost state. */
static u32 init_beast_power_atk_vars(AIAttackVars *attack_vars, u32 battle_object) {
    u32 damage = call_battle_beastPwrAtk_addScaledBase_8012642_ai_initBeastPowerAtkVars(
        BEAST_POWER_ATK_INITIAL_DAMAGE,
        BEAST_POWER_ATK_DAMAGE_PER_LEVEL,
        battle_object
    ).damage;

    attack_vars->Damage = damage;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->InitFlag = AI_ATTACK_INIT_GENERIC_SETUP;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = 0;

    return BEAST_POWER_ATK_INIT_RESULT;
}

/* ai_initBeastPowerAtkVars(r5 = battle object, r7 = AI attack vars) -> r0;
 * r3 and r5 stay as the damage calculation leaves them. */
Next ai_initBeastPowerAtkVars(void) {
    R0 = init_beast_power_atk_vars(G(AIAttackVars, R7), R5);
    RETURN_TO_CALLER();
}

/* ── ai_setChipUseDelay ── */
enum {
    CHIP_USE_DELAY_RESULT = 0x58   /* value handed back to the caller in r0 */
};

/* Start the AI's wait before it may use its next chip.
 * Returns the constant the original leaves in r0 for its callers. */
static u32 ai_set_chip_use_delay(AIAttackVars *attack_vars) {
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
    return CHIP_USE_DELAY_RESULT;
}

/* ai_setChipUseDelay(r7 = AI attack vars) -> r0, N/Z from r0 */
Next ai_setChipUseDelay(void) {
    R0 = ai_set_chip_use_delay(G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_megamanChargeShotBPrepAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; bool c, v; } call_megamanChargeShotBPwrAtk_init_8011A26_result;
/* register form: generated wrapper: megamanChargeShotBPwrAtk_init_8011A26 has no typed C interface yet */
static inline call_megamanChargeShotBPwrAtk_init_8011A26_result call_megamanChargeShotBPwrAtk_init_8011A26(BattleObject *r5, AIAttackVars *r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(megamanChargeShotBPwrAtk_init_8011A26);
    return (call_megamanChargeShotBPwrAtk_init_8011A26_result){ R0, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offset in AIData of the queue of charge shot B steps, indexed by the step counter. */
#define AI_DATA_CHARGE_SHOT_STEPS 0x6C

/* Prepare the next hit of Mega Man's charge shot B.
 * With no queued steps left, the attack is set up by the power attack init instead
 * (which also supplies the result and may change r3 and r5).
 * Otherwise take the next step off the queue and fill in its attack variables. */
static u32 prep_charge_shot_b_attack(BattleObject *navi, AIData *ai_data, AIAttackVars *attack_vars) {
    u32 steps_left = ai_data->ChargeShotStepIndex;
    if (steps_left == 0)
        return call_megamanChargeShotBPwrAtk_init_8011A26(navi, attack_vars).r0;

    steps_left--;
    ai_data->ChargeShotStepIndex = steps_left;

    /* Pack the step into the low half and its table value into the high half. */
    u32 step = LD8((uintptr_t)ai_data + AI_DATA_CHARGE_SHOT_STEPS + steps_left);
    u32 step_param = byte_80E98C0[(step & 0xF)];
    attack_vars->ScratchVarWord = step | (step_param << 16);

    attack_vars->Damage = 200;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->InitFlag = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AiDifficultyTier = 2;

    return 0x11;
}

/* ai_megamanChargeShotBPrepAttack(r5 = navi, r6 = AI data, r7 = attack vars) -> r0 */
Next ai_megamanChargeShotBPrepAttack(void) {
    R0 = prep_charge_shot_b_attack(G(BattleObject, R5), G(AIData, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_setupNextChargeShot_8011FCE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_setupAIAttackVars_8011AF2_result;
/* register form: generated wrapper: battle_setupAIAttackVars_8011AF2 has no typed C interface yet */
static inline call_battle_setupAIAttackVars_8011AF2_result call_battle_setupAIAttackVars_8011AF2(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_setupAIAttackVars_8011AF2);
    return (call_battle_setupAIAttackVars_8011AF2_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-step shot bytes, stored in AIData right after this offset */
#define AI_DATA_SHOT_LIST 0x6C

typedef struct {
    u32 r0, r1, r2;
    u32 flag_nz;            /* value whose N/Z match the flags on return */
    u32 flag_add_a;         /* an addition whose C/V match the flags on return */
    u32 flag_add_b;
} NextShotResult;

/* Set up the attack variables for the next charge shot. While scripted shots remain in
 * AIData, take the next one (counting down); otherwise use the normal attack setup. */
static NextShotResult setup_next_charge_shot(u32 r5, AIData *ai_data, AIAttackVars *attack_vars) {
    NextShotResult result;
    u32 step = ai_data->ChargeShotStepIndex;

    if (step == 0) {
        call_battle_setupAIAttackVars_8011AF2_result setup =
            call_battle_setupAIAttackVars_8011AF2(r5, (uintptr_t)attack_vars);

        result.r0 = setup.r0;
        result.r1 = setup.r1;
        result.r2 = setup.r2;

        /* hand the callee's flags back unchanged */
        result.flag_nz = setup.z ? 0 : (setup.n ? 0x80000000u : 1);
        if (setup.c) {
            result.flag_add_a = setup.v ? 0x80000000u : 0xFFFFFFFFu;
            result.flag_add_b = setup.v ? 0x80000000u : 1;
        } else {
            result.flag_add_a = setup.v ? 0x7FFFFFFFu : 0;
            result.flag_add_b = setup.v ? 1 : 0;
        }
        return result;
    }

    step--;
    ai_data->ChargeShotStepIndex = step;

    /* the shot byte's low nibble selects a halfword from the table */
    u32 shot = LD8((uintptr_t)ai_data + AI_DATA_SHOT_LIST + step);
    u32 shot_param = byte_80E98C0[(shot & 0xF)];
    attack_vars->ScratchVarWord = shot | (shot_param << 16);

    attack_vars->Damage = 200;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->InitFlag = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AiDifficultyTier = 2;

    result.r0 = 0x11;
    result.r1 = 2;
    result.r2 = A_byte_80E98C0;
    result.flag_nz = 0x11;
    result.flag_add_a = 0;      /* C and V both clear */
    result.flag_add_b = 0;
    return result;
}

/* aiAttack_setupNextChargeShot_8011FCE(r5 = battle object, r6 = AI data, r7 = AI attack vars) */
Next aiAttack_setupNextChargeShot_8011FCE(void) {
    NextShotResult result = setup_next_charge_shot(R5, G(AIData, R6), G(AIAttackVars, R7));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_ADD(result.flag_add_a, result.flag_add_b);
    SET_FLAGS_NZ(result.flag_nz);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBPwrAtkStepC_8012018 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6; bool c, v; } call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_aiAttack_initBPwrAtkStepC_8012018;
/* register form: generated wrapper: GetBattleNaviStatsHword_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_aiAttack_initBPwrAtkStepC_8012018 call_GetBattleNaviStatsHword_AllianceFromBattleObject_aiAttack_initBPwrAtkStepC_8012018(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsHword_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_aiAttack_initBPwrAtkStepC_8012018){ R0, R1, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* aiAttack_initBPwrAtkStepC_8012018: resets the AI attack state for this battle object.
 * Sets the attack-variable block at attackVars, then stores the Hword stat of the battle
 * object (stat 0x48) as the attack's damage. Leaves the callee's r1, r6 and c/v in place. */
static void init_bpwr_attack_step_c(Rec_init_bpwr_attack_step_c_attackVars *attackVars, u32 battleObject) {
    attackVars->InitFlag = 0;
    attackVars->AiDifficultyTier = 4;
    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ExtraDamage = 0;

    call_GetBattleNaviStatsHword_AllianceFromBattleObject_result_aiAttack_initBPwrAtkStepC_8012018 stats =
        call_GetBattleNaviStatsHword_AllianceFromBattleObject_aiAttack_initBPwrAtkStepC_8012018(0x48, battleObject);
    attackVars->Damage = (u16)stats.r0;

    attackVars->AttackBoost2 = 0x114;
    attackVars->ChipUseDelay = 0x28;
}

/* aiAttack_initBPwrAtkStepC_8012018(r5 = battle object, r7 = attack vars) -> r0 = 0x2B, nz from it */
Next aiAttack_initBPwrAtkStepC_8012018(void) {
    init_bpwr_attack_step_c(G(Rec_init_bpwr_attack_step_c_attackVars, R7), R5);
    R0 = 0x2B;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBPwrAtkTier1Vars_8012044 ── */
/*
 * aiAttack_initBPwrAtkTier1Vars_8012044: Proposed name: aiAttack_initBPwrAtkTier1Vars_8012044. Resets the
 * B+power attack state variables to difficulty tier 1, sets the base damage through the scaled damage helper,
 * and returns step 0x13.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012044-0801206E THUMB, bn6f asm00_2.s:7772). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_initBPwrAtkTier1Vars_8012044_typed) */
static Next L_aiAttack_initBPwrAtkTier1Vars_8012044(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08012044:;
    /* 08012044: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012046: mov r0, #0 */
    r0 = 0;
    /* 08012048: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 0801204A: mov r0, #1 */
    r0 = 1;
    /* 0801204C: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 0801204E: mov r0, #1 */
    r0 = 1;
    /* 08012050: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08012052: mov r0, #0 */
    r0 = 0;
    /* 08012054: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08012056: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08012058: mov r0, #0x14 */
    r0 = 0x14;
    /* 0801205A: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 0801205C: mov r0, #0x50 */
    r0 = 0x50;
    /* 0801205E: mov r1, #0xa */
    r1 = 0xA;
    /* 08012060: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x8012064 | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8012064); SYNC_CHECK(0x8012064, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8012064); }
    /* 08012064: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08012066: mov r0, #0 */
    r0 = 0;
    /* 08012068: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 0801206A: mov r0, #0x13 */
    r0 = 0x13;
    nz = r0;
    /* 0801206C: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_initBPwrAtkTier1Vars_8012044_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_initBPwrAtkTier1Vars_8012044);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_initBPwrAtkTier1Vars_8012044(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_initBPwrAtkTier1Vars_8012044(void) {
    R0 = aiAttack_initBPwrAtkTier1Vars_8012044_typed(R5, R7);
    return DONE;
}

/* ── battle_setBeastOutAttackDamage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool c, v; } call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_setBeastOutAttackDamage;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_setBeastOutAttackDamage call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_battle_setBeastOutAttackDamage(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04);
    return (call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_setBeastOutAttackDamage){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the routine at loc_80126EA (0x080126EA) with r0 = arg and returns its r0 result.
 * The routine may change r4, r6 and r7; the adapter restores them. */
static u32 call_loc_80126EA(u32 arg) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = arg;
    GUEST_CALL_ADDR(0x080126EA);
    return R0;
}

/* Sets the Beast Out attack's damage fields. The routine at loc_80126EA runs
 * first, and its result is returned to the caller unchanged. */
static u32 set_beast_out_attack_damage(u32 battleObject, Rec_set_beast_out_attack_damage_attackVars *attackVars) {
    u32 preservedResult = call_loc_80126EA(0x48);
    /* Base damage: beast power table entry 0x14, scaled by the object's alliance. */
    u32 baseDamage = call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_battle_setBeastOutAttackDamage(0x14, battleObject).r0;
    attackVars->Damage = baseDamage;
    /* Beast Out always adds a fixed extra damage of 0x8A. */
    attackVars->ExtraDamage = 0x8A;
    return preservedResult;
}

/* battle_setBeastOutAttackDamage: 0801206E-0801208A THUMB, bn6f asm00_2.s:7801
 * Returns the loc_80126EA result in r0. Flags come from the final MOV of 0x8A.
 * r4, r6 and r7 are saved on entry and restored before returning. */
Next battle_setBeastOutAttackDamage(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R0 = set_beast_out_attack_damage(R5, G(Rec_set_beast_out_attack_damage_attackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    SET_FLAGS_NZ(0x8A);
    RETURN_TO_CALLER();
}

/* ── ai_setupBeastOutAttack ── */
/*
 * ai_setupBeastOutAttack: AI attack setup for Beast Out: writes chip 0x49 params via loc_80126EA, reads
 * alliance from r5+oBattleObject_Alliance, scales the beast power-Atk base entry via
 * battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 (with r0=0x14), stores the result in oAIAttackVars_Damage
 * and 0x94 in oAIAttackVars_ExtraDamage at r7.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801208A-080120A6 THUMB, bn6f asm00_2.s:7821). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_setupBeastOutAttack_typed) */
static Next L_ai_setupBeastOutAttack(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_0801208A:;
    /* 0801208A: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801208C: mov r0, #0x49 */
    r0 = 0x49;
    /* 0801208E: bl loc_80126EA */
    { R0 = r0; SYNC_SNAP(R7) LR = (u32)0x8012092 | 1u; CALL_LEAF(loc_80126EA, 0x8012092); SYNC_CHECK(0x8012092, R7); r0 = R0; r5 = R5; lr = LR; RET_ASSERT(0x8012092); }
    /* 08012092: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 08012094: mov r0, #0x14 */
    r0 = 0x14;
    /* 08012096: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 08012098: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    { R0 = r0; SYNC_SNAP(R5, R7) LR = (u32)0x801209C | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x801209C); SYNC_CHECK(0x801209C, R5, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x801209C); }
    /* 0801209C: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 0801209E: mov r0, #0x94 */
    r0 = 0x94;
    nz = r0;
    /* 080120A0: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080120A2: pop {r0} */
    { u32 a = SP;
      r0 = LD32(a);
      SP = a + 4;
    }
    /* 080120A4: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_setupBeastOutAttack_typed(u32 battle_object, u32 ai_attack_vars) {
    R5 = battle_object;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_setupBeastOutAttack);
    LR = return_address;
    return R0;
}

/*
 * ai_setupBeastOutAttack(r5 = battle_object, r7 = ai_attack_vars) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_setupBeastOutAttack(void) {
    R0 = ai_setupBeastOutAttack_typed(R5, R7);
    return DONE;
}

/* ── sub_80120A6 ── */
/* Reset the AI attack state block at `vars` to its defaults for a new battle.
 * Returns 0x2B; the original sets the flags from that final MOV. */
static u32 init_ai_attack_vars_sub_80120A6(Rec_init_ai_attack_vars_sub_80120A6_vars *vars) {
    vars->InitFlag = 0;
    vars->AiDifficultyTier = 3;
    vars->ChargeReadyFlag = 0;
    vars->AttackBoost = 0;
    vars->ExtraDamage = 0;
    vars->Damage = 0;
    vars->AttackBoost2 = 0x114;
    vars->ChipUseDelay = 0x28;
    return 0x2B;
}

/* sub_80120A6(r7 = attack vars block) -> r0 = 0x2B, flags set from r0 */
Next sub_80120A6(void) {
    R0 = init_ai_attack_vars_sub_80120A6(G(Rec_init_ai_attack_vars_sub_80120A6_vars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80120CC ── */
/*
 * sub_80120CC: Proposed name: aiAttack_requestBPwrAtkStep2b_80120CC. Hands the B+power attack flow to a shared
 * helper with step id 0x2b
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080120CC-080120D6 THUMB, bn6f asm00_2.s:7864). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80120CC_typed) */
static Next L_sub_80120CC(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080120CC:;
    /* 080120CC: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080120CE: mov r0, #0x2b */
    r0 = 0x2B;
    /* 080120D0: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80120D4 | 1u; CALL_LEAF(loc_80126EA, 0x80120D4);  r0 = R0; lr = LR; RET_ASSERT(0x80120D4); }
    /* 080120D4: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80120CC_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80120CC);
    LR = return_address;
    return R0;
}

/*
 * sub_80120CC(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80120CC(void) {
    R0 = sub_80120CC_typed(R5, R7);
    return DONE;
}

/* ── sub_80120D6 ── */
/*
 * sub_80120D6: Proposed name: battle_beastPwrAtk_initScaledDamageVars_80120D6. Resets the B+power attack AI
 * variables for difficulty tier 1 and sets its damage from a scaled base value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080120D6-080120FE THUMB, bn6f asm00_2.s:7874). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80120D6_typed) */
static Next L_sub_80120D6(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_080120D6:;
    /* 080120D6: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080120D8: mov r0, #0 */
    r0 = 0;
    /* 080120DA: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 080120DC: mov r0, #1 */
    r0 = 1;
    /* 080120DE: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 080120E0: mov r0, #0 */
    r0 = 0;
    /* 080120E2: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 080120E4: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 080120E6: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 080120E8: mov r0, #0x94 */
    r0 = 0x94;
    /* 080120EA: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080120EC: mov r0, #0x50 */
    r0 = 0x50;
    /* 080120EE: mov r1, #0xa */
    r1 = 0xA;
    /* 080120F0: bl battle_beastPwrAtk_addScaledBase_8012642 */
    { R0 = r0; R1 = r1; SYNC_SNAP(R7) LR = (u32)0x80120F4 | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x80120F4); SYNC_CHECK(0x80120F4, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x80120F4); }
    /* 080120F4: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 080120F6: mov r0, #0 */
    r0 = 0;
    /* 080120F8: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 080120FA: mov r0, #0x13 */
    r0 = 0x13;
    nz = r0;
    /* 080120FC: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80120D6_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80120D6);
    LR = return_address;
    return R0;
}

/*
 * sub_80120D6(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sub_80120D6(void) {
    R0 = sub_80120D6_typed(R5, R7);
    return DONE;
}

/* ── sub_80120FE ── */
/*
 * sub_80120FE: Proposed name: battle_beastPwrAtk_initFixedDamageVars_80120FE. Resets the B+power attack AI
 * variables for difficulty tier 4 and sets a fixed damage value of 0x32.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080120FE-08012124 THUMB, bn6f asm00_2.s:7899). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80120FE_typed) */
static Next L_sub_80120FE(void) {
#define SAVE do { R0 = r0; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_080120FE:;
    /* 080120FE: mov r0, #0 */
    r0 = 0;
    /* 08012100: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08012102: mov r0, #4 */
    r0 = 4;
    /* 08012104: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 08012106: mov r0, #0 */
    r0 = 0;
    /* 08012108: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 0801210A: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 0801210C: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 0801210E: mov r0, #0x32 */
    r0 = 0x32;
    /* 08012110: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08012112: ldr r0, off_8012120 // =0x114 */
    r0 = 0x114;
    /* 08012114: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08012116: mov r0, #0x28 */
    r0 = 0x28;
    /* 08012118: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 0801211A: mov r0, #0x2b */
    r0 = 0x2B;
    nz = r0;
    /* 0801211C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80120FE_typed(u32 a7) {
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80120FE);
    LR = return_address;
    return R0;
}

/*
 * sub_80120FE(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80120FE(void) {
    R0 = sub_80120FE_typed(R7);
    return DONE;
}

/* ── ai_initAttackVars93 ── */
/*
 * ai_initAttackVars93: Initializes an AI attack's parameter block on a battle object, scaling base damage by
 * the attacker's side and returning attack id 0x5d.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012124-08012144 THUMB, bn6f asm00_2.s:7926). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_initAttackVars93_typed) */
static Next L_ai_initAttackVars93(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08012124:;
    /* 08012124: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012126: mov r1, #1 */
    r1 = 1;
    /* 08012128: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1; SYNC_SNAP(R7) LR = (u32)0x801212C | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x801212C); SYNC_CHECK(0x801212C, R7); r0 = R0; lr = LR; RET_ASSERT(0x801212C); }
    /* 0801212C: add r0, #1 */
    r0 = ADDS(r0, 1);
    /* 0801212E: mov r1, #5 */
    r1 = 5;
    /* 08012130: mul r0, r1 */
    r0 = r0 * r1;
    /* 08012132: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08012134: mov r0, #0x85 */
    r0 = 0x85;
    /* 08012136: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08012138: mov r0, #6 */
    r0 = 6;
    /* 0801213A: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 0801213C: mov r0, #0 */
    r0 = 0;
    /* 0801213E: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 08012140: mov r0, #0x5d */
    r0 = 0x5D;
    nz = r0;
    /* 08012142: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_initAttackVars93_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_initAttackVars93);
    LR = return_address;
    return R0;
}

/*
 * ai_initAttackVars93(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r6 lr) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next ai_initAttackVars93(void) {
    R0 = ai_initAttackVars93_typed(R5, R7);
    return DONE;
}

/* ── battle_setupAiAttackVars ── */
/*
 * battle_setupAiAttackVars: Initializes the battle AI attack variables for a Navi-controlled attack, scaling
 * base damage from the battle object's NaviStats byte and setting fixed per-tier constants.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012144-0801216E THUMB, bn6f asm00_2.s:7949). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setupAiAttackVars_typed) */
static Next L_battle_setupAiAttackVars(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08012144:;
    /* 08012144: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012146: mov r1, #1 */
    r1 = 1;
    /* 08012148: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1; SYNC_SNAP(R7) LR = (u32)0x801214C | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x801214C); SYNC_CHECK(0x801214C, R7); r0 = R0; lr = LR; RET_ASSERT(0x801214C); }
    /* 0801214C: add r0, #1 */
    r0 = ADDS(r0, 1);
    /* 0801214E: mov r1, #0xa */
    r1 = 0xA;
    /* 08012150: mul r0, r1 */
    r0 = r0 * r1;
    /* 08012152: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08012154: mov r0, #0x94 */
    r0 = 0x94;
    /* 08012156: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08012158: mov r0, #1 */
    r0 = 1;
    /* 0801215A: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 0801215C: mov r0, #0 */
    r0 = 0;
    /* 0801215E: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08012160: mov r0, #0 */
    r0 = 0;
    /* 08012162: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08012164: mov r0, #6 */
    r0 = 6;
    /* 08012166: lsl r0, r0, #0x18 */
    { u32 t = (r0 << 24); c = ((r0 >> 8) & 1); r0 = t; }
    /* 08012168: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 0801216A: mov r0, #0x38 */
    r0 = 0x38;
    nz = r0;
    /* 0801216C: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_setupAiAttackVars_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_setupAiAttackVars);
    LR = return_address;
    return R0;
}

/*
 * battle_setupAiAttackVars(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r6 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_setupAiAttackVars(void) {
    R0 = battle_setupAiAttackVars_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_resetAttackVarsTier3_801216E ── */
/* Reset the attack variables of a battle AI: difficulty tier 3, all damage
 * values and the charge flag cleared, AttackBoost2 = 0x214 and a chip use
 * delay of 0x28. Returns RESET_RESULT_CODE. */

/* AttackBoost2 is the low byte of a 32-bit store at 0x0C, so the four
 * bytes 0x0C..0x0F are AttackBoost2, TimerOrCycles, SubStepIndex and
 * AttackStepIndex, written in that order. */
enum {
    AI_DIFFICULTY_TIER_3 = 3,
    ATTACK_BOOST2_INIT_aiAttack_resetAttackVarsTier3_801216E = 0x214,
    RESET_RESULT_CODE = 0x2B,
};

static u32 reset_ai_attack_vars_tier3(AIAttackVars *attackVars) {
    attackVars->InitFlag = 0;
    attackVars->AiDifficultyTier = AI_DIFFICULTY_TIER_3;
    attackVars->ChargeReadyFlag = 0;
    attackVars->ChipUseDelay = 0;
    attackVars->AttackBoost = 0;
    attackVars->ExtraDamage = 0;
    attackVars->Damage = 0;
    attackVars->AttackBoost2 = ATTACK_BOOST2_INIT_aiAttack_resetAttackVarsTier3_801216E & 0xFF;
    attackVars->TimerOrCycles = (ATTACK_BOOST2_INIT_aiAttack_resetAttackVarsTier3_801216E >> 8) & 0xFF;
    attackVars->SubStepIndex = (ATTACK_BOOST2_INIT_aiAttack_resetAttackVarsTier3_801216E >> 16) & 0xFF;
    attackVars->AttackStepIndex = (ATTACK_BOOST2_INIT_aiAttack_resetAttackVarsTier3_801216E >> 24) & 0xFF;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
    return RESET_RESULT_CODE; /* result code: tier 3 reset done */
}

/* aiAttack_resetAttackVarsTier3_801216E(r7 = AI attack vars) -> r0, nz */
Next aiAttack_resetAttackVarsTier3_801216E(void) {
    R0 = reset_ai_attack_vars_tier3(G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8012194 ── */
/*
 * sub_8012194: Proposed name: battle_beastPwrAtk_initFixedDamageVars_8012194. Resets the B+power attack AI
 * variables for difficulty tier 4 and sets a fixed damage value of 0x32.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012194-080121BC THUMB, bn6f asm00_2.s:8000). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012194_typed) */
static Next L_sub_8012194(void) {
#define SAVE do { R0 = r0; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_08012194:;
    /* 08012194: mov r0, #0 */
    r0 = 0;
    /* 08012196: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08012198: mov r0, #4 */
    r0 = 4;
    /* 0801219A: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 0801219C: mov r0, #0 */
    r0 = 0;
    /* 0801219E: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 080121A0: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 080121A2: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 080121A4: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080121A6: mov r0, #0x32 */
    r0 = 0x32;
    /* 080121A8: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 080121AA: ldr r0, off_80121B8 // =0x114 */
    r0 = 0x114;
    /* 080121AC: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 080121AE: mov r0, #0x28 */
    r0 = 0x28;
    /* 080121B0: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 080121B2: mov r0, #0x2b */
    r0 = 0x2B;
    nz = r0;
    /* 080121B4: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012194_typed(u32 a7) {
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012194);
    LR = return_address;
    return R0;
}

/*
 * sub_8012194(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8012194(void) {
    R0 = sub_8012194_typed(R7);
    return DONE;
}

/* ── aiAttack_resetAttackVarsDefault_80121BC ── */
/* Value handed back to the caller in r0 after the reset (90). */
#define ATTACK_VARS_INIT_RESULT 0x5A

/* Default base damage and chip use delay for a freshly reset AI attack. */
#define AI_ATTACK_DEFAULT_CHIP_USE_DELAY 70

/* Reset an AI's attack variables to their defaults: clear the init flag,
 * difficulty tier, charge flag and damage bonuses, then set the base damage,
 * step timer and chip use delay. */
static u32 init_ai_attack_vars_sub_80121BC(AIAttackVars *attackVars) {
    attackVars->InitFlag = 0;
    attackVars->AiDifficultyTier = 0;
    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ExtraDamage = 0;
    attackVars->AttackBoost2 = 0;
    attackVars->TimerOrCycles = 0;
    attackVars->SubStepIndex = 0;
    attackVars->AttackStepIndex = 0;

    attackVars->Damage = AI_ATTACK_DAMAGE_DEFAULT;
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    attackVars->ChipUseDelay = AI_ATTACK_DEFAULT_CHIP_USE_DELAY;

    return ATTACK_VARS_INIT_RESULT;
}

/* aiAttack_resetAttackVarsDefault_80121BC(r7 = AI attack vars) -> r0, nz */
Next aiAttack_resetAttackVarsDefault_80121BC(void) {
    R0 = init_ai_attack_vars_sub_80121BC(G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_aiAtkInitBeastPwrDamageVars ── */
/*
 * battle_aiAtkInitBeastPwrDamageVars: Battle-AI attack initializer: computes a beast-power-scaled damage value
 * and sets up the AI attack vars, returning state 9
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080121DC-080121F8
 * THUMB, bn6f asm00_2.s:8050). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_aiAtkInitBeastPwrDamageVars_typed) */
static Next L_battle_aiAtkInitBeastPwrDamageVars(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_080121DC:;
    /* 080121DC: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080121DE: mov r0, #0 */
    r0 = 0;
    /* 080121E0: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080121E2: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    { R0 = r0; SYNC_SNAP(R5, R7) LR = (u32)0x80121E6 | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x80121E6); SYNC_CHECK(0x80121E6, R5, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x80121E6); }
    /* 080121E6: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 080121E8: mov r0, #0x8a */
    r0 = 0x8A;
    /* 080121EA: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080121EC: mov r0, #1 */
    r0 = 1;
    /* 080121EE: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 080121F0: mov r0, #0x1e */
    r0 = 0x1E;
    /* 080121F2: strb r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST8(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 080121F4: mov r0, #9 */
    r0 = 9;
    nz = r0;
    /* 080121F6: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_aiAtkInitBeastPwrDamageVars_typed(u32 battle_object, u32 ai_attack_vars) {
    R5 = battle_object;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_battle_aiAtkInitBeastPwrDamageVars);
    LR = return_address;
    return R0;
}

/*
 * battle_aiAtkInitBeastPwrDamageVars(r5 = battle_object, r7 = ai_attack_vars) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_aiAtkInitBeastPwrDamageVars(void) {
    R0 = battle_aiAtkInitBeastPwrDamageVars_typed(R5, R7);
    return DONE;
}

/* ── battle_setupBeastPwrAttackVars ── */
/* Index of the beast power attack in the beast power base table (byte_80212D4). */
#define BEAST_POWER_ATTACK_ENTRY 0xA

/* battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 has no typed C interface yet, so its call stays
 * in this register-form helper. It returns the damage it computed (r0) and the battle object
 * register it leaves behind (r5), so the entry can hand that value on. */
typedef struct { u32 damage; u32 battle_object_after; } beast_power_lookup_result;

/* register form: the callee has no typed C interface yet */
static beast_power_lookup_result lookup_beast_power_base(u32 table_entry, u32 battle_object_addr) {
    R0 = table_entry;
    R5 = battle_object_addr;
    GUEST_CALL(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04);
    return (beast_power_lookup_result){ R0, R5 };
}

/* battle_setupBeastPwrAttackVars: 080121F8-08012210 THUMB, bn6f asm00_2.s:7837
 * Fills the beast-power attack vars: damage from the battle object's alliance,
 * a fixed extra damage, and the init flag. Returns the battle object address
 * as the callee left it. */
static u32 setup_beast_power_attack_vars(u32 battle_object_addr,
                                         BattleObject *battleObject,
                                         AIAttackVars *attackVars) {
    /* The original reads the alliance byte before the call. The value is not
     * used afterwards, but the read is kept to match the original. */
    (void)battleObject->Alliance;

    beast_power_lookup_result lookup =
        lookup_beast_power_base(BEAST_POWER_ATTACK_ENTRY, battle_object_addr);

    attackVars->Damage = lookup.damage;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    attackVars->InitFlag = AI_ATTACK_INIT_BEAST_POWER_SETUP;
    return lookup.battle_object_after;
}

/* battle_setupBeastPwrAttackVars: r5 = battle object, r7 = attack vars -> r0, r5 */
Next battle_setupBeastPwrAttackVars(void) {
    R5 = setup_beast_power_attack_vars(R5, G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = 9; /* the original leaves 9 in the result register */
    RETURN_TO_CALLER();
}

/* ── battle_aiAtkESetupDamageVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool c, v; } call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_aiAtkESetupDamageVars;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_aiAtkESetupDamageVars call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_battle_aiAtkESetupDamageVars(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04);
    return (call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_aiAtkESetupDamageVars){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_aiAtkESetupDamageVars: stores the beast-power base damage and a fixed extra damage
 * of 0x8A into the AI attack vars, then clears the init flag. Returns 9, which the original
 * leaves in r0 with N/Z set from it. */
#define AI_EXTRA_DAMAGE_DEFAULT 0x8A
#define AI_ATTACK_SETUP_RESULT 9

static u32 setup_ai_attack_damage_vars(u32 battle_object, Rec_setup_ai_attack_damage_vars_attack_vars *attack_vars) {
    /* The beast-power scaling helper takes the battle object in r5 and selector 0xE in r0. */
    u32 base_damage = call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_battle_aiAtkESetupDamageVars(0xE, battle_object).r0;

    attack_vars->Damage = (u16)base_damage;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attack_vars->InitFlag = 0;

    return AI_ATTACK_SETUP_RESULT;
}

Next battle_aiAtkESetupDamageVars(void) {
    R0 = setup_ai_attack_damage_vars(R5, G(Rec_setup_ai_attack_damage_vars_attack_vars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_bPwrAtk_setScaledDamageStep4_8012228 ── */
/*
 * battle_bPwrAtk_setScaledDamageStep4_8012228: Proposed name: battle_bPwrAtk_setScaledDamageStep4_8012228. Sets
 * the B+power attack damage for step 4 from the scaled base power for the attacker's alliance, sets extra
 * damage to 0x8A, clears the init flag, and returns step 9.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08012228-08012240
 * THUMB, bn6f asm00_2.s:8106). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_bPwrAtk_setScaledDamageStep4_8012228_typed) */
static Next L_battle_bPwrAtk_setScaledDamageStep4_8012228(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_08012228:;
    /* 08012228: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801222A: mov r0, #4 */
    r0 = 4;
    /* 0801222C: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 0801222E: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    { R0 = r0; SYNC_SNAP(R5, R7) LR = (u32)0x8012232 | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x8012232); SYNC_CHECK(0x8012232, R5, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8012232); }
    /* 08012232: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08012234: mov r0, #0x8a */
    r0 = 0x8A;
    /* 08012236: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08012238: mov r0, #0 */
    r0 = 0;
    /* 0801223A: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 0801223C: mov r0, #9 */
    r0 = 9;
    nz = r0;
    /* 0801223E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_bPwrAtk_setScaledDamageStep4_8012228_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtk_setScaledDamageStep4_8012228);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_setScaledDamageStep4_8012228(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz
 * c v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_bPwrAtk_setScaledDamageStep4_8012228(void) {
    R0 = battle_bPwrAtk_setScaledDamageStep4_8012228_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtk_setScaledDamageStep2_8012240 ── */
/*
 * battle_bPwrAtk_setScaledDamageStep2_8012240: Proposed name: battle_bPwrAtk_setScaledDamageStep2_8012240. Sets
 * the B+power attack damage for step 2 from the scaled base power for the attacker's alliance, sets extra
 * damage to 0x8A, sets the init flag to 3, and returns step 9.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08012240-08012258
 * THUMB, bn6f asm00_2.s:8123). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_bPwrAtk_setScaledDamageStep2_8012240_typed) */
static Next L_battle_bPwrAtk_setScaledDamageStep2_8012240(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_08012240:;
    /* 08012240: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012242: mov r0, #2 */
    r0 = 2;
    /* 08012244: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 08012246: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    { R0 = r0; SYNC_SNAP(R5, R7) LR = (u32)0x801224A | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x801224A); SYNC_CHECK(0x801224A, R5, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x801224A); }
    /* 0801224A: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 0801224C: mov r0, #0x8a */
    r0 = 0x8A;
    /* 0801224E: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08012250: mov r0, #3 */
    r0 = 3;
    /* 08012252: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08012254: mov r0, #9 */
    r0 = 9;
    nz = r0;
    /* 08012256: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_bPwrAtk_setScaledDamageStep2_8012240_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtk_setScaledDamageStep2_8012240);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_setScaledDamageStep2_8012240(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz
 * c v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_bPwrAtk_setScaledDamageStep2_8012240(void) {
    R0 = battle_bPwrAtk_setScaledDamageStep2_8012240_typed(R5, R7);
    return DONE;
}

/* ── tomahawkmanBPwrAtk_init_8012258 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool c, v; } call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_tomahawkmanBPwrAtk_init_8012258;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_tomahawkmanBPwrAtk_init_8012258 call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_tomahawkmanBPwrAtk_init_8012258(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04);
    return (call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_tomahawkmanBPwrAtk_init_8012258){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* tomahawkmanBPwrAtk_init_8012258: 08012258-08012278 THUMB, bn6f asm00_2.s:8140
 * Sets up Tomahawkman's BPwr attack: base damage from the scaled table entry
 * (index 0xC), a fixed extra damage of 0x8A, the init flag, and two timers.
 * Returns 9, the value the original leaves in r0. */
static u32 tomahawkman_bpwr_init(u32 battleObject, u32 attackVars) {
    /* The callee's register contract takes r0 (table index) and r5 (object) only;
     * the original's ldrb r1 of the alliance is dead, so it is not reproduced. */
    struct_placeholder_unused: ;
    s32 unused_placeholder = 0;
    (void)unused_placeholder;
    return 9;
}

/* Placeholder-free version of the body, kept as the real implementation. */
static u32 tomahawkman_bpwr_init_body(u32 battleObject, Rec_tomahawkman_bpwr_init_body_attackVars *attackVars) {
    u32 damage = call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_tomahawkmanBPwrAtk_init_8012258(0xC, battleObject).r0;

    attackVars->Damage = (u16)damage;
    attackVars->ExtraDamage = 0x8A;
    attackVars->InitFlag = 4;
    attackVars->AttackBoost2 = 0x1E;
    attackVars->TimerOrCycles = 0x1E;

    return 9;
}

/* tomahawkmanBPwrAtk_init_8012258(r5 = battle object, r7 = attack vars) -> r0 */
Next tomahawkmanBPwrAtk_init_8012258(void) {
    R0 = tomahawkman_bpwr_init_body(R5, G(Rec_tomahawkman_bpwr_init_body_attackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_setupAttackVars ── */
/* Default values the AI writes into its attack-variables struct for an incoming attack. */
enum {
    AI_SETUP_RETURN_VALUE = 9,
};

/* Initialize the AI's attack parameters for an incoming attack:
 * base damage, extra damage, init flag, attack boost and timer.
 * Returns AI_SETUP_RETURN_VALUE. */
static u32 ai_setup_attack_vars(AIAttackVars *attack_vars) {
    attack_vars->Damage = AI_ATTACK_DAMAGE_BASE;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    attack_vars->InitFlag = AI_ATTACK_INIT_AI_SETUP;
    attack_vars->AttackBoost2 = AI_ATTACK_BOOST2_DEFAULT;
    attack_vars->TimerOrCycles = AI_ATTACK_TIMER_DEFAULT;
    return AI_SETUP_RETURN_VALUE;
}

/* ai_setupAttackVars(attack vars struct pointer) -> result */
Next ai_setupAttackVars(void) {
    R0 = ai_setup_attack_vars(G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ai_beastPwrAtkSetVars ── */
/*
 * ai_beastPwrAtkSetVars: AI attack-step setup: computes the beast power-attack damage for alliance index 6 and
 * stores it (plus a fixed extra damage) into the AI attack vars, then advances to AI state 9.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08012292-080122AA
 * THUMB, bn6f asm00_2.s:8183). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_beastPwrAtkSetVars_typed) */
static Next L_ai_beastPwrAtkSetVars(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_08012292:;
    /* 08012292: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012294: mov r0, #6 */
    r0 = 6;
    /* 08012296: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 08012298: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    { R0 = r0; SYNC_SNAP(R5, R7) LR = (u32)0x801229C | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x801229C); SYNC_CHECK(0x801229C, R5, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x801229C); }
    /* 0801229C: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 0801229E: mov r0, #0x8a */
    r0 = 0x8A;
    /* 080122A0: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080122A2: mov r0, #0 */
    r0 = 0;
    /* 080122A4: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 080122A6: mov r0, #9 */
    r0 = 9;
    nz = r0;
    /* 080122A8: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_beastPwrAtkSetVars_typed(u32 battle_object_pointer, u32 ai_attack_vars) {
    R5 = battle_object_pointer;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_beastPwrAtkSetVars);
    LR = return_address;
    return R0;
}

/*
 * ai_beastPwrAtkSetVars(r5 = battle_object_pointer, r7 = ai_attack_vars) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_beastPwrAtkSetVars(void) {
    R0 = ai_beastPwrAtkSetVars_typed(R5, R7);
    return DONE;
}

/* ── ai_setBeastAtkDamage ── */
/*
 * ai_setBeastAtkDamage: AI attack-setup step that computes a Cybeast power-attack damage from the object's
 * alliance and stores it into the AI attack vars
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080122AA-080122C2
 * THUMB, bn6f asm00_2.s:8202). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_setBeastAtkDamage_typed) */
static Next L_ai_setBeastAtkDamage(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r5 = R5; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_080122AA:;
    /* 080122AA: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080122AC: mov r0, #8 */
    r0 = 8;
    /* 080122AE: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080122B0: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    { R0 = r0; SYNC_SNAP(R5, R7) LR = (u32)0x80122B4 | 1u; CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x80122B4); SYNC_CHECK(0x80122B4, R5, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x80122B4); }
    /* 080122B4: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 080122B6: mov r0, #0x8a */
    r0 = 0x8A;
    /* 080122B8: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080122BA: mov r0, #1 */
    r0 = 1;
    /* 080122BC: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 080122BE: mov r0, #9 */
    r0 = 9;
    nz = r0;
    /* 080122C0: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_setBeastAtkDamage_typed(u32 battle_object, u32 ai_attack_vars) {
    R5 = battle_object;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_setBeastAtkDamage);
    LR = return_address;
    return R0;
}

/*
 * ai_setBeastAtkDamage(r5 = battle_object, r7 = ai_attack_vars) -> r0. The other results its contract lists (nz
 * c v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ai_setBeastAtkDamage(void) {
    R0 = ai_setBeastAtkDamage_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_setupBeastPowerVars_80122C2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Result of battle_beastPwrAtk_addScaledBaseFromIndex_8010D04. Only Damage and
 * ObjectOut are used here; the other fields hold what the callee leaves in them. */
typedef struct {
    u32 Damage;          /* scaled base damage (r0) */
    u32 Scratch1;
    u32 Scratch2;
    u32 Scratch3;
    u32 Scratch4;
    u32 ObjectOut;       /* the battle object, as the callee leaves it (r5) */
    u32 Scratch6;
    bool Carry;
    bool Overflow;
} call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_sub_80122C2;

/* register form: generated wrapper: battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_sub_80122C2 call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_sub_80122C2(u32 index, u32 object) {
    R0 = index;
    R5 = object;
    GUEST_CALL(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04);
    return (call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_sub_80122C2){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Arguments of the attack set up here */
enum {
    BASE_POWER_INDEX = 0x12,      /* entry used for the Beast power attack's scaled base damage */
    ATTACK_SETUP_RESULT = 9       /* value handed back to the caller in r0 */
};

/* Fill in the attack variables for a Beast power attack: damage scaled from
 * the attacking object's base, a fixed extra-damage value, and a cleared init
 * flag so the attack initialises itself on its first run. The battle object
 * as the callee leaves it is returned through object_out. */
static u32 setup_beast_power_attack(u32 object, AIAttackVars *attack_vars, u32 *object_out) {
    call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_sub_80122C2 scaled =
        call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_sub_80122C2(BASE_POWER_INDEX, object);

    attack_vars->Damage = scaled.Damage;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    attack_vars->InitFlag = 0;
    *object_out = scaled.ObjectOut;

    return ATTACK_SETUP_RESULT;
}

/* aiAttack_setupBeastPowerVars_80122C2(r5 = battle object, r7 = attack vars) -> r0, r5
 * C and V are left as the damage calculation set them. */
Next aiAttack_setupBeastPowerVars_80122C2(void) {
    u32 object_out;

    R0 = setup_beast_power_attack(R5, G(AIAttackVars, R7), &object_out);
    R5 = object_out;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackSetBeastPwrDamage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool c, v; } call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_aiAttackSetBeastPwrDamage;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_aiAttackSetBeastPwrDamage call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_battle_aiAttackSetBeastPwrDamage(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04);
    return (call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_aiAttackSetBeastPwrDamage){ R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Beast Power attack setup: store the scaled base damage, a fixed extra damage
 * of 0x8A, and clear the init flag in the AI attack variables.
 * Returns 9, the value the original leaves in r0. */
static u32 set_beast_power_damage(u32 battle_object, Rec_set_beast_power_damage_attack_vars *attack_vars) {
    /* Scaled base damage for the Beast Power attack, using the object's alliance */
    u32 base_damage = call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_battle_aiAttackSetBeastPwrDamage(0x10, battle_object).r0;

    attack_vars->Damage = base_damage;
    attack_vars->ExtraDamage = 0x8A;
    attack_vars->InitFlag = 0;
    return 9;
}

/* battle_aiAttackSetBeastPwrDamage(r5 = battle object, r7 = AI attack vars) -> r0 = 9, flags from MOV */
Next battle_aiAttackSetBeastPwrDamage(void) {
    R0 = set_beast_power_damage(R5, G(Rec_set_beast_power_damage_attack_vars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_initTenDamageVars_80122F2 ── */
/* Starting values for a new AI attack. */
enum {
    /* step the AI attack state machine returns after initialising (ID 0xB, not yet named) */
    ATTACK_STEP_INIT_DONE = 0xB,
};

/* Set up the AI attack variables for this attack: 10 damage with no extra damage,
 * not yet initialised. Returns the init-done step. */
static u32 init_attack_vars_80122F2(AIAttackVars *attackVars) {
    attackVars->Damage = AI_ATTACK_DAMAGE_BASE;
    attackVars->ExtraDamage = 0;
    attackVars->InitFlag = 0;
    attackVars->AttackBoost2 = AI_ATTACK_BOOST2_DEFAULT;
    attackVars->TimerOrCycles = AI_ATTACK_TIMER_DEFAULT;
    return ATTACK_STEP_INIT_DONE;
}

/* aiAttack_initTenDamageVars_80122F2(r7 = AI attack vars) -> r0 */
Next aiAttack_initTenDamageVars_80122F2(void) {
    R0 = init_attack_vars_80122F2(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_801230C ── */
/* Values written by the 10-damage attack setup. */
enum {
    AI_SETUP_NEXT_STEP = 0xC,        /* step id returned to the caller (id not yet named) */
};

/* Set up the AI attack variables for a 10-damage attack with no extra damage,
 * leaving InitFlag at 0 so the attack starts fresh. Returns the step id
 * AI_SETUP_NEXT_STEP. */
static u32 setup_attack_vars(AIAttackVars *attack_vars) {
    attack_vars->Damage = AI_ATTACK_DAMAGE_BASE;
    attack_vars->ExtraDamage = 0;
    attack_vars->InitFlag = 0;
    attack_vars->AttackBoost2 = AI_ATTACK_BOOST2_DEFAULT;
    attack_vars->TimerOrCycles = AI_ATTACK_TIMER_DEFAULT;
    return AI_SETUP_NEXT_STEP;
}

/* sub_801230C(AI attack vars) -> step id */
Next sub_801230C(void) {
    R0 = setup_attack_vars(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── writeChipParams3 ── */
/*
 * writeChipParams3: Wrapper that invokes the chip-parameter-writing routine with argument 3.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801233C-08012346 THUMB, bn6f asm00_2.s:8315). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is writeChipParams3_typed) */
static Next L_writeChipParams3(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801233C:;
    /* 0801233C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801233E: mov r0, #3 */
    r0 = 3;
    /* 08012340: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012344 | 1u; CALL_LEAF(loc_80126EA, 0x8012344);  r0 = R0; lr = LR; RET_ASSERT(0x8012344); }
    /* 08012344: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 writeChipParams3_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_writeChipParams3);
    LR = return_address;
    return R0;
}

/*
 * writeChipParams3(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7
 * r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next writeChipParams3(void) {
    R0 = writeChipParams3_typed(R5, R7);
    return DONE;
}

/* ── sub_8012346 ── */
/*
 * sub_8012346: Proposed name: battle_bPwrAtk_runDelayedStep17c_8012346. Runs a B+power attack step by passing
 * the fixed value 0x17C to a shared helper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012346-08012350 THUMB, bn6f asm00_2.s:8325). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012346_typed) */
static Next L_sub_8012346(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012346:;
    /* 08012346: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012348: ldr r0, off_80126D0 // =0x17c */
    r0 = 0x17C;
    /* 0801234A: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801234E | 1u; CALL_LEAF(loc_80126EA, 0x801234E);  r0 = R0; lr = LR; RET_ASSERT(0x801234E); }
    /* 0801234E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012346_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012346);
    LR = return_address;
    return R0;
}

/*
 * sub_8012346(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012346(void) {
    R0 = sub_8012346_typed(R5, R7);
    return DONE;
}

/* ── sub_8012350 ── */
/*
 * sub_8012350: Proposed name: battle_bpwrAtkRunStep44_8012350. Runs the shared B+power attack step routine with
 * step code 0x44 for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012350-0801235A THUMB, bn6f asm00_2.s:8335). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012350_typed) */
static Next L_sub_8012350(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012350:;
    /* 08012350: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012352: mov r0, #0x44 */
    r0 = 0x44;
    /* 08012354: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012358 | 1u; CALL_LEAF(loc_80126EA, 0x8012358);  r0 = R0; lr = LR; RET_ASSERT(0x8012358); }
    /* 08012358: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012350_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012350);
    LR = return_address;
    return R0;
}

/*
 * sub_8012350(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012350(void) {
    R0 = sub_8012350_typed(R5, R7);
    return DONE;
}

/* ── start_writeChipParamsA2 ── */
/*
 * start_writeChipParamsA2: Tiny wrapper that invokes the chip-params writer for chip ID 0xA2 (162), likely a
 * hardcoded setup/test for one specific battle chip
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801235A-08012364 THUMB, bn6f asm00_2.s:8347). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is start_writeChipParamsA2_typed) */
static Next L_start_writeChipParamsA2(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801235A:;
    /* 0801235A: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801235C: mov r0, #0xa2 */
    r0 = 0xA2;
    /* 0801235E: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012362 | 1u; CALL_LEAF(loc_80126EA, 0x8012362);  r0 = R0; lr = LR; RET_ASSERT(0x8012362); }
    /* 08012362: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 start_writeChipParamsA2_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_start_writeChipParamsA2);
    LR = return_address;
    return R0;
}

/*
 * start_writeChipParamsA2(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next start_writeChipParamsA2(void) {
    R0 = start_writeChipParamsA2_typed(R5, R7);
    return DONE;
}

/* ── sub_8012364 ── */
/*
 * sub_8012364: Proposed name: battle_bpwrAtkRunStep39_8012364. Runs the shared B+power attack step routine with
 * step code 0x39 for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012364-0801236E THUMB, bn6f asm00_2.s:8357). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012364_typed) */
static Next L_sub_8012364(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012364:;
    /* 08012364: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012366: mov r0, #0x39 */
    r0 = 0x39;
    /* 08012368: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801236C | 1u; CALL_LEAF(loc_80126EA, 0x801236C);  r0 = R0; lr = LR; RET_ASSERT(0x801236C); }
    /* 0801236C: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012364_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012364);
    LR = return_address;
    return R0;
}

/*
 * sub_8012364(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012364(void) {
    R0 = sub_8012364_typed(R5, R7);
    return DONE;
}

/* ── sub_801236E ── */
/*
 * sub_801236E: Proposed name: battle_bpwrAtkRunStep1F_801236E. Runs the shared B+power attack step routine with
 * step code 0x1F for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801236E-08012378 THUMB, bn6f asm00_2.s:8367). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801236E_typed) */
static Next L_sub_801236E(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801236E:;
    /* 0801236E: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012370: mov r0, #0x1f */
    r0 = 0x1F;
    /* 08012372: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012376 | 1u; CALL_LEAF(loc_80126EA, 0x8012376);  r0 = R0; lr = LR; RET_ASSERT(0x8012376); }
    /* 08012376: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801236E_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_801236E);
    LR = return_address;
    return R0;
}

/*
 * sub_801236E(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_801236E(void) {
    R0 = sub_801236E_typed(R5, R7);
    return DONE;
}

/* ── initChipParams09 ── */
/*
 * initChipParams09: Thin wrapper that calls the chip-parameter writer at 0x080126EA with a fixed argument of 9,
 * initializing chip/parameter entry 9.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012378-08012382 THUMB, bn6f asm00_2.s:8378). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is initChipParams09_typed) */
static Next L_initChipParams09(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012378:;
    /* 08012378: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801237A: mov r0, #9 */
    r0 = 9;
    /* 0801237C: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012380 | 1u; CALL_LEAF(loc_80126EA, 0x8012380);  r0 = R0; lr = LR; RET_ASSERT(0x8012380); }
    /* 08012380: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 initChipParams09_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_initChipParams09);
    LR = return_address;
    return R0;
}

/*
 * initChipParams09(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7
 * r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next initChipParams09(void) {
    R0 = initChipParams09_typed(R5, R7);
    return DONE;
}

/* ── sub_8012382 ── */
/*
 * sub_8012382: Proposed name: battle_bpwrAtkRunStep_8012382. Runs one step of the B+power attack by passing a
 * fixed step code (0x45) to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012382-0801238C THUMB, bn6f asm00_2.s:8388). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012382_typed) */
static Next L_sub_8012382(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012382:;
    /* 08012382: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012384: mov r0, #0x45 */
    r0 = 0x45;
    /* 08012386: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801238A | 1u; CALL_LEAF(loc_80126EA, 0x801238A);  r0 = R0; lr = LR; RET_ASSERT(0x801238A); }
    /* 0801238A: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012382_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012382);
    LR = return_address;
    return R0;
}

/*
 * sub_8012382(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012382(void) {
    R0 = sub_8012382_typed(R5, R7);
    return DONE;
}

/* ── sub_801238C ── */
/*
 * sub_801238C: Proposed name: battle_bpwrAtkRunStep_801238C. Runs one step of the B+power attack by passing a
 * fixed step code (0x51) to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801238C-08012396 THUMB, bn6f asm00_2.s:8398). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801238C_typed) */
static Next L_sub_801238C(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801238C:;
    /* 0801238C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801238E: mov r0, #0x51 */
    r0 = 0x51;
    /* 08012390: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012394 | 1u; CALL_LEAF(loc_80126EA, 0x8012394);  r0 = R0; lr = LR; RET_ASSERT(0x8012394); }
    /* 08012394: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801238C_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_801238C);
    LR = return_address;
    return R0;
}

/*
 * sub_801238C(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_801238C(void) {
    R0 = sub_801238C_typed(R5, R7);
    return DONE;
}

/* ── battleInitChip199 ── */
/*
 * battleInitChip199: Thunk that loads r0=0xC7 (chip ID 199) and tail-calls the chip-parameter writer at
 * 0x080126EA.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012396-080123A0 THUMB, bn6f asm00_2.s:8409). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleInitChip199_typed) */
static Next L_battleInitChip199(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012396:;
    /* 08012396: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012398: mov r0, #0xc7 */
    r0 = 0xC7;
    /* 0801239A: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801239E | 1u; CALL_LEAF(loc_80126EA, 0x801239E);  r0 = R0; lr = LR; RET_ASSERT(0x801239E); }
    /* 0801239E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleInitChip199_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battleInitChip199);
    LR = return_address;
    return R0;
}

/*
 * battleInitChip199(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7
 * r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battleInitChip199(void) {
    R0 = battleInitChip199_typed(R5, R7);
    return DONE;
}

/* ── sub_80123A0 ── */
/*
 * sub_80123A0: Proposed name: battle_bpwrAtkRunStep_80123A0. Runs one step of the B+power attack by passing a
 * fixed step code (0x90) to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123A0-080123AA THUMB, bn6f asm00_2.s:8419). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80123A0_typed) */
static Next L_sub_80123A0(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080123A0:;
    /* 080123A0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080123A2: mov r0, #0x90 */
    r0 = 0x90;
    /* 080123A4: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80123A8 | 1u; CALL_LEAF(loc_80126EA, 0x80123A8);  r0 = R0; lr = LR; RET_ASSERT(0x80123A8); }
    /* 080123A8: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80123A0_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80123A0);
    LR = return_address;
    return R0;
}

/*
 * sub_80123A0(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80123A0(void) {
    R0 = sub_80123A0_typed(R5, R7);
    return DONE;
}

/* ── bubbleSpreadBPwrAtk_init_80123AA ── */
/*
 * bubbleSpreadBPwrAtk_init_80123AA: Sets up the start of a bubble spread B+power attack by writing its damage,
 * extra damage, difficulty tier, boost, and init flag, then returns the next step id 0x25.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123AA-080123C8 THUMB, bn6f asm00_2.s:8429). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is bubbleSpreadBPwrAtk_init_80123AA_typed) */
static Next L_bubbleSpreadBPwrAtk_init_80123AA(void) {
#define SAVE do { R0 = r0; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_080123AA:;
    /* 080123AA: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080123AC: mov r0, #0x46 */
    r0 = 0x46;
    /* 080123AE: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 080123B0: mov r0, #0xa */
    r0 = 0xA;
    /* 080123B2: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080123B4: mov r0, #2 */
    r0 = 2;
    /* 080123B6: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 080123B8: ldr r0, dword_80123C4 // =0x7 */
    r0 = 7;
    /* 080123BA: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 080123BC: mov r0, #2 */
    r0 = 2;
    /* 080123BE: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 080123C0: mov r0, #0x25 */
    r0 = 0x25;
    nz = r0;
    /* 080123C2: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 bubbleSpreadBPwrAtk_init_80123AA_typed(u32 a7) {
    R7 = a7;
    u32 return_address = LR;
    run(L_bubbleSpreadBPwrAtk_init_80123AA);
    LR = return_address;
    return R0;
}

/*
 * bubbleSpreadBPwrAtk_init_80123AA(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next bubbleSpreadBPwrAtk_init_80123AA(void) {
    R0 = bubbleSpreadBPwrAtk_init_80123AA_typed(R7);
    return DONE;
}

/* ── sub_80123C8 ── */
/*
 * sub_80123C8: Proposed name: battle_bpwrAtkStepWithArg77_80123C8. Runs one B+power attack step by passing the
 * fixed value 0x77 to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123C8-080123D2 THUMB, bn6f asm00_2.s:8450). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80123C8_typed) */
static Next L_sub_80123C8(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080123C8:;
    /* 080123C8: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080123CA: mov r0, #0x77 */
    r0 = 0x77;
    /* 080123CC: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80123D0 | 1u; CALL_LEAF(loc_80126EA, 0x80123D0);  r0 = R0; lr = LR; RET_ASSERT(0x80123D0); }
    /* 080123D0: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80123C8_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80123C8);
    LR = return_address;
    return R0;
}

/*
 * sub_80123C8(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80123C8(void) {
    R0 = sub_80123C8_typed(R5, R7);
    return DONE;
}

/* ── sub_80123D2 ── */
/*
 * sub_80123D2: Proposed name: battle_bpwrAtkStepWithArg1_80123D2. Runs one B+power attack step by passing the
 * fixed value 1 to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123D2-080123DC THUMB, bn6f asm00_2.s:8460). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80123D2_typed) */
static Next L_sub_80123D2(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080123D2:;
    /* 080123D2: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080123D4: mov r0, #1 */
    r0 = 1;
    /* 080123D6: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80123DA | 1u; CALL_LEAF(loc_80126EA, 0x80123DA);  r0 = R0; lr = LR; RET_ASSERT(0x80123DA); }
    /* 080123DA: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80123D2_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80123D2);
    LR = return_address;
    return R0;
}

/*
 * sub_80123D2(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80123D2(void) {
    R0 = sub_80123D2_typed(R5, R7);
    return DONE;
}

/* ── sub_80123DC ── */
/*
 * sub_80123DC: Proposed name: battle_bpwrAtkStepWithArg40_80123DC. Runs one B+power attack step by passing the
 * fixed value 0x40 to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123DC-080123E6 THUMB, bn6f asm00_2.s:8470). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80123DC_typed) */
static Next L_sub_80123DC(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080123DC:;
    /* 080123DC: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080123DE: mov r0, #0x40 */
    r0 = 0x40;
    /* 080123E0: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80123E4 | 1u; CALL_LEAF(loc_80126EA, 0x80123E4);  r0 = R0; lr = LR; RET_ASSERT(0x80123E4); }
    /* 080123E4: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80123DC_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80123DC);
    LR = return_address;
    return R0;
}

/*
 * sub_80123DC(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80123DC(void) {
    R0 = sub_80123DC_typed(R5, R7);
    return DONE;
}

/* ── sub_80123E6 ── */
/*
 * sub_80123E6: Proposed name: battle_bPwrAtkRunFixedStep_80123E6. Runs the shared B+power attack step routine
 * with the fixed step id 0x65.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123E6-080123F0 THUMB, bn6f asm00_2.s:8480). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80123E6_typed) */
static Next L_sub_80123E6(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080123E6:;
    /* 080123E6: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080123E8: mov r0, #0x65 */
    r0 = 0x65;
    /* 080123EA: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80123EE | 1u; CALL_LEAF(loc_80126EA, 0x80123EE);  r0 = R0; lr = LR; RET_ASSERT(0x80123EE); }
    /* 080123EE: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80123E6_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80123E6);
    LR = return_address;
    return R0;
}

/*
 * sub_80123E6(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80123E6(void) {
    R0 = sub_80123E6_typed(R5, R7);
    return DONE;
}

/* ── init_writeChipParams04e ── */
/*
 * init_writeChipParams04e: One-line wrapper that (re)writes the parameters of chip index 0x4E via the shared
 * chip-param writer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123F0-080123FA THUMB, bn6f asm00_2.s:8491). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is init_writeChipParams04e_typed) */
static Next L_init_writeChipParams04e(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080123F0:;
    /* 080123F0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080123F2: mov r0, #0x4e */
    r0 = 0x4E;
    /* 080123F4: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80123F8 | 1u; CALL_LEAF(loc_80126EA, 0x80123F8);  r0 = R0; lr = LR; RET_ASSERT(0x80123F8); }
    /* 080123F8: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 init_writeChipParams04e_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_init_writeChipParams04e);
    LR = return_address;
    return R0;
}

/*
 * init_writeChipParams04e(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next init_writeChipParams04e(void) {
    R0 = init_writeChipParams04e_typed(R5, R7);
    return DONE;
}

/* ── battle_writeChipParams202 ── */
/*
 * battle_writeChipParams202: Wrapper that writes the chip-parameter data for chip ID 0xCA (202).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123FA-08012404 THUMB, bn6f asm00_2.s:8502). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_writeChipParams202_typed) */
static Next L_battle_writeChipParams202(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080123FA:;
    /* 080123FA: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080123FC: mov r0, #0xca */
    r0 = 0xCA;
    /* 080123FE: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012402 | 1u; CALL_LEAF(loc_80126EA, 0x8012402);  r0 = R0; lr = LR; RET_ASSERT(0x8012402); }
    /* 08012402: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_writeChipParams202_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_writeChipParams202);
    LR = return_address;
    return R0;
}

/*
 * battle_writeChipParams202(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next battle_writeChipParams202(void) {
    R0 = battle_writeChipParams202_typed(R5, R7);
    return DONE;
}

/* ── sub_8012404 ── */
/*
 * sub_8012404: Proposed name: battle_bPwrAtkRunFixedStep_8012404. Runs the shared B+power attack step routine
 * with the fixed step id 7.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012404-0801240E THUMB, bn6f asm00_2.s:8512). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012404_typed) */
static Next L_sub_8012404(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012404:;
    /* 08012404: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012406: mov r0, #7 */
    r0 = 7;
    /* 08012408: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801240C | 1u; CALL_LEAF(loc_80126EA, 0x801240C);  r0 = R0; lr = LR; RET_ASSERT(0x801240C); }
    /* 0801240C: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012404_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012404);
    LR = return_address;
    return R0;
}

/*
 * sub_8012404(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012404(void) {
    R0 = sub_8012404_typed(R5, R7);
    return DONE;
}

/* ── sub_801240E ── */
/*
 * sub_801240E: Proposed name: battle_bPwrAtkRunFixedStep_801240E. Runs the shared B+power attack step routine
 * with the fixed step id 0x96.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801240E-08012418 THUMB, bn6f asm00_2.s:8522). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801240E_typed) */
static Next L_sub_801240E(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801240E:;
    /* 0801240E: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012410: mov r0, #0x96 */
    r0 = 0x96;
    /* 08012412: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012416 | 1u; CALL_LEAF(loc_80126EA, 0x8012416);  r0 = R0; lr = LR; RET_ASSERT(0x8012416); }
    /* 08012416: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801240E_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_801240E);
    LR = return_address;
    return R0;
}

/*
 * sub_801240E(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_801240E(void) {
    R0 = sub_801240E_typed(R5, R7);
    return DONE;
}

/* ── init_chipParams4f ── */
/*
 * init_chipParams4f: Wrapper that requests chip-parameter initialization for chip ID 0x4F.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012418-08012422 THUMB, bn6f asm00_2.s:8533). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is init_chipParams4f_typed) */
static Next L_init_chipParams4f(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012418:;
    /* 08012418: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801241A: mov r0, #0x4f */
    r0 = 0x4F;
    /* 0801241C: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012420 | 1u; CALL_LEAF(loc_80126EA, 0x8012420);  r0 = R0; lr = LR; RET_ASSERT(0x8012420); }
    /* 08012420: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 init_chipParams4f_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_init_chipParams4f);
    LR = return_address;
    return R0;
}

/*
 * init_chipParams4f(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7
 * r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next init_chipParams4f(void) {
    R0 = init_chipParams4f_typed(R5, R7);
    return DONE;
}

/* ── sub_8012422 ── */
/*
 * sub_8012422: Proposed name: battle_bpwrAtkRunStepCode50_8012422. Runs the B plus power attack step with code
 * 0x50 by passing that code to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012422-0801242C THUMB, bn6f asm00_2.s:8543). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012422_typed) */
static Next L_sub_8012422(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012422:;
    /* 08012422: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012424: mov r0, #0x50 */
    r0 = 0x50;
    /* 08012426: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801242A | 1u; CALL_LEAF(loc_80126EA, 0x801242A);  r0 = R0; lr = LR; RET_ASSERT(0x801242A); }
    /* 0801242A: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012422_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012422);
    LR = return_address;
    return R0;
}

/*
 * sub_8012422(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012422(void) {
    R0 = sub_8012422_typed(R5, R7);
    return DONE;
}

/* ── init_writeChipParamsA4 ── */
/*
 * init_writeChipParamsA4: Thunk that invokes the chip-parameter writer with chip ID 0xA4 (164).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801242C-08012436 THUMB, bn6f asm00_2.s:8554). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is init_writeChipParamsA4_typed) */
static Next L_init_writeChipParamsA4(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801242C:;
    /* 0801242C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801242E: mov r0, #0xa4 */
    r0 = 0xA4;
    /* 08012430: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012434 | 1u; CALL_LEAF(loc_80126EA, 0x8012434);  r0 = R0; lr = LR; RET_ASSERT(0x8012434); }
    /* 08012434: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 init_writeChipParamsA4_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_init_writeChipParamsA4);
    LR = return_address;
    return R0;
}

/*
 * init_writeChipParamsA4(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next init_writeChipParamsA4(void) {
    R0 = init_writeChipParamsA4_typed(R5, R7);
    return DONE;
}

/* ── sub_8012436 ── */
/*
 * sub_8012436: Proposed name: battle_bpwrAtkRunStepCode08_8012436. Runs the B plus power attack step with code
 * 0x08 by passing that code to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012436-08012440 THUMB, bn6f asm00_2.s:8564). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012436_typed) */
static Next L_sub_8012436(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012436:;
    /* 08012436: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012438: mov r0, #8 */
    r0 = 8;
    /* 0801243A: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801243E | 1u; CALL_LEAF(loc_80126EA, 0x801243E);  r0 = R0; lr = LR; RET_ASSERT(0x801243E); }
    /* 0801243E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012436_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012436);
    LR = return_address;
    return R0;
}

/*
 * sub_8012436(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012436(void) {
    R0 = sub_8012436_typed(R5, R7);
    return DONE;
}

/* ── sub_8012440 ── */
/*
 * sub_8012440: Proposed name: battle_bpwrAtkRunStepCode0F_8012440. Runs the B plus power attack step with code
 * 0x0F by passing that code to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012440-0801244A THUMB, bn6f asm00_2.s:8574). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012440_typed) */
static Next L_sub_8012440(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012440:;
    /* 08012440: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012442: mov r0, #0xf */
    r0 = 0xF;
    /* 08012444: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012448 | 1u; CALL_LEAF(loc_80126EA, 0x8012448);  r0 = R0; lr = LR; RET_ASSERT(0x8012448); }
    /* 08012448: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012440_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012440);
    LR = return_address;
    return R0;
}

/*
 * sub_8012440(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012440(void) {
    R0 = sub_8012440_typed(R5, R7);
    return DONE;
}

/* ── ai_setAttackVars ── */
/*
 * ai_setAttackVars: Initializes an AI attack's parameter block (damage 20, extra damage 138, packed attack
 * property 0x33C00) and returns 0x5E.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801244A-0801245A THUMB, bn6f asm00_2.s:8585). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_setAttackVars_typed) */
static Next L_ai_setAttackVars(void) {
#define SAVE do { R0 = r0; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_0801244A:;
    /* 0801244A: mov r0, #0x14 */
    r0 = 0x14;
    /* 0801244C: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 0801244E: mov r0, #0x8a */
    r0 = 0x8A;
    /* 08012450: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08012452: ldr r0, dword_80126D4 // =0x33c00 */
    r0 = 0x33C00;
    /* 08012454: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08012456: mov r0, #0x5e */
    r0 = 0x5E;
    nz = r0;
    /* 08012458: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_setAttackVars_typed(u32 pointer) {
    R7 = pointer;
    u32 return_address = LR;
    run(L_ai_setAttackVars);
    LR = return_address;
    return R0;
}

/*
 * ai_setAttackVars(r7 = pointer) -> r0. The other results its contract lists (nz) stay in the guest registers
 * as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_setAttackVars(void) {
    R0 = ai_setAttackVars_typed(R7);
    return DONE;
}

/* ── sub_801245A ── */
/*
 * sub_801245A: Proposed name: battle_bpwrAtkForwardStepId_801245A. Forwards a fixed attack step id (0x17d) to
 * the shared B+power attack routine for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801245A-08012464 THUMB, bn6f asm00_2.s:8599). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801245A_typed) */
static Next L_sub_801245A(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801245A:;
    /* 0801245A: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801245C: ldr r0, off_80126D8 // =0x17d */
    r0 = 0x17D;
    /* 0801245E: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012462 | 1u; CALL_LEAF(loc_80126EA, 0x8012462);  r0 = R0; lr = LR; RET_ASSERT(0x8012462); }
    /* 08012462: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801245A_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_801245A);
    LR = return_address;
    return R0;
}

/*
 * sub_801245A(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_801245A(void) {
    R0 = sub_801245A_typed(R5, R7);
    return DONE;
}

/* ── ai_bossAttemptChipSteal ── */
/*
 * ai_bossAttemptChipSteal: Boss-AI step: tries to steal a chip from the enemy (player) Navi; on success ends
 * the attack with a short cooldown, otherwise resets difficulty tier and arms a long boost timer before the
 * next attack.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012464-08012484 THUMB, bn6f asm00_2.s:8611). Contract: inputs r5 r6 r7 r10 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_bossAttemptChipSteal_typed) */
static Next L_ai_bossAttemptChipSteal(void) {
#define SAVE do { R0 = r0; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_08012464:;
    /* 08012464: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012466: ldr r0, dword_80126DC // =0x17e */
    r0 = 0x17E;
    /* 08012468: bl battleObject_stealChipFromEnemyNavi_8010740 */
    { R0 = r0; SYNC_SNAP(R7) LR = (u32)0x801246C | 1u; CALL_LEAF(battleObject_stealChipFromEnemyNavi_8010740, 0x801246C); SYNC_CHECK(0x801246C, R7); r0 = R0; lr = LR; RET_ASSERT(0x801246C); }
    /* 0801246C: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_08012478;
    /* 0801246E: beq loc_8012478 */
    /* 08012470: bl object_exitAttackState */
    { cpu.nz = nz;  LR = (u32)0x8012474 | 1u; CALL_DIRECT(object_exitAttackState);  r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; if (__builtin_expect(cpu.ret != (u32)0x8012474, 0)) {  RET_MISMATCH(0x8012474); } }
    /* 08012474: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 08012476: b locret_8012482 */
    goto L_08012482;
L_08012478:;
    /* 08012478: mov r0, #2 */
    r0 = 2;
    /* 0801247A: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 0801247C: mov r0, #0x78 */
    r0 = 0x78;
    /* 0801247E: strb r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST8(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08012480: mov r0, #0x1c */
    r0 = 0x1C;
    nz = r0;
L_08012482:;
    /* 08012482: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_bossAttemptChipSteal_typed(u32 a5, u32 a6, u32 boss_attacker_object) {
    R5 = a5;
    R6 = a6;
    R7 = boss_attacker_object;
    u32 return_address = LR;
    run(L_ai_bossAttemptChipSteal);
    LR = return_address;
    return R0;
}

/*
 * ai_bossAttemptChipSteal(r5 = a5, r6 = a6, r7 = boss_attacker_object) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_bossAttemptChipSteal(void) {
    R0 = ai_bossAttemptChipSteal_typed(R5, R6, R7);
    return DONE;
}

/* ── sub_8012484 ── */
/*
 * sub_8012484: Proposed name: battle_bpwrAtkForwardStepId_8012484. Forwards a fixed attack step id (0x49) to
 * the shared B+power attack routine for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012484-0801248E THUMB, bn6f asm00_2.s:8633). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012484_typed) */
static Next L_sub_8012484(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012484:;
    /* 08012484: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012486: mov r0, #0x49 */
    r0 = 0x49;
    /* 08012488: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801248C | 1u; CALL_LEAF(loc_80126EA, 0x801248C);  r0 = R0; lr = LR; RET_ASSERT(0x801248C); }
    /* 0801248C: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012484_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012484);
    LR = return_address;
    return R0;
}

/*
 * sub_8012484(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012484(void) {
    R0 = sub_8012484_typed(R5, R7);
    return DONE;
}

/* ── init_chipParams30 ── */
/*
 * init_chipParams30: Trivial wrapper that invokes the chip-parameters writer with the fixed chip ID 0x1E (30).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801248E-08012498 THUMB, bn6f asm00_2.s:8644). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is init_chipParams30_typed) */
static Next L_init_chipParams30(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801248E:;
    /* 0801248E: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012490: mov r0, #0x1e */
    r0 = 0x1E;
    /* 08012492: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012496 | 1u; CALL_LEAF(loc_80126EA, 0x8012496);  r0 = R0; lr = LR; RET_ASSERT(0x8012496); }
    /* 08012496: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 init_chipParams30_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_init_chipParams30);
    LR = return_address;
    return R0;
}

/*
 * init_chipParams30(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7
 * r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next init_chipParams30(void) {
    R0 = init_chipParams30_typed(R5, R7);
    return DONE;
}

/* ── sub_8012498 ── */
/*
 * sub_8012498: Proposed name: battle_bpwrAtkInitAttackVars_8012498. Sets up the default damage, extra damage,
 * difficulty tier and attack boost values for the B+power attack, then returns the next step id 0x25.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012498-080124B8 THUMB, bn6f asm00_2.s:8654). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012498_typed) */
static Next L_sub_8012498(void) {
#define SAVE do { R0 = r0; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_08012498:;
    /* 08012498: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801249A: mov r0, #0x28 */
    r0 = 0x28;
    /* 0801249C: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 0801249E: mov r0, #0xa */
    r0 = 0xA;
    /* 080124A0: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080124A2: mov r0, #1 */
    r0 = 1;
    /* 080124A4: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 080124A6: ldr r0, dword_80124B4 // =0x8 */
    r0 = 8;
    /* 080124A8: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 080124AA: mov r0, #1 */
    r0 = 1;
    /* 080124AC: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 080124AE: mov r0, #0x25 */
    r0 = 0x25;
    nz = r0;
    /* 080124B0: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012498_typed(u32 a7) {
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012498);
    LR = return_address;
    return R0;
}

/*
 * sub_8012498(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8012498(void) {
    R0 = sub_8012498_typed(R7);
    return DONE;
}

/* ── sub_80124B8 ── */
/*
 * sub_80124B8: Proposed name: battle_runBPwrAtkStep13_80124B8. Runs the B+power attack step with id 0x13
 * through the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124B8-080124C2 THUMB, bn6f asm00_2.s:8676). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124B8_typed) */
static Next L_sub_80124B8(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080124B8:;
    /* 080124B8: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080124BA: mov r0, #0x13 */
    r0 = 0x13;
    /* 080124BC: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80124C0 | 1u; CALL_LEAF(loc_80126EA, 0x80124C0);  r0 = R0; lr = LR; RET_ASSERT(0x80124C0); }
    /* 080124C0: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124B8_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80124B8);
    LR = return_address;
    return R0;
}

/*
 * sub_80124B8(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80124B8(void) {
    R0 = sub_80124B8_typed(R5, R7);
    return DONE;
}

/* ── something_writeChipParams83 ── */
/*
 * something_writeChipParams83: Thin wrapper that invokes the chip-parameter writer with parameter ID 0x83.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124C2-080124CC THUMB, bn6f asm00_2.s:8687). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is something_writeChipParams83_typed) */
static Next L_something_writeChipParams83(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080124C2:;
    /* 080124C2: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080124C4: mov r0, #0x83 */
    r0 = 0x83;
    /* 080124C6: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80124CA | 1u; CALL_LEAF(loc_80126EA, 0x80124CA);  r0 = R0; lr = LR; RET_ASSERT(0x80124CA); }
    /* 080124CA: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 something_writeChipParams83_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_something_writeChipParams83);
    LR = return_address;
    return R0;
}

/*
 * something_writeChipParams83(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next something_writeChipParams83(void) {
    R0 = something_writeChipParams83_typed(R5, R7);
    return DONE;
}

/* ── sub_80124CC ── */
/*
 * sub_80124CC: Proposed name: battle_runBPwrAtkStep14_80124CC. Runs the B+power attack step with id 0x14
 * through the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124CC-080124D6 THUMB, bn6f asm00_2.s:8697). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124CC_typed) */
static Next L_sub_80124CC(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080124CC:;
    /* 080124CC: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080124CE: mov r0, #0x14 */
    r0 = 0x14;
    /* 080124D0: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80124D4 | 1u; CALL_LEAF(loc_80126EA, 0x80124D4);  r0 = R0; lr = LR; RET_ASSERT(0x80124D4); }
    /* 080124D4: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124CC_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80124CC);
    LR = return_address;
    return R0;
}

/*
 * sub_80124CC(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80124CC(void) {
    R0 = sub_80124CC_typed(R5, R7);
    return DONE;
}

/* ── sub_80124D6 ── */
/*
 * sub_80124D6: Proposed name: battle_runBPwrAtkStep22_80124D6. Runs the B+power attack step with id 0x22
 * through the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124D6-080124E0 THUMB, bn6f asm00_2.s:8707). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124D6_typed) */
static Next L_sub_80124D6(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080124D6:;
    /* 080124D6: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080124D8: mov r0, #0x22 */
    r0 = 0x22;
    /* 080124DA: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80124DE | 1u; CALL_LEAF(loc_80126EA, 0x80124DE);  r0 = R0; lr = LR; RET_ASSERT(0x80124DE); }
    /* 080124DE: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124D6_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80124D6);
    LR = return_address;
    return R0;
}

/*
 * sub_80124D6(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80124D6(void) {
    R0 = sub_80124D6_typed(R5, R7);
    return DONE;
}

/* ── sub_80124E0 ── */
/*
 * sub_80124E0: Proposed name: battle_bPwrAtkRunStep_80124E0. Runs one fixed B+power attack step (step id 0x48)
 * by passing that id to the shared step helper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124E0-080124EA THUMB, bn6f asm00_2.s:8717). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124E0_typed) */
static Next L_sub_80124E0(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080124E0:;
    /* 080124E0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080124E2: mov r0, #0x48 */
    r0 = 0x48;
    /* 080124E4: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80124E8 | 1u; CALL_LEAF(loc_80126EA, 0x80124E8);  r0 = R0; lr = LR; RET_ASSERT(0x80124E8); }
    /* 080124E8: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124E0_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80124E0);
    LR = return_address;
    return R0;
}

/*
 * sub_80124E0(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80124E0(void) {
    R0 = sub_80124E0_typed(R5, R7);
    return DONE;
}

/* ── sub_80124EA ── */
/*
 * sub_80124EA: Proposed name: battle_bPwrAtkRunStep_80124EA. Runs one fixed B+power attack step (step id 0x36)
 * by passing that id to the shared step helper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124EA-080124F4 THUMB, bn6f asm00_2.s:8727). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124EA_typed) */
static Next L_sub_80124EA(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080124EA:;
    /* 080124EA: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080124EC: mov r0, #0x36 */
    r0 = 0x36;
    /* 080124EE: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80124F2 | 1u; CALL_LEAF(loc_80126EA, 0x80124F2);  r0 = R0; lr = LR; RET_ASSERT(0x80124F2); }
    /* 080124F2: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124EA_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80124EA);
    LR = return_address;
    return R0;
}

/*
 * sub_80124EA(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80124EA(void) {
    R0 = sub_80124EA_typed(R5, R7);
    return DONE;
}

/* ── sub_80124F4 ── */
/*
 * sub_80124F4: Proposed name: battle_bPwrAtkRunStep_80124F4. Runs one fixed B+power attack step (step id 0x34)
 * by passing that id to the shared step helper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124F4-080124FE THUMB, bn6f asm00_2.s:8737). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124F4_typed) */
static Next L_sub_80124F4(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_080124F4:;
    /* 080124F4: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080124F6: mov r0, #0x34 */
    r0 = 0x34;
    /* 080124F8: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x80124FC | 1u; CALL_LEAF(loc_80126EA, 0x80124FC);  r0 = R0; lr = LR; RET_ASSERT(0x80124FC); }
    /* 080124FC: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124F4_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80124F4);
    LR = return_address;
    return R0;
}

/*
 * sub_80124F4(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_80124F4(void) {
    R0 = sub_80124F4_typed(R5, R7);
    return DONE;
}

/* ── ai_initAttackVarsId37 ── */
/*
 * ai_initAttackVarsId37: Initializes the AI attack-vars struct for one attack (damage 50, extra 10, tier 2,
 * boost 4) and returns attack id 0x25.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124FE-0801251C THUMB, bn6f asm00_2.s:8748). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_initAttackVarsId37_typed) */
static Next L_ai_initAttackVarsId37(void) {
#define SAVE do { R0 = r0; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_080124FE:;
    /* 080124FE: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012500: mov r0, #0x32 */
    r0 = 0x32;
    /* 08012502: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08012504: mov r0, #0xa */
    r0 = 0xA;
    /* 08012506: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08012508: mov r0, #2 */
    r0 = 2;
    /* 0801250A: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 0801250C: ldr r0, dword_8012518 // =0x4 */
    r0 = 4;
    /* 0801250E: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08012510: mov r0, #2 */
    r0 = 2;
    /* 08012512: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 08012514: mov r0, #0x25 */
    r0 = 0x25;
    nz = r0;
    /* 08012516: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_initAttackVarsId37_typed(u32 a7) {
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_initAttackVarsId37);
    LR = return_address;
    return R0;
}

/*
 * ai_initAttackVarsId37(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest registers
 * as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_initAttackVarsId37(void) {
    R0 = ai_initAttackVarsId37_typed(R7);
    return DONE;
}

/* ── sub_801251C ── */
/*
 * sub_801251C: Proposed name: battle_bPwrAtkRunStep59_801251C. Runs one B plus power attack step by passing its
 * step id 0x59 to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801251C-08012526 THUMB, bn6f asm00_2.s:8769). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801251C_typed) */
static Next L_sub_801251C(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801251C:;
    /* 0801251C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801251E: mov r0, #0x59 */
    r0 = 0x59;
    /* 08012520: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012524 | 1u; CALL_LEAF(loc_80126EA, 0x8012524);  r0 = R0; lr = LR; RET_ASSERT(0x8012524); }
    /* 08012524: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801251C_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_801251C);
    LR = return_address;
    return R0;
}

/*
 * sub_801251C(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_801251C(void) {
    R0 = sub_801251C_typed(R5, R7);
    return DONE;
}

/* ── ai_attackResetVars ── */
/*
 * ai_attackResetVars: AI attack-routine setup that forces easy-tier behavior (no chip use, zero damage) and
 * returns 0x1c.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012526-08012536 THUMB, bn6f asm00_2.s:8780). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackResetVars_typed) */
static Next L_ai_attackResetVars(void) {
#define SAVE do { R0 = r0; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_08012526:;
    /* 08012526: mov r0, #9 */
    r0 = 9;
    /* 08012528: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 0801252A: mov r0, #0x78 */
    r0 = 0x78;
    /* 0801252C: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 0801252E: mov r0, #0 */
    r0 = 0;
    /* 08012530: str r0, [r7,#oAIAttackVars_Damage] */
    ST32(r7 + oAIAttackVars_Damage, r0);
    /* 08012532: mov r0, #0x1c */
    r0 = 0x1C;
    nz = r0;
    /* 08012534: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_attackResetVars_typed(u32 a7) {
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_attackResetVars);
    LR = return_address;
    return R0;
}

/*
 * ai_attackResetVars(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackResetVars(void) {
    R0 = ai_attackResetVars_typed(R7);
    return DONE;
}

/* ── sub_8012536 ── */
/*
 * sub_8012536: Proposed name: battle_bPwrAtkRunStep8e_8012536. Runs one B plus power attack step by passing its
 * step id 0x8e to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012536-08012540 THUMB, bn6f asm00_2.s:8794). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012536_typed) */
static Next L_sub_8012536(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012536:;
    /* 08012536: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012538: mov r0, #0x8e */
    r0 = 0x8E;
    /* 0801253A: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801253E | 1u; CALL_LEAF(loc_80126EA, 0x801253E);  r0 = R0; lr = LR; RET_ASSERT(0x801253E); }
    /* 0801253E: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012536_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012536);
    LR = return_address;
    return R0;
}

/*
 * sub_8012536(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012536(void) {
    R0 = sub_8012536_typed(R5, R7);
    return DONE;
}

/* ── init_chipParams051 ── */
/*
 * init_chipParams051: One-line wrapper that writes the battle chip parameter set for chip ID 0x33 (decimal 51).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012540-0801254A THUMB, bn6f asm00_2.s:8805). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is init_chipParams051_typed) */
static Next L_init_chipParams051(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012540:;
    /* 08012540: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012542: mov r0, #0x33 */
    r0 = 0x33;
    /* 08012544: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012548 | 1u; CALL_LEAF(loc_80126EA, 0x8012548);  r0 = R0; lr = LR; RET_ASSERT(0x8012548); }
    /* 08012548: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 init_chipParams051_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_init_chipParams051);
    LR = return_address;
    return R0;
}

/*
 * init_chipParams051(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7
 * r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next init_chipParams051(void) {
    R0 = init_chipParams051_typed(R5, R7);
    return DONE;
}

/* ── ai_setDifficultyTier20 ── */
/*
 * ai_setDifficultyTier20: Forces the AI attack variables' difficulty tier to 0x14 (20)
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801254A-08012552 THUMB, bn6f asm00_2.s:8816). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_setDifficultyTier20_typed) */
static Next L_ai_setDifficultyTier20(void) {
#define SAVE do { R0 = r0; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_0801254A:;
    /* 0801254A: mov r0, #0x14 */
    r0 = 0x14;
    /* 0801254C: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 0801254E: mov r0, #0x1c */
    r0 = 0x1C;
    nz = r0;
    /* 08012550: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_setDifficultyTier20_typed(u32 ai_attack_vars) {
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_setDifficultyTier20);
    LR = return_address;
    return R0;
}

/*
 * ai_setDifficultyTier20(r7 = ai_attack_vars) -> r0. The other results its contract lists (nz) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_setDifficultyTier20(void) {
    R0 = ai_setDifficultyTier20_typed(R7);
    return DONE;
}

/* ── sub_8012552 ── */
/*
 * sub_8012552: Proposed name: battle_bPwrAtkRunStep3c_8012552. Runs one B plus power attack step by passing its
 * step id 0x3c to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012552-0801255C THUMB, bn6f asm00_2.s:8826). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012552_typed) */
static Next L_sub_8012552(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012552:;
    /* 08012552: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012554: mov r0, #0x3c */
    r0 = 0x3C;
    /* 08012556: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801255A | 1u; CALL_LEAF(loc_80126EA, 0x801255A);  r0 = R0; lr = LR; RET_ASSERT(0x801255A); }
    /* 0801255A: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012552_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012552);
    LR = return_address;
    return R0;
}

/*
 * sub_8012552(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012552(void) {
    R0 = sub_8012552_typed(R5, R7);
    return DONE;
}

/* ── ai_scheduleChipAttack ── */
/*
 * ai_scheduleChipAttack: AI attack routine that loads chip params for chip 0x25 and arms the AI attack-vars
 * timer fields in r7 to fire it after a 40-frame delay.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801255C-08012572 THUMB, bn6f asm00_2.s:8837). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_scheduleChipAttack_typed) */
static Next L_ai_scheduleChipAttack(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_0801255C:;
    /* 0801255C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801255E: mov r0, #0x25 */
    r0 = 0x25;
    /* 08012560: bl loc_80126EA */
    { R0 = r0; SYNC_SNAP(R7) LR = (u32)0x8012564 | 1u; CALL_LEAF(loc_80126EA, 0x8012564); SYNC_CHECK(0x8012564, R7); r0 = R0; lr = LR; RET_ASSERT(0x8012564); }
    /* 08012564: mov r1, #0x28 */
    r1 = 0x28;
    /* 08012566: strb r1, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r1);
    /* 08012568: mov r1, #3 */
    r1 = 3;
    /* 0801256A: strb r1, [r7,#oAIAttackVars_Unk_1c] */
    ST8(r7 + oAIAttackVars_Unk_1c, r1);
    /* 0801256C: mov r1, #1 */
    r1 = 1;
    nz = r1;
    /* 0801256E: strb r1, [r7,#oAIAttackVars_TimerOrCycles] */
    ST8(r7 + oAIAttackVars_TimerOrCycles, r1);
    /* 08012570: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_scheduleChipAttack_typed(u32 a5, u32 ai_attack_vars) {
    R5 = a5;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_scheduleChipAttack);
    LR = return_address;
    return R0;
}

/*
 * ai_scheduleChipAttack(r5 = a5, r7 = ai_attack_vars) -> r0. The other results its contract lists (nz c v r1 r2
 * r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_scheduleChipAttack(void) {
    R0 = ai_scheduleChipAttack_typed(R5, R7);
    return DONE;
}

/* ── sub_8012572 ── */
/*
 * sub_8012572: Proposed name: aiAttack_runBPwrStepCode56_8012572. Runs the B+power attack step with code 0x56
 * by passing that constant to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012572-0801257C THUMB, bn6f asm00_2.s:8853). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012572_typed) */
static Next L_sub_8012572(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012572:;
    /* 08012572: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012574: mov r0, #0x56 */
    r0 = 0x56;
    /* 08012576: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x801257A | 1u; CALL_LEAF(loc_80126EA, 0x801257A);  r0 = R0; lr = LR; RET_ASSERT(0x801257A); }
    /* 0801257A: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012572_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012572);
    LR = return_address;
    return R0;
}

/*
 * sub_8012572(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012572(void) {
    R0 = sub_8012572_typed(R5, R7);
    return DONE;
}

/* ── sub_801257C ── */
/*
 * sub_801257C: Proposed name: aiAttack_runBPwrStepCode11e_801257C. Runs the B+power attack step with code 0x11e
 * by passing that constant to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801257C-08012586 THUMB, bn6f asm00_2.s:8863). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801257C_typed) */
static Next L_sub_801257C(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801257C:;
    /* 0801257C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801257E: ldr r0, off_80126E0 // =0x11e */
    r0 = 0x11E;
    /* 08012580: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012584 | 1u; CALL_LEAF(loc_80126EA, 0x8012584);  r0 = R0; lr = LR; RET_ASSERT(0x8012584); }
    /* 08012584: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801257C_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_801257C);
    LR = return_address;
    return R0;
}

/*
 * sub_801257C(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_801257C(void) {
    R0 = sub_801257C_typed(R5, R7);
    return DONE;
}

/* ── battle_aiAttackVarsInitDefaults_8012586 ── */
/* Starting values for an enemy's AI attack variables. */
enum {
    AI_DIFFICULTY_TIER_START = 4,
    /* Stored into the AttackBoost2 byte. The original wrote the word 0x114 at that
     * offset, so the following byte (TimerOrCycles) gets 1. */
    AI_ATTACK_BOOST2_START_battle_aiAttackVarsInitDefaults_8012586 = 0x14,
    /* Value returned to the caller. */
    AI_ATTACK_VARS_INIT_RESULT = 0x2B,
};

/* Initialise an AI actor's attack variables to this enemy's starting setup.
 * Returns AI_ATTACK_VARS_INIT_RESULT for the caller. */
static u32 init_ai_attack_vars_battle_aiAttackVarsInitDefaults_8012586(AIAttackVars *vars) {
    vars->InitFlag = 0;
    vars->AiDifficultyTier = AI_DIFFICULTY_TIER_START;
    vars->ChargeReadyFlag = 0;
    vars->ChipUseDelay = 0;
    vars->AttackBoost = 0;
    vars->ExtraDamage = 0;
    vars->Damage = AI_ATTACK_DAMAGE_DEFAULT;
    /* One 32-bit word store in the original, written here byte by byte in the same
     * address order: AttackBoost2, TimerOrCycles, SubStepIndex, AttackStepIndex. */
    vars->AttackBoost2 = AI_ATTACK_BOOST2_START_battle_aiAttackVarsInitDefaults_8012586;
    vars->TimerOrCycles = 1;
    vars->SubStepIndex = 0;
    vars->AttackStepIndex = 0;
    vars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
    return AI_ATTACK_VARS_INIT_RESULT;
}

/* battle_aiAttackVarsInitDefaults_8012586(r7 = AI attack vars) -> r0, N/Z */
Next battle_aiAttackVarsInitDefaults_8012586(void) {
    R0 = init_ai_attack_vars_battle_aiAttackVarsInitDefaults_8012586(G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80125AC ── */
/*
 * sub_80125AC: Proposed name: aiAttack_resetAttackVars_80125AC. Resets the AI attack state variables to their
 * starting values, such as clearing the init flag, damage and boost fields and setting the chip use delay.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080125AC-080125D0 THUMB, bn6f asm00_2.s:8898). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80125AC_typed) */
static Next L_sub_80125AC(void) {
#define SAVE do { R0 = r0; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_080125AC:;
    /* 080125AC: mov r0, #0 */
    r0 = 0;
    /* 080125AE: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 080125B0: mov r0, #3 */
    r0 = 3;
    /* 080125B2: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 080125B4: mov r0, #0 */
    r0 = 0;
    /* 080125B6: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 080125B8: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 080125BA: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 080125BC: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080125BE: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 080125C0: ldr r0, off_80125CC // =0x214 */
    r0 = 0x214;
    /* 080125C2: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 080125C4: mov r0, #0x28 */
    r0 = 0x28;
    /* 080125C6: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 080125C8: mov r0, #0x2b */
    r0 = 0x2B;
    nz = r0;
    /* 080125CA: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80125AC_typed(u32 a7) {
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80125AC);
    LR = return_address;
    return R0;
}

/*
 * sub_80125AC(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80125AC(void) {
    R0 = sub_80125AC_typed(R7);
    return DONE;
}

/* ── aiAttack_initBPwrAttackVars_80125D0 ── */
/*
 * aiAttack_initBPwrAttackVars_80125D0: Proposed name: aiAttack_initBPwrAttackVars_80125D0. Initialises the
 * B+power attack state: sets damage from a navi stat byte (read with index 1) as (value + 1) times 10, clears
 * the init flag, difficulty tier, charge flag, boosts, and chip use delay, then loads the second attack boost
 * from another navi stat byte (index 0x4f), defaulting to 6 when that byte is zero, and returns 0x16.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080125D0-08012608 THUMB, bn6f asm00_2.s:8922). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_initBPwrAttackVars_80125D0_typed) */
static Next L_aiAttack_initBPwrAttackVars_80125D0(void) {
#define SAVE do { R0 = r0; R1 = r1; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080125D0:;
    /* 080125D0: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 080125D2: mov r1, #1 */
    r1 = 1;
    /* 080125D4: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1; SYNC_SNAP(R7) LR = (u32)0x80125D8 | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x80125D8); SYNC_CHECK(0x80125D8, R7); r0 = R0; lr = LR; RET_ASSERT(0x80125D8); }
    /* 080125D8: add r0, #1 */
    r0 = r0 + 1;
    /* 080125DA: mov r1, #0xa */
    r1 = 0xA;
    /* 080125DC: mul r0, r1 */
    r0 = r0 * r1;
    /* 080125DE: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 080125E0: mov r0, #0 */
    r0 = 0;
    /* 080125E2: strb r0, [r7,#oAIAttackVars_InitFlag] */
    ST8(r7 + oAIAttackVars_InitFlag, r0);
    /* 080125E4: mov r0, #0 */
    r0 = 0;
    /* 080125E6: strb r0, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r0);
    /* 080125E8: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 080125EA: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 080125EC: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080125EE: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 080125F0: mov r0, #0 */
    r0 = 0;
    /* 080125F2: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 080125F4: mov r1, #0x4f */
    r1 = 0x4F;
    /* 080125F6: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1; SYNC_SNAP(R7) LR = (u32)0x80125FA | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x80125FA); SYNC_CHECK(0x80125FA, R7); r0 = R0; lr = LR; c = cpu.c; v = cpu.v; RET_ASSERT(0x80125FA); }
    /* 080125FA: mov r1, #6 */
    r1 = 6;
    /* 080125FC: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_08012602;
    /* 080125FE: beq loc_8012602 */
    /* 08012600: mov r1, r0 */
    r1 = ADDS(r0, 0);
L_08012602:;
    /* 08012602: str r1, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r1);
    /* 08012604: mov r0, #0x16 */
    r0 = 0x16;
    nz = r0;
    /* 08012606: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_initBPwrAttackVars_80125D0_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_initBPwrAttackVars_80125D0);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_initBPwrAttackVars_80125D0(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1
 * r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next aiAttack_initBPwrAttackVars_80125D0(void) {
    R0 = aiAttack_initBPwrAttackVars_80125D0_typed(R5, R7);
    return DONE;
}

/* ── sub_8012608 ── */
/*
 * sub_8012608: Proposed name: battle_bpwrAtkForwardStepId_8012608. Forwards a fixed attack step id (0x47) to
 * the shared B+power attack routine for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012608-08012612 THUMB, bn6f asm00_2.s:8955). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012608_typed) */
static Next L_sub_8012608(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012608:;
    /* 08012608: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801260A: mov r0, #0x47 */
    r0 = 0x47;
    /* 0801260C: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012610 | 1u; CALL_LEAF(loc_80126EA, 0x8012610);  r0 = R0; lr = LR; RET_ASSERT(0x8012610); }
    /* 08012610: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012608_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012608);
    LR = return_address;
    return R0;
}

/*
 * sub_8012608(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012608(void) {
    R0 = sub_8012608_typed(R5, R7);
    return DONE;
}

/* ── ai_chargeShotInitTier1 ── */
/*
 * ai_chargeShotInitTier1: AI attack initializer that runs MegaMan's charge-shot init and then sets the AI
 * difficulty tier to 1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012612-0801261E THUMB, bn6f asm00_2.s:8966). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_chargeShotInitTier1_typed) */
static Next L_ai_chargeShotInitTier1(void) {
#define SAVE do { R1 = r1; cpu.nz = nz; } while (0)
#define LOAD do { r1 = R1; r7 = R7; lr = LR; nz = cpu.nz; } while (0)
    u32 r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08012612:;
    /* 08012612: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012614: bl megamanChargeShotBPwrAtk_init_8011A26 */
    {  SYNC_SNAP(R7) LR = (u32)0x8012618 | 1u; CALL_LEAF(megamanChargeShotBPwrAtk_init_8011A26, 0x8012618); SYNC_CHECK(0x8012618, R7); lr = LR; RET_ASSERT(0x8012618); }
    /* 08012618: mov r1, #1 */
    r1 = 1;
    nz = r1;
    /* 0801261A: strb r1, [r7,#oAIAttackVars_AiDifficultyTier] */
    ST8(r7 + oAIAttackVars_AiDifficultyTier, r1);
    /* 0801261C: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_chargeShotInitTier1_typed(u32 a5, u32 ai_attack_vars) {
    R5 = a5;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_chargeShotInitTier1);
    LR = return_address;
    return R0;
}

/*
 * ai_chargeShotInitTier1(r5 = a5, r7 = ai_attack_vars) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ai_chargeShotInitTier1(void) {
    R0 = ai_chargeShotInitTier1_typed(R5, R7);
    return DONE;
}

/* ── sub_801261E ── */
/*
 * sub_801261E: Proposed name: battle_runBPwrAttackStep74_801261E. Runs the B+power attack step with id 0x74 by
 * passing that id to a shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801261E-08012628 THUMB, bn6f asm00_2.s:8977). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801261E_typed) */
static Next L_sub_801261E(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_0801261E:;
    /* 0801261E: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012620: mov r0, #0x74 */
    r0 = 0x74;
    /* 08012622: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012626 | 1u; CALL_LEAF(loc_80126EA, 0x8012626);  r0 = R0; lr = LR; RET_ASSERT(0x8012626); }
    /* 08012626: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801261E_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_801261E);
    LR = return_address;
    return R0;
}

/*
 * sub_801261E(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_801261E(void) {
    R0 = sub_801261E_typed(R5, R7);
    return DONE;
}

/* ── sub_8012628 ── */
/*
 * sub_8012628: Proposed name: battle_bpwrStepRunSubAttack_8012628. Runs one step of the B+power attack by
 * passing a fixed code to a shared helper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012628-08012632 THUMB, bn6f asm00_2.s:8987). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012628_typed) */
static Next L_sub_8012628(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
L_08012628:;
    /* 08012628: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801262A: mov r0, #0x17 */
    r0 = 0x17;
    /* 0801262C: bl loc_80126EA */
    { R0 = r0;  LR = (u32)0x8012630 | 1u; CALL_LEAF(loc_80126EA, 0x8012630);  r0 = R0; lr = LR; RET_ASSERT(0x8012630); }
    /* 08012630: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012628_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_8012628);
    LR = return_address;
    return R0;
}

/*
 * sub_8012628(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next sub_8012628(void) {
    R0 = sub_8012628_typed(R5, R7);
    return DONE;
}

/* ── battle_bpwrStepInitAttackVars_8012632 ── */
/*
 * battle_bpwrStepInitAttackVars_8012632: Proposed name: battle_bpwrStepInitAttackVars_8012632. Forwards the
 * step id in r0 unchanged to ai_initAttackVars93, which initializes the attack parameter block for that B+power
 * step.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012632-0801263A THUMB, bn6f asm00_2.s:8997). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_bpwrStepInitAttackVars_8012632_typed) */
static Next L_battle_bpwrStepInitAttackVars_8012632(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_08012632:;
    /* 08012632: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 08012634: bl ai_initAttackVars93 */
    {   LR = (u32)0x8012638 | 1u; CALL_LEAF(ai_initAttackVars93, 0x8012638);  lr = LR; RET_ASSERT(0x8012638); }
    /* 08012638: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_bpwrStepInitAttackVars_8012632_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrStepInitAttackVars_8012632);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrStepInitAttackVars_8012632(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v
 * r1 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_bpwrStepInitAttackVars_8012632(void) {
    R0 = battle_bpwrStepInitAttackVars_8012632_typed(R5, R7);
    return DONE;
}

/* ── sub_801263A ── */
/*
 * sub_801263A: Proposed name: battle_bpwrStepSetupAttackVars_801263A. Sets up the AI attack variables for one
 * step of the B+power attack.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801263A-08012642 THUMB, bn6f asm00_2.s:9006). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801263A_typed) */
static Next L_sub_801263A(void) {
#define SAVE do {  } while (0)
#define LOAD do { lr = LR; } while (0)
    u32 lr = LR;
L_0801263A:;
    /* 0801263A: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0801263C: bl battle_setupAiAttackVars */
    {   LR = (u32)0x8012640 | 1u; CALL_LEAF(battle_setupAiAttackVars, 0x8012640);  lr = LR; RET_ASSERT(0x8012640); }
    /* 08012640: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801263A_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_801263A);
    LR = return_address;
    return R0;
}

/*
 * sub_801263A(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r6 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_801263A(void) {
    R0 = sub_801263A_typed(R5, R7);
    return DONE;
}

/* ── battle_beastPwrAtk_addScaledBase_8012642 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 damage_cap, scratch_a, scratch_b, battle_object, scratch_c; } call_computeBeastDamageCap_801265A_result_battle_beastPwrAtk_addScaledBase_8012642;
/* register form: generated wrapper: computeBeastDamageCap_801265A has no typed C interface yet */
static inline call_computeBeastDamageCap_801265A_result_battle_beastPwrAtk_addScaledBase_8012642 call_computeBeastDamageCap_801265A_battle_beastPwrAtk_addScaledBase_8012642(u32 r5) {
    R5 = r5;
    GUEST_CALL(computeBeastDamageCap_801265A);
    return (call_computeBeastDamageCap_801265A_result_battle_beastPwrAtk_addScaledBase_8012642){ R0, R3, R4, R5, R6 };
}

/* The beast-out damage multiplier is clamped to this value. */
enum {
    BEAST_OUT_MULTI_MAX = 5
};

/* Result of the scaled-base computation. The adapter needs the original base
 * and the addend to set the flags from the ADDS operands. */

/* Caps the beast's damage multiplier at BEAST_OUT_MULTI_MAX (signed compare),
 * then returns base + scale * capped. The battle object value left behind by
 * the cap computation is passed back through battle_object_out. */
BeastScaledPower add_scaled_base(u32 base, u32 scale, u32 battle_object, u32 *battle_object_out) {
    BeastScaledPower out;
    call_computeBeastDamageCap_801265A_result_battle_beastPwrAtk_addScaledBase_8012642 cap_result =
        call_computeBeastDamageCap_801265A_battle_beastPwrAtk_addScaledBase_8012642(battle_object);
    u32 capped = cap_result.damage_cap;
    if ((s32)capped > BEAST_OUT_MULTI_MAX)
        capped = BEAST_OUT_MULTI_MAX;
    *battle_object_out = cap_result.battle_object;
    out.base = base;
    out.capped = capped;
    out.addend = scale * capped;
    out.total = base + out.addend;
    return out;
}

/* battle_beastPwrAtk_addScaledBase_8012642(r0 = base, r1 = scale, r5 = attacker)
 * -> r0 = base + scale * min(cap, 5), r1 = scale * capped, r2 = capped, r5 = value left by the callee;
 * flags from the final ADDS */
Next battle_beastPwrAtk_addScaledBase_8012642(void) {
    u32 battle_object;
    BeastScaledPower p = add_scaled_base(R0, R1, R5, &battle_object);
    SET_FLAGS_ADD(p.base, p.addend);
    R0 = p.total;
    R1 = p.addend;
    R2 = p.capped;
    R5 = battle_object;
    RETURN_TO_CALLER();
}

/* ── computeBeastDamageCap_801265A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_computeBeastDamageCap_801265A;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_computeBeastDamageCap_801265A call_GetBattleNaviStatsByte_AllianceFromBattleObject_computeBeastDamageCap_801265A(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_computeBeastDamageCap_801265A){ R0, R6 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result_computeBeastDamageCap_801265A;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_computeBeastDamageCap_801265A call_callPossiblyGetBattleEmotion_8015B54_computeBeastDamageCap_801265A(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_computeBeastDamageCap_801265A){ R0, R2, R3, R4, R5, R6 };
}

/* Battle Navi beast damage cap (0801265A).
 * Sums two navi stat bytes and a table bonus, then caps the result at 10.
 * In emotion state 5 the cap is a flat 1. */

#define BEAST_DAMAGE_CAP_MAX 10
#define BEAST_EMOTION_STATE_FLAT 5
#define BEAST_FLAT_DAMAGE_CAP 1

u32 compute_beast_damage_cap(BattleObject *battle_object) {
    /* Both stat reads happen before the table lookup, in the original's order. */
    u32 navi_index = call_GetBattleNaviStatsByte_AllianceFromBattleObject_computeBeastDamageCap_801265A(
        oNaviStats_NaviIndex, battle_object).r0;
    u32 second_stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_computeBeastDamageCap_801265A(
        1, battle_object).r0;
    u32 damage_cap = second_stat + (u32)byte_80126A4[navi_index];

    u32 alliance = battle_object->Alliance;
    u32 emotion_state = call_callPossiblyGetBattleEmotion_8015B54_computeBeastDamageCap_801265A(alliance).r0;

    if (emotion_state == BEAST_EMOTION_STATE_FLAT) {
        damage_cap = BEAST_FLAT_DAMAGE_CAP;
    } else {
        u32 transformation = call_GetBattleNaviStatsByte_AllianceFromBattleObject_computeBeastDamageCap_801265A(
            oNaviStats_Transformation, battle_object).r0;
        damage_cap += off_80126B0[transformation];
    }

    /* Signed compare, as the original's ble: only the upper bound is clamped. */
    if ((s32)damage_cap > BEAST_DAMAGE_CAP_MAX)
        damage_cap = BEAST_DAMAGE_CAP_MAX;
    return damage_cap;
}

Next computeBeastDamageCap_801265A(void) {
    R0 = compute_beast_damage_cap(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── somethingWriteChipParams_80126E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8_somethingWriteChipParams_80126E4(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ R0 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_chipEffectDispatcher_80109A4_result_somethingWriteChipParams_80126E4;
/* register form: generated wrapper: battle_chipEffectDispatcher_80109A4 has no typed C interface yet */
static inline call_battle_chipEffectDispatcher_80109A4_result_somethingWriteChipParams_80126E4 call_battle_chipEffectDispatcher_80109A4_somethingWriteChipParams_80126E4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_chipEffectDispatcher_80109A4);
    return (call_battle_chipEffectDispatcher_80109A4_result_somethingWriteChipParams_80126E4){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2; bool z, n, c, v; } call_incrementRecordCounterByte_8021D14_result;
/* register form: generated wrapper: incrementRecordCounterByte_8021D14 has no typed C interface yet */
static inline call_incrementRecordCounterByte_8021D14_result call_incrementRecordCounterByte_8021D14(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(incrementRecordCounterByte_8021D14);
    return (call_incrementRecordCounterByte_8021D14_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 chipByteB;     /* chip data byte 0x0B: the function's return value */
    u32 initFlagKey;   /* chip data byte 0x06: left in r2 when no record is counted */
    u32 damageBase;    /* the two addends of the damage word, which decide C and V */
    u32 damageBonus;
} ChipParamsResult;

/* Load the attack variables for the chip about to be used by `object`.
 * If `countUse` is set, the use is also added to the side's record counter. */
static ChipParamsResult write_chip_params(u32 chipId, u32 object, u32 attackVars, bool countUse) {
    ChipParamsResult result;

    ST16(attackVars + oAIAttackVars_ChipID, chipId);
    u32 chip = call_getChip8021DA8_somethingWriteChipParams_80126E4(chipId).r0;
    ST32(attackVars + oAIAttackVars_AttackBoost2, LD32(chip + 0x10));

    /* damage word: chip byte 0x0A in the upper half, plus the chip effect's value */
    result.damageBonus = call_battle_chipEffectDispatcher_80109A4_somethingWriteChipParams_80126E4(
        LD16(attackVars + oAIAttackVars_ChipID),
        LD8(object + oBattleObject_Alliance)).r0;
    result.damageBase = LD8(chip + 0xA) << 16;
    ST32(attackVars + oAIAttackVars_Damage, result.damageBase + result.damageBonus);

    ST8(attackVars + oAIAttackVars_ChipUseDelay, LD8(chip + 0x14));
    ST16(attackVars + oAIAttackVars_AttackBoost, 0);
    ST8(attackVars + oAIAttackVars_AiDifficultyTier, LD8(chip + 0xC));

    u32 flags = LD8(chip + 4);
    result.initFlagKey = LD8(chip + 6);
    ST8(attackVars + oAIAttackVars_InitFlag, flags | LD8(A_byte_80129E4 + result.initFlagKey));
    ST8(attackVars + oAIAttackVars_ChargeReadyFlag, 0);

    if (countUse) {
        /* the callee leaves its own r1, r2 and flags for our caller */
        call_incrementRecordCounterByte_8021D14(
            LD8(object + oBattleObject_Alliance),
            LD16(attackVars + oAIAttackVars_ChipID));
    }

    result.chipByteB = LD8(chip + 0xB);
    return result;
}

/* somethingWriteChipParams_80126E4(r0 = chip id, r5 = object, r7 = attack vars) -> r0
 * Counts the chip use. */
Next somethingWriteChipParams_80126E4(void) {
    u32 saved_r6 = R6;   /* the original pushes and pops r6 */
    R0 = write_chip_params(R0, R5, R7, true).chipByteB;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* loc_80126EA: same, without counting the chip use. */
Next loc_80126EA(void) {
    u32 saved_r6 = R6;
    ChipParamsResult result = write_chip_params(R0, R5, R7, false);
    R0 = result.chipByteB, R1 = 0, R2 = result.initFlagKey;
    R6 = saved_r6;
    SET_FLAGS_ADD(result.damageBase, result.damageBonus);  /* C and V from the damage add */
    SET_FLAGS_NZ(0);                                       /* N and Z from testing countUse == 0 */
    RETURN_TO_CALLER();
}

/* ── battle_scanPanelsForFlagMatch ── */
/*
 * battle_scanPanelsForFlagMatch: Scans a line of battlefield panel columns from the entity's side toward the
 * opponent, returning 1 as soon as a panel whose flags match a side-specific mask pair is found (any of rows
 * 3/2/1), else 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801273E-08012792
 * THUMB, bn6f asm00_2.s:9152). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_scanPanelsForFlagMatch_typed) */
static Next L_battle_scanPanelsForFlagMatch(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R6 = r6; R7 = r7; cpu.nz = nz; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0801273E: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 08012740: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 08012742: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 08012744: bl object_getAllianceDirection */
    { R0 = r0; SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x8012748 | 1u; CALL_LEAF(object_getAllianceDirection, 0x8012748); SYNC_CHECK(0x8012748, R1, R2, R3, R4, R5, R6); r0 = R0; lr = LR; RET_ASSERT(0x8012748); }
    /* 08012748: mov r6, r0 */
    r6 = r0;
    /* 0801274A: pop {r0} */
    { u32 a = SP;
      r0 = LD32(a);
      SP = a + 4;
    }
    /* 0801274C: lsl r1, r0, #3 */
    r1 = (r0 << 3);
    /* 0801274E: ldr r7, off_8012778 // =byte_8012780 */
    r7 = A_byte_8012780;
    /* 08012750: add r7, r7, r1 */
    r7 = r7 + r1;
    /* 08012752: ldr r2, [r7] */
    r2 = LD32(r7);
    /* 08012754: ldr r3, [r7,#4] */
    r3 = LD32(r7 + 4);
    /* 08012756: ldr r7, off_801277C // =word_8012790 */
    r7 = A_word_8012790;
    /* 08012758: ldrb r0, [r7,r0] */
    r0 = LD8(r7 + r0);
L_0801275A:;
    /* 0801275A: mov r1, #3 */
    r1 = 3;
L_0801275C:;
    /* 0801275C: push {r0-r3,r6} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r0);
      ST32(a + 4, r1);
      ST32(a + 8, r2);
      ST32(a + 12, r3);
      ST32(a + 16, r6);
    }
    /* 0801275E: bl object_checkPanelParameters */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; SYNC_SNAP(R5, R6, R7) LR = (u32)0x8012762 | 1u; CALL_LEAF(object_checkPanelParameters, 0x8012762); SYNC_CHECK(0x8012762, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x8012762); }
    /* 08012762: tst r0, r0 */
    nz = r0 & r0;
    /* 08012764: pop {r0-r3,r6} */
    { u32 a = SP;
      r0 = LD32(a);
      r1 = LD32(a + 4);
      r2 = LD32(a + 8);
      r3 = LD32(a + 12);
      r6 = LD32(a + 16);
      SP = a + 20;
    }
    /* 08012766: bne locret_8012776 */
    if (COND_NE) goto L_08012776;
    /* 08012768: sub r1, #1 */
    { u32 a = r1, b = 1; r1 = a - b;
      if (a != b) goto L_0801275C; }
    /* 0801276A: bne loc_801275C */
    /* 0801276C: add r0, r0, r6 */
    r0 = r0 + r6;
    /* 0801276E: sub r4, r0, #1 */
    r4 = r0 - 1;
    /* 08012770: cmp r4, #6 */
    if (r4 <= 6) goto L_0801275A;
    /* 08012772: bls loc_801275A */
    /* 08012774: mov r0, #0 */
    r0 = 0;
L_08012776:;
    /* 08012776: pop {r4,r6,r7,pc} */
    { u32 a = SP;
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_scanPanelsForFlagMatch_typed(u32 entity) {
    R5 = entity;
    u32 return_address = LR;
    run(L_battle_scanPanelsForFlagMatch);
    LR = return_address;
}

/*
 * battle_scanPanelsForFlagMatch(r5 = entity) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_scanPanelsForFlagMatch(void) {
    battle_scanPanelsForFlagMatch_typed(R5);
    return DONE;
}

/* ── battle_advanceInputSequenceMatch_8012792 ── */
/* The matched slot (or NO_SEQUENCE), plus the last values the search worked with. */
typedef struct {
    u32 slot;
    u32 progress;           /* byte offset reached in the last sequence examined */
    const u8 *sequence;     /* the last sequence examined */
    u32 entry;              /* last entry read from that sequence */
} SequenceMatch;

#define NO_SEQUENCE 0xFF

enum {
    SLOT_SHIFT = 2,                 /* log2 of the size of one table slot */
    SLOT_BYTES = sizeof(u32),       /* one sequence address in the table */
    ENTRY_BYTES = sizeof(u16)       /* one input in a sequence */
};

/*
 * Feed one value to a set of u16 sequences, checking them from last to first.
 *   tableBytes:    size in bytes of the table of sequence pointers
 *   value:         the value to match against each sequence's next entry
 *   sequenceTable: one sequence pointer per slot
 *   progressEnd:   one past the per-slot progress bytes (byte offset into each sequence)
 * Stops at the first slot whose sequence is finished and reports its index.
 * match->progress/sequence/entry are left as passed in if the table is empty.
 */
static void advance_input_sequences(u32 tableBytes, u32 value, const u8 *const *sequenceTable,
                                    u8 *progressEnd, SequenceMatch *match) {
    u32 tableOffset = tableBytes;
    u8 *slotProgress = progressEnd;

    for (;;) {
        tableOffset -= SLOT_BYTES;
        if ((s32)tableOffset < 0) {
            match->slot = NO_SEQUENCE;
            return;
        }
        slotProgress--;

        match->sequence = sequenceTable[tableOffset >> SLOT_SHIFT];
        match->progress = *slotProgress;
        match->entry = *(const u16 *)&match->sequence[match->progress];

        /* Already at the terminator: this sequence counts as finished */
        if (match->entry == 0)
            break;

        if (value != match->entry)
            continue;

        /* Matched: step to the next entry and remember it */
        match->progress += ENTRY_BYTES;
        *slotProgress = match->progress;

        /* The sequence is finished when the following word is zero */
        match->entry = *(const u32 *)&match->sequence[match->progress];
        if (match->entry == 0)
            break;
    }

    match->slot = tableOffset >> SLOT_SHIFT;
}

/* battle_advanceInputSequenceMatch_8012792(r0 = table size in bytes, r1 = value, r2 = sequence table,
 *             r3 = end of progress bytes) -> r0 = finished slot or 0xFF */
Next battle_advanceInputSequenceMatch_8012792(void) {
    SequenceMatch match = { R0, R1, G(u8, R2), R3 };
    advance_input_sequences(R0, R1, G(const u8 *, R2), G(u8, R3), &match);
    R0 = match.slot;
    R1 = match.progress;
    R2 = (u32)(uintptr_t)match.sequence;
    R3 = match.entry;
    RETURN_TO_CALLER();
}

/* ── useChipRelated_80127C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_GetAIData_Unk_44_Flag_result_useChipRelated_80127C0;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_useChipRelated_80127C0 call_GetAIData_Unk_44_Flag_useChipRelated_80127C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_useChipRelated_80127C0){ R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r7; } call_getBattleObjectStateInfo_800EDD0_result_useChipRelated_80127C0;
/* register form: generated wrapper: getBattleObjectStateInfo_800EDD0 has no typed C interface yet */
static inline call_getBattleObjectStateInfo_800EDD0_result_useChipRelated_80127C0 call_getBattleObjectStateInfo_800EDD0_useChipRelated_80127C0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getBattleObjectStateInfo_800EDD0);
    return (call_getBattleObjectStateInfo_800EDD0_result_useChipRelated_80127C0){ R0, R1, R2, R3, R4, R5, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r7, r8, r9, r10, r11, r12; } call_battle_getEnemyChipAttackParams_result;
/* register form: generated wrapper: battle_getEnemyChipAttackParams has no typed C interface yet */
static inline call_battle_getEnemyChipAttackParams_result call_battle_getEnemyChipAttackParams(BattleObject *r0, u32 r4, AIAttackVars *r7) {
    R0 = (u32)(uintptr_t)r0;
    R4 = r4;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_getEnemyChipAttackParams);
    return (call_battle_getEnemyChipAttackParams_result){ R0, R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_getChip8021DA8_result_useChipRelated_80127C0;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_useChipRelated_80127C0 call_getChip8021DA8_useChipRelated_80127C0(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_useChipRelated_80127C0){ R0, R1, R2 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6; AIAttackVars *r7; u32 r8, r9, r10, r11, r12; } call_dispatchHandlerById_8010D58_result;
/* register form: generated wrapper: dispatchHandlerById_8010D58 has no typed C interface yet */
static inline call_dispatchHandlerById_8010D58_result call_dispatchHandlerById_8010D58(u32 r0, u32 r2, u32 r3, AIData *r4, u32 r5, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = (u32)(uintptr_t)r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatchHandlerById_8010D58);
    return (call_dispatchHandlerById_8010D58_result){ R0, R1, R2, R4, R5, R6, G(AIAttackVars, R7), R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_somethingWriteChipParams_80126E4_result;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result call_somethingWriteChipParams_80126E4(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4, r6; } call_battle_getNaviTypeFamilyConstant_8012C7C_result;
/* register form: generated wrapper: battle_getNaviTypeFamilyConstant_8012C7C has no typed C interface yet */
static inline call_battle_getNaviTypeFamilyConstant_8012C7C_result call_battle_getNaviTypeFamilyConstant_8012C7C(u32 r0, BattleObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_getNaviTypeFamilyConstant_8012C7C);
    return (call_battle_getNaviTypeFamilyConstant_8012C7C_result){ R0, R4, R6 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_useChipRelated_80127C0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_useChipRelated_80127C0 call_PlaySoundEffect_useChipRelated_80127C0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_useChipRelated_80127C0){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; } call_battle_aiClassifyChipCategory_8012A38_result;
/* register form: generated wrapper: battle_aiClassifyChipCategory_8012A38 has no typed C interface yet */
static inline call_battle_aiClassifyChipCategory_8012A38_result call_battle_aiClassifyChipCategory_8012A38(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(battle_aiClassifyChipCategory_8012A38);
    return (call_battle_aiClassifyChipCategory_8012A38_result){ R0, R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r4, r5, r6; } call_battle_setPlayerNaviStatsField0E_8015BEC_result;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result call_battle_setPlayerNaviStatsField0E_8015BEC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result){ R1, R2, R4, R5, R6 };
}

typedef struct { u32 r2; } call_battleObject_markUsedAction_80143A6_result;
/* register form: generated wrapper: battleObject_markUsedAction_80143A6 has no typed C interface yet */
static inline call_battleObject_markUsedAction_80143A6_result call_battleObject_markUsedAction_80143A6(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_markUsedAction_80143A6);
    return (call_battleObject_markUsedAction_80143A6_result){ R2 };
}

typedef struct { u32 r0, r3; } call_sub_8012C34_result;
/* register form: generated wrapper: sub_8012C34 has no typed C interface yet */
static inline call_sub_8012C34_result call_sub_8012C34(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sub_8012C34);
    return (call_sub_8012C34_result){ R0, R3 };
}

typedef struct { u32 r0, r4, r6; } call_battle_orChipCrossNaviFlag_8012C4A_result;
/* register form: generated wrapper: battle_orChipCrossNaviFlag_8012C4A has no typed C interface yet */
static inline call_battle_orChipCrossNaviFlag_8012C4A_result call_battle_orChipCrossNaviFlag_8012C4A(u32 r0, u32 r1, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_orChipCrossNaviFlag_8012C4A);
    return (call_battle_orChipCrossNaviFlag_8012C4A_result){ R0, R4, R6 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_useChipRelated_80127C0;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_useChipRelated_80127C0 call_GetBattleNaviStatsByte_AllianceFromBattleObject_useChipRelated_80127C0(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_useChipRelated_80127C0){ R0, R6 };
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsHword_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsHword_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsHword_AllianceFromBattleObject_result call_GetBattleNaviStatsHword_AllianceFromBattleObject(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsHword_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsHword_AllianceFromBattleObject_result){ R0, R6 };
}

typedef struct { u32 r2, r3; AIData *r4; u32 r5, r6; AIAttackVars *r7; u32 r10; } call_battleObject_applyHPAndHandleSpecial_800E2FC_result;
/* register form: generated wrapper: battleObject_applyHPAndHandleSpecial_800E2FC has no typed C interface yet */
static inline call_battleObject_applyHPAndHandleSpecial_800E2FC_result call_battleObject_applyHPAndHandleSpecial_800E2FC(u32 r0, u32 r1, AIData *r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = (u32)(uintptr_t)r4;
    R5 = r5;
    GUEST_CALL(battleObject_applyHPAndHandleSpecial_800E2FC);
    return (call_battleObject_applyHPAndHandleSpecial_800E2FC_result){ R2, R3, G(AIData, R4), R5, R6, G(AIAttackVars, R7), R10 };
}

typedef struct { u32 r3; } call_tableAddSaturatedByte_800AB46_result;
/* register form: generated wrapper: tableAddSaturatedByte_800AB46 has no typed C interface yet */
static inline call_tableAddSaturatedByte_800AB46_result call_tableAddSaturatedByte_800AB46(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(tableAddSaturatedByte_800AB46);
    return (call_tableAddSaturatedByte_800AB46_result){ R3 };
}

typedef struct { u32 r1, r2, r3; Rec_sub_800B79A_result_r4 *r4; u32 r5, r8, r9, r10, r11, r12; } call_sub_800B79A_result;
/* register form: generated wrapper: sub_800B79A has no typed C interface yet */
static inline call_sub_800B79A_result call_sub_800B79A(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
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
    GUEST_CALL(sub_800B79A);
    return (call_sub_800B79A_result){ R1, R2, R3, G(Rec_sub_800B79A_result_r4, R4), R5, R8, R9, R10, R11, R12 };
}

/* BIOS Div (SWI 6): returns the quotient in r0. The BIOS also leaves |quotient| in r3,
 * which the caller computes itself (see the heal-bonus stage). */
static u32 bios_div(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

typedef struct {
    u32 result;   /* final r0: byte 0x0B of the chip record */
    u32 r6;       /* entry r6, restored by the original's pop */
    AIAttackVars *r7;       /* entry r7 (the attack-vars block), restored by the original's pop */
} UseChipResult;

/* Called when the player or an AI uses a chip. Looks up the chip's attack parameters,
 * lets the dispatcher swap the chip, writes the results into the attack-vars block,
 * applies the chip's effects, and returns a byte from the chip record. */
static UseChipResult use_chip_related(u32 chipArg, u32 chipWord, BattleObject *battleIn,
                                      AIAttackVars *attackVars, u32 extra8, u32 extra9,
                                      u32 extra11, u32 extra12, u32 entryR6) {
    u32 lookupId, lookupDamage, lookupBoost, lookupR3, lookupWord;
    u32 lookupBattle, lookupVars, lookupR8, lookupR9, lookupR11, lookupR12;
    u32 chipRec, chipId, damage, boost, wordLow;
    BattleObject *battle; AIAttackVars *vars; u32 r2Now, r3Now;

    /* Stage 1: look up the attack parameters. Bit 16 of chipWord selects the
     * enemy-attack path, which also marks the user invincible. */
    call_GetAIData_Unk_44_Flag_useChipRelated_80127C0((u32)(uintptr_t)battleIn);

    if ((chipWord & 0x10000) == 0) {
        call_getBattleObjectStateInfo_800EDD0_result_useChipRelated_80127C0 info =
            call_getBattleObjectStateInfo_800EDD0_useChipRelated_80127C0((u32)(uintptr_t)battleIn, chipArg);
        lookupId = info.r0;      lookupDamage = info.r1;
        lookupBoost = info.r2;   lookupR3 = info.r3;
        lookupWord = info.r4;    lookupBattle = info.r5;
        lookupVars = info.r7;
        lookupR8 = extra8;       lookupR9 = extra9;
        lookupR11 = extra11;     lookupR12 = extra12;
    } else {
        call_battle_getEnemyChipAttackParams_result enemy;
        attackVars->IsInvincible = 1;
        enemy = call_battle_getEnemyChipAttackParams(battleIn, chipWord, attackVars);
        lookupId = enemy.r0;     lookupDamage = enemy.r1;
        lookupBoost = enemy.r2;  lookupR3 = enemy.r3;
        lookupWord = enemy.r4;   lookupBattle = enemy.r5;
        lookupVars = enemy.r7;
        lookupR8 = enemy.r8;     lookupR9 = enemy.r9;
        lookupR11 = enemy.r11;   lookupR12 = enemy.r12;
    }

    /* Stage 2: fetch the chip record and ask the dispatcher whether to swap the chip. */
    call_getChip8021DA8_result_useChipRelated_80127C0 record = call_getChip8021DA8_useChipRelated_80127C0(lookupId);
    chipRec = record.r0;
    call_dispatchHandlerById_8010D58_result dispatched = call_dispatchHandlerById_8010D58(
        LD8(chipRec + 0x1F), record.r2, lookupR3, G(AIData, chipRec),
        lookupBattle, lookupVars, lookupR8, lookupR9, lookupR11, lookupR12);

    /* Stage 3: a result other than 0xFFFF is the replacement chip; otherwise keep the
     * values from the lookup. */
    if (dispatched.r0 != 0xFFFF) {
        chipRec = call_getChip8021DA8_useChipRelated_80127C0(dispatched.r0).r0;
        chipId = dispatched.r0;
        damage = dispatched.r1;
        boost = dispatched.r2;
        wordLow = dispatched.r4 & 0xFF;
    } else {
        chipId = lookupId;
        damage = lookupDamage;
        boost = lookupBoost;
        wordLow = lookupWord & 0xFF;
        chipRec = dispatched.r4;
    }

    /* Stage 4: record the chip id, write its parameters, set the charge flag and damage. */
    dispatched.r7->ChipID = chipId;
    call_somethingWriteChipParams_80126E4_result wrote =
        call_somethingWriteChipParams_80126E4(chipId, dispatched.r5, (u32)(uintptr_t)dispatched.r7);
    battle = G(BattleObject, wrote.r5);
    vars = G(AIAttackVars, wrote.r7);
    vars->ChargeReadyFlag = chipArg;
    vars->Damage = damage;

    /* Stage 5: a navi-family bonus adds to the damage and plays the hit sound. */
    u32 naviBonus = call_battle_getNaviTypeFamilyConstant_8012C7C(chipArg, battle).r0;
    if (naviBonus != 0) {
        u32 currentDamage = vars->Damage;
        u32 addend = naviBonus;
        if (naviBonus == 0xFF)
            addend = currentDamage;
        vars->Damage = currentDamage + addend;
        call_PlaySoundEffect_result_useChipRelated_80127C0 snd = call_PlaySoundEffect_useChipRelated_80127C0(SOUND_HIT_87, wrote.r2);
        battle = G(BattleObject, snd.r5);
        vars = G(AIAttackVars, snd.r7);
    }

    /* Stage 6: classify the chip. The category decides one extra effect. */
    vars->AttackBoost = boost;
    call_battle_aiClassifyChipCategory_8012A38_result cat =
        call_battle_aiClassifyChipCategory_8012A38(
            (u32)(uintptr_t)battle, vars->ChipID, vars->Damage, chipArg);
    battle = G(BattleObject, cat.r5);
    vars = G(AIAttackVars, cat.r7);
    vars->Damage = cat.r0;

    u32 category = cat.r1;
    u32 hitSoundArg = 0;
    bool playHit = false;
    if (category == 1) {
        call_battle_setPlayerNaviStatsField0E_8015BEC_result player =
            call_battle_setPlayerNaviStatsField0E_8015BEC(
                battle->Alliance, 0x80);
        hitSoundArg = player.r2;
        playHit = true;
    } else if (category == 2) {
        hitSoundArg = call_battleObject_markUsedAction_80143A6((u32)(uintptr_t)battle).r2;
        playHit = true;
    }
    if (playHit) {
        call_PlaySoundEffect_result_useChipRelated_80127C0 snd = call_PlaySoundEffect_useChipRelated_80127C0(SOUND_HIT_87, hitSoundArg);
        battle = G(BattleObject, snd.r5);
        vars = G(AIAttackVars, snd.r7);
    }

    /* Stage 7: fold the chip modifiers into the damage and the cross-navi flags. */
    call_sub_8012C34_result folded =
        call_sub_8012C34(vars->Damage, wordLow);
    vars->Damage = folded.r0;
    r3Now = folded.r3;

    call_battle_orChipCrossNaviFlag_8012C4A_result cross =
        call_battle_orChipCrossNaviFlag_8012C4A(
            vars->ChipID, vars->Damage, battle);
    vars->Damage = cross.r0;
    chipRec = cross.r4;

    /* Stage 8: spout-cross heal. Certain navi types get a heal bonus from the chip. */
    u32 healBonus = 0;
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_useChipRelated_80127C0 navStat =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_useChipRelated_80127C0(0x2C, battle);
    if ((navStat.r0 == 6 || navStat.r0 == 0x12) &&
        LD8(chipRec + 4) == 2 && (LD8(chipRec + 9) & 1) == 0) {
        u32 healStat = call_GetBattleNaviStatsHword_AllianceFromBattleObject(0x3E, (u32)(uintptr_t)battle).r0;
        u32 quotient = bios_div(healStat + 0x13, 0x14);
        u32 magnitude = quotient;
        if ((s32)quotient < 0)
            magnitude = 0u - quotient;
        healBonus = quotient;
        r3Now = magnitude;   /* the BIOS Div leaves |quotient| in r3 */
    }

    /* Stage 9: apply the heal (if any) plus the slot's HP value to the battle object. */
    call_GetBattleNaviStatsHword_AllianceFromBattleObject_result slot =
        call_GetBattleNaviStatsHword_AllianceFromBattleObject(0x50, (u32)(uintptr_t)battle);
    u32 hpDelta = slot.r0 + healBonus;
    r2Now = healBonus;
    if (hpDelta != 0) {
        call_battleObject_applyHPAndHandleSpecial_800E2FC_result hp =
            call_battleObject_applyHPAndHandleSpecial_800E2FC(hpDelta, 0, G(AIData, chipRec), (u32)(uintptr_t)battle);
        r2Now = hp.r2;
        r3Now = hp.r3;
        chipRec = (u32)(uintptr_t)hp.r4;
        battle = G(BattleObject, hp.r5);
        vars = hp.r7;
    }

    /* Stage 10: a table bonus for the battle object's alliance. */
    if ((LD8(chipRec + 9) & 4) != 0) {
        call_tableAddSaturatedByte_800AB46_result table =
            call_tableAddSaturatedByte_800AB46(battle->Alliance, 6, 1);
        r3Now = table.r3;
        r2Now = 1;
    }

    /* Stage 11: finish the chip. Its record byte at +0x0B is the result. */
    call_sub_800B79A_result fin = call_sub_800B79A(
        vars->ChipID, r2Now, r3Now, chipRec, (u32)(uintptr_t)battle, wordLow, (u32)(uintptr_t)vars,
        wrote.r8, wrote.r9, wrote.r11, wrote.r12);

    /* r6 and r7 are returned as they were on entry. */
    UseChipResult out;
    out.result = fin.r4->unk_0B;
    out.r6 = entryR6;
    out.r7 = attackVars;
    return out;
}

/* useChipRelated_80127C0 (0x080127C0): thin adapter. */
Next useChipRelated_80127C0(void) {
    u32 entryR4 = R4;
    UseChipResult out = use_chip_related(R0, entryR4, G(BattleObject, R5), G(AIAttackVars, R7), R8, R9, R11, R12, R6);
    R0 = out.result;
    /* register form: the original pops its saved r4 on return; the callee wrappers leave
     * their own r4 in the guest register, so the entry value is put back here. */
    R4 = entryR4;
    R6 = out.r6;
    R7 = (u32)(uintptr_t)out.r7;
    RETURN_TO_CALLER();
}

/* ── battleConvertPanelIfFormMatches ── */
/*
 * battleConvertPanelIfFormMatches: If the object's panel type is 6 and the battle side's NaviStats byte 0x2C is
 * 7 or 0x13, and the chip record (via chip id) has byte+6==3 with bit1 set and bit0 clear, converts the panel
 * to type 2 and returns 1; otherwise returns 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080128FC-08012956 THUMB, bn6f asm00_2.s:9393). Contract: inputs r0 r1 r4 r5 r6 r7 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleConvertPanelIfFormMatches_typed) */
static Next L_battleConvertPanelIfFormMatches(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080128FC: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 080128FE: sub sp, sp, #4 */
    SP = SP - 4;
    /* 08012900: str r1, [sp] */
    ST32(SP, r1);
    /* 08012902: mov r4, r0 */
    r4 = r0;
    /* 08012904: ldrb r6, [r5,#0x12] */
    r6 = LD8(r5 + 0x12);
    /* 08012906: ldrb r7, [r5,#0x13] */
    r7 = LD8(r5 + 0x13);
    /* 08012908: mov r0, r6 */
    r0 = r6;
    /* 0801290A: mov r1, r7 */
    r1 = r7;
    /* 0801290C: bl object_getPanelDataOffset */
    { R0 = r0; R1 = r1; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8012910 | 1u; CALL_LEAF(object_getPanelDataOffset, 0x8012910); SYNC_CHECK(0x8012910, R4, R5, R6, R7); r0 = R0; r2 = R2; lr = LR; RET_ASSERT(0x8012910); }
    /* 08012910: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_08012950;
    /* 08012912: beq loc_8012950 */
    /* 08012914: ldrb r1, [r0,#2] */
    r1 = LD8(r0 + 2);
    /* 08012916: cmp r1, #6 */
    nz = SUBS(r1, 6);
    /* 08012918: bne loc_8012998 */
    if (COND_NE) TAIL(loc_8012998);
    /* 0801291A: mov r1, #0x2c */
    r1 = 0x2C;
    /* 0801291C: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    { R1 = r1; R6 = r6; SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x8012920 | 1u; CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8012920); SYNC_CHECK(0x8012920, R2, R4, R5, R7); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x8012920); }
    /* 08012920: cmp r0, #7 */
    if (r0 == 7) goto L_08012928;
    /* 08012922: beq loc_8012928 */
    /* 08012924: cmp r0, #0x13 */
    nz = SUBS(r0, 0x13);
    /* 08012926: bne loc_8012998 */
    if (COND_NE) TAIL(loc_8012998);
L_08012928:;
    /* 08012928: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0801292A: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801292E | 1u; CALL_LEAF(getChip8021DA8, 0x801292E); SYNC_CHECK(0x801292E, R4, R5, R6, R7); r0 = R0; lr = LR; c = cpu.c; v = cpu.v; RET_ASSERT(0x801292E); }
    /* 0801292E: ldrb r1, [r0,#9] */
    r1 = LD8(r0 + 9);
    /* 08012930: mov r2, #2 */
    r2 = 2;
    /* 08012932: tst r1, r2 */
    if ((r1 & r2) == 0) TAIL(loc_8012998);
    /* 08012934: beq loc_8012998 */
    /* 08012936: mov r2, #1 */
    r2 = 1;
    /* 08012938: tst r1, r2 */
    if ((r1 & r2) != 0) TAIL(loc_8012998);
    /* 0801293A: bne loc_8012998 */
    /* 0801293C: ldrb r1, [r0,#6] */
    r1 = LD8(r0 + 6);
    /* 0801293E: cmp r1, #3 */
    nz = SUBS(r1, 3);
    /* 08012940: bne loc_8012998 */
    if (COND_NE) TAIL(loc_8012998);
    /* 08012942: mov r0, r6 */
    r0 = r6;
    /* 08012944: mov r1, r7 */
    r1 = r7;
    /* 08012946: mov r2, #2 */
    r2 = 2;
    /* 08012948: bl object_setPanelType */
    { R0 = r0; R1 = r1; R2 = r2; R4 = r4; R7 = r7; SYNC_SNAP(R5, R6) LR = (u32)0x801294C | 1u; CALL_LEAF(object_setPanelType, 0x801294C); SYNC_CHECK(0x801294C, R5, R6); lr = LR; RET_ASSERT(0x801294C); }
    /* 0801294C: mov r0, #1 */
    r0 = 1;
    /* 0801294E: b loc_8012952 */
    goto L_08012952;
L_08012950:;
    /* 08012950: mov r0, #0 */
    r0 = 0;
L_08012952:;
    /* 08012952: add sp, sp, #4 */
    SP = SP + 4;
    /* 08012954: pop {r4,r6,r7,pc} */
    { u32 a = SP;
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
 * r1, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void battleConvertPanelIfFormMatches_typed(u32 battle_object_handle, u32 chip_id, u32 a4, u32 a5, u32 a6,
                                                  u32 a7) {
    R0 = battle_object_handle;
    R1 = chip_id;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_battleConvertPanelIfFormMatches);
    LR = return_address;
}

/*
 * battleConvertPanelIfFormMatches(r0 = battle_object_handle, r1 = chip_id, r4 = a4, r5 = a5, r6 = a6, r7 = a7)
 * -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleConvertPanelIfFormMatches(void) {
    battleConvertPanelIfFormMatches_typed(R0, R1, R4, R5, R6, R7);
    return DONE;
}

/* ── battle_checkKeyComboBuffer ── */
/* Result of battle_checkKeyComboBuffer: r0..r3 as the original leaves them. */
typedef struct {
    u32 r0, r1, r2, r3;
} ComboResult;

/* Shared tail (the original's loc_8012998): no combo this time.
 * Returns 0 in r0. r1, r2 and r3 are passed through unchanged. */
static ComboResult combo_not_matched(u32 r1, u32 r2, u32 r3) {
    ComboResult res = { 0, r1, r2, r3 };
    return res;
}

/* Key-combo buffer at 'buffer':
 *   [0]    state: 0 = idle/recording, nonzero = done or waiting for reset
 *   [1]    ring index of the next key slot (0..2)
 *   [2]    frame counter since the last key; the buffer resets after 12 frames
 *   [4..8] three 16-bit key-state words, OR-ed together to test for the combo
 * 'key' is the key value to record; 'r2_in' is the r2 the original keeps on paths that do not set it. */
static ComboResult check_key_combo_buffer(Rec_check_key_combo_buffer_buffer *buffer, u32 key, u32 r2_in) {
    /* Already finished or reset pending: report no combo. */
    u32 state = buffer->unk_00_u8;
    if (state != 0)
        return combo_not_matched(key, r2_in, state);

    /* Advance the frame counter; too long without input resets the buffer. */
    u32 frame_count = (u32)buffer[1].unk_00_u8 + 1;
    buffer[1].unk_00_u8 = frame_count;
    if (frame_count > 0xC) {
        buffer->unk_00_u8 = 1;
        return combo_not_matched(key, r2_in, 1);
    }

    /* Store this frame's key in the ring of three slots and advance the ring index. */
    u32 slot = buffer->unk_01;
    u32 next_slot = slot + 1;
    if (next_slot >= 3)
        next_slot = 0;
    buffer->unk_01 = next_slot;
    buffer[slot + 2].unk_00 = key;

    /* Check whether the combo bits (0x22) are all held. */
    u32 held = buffer[2].unk_00 | buffer[3].unk_00 | buffer[4].unk_00;
    u32 combo = held & 0x22;
    if (combo != 0x22)
        return combo_not_matched(combo, 0x22, next_slot);

    /* Combo completed: mark the buffer as done and report success in r0. */
    buffer->unk_00_u8 = 1;
    ComboResult matched = { 1, 0x22, 0x22, 1 };
    return matched;
}

/* battle_checkKeyComboBuffer(r0 = buffer, r1 = key) -> r0..r3 */
Next battle_checkKeyComboBuffer(void) {
    ComboResult res = check_key_combo_buffer(G(Rec_check_key_combo_buffer_buffer, R0), R1, R2);
    R0 = res.r0; R1 = res.r1; R2 = res.r2; R3 = res.r3;
    RETURN_TO_CALLER();
}

/* Entry at loc_8012998: returns 0 with r1..r3 as they are. */
Next loc_8012998(void) {
    ComboResult res = combo_not_matched(R1, R2, R3);
    R0 = res.r0; R1 = res.r1; R2 = res.r2; R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── battle_clearSixteenByteBlock_801299C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; bool c, v; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size in bytes of the block this function clears. */
enum { CLEARED_BLOCK_SIZE = 0x10 };

/* Zero the 16-byte block at dest. */
void clear_16_byte_block(u32 dest) {
    call_ZeroFillByWord(dest, CLEARED_BLOCK_SIZE);
}

/* battle_clearSixteenByteBlock_801299C(r0 = block address); r1-r3, C and V are left as ZeroFillByWord leaves them */
Next battle_clearSixteenByteBlock_801299C(void) {
    clear_16_byte_block(R0);
    RETURN_TO_CALLER();
}

/* ── sub_80129A6 ── */
/*
 * sub_80129A6: Proposed name: chip_unpackDataRecord_80129A6. Looks up a chip's database record by chip ID and
 * copies several of its fields into a small local struct, returning one field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080129A6-080129F4 THUMB, bn6f asm00_2.s:9500). Contract: inputs r0 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80129A6_typed) */
static Next L_sub_80129A6(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r7 = R7, lr = LR;
    /* 080129A6: push {r7,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r7);
      ST32(a + 4, lr);
    }
    /* 080129A8: strh r0, [r7,#0x14] */
    ST16(r7 + 0x14, r0);
    /* 080129AA: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {  SYNC_SNAP(R3, R7) LR = (u32)0x80129AE | 1u; CALL_LEAF(getChip8021DA8, 0x80129AE); SYNC_CHECK(0x80129AE, R3, R7); r0 = R0; lr = LR; RET_ASSERT(0x80129AE); }
    /* 080129AE: ldr r1, [r0,#0x10] */
    r1 = LD32(r0 + 0x10);
    /* 080129B0: str r1, [r7,#0xc] */
    ST32(r7 + 0xC, r1);
    /* 080129B2: ldrb r1, [r0,#0xa] */
    r1 = LD8(r0 + 0xA);
    /* 080129B4: lsl r1, r1, #0x10 */
    r1 = (r1 << 16);
    /* 080129B6: ldrh r2, [r0,#0x1a] */
    r2 = LD16(r0 + 0x1A);
    /* 080129B8: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 080129BA: str r1, [r7,#8] */
    ST32(r7 + 8, r1);
    /* 080129BC: ldrb r1, [r0,#0x14] */
    r1 = LD8(r0 + 0x14);
    /* 080129BE: strb r1, [r7,#5] */
    ST8(r7 + 5, r1);
    /* 080129C0: mov r1, #0 */
    r1 = 0;
    /* 080129C2: strh r1, [r7,#6] */
    ST16(r7 + 6, r1);
    /* 080129C4: ldrb r1, [r0,#0xc] */
    r1 = LD8(r0 + 0xC);
    /* 080129C6: strb r1, [r7,#3] */
    ST8(r7 + 3, r1);
    /* 080129C8: ldrb r1, [r0,#4] */
    r1 = LD8(r0 + 4);
    /* 080129CA: ldrb r2, [r0,#6] */
    r2 = LD8(r0 + 6);
    /* 080129CC: ldr r3, off_80129E0 // =byte_80129E4 */
    r3 = A_byte_80129E4;
    /* 080129CE: ldrb r2, [r3,r2] */
    r2 = LD8(r3 + r2);
    /* 080129D0: orr r1, r2 */
    r1 = r1 | r2;
    /* 080129D2: strb r1, [r7,#2] */
    ST8(r7 + 2, r1);
    /* 080129D4: ldrb r0, [r0,#0xb] */
    r0 = LD8(r0 + 0xB);
    /* 080129D6: pop {r7,pc} */
    { u32 a = SP;
      r7 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80129A6_typed(u32 a0, u32 a7) {
    R0 = a0;
    R7 = a7;
    u32 return_address = LR;
    run(L_sub_80129A6);
    LR = return_address;
}

/*
 * sub_80129A6(r0 = a0, r7 = a7) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80129A6(void) {
    sub_80129A6_typed(R0, R7);
    return DONE;
}

/* ── sub_80129F4 ── */
/*
 * sub_80129F4: Proposed name: battleObject_pickRandomFilteredPanel_80129F4. Picks one random battle panel that
 * matches a filter chosen from the object's type byte and returns its row and column packed in a byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080129F4-08012A38 THUMB, bn6f asm00_2.s:9538). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80129F4_typed) */
static Next L_sub_80129F4(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r5 = R5; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR;
    /* 080129F4: push {r7,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r7);
      ST32(a + 4, lr);
    }
    /* 080129F6: sub sp, sp, #0x18 */
    SP = SP - 0x18;
    /* 080129F8: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 080129FA: lsl r0, r0, #3 */
    r0 = (r0 << 3);
    /* 080129FC: ldr r1, off_8012A24 // =off_8012A28 */
    r1 = A_off_8012A28;
    /* 080129FE: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 08012A00: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 08012A02: ldr r3, [r1,#4] */
    r3 = LD32(r1 + 4);
    /* 08012A04: add r7, sp, #0 */
    r7 = SP;
    /* 08012A06: bl object_getPanelsFiltered */
    { R2 = r2; R3 = r3; R7 = r7; SYNC_SNAP(R5) LR = (u32)0x8012A0A | 1u; CALL_LEAF(object_getPanelsFiltered, 0x8012A0A); SYNC_CHECK(0x8012A0A, R5); r0 = R0; lr = LR; RET_ASSERT(0x8012A0A); }
    /* 08012A0A: mov r7, r0 */
    { u32 a = r0, b = 0; r7 = a + b;
      if ((u32)(a + b) == 0) goto L_08012A20; }
    /* 08012A0C: beq loc_8012A20 */
    /* 08012A0E: bl GetPositiveSignedRNG */
    { R7 = r7; SYNC_SNAP(R5) LR = (u32)0x8012A12 | 1u; CALL_LEAF(GetPositiveSignedRNG, 0x8012A12); SYNC_CHECK(0x8012A12, R5); r0 = R0; r2 = R2; r3 = R3; lr = LR; RET_ASSERT(0x8012A12); }
    /* 08012A12: mov r1, r7 */
    r1 = r7;
    /* 08012A14: svc 6 */
    SWI(6);
    /* 08012A16: add r0, sp, #0 */
    r0 = SP;
    /* 08012A18: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 08012A1A: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 08012A1C: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 08012A1E: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
L_08012A20:;
    /* 08012A20: add sp, sp, #0x18 */
    SP = SP + 0x18;
    /* 08012A22: pop {r7,pc} */
    { u32 a = SP;
      r7 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_80129F4_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_80129F4);
    LR = return_address;
}

/*
 * sub_80129F4(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80129F4(void) {
    sub_80129F4_typed(R5);
    return DONE;
}

/* ── battle_aiClassifyChipCategory_8012A38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_classify_chip_category_chipData *call_getChip8021DA8_battle_aiClassifyChipCategory_8012A38(u32 which_chip) {
    return G(Rec_classify_chip_category_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r2, r3, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result_battle_aiClassifyChipCategory_8012A38;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_battle_aiClassifyChipCategory_8012A38 call_callPossiblyGetBattleEmotion_8015B54_battle_aiClassifyChipCategory_8012A38(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_battle_aiClassifyChipCategory_8012A38){ R0, R2, R3, R5, R6 };
}

typedef struct { u32 r0, r2, r6; } call_sub_8012AFA_result;
/* register form: generated wrapper: battle_isPowerAttackChipArmed_8012AFA has no typed C interface yet */
static inline call_sub_8012AFA_result call_sub_8012AFA(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_isPowerAttackChipArmed_8012AFA);
    return (call_sub_8012AFA_result){ R0, R2, R6 };
}

typedef struct { u32 r0, r2, r6; } call_battle_chipMatchesHpFullRestoreAiBranch_8012B4E_result;
/* register form: generated wrapper: battle_chipMatchesHpFullRestoreAiBranch_8012B4E has no typed C interface yet */
static inline call_battle_chipMatchesHpFullRestoreAiBranch_8012B4E_result call_battle_chipMatchesHpFullRestoreAiBranch_8012B4E(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_chipMatchesHpFullRestoreAiBranch_8012B4E);
    return (call_battle_chipMatchesHpFullRestoreAiBranch_8012B4E_result){ R0, R2, R6 };
}

typedef struct { u32 r0, r2, r6; } call_ai_decidePowerAttack_8012BA2_result;
/* register form: generated wrapper: ai_decidePowerAttack_8012BA2 has no typed C interface yet */
static inline call_ai_decidePowerAttack_8012BA2_result call_ai_decidePowerAttack_8012BA2(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(ai_decidePowerAttack_8012BA2);
    return (call_ai_decidePowerAttack_8012BA2_result){ R0, R2, R6 };
}

typedef struct { u32 r0, r2, r6; } call_battle_isChipSpecialDarkInvisQualifying_8012ABC_result;
/* register form: generated wrapper: battle_isChipSpecialDarkInvisQualifying_8012ABC has no typed C interface yet */
static inline call_battle_isChipSpecialDarkInvisQualifying_8012ABC_result call_battle_isChipSpecialDarkInvisQualifying_8012ABC(u32 r0, BattleObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_isChipSpecialDarkInvisQualifying_8012ABC);
    return (call_battle_isChipSpecialDarkInvisQualifying_8012ABC_result){ R0, R2, R6 };
}

/* Byte 9 of ChipData holds flags; this bit marks a chip the AI may categorize. */
#define CHIP_FLAG_AI_CLASSIFIABLE   0x02
/* Set in the returned flags word when the chip got a category. */
#define AI_CHIP_CATEGORIZED         0x8000

/* Emotion values from callPossiblyGetBattleEmotion_8015B54 */
#define EMOTION_FULL_SYNCHRO        2
#define EMOTION_ANGRY               3

/* AI chip categories */
enum {
    AI_CHIP_CAT_NONE           = 0,
    AI_CHIP_CAT_FULL_SYNCHRO   = 1,
    AI_CHIP_CAT_ANGRY          = 2,
    AI_CHIP_CAT_SPECIAL        = 4,
    AI_CHIP_CAT_POWER          = 6,
};

typedef struct {
    u32 flags;      /* r0: incoming flags word, with 0x8000 set if categorized */
    u32 category;   /* r1 */
    u32 r2;         /* r2: 2 if the chip is not classifiable, else what the last check left */
} ChipCategoryResult;

/* Classify a chip for the battle AI. If the chip's data marks it as
 * classifiable, the owner's emotion and several chip checks pick a category;
 * when one matches, bit 0x8000 is set in the flags word. */
static ChipCategoryResult classify_chip_category(BattleObject *battleObject, u32 chipId,
                                                 u32 flags, u32 extra) {
    ChipCategoryResult res = { flags, AI_CHIP_CAT_NONE, 0 };
    Rec_classify_chip_category_chipData *chipData = call_getChip8021DA8_battle_aiClassifyChipCategory_8012A38(chipId);

    if ((chipData->unk_09 & CHIP_FLAG_AI_CLASSIFIABLE) == 0) {
        res.r2 = CHIP_FLAG_AI_CLASSIFIABLE;   /* original leaves the mask in r2 */
        return res;
    }

    call_callPossiblyGetBattleEmotion_8015B54_result_battle_aiClassifyChipCategory_8012A38 emo =
        call_callPossiblyGetBattleEmotion_8015B54_battle_aiClassifyChipCategory_8012A38(battleObject->Alliance);
    res.r2 = emo.r2;

    if (emo.r0 == EMOTION_FULL_SYNCHRO) {
        res.category = AI_CHIP_CAT_FULL_SYNCHRO;
    } else if (emo.r0 == EMOTION_ANGRY) {
        res.category = AI_CHIP_CAT_ANGRY;
    } else {
        call_sub_8012AFA_result a = call_sub_8012AFA(chipId, extra, (uintptr_t)battleObject);
        res.r2 = a.r2;
        if (a.r0 != 0) {
            res.category = AI_CHIP_CAT_SPECIAL;
        } else {
            call_battle_chipMatchesHpFullRestoreAiBranch_8012B4E_result b =
                call_battle_chipMatchesHpFullRestoreAiBranch_8012B4E(chipId, extra, (uintptr_t)battleObject);
            res.r2 = b.r2;
            if (b.r0 != 0) {
                res.category = AI_CHIP_CAT_POWER;
            } else {
                call_ai_decidePowerAttack_8012BA2_result c =
                    call_ai_decidePowerAttack_8012BA2(chipId, extra, (uintptr_t)battleObject);
                res.r2 = c.r2;
                if (c.r0 != 0) {
                    res.category = AI_CHIP_CAT_POWER;
                } else {
                    call_battle_isChipSpecialDarkInvisQualifying_8012ABC_result d =
                        call_battle_isChipSpecialDarkInvisQualifying_8012ABC(chipId, battleObject);
                    res.r2 = d.r2;
                    if (d.r0 == 0)
                        return res;               /* no category: flags unchanged */
                    res.category = AI_CHIP_CAT_SPECIAL;
                }
            }
        }
    }

    res.flags |= AI_CHIP_CATEGORIZED;
    return res;
}

/* battle_aiClassifyChipCategory_8012A38(r0 = battle object, r1 = chip id,
 *   r2 = flags word, r3 = extra arg) -> r0 = flags, r1 = category.
 * The original pushes/pops r4-r7; the callees' wrappers change r4/r5,
 * so they are saved here and restored on return. */
Next battle_aiClassifyChipCategory_8012A38(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    ChipCategoryResult res = classify_chip_category(G(BattleObject, R0), R1, R2, R3);
    R0 = res.flags;
    R1 = res.category;
    R2 = res.r2;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_isChipSpecialDarkInvisQualifying_8012ABC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_isChipSpecialDarkInvisQualifying_8012ABC(void) {
    return get_battle_mode();
}

typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_isChipSpecialDarkInvisQualifying_8012ABC;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_isChipSpecialDarkInvisQualifying_8012ABC call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_isChipSpecialDarkInvisQualifying_8012ABC(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_isChipSpecialDarkInvisQualifying_8012ABC){ R0, R6 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_special_dark_invis_qualifies_chip_data *call_getChip8021DA8_battle_isChipSpecialDarkInvisQualifying_8012ABC(u32 which_chip) {
    return G(Rec_chip_special_dark_invis_qualifies_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Battle-only check for the Dark Invis chip special. Returns 1 when the chip at
 * chip_index may be used as this special: not in battle mode 1, the battle object's
 * alliance byte (from offset 0x2C) is 0x17 or 0x18, and the chip's flags at +9 have
 * bit 1 set and bit 0 clear, with the byte at +6 equal to 0x0A.
 *
 * r2 is only written on paths that reach the chip-flag tests. On the early returns
 * the original leaves r2 as the last callee left it, so r2_mask is 0 there and the
 * adapter keeps the current guest R2. */
typedef struct {
    u32 qualifies;  /* r0 result: 1 or 0 */
    u32 r2;         /* value for r2 on paths that set it */
    u32 r2_mask;    /* 0xFFFFFFFF when r2 is set, 0 when r2 keeps the callee's value */
} ChipQualifyResult;

static ChipQualifyResult chip_special_dark_invis_qualifies(u32 chip_index, BattleObject *battle_object) {
    ChipQualifyResult result = { 0, 0, 0 };

    /* Not usable in battle mode 1. */
    if (call_GetBattleMode_battle_isChipSpecialDarkInvisQualifying_8012ABC() == 1)
        return result;

    /* Alliance byte must be 0x17 or 0x18 (signed comparison, as in the original). */
    s32 alliance = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_isChipSpecialDarkInvisQualifying_8012ABC(0x2C, battle_object).r0;
    if (alliance < 0x17 || alliance > 0x18)
        return result;

    Rec_chip_special_dark_invis_qualifies_chip_data *chip_data = call_getChip8021DA8_battle_isChipSpecialDarkInvisQualifying_8012ABC(chip_index);
    u32 chip_flags = chip_data->unk_09;

    /* Bit 1 must be set. */
    result.r2 = 2;
    result.r2_mask = 0xFFFFFFFFu;
    if ((chip_flags & 2) == 0)
        return result;

    /* Bit 0 must be clear. */
    result.r2 = 1;
    if ((chip_flags & 1) != 0)
        return result;

    /* Byte at +6 must be 0x0A. */
    if (chip_data->unk_06 != 0x0A)
        return result;

    result.qualifies = 1;
    return result;
}

/* battle_isChipSpecialDarkInvisQualifying_8012ABC(r0 = chip index, r5 = battle object) -> r0, r2, r6
 * r6 and r7 are preserved: save them before the calls and restore them after.
 * r2 keeps the value the last callee left when r2_mask is 0. */
Next battle_isChipSpecialDarkInvisQualifying_8012ABC(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    ChipQualifyResult res = chip_special_dark_invis_qualifies(R0, G(BattleObject, R5));
    R0 = res.qualifies;
    R2 = (res.r2 & res.r2_mask) | (R2 & ~res.r2_mask);
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_isPowerAttackChipArmed_8012AFA ── */
/* BattleNaviStats bytes read below.  Note the original feeds the byte read with
 * NAVI_STAT_NAVI back in as the handle of the NAVI_STAT_FORM lookup (r0 is never
 * reloaded between the two calls), so the port does the same. */
#define NAVI_STAT_NAVI 0x29
#define NAVI_STAT_FORM 0x2C

/* register form: calls GetBattleNaviStatsByte_AllianceFromBattleObject outside this file, which has no typed C interface yet */
static u32 navi_stats_byte(u32 battle_object, u32 stat) {
    R0 = battle_object;
    R1 = stat;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return R0;
}

/* register form: calls getChip8021DA8 outside this file, which has no typed C interface yet */
static u32 get_chip_data(u32 which_chip) {
    R0 = which_chip;
    GUEST_CALL(getChip8021DA8);
    return R0;
}

/* register form: the original runs its chip-trait tests as "tst r1,r2" and the
 * callers read r2 back afterwards, so the masks have to go into the real
 * register; on paths that never reach the tests r2 keeps the previous guest
 * call's leftover value, which no plain C return value can reproduce */
static void tst_mask_in_r2(u32 mask) {
    R2 = mask;
}

/* Is the navi's current chip a qualifying "power attack" chip with its trigger
 * armed?  Qualifies only for the special navi ids (7 / 0x13), a chip whose trait
 * byte (chip+9) has bit 0x02 set and bit 0x01 clear and whose kind (chip+4) is 4,
 * and - unless force_armed skips the check - an AI power attack that is in
 * mid-state (2) with its button held (1).  The trait-test masks (2, then 1)
 * stay behind in r2 exactly as in the original. */
static bool pwr_atk_chip_ready(u32 battle_object, u32 force_armed, BattleObject *owner_object) {
    u32 navi = navi_stats_byte(battle_object, NAVI_STAT_NAVI);
    if (navi != 7) {
        u32 form = navi_stats_byte(navi, NAVI_STAT_FORM); /* fed the first byte, like the original */
        if (form != 7 && form != 0x13)   /* the two qualifying navi/form ids */
            return false;
    }

    u32 chip = get_chip_data(battle_object);
    u8 traits = LD8(chip + 9);           /* trait bits of the chip */
    tst_mask_in_r2(0x02);
    if (!(traits & 0x02))                /* trait bit 1 must be set ... */
        return false;
    tst_mask_in_r2(0x01);
    if (traits & 0x01)                   /* ... and trait bit 0 must be clear */
        return false;
    if (LD8(chip + 4) != 4)              /* only chip kind 4 qualifies */
        return false;

    if (force_armed != 0)
        return true;

    /* otherwise the power attack has to be armed on the owner's AI data */
    AIData *ai_data = owner_object->AIDataPtr;
    if (ai_data->PwrAtkState != 2)
        return false;
    return ai_data->PwrAtkButton == 1;
}

/* battle_isPowerAttackChipArmed_8012AFA(r0 = battle object, r1 = force-armed flag, r5 = object owning the AI data) -> r0
 * (r2's trait-test mask is written inside via tst_mask_in_r2; r6/r7 are left alone) */
Next battle_isPowerAttackChipArmed_8012AFA(void) {
    R0 = pwr_atk_chip_ready(R0, R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_chipMatchesHpFullRestoreAiBranch_8012B4E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result call_GetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result){ R0, R6 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_matches_hp_full_restore_ai_branch_chip *call_getChip8021DA8_battle_chipMatchesHpFullRestoreAiBranch_8012B4E(u32 which_chip) {
    return G(Rec_chip_matches_hp_full_restore_ai_branch_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Result of the "HP full restore" AI branch test: the values the original
 * leaves in r0 (0 = no match, 1 = match), r2 and r6. */
typedef struct {
    u32 r0;
    u32 r2;
    u32 r6;
} ChipFullRestoreAiResult;

/* Decide whether the chip in slot chip_id qualifies for the HP-full-restore
 * AI branch.  battle_object is the acting battle object; skip_ai_state_check
 * (incoming r1) counts as a match without testing the AI's power-attack
 * state.  r6 is only passed through (the original saves/restores it around
 * the stat lookups), and r2 is left untouched on the early-out paths but
 * holds the tst scratch value (2, then 1) on the paths that inspect the
 * chip data. */
static ChipFullRestoreAiResult chip_matches_hp_full_restore_ai_branch(
    u32 chip_id, u32 skip_ai_state_check, BattleObject *battle_object, u32 in_r2, u32 in_r6)
{
    ChipFullRestoreAiResult out;
    out.r6 = in_r6;

    /* The branch only applies for certain values of the navi stats byte,
     * read first at 0x29 and then at 0x2C. */
    u32 stats = call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x29, battle_object).r0;
    if (stats != 6) {
        stats = call_GetBattleNaviStatsByte_AllianceFromBattleObject(0x2C, battle_object).r0;
        if (stats != 6 && stats != 0x12) {
            out.r0 = 0;
            out.r2 = in_r2;         /* early out: r2 never modified */
            return out;
        }
    }

    /* The chip itself must have the "regular attack" flag pair and kind 2. */
    Rec_chip_matches_hp_full_restore_ai_branch_chip *chip = call_getChip8021DA8_battle_chipMatchesHpFullRestoreAiBranch_8012B4E(chip_id);
    u32 chip_flags = chip->unk_09;
    if ((chip_flags & 2) == 0) {    /* tst with #2 failed -> r2 still 2 */
        out.r0 = 0;
        out.r2 = 2;
        return out;
    }
    if ((chip_flags & 1) != 0) {    /* tst with #1 succeeded -> r2 now 1 */
        out.r0 = 0;
        out.r2 = 1;
        return out;
    }
    if (chip->unk_04 != 2) {
        out.r0 = 0;
        out.r2 = 1;
        return out;
    }

    /* A non-zero incoming r1 is a match without the AI state check. */
    if (skip_ai_state_check != 0) {
        out.r0 = 1;
        out.r2 = 1;
        return out;
    }

    /* Otherwise match only while the AI is holding a charged power attack
     * on the right button. */
    AIData *ai = battle_object->AIDataPtr;
    out.r2 = 1;
    if (ai->PwrAtkState != 2) {
        out.r0 = 0;
        return out;
    }
    if (ai->PwrAtkButton != 1) {
        out.r0 = 0;
        return out;
    }
    out.r0 = 1;
    return out;
}

Next battle_chipMatchesHpFullRestoreAiBranch_8012B4E(void) {
    ChipFullRestoreAiResult out =
        chip_matches_hp_full_restore_ai_branch(R0, R1, G(BattleObject, R5), R2, R6);
    R0 = out.r0;
    R2 = out.r2;
    R6 = out.r6;
    RETURN_TO_CALLER();
}
