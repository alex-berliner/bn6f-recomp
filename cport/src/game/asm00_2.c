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
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline u32 call_unpackVerActorTyAndAIIdx_800F29C_battle_getSelectedChipForUse_800ED90(u32 enemy_index) {
    return unpack_ver_actor_type_and_ai_index(enemy_index).actor_type;
}

struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
/* generated wrapper: getBattleHandAddr_8010018 calls its typed function get_battle_hand_addr_getBattleHandAddr_8010018 directly (C values, no guest registers) */
static inline u32 call_getBattleHandAddr_8010018_battle_getSelectedChipForUse_800ED90(u32 slot) {
    return (u32)(uintptr_t)get_battle_hand_addr_getBattleHandAddr_8010018(slot).entry_address;
}

ChipBonus_battle_chipElementWeaknessBonus_800EF34 chip_element_weakness_bonus(u32 chip, u32 style_arg,
                                                                              BattleObject *battle_object);
typedef struct {
    u32 damage;
    u32 saved_value;
    u32 saved_context;
    u32 chip_address;
} call_battle_chipElementWeaknessBonus_800EF34_result_battle_getSelectedChipForUse_800ED90;
/* generated wrapper: battle_chipElementWeaknessBonus_800EF34 calls its typed function chip_element_weakness_bonus directly (C values, no guest registers) */
static inline call_battle_chipElementWeaknessBonus_800EF34_result_battle_getSelectedChipForUse_800ED90
call_battle_chipElementWeaknessBonus_800EF34_battle_getSelectedChipForUse_800ED90(u32 chip, u32 style_arg, u32 r4,
                                                                                  BattleObject *battle_object, u32 r6,
                                                                                  u32 r7) {
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 result =
        chip_element_weakness_bonus(chip, style_arg, battle_object);
    return (call_battle_chipElementWeaknessBonus_800EF34_result_battle_getSelectedChipForUse_800ED90){result.damage, r4,
                                                                                                      r6, r7};
}

enum {
    HAND_DRIVEN_ACTOR_TYPE = 2,
    HAND_CHIP_COUNT = 6,
    HAND_HEADER_HALFWORDS = 1,
    HAND_CHIP_STAT = HAND_CHIP_COUNT,
    HAND_BASE_DAMAGE = HAND_CHIP_STAT + HAND_CHIP_COUNT,
    HAND_EXTRA_DAMAGE = HAND_BASE_DAMAGE + HAND_CHIP_COUNT
};

/* Fetch the queued chip or the selected chip from the alliance's hand. */
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address) {
    u32 actor_type = call_unpackVerActorTyAndAIIdx_800F29C_battle_getSelectedChipForUse_800ED90(object->NameID);

    if (actor_type != HAND_DRIVEN_ACTOR_TYPE) {
        u32 chip = object->Chip;
        u32 chips_held = object->ChipsHeld;

        return (ChipSelection_battle_getSelectedChipForUse_800ED90){chip, 0, 0, chips_held};
    }

    /* The first byte selects a chip in the hand's parallel halfword arrays. */
    u32 hand_address = call_getBattleHandAddr_8010018_battle_getSelectedChipForUse_800ED90(object->Alliance);
    const volatile u8 *hand_header = (const volatile u8 *)(uintptr_t)hand_address;
    const volatile u16 *hand = (const volatile u16 *)(uintptr_t)hand_address;
    u32 selected_index = hand_header[0];
    const volatile u16 *selected = &hand[HAND_HEADER_HALFWORDS + selected_index];
    u32 selected_chip = selected[0];

    call_battle_chipElementWeaknessBonus_800EF34_result_battle_getSelectedChipForUse_800ED90 bonus =
        call_battle_chipElementWeaknessBonus_800EF34_battle_getSelectedChipForUse_800ED90(
            selected_chip, 0, saved_value, object, saved_context, (uintptr_t)selected);

    /* Read the chip and its stats after calculating the elemental bonus. */
    const volatile u16 *entry = (const volatile u16 *)(uintptr_t)bonus.chip_address;
    u32 chip = entry[0];
    u32 chip_stat = entry[HAND_CHIP_STAT];
    u32 damage = entry[HAND_BASE_DAMAGE];
    damage += bonus.damage;
    damage += entry[HAND_EXTRA_DAMAGE];
    u32 chips_held = object->ChipsHeld;

    return (ChipSelection_battle_getSelectedChipForUse_800ED90){chip, chip_stat, damage, chips_held};
}

Next battle_getSelectedChipForUse_800ED90(void) {
    u32 saved_r5 = R5; /* the original pushes and pops it */
    ChipSelection_battle_getSelectedChipForUse_800ED90 out =
        select_chip_for_use(G(BattleObject, R0), R4, G(Struct2035280, R5), R6, R7);
    R0 = out.chip, R1 = out.chip_stat, R2 = out.damage, R3 = out.chips_held;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── getBattleObjectStateInfo_800EDD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline u32 call_unpackVerActorTyAndAIIdx_800F29C_getBattleObjectStateInfo_800EDD0(u32 enemy_index) {
    return unpack_ver_actor_type_and_ai_index(enemy_index).actor_type;
}

struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
/* generated wrapper: getBattleHandAddr_8010018 calls its typed function get_battle_hand_addr_getBattleHandAddr_8010018 directly (C values, no guest registers) */
static inline u32 call_getBattleHandAddr_8010018(u32 slot) {
    return (u32)(uintptr_t)get_battle_hand_addr_getBattleHandAddr_8010018(slot).entry_address;
}

ChipBonus_battle_chipElementWeaknessBonus_800EF34 chip_element_weakness_bonus(u32 chip, u32 style_arg,
                                                                              BattleObject *battle_object);
typedef struct {
    u32 damage;
    u32 kind;
    u32 value;
    u32 value2;
    u32 value3;
} call_battle_chipElementWeaknessBonus_800EF34_result;
/* generated wrapper: battle_chipElementWeaknessBonus_800EF34 calls its typed function chip_element_weakness_bonus directly (C values, no guest registers) */
static inline call_battle_chipElementWeaknessBonus_800EF34_result call_battle_chipElementWeaknessBonus_800EF34(
    u32 chip, u32 style_arg, u32 r4, BattleObject *battle_object, u32 r6, u32 r7) {
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 result =
        chip_element_weakness_bonus(chip, style_arg, battle_object);
    return (call_battle_chipElementWeaknessBonus_800EF34_result){result.damage, result.kind, r4, r6, r7};
}

/* getBattleObjectStateInfo_800EDD0: 0800EDD0-0800EE26 THUMB, bn6f asm00_2.s:62
 *
 * Returns the info block for a battle object. Objects of type 2 (chip carriers)
 * report their element bonus and the packed stats from the battle hand entry.
 * All other objects report their held chip. The original pops r5-r7 on exit,
 * so those are always returned as they came in. */

BattleObjectStateInfo battle_object_state_info(BattleObject *object, u32 arg, u32 r4_in, BattleObject *r5_in, u32 r6_in,
                                               u32 r7_in) {
    BattleObjectStateInfo info;

    /* Restored by the original's pop, so returned unchanged on every path. */
    info.r5 = r5_in;
    info.r6 = r6_in;
    info.r7 = r7_in;

    u32 type = call_unpackVerActorTyAndAIIdx_800F29C_getBattleObjectStateInfo_800EDD0(object->NameID);

    if (type != 2) {
        /* Not a chip-carrying object: report its held chip instead. */
        info.chip_id = object->Chip;
        info.r1 = 0;
        info.r2 = 0;
        info.r3 = object->ChipsHeld;
        info.chip_word = r4_in; /* left unchanged on this path */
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
        call_battle_chipElementWeaknessBonus_800EF34(LD16(entry), arg, hand, object, slot, entry);
    hand = bonus.value;
    slot = bonus.value2;
    entry = bonus.value3;

    info.r3 = bonus.kind;
    info.r2 = LD16(entry + 0x18) + bonus.damage + LD16(entry + 0x24);
    info.chip_id = LD16(entry);
    info.r1 = LD16(entry + 0xC);

    /* Two bytes from the hand table, packed as high << 8 | low. */
    u32 low = LD8(hand + 0x44 + slot);
    u32 high = LD8(hand + slot + 0x3E);
    info.chip_word = (high << 8) + low;

    return info;
}

/* Thin adapter for the original entry point. */
Next getBattleObjectStateInfo_800EDD0(void) {
    BattleObjectStateInfo info = battle_object_state_info(G(BattleObject, R0), R1, R4, G(BattleObject, R5), R6, R7);
    R0 = info.chip_id, R1 = info.r1, R2 = info.r2, R3 = info.r3;
    R4 = info.chip_word, R5 = (u32)(uintptr_t)info.r5, R6 = info.r6, R7 = info.r7;
    RETURN_TO_CALLER();
}

/* ── battle_getEnemyChipAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline u32 call_unpackVerActorTyAndAIIdx_800F29C_battle_getEnemyChipAttackParams(u32 enemy_index) {
    return unpack_ver_actor_type_and_ai_index(enemy_index).actor_type;
}

typedef struct {
    Rec_enemy_chip_attack_params_entry *r0;
    u32 r1;
} call_getEntryPtr_2036120_1D0_802E070_result_battle_getEnemyChipAttackParams;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result_battle_getEnemyChipAttackParams
call_getEntryPtr_2036120_1D0_802E070_battle_getEnemyChipAttackParams(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result_battle_getEnemyChipAttackParams){
        G(Rec_enemy_chip_attack_params_entry, R0), R1};
}

typedef struct {
    BattleObject *r5;
    Rec_enemy_chip_attack_params_entry *r6;
    AIAttackVars *r7;
    u32 r8, r9, r10, r11, r12;
} call_battle_applyEnemyChipDeduction_result;
/* register form: generated wrapper: battle_applyEnemyChipDeduction has no typed C interface yet */
static inline call_battle_applyEnemyChipDeduction_result call_battle_applyEnemyChipDeduction(
    u32 r4, BattleObject *r5, Rec_enemy_chip_attack_params_entry *r6, u32 r7) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = (u32)(uintptr_t)r6;
    R7 = r7;
    GUEST_CALL(battle_applyEnemyChipDeduction);
    return (call_battle_applyEnemyChipDeduction_result){
        G(BattleObject, R5), G(Rec_enemy_chip_attack_params_entry, R6), G(AIAttackVars, R7), R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r4;
    Rec_enemy_chip_attack_params_entry *r6;
    AIAttackVars *r7;
} call_battle_chipElementWeaknessBonus_800EF34_result_battle_getEnemyChipAttackParams;
/* register form: generated wrapper: battle_chipElementWeaknessBonus_800EF34 has no typed C interface yet */
static inline call_battle_chipElementWeaknessBonus_800EF34_result_battle_getEnemyChipAttackParams
call_battle_chipElementWeaknessBonus_800EF34_battle_getEnemyChipAttackParams(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_chipElementWeaknessBonus_800EF34);
    return (call_battle_chipElementWeaknessBonus_800EF34_result_battle_getEnemyChipAttackParams){
        R0, R1, R4, G(Rec_enemy_chip_attack_params_entry, R6), G(AIAttackVars, R7)};
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u32 call_getChip8021DA8_battle_getEnemyChipAttackParams(u32 which_chip) {
    return (u32)(uintptr_t)chip_data_ptr_getChip8021DA8(which_chip).addr;
}

typedef struct {
    u32 r0, r4, r5;
    Rec_enemy_chip_attack_params_entry *r6;
    u32 r7, r8, r9, r10, r11, r12;
} call_battle_chipEffectDispatcher_80109A4_result;
/* register form: generated wrapper: battle_chipEffectDispatcher_80109A4 has no typed C interface yet */
static inline call_battle_chipEffectDispatcher_80109A4_result call_battle_chipEffectDispatcher_80109A4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_chipEffectDispatcher_80109A4);
    return (call_battle_chipEffectDispatcher_80109A4_result){
        R0, R4, R5, G(Rec_enemy_chip_attack_params_entry, R6), R7, R8, R9, R10, R11, R12};
}

/* Result of battle_getEnemyChipAttackParams. r0-r4 are the values the original returns;
 * r5-r7 are the entry values, which the original restores by popping them. */
typedef struct {
    u32 chipId;       /* r0: chip ID (the actor's chip, or the entry's chip on the attack path) */
    u32 effectResult; /* r1: return value of the chip effect dispatcher */
    u32 bonusDamage;  /* r2: weakness bonus plus the stored bonuses taken from the entry */
    u32 weakBonus;    /* r3: second weakness bonus; the actor's chips-held count when not an attack */
    u32 r4;           /* r4: 0 on the attack path, otherwise the r4 the function was called with */
    u32 r5;           /* r5: restored to the entry value */
    u32 r6;           /* r6: restored to the entry value */
    u32 r7;           /* r7: restored to the entry value */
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
    u32 attackType = call_unpackVerActorTyAndAIIdx_800F29C_battle_getEnemyChipAttackParams(nameId);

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
    Rec_enemy_chip_attack_params_entry *entry =
        call_getEntryPtr_2036120_1D0_802E070_battle_getEnemyChipAttackParams(alliance).r0;

    call_battle_applyEnemyChipDeduction_result deduction =
        call_battle_applyEnemyChipDeduction(r4Arg, actor, entry, (u32)(uintptr_t)attackVars);
    actor = deduction.r5;
    entry = deduction.r6;
    attackVars = deduction.r7;

    /* Element weakness bonus for the entry's chip. */
    call_battle_chipElementWeaknessBonus_800EF34_result_battle_getEnemyChipAttackParams weakness =
        call_battle_chipElementWeaknessBonus_800EF34_battle_getEnemyChipAttackParams(entry->unk_34, 0,
                                                                                     (u32)(uintptr_t)actor);
    u32 weakA = weakness.r0;
    u32 weakB = weakness.r1;
    entry = weakness.r6;
    attackVars = weakness.r7;

    /* Store the chip's power attack state into the AI attack variables. */
    u32 chipId = entry->unk_34;
    u32 chipData = call_getChip8021DA8_battle_getEnemyChipAttackParams(chipId);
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
    u32 chipData2 = call_getChip8021DA8_battle_getEnemyChipAttackParams(entry->unk_34);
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
    (R0 = p.chipId, R1 = p.effectResult, R2 = p.bonusDamage, R3 = p.weakBonus, R4 = p.r4, R5 = p.r5, R6 = p.r6,
     R7 = p.r7);
    RETURN_TO_CALLER();
}

/* ── battle_applyEnemyChipDeduction ── */
ChipCountResult_getRemainingChipCount count_remaining_chips(u32 entry_index, u32 chip_index, bool commit_increment);
InvertResult battle_network_invert(u32 value);
void show_timed_message(u16 *text_archive, u32 value);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

enum {
    ENEMY_CHIP_SOUND = 0x8D,   /* sound effect for an enemy chip deduction */
    CHIP_FLAG_NO_DAMAGE = 0x80 /* chip data flag: the chip deducts nothing */
};

/* The part of a chip data record that the deduction reads. */
typedef struct {
    u8 pad_00[0x07];
    u8 ElemIdx; /* index into the damage table */
    u8 pad_08[0x0E];
    u8 DamageFlags;
} ChipDeductionData;

/* Counts the enemy's chip use, announces it when the inverted alliance is zero,
 * then deducts the chip's damage from the enemy's remaining value.
 * In the enemy's record, AngerTimer holds the ID of the chip used and
 * JoypadReleased holds the remaining value. */
static void apply_enemy_chip_deduction(BattleObject *battle_obj, AIData *enemy, u16 *text_archive) {
    ChipCountResult_getRemainingChipCount chips = count_remaining_chips(battle_obj->Alliance, enemy->AngerTimer, true);

    if (battle_network_invert(battle_obj->Alliance).result == 0) {
        show_timed_message(text_archive, chips.remaining);
        play_sound_effect(ENEMY_CHIP_SOUND, chips.count);
    }

    /* Look up the enemy's chip; stop if it deals no damage. */
    const ChipDeductionData *chip = (const ChipDeductionData *)chip_data_ptr_getChip8021DA8(enemy->AngerTimer).addr;
    if (chip->DamageFlags & CHIP_FLAG_NO_DAMAGE) {
        return;
    }

    /* Damage comes from the element table, indexed by the chip's element. */
    u32 damage = byte_800EEF8[chip->ElemIdx];
    /* The original indexes this halfword table by the record's address. */
    word_200F3C4[(uintptr_t)enemy] = damage;

    /* Subtract the damage, clamping at zero. */
    u32 remaining = enemy->JoypadReleased;
    enemy->JoypadReleased = remaining >= damage ? remaining - damage : 0;
}

/* battle_applyEnemyChipDeduction: r5 = battle object, r6 = enemy record.
 * The original pushes and pops r0-r4, so the callees' changes to them are undone here. */
Next battle_applyEnemyChipDeduction(void) {
    u32 entry_regs[5] = {R0, R1, R2, R3, R4};
    apply_enemy_chip_deduction(G(BattleObject, R5), G(AIData, R6), G(u16, A_TextScript86F0374));
    R0 = entry_regs[0];
    R1 = entry_regs[1];
    R2 = entry_regs[2];
    R3 = entry_regs[3];
    R4 = entry_regs[4];
    RETURN_TO_CALLER();
}

/* ── battle_getChipUseParams_800EF02 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline u32 call_unpackVerActorTyAndAIIdx_800F29C_sub_800EF02(u32 enemy_index) {
    return unpack_ver_actor_type_and_ai_index(enemy_index).actor_type;
}

ChipBonus_battle_chipElementWeaknessBonus_800EF34 chip_element_weakness_bonus(u32 chip, u32 style_arg,
                                                                              BattleObject *battle_object);
typedef struct {
    u32 damage;
    u32 kind;
} call_battle_chipElementWeaknessBonus_800EF34_result_sub_800EF02;
/* generated wrapper: battle_chipElementWeaknessBonus_800EF34 calls its typed function chip_element_weakness_bonus directly (C values, no guest registers) */
static inline call_battle_chipElementWeaknessBonus_800EF34_result_sub_800EF02
call_battle_chipElementWeaknessBonus_800EF34_sub_800EF02(u32 chip, u32 style_arg, BattleObject *battle_object) {
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 result =
        chip_element_weakness_bonus(chip, style_arg, battle_object);
    return (call_battle_chipElementWeaknessBonus_800EF34_result_sub_800EF02){result.damage, result.kind};
}

typedef struct {
    u32 r0, r4, r6, r8, r9, r10, r11, r12;
} call_battle_chipEffectDispatcher_80109A4_result_sub_800EF02;
/* register form: generated wrapper: battle_chipEffectDispatcher_80109A4 has no typed C interface yet */
static inline call_battle_chipEffectDispatcher_80109A4_result_sub_800EF02
call_battle_chipEffectDispatcher_80109A4_sub_800EF02(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_chipEffectDispatcher_80109A4);
    return (call_battle_chipEffectDispatcher_80109A4_result_sub_800EF02){R0, R4, R6, R8, R9, R10, R11, R12};
}

/* The four result registers, plus what is needed to rebuild the flags:
 * C/V come from comparing cmpLeft with cmpRight, N/Z from nzValue. */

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
        call_battle_chipElementWeaknessBonus_800EF34_sub_800EF02(chipId, 0, object);
    call_battle_chipEffectDispatcher_80109A4_result_sub_800EF02 effect =
        call_battle_chipEffectDispatcher_80109A4_sub_800EF02(R6, LD8((u32)(uintptr_t)object + oBattleObject_Alliance));

    info.r0 = effect.r6;
    info.r1 = effect.r0;
    info.r2 = bonus.damage;
    info.r3 = bonus.kind;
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
ActorChipInfo get_actor_chip_info(u32 chipId, BattleObject *object) {
    ActorChipInfo info;
    u32 actorType = call_unpackVerActorTyAndAIIdx_800F29C_sub_800EF02(object->NameID);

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

/* battle_getChipUseParams_800EF02(r0 = chip ID, r5 = battle object) -> r0, r1, r2, r3, flags */
Next battle_getChipUseParams_800EF02(void) {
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
typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_chipElementWeaknessBonus_800EF34;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_chipElementWeaknessBonus_800EF34
call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_chipElementWeaknessBonus_800EF34(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_chipElementWeaknessBonus_800EF34){R0,
                                                                                                                 R6};
}

typedef struct {
    u32 r0, r1, r4;
} call_battle_getNaviCustStyleStatBoostFromChip_800F09E_result;
/* register form: generated wrapper: battle_getNaviCustStyleStatBoostFromChip_800F09E has no typed C interface yet */
static inline call_battle_getNaviCustStyleStatBoostFromChip_800F09E_result
call_battle_getNaviCustStyleStatBoostFromChip_800F09E(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_getNaviCustStyleStatBoostFromChip_800F09E);
    return (call_battle_getNaviCustStyleStatBoostFromChip_800F09E_result){R0, R1, R4};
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
#define NAVI_STAT_STYLE_BOOST                                  0x29 /* nonzero: use the NaviCust style boost instead */
#define NAVI_STAT_FORM_battle_chipElementWeaknessBonus_800EF34 0x2C /* current cross / beast form */

/* Chip data fields */
#define CHIP_DATA_ELEMENT    6
#define CHIP_DATA_FLAGS      9
#define CHIP_FLAG_EXCLUDES   0x01 /* set: the cross bonus does not apply */
#define CHIP_FLAG_HAS_DAMAGE 0x02

#define NO_CHIP 0xFFFF

/* True if the chip deals damage, has the given element and none of the excluded flags. */
static bool chip_qualifies(u32 chip, u32 element, u32 excluded_flags) {
    Rec_chip_qualifies_data *data = call_getChip8021DA8_battle_chipElementWeaknessBonus_800EF34(chip);

    if (!(data->unk_09 & CHIP_FLAG_HAS_DAMAGE)) {
        return false;
    }
    if (data->unk_06 != element) {
        return false;
    }
    return (data->unk_09 & excluded_flags) == 0;
}

/* Bonus for using a chip that matches the Navi's cross, or failing that, its beast form. */
static ChipBonus_battle_chipElementWeaknessBonus_800EF34 form_chip_bonus(u32 chip, BattleObject *battle_object) {
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 none = {0, 0};
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 bonus = none;
    u32 form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_chipElementWeaknessBonus_800EF34(
                   NAVI_STAT_FORM_battle_chipElementWeaknessBonus_800EF34, battle_object)
                   .r0;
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
    beast_form = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_chipElementWeaknessBonus_800EF34(
                     NAVI_STAT_FORM_battle_chipElementWeaknessBonus_800EF34, battle_object)
                     .r0;
    if (beast_form < 11 || beast_form > 22) {
        return none;
    }
    if (!chip_qualifies(chip, 10, CHIP_FLAG_EXCLUDES)) {
        return none;
    }
    if (call_GetBattleMode_battle_chipElementWeaknessBonus_800EF34() == 1) {
        return none;
    }

    bonus.damage = 30;
    bonus.kind = 9;
    return bonus;
}

/* Extra damage for the chip being used, including the adjustment against barriers. */
ChipBonus_battle_chipElementWeaknessBonus_800EF34 chip_element_weakness_bonus(u32 chip, u32 style_arg,
                                                                              BattleObject *battle_object) {
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 bonus = {0, 0};

    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_chipElementWeaknessBonus_800EF34(
            NAVI_STAT_STYLE_BOOST, battle_object)
            .r0 != 0) {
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
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 bonus = chip_element_weakness_bonus(R0, R1, G(BattleObject, R5));
    R0 = bonus.damage;
    R1 = bonus.kind;
    RETURN_TO_CALLER();
}

/* ── battle_getNaviCustStyleStatBoostFromChip_800F09E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviCustStyleStatBoostFromChip_800F09E;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviCustStyleStatBoostFromChip_800F09E
call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_getNaviCustStyleStatBoostFromChip_800F09E(
    u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviCustStyleStatBoostFromChip_800F09E){
        R0, R6};
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_stat_slot_for_alliance_chip *call_getChip8021DA8_battle_getNaviCustStyleStatBoostFromChip_800F09E(
    u32 which_chip) {
    return G(Rec_stat_slot_for_alliance_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

AllianceTeamLookup lookup_alliance_team(BattleObject *battle_object);
/* generated wrapper: battle_getObjectAllianceTeam_800F49E calls its typed function lookup_alliance_team directly (C values, no guest registers) */
static inline u32 call_battle_getObjectAllianceTeam_800F49E(BattleObject *battle_object) {
    return lookup_alliance_team(battle_object).team;
}

/* Stat-boost lookup for a Navi customization style (bn6f, 0800F09E).
 * Returns the boost value (r0) and the granted stat slot (r1, 0 = none). */

#define NO_BATTLE_OBJECT     0xFFFFu
#define NAVI_STAT_QUERY_KIND 0x29u
#define NO_TEAM              0xFFu
#define FIRST_STAT_SLOT      0xCu
#define BOOST_TABLE_STRIDE   0xFu /* bytes per stat slot in the boost table */

/* Returns the stat slot a chip grants for this alliance, or 0 if the chip
 * does not qualify. Only alliances 1, 2, 3, 4, 8, 9 and 10 have a rule. */
static u32 stat_slot_for_alliance(u32 alliance, u32 battle_obj) {
    u32 required_kind; /* ChipData+6 value that qualifies */
    u32 slot;
    bool needs_flag0_clear = true; /* ChipData+9 bit 0 must be clear */
    Rec_stat_slot_for_alliance_chip *chip;
    u32 flags;

    switch (alliance) {
    case 1:
        required_kind = 0;
        slot = 0xC;
        break;
    case 2:
        required_kind = 2;
        slot = 0xD;
        break;
    case 3:
        required_kind = 5;
        slot = 0xE;
        break;
    case 4:
        required_kind = 6;
        slot = 0xF;
        needs_flag0_clear = false;
        break;
    case 8:
        required_kind = 8;
        slot = 0x10;
        break;
    case 9:
        required_kind = 9;
        slot = 0x11;
        break;
    case 10:
        required_kind = 9;
        slot = 0x12;
        break;
    default:
        return 0;
    }

    chip = call_getChip8021DA8_battle_getNaviCustStyleStatBoostFromChip_800F09E(battle_obj);
    flags = chip->unk_09;
    if ((flags & 2) == 0) {
        return 0;
    }
    if (chip->unk_06 != required_kind) {
        return 0;
    }
    if (needs_flag0_clear && (flags & 1) != 0) {
        return 0;
    }
    return slot;
}

NaviStatBoost navi_cust_style_stat_boost(u32 battle_obj, BattleObject *r5) {
    NaviStatBoost out = {0, 0};
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_getNaviCustStyleStatBoostFromChip_800F09E query;
    u32 slot;
    u32 team;

    if (battle_obj == NO_BATTLE_OBJECT) {
        return out;
    }

    query = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_getNaviCustStyleStatBoostFromChip_800F09E(
        NAVI_STAT_QUERY_KIND, r5);
    /* With no boost, the original returns the r6 the query left behind. */
    out.boost = query.r6;

    slot = stat_slot_for_alliance(query.r0, battle_obj);
    if (slot == 0) {
        return out;
    }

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

#define ADJUST_EXEMPT_HIT_ID  0x150
#define ADJUST_HIT_ID_MIN     0x5F
#define ADJUST_HIT_ID_MAX     0x61
#define BARRIER_HP_GATED_TYPE 0x08
#define BARRIER_TYPE_LIMIT    0x10
#define BARRIER_DAMAGE_BONUS  50

/* Barrier-targeting hits deal extra damage against an active barrier. */
BarrierHitAdjustResult barrier_hit_adjust(u32 damage, u32 hitId, BattleObject *battleObject) {
    if (hitId != ADJUST_EXEMPT_HIT_ID) {
        if ((s32)hitId < ADJUST_HIT_ID_MIN) {
            return (BarrierHitAdjustResult){damage, hitId, ADJUST_EXEMPT_HIT_ID, hitId, ADJUST_HIT_ID_MIN};
        }
        if ((s32)hitId > ADJUST_HIT_ID_MAX) {
            return (BarrierHitAdjustResult){damage, hitId, ADJUST_EXEMPT_HIT_ID, hitId, ADJUST_HIT_ID_MAX};
        }
    }

    CollisionData *collision = battleObject->CollisionDataPtr;
    u32 barrier = collision->Barrier;

    if (barrier == 0) {
        return (BarrierHitAdjustResult){damage, barrier, (uintptr_t)collision, barrier, 0};
    }
    if (barrier >= BARRIER_TYPE_LIMIT) {
        return (BarrierHitAdjustResult){damage, barrier, (uintptr_t)collision, barrier, BARRIER_TYPE_LIMIT};
    }

    /* This barrier type stops protecting the target when its HP runs out. */
    u32 barrierState = barrier;
    if (barrier == BARRIER_HP_GATED_TYPE) {
        barrierState = collision->BarrierHP;
        if (barrierState == 0) {
            return (BarrierHitAdjustResult){damage, barrierState, (uintptr_t)collision, barrierState, 0};
        }
    }

    /* Comparing against the negative bonus reproduces the addition flags. */
    return (BarrierHitAdjustResult){damage + BARRIER_DAMAGE_BONUS, barrierState, (uintptr_t)collision, damage,
                                    -BARRIER_DAMAGE_BONUS};
}

Next battle_addBarrierHitAdjust_800F1DC(void) {
    BarrierHitAdjustResult res = barrier_hit_adjust(R0, R2, G(BattleObject, R5));
    R0 = res.r0;
    RETURN_TO_CALLER();
}

/* ── enemy_getStruct1 ── */
EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);

/* One enemy's info record, layout as this function uses it. */
typedef struct {
    u8 Version;
    u8 ActorType;
    u8 AIIndex;
} EnemyInfo;

/* enemy_getStruct1: 0800F214-0800F23C THUMB, bn6f asm00_2.s:685
 *
 * Looks up an enemy's info record (version, actor type, AI index), then
 * returns the entry from a two-level table: the first level is indexed by
 * actor type, the second by AI index. Both tables hold 32-bit pointers.
 */
u8 *lookup_enemy_struct1(u32 enemy_index) {
    u32 record_offset;
    /* the record is read from the game's info table, at the offset the lookup reports */
    get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_index, &record_offset);
    const EnemyInfo *info = (const EnemyInfo *)((const u8 *)EnemyVerActorTyAndAIIdxTable + record_offset);

    u8 **ai_table = (u8 **)off_800F230[info->ActorType];
    return ai_table[info->AIIndex];
}

/* enemy_getStruct1(r0 = enemy index) -> r0 */
Next enemy_getStruct1(void) {
    R0 = (u32)(uintptr_t)lookup_enemy_struct1(R0);
    RETURN_TO_CALLER();
}

/* ── enemy_getStruct2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);
/* generated wrapper: GetVerActorTyAndAIIdx_80182B4 calls its typed function get_enemy_info_GetVerActorTyAndAIIdx_80182B4 directly (C values, no guest registers) */
static inline Rec_lookup_enemy_struct2_header *call_GetVerActorTyAndAIIdx_80182B4_enemy_getStruct2(u32 enemy_idx) {
    u32 offset;
    Rec_lookup_enemy_struct2_header *result =
        G(Rec_lookup_enemy_struct2_header, get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_idx, &offset));
    return result;
}

/* enemy_getStruct2: 0800F23C-0800F26C THUMB, bn6f asm00_2.s:727
 * Looks up the 6-byte version record for an enemy by its actor type and AI index.
 * Returns the record address and the record size. */

#define VERSION_RECORD_SIZE 6

Struct2Lookup lookup_enemy_struct2(u32 enemy_idx) {
    /* Enemy header: version, actor type and AI index bytes */
    Rec_lookup_enemy_struct2_header *header = call_GetVerActorTyAndAIIdx_80182B4_enemy_getStruct2(enemy_idx);
    u32 version = header->unk_00;
    u32 actor_type = header->unk_01;
    u32 ai_index = header->unk_02;

    /* Table of per-actor-type tables (the literal pool word is the table's address) */
    u8 **actor_type_table = (u8 **)off_800F260[actor_type];

    /* Per-actor-type table of AI tables */
    u8 *ai_table = actor_type_table[ai_index];

    /* Version records are VERSION_RECORD_SIZE bytes each */
    u8 *record_address = ai_table + version * VERSION_RECORD_SIZE;

    /* Record address, then record size */
    return (Struct2Lookup){record_address, VERSION_RECORD_SIZE};
}

/* enemy_getStruct2(r0 = enemy_idx) -> r0 = record address, r3 = record size */
Next enemy_getStruct2(void) {
    Struct2Lookup result = lookup_enemy_struct2(R0);
    R0 = (u32)(uintptr_t)result.r0;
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

/* Arm ids from 0xCD to 0xFF index the arm position table. */
enum { ARM_ID_FIRST = 0xCD, ARM_ID_MAX_OFFSET = 0x32 };

/* Five values describing an arm position: the table entry, or the first two
 * bytes of the enemy struct with the rest filled in. */

/* Looks up the position record for an arm id. Ids outside the table range
 * go through enemy_getStruct1 instead; the last value is then passed through unchanged. */
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04) {
    ArmPositionValues position;
    u32 table_index = arm_id - ARM_ID_FIRST;

    if (table_index > ARM_ID_MAX_OFFSET) {
        u8 *enemy_struct = call_enemy_getStruct1(arm_id);
        position.x = enemy_struct[0];
        position.y = enemy_struct[1];
        position.unk_02 = 0;
        position.unk_03 = 0;
        position.unk_04 = unchanged_unk_04;
        return position;
    }

    const Rec_enemyArmPositionTable_8021220 *entry = &enemyArmPositionTable_8021220[table_index];
    position.x = entry->unk_00;
    position.y = entry->unk_01;
    position.unk_02 = entry->unk_02;
    position.unk_03 = entry->unk_03;
    position.unk_04 = entry->unk_04;
    return position;
}

/* enemy_getArmPosition_800F26C(r0 = arm id, r4 = passed through) -> r0..r4 */
Next enemy_getArmPosition_800F26C(void) {
    ArmPositionValues position = lookup_arm_position(R0, R4);
    R0 = position.x;
    R1 = position.y;
    R2 = position.unk_02;
    R3 = position.unk_03;
    R4 = position.unk_04;
    RETURN_TO_CALLER();
}

/* ── unpackVerActorTyAndAIIdx_800F29C ── */
EnemyActorRecord *get_enemy_info_GetVerActorTyAndAIIdx_80182B4(u32 enemy_idx, u32 *offset);

/* Look up an enemy's {version, actor type, AI index} record and unpack its three bytes. */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index) {
    u32 record_offset;
    EnemyActorRecord *record = get_enemy_info_GetVerActorTyAndAIIdx_80182B4(enemy_index, &record_offset);

    VerActorTyAndAIIdx info;
    info.version = record->version;
    info.ai_index = record->aiIndex;
    info.actor_type = record->actorType;

    /* The lookup leaves signed overflow from adding the record offset to the table address. */
    u32 table = A_EnemyVerActorTyAndAIIdxTable;
    info.overflow = ((~(table ^ record_offset) & (table ^ (table + record_offset))) >> 31) != 0;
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
enum { ANIM_COPY_UNSET = 0xFF };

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
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

typedef struct {
    u32 scratch1, scratch2, scratch3;
    bool carry, overflow;
} call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 stepX, stepRaw, aiScratchA, aiScratchB;
} call_battleObject_computeAIStepForwardDeltaX_8018856_result;
/* register form: generated wrapper: battleObject_computeAIStepForwardDeltaX_8018856 has no typed C interface yet */
static inline call_battleObject_computeAIStepForwardDeltaX_8018856_result
call_battleObject_computeAIStepForwardDeltaX_8018856(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battleObject_computeAIStepForwardDeltaX_8018856);
    return (call_battleObject_computeAIStepForwardDeltaX_8018856_result){R0, R1, R4, R6};
}

typedef struct {
    u32 gaugeScratch1, gaugeScratch2, gaugeScratch3, gaugeScratch4, gaugeScratch6, gaugeScratch7;
    bool carry, overflow;
} call_battleObject_setCustomGaugeBarAnimate_801DC06_result;
/* register form: generated wrapper: battleObject_setCustomGaugeBarAnimate_801DC06 has no typed C interface yet */
static inline call_battleObject_setCustomGaugeBarAnimate_801DC06_result
call_battleObject_setCustomGaugeBarAnimate_801DC06(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battleObject_setCustomGaugeBarAnimate_801DC06);
    return (call_battleObject_setCustomGaugeBarAnimate_801DC06_result){R1, R2, R3,           R4,
                                                                       R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 armScratch1, armScratch2, armScratch3, armScratch4, armScratch5, armScratch6, armScratch7;
    bool carry, overflow;
} call_battleRefreshTrackedObjectArmPos_801DBD4_result;
/* register form: generated wrapper: battleRefreshTrackedObjectArmPos_801DBD4 has no typed C interface yet */
static inline call_battleRefreshTrackedObjectArmPos_801DBD4_result call_battleRefreshTrackedObjectArmPos_801DBD4(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(battleRefreshTrackedObjectArmPos_801DBD4);
    return (call_battleRefreshTrackedObjectArmPos_801DBD4_result){
        R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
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
    u32 facing = call_object_getFlip(object);
    call_sprite_setFlip(facing, (uintptr_t)object);

    AIData *aiData = object->AIDataPtr;
    if (aiData == 0) {
        return;
    }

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
u32 follow_ai_battle_object(BattleObject *selfObject) {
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
void refresh_sprite_and_arm(BattleObject *object);

/* Turn an object to face a target object on the same row. If they share a panel column, nothing about
 * the object changes, and the zero column difference and the shared column are stored through the
 * out-pointers. Otherwise the sprite is flipped when the target is to the left, XORed with the object's
 * alliance, and the sprite is refreshed; the out-pointers are then not written, so whatever the refresh
 * left in those places stays. */
void turn_to_target(BattleObject *targetObj, BattleObject *obj, u32 *sameColumnDelta, u32 *sameColumn) {
    u8 column = obj->PanelX;
    s32 columnDelta = targetObj->PanelX - column;

    if (columnDelta == 0) {
        *sameColumnDelta = 0;
        *sameColumn = column;
        return;
    }

    bool targetIsLeft = columnDelta < 0;
    obj->DirectionFlip = targetIsLeft ^ obj->Alliance;
    refresh_sprite_and_arm(obj);
}

/* Face the target, for callers that take no column values. */
void face_target(BattleObject *targetObj, BattleObject *obj) {
    u32 columnDelta;
    u32 column;

    turn_to_target(targetObj, obj, &columnDelta, &column);
}

/* battleObject_faceTargetObject_800F2FC(r0 = target object, r5 = object) -> r1 r2 r3 r4 r5 r6 r7 */
Next battleObject_faceTargetObject_800F2FC(void) {
    turn_to_target(G(BattleObject, R0), G(BattleObject, R5), &R1, &R2);
    RETURN_TO_CALLER();
}

/* ── battle_SetObjectAIDataField78_800F318 ── */
/* battle_SetObjectAIDataField78_800F318: if the battle object has an AI data block,
 * store the given battle object pointer into that block's BattleObjectPtr field
 * (offset 0x78). Otherwise do nothing. Leaves r1 clobbered, as the original does,
 * and sets no flags for callers. */
void store_battle_object_in_ai_data(BattleObject *battle_object_ptr, BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;

    if (ai_data == NULL) {
        return;
    }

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

    if (chips_held == 0) {
        return;
    }

    chips_held--;
    object->ChipsHeld = chips_held;

    if (chips_held == 0) {
        object->Chip = chips_held - 1; /* 0xFFFF */
    }
}

Next battleObject_decrementChipHeldAndClearChip_800F322(void) {
    decrement_chip_held_and_clear_chip(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── getBattleObjectPalette_800F334 ── */
/* Palette index for a battle object. Viruses multiply the version by the
 * version variant. Other actors look up a per-version byte in the table and
 * scale it by the variant. */
u32 get_battle_object_palette(BattleObject *obj) {
    AIData *ai_data = obj->AIDataPtr;
    u32 actor_type = ai_data->ActorType;
    u32 version = ai_data->Version_16;
    u32 variant = ai_data->PaletteVersionStride;

    if (actor_type == ACTOR_TYPE_VIRUS) {
        return version * variant;
    }

    return byte_800F354[version] * variant;
}

/* getBattleObjectPalette_800F334(r5 = obj) -> r0 */
Next getBattleObjectPalette_800F334(void) {
    R0 = get_battle_object_palette(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorHandlerByType_800F35C ── */
AiDispatchResult run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 *actorTable,
                                                                             BattleObject *battleObject, u32 entry_r4,
                                                                             u32 entry_r7, u32 entry_r8);

/* battle_dispatchActorHandlerByType_800F35C: 0800F35C-0800F378 THUMB, bn6f asm00_2.s:965
 * Passes the actor-type handler table (virus, navi, player) to the indexing dispatcher,
 * which picks the handler by actor type and AI index and runs it on the battle object.
 * The AI data and the two other caller values are handed through to the handler. */
void dispatch_actor_handler(u32 *actor_type_tables, u32 ai_data, BattleObject *object, u32 caller_data,
                            u32 caller_value) {
    run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(actor_type_tables, object, ai_data, caller_data,
                                                                caller_value);
}

Next battle_dispatchActorHandlerByType_800F35C(void) {
    dispatch_actor_handler(G(u32, A_off_800F36C), R4, G(BattleObject, R5), R7, R8);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorByTypeAndAIIdx_800F378 ── */
AiDispatchResult run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 *actorTable,
                                                                             BattleObject *battleObject, u32 entry_r4,
                                                                             u32 entry_r7, u32 entry_r8);

/* Run the actor's AI handler, picked from the per-actor-type table
 * (virus, navi, player) and then by the object's AI index. The three extra
 * values are handed through to the handler unchanged. */
void dispatch_actor_by_type_and_ai_index(u32 *actorTypeTable, BattleObject *actor, u32 handlerValue, u32 handlerData,
                                         u32 handlerExtra) {
    run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(actorTypeTable, actor, handlerValue, handlerData,
                                                                handlerExtra);
}

/* battle_dispatchActorByTypeAndAIIdx_800F378: r4 r5 r7 r8 in, tail-returns to caller */
Next battle_dispatchActorByTypeAndAIIdx_800F378(void) {
    dispatch_actor_by_type_and_ai_index(G(u32, A_off_800F388), G(BattleObject, R5), R4, R7, R8);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorAIByTypeAndAIIdx_800F394 ── */
AiDispatchResult run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 *actorTable,
                                                                             BattleObject *battleObject, u32 entry_r4,
                                                                             u32 entry_r7, u32 entry_r8);

/* Run the AI handler of a battle actor: the three-entry table of handler tables
 * is indexed by the actor's type, then by its AI index. The actor's AI data,
 * attack variables and collision data are forwarded to the handler. */
void dispatch_actor_ai_by_type_and_ai_idx(u32 ai_data, BattleObject *actor_address, u32 attack_vars,
                                          u32 collision_data) {
    run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(off_800F3A4, actor_address, ai_data, attack_vars,
                                                                collision_data);
}

/* sub_800F394(r4, r5, r7, r8, r10) -> r3-r12, V. r10 passes through unchanged. */
Next battle_dispatchActorAIByTypeAndAIIdx_800F394(void) {
    dispatch_actor_ai_by_type_and_ai_idx(R4, G(BattleObject, R5), R7, R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchAiHandler_800F3B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_sub_800F3B0;
/* register form: generated wrapper: indexByActorTypeAndAIIdxThenDispatch_800F420 has no typed C interface yet */
static inline call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_sub_800F3B0
call_indexByActorTypeAndAIIdxThenDispatch_800F420_sub_800F3B0(u32 r0, u32 r4, u32 r5, u32 r7, u32 r8) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(indexByActorTypeAndAIIdxThenDispatch_800F420);
    return (call_indexByActorTypeAndAIIdxThenDispatch_800F420_result_sub_800F3B0){
        R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Run this routine's AI handler for the battle object: the dispatcher picks one of the
 * three per-actor-type handler tables in off_800F3C0, then the entry for the object's
 * AI index. Whatever the handler leaves in r3-r12 goes back to the caller unchanged.
 * r4, r5, r7 and r8 are handed through to the handler as they came in. */
void dispatch_actor_ai_handler(u32 r4Arg, BattleObject *battleObject, u32 r7Arg, u32 r8Arg) {
    call_indexByActorTypeAndAIIdxThenDispatch_800F420_sub_800F3B0(A_off_800F3C0, r4Arg, (u32)(uintptr_t)battleObject,
                                                                  r7Arg, r8Arg);
}

/* battleObject_dispatchAiHandler_800F3B0(r4, r5 = battle object, r7, r8) -> r3-r12 as left by the handler */
Next battleObject_dispatchAiHandler_800F3B0(void) {
    dispatch_actor_ai_handler(R4, G(BattleObject, R5), R7, R8);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorAIHandlers ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_indexByActorTypeAndAIIdxThenDispatch_800F420_result;
/* register form: generated wrapper: indexByActorTypeAndAIIdxThenDispatch_800F420 has no typed C interface yet */
static inline call_indexByActorTypeAndAIIdxThenDispatch_800F420_result
call_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 r0, u32 r4, u32 r5, u32 r8) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R8 = r8;
    GUEST_CALL(indexByActorTypeAndAIIdxThenDispatch_800F420);
    return (call_indexByActorTypeAndAIIdxThenDispatch_800F420_result){R3, R4,  R5,  R6,  R7,           R8,
                                                                      R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void dispatch_actor_ai_handlers(u32 handler_table, u32 ctx_r4, u32 ctx_r5, u32 ctx_r8, u32 entry_r7) {
    /* the guest calls below take these registers from here */
    R7 = entry_r7;
    call_indexByActorTypeAndAIIdxThenDispatch_800F420(handler_table, ctx_r4, ctx_r5, ctx_r8);
}

Next battle_dispatchActorAIHandlers(void) {
    dispatch_actor_ai_handlers(A_off_800F3DC, R4, R5, R8, R7);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchByTypeAndIndex_800F3E8 ── */
AiDispatchResult run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 *actorTable,
                                                                             BattleObject *battleObject, u32 entry_r4,
                                                                             u32 entry_r7, u32 entry_r8);

/* Run the AI routine of an actor: the three-entry table is indexed by actor type,
 * then by AI index. Returns what the selected handler returns. */
static AiDispatchResult run_actor_ai(u32 ai_data, BattleObject *battle_object, u32 attack_vars, u32 collision_data) {
    /* the ROM table is only known by its address */
    return run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(off_800F3F8, battle_object, ai_data, attack_vars,
                                                                       collision_data);
}

/* Same dispatch for callers that hold the actor's address and ignore the handler's result. */
void dispatch_by_type_and_index(u32 ai_data, BattleObject *object_address, u32 attack_vars, u32 collision_data) {
    /* the shared interface passes the object as a number */
    run_actor_ai(ai_data, object_address, attack_vars, collision_data);
}

/* ai_dispatchByTypeAndIndex_800F3E8: tail-forwards to the dispatcher and returns to the caller. */
Next ai_dispatchByTypeAndIndex_800F3E8(void) {
    AiDispatchResult r = run_actor_ai(R4, G(BattleObject, R5), R7, R8);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorTurnByTypeAndAIIdx_800F404 ── */
AiDispatchResult run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 *actorTable,
                                                                             BattleObject *battleObject, u32 entry_r4,
                                                                             u32 entry_r7, u32 entry_r8);

/* Runs the battle actor's turn: picks its AI handler from the battle-side table by actor type
 * and AI index. The handler's results are left where the call puts them, so nothing is returned. */
void dispatch_actor_turn_by_type_and_ai_idx(u32 *actorTable, BattleObject *actor, u32 aiData, u32 attackVars,
                                            u32 collisionData) {
    run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(actorTable, actor, aiData, attackVars, collisionData);
}

/* battle_dispatchActorTurnByTypeAndAIIdx_800F404: r4 r5 r7 r8 in; r10 and lr pass through; no flags. */
Next battle_dispatchActorTurnByTypeAndAIIdx_800F404(void) {
    dispatch_actor_turn_by_type_and_ai_idx(G(u32, A_off_800F414), G(BattleObject, R5), R4, R7, R8);
    RETURN_TO_CALLER();
}

/* ── indexByActorTypeAndAIIdxThenDispatch_800F420 ── */
/* indexByActorTypeAndAIIdxThenDispatch_800F420: 0800F420-0800F436 THUMB
 * Looks up the AI handler for a battle object by actor type, then by AI index,
 * and calls it. r0 = actor table, r5 = battle object.
 * Returns the handler's r0; the flags are left as the handler leaves them. */

/* Calls the AI handler at a code address through a register-form helper.
 * Sets r0 = handler and r1..r3 to the lookup values the original passes on,
 * and the flags of the original's last lsl (N/Z from the offset, C = 0, V kept),
 * then returns the handler's r0. */
/* register form: the handler is a guest code address reached through mov lr, pc; bx r0 */
static u32 call_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 handler, u32 aiIndexOffset, u32 indexTable,
                                                                        u32 aiData) {
    R0 = handler;
    R1 = aiIndexOffset;
    R2 = indexTable;
    R3 = aiData;
    if (OVERFLOW_FLAG()) {
        SET_FLAGS_ADD(0x7FFFFFFF, 1); /* C = 0, V = 1 */
        SET_FLAGS_NZ(aiIndexOffset);
    } else {
        SET_FLAGS_ADD(aiIndexOffset, 0); /* C = 0, V = 0 */
    }
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Reads the AI data, finds the handler through the two-level table, and runs it. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
AiDispatchResult run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 *actorTable,
                                                                             BattleObject *battleObject, u32 entry_r4,
                                                                             u32 entry_r7, u32 entry_r8) {
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = (u32)(uintptr_t)battleObject;
    R7 = entry_r7;
    R8 = entry_r8;
    AiDispatchResult out;

    AIData *aiData = battleObject->AIDataPtr;

    u32 actorType = aiData->ActorType;
    u32 indexTable = actorTable[actorType];

    u32 aiIndex = aiData->AIIndex;
    u32 aiIndexOffset = aiIndex << 2;
    u32 handler = LD32(indexTable + aiIndexOffset);

    out.handlerResult = call_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(handler, aiIndexOffset, indexTable,
                                                                                     (uintptr_t)aiData);
    out.aiIndexOffset = aiIndexOffset;
    return out;
}

/* Flags: the handler runs after the original's last lsl and pop {pc} sets none,
 * so the handler's flags are passed back to the caller untouched. */
Next indexByActorTypeAndAIIdxThenDispatch_800F420(void) {
    AiDispatchResult r =
        run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(G(u32, R0), G(BattleObject, R5), R4, R7, R8);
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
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
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800F436: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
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
    {
        SYNC_SNAP(R2, R4, R6, R7) LR = (u32)0x800F444 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x800F444, R2, R4, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800F444);
    }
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R4, R6, R7) LR = (u32)0x800F450 | 1u;
        CALL_LEAF(object_isValidPanel, 0x800F450);
        SYNC_CHECK(0x800F450, R2, R4, R6, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x800F450);
    }
    /* 0800F450: beq loc_800F462 */
    if (COND_EQ) {
        goto L_0800F462;
    }
    /* 0800F452: mov r0, r6 */
    r0 = r6;
    /* 0800F454: mov r1, r7 */
    r1 = r7;
    /* 0800F456: bl object_getPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x800F45A | 1u;
        CALL_LEAF(object_getPanelParameters, 0x800F45A);
        SYNC_CHECK(0x800F45A, R4, R6, R7);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x800F45A);
    }
    /* 0800F45A: ldr r1, [sp] */
    r1 = LD32(SP);
    /* 0800F45C: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_0800F466;
    }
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
u32 get_battle_panel_column_pattern(void);
/* generated wrapper: GetBattlePanelColumnPattern calls its typed function get_battle_panel_column_pattern directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPattern(void) {
    return get_battle_panel_column_pattern();
}

/* Panel column patterns (one bit per column) in which an emerging object is never flipped. */
enum { NO_FLIP_PATTERN_TWO_COLUMNS = 0x30, NO_FLIP_PATTERN_THREE_COLUMNS = 0x38, NO_FLIP_PATTERN_FOUR_COLUMNS = 0x3C };

/* Returns 0 if the battle panel column pattern is one that blocks a direction flip;
 * otherwise returns the object's DirectionFlip byte.
 * Original: battle_checkEmergeDirectionFlip, 0x0800F46C. */
u32 check_emerge_direction_flip(BattleObject *battleObject) {
    u32 columnPattern = call_GetBattlePanelColumnPattern();

    if (columnPattern == NO_FLIP_PATTERN_THREE_COLUMNS || columnPattern == NO_FLIP_PATTERN_TWO_COLUMNS ||
        columnPattern == NO_FLIP_PATTERN_FOUR_COLUMNS) {
        return 0;
    }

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
    if (battle_id == BATTLE_ID_NONSTANDARD_A || battle_id == BATTLE_ID_NONSTANDARD_B ||
        battle_id == BATTLE_ID_NONSTANDARD_C || battle_id == BATTLE_ID_NONSTANDARD_D) {
        return 0;
    }
    return 1;
}

/* battle_idIsStandard(r0 = battle id) -> r0 (flags are clobbered, not set) */
Next battle_idIsStandard(void) {
    R0 = battle_id_is_standard(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getObjectAllianceTeam_800F49E ── */
/* battle_getObjectAllianceTeam_800F49E: look up the team entry for a battle object's alliance in the
 * table at dword_203CFA0. Inputs: r5 = battle object pointer. */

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
typedef struct {
    u32 r0, r1, r2;
} call_battle_networkInvert_result;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result call_battle_networkInvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result){R0, R1, R2};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7;
    bool c, v;
} call_TakeBugfrags_result;
/* register form: generated wrapper: TakeBugfrags has no typed C interface yet */
static inline call_TakeBugfrags_result call_TakeBugfrags(u32 r0) {
    R0 = r0;
    GUEST_CALL(TakeBugfrags);
    return (call_TakeBugfrags_result){R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Leftover r3 and the two operands of an ADD that reproduces the final C and V flags. */

/* register form: TakeBugfrags can leave r3 (and the flags) untouched, so it must be entered with
 * the original's leftover r3 (the new alliance total) and the flags of "cmp r0, #0" with r0 == 0. */
static void set_take_bugfrags_entry_state(u32 remaining) {
    R3 = remaining;
    SET_FLAGS_CMP(0, 0);
}

/* Deduct `amount` from the battle object's alliance total. If that alliance is the one
 * played on this console, also take the bugfrags from the player's own stock. */
SpendBugfragsResult spend_alliance_bugfrags(u32 amount, BattleObject *object) {
    SpendBugfragsResult result;
    u32 *slot = &battleAllianceLists[object->Alliance];
    u32 remaining = *slot - amount;
    bool carry = true; /* flags of "side is not zero" when nothing more is taken */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800F4E4: push {r6,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r6);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0800F4E6: mov r6, r0 */
    r6 = r0;
    /* 0800F4E8: mov r7, r1 */
    r7 = r1;
    /* 0800F4EA: bl object_isValidPanel */
    {
        SYNC_SNAP(R2, R3, R6, R7) LR = (u32)0x800F4EE | 1u;
        CALL_LEAF(object_isValidPanel, 0x800F4EE);
        SYNC_CHECK(0x800F4EE, R2, R3, R6, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x800F4EE);
    }
    /* 0800F4EE: beq loc_800F4FE */
    if (COND_EQ) {
        goto L_0800F4FE;
    }
    /* 0800F4F0: mov r0, r6 */
    r0 = r6;
    /* 0800F4F2: mov r1, r7 */
    r1 = r7;
    /* 0800F4F4: ldr r2, dword_800F504 // =0x10 */
    r2 = 0x10;
    /* 0800F4F6: ldr r3, dword_800F508 // =0x3880080 */
    r3 = 0x3880080;
    /* 0800F4F8: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R6, R7) LR = (u32)0x800F4FC | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x800F4FC);
        SYNC_CHECK(0x800F4FC, R6, R7);
        lr = LR;
        RET_ASSERT(0x800F4FC);
    }
    /* 0800F4FC: pop {r6,r7,pc} */
    {
        u32 a = SP;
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
    {
        u32 a = SP;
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

/* ── object_checkMovePanel_800F50C ── */
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* object_checkMovePanel_800F50C: 0800F50C-0800F534 THUMB, bn6f asm00_2.s:1298.
 * Can a panel be moved to? A panel off the battle grid fails; otherwise its flags are tested
 * against the fixed movement masks. */

enum {
    MOVE_PANEL_REQUIRED_FLAGS = 0x10,
    MOVE_PANEL_FORBIDDEN_FLAGS = 0xF880080,
    PANEL_FLAGS_ROUTINE = 0x3007959 /* code address the flag test leaves behind */
};

MovePanelCheck check_move_panel(u32 column, u32 row, u32 routine, u32 leftover) {
    PanelOnGrid at = panel_on_grid(column, row);

    if (at.valid == 0) {
        return (MovePanelCheck){0, at.row, at.compared, at.limit, routine, leftover};
    }

    PanelCheckResult_object_checkPanelParameters check =
        check_panel_flags(column, row, MOVE_PANEL_REQUIRED_FLAGS, MOVE_PANEL_FORBIDDEN_FLAGS);
    return (MovePanelCheck){check.result, check.panel_aux, check.cmp_lhs, check.cmp_rhs, PANEL_FLAGS_ROUTINE, 0};
}

Next object_checkMovePanel_800F50C(void) {
    MovePanelCheck check = check_move_panel(R0, R1, R2, R3);
    R1 = check.row;
    SET_FLAGS_CMP(check.compared, check.limit);
    SET_FLAGS_NZ(check.result);
    RETURN_TO_CALLER();
}

/* ── object_isPanelStandable ── */
enum {
    PANEL_STANDABLE_REQUIRED_FLAGS = 0x10,     /* panel flags that must all be set */
    PANEL_STANDABLE_BLOCKING_FLAGS = 0x3800000 /* panel flags that must all be clear */
};

PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* Can the panel at (column, row) be stood on?
 * The answer (which sets N and Z) is 0 for a panel off the battle grid,
 * otherwise the result of the panel flag check. Carry and overflow are those of
 * the last compare made by the callee that decided the answer.
 * The second coordinate output is what that callee passed back. */
PanelStandableResult object_is_panel_standable(u32 column, u32 row, u32 entry_wanted_set, u32 entry_wanted_clear,
                                               u32 caller_value) {
    PanelOnGrid on_grid = panel_on_grid(column, row);

    if (on_grid.valid == 0) {
        bool carry = on_grid.compared >= on_grid.limit;
        bool overflow =
            (((on_grid.compared ^ on_grid.limit) & (on_grid.compared ^ (on_grid.compared - on_grid.limit))) >> 31) != 0;

        /* initialized in the field order of the result type */
        return (PanelStandableResult){on_grid.row, entry_wanted_set, entry_wanted_clear, caller_value, 0,
                                      carry,       overflow};
    }

    PanelCheckResult_object_checkPanelParameters check =
        check_panel_flags(column, row, PANEL_STANDABLE_REQUIRED_FLAGS, PANEL_STANDABLE_BLOCKING_FLAGS);
    bool carry = check.cmp_lhs >= check.cmp_rhs;
    bool overflow = (((check.cmp_lhs ^ check.cmp_rhs) & (check.cmp_lhs ^ (check.cmp_lhs - check.cmp_rhs))) >> 31) != 0;

    return (PanelStandableResult){check.panel_aux,
                                  PANEL_STANDABLE_REQUIRED_FLAGS,
                                  PANEL_STANDABLE_BLOCKING_FLAGS,
                                  caller_value,
                                  check.result,
                                  carry,
                                  overflow};
}

/* Only the second coordinate and the flags are written back: the other
 * outputs stay as the callees leave them. */
Next object_isPanelStandable(void) {
    PanelStandableResult res = object_is_panel_standable(R0, R1, R2, R3, R5);
    R1 = res.r1;
    SET_FLAGS_NZ(res.nzValue);
    cpu.c = res.c;
    cpu.v = res.v;
    RETURN_TO_CALLER();
}

/* ── ai_checkPanelForDirection ── */
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* Check the panel against the flag requirements for the direction the object is facing.
 * A panel off the grid fails with result 0. */
PanelDirectionCheck check_panel_for_direction(u32 column, u32 row, BattleObject *object) {
    PanelOnGrid grid = panel_on_grid(column, row);
    if (grid.valid == 0) {
        return (PanelDirectionCheck){0, grid.compared, grid.limit, grid.row};
    }

    /* The requirement table is indexed by (DirectionAngle - 1). */
    Rec_byte_800F588 *requirement = &byte_800F588[object->DirectionAngle - 1];
    u32 must_set = requirement->unk_00;
    u32 must_clear = requirement->unk_04;

    PanelCheckResult_object_checkPanelParameters check = check_panel_flags(column, row, must_set, must_clear);
    return (PanelDirectionCheck){check.result, check.cmp_lhs, check.cmp_rhs, check.panel_aux};
}

/* ai_checkPanelForDirection(r0 = panel X, r1 = panel Y, r5 = object) -> flags, r1 */
Next ai_checkPanelForDirection(void) {
    PanelDirectionCheck check = check_panel_for_direction(R0, R1, G(BattleObject, R5));
    R1 = check.row;
    SET_FLAGS_CMP(check.cmp_lhs, check.cmp_rhs);
    SET_FLAGS_NZ(check.result);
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

/* How a battle object slides after being hit, based on its collision flags and the hit modifier. */
HitSlide get_hit_slide_delta(BattleObject *object, bool carry, bool overflow) {
    HitSlide slide;
    CollisionData *collision = object->CollisionDataPtr;
    u32 flags = collision->FlagsFromCollision | collision->CollisionFlagsAccumulator;
    bool forward = (flags & HIT_SLIDE_FORWARD_FLAGS) != 0;
    bool backward = (flags & HIT_SLIDE_BACKWARD_FLAGS) != 0;
    u32 modifiers, index;
    Rec_byte_800F604 *entry;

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
        if ((modifiers >> index) & 1) {
            break;
        }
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
    RETURN_TO_CALLER();
}

/* ── setFieldBattleObject_800F614 ── */
/* Register a battle object in the battle state's field object list.
 *
 * Each alliance has a row of three object pointers:
 * type == 0  -> main slot: a 2-entry FIFO queue (evicts oldest, zeroes its HP).
 * type != 0  -> sub slot:  a single pointer (replaces in place, zeroes old HP).
 */

enum {
    ALLIANCE_ROW_ENTRIES = 3, /* two queued main objects and one sub object */
    TYPE_SLOT_ENTRIES = 2     /* the sub object follows the two-entry main queue */
};

/* The battle state's field object list, layout as this function uses it */
typedef struct {
    u8 pad_00[oBattleState_BattleObjectList];
    BattleObject *objects[];
} BattleStateObjectList_setFieldBattleObject_800F614;

struct BattleSlotResult place_battle_object(BattleObject *new_object, u32 alliance, u32 type) {
    struct BattleSlotResult out;

    /* The callers pass the new object as its address number */
    BattleObject *incoming = new_object;

    u32 entry_index = alliance * ALLIANCE_ROW_ENTRIES + type * TYPE_SLOT_ENTRIES;
    BattleStateObjectList_setFieldBattleObject_800F614 *list =
        (BattleStateObjectList_setFieldBattleObject_800F614 *)eToolkit.BattleStatePtr;
    BattleObject **slot = &list->objects[entry_index];

    /* The slot's position before the list's own offset is applied */
    out.pre_add = (uintptr_t)((BattleObject **)eToolkit.BattleStatePtr + entry_index);
    out.address = (uintptr_t)slot;

    if (type == 0) {
        /* Main slot: two-entry queue */
        BattleObject *oldest = slot[0];
        BattleObject *newest = slot[1];

        if (oldest == NULL) {
            /* First entry free: place directly */
            slot[0] = incoming;
            out.displaced_object = 0;
            out.spare_value = (uintptr_t)newest;
        } else if (newest == NULL) {
            /* Second entry free: append */
            slot[1] = incoming;
            out.displaced_object = (uintptr_t)oldest;
            out.spare_value = 0;
        } else {
            /* Both occupied: shift queue, evict the oldest (kill its HP) */
            slot[0] = newest;
            slot[1] = incoming;
            oldest->HP = 0;
            out.displaced_object = (uintptr_t)oldest;
            out.spare_value = 0;
        }
    } else {
        /* Sub slot: single pointer, replace in place */
        BattleObject *existing = *slot;
        *slot = incoming;

        if (existing != NULL) {
            /* Zero the evicted object's HP */
            existing->HP = 0;
            out.displaced_object = (uintptr_t)existing;
            out.spare_value = 0;
        } else {
            /* Nothing evicted; report the slot offset (8 bytes per type) */
            out.displaced_object = 0;
            out.spare_value = type << 3;
        }
    }

    return out;
}

/* setFieldBattleObject_800F614(object ptr, alliance, type) -> address, displaced, spare, flags */
Next setFieldBattleObject_800F614(void) {
    struct BattleSlotResult out = place_battle_object(G(BattleObject, R0), R1, R2);
    R1 = out.address;
    R2 = out.displaced_object;
    R3 = out.spare_value;
    RETURN_TO_CALLER();
}

/* ── clearEntryOfBattleStateBattleObjectList_800F656 ── */
enum { BATTLE_OBJECT_LIST_SLOTS = 6 };

/* BattleState's object list, layout as this function uses it: one object address per slot. */
typedef struct {
    u8 pad_00[oBattleState_BattleObjectList];
    u32 BattleObjectList[BATTLE_OBJECT_LIST_SLOTS];
} BattleStateObjectList;

/* Walk the six slots of the current battle state's BattleObjectList and zero any slot that still holds
 * the given object. */
void clear_battle_object_list(u32 object, u32 *countOut, u32 *lastEntryOut) {
    BattleStateObjectList *state = (BattleStateObjectList *)eToolkit.BattleStatePtr;
    u32 count;
    u32 entry = 0;

    for (count = 0; count < BATTLE_OBJECT_LIST_SLOTS; count++) {
        entry = state->BattleObjectList[count];
        if (entry == object) {
            entry = 0;
            state->BattleObjectList[count] = 0;
        }
    }

    *countOut = count;
    *lastEntryOut = entry;
}

Next clearEntryOfBattleStateBattleObjectList_800F656(void) {
    u32 count, lastEntry;
    clear_battle_object_list(R5, &count, &lastEntry);
    R1 = count;
    R2 = lastEntry;
    RETURN_TO_CALLER();
}

/* ── battle_objectTimerCountdown ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver(void) {
    return check_battle_over().result;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_objectTimerCountdown(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_battle_objectTimerCountdown(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

enum {
    TIMER_BLINK_FRAMES = 180, /* the object blinks during its last 180 frames */
    OBJECT_VISIBLE_FLAG = 0x02,
    BLINK_HIDE_BIT = 0x02 /* frame count bit 1: set for two frames of every four */
};

/* Remove the object: drop its collision region and zero its HP. */
static void expire_object(BattleObject *object) {
    call_object_clearCollisionRegion(object);
    object->HP = 0;
}

/* Count down a battle object's lifetime timer. The object expires when the timer
 * reaches zero or the battle is over, and blinks shortly before that.
 * The timer is frozen during time stop and pause. */
void count_down_object_timer(BattleObject *object) {
    u32 framesLeft;

    if (call_battle_isBattleOver() != 0) {
        expire_object(object);
        return;
    }
    if (!call_battle_isTimeStop_battle_objectTimerCountdown()) {
        return;
    }
    if (!call_battle_isPaused_battle_objectTimerCountdown()) {
        return;
    }

    framesLeft = object->Timer - 1;
    object->Timer = framesLeft;
    if (framesLeft == 0) {
        expire_object(object);
        return;
    }

    /* Blink: hide the object for two frames out of every four. */
    if (framesLeft <= TIMER_BLINK_FRAMES && (framesLeft & BLINK_HIDE_BIT) != 0) {
        object->Flags &= ~OBJECT_VISIBLE_FLAG;
    }
}

/* Entry point: count down the timer of the current battle object. */
Next battle_objectTimerCountdown(void) {
    count_down_object_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setFields1CAnd2CWithFlag2_800F6AC ── */
/*
 * object_setFields1CAnd2CWithFlag2_800F6AC: Proposed name: object_configureCollisionFlags_800F6AC. Stores three state bytes and one word on
 * a battle object, then sets one of two collision flag bits chosen by a parameter.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800F6AC-0800F6C6
 * THUMB, bn6f asm00_2.s:1564). Contract: inputs r0 r1 r2 r3 r4 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800F6AC_typed) */
static Next L_object_setFields1CAnd2CWithFlag2_800F6AC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R5 = r5;                                                                                                       \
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
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR, c = cpu.c, v = cpu.v;
    /* 0800F6AC: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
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
    if ((r1 & r1) == 0) {
        goto L_0800F6C0;
    }
    /* 0800F6BC: beq loc_800F6C0 */
    /* 0800F6BE: ldr r0, off_800F948 // =0x800 */
    r0 = 0x800;
L_0800F6C0:;
    /* 0800F6C0: bl object_setFlag2 */
    {
        R0 = r0;
        R5 = r5;
        SYNC_SNAP(R3, R4, R6) LR = (u32)0x800F6C4 | 1u;
        CALL_LEAF(object_setFlag2, 0x800F6C4);
        SYNC_CHECK(0x800F6C4, R3, R4, R6);
        lr = LR;
        RET_ASSERT(0x800F6C4);
    }
    /* 0800F6C4: pop {r5,pc} */
    {
        u32 a = SP;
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
    run(L_object_setFields1CAnd2CWithFlag2_800F6AC);
    LR = return_address;
}

/*
 * object_setFields1CAnd2CWithFlag2_800F6AC(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r6 = a6) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next object_setFields1CAnd2CWithFlag2_800F6AC(void) {
    sub_800F6AC_typed(R0, R1, R2, R3, R4, R6);
    return DONE;
}

/* ── battle_pickRandomPanelWithFallback_800F6C6 ── */
/*
 * battle_pickRandomPanelWithFallback_800F6C6: Proposed name: battleObject_pickRandomFilteredPanel_800F6C6. Picks a random battle panel for an
 * object, preferring panels that match a filter table, skipping the object's own panel, and falling back to any
 * panel.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800F6C6-0800F768 THUMB, bn6f asm00_2.s:1583). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800F6C6_typed) */
static Next L_battle_pickRandomPanelWithFallback_800F6C6(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
    /* 0800F6C6: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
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
    {
        R2 = r2;
        R3 = r3;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R4, R5) LR = (u32)0x800F6DC | 1u;
        CALL_LEAF(object_getPanelsFiltered, 0x800F6DC);
        SYNC_CHECK(0x800F6DC, R4, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800F6DC);
    }
    /* 0800F6DC: mov r1, r0 */
    {
        u32 a = r0, b = 0;
        r1 = a + b;
        if ((u32)(a + b) == 0) {
            goto L_0800F6F6;
        }
    }
    /* 0800F6DE: beq loc_800F6F6 */
    /* 0800F6E0: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 0800F6E2: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x800F6E6 | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x800F6E6);
        SYNC_CHECK(0x800F6E6, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x800F6E6);
    }
    /* 0800F6E6: pop {r1} */
    {
        u32 a = SP;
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
    {
        u32 a = SP;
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
    {
        R2 = r2;
        R3 = r3;
        R6 = r6;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x800F706 | 1u;
        CALL_LEAF(object_getPanelsExceptCurrentFiltered, 0x800F706);
        SYNC_CHECK(0x800F706, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800F706);
    }
    /* 0800F706: mov r1, r0 */
    {
        u32 a = r0, b = 0;
        r1 = a + b;
        if ((u32)(a + b) == 0) {
            goto L_0800F720;
        }
    }
    /* 0800F708: beq loc_800F720 */
    /* 0800F70A: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 0800F70C: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x800F710 | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x800F710);
        SYNC_CHECK(0x800F710, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x800F710);
    }
    /* 0800F710: pop {r1} */
    {
        u32 a = SP;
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
    {
        u32 a = SP;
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
    {
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x800F728 | 1u;
        CALL_LEAF(object_getPanelsFiltered, 0x800F728);
        SYNC_CHECK(0x800F728, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800F728);
    }
    /* 0800F728: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0800F72A: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x800F72E | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x800F72E);
        SYNC_CHECK(0x800F72E, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x800F72E);
    }
    /* 0800F72E: pop {r1} */
    {
        u32 a = SP;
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
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_800F6C6_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_pickRandomPanelWithFallback_800F6C6);
    LR = return_address;
}

/*
 * battle_pickRandomPanelWithFallback_800F6C6(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_pickRandomPanelWithFallback_800F6C6(void) {
    sub_800F6C6_typed(R5);
    return DONE;
}

/* ── battle_launchObjectAtPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1;
} call_object_getCoordinatesForPanels_result_battle_launchObjectAtPanel;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_battle_launchObjectAtPanel
call_object_getCoordinatesForPanels_battle_launchObjectAtPanel(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_battle_launchObjectAtPanel){R0, R1};
}

typedef struct {
    u32 r0;
} call_calcAngle_800117C_result;
/* register form: generated wrapper: calcAngle_800117C has no typed C interface yet */
static inline call_calcAngle_800117C_result call_calcAngle_800117C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(calcAngle_800117C);
    return (call_calcAngle_800117C_result){R0};
}

typedef struct {
    u32 r0, r1, r3;
} call_math_getPolarVector_result;
/* register form: generated wrapper: math_getPolarVector has no typed C interface yet */
static inline call_math_getPolarVector_result call_math_getPolarVector(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(math_getPolarVector);
    return (call_math_getPolarVector_result){R0, R1, R3};
}

/* Fixed-point constants from the original (16.16 velocities). */
#define LAUNCH_SPEED           0x00080000u /* 8 << 16: radius passed to math_getPolarVector */
#define LAUNCH_ARC_NUMERATOR   0x00400000u /* 0x40 << 16: numerator for the arc's vertical velocity */
#define LAUNCH_FLAT_Z_VELOCITY 0x00080000u /* 8 << 16: vertical velocity when the target distance is zero */

/* BIOS Sqrt (SWI 8): returns the integer square root of value.
 * The original leaves r1 and r2 holding the panel-delta terms when it calls the BIOS, so set them too. */
static u32 bios_sqrt(u32 value, u32 r1_value,
                     u32 r2_value) { /* register form: a BIOS call (svc 8) (noted by the tool) */
    R0 = value;
    R1 = r1_value;
    R2 = r2_value;
    swi_call(8);
    return R0;
}

/* BIOS Div (SWI 6): signed numerator / denominator. Returns the quotient;
 * the BIOS also leaves the remainder in r1 and |quotient| in r3. */
static u32 bios_div_battle_launchObjectAtPanel(
    u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Launches an object from its current position toward a panel: sets its direction,
 * horizontal velocity, and vertical (arc) velocity. Returns the quotient used for the arc,
 * or 8 when the target is at zero distance. */
u32 launch_object_at_panel(u32 panel_a, u32 panel_b, Rec_launch_object_at_panel_object *object) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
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
    if ((r3 & r3) == 0) {
        goto L_0800F7FA;
    }
    /* 0800F7E2: beq loc_800F7FA */
    /* 0800F7E4: ldrb r4, [r3,#2] */
    r4 = LD8(r3 + 2);
    /* 0800F7E6: cmp r4, #0x93 */
    nz = r4 - 0x93;
    /* 0800F7E8: bne loc_800F7F0 */
    if (COND_NE) {
        goto L_0800F7F0;
    }
    /* 0800F7EA: ldrb r4, [r3,#1] */
    r4 = LD8(r3 + 1);
    /* 0800F7EC: beq loc_800F7FA */
    if (COND_EQ) {
        goto L_0800F7FA;
    }
    /* 0800F7EE: b locret_800F804 */
    goto L_0800F804;
L_0800F7F0:;
    /* 0800F7F0: ldrb r4, [r3,#2] */
    r4 = LD8(r3 + 2);
    /* 0800F7F2: cmp r4, #0x84 */
    nz = r4 - 0x84;
    /* 0800F7F4: bne locret_800F804 */
    if (COND_NE) {
        goto L_0800F804;
    }
    /* 0800F7F6: ldrb r4, [r3,#1] */
    r4 = LD8(r3 + 1);
    /* 0800F7F8: bne locret_800F804 */
    if (COND_NE) {
        goto L_0800F804;
    }
L_0800F7FA:;
    /* 0800F7FA: add r1, #4 */
    r1 = r1 + 4;
    /* 0800F7FC: add r2, #1 */
    r2 = r2 + 1;
    /* 0800F7FE: cmp r2, #8 */
    if ((s32)r2 < (s32)8) {
        goto L_0800F7DE;
    }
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

/* ── battle_getObjectListSlotCode_800F806 ── */
enum {
    OBJECT_LIST_SLOTS = 6 /* entries of the battle object list that are searched */
};

/* Battle state layout as this function uses it: only the object list. */
typedef struct {
    u8 pad_00[oBattleState_BattleObjectList];
    u32 Objects[OBJECT_LIST_SLOTS];
} BattleStateObjectList_battle_getObjectListSlotCode_800F806;

/* Looks up `object` in the first entries of the battle state's object list.
 * Returns the byte at byte_800F828[slot], where slot is the matching index,
 * or the slot count if the object is not in the list. That last entry is 0xFF,
 * the "not found" value. */
u32 battle_object_slot_code(u32 object) {
    BattleStateObjectList_battle_getObjectListSlotCode_800F806 *list =
        (BattleStateObjectList_battle_getObjectListSlotCode_800F806 *)eToolkit.BattleStatePtr;
    u32 slot;

    for (slot = 0; slot < OBJECT_LIST_SLOTS; slot++) {
        if (list->Objects[slot] == object) {
            break;
        }
    }
    return byte_800F828[slot];
}

/* battle_getObjectListSlotCode_800F806(r5 = object) -> r0 */
Next battle_getObjectListSlotCode_800F806(void) {
    R0 = battle_object_slot_code(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_setCollisionFlag8000_800F884 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);
typedef struct {
    u32 collisionData;
    u32 flags2;
} call_object_setFlag2_result;
/* generated wrapper: object_setFlag2 calls its typed function object_setFlag2_update directly (C values, no guest registers) */
static inline call_object_setFlag2_result call_object_setFlag2_battleObject_setCollisionFlag8000_800F884(
    u32 flagsToSet, BattleObject *battleObject) {
    ObjectFlags2Update result = object_setFlag2_update(flagsToSet, battleObject);
    return (call_object_setFlag2_result){(u32)(uintptr_t)result.collisionData, result.flags2};
}

enum {
    COLLISION_FLAGS2_MARKER_BIT = 0x8000 /* bit set in the collision data's "flags 2" word */
};

/* Result of battleObject_setCollisionFlag8000_800F884: the collision data and "flags 2" values left by
 * object_setFlag2 on the call path, or the incoming values on the early-exit paths. */

/* Set the 0x8000 collision flag on an object that has collision data.
 * Does nothing for a null object or an object without a CollisionDataPtr. */
SetCollisionFlagResult set_collision_flag_8000(BattleObject *object, u32 collisionData, u32 flags2) {
    SetCollisionFlagResult unchanged = {collisionData, flags2};

    if (!object || !object->CollisionDataPtr) {
        return unchanged;
    }

    call_object_setFlag2_result flagged =
        call_object_setFlag2_battleObject_setCollisionFlag8000_800F884(COLLISION_FLAGS2_MARKER_BIT, object);
    return (SetCollisionFlagResult){flagged.collisionData, flagged.flags2};
}

/* battleObject_setCollisionFlag8000_800F884(r0 = object) -> r1, r2. r5 ends with its entry value. */
Next battleObject_setCollisionFlag8000_800F884(void) {
    BattleObject *saved_r5 = G(BattleObject, R5);
    SetCollisionFlagResult result = set_collision_flag_8000(G(BattleObject, R0), R1, R2);
    R1 = result.r1;
    R2 = result.r2;
    R5 = (u32)(uintptr_t)saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_setCollisionFlag40000_800F898 ── */
SetCollisionFlagResult set_collision_flag_8000(BattleObject *object, u32 collisionData, u32 flags2);
ObjectFlags2Update object_setFlag2_update(u32 flagsToSet, BattleObject *battleObject);

enum {
    /* "flags 2" bit added on top of the 0x8000 one for objects with collision data */
    EXTRA_COLLISION_FLAG2 = 0x40000
};

/* battleObject_setCollisionFlag40000_800F898 (0800F898, bn6f asm00_2.s:1805)
 *
 * Given a battle object, sets collision flag 8000 on it. If the object has
 * collision data, also sets flag 0x40000. Does nothing if the object is NULL.
 */
void battleObject_setCollisionFlag40000(BattleObject *object, u32 collisionData, u32 flags2) {
    if (object == NULL) {
        return;
    }

    set_collision_flag_8000(object, collisionData, flags2);

    if (object->CollisionDataPtr == NULL) {
        return;
    }

    object_setFlag2_update(EXTRA_COLLISION_FLAG2, object);
}

/* Entry point: r0 = battle object. Outputs: r5 (restored to the caller's value). */
Next battleObject_setCollisionFlag40000_800F898(void) {
    u32 callerR5 = R5;

    battleObject_setCollisionFlag40000(G(BattleObject, R0), R1, R2);
    R5 = callerR5; /* pop {r5}: restore the caller's r5 */
    RETURN_TO_CALLER();
}

/* ── battleObject_setFlag8000AndAllianceFlag2_800F8B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r2;
    BattleObject *r5;
    bool c;
} call_battleObject_setCollisionFlag8000_800F884_result_sub_800F8B0;
/* register form: generated wrapper: battleObject_setCollisionFlag8000_800F884 has no typed C interface yet */
static inline call_battleObject_setCollisionFlag8000_800F884_result_sub_800F8B0
call_battleObject_setCollisionFlag8000_800F884_sub_800F8B0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battleObject_setCollisionFlag8000_800F884);
    return (call_battleObject_setCollisionFlag8000_800F884_result_sub_800F8B0){R1, R2, G(BattleObject, R5),
                                                                               CARRY_FLAG()};
}

typedef struct {
    u32 r1, r2;
} call_object_setFlag2_result_sub_800F8B0;
/* register form: generated wrapper: object_setFlag2 has no typed C interface yet */
static inline call_object_setFlag2_result_sub_800F8B0 call_object_setFlag2_sub_800F8B0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag2);
    return (call_object_setFlag2_result_sub_800F8B0){R1, R2};
}

#define COLLISION_DATA_PTR_OFFSET 0x54
#define ALLIANCE_FLAG_BASE        0x100000u

/* Set collision flag 0x8000 on the target object. If the target then has a
 * non-null pointer at +0x54, also set object flag 0x100000 shifted by the
 * caller object's alliance on it.
 * The target must already be the current object (r5) on entry.
 * Returns caller_object, which becomes the current object again afterwards. */
u32 flag_target_for_alliance(u32 target, Rec_flag_target_for_alliance_caller_object *caller_object) {
    BattleObject *current;

    if (target == 0) {
        return (u32)(uintptr_t)caller_object;
    }

    current = call_battleObject_setCollisionFlag8000_800F884_sub_800F8B0(target).r5;

    if ((u32)(uintptr_t)current->CollisionDataPtr != 0) {
        u8 alliance = caller_object->Alliance;
        call_object_setFlag2_sub_800F8B0(ALLIANCE_FLAG_BASE << alliance, (u32)(uintptr_t)current);
    }

    return (u32)(uintptr_t)caller_object;
}

/* battleObject_setFlag8000AndAllianceFlag2_800F8B0(r0 = target object, r5 = caller object) */
Next battleObject_setFlag8000AndAllianceFlag2_800F8B0(void) {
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
#define BLINK_VISIBLE_FLAG 0x02
#define BLINK_TIMER_BIT    0x02

enum { BLINK_RUNNING = 0, BLINK_FINISHED = 1, BLINK_NOT_REQUESTED = 2 };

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
/* Typed functions of the game functions this part calls. */
u32 get_object_flags2(BattleObject *object);
u32 sprite_palette_of_object(ObjectHeader *object);
SpriteScriptParam get_sprite_script_param(ObjectHeader *header);
void spawn_type87_inherit(u32 extraValue, BattleObject *parent, u32 r1, u32 r2, u32 r3, u32 r4);

/* Object flag bit (ObjectFlags2) that adds SPAWN_ATTR_FLAG_BIT to the spawn attributes. */
#define OBJ_FLAG2_SPAWN_BIT      0x200000u
#define SPAWN_ATTR_FLAG_BIT      0x100u /* bit 8 */
#define SPAWN_ATTR_ANIM_SHIFT    16     /* current animation id in bits 16..23 */
#define SPAWN_ATTR_PALETTE_SHIFT 24     /* sprite palette in bits 24..31 */

/* Build the spawn attribute word for battle object `object`, starting from `attrs`,
 * and spawn the type 4 object 0x87 with it, the object's sprite script parameter
 * and the object's coordinates. */
void spawn_with_object_attrs(u32 attrs, BattleObject *object) {
    if (get_object_flags2(object) & OBJ_FLAG2_SPAWN_BIT) {
        attrs |= SPAWN_ATTR_FLAG_BIT;
    }

    attrs |= object->CurAnim << SPAWN_ATTR_ANIM_SHIFT;
    attrs |= sprite_palette_of_object((ObjectHeader *)object) << SPAWN_ATTR_PALETTE_SHIFT;

    /* The coordinates are read only after the sprite script parameter. */
    u32 scriptParam = get_sprite_script_param((ObjectHeader *)object).scriptParam;
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    return spawn_type87_inherit(scriptParam, object, x, y, z, attrs);
}

void build_spawn_attrs_from_object(u32 attrs, BattleObject *object_addr) {
    spawn_with_object_attrs(attrs, object_addr);
}

/* battle_buildSpawnAttrsFromObject(r0 = attrs, r5 = object); r4, r5 and r7 are restored on return. */
Next battle_buildSpawnAttrsFromObject(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    spawn_with_object_attrs(R0, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_tryGetNextPanelInFacingDirection_800F964 ── */
PanelMoveCheck player_object_moving_to_panel_check(u32 column, u32 row, BattleObject *obj);
u32 object_read_flags(BattleObject *object);
DirOffset direction_lookup(u32 index, u32 src_dir);

typedef struct {
    u32 leftover_y;
    u32 object_out;
    bool z;
    bool n;
} call_playerObjectMovingToPanelValidityRelated_800E618_result;
/* generated wrapper: playerObjectMovingToPanelValidityRelated_800E618 calls its typed function player_object_moving_to_panel_check directly (C values, no guest registers) */
static inline call_playerObjectMovingToPanelValidityRelated_800E618_result
call_playerObjectMovingToPanelValidityRelated_800E618(u32 r0, u32 r1, BattleObject *r5) {
    PanelMoveCheck check = player_object_moving_to_panel_check(r0, r1, r5);
    return (call_playerObjectMovingToPanelValidityRelated_800E618_result){check.row, (u32)(uintptr_t)r5,
                                                                          check.verdict == 0, (s32)(check.verdict) < 0};
}

/* battleObject_tryGetNextPanelInFacingDirection_800F964 (0x0800F964)
 * Finds the panel one step from the object in its facing direction.
 * Returns the panel position if the object can move there, otherwise x = 0.
 * On a blocked step the second word is left as the original leaves it:
 * the blocking flag bit, or the value the move check left behind. */

#define OBJECT_FLAG_BLOCKS_STEP (1u << 12)

PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964 try_get_next_panel_in_facing_direction(
    u32 facing, BattleObject *object, BattleObject *object_addr, u32 caller_saved_a, AIAttackVars *caller_saved_b) {
    PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964 result;

    /* The caller's saved words come back unchanged. */
    result.preserved_a = caller_saved_a;
    result.preserved_b = caller_saved_b;
    /* The object address stays the same unless the move check changes it. */
    result.object_after = (uintptr_t)object_addr;

    /* A blocking object flag stops the step: return 0 and the flag mask. */
    u32 flags = object_read_flags(object_addr);
    if ((flags & OBJECT_FLAG_BLOCKS_STEP) != 0) {
        result.panel_x = 0;
        result.y_or_blocked_word = OBJECT_FLAG_BLOCKS_STEP;
        return result;
    }

    /* One step in the facing direction, depending on the object's alliance.
     * The lookup's dy member is applied to the panel column and dx to the row. */
    DirOffset step_offset = direction_lookup(facing, object->Alliance);
    u32 panel_x = object->PanelX + step_offset.dy;
    u32 panel_y = object->PanelY + step_offset.dx;

    /* If the target panel is not valid (Z set), return 0 and the move check's leftover word. */
    call_playerObjectMovingToPanelValidityRelated_800E618_result validity =
        call_playerObjectMovingToPanelValidityRelated_800E618(panel_x, panel_y, object_addr);
    result.object_after = validity.object_out;
    if (validity.z) {
        result.panel_x = 0;
        result.y_or_blocked_word = validity.leftover_y;
        return result;
    }

    result.panel_x = panel_x;
    result.y_or_blocked_word = panel_y;
    return result;
}

/* battleObject_tryGetNextPanelInFacingDirection_800F964(r0 = facing, r5 = object) -> r0, r1, r5 */
Next battleObject_tryGetNextPanelInFacingDirection_800F964(void) {
    PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964 step =
        try_get_next_panel_in_facing_direction(R0, G(BattleObject, R5), G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R0 = step.panel_x;
    R1 = step.y_or_blocked_word;
    R5 = step.object_after;
    R6 = step.preserved_a;
    R7 = (u32)(uintptr_t)step.preserved_b;
    RETURN_TO_CALLER();
}

/* ── battle_findFirstValidAdjacentPanel_800F998 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_800F998(BattleObject *object) {
    return object_read_flags(object);
}

DirOffset direction_lookup(u32 index, u32 src_dir);
typedef struct {
    u32 dy;
    u32 dx;
} call_dirOffsetFromAlliance_800F9DE_result_sub_800F998;
/* generated wrapper: dirOffsetFromAlliance_800F9DE calls its typed function direction_lookup directly (C values, no guest registers) */
static inline call_dirOffsetFromAlliance_800F9DE_result_sub_800F998 call_dirOffsetFromAlliance_800F9DE_sub_800F998(
    u32 index, u32 src_dir) {
    DirOffset result = direction_lookup(index, src_dir);
    return (call_dirOffsetFromAlliance_800F9DE_result_sub_800F998){result.dy, result.dx};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7;
    bool z, n;
} call_playerObjectMovingToPanelValidityRelated_800E618_result_sub_800F998;
/* register form: generated wrapper: playerObjectMovingToPanelValidityRelated_800E618 has no typed C interface yet */
static inline call_playerObjectMovingToPanelValidityRelated_800E618_result_sub_800F998
call_playerObjectMovingToPanelValidityRelated_800E618_sub_800F998(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(playerObjectMovingToPanelValidityRelated_800E618);
    return (call_playerObjectMovingToPanelValidityRelated_800E618_result_sub_800F998){
        R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* Results of the panel search, in the registers the original leaves them in. */

#define OBJECT_FLAG_SKIP_PANEL_SEARCH (1u << 12) /* object flag: the search is skipped */
#define PANEL_STEP_COUNT              4

/* Tries up to four steps of a direction pattern from (x, y) and returns the first
 * step whose panel is valid for the object. On success r0/r1 hold the new position.
 * If no step is valid, r0 = 0 and r1 = the last y tried. If the object carries the
 * skip flag, r0 = 0 and r1 = the flag bit. r2/r3 are those left by the last call
 * made, or the pattern and table address on the flag path. */
PanelSearchResult_sub_800F998 find_reachable_panel(u32 x, u32 y, u32 pattern_index, BattleObject *object) {
    PanelSearchResult_sub_800F998 out;
    u32 pattern = LD32(A_byte_800FA00 + (pattern_index << 2)); /* 4 direction bytes */

    /* register form: the panel-check wrapper passes r2/r3 through to its results when the
     * panel is not valid, and the wrappers take no r2/r3 arguments, so the guest r2/r3 must
     * already hold the pattern and table address the original sets before the first call. */
    R2 = pattern;
    R3 = A_byte_800FA00;

    u32 object_flags = call_object_getFlag_sub_800F998(object);
    if (object_flags & OBJECT_FLAG_SKIP_PANEL_SEARCH) {
        out.panel_x = 0;
        out.panel_y_or_skip_flag = OBJECT_FLAG_SKIP_PANEL_SEARCH;
        out.r2 = pattern;
        out.r3 = A_byte_800FA00;
        return out;
    }

    u32 px = x, py = y;
    for (u32 step = 0; step < PANEL_STEP_COUNT; step++) {
        u32 direction = (pattern >> (step * 8)) & 0xFF; /* byte 'step' of the pattern */
        u32 alliance = LD8((u32)(uintptr_t)object + oBattleObject_Alliance);

        call_dirOffsetFromAlliance_800F9DE_result_sub_800F998 offset =
            call_dirOffsetFromAlliance_800F9DE_sub_800F998(direction, alliance);
        px = x + offset.dy;
        py = y + offset.dx;

        call_playerObjectMovingToPanelValidityRelated_800E618_result_sub_800F998 check =
            call_playerObjectMovingToPanelValidityRelated_800E618_sub_800F998(px, py, (u32)(uintptr_t)object);
        out.r2 = check.r2;
        out.r3 = check.r3;
        if (!check.z) { /* panel is valid: this step succeeds */
            out.panel_x = px;
            out.panel_y_or_skip_flag = py;
            return out;
        }
    }

    out.panel_x = 0; /* no valid step found */
    out.panel_y_or_skip_flag = py;
    return out;
}

/* battle_findFirstValidAdjacentPanel_800F998(r0 = x, r1 = y, r2 = pattern index, r5 = object) -> r0 r1 r2 r3 */
Next battle_findFirstValidAdjacentPanel_800F998(void) {
    PanelSearchResult_sub_800F998 result = find_reachable_panel(R0, R1, R2, G(BattleObject, R5));
    R0 = result.panel_x;
    R1 = result.panel_y_or_skip_flag;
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
    RETURN_TO_CALLER();
}

/* ── battle_findPanelInAllianceDir ── */
DirOffset direction_lookup(u32 index, u32 src_dir);
Sub8010368Entry lookup_alliance_entry(BattleObject *object);
u32 find_last_matching_panel_x(u32 startX, u32 startY, u32 requiredFlags, u32 forbiddenFlags, u32 xStep);
ColumnScanResult scan_panel_column_battle_scanPanelColumnForMatch(u32 panelX, u32 startY, u32 requiredFlags,
                                                                  u32 forbiddenFlags, u32 rowStep);

/* The panel found, the flags it was matched against and the step the search walked with. */

/* Search for a matching panel from the object's own panel, in a direction taken relative to its
 * alliance. The object's alliance table entry supplies the required and forbidden panel flags.
 * A direction with no row step is searched along the row; otherwise along the column. */
PanelSearchResult_battle_findPanelInAllianceDir find_panel_in_alliance_dir(u32 direction, BattleObject *object) {
    DirOffset offset = direction_lookup(direction, object->Alliance);
    /* the lookup's first value steps along the row (X), its second along the column (Y) */
    u32 columnStep = offset.dy;
    u32 rowStep = offset.dx;
    Sub8010368Entry match = lookup_alliance_entry(object);
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    PanelSearchResult_battle_findPanelInAllianceDir result;

    result.requiredFlags = match.first;
    result.forbiddenFlags = match.second;
    if (rowStep == 0) {
        result.step = columnStep;
        result.column = find_last_matching_panel_x(panelX, panelY, match.first, match.second, columnStep);
        result.row = panelY;
    } else {
        ColumnScanResult found =
            scan_panel_column_battle_scanPanelColumnForMatch(panelX, panelY, match.first, match.second, rowStep);
        result.step = rowStep;
        result.column = found.column;
        result.row = found.row;
    }
    return result;
}

/* Entry point: the direction and the battle object come from the guest registers. */
Next battle_findPanelInAllianceDir(void) {
    PanelSearchResult_battle_findPanelInAllianceDir found = find_panel_in_alliance_dir(R0, G(BattleObject, R5));
    R0 = found.column;
    R1 = found.row;
    R3 = found.forbiddenFlags;
    R4 = found.step;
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

/* Check the D-pad in priority order, then apply inverted controls. */
DirectionInput check_direction_buttons(BattleObject *object, u32 previous_key_mask, u32 object_address) {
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
        result.key_mask_or_table = KEY_LEFT; /* Last direction tested. */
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

SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE spawn_and_init_type3(u32 init_arg0, u32 spawn_arg1,
                                                                            u32 spawn_arg2, u32 spawn_arg3,
                                                                            u32 spawn_arg4, BattleObject *preserved_a,
                                                                            u32 preserved_b);
/* generated wrapper: battle_SpawnAndInitObjectType3_80C4FFE calls its typed function spawn_and_init_type3 directly (C values, no guest registers) */
static inline void call_battle_SpawnAndInitObjectType3_80C4FFE(u32 init_arg0, u32 spawn_arg1, u32 spawn_arg2,
                                                               u32 spawn_arg3, u32 spawn_arg4,
                                                               BattleObject *preserved_a, u32 preserved_b) {
    spawn_and_init_type3(init_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, preserved_a, preserved_b);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_battle_SpawnObjectOnFrontPanel_800FAAC(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

/* register form: generated wrapper: scanFrontPanels_800FAF6 has no typed C interface yet */
static inline call_scanFrontPanels_800FAF6_result_battle_SpawnObjectOnFrontPanel_800FAAC call_scanFrontPanels_800FAF6(
    u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(scanFrontPanels_800FAF6);
    return (call_scanFrontPanels_800FAF6_result_battle_SpawnObjectOnFrontPanel_800FAAC){R0, R1, R2, R3};
}

enum {
    NAVI_STATS_FRONT_SCAN_BYTE = 2 /* which NaviStats byte the front panel scan is given */
};

/* Spawn an object on the panel in front of the owner, then scan the front panels
 * using the owner's alliance stats. The owner is given both as a struct pointer
 * (to read its fields) and as a guest address (to hand to the callees).
 * Returns the four values the front panel scan leaves. */
call_scanFrontPanels_800FAF6_result_battle_SpawnObjectOnFrontPanel_800FAAC
spawn_object_on_front_panel_battle_SpawnObjectOnFrontPanel_800FAAC(u32 first_param, u32 second_param, u32 third_param,
                                                                   u32 fourth_param, const BattleObject *owner,
                                                                   BattleObject *owner_addr) {
    /* Panel position = facing offset + panel X, and panel Y. */
    u32 front_direction = call_object_getFrontDirection(owner_addr);
    u32 spawn_x = front_direction + owner->PanelX;
    u32 spawn_y = owner->PanelY;

    /* Spawn and initialize the object. The owner stays the current object afterwards. */
    call_battle_SpawnAndInitObjectType3_80C4FFE(spawn_x, spawn_y, third_param, fourth_param, first_param, owner_addr,
                                                second_param);

    /* Scan the front panels with the stats byte of the owner's side. */
    u32 stats_byte =
        call_GetBattleNaviStatsByte_battle_SpawnObjectOnFrontPanel_800FAAC(owner->Alliance, NAVI_STATS_FRONT_SCAN_BYTE);
    return call_scanFrontPanels_800FAF6(spawn_x, spawn_y, stats_byte, (uintptr_t)owner_addr);
}

/* Entry point. The original saves r4, r6 and r7 on entry and restores them on return,
 * so the wrappers' writes to these registers are undone here. Read the entry values
 * before the typed call. */
Next battle_SpawnObjectOnFrontPanel_800FAAC(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    call_scanFrontPanels_800FAF6_result_battle_SpawnObjectOnFrontPanel_800FAAC res =
        spawn_object_on_front_panel_battle_SpawnObjectOnFrontPanel_800FAAC(R0, R1, R2, R3, G(BattleObject, R5),
                                                                           G(BattleObject, R5));
    R0 = res.first, R1 = res.second, R2 = res.third, R3 = res.fourth, R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_snapshotPlayerHP_800FAE0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_battle_snapshotPlayerHP_800FAE0(u32 alliance) {
    return find_player_actor(alliance).actor;
}

/* Copy the player's current HP into the battle state's snapshot slot.
 * Returns preserved_value unchanged (the caller's value is kept for the adapter). */
u32 snapshot_player_hp(u32 preserved_value) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 alliance = battle_state->PlayerSide;
    BattleObject *player = call_battle_findPlayer_battle_snapshotPlayerHP_800FAE0(alliance);

    if (player != NULL) {
        u16 hp = player->HP;
        battle_state->PlayerHPSnapshot = hp;
    }
    return preserved_value;
}

/* battle_snapshotPlayerHP_800FAE0: the preserved value passes through unchanged;
 * the player lookup's results are not set here. */
Next battle_snapshotPlayerHP_800FAE0(void) {
    R4 = snapshot_player_hp(R4);
    RETURN_TO_CALLER();
}

/* ── scanFrontPanels_800FAF6 ── */
/*
 * scanFrontPanels_800FAF6 - forward panel scan for a battle object.
 *
 * Reads the direction the object is facing, then walks one panel at a time
 * from the given position in that direction, counting the panels it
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

FrontDirection front_direction_of(BattleObject *obj);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);

typedef struct {
    u32 table_byte;  /* battlePanelScanTable_80209CC[index] */
    u32 index;       /* column * FRONT_SCAN_COLUMN_STRIDE + steps */
    u32 index_add_a; /* the two operands of that sum, so the adapter */
    u32 index_add_b; /* can set the flags from it */
} front_scan_result;

static front_scan_result scan_front_panels(u32 x, u32 y, u32 column, BattleObject *object) {
    front_scan_result out;
    u32 facing_step = front_direction_of(object).facing_multiplier;
    s32 steps = 0;

    for (;;) {
        u32 panel = find_panel_parameters(x, y).flags;
        if (panel == 0) {
            break; /* walked off the field */
        }

        u32 alliance = object->Alliance;
        u32 stop_mask = byte_800FB4C[alliance];
        if (panel & stop_mask) {
            break; /* a panel type reserved against this alliance blocks the way */
        }

        steps++;
        x += facing_step;
    }

    if (steps > FRONT_SCAN_MAX_STEPS) {
        steps = FRONT_SCAN_MAX_STEPS;
    }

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

typedef struct {
    u32 r0, r3;
} call_GetAIData_Unk_44_Flag_result;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result call_GetAIData_Unk_44_Flag(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result){R0, R3};
}

typedef struct {
    u32 r0, r3, r4;
    BattleObject *r5;
    u32 r6, r7;
} call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54;
/* register form: generated wrapper: getBattleObjectStateInfo_800EDD0 has no typed C interface yet */
static inline call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54
call_getBattleObjectStateInfo_800EDD0_playerAI_tryExecuteAttackChip_800FB54(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getBattleObjectStateInfo_800EDD0);
    return (call_getBattleObjectStateInfo_800EDD0_result_playerAI_tryExecuteAttackChip_800FB54){
        R0, R3, R4, G(BattleObject, R5), R6, R7};
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54_result *
call_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54(u32 which_chip) {
    return G(Rec_getChip8021DA8_playerAI_tryExecuteAttackChip_800FB54_result,
             chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct {
    u32 r0, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_dispatchBPwrAtkHandler_result;
/* register form: generated wrapper: battle_dispatchBPwrAtkHandler has no typed C interface yet */
static inline call_battle_dispatchBPwrAtkHandler_result call_battle_dispatchBPwrAtkHandler(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_dispatchBPwrAtkHandler);
    return (call_battle_dispatchBPwrAtkHandler_result){R0, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: object_setAttack2 has no typed C interface yet */
static inline void call_object_setAttack2_playerAI_tryExecuteAttackChip_800FB54(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack2);
}

typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerAI_tryExecuteAttackChip_800FB54;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerAI_tryExecuteAttackChip_800FB54
call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerAI_tryExecuteAttackChip_800FB54(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_playerAI_tryExecuteAttackChip_800FB54){R0, R6};
}

typedef struct {
    u32 r0, r4, r5, r6, r7;
} call_battle_beastPwrAtkHitEnemies_result;
/* register form: generated wrapper: battle_beastPwrAtkHitEnemies has no typed C interface yet */
static inline call_battle_beastPwrAtkHitEnemies_result call_battle_beastPwrAtkHitEnemies(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_beastPwrAtkHitEnemies);
    return (call_battle_beastPwrAtkHitEnemies_result){R0, R4, R5, R6, R7};
}

typedef struct {
    u32 r0, r3, r5, r6, r7, r8, r9, r10, r11, r12;
} call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54;
/* register form: generated wrapper: useChipRelated_80127C0 has no typed C interface yet */
static inline call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54
call_useChipRelated_80127C0_playerAI_tryExecuteAttackChip_800FB54(u32 r0, u32 r4, BattleObject *r5, u32 r7, u32 r8,
                                                                  u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(useChipRelated_80127C0);
    return (call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54){R0, R3, R5,  R6,  R7,
                                                                                      R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: ClearAIData_Unk_44_Flag has no typed C interface yet */
static inline void call_ClearAIData_Unk_44_Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIData_Unk_44_Flag);
}

/* Values the adapter writes back. r4 and r7 are restored from the caller's values, because the
 * original pops them from the stack on every path. */

/* Navi stat byte (offset 0x2C) of a battle object. */
static u32 navi_stat_of(BattleObject *obj) {
    return call_GetBattleNaviStatsByte_AllianceFromBattleObject_playerAI_tryExecuteAttackChip_800FB54(0x2C, obj).r0;
}

/* Attack IDs that skip the power-attack dispatcher and run the chip routine with r0 = 1. */
static bool attack_id_routes_to_chip(u32 attack_id) {
    return attack_id == 0x0D || attack_id == 0x1F || attack_id == 0x20 || attack_id == 0x29 || attack_id == 0x2D ||
           attack_id == 0x05;
}

/* Runs the selected chip, or a power attack, while A is pressed or held. */
AttackChipResult try_execute_attack_chip(BattleObject *battle_obj, u32 caller_r2, u32 caller_r4, u32 caller_r7,
                                         u32 caller_r8, u32 caller_r9, u32 caller_r11, u32 caller_r12) {
    AttackChipResult out;
    BattleObject *obj = battle_obj;
    AIAttackVars *attack_vars = G(AIAttackVars, (uintptr_t)obj->AIDataPtr + oAIData_AttackVars);
    u32 input_bits;
    u32 chip_arg = 0; /* r0 handed to the chip routine */
    bool run_chip_routine = true;

    /* Defaults for the early outs; the normal exit overwrites them. */
    out.chip_id = 0xFFFF;
    out.damage = 0x1000;
    out.attack_boost = caller_r2;
    out.restored_r4 = caller_r4;
    out.restored_r7 = caller_r7;

    /* Flag 0x1000 set: nothing to do. */
    if (call_object_getFlag_playerAI_tryExecuteAttackChip_800FB54((u32)(uintptr_t)obj) & 0x1000) {
        return out;
    }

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
            if (dispatch_result == 0x52 || (dispatch_result == 0x41 && navi_stat_of(obj) == 0xF)) {
                attack_vars->PwrAtkState = 1;
            }
            run_chip_routine = false;
        }
    }

    if (run_chip_routine) {
        call_useChipRelated_80127C0_result_playerAI_tryExecuteAttackChip_800FB54 chip =
            call_useChipRelated_80127C0_playerAI_tryExecuteAttackChip_800FB54(
                chip_arg, input_bits, obj, (u32)(uintptr_t)attack_vars, caller_r8, caller_r9, caller_r11, caller_r12);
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
    R4 = res.restored_r4;
    R7 = res.restored_r7;
    RETURN_TO_CALLER();
}

/* ── ai_tryUseChipAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7;
} call_getBattleObjectStateInfo_800EDD0_result;
/* register form: generated wrapper: getBattleObjectStateInfo_800EDD0 has no typed C interface yet */
static inline call_getBattleObjectStateInfo_800EDD0_result call_getBattleObjectStateInfo_800EDD0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getBattleObjectStateInfo_800EDD0);
    return (call_getBattleObjectStateInfo_800EDD0_result){R0, R2, R3, R4, G(BattleObject, R5), R6, R7};
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_ai_tryUseChipAttack_calc_chip *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_ai_tryUseChipAttack_calc_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct {
    u32 r0, r2, r3;
    BattleObject *r5;
    u32 r6;
    AIAttackVars *r7;
    u32 r8, r9, r10, r11, r12;
} call_useChipRelated_80127C0_result;
/* register form: generated wrapper: useChipRelated_80127C0 has no typed C interface yet */
static inline call_useChipRelated_80127C0_result call_useChipRelated_80127C0(u32 r0, u32 r4, BattleObject *r5, u32 r7,
                                                                             u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(useChipRelated_80127C0);
    return (call_useChipRelated_80127C0_result){R0,  R2,  R3, G(BattleObject, R5), R6, G(AIAttackVars, R7), R8, R9,
                                                R10, R11, R12};
}

void start_attack2(u32 action, u32 object);
/* generated wrapper: object_setAttack2 calls its typed function start_attack2 directly (C values, no guest registers) */
static inline void call_object_setAttack2(u32 action, u32 object) {
    start_attack2(action, object);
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
    u32 r0;           /* chip ID, 0xFFFF, or useChipRelated sentinel result */
    u32 r4;           /* preserved */
    BattleObject *r5; /* updated by state-info / chip-use calls */
    AIState *r6;      /* preserved */
    AIAttackVars *r7; /* preserved */
    u32 r8;
    u32 r9;
    u32 r10; /* preserved (not modified by called functions) */
    u32 r11;
    u32 r12;
};

/*
 * Offset of the AI-attack-variables block within the battle object's
 * AI data pointer (the assembly adds 0xA0 after loading the pointer).
 */
#define AI_ATTACK_VARS_OFFSET 0xA0

static struct ai_chip_attack_result ai_tryUseChipAttack_calc(u32 r4, BattleObject *r5, AIState *r6, AIAttackVars *r7,
                                                             u32 r8, u32 r9, u32 r10, u32 r11, u32 r12) {
    /* Default failure: state 0xFFFF means "no usable chip". */
    struct ai_chip_attack_result out;
    out.r0 = 0xFFFF;
    out.r4 = r4;
    out.r6 = r6;
    out.r7 = r7;
    out.r10 = r10;
    out.r8 = r8;
    out.r9 = r9;
    out.r11 = r11;
    out.r12 = r12;
    out.r5 = r5;

    /* Retrieve the battle object's current state and related registers. */
    call_getBattleObjectStateInfo_800EDD0_result state = call_getBattleObjectStateInfo_800EDD0((uintptr_t)r5, 0);
    out.r5 = state.r5;
    u32 state_val = state.r0;

    /* 0xFFFF = no valid state; 0x52/0x53 = special non-attack states. */
    if (state_val == 0xFFFF || state_val == 0x52 || state_val == 0x53) {
        return out;
    }

    /* Fetch chip data and reject if the "not-usable" flag bit (bit 0 of
     * byte at offset 9) is set. */
    Rec_ai_tryUseChipAttack_calc_chip *chip = call_getChip8021DA8(state_val);
    if (chip->unk_09 & 1) {
        return out;
    }

    /* Locate the AI attack-variables block via the object's AI data pointer. */
    u32 ai_vars = (uintptr_t)state.r5->AIDataPtr + AI_ATTACK_VARS_OFFSET;

    /* Attempt to use the chip (r0 = 0 signals "first try"). */
    call_useChipRelated_80127C0_result use =
        call_useChipRelated_80127C0(0, state.r4, state.r5, ai_vars, r8, r9, r11, r12);

    /* The chip-use call leaves its modified registers as the new outputs. */
    out.r5 = use.r5;
    out.r8 = use.r8;
    out.r9 = use.r9;
    out.r11 = use.r11;
    out.r12 = use.r12;

    /* If useChipRelated returned the failure sentinel, give up. */
    if (use.r0 == A_byte_800FCD5) {
        return out;
    }

    /* Chip accepted: configure the attack and mark it active. */
    call_object_setAttack2(use.r0, (uintptr_t)use.r5);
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

/* battle_drawCardToHand_800FC7C: 0800FC7C-0800FC9E THUMB, bn6f asm00_2.s:2352
 * Draws the next card into the object's alliance's battle hand, if the hand
 * has room and the next slot is not empty. */

enum { BATTLE_HAND_CAPACITY = 5, BATTLE_HAND_EMPTY_SLOT = 0xFFFF };

/* Battle hand, layout as this function uses it: a drawn-card count, then the card slots. */
typedef struct {
    u8 Count;
    u8 pad_01[1];
    u16 Slots[BATTLE_HAND_CAPACITY];
} BattleHandRecord;

typedef struct {
    u32 empty_marker; /* the empty-slot value, or unchanged when the hand is full */
    BattleHandRecord *hand;
    u32 compare_left; /* operands of the last comparison, for the flags */
    u32 compare_right;
} CardDrawResult;

static CardDrawResult draw_card_to_hand(BattleObject *object, u32 empty_marker) {
    CardDrawResult result;
    struct BattleHandAddr found = get_battle_hand_addr_getBattleHandAddr_8010018(object->Alliance);
    BattleHandRecord *hand = (BattleHandRecord *)found.entry_address;
    u32 count = hand->Count;

    result.hand = hand;

    /* Full hand: nothing is drawn. */
    if (count >= BATTLE_HAND_CAPACITY) {
        result.empty_marker = empty_marker;
        result.compare_left = count;
        result.compare_right = BATTLE_HAND_CAPACITY;
        return result;
    }

    u32 card = hand->Slots[count];
    result.empty_marker = BATTLE_HAND_EMPTY_SLOT;

    /* Empty slot: nothing to draw. */
    if (card == BATTLE_HAND_EMPTY_SLOT) {
        result.compare_left = card;
        result.compare_right = BATTLE_HAND_EMPTY_SLOT;
        return result;
    }

    /* Draw: one more card in the hand. */
    hand->Count = count + 1;
    result.compare_left = count;
    result.compare_right = BATTLE_HAND_CAPACITY;
    return result;
}

/* Thin adapter. */
Next battle_drawCardToHand_800FC7C(void) {
    CardDrawResult result = draw_card_to_hand(G(BattleObject, R5), R2);
    R2 = result.empty_marker;
    R3 = (u32)(uintptr_t)result.hand;
    SET_FLAGS_CMP(result.compare_left, result.compare_right);
    RETURN_TO_CALLER();
}

/* ── chip_class_lookup_800FC9E ── */
enum { CHIP_CLASS_TABLE_FLAG = 8 };

static const u8 *const chip_code_table = (const u8 *)(uintptr_t)A_byte_800FCBC;
static const u8 *const chip_class_table = (const u8 *)(uintptr_t)A_byte_800FCD5;

/* Class zero uses the chip code. Other classes index the second ROM table
 * directly, with no bounds check on reads beyond the table. */
u32 chip_class_lookup(u32 class, u32 code, u32 *flag_out) {
    if (class == 0) {
        *flag_out = 0;
        return chip_code_table[code];
    } else {
        *flag_out = CHIP_CLASS_TABLE_FLAG;
        return chip_class_table[class];
    }
}

/* chip_class_lookup_800FC9E(r0 = class, r1 = code) -> r1 = table flag, r2 = class byte */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800FCE4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0800FCE6: mov r1, #0x2c */
    r1 = 0x2C;
    /* 0800FCE8: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        LR = (u32)0x800FCEC | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x800FCEC);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800FCEC);
    }
    /* 0800FCEC: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0800FCEE: mov r1, #0x29 */
    r1 = 0x29;
    /* 0800FCF0: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        LR = (u32)0x800FCF4 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x800FCF4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800FCF4);
    }
    /* 0800FCF4: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 0800FCF6: bl chip_class_lookup_800FC9E */
    {
        R1 = r1;
        LR = (u32)0x800FCFA | 1u;
        CALL_LEAF(chip_class_lookup_800FC9E, 0x800FCFA);
        lr = LR;
        RET_ASSERT(0x800FCFA);
    }
    /* 0800FCFA: pop {pc} */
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

/* Look up a base value by index and scale it by the multiplier for the
 * battle object's Param1. Also hands back Param1, which callers read. */
MulTableResult mul_table_lookup(u32 index, BattleObject *object) {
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
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
BattleEmotion forward_battle_emotion(u32 alliance);
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);

/* battle_aiActorKind_getBeastOutCostBase_800FD0A: 0800FD0A-0800FD44 THUMB, bn6f asm00_2.s:2437 Returns
 * the beast-out cost base for a battle object: 4 if the emotion check reports beast-out, else 1 for a
 * flagged actor of type 2, else a per-version table value. The result is scaled by a per-navi stat
 * byte. */

enum {
    BEAST_OUT_STAT_INDEX = 0x29, /* stat byte queried for the navi */
    EMOTION_BEAST_OUT = 2,       /* emotion result that forces the base cost */
    BEAST_OUT_BASE_COST = 4,     /* base cost while the emotion is beast-out */
    ACTOR_TYPE_FLAG_CHECKED = 2, /* actor type whose AI data flag is consulted */
    AI_UNK48_FLAG_BIT = 0x200    /* flag bit in the AI data unk 0x48 word */
};

BeastOutCost beast_out_cost_base(BattleObject *battleObj) {
    AIData *aiData = battleObj->AIDataPtr;

    u32 statValue = get_alliance_navi_stats_byte(battleObj, BEAST_OUT_STAT_INDEX);
    u32 costScale = byte_80212BB[statValue];

    BattleEmotion emotion = forward_battle_emotion(battleObj->Alliance);

    u32 baseCost;
    u32 costSource; /* handed back with the cost: what the deciding path last looked up */

    if (emotion.emotion == EMOTION_BEAST_OUT) {
        baseCost = BEAST_OUT_BASE_COST;
        costSource = emotion.transformation;
    } else if (aiData->ActorType == ACTOR_TYPE_FLAG_CHECKED &&
               (read_ai_data_flags_GetAIDataUnk0x48Flag(battleObj).flags & AI_UNK48_FLAG_BIT) != 0) {
        baseCost = 1;
        costSource = AI_UNK48_FLAG_BIT;
    } else {
        baseCost = byte_800FD5C[aiData->Version_16];
        costSource = A_byte_800FD5C;
    }

    return (BeastOutCost){.cost = baseCost * costScale, costSource};
}

Next battle_aiActorKind_getBeastOutCostBase_800FD0A(void) {
    BeastOutCost res = beast_out_cost_base(G(BattleObject, R5));
    R0 = res.cost;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── battle_getNaviStat29TableValue_800FD44 ── */
/*
 * battle_getNaviStat29TableValue_800FD44: Proposed name: battle_getSideMappedNaviStat_800FD44. Reads a NaviStats byte for the battle
 * object's own side and maps it through a small lookup table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800FD44-0800FD64 THUMB, bn6f asm00_2.s:2517). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800FD44_typed) */
static Next L_battle_getNaviStat29TableValue_800FD44(void) {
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
    /* 0800FD44: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0800FD46: mov r1, #0x29 */
    r1 = 0x29;
    /* 0800FD48: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        LR = (u32)0x800FD4C | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x800FD4C);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800FD4C);
    }
    /* 0800FD4C: ldr r1, off_800FEE8 // =byte_80212BB */
    r1 = A_byte_80212BB;
    /* 0800FD4E: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 0800FD50: mov r1, #1 */
    r1 = 1;
    /* 0800FD52: mul r0, r1 */
    r0 = r0 * r1;
    /* 0800FD54: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_800FD44_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_getNaviStat29TableValue_800FD44);
    LR = return_address;
}

/*
 * battle_getNaviStat29TableValue_800FD44(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_getNaviStat29TableValue_800FD44(void) {
    sub_800FD44_typed(R5);
    return DONE;
}

/* ── battle_getSignedPairByNaviStat29_800FD64 ── */
/*
 * battle_getSignedPairByNaviStat29_800FD64: Proposed name: battle_loadSideSignedOffsetPair_800FD64. Looks up a pair of signed offset values
 * from a table, indexed by a NaviStats value for the side in the current battle state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800FD64-0800FDA0 THUMB, bn6f asm00_2.s:2538). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800FD64_typed) */
static Next L_battle_getSignedPairByNaviStat29_800FD64(void) {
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
    /* 0800FD64: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R10) LR = (u32)0x800FD72 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte, 0x800FD72);
        SYNC_CHECK(0x800FD72, R2, R10);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800FD72);
    }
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
static void sub_800FD64_typed(void) {
    u32 return_address = LR;
    run(L_battle_getSignedPairByNaviStat29_800FD64);
    LR = return_address;
}

/*
 * battle_getSignedPairByNaviStat29_800FD64() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_getSignedPairByNaviStat29_800FD64(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800FDA0: push {r5, lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 0800FDA2: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 0800FDA4: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        SYNC_SNAP(R5) LR = (u32)0x800FDA8 | 1u;
        CALL_LEAF(battle_findPlayer, 0x800FDA8);
        SYNC_CHECK(0x800FDA8, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x800FDA8);
    }
    /* 0800FDA8: add r5, r0, #0 */
    r5 = ADDS(r0, 0);
    nz = r5;
    /* 0800FDAA: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 0800FDAC: beq loc_800FDB4 */
    if (COND_EQ) {
        goto L_0800FDB4;
    }
    /* 0800FDAE: mov r0, #4 */
    r0 = 4;
    /* 0800FDB0: bl SetAIData_Unk_44_Flag */
    {
        R0 = r0;
        R5 = r5;
        LR = (u32)0x800FDB4 | 1u;
        CALL_LEAF(SetAIData_Unk_44_Flag, 0x800FDB4);
        lr = LR;
        RET_ASSERT(0x800FDB4);
    }
L_0800FDB4:;
    /* 0800FDB4: pop {r5, pc} */
    {
        u32 a = SP;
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
typedef struct {
    u32 first, second, third, fourth;
    bool c, v;
} call_object_setCounterTime_result;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result call_object_setCounterTime(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result){R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Default counter time, in frames, given to an object when its counter is reset. */
enum { DEFAULT_COUNTER_TIME_FRAMES = 0x10 };

/* object_setDefaultCounterTime: sets an object's counter to the default time.
 * The callee's results and flags are left as the wrapper call leaves them. */
DefaultCounterResult set_object_default_counter_time(BattleObject *object) {
    call_object_setCounterTime_result set =
        call_object_setCounterTime(DEFAULT_COUNTER_TIME_FRAMES, (u32)(uintptr_t)object);
    return (DefaultCounterResult){set.first, set.second, set.third, set.fourth};
}

/* object_setDefaultCounterTime(r5 = object) -> r0..r3, c, v as left by object_setCounterTime */
Next object_setDefaultCounterTime(void) {
    set_object_default_counter_time(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── setChipsForPlayerObjects_800FDC0 ── */
void set_chips_for_player_object(BattleObject *object);

enum {
    ALIVE_PLAYER_ACTOR_SLOTS = 8,
    ACTOR_TYPE_WITH_CHIPS = 2,
};

/* Set up the chips of every alive player actor whose AI data marks it as actor type 2. */
static void set_chips_for_player_objects(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    /* The slots are object pointers, one word each, starting at AlivePlayerActors. */
    BattleObject **actors = (BattleObject **)battle_state->AlivePlayerActors;

    for (s32 i = 0; i < ALIVE_PLAYER_ACTOR_SLOTS; i++) {
        BattleObject *object = actors[i];
        if (object == NULL) {
            continue;
        }

        AIData *ai_data = object->AIDataPtr;
        if (ai_data == NULL) {
            continue;
        }

        if (ai_data->ActorType == ACTOR_TYPE_WITH_CHIPS) {
            set_chips_for_player_object(object);
        }
    }
}

/* setChipsForPlayerObjects_800FDC0(r10 = toolkit); r4, r5, r6 are preserved */
Next setChipsForPlayerObjects_800FDC0(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    set_chips_for_player_objects();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── setChipsForPlayerObject_800FDEA ── */
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);

enum { CHIP_LIST_END = 0xFFFF };

/* One battle hand slot, layout as this function uses it: the position of the
 * first remaining chip, then the chip IDs ending in CHIP_LIST_END. */
typedef struct {
    u8 FirstIndex;
    u8 pad_01[1];
    u16 Chips[];
} BattleHandSlot;

/* Record the remaining chip count and first chip in the player's hand. */
void set_chips_for_player_object(BattleObject *object) {
    BattleHandSlot *handAddress =
        ((BattleHandSlot *)get_battle_hand_addr_getBattleHandAddr_8010018(object->Alliance).entry_address);

    /* The hand lookup returns its address only as a number. */
    const BattleHandSlot *hand = handAddress;
    const u16 *remaining = &hand->Chips[hand->FirstIndex];
    u16 firstChip = remaining[0];

    u32 chipCount = 0;
    while (remaining[chipCount] != CHIP_LIST_END) {
        chipCount++;
    }

    object->ChipsHeld = chipCount;
    object->Chip = firstChip;
}

Next setChipsForPlayerObject_800FDEA(void) {
    set_chips_for_player_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiGetVersionedTableEntry_800FE12 ── */
/* Versioned AI table lookup.
 * Reads the AI data block from the battle object. Version 4 uses the
 * difficulty tier to scale the table's entry 4. Other versions index the
 * table by the version itself. */

enum {
    AI_VERSION_TIER_SCALED = 4, /* AI version whose value grows with the difficulty tier */
    TIER_SCALED_ENTRY = 4       /* table entry that the tier multiplies */
};

TableEntryResult lookup_versioned_table_entry(u16 *table, BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 version = ai_data->Version_16;
    /* The exported signature takes the table's address as a number, as its callers
     * pass it, so it still has to be turned into a pointer here. */
    const u16 *entries = table;
    u32 value;
    u32 lookup_key; /* byte offset of the entry, or the difficulty tier that scaled it */

    if (version != AI_VERSION_TIER_SCALED) {
        value = entries[version];
        lookup_key = version * sizeof(u16);
    } else {
        u32 tier = ai_data->AiDifficultyTier;
        value = entries[TIER_SCALED_ENTRY] * tier;
        lookup_key = tier;
    }

    /* the value, the AI data block's address, then the lookup key */
    return (TableEntryResult){value, (uintptr_t)ai_data, lookup_key};
}

Next battle_aiGetVersionedTableEntry_800FE12(void) {
    TableEntryResult res = lookup_versioned_table_entry(G(u16, R0), G(BattleObject, R5));
    R0 = res.table_entry;
    R1 = res.ai_data_address;
    RETURN_TO_CALLER();
}

/* ── ai_getTableByteByDifficultyTier_800FE28 ── */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty);

/* The table byte for the tier, plus everything the tier lookup reported. */

/* Picks the entry of a per-tier byte table that matches the enemy AI's difficulty tier. */
AiTierByte look_up_ai_tier_byte(const u8 *valuesByTier, BattleObject *enemy, u32 incomingDifficulty) {
    AiTierByte result;
    result.lookup = get_ai_difficulty_tier(enemy, incomingDifficulty);
    result.value = valuesByTier[result.lookup.tier];
    return result;
}

/* The same lookup for callers that only want the byte; the lookup's difficulty value is not used. */
u32 read_ai_tier_byte(const u8 *valuesByTier, BattleObject *tier_source) {
    /* the callers hand over the enemy object as its address */
    return look_up_ai_tier_byte(valuesByTier, tier_source, 0).value;
}

/* ai_getTableByteByDifficultyTier_800FE28(r0 = per-tier byte table, r5 = enemy object) -> r0 = table
 * byte, r1 = table. */
Next ai_getTableByteByDifficultyTier_800FE28(void) {
    u32 table = R0;
    AiTierByte result = look_up_ai_tier_byte(G(u8, table), G(BattleObject, R5), R2);
    R0 = result.value;
    R1 = table;
    RETURN_TO_CALLER();
}

/* ── battle_getAiDifficultyTier_800FE36 ── */
/* Keep the final comparison operands so the adapter can restore the flags. */

#define AI_DATA_VERSION_REQUIRED 4
#define AI_TIER_LOW_MAX          3
#define AI_TIER_MID_MAX          6
#define AI_TIER_HIGH             2

/* Only version 4 uses difficulty tiers. Other versions return the version
 * byte and leave the incoming difficulty value unchanged. */
AiTierResult get_ai_difficulty_tier(BattleObject *battleObject, u32 incomingDifficulty) {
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
    RETURN_TO_CALLER();
}

/* ── countActiveNaviBonuses_800FE52 ── */
/* NaviStats offsets checked for a bonus, numbered in the order they are checked. */
enum {
    NAVI_BONUS_1_STAT = 0x31, /* counts only when equal to 1 */
    NAVI_BONUS_2_STAT = 0x13,
    NAVI_BONUS_3_STAT = 0x14,
    NAVI_BONUS_4_STAT = 0x16,
    NAVI_BONUS_5_STAT = 0x54, /* halfword stat */
    NAVI_BONUS_6_STAT = 0x24,
    NAVI_BONUS_7_STAT = 0x18,
    NAVI_BONUS_8_STAT = 0x19,
    NAVI_BONUS_9_STAT = 0x1A,
    NAVI_BONUS_10_STAT = 0x63
};

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
/* generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject calls its typed function get_alliance_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_battle_navi_stats_byte(BattleObject *r5_arg, u32 offset) {
    return get_alliance_navi_stats_byte(r5_arg, offset);
}

u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);
/* generated wrapper: GetBattleNaviStatsHword_AllianceFromBattleObject calls its typed function navi_stats_hword_for_object directly (C values, no guest registers) */
static inline u32 call_battle_navi_stats_hword(BattleObject *r5_arg, u32 offset) {
    return navi_stats_hword_for_object(r5_arg, offset);
}

/* Counts how many Navi bonus stats are active for the battle object's alliance.
 * The first stat counts only when equal to 1; the rest count when non-zero. */
u32 count_active_navi_bonuses(BattleObject *battle_object) {
    u32 count = 0;

    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_1_STAT) == 1) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_2_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_3_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_4_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_hword(battle_object, NAVI_BONUS_5_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_6_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_7_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_8_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_9_STAT) != 0) {
        count++;
    }
    if (call_battle_navi_stats_byte(battle_object, NAVI_BONUS_10_STAT) != 0) {
        count++;
    }

    return count;
}

Next countActiveNaviBonuses_800FE52(void) {
    R0 = count_active_navi_bonuses(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initAIData_800FEEC ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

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

enum {
    /* NaviStats byte offsets */
    NAVI_STAT_TABLE_SELECT = 0x2C, /* non-zero: AI data comes from that table row */
    NAVI_STAT_BONUS_MODE = 0x44,   /* navi bonus index, read only in the bonus battle mode */
    NAVI_STAT_B_BUTTON = 0x04,
    NAVI_STAT_BEAST_ARG = 0x05, /* held power-attack id */
    NAVI_STAT_A_POWER_ATTACK = 0x39,
    NAVI_STAT_B_LEFT_ABILITY = 0x07,

    BATTLE_MODE_BONUS = 9,
    AI_UNSET = 0xFF
};

/* Fill the AI data from the live navi stats of the object's side. */
static void ai_init_from_navi_stats(BattleObject *battleObject, AIData *aiData) {
    u8 naviBonusIndex = AI_UNSET;
    if (call_GetBattleMode_battleObject_initAIData_800FEEC() == BATTLE_MODE_BONUS) {
        naviBonusIndex = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_BONUS_MODE);
    }
    aiData->NaviBonusIndex = naviBonusIndex;

    aiData->BButton = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_B_BUTTON);

    call_ai_setBeastOutPwrAtk_800FFAA(get_alliance_navi_stats_byte(battleObject, NAVI_STAT_BEAST_ARG), aiData);

    aiData->APwrAtk = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_A_POWER_ATTACK);
    aiData->BLeftAbility = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_B_LEFT_ABILITY);
    aiData->BeastOutAPwrAtk = AI_UNSET;
}

/* Fill the AI data from one row of the ROM template table. */
static void ai_init_from_table_row(Rec_ai_init_from_table_row_row *row, AIData *aiData) {
    aiData->NaviBonusIndex = row->unk_00;
    aiData->APwrAtk = row->unk_01;
    aiData->BButton = row->unk_02;
    call_ai_setBeastOutPwrAtk_800FFAA(row->unk_03, aiData);
    aiData->BLeftAbility = row->unk_04;
    aiData->BeastOutAPwrAtk = row->unk_05;
}

/* Initialise the AI data block of one battle object.
 * entryR4 is the caller's value, which the original saves and restores, so it is returned unchanged. */
u32 battleObject_initAIData(BattleObject *battleObject, u32 entryR4) {
    AIData *aiData = battleObject->AIDataPtr;
    u32 tableIndex = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_TABLE_SELECT);

    if (tableIndex != 0) {
        ai_init_from_table_row(&battleAiDataTable_8020354[tableIndex], aiData);
    } else {
        ai_init_from_navi_stats(battleObject, aiData);
    }

    return entryR4;
}

/* battleObject_initAIData_800FEEC(r5 = battle object, r4 = caller's r4) -> r4 */
Next battleObject_initAIData_800FEEC(void) {
    R4 = battleObject_initAIData(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── ai_refreshNaviAiDataFromStats_800FF5E ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 get_battle_mode(void);
void set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(u32 new_pwr, AIData *ai);

enum {
    /* offsets of the stats read from the alliance's navi stats */
    STAT_B_BUTTON = 0x04,
    STAT_POWER_ATTACK = 0x05,
    STAT_B_LEFT_ABILITY = 0x07,
    STAT_SELF_MANAGED_AI = 0x2C,
    STAT_A_POWER_ATTACK = 0x39,
    STAT_NAVI_BONUS_INDEX = 0x44,

    BATTLE_MODE_WITH_NAVI_BONUS = 9,
    NO_NAVI_BONUS = 0xFF,
    NO_BEAST_OUT_A_POWER_ATTACK = 0xFF
};

/* (Re)fill the AI data block of the navi that owns battle_object from its alliance's navi
 * stats table: navi bonus index, the B-button ability, the attack powers and the BeastOut
 * attack.  A set self-managed stat means the navi manages its own AI data and is left untouched. */
void refresh_ai_data(BattleObject *battle_object) {
    AIData *ai = battle_object->AIDataPtr;

    if (get_alliance_navi_stats_byte(battle_object, STAT_SELF_MANAGED_AI) != 0) {
        return; /* this navi manages its AI data itself, leave it alone */
    }

    u8 bonus_index;
    if (get_battle_mode() == BATTLE_MODE_WITH_NAVI_BONUS) {
        bonus_index = get_alliance_navi_stats_byte(battle_object, STAT_NAVI_BONUS_INDEX);
    } else {
        bonus_index = NO_NAVI_BONUS;
    }
    ai->NaviBonusIndex = bonus_index;

    ai->BButton = get_alliance_navi_stats_byte(battle_object, STAT_B_BUTTON);

    set_beast_out_pwr_atk_ai_setBeastOutPwrAtk_800FFAA(get_alliance_navi_stats_byte(battle_object, STAT_POWER_ATTACK),
                                                       ai);

    ai->APwrAtk = get_alliance_navi_stats_byte(battle_object, STAT_A_POWER_ATTACK);
    ai->BLeftAbility = get_alliance_navi_stats_byte(battle_object, STAT_B_LEFT_ABILITY);
    ai->BeastOutAPwrAtk = NO_BEAST_OUT_A_POWER_ATTACK;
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

    if (is_beast_out_pwr(new_pwr) || !is_beast_out_pwr(ai_data->BPwrAtk)) {
        ai_data->BPwrAtk = new_pwr;
    }

    if (!is_beast_out_pwr(ai_data->BPwrAtk)) {
        return;
    }

    {
        u8 button = ai_data->BButton;
        if (button == BUTTON_ALT_A || button == BUTTON_ALT_B) {
            ai_data->BButton = BUTTON_NONE;
        } else if (button == BUTTON_ALT_C) {
            ai_data->BButton = BUTTON_BEAST_OUT;
        }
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
    return (AIFlagsResult){.flags = flags, .ai_data = (uintptr_t)ai_data};
}

Next SetAIData_Unk_44_Flag(void) {
    AIFlagsResult result = set_ai_data_flags(R0, G(BattleObject, R5));
    R3 = result.ai_data;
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

/* ── getWord44ViaR5Ptr58_800FFF8 ── */
/*
 * getWord44ViaR5Ptr58_800FFF8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800FFF8-0800FFFE
 * THUMB, bn6f asm00_2.s:2962). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800FFF8_typed) */
static Next L_getWord44ViaR5Ptr58_800FFF8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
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
    run(L_getWord44ViaR5Ptr58_800FFF8);
    LR = return_address;
}

/*
 * getWord44ViaR5Ptr58_800FFF8(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next getWord44ViaR5Ptr58_800FFF8(void) {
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
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);

enum { CHIP_ID_SIZE = sizeof(u16), HAND_CHIP_IDS_OFFSET = 2 };

/* layout as this function uses it: the current position in the hand, then the chip ID halfwords */
typedef struct {
    u8 Position;
    u8 pad_01[1];
    u16 ChipIds[];
} BattleHandChips;

/* Returns the current chip in the battle hand of this object's alliance, along with the hand
 * and the byte offset of the chip within it. */
CurChipLookup lookup_current_chip(BattleObject *battle_object) {
    CurChipLookup out;

    out.hand = get_battle_hand_addr_getBattleHandAddr_8010018(battle_object->Alliance).entry_address;

    const BattleHandChips *chips = (const BattleHandChips *)out.hand;
    u8 position = chips->Position;

    out.doubled = position * CHIP_ID_SIZE;
    out.offset = out.doubled + HAND_CHIP_IDS_OFFSET;
    out.chip = chips->ChipIds[position];
    return out;
}

Next getCurChipInBattleHand_8010004(void) {
    CurChipLookup lookup = lookup_current_chip(G(BattleObject, R5));
    R0 = lookup.chip;
    SET_FLAGS_ADD(lookup.doubled, HAND_CHIP_IDS_OFFSET);
    RETURN_TO_CALLER();
}

/* ── getBattleHandAddr_8010018 ── */
/* getBattleHandAddr_8010018: 08010018-08010022 THUMB, bn6f asm00_2.s:2937
 * Each battle hand entry is 0x50 bytes; the table starts at byte_20349C0.
 * Returns the address of entry `slot` and the table base. */
enum { BATTLE_HAND_ENTRY_SIZE = 0x50 }; /* bytes per battle hand entry */

struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot) {
    struct BattleHandAddr result;
    u32 table_base = A_byte_20349C0;
    result.entry_address = (BattleHand *)((u8 *)byte_20349C0 + slot * BATTLE_HAND_ENTRY_SIZE);
    result.table_base = table_base;
    return result;
}

/* Slot in, entry address and table base out. */
Next getBattleHandAddr_8010018(void) {
    struct BattleHandAddr result = get_battle_hand_addr_getBattleHandAddr_8010018(R0);
    R0 = (u32)(uintptr_t)result.entry_address;
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerAIData_8010022 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer(u32 alliance) {
    return find_player_actor(alliance).actor;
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
typedef struct {
    u32 r0, r1, r6;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_pickPaletteIndexForNavi_801002C;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_pickPaletteIndexForNavi_801002C
call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_pickPaletteIndexForNavi_801002C){R0, R1,
                                                                                                                R6};
}

struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);
/* generated wrapper: GetAIDataUnk0x48Flag calls its typed function read_ai_data_flags_GetAIDataUnk0x48Flag directly (C values, no guest registers) */
static inline u32 call_GetAIDataUnk0x48Flag_battle_pickPaletteIndexForNavi_801002C(BattleObject *battle_object) {
    return read_ai_data_flags_GetAIDataUnk0x48Flag(battle_object).flags;
}

typedef struct {
    u32 r0, r1, r2, r5, r6;
} call_battle_aiActorKind_getBeastOutCostBase_800FD0A_result;
/* register form: generated wrapper: battle_aiActorKind_getBeastOutCostBase_800FD0A has no typed C interface yet */
static inline call_battle_aiActorKind_getBeastOutCostBase_800FD0A_result
call_battle_aiActorKind_getBeastOutCostBase_800FD0A(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_aiActorKind_getBeastOutCostBase_800FD0A);
    return (call_battle_aiActorKind_getBeastOutCostBase_800FD0A_result){R0, R1, R2, R5, R6};
}

/* Result of picking a navi palette index.
 * palette:    the value the original returns in r0.
 * table_mask: all ones if the original leaves r1 as the byte-table address
 *             (the table-lookup path), zero otherwise.
 * bonus_mask: all ones if the original leaves r1 as 5, the bonus multiplier
 *             (non-zero stat 0x10), zero otherwise. */

/* Palette index for a type-2 (navi) battle object. Stat indices (0x29, 0x2C,
 * 0x0E, 0x10) are the ones the original passes to the stats lookup. */
NaviPaletteChoice pick_palette_index_for_navi(BattleObject *battle_obj) {
    NaviPaletteChoice result = {0, 0, 0};
    AIData *ai_data;
    u32 palette;
    u32 stat;

    ai_data = battle_obj->AIDataPtr;
    if (ai_data->ActorType != ACTOR_TYPE_PLAYER) {
        return result; /* not a navi: palette 0 */
    }

    /* Non-zero alliance byte means this is a beast-out object. */
    if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(0x29, battle_obj)
            .r0 != 0) {
        result.palette = call_battle_aiActorKind_getBeastOutCostBase_800FD0A((uintptr_t)battle_obj).r0;
        return result;
    }

    if (call_GetAIDataUnk0x48Flag_battle_pickPaletteIndexForNavi_801002C(battle_obj) & 0x200) {
        palette = 1;
    } else {
        stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(0x2C,
                                                                                                           battle_obj)
                   .r0;
        if (stat != 0 && stat != 0xB && stat != 0xC) {
            /* Table lookup: the original leaves r1 pointing at the table. */
            result.palette = naviPaletteIndexTable_80203EA[stat];
            result.table_mask = 0xFFFFFFFFu;
            return result;
        }

        /* Special cases: palette 4 unless stat 0x0E is 0xFF. */
        stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(0x0E,
                                                                                                           battle_obj)
                   .r0;
        if (stat == 0xFF) {
            palette = 4;
        } else {
            palette = 0;
        }

        if (call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(0x2C,
                                                                                                        battle_obj)
                .r0 != 0) {
            result.palette = palette;
            return result;
        }
    }

    /* Add a bonus derived from stat 0x10 (stat * 5 + 0x12 when non-zero). */
    stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_pickPaletteIndexForNavi_801002C(0x10, battle_obj)
               .r0;
    if (stat != 0) {
        palette += stat * 5 + 0x12;
        result.bonus_mask = 0xFFFFFFFFu; /* r1 is left holding the 5 */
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
    R1 = (A_naviPaletteIndexTable_80203EA & choice.table_mask) | (5 & choice.bonus_mask) |
         (R1 & ~(choice.table_mask | choice.bonus_mask));
    RETURN_TO_CALLER();
}

/* ── battle_refreshNaviSpritePaletteFromForm_80100EC ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
FormColorCycleResult apply_form_color_cycle(u32 form, ObjectHeader *header);
NaviPaletteChoice pick_palette_index_for_navi(BattleObject *battle_obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);

/* battle_refreshNaviSpritePaletteFromForm_80100EC: 080100EC-0801010C THUMB, bn6f asm00_2.s:3038
 *
 * Looks up the navi's form in the NaviStats of the object's side. For form 0x17 or 0x18
 * it applies the form color-cycling shader. Otherwise it picks a palette index and sets
 * the sprite palette to it. */

enum {
    NAVI_STATS_FORM_OFFSET = 0x2C, /* NaviStats byte holding the navi's form */
    FORM_COLOR_CYCLE_FIRST = 0x17, /* first form drawn with the color-cycling shader */
    FORM_COLOR_CYCLE_LAST = 0x18,  /* last form drawn with the color-cycling shader */
    PICK_BONUS_SCRATCH = 5         /* scratch value the palette pick leaves on its bonus path */
};

typedef struct {
    u32 value;         /* shader color for a color-cycling form, else the palette index that was set */
    u32 scratch_bits;  /* bits of the second value set by the color cycle or by the palette pick */
    u32 scratch_kept;  /* bits of the second value that stay as the stats lookup left them */
    u32 sprite_offset; /* offset of the sprite struct within the object */
} NaviPaletteRefresh;

static NaviPaletteRefresh refresh_navi_sprite_palette(BattleObject *object_address, BattleObject *battle_object) {
    u8 form = get_alliance_navi_stats_byte(object_address, NAVI_STATS_FORM_OFFSET);
    NaviPaletteRefresh refresh;

    if (form >= FORM_COLOR_CYCLE_FIRST && form <= FORM_COLOR_CYCLE_LAST) {
        FormColorCycleResult cycle = apply_form_color_cycle(form, (ObjectHeader *)battle_object);

        refresh.value = cycle.color;
        refresh.scratch_bits = cycle.color_offset;
        refresh.scratch_kept = 0;
        refresh.sprite_offset = cycle.sprite_offset;
        return refresh;
    }

    NaviPaletteChoice choice = pick_palette_index_for_navi(battle_object);

    refresh.value = choice.palette;
    refresh.scratch_bits =
        (A_naviPaletteIndexTable_80203EA & choice.table_mask) | (PICK_BONUS_SCRATCH & choice.bonus_mask);
    refresh.scratch_kept = ~(choice.table_mask | choice.bonus_mask);
    refresh.sprite_offset = set_sprite_palette(choice.palette, (ObjectHeader *)battle_object);
    return refresh;
}

/* Thin adapter: the battle object comes in as an argument register; the results go out. */
Next battle_refreshNaviSpritePaletteFromForm_80100EC(void) {
    NaviPaletteRefresh refresh = refresh_navi_sprite_palette(G(BattleObject, R5), G(BattleObject, R5));
    R0 = refresh.value;
    R1 = refresh.scratch_bits | (R1 & refresh.scratch_kept);
    R3 = R5 + refresh.sprite_offset;
    RETURN_TO_CALLER();
}

/* ── battle_object_copyPlayerField58_801010C ── */
/*
 * battle_object_copyPlayerField58_801010C: Proposed name: battleObject_linkToPlayerByAlliance_801010C. Finds the player actor on this
 * object's alliance side and stores that player's 0x58 link in this object's own 0x58 field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0801010C-0801011A
 * THUMB, bn6f asm00_2.s:3121). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801010C_typed) */
static Next L_battle_object_copyPlayerField58_801010C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
    /* 0801010C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801010E: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 08010110: bl battle_findPlayer // (alliance: bool) -> * BattleObject */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x8010114 | 1u;
        CALL_LEAF(battle_findPlayer, 0x8010114);
        SYNC_CHECK(0x8010114, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8010114);
    }
    /* 08010114: ldr r0, [r0,#0x58] */
    r0 = LD32(r0 + 0x58);
    /* 08010116: str r0, [r5,#0x58] */
    ST32(r5 + 0x58, r0);
    /* 08010118: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_801010C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_object_copyPlayerField58_801010C);
    LR = return_address;
}

/*
 * battle_object_copyPlayerField58_801010C(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_object_copyPlayerField58_801010C(void) {
    sub_801010C_typed(R5);
    return DONE;
}

/* ── ai_clearPwrAtkStateFromBattleObject_801011A ── */
u32 clear_ai_target_fields(BattleObject *battle_object);

/* ai_clearPwrAtkStateFromBattleObject_801011A: 0801011A-0801012C THUMB, bn6f asm00_2.s:3121. Clears
 * the power-attack state and the unknown halfword in a battle object's AI attack variables, then runs
 * the generic AI-data clear. Carry and overflow come from forming the address of the attack variables
 * inside the AI data, which the clear leaves alone. */

enum {
    AI_ATTACK_VARS_OFFSET_ai_clearPwrAtkStateFromBattleObject_801011A = 0xA0, /* attack variables within the AI data */
};

ClearPwrAtkResult clear_pwr_atk_fields(BattleObject *battleObj) {
    AIData *aiData = battleObj->AIDataPtr;
    /* the header holds the attack variables as raw bytes */
    AIAttackVars *attackVars = (AIAttackVars *)aiData->AttackVars;

    attackVars->PwrAtkState = 0;
    attackVars->Unk_1e = 0;

    u32 targetClearValue = clear_ai_target_fields(battleObj);

    return (ClearPwrAtkResult){aiData, targetClearValue};
}

ClearPwrAtkFlags clear_pwr_atk_state_with_flags(BattleObject *battleObj) {
    ClearPwrAtkResult cleared = clear_pwr_atk_fields(battleObj);

    return (ClearPwrAtkFlags){(uintptr_t)cleared.aiData, 0};
}

/* Entry for direct C callers, which do not use the flags. */
static void clear_pwr_atk_state(BattleObject *battleObj) {
    clear_pwr_atk_state_with_flags(battleObj);
}

/* ai_clearPwrAtkStateFromBattleObject_801011A(r5 = battle object) -> r0 r1 nz c v lr */
Next ai_clearPwrAtkStateFromBattleObject_801011A(void) {
    ClearPwrAtkResult cleared = clear_pwr_atk_fields(G(BattleObject, R5));
    R0 = 0;
    R1 = cleared.targetClearValue;
    SET_FLAGS_ADD((u32)(uintptr_t)cleared.aiData, AI_ATTACK_VARS_OFFSET_ai_clearPwrAtkStateFromBattleObject_801011A);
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r7 = R7, lr = LR;
    /* 0801012C: push {r4,r7,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r7);
        ST32(a + 8, lr);
    }
    /* 0801012E: mov r7, #0x50 */
    r7 = 0x50;
    /* 08010130: ldr r4, [r5,#0x54] */
    r4 = LD32(r5 + 0x54);
    /* 08010132: bl object_getFlag // () -> int */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8010136 | 1u;
        CALL_LEAF(object_getFlag, 0x8010136);
        SYNC_CHECK(0x8010136, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8010136);
    }
    /* 08010136: mov r1, #4 */
    r1 = 4;
    /* 08010138: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_08010152;
    }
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
    if ((r0 & r0) != 0) {
        goto L_08010160;
    }
    /* 08010148: bne locret_8010160 */
    /* 0801014A: bl object_spawnChildOfEntity */
    {
        R1 = r1;
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x801014E | 1u;
        CALL_LEAF(object_spawnChildOfEntity, 0x801014E);
        SYNC_CHECK(0x801014E, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801014E);
    }
    /* 0801014E: str r0, [r4,r7] */
    ST32(r4 + r7, r0);
    /* 08010150: b locret_8010160 */
    goto L_08010160;
L_08010152:;
    /* 08010152: ldr r0, [r4,r7] */
    r0 = LD32(r4 + r7);
    /* 08010154: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08010160;
    }
    /* 08010156: beq locret_8010160 */
    /* 08010158: bl object_resetChildEntityState */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x801015C | 1u;
        CALL_LEAF(object_resetChildEntityState, 0x801015C);
        SYNC_CHECK(0x801015C, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x801015C);
    }
    /* 0801015C: mov r0, #0 */
    r0 = 0;
    /* 0801015E: str r0, [r4,r7] */
    ST32(r4 + r7, r0);
L_08010160:;
    /* 08010160: pop {r4,r7,pc} */
    {
        u32 a = SP;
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

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* battle_tickCollisionTimer_8010162: 08010162-08010198 THUMB, bn6f asm00_2.s:3117 */

/* HitCountdown ticks down once per call. 0xFFFF means no timer is running. */
enum {
    COLLISION_TIMER_IDLE = 0xFFFF,
    COLLISION_TIMER_END_SOUND = 0x94, /* sound effect played when the countdown reaches 0 */
    COLLISION_ACTIVE_BIT = 0x400000
};

/* Ticks the object's collision hit timer and updates its collision flag.
 * Returns the object. */
BattleObject *tick_collision_timer(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 countdown = collision->HitCountdown;

    if (countdown == 0) {
        /* Timer already expired: clear the flag and stop. */
        call_object_clearFlag_battle_tickCollisionTimer_8010162(OBJECT_FLAGS_UNK_4, object);
        return object;
    }

    if (countdown != COLLISION_TIMER_IDLE) {
        collision->HitCountdown = --countdown;
        if (countdown == 0) {
            /* The sound parameter is the idle value the original still holds from its check. */
            play_sound_effect(COLLISION_TIMER_END_SOUND, COLLISION_TIMER_IDLE);
        }
    }

    /* Flag is set while the active bit is clear; otherwise clear it. */
    if (call_object_getFlag(object) & COLLISION_ACTIVE_BIT) {
        call_object_clearFlag_battle_tickCollisionTimer_8010162(OBJECT_FLAGS_UNK_4, object);
    } else {
        call_object_setFlag1(OBJECT_FLAGS_UNK_4, object);
    }
    return object;
}

Next battle_tickCollisionTimer_8010162(void) {
    u32 entry_r4 = R4; /* the original pops r4 back to its entry value */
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
        if (flags_from_collision != 0) {
            collision->HitCountdown = 0;
        }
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 080101AE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080101B0: ldr r1, [r5,#oBattleObject_CollisionDataPtr] */
    r1 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080101B2: strh r0, [r1,#oCollisionData_HitCountdown] */
    ST16(r1 + oCollisionData_HitCountdown, r0);
    /* 080101B4: mov r0, #OBJECT_FLAGS_UNK_4 */
    r0 = OBJECT_FLAGS_UNK_4;
    /* 080101B6: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80101BA | 1u;
        CALL_LEAF(object_setFlag1, 0x80101BA);
        SYNC_CHECK(0x80101BA, R5);
        lr = LR;
        RET_ASSERT(0x80101BA);
    }
    /* 080101BA: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080101BC: mov r1, #2 */
    r1 = 2;
    /* 080101BE: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 080101C0: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080101C2: pop {pc} */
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
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

/* Clear a battle object's collision hit countdown, then clear its flag 4.
 * Returns the object's flags as clear_object_flags reports them. */
u32 reset_collision_and_get_flags(BattleObject *battleObject) {
    CollisionData *collisionData = battleObject->CollisionDataPtr;
    collisionData->HitCountdown = 0;
    return clear_object_flags(OBJ_CLEAR_FLAG_COLLISION_RESET, battleObject).flags;
}

void battle_resetCollisionState(BattleObject *battleObject) {
    reset_collision_and_get_flags(battleObject);
}

/* battle_resetCollisionState_80101C4(r5 = battle object) -> r2 (the object's flags) */
Next battle_resetCollisionState_80101C4(void) {
    R2 = reset_collision_and_get_flags(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_object_setRelated2AnimByNaviStat2C_80101D4 ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

enum {
    NAVI_STAT_ANIM_FORM = 0x2C, /* NaviStats byte that decides whether the animation is set */
    ANIM_FORM_SINGLE = 0x0C,    /* matching form code outside the range */
    ANIM_FORM_RANGE_FIRST = 0x12,
    ANIM_FORM_RANGE_LAST = 0x16,
    ANIM_FORM_AFTER_RANGE = 0x18,        /* matching form code above the range */
    BATTLE_NAVI_STATS_TABLE = 0x0203CE00 /* address of the battle NaviStats, left over from the stat lookup */
};

/* Form codes that count as a match for this animation update. */
static bool form_matches_anim_group(s32 form) {
    if (form == ANIM_FORM_SINGLE) {
        return true;
    }
    if (form < ANIM_FORM_RANGE_FIRST) {
        return false;
    }
    if (form <= ANIM_FORM_RANGE_LAST) {
        return true;
    }
    return form == ANIM_FORM_AFTER_RANGE;
}

/* Set the current animation of the battle object's second related object to `anim` (and
 * its copy to "none") when the form stat of the object's side matches. Returns
 * BATTLE_OBJ_ANIM_NONE when the animation was set, otherwise the battle NaviStats
 * address that the stat lookup leaves behind. */
u32 set_anim_if_alliance_matches(u32 anim, BattleObject *battleObject) {
    s32 form = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_ANIM_FORM);

    if (!form_matches_anim_group(form)) {
        return BATTLE_NAVI_STATS_TABLE;
    }

    BattleObject *relatedObject = battleObject->RelatedObject2Ptr;
    relatedObject->CurAnim = anim;
    relatedObject->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    return BATTLE_OBJ_ANIM_NONE;
}

/* battle_object_setRelated2AnimByNaviStat2C_80101D4(r0 = anim, r5 = battle object) -> r1 */
Next battle_object_setRelated2AnimByNaviStat2C_80101D4(void) {
    R1 = set_anim_if_alliance_matches(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── getPetNaviStatus_80101F8 ── */
/* getPetNaviStatus_80101F8: the PET Navi id used for battle status.
 * A non-zero Navi id is returned as it is. With no Navi id, the result is 0 if event flag 0x163 is set.
 * Otherwise it is 0xD when the event byte at 0x200AD04 is non-zero, and 0 when it is not. */

enum {
    PET_NAVI_EVENT_HIGH = 1, /* event flag 0x163, passed as two bytes */
    PET_NAVI_EVENT_LOW = 0x63,
    PET_NAVI_FALLBACK = 0xD
};

CurPETNaviInfo read_cur_pet_navi(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
u32 read_event_byte_200AD04(void);

/* lookup_key is returned unchanged when the PET already has a Navi selected. */
PetNaviStatus look_up_pet_navi_status(u32 lookup_key) {
    CurPETNaviInfo current = read_cur_pet_navi();
    PetNaviStatus status = {current.navi, lookup_key, current.game_state};
    if (status.navi != 0) {
        return status;
    }

    EventFlagByte flag = story_flag_test_from_immediate(PET_NAVI_EVENT_HIGH, PET_NAVI_EVENT_LOW);
    status.lookup_key = flag.mask;
    status.lookup_address = flag.address;
    if ((flag.value & flag.mask) != 0) {
        return status;
    }

    u32 event_byte = read_event_byte_200AD04();
    status.lookup_key = A_word_200AD04;
    if (event_byte != 0) {
        status.navi = PET_NAVI_FALLBACK;
    }
    return status;
}

Next getPetNaviStatus_80101F8(void) {
    PetNaviStatus status = look_up_pet_navi_status(R1);
    R0 = status.navi;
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

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);

enum {
    NAVI_STATS_SELF_DRAIN_INTERVAL = 0x18, /* NaviStats byte that selects the self-drain interval */
    SELF_DRAIN_DAMAGE = 1
};

/* Per-tick self-drain for an AI-controlled object. Skipped during time stop or pause,
 * and once HP is 1 or less. Each alliance has a threshold (0 = no self-drain). The
 * counter ticks up each frame. Once it reaches the threshold, the object takes 1 damage
 * and the counter resets. With no threshold the counter is just cleared. */
void battle_tickAiSelfDrain(BattleObject *battleObject) {
    if (!call_battle_isTimeStop()) {
        return;
    }
    if (!call_battle_isPaused()) {
        return;
    }

    AIData *aiData = battleObject->AIDataPtr;
    s32 hp = battleObject->HP;
    if (hp <= 1) {
        return;
    }

    /* Per-alliance threshold, looked up in the byte table with the side's navi stat. */
    u8 intervalIndex = get_alliance_navi_stats_byte(battleObject, NAVI_STATS_SELF_DRAIN_INTERVAL);
    u8 threshold = byte_80102A4[intervalIndex];

    if (threshold != 0) {
        s32 ticks = aiData->PoisonTickCounter + 1;
        aiData->PoisonTickCounter = ticks;
        if (ticks < threshold) {
            return;
        }

        /* Threshold reached: drain HP. */
        subtract_object_hp(battleObject, SELF_DRAIN_DAMAGE);
    }

    aiData->PoisonTickCounter = 0;
}

/* battle_tickAiSelfDrain_8010230: drain HP from the given battle object when its interval is up. */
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

    if (!call_battle_isTimeStop_battleObject_processPoisonTick_801026A()) {
        return;
    }
    if (!call_battle_isPaused_battleObject_processPoisonTick_801026A()) {
        return;
    }

    ai = object->AIDataPtr;
    if (object->HP <= 1) {
        return; /* poison never deletes the object */
    }

    interval = byte_80102A4[ai->HPDrainLevel];
    if (interval != 0) {
        /* The stored counter is a byte; the comparison uses the unwrapped sum. */
        ticks = ai->PoisonTickCounter + 1;
        ai->PoisonTickCounter = ticks;
        if (ticks < interval) {
            return;
        }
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
BattleByteResult get_battle_byte_at_14(u32 index);
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
FindPlayerResult find_player_actor(u32 alliance);
HPSubtractResult subtract_object_hp(BattleObject *object, u32 damage);

enum {
    BATTLE_BYTE_BASE = 0x14,       /* battle state offset of the per-side bytes */
    CUST_HP_BUG_STATE_MASK = 5,    /* bits of that byte under which the bug is active */
    PLAYER_SEARCH_LEFTOVER = 0x10, /* second value of the player search, before it runs */
    HP_DRAIN = 1,                  /* HP lost each time the interval is reached */
    MIN_DRAINABLE_HP = 1           /* the drain only happens above this HP */
};

typedef struct {
    u32 value;          /* last value examined: state byte, bug level, HP or 0 */
    u32 state_or_turns; /* battle state byte address, or the new turn count */
    bool carry;
    bool overflow;
    bool keep_flags; /* carry and overflow stay as the last call left them */
} CustHPBugResult;

/* Custom HP Bug: every N turns (N from the bug level, 0 = no bug) the navi
 * loses 1 HP, as long as it has more than 1 HP left.
 * detail receives the second value left for the caller: mask, table address,
 * player search leftover or HP after the drain. */
static CustHPBugResult handle_cust_hp_bug(u32 alliance, u32 *detail) {
    CustHPBugResult res = {0};

    BattleByteResult state_byte = get_battle_byte_at_14(alliance);
    res.state_or_turns = (uintptr_t)state_byte.state_ptr;

    if ((state_byte.value & CUST_HP_BUG_STATE_MASK) == 0) {
        u32 byte_offset = alliance + BATTLE_BYTE_BASE;
        res.value = state_byte.value;
        *detail = CUST_HP_BUG_STATE_MASK;
        /* carry and overflow of the byte's offset addition */
        res.carry = byte_offset < alliance;
        res.overflow = ((~(alliance ^ BATTLE_BYTE_BASE) & (alliance ^ byte_offset)) >> 31) != 0;
        return res;
    }

    u32 bug_level = get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offsetof(NaviStats, CustHPBug));
    u32 turn_interval = byte_80102F8[bug_level];
    if (turn_interval == 0) {
        res.value = bug_level;
        *detail = A_byte_80102F8;
        res.keep_flags = true;
        return res;
    }

    /* The search may replace this with a value of its own. */
    *detail = PLAYER_SEARCH_LEFTOVER;
    BattleObject *player = find_player_actor(alliance).actor;
    if (player == NULL) {
        return res;
    }

    AIData *ai_data = player->AIDataPtr;
    u32 hp = player->HP;
    if (hp <= MIN_DRAINABLE_HP) {
        res.value = hp;
        res.carry = hp >= MIN_DRAINABLE_HP;
        return res;
    }

    u32 turns = ai_data->SelfDestructTurnCounter + 1;
    ai_data->SelfDestructTurnCounter = turns;
    res.state_or_turns = turns;
    if (turns < turn_interval) {
        res.value = hp;
        res.carry = turns >= turn_interval;
        res.overflow = (((turns ^ turn_interval) & (turns ^ (turns - turn_interval))) >> 31) != 0;
        return res;
    }

    /* Interval reached: drain 1 HP and restart the turn count. */
    HPSubtractResult drained = subtract_object_hp(player, HP_DRAIN);
    ai_data->SelfDestructTurnCounter = 0;
    u32 old_hp = drained.old_hp;
    *detail = drained.new_hp;
    res.carry = old_hp >= HP_DRAIN;
    res.overflow = (((old_hp ^ HP_DRAIN) & (old_hp ^ (old_hp - HP_DRAIN))) >> 31) != 0;
    return res;
}

/* handleCustHPBug_80102AC(r0 = alliance) -> r0, r1, r3, flags; r4-r6 preserved */
Next handleCustHPBug_80102AC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    CustHPBugResult res = handle_cust_hp_bug(R0, &R1);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    R0 = res.value, R3 = res.state_or_turns;
    cpu.c = res.carry | (res.keep_flags & CARRY_FLAG());
    cpu.v = res.overflow | (res.keep_flags & OVERFLOW_FLAG());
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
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
    RETURN_TO_CALLER();
}

/* ── battle_object_setPtr58Word48_8010326 ── */
/*
 * battle_object_setPtr58Word48_8010326: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08010326-0801032C
 * THUMB, bn6f asm00_2.s:3487). Contract: inputs r0 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8010326_typed) */
static Next L_battle_object_setPtr58Word48_8010326(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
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
    run(L_battle_object_setPtr58Word48_8010326);
    LR = return_address;
}

/*
 * battle_object_setPtr58Word48_8010326(r0 = a0, r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_object_setPtr58Word48_8010326(void) {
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
    NAVI_STAT_ROW_KEY = 0x29,    /* NaviStats selector for the row key */
    NAVI_STAT_COLUMN_KEY = 0x2B, /* NaviStats selector for the column key */
};

u32 get_battle_mode(void);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

/* Battle mode special returns CROSS_NAVI_BYTE_SPECIAL_MODE.
 * Otherwise the byte comes from the cross-Navi table, indexed by two alliance
 * lookups on the battle object. A row key of 0 means no navi, which
 * returns CROSS_NAVI_BYTE_NO_NAVI. */
u32 cross_navi_table_byte(BattleObject *object) {
    if (get_battle_mode() == BATTLE_MODE_SPECIAL) {
        return CROSS_NAVI_BYTE_SPECIAL_MODE;
    }

    u32 row = get_alliance_navi_stats_byte(object, NAVI_STAT_ROW_KEY);
    if (row == 0) {
        return CROSS_NAVI_BYTE_NO_NAVI;
    }

    /* Table row is 11 bytes per row key, column is the column key lookup. */
    u32 column = get_alliance_navi_stats_byte(object, NAVI_STAT_COLUMN_KEY);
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
    SUB_8010368_OBJECT_FLAG = 0x10, /* object flag that selects the second set of entries */
    SUB_8010368_SET_SIZE = 0x10,    /* bytes per set: one entry for each alliance */
    SUB_8010368_ENTRY_SIZE = 8,     /* bytes per entry: two words */
    SUB_8010368_ENTRIES_PER_SET = SUB_8010368_SET_SIZE / SUB_8010368_ENTRY_SIZE
};

/* Look up the object's pair of words in byte_8010388, chosen by its alliance
 * and by whether it has object flag 0x10. The second set starts after the
 * first set's entries, so the record index is alliance, plus one set's worth
 * of entries when the flag is set. */
Sub8010368Entry lookup_alliance_entry(BattleObject *object) {
    u32 flags = object_read_flags(object);
    u32 record_index = object->Alliance;
    Sub8010368Entry entry;

    if (flags & SUB_8010368_OBJECT_FLAG) {
        record_index += SUB_8010368_ENTRIES_PER_SET;
    }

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
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

/* Stat index of the alliance byte in NaviStats. */
#define NAVI_STAT_ALLIANCE_BYTE 0x31

/* Faction value for a battle object that has an alliance set. */
#define FACTION_ALLIANCE_SET 3

/* Maps a battle object's alliance byte to a faction: 0 if the byte is zero, FACTION_ALLIANCE_SET otherwise. */
u32 alliance_faction_from_battle_object(BattleObject *battleObject) {
    u8 allianceByte = get_alliance_navi_stats_byte(battleObject, NAVI_STAT_ALLIANCE_BYTE);
    if (allianceByte == 0) {
        return 0;
    }
    return FACTION_ALLIANCE_SET;
}

/* battle_GetAllianceFactionFromBattleObject_80103A8(battle object in R5) -> faction in R0. */
Next battle_GetAllianceFactionFromBattleObject_80103A8(void) {
    R0 = alliance_faction_from_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_findPlayer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2;
} call_unpackVerActorTyAndAIIdx_800F29C_result_battle_findPlayer;
/* register form: generated wrapper: unpackVerActorTyAndAIIdx_800F29C has no typed C interface yet */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result_battle_findPlayer
call_unpackVerActorTyAndAIIdx_800F29C_battle_findPlayer(u32 r0) {
    R0 = r0;
    GUEST_CALL(unpackVerActorTyAndAIIdx_800F29C);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result_battle_findPlayer){R0, R1, R2};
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

FindPlayerResult find_player_actor(u32 alliance) {
    FindPlayerResult res;
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 *slot = G(u32, (uintptr_t)battle_state + alliance * 0x10 + oBattleState_BattleActors);
    u32 pass;

    for (pass = 0; pass < BATTLE_ACTORS_PER_SIDE; pass++) {
        BattleObject *actor = G(BattleObject, *slot);
        if (actor != 0) {
            u32 actor_kind = call_unpackVerActorTyAndAIIdx_800F29C_battle_findPlayer(actor->NameID).r0;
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
    R1 = 0x10; /* the original leaves the per-side stride in r1 unless the unpack call overwrites it */
    FindPlayerResult found = find_player_actor(R0);
    R0 = (u32)(uintptr_t)found.actor;
    SET_FLAGS_CMP(found.flags_lhs, found.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── battle_preUpdateAndGetPlayerObject_80103EC ── */
u32 battle_player_side(void);
FindPlayerResult find_player_actor(u32 alliance);

/* Look up the player's BattleObject on the side named by the battle state byte.
 * The object is NULL if that side has no player actor. It is the only result of
 * the lookup; the other members of PlayerLookupResult are left zero. */
PlayerLookupResult find_player_object(void) {
    u32 alliance = battle_player_side();
    FindPlayerResult found = find_player_actor(alliance);
    PlayerLookupResult result = {found.actor};
    return result;
}

/* battle_preUpdateAndGetPlayerObject_80103EC: 080103EC-080103F8 THUMB, bn6f asm00_2.s:3537
 *   inputs:  r10 lr
 *   outputs: r0 r2 r4 r5 r6
 *   clobbers (unused by callers): nz c v r1 lr
 *   preserved: r4 r5 r6 */
Next battle_preUpdateAndGetPlayerObject_80103EC(void) {
    R0 = (u32)(uintptr_t)find_player_object().object;
    RETURN_TO_CALLER();
}

/* ── battleObject_findClosestEnemyBattleObject_80103F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
typedef struct {
    u32 actor_type;
    u32 ai_index;
} call_unpackVerActorTyAndAIIdx_800F29C_result;
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline call_unpackVerActorTyAndAIIdx_800F29C_result call_unpackVerActorTyAndAIIdx_800F29C(u32 enemy_index) {
    VerActorTyAndAIIdx result = unpack_ver_actor_type_and_ai_index(enemy_index);
    return (call_unpackVerActorTyAndAIIdx_800F29C_result){result.actor_type, result.ai_index};
}

typedef struct {
    u32 r0, r1, r2;
} call_get_sqDistToPoint_result;
/* register form: generated wrapper: get_sqDistToPoint has no typed C interface yet */
static inline call_get_sqDistToPoint_result call_get_sqDistToPoint(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(get_sqDistToPoint);
    return (call_get_sqDistToPoint_result){R0, R1, R2};
}

#define ACTORS_PER_ALLIANCE 4
#define ACTOR_LIST_SIZE     0x10 /* bytes per alliance: 4 object pointers */
#define CUR_STATE_SKIPPED   8    /* objects in this state are never targeted */

/* The original's frame: 5 saved registers, then the {x, y} origin point. */
#define FRAME_SIZE 28

/* Search one alliance's actor list for the object whose panel is closest to
 * self's panel (squared distance). Ties keep the earlier list entry.
 *
 * register form: get_sqDistToPoint takes the guest address of the origin point,
 * so the point lives on the guest stack. That address is also left in r3, so
 * the frame has the original's size. */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self) {
    SP -= FRAME_SIZE;
    u32 *origin = G(u32, SP);
    ST32((u32)(uintptr_t)origin, LD8((u32)(uintptr_t)self + oBattleObject_PanelX));
    ST32((u32)(uintptr_t)origin + 4, LD8((u32)(uintptr_t)self + oBattleObject_PanelY));

    u32 slot = LD32((u32)(uintptr_t)&eToolkit + oToolkit_BattleStatePtr) + alliance * ACTOR_LIST_SIZE +
               oBattleState_BattleActors;
    ClosestEnemy result = {0, ACTOR_LIST_SIZE};

    for (int i = 0; i < ACTORS_PER_ALLIANCE; i++, slot += 4) {
        BattleObject *object = G(BattleObject, LD32(slot));
        if (object == 0) {
            continue;
        }
        if (LD8((u32)(uintptr_t)object + oBattleObject_CurState) == CUR_STATE_SKIPPED) {
            continue;
        }

        /* only actor types 0, 1 and 2 can be targeted */
        call_unpackVerActorTyAndAIIdx_800F29C_result name =
            call_unpackVerActorTyAndAIIdx_800F29C(LD16((u32)(uintptr_t)object + oBattleObject_NameID));
        result.r1 = name.ai_index;
        if (name.actor_type != 2 && name.actor_type != 0 && name.actor_type != 1) {
            continue;
        }

        call_get_sqDistToPoint_result candidate =
            call_get_sqDistToPoint(LD8((u32)(uintptr_t)object + oBattleObject_PanelX),
                                   LD8((u32)(uintptr_t)object + oBattleObject_PanelY), (u32)(uintptr_t)origin);
        result.r1 = candidate.r1;

        if (result.object != 0) {
            call_get_sqDistToPoint_result best = call_get_sqDistToPoint(
                LD8((u32)(uintptr_t)result.object + oBattleObject_PanelX),
                LD8((u32)(uintptr_t)result.object + oBattleObject_PanelY), (u32)(uintptr_t)origin);
            result.r1 = candidate.r0;
            if ((s32)best.r0 <= (s32)candidate.r0) {
                continue;
            }
        }
        result.object = object;
    }

    SP += FRAME_SIZE;
    return result;
}

/* battleObject_findClosestEnemyBattleObject_80103F8(r0 = alliance, r5 = self, r10 = toolkit)
 * -> r0 = closest object or 0 */
Next battleObject_findClosestEnemyBattleObject_80103F8(void) {
    ClosestEnemy result = find_closest_enemy(R0, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)result.object;
    R1 = result.r1;
    SET_FLAGS_ADD((u32)(uintptr_t)result.object, 0);
    RETURN_TO_CALLER();
}

/* ── get_sqDistToPoint ── */
typedef struct {
    u32 sqDist;
    u32 dySq;
} SqDistResult;

/* Compute the squared distance to a point stored as an (x, y) pair. */
static SqDistResult sq_dist_to_point(u32 x, u32 y, const u32 *point) {
    u32 dx = point[0] - x;
    u32 dy = point[1] - y;
    u32 dySq = dy * dy;

    return (SqDistResult){
        .sqDist = dx * dx + dySq,
        .dySq = dySq,
    };
}

Next get_sqDistToPoint(void) {
    SqDistResult d = sq_dist_to_point(R0, R1, G(u32, R3));
    R0 = d.sqDist;
    R1 = d.dySq;
    RETURN_TO_CALLER();
}

/* ── battle_startObjectInvisible ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_startObjectInvisible(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum { SOUND_BATTLE_INVISIBLE = 0x93 };

/* Start the object's flashing-invisibility timer, set its invisible flag and
 * play the sound effect. Returns the object's collision data. */
CollisionData *make_object_invisible(u32 timer, BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    collision->FlashingInvisTimer = timer;

    SetFlagResult invis = object_set_flag1(OBJECT_FLAGS_INVIS, object);

    /* the sound's parameter is the updated object flags word */
    call_PlaySoundEffect_battle_startObjectInvisible(SOUND_BATTLE_INVISIBLE, invis.flags);

    return invis.collisionData;
}

/* Make a battle object invisible. */
void start_object_invisible(u32 timer, BattleObject *object) {
    make_object_invisible(timer, object);
}

/* battle_startObjectInvisible(r4 = invisibility timer, r5 = battle object) -> r1 = its collision data */
Next battle_startObjectInvisible(void) {
    R1 = (u32)(uintptr_t)make_object_invisible(R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_onHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum {
    HIT_RECORD_SIZE = 0x1D0,
    HIT_TALLY_OFFSET = 0x36,
    INVINCIBLE_HIT_SOUND = 0x157,
    HIT_IMPACT_SOUND = 0x90,
    HIT_EFFECT_HEIGHT = 48 << 16, /* 48 pixels in 16.16 fixed point */
};

/* One of the fixed-stride records at unk_2036120, layout as this function uses it: halfword damage tallies. */
typedef struct {
    u8 pad_00[HIT_TALLY_OFFSET];
    u16 DamageTally[(HIT_RECORD_SIZE - HIT_TALLY_OFFSET) / sizeof(u16)];
} HitTallyRecord;

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_getEntryPtr_2036120_1D0_802E070(u32 index) {
    return (u32)(uintptr_t)entry_slot_address(index, (u8 *)&unk_2036120).sum;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_onHit(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_onHit;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_onHit call_object_getCoordinatesForPanels_battle_onHit(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_onHit){result.x, result.y};
}

DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_battle_onHit(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);
typedef struct {
    u32 value;
    u32 value2;
    u32 value3;
} call_sub_80E1D7A_result_battle_onHit;
/* generated wrapper: battle_spawnType4Object14_80E1D7A calls its typed function spawn_type4_object directly (C values, no guest registers) */
static inline call_sub_80E1D7A_result_battle_onHit call_sub_80E1D7A_battle_onHit(u32 x, u32 y, u32 z, u32 params) {
    SpawnedBattleObject result = spawn_type4_object(x, y, z, params);
    return (call_sub_80E1D7A_result_battle_onHit){result.list_head_or_slot_map, result.neighbor_or_slot_mask,
                                                  result.z_or_pool_end};
}

/* A battle object was hit: tally the damage if it is invincible, else show the impact effect. */
battle_hit_result handle_battle_hit(BattleObject *object) {
    AIAttackVars *attack = (AIAttackVars *)object->AIDataPtr->AttackVars;

    if (attack->IsInvincible) {
        /* Accumulate the hit damage in the alliance's selected damage tally. */
        u32 alliance = object->Alliance;
        u32 entry = call_getEntryPtr_2036120_1D0_802E070(alliance);
        HitTallyRecord *records = (HitTallyRecord *)&unk_2036120;
        HitTallyRecord *record = &records[(entry - A_unk_2036120) / HIT_RECORD_SIZE];
        u32 tallyOffset = HIT_TALLY_OFFSET + sizeof(record->DamageTally[0]) * attack->AttackBoost2;
        u16 *tally = &record->DamageTally[attack->AttackBoost2];
        /* The sub-step index is read as a halfword here. */
        u32 damage = attack->Damage + *(u16 *)&attack->SubStepIndex;
        u32 total = *tally + damage;

        *tally = total;
        call_PlaySoundEffect_battle_onHit(INVINCIBLE_HIT_SOUND, damage);
        /* The results are the tally's offset in its record and the new total. */
        return (battle_hit_result){tallyOffset, total};
    }

    /* Place the hit effect four pixels toward the enemy, 48 pixels above the panel. */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    call_object_getCoordinatesForPanels_result_battle_onHit position =
        call_object_getCoordinatesForPanels_battle_onHit(panelX, panelY);
    u32 direction = call_object_getEnemyDirection_battle_onHit(object);
    u32 hitX = position.x + (direction << 18);
    call_sub_80E1D7A_result_battle_onHit effect = call_sub_80E1D7A_battle_onHit(hitX, position.y, HIT_EFFECT_HEIGHT, 0);

    call_PlaySoundEffect_battle_onHit(HIT_IMPACT_SOUND, effect.value2);
    /* The results are the first and third values left by the effect spawn. */
    return (battle_hit_result){effect.value, effect.value3};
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
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_type4_object(u32 x, u32 y, u32 z, u32 params);

#define STEP_EFFECT_HEIGHT (0x30 << 16)
#define STEP_SOUND         0x90 /* sound effect: forward step */

/* Spawn the step effect slightly ahead of the object (toward the enemy side)
 * and play its sound. */
SpawnedBattleObject spawn_step_forward_effect(BattleObject *obj) {
    PanelPos_object_getCoordinatesForPanels panel_pos = panel_to_screen_coords(obj->PanelX, obj->PanelY);
    u32 enemy_direction = get_alliance_direction_object_getEnemyDirection(obj).direction;
    /* the shift turns the direction (+1/-1) into 4 pixels in 16.16 */
    u32 effect_x = panel_pos.x + (enemy_direction << 18);

    SpawnedBattleObject spawned = spawn_type4_object(effect_x, panel_pos.y, STEP_EFFECT_HEIGHT, 0);

    /* the sound parameter is the second of the values the spawn routine leaves behind */
    play_sound_effect(STEP_SOUND, spawned.neighbor_or_slot_mask);
    return spawned;
}

/* battle_stepObjectForward(r5 = battle object) */
Next battle_stepObjectForward(void) {
    /* the calls may overwrite r4 and r7, which the caller expects to keep */
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    SpawnedBattleObject spawned = spawn_step_forward_effect(G(BattleObject, R5));
    R1 = spawned.list_head_or_slot_map;
    R3 = spawned.z_or_pool_end;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_allianceTickAndSpawnEffects_801050C ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SLOTS_PER_ALLIANCE = 3,
    ALLIANCE_STRIDE_BYTES = 0xC, /* size of one alliance's row of object slots */
    RECOVER_EFFECT_PARAMS = 6
};

/* Battle state's object slots, one row per alliance; layout as this function uses it. */
typedef struct {
    u8 pad_00[oBattleState_BattleObjectList];
    BattleObject *slots[][SLOTS_PER_ALLIANCE];
} BattleStateObjectList_battle_allianceTickAndSpawnEffects_801050C;

/* For each object in the caller's alliance with nonzero HP: set its HP to the maximum, spawn an
 * effect at its position and play a sound.
 * The three pointed-to values are working values shared with the spawn routine, which may change
 * them: they are stored before the spawn and must not be rewritten after it.
 * scratch ends as the row size, an idle object's HP, or what the last spawn left;
 * sound_param is what the spawn hands on to the sound call;
 * depth is changed only when something spawns. */
static void tick_and_spawn_alliance_effects(const BattleObject *object, u32 *scratch, u32 *sound_param, u32 *depth) {
    u32 alliance = object->Alliance;
    BattleObject **row =
        ((BattleStateObjectList_battle_allianceTickAndSpawnEffects_801050C *)eToolkit.BattleStatePtr)->slots[alliance];

    *scratch = ALLIANCE_STRIDE_BYTES;

    for (u32 i = 0; i < SLOTS_PER_ALLIANCE; i++) {
        BattleObject *target = row[i];
        if (target == NULL) {
            continue;
        }

        u32 hp = target->HP;
        *scratch = hp;
        if (hp == 0) {
            continue;
        }

        target->HP = target->MaxHP;

        u32 x = target->XCoord;
        u32 y = target->YCoord;
        u32 z = target->ZCoord;
        *scratch = x;
        *sound_param = y;
        *depth = z;
        spawn_effect_object_0(x, y, z, RECOVER_EFFECT_PARAMS);
        play_sound_effect(SOUND_UNK_8A, *sound_param);
    }
}

/* battle_allianceTickAndSpawnEffects_801050C: 0801050C-08010548 THUMB. Input r5 (battle object). The
 * original pops r4 back from the stack, so it is restored here; r5 is kept across the spawns. */
Next battle_allianceTickAndSpawnEffects_801050C(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    tick_and_spawn_alliance_effects(G(BattleObject, R5), &R1, &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiAddTotalDamageTaken_8010548 ── */
enum { MAX_TOTAL_DAMAGE_TAKEN = 0xFFFF };

/* Add damage to the AI's running total, capped at the 16-bit maximum. */
void add_total_damage_taken(BattleObject *battleObject, u32 damage) {
    AIData *aiData = battleObject->AIDataPtr;
    u32 total = aiData->TotalDamageTaken + damage;

    if ((s32)total > MAX_TOTAL_DAMAGE_TAKEN) {
        total = MAX_TOTAL_DAMAGE_TAKEN;
    }

    aiData->TotalDamageTaken = total;
}

/* battle_aiAddTotalDamageTaken_8010548(r0 = damage, r5 = battle object) -> r4 preserved. */
Next battle_aiAddTotalDamageTaken_8010548(void) {
    add_total_damage_taken(G(BattleObject, R5), R0);
    RETURN_TO_CALLER();
}

/* ── battle_getPlayerTotalDamageTaken ── */
FindPlayerResult find_player_actor(u32 alliance);

/* Total damage the player on the given side has taken in this battle, read from the
 * player's AI data. The original does not check for a missing player object. */
u32 get_player_total_damage_taken(u32 alliance) {
    BattleObject *player = find_player_actor(alliance).actor;
    return player->AIDataPtr->TotalDamageTaken;
}

/* battle_getPlayerTotalDamageTaken(r0 = alliance) -> r0 = total damage taken */
Next battle_getPlayerTotalDamageTaken(void) {
    R0 = get_player_total_damage_taken(R0);
    RETURN_TO_CALLER();
}

/* ── ai_useChipAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r3;
} call_ClearAIDataUnk0x48Flag_result;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result call_ClearAIDataUnk0x48Flag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result){R1, R3};
}

typedef struct {
    u32 r3, r4;
    BattleObject *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
    bool c, v;
} call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){R3,  R4,           G(BattleObject, R5), R6, R7, R8, R9, R10, R11,
                                          R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: object_clearCollisionFlags2AndHalfwords80_800E9FA has no typed C interface yet */
static inline void call_sub_800E9FA(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_clearCollisionFlags2AndHalfwords80_800E9FA);
}

typedef struct {
    u32 r0, r1, r2, r3;
} call_getTable2036720EntryFields_802CE78_result;
/* register form: generated wrapper: getTable2036720EntryFields_802CE78 has no typed C interface yet */
static inline call_getTable2036720EntryFields_802CE78_result call_getTable2036720EntryFields_802CE78(u32 r0) {
    R0 = r0;
    GUEST_CALL(getTable2036720EntryFields_802CE78);
    return (call_getTable2036720EntryFields_802CE78_result){R0, R1, R2, R3};
}

typedef struct {
    u32 r0;
} call_battle_networkInvert_result_ai_useChipAttack;
/* register form: generated wrapper: battle_networkInvert has no typed C interface yet */
static inline call_battle_networkInvert_result_ai_useChipAttack call_battle_networkInvert_ai_useChipAttack(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_networkInvert);
    return (call_battle_networkInvert_result_ai_useChipAttack){R0};
}

typedef struct {
    u32 r3, r4;
    BattleObject *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
} call_submenu_refreshChipListLine_result;
/* register form: generated wrapper: submenu_refreshChipListLine has no typed C interface yet */
static inline call_submenu_refreshChipListLine_result call_submenu_refreshChipListLine(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(submenu_refreshChipListLine);
    return (call_submenu_refreshChipListLine_result){R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2;
    bool z, n, c, v;
} call_object_setAttack0_result;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result call_object_setAttack0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result){R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_ai_chipAttackDispatch_result;
/* register form: generated wrapper: ai_chipAttackDispatch has no typed C interface yet */
static inline call_ai_chipAttackDispatch_result call_ai_chipAttackDispatch(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                                                                           u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    return (call_ai_chipAttackDispatch_result){
        R0, R1, R2, R3, R4, R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_ai_dispatchChipAttackByElement_result;
/* register form: generated wrapper: ai_dispatchChipAttackByElement has no typed C interface yet */
static inline call_ai_dispatchChipAttackByElement_result call_ai_dispatchChipAttackByElement(u32 r2, u32 r3, u32 r4,
                                                                                             u32 r5, u32 r6, u32 r7,
                                                                                             u32 r8, u32 r9, u32 r11,
                                                                                             u32 r12) {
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
    return (call_ai_dispatchChipAttackByElement_result){
        R0, R1, R2, R3, R4, R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_sub_80EED56_result;
/* register form: generated wrapper: aiAttack_dispatchBurrowStep_80EED56 has no typed C interface yet */
static inline call_sub_80EED56_result call_sub_80EED56(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9,
                                                       u32 r11, u32 r12) {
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
    GUEST_CALL(aiAttack_dispatchBurrowStep_80EED56);
    return (call_sub_80EED56_result){
        R0, R1, R2, R3, R4, R5, R6, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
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
void use_chip_attack(u32 chip_flags, u32 use_delay, u32 difficulty_tier, BattleObject *battle, u32 r4, u32 r6, u32 r8,
                     u32 r9, u32 r11, u32 r12) {
    AIData *ai_data = G(AIData, G(BattleObject, battle)->AIDataPtr);
    battle->RelatedObject1Ptr = NULL;
    ai_data->TempAttackObjectPtr = NULL;

    AIAttackVars *attack = G(AIAttackVars, (uintptr_t)ai_data + 0xA0); /* AI attack-variables block (r7) */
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

    call_getTable2036720EntryFields_802CE78_result entry = call_getTable2036720EntryFields_802CE78(battle->Alliance);
    r3 = entry.r3;
    attack->DamageAndExtraDamage = entry.r1;
    attack->AttackBoost = entry.r2;
    attack->ChipID = entry.r0;
    attack->HitElementFlags = 0;
    attack->ChipUseDelay = use_delay;
    attack->AttackVariant = difficulty_tier;

    /* Under network play, refresh the chip list when a valid chip was chosen. */
    if (call_battle_networkInvert_ai_useChipAttack(battle->Alliance).r0 != 0) {
        u16 chip_id = attack->ChipID;
        if (chip_id != 0) {
            call_submenu_refreshChipListLine_result list =
                call_submenu_refreshChipListLine(chip_id, attack->Damage, attack->AttackBoost);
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
        call_ai_dispatchChipAttackByElement(r2, r3, r4, (u32)(uintptr_t)battle, r6, (u32)(uintptr_t)attack, r8, r9, r11,
                                            r12);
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
typedef struct {
    u32 r1, r3;
} call_ClearAIDataUnk0x48Flag_result_ai_beginAttack;
/* register form: generated wrapper: ClearAIDataUnk0x48Flag has no typed C interface yet */
static inline call_ClearAIDataUnk0x48Flag_result_ai_beginAttack call_ClearAIDataUnk0x48Flag_ai_beginAttack(u32 r0,
                                                                                                           u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(ClearAIDataUnk0x48Flag);
    return (call_ClearAIDataUnk0x48Flag_result_ai_beginAttack){R1, R3};
}

DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
/* generated wrapper: dispatch_801DACC calls its typed function run_update_handlers_dispatch_801DACC directly (C values, no guest registers) */
static inline void call_dispatch_801DACC_ai_beginAttack(u32 requested) {
    run_update_handlers_dispatch_801DACC(requested, false);
}

void reset_collision_state_sub_800E9FA(BattleObject *obj);
/* generated wrapper: object_clearCollisionFlags2AndHalfwords80_800E9FA calls its typed function reset_collision_state_sub_800E9FA directly (C values, no guest registers) */
static inline void call_sub_800E9FA_ai_beginAttack(BattleObject *obj) {
    reset_collision_state_sub_800E9FA(obj);
}

InvertResult battle_network_invert(u32 value);
/* generated wrapper: battle_networkInvert calls its typed function battle_network_invert directly (C values, no guest registers) */
static inline u32 call_battle_networkInvert_ai_beginAttack(u32 value) {
    return battle_network_invert(value).result;
}

typedef struct {
    u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_submenu_refreshChipListLine_result_ai_beginAttack;
/* register form: generated wrapper: submenu_refreshChipListLine has no typed C interface yet */
static inline call_submenu_refreshChipListLine_result_ai_beginAttack call_submenu_refreshChipListLine_ai_beginAttack(
    u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(submenu_refreshChipListLine);
    return (call_submenu_refreshChipListLine_result_ai_beginAttack){R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_ai_beginAttack call_object_setAttack0_ai_beginAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_ai_beginAttack){
        R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Attack-setup pass for an AI object: clears its temp attack pointers, resets the AI attack variables
 * from the arguments, and starts the attack animation. */
#define AI_ATTACK_VARS_OFFSET_ai_beginAttack 0xA0 /* attack vars sit inside the AI data block */
#define AI_CLEAR_UNK48_MASK                  0x810
#define ATTACK_SETUP_FLAGS                   0x40
#define ATTACK_ID_ALT                        0x47
#define ATTACK_ID_DEFAULT                    0x48
#define ATTACK_FLAG_ALT_ID                   0x200

call_object_setAttack0_result_ai_beginAttack begin_ai_attack(u32 attackFlags, u32 chipUseDelay, u32 difficultyTier,
                                                             u32 damage, BattleObject *obj) {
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
    attack->HitElementFlags = 0;
    attack->ChipUseDelay = chipUseDelay;
    attack->AttackVariant = difficultyTier;

    /* If the object's network is inverted and a chip is selected, refresh its chip list line. */
    if (call_battle_networkInvert_ai_beginAttack(obj->Alliance) != 0) {
        u32 chipId = attack->ChipID;
        if (chipId != 0) {
            call_submenu_refreshChipListLine_ai_beginAttack(chipId, attack->Damage, attack->AttackBoost);
        }
    }

    /* Start the attack animation: the alternate ID if the flag bit is set, else the default. */
    if (attackFlags & ATTACK_FLAG_ALT_ID) {
        return call_object_setAttack0_ai_beginAttack(ATTACK_ID_ALT, (u32)(uintptr_t)obj);
    }
    return call_object_setAttack0_ai_beginAttack(ATTACK_ID_DEFAULT, (u32)(uintptr_t)obj);
}

/* Note: the callee's N/Z/C/V are not carried over here. The SET_FLAGS_* macros take a value, not the
 * callee's flag booleans, so the flag outputs are not reproduced. */
Next ai_beginAttack(void) {
    call_object_setAttack0_result_ai_beginAttack res = begin_ai_attack(R0, R1, R2, R3, G(BattleObject, R5));
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── battle_lowHPTileTrigger_8010660 ── */
u32 get_battle_effects_GetBattleEffects(void);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
PanelSpawnResult_sub_80E90FE spawn_panel_object_sub_80E90FE(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *owner,
                                                            u32 damageCounterDisabler, u32 chipId);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);

/* battle_lowHPTileTrigger_8010660 (08010660): if the battle enables the trigger and the
 * navi's object is at low HP, disarm the navi's trigger flag, spawn the tile object at
 * its panel and queue the effect request. The result is 1 if it fired, else 0. */

enum {
    EFFECT_LOW_HP_TILES = 0x08,      /* battle-effects bit that enables the trigger */
    NAVI_STAT_TRIGGER_OFFSET = 0x0D, /* navi stat byte read and written by this trigger */
    NAVI_STAT_TRIGGER_FLAG = 0x04,   /* set while the trigger is armed; cleared when it fires */
    NAVI_STAT_NO_VALUE = 0xFF,       /* navi stat lookup returned nothing */
    TILE_OBJECT_ELEMENT = 0,
    TILE_OBJECT_SPAWN_Z = 0,
    TILE_OBJECT_SPAWN_PARAMS = 2,
    TILE_OBJECT_COUNTER_DISABLER = 0,
    TILE_OBJECT_CHIP_ID = 0x17B, /* chip id given to the spawned object */
    TILE_EFFECT_REQUEST_KIND = 1
};

/* The three kept values belong to the caller and are handed back unchanged. */
LowHPTileResult trigger_low_hp_tile(BattleObject *battleObj, u32 keptFirst, u32 keptSecond, u32 keptThird) {
    /* Exit taken whenever the trigger does not fire. */
    LowHPTileResult notFired = {0, 0, keptFirst, battleObj, keptSecond, keptThird};

    /* The battle must enable the trigger. */
    if ((get_battle_effects_GetBattleEffects() & EFFECT_LOW_HP_TILES) == 0) {
        return notFired;
    }

    /* The navi stat must exist and have its trigger flag armed. */
    u8 triggerStat = get_alliance_navi_stats_byte(battleObj, NAVI_STAT_TRIGGER_OFFSET);
    if (triggerStat == NAVI_STAT_NO_VALUE || (triggerStat & NAVI_STAT_TRIGGER_FLAG) == 0) {
        return notFired;
    }

    /* Only fire when HP is at or below a quarter of max HP. */
    u32 quarterMaxHP = battleObj->MaxHP >> 2;
    u32 hp = battleObj->HP;
    if (quarterMaxHP < hp) {
        return notFired;
    }

    /* Disarm the trigger flag so it fires only once. */
    u8 disarmedStat = get_alliance_navi_stats_byte(battleObj, NAVI_STAT_TRIGGER_OFFSET) & ~NAVI_STAT_TRIGGER_FLAG;
    set_navi_stats_byte_for_object(battleObj, NAVI_STAT_TRIGGER_OFFSET, disarmedStat);

    /* Spawn the tile object at the navi's panel. */
    u32 panelX = battleObj->PanelX;
    u32 panelY = battleObj->PanelY;
    PanelSpawnResult_sub_80E90FE spawned = spawn_panel_object_sub_80E90FE(
        panelX, panelY, TILE_OBJECT_ELEMENT, TILE_OBJECT_SPAWN_Z, TILE_OBJECT_SPAWN_PARAMS, battleObj,
        TILE_OBJECT_COUNTER_DISABLER, TILE_OBJECT_CHIP_ID);

    /* Queue the effect request for the owner's side, carrying the spawned object. */
    u32 alliance = spawned.owner->Alliance;
    queue_effect_with_head(alliance, TILE_EFFECT_REQUEST_KIND, (uintptr_t)spawned.object, (uintptr_t)spawned.owner);

    return (LowHPTileResult){1, 0, keptFirst, spawned.owner, keptSecond, keptThird};
}

Next battle_lowHPTileTrigger_8010660(void) {
    u32 object = R5;
    LowHPTileResult res = trigger_low_hp_tile(G(BattleObject, R5), R4, R6, R7);
    R0 = res.r0;
    R4 = res.r4;
    R5 = object;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_applyInvisibleClear_80106C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_applyInvisibleClear_80106C0(void) {
    return get_battle_effects_GetBattleEffects();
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

FindPlayerResult find_player_actor(u32 alliance);
PanelSpawnResult_sub_80E90FE spawn_panel_object_sub_80E90FE(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *owner,
                                                            u32 damageCounterDisabler, u32 chipId);

QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);
/* generated wrapper: battle_queueEffectRequest calls its typed function queue_effect_with_head directly (C values, no guest registers) */
static inline u32 call_battle_queueEffectRequest_battle_applyInvisibleClear_80106C0(u32 effect_id, u32 kind,
                                                                                    u32 payload, u32 unused_r4,
                                                                                    u32 aux) {
    return queue_effect_with_head(effect_id, kind, payload, aux).r3;
}

enum { INVISIBLE_CLEAR_CHIP_ID = 0x17A }; /* chip ID the clear effect carries */

/* Effect-flag bit checked by GetBattleEffects. */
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

/* Clears the invisible bit on the opposing navi when the chip allows it, then
 * spawns the clear effect at that navi's panel and queues its request.
 * The result is 1 when the bit was cleared, else 0. The queue value is returned
 * as passed in on the early-out paths, and the caller's held values always
 * come back as passed in. */
InvisibleClearRegs apply_invisible_clear(u32 chip_index, u32 queue_value, u32 held_first, BattleObject *battle,
                                         u32 held_second, u32 held_third) {
    InvisibleClearRegs not_cleared = {0, queue_value, held_first, battle, held_second, held_third};

    u32 effects = call_GetBattleEffects_battle_applyInvisibleClear_80106C0();
    if ((effects & EFFECT_INVISIBLE_CLEAR_BIT) == 0) {
        return not_cleared;
    }

    /* Check the opposing navi's invisibility flag. */
    u32 opposing = battle->Alliance ^ 1u;
    u32 first = call_GetBattleNaviStatsByte(opposing, NAVI_STAT_INVISIBLE_INDEX);
    if (first == NAVI_STAT_NONE_battle_applyInvisibleClear_80106C0 || (first & NAVI_STAT_INVISIBLE_BIT) == 0) {
        return not_cleared;
    }

    /* The chip must be one that can clear invisibility. */
    Rec_apply_invisible_clear_chip *chip = call_getChip8021DA8_battle_applyInvisibleClear_80106C0(chip_index);
    u32 chip_type = chip->unk_07;
    if (chip_type != CHIP_TYPE_A && chip_type != CHIP_TYPE_B) {
        return not_cleared;
    }

    /* Clear the invisible bit and write the stat back. */
    u32 stat = call_GetBattleNaviStatsByte(opposing, NAVI_STAT_INVISIBLE_INDEX);
    u32 new_stat = stat & ~NAVI_STAT_INVISIBLE_BIT;
    call_SetBattleNaviStatsByte_battle_applyInvisibleClear_80106C0(opposing, NAVI_STAT_INVISIBLE_INDEX, new_stat);

    /* Find the opposing player's object and spawn the clear effect at its panel. */
    BattleObject *player = find_player_actor(opposing).actor;
    u32 panel_x = player->PanelX;
    u32 panel_y = player->PanelY;
    PanelSpawnResult_sub_80E90FE spawned =
        spawn_panel_object_sub_80E90FE(panel_x, panel_y, 0, 0, 1, player, 0, INVISIBLE_CLEAR_CHIP_ID);
    u32 queued = call_battle_queueEffectRequest_battle_applyInvisibleClear_80106C0(
        spawned.owner->Alliance, 1, (uintptr_t)spawned.object, 1, (uintptr_t)spawned.owner);

    return (InvisibleClearRegs){1, queued, held_first, battle, held_second, held_third};
}

/* battle_applyInvisibleClear_80106C0(r0 = chip index, r5 = battle object) -> r0 */
Next battle_applyInvisibleClear_80106C0(void) {
    InvisibleClearRegs out = apply_invisible_clear(R0, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = out.r0;
    R4 = out.r4;
    R5 = (u32)(uintptr_t)out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_stealChipFromEnemyNavi_8010740 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battleObject_stealChipFromEnemyNavi_8010740(void) {
    return get_battle_effects_GetBattleEffects();
}

void store_navi_stats_byte(u32 alliance, u32 offset, u32 value);
/* generated wrapper: SetBattleNaviStatsByte calls its typed function store_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte(u32 alliance, u32 offset, u32 value) {
    store_navi_stats_byte(alliance, offset, value);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
FindPlayerResult find_player_actor(u32 alliance);
PanelSpawnResult_sub_80E90FE spawn_panel_object_sub_80E90FE(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                            u32 spawnParams, BattleObject *owner,
                                                            u32 damageCounterDisabler, u32 chipId);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);

enum {
    STEAL_EFFECT_CHIP_ID = 0x179,    /* chip ID the steal effect carries */
    BATTLE_EFFECT_CHIP_STEAL = 0x08, /* GetBattleEffects bit: chip stealing enabled */
    NAVI_STAT_STEAL_INDEX = 0x0D,    /* navi stats byte holding the steal flags */
    NAVI_STAT_NONE = 0xFF,           /* byte value meaning no navi data */
    NAVI_STAT_STEAL_BIT = 0x01,      /* set while a steal is pending; cleared when it is taken */
    CHIP_FLAG_STEALABLE = 0x02,      /* chip may be stolen */
    STEAL_REQUEST_KIND = 1           /* type of the queued effect request */
};

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x16];
    u8 Flags;
} StealableChipRecord;

/* Outcome of a steal attempt: whether a chip was taken, and the carry and overflow flags. */

/* Steal a chip from the opposing navi: needs the steal effect enabled, a pending
 * steal bit on the opponent's navi, and a stealable chip. Clears the steal bit
 * and queues the steal effect on the target's panel. */
ChipStealOutcome try_steal_chip_from_enemy_navi(u32 chip_index, BattleObject *self_obj, bool carry, bool overflow) {
    ChipStealOutcome outcome = {0, carry, overflow};

    u32 effects = call_GetBattleEffects_battleObject_stealChipFromEnemyNavi_8010740();
    if ((effects & BATTLE_EFFECT_CHIP_STEAL) == 0) {
        return outcome;
    }

    /* The opponent is the other alliance. */
    u32 opponent = self_obj->Alliance ^ 1;
    u32 steal_flags = get_navi_stats_byte_GetBattleNaviStatsByte(opponent, NAVI_STAT_STEAL_INDEX);
    /* Flags of the comparison with the "no navi data" value. */
    outcome.carry = steal_flags >= NAVI_STAT_NONE;
    outcome.overflow = false;
    if (steal_flags == NAVI_STAT_NONE) {
        return outcome;
    }
    if ((steal_flags & NAVI_STAT_STEAL_BIT) == 0) {
        return outcome;
    }

    /* The chip being stolen must allow it. */
    ChipDataPtr chip = chip_data_ptr_getChip8021DA8(chip_index);
    u32 chip_flags = ((const StealableChipRecord *)chip.addr)->Flags;
    u32 record_address = chip.offset + chip.base;
    /* Flags of the chip record address addition. */
    outcome.carry = record_address < chip.base;
    outcome.overflow = ((~(chip.offset ^ chip.base) & (chip.offset ^ record_address)) >> 31) != 0;
    if ((chip_flags & CHIP_FLAG_STEALABLE) == 0) {
        return outcome;
    }

    /* Clear the pending steal bit. */
    u32 pending_flags = get_navi_stats_byte_GetBattleNaviStatsByte(opponent, NAVI_STAT_STEAL_INDEX);
    call_SetBattleNaviStatsByte(opponent, NAVI_STAT_STEAL_INDEX, pending_flags & ~NAVI_STAT_STEAL_BIT);

    /* Spawn the steal effect on the target's panel and queue its request. */
    BattleObject *target = find_player_actor(opponent).actor;
    u32 panel_x = target->PanelX;
    u32 panel_y = target->PanelY;
    u32 chip_param = chip_index << 16;
    PanelSpawnResult_sub_80E90FE effect =
        spawn_panel_object_sub_80E90FE(panel_x, panel_y, 0, 0, chip_param, target, 0, STEAL_EFFECT_CHIP_ID);

    u32 target_alliance = effect.owner->Alliance;
    queue_effect_with_head(target_alliance, STEAL_REQUEST_KIND, (uintptr_t)effect.object, chip_param);
    /* Queuing the request leaves carry and overflow clear. */
    outcome.carry = false;
    outcome.overflow = false;
    outcome.stolen = 1;
    return outcome;
}

/* battleObject_stealChipFromEnemyNavi_8010740(r0 = chip index, r5 = self object)
 * -> r0 = 1 if a chip was stolen, else 0 */
Next battleObject_stealChipFromEnemyNavi_8010740(void) {
    ChipStealOutcome outcome = try_steal_chip_from_enemy_navi(R0, G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = outcome.stolen;
    cpu.c = outcome.carry;
    cpu.v = outcome.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_IsNoCustomPlusActive_80107C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects();
}

/* Battle effect bit that disables the custom-plus setup (tst against 8). */
#define BATTLE_EFFECT_NO_CUSTOM_PLUS 0x8u

/* Status returned when the custom-plus setup is disabled. */
#define CUSTOM_PLUS_STATUS_DISABLED 3u

/* Returns CUSTOM_PLUS_STATUS_DISABLED if the no-custom-plus effect bit is set in the battle effects, else 0. */
u32 no_custom_plus_status(void) {
    u32 effects = call_GetBattleEffects();
    if (effects & BATTLE_EFFECT_NO_CUSTOM_PLUS) {
        return CUSTOM_PLUS_STATUS_DISABLED;
    }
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

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
/* generated wrapper: getEntryPtr_2036120_1D0_802E070 calls its typed function entry_slot_address directly (C values, no guest registers) */
static inline u32 call_get_alliance_entry(u8 alliance) {
    return (u32)(uintptr_t)entry_slot_address(alliance, (u8 *)&unk_2036120).sum;
}

/* One 0x1D0-byte per-alliance record of the array at unk_2036120; layout as this function uses it. */
typedef struct {
    u8 unk_00; /* the counters only tick while this is nonzero */
    u8 pad_01[0x2D];
    u16 unk_2E;
    u8 pad_30[0x0A];
    u16 unk_3A;
    u16 unk_3C;
    u8 pad_3E[0x192];
} AllianceEntry;

/* Decrement an 8-bit counter in place if it is currently nonzero. */
static void tick_down_u8(u8 *counter) {
    u8 v = *counter;
    if (v != 0) {
        *counter = v - 1;
    }
}

/* Decrement a 16-bit counter in place if it is currently nonzero. */
static void tick_down_u16(u16 *counter) {
    u16 v = *counter;
    if (v != 0) {
        *counter = v - 1;
    }
}

/* Per-frame battle-object housekeeping.
 *
 * If battle time is stopped, do nothing. Otherwise tick down the AI's chip
 * lockout and alternate chip-use delay timers, then tick down the alliance
 * entry's three counters if the entry's first byte is nonzero.
 * The caller's value is returned unchanged on every path. */
u32 per_frame_ai_update(u32 preserved_value, BattleObject *battle_object_ptr) {
    if (call_battle_is_time_stopped()) {
        return preserved_value;
    }

    AIData *ai_data_ptr = battle_object_ptr->AIDataPtr;
    tick_down_u8(&ai_data_ptr->ChipLockoutTimer);
    tick_down_u8(&ai_data_ptr->BLeftCooldownTimer);

    u8 alliance = battle_object_ptr->Alliance;
    /* The original looks up the entry's address here; the same entry is indexed from the typed array below. */
    call_get_alliance_entry(alliance);
    AllianceEntry *entries = (AllianceEntry *)&unk_2036120;
    AllianceEntry *entry = &entries[alliance];

    if (entry->unk_00 == 0) {
        return preserved_value;
    }

    tick_down_u16(&entry->unk_2E);
    tick_down_u16(&entry->unk_3A);
    tick_down_u16(&entry->unk_3C);

    return preserved_value;
}

Next battle_tickBattleObject_80107D4(void) {
    R4 = per_frame_ai_update(R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_addNaviStatByteAndSpawnArmEffect ── */
NaviStatsByte read_navi_stats_byte(u32 alliance, u32 offset);
void store_navi_stats_byte(u32 alliance, u32 offset, u32 value);
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    NAVI_STATS_ATTACK_OFFSET = 1,
    ATTACK_STAT_OVERFLOW = 10, /* totals from here on are capped */
    ATTACK_STAT_MAX = 9,
    ARM_ATTACHMENT_POSE = 0x20,
    ATTACK_BOOST_EFFECT = 0x31,
    ATTACK_BOOST_SOUND = 0x119
};

/* Adds `addend` (low byte) to the Attack stat of the battle object's side, capped at 9.
 * Then spawns the arm effect at the object's arm position and plays the arm sound.
 * Returns the Z coordinate the effect was spawned at. */
static u32 add_navi_stat_and_spawn_arm_effect(u32 addend,
                                              Rec_add_navi_stat_and_spawn_arm_effect_battleObject *battleObject) {
    u32 currentAttack = read_navi_stats_byte(battleObject->Alliance, NAVI_STATS_ATTACK_OFFSET).value;
    s32 newAttack = currentAttack + (addend & 0xFF);
    if (newAttack >= ATTACK_STAT_OVERFLOW) {
        newAttack = ATTACK_STAT_MAX;
    }
    store_navi_stats_byte(battleObject->Alliance, NAVI_STATS_ATTACK_OFFSET, newAttack);

    /* The object's three coordinate words are read before the arm lookup. */
    u32 objectX = battleObject->unk_34;
    u32 objectY = battleObject->unk_38;
    u32 objectZ = battleObject->unk_3C;

    ArmPosition_getBattleArmPositionMaybe_8018810 armOffset = get_battle_arm_position(
        battleObject->NameID, ARM_ATTACHMENT_POSE, battleObject->Alliance, battleObject->DirectionFlip);

    /* The arm offsets go into the high halfword of the coordinates; the vertical one raises Z. */
    u32 effectX = objectX + (armOffset.x << 16);
    u32 effectZ = objectZ + (armOffset.y << 16);
    spawn_effect_object_0(effectX, objectY, effectZ, ATTACK_BOOST_EFFECT);

    /* The effect's Y coordinate is also what the sound call receives as its parameter. */
    play_sound_effect(ATTACK_BOOST_SOUND, objectY);
    return effectZ;
}

/* battle_addNaviStatByteAndSpawnArmEffect: r4 = addend, r5 = battle object -> r3 = effect Z.
 * r1 stays as the calls leave it; r4 and r5 are kept for the caller. */
Next battle_addNaviStatByteAndSpawnArmEffect(void) {
    u32 savedAddend = R4;
    u32 object = R5;
    R3 = add_navi_stat_and_spawn_arm_effect(R4, G(Rec_add_navi_stat_and_spawn_arm_effect_battleObject, R5));
    R4 = savedAddend;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C ── */
void set_secondary_element_weakness(BattleObject *battle_object, u8 weakness);
/* generated wrapper: battleObject_SetSecondaryElementWeakness_8019F9E calls its typed function set_secondary_element_weakness directly (C values, no guest registers) */
static inline void call_battleObject_SetSecondaryElementWeakness_8019F9E(u32 weakness, BattleObject *battle_object) {
    set_secondary_element_weakness(battle_object, (u8)weakness);
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 battle_object_set_element(BattleObject *object, u32 element);

/* battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C: 0801086C-080108FC THUMB, bn6f asm00_2.s:4206
 * Looks up the primary and secondary element of a battle object's navi stats, applies
 * the element, then applies the secondary weakness from the stat tables. */

/* Navi stat byte offsets read by get_alliance_navi_stats_byte. */
#define NAVI_STAT_PRIMARY_ELEMENT   0x29
#define NAVI_STAT_SECONDARY_ELEMENT 0x2C
#define NAVI_STAT_FALLBACK_ELEMENT  0x10

ElementWeaknessSetup apply_navi_element_weakness(BattleObject *battle_object) {
    BattleObject *object_address = battle_object;
    u32 element;
    u32 weakness_index;
    ElementWeaknessSetup setup;

    /* Element: the primary stat indexes the element table; if it is zero, try the
     * secondary stat; if that is also zero, use the fallback stat as the element. */
    u32 primary_index = get_alliance_navi_stats_byte(object_address, NAVI_STAT_PRIMARY_ELEMENT);
    if (primary_index != 0) {
        element = byte_80108B8[primary_index];
    } else {
        u32 secondary_index = get_alliance_navi_stats_byte(object_address, NAVI_STAT_SECONDARY_ELEMENT);
        if (secondary_index != 0) {
            element = byte_80108B8[secondary_index];
        } else {
            element = get_alliance_navi_stats_byte(object_address, NAVI_STAT_FALLBACK_ELEMENT);
        }
    }
    setup.set_element_result = battle_object_set_element(battle_object, element);

    /* Secondary weakness: the secondary stat indexes the weakness table; if it is
     * zero, fall back to the primary stat. */
    weakness_index = get_alliance_navi_stats_byte(object_address, NAVI_STAT_SECONDARY_ELEMENT);
    setup.has_secondary_stat = weakness_index != 0;
    if (!setup.has_secondary_stat) {
        weakness_index = get_alliance_navi_stats_byte(object_address, NAVI_STAT_PRIMARY_ELEMENT);
    }
    call_battleObject_SetSecondaryElementWeakness_8019F9E(byte_80108D1[weakness_index], battle_object);
    return setup;
}

/* Thin adapter: r5 = battle object. C and V are those of comparing a non-zero secondary
 * stat with zero, else what the fallback stat lookup left. */
Next battleObject_setupSecondaryElementWeaknessFromNaviStats_801086C(void) {
    ElementWeaknessSetup setup = apply_navi_element_weakness(G(BattleObject, R5));
    cpu.c = setup.has_secondary_stat || CARRY_FLAG();
    cpu.v = !setup.has_secondary_stat && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── battle_processChipRangeInHand ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);

call_sub_8010940_result sweep_slots(u32 start, AIAttackVars *r7);

/* A battle hand's chip list, layout as this function uses it. */
typedef struct {
    u8 StartIndex;
    u8 pad_01;
    u16 ChipIds[];
} BattleHandChipList;

enum {
    CHIP_LIST_END_battle_processChipRangeInHand = 0xFFFF,
    REMOVED_CHIP_ID_FIRST = 0x190,
    REMOVED_CHIP_ID_LAST = 0x19A
};

/* Walk a battle hand's chip list from its start index up to the end marker. A chip in the
 * removed ID range is taken out by shifting the later hand entries down, so the same index
 * is read again. Any other chip advances the index. */
void process_chip_range_in_hand(u32 slot) {
    BattleHandChipList *hand = (BattleHandChipList *)get_battle_hand_addr_getBattleHandAddr_8010018(slot).entry_address;
    u32 index = hand->StartIndex;

    for (;;) {
        u16 chip_id = hand->ChipIds[index];
        if (chip_id == CHIP_LIST_END_battle_processChipRangeInHand) {
            return;
        }

        if (chip_id >= REMOVED_CHIP_ID_FIRST && chip_id <= REMOVED_CHIP_ID_LAST) {
            sweep_slots(index, (AIAttackVars *)hand);
            continue;
        }
        index++;
    }
}

/* battle_processChipRangeInHand (0x080108FC): no results in registers. The original
 * restores r4, r6 and r7 from its stack before returning, so the adapter saves them
 * on entry and puts them back after the typed call. */
Next battle_processChipRangeInHand(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    process_chip_range_in_hand(R0);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_shiftHandSlotsDown_801092C ── */
void copy_slot_fields(HandSlotArrays *hand, u32 dst, u32 src);

enum {
    HAND_SHIFT_END = 5 /* destination slots below this one are filled from the slot after them */
};

/* Shifts the battle hand down one place: copies slot i+1 over slot i, beginning at `start`,
 * while i stays below HAND_SHIFT_END. At least one slot is always copied.
 * The returned struct is only a placeholder: the shift computes no result. */
call_sub_8010940_result sweep_slots(u32 start, AIAttackVars *attack_vars) {
    HandSlotArrays *hand = (HandSlotArrays *)attack_vars;
    call_sub_8010940_result no_result = {0};
    u32 slot = start;

    do {
        copy_slot_fields(hand, slot, slot + 1);
        slot++;
    } while ((s32)slot < HAND_SHIFT_END);

    return no_result;
}

/* battle_shiftHandSlotsDown_801092C(r0 = start index, r7 = context); r4 and r5 stay as they were */
Next battle_shiftHandSlotsDown_801092C(void) {
    sweep_slots(R0, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── copyParallelArrayEntry_8010940 ── */
/* Copies one hand slot over another: its entry in each of the five 16-bit arrays
 * and the two 8-bit arrays. */
void copy_slot_fields(HandSlotArrays *hand, u32 dst, u32 src) {
    /* 16-bit fields */
    hand->unk_02[dst] = hand->unk_02[src];
    hand->unk_0E[dst] = hand->unk_0E[src];
    hand->unk_1A[dst] = hand->unk_1A[src];
    hand->unk_26[dst] = hand->unk_26[src];
    hand->unk_32[dst] = hand->unk_32[src];

    /* 8-bit fields */
    hand->unk_3E[dst] = hand->unk_3E[src];
    hand->unk_44[dst] = hand->unk_44[src];
}

/* copyParallelArrayEntry_8010940: copies the slot state; r4, r5, r6 and LR are restored by the original. */
Next copyParallelArrayEntry_8010940(void) {
    copy_slot_fields(G(HandSlotArrays, R7), R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_chipEffectDispatcher_80109A4 ── */
/* Chip effect dispatch: the chip's data holds a halfword that is either a plain value or,
 * from CHIP_EFFECT_BASE_VALUE up, selects a handler that computes the value. */
enum {
    CHIP_NONE_ID = 0xFFFF,
    CHIP_EFFECT_BASE_VALUE = 1000,

    /* handler numbers, counted from CHIP_EFFECT_BASE_VALUE */
    EFFECT_MAX_OPPONENT_HP = 0,
    EFFECT_FIRST_RANKED = 1,
    EFFECT_LAST_RANKED = 18,
    EFFECT_CUST_GAUGE_RAMP = 19,
    EFFECT_MISSING_HP = 20,
    EFFECT_PLAYER_HP_MOD_100 = 21,
    EFFECT_HALF_MAX_HP = 22,
    EFFECT_FIRST_CHARGE_ATK = 23,
    EFFECT_LAST_CHARGE_ATK = 44
};

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1A];
    u16 effectValue;
} ChipEffectRecord;

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
OpposingHpResult get_opposing_hp(u32 alliance, u32 listedHp);
RankedChipValue get_ranked_chip_value(u32 chip, u32 counter_row);
CustGaugeRampResult calc_cust_gauge_ramp(u32 entry_arg);
MissingHpResult get_missing_hp_capped(u32 alliance);
PlayerHpMod100 get_player_hp_mod_100(u32 alliance);
u32 half_max_hp_of_target(u32 alliance, u32 *last_slot_value);
u32 charge_power_attack(u32 alliance, u32 chip_id);

/* Value 0 for no chip, the raw effect value when it is below the handler base,
 * otherwise the result of the selected handler. */
ChipEffectResult dispatch_chip_effect(u32 which_chip, u32 alliance, u32 leftover) {
    ChipEffectResult result = {0, leftover};
    if (which_chip == CHIP_NONE_ID) {
        return result;
    }

    ChipDataPtr found = chip_data_ptr_getChip8021DA8(which_chip);
    u32 effect_value = ((const ChipEffectRecord *)found.addr)->effectValue;
    if (effect_value < CHIP_EFFECT_BASE_VALUE) {
        result.value = effect_value;
        return result;
    }

    result.value = which_chip;
    switch (effect_value - CHIP_EFFECT_BASE_VALUE) {
    case EFFECT_MAX_OPPONENT_HP: {
        OpposingHpResult opposing = get_opposing_hp(alliance, leftover);
        result.value = opposing.hp;
        result.leftover = opposing.highest_hp;
        break;
    }
    case EFFECT_FIRST_RANKED ... EFFECT_LAST_RANKED: {
        RankedChipValue ranked = get_ranked_chip_value(which_chip, alliance);
        result.value = ranked.value;
        result.leftover = ranked.threshold;
        break;
    }
    case EFFECT_CUST_GAUGE_RAMP:
        result.value = calc_cust_gauge_ramp(alliance).value;
        break;
    case EFFECT_MISSING_HP:
        result.value = get_missing_hp_capped(alliance).missingHp;
        break;
    case EFFECT_PLAYER_HP_MOD_100:
        result.value = get_player_hp_mod_100(alliance).hpMod100;
        break;
    case EFFECT_HALF_MAX_HP:
        result.value = half_max_hp_of_target(alliance, &result.leftover);
        break;
    case EFFECT_FIRST_CHARGE_ATK ... EFFECT_LAST_CHARGE_ATK:
        result.value = charge_power_attack(alliance, which_chip);
        break;
    default: /* past the handler table: not a valid chip effect */
        break;
    }
    return result;
}

u32 chip_effect_dispatch(u32 which_chip, u32 arg) {
    return dispatch_chip_effect(which_chip, arg, 0).value;
}

/* battle_chipEffectDispatcher_80109A4(r0 = which_chip, r1 = arg) -> r0 */
Next battle_chipEffectDispatcher_80109A4(void) {
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    ChipEffectResult result = dispatch_chip_effect(R0, R1, R3);
    R0 = result.value;
    R3 = result.leftover;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_getMaxOpponentHpCapped500_8010A90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_8010A90(void) {
    return get_battle_effects_GetBattleEffects();
}

FindPlayerResult find_player_actor(u32 alliance);

enum {
    EFFECT_USE_PLAYER_HP = 8, /* battle effects bit: use the other side's player HP */
    HP_CAP = 500,
    ALLIANCE_0_ACTOR_SLOTS = 3,  /* actor slots scanned for alliance 0 */
    SLOTS_FEWER_PER_ALLIANCE = 2 /* so alliance 1 scans a single slot */
};

/* Get the HP of the side opposing `alliance`, capped at 500.
 * Normally this is the highest HP among the listed alive actors.
 * With battle effect 8, it is the opposing player's HP.
 * The second result is the capped highest listed HP; the player HP path returns
 * `listedHp` in it unchanged. */
OpposingHpResult get_opposing_hp(u32 alliance, u32 listedHp) {
    if (call_GetBattleEffects_sub_8010A90() & EFFECT_USE_PLAYER_HP) {
        FindPlayerResult player = find_player_actor(alliance ^ 1);
        u32 playerHp = player.actor->HP;

        if (playerHp > HP_CAP) {
            playerHp = HP_CAP;
        }

        return (OpposingHpResult){playerHp, listedHp};
    }

    /* the member is declared as bytes; it holds actor pointers */
    BattleObject **slot = (BattleObject **)eToolkit.BattleStatePtr->AliveOpponentActors;
    s32 slotsLeft = ALLIANCE_0_ACTOR_SLOTS - SLOTS_FEWER_PER_ALLIANCE * alliance;
    s32 highestHp = 0;

    do {
        BattleObject *actor = *slot;
        if (actor != NULL) {
            s32 actorHp = actor->HP;
            if (actorHp >= highestHp) {
                highestHp = actorHp;
            }
        }
        slot++;
        slotsLeft--;
    } while (slotsLeft > 0);

    if (highestHp > HP_CAP) {
        highestHp = HP_CAP;
    }

    return (OpposingHpResult){highestHp, highestHp};
}

/* battle_getMaxOpponentHpCapped500_8010A90(r1 = alliance) -> r0 = opposing side's HP, capped */
Next battle_getMaxOpponentHpCapped500_8010A90(void) {
    OpposingHpResult result = get_opposing_hp(R1, R3);
    R0 = result.hp;
    R3 = result.highest_hp;
    RETURN_TO_CALLER();
}

/* ── battle_lookupRankedChipValue_8010AE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_get_ranked_chip_value_chip_data *call_getChip8021DA8_sub_8010AE4(u32 which_chip) {
    return G(Rec_get_ranked_chip_value_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

struct PackedBcd playtime_to_bcd(u32 frames, u32 r2_in, u32 r3_in);
/* generated wrapper: memory_bcd_8000D84 calls its typed function playtime_to_bcd directly (C values, no guest registers) */
static inline u32 call_memory_bcd_8000D84_sub_8010AE4(u32 frames) {
    return playtime_to_bcd(frames, 0, 0).packed;
}

enum {
    FIRST_COUNTED_CHIP = 0x3E9, /* number of the chip that gets index 0 */
    COUNTERS_PER_ROW = 20,      /* halfword counters per row of byte_203EB00 */
    NUM_RANKS = 11              /* ten BCD thresholds, plus "above them all" */
};

/* Look up a chip's rank-dependent value: its halfword counter in the given row
 * of byte_203EB00 is converted to BCD and ranked against the thresholds in
 * byte_8010B2C, and that rank picks the entry from the chip's row of
 * byte_8020E54. */
RankedChipValue get_ranked_chip_value(u32 chip, u32 counter_row) {
    RankedChipValue result;

    Rec_get_ranked_chip_value_chip_data *chip_data = call_getChip8021DA8_sub_8010AE4(chip);
    s32 index = chip_data->unk_1A - FIRST_COUNTED_CHIP;

    u32 count = byte_203EB00[counter_row * COUNTERS_PER_ROW + index];
    s32 count_bcd = call_memory_bcd_8000D84_sub_8010AE4(count);

    /* rank = number of thresholds the count exceeds */
    u32 rank = 0;
    do {
        result.threshold = byte_8010B2C[rank];
        if (count_bcd <= (s32)result.threshold) {
            break;
        }
        rank++;
    } while (rank < NUM_RANKS - 1);

    result.value = byte_8020E54[index * NUM_RANKS + rank];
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
typedef struct {
    u32 r4;
    bool z, n;
} call_battle_testFlag0x40_800A8F8_result_battle_calcCustGaugeRamp;
/* register form: generated wrapper: battle_testFlag0x40_800A8F8 has no typed C interface yet */
static inline call_battle_testFlag0x40_800A8F8_result_battle_calcCustGaugeRamp
call_battle_testFlag0x40_800A8F8_battle_calcCustGaugeRamp(void) {
    GUEST_CALL(battle_testFlag0x40_800A8F8);
    return (call_battle_testFlag0x40_800A8F8_result_battle_calcCustGaugeRamp){R4, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    Rec_calc_cust_gauge_ramp_entry *r0;
} call_getEntryPtr_2036120_1D0_802E070_result_battle_calcCustGaugeRamp;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result_battle_calcCustGaugeRamp
call_getEntryPtr_2036120_1D0_802E070_battle_calcCustGaugeRamp(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result_battle_calcCustGaugeRamp){
        G(Rec_calc_cust_gauge_ramp_entry, R0)};
}

/* register form: generated wrapper: GetCustGauge has no typed C interface yet */
static inline u32 call_GetCustGauge(void) {
    GUEST_CALL(GetCustGauge);
    return R0;
}

/* Ramp value for the customs gauge, plus the operands of the final flag-setting ADDS.
 * value: r0 as the original leaves it; leftover: r1 as the original leaves it;
 * flags are those of ADDS(flagLhs, flagRhs), the original's last flag-setting instruction. */

/* BIOS Div (svc 6): returns numerator / denominator. The BIOS also leaves
 * r1 = remainder and r3 = |quotient| in the guest registers. */
static u32 bios_div_battle_calcCustGaugeRamp(
    u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

CustGaugeRampResult calc_cust_gauge_ramp(u32 entry_arg) {
    u32 gauge;
    /* Z set: use the customs gauge directly. Z clear: use the entry's gauge plus 0x1500. */
    if (call_battle_testFlag0x40_800A8F8_battle_calcCustGaugeRamp().z) {
        gauge = call_GetCustGauge();
    } else {
        Rec_calc_cust_gauge_ramp_entry *entry =
            call_getEntryPtr_2036120_1D0_802E070_battle_calcCustGaugeRamp(entry_arg).r0;
        gauge = (u32)entry->unk_28 + 0x1500;
    }

    u32 level = gauge >> 7;

    /* Full gauge: fixed value 10. The original sets flags with cmp level, 0x80;
     * adds level, -0x80 gives the same N, Z, C and V. */
    if (level >= 0x80) {
        return (CustGaugeRampResult){10, level, level, 0xFFFFFF80u};
    }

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
FindPlayerResult find_player_actor(u32 alliance);
typedef struct {
    BattleObject *actor;
    u32 value;
    bool c;
    bool v;
} call_battle_findPlayer_result_battle_getMissingHpCapped;
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline call_battle_findPlayer_result_battle_getMissingHpCapped call_battle_findPlayer_battle_getMissingHpCapped(
    u32 alliance) {
    FindPlayerResult result = find_player_actor(alliance);
    return (call_battle_findPlayer_result_battle_getMissingHpCapped){
        result.actor, 0x10, (u32)result.flags_lhs >= (u32)result.flags_rhs,
        ((((u32)result.flags_lhs ^ (u32)result.flags_rhs) &
          ((u32)result.flags_lhs ^ ((u32)result.flags_lhs - (u32)result.flags_rhs))) >>
         31) != 0};
}

enum { MISSING_HP_CAP = 500 };

/* How much HP the player of the given alliance is missing, capped at 500. */
MissingHpResult get_missing_hp_capped(u32 alliance) {
    MissingHpResult result;
    call_battle_findPlayer_result_battle_getMissingHpCapped found =
        call_battle_findPlayer_battle_getMissingHpCapped(alliance);
    BattleObject *player = found.actor;

    if (player == NULL) {
        result.missingHp = 0;
        result.carry = found.c;
        result.overflow = found.v;
        return result;
    }

    u32 hp = player->HP;
    u32 missing = player->MaxHP - hp;

    if ((s32)missing > MISSING_HP_CAP) {
        result.missingHp = MISSING_HP_CAP;
        result.carry = false;
        result.overflow = false;
    } else {
        /* flags of the comparison with the cap; it cannot overflow */
        result.missingHp = missing;
        result.carry = missing >= MISSING_HP_CAP;
        result.overflow = false;
    }
    return result;
}

Next battle_getMissingHpCapped(void) {
    MissingHpResult result = get_missing_hp_capped(R1);
    R0 = result.missingHp;
    cpu.c = result.carry;
    cpu.v = result.overflow;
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
static inline call_battle_findPlayer_result_battle_getPlayerHpMod100 call_battle_findPlayer_battle_getPlayerHpMod100(
    u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_battle_getPlayerHpMod100){
        R0 ? G(BattleObject, R0) : NULL, R1, R2, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG()};
}

#define SWI_DIV          6
#define HP_DIGIT_MODULUS 100
#define SIGN_BIT_32      0x80000000u
#define UNSIGNED_MAX_32  0xFFFFFFFFu
#define SIGNED_MAX_32    0x7FFFFFFFu

/* BIOS Div: returns the remainder. */
u32 bios_mod(u32 number, u32 divisor) { /* register form: a BIOS call (svc SWI_DIV) (noted by the tool) */
    R0 = number;
    R1 = divisor;
    swi_call(SWI_DIV);
    return R1;
}

/* Return the last two decimal digits of the player's HP, or zero if absent. */
PlayerHpMod100 get_player_hp_mod_100(u32 alliance) {
    PlayerHpMod100 result = {0, 0, 0};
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
u32 get_battle_effects_GetBattleEffects(void);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_getHalfMaxHPofTarget(void) {
    return get_battle_effects_GetBattleEffects();
}

FindPlayerResult find_player_actor(u32 alliance);

/* battle_getHalfMaxHPofTarget (0x08010C06): half the max HP of a target.
 * With the player-target battle effect, the target is the player object of the other
 * alliance (0 if there is none). Otherwise the largest MaxHP among the alive opponents
 * is used. The result is halved and capped at 999. */
enum { EFFECT_TARGETS_PLAYER = 0x8, ALIVE_OPPONENT_SLOTS = 3, HALF_MAX_HP_CAP = 999 };

/* Largest MaxHP among the alive opponent slots (empty slots are skipped).
 * last_slot_value gets the last slot's MaxHP, or 0 if that slot is empty. */
static u32 max_hp_of_alive_opponents(u32 *last_slot_value) {
    /* layout as this function uses it: the bytes hold object pointers */
    BattleObject **opponents = (BattleObject **)eToolkit.BattleStatePtr->AliveOpponentActors;
    u32 max_hp = 0;

    for (u32 i = 0; i < ALIVE_OPPONENT_SLOTS; i++) {
        BattleObject *opponent = opponents[i];
        if (opponent != NULL) {
            u32 hp = opponent->MaxHP;
            *last_slot_value = hp;
            if (hp >= max_hp) {
                max_hp = hp;
            }
        } else {
            *last_slot_value = 0;
        }
    }
    return max_hp;
}

/* last_slot_value is left unchanged when the target is the player object. */
u32 half_max_hp_of_target(u32 alliance, u32 *last_slot_value) {
    u32 max_hp;
    u32 half_hp;

    if ((call_GetBattleEffects_battle_getHalfMaxHPofTarget() & EFFECT_TARGETS_PLAYER) != 0) {
        BattleObject *player = find_player_actor(alliance ^ 1).actor;
        if (player == NULL) {
            return 0;
        }
        max_hp = player->MaxHP;
    } else {
        max_hp = max_hp_of_alive_opponents(last_slot_value);
    }

    half_hp = max_hp >> 1;
    if (half_hp > HALF_MAX_HP_CAP) {
        return HALF_MAX_HP_CAP;
    }
    return half_hp;
}

/* Thin adapter: r1 = alliance; r0 = halved max HP, r3 = last opponent slot's value. */
Next battle_getHalfMaxHPofTarget(void) {
    u32 last_slot_value = R3;
    R0 = half_max_hp_of_target(R1, &last_slot_value);
    R3 = last_slot_value;
    RETURN_TO_CALLER();
}

/* ── battle_chargePwrAtk_8010C50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_battle_chargePwrAtk_8010C50(u32 alliance) {
    return find_player_actor(alliance).actor;
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_charge_power_attack_chip *call_getChip8021DA8_battle_chargePwrAtk_8010C50(u32 which_chip) {
    return G(Rec_charge_power_attack_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

BeastScaledPower add_scaled_base_from_index(u32 index, BattleObject *battle_object);

enum {
    /* subtracted from the chip's value at 0x1A to get the index of its power-attack base entry */
    CHARGE_ATTACK_INDEX_BASE = 0x3FF
};

/* Find the player object on the given side. If there is one, add the scaled
 * power-attack base selected by the chip and return the new total; with no
 * player object, return 0. */
u32 charge_power_attack(u32 alliance, u32 chip_id) {
    BattleObject *player = call_battle_findPlayer_battle_chargePwrAtk_8010C50(alliance);
    if (player == 0) {
        return (uintptr_t)player;
    }

    Rec_charge_power_attack_chip *chip = call_getChip8021DA8_battle_chargePwrAtk_8010C50(chip_id);
    u32 base_index = chip->unk_1A - CHARGE_ATTACK_INDEX_BASE;

    return add_scaled_base_from_index(base_index, player).total;
}

/* battle_chargePwrAtk_8010C50(r0 = chip index, r1 = alliance) -> r0; r5 and r6 keep their entry values */
Next battle_chargePwrAtk_8010C50(void) {
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    R0 = charge_power_attack(R1, R0);
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── getChipScaleOrRaw ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_scale_or_raw_chip_data *call_getChip8021DA8_getChipScaleOrRaw(u32 which_chip) {
    return G(Rec_chip_scale_or_raw_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

struct PackedBcd playtime_to_bcd(u32 frames, u32 r2_in, u32 r3_in);
/* generated wrapper: memory_bcd_8000D84 calls its typed function playtime_to_bcd directly (C values, no guest registers) */
static inline u32 call_memory_bcd_8000D84(u32 frames) {
    return playtime_to_bcd(frames, 0, 0).packed;
}

/* ChipData value halfword: a plain value, or SCALING_CHIP_BASE + n for the
 * n-th chip whose value scales with a counter. */
#define SCALING_CHIP_BASE  0x3E9
#define SCALING_MAX_TIER   10 /* 10 thresholds, 11 tiers */
#define SCALING_TIER_COUNT (SCALING_MAX_TIER + 1)

/* Value of a chip: its raw ChipData value, or for a scaling chip the table entry
 * for the tier its counter has reached. */
u32 chip_scale_or_raw(u32 chip_id) {
    Rec_chip_scale_or_raw_chip_data *chip_data = call_getChip8021DA8_getChipScaleOrRaw(chip_id);
    u32 value = chip_data->unk_1A;

    if (value < SCALING_CHIP_BASE) {
        return value;
    }

    u32 scaling_index = value - SCALING_CHIP_BASE;
    u32 counter = unk_20018C0[scaling_index];
    u32 counter_bcd = call_memory_bcd_8000D84(counter);

    /* The tier is the first BCD threshold the counter does not exceed. */
    u32 tier = 0;
    while (tier < SCALING_MAX_TIER && (s32)counter_bcd > (s32)byte_8010CB8[tier]) {
        tier++;
    }

    /* One row of values per scaling chip, one column per tier. */
    return byte_8020E54[scaling_index * SCALING_TIER_COUNT + tier];
}

/* getChipScaleOrRaw(r0 = chip id) -> r0 */
Next getChipScaleOrRaw(void) {
    R0 = chip_scale_or_raw(R0);
    RETURN_TO_CALLER();
}

/* ── getChipField1AOrTableLookup ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

/* getChipField1AOrTableLookup: 08010CE0-08010D04 THUMB, bn6f asm00_2.s:4868
 *
 * Looks up the chip's field at offset 0x1A. Values below 0x3E9 are returned
 * as-is. Larger values select a 22-byte entry of byte_8020E54 and return the
 * halfword at +0xA within it.
 *
 * Adapter: takes the chip ID and returns the field value or table entry. */

enum {
    CHIP_FIELD_TABLE_THRESHOLD = 0x3E9, /* first field value that refers to the table */
    CHIP_FIELD_TABLE_COLUMN = 5,        /* halfword of an entry that is returned */
    CHIP_FIELD_TABLE_ENTRY_LENGTH = 11  /* halfwords per table entry */
};

/* chip data record, layout as this function uses it */
typedef struct {
    u8 pad_00[0x1A];
    u16 unk_1A;
} ChipFieldRecord;

u32 get_chip_field_1a_or_table_lookup(u32 which_chip) {
    const ChipFieldRecord *chip = (const ChipFieldRecord *)chip_data_ptr_getChip8021DA8(which_chip).addr;
    u32 field = chip->unk_1A;

    if (field < CHIP_FIELD_TABLE_THRESHOLD) {
        return field;
    }

    u32 index = field - CHIP_FIELD_TABLE_THRESHOLD;
    return byte_8020E54[CHIP_FIELD_TABLE_COLUMN + index * CHIP_FIELD_TABLE_ENTRY_LENGTH];
}

Next getChipField1AOrTableLookup(void) {
    R0 = get_chip_field_1a_or_table_lookup(R0);
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

/* Looks up the beast power-Atk entry for `index` (two bytes: base damage and scale) and adds the
 * scaled base to the running damage total for the given battle object. */
BeastScaledPower add_scaled_base_from_index(u32 index, BattleObject *battle_object) {
    const Rec_beastPwrAtkScaledBaseTable_80212D4 *entry = &beastPwrAtkScaledBaseTable_80212D4[index];
    u32 base = entry->unk_00;
    u32 scale = entry->unk_01;
    u32 unchanged_object; /* this function's caller keeps its own battle object */
    return add_scaled_base(base, scale, battle_object, &unchanged_object);
}

Next battle_beastPwrAtk_addScaledBaseFromIndex_8010D04(void) {
    BeastScaledPower power = add_scaled_base_from_index(R0, G(BattleObject, R5));
    R0 = power.total;
    RETURN_TO_CALLER();
}

/* ── getWordFrom203CDF0ByIndex_8010D18 ── */
/*
 * getWordFrom203CDF0ByIndex_8010D18: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08010D18-08010D20
 * THUMB, bn6f asm00_2.s:4909). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8010D18_typed) */
static Next L_getWordFrom203CDF0ByIndex_8010D18(void) {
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
    run(L_getWordFrom203CDF0ByIndex_8010D18);
    LR = return_address;
}

/*
 * getWordFrom203CDF0ByIndex_8010D18(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next getWordFrom203CDF0ByIndex_8010D18(void) {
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

typedef struct {
    u32 r1, r2, r4, r5, r7;
} call_sub_800F4B2_result;
/* register form: generated wrapper: battle_spendAllianceBugfrags_800F4B2 has no typed C interface yet */
static inline call_sub_800F4B2_result call_sub_800F4B2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_spendAllianceBugfrags_800F4B2);
    return (call_sub_800F4B2_result){R1, R2, R4, R5, R7};
}

#define HANDLER_ID_NONE    0xFF
#define DISPATCH_NO_RESULT 0xFFFF

typedef struct {
    u32 value; /* returned in r0 */
    AIData *r4;
} DispatchResult;

/* Call one entry of the handler table. The handler also sees the table address in r1
 * and its byte offset into the table in r6, as in the original. */
static u32 call_table_handler(u32 handler, u32 table,
                              u32 offset) { /* register form: calls through a guest code address (noted by the tool) */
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static DispatchResult dispatch_handler_by_id(u32 id, AIData *r4, u32 object, u32 entry_r2, u32 entry_r3, u32 entry_r7,
                                             u32 entry_r8, u32 entry_r9, u32 entry_r11, u32 entry_r12) {
    /* the guest calls below take these registers from here */
    R2 = entry_r2;
    R3 = entry_r3;
    R4 = (u32)(uintptr_t)r4;
    R5 = object;
    R7 = entry_r7;
    R8 = entry_r8;
    R9 = entry_r9;
    R11 = entry_r11;
    R12 = entry_r12;
    DispatchResult result = {DISPATCH_NO_RESULT, r4};
    u32 offset = id * 4;
    u32 handler;

    if (id == HANDLER_ID_NONE) {
        return result;
    }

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
    DispatchResult result = dispatch_handler_by_id(R0, G(AIData, R4), R5, R2, R3, R7, R8, R9, R11, R12);
    R0 = result.value;
    R4 = (u32)(uintptr_t)result.r4;
    RETURN_TO_CALLER();
}

/* ── battle_getChipUseParamsForChip47_8010D98 ── */
ActorChipInfo get_actor_chip_info(u32 chipId, BattleObject *object);

enum {
    QUERIED_CHIP_ID = 0x47 /* chip whose use parameters this routine asks for */
};

/* Look up the use parameters of one fixed chip for the given battle object. */
static ActorChipInfo get_fixed_chip_use_info(BattleObject *object) {
    return get_actor_chip_info(QUERIED_CHIP_ID, object);
}

Next battle_getChipUseParamsForChip47_8010D98(void) {
    ActorChipInfo info = get_fixed_chip_use_info(G(BattleObject, R5));
    R0 = info.r0;
    R1 = info.r1;
    R2 = info.r2;
    RETURN_TO_CALLER();
}

/* ── battle_callSub800EF02With1E_8010DA2 ── */
enum {
    QUERIED_CHIP_ID_sub_8010DA2 = 0x1E /* the fixed chip id this function asks about */
};

ActorChipInfo get_actor_chip_info(u32 chipId, BattleObject *object);

/* Get the chip use parameters of the fixed chip for this battle object. */
static ActorChipInfo get_queried_chip_use_params(BattleObject *object) {
    return get_actor_chip_info(QUERIED_CHIP_ID_sub_8010DA2, object);
}

/* battle_callSub800EF02With1E_8010DA2(r5 = battle object) -> r0, r1, r2 = chip use parameters */
Next battle_callSub800EF02With1E_8010DA2(void) {
    u32 return_addr = LR;
    ActorChipInfo info = get_queried_chip_use_params(G(BattleObject, R5));
    R0 = info.r0;
    R1 = info.r1;
    R2 = info.r2;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_call800EF02With9A_8010DAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_sub_800EF02_result_sub_8010DAC;
/* register form: generated wrapper: battle_getChipUseParams_800EF02 has no typed C interface yet */
static inline call_sub_800EF02_result_sub_8010DAC call_sub_800EF02_sub_8010DAC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_getChipUseParams_800EF02);
    return (call_sub_800EF02_result_sub_8010DAC){R0,
                                                 R1,
                                                 R2,
                                                 R3,
                                                 R4,
                                                 R5,
                                                 R6,
                                                 R7,
                                                 R8,
                                                 R9,
                                                 R10,
                                                 R11,
                                                 R12,
                                                 ZERO_FLAG(),
                                                 NEGATIVE_FLAG(),
                                                 CARRY_FLAG(),
                                                 OVERFLOW_FLAG()};
}

/* Forwards to battle_getChipUseParams_800EF02 with r0 = 0x9A. The callee leaves its results in the
 * guest registers and flags, so nothing needs to be returned here. */
static void call_sub_800EF02_with_9A(u32 r5) {
    call_sub_800EF02_sub_8010DAC(0x9A, r5);
}

/* battle_call800EF02With9A_8010DAC: push {lr}; mov r0, #0x9A; bl battle_getChipUseParams_800EF02; pop {pc} */
Next battle_call800EF02With9A_8010DAC(void) {
    /* Saved return address: the original's pop {pc} returns to it. */
    u32 return_addr = LR;
    call_sub_800EF02_with_9A(R5);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_getChipUseParamsForChipB1_8010DB6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_sub_800EF02_result_sub_8010DB6;
/* register form: generated wrapper: battle_getChipUseParams_800EF02 has no typed C interface yet */
static inline call_sub_800EF02_result_sub_8010DB6 call_sub_800EF02_sub_8010DB6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_getChipUseParams_800EF02);
    return (call_sub_800EF02_result_sub_8010DB6){R0,
                                                 R1,
                                                 R2,
                                                 R3,
                                                 R4,
                                                 R5,
                                                 R6,
                                                 R7,
                                                 R8,
                                                 R9,
                                                 R10,
                                                 R11,
                                                 R12,
                                                 ZERO_FLAG(),
                                                 NEGATIVE_FLAG(),
                                                 CARRY_FLAG(),
                                                 OVERFLOW_FLAG()};
}

/* Calls battle_getChipUseParams_800EF02 with r0 = 0xB1 and passes the caller's r5 through.
 * The callee's results (r0-r12, flags) stay in the guest registers as it left them. */
static void call_sub_800EF02_with_b1(u32 r5) {
    call_sub_800EF02_sub_8010DB6(0xB1, r5);
}

/* battle_getChipUseParamsForChipB1_8010DB6: a tail-style wrapper around battle_getChipUseParams_800EF02 with argument 0xB1. */
Next battle_getChipUseParamsForChipB1_8010DB6(void) {
    call_sub_800EF02_with_b1(R5);
    RETURN_TO_CALLER();
}

/* ── battle_getChipUseParamsForChipC0_8010DC0 ── */
ActorChipInfo get_actor_chip_info(u32 chipId, BattleObject *object);

enum {
    USE_PARAMS_CHIP_ID = 0xC0 /* the fixed chip whose use parameters are looked up */
};

/* Get the battle object's chip use parameters for one fixed chip. */
static ActorChipInfo get_fixed_chip_use_params(BattleObject *object) {
    return get_actor_chip_info(USE_PARAMS_CHIP_ID, object);
}

Next battle_getChipUseParamsForChipC0_8010DC0(void) {
    u32 return_address = LR; /* saved by the original's push {lr} */
    ActorChipInfo info = get_fixed_chip_use_params(G(BattleObject, R5));
    R0 = info.r0;
    R1 = info.r1;
    R2 = info.r2;
    LR = return_address; /* the original's pop {pc} */
    RETURN_TO_CALLER();
}

/* ── battle_objectNameIdToPopupHandler_8010DD0 ── */
u32 dispatch_enemy_ai(u32 enemy_idx, u32 entry_r3, u32 entry_r5);

/* Look up the battle object's NameID and run the enemy AI routine dispatcher for it.
 * Returns the dispatcher's result. */
u32 dispatch_popup_for_object(u32 object_addr, BattleObject *battle_object, u32 routine_arg) {
    u16 name_id = battle_object->NameID;
    return dispatch_enemy_ai(name_id, routine_arg, object_addr);
}

/* battle_objectNameIdToPopupHandler_8010DD0: takes the battle object address and the routine
 * argument from the registers and leaves the dispatcher's result for the caller. */
Next battle_objectNameIdToPopupHandler_8010DD0(void) {
    u32 caller_lr = LR;
    R0 = dispatch_popup_for_object(R5, G(BattleObject, R5), R3);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_DispatchEnemyAiRoutine_8010DDA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *r0;
    bool v;
} call_GetVerActorTyAndAIIdx_80182B4_result;
/* register form: generated wrapper: GetVerActorTyAndAIIdx_80182B4 has no typed C interface yet */
static inline call_GetVerActorTyAndAIIdx_80182B4_result call_GetVerActorTyAndAIIdx_80182B4(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (call_GetVerActorTyAndAIIdx_80182B4_result){
        G(Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0, R0), OVERFLOW_FLAG()};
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 dispatch_enemy_ai(u32 enemy_idx, u32 entry_r3, u32 entry_r5) {
    /* the guest calls below take these registers from here */
    R3 = entry_r3;
    R5 = entry_r5;
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *actor =
        call_GetVerActorTyAndAIIdx_80182B4(enemy_idx).r0;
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
    R0 = dispatch_enemy_ai(R0, R3, R5);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchSpawnHelperByKind_8010DF6 ── */
/* register form: The indirect helper receives both table offsets and the
 * flags from the kind shift. The shift changes carry but preserves overflow. */
static void call_spawn_helper(u32 address, u32 groupOffset, u32 kind, u32 spawnArg, u32 owner) {
    R0 = groupOffset;
    R1 = kind << 2;
    R2 = spawnArg;
    R3 = address;
    R5 = owner;

    /* Reproduce the shift carry while retaining the incoming overflow. */
    if (OVERFLOW_FLAG()) {
        if (kind & 0x40000000u) {
            SET_FLAGS_CMP(0x80000000u, 1u);
        } else {
            SET_FLAGS_CMP(0x7FFFFFFFu, 0xFFFFFFFFu);
        }
    } else {
        SET_FLAGS_CMP((kind >> 30) & 1u, 1u);
    }
    SET_FLAGS_NZ(R1);
    GUEST_CALL_ADDR(address);
}

/* Select the spawn helper for this battle object group and kind. */
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, u32 owner) {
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
/* Variant number of object 56 that this entry point spawns (low byte of the spawn parameters). */
#define OBJECT56_VARIANT 2

linked_spawn_result spawn_object56_linked_to_owner(BattleObject *owner, u32 x, u32 y, u32 z, u32 params);

/* Spawn variant 2 of battle object 56 linked to `owner`, and remember it as the owner's
 * second related object. `param` goes into bits 16 and up of the spawn parameters;
 * the shifted value is also what the spawner receives as its y argument. */
static linked_spawn_result spawn_related_object56_variant(u32 x, u32 param, u32 z, BattleObject *owner) {
    u32 shifted_param = param << 16;
    u32 spawn_params = OBJECT56_VARIANT + shifted_param;

    linked_spawn_result result = spawn_object56_linked_to_owner(owner, x, shifted_param, z, spawn_params);

    owner->RelatedObject2Ptr = result.spawned;
    return result;
}

/* battle_spawnRelatedObject56Variant(r1 = x, r2 = param, r3 = z, r5 = owner object)
 * Results and flags are those of the spawner; r4 and r5 are kept for the caller. */
Next battle_spawnRelatedObject56Variant(void) {
    u32 saved_r4 = R4, owner = R5;
    linked_spawn_result result = spawn_related_object56_variant(R1, R2, R3, G(BattleObject, owner));
    R0 = (u32)(uintptr_t)result.spawned;
    R2 = result.r2;
    R4 = saved_r4, R5 = owner;
    SET_FLAGS_ADD(result.nz_value, 0);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedRelatedObject2_8010F7A ── */
SpawnedBattleObject spawn_linked_object_object_spawnType55Linked(BattleObject *parent, u32 x, u32 y, u32 z, u32 params);

/* Spawn a type-55 object linked to the owner (with params = 0) and keep it in the owner's
 * RelatedObject2 slot. Returns the new object. */
static u32 spawn_linked_and_store(BattleObject *owner, u32 x, u32 y, u32 z) {
    BattleObject *spawned = spawn_linked_object_object_spawnType55Linked(owner, x, y, z, 0).object;

    /* the spawn call hands back the new object's address as a number */
    owner->RelatedObject2Ptr = spawned;
    return (uintptr_t)spawned;
}

/* battleObject_spawnLinkedRelatedObject2_8010F7A(r1 r2 r3 r4 r5) -> r0 r3 r4 r5 r6 r7 */
Next battleObject_spawnLinkedRelatedObject2_8010F7A(void) {
    u32 saved_r4 = R4;
    BattleObject *owner = G(BattleObject, R5);
    R0 = spawn_linked_and_store(owner, R1, R2, R3);
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)owner;
    RETURN_TO_CALLER();
}

/* ── battle_spawnDelayedObject56 ── */
/* Low byte of the spawn parameters used for the delayed variant of object 56. */
enum { DELAYED_OBJECT56_PARAM = 0xB };

linked_spawn_result spawn_object56_linked_to_owner(BattleObject *owner, u32 x, u32 y, u32 z, u32 params);

/* Spawn a delayed type-56 object linked to the owner and remember it as the
 * owner's second related object. The low half of y is moved into the upper
 * halfword, both for the spawn position and for the spawn parameters.
 * Returns the spawned object, which is what gets stored in the owner. */
static BattleObject *spawn_delayed_object56(u32 x, u32 y, u32 z, BattleObject *owner) {
    u32 shifted_y = y << 16;
    u32 spawn_params = DELAYED_OBJECT56_PARAM + shifted_y;

    linked_spawn_result result = spawn_object56_linked_to_owner(owner, x, shifted_y, z, spawn_params);

    owner->RelatedObject2Ptr = result.spawned;
    return result.spawned;
}

/* battle_spawnDelayedObject56(r1 = x, r2 = y, r3 = z, r5 = owner) -> r0 = spawned object */
Next battle_spawnDelayedObject56(void) {
    u32 saved_r4 = R4; /* the caller's values must survive the spawn */
    u32 saved_r5 = R5;
    R0 = (u32)(uintptr_t)spawn_delayed_object56(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject56IntoRelatedObject2 ── */
linked_spawn_result spawn_object56_linked_to_owner(BattleObject *owner, u32 x, u32 y, u32 z, u32 params);

enum {
    OBJECT56_PARAM_BASE_battle_spawnObject56IntoRelatedObject2 = 3, /* low part of the spawn parameters */
    OBJECT56_Y_AND_PARAM_TOP = 0x0A << 24 /* passed as y, and is the top byte of the parameters */
};

/* Spawn a type-0x56 battle object linked to the owner and keep it as the owner's RelatedObject2.
 * The variant goes into the third byte of the spawn parameters. */
static linked_spawn_result spawn_object56_into_related_object2(BattleObject *owner, u32 x, u32 variant, u32 z) {
    u32 params =
        OBJECT56_PARAM_BASE_battle_spawnObject56IntoRelatedObject2 + (variant << 16) + OBJECT56_Y_AND_PARAM_TOP;
    linked_spawn_result result = spawn_object56_linked_to_owner(owner, x, OBJECT56_Y_AND_PARAM_TOP, z, params);
    owner->RelatedObject2Ptr = result.spawned;
    return result;
}

/* 080 10F96: the spawn's results and flags are left for the caller; r4, r5 and lr keep their entry values. */
Next battle_spawnObject56IntoRelatedObject2(void) {
    u32 entry_r4 = R4, entry_lr = LR;
    BattleObject *owner = G(BattleObject, R5);
    linked_spawn_result result = spawn_object56_into_related_object2(owner, R1, R2, R3);
    R0 = (u32)(uintptr_t)result.spawned, R1 = result.header_flags, R2 = result.r2;
    SET_FLAGS_ADD(result.nz_value, 0);
    R4 = entry_r4, R5 = (u32)(uintptr_t)owner, LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject56AsOwnerRelated2 ── */
linked_spawn_result spawn_object56_linked_to_owner(BattleObject *owner, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_PARAMS_TOP_BYTE = 0x0D /* fixed top byte of the spawn parameter word */
};

/* Spawn battle object 56 linked to `owner` and remember it as the owner's
 * second related object. `kind` goes in bits 16 and up of the spawn parameter
 * word, on top of the fixed top byte. `x` and `z` pass through to the spawner,
 * and the top byte alone is passed as `y`.
 * Returns the new object, as returned by the spawner. */
static BattleObject *spawn_object56_as_related2(u32 x, u32 kind, u32 z, BattleObject *owner) {
    u32 type_bits = SPAWN_PARAMS_TOP_BYTE << 24;
    u32 spawn_params = (kind << 16) + type_bits;

    BattleObject *object = spawn_object56_linked_to_owner(owner, x, type_bits, z, spawn_params).spawned;
    owner->RelatedObject2Ptr = object;
    return object;
}

/* battle_spawnObject56AsOwnerRelated2(r1, r2 = kind, r3, r5 = owner) -> r0 = new object */
Next battle_spawnObject56AsOwnerRelated2(void) {
    u32 saved_r4 = R4; /* the caller's values must survive the spawner */
    u32 owner = R5;
    R0 = (u32)(uintptr_t)spawn_object56_as_related2(R1, R2, R3, G(BattleObject, owner));
    R4 = saved_r4;
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject56AtYOffset ── */
linked_spawn_result spawn_object56_linked_to_owner(BattleObject *owner, u32 x, u32 y, u32 z, u32 params);

/* Parts of the parameter word handed to the type 0x56 spawner. */
#define OBJECT56_PARAM_BASE 0x10
#define OBJECT56_PARAM_TOP  (0x14u << 24)

/* Spawn a type 0x56 battle object linked to its owner, with the given Y offset
 * placed in the upper halfword of the parameter word, and remember it as the
 * owner's second related object. Returns the new object. */
static BattleObject *spawn_object56_at_y_offset(u32 x, u32 y_offset, u32 z, BattleObject *owner) {
    u32 params = OBJECT56_PARAM_BASE + (y_offset << 16) + OBJECT56_PARAM_TOP;

    /* The spawner's Y argument is the constant used to build the top of the parameter word. */
    linked_spawn_result result = spawn_object56_linked_to_owner(owner, x, OBJECT56_PARAM_TOP, z, params);

    owner->RelatedObject2Ptr = result.spawned;
    return result.spawned;
}

/* battle_spawnObject56AtYOffset(r1, r2 = Y offset, r3, r5 = owner object) -> r0 = new object;
 * r4 and r5 are returned as they were on entry. */
Next battle_spawnObject56AtYOffset(void) {
    u32 saved_r4 = R4;
    u32 owner = R5;
    R0 = (u32)(uintptr_t)spawn_object56_at_y_offset(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── battle_spawnOwnerHelperPair_8010FD8 ── */
linked_spawn_result spawn_object56_linked_to_owner(BattleObject *owner, u32 x, u32 y, u32 z, u32 params);

enum {
    /* kind and slot of the helper kept in RelatedObject2Ptr */
    RELATED_HELPER_KIND = 0x14,
    RELATED_HELPER_SLOT = 6,
    /* kind and slot of the helper kept in ExtraWord60 */
    EXTRA_HELPER_KIND = 0x28,
    EXTRA_HELPER_SLOT = 7
};

/* Spawn the two helper objects attached to a battle object and record their
 * pointers in the owner. Both spawns pack the helper kind (bits 24-31), the
 * parent tag (bits 16-23) and the slot into the parameter word. The second
 * spawn takes its first coordinate from what the first spawn hands back.
 * Returns the second helper. */
static BattleObject *spawn_paired_objects(u32 spawn_x, u32 parent_tag, u32 spawn_z, BattleObject *owner) {
    linked_spawn_result related =
        spawn_object56_linked_to_owner(owner, spawn_x, RELATED_HELPER_KIND << 24, spawn_z,
                                       (RELATED_HELPER_KIND << 24) + (parent_tag << 16) + RELATED_HELPER_SLOT);
    owner->RelatedObject2Ptr = related.spawned;

    linked_spawn_result second_helper =
        spawn_object56_linked_to_owner(owner, related.header_flags, EXTRA_HELPER_KIND << 24, spawn_z,
                                       (EXTRA_HELPER_KIND << 24) + (parent_tag << 16) + EXTRA_HELPER_SLOT);
    owner->ExtraWord60 = (uintptr_t)second_helper.spawned;

    return second_helper.spawned;
}

/* battle_spawnOwnerHelperPair_8010FD8(r1 = spawn arg, r2 = parent tag, r3 = spawn arg, r5 = owner)
 * -> r0 = second helper; the parameter word and owner registers are kept as on entry. */
Next battle_spawnOwnerHelperPair_8010FD8(void) {
    u32 saved_params = R4;
    u32 owner = R5;
    R0 = (u32)(uintptr_t)spawn_paired_objects(R1, R2, R3, G(BattleObject, owner));
    R4 = saved_params;
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject56WithRomParam ── */
linked_spawn_result spawn_object56_linked_to_owner(BattleObject *owner, u32 x, u32 y, u32 z, u32 params);

/* Base parameter word of the spawned object, 0x0900010F, split by byte. */
enum { ROM_PARAM_BASE_BYTE0 = 0xF, ROM_PARAM_BASE_BYTE1 = 1 << 8, ROM_PARAM_BASE_BYTE3 = 9 << 24 };

/* Spawn a type 0x56 battle object linked to its owner, with its parameter word
 * built from `variant`, and record it as the owner's second related object.
 * Returns the spawned object. */
static BattleObject *spawn_object56_with_rom_param(u32 x, u32 variant, u32 z, BattleObject *owner) {
    /* the variant is added into bits 16 and up of the base word */
    u32 romParam = ROM_PARAM_BASE_BYTE0 + (variant << 16) + ROM_PARAM_BASE_BYTE1 + ROM_PARAM_BASE_BYTE3;

    /* the y argument is the last constant used to build the parameter word */
    linked_spawn_result result = spawn_object56_linked_to_owner(owner, x, ROM_PARAM_BASE_BYTE3, z, romParam);

    owner->RelatedObject2Ptr = result.spawned;
    return result.spawned;
}

/* battle_spawnObject56WithRomParam(r1 = x, r2 = variant, r3 = z, r5 = owner) -> r0;
 * r4 and r5 are preserved */
Next battle_spawnObject56WithRomParam(void) {
    u32 savedR4 = R4;
    BattleObject *owner = G(BattleObject, R5);
    R0 = (u32)(uintptr_t)spawn_object56_with_rom_param(R1, R2, R3, owner);
    R4 = savedR4;
    R5 = (u32)(uintptr_t)owner;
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
typedef struct {
    Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0 *r0;
    bool v;
} call_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A;
/* register form: generated wrapper: GetVerActorTyAndAIIdx_80182B4 has no typed C interface yet */
static inline call_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A
call_GetVerActorTyAndAIIdx_80182B4_battle_callActorActionHandler_801102A(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetVerActorTyAndAIIdx_80182B4);
    return (call_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A){
        G(Rec_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A_r0, R0), OVERFLOW_FLAG()};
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
    call_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A info =
        call_GetVerActorTyAndAIIdx_80182B4_battle_callActorActionHandler_801102A(enemy_idx);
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
        if (shift_carry) {
            SET_FLAGS_ADD(0x80000000u, 0x80000000u); /* C=1, V=1 */
        } else {
            SET_FLAGS_ADD(0x7FFFFFFFu, 1u); /* C=0, V=1 */
        }
    } else {
        if (shift_carry) {
            SET_FLAGS_ADD(0xFFFFFFFFu, 1u); /* C=1, V=0 */
        } else {
            SET_FLAGS_ADD(0u, 0u); /* C=0, V=0 */
        }
    }
    GUEST_CALL_ADDR(handler);
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void teardown_run(u32 kind, u32 slot, u32 entry_r5) {
    /* the guest calls below take these registers from here */
    R5 = entry_r5;
    u32 *row = off_801105C[kind];
    u32 handler = row[slot];
    call_guest_handler(handler, kind * 4, slot * 4, (slot >> 30) & 1);
}

Next battle_runObjectTeardownByNameID(void) {
    teardown_run(R0, R1, R5);
    RETURN_TO_CALLER();
}

/* ── battle_object_detachRelatedObject2_80111B8 ── */
u32 set_object_action_phase8(BattleObject *battle_object, u32 incoming_r1);

/* Clear the object's related-object-2 link. If one was set, first force that
 * related object into action phase 8 and return the callee's result. If none
 * was set, the incoming value passes through unchanged. */
u32 battle_object_detach_related_object2(BattleObject *object, u32 passthrough) {
    BattleObject *related = object->RelatedObject2Ptr;
    if (related == NULL) {
        return passthrough;
    }
    u32 removal_result = set_object_action_phase8(related, passthrough);
    object->RelatedObject2Ptr = NULL;
    return removal_result;
}

Next battle_object_detachRelatedObject2_80111B8(void) {
    battle_object_detach_related_object2(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseRelatedObject2_80111CA ── */
u32 set_object_action_phase8(BattleObject *battle_object, u32 incoming_r1);

/* If the object has a second related object, switch that object to action phase 8 and drop the link to
 * it. */
static void release_related_object2(BattleObject *object, u32 leftover_value) {
    BattleObject *related_object = object->RelatedObject2Ptr;

    if (related_object != NULL) {
        leftover_value = set_object_action_phase8(related_object, leftover_value);
        object->RelatedObject2Ptr = NULL;
    }
}

Next battleObject_releaseRelatedObject2_80111CA(void) {
    release_related_object2(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_releaseRelatedObject2_80111DC ── */
u32 set_action_phase_8(BattleObject *battle_object, u32 passed_value);

/* Release the battle object's related object 2: run its cleanup routine (battle_setActionPhase8) and
 * clear the link, but only if one is linked. The value handed to the cleanup routine comes from our
 * caller. */
static void clear_related_object(BattleObject *battleObject, u32 passedValue) {
    BattleObject *relatedObject = battleObject->RelatedObject2Ptr;

    if (relatedObject != NULL) {
        passedValue = set_action_phase_8(relatedObject, passedValue);
        battleObject->RelatedObject2Ptr = NULL;
    }
}

/* Adapter: the battle object comes in as the caller's object pointer. */
Next battle_releaseRelatedObject2_80111DC(void) {
    clear_related_object(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseRelatedObject2_80111EE ── */
u32 set_object_action_phase8(BattleObject *battle_object, u32 incoming_r1);

/* If this battle object has a second related object, move that object to state/action phase 8 and drop
 * the link to it. */
static void release_related_object2_sub_80111EE(BattleObject *object, u32 carried_value) {
    BattleObject *related_object = object->RelatedObject2Ptr;

    if (related_object != NULL) {
        carried_value = set_object_action_phase8(related_object, carried_value);
        object->RelatedObject2Ptr = NULL;
    }
}

/* battleObject_releaseRelatedObject2_80111EE(r5 = battle object) */
Next battleObject_releaseRelatedObject2_80111EE(void) {
    release_related_object2_sub_80111EE(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_releaseRelatedObject2_8011200 ── */
u32 set_object_action_phase8(BattleObject *battle_object, u32 incoming_r1);

/* Release the battle object's RelatedObject2 (its current linked partner). If the link is set, send
 * the partner to action phase 8 (cleanup) and clear the link; otherwise leave everything alone. */
static void release_related_object_sub_8011200(u32 passthrough, BattleObject *object) {
    BattleObject *related = object->RelatedObject2Ptr;
    if (related == NULL) {
        return;
    }

    set_object_action_phase8(related, passthrough);
    object->RelatedObject2Ptr = NULL;
}

Next battle_releaseRelatedObject2_8011200(void) {
    release_related_object_sub_8011200(R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_deleteRelatedObject2 ── */
u32 set_object_action_phase8(BattleObject *battle_object, u32 incoming_r1);

/* Retire the object's second related object (if it has one) by moving it to action phase 8, then drop
 * the link to it. */
static void delete_related_object2(BattleObject *object, u32 incoming_value) {
    BattleObject *related = object->RelatedObject2Ptr;

    if (related == NULL) {
        return;
    }

    set_object_action_phase8(related, incoming_value);
    object->RelatedObject2Ptr = NULL;
}

Next battle_deleteRelatedObject2(void) {
    delete_related_object2(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_dismissRelatedObject2_8011224 ── */
u32 set_object_action_phase8(BattleObject *battle_object, u32 incoming_r1);

/* If this battle object has a second related object, move that object to state/action phase 8 and drop
 * the link to it. */
static void dismiss_related_object2(BattleObject *object, u32 carried_value) {
    BattleObject *related = object->RelatedObject2Ptr;

    if (related != NULL) {
        carried_value = set_object_action_phase8(related, carried_value);
        object->RelatedObject2Ptr = NULL;
    }
}

Next battleObject_dismissRelatedObject2_8011224(void) {
    dismiss_related_object2(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── object_freeRelatedObjectAndExtraVars ── */
u32 set_object_action_phase8(BattleObject *battle_object, u32 incoming_r1);

/* Release the battle object's related object and its extra-vars object. Each non-NULL one has its
 * state-action phase forced to 8 (presumably despawn) and its pointer cleared. */
static void free_related_object_and_extra_vars(BattleObject *object, u32 carriedValue) {
    BattleObject *related = object->RelatedObject2Ptr;
    if (related != NULL) {
        carriedValue = set_object_action_phase8(related, carriedValue);
        object->RelatedObject2Ptr = NULL;
    }

    BattleObject *extraVarsAddress = object->ExtraObject60;
    if (extraVarsAddress != 0) {
        carriedValue = set_object_action_phase8(extraVarsAddress, carriedValue);
        object->ExtraWord60 = 0;
    }
}

Next object_freeRelatedObjectAndExtraVars(void) {
    free_related_object_and_extra_vars(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_releaseRelatedObject2_8011256 ── */
/* The game's action-phase function, declared here so the call is typed.
 * Forces the battle object at battle_object_addr into action phase 8 and
 * returns the value the game leaves in the result register. */
u32 set_object_action_phase8(BattleObject *battle_object_addr, u32 passthrough_value);

/* If this battle object has a second related object, move that object to action phase 8 and drop the
 * link to it. */
static void release_related_object2_sub_8011256(BattleObject *object, u32 passthrough_value) {
    /* pointer field RelatedObject2Ptr is still u32: it holds a guest address,
     * which is only passed on, never dereferenced here */
    BattleObject *related_addr = object->RelatedObject2Ptr;

    if (related_addr == 0) {
        return;
    }

    set_object_action_phase8(related_addr, passthrough_value);
    object->RelatedObject2Ptr = NULL;
}

Next battleObject_releaseRelatedObject2_8011256(void) {
    release_related_object2_sub_8011256(G(BattleObject, R5), R1);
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
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    OBJ56_VARIANT_SPAWN_ARG = 0x104 /* fixed low spawn argument of this type 0x56 variant */
};

/* Spawn the fixed variant of battle object type 0x56 for the owner; the shared
 * helper stores the new object in the owner's RelatedObject2Ptr. */
static void battle_spawnObj56Variant104(u32 spawn_param, u32 high_arg, u32 extra_param, BattleObject *owner) {
    store_related_object2(OBJ56_VARIANT_SPAWN_ARG, spawn_param, high_arg, extra_param, owner);
}

/* Entry point: the three spawn arguments and the owner are passed through. */
Next battle_spawnObj56Variant104_80112E0(void) {
    u32 saved_r4 = R4;
    battle_spawnObj56Variant104(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Variant108_80112EA ── */
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    SPAWN_PACKED_VARIANT = 0x108 /* fixed first argument of the type 0x56 spawner for this variant */
};

/* Spawn a type 0x56 battle object with the variant 0x108 parameter; the shared spawner stores
 * the new object in the owner's related object slot. The other arguments are forwarded as given. */
static void spawn_obj56_variant_108(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner) {
    store_related_object2(SPAWN_PACKED_VARIANT, second_arg, high_arg, fourth_arg, owner);
}

/* battle_spawnObj56Variant108_80112EA(r1, r2, r3, r5)
 * Result registers and flags are whatever the spawner leaves. */
Next battle_spawnObj56Variant108_80112EA(void) {
    u32 saved_r4 = R4;
    spawn_obj56_variant_108(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56From10a ── */
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    RELATED_OBJECT_LOW_ARG = 0x10A /* low argument this caller gives the object 0x56 spawner */
};

/* Spawn battle object type 0x56 linked to the owner, which keeps it in
 * RelatedObject2Ptr. */
static void spawn_obj56_from_10a(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner) {
    store_related_object2(RELATED_OBJECT_LOW_ARG, second_arg, high_arg, fourth_arg, owner);
}

/* battle_spawnObj56From10a(r1, r2, r3, r5, lr) -> the spawner's outputs */
Next battle_spawnObj56From10a(void) {
    u32 saved_r4 = R4;
    spawn_obj56_from_10a(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56WithArg10C_80112FE ── */
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    OBJECT56_SPAWN_ARG = 0x10C /* first spawn argument this caller passes for the type 0x56 object */
};

/* Spawn a type 0x56 battle object linked to the owner, which keeps the new object
 * as its second related object. The other spawn parameters are passed through. */
static void spawn_related_object56(u32 param1, u32 param2, u32 param3, BattleObject *owner) {
    store_related_object2(OBJECT56_SPAWN_ARG, param1, param2, param3, owner);
}

/* battle_spawnObj56WithArg10C_80112FE(r1, r2, r3, r5): r0-r3 and flags are as the spawn leaves them */
Next battle_spawnObj56WithArg10C_80112FE(void) {
    u32 saved_r4 = R4;
    spawn_related_object56(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Param111_8011308 ── */
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    RELATED_OBJECT2_SPAWN_ARG = 0x111, /* first spawn argument this caller uses for the type 0x56 object */
};

/* Spawn a type 0x56 battle object linked to the owner and store it in the
 * owner's RelatedObject2Ptr. The other spawn arguments are passed through
 * unchanged from the caller. */
static void spawn_related_object2_sub_8011308(u32 spawn_arg1, u32 high_arg, u32 spawn_arg3, BattleObject *owner) {
    store_related_object2(RELATED_OBJECT2_SPAWN_ARG, spawn_arg1, high_arg, spawn_arg3, owner);
}

/* battle_spawnObj56Param111_8011308(r1, r2, r3 = spawn arguments, r5 = owner): whatever the spawn
 * leaves in the other registers and flags is the result. */
Next battle_spawnObj56Param111_8011308(void) {
    u32 saved_r4 = R4;
    spawn_related_object2_sub_8011308(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Param105_8011312 ── */
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

/* Spawn parameter that object-56 spawns take as their first argument. Its game-side
 * meaning is not known yet, so it is named by its role in the call only. */
enum { OBJ56_SPAWN_PARAM = 0x105 };

/* Spawns an object of type 0x56 linked to the owner, with the spawn parameter above,
 * and passes the caller's other arguments through unchanged. */
static void spawn_obj56_with_param(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner) {
    store_related_object2(OBJ56_SPAWN_PARAM, second_arg, high_arg, fourth_arg, owner);
}

/* battle_spawnObj56Param105_8011312: trampoline to the object-56 spawn. */
Next battle_spawnObj56Param105_8011312(void) {
    u32 saved_r4 = R4;
    spawn_obj56_with_param(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Variant109_801131C ── */
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    SPAWN_OBJ56_VARIANT_109 = 0x109 /* low argument of the object 0x56 spawner for this variant */
};

/* Spawn battle object 0x56, variant 0x109, and store it in the parent's second related object.
 * The other arguments are passed through unchanged to the spawner. */
static void spawn_obj56_variant_109(u32 spawner_arg, u32 spawner_high_arg, u32 spawner_last_arg,
                                    BattleObject *parent_object) {
    store_related_object2(SPAWN_OBJ56_VARIANT_109, spawner_arg, spawner_high_arg, spawner_last_arg, parent_object);
}

/* battle_spawnObj56Variant109_801131C(r1, r2, r3 = spawner arguments, r5 = parent object); r4-r7 are kept */
Next battle_spawnObj56Variant109_801131C(void) {
    u32 saved_r4 = R4;
    spawn_obj56_variant_109(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Param10D_8011326 ── */
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

/* Spawn parameter word this function always passes to the object spawner. */
#define RELATED_OBJECT_SPAWN_PARAM 0x10D

/* Spawn a type 0x56 battle object with parameter 0x10D and link it to `owner`.
 * x, y and z are forwarded unchanged to the spawner (presumably the spawn position). */
static void spawn_related_object_10d(u32 x, u32 y, u32 z, BattleObject *owner) {
    store_related_object2(RELATED_OBJECT_SPAWN_PARAM, x, y, z, owner);
}

/* battle_spawnObj56Param10D_8011326(r1 = x, r2 = y, r3 = z, r5 = owner object); r4-r7 are preserved */
Next battle_spawnObj56Param10D_8011326(void) {
    u32 saved_r4 = R4;
    spawn_related_object_10d(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject_10E_8011330 ── */
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

/* Object id of the related object that this stub spawns. */
static const u32 SPAWN_RELATED_OBJECT_ID = 0x10E;

/* Spawn a related object for the owner with a fixed object id; the other three
 * spawn arguments are passed on unchanged. */
static void spawn_related_object_fwd(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *owner) {
    store_related_object2(SPAWN_RELATED_OBJECT_ID, spawn_arg1, spawn_arg2, spawn_arg3, owner);
}

/* battle_spawnRelatedObject_10E_8011330: spawn the related object for the
 * current battle object. */
Next battle_spawnRelatedObject_10E_8011330(void) {
    u32 saved_r4 = R4;
    spawn_related_object_fwd(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Param112_801133A ── */
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

/* First argument of the type-56 spawn used here. */
#define SPAWN_OBJ56_PARAM_sub_801133A 0x112

/* Spawn a type-56 battle object with parameter 0x112 at the given position,
 * linked to the object that is spawning it. */
static void spawn_obj56_112(u32 x, u32 y, u32 z, BattleObject *owner) {
    store_related_object2(SPAWN_OBJ56_PARAM_sub_801133A, x, y, z, owner);
}

/* battle_spawnObj56Param112_801133A(r1 = x, r2 = y, r3 = z, r5 = owner object) */
Next battle_spawnObj56Param112_801133A(void) {
    u32 saved_r4 = R4;
    spawn_obj56_112(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56StoreRelatedObject2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3;
    BattleObject *r5;
    u32 r6, r7;
    bool z, n, c, v;
} call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObj56StoreRelatedObject2;
/* register form: generated wrapper: battle_spawnObject56LinkedToOwner_80C44A8 has no typed C interface yet */
static inline call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObj56StoreRelatedObject2
call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObj56StoreRelatedObject2(u32 r1, u32 r2, u32 r3, u32 r4,
                                                                                    BattleObject *r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_spawnObject56LinkedToOwner_80C44A8);
    return (call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObj56StoreRelatedObject2){
        R0, R1, R2, R3, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Typed body of battle_spawnObj56StoreRelatedObject2: calls the spawn routine with
 * the packed argument (high half-word from r2, low from r0), then stores the object
 * it returns into the owner's RelatedObject2 slot. The owner is taken from the
 * r5 the callee left behind, as the original does. */
void store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner) {
    u32 packed_arg = (high_arg << 16) + low_arg;
    call_battle_spawnObject56LinkedToOwner_80C44A8_result_battle_spawnObj56StoreRelatedObject2 spawn =
        call_battle_spawnObject56LinkedToOwner_80C44A8_battle_spawnObj56StoreRelatedObject2(r1, high_arg, r3,
                                                                                            packed_arg, owner);
    ST32((uintptr_t)spawn.r5 + oBattleObject_RelatedObject2Ptr, spawn.r0);
}

/* battle_spawnObj56StoreRelatedObject2: 08011344-08011352 THUMB, bn6f asm00_2.s:5646
 * inputs:  r0 r1 r2 r3 r5 lr
 * outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr
 * preserved: r4 r5 r6 r7 */
Next battle_spawnObj56StoreRelatedObject2(void) {
    u32 saved_r4 = R4;
    store_related_object2(R0, R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4; /* original pops r4 back to its entry value */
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
enum {
    SPAWN_VARIANT = 4,         /* variant set by this entry point */
    SPAWN_FIRST_EXTRA_VAR = 1, /* first extra var given to the spawner */
    SPAWN_PARAM_BASE = 0x0A0C  /* low halfword of the spawn parameter word; the caller's halfword goes on top */
};

ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent);

/* Spawn a type-1 battle object (kind 0x47) and attach it to `parent` as its second
 * related object (0 is stored if none could be spawned). */
static ChildSpawn spawn_related_object2(u32 spawnArg, u32 param, BattleObject *parent) {
    u32 packedParam = SPAWN_PARAM_BASE | (param << 16);
    ChildSpawn spawn = spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(spawnArg, SPAWN_FIRST_EXTRA_VAR,
                                                                                SPAWN_VARIANT, packedParam, parent);

    parent->RelatedObject2Ptr = spawn.object;
    return spawn;
}

/* battle_spawnRelatedObject2Arg4(r1 = spawner arg, r2 = halfword param, r5 = battle object) */
Next battle_spawnRelatedObject2Arg4(void) {
    u32 held_r4 = R4, object = R5;
    ChildSpawn spawn = spawn_related_object2(R1, R2, G(BattleObject, object));
    R0 = (u32)(uintptr_t)spawn.object, R1 = spawn.r1;
    R2 = spawn.r2, R3 = spawn.extra_var1;
    R4 = held_r4, R5 = object;
    SET_FLAGS_CMP(SPAWN_VARIANT, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2Variant6_801135A ── */
enum {
    RELATED_VARIANT_6 = 6,         /* entry-point variant; only variant 0 also sets an object flag */
    RELATED_SPAWN_PARAMS = 0x0A0C, /* low halfword of the spawn parameter word */
};

ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent);

/* Spawn a t1 battle object (kind 0x47) carrying the caller's halfword parameter and
 * remember it as the battle object's second related object. Returns the spawn result. */
static ChildSpawn spawn_related_object2_variant6(u32 spawnArg, u32 param, BattleObject *object) {
    u32 params = RELATED_SPAWN_PARAMS | (param << 16);
    ChildSpawn spawn =
        spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(spawnArg, 1, RELATED_VARIANT_6, params, object);

    object->RelatedObject2Ptr = spawn.object;
    return spawn;
}

/* battle_spawnRelatedObject2Variant6_801135A(r1 = spawner arg, r2 = halfword param, r5 = battle object) -> r0 = spawned object */
Next battle_spawnRelatedObject2Variant6_801135A(void) {
    u32 savedR4 = R4, object = R5; /* the spawn code can leave both changed */
    ChildSpawn spawn = spawn_related_object2_variant6(R1, R2, G(BattleObject, object));
    R0 = (u32)(uintptr_t)spawn.object;
    R1 = spawn.r1, R2 = spawn.r2, R3 = spawn.extra_var1;
    R4 = savedR4, R5 = object;
    SET_FLAGS_CMP(RELATED_VARIANT_6, 0); /* the original ends on "cmp variant, #0" */
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2Variant8_801135E ── */
/* Variant number this entry point passes to the shared spawn code. */
#define RELATED_OBJECT_VARIANT 8

/* Constant low halfword of the spawn parameter word; the caller supplies the high halfword. */
#define RELATED_OBJECT_PARAMS_LOW 0x0A0C

ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent);

/* Spawn a type 1 battle object (kind 0x47) and link it to `object` as its second related object.
 * Unlike the variant 0 entry, this one does not go on to call object_setFlag. */
static ChildSpawn spawn_related_object2_variant8(BattleObject *object, u32 spawner_arg, u32 halfword_param) {
    u32 params = RELATED_OBJECT_PARAMS_LOW | (halfword_param << 16);
    ChildSpawn spawn = spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(spawner_arg, 1, RELATED_OBJECT_VARIANT,
                                                                                params, object);

    object->RelatedObject2Ptr = spawn.object;
    return spawn;
}

/* battle_spawnRelatedObject2Variant8_801135E(r1 = spawner arg, r2 = halfword param, r5 = battle object)
 * -> r1, r2, r3 as the spawn leaves them, c, v; r4 and r5 are kept for the caller */
Next battle_spawnRelatedObject2Variant8_801135E(void) {
    u32 saved_r4 = R4, object = R5;
    ChildSpawn spawn = spawn_related_object2_variant8(G(BattleObject, object), R1, R2);
    R1 = spawn.r1;
    R2 = spawn.r2;
    R3 = spawn.extra_var1;
    R4 = saved_r4, R5 = object;
    SET_FLAGS_CMP(RELATED_OBJECT_VARIANT, 0); /* the original ends on `cmp variant, #0` */
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2Variant10_8011362 ── */
enum {
    /* Variant selected by this entry point. Only variant 0 also sets an object flag
     * after spawning, so that step never happens here. */
    SPAWN_VARIANT_TEN = 0xA,
    /* Constant half of the spawned object's parameter word. */
    SPAWN_PARAM_BASE_battle_spawnRelatedObject2Variant10_8011362 = 0xA0C
};

ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent);

/* Spawn the type-1 object (kind 0x47) and link it to the calling battle object
 * as its second related object. Returns what the spawner hands back, including
 * the spawned object. */
static ChildSpawn spawn_related_object2_variant10(u32 spawnerArg, u32 halfwordParam, BattleObject *battleObject) {
    u32 params = SPAWN_PARAM_BASE_battle_spawnRelatedObject2Variant10_8011362 | (halfwordParam << 16);
    ChildSpawn spawn = spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(spawnerArg, 1, SPAWN_VARIANT_TEN,
                                                                                params, battleObject);

    battleObject->RelatedObject2Ptr = spawn.object;
    return spawn;
}

/* Entry point: spawns the variant-10 object for the calling battle object.
 * Returns the spawned object in the result register. */
Next battle_spawnRelatedObject2Variant10_8011362(void) {
    ChildSpawn spawn = spawn_related_object2_variant10(R1, R2, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)spawn.object;
    R1 = spawn.r1;
    R2 = spawn.r2;
    R3 = spawn.extra_var1;
    SET_FLAGS_CMP(SPAWN_VARIANT_TEN, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r5, r6, r7;
} call_spawn_t1_0x47_probablyGeneric_80C468C_result;
/* register form: generated wrapper: spawn_t1_0x47_probablyGeneric_80C468C has no typed C interface yet */
static inline call_spawn_t1_0x47_probablyGeneric_80C468C_result call_spawn_t1_0x47_probablyGeneric_80C468C(
    u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(spawn_t1_0x47_probablyGeneric_80C468C);
    return (call_spawn_t1_0x47_probablyGeneric_80C468C_result){R0, R1, R2, R3, R5, R6, R7};
}

typedef struct {
    u32 r1;
    bool z, n;
} call_object_setFlag_result;
/* register form: generated wrapper: object_setFlag has no typed C interface yet */
static inline call_object_setFlag_result call_object_setFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_setFlag);
    return (call_object_setFlag_result){R1, ZERO_FLAG(), NEGATIVE_FLAG()};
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

    if (variant != 0) {
        return variant;
    }

    call_object_setFlag_result flag = call_object_setFlag(spawned.r0);
    if (flag.z) {
        return 0;
    }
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
    R0 = handler;       /* the original enters the handler with r0 = handler address */
    R1 = A_off_8011398; /* ...and r1 = the dispatch table base */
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
u32 set_object_action_phase8(BattleObject *battle_object, u32 incoming_r1);

/* Tell the object's second related object (if any) to enter action phase 8,
 * then drop the link to it.
 * Returns the value the phase call leaves behind, or prev_value unchanged
 * when there is no related object. */
u32 release_related_object2_sub_80113FC(BattleObject *obj, u32 prev_value) {
    BattleObject *related = obj->RelatedObject2Ptr;

    if (related != NULL) {
        prev_value = set_object_action_phase8(related, prev_value);
        obj->RelatedObject2Ptr = NULL;
    }
    return prev_value;
}

/* battle_releaseRelatedObject2_80113FC(r5 = battle object) */
Next battle_releaseRelatedObject2_80113FC(void) {
    release_related_object2_sub_80113FC(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_releaseRelatedObject2_801140E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_setObjectStateActionPhase8_impl(BattleObject *object);
/* generated wrapper: battle_setObjectStateActionPhase8 calls its typed function battle_setObjectStateActionPhase8_impl directly (C values, no guest registers) */
static inline u32 call_battle_setObjectStateActionPhase8(BattleObject *object) {
    return battle_setObjectStateActionPhase8_impl(object);
}

/* Set the related object's action phase before clearing the link.
 * Preserve the incoming phase when there is no related object. */
release_link_result release_related_object_sub_801140E(BattleObject *self, u32 action_phase) {
    BattleObject *related = self->RelatedObject2Ptr;

    if (related != NULL) {
        action_phase = call_battle_setObjectStateActionPhase8(related);
        self->RelatedObject2Ptr = NULL;
    }

    return (release_link_result){(uintptr_t)related, action_phase};
}

Next battle_releaseRelatedObject2_801140E(void) {
    release_link_result res = release_related_object_sub_801140E(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchModeOrCategory2Spawn_8011420 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 work_a, work_b, work_c, work_d, work_e, work_f, work_g, work_h, work_i;
} call_dispatchMode_8011268_result;
/* register form: generated wrapper: dispatchMode_8011268 has no typed C interface yet */
static inline call_dispatchMode_8011268_result call_dispatchMode_8011268(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(dispatchMode_8011268);
    return (call_dispatchMode_8011268_result){R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 work_a, work_b, work_c, work_d, work_e, work_f, work_g, work_h, work_i, work_j, work_k;
    bool carry, overflow;
} call_battle_dispatchSpawnHelperByKind_8010DF6_result;
/* register form: generated wrapper: battle_dispatchSpawnHelperByKind_8010DF6 has no typed C interface yet */
static inline call_battle_dispatchSpawnHelperByKind_8010DF6_result call_battle_dispatchSpawnHelperByKind_8010DF6(
    u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battle_dispatchSpawnHelperByKind_8010DF6);
    return (call_battle_dispatchSpawnHelperByKind_8010DF6_result){
        R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Spawn category passed as the first argument of battle_dispatchSpawnHelperByKind_8010DF6:
 * the helper category table selected by the "by kind" dispatch. */
enum { SPAWN_CATEGORY_HELPER = 2 };

/* Menu/UI dispatch: a zero selector forwards mode_value to dispatchMode_8011268 as its
 * mode argument, with handler_arg and context alongside it. Any other selector runs
 * battle_dispatchSpawnHelperByKind_8010DF6 for the helper spawn category, using the selector as
 * the subtype and helper_arg as its argument. The callees leave their results in the
 * values their wrappers return, so this function returns nothing itself. */
void sub_8011420_dispatch(u32 selector, u32 mode_value, u32 helper_arg, u32 handler_arg, u32 context) {
    if (selector == 0) {
        call_dispatchMode_8011268(mode_value, handler_arg, context);
    } else {
        call_battle_dispatchSpawnHelperByKind_8010DF6(SPAWN_CATEGORY_HELPER, selector, helper_arg, context);
    }
}

/* battle_dispatchModeOrCategory2Spawn_8011420(r0 = selector, r1, r2, r3, r5) */
Next battle_dispatchModeOrCategory2Spawn_8011420(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR, c = cpu.c, v = cpu.v;
    /* 08011438: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801143A: cmp r0, #0 */
    if (r0 != 0) {
        goto L_08011446;
    }
    /* 0801143C: bne loc_8011446 */
    /* 0801143E: mov r0, r1 */
    r0 = ADDS(r1, 0);
    /* 08011440: bl battle_dispatchDetachRelatedObject_8011384 */
    {
        R0 = r0;
        cpu.v = v;
        LR = (u32)0x8011444 | 1u;
        CALL_LEAF(battle_dispatchDetachRelatedObject_8011384, 0x8011444);
        lr = LR;
        RET_ASSERT(0x8011444);
    }
    /* 08011444: pop {pc} */
    {
        u32 a = SP;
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
    {
        R0 = r0;
        R1 = r1;
        cpu.v = v;
        LR = (u32)0x801144E | 1u;
        CALL_LEAF(battle_runObjectTeardownByNameID, 0x801144E);
        lr = LR;
        RET_ASSERT(0x801144E);
    }
    /* 0801144E: pop {pc} */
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
    regs.ai_index = R1;
    regs.ai_data_address = R2;
    return regs;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
AiDispatchRegs run_ai_handler_battle_RunObjectActorEndHandler_8011450(BattleObject *battle_object) {
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)battle_object;
    AIData *ai_data = battle_object->AIDataPtr;
    u32 actor_type = ai_data->ActorType;
    u32 ai_index = ai_data->AIIndex;
    AiDispatchRegs regs;

    /* No actor type: nothing to run. r1 = AI index, r2 = AI data pointer. */
    if (actor_type == 0) {
        regs.ai_index = ai_index;
        regs.ai_data_address = (uintptr_t)ai_data;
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
    AiDispatchRegs regs = run_ai_handler_battle_RunObjectActorEndHandler_8011450(G(BattleObject, R5));
    R1 = regs.ai_index;
    R2 = regs.ai_data_address;
    RETURN_TO_CALLER();
}

/* ── nullsub_43 ── */
/* nullsub_43 (0x080114D4): a no-op that returns to its caller.
 * The words that follow it (0x104, 0x108, ...) are a data table, not code,
 * so this port does not reproduce them. Referenced by address elsewhere. */

/* Does nothing. */
void nullsub_43_body(void) {
}

/* nullsub_43(lr = return address) -> (none) */
Next nullsub_43(void) {
    nullsub_43_body();
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_8011504 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r5;
} call_sprite_load_result;
/* register form: generated wrapper: sprite_load has no typed C interface yet */
static inline call_sprite_load_result call_sprite_load(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_load);
    return (call_sprite_load_result){R4, R5};
}

typedef struct {
    u32 r2, r4, r5;
} call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){R2, R4, R5};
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

typedef struct {
    u32 r0, r1, r2, r3, r4;
    bool c, v;
} call_object_createCollisionData_result_battleObject_initSpriteAndCollision_8011504;
/* register form: generated wrapper: object_createCollisionData has no typed C interface yet */
static inline call_object_createCollisionData_result_battleObject_initSpriteAndCollision_8011504
call_object_createCollisionData_battleObject_initSpriteAndCollision_8011504(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_createCollisionData);
    return (call_object_createCollisionData_result_battleObject_initSpriteAndCollision_8011504){
        R0, R1, R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r2, r4, r6, r7;
} call_object_setupCollisionData_result_battleObject_initSpriteAndCollision_8011504;
/* register form: generated wrapper: object_setupCollisionData has no typed C interface yet */
static inline call_object_setupCollisionData_result_battleObject_initSpriteAndCollision_8011504
call_object_setupCollisionData_battleObject_initSpriteAndCollision_8011504(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_setupCollisionData);
    return (call_object_setupCollisionData_result_battleObject_initSpriteAndCollision_8011504){R2, R4, R6, R7};
}

typedef struct {
    u32 r0;
} call_object_getFlip_result_battleObject_initSpriteAndCollision_8011504;
/* register form: generated wrapper: object_getFlip has no typed C interface yet */
static inline call_object_getFlip_result_battleObject_initSpriteAndCollision_8011504
call_object_getFlip_battleObject_initSpriteAndCollision_8011504(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlip);
    return (call_object_getFlip_result_battleObject_initSpriteAndCollision_8011504){R0};
}

typedef struct {
    u32 r1, r2, r3;
    bool c, v;
} call_sprite_setFlip_result_battleObject_initSpriteAndCollision_8011504;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_battleObject_initSpriteAndCollision_8011504
call_sprite_setFlip_battleObject_initSpriteAndCollision_8011504(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_battleObject_initSpriteAndCollision_8011504){R1, R2, R3, CARRY_FLAG(),
                                                                                    OVERFLOW_FLAG()};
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
    object = G(BattleObject, call_sprite_load(0x80, sprite_bank, sprite_index, (uintptr_t)object).r5);
    object = G(BattleObject, call_sprite_loadAnimationData((uintptr_t)object).r5);

    if (has_shadow != 0) {
        call_sprite_hasShadow((uintptr_t)object);
    } else {
        call_sprite_noShadow_battleObject_initSpriteAndCollision_8011504((uintptr_t)object);
    }

    /* Current animation is set; the animation copy is reset to 0xFF (no animation). */
    object->CurAnim = anim;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    /* Create the collision data. Without it, the init stops and returns 0. */
    u32 collision = call_object_createCollisionData_battleObject_initSpriteAndCollision_8011504((uintptr_t)object).r0;
    if (collision == 0) {
        return 0;
    }

    u32 collision_arg1 = packed_collision >> 24;
    u32 collision_arg2 = (packed_collision >> 16) & 0xFF;
    u32 collision_arg3 = (packed_collision >> 8) & 0xFF;
    call_object_setupCollisionData_battleObject_initSpriteAndCollision_8011504(
        collision, collision_arg1, collision_arg2, collision_arg3, (uintptr_t)object);

    /* Apply the object's current flip to its sprite. */
    u32 flip = call_object_getFlip_battleObject_initSpriteAndCollision_8011504((uintptr_t)object).r0;
    call_sprite_setFlip_battleObject_initSpriteAndCollision_8011504(flip, (uintptr_t)object);
    return 1;
}

/* Entry at the head of battleObject_initSpriteAndCollision_8011504: r0 -> r6, r1 -> r7. */
Next battleObject_initSpriteAndCollision_8011504(void) {
    R0 = battle_object_init_body(R0, R1, G(BattleObject, R5));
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
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler) {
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
HitEffectResult spawn_hit_effect(BattleObject *object, u32 soundArg, bool carry, bool overflow);
FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE
calc_final_damage_from_panel_damage(BattleObject *battleObject);
SpritePaletteInfo clear_final_palette(ObjectHeader *header);
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    u32 sound_param;
    bool c;
    bool v;
} call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A
call_PlaySoundEffect_basicHandleBattleObjectDamage_801156A(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A){
        sound_param, (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum {
    HIT_KIND_NORMAL = 0,          /* HP update, normal hit sound */
    HIT_KIND_NO_HP_UPDATE = 1,    /* HP is left alone */
    HIT_KIND_ALTERNATE_SOUND = 2, /* HP update, the other hit sound */
    ALTERNATE_HIT_SOUND = 0x6D
};

/* Extreme signed values, used to build compare operands that overflow. */
#define S32_MIN_BITS 0x80000000u
#define S32_MAX_BITS 0x7FFFFFFFu

/* Operands for SET_FLAGS_CMP(a, b) that leave the C and V flags as given. */

/* Result of the routine: the return value, the hit kind or palette mask, and the operands that set C and V. */

/* CMP operands that produce the requested carry and overflow flags. */
static CmpOperands_basicHandleBattleObjectDamage_801156A cmp_operands_for_cv(bool c, bool v) {
    CmpOperands_basicHandleBattleObjectDamage_801156A ops;
    if (c) {
        if (v) {
            ops.a = S32_MIN_BITS;
            ops.b = 1;
        } /* C=1 V=1 */
        else {
            ops.a = 1;
            ops.b = 0;
        } /* C=1 V=0 */
    } else {
        if (v) {
            ops.a = S32_MAX_BITS;
            ops.b = -1;
        } /* C=0 V=1 */
        else {
            ops.a = 0;
            ops.b = 1;
        } /* C=0 V=0 */
    }
    return ops;
}

/* Hit path: clear the palette tint; if damage was dealt, flash the object white and
 * play a hit sound chosen by the damage kind. lastDataAddress receives the address
 * of the object data that the last palette step worked on. */
static DamageOutcome hit_battle_object(u32 kind, u32 damage, BattleObject *object, u32 *lastDataAddress) {
    DamageOutcome out;
    SpritePaletteInfo palette;
    FinalPaletteResult white;
    call_PlaySoundEffect_result_basicHandleBattleObjectDamage_801156A sound;
    u32 objectAddress;
    u32 typeBits;
    u32 paletteAddress;

    palette = clear_final_palette((ObjectHeader *)object);
    objectAddress = (uintptr_t)object;
    typeBits = palette.shifted;
    paletteAddress = objectAddress + typeBits;
    *lastDataAddress = paletteAddress;
    out.result = 0;
    out.kind_or_palette_mask = kind;
    /* C and V are those of the palette address addition */
    out.flags = cmp_operands_for_cv(paletteAddress < objectAddress,
                                    ((~(typeBits ^ objectAddress) & (typeBits ^ paletteAddress)) >> 31) != 0);
    if (damage == 0) {
        return out;
    }

    white = force_white_palette_sprite_forceWhitePalette((ObjectHeader *)object);
    *lastDataAddress = (uintptr_t)white.sprite;
    out.kind_or_palette_mask = white.mask;
    if (kind == HIT_KIND_NORMAL) {
        sound = call_PlaySoundEffect_basicHandleBattleObjectDamage_801156A(SOUND_UNK_85, white.mask);
        out.kind_or_palette_mask = sound.sound_param;
        out.flags = cmp_operands_for_cv(sound.c, sound.v);
    } else if (kind == HIT_KIND_ALTERNATE_SOUND) {
        sound = call_PlaySoundEffect_basicHandleBattleObjectDamage_801156A(ALTERNATE_HIT_SOUND, white.mask);
        out.kind_or_palette_mask = sound.sound_param;
        out.flags = cmp_operands_for_cv(sound.c, sound.v);
    } else {
        /* No sound: the last flag setter is the comparison with the alternate-sound kind */
        out.result = 1;
        out.flags.a = kind;
        out.flags.b = HIT_KIND_ALTERNATE_SOUND;
    }
    return out;
}

/* Spawn the hit effect, total the panel damage and apply it to the object's HP. */
static DamageOutcome apply_collision_damage(u32 kind, u32 spawnArg2, BattleObject *object, bool carry, bool overflow,
                                            u32 *lastDataAddress) {
    DamageOutcome out;
    FinalDamageResult_calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE total;
    u32 damage;

    spawn_hit_effect(object, spawnArg2, carry, overflow);
    total = calc_final_damage_from_panel_damage(object);
    damage = total.finalDamage;
    *lastDataAddress = total.collisionData;

    if (kind != HIT_KIND_NO_HP_UPDATE) {
        s32 hp = object->HP;
        object->HP = hp - damage;
        /* Signed compare of the subtraction: is HP still above the damage? */
        if (hp <= (s32)damage) {
            /* HP ran out: report -1, with C and V clear (from 0 - 1) */
            out.result = -1;
            out.kind_or_palette_mask = kind;
            out.flags = cmp_operands_for_cv(false, false);
            return out;
        }
    }
    return hit_battle_object(kind, damage, object, lastDataAddress);
}

/* Apply damage to a battle object. Kind 1 skips the HP update. */
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object) {
    u32 lastDataAddress;

    /* The HP compare replaces the hit effect's C and V, so their starting values do not matter */
    return apply_collision_damage(kind, spawnArg2, object, false, false, &lastDataAddress);
}

Next basicHandleBattleObjectDamage_801156A(void) {
    u32 savedR4 = R4, savedR6 = R6;
    u32 lastDataAddress;
    DamageOutcome out =
        apply_collision_damage(R0, R2, G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG(), &lastDataAddress);
    R0 = out.result, R2 = out.kind_or_palette_mask, R3 = lastDataAddress;
    R4 = savedR4, R6 = savedR6;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080115CE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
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
    {
        SYNC_SNAP(R5) LR = (u32)0x80115DC | 1u;
        CALL_LEAF(object_spawnHiteffect, 0x80115DC);
        SYNC_CHECK(0x80115DC, R5);
        lr = LR;
        RET_ASSERT(0x80115DC);
    }
    /* 080115DC: bl calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE */
    {
        SYNC_SNAP(R5) LR = (u32)0x80115E0 | 1u;
        CALL_LEAF(calcFinalDamageAsPanelDamage1to5SumReturnFinalDamage_r0_PanelDamage6_r1_800E3BE, 0x80115E0);
        SYNC_CHECK(0x80115E0, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80115E0);
    }
    /* 080115E0: str r0, [sp] */
    ST32(SP, r0);
    /* 080115E2: str r1, [sp,#0xc] */
    ST32(SP + 0xC, r1);
    /* 080115E4: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080115E6: ldr r2, [sp,#8] */
    r2 = LD32(SP + 8);
    /* 080115E8: tst r2, r2 */
    if ((r2 & r2) != 0) {
        goto L_080115FC;
    }
    /* 080115EA: bne loc_80115FC */
    /* 080115EC: ldrh r1, [r5,#0x24] */
    r1 = LD16(r5 + 0x24);
    /* 080115EE: sub r1, r1, r0 */
    r1 = SUBS(r1, r0);
    nz = r1;
    /* 080115F0: strh r1, [r5,#0x24] */
    ST16(r5 + 0x24, r1);
    /* 080115F2: bgt loc_80115FC */
    if (COND_GT) {
        goto L_080115FC;
    }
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
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x8011600 | 1u;
        CALL_LEAF(sprite_clearFinalPalette, 0x8011600);
        SYNC_CHECK(0x8011600, R2, R5);
        lr = LR;
        RET_ASSERT(0x8011600);
    }
    /* 08011600: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 08011602: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_0801161E;
    }
    /* 08011604: beq loc_801161E */
    /* 08011606: bl sprite_forceWhitePalette */
    {
        SYNC_SNAP(R5) LR = (u32)0x801160A | 1u;
        CALL_LEAF(sprite_forceWhitePalette, 0x801160A);
        SYNC_CHECK(0x801160A, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801160A);
    }
    /* 0801160A: ldr r0, [sp,#8] */
    r0 = LD32(SP + 8);
    /* 0801160C: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08011614;
    }
    /* 0801160E: beq loc_8011614 */
    /* 08011610: mov r0, #1 */
    r0 = 1;
    /* 08011612: b loc_801161C */
    goto L_0801161C;
L_08011614:;
    /* 08011614: mov r0, #SOUND_UNK_85 */
    r0 = SOUND_UNK_85;
    /* 08011616: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5) LR = (u32)0x801161A | 1u;
        CALL_LEAF(PlaySoundEffect, 0x801161A);
        SYNC_CHECK(0x801161A, R1, R2, R5);
        lr = LR;
        RET_ASSERT(0x801161A);
    }
    /* 0801161A: mov r0, #0 */
    r0 = 0;
L_0801161C:;
    /* 0801161C: str r0, [sp,#4] */
    ST32(SP + 4, r0);
L_0801161E:;
    /* 0801161E: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 08011620: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08011624;
    }
    /* 08011622: beq loc_8011624 */
L_08011624:;
    /* 08011624: ldr r0, [sp,#4] */
    r0 = LD32(SP + 4);
    /* 08011626: add sp, sp, #0x10 */
    SP = SP + 0x10;
    /* 08011628: pop {pc} */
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
typedef struct {
    u32 r0, r2, r3, r5, r6, r7, r10;
} call_basicHandleBattleObjectDamage_801156A_result;
/* register form: generated wrapper: basicHandleBattleObjectDamage_801156A has no typed C interface yet */
static inline call_basicHandleBattleObjectDamage_801156A_result call_basicHandleBattleObjectDamage_801156A(
    u32 r0, u32 r2, BattleObject *r5) {
    R0 = r0;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(basicHandleBattleObjectDamage_801156A);
    return (call_basicHandleBattleObjectDamage_801156A_result){R0, R2, R3, R5, R6, R7, R10};
}

typedef struct {
    u32 r1, r2, r3, r4, r5, r6, r7;
} call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){R1, R2, R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r2, r3, r5, r6, r7, r10;
    bool c, v;
} call_PlaySoundEffect_result_object_applyDamage;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_applyDamage call_PlaySoundEffect_object_applyDamage(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_applyDamage){R2, R3, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Compare operands whose CMP leaves the given C and V flags (N and Z are clobbered by the caller anyway). */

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
DamageResult object_apply_damage(u32 r0, u32 r2, BattleObject *r5, u32 r4) {
    call_basicHandleBattleObjectDamage_801156A_result hit = call_basicHandleBattleObjectDamage_801156A(r0, r2, r5);

    DamageResult out;
    out.check_result = hit.r0;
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
    R0 = res.check_result;
    R4 = res.r4;
    SET_FLAGS_CMP(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* ── object_lerpPos ── */
/* BIOS Div (svc 6): signed numerator / denominator, returning the quotient. */
static u32 quotient_of(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* The interpolated point, and how far it lies from the start point. */

/* Linear interpolation of a 2D position: the point `step` / `totalSteps` of the
 * way from (startX, startY) to (endX, endY). The BIOS divide is signed. */
LerpedPos lerp_pos(u32 startX, u32 startY, u32 endX, u32 endY, u32 step, u32 totalSteps) {
    LerpedPos pos;
    u32 scaledDeltaX = (endX - startX) * step;
    u32 scaledDeltaY = (endY - startY) * step;

    pos.offsetX = quotient_of(scaledDeltaX, totalSteps);
    pos.offsetY = quotient_of(scaledDeltaY, totalSteps);
    pos.x = startX + pos.offsetX;
    pos.y = startY + pos.offsetY;
    return pos;
}

Next object_lerpPos(void) {
    LerpedPos pos = lerp_pos(R0, R1, R2, R3, R6, R7);
    /* flags of (start Y + Y offset); the divides have overwritten R1 by now */
    R0 = pos.x;
    R1 = pos.y;
    RETURN_TO_CALLER();
}

/* ── object_setAttack0 ── */
/* register form: The shared attack setter has no generated wrapper and
 * returns its results in multiple registers and condition flags. */
u32 set_attack_zero(u32 attack, u32 object) {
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
void set_attack1(u32 attack, u32 object) {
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
void start_attack2(u32 action, u32 object) {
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
ClearPwrAtkResult clear_pwr_atk_fields(BattleObject *battleObj);

enum {
    AI_ATTACK_VARS_OFFSET_object_setAttack3 = 0xA0, /* attack variables inside the AI data */
    ATTACK3_UNK_1C = 3                              /* value of Unk_1c for a type 3 attack */
};

/* Start a type 3 attack: set the action, reset its phase and hit element, then clear the
 * power attack state. Returns the second value handed back by that clear. */
u32 set_attack3(u8 action, BattleObject *object) {
    object->CurAction = action;
    object->CurPhaseAndPhaseInitialized = 0;

    AIAttackVars *attackVars = (AIAttackVars *)((u8 *)object->AIDataPtr + AI_ATTACK_VARS_OFFSET_object_setAttack3);
    attackVars->StepAndInitFlag = 0;
    attackVars->Unk_1c = ATTACK3_UNK_1C;

    return clear_pwr_atk_fields(object).targetClearValue;
}

Next object_setAttack3(void) {
    set_attack3((u8)R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setAttack4 ── */
/* register form: The shared attack setup has no generated wrapper and
 * returns its registers and flags directly to the caller. */
void start_attack4(u32 action, u32 object) {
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
typedef struct {
    u32 r0, r1;
    bool z, n, c, v;
} call_ai_clearPwrAtkStateFromBattleObject_801011A_result;
/* register form: generated wrapper: ai_clearPwrAtkStateFromBattleObject_801011A has no typed C interface yet */
static inline call_ai_clearPwrAtkStateFromBattleObject_801011A_result call_ai_clearPwrAtkStateFromBattleObject_801011A(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(ai_clearPwrAtkStateFromBattleObject_801011A);
    return (call_ai_clearPwrAtkStateFromBattleObject_801011A_result){
        R0, R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Attack setup shared by object_setAttack2..5 (bn6f 08011694-080116AE, THUMB).
 * Stores the action and attack variables on the battle object, clears the
 * power-attack state, and returns the value left in r2 (the unk_1c byte). */
#define AI_ATTACK_VARS_OFFSET_object_setAttack5 0xA0 /* attack vars block inside the AI data struct */

u32 set_object_attack(BattleObject *object, u32 action, u32 unk1c) {
    /* Set the current action and reset the phase, so the new attack starts fresh. */
    object->CurAction = action;
    object->CurPhaseAndPhaseInitialized = 0;

    /* Clear the hit element and set the unk_1c byte in the AI attack variables. */
    AIAttackVars *attackVars = G(AIAttackVars, (uintptr_t)object->AIDataPtr + AI_ATTACK_VARS_OFFSET_object_setAttack5);
    attackVars->StepAndInitFlag = 0;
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
void start_attack4(u32 action, u32 object);
AttackStepResult_aiAttack_stepStateMachine_80EB04C step_attack_state_machine(u32 object, AIAttackVars *attack_vars,
                                                                             u32 entry_r4, u32 entry_r6);

enum {
    AI_ATTACK_ACTION = 0x10, /* action byte the AI attack is started with */
};

/* Store the attack parameters in the AI attack vars, clear the target, then set up
 * the attack and run one step of its state machine at once. */
static AttackStepResult_aiAttack_stepStateMachine_80EB04C start_ai_attack(u32 attackBoost2, u32 duration,
                                                                          u32 difficultyTier,
                                                                          BattleObject *battleObject, u32 callerValue) {
    AIData *aiData = battleObject->AIDataPtr;
    AIAttackVars *attackVars = (AIAttackVars *)aiData->AttackVars;

    attackVars->AttackBoost2 = attackBoost2;
    attackVars->AttackDuration = duration;
    attackVars->AttackVariant = difficultyTier;
    attackVars->TargetObjectPtr = NULL;

    start_attack4(AI_ATTACK_ACTION, (uintptr_t)battleObject);
    return step_attack_state_machine((uintptr_t)battleObject, attackVars, (uintptr_t)aiData, callerValue);
}

/* Start the AI attack and hand the caller's two saved values back unchanged. */
SavedRegs_aiAttack_initVarsAndStart_80116AE init_attack_vars_and_start(u32 attackBoost2, u32 duration,
                                                                       u32 difficultyTier, BattleObject *battleObject,
                                                                       u32 callerValue, u32 savedFirst,
                                                                       u32 savedSecond) {
    start_ai_attack(attackBoost2, duration, difficultyTier, battleObject, callerValue);

    return (SavedRegs_aiAttack_initVarsAndStart_80116AE){savedFirst, savedSecond};
}

/* Restores r4 and r7. */
Next aiAttack_initVarsAndStart_80116AE(void) {
    u32 keptR4 = R4, keptR7 = R7;
    AttackStepResult_aiAttack_stepStateMachine_80EB04C step = start_ai_attack(R0, R1, R2, G(BattleObject, R5), R6);
    R1 = step.detail;
    R4 = keptR4;
    R7 = keptR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startBoostedAttack ── */
void start_attack4(u32 action, u32 object);
AttackStepResult_aiAttack_stepStateMachine_80EB04C step_attack_state_machine(u32 object, AIAttackVars *attack_vars,
                                                                             u32 entry_r4, u32 entry_r6);

enum {
    BOOSTED_ATTACK_ACTION = 0x10 /* attack action started by a boosted attack */
};

/* Start a boosted attack on the battle object: store the attack's boost and duration in its
 * AI attack variables, set the attack variant to 1, clear the target, start the attack action,
 * then run one step of the attack state machine on those variables.
 * The caller's AI data and AI state values are passed on to that step unchanged. */
static AttackStepResult_aiAttack_stepStateMachine_80EB04C start_boosted_attack(u32 boost, u32 duration,
                                                                               BattleObject *object, u32 caller_ai_data,
                                                                               u32 caller_ai_state) {
    AIAttackVars *ai_vars = (AIAttackVars *)object->AIDataPtr->AttackVars;

    ai_vars->AttackBoost2 = boost;
    ai_vars->AttackDuration = duration;
    ai_vars->AttackVariant = 1;
    ai_vars->TargetObjectPtr = NULL;

    start_attack4(BOOSTED_ATTACK_ACTION, (uintptr_t)object);
    return step_attack_state_machine((uintptr_t)object, ai_vars, caller_ai_data, caller_ai_state);
}

Next aiAttack_startBoostedAttack(void) {
    u32 saved_r7 = R7;
    AttackStepResult_aiAttack_stepStateMachine_80EB04C result =
        start_boosted_attack(R0, R1, G(BattleObject, R5), R4, R6);
    R7 = saved_r7;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR;
    /* 080116F6: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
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
    {
        R0 = r0;
        SYNC_SNAP(R3, R5, R7) LR = (u32)0x801170E | 1u;
        CALL_DIRECT(object_setAttack4);
        SYNC_CHECK(0x801170E, R3, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x801170E);
    }
    /* 0801170E: bl aiAttack_stepStateMachine_80EB04C */
    {
        R7 = r7;
        LR = (u32)0x8011712 | 1u;
        CALL_LEAF(aiAttack_stepStateMachine_80EB04C, 0x8011712);
        lr = LR;
        RET_ASSERT(0x8011712);
    }
    /* 08011712: pop {r7,pc} */
    {
        u32 a = SP;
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
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* Return a battle object to animation 0, then tear down its current AI attack. */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object) {
    battle_object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState_801171C(battle_object);
}

/* object_exitAttackState(r5 = battle object) -> r0-r3, nz, c, v */
Next object_exitAttackState(void) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState(G(BattleObject, R5));
    R0 = 0;
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    SET_FLAGS_ADD(0u - result.carry, result.carry);
    RETURN_TO_CALLER();
}

/* ── object_exitAttackState_801171C ── */
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
u32 clear_pwr_atk_state_and_flags(BattleObject *battle_object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

/* Offset of the attack variables inside the AI data block. */
#define AI_DATA_ATTACK_VARS 0xA0

/* AI flags that belong to the attack that ends (the literal at dword_8011760). */
#define ATTACK_AI_FLAGS 0x1000003F

/* Leave a battle object's attack state: drop invincibility, apply the chip delay,
 * tear down the attack's flags (skipped in attack state 4) and set action 8. */
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object) {
    AIData *aiData = object->AIDataPtr;
    AIAttackVars *attackVars = G(AIAttackVars, (uintptr_t)aiData + AI_DATA_ATTACK_VARS);
    ExitAttackResult result = {.ai_or_collision_data = (uintptr_t)aiData, .carry = 1, .keep_mask = 0xFFFFFFFF};

    attackVars->IsInvincible = 0;

    u32 kind = attackVars->Unk_1c;
    if (kind != 4) {
        if (kind == 2) {
            aiData->ChipLockoutTimer = attackVars->ChipUseDelay;
        }
        if (kind == 3) {
            aiData->BLeftCooldownTimer = attackVars->ChipUseDelay;
        }
        aiData->QueuedAttackBoost = 0;

        clear_ai_data_flags_ClearAIData_Unk_44_Flag(ATTACK_AI_FLAGS, object);
        result.ai_data = clear_pwr_atk_state_and_flags(object);
        ObjectFlagsResult cleared = clear_object_flags(OBJECT_FLAGS_USING_ACTION, object);
        result.ai_or_collision_data = cleared.collision_data;
        result.object_flags = cleared.flags;
        result.carry = 0;
        result.keep_mask = 0;
    }

    object->CurAction = CUR_ACTION_DELAY_WAIT;
    attackVars->StepAndInitFlag = 0;
    return result;
}

/* object_exitAttackState_801171C(r5 = battle object) -> r0-r3, nz, c, v */
Next object_exitAttackState_801171C(void) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState_801171C(G(BattleObject, R5));
    R0 = 0;
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    SET_FLAGS_ADD(0u - result.carry, result.carry);
    RETURN_TO_CALLER();
}

/* Shared entry: the jumping function has already pushed {r6, r7, lr}. */
Next loc_801171E(void) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState_801171C(G(BattleObject, R5));
    R0 = 0;
    R1 = result.ai_or_collision_data;
    R2 = (R2 & result.keep_mask) | result.object_flags;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    SET_FLAGS_ADD(0u - result.carry, result.carry);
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
u32 dispatch_b_button_attack(BattleObject *battle_obj, u32 ctx) {
    const u32 ai_data = (uintptr_t)battle_obj->AIDataPtr;
    const u32 attack_vars = ai_data + oAIData_AttackVars;
    const u8 b_button_idx = G(AIData, ai_data)->BButton;
    const u32 jump_table = A_off_80117D4;
    const u32 handler = LD32(jump_table + (b_button_idx << 2));

    return bx_handler(handler, (u32)(uintptr_t)battle_obj, ai_data, attack_vars, ctx);
}

/* calledOnBAtkProbInit_8011764(r5 = battle object, r10 = attack proc ctx) -> r0; r6/r7 preserved */
Next calledOnBAtkProbInit_8011764(void) {
    u32 saved_r6 = R6, saved_r7 = R7; /* register form: original's push {r6,r7,lr} */
    R0 = dispatch_b_button_attack(G(BattleObject, R5), R10);
    R6 = saved_r6; /* register form: original's pop {r6,r7,pc} */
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
static void call_buster_handler(u32 handler, u32 table_offset, u32 battle_object, u32 ai_data, u32 attack_vars,
                                u32 r10_value) {
    /* register form: the handler reads its arguments from the guest registers and is reached through a code address */
    R0 = table_offset;
    R1 = handler;
    R5 = battle_object;
    R6 = ai_data;
    R7 = attack_vars;
    R10 = r10_value;
    GUEST_CALL_ADDR(handler);
}

void dispatch_buster_attack(BattleObject *battle_object, u32 r10_value) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 attack_vars = (uintptr_t)ai_data + oAIData_AttackVars;
    u32 table_offset = ai_data->BPwrAtk << 2;
    u32 handler = off_80117D4[table_offset / sizeof(*off_80117D4)];
    call_buster_handler(handler, table_offset, (u32)(uintptr_t)battle_object, (uintptr_t)ai_data, attack_vars,
                        r10_value);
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
static u32 call_attack_handler(u32 handler, u32 object, u32 aiData, u32 attackVars, u32 callerR6, u32 callerR7) {
    R0 = handler; /* the handler finds its own address in r0 */
    R5 = object;
    R6 = aiData;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);
    R6 = callerR6;
    R7 = callerR7;
    return R0;
}

/* Run attack step `step` for battle `object`; returns the handler's r0. */
u32 dispatch_bpwr_attack(u32 step, BattleObject *object, u32 callerR6, u32 callerR7) {
    AIData *aiData = object->AIDataPtr;
    u32 attackVars = (uintptr_t)aiData + oAIData_AttackVars;
    u32 handler = off_80117D4[step];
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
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
typedef struct {
    u32 r0, r2, r3, r4;
    BattleObject *r5;
    u32 r6;
    AIAttackVars *r7;
} call_sub_8013D5E_result;
/* register form: generated wrapper: battle_rollChargeShotOutcome_8013D5E has no typed C interface yet */
static inline call_sub_8013D5E_result call_sub_8013D5E(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_rollChargeShotOutcome_8013D5E);
    return (call_sub_8013D5E_result){R0, R2, R3, R4, G(BattleObject, R5), R6, G(AIAttackVars, R7)};
}

u32 clear_attack_vars(AIAttackVars *attack_vars);
/* generated wrapper: ai_clearAttackVars calls its typed function clear_attack_vars directly (C values, no guest registers) */
static inline u32 call_ai_clearAttackVars(AIAttackVars *attack_vars) {
    return clear_attack_vars(attack_vars);
}

ChargeShotSetup setup_charge_shot(BattleObject *navi_addr, BattleObject *navi, AIAttackVars *attack_vars);
typedef struct {
    u32 result;
    bool c;
    bool v;
} call_busterBugChargeShotDamageCalcHappensHere_8011A7E_result;
/* generated wrapper: busterBugChargeShotDamageCalcHappensHere_8011A7E calls its typed function setup_charge_shot directly (C values, no guest registers) */
static inline call_busterBugChargeShotDamageCalcHappensHere_8011A7E_result
call_busterBugChargeShotDamageCalcHappensHere_8011A7E(BattleObject *r5, AIAttackVars *attack_vars) {
    ChargeShotSetup result = setup_charge_shot(r5, r5, attack_vars);
    return (call_busterBugChargeShotDamageCalcHappensHere_8011A7E_result){
        result.result, (u32)result.cmp_lhs >= (u32)result.cmp_rhs,
        ((((u32)result.cmp_lhs ^ (u32)result.cmp_rhs) &
          ((u32)result.cmp_lhs ^ ((u32)result.cmp_lhs - (u32)result.cmp_rhs))) >>
         31) != 0};
}

typedef struct {
    u32 r0, r2, r3, r4;
    BattleObject *r5;
    u32 r6;
} call_computeBeastDamageCap_801265A_result_megamanChargeShotBPwrAtk_init_8011A26;
/* register form: generated wrapper: computeBeastDamageCap_801265A has no typed C interface yet */
static inline call_computeBeastDamageCap_801265A_result_megamanChargeShotBPwrAtk_init_8011A26
call_computeBeastDamageCap_801265A_megamanChargeShotBPwrAtk_init_8011A26(u32 r5) {
    R5 = r5;
    GUEST_CALL(computeBeastDamageCap_801265A);
    return (call_computeBeastDamageCap_801265A_result_megamanChargeShotBPwrAtk_init_8011A26){
        R0, R2, R3, R4, G(BattleObject, R5), R6};
}

typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_megamanChargeShotBPwrAtk_init_8011A26;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_megamanChargeShotBPwrAtk_init_8011A26
call_GetBattleNaviStatsByte_AllianceFromBattleObject_megamanChargeShotBPwrAtk_init_8011A26(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_megamanChargeShotBPwrAtk_init_8011A26){R0, R6};
}

typedef struct {
    u32 r0, r2, r3;
    AIAttackVars *r7;
} call_GetPositiveSignedRNG_result_megamanChargeShotBPwrAtk_init_8011A26;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_megamanChargeShotBPwrAtk_init_8011A26
call_GetPositiveSignedRNG_megamanChargeShotBPwrAtk_init_8011A26(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_megamanChargeShotBPwrAtk_init_8011A26){R0, R2, R3, G(AIAttackVars, R7)};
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
enum { SHOT_CHECK_CANCEL = 1, SHOT_CHECK_BUSTER_BUG = 2 };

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
        call_computeBeastDamageCap_801265A_result_megamanChargeShotBPwrAtk_init_8011A26 cap =
            call_computeBeastDamageCap_801265A_megamanChargeShotBPwrAtk_init_8011A26((uintptr_t)object);
        damage = cap.r0;
        object = cap.r5;
    }
    attack_vars->Damage = damage;
    attack_vars->HitElementFlags = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;

    boost = call_GetBattleNaviStatsByte_AllianceFromBattleObject_megamanChargeShotBPwrAtk_init_8011A26(
                NAVI_STAT_CHANCE_BOOST, object)
                .r0;
    result.cmp_lhs = boost;
    result.cmp_rhs = 0;
    if (boost != 0) {
        /* Roll for whether the boost applies to this shot. */
        call_GetPositiveSignedRNG_result_megamanChargeShotBPwrAtk_init_8011A26 rng =
            call_GetPositiveSignedRNG_megamanChargeShotBPwrAtk_init_8011A26();
        u32 mask = (s32)boost < LARGE_CHANCE_BOOST ? 1 : 7;

        attack_vars = rng.r7;
        result.cmp_rhs = LARGE_CHANCE_BOOST;
        if ((rng.r0 & mask) != 0) {
            boost = 0;
        }
    }
    attack_vars->AttackBoost2 = boost;
    attack_vars->AttackVariant = 0;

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
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
BattleEmotion forward_battle_emotion(u32 alliance);
PositiveRngResult step_positive_rng(void);

enum {
    EMOTION_FORCES_BASE_DAMAGE = 5, /* with this emotion, Attack is ignored */
    CHARGE_SHOT_RESULT = 0x16,      /* value returned to the caller */
    DEFAULT_BOOST = 6,
    DAMAGE_PER_ATTACK_LEVEL = 10, /* damage per point of attack level */
    BOOST_STAT_KEPT = 6,          /* a bonus-turns stat of 6 is kept as it is */
    RARE_BOOST_STAT_A = 9,        /* these stats keep their value with 1/8 odds */
    RARE_BOOST_STAT_B = 0x23,
    RARE_ROLL_MASK = 7,  /* low 3 bits all zero: 1 in 8 */
    COMMON_ROLL_MASK = 1 /* low bit zero: 1 in 2 */
};

/* Set up the AI attack variables for a charge shot: its damage and the
 * second attack boost, which may be randomly replaced by the default. */
ChargeShotSetup setup_charge_shot(BattleObject *navi_addr, BattleObject *navi, AIAttackVars *attack_vars) {
    u32 attack_level = get_alliance_navi_stats_byte(navi_addr, offsetof(NaviStats, Attack)) + 1;
    u32 emotion = forward_battle_emotion(navi->Alliance).emotion;
    if (emotion == EMOTION_FORCES_BASE_DAMAGE) {
        attack_level = 1;
    }
    attack_vars->Damage = attack_level * DAMAGE_PER_ATTACK_LEVEL;

    u32 bonus_turns = get_alliance_navi_stats_byte(navi_addr, offsetof(NaviStats, EmotionWindowBonusTurns));

    u32 boost = bonus_turns;
    u32 last_compared = BOOST_STAT_KEPT;
    if (bonus_turns == 0) {
        boost = DEFAULT_BOOST;
    } else if (bonus_turns != BOOST_STAT_KEPT) {
        /* keep the stat's value with 1/2 odds (1/8 for the rare stats) */
        u32 roll = step_positive_rng().value;
        u32 roll_mask = COMMON_ROLL_MASK;
        last_compared = RARE_BOOST_STAT_A;
        if (bonus_turns != RARE_BOOST_STAT_A) {
            last_compared = RARE_BOOST_STAT_B;
        }
        if (bonus_turns == RARE_BOOST_STAT_A || bonus_turns == RARE_BOOST_STAT_B) {
            roll_mask = RARE_ROLL_MASK;
        }
        if (roll & roll_mask) {
            boost = DEFAULT_BOOST;
        }
    }
    attack_vars->AttackBoost2 = boost;
    /* the boost is stored as a whole word, so the three fields after it are cleared too */
    attack_vars->TimerOrCycles = 0;
    attack_vars->SubStepIndex = 0;
    attack_vars->AttackStepIndex = 0;

    attack_vars->HitElementFlags = 0;
    attack_vars->AttackVariant = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;

    ChargeShotSetup setup = {CHARGE_SHOT_RESULT, bonus_turns, last_compared};
    return setup;
}

/* busterBugChargeShotDamageCalcHappensHere_8011A7E(r5 = battle object, r7 = AI attack vars) -> r0 */
Next busterBugChargeShotDamageCalcHappensHere_8011A7E(void) {
    ChargeShotSetup setup = setup_charge_shot(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = setup.result;
    RETURN_TO_CALLER();
}

/* ── ai_clearAttackVars ── */
/* Reset the AI opponent's per-battle attack variables to zero and report success. The return value is
 * the AI module's "done" status. */

#define AI_MODULE_DONE_STATUS 0x33

/* sub_08011ADA(r7 = AI attack vars block) -> r0 = AI_MODULE_DONE_STATUS, NZ from r0 */
u32 clear_attack_vars(AIAttackVars *attack_vars) {
    attack_vars->HitElementFlags = 0;
    attack_vars->AttackVariant = 0;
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
    RETURN_TO_CALLER();
}

/* ── battle_setupAIAttackVars_8011AF2 ── */
u32 compute_beast_damage_cap(BattleObject *battle_object);

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

u32 is_battle_flag_0x40_set(void);

u32 allianceEntryStatus(BattleObject *battleObject);

enum {
    MAX_AI_ATTACK_DAMAGE = 5,
    NAVI_STAT_ATTACK_BOOST = 0x4D,
    NAVI_STAT_TRANSFORMATION = 0x2C,
    SPECIAL_TRANSFORMATION = 0x18,
    SPECIAL_ENTRY_STATUS = 0xD,
    NORMAL_ATTACK_TIMER = 0,
    SPECIAL_ATTACK_TIMER = 8,
    SETUP_RETURN_VALUE = 0x1E
};

/* battle_setupAIAttackVars_8011AF2: Set up AI attack variables for the current enemy. Clamps beast
 * damage to 5, zeroes auxiliary fields, queries navi stats, and picks the special sub-step with
 * timer 8 (entry status 0xD with battle flag 0x40 set, or transformation 0x18), else timer 0. */

sub_8011AF2_ret setup_ai_attack_vars_battle_setupAIAttackVars_8011AF2(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    /* Compute beast damage cap and clamp it */
    s32 damage = compute_beast_damage_cap(battle_obj);
    if (damage > MAX_AI_ATTACK_DAMAGE) {
        damage = MAX_AI_ATTACK_DAMAGE;
    }
    ai_vars->Damage = damage;

    /* Clear auxiliary attack fields */
    ai_vars->ExtraDamage = 0;
    ai_vars->HitElementFlags = 0;
    ai_vars->ChargeReadyFlag = 0;
    ai_vars->AttackBoost = 0;
    ai_vars->ChipUseDelay = 0;

    /* Fetch the side's attack boost stat */
    ai_vars->BoostTimerAndStepIndexes = get_alliance_navi_stats_byte(battle_obj, NAVI_STAT_ATTACK_BOOST);
    ai_vars->AttackVariant = 0;
    ai_vars->ScratchVarWord = 0;

    /* With battle flag 0x40 set, the entry status alone can select the special sub-step;
     * otherwise the side's transformation decides. */
    bool special = false;
    u32 timer = NORMAL_ATTACK_TIMER;
    u32 compared_value = 0;
    u32 compared_with = 0;

    if (is_battle_flag_0x40_set() != 0) {
        u32 status = allianceEntryStatus(battle_obj);
        compared_value = status;
        compared_with = SPECIAL_ENTRY_STATUS;
        special = status == SPECIAL_ENTRY_STATUS;
    }

    if (!special) {
        u32 transformation = get_alliance_navi_stats_byte(battle_obj, NAVI_STAT_TRANSFORMATION);
        compared_value = transformation;
        compared_with = SPECIAL_TRANSFORMATION;
        special = transformation == SPECIAL_TRANSFORMATION;
    }

    if (special) {
        timer = SPECIAL_ATTACK_TIMER;
        ai_vars->SubStepIndex = 1;
    }
    ai_vars->TimerOrCycles = timer;

    /* Clear temp attack object pointer in AI data */
    AIData *ai_data = battle_obj->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;

    /* return value, the zero just stored as the pointer, and the last comparison's operands */
    return (sub_8011AF2_ret){SETUP_RETURN_VALUE, 0, compared_value, compared_with};
}

Next battle_setupAIAttackVars_8011AF2(void) {
    sub_8011AF2_ret result =
        setup_ai_attack_vars_battle_setupAIAttackVars_8011AF2(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.r0;
    RETURN_TO_CALLER();
}

/* ── battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A ── */
/*
 * battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A: Proposed name: aiAttack_initAttackVarsOnEntry_8011B4A. Resets the AI attack variables of a
 * battle object when its attack step starts and sets the first step timer.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011B4A-08011BA2
 * THUMB, bn6f asm00_2.s:6916). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8011B4A_typed) */
static Next L_battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011B4A:;
    /* 08011B4A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011B4C: bl computeBeastDamageCap_801265A */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x8011B50 | 1u;
        CALL_LEAF(computeBeastDamageCap_801265A, 0x8011B50);
        SYNC_CHECK(0x8011B50, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8011B50);
    }
    /* 08011B50: cmp r0, #5 */
    if ((s32)r0 <= (s32)5) {
        goto L_08011B56;
    }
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
    /* 08011B5E: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011B60: strb r0, [r7,#oAIAttackVars_ChargeReadyFlag] */
    ST8(r7 + oAIAttackVars_ChargeReadyFlag, r0);
    /* 08011B62: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08011B64: strb r0, [r7,#oAIAttackVars_ChipUseDelay] */
    ST8(r7 + oAIAttackVars_ChipUseDelay, r0);
    /* 08011B66: mov r1, #0x4d */
    r1 = 0x4D;
    /* 08011B68: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x8011B6C | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8011B6C);
        SYNC_CHECK(0x8011B6C, R5, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8011B6C);
    }
    /* 08011B6C: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08011B6E: mov r1, #0 */
    r1 = 0;
    /* 08011B70: strb r1, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r1);
    /* 08011B72: mov r0, #0 */
    r0 = 0;
    /* 08011B74: str r0, [r7,#oAIAttackVars_ScratchVar] */
    ST32(r7 + oAIAttackVars_ScratchVar, r0);
    /* 08011B76: bl battle_testFlag0x40_800A8F8 */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x8011B7A | 1u;
        CALL_LEAF(battle_testFlag0x40_800A8F8, 0x8011B7A);
        SYNC_CHECK(0x8011B7A, R5, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x8011B7A);
    }
    /* 08011B7A: beq loc_8011B84 */
    if (COND_EQ) {
        goto L_08011B84;
    }
    /* 08011B7C: bl battle_getAllianceEntryStatus_802E4B8 */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x8011B80 | 1u;
        CALL_LEAF(battle_getAllianceEntryStatus_802E4B8, 0x8011B80);
        SYNC_CHECK(0x8011B80, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8011B80);
    }
    /* 08011B80: cmp r0, #0xd */
    nz = SUBS(r0, 0xD);
    /* 08011B82: beq loc_8011B90 */
    if (COND_EQ) {
        goto L_08011B90;
    }
L_08011B84:;
    /* 08011B84: mov r1, #0x2c */
    r1 = 0x2C;
    /* 08011B86: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x8011B8A | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8011B8A);
        SYNC_CHECK(0x8011B8A, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8011B8A);
    }
    /* 08011B8A: mov r1, #0 */
    r1 = 0;
    /* 08011B8C: cmp r0, #0x17 */
    nz = SUBS(r0, 0x17);
    /* 08011B8E: bne loc_8011B96 */
    if (COND_NE) {
        goto L_08011B96;
    }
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8011B4A_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_bPwrAtk_setupVarsWithCappedDamage_8011B4A(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011BA2:;
    /* 08011BA2: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011BA4: mov r0, #0x1e */
    r0 = 0x1E;
    /* 08011BA6: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011BA8: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011BAC | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011BAC);
        SYNC_CHECK(0x8011BAC, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011BAC);
    }
    /* 08011BAC: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011BAE: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011BB0: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011BB2: mov r0, #1 */
    r0 = 1;
    /* 08011BB4: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011BB6: mov r0, #1 */
    r0 = 1;
    /* 08011BB8: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011BD0:;
    /* 08011BD0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011BD2: mov r0, #0x32 */
    r0 = 0x32;
    /* 08011BD4: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011BD6: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011BDA | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011BDA);
        SYNC_CHECK(0x8011BDA, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011BDA);
    }
    /* 08011BDA: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011BDC: mov r0, #0x8a */
    r0 = 0x8A;
    /* 08011BDE: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011BE0: mov r0, #1 */
    r0 = 1;
    /* 08011BE2: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011BE4: mov r0, #0x35 */
    r0 = 0x35;
    nz = r0;
    /* 08011BE6: pop {pc} */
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
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);
/* generated wrapper: battle_beastPwrAtk_addScaledBase_8012642 calls its typed function add_scaled_base directly (C values, no guest registers) */
static inline u32 call_battle_beastPwrAtk_addScaledBase_8012642_ai_setupBeastOutAttackDamage(u32 base, u32 scale,
                                                                                             BattleObject *r5) {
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
static u32 setup_beast_out_attack_damage(BattleObject *battle_object, AIAttackVars *attack_vars) {
    u32 damage = call_battle_beastPwrAtk_addScaledBase_8012642_ai_setupBeastOutAttackDamage(
        BEAST_OUT_ATTACK_POWER_BASE, BEAST_OUT_ATTACK_POWER_BASE, battle_object);

    attack_vars->Damage = damage;
    attack_vars->ExtraDamage = BEAST_OUT_ATTACK_EXTRA_DAMAGE;
    attack_vars->HitElementFlags = BEAST_OUT_ATTACK_INIT_FLAG;
    return BEAST_OUT_ATTACK_RESULT;
}

/* ai_setupBeastOutAttackDamage(r5 = battle object, r7 = AI attack vars) -> r0 */
Next ai_setupBeastOutAttackDamage(void) {
    R0 = setup_beast_out_attack_damage(G(BattleObject, R5), G(AIAttackVars, R7));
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011C00:;
    /* 08011C00: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011C02: mov r0, #0x28 */
    r0 = 0x28;
    /* 08011C04: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011C06: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011C0A | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011C0A);
        SYNC_CHECK(0x8011C0A, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011C0A);
    }
    /* 08011C0A: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011C0C: mov r0, #0x8a */
    r0 = 0x8A;
    /* 08011C0E: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011C10: mov r0, #3 */
    r0 = 3;
    /* 08011C12: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011C14: mov r0, #0x3c */
    r0 = 0x3C;
    nz = r0;
    /* 08011C16: pop {pc} */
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
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum {
    BEAST_POWER_INITIAL_DAMAGE = 30,
    BEAST_POWER_BASE_DAMAGE = 20,
    BEAST_POWER_INITIAL_TIMER = 0x3D,
    BEAST_POWER_INITIAL_SUBSTEP = 0x2D,
    BEAST_POWER_INITIAL_BOOST_WORD = (BEAST_POWER_INITIAL_TIMER << 8) | (BEAST_POWER_INITIAL_SUBSTEP << 16)
};

/* Scale the Beast Mode attack damage and initialize its timing and attack steps.
 * Returns the damage scaling terms. */
static BeastScaledPower init_beast_power_attack_vars(BattleObject *battle_object, AIAttackVars *attack_vars) {
    const u32 boost_word = BEAST_POWER_INITIAL_BOOST_WORD;
    u32 unchanged_object; /* the scaling hands the same battle object back */
    BeastScaledPower power =
        add_scaled_base(BEAST_POWER_INITIAL_DAMAGE, BEAST_POWER_BASE_DAMAGE, battle_object, &unchanged_object);

    attack_vars->Damage = power.total;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    attack_vars->HitElementFlags = AI_ATTACK_INIT_BEAST_SCALED_SETUP;

    /* Initialize AttackBoost2 through AttackStepIndex in one word. */
    __builtin_memcpy(&attack_vars->AttackBoost2, &boost_word, sizeof(boost_word));
    return power;
}

Next battle_beastPwrAtkInitAttackVars(void) {
    BeastScaledPower power = init_beast_power_attack_vars(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = BEAST_POWER_INITIAL_TIMER;
    RETURN_TO_CALLER();
}

/* ── battle_bPwrAtk_setupParams3E_8011C38 ── */
/*
 * battle_bPwrAtk_setupParams3E_8011C38: Proposed name: battle_beastPwrAtk_applyStepDamageA_8011C38. Sets the damage and extra damage
 * values for one B+power attack step using the scaled base damage helper
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011C38-08011C5E
 * THUMB, bn6f asm00_2.s:7073). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8011C38_typed) */
static Next L_battle_bPwrAtk_setupParams3E_8011C38(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011C38:;
    /* 08011C38: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011C3A: mov r0, #0x28 */
    r0 = 0x28;
    /* 08011C3C: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011C3E: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011C42 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011C42);
        SYNC_CHECK(0x8011C42, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011C42);
    }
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
    /* 08011C4E: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011C50: mov r0, #1 */
    r0 = 1;
    /* 08011C52: lsl r0, r0, #8 */
    r0 = (r0 << 8);
    /* 08011C54: add r0, #0xf */
    r0 = ADDS(r0, 0xF);
    /* 08011C56: lsl r0, r0, #8 */
    {
        u32 t = (r0 << 8);
        c = ((r0 >> 24) & 1);
        r0 = t;
    }
    /* 08011C58: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08011C5A: mov r0, #0x3e */
    r0 = 0x3E;
    nz = r0;
    /* 08011C5C: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8011C38_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtk_setupParams3E_8011C38);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_setupParams3E_8011C38(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_bPwrAtk_setupParams3E_8011C38(void) {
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

BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

/* Initializes the AI state for the SpoutCross beast-power attack:
 * computes the attack's damage (base 20, power modifier 10, scaled by
 * the battle object's damage multiplier) and stores it with the remaining
 * attack parameters into the attack-vars block.
 * The original stores AttackBoost2 as one 32-bit word, which also
 * zeroes the three bytes after it; the same bytes are written here
 * as separate fields, in the same order. */
static void spoutcrossBPwrAtk_init(AIAttackVars *vars, BattleObject *battle_object) {
    u32 battle_object_out; /* the helper hands the same battle object back */
    BeastScaledPower scaled = add_scaled_base(BEAST_POWER_BASE_DAMAGE_spoutcrossBPwrAtk_init_8011C5E,
                                              BEAST_POWER_MODIFIER, battle_object, &battle_object_out);

    vars->Damage = scaled.total;
    vars->AttackBoost = 0;
    vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    vars->AttackVariant = BEAST_POWER_AI_TIER;
    vars->AttackBoost2 = BEAST_POWER_ATTACK_BOOST2;
    vars->TimerOrCycles = 0;
    vars->SubStepIndex = 0;
    vars->AttackStepIndex = 0;
    vars->HitElementFlags = AI_ATTACK_INIT_BEAST_POWER_SETUP;
}

Next spoutcrossBPwrAtk_init_8011C5E(void) {
    spoutcrossBPwrAtk_init(G(AIAttackVars, R7), G(BattleObject, R5));
    R0 = 0x25; /* action id: SpoutCross beast-power attack */
    RETURN_TO_CALLER();
}

/* ── battle_initBeastPwrAttackVars_8011C88 ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum { BEAST_ATTACK_BASE_DAMAGE = 0x28, BEAST_ATTACK_DAMAGE_STEP = 0x14, BEAST_ATTACK_INIT_RESULT = 0x3F };

/* Initialize the AI attack with damage scaled by the Beast Out multiplier. */
static u32 init_beast_scaled_attack_vars(AIAttackVars *attack_vars, BattleObject *battle_object) {
    /* the helper's battle object hand-back is not needed: the caller keeps its own */
    u32 unused_battle_object;
    u32 damage =
        add_scaled_base(BEAST_ATTACK_BASE_DAMAGE, BEAST_ATTACK_DAMAGE_STEP, battle_object, &unused_battle_object).total;

    attack_vars->Damage = damage;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->AttackVariant = 1;
    attack_vars->HitElementFlags = AI_ATTACK_INIT_BEAST_SCALED_SETUP;

    return BEAST_ATTACK_INIT_RESULT;
}

Next battle_initBeastPwrAttackVars_8011C88(void) {
    R0 = init_beast_scaled_attack_vars(G(AIAttackVars, R7), G(BattleObject, R5));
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
    attackVars->AttackVariant = AI_INITIAL_DIFFICULTY_TIER;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
    return AI_INIT_RESULT;
}

/* aiAttack_setInitialDifficultyAndChipDelay_8011CA8(AI attack vars) -> result, nz */
Next aiAttack_setInitialDifficultyAndChipDelay_8011CA8(void) {
    R0 = init_ai_difficulty_and_chip_delay(G(AIAttackVars, R7));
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011CB4:;
    /* 08011CB4: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08011CB6: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 08011CB8: bl useChipRelated_80127C0 */
    {
        R0 = r0;
        cpu.nz = nz;
        SYNC_SNAP(R4, R7) LR = (u32)0x8011CBC | 1u;
        CALL_LEAF(useChipRelated_80127C0, 0x8011CBC);
        SYNC_CHECK(0x8011CBC, R4, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x8011CBC, 0)) {
            RET_MISMATCH(0x8011CBC);
        }
    }
    /* 08011CBC: cmp r0, #0x53 */
    nz = SUBS(r0, 0x53);
    /* 08011CBE: beq loc_8011CC4 */
    if (COND_EQ) {
        goto L_08011CC4;
    }
    /* 08011CC0: cmp r0, #0x54 */
    nz = SUBS(r0, 0x54);
    /* 08011CC2: bne loc_8011CCA */
    if (COND_NE) {
        goto L_08011CCA;
    }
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
    if (COND_NE) {
        goto L_08011CD2;
    }
    /* 08011CCE: mov r0, #0x11 */
    r0 = 0x11;
    /* 08011CD0: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
L_08011CD2:;
    /* 08011CD2: mov r0, #0x41 */
    r0 = 0x41;
    nz = r0;
L_08011CD4:;
    /* 08011CD4: pop {r4,pc} */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011CD6:;
    /* 08011CD6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011CD8: mov r0, #0x3c */
    r0 = 0x3C;
    /* 08011CDA: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011CDC: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011CE0 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011CE0);
        SYNC_CHECK(0x8011CE0, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011CE0);
    }
    /* 08011CE0: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011CE2: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011CE4: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011CE6: mov r0, #0x10 */
    r0 = 0x10;
    /* 08011CE8: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
    /* 08011CEA: mov r0, #0x80 */
    r0 = 0x80;
    /* 08011CEC: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08011CF8:;
    /* 08011CF8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011CFA: mov r0, #0x28 */
    r0 = 0x28;
    /* 08011CFC: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011CFE: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011D02 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011D02);
        SYNC_CHECK(0x8011D02, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8011D02);
    }
    /* 08011D02: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011D04: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011D06: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011D08: mov r1, #0x2c */
    r1 = 0x2C;
    /* 08011D0A: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011D0E | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8011D0E);
        SYNC_CHECK(0x8011D0E, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8011D0E);
    }
    /* 08011D0E: mov r1, #0 */
    r1 = 0;
    /* 08011D10: cmp r0, #4 */
    nz = SUBS(r0, 4);
    /* 08011D12: beq loc_8011D16 */
    if (COND_EQ) {
        goto L_08011D16;
    }
    /* 08011D14: mov r1, #1 */
    r1 = 1;
L_08011D16:;
    /* 08011D16: strb r1, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r1);
    /* 08011D18: mov r0, #0 */
    r0 = 0;
    /* 08011D1A: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011D1C: mov r0, #0x45 */
    r0 = 0x45;
    nz = r0;
    /* 08011D1E: pop {pc} */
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

/* ── battle_bPwrAtk_setupParams46_8011D20 ── */
/*
 * battle_bPwrAtk_setupParams46_8011D20: Proposed name: battle_beastPwrAtk_applyStepDamageB_8011D20. Sets the damage and extra damage
 * values for a second B+power attack step using the scaled base damage helper
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08011D20-08011D38
 * THUMB, bn6f asm00_2.s:7235). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8011D20_typed) */
static Next L_battle_bPwrAtk_setupParams46_8011D20(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011D20:;
    /* 08011D20: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011D22: mov r0, #0x46 */
    r0 = 0x46;
    /* 08011D24: mov r1, #0x1e */
    r1 = 0x1E;
    /* 08011D26: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011D2A | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011D2A);
        SYNC_CHECK(0x8011D2A, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011D2A);
    }
    /* 08011D2A: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011D2C: mov r0, #0x9e */
    r0 = 0x9E;
    /* 08011D2E: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011D30: mov r0, #0x40 */
    r0 = 0x40;
    /* 08011D32: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011D34: mov r0, #0x46 */
    r0 = 0x46;
    nz = r0;
    /* 08011D36: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8011D20_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtk_setupParams46_8011D20);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_setupParams46_8011D20(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_bPwrAtk_setupParams46_8011D20(void) {
    R0 = sub_8011D20_typed(R5, R7);
    return DONE;
}

/* ── ai_initBeastPwrAttackVars ── */
/* Constants for the Beast Out power attack (values from the original code). */
enum {
    BEAST_PWR_BASE_DAMAGE = 40, /* base damage passed to the scaling helper */
    BEAST_OUT_MULTI_RAW = 20,   /* beast-out multiplier passed to the helper, which clamps it */
    /* AI state the caller dispatches to after this setup (ID with no known name) */
    AI_NEXT_STATE_BEAST_PWR_INIT = 0x4A,
};

BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

/* Beast Out power attack: reset the AI's per-attack state and compute the
 * attack's base damage. The attack-vars block holds the persistent state;
 * the battle object is read by the damage-scaling helper. Returns the next
 * AI state. */
static u32 init_beast_pwr_attack_vars(AIAttackVars *attack_vars, BattleObject *battle_object) {
    /* Clear the persistent attack state. */
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackBoost = 0;

    /* Fixed extra damage for this attack. */
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    /* Base damage: the base scaled by the beast-out multiplier via the shared helper.
     * The object the helper hands back is not needed here. */
    u32 unused_object;
    BeastScaledPower power = add_scaled_base(BEAST_PWR_BASE_DAMAGE, BEAST_OUT_MULTI_RAW, battle_object, &unused_object);
    attack_vars->Damage = power.total;

    return AI_NEXT_STATE_BEAST_PWR_INIT;
}

/* ai_initBeastPwrAttackVars: takes the battle object and the attack-vars
 * pointer from the guest registers and returns the next AI state. The battle
 * object register is left as it was on entry. */
Next ai_initBeastPwrAttackVars(void) {
    u32 battle_object = R5;
    R0 = init_beast_pwr_attack_vars(G(AIAttackVars, R7), G(BattleObject, battle_object));
    R5 = battle_object;
    RETURN_TO_CALLER();
}

/* ── battle_initChargeAttackVars_8011D54 ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum {
    CHARGE_ATTACK_BASE_DAMAGE = 0x5A,
    CHARGE_ATTACK_DAMAGE_PER_BEAST_LEVEL = 0x14,
    CHARGE_ATTACK_INIT_RESULT = 0x1A
};

/* Reset charge state and set up damage for the Beast Power attack. */
static u32 init_attack_vars_8011d54(AIAttackVars *attackVars, BattleObject *battle_object) {
    u32 helper_battle_object; /* handed back by the damage helper, not needed here */

    attackVars->ChargeReadyFlag = 0;
    attackVars->ChipUseDelay = 0;
    attackVars->AttackBoost = 0;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;

    attackVars->Damage = add_scaled_base(CHARGE_ATTACK_BASE_DAMAGE, CHARGE_ATTACK_DAMAGE_PER_BEAST_LEVEL, battle_object,
                                         &helper_battle_object)
                             .total;

    attackVars->HitElementFlags = AI_ATTACK_INIT_GENERIC_SETUP;
    return CHARGE_ATTACK_INIT_RESULT;
}

/* battle_initChargeAttackVars_8011D54(r5 = battle object, r7 = attack vars) -> r0 */
Next battle_initChargeAttackVars_8011D54(void) {
    u32 object = R5;
    R0 = init_attack_vars_8011d54(G(AIAttackVars, R7), G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_initAttackVars_8011D74 ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum { BEAST_PWR_ATK_BASE_DAMAGE = 10, BEAST_PWR_ATK_INITIAL_TIMER = 24, BEAST_PWR_ATK_INIT_RESULT = 0x4D };

/* Set up the B+power attack with damage scaled by the beast-out multiplier. */
static u32 init_attack_vars_8011D74(BattleObject *object, AIAttackVars *attackVars) {
    u32 sameObject; /* the damage helper hands the battle object back unchanged */
    BeastScaledPower power = add_scaled_base(BEAST_PWR_ATK_BASE_DAMAGE, BEAST_PWR_ATK_BASE_DAMAGE, object, &sameObject);

    attackVars->Damage = power.total;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attackVars->HitElementFlags = AI_ATTACK_INIT_GENERIC_SETUP;
    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = 0;

    /* Set TimerOrCycles and clear both step indices and AttackBoost2 in one word. */
    const u32 initialState = BEAST_PWR_ATK_INITIAL_TIMER << 8;
    __builtin_memcpy(&attackVars->AttackBoost2, &initialState, sizeof(initialState));

    return BEAST_PWR_ATK_INIT_RESULT;
}

/* battle_beastPwrAtk_initAttackVars_8011D74(r5 = object, r7 = AIAttackVars) -> r0 */
Next battle_beastPwrAtk_initAttackVars_8011D74(void) {
    R0 = init_attack_vars_8011D74(G(BattleObject, R5), G(AIAttackVars, R7));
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011D9C:;
    /* 08011D9C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011DB2 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011DB2);
        SYNC_CHECK(0x8011DB2, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011DB2);
    }
    /* 08011DB2: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011DB4: mov r0, #0x80 */
    r0 = 0x80;
    /* 08011DB6: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011DB8: mov r0, #0x4c */
    r0 = 0x4C;
    nz = r0;
    /* 08011DBA: pop {pc} */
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
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum {
    BEAST_PWR_ATK_DAMAGE_BASE = 0x32,
    BEAST_PWR_ATK_DAMAGE_SCALE = 0x14,
    BEAST_PWR_ATK_INIT_FLAG = 4,
    BEAST_PWR_ATK_SETUP_RESULT = 0x4E
};

/* Reset the charge, delay and boost state for a Beast Out power attack and compute its damage. */
static u32 setup_beast_pwr_atk_vars(BattleObject *battle_object, AIAttackVars *attack_vars) {
    u32 setup;
    BeastScaledPower power;
    u32 returned_object; /* the helper hands back the same battle object; not needed here */

    attack_vars->ChargeReadyFlag = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    power = add_scaled_base(BEAST_PWR_ATK_DAMAGE_BASE, BEAST_PWR_ATK_DAMAGE_SCALE, battle_object, &returned_object);
    attack_vars->Damage = power.total;

    attack_vars->HitElementFlags = BEAST_PWR_ATK_INIT_FLAG;

    setup = BEAST_PWR_ATK_SETUP_RESULT;
    return setup;
}

Next ai_setupBeastPwrAtkVars(void) {
    u32 setup = setup_beast_pwr_atk_vars(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = setup;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011DDC:;
    /* 08011DDC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011DF2 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011DF2);
        SYNC_CHECK(0x8011DF2, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011DF2);
    }
    /* 08011DF2: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011DF4: mov r0, #1 */
    r0 = 1;
    /* 08011DF6: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08011DF8: mov r0, #0x4f */
    r0 = 0x4F;
    nz = r0;
    /* 08011DFA: pop {pc} */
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
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum {
    BEAST_PWR_ATK_BASE_DAMAGE_battle_initBeastPwrAtkVars = 0x50, /* starting total of the damage calculation */
    BEAST_PWR_ATK_DAMAGE_PER_MULTI = 0x14,                       /* damage added per step of the Beast Out multiplier */
    BEAST_PWR_ATK_INIT_RETURN = 0x50                             /* value handed back to the caller after setup */
};

/* Initialise the Beast Power attack variables for a battle AI.
 * Clears the charge and chip-delay state, sets the extra damage of the beast special,
 * computes the base damage scaled by the object's Beast Out multiplier, and marks the
 * variables as initialised. Returns the scaled damage calculation. */
static BeastScaledPower init_beast_pwr_atk_vars(AIAttackVars *vars, BattleObject *battle_object) {
    u32 handed_back_object; /* the caller keeps its own battle object */

    vars->ChargeReadyFlag = 0;
    vars->ChipUseDelay = 0;
    vars->AttackBoost = 0;
    vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    BeastScaledPower power = add_scaled_base(BEAST_PWR_ATK_BASE_DAMAGE_battle_initBeastPwrAtkVars,
                                             BEAST_PWR_ATK_DAMAGE_PER_MULTI, battle_object, &handed_back_object);
    vars->Damage = power.total;

    vars->HitElementFlags = AI_ATTACK_INIT_GENERIC_SETUP;
    return power;
}

/* battle_initBeastPwrAtkVars(r5 = battle object, r7 = attack vars) -> r0 = 0x50; c, v from the damage addition */
Next battle_initBeastPwrAtkVars(void) {
    BeastScaledPower power = init_beast_pwr_atk_vars(G(AIAttackVars, R7), G(BattleObject, R5));
    R0 = BEAST_PWR_ATK_INIT_RETURN;
    RETURN_TO_CALLER();
}

/* ── ai_beastSpAtkInit ── */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

/* Named values for the Beast-Out special attack setup. */
enum {
    BEAST_SP_ATK_BASE_DAMAGE = 0x32,          /* damage before the Beast-Out bonus */
    BEAST_SP_ATK_DAMAGE_PER_MULTIPLIER = 0xA, /* bonus per step of the damage multiplier */
    BEAST_SP_ATK_CHARGE_CYCLES = 2,           /* charge cycles set at init */
    AI_OPCODE_NEXT_BEAST_SP_ATK = 0x52,       /* AI script opcode returned to the script engine */
};

/* Initialise the Beast-Out special-attack state of the AI whose attack vars
 * are passed in: clear the charge/delay bookkeeping, seed the extra damage,
 * compute the damage with the attacker's Beast-Out multiplier, and mark the
 * attack as initialised. Returns the next AI-script opcode. */
static u32 beast_sp_atk_init(AIAttackVars *aiVars, BattleObject *battleObject) {
    aiVars->ChargeReadyFlag = 0;
    aiVars->ChipUseDelay = 0;
    aiVars->AttackBoost = 0;
    aiVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SPECIAL;

    u32 helperBattleObject; /* handed back by the damage helper, not needed here */
    BeastScaledPower power = add_scaled_base(BEAST_SP_ATK_BASE_DAMAGE, BEAST_SP_ATK_DAMAGE_PER_MULTIPLIER, battleObject,
                                             &helperBattleObject);
    aiVars->Damage = power.total;

    aiVars->HitElementFlags = 0;
    aiVars->ChargeCycles = BEAST_SP_ATK_CHARGE_CYCLES;

    return AI_OPCODE_NEXT_BEAST_SP_ATK;
}

/* ai_beastSpAtkInit(r5 = battle object, r7 = AI attack vars, r10 = toolkit)
 * -> r0 = next script opcode (0x52); r5 is left unchanged */
Next ai_beastSpAtkInit(void) {
    R0 = beast_sp_atk_init(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_initAllianceAttackVars_8011E40 ── */
u32 get_alliance_list(BattleObject *obj_addr);
SpendBugfragsResult spend_alliance_bugfrags(u32 amount, BattleObject *object);

enum {
    /* Attack-variable setup values. */
    PWRATK_DAMAGE_WITH_ALLIANCE = 200,
    PWRATK_DAMAGE_WITHOUT_ALLIANCE = 80,
    PWRATK_TIER_WITH_ALLIANCE = 6,

    /* Value handed back to the caller once the setup is done. */
    PWRATK_SETUP_RESULT = 0x13
};

typedef struct {
    u32 difficultyTier;
    bool carry;
    bool overflow;
} AttackVarsSetup;

/* Reset the AI's attack variables and choose its damage and difficulty tier. */
static AttackVarsSetup init_ai_attack_vars(AIAttackVars *attackVars, BattleObject *battleObject,
                                           SpendBugfragsResult bugfragSpend) {
    AttackVarsSetup setup;
    u32 damage;
    u32 allianceResult;

    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attackVars->HitElementFlags = AI_ATTACK_INIT_AI_INIT;

    allianceResult = get_alliance_list(battleObject);
    if ((s32)allianceResult >= 1) {
        u32 flagSum;

        bugfragSpend = spend_alliance_bugfrags(1, battleObject);
        flagSum = bugfragSpend.flag_a + bugfragSpend.flag_b;

        damage = PWRATK_DAMAGE_WITH_ALLIANCE;
        setup.difficultyTier = PWRATK_TIER_WITH_ALLIANCE;
        /* the carry and overflow of the spend's final addition survive to the return */
        setup.carry = flagSum < bugfragSpend.flag_a;
        setup.overflow = ((~(bugfragSpend.flag_a ^ bugfragSpend.flag_b) & (bugfragSpend.flag_a ^ flagSum)) >> 31) != 0;
    } else {
        damage = PWRATK_DAMAGE_WITHOUT_ALLIANCE;
        setup.difficultyTier = 0;
        /* carry and overflow are those of the "allianceResult >= 1" comparison */
        setup.carry = allianceResult >= 1;
        setup.overflow = (((allianceResult ^ 1) & (allianceResult ^ (allianceResult - 1))) >> 31) != 0;
    }

    attackVars->Damage = damage;
    attackVars->AttackVariant = setup.difficultyTier;
    /* the original clears the four bytes from AttackBoost2 on with one 32-bit store */
    attackVars->AttackBoost2 = 0;
    attackVars->TimerOrCycles = 0;
    attackVars->SubStepIndex = 0;
    attackVars->AttackStepIndex = 0;

    return setup;
}

Next battle_beastPwrAtk_initAllianceAttackVars_8011E40(void) {
    SpendBugfragsResult unspent = {R3, 0, 0};
    AttackVarsSetup setup = init_ai_attack_vars(G(AIAttackVars, R7), G(BattleObject, R5), unspent);
    R0 = PWRATK_SETUP_RESULT;
    cpu.c = setup.carry;
    cpu.v = setup.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_beastPwrAtk_initAllianceBoostVars_8011E78 ── */
u32 get_alliance_list(BattleObject *obj_addr);
SpendBugfragsResult spend_alliance_bugfrags(u32 amount, BattleObject *object);

enum {
    BUGFRAG_SPEND_AMOUNT = 1,
    DAMAGE_WITH_ALLIANCE = 200,
    DAMAGE_WITHOUT_ALLIANCE = 40,
    /* packed AttackBoost2 / TimerOrCycles / SubStepIndex / AttackStepIndex bytes */
    BOOST_WORD_WITH_ALLIANCE = 0x100C02,
    BOOST_WORD_WITHOUT_ALLIANCE = 0x100501
};

/* What the setup leaves for its caller: the value it put in the boost word,
 * what the bugfrag spend reported (only its first value is kept from entry when
 * nothing is spent) and the carry/overflow flags it ends with. */
typedef struct {
    u32 attackBoost2;
    SpendBugfragsResult spend;
    bool carry;
    bool overflow;
} InitAllianceBoostResult;

/* Initialise the attack variables for this attack. A non-empty alliance list
 * (signed count of at least 1) spends bugfrags and gives the stronger damage
 * setting. */
static InitAllianceBoostResult init_attack_vars(BattleObject *battleObject, AIAttackVars *attackVars,
                                                u32 spendLeftover) {
    InitAllianceBoostResult result;
    u32 damage;
    u32 allianceCount;

    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attackVars->HitElementFlags = AI_ATTACK_INIT_RESET;

    allianceCount = get_alliance_list(battleObject);
    result.spend = (SpendBugfragsResult){spendLeftover, 0, 0};
    if ((s32)allianceCount >= 1) {
        u32 sum;

        result.spend = spend_alliance_bugfrags(BUGFRAG_SPEND_AMOUNT, battleObject);
        damage = DAMAGE_WITH_ALLIANCE;
        result.attackBoost2 = BOOST_WORD_WITH_ALLIANCE;
        /* carry and overflow of the addition the bugfrag spend ended on */
        sum = result.spend.flag_a + result.spend.flag_b;
        result.carry = sum < result.spend.flag_a;
        result.overflow = (~(result.spend.flag_a ^ result.spend.flag_b) & (result.spend.flag_a ^ sum)) >> 31;
    } else {
        damage = DAMAGE_WITHOUT_ALLIANCE;
        result.attackBoost2 = BOOST_WORD_WITHOUT_ALLIANCE;
        /* carry and overflow still come from the count check (count - 1) */
        result.carry = allianceCount >= 1;
        result.overflow = ((allianceCount ^ 1) & (allianceCount ^ (allianceCount - 1))) >> 31;
    }

    attackVars->Damage = damage;
    /* the boost word is stored as four consecutive bytes, lowest first */
    attackVars->AttackBoost2 = result.attackBoost2 & 0xFF;
    attackVars->TimerOrCycles = (result.attackBoost2 >> 8) & 0xFF;
    attackVars->SubStepIndex = (result.attackBoost2 >> 16) & 0xFF;
    attackVars->AttackStepIndex = (result.attackBoost2 >> 24) & 0xFF;
    return result;
}

Next battle_beastPwrAtk_initAllianceBoostVars_8011E78(void) {
    InitAllianceBoostResult result = init_attack_vars(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R0 = 0x1F;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_resetVarsToTier8Defaults_8011EAC ── */
enum { DEFAULT_AI_DIFFICULTY_TIER = 8, DEFAULT_ATTACK_BOOST2 = 0x300, INIT_RESULT = 0x1C };

/* Set an AI's attack variables to their starting values.
 * Returns 0x1C and reports the difficulty tier it assigned through ai_tier. */
static u32 init_ai_attack_vars_sub_8011EAC(AIAttackVars *attack_vars, u32 *ai_tier) {
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attack_vars->HitElementFlags = 1;
    attack_vars->Damage = AI_ATTACK_DAMAGE_TIER8;
    attack_vars->AttackVariant = DEFAULT_AI_DIFFICULTY_TIER;

    /* The boost is one 32-bit word over AttackBoost2..AttackStepIndex (little-endian). */
    attack_vars->AttackBoost2 = DEFAULT_ATTACK_BOOST2 & 0xFF;
    attack_vars->TimerOrCycles = (DEFAULT_ATTACK_BOOST2 >> 8) & 0xFF;
    attack_vars->SubStepIndex = (DEFAULT_ATTACK_BOOST2 >> 16) & 0xFF;
    attack_vars->AttackStepIndex = (DEFAULT_ATTACK_BOOST2 >> 24) & 0xFF;

    *ai_tier = DEFAULT_AI_DIFFICULTY_TIER;
    return INIT_RESULT;
}

Next aiAttack_resetVarsToTier8Defaults_8011EAC(void) {
    u32 ai_tier;
    R0 = init_ai_attack_vars_sub_8011EAC(G(AIAttackVars, R7), &ai_tier);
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
    attackVars->HitElementFlags = AI_ATTACK_INIT_BEAST_POWER_SETUP;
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
    RETURN_TO_CALLER();
}

/* ── battle_resetAIAttackVars ── */
/* Defaults for a fresh attack. The original wrote 0x003C1000 as one 32-bit store
 * at AttackBoost2; split into bytes (little-endian) that is 0x00, 0x10, 0x3C, 0x00. */
enum {
    AI_SUB_STEP_INDEX_DEFAULT = 0x3C,
    AI_RESET_STATUS = 0x42, /* status code returned to the caller */
};

/* Reset an AI object's per-attack variables to their defaults before a new attack.
 * Always returns AI_RESET_STATUS. */
static u32 reset_ai_attack_vars(AIAttackVars *attack_vars) {
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_SHORT;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attack_vars->HitElementFlags = AI_ATTACK_INIT_RESET;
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
    RETURN_TO_CALLER();
}

/* ── aiAttack_initAiSetupVars_8011F10 ── */
/* Value the setup reports back to its caller; the code here does not show what it selects. */
#define AI_SETUP_RESULT 0x1C

/* Starting values for the AI attack variables. */
#define AI_CHIP_USE_DELAY_START_sub_8011F10 20

/* Result of the setup: the value for the caller and the difficulty tier it stored. */

/* Reset the AI attack variables to this setup's fixed starting values.
 * Returns the result value and the difficulty tier that was stored. */
static u32 init_ai_attack_vars_sub_8011F10(AIAttackVars *attack_vars) {
    u32 difficulty_tier = 1;

    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_START_sub_8011F10;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_DEFAULT;
    attack_vars->HitElementFlags = AI_ATTACK_INIT_AI_SETUP;
    attack_vars->Damage = AI_ATTACK_DAMAGE_TIER8;

    attack_vars->AttackVariant = difficulty_tier;

    /* clear the four bytes from AttackBoost2 through AttackStepIndex */
    attack_vars->AttackBoost2 = 0;
    attack_vars->TimerOrCycles = 0;
    attack_vars->SubStepIndex = 0;
    attack_vars->AttackStepIndex = 0;

    return AI_SETUP_RESULT;
}

Next aiAttack_initAiSetupVars_8011F10(void) {
    u32 outcome = init_ai_attack_vars_sub_8011F10(G(AIAttackVars, R7));
    R0 = outcome;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08011F44:;
    /* 08011F44: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08011F46: mov r0, #0x1e */
    r0 = 0x1E;
    /* 08011F48: mov r1, #0x14 */
    r1 = 0x14;
    /* 08011F4A: bl battle_beastPwrAtk_addScaledBase_8012642 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8011F4E | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8011F4E);
        SYNC_CHECK(0x8011F4E, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8011F4E);
    }
    /* 08011F4E: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08011F50: mov r0, #0x94 */
    r0 = 0x94;
    /* 08011F52: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08011F54: mov r0, #1 */
    r0 = 1;
    /* 08011F56: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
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
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out);

enum {
    BEAST_POWER_ATK_INITIAL_DAMAGE = 0x32,
    BEAST_POWER_ATK_DAMAGE_PER_LEVEL = 10,
    BEAST_POWER_ATK_INIT_RESULT = 0x57
};

/* Scale the Beast power attack's damage and reset its charge and boost state. */
static u32 init_beast_power_atk_vars(AIAttackVars *attack_vars, BattleObject *battle_object) {
    u32 unused_battle_object; /* the caller keeps its own battle object */
    BeastScaledPower power = add_scaled_base(BEAST_POWER_ATK_INITIAL_DAMAGE, BEAST_POWER_ATK_DAMAGE_PER_LEVEL,
                                             battle_object, &unused_battle_object);

    attack_vars->Damage = power.total;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->HitElementFlags = AI_ATTACK_INIT_GENERIC_SETUP;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ChipUseDelay = 0;

    return BEAST_POWER_ATK_INIT_RESULT;
}

/* ai_initBeastPowerAtkVars(r5 = battle object, r7 = AI attack vars) -> r0 */
Next ai_initBeastPowerAtkVars(void) {
    R0 = init_beast_power_atk_vars(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_setChipUseDelay ── */
enum {
    CHIP_USE_DELAY_RESULT = 0x58 /* value handed back to the caller in r0 */
};

/* Start the AI's wait before it may use its next chip.
 * Returns the constant the original leaves in r0 for its callers. */
static u32 ai_set_chip_use_delay(AIAttackVars *attack_vars) {
    attack_vars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
    return CHIP_USE_DELAY_RESULT;
}

Next ai_setChipUseDelay(void) {
    R0 = ai_set_chip_use_delay(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_megamanChargeShotBPrepAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r3, r4, r5, r6, r7;
    bool c, v;
} call_megamanChargeShotBPwrAtk_init_8011A26_result;
/* register form: generated wrapper: megamanChargeShotBPwrAtk_init_8011A26 has no typed C interface yet */
static inline call_megamanChargeShotBPwrAtk_init_8011A26_result call_megamanChargeShotBPwrAtk_init_8011A26(
    BattleObject *r5, AIAttackVars *r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(megamanChargeShotBPwrAtk_init_8011A26);
    return (call_megamanChargeShotBPwrAtk_init_8011A26_result){
        R0, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Offset in AIData of the queue of charge shot B steps, indexed by the step counter. */
#define AI_DATA_CHARGE_SHOT_STEPS 0x6C

/* Prepare the next hit of Mega Man's charge shot B.
 * With no queued steps left, the attack is set up by the power attack init instead
 * (which also supplies the result and may change r3 and r5).
 * Otherwise take the next step off the queue and fill in its attack variables. */
static u32 prep_charge_shot_b_attack(BattleObject *navi, AIData *ai_data, AIAttackVars *attack_vars) {
    u32 steps_left = ai_data->ChargeShotStepIndex;
    if (steps_left == 0) {
        return call_megamanChargeShotBPwrAtk_init_8011A26(navi, attack_vars).r0;
    }

    steps_left--;
    ai_data->ChargeShotStepIndex = steps_left;

    /* Pack the step into the low half and its table value into the high half. */
    u32 step = LD8((uintptr_t)ai_data + AI_DATA_CHARGE_SHOT_STEPS + steps_left);
    u32 step_param = byte_80E98C0[(step & 0xF)];
    attack_vars->ScratchVarWord = step | (step_param << 16);

    attack_vars->Damage = 200;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->HitElementFlags = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackVariant = 2;

    return 0x11;
}

/* ai_megamanChargeShotBPrepAttack(r5 = navi, r6 = AI data, r7 = attack vars) -> r0 */
Next ai_megamanChargeShotBPrepAttack(void) {
    R0 = prep_charge_shot_b_attack(G(BattleObject, R5), G(AIData, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_setupNextChargeShot_8011FCE ── */
sub_8011AF2_ret setup_ai_attack_vars_battle_setupAIAttackVars_8011AF2(BattleObject *battle_obj, AIAttackVars *ai_vars);

enum {
    SHOT_PARAM_INDEX_MASK = 0xF, /* shot byte bits that select its parameter */
    SCRIPTED_SHOT_DAMAGE = 200,
    SCRIPTED_SHOT_DIFFICULTY_TIER = 2,
    SCRIPTED_SHOT_NEXT_STATE = 0x11 /* battle state that follows a scripted shot */
};

/* Set up the attack variables for the next charge shot. While scripted shots remain in
 * AIData, take the next one (counting down); otherwise use the normal attack setup.
 * Returns the next battle state, the timer value and the operands of the final compare. */
static sub_8011AF2_ret setup_next_charge_shot(BattleObject *battle_obj, AIData *ai_data, AIAttackVars *attack_vars) {
    u32 step = ai_data->ChargeShotStepIndex;

    if (step == 0) {
        return setup_ai_attack_vars_battle_setupAIAttackVars_8011AF2(battle_obj, attack_vars);
    }

    step--;
    ai_data->ChargeShotStepIndex = step;

    /* per-step shot bytes; the low nibble selects a halfword from the table */
    const u8 *shot_list = (const u8 *)&ai_data->Unk_6c;
    u32 shot = shot_list[step];
    u32 shot_param = byte_80E98C0[shot & SHOT_PARAM_INDEX_MASK];
    attack_vars->ScratchVarWord = shot | (shot_param << 16);

    attack_vars->Damage = SCRIPTED_SHOT_DAMAGE;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_SCALED;
    attack_vars->HitElementFlags = 0;
    attack_vars->ChargeReadyFlag = 0;
    attack_vars->AttackBoost = 0;
    attack_vars->ExtraDamage = 0;
    attack_vars->ChipUseDelay = 0;
    attack_vars->AttackVariant = SCRIPTED_SHOT_DIFFICULTY_TIER;

    /* comparing 0 with 1 leaves carry and overflow clear */
    return (sub_8011AF2_ret){SCRIPTED_SHOT_NEXT_STATE, SCRIPTED_SHOT_DIFFICULTY_TIER, 0, 1};
}

/* aiAttack_setupNextChargeShot_8011FCE(r5 = battle object, r6 = AI data, r7 = AI attack vars) */
Next aiAttack_setupNextChargeShot_8011FCE(void) {
    sub_8011AF2_ret result = setup_next_charge_shot(G(BattleObject, R5), G(AIData, R6), G(AIAttackVars, R7));
    R0 = result.r0;
    RETURN_TO_CALLER();
}

/* ── aiAttack_initBPwrAtkStepC_8012018 ── */
u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);

enum {
    AI_TIER_BPWR_STEP_C = 4,                   /* AI difficulty tier of this attack step */
    NAVI_STAT_BPWR_DAMAGE_OFFSET = 0x48,       /* navi stats halfword used as the attack's damage */
    BPWR_STEP_C_BOOST_TIMER_AND_STEPS = 0x114, /* initial boost timer and step indexes word */
    BPWR_STEP_C_NEXT_VALUE = 0x2B,             /* value handed back to the caller */
    BATTLE_NAVI_STATS_ADDRESS = 0x203CE00      /* battle navi stats, left behind by the stat lookup */
};

/* Sets up the attack variables for the third B+power attack step of this battle object:
 * clears the flags and boosts, and takes the damage from its alliance's navi stats. */
static void init_bpwr_attack_step_c(AIAttackVars *attackVars, BattleObject *battleObject) {
    attackVars->HitElementFlags = 0;
    attackVars->AttackVariant = AI_TIER_BPWR_STEP_C;
    attackVars->ChargeReadyFlag = 0;
    attackVars->AttackBoost = 0;
    attackVars->ExtraDamage = 0;

    attackVars->Damage = navi_stats_hword_for_object(battleObject, NAVI_STAT_BPWR_DAMAGE_OFFSET);

    attackVars->BoostTimerAndStepIndexes = BPWR_STEP_C_BOOST_TIMER_AND_STEPS;
    attackVars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
}

Next aiAttack_initBPwrAtkStepC_8012018(void) {
    init_bpwr_attack_step_c(G(AIAttackVars, R7), G(BattleObject, R5));
    R0 = BPWR_STEP_C_NEXT_VALUE;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08012044:;
    /* 08012044: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012046: mov r0, #0 */
    r0 = 0;
    /* 08012048: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 0801204A: mov r0, #1 */
    r0 = 1;
    /* 0801204C: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8012064 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x8012064);
        SYNC_CHECK(0x8012064, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8012064);
    }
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
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6;
    bool c, v;
} call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_setBeastOutAttackDamage;
/* register form: generated wrapper: battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 has no typed C interface yet */
static inline call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_setBeastOutAttackDamage
call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_battle_setBeastOutAttackDamage(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04);
    return (call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_result_battle_setBeastOutAttackDamage){
        R0, R1, R2, R3, R4, R5, R6, CARRY_FLAG(), OVERFLOW_FLAG()};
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
    u32 baseDamage =
        call_battle_beastPwrAtk_addScaledBaseFromIndex_8010D04_battle_setBeastOutAttackDamage(0x14, battleObject).r0;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_0801208A:;
    /* 0801208A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801208C: mov r0, #0x49 */
    r0 = 0x49;
    /* 0801208E: bl loc_80126EA */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x8012092 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012092);
        SYNC_CHECK(0x8012092, R7);
        r0 = R0;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x8012092);
    }
    /* 08012092: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 08012094: mov r0, #0x14 */
    r0 = 0x14;
    /* 08012096: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 08012098: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x801209C | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x801209C);
        SYNC_CHECK(0x801209C, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x801209C);
    }
    /* 0801209C: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 0801209E: mov r0, #0x94 */
    r0 = 0x94;
    nz = r0;
    /* 080120A0: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080120A2: pop {r0} */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 080120A4: pop {pc} */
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

/* ── battle_initBPwrAtkVarsTier3_80120A6 ── */
/* Starting values of the tier-3 B+Power attack setup. */
enum {
    BPOWER_ATK_DIFFICULTY_TIER = 3,
    BPOWER_ATK_INITIAL_BOOST_TIMER_AND_STEPS = 0x114,
    BPOWER_ATK_INIT_RESULT = 0x2B /* handed back to the caller once the setup is done */
};

/* Reset the AI attack state block at `vars` to its defaults for a new battle.
 * Returns BPOWER_ATK_INIT_RESULT. */
static u32 init_ai_attack_vars_sub_80120A6(AIAttackVars *vars) {
    vars->HitElementFlags = 0;
    vars->AttackVariant = BPOWER_ATK_DIFFICULTY_TIER;
    vars->ChargeReadyFlag = 0;
    vars->AttackBoost = 0;
    vars->ExtraDamage = 0;
    vars->Damage = 0;
    vars->BoostTimerAndStepIndexes = BPOWER_ATK_INITIAL_BOOST_TIMER_AND_STEPS;
    vars->ChipUseDelay = AI_CHIP_USE_DELAY_NORMAL;
    return BPOWER_ATK_INIT_RESULT;
}

/* battle_initBPwrAtkVarsTier3_80120A6(r7 = attack vars block) -> r0 = setup result */
Next battle_initBPwrAtkVarsTier3_80120A6(void) {
    R0 = init_ai_attack_vars_sub_80120A6(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_callBPwrAtk80126EAWith2B_80120CC ── */
/*
 * battle_callBPwrAtk80126EAWith2B_80120CC: Proposed name: aiAttack_requestBPwrAtkStep2b_80120CC. Hands the B+power attack flow to a shared
 * helper with step id 0x2b
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080120CC-080120D6 THUMB, bn6f asm00_2.s:7864). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80120CC_typed) */
static Next L_battle_callBPwrAtk80126EAWith2B_80120CC(void) {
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
L_080120CC:;
    /* 080120CC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080120CE: mov r0, #0x2b */
    r0 = 0x2B;
    /* 080120D0: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80120D4 | 1u;
        CALL_LEAF(loc_80126EA, 0x80120D4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80120D4);
    }
    /* 080120D4: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80120CC_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_callBPwrAtk80126EAWith2B_80120CC);
    LR = return_address;
    return R0;
}

/*
 * battle_callBPwrAtk80126EAWith2B_80120CC(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_callBPwrAtk80126EAWith2B_80120CC(void) {
    R0 = sub_80120CC_typed(R5, R7);
    return DONE;
}

/* ── battle_initBPwrAtkVarsTier1_ret13_80120D6 ── */
/*
 * battle_initBPwrAtkVarsTier1_ret13_80120D6: Proposed name: battle_beastPwrAtk_initScaledDamageVars_80120D6. Resets the B+power attack AI
 * variables for difficulty tier 1 and sets its damage from a scaled base value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080120D6-080120FE THUMB, bn6f asm00_2.s:7874). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80120D6_typed) */
static Next L_battle_initBPwrAtkVarsTier1_ret13_80120D6(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_080120D6:;
    /* 080120D6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080120D8: mov r0, #0 */
    r0 = 0;
    /* 080120DA: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 080120DC: mov r0, #1 */
    r0 = 1;
    /* 080120DE: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x80120F4 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBase_8012642, 0x80120F4);
        SYNC_CHECK(0x80120F4, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80120F4);
    }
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80120D6_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_initBPwrAtkVarsTier1_ret13_80120D6);
    LR = return_address;
    return R0;
}

/*
 * battle_initBPwrAtkVarsTier1_ret13_80120D6(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_initBPwrAtkVarsTier1_ret13_80120D6(void) {
    R0 = sub_80120D6_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtk_setVarsDamage50Ret2B_80120FE ── */
/*
 * battle_bPwrAtk_setVarsDamage50Ret2B_80120FE: Proposed name: battle_beastPwrAtk_initFixedDamageVars_80120FE. Resets the B+power attack AI
 * variables for difficulty tier 4 and sets a fixed damage value of 0x32.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080120FE-08012124 THUMB, bn6f asm00_2.s:7899). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80120FE_typed) */
static Next L_battle_bPwrAtk_setVarsDamage50Ret2B_80120FE(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_080120FE:;
    /* 080120FE: mov r0, #0 */
    r0 = 0;
    /* 08012100: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08012102: mov r0, #4 */
    r0 = 4;
    /* 08012104: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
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
    run(L_battle_bPwrAtk_setVarsDamage50Ret2B_80120FE);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_setVarsDamage50Ret2B_80120FE(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_bPwrAtk_setVarsDamage50Ret2B_80120FE(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08012124:;
    /* 08012124: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012126: mov r1, #1 */
    r1 = 1;
    /* 08012128: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x801212C | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x801212C);
        SYNC_CHECK(0x801212C, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801212C);
    }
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08012144:;
    /* 08012144: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012146: mov r1, #1 */
    r1 = 1;
    /* 08012148: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x801214C | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x801214C);
        SYNC_CHECK(0x801214C, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801214C);
    }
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
    /* 0801215A: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
    /* 0801215C: mov r0, #0 */
    r0 = 0;
    /* 0801215E: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08012160: mov r0, #0 */
    r0 = 0;
    /* 08012162: strh r0, [r7,#oAIAttackVars_AttackBoost] */
    ST16(r7 + oAIAttackVars_AttackBoost, r0);
    /* 08012164: mov r0, #6 */
    r0 = 6;
    /* 08012166: lsl r0, r0, #0x18 */
    {
        u32 t = (r0 << 24);
        c = ((r0 >> 8) & 1);
        r0 = t;
    }
    /* 08012168: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 0801216A: mov r0, #0x38 */
    r0 = 0x38;
    nz = r0;
    /* 0801216C: pop {pc} */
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
    attackVars->HitElementFlags = 0;
    attackVars->AttackVariant = AI_DIFFICULTY_TIER_3;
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
    RETURN_TO_CALLER();
}

/* ── battle_bPwrAtk_setVarsDamage50Ret2B_8012194 ── */
/*
 * battle_bPwrAtk_setVarsDamage50Ret2B_8012194: Proposed name: battle_beastPwrAtk_initFixedDamageVars_8012194. Resets the B+power attack AI
 * variables for difficulty tier 4 and sets a fixed damage value of 0x32.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012194-080121BC THUMB, bn6f asm00_2.s:8000). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012194_typed) */
static Next L_battle_bPwrAtk_setVarsDamage50Ret2B_8012194(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_08012194:;
    /* 08012194: mov r0, #0 */
    r0 = 0;
    /* 08012196: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08012198: mov r0, #4 */
    r0 = 4;
    /* 0801219A: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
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
    run(L_battle_bPwrAtk_setVarsDamage50Ret2B_8012194);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_setVarsDamage50Ret2B_8012194(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_bPwrAtk_setVarsDamage50Ret2B_8012194(void) {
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
    attackVars->HitElementFlags = 0;
    attackVars->AttackVariant = 0;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_080121DC:;
    /* 080121DC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080121DE: mov r0, #0 */
    r0 = 0;
    /* 080121E0: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080121E2: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80121E6 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x80121E6);
        SYNC_CHECK(0x80121E6, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80121E6);
    }
    /* 080121E6: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 080121E8: mov r0, #0x8a */
    r0 = 0x8A;
    /* 080121EA: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080121EC: mov r0, #1 */
    r0 = 1;
    /* 080121EE: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 080121F0: mov r0, #0x1e */
    r0 = 0x1E;
    /* 080121F2: strb r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST8(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 080121F4: mov r0, #9 */
    r0 = 9;
    nz = r0;
    /* 080121F6: pop {pc} */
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
typedef struct {
    u32 damage;
    u32 battle_object_after;
} beast_power_lookup_result;

BeastScaledPower add_scaled_base_from_index(u32 index, BattleObject *battle_object);
/* generated wrapper: battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 calls its typed function add_scaled_base_from_index directly (C values, no guest registers) */
static inline beast_power_lookup_result call_lookup_beast_power_base(u32 table_entry,
                                                                     BattleObject *battle_object_addr) {
    BeastScaledPower result = add_scaled_base_from_index(table_entry, battle_object_addr);
    return (beast_power_lookup_result){result.total, (u32)(uintptr_t)battle_object_addr};
}

/* battle_setupBeastPwrAttackVars: 080121F8-08012210 THUMB, bn6f asm00_2.s:7837
 * Fills the beast-power attack vars: damage from the battle object's alliance,
 * a fixed extra damage, and the init flag. Returns the battle object address
 * as the callee left it. */
static u32 setup_beast_power_attack_vars(BattleObject *battle_object_addr, BattleObject *battleObject,
                                         AIAttackVars *attackVars) {
    /* The original reads the alliance byte before the call. The value is not
     * used afterwards, but the read is kept to match the original. */
    (void)battleObject->Alliance;

    beast_power_lookup_result lookup = call_lookup_beast_power_base(BEAST_POWER_ATTACK_ENTRY, battle_object_addr);

    attackVars->Damage = lookup.damage;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    attackVars->HitElementFlags = AI_ATTACK_INIT_BEAST_POWER_SETUP;
    return lookup.battle_object_after;
}

/* battle_setupBeastPwrAttackVars: r5 = battle object, r7 = attack vars -> r0, r5 */
Next battle_setupBeastPwrAttackVars(void) {
    R5 = setup_beast_power_attack_vars(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = 9; /* the original leaves 9 in the result register */
    RETURN_TO_CALLER();
}

/* ── battle_aiAtkESetupDamageVars ── */
/* battle_aiAtkESetupDamageVars: stores the beast-power base damage and a fixed extra damage
 * into the AI attack vars, then clears the init flag. */
BeastScaledPower add_scaled_base_from_index(u32 index, BattleObject *battle_object);

enum {
    SETUP_DAMAGE_BEAST_POWER_ENTRY = 0xE, /* beast-power Atk base table entry used by this attack */
    SETUP_DAMAGE_EXTRA_DAMAGE = 0x8A,     /* fixed extra damage of this attack */
    SETUP_DAMAGE_DONE_RESULT = 9          /* value handed back to the caller after setup */
};

static u32 setup_ai_attack_damage_vars(BattleObject *battle_object,
                                       Rec_setup_ai_attack_damage_vars_attack_vars *attack_vars) {
    BeastScaledPower power = add_scaled_base_from_index(SETUP_DAMAGE_BEAST_POWER_ENTRY, battle_object);

    attack_vars->Damage = power.total;
    attack_vars->ExtraDamage = SETUP_DAMAGE_EXTRA_DAMAGE;
    attack_vars->InitFlag = 0;

    return SETUP_DAMAGE_DONE_RESULT;
}

Next battle_aiAtkESetupDamageVars(void) {
    u32 setup = setup_ai_attack_damage_vars(G(BattleObject, R5), G(Rec_setup_ai_attack_damage_vars_attack_vars, R7));
    R0 = setup;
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_08012228:;
    /* 08012228: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801222A: mov r0, #4 */
    r0 = 4;
    /* 0801222C: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 0801222E: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x8012232 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x8012232);
        SYNC_CHECK(0x8012232, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8012232);
    }
    /* 08012232: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 08012234: mov r0, #0x8a */
    r0 = 0x8A;
    /* 08012236: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08012238: mov r0, #0 */
    r0 = 0;
    /* 0801223A: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 0801223C: mov r0, #9 */
    r0 = 9;
    nz = r0;
    /* 0801223E: pop {pc} */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_08012240:;
    /* 08012240: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012242: mov r0, #2 */
    r0 = 2;
    /* 08012244: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 08012246: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x801224A | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x801224A);
        SYNC_CHECK(0x801224A, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x801224A);
    }
    /* 0801224A: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 0801224C: mov r0, #0x8a */
    r0 = 0x8A;
    /* 0801224E: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 08012250: mov r0, #3 */
    r0 = 3;
    /* 08012252: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08012254: mov r0, #9 */
    r0 = 9;
    nz = r0;
    /* 08012256: pop {pc} */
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
BeastScaledPower add_scaled_base_from_index(u32 index, BattleObject *battle_object);

enum {
    TOMAHAWK_BPWR_DAMAGE_INDEX = 0xC, /* entry in the beast power attack base damage table */
    TOMAHAWK_BPWR_ATTACK_BOOST2 = 0x1E,
    TOMAHAWK_BPWR_TIMER = 0x1E,
    TOMAHAWK_BPWR_NEXT_STEP = 9 /* step id handed back to the caller */
};

/* Sets up Tomahawkman's BPwr attack: base damage from the scaled table entry,
 * the beast power extra damage, the init flag, the attack boost and the timer.
 * The damage lookup's breakdown is handed back through `power`.
 * Returns the next step id. */
static u32 tomahawkman_bpwr_init_body(BattleObject *battleObject, Rec_tomahawkman_bpwr_init_body_attackVars *attackVars,
                                      BeastScaledPower *power) {
    *power = add_scaled_base_from_index(TOMAHAWK_BPWR_DAMAGE_INDEX, battleObject);

    attackVars->Damage = power->total;
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    attackVars->InitFlag = AI_ATTACK_INIT_AI_SETUP;
    attackVars->AttackBoost2 = TOMAHAWK_BPWR_ATTACK_BOOST2;
    attackVars->TimerOrCycles = TOMAHAWK_BPWR_TIMER;

    return TOMAHAWK_BPWR_NEXT_STEP;
}

Next tomahawkmanBPwrAtk_init_8012258(void) {
    BeastScaledPower power;
    R0 = tomahawkman_bpwr_init_body(G(BattleObject, R5), G(Rec_tomahawkman_bpwr_init_body_attackVars, R7), &power);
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
    attack_vars->HitElementFlags = AI_ATTACK_INIT_AI_SETUP;
    attack_vars->AttackBoost2 = AI_ATTACK_BOOST2_DEFAULT;
    attack_vars->TimerOrCycles = AI_ATTACK_TIMER_DEFAULT;
    return AI_SETUP_RETURN_VALUE;
}

/* ai_setupAttackVars(attack vars struct pointer) -> result */
Next ai_setupAttackVars(void) {
    R0 = ai_setup_attack_vars(G(AIAttackVars, R7));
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_08012292:;
    /* 08012292: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012294: mov r0, #6 */
    r0 = 6;
    /* 08012296: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 08012298: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x801229C | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x801229C);
        SYNC_CHECK(0x801229C, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x801229C);
    }
    /* 0801229C: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 0801229E: mov r0, #0x8a */
    r0 = 0x8A;
    /* 080122A0: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080122A2: mov r0, #0 */
    r0 = 0;
    /* 080122A4: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 080122A6: mov r0, #9 */
    r0 = 9;
    nz = r0;
    /* 080122A8: pop {pc} */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz;
L_080122AA:;
    /* 080122AA: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080122AC: mov r0, #8 */
    r0 = 8;
    /* 080122AE: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080122B0: bl battle_beastPwrAtk_addScaledBaseFromIndex_8010D04 */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80122B4 | 1u;
        CALL_LEAF(battle_beastPwrAtk_addScaledBaseFromIndex_8010D04, 0x80122B4);
        SYNC_CHECK(0x80122B4, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80122B4);
    }
    /* 080122B4: strh r0, [r7,#oAIAttackVars_Damage] */
    ST16(r7 + oAIAttackVars_Damage, r0);
    /* 080122B6: mov r0, #0x8a */
    r0 = 0x8A;
    /* 080122B8: strh r0, [r7,#oAIAttackVars_ExtraDamage] */
    ST16(r7 + oAIAttackVars_ExtraDamage, r0);
    /* 080122BA: mov r0, #1 */
    r0 = 1;
    /* 080122BC: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 080122BE: mov r0, #9 */
    r0 = 9;
    nz = r0;
    /* 080122C0: pop {pc} */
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
BeastScaledPower add_scaled_base_from_index(u32 index, BattleObject *battle_object);

/* Arguments of the attack set up here */
enum {
    BASE_POWER_INDEX = 0x12, /* entry used for the Beast power attack's scaled base damage */
    ATTACK_SETUP_RESULT = 9  /* value handed back to the caller */
};

/* Fill in the attack variables for a Beast power attack: damage scaled from
 * the attacking object's base, a fixed extra-damage value, and cleared hit
 * element flags. The parts of the damage scaling are returned through power. */
static u32 setup_beast_power_attack(BattleObject *battle_object, AIAttackVars *attack_vars, BeastScaledPower *power) {
    *power = add_scaled_base_from_index(BASE_POWER_INDEX, battle_object);

    attack_vars->Damage = power->total;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    attack_vars->HitElementFlags = 0;

    return ATTACK_SETUP_RESULT;
}

Next aiAttack_setupBeastPowerVars_80122C2(void) {
    u32 object = R5;
    BeastScaledPower power;

    R0 = setup_beast_power_attack(G(BattleObject, object), G(AIAttackVars, R7), &power);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackSetBeastPwrDamage ── */
BeastScaledPower add_scaled_base_from_index(u32 index, BattleObject *battle_object);

enum {
    BEAST_POWER_ATK_BASE_INDEX = 0x10, /* entry of the Beast Power attack in the base damage table */
    AI_ATTACK_NEXT_STATE = 9           /* AI attack step that follows the damage setup */
};

/* Beast Power attack setup: store the scaled base damage and the Beast Power
 * extra damage, and clear the init flag in the AI attack variables. */
static u32 set_beast_power_damage(BattleObject *battle_object, Rec_set_beast_power_damage_attack_vars *attack_vars) {
    /* Scaled base damage for the Beast Power attack, using the object's alliance */
    BeastScaledPower power = add_scaled_base_from_index(BEAST_POWER_ATK_BASE_INDEX, battle_object);

    attack_vars->Damage = power.total;
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_BEAST_POWER_BASE;
    attack_vars->InitFlag = 0;
    return AI_ATTACK_NEXT_STATE;
}

Next battle_aiAttackSetBeastPwrDamage(void) {
    u32 setup = set_beast_power_damage(G(BattleObject, R5), G(Rec_set_beast_power_damage_attack_vars, R7));
    R0 = setup;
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
    attackVars->HitElementFlags = 0;
    attackVars->AttackBoost2 = AI_ATTACK_BOOST2_DEFAULT;
    attackVars->TimerOrCycles = AI_ATTACK_TIMER_DEFAULT;
    return ATTACK_STEP_INIT_DONE;
}

/* aiAttack_initTenDamageVars_80122F2(r7 = AI attack vars) -> r0 */
Next aiAttack_initTenDamageVars_80122F2(void) {
    R0 = init_attack_vars_80122F2(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_initAiAttackDamage10Ret0C_801230C ── */
/* Values written by the 10-damage attack setup. */
enum {
    AI_SETUP_NEXT_STEP = 0xC, /* step id returned to the caller (id not yet named) */
};

/* Set up the AI attack variables for a 10-damage attack with no extra damage,
 * leaving InitFlag at 0 so the attack starts fresh. Returns the step id
 * AI_SETUP_NEXT_STEP. */
static u32 setup_attack_vars(AIAttackVars *attack_vars) {
    attack_vars->Damage = AI_ATTACK_DAMAGE_BASE;
    attack_vars->ExtraDamage = 0;
    attack_vars->HitElementFlags = 0;
    attack_vars->AttackBoost2 = AI_ATTACK_BOOST2_DEFAULT;
    attack_vars->TimerOrCycles = AI_ATTACK_TIMER_DEFAULT;
    return AI_SETUP_NEXT_STEP;
}

/* battle_initAiAttackDamage10Ret0C_801230C(AI attack vars) -> step id */
Next battle_initAiAttackDamage10Ret0C_801230C(void) {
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
L_0801233C:;
    /* 0801233C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801233E: mov r0, #3 */
    r0 = 3;
    /* 08012340: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012344 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012344);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012344);
    }
    /* 08012344: pop {pc} */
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

/* ── battle_bPwrAtk_call80126EAWith17C_8012346 ── */
/*
 * battle_bPwrAtk_call80126EAWith17C_8012346: Proposed name: battle_bPwrAtk_runDelayedStep17c_8012346. Runs a B+power attack step by passing
 * the fixed value 0x17C to a shared helper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012346-08012350 THUMB, bn6f asm00_2.s:8325). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012346_typed) */
static Next L_battle_bPwrAtk_call80126EAWith17C_8012346(void) {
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
L_08012346:;
    /* 08012346: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012348: ldr r0, off_80126D0 // =0x17c */
    r0 = 0x17C;
    /* 0801234A: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801234E | 1u;
        CALL_LEAF(loc_80126EA, 0x801234E);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801234E);
    }
    /* 0801234E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012346_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtk_call80126EAWith17C_8012346);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtk_call80126EAWith17C_8012346(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtk_call80126EAWith17C_8012346(void) {
    R0 = sub_8012346_typed(R5, R7);
    return DONE;
}

/* ── battle_bpwrAtkCall80126EAWith44_8012350 ── */
/*
 * battle_bpwrAtkCall80126EAWith44_8012350: Proposed name: battle_bpwrAtkRunStep44_8012350. Runs the shared B+power attack step routine with
 * step code 0x44 for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012350-0801235A THUMB, bn6f asm00_2.s:8335). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012350_typed) */
static Next L_battle_bpwrAtkCall80126EAWith44_8012350(void) {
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
L_08012350:;
    /* 08012350: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012352: mov r0, #0x44 */
    r0 = 0x44;
    /* 08012354: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012358 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012358);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012358);
    }
    /* 08012358: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012350_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith44_8012350);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith44_8012350(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith44_8012350(void) {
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
L_0801235A:;
    /* 0801235A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801235C: mov r0, #0xa2 */
    r0 = 0xA2;
    /* 0801235E: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012362 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012362);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012362);
    }
    /* 08012362: pop {pc} */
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

/* ── battle_bpwrAtkCall80126EAWith39_8012364 ── */
/*
 * battle_bpwrAtkCall80126EAWith39_8012364: Proposed name: battle_bpwrAtkRunStep39_8012364. Runs the shared B+power attack step routine with
 * step code 0x39 for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012364-0801236E THUMB, bn6f asm00_2.s:8357). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012364_typed) */
static Next L_battle_bpwrAtkCall80126EAWith39_8012364(void) {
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
L_08012364:;
    /* 08012364: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012366: mov r0, #0x39 */
    r0 = 0x39;
    /* 08012368: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801236C | 1u;
        CALL_LEAF(loc_80126EA, 0x801236C);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801236C);
    }
    /* 0801236C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012364_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith39_8012364);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith39_8012364(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith39_8012364(void) {
    R0 = sub_8012364_typed(R5, R7);
    return DONE;
}

/* ── battle_bpwrAtkCall80126EAWith1F_801236E ── */
/*
 * battle_bpwrAtkCall80126EAWith1F_801236E: Proposed name: battle_bpwrAtkRunStep1F_801236E. Runs the shared B+power attack step routine with
 * step code 0x1F for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801236E-08012378 THUMB, bn6f asm00_2.s:8367). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801236E_typed) */
static Next L_battle_bpwrAtkCall80126EAWith1F_801236E(void) {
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
L_0801236E:;
    /* 0801236E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012370: mov r0, #0x1f */
    r0 = 0x1F;
    /* 08012372: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012376 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012376);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012376);
    }
    /* 08012376: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801236E_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith1F_801236E);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith1F_801236E(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith1F_801236E(void) {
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
L_08012378:;
    /* 08012378: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801237A: mov r0, #9 */
    r0 = 9;
    /* 0801237C: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012380 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012380);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012380);
    }
    /* 08012380: pop {pc} */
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

/* ── battle_bPwrAtkCall80126EAWith45_8012382 ── */
/*
 * battle_bPwrAtkCall80126EAWith45_8012382: Proposed name: battle_bpwrAtkRunStep_8012382. Runs one step of the B+power attack by passing a
 * fixed step code (0x45) to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012382-0801238C THUMB, bn6f asm00_2.s:8388). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012382_typed) */
static Next L_battle_bPwrAtkCall80126EAWith45_8012382(void) {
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
L_08012382:;
    /* 08012382: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012384: mov r0, #0x45 */
    r0 = 0x45;
    /* 08012386: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801238A | 1u;
        CALL_LEAF(loc_80126EA, 0x801238A);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801238A);
    }
    /* 0801238A: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012382_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith45_8012382);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith45_8012382(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith45_8012382(void) {
    R0 = sub_8012382_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtkCall80126EAWith51_801238C ── */
/*
 * battle_bPwrAtkCall80126EAWith51_801238C: Proposed name: battle_bpwrAtkRunStep_801238C. Runs one step of the B+power attack by passing a
 * fixed step code (0x51) to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801238C-08012396 THUMB, bn6f asm00_2.s:8398). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801238C_typed) */
static Next L_battle_bPwrAtkCall80126EAWith51_801238C(void) {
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
L_0801238C:;
    /* 0801238C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801238E: mov r0, #0x51 */
    r0 = 0x51;
    /* 08012390: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012394 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012394);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012394);
    }
    /* 08012394: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801238C_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith51_801238C);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith51_801238C(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith51_801238C(void) {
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
L_08012396:;
    /* 08012396: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012398: mov r0, #0xc7 */
    r0 = 0xC7;
    /* 0801239A: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801239E | 1u;
        CALL_LEAF(loc_80126EA, 0x801239E);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801239E);
    }
    /* 0801239E: pop {pc} */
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

/* ── battle_bPwrAtkCall80126EAWith90_80123A0 ── */
/*
 * battle_bPwrAtkCall80126EAWith90_80123A0: Proposed name: battle_bpwrAtkRunStep_80123A0. Runs one step of the B+power attack by passing a
 * fixed step code (0x90) to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123A0-080123AA THUMB, bn6f asm00_2.s:8419). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80123A0_typed) */
static Next L_battle_bPwrAtkCall80126EAWith90_80123A0(void) {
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
L_080123A0:;
    /* 080123A0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080123A2: mov r0, #0x90 */
    r0 = 0x90;
    /* 080123A4: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80123A8 | 1u;
        CALL_LEAF(loc_80126EA, 0x80123A8);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80123A8);
    }
    /* 080123A8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80123A0_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith90_80123A0);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith90_80123A0(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith90_80123A0(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_080123AA:;
    /* 080123AA: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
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
    /* 080123B6: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
    /* 080123B8: ldr r0, dword_80123C4 // =0x7 */
    r0 = 7;
    /* 080123BA: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 080123BC: mov r0, #2 */
    r0 = 2;
    /* 080123BE: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 080123C0: mov r0, #0x25 */
    r0 = 0x25;
    nz = r0;
    /* 080123C2: pop {pc} */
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

/* ── battle_bpwrAtkCall80126EAWith77_80123C8 ── */
/*
 * battle_bpwrAtkCall80126EAWith77_80123C8: Proposed name: battle_bpwrAtkStepWithArg77_80123C8. Runs one B+power attack step by passing the
 * fixed value 0x77 to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123C8-080123D2 THUMB, bn6f asm00_2.s:8450). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80123C8_typed) */
static Next L_battle_bpwrAtkCall80126EAWith77_80123C8(void) {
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
L_080123C8:;
    /* 080123C8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080123CA: mov r0, #0x77 */
    r0 = 0x77;
    /* 080123CC: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80123D0 | 1u;
        CALL_LEAF(loc_80126EA, 0x80123D0);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80123D0);
    }
    /* 080123D0: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80123C8_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith77_80123C8);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith77_80123C8(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith77_80123C8(void) {
    R0 = sub_80123C8_typed(R5, R7);
    return DONE;
}

/* ── battle_bpwrAtkCall80126EAWith1_80123D2 ── */
/*
 * battle_bpwrAtkCall80126EAWith1_80123D2: Proposed name: battle_bpwrAtkStepWithArg1_80123D2. Runs one B+power attack step by passing the
 * fixed value 1 to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123D2-080123DC THUMB, bn6f asm00_2.s:8460). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80123D2_typed) */
static Next L_battle_bpwrAtkCall80126EAWith1_80123D2(void) {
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
L_080123D2:;
    /* 080123D2: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080123D4: mov r0, #1 */
    r0 = 1;
    /* 080123D6: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80123DA | 1u;
        CALL_LEAF(loc_80126EA, 0x80123DA);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80123DA);
    }
    /* 080123DA: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80123D2_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith1_80123D2);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith1_80123D2(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith1_80123D2(void) {
    R0 = sub_80123D2_typed(R5, R7);
    return DONE;
}

/* ── battle_bpwrAtkCall80126EAWith40_80123DC ── */
/*
 * battle_bpwrAtkCall80126EAWith40_80123DC: Proposed name: battle_bpwrAtkStepWithArg40_80123DC. Runs one B+power attack step by passing the
 * fixed value 0x40 to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123DC-080123E6 THUMB, bn6f asm00_2.s:8470). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80123DC_typed) */
static Next L_battle_bpwrAtkCall80126EAWith40_80123DC(void) {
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
L_080123DC:;
    /* 080123DC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080123DE: mov r0, #0x40 */
    r0 = 0x40;
    /* 080123E0: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80123E4 | 1u;
        CALL_LEAF(loc_80126EA, 0x80123E4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80123E4);
    }
    /* 080123E4: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80123DC_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith40_80123DC);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith40_80123DC(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith40_80123DC(void) {
    R0 = sub_80123DC_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtkCall80126EAWith65_80123E6 ── */
/*
 * battle_bPwrAtkCall80126EAWith65_80123E6: Proposed name: battle_bPwrAtkRunFixedStep_80123E6. Runs the shared B+power attack step routine
 * with the fixed step id 0x65.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080123E6-080123F0 THUMB, bn6f asm00_2.s:8480). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80123E6_typed) */
static Next L_battle_bPwrAtkCall80126EAWith65_80123E6(void) {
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
L_080123E6:;
    /* 080123E6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080123E8: mov r0, #0x65 */
    r0 = 0x65;
    /* 080123EA: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80123EE | 1u;
        CALL_LEAF(loc_80126EA, 0x80123EE);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80123EE);
    }
    /* 080123EE: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80123E6_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith65_80123E6);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith65_80123E6(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith65_80123E6(void) {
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
L_080123F0:;
    /* 080123F0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080123F2: mov r0, #0x4e */
    r0 = 0x4E;
    /* 080123F4: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80123F8 | 1u;
        CALL_LEAF(loc_80126EA, 0x80123F8);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80123F8);
    }
    /* 080123F8: pop {pc} */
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
L_080123FA:;
    /* 080123FA: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080123FC: mov r0, #0xca */
    r0 = 0xCA;
    /* 080123FE: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012402 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012402);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012402);
    }
    /* 08012402: pop {pc} */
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

/* ── battle_bPwrAtkCall80126EAWith7_8012404 ── */
/*
 * battle_bPwrAtkCall80126EAWith7_8012404: Proposed name: battle_bPwrAtkRunFixedStep_8012404. Runs the shared B+power attack step routine
 * with the fixed step id 7.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012404-0801240E THUMB, bn6f asm00_2.s:8512). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012404_typed) */
static Next L_battle_bPwrAtkCall80126EAWith7_8012404(void) {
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
L_08012404:;
    /* 08012404: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012406: mov r0, #7 */
    r0 = 7;
    /* 08012408: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801240C | 1u;
        CALL_LEAF(loc_80126EA, 0x801240C);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801240C);
    }
    /* 0801240C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012404_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith7_8012404);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith7_8012404(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith7_8012404(void) {
    R0 = sub_8012404_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtkCall80126EAWith96_801240E ── */
/*
 * battle_bPwrAtkCall80126EAWith96_801240E: Proposed name: battle_bPwrAtkRunFixedStep_801240E. Runs the shared B+power attack step routine
 * with the fixed step id 0x96.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801240E-08012418 THUMB, bn6f asm00_2.s:8522). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801240E_typed) */
static Next L_battle_bPwrAtkCall80126EAWith96_801240E(void) {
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
L_0801240E:;
    /* 0801240E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012410: mov r0, #0x96 */
    r0 = 0x96;
    /* 08012412: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012416 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012416);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012416);
    }
    /* 08012416: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801240E_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith96_801240E);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith96_801240E(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith96_801240E(void) {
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
L_08012418:;
    /* 08012418: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801241A: mov r0, #0x4f */
    r0 = 0x4F;
    /* 0801241C: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012420 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012420);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012420);
    }
    /* 08012420: pop {pc} */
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

/* ── battle_bpwrAtkCall80126EAWith50_8012422 ── */
/*
 * battle_bpwrAtkCall80126EAWith50_8012422: Proposed name: battle_bpwrAtkRunStepCode50_8012422. Runs the B plus power attack step with code
 * 0x50 by passing that code to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012422-0801242C THUMB, bn6f asm00_2.s:8543). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012422_typed) */
static Next L_battle_bpwrAtkCall80126EAWith50_8012422(void) {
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
L_08012422:;
    /* 08012422: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012424: mov r0, #0x50 */
    r0 = 0x50;
    /* 08012426: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801242A | 1u;
        CALL_LEAF(loc_80126EA, 0x801242A);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801242A);
    }
    /* 0801242A: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012422_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith50_8012422);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith50_8012422(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith50_8012422(void) {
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
L_0801242C:;
    /* 0801242C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801242E: mov r0, #0xa4 */
    r0 = 0xA4;
    /* 08012430: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012434 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012434);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012434);
    }
    /* 08012434: pop {pc} */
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

/* ── battle_bpwrAtkCall80126EAWith08_8012436 ── */
/*
 * battle_bpwrAtkCall80126EAWith08_8012436: Proposed name: battle_bpwrAtkRunStepCode08_8012436. Runs the B plus power attack step with code
 * 0x08 by passing that code to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012436-08012440 THUMB, bn6f asm00_2.s:8564). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012436_typed) */
static Next L_battle_bpwrAtkCall80126EAWith08_8012436(void) {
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
L_08012436:;
    /* 08012436: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012438: mov r0, #8 */
    r0 = 8;
    /* 0801243A: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801243E | 1u;
        CALL_LEAF(loc_80126EA, 0x801243E);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801243E);
    }
    /* 0801243E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012436_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith08_8012436);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith08_8012436(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith08_8012436(void) {
    R0 = sub_8012436_typed(R5, R7);
    return DONE;
}

/* ── battle_bpwrAtkCall80126EAWith0F_8012440 ── */
/*
 * battle_bpwrAtkCall80126EAWith0F_8012440: Proposed name: battle_bpwrAtkRunStepCode0F_8012440. Runs the B plus power attack step with code
 * 0x0F by passing that code to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012440-0801244A THUMB, bn6f asm00_2.s:8574). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012440_typed) */
static Next L_battle_bpwrAtkCall80126EAWith0F_8012440(void) {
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
L_08012440:;
    /* 08012440: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012442: mov r0, #0xf */
    r0 = 0xF;
    /* 08012444: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012448 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012448);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012448);
    }
    /* 08012448: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012440_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith0F_8012440);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith0F_8012440(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith0F_8012440(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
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

/* ── battle_bPwrAtkCall80126EAWith17d_801245A ── */
/*
 * battle_bPwrAtkCall80126EAWith17d_801245A: Proposed name: battle_bpwrAtkForwardStepId_801245A. Forwards a fixed attack step id (0x17d) to
 * the shared B+power attack routine for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801245A-08012464 THUMB, bn6f asm00_2.s:8599). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801245A_typed) */
static Next L_battle_bPwrAtkCall80126EAWith17d_801245A(void) {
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
L_0801245A:;
    /* 0801245A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801245C: ldr r0, off_80126D8 // =0x17d */
    r0 = 0x17D;
    /* 0801245E: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012462 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012462);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012462);
    }
    /* 08012462: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801245A_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith17d_801245A);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith17d_801245A(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith17d_801245A(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_08012464:;
    /* 08012464: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012466: ldr r0, dword_80126DC // =0x17e */
    r0 = 0x17E;
    /* 08012468: bl battleObject_stealChipFromEnemyNavi_8010740 */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x801246C | 1u;
        CALL_LEAF(battleObject_stealChipFromEnemyNavi_8010740, 0x801246C);
        SYNC_CHECK(0x801246C, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801246C);
    }
    /* 0801246C: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08012478;
    }
    /* 0801246E: beq loc_8012478 */
    /* 08012470: bl object_exitAttackState */
    {
        cpu.nz = nz;
        LR = (u32)0x8012474 | 1u;
        CALL_DIRECT(object_exitAttackState);
        r0 = R0;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        if (__builtin_expect(cpu.ret != (u32)0x8012474, 0)) {
            RET_MISMATCH(0x8012474);
        }
    }
    /* 08012474: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 08012476: b locret_8012482 */
    goto L_08012482;
L_08012478:;
    /* 08012478: mov r0, #2 */
    r0 = 2;
    /* 0801247A: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
    /* 0801247C: mov r0, #0x78 */
    r0 = 0x78;
    /* 0801247E: strb r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST8(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08012480: mov r0, #0x1c */
    r0 = 0x1C;
    nz = r0;
L_08012482:;
    /* 08012482: pop {pc} */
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

/* ── battle_bPwrAtkCall80126EAWith49_8012484 ── */
/*
 * battle_bPwrAtkCall80126EAWith49_8012484: Proposed name: battle_bpwrAtkForwardStepId_8012484. Forwards a fixed attack step id (0x49) to
 * the shared B+power attack routine for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012484-0801248E THUMB, bn6f asm00_2.s:8633). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012484_typed) */
static Next L_battle_bPwrAtkCall80126EAWith49_8012484(void) {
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
L_08012484:;
    /* 08012484: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012486: mov r0, #0x49 */
    r0 = 0x49;
    /* 08012488: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801248C | 1u;
        CALL_LEAF(loc_80126EA, 0x801248C);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801248C);
    }
    /* 0801248C: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012484_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith49_8012484);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith49_8012484(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith49_8012484(void) {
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
L_0801248E:;
    /* 0801248E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012490: mov r0, #0x1e */
    r0 = 0x1E;
    /* 08012492: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012496 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012496);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012496);
    }
    /* 08012496: pop {pc} */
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

/* ── battle_bPwrAtkSetVarsDamage40Ret25_8012498 ── */
/*
 * battle_bPwrAtkSetVarsDamage40Ret25_8012498: Proposed name: battle_bpwrAtkInitAttackVars_8012498. Sets up the default damage, extra damage,
 * difficulty tier and attack boost values for the B+power attack, then returns the next step id 0x25.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012498-080124B8 THUMB, bn6f asm00_2.s:8654). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012498_typed) */
static Next L_battle_bPwrAtkSetVarsDamage40Ret25_8012498(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_08012498:;
    /* 08012498: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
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
    /* 080124A4: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
    /* 080124A6: ldr r0, dword_80124B4 // =0x8 */
    r0 = 8;
    /* 080124A8: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 080124AA: mov r0, #1 */
    r0 = 1;
    /* 080124AC: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 080124AE: mov r0, #0x25 */
    r0 = 0x25;
    nz = r0;
    /* 080124B0: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012498_typed(u32 a7) {
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkSetVarsDamage40Ret25_8012498);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkSetVarsDamage40Ret25_8012498(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_bPwrAtkSetVarsDamage40Ret25_8012498(void) {
    R0 = sub_8012498_typed(R7);
    return DONE;
}

/* ── battle_bPwrAtkHandlerArg13_80124B8 ── */
/*
 * battle_bPwrAtkHandlerArg13_80124B8: Proposed name: battle_runBPwrAtkStep13_80124B8. Runs the B+power attack step with id 0x13
 * through the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124B8-080124C2 THUMB, bn6f asm00_2.s:8676). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124B8_typed) */
static Next L_battle_bPwrAtkHandlerArg13_80124B8(void) {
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
L_080124B8:;
    /* 080124B8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080124BA: mov r0, #0x13 */
    r0 = 0x13;
    /* 080124BC: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80124C0 | 1u;
        CALL_LEAF(loc_80126EA, 0x80124C0);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80124C0);
    }
    /* 080124C0: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124B8_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkHandlerArg13_80124B8);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkHandlerArg13_80124B8(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkHandlerArg13_80124B8(void) {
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
L_080124C2:;
    /* 080124C2: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080124C4: mov r0, #0x83 */
    r0 = 0x83;
    /* 080124C6: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80124CA | 1u;
        CALL_LEAF(loc_80126EA, 0x80124CA);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80124CA);
    }
    /* 080124CA: pop {pc} */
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

/* ── battle_bPwrAtkHandlerArg14_80124CC ── */
/*
 * battle_bPwrAtkHandlerArg14_80124CC: Proposed name: battle_runBPwrAtkStep14_80124CC. Runs the B+power attack step with id 0x14
 * through the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124CC-080124D6 THUMB, bn6f asm00_2.s:8697). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124CC_typed) */
static Next L_battle_bPwrAtkHandlerArg14_80124CC(void) {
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
L_080124CC:;
    /* 080124CC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080124CE: mov r0, #0x14 */
    r0 = 0x14;
    /* 080124D0: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80124D4 | 1u;
        CALL_LEAF(loc_80126EA, 0x80124D4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80124D4);
    }
    /* 080124D4: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124CC_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkHandlerArg14_80124CC);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkHandlerArg14_80124CC(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkHandlerArg14_80124CC(void) {
    R0 = sub_80124CC_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtkHandlerArg22_80124D6 ── */
/*
 * battle_bPwrAtkHandlerArg22_80124D6: Proposed name: battle_runBPwrAtkStep22_80124D6. Runs the B+power attack step with id 0x22
 * through the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124D6-080124E0 THUMB, bn6f asm00_2.s:8707). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124D6_typed) */
static Next L_battle_bPwrAtkHandlerArg22_80124D6(void) {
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
L_080124D6:;
    /* 080124D6: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080124D8: mov r0, #0x22 */
    r0 = 0x22;
    /* 080124DA: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80124DE | 1u;
        CALL_LEAF(loc_80126EA, 0x80124DE);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80124DE);
    }
    /* 080124DE: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124D6_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkHandlerArg22_80124D6);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkHandlerArg22_80124D6(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkHandlerArg22_80124D6(void) {
    R0 = sub_80124D6_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtkCall80126EAWith48_80124E0 ── */
/*
 * battle_bPwrAtkCall80126EAWith48_80124E0: Proposed name: battle_bPwrAtkRunStep_80124E0. Runs one fixed B+power attack step (step id 0x48)
 * by passing that id to the shared step helper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124E0-080124EA THUMB, bn6f asm00_2.s:8717). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124E0_typed) */
static Next L_battle_bPwrAtkCall80126EAWith48_80124E0(void) {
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
L_080124E0:;
    /* 080124E0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080124E2: mov r0, #0x48 */
    r0 = 0x48;
    /* 080124E4: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80124E8 | 1u;
        CALL_LEAF(loc_80126EA, 0x80124E8);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80124E8);
    }
    /* 080124E8: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124E0_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith48_80124E0);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith48_80124E0(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith48_80124E0(void) {
    R0 = sub_80124E0_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtkCall80126EAWith36_80124EA ── */
/*
 * battle_bPwrAtkCall80126EAWith36_80124EA: Proposed name: battle_bPwrAtkRunStep_80124EA. Runs one fixed B+power attack step (step id 0x36)
 * by passing that id to the shared step helper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124EA-080124F4 THUMB, bn6f asm00_2.s:8727). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124EA_typed) */
static Next L_battle_bPwrAtkCall80126EAWith36_80124EA(void) {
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
L_080124EA:;
    /* 080124EA: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080124EC: mov r0, #0x36 */
    r0 = 0x36;
    /* 080124EE: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80124F2 | 1u;
        CALL_LEAF(loc_80126EA, 0x80124F2);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80124F2);
    }
    /* 080124F2: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124EA_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith36_80124EA);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith36_80124EA(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith36_80124EA(void) {
    R0 = sub_80124EA_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtkCall80126EAWith34_80124F4 ── */
/*
 * battle_bPwrAtkCall80126EAWith34_80124F4: Proposed name: battle_bPwrAtkRunStep_80124F4. Runs one fixed B+power attack step (step id 0x34)
 * by passing that id to the shared step helper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080124F4-080124FE THUMB, bn6f asm00_2.s:8737). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80124F4_typed) */
static Next L_battle_bPwrAtkCall80126EAWith34_80124F4(void) {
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
L_080124F4:;
    /* 080124F4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080124F6: mov r0, #0x34 */
    r0 = 0x34;
    /* 080124F8: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x80124FC | 1u;
        CALL_LEAF(loc_80126EA, 0x80124FC);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80124FC);
    }
    /* 080124FC: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80124F4_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith34_80124F4);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith34_80124F4(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith34_80124F4(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_080124FE:;
    /* 080124FE: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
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
    /* 0801250A: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
    /* 0801250C: ldr r0, dword_8012518 // =0x4 */
    r0 = 4;
    /* 0801250E: str r0, [r7,#oAIAttackVars_AttackBoost2] */
    ST32(r7 + oAIAttackVars_AttackBoost2, r0);
    /* 08012510: mov r0, #2 */
    r0 = 2;
    /* 08012512: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 08012514: mov r0, #0x25 */
    r0 = 0x25;
    nz = r0;
    /* 08012516: pop {pc} */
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

/* ── battle_bPwrAtkCall80126EAWith59_801251C ── */
/*
 * battle_bPwrAtkCall80126EAWith59_801251C: Proposed name: battle_bPwrAtkRunStep59_801251C. Runs one B plus power attack step by passing its
 * step id 0x59 to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801251C-08012526 THUMB, bn6f asm00_2.s:8769). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801251C_typed) */
static Next L_battle_bPwrAtkCall80126EAWith59_801251C(void) {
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
L_0801251C:;
    /* 0801251C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801251E: mov r0, #0x59 */
    r0 = 0x59;
    /* 08012520: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012524 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012524);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012524);
    }
    /* 08012524: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801251C_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith59_801251C);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith59_801251C(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith59_801251C(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_08012526:;
    /* 08012526: mov r0, #9 */
    r0 = 9;
    /* 08012528: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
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

/* ── battle_bPwrAtkCall80126EAWith8E_8012536 ── */
/*
 * battle_bPwrAtkCall80126EAWith8E_8012536: Proposed name: battle_bPwrAtkRunStep8e_8012536. Runs one B plus power attack step by passing its
 * step id 0x8e to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012536-08012540 THUMB, bn6f asm00_2.s:8794). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012536_typed) */
static Next L_battle_bPwrAtkCall80126EAWith8E_8012536(void) {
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
L_08012536:;
    /* 08012536: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012538: mov r0, #0x8e */
    r0 = 0x8E;
    /* 0801253A: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801253E | 1u;
        CALL_LEAF(loc_80126EA, 0x801253E);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801253E);
    }
    /* 0801253E: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012536_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith8E_8012536);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith8E_8012536(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith8E_8012536(void) {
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
L_08012540:;
    /* 08012540: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012542: mov r0, #0x33 */
    r0 = 0x33;
    /* 08012544: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012548 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012548);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012548);
    }
    /* 08012548: pop {pc} */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_0801254A:;
    /* 0801254A: mov r0, #0x14 */
    r0 = 0x14;
    /* 0801254C: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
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

/* ── battle_bPwrAtkCall80126EAWith3C_8012552 ── */
/*
 * battle_bPwrAtkCall80126EAWith3C_8012552: Proposed name: battle_bPwrAtkRunStep3c_8012552. Runs one B plus power attack step by passing its
 * step id 0x3c to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012552-0801255C THUMB, bn6f asm00_2.s:8826). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012552_typed) */
static Next L_battle_bPwrAtkCall80126EAWith3C_8012552(void) {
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
L_08012552:;
    /* 08012552: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012554: mov r0, #0x3c */
    r0 = 0x3C;
    /* 08012556: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801255A | 1u;
        CALL_LEAF(loc_80126EA, 0x801255A);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801255A);
    }
    /* 0801255A: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012552_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith3C_8012552);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith3C_8012552(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith3C_8012552(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_0801255C:;
    /* 0801255C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801255E: mov r0, #0x25 */
    r0 = 0x25;
    /* 08012560: bl loc_80126EA */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x8012564 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012564);
        SYNC_CHECK(0x8012564, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012564);
    }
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

/* ── battle_bPwrAtkCall80126EAWith56_8012572 ── */
/*
 * battle_bPwrAtkCall80126EAWith56_8012572: Proposed name: aiAttack_runBPwrStepCode56_8012572. Runs the B+power attack step with code 0x56
 * by passing that constant to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012572-0801257C THUMB, bn6f asm00_2.s:8853). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012572_typed) */
static Next L_battle_bPwrAtkCall80126EAWith56_8012572(void) {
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
L_08012572:;
    /* 08012572: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012574: mov r0, #0x56 */
    r0 = 0x56;
    /* 08012576: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x801257A | 1u;
        CALL_LEAF(loc_80126EA, 0x801257A);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x801257A);
    }
    /* 0801257A: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012572_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith56_8012572);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith56_8012572(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith56_8012572(void) {
    R0 = sub_8012572_typed(R5, R7);
    return DONE;
}

/* ── battle_bPwrAtkCall80126EAWith11E_801257C ── */
/*
 * battle_bPwrAtkCall80126EAWith11E_801257C: Proposed name: aiAttack_runBPwrStepCode11e_801257C. Runs the B+power attack step with code 0x11e
 * by passing that constant to the shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801257C-08012586 THUMB, bn6f asm00_2.s:8863). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801257C_typed) */
static Next L_battle_bPwrAtkCall80126EAWith11E_801257C(void) {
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
L_0801257C:;
    /* 0801257C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801257E: ldr r0, off_80126E0 // =0x11e */
    r0 = 0x11E;
    /* 08012580: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012584 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012584);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012584);
    }
    /* 08012584: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801257C_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bPwrAtkCall80126EAWith11E_801257C);
    LR = return_address;
    return R0;
}

/*
 * battle_bPwrAtkCall80126EAWith11E_801257C(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bPwrAtkCall80126EAWith11E_801257C(void) {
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
    vars->HitElementFlags = 0;
    vars->AttackVariant = AI_DIFFICULTY_TIER_START;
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

Next battle_aiAttackVarsInitDefaults_8012586(void) {
    R0 = init_ai_attack_vars_battle_aiAttackVarsInitDefaults_8012586(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_setBPwrAtkVars214_80125AC ── */
/*
 * battle_setBPwrAtkVars214_80125AC: Proposed name: aiAttack_resetAttackVars_80125AC. Resets the AI attack state variables to their
 * starting values, such as clearing the init flag, damage and boost fields and setting the chip use delay.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080125AC-080125D0 THUMB, bn6f asm00_2.s:8898). Contract: inputs r7 lr; outputs nz r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80125AC_typed) */
static Next L_battle_setBPwrAtkVars214_80125AC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz;
L_080125AC:;
    /* 080125AC: mov r0, #0 */
    r0 = 0;
    /* 080125AE: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 080125B0: mov r0, #3 */
    r0 = 3;
    /* 080125B2: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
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
    run(L_battle_setBPwrAtkVars214_80125AC);
    LR = return_address;
    return R0;
}

/*
 * battle_setBPwrAtkVars214_80125AC(r7 = a7) -> r0. The other results its contract lists (nz) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setBPwrAtkVars214_80125AC(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080125D0:;
    /* 080125D0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080125D2: mov r1, #1 */
    r1 = 1;
    /* 080125D4: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x80125D8 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x80125D8);
        SYNC_CHECK(0x80125D8, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80125D8);
    }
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
    /* 080125E2: strb r0, [r7,#oAIAttackVars_HitElementFlags] */
    ST8(r7 + oAIAttackVars_HitElementFlags, r0);
    /* 080125E4: mov r0, #0 */
    r0 = 0;
    /* 080125E6: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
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
    {
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x80125FA | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x80125FA);
        SYNC_CHECK(0x80125FA, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80125FA);
    }
    /* 080125FA: mov r1, #6 */
    r1 = 6;
    /* 080125FC: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08012602;
    }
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

/* ── battle_bpwrAtkCall80126EAWith47_8012608 ── */
/*
 * battle_bpwrAtkCall80126EAWith47_8012608: Proposed name: battle_bpwrAtkForwardStepId_8012608. Forwards a fixed attack step id (0x47) to
 * the shared B+power attack routine for a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012608-08012612 THUMB, bn6f asm00_2.s:8955). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012608_typed) */
static Next L_battle_bpwrAtkCall80126EAWith47_8012608(void) {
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
L_08012608:;
    /* 08012608: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801260A: mov r0, #0x47 */
    r0 = 0x47;
    /* 0801260C: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012610 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012610);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012610);
    }
    /* 08012610: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012608_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith47_8012608);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith47_8012608(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith47_8012608(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r1 = R1, r7 = R7, lr = LR, nz = cpu.nz;
L_08012612:;
    /* 08012612: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012614: bl megamanChargeShotBPwrAtk_init_8011A26 */
    {
        SYNC_SNAP(R7) LR = (u32)0x8012618 | 1u;
        CALL_LEAF(megamanChargeShotBPwrAtk_init_8011A26, 0x8012618);
        SYNC_CHECK(0x8012618, R7);
        lr = LR;
        RET_ASSERT(0x8012618);
    }
    /* 08012618: mov r1, #1 */
    r1 = 1;
    nz = r1;
    /* 0801261A: strb r1, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r1);
    /* 0801261C: pop {pc} */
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

/* ── battle_bpwrAtkCall80126EAWith74_801261E ── */
/*
 * battle_bpwrAtkCall80126EAWith74_801261E: Proposed name: battle_runBPwrAttackStep74_801261E. Runs the B+power attack step with id 0x74 by
 * passing that id to a shared step routine.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801261E-08012628 THUMB, bn6f asm00_2.s:8977). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801261E_typed) */
static Next L_battle_bpwrAtkCall80126EAWith74_801261E(void) {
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
L_0801261E:;
    /* 0801261E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012620: mov r0, #0x74 */
    r0 = 0x74;
    /* 08012622: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012626 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012626);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012626);
    }
    /* 08012626: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801261E_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith74_801261E);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith74_801261E(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith74_801261E(void) {
    R0 = sub_801261E_typed(R5, R7);
    return DONE;
}

/* ── battle_bpwrAtkCall80126EAWith17_8012628 ── */
/*
 * battle_bpwrAtkCall80126EAWith17_8012628: Proposed name: battle_bpwrStepRunSubAttack_8012628. Runs one step of the B+power attack by
 * passing a fixed code to a shared helper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08012628-08012632 THUMB, bn6f asm00_2.s:8987). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8012628_typed) */
static Next L_battle_bpwrAtkCall80126EAWith17_8012628(void) {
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
L_08012628:;
    /* 08012628: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801262A: mov r0, #0x17 */
    r0 = 0x17;
    /* 0801262C: bl loc_80126EA */
    {
        R0 = r0;
        LR = (u32)0x8012630 | 1u;
        CALL_LEAF(loc_80126EA, 0x8012630);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012630);
    }
    /* 08012630: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8012628_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrAtkCall80126EAWith17_8012628);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrAtkCall80126EAWith17_8012628(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_bpwrAtkCall80126EAWith17_8012628(void) {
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_08012632:;
    /* 08012632: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08012634: bl ai_initAttackVars93 */
    {
        LR = (u32)0x8012638 | 1u;
        CALL_LEAF(ai_initAttackVars93, 0x8012638);
        lr = LR;
        RET_ASSERT(0x8012638);
    }
    /* 08012638: pop {pc} */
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

/* ── battle_bpwrSetupAiAttackVarsStep_801263A ── */
/*
 * battle_bpwrSetupAiAttackVarsStep_801263A: Proposed name: battle_bpwrStepSetupAttackVars_801263A. Sets up the AI attack variables for one
 * step of the B+power attack.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0801263A-08012642 THUMB, bn6f asm00_2.s:9006). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_801263A_typed) */
static Next L_battle_bpwrSetupAiAttackVarsStep_801263A(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0801263A:;
    /* 0801263A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0801263C: bl battle_setupAiAttackVars */
    {
        LR = (u32)0x8012640 | 1u;
        CALL_LEAF(battle_setupAiAttackVars, 0x8012640);
        lr = LR;
        RET_ASSERT(0x8012640);
    }
    /* 08012640: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_801263A_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_bpwrSetupAiAttackVarsStep_801263A);
    LR = return_address;
    return R0;
}

/*
 * battle_bpwrSetupAiAttackVarsStep_801263A(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r6 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_bpwrSetupAiAttackVarsStep_801263A(void) {
    R0 = sub_801263A_typed(R5, R7);
    return DONE;
}

/* ── battle_beastPwrAtk_addScaledBase_8012642 ── */
u32 compute_beast_damage_cap(BattleObject *battle_object);

/* The beast-out damage multiplier is clamped to this value. */
enum { BEAST_OUT_MULTI_MAX = 5 };

/* Caps the beast's damage multiplier at BEAST_OUT_MULTI_MAX (signed compare),
 * then returns base + scale * capped. The battle object is passed back through
 * battle_object_out. */
BeastScaledPower add_scaled_base(u32 base, u32 scale, BattleObject *battle_object, u32 *battle_object_out) {
    BeastScaledPower out;
    /* The G() cast remains: battle_object is u32 in the signature shared with
     * other files. It should become BattleObject * there and in those callers. */
    u32 capped = compute_beast_damage_cap(battle_object);
    if ((s32)capped > BEAST_OUT_MULTI_MAX) {
        capped = BEAST_OUT_MULTI_MAX;
    }
    *battle_object_out = (uintptr_t)battle_object;
    out.base = base;
    out.capped = capped;
    out.addend = scale * capped;
    out.total = base + out.addend;
    return out;
}

Next battle_beastPwrAtk_addScaledBase_8012642(void) {
    u32 battle_object;
    BeastScaledPower p = add_scaled_base(R0, R1, G(BattleObject, R5), &battle_object);
    R0 = p.total;
    R5 = battle_object;
    RETURN_TO_CALLER();
}

/* ── computeBeastDamageCap_801265A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_computeBeastDamageCap_801265A;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_computeBeastDamageCap_801265A
call_GetBattleNaviStatsByte_AllianceFromBattleObject_computeBeastDamageCap_801265A(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_computeBeastDamageCap_801265A){R0, R6};
}

typedef struct {
    u32 r0, r2, r3, r4, r5, r6;
} call_callPossiblyGetBattleEmotion_8015B54_result_computeBeastDamageCap_801265A;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_computeBeastDamageCap_801265A
call_callPossiblyGetBattleEmotion_8015B54_computeBeastDamageCap_801265A(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_computeBeastDamageCap_801265A){R0, R2, R3, R4, R5, R6};
}

/* Battle Navi beast damage cap (0801265A).
 * Sums two navi stat bytes and a table bonus, then caps the result at 10.
 * In emotion state 5 the cap is a flat 1. */

#define BEAST_DAMAGE_CAP_MAX     10
#define BEAST_EMOTION_STATE_FLAT 5
#define BEAST_FLAT_DAMAGE_CAP    1

u32 compute_beast_damage_cap(BattleObject *battle_object) {
    /* Both stat reads happen before the table lookup, in the original's order. */
    u32 navi_index = call_GetBattleNaviStatsByte_AllianceFromBattleObject_computeBeastDamageCap_801265A(
                         oNaviStats_NaviIndex, battle_object)
                         .r0;
    u32 second_stat =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_computeBeastDamageCap_801265A(1, battle_object).r0;
    u32 damage_cap = second_stat + (u32)byte_80126A4[navi_index];

    u32 alliance = battle_object->Alliance;
    u32 emotion_state = call_callPossiblyGetBattleEmotion_8015B54_computeBeastDamageCap_801265A(alliance).r0;

    if (emotion_state == BEAST_EMOTION_STATE_FLAT) {
        damage_cap = BEAST_FLAT_DAMAGE_CAP;
    } else {
        u32 transformation = call_GetBattleNaviStatsByte_AllianceFromBattleObject_computeBeastDamageCap_801265A(
                                 oNaviStats_Transformation, battle_object)
                                 .r0;
        damage_cap += off_80126B0[transformation];
    }

    /* Signed compare, as the original's ble: only the upper bound is clamped. */
    if ((s32)damage_cap > BEAST_DAMAGE_CAP_MAX) {
        damage_cap = BEAST_DAMAGE_CAP_MAX;
    }
    return damage_cap;
}

Next computeBeastDamageCap_801265A(void) {
    R0 = compute_beast_damage_cap(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── somethingWriteChipParams_80126E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0;
} call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8_somethingWriteChipParams_80126E4(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){R0};
}

typedef struct {
    u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_battle_chipEffectDispatcher_80109A4_result_somethingWriteChipParams_80126E4;
/* register form: generated wrapper: battle_chipEffectDispatcher_80109A4 has no typed C interface yet */
static inline call_battle_chipEffectDispatcher_80109A4_result_somethingWriteChipParams_80126E4
call_battle_chipEffectDispatcher_80109A4_somethingWriteChipParams_80126E4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_chipEffectDispatcher_80109A4);
    return (call_battle_chipEffectDispatcher_80109A4_result_somethingWriteChipParams_80126E4){R0, R3, R4,  R5,  R6, R7,
                                                                                              R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2;
    bool z, n, c, v;
} call_incrementRecordCounterByte_8021D14_result;
/* register form: generated wrapper: incrementRecordCounterByte_8021D14 has no typed C interface yet */
static inline call_incrementRecordCounterByte_8021D14_result call_incrementRecordCounterByte_8021D14(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(incrementRecordCounterByte_8021D14);
    return (call_incrementRecordCounterByte_8021D14_result){R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(),
                                                            OVERFLOW_FLAG()};
}

/* Load the attack variables for the chip about to be used by `object`.
 * If `countUse` is set, the use is also added to the side's record counter. */
ChipParamsResult write_chip_params(u32 chipId, u32 object, u32 attackVars, bool countUse) {
    ChipParamsResult result;

    ST16(attackVars + oAIAttackVars_ChipID, chipId);
    u32 chip = call_getChip8021DA8_somethingWriteChipParams_80126E4(chipId).r0;
    ST32(attackVars + oAIAttackVars_AttackBoost2, LD32(chip + 0x10));

    /* damage word: chip byte 0x0A in the upper half, plus the chip effect's value */
    result.damageBonus = call_battle_chipEffectDispatcher_80109A4_somethingWriteChipParams_80126E4(
                             LD16(attackVars + oAIAttackVars_ChipID), LD8(object + oBattleObject_Alliance))
                             .r0;
    result.damageBase = LD8(chip + 0xA) << 16;
    ST32(attackVars + oAIAttackVars_Damage, result.damageBase + result.damageBonus);

    ST8(attackVars + oAIAttackVars_ChipUseDelay, LD8(chip + 0x14));
    ST16(attackVars + oAIAttackVars_AttackBoost, 0);
    ST8(attackVars + oAIAttackVars_AttackVariant, LD8(chip + 0xC));

    u32 flags = LD8(chip + 4);
    result.initFlagKey = LD8(chip + 6);
    ST8(attackVars + oAIAttackVars_HitElementFlags, flags | LD8(A_byte_80129E4 + result.initFlagKey));
    ST8(attackVars + oAIAttackVars_ChargeReadyFlag, 0);

    if (countUse) {
        /* the callee leaves its own r1, r2 and flags for our caller */
        call_incrementRecordCounterByte_8021D14(LD8(object + oBattleObject_Alliance),
                                                LD16(attackVars + oAIAttackVars_ChipID));
    }

    result.chipByteB = LD8(chip + 0xB);
    return result;
}

/* somethingWriteChipParams_80126E4(r0 = chip id, r5 = object, r7 = attack vars) -> r0
 * Counts the chip use. */
Next somethingWriteChipParams_80126E4(void) {
    u32 saved_r6 = R6; /* the original pushes and pops r6 */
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
    SET_FLAGS_ADD(result.damageBase, result.damageBonus); /* C and V from the damage add */
    SET_FLAGS_NZ(0);                                      /* N and Z from testing countUse == 0 */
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
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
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
    /* 0801273E: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 08012740: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 08012742: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 08012744: bl object_getAllianceDirection */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x8012748 | 1u;
        CALL_LEAF(object_getAllianceDirection, 0x8012748);
        SYNC_CHECK(0x8012748, R1, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012748);
    }
    /* 08012748: mov r6, r0 */
    r6 = r0;
    /* 0801274A: pop {r0} */
    {
        u32 a = SP;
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
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r3);
        ST32(a + 16, r6);
    }
    /* 0801275E: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x8012762 | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x8012762);
        SYNC_CHECK(0x8012762, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012762);
    }
    /* 08012762: tst r0, r0 */
    nz = r0 & r0;
    /* 08012764: pop {r0-r3,r6} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        r3 = LD32(a + 12);
        r6 = LD32(a + 16);
        SP = a + 20;
    }
    /* 08012766: bne locret_8012776 */
    if (COND_NE) {
        goto L_08012776;
    }
    /* 08012768: sub r1, #1 */
    {
        u32 a = r1, b = 1;
        r1 = a - b;
        if (a != b) {
            goto L_0801275C;
        }
    }
    /* 0801276A: bne loc_801275C */
    /* 0801276C: add r0, r0, r6 */
    r0 = r0 + r6;
    /* 0801276E: sub r4, r0, #1 */
    r4 = r0 - 1;
    /* 08012770: cmp r4, #6 */
    if (r4 <= 6) {
        goto L_0801275A;
    }
    /* 08012772: bls loc_801275A */
    /* 08012774: mov r0, #0 */
    r0 = 0;
L_08012776:;
    /* 08012776: pop {r4,r6,r7,pc} */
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

#define NO_SEQUENCE 0xFF

enum {
    SLOT_SHIFT = 2,           /* log2 of the size of one table slot */
    SLOT_BYTES = sizeof(u32), /* one sequence address in the table */
    ENTRY_BYTES = sizeof(u16) /* one input in a sequence */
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
void advance_input_sequences(u32 tableBytes, u32 value, const u8 *const *sequenceTable, u8 *progressEnd,
                             SequenceMatch *match) {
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
        if (match->entry == 0) {
            break;
        }

        if (value != match->entry) {
            continue;
        }

        /* Matched: step to the next entry and remember it */
        match->progress += ENTRY_BYTES;
        *slotProgress = match->progress;

        /* The sequence is finished when the following word is zero */
        match->entry = *(const u32 *)&match->sequence[match->progress];
        if (match->entry == 0) {
            break;
        }
    }

    match->slot = tableOffset >> SLOT_SHIFT;
}

/* battle_advanceInputSequenceMatch_8012792(r0 = table size in bytes, r1 = value, r2 = sequence table,
 *             r3 = end of progress bytes) -> r0 = finished slot or 0xFF */
Next battle_advanceInputSequenceMatch_8012792(void) {
    SequenceMatch match = {R0, R1, G(u8, R2), R3};
    advance_input_sequences(R0, R1, G(const u8 *, R2), G(u8, R3), &match);
    R0 = match.slot;
    R1 = match.progress;
    R2 = (u32)(uintptr_t)match.sequence;
    R3 = match.entry;
    RETURN_TO_CALLER();
}

/* ── useChipRelated_80127C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3;
} call_GetAIData_Unk_44_Flag_result_useChipRelated_80127C0;
/* register form: generated wrapper: GetAIData_Unk_44_Flag has no typed C interface yet */
static inline call_GetAIData_Unk_44_Flag_result_useChipRelated_80127C0
call_GetAIData_Unk_44_Flag_useChipRelated_80127C0(u32 r5) {
    R5 = r5;
    GUEST_CALL(GetAIData_Unk_44_Flag);
    return (call_GetAIData_Unk_44_Flag_result_useChipRelated_80127C0){R3};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r7;
} call_getBattleObjectStateInfo_800EDD0_result_useChipRelated_80127C0;
/* register form: generated wrapper: getBattleObjectStateInfo_800EDD0 has no typed C interface yet */
static inline call_getBattleObjectStateInfo_800EDD0_result_useChipRelated_80127C0
call_getBattleObjectStateInfo_800EDD0_useChipRelated_80127C0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(getBattleObjectStateInfo_800EDD0);
    return (call_getBattleObjectStateInfo_800EDD0_result_useChipRelated_80127C0){R0, R1, R2, R3, R4, R5, R7};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r7, r8, r9, r10, r11, r12;
} call_battle_getEnemyChipAttackParams_result;
/* register form: generated wrapper: battle_getEnemyChipAttackParams has no typed C interface yet */
static inline call_battle_getEnemyChipAttackParams_result call_battle_getEnemyChipAttackParams(BattleObject *r0, u32 r4,
                                                                                               AIAttackVars *r7) {
    R0 = (u32)(uintptr_t)r0;
    R4 = r4;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_getEnemyChipAttackParams);
    return (call_battle_getEnemyChipAttackParams_result){R0, R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2;
} call_getChip8021DA8_result_useChipRelated_80127C0;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_useChipRelated_80127C0 call_getChip8021DA8_useChipRelated_80127C0(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_useChipRelated_80127C0){R0, R1, R2};
}

typedef struct {
    u32 r0, r1, r2, r4, r5, r6;
    AIAttackVars *r7;
    u32 r8, r9, r10, r11, r12;
} call_dispatchHandlerById_8010D58_result;
/* register form: generated wrapper: dispatchHandlerById_8010D58 has no typed C interface yet */
static inline call_dispatchHandlerById_8010D58_result call_dispatchHandlerById_8010D58(u32 r0, u32 r2, u32 r3,
                                                                                       AIData *r4, u32 r5, u32 r7,
                                                                                       u32 r8, u32 r9, u32 r11,
                                                                                       u32 r12) {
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
    return (call_dispatchHandlerById_8010D58_result){R0, R1, R2,  R4,  R5, R6, G(AIAttackVars, R7),
                                                     R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;
} call_somethingWriteChipParams_80126E4_result;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result call_somethingWriteChipParams_80126E4(u32 r0, u32 r5,
                                                                                                 u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result){R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r4, r6;
} call_battle_getNaviTypeFamilyConstant_8012C7C_result;
/* register form: generated wrapper: battle_getNaviTypeFamilyConstant_8012C7C has no typed C interface yet */
static inline call_battle_getNaviTypeFamilyConstant_8012C7C_result call_battle_getNaviTypeFamilyConstant_8012C7C(
    u32 r0, BattleObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_getNaviTypeFamilyConstant_8012C7C);
    return (call_battle_getNaviTypeFamilyConstant_8012C7C_result){R0, R4, R6};
}

typedef struct {
    u32 r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_useChipRelated_80127C0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_useChipRelated_80127C0 call_PlaySoundEffect_useChipRelated_80127C0(u32 r0,
                                                                                                             u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_useChipRelated_80127C0){R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r0, r1, r2, r4, r5, r6, r7;
} call_battle_aiClassifyChipCategory_8012A38_result;
/* register form: generated wrapper: battle_aiClassifyChipCategory_8012A38 has no typed C interface yet */
static inline call_battle_aiClassifyChipCategory_8012A38_result call_battle_aiClassifyChipCategory_8012A38(u32 r0,
                                                                                                           u32 r1,
                                                                                                           u32 r2,
                                                                                                           u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(battle_aiClassifyChipCategory_8012A38);
    return (call_battle_aiClassifyChipCategory_8012A38_result){R0, R1, R2, R4, R5, R6, R7};
}

typedef struct {
    u32 r1, r2, r4, r5, r6;
} call_battle_setPlayerNaviStatsField0E_8015BEC_result;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result call_battle_setPlayerNaviStatsField0E_8015BEC(
    u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result){R1, R2, R4, R5, R6};
}

typedef struct {
    u32 r2;
} call_battleObject_markUsedAction_80143A6_result;
/* register form: generated wrapper: battleObject_markUsedAction_80143A6 has no typed C interface yet */
static inline call_battleObject_markUsedAction_80143A6_result call_battleObject_markUsedAction_80143A6(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_markUsedAction_80143A6);
    return (call_battleObject_markUsedAction_80143A6_result){R2};
}

typedef struct {
    u32 r0, r3;
} call_sub_8012C34_result;
/* register form: generated wrapper: battle_orFlags4000And2000BySelector_8012C34 has no typed C interface yet */
static inline call_sub_8012C34_result call_sub_8012C34(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_orFlags4000And2000BySelector_8012C34);
    return (call_sub_8012C34_result){R0, R3};
}

typedef struct {
    u32 r0, r4, r6;
} call_battle_orChipCrossNaviFlag_8012C4A_result;
/* register form: generated wrapper: battle_orChipCrossNaviFlag_8012C4A has no typed C interface yet */
static inline call_battle_orChipCrossNaviFlag_8012C4A_result call_battle_orChipCrossNaviFlag_8012C4A(u32 r0, u32 r1,
                                                                                                     BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_orChipCrossNaviFlag_8012C4A);
    return (call_battle_orChipCrossNaviFlag_8012C4A_result){R0, R4, R6};
}

typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_useChipRelated_80127C0;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_useChipRelated_80127C0
call_GetBattleNaviStatsByte_AllianceFromBattleObject_useChipRelated_80127C0(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_useChipRelated_80127C0){R0, R6};
}

typedef struct {
    u32 r0, r6;
} call_GetBattleNaviStatsHword_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsHword_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsHword_AllianceFromBattleObject_result
call_GetBattleNaviStatsHword_AllianceFromBattleObject(u32 r1, u32 r5) {
    R1 = r1;
    R5 = r5;
    GUEST_CALL(GetBattleNaviStatsHword_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsHword_AllianceFromBattleObject_result){R0, R6};
}

typedef struct {
    u32 r2, r3;
    AIData *r4;
    u32 r5, r6;
    AIAttackVars *r7;
    u32 r10;
} call_battleObject_applyHPAndHandleSpecial_800E2FC_result;
/* register form: generated wrapper: battleObject_applyHPAndHandleSpecial_800E2FC has no typed C interface yet */
static inline call_battleObject_applyHPAndHandleSpecial_800E2FC_result
call_battleObject_applyHPAndHandleSpecial_800E2FC(u32 r0, u32 r1, AIData *r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R4 = (u32)(uintptr_t)r4;
    R5 = r5;
    GUEST_CALL(battleObject_applyHPAndHandleSpecial_800E2FC);
    return (call_battleObject_applyHPAndHandleSpecial_800E2FC_result){
        R2, R3, G(AIData, R4), R5, R6, G(AIAttackVars, R7), R10};
}

typedef struct {
    u32 r3;
} call_tableAddSaturatedByte_800AB46_result;
/* register form: generated wrapper: tableAddSaturatedByte_800AB46 has no typed C interface yet */
static inline call_tableAddSaturatedByte_800AB46_result call_tableAddSaturatedByte_800AB46(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(tableAddSaturatedByte_800AB46);
    return (call_tableAddSaturatedByte_800AB46_result){R3};
}

typedef struct {
    u32 r1, r2, r3;
    Rec_sub_800B79A_result_r4 *r4;
    u32 r5, r8, r9, r10, r11, r12;
} call_sub_800B79A_result;
/* register form: generated wrapper: battle_dispatchNaviStatsByte18ById_800B79A has no typed C interface yet */
static inline call_sub_800B79A_result call_sub_800B79A(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8,
                                                       u32 r9, u32 r11, u32 r12) {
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
    GUEST_CALL(battle_dispatchNaviStatsByte18ById_800B79A);
    return (call_sub_800B79A_result){R1, R2, R3, G(Rec_sub_800B79A_result_r4, R4), R5, R8, R9, R10, R11, R12};
}

/* BIOS Div (SWI 6): returns the quotient in r0. The BIOS also leaves |quotient| in r3,
 * which the caller computes itself (see the heal-bonus stage). */
static u32 bios_div(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Called when the player or an AI uses a chip. Looks up the chip's attack parameters,
 * lets the dispatcher swap the chip, writes the results into the attack-vars block,
 * applies the chip's effects, and returns a byte from the chip record. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
UseChipResult use_chip_related(u32 chipArg, u32 chipWord, BattleObject *battleIn, AIAttackVars *attackVars, u32 extra8,
                               u32 extra9, u32 extra11, u32 extra12, u32 entryR6, u32 entry_r4) {
    u32 kept_r4 = R4, kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R4 = entry_r4;
    R5 = (u32)(uintptr_t)battleIn;
    R7 = (u32)(uintptr_t)attackVars;
    u32 lookupId, lookupDamage, lookupBoost, lookupR3, lookupWord;
    u32 lookupBattle, lookupVars, lookupR8, lookupR9, lookupR11, lookupR12;
    u32 chipRec, chipId, damage, boost, wordLow;
    BattleObject *battle;
    AIAttackVars *vars;
    u32 r2Now, r3Now;

    /* Stage 1: look up the attack parameters. Bit 16 of chipWord selects the
     * enemy-attack path, which also marks the user invincible. */
    call_GetAIData_Unk_44_Flag_useChipRelated_80127C0((u32)(uintptr_t)battleIn);

    if ((chipWord & 0x10000) == 0) {
        call_getBattleObjectStateInfo_800EDD0_result_useChipRelated_80127C0 info =
            call_getBattleObjectStateInfo_800EDD0_useChipRelated_80127C0((u32)(uintptr_t)battleIn, chipArg);
        lookupId = info.r0;
        lookupDamage = info.r1;
        lookupBoost = info.r2;
        lookupR3 = info.r3;
        lookupWord = info.r4;
        lookupBattle = info.r5;
        lookupVars = info.r7;
        lookupR8 = extra8;
        lookupR9 = extra9;
        lookupR11 = extra11;
        lookupR12 = extra12;
    } else {
        call_battle_getEnemyChipAttackParams_result enemy;
        attackVars->IsInvincible = 1;
        enemy = call_battle_getEnemyChipAttackParams(battleIn, chipWord, attackVars);
        lookupId = enemy.r0;
        lookupDamage = enemy.r1;
        lookupBoost = enemy.r2;
        lookupR3 = enemy.r3;
        lookupWord = enemy.r4;
        lookupBattle = enemy.r5;
        lookupVars = enemy.r7;
        lookupR8 = enemy.r8;
        lookupR9 = enemy.r9;
        lookupR11 = enemy.r11;
        lookupR12 = enemy.r12;
    }

    /* Stage 2: fetch the chip record and ask the dispatcher whether to swap the chip. */
    call_getChip8021DA8_result_useChipRelated_80127C0 record = call_getChip8021DA8_useChipRelated_80127C0(lookupId);
    chipRec = record.r0;
    call_dispatchHandlerById_8010D58_result dispatched =
        call_dispatchHandlerById_8010D58(LD8(chipRec + 0x1F), record.r2, lookupR3, G(AIData, chipRec), lookupBattle,
                                         lookupVars, lookupR8, lookupR9, lookupR11, lookupR12);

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
        if (naviBonus == 0xFF) {
            addend = currentDamage;
        }
        vars->Damage = currentDamage + addend;
        call_PlaySoundEffect_result_useChipRelated_80127C0 snd =
            call_PlaySoundEffect_useChipRelated_80127C0(SOUND_HIT_87, wrote.r2);
        battle = G(BattleObject, snd.r5);
        vars = G(AIAttackVars, snd.r7);
    }

    /* Stage 6: classify the chip. The category decides one extra effect. */
    vars->AttackBoost = boost;
    call_battle_aiClassifyChipCategory_8012A38_result cat =
        call_battle_aiClassifyChipCategory_8012A38((u32)(uintptr_t)battle, vars->ChipID, vars->Damage, chipArg);
    battle = G(BattleObject, cat.r5);
    vars = G(AIAttackVars, cat.r7);
    vars->Damage = cat.r0;

    u32 category = cat.r1;
    u32 hitSoundArg = 0;
    bool playHit = false;
    if (category == 1) {
        call_battle_setPlayerNaviStatsField0E_8015BEC_result player =
            call_battle_setPlayerNaviStatsField0E_8015BEC(battle->Alliance, 0x80);
        hitSoundArg = player.r2;
        playHit = true;
    } else if (category == 2) {
        hitSoundArg = call_battleObject_markUsedAction_80143A6((u32)(uintptr_t)battle).r2;
        playHit = true;
    }
    if (playHit) {
        call_PlaySoundEffect_result_useChipRelated_80127C0 snd =
            call_PlaySoundEffect_useChipRelated_80127C0(SOUND_HIT_87, hitSoundArg);
        battle = G(BattleObject, snd.r5);
        vars = G(AIAttackVars, snd.r7);
    }

    /* Stage 7: fold the chip modifiers into the damage and the cross-navi flags. */
    call_sub_8012C34_result folded = call_sub_8012C34(vars->Damage, wordLow);
    vars->Damage = folded.r0;
    r3Now = folded.r3;

    call_battle_orChipCrossNaviFlag_8012C4A_result cross =
        call_battle_orChipCrossNaviFlag_8012C4A(vars->ChipID, vars->Damage, battle);
    vars->Damage = cross.r0;
    chipRec = cross.r4;

    /* Stage 8: spout-cross heal. Certain navi types get a heal bonus from the chip. */
    u32 healBonus = 0;
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_useChipRelated_80127C0 navStat =
        call_GetBattleNaviStatsByte_AllianceFromBattleObject_useChipRelated_80127C0(0x2C, battle);
    if ((navStat.r0 == 6 || navStat.r0 == 0x12) && LD8(chipRec + 4) == 2 && (LD8(chipRec + 9) & 1) == 0) {
        u32 healStat = call_GetBattleNaviStatsHword_AllianceFromBattleObject(0x3E, (u32)(uintptr_t)battle).r0;
        u32 quotient = bios_div(healStat + 0x13, 0x14);
        u32 magnitude = quotient;
        if ((s32)quotient < 0) {
            magnitude = 0u - quotient;
        }
        healBonus = quotient;
        r3Now = magnitude; /* the BIOS Div leaves |quotient| in r3 */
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
        call_tableAddSaturatedByte_800AB46_result table = call_tableAddSaturatedByte_800AB46(battle->Alliance, 6, 1);
        r3Now = table.r3;
        r2Now = 1;
    }

    /* Stage 11: finish the chip. Its record byte at +0x0B is the result. */
    call_sub_800B79A_result fin = call_sub_800B79A(vars->ChipID, r2Now, r3Now, chipRec, (u32)(uintptr_t)battle, wordLow,
                                                   (u32)(uintptr_t)vars, wrote.r8, wrote.r9, wrote.r11, wrote.r12);

    /* r6 and r7 are returned as they were on entry. */
    UseChipResult out;
    out.result = fin.r4->unk_0B;
    out.r6 = entryR6;
    out.r7 = attackVars;
    UseChipResult closed_result = out;
    R4 = kept_r4;
    R7 = kept_r7;
    return closed_result;
}

/* useChipRelated_80127C0 (0x080127C0): thin adapter. */
Next useChipRelated_80127C0(void) {
    u32 entryR4 = R4;
    UseChipResult out =
        use_chip_related(R0, entryR4, G(BattleObject, R5), G(AIAttackVars, R7), R8, R9, R11, R12, R6, R4);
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
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080128FC: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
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
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8012910 | 1u;
        CALL_LEAF(object_getPanelDataOffset, 0x8012910);
        SYNC_CHECK(0x8012910, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x8012910);
    }
    /* 08012910: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08012950;
    }
    /* 08012912: beq loc_8012950 */
    /* 08012914: ldrb r1, [r0,#2] */
    r1 = LD8(r0 + 2);
    /* 08012916: cmp r1, #6 */
    nz = SUBS(r1, 6);
    /* 08012918: bne loc_8012998 */
    if (COND_NE) {
        TAIL(loc_8012998);
    }
    /* 0801291A: mov r1, #0x2c */
    r1 = 0x2C;
    /* 0801291C: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        R6 = r6;
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x8012920 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x8012920);
        SYNC_CHECK(0x8012920, R2, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8012920);
    }
    /* 08012920: cmp r0, #7 */
    if (r0 == 7) {
        goto L_08012928;
    }
    /* 08012922: beq loc_8012928 */
    /* 08012924: cmp r0, #0x13 */
    nz = SUBS(r0, 0x13);
    /* 08012926: bne loc_8012998 */
    if (COND_NE) {
        TAIL(loc_8012998);
    }
L_08012928:;
    /* 08012928: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 0801292A: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x801292E | 1u;
        CALL_LEAF(getChip8021DA8, 0x801292E);
        SYNC_CHECK(0x801292E, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x801292E);
    }
    /* 0801292E: ldrb r1, [r0,#9] */
    r1 = LD8(r0 + 9);
    /* 08012930: mov r2, #2 */
    r2 = 2;
    /* 08012932: tst r1, r2 */
    if ((r1 & r2) == 0) {
        TAIL(loc_8012998);
    }
    /* 08012934: beq loc_8012998 */
    /* 08012936: mov r2, #1 */
    r2 = 1;
    /* 08012938: tst r1, r2 */
    if ((r1 & r2) != 0) {
        TAIL(loc_8012998);
    }
    /* 0801293A: bne loc_8012998 */
    /* 0801293C: ldrb r1, [r0,#6] */
    r1 = LD8(r0 + 6);
    /* 0801293E: cmp r1, #3 */
    nz = SUBS(r1, 3);
    /* 08012940: bne loc_8012998 */
    if (COND_NE) {
        TAIL(loc_8012998);
    }
    /* 08012942: mov r0, r6 */
    r0 = r6;
    /* 08012944: mov r1, r7 */
    r1 = r7;
    /* 08012946: mov r2, #2 */
    r2 = 2;
    /* 08012948: bl object_setPanelType */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5, R6) LR = (u32)0x801294C | 1u;
        CALL_LEAF(object_setPanelType, 0x801294C);
        SYNC_CHECK(0x801294C, R5, R6);
        lr = LR;
        RET_ASSERT(0x801294C);
    }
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

/* Shared tail (the original's loc_8012998): no combo this time.
 * Returns 0 in r0. r1, r2 and r3 are passed through unchanged. */
static ComboResult combo_not_matched(u32 r1, u32 r2, u32 r3) {
    ComboResult res = {0, r1, r2, r3};
    return res;
}

/* Key-combo buffer at 'buffer':
 *   [0]    state: 0 = idle/recording, nonzero = done or waiting for reset
 *   [1]    ring index of the next key slot (0..2)
 *   [2]    frame counter since the last key; the buffer resets after 12 frames
 *   [4..8] three 16-bit key-state words, OR-ed together to test for the combo
 * 'key' is the key value to record; 'r2_in' is the r2 the original keeps on paths that do not set it. */
ComboResult check_key_combo_buffer(Rec_check_key_combo_buffer_buffer *buffer, u32 key, u32 r2_in) {
    /* Already finished or reset pending: report no combo. */
    u32 state = buffer->unk_00_u8;
    if (state != 0) {
        return combo_not_matched(key, r2_in, state);
    }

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
    if (next_slot >= 3) {
        next_slot = 0;
    }
    buffer->unk_01 = next_slot;
    buffer[slot + 2].unk_00 = key;

    /* Check whether the combo bits (0x22) are all held. */
    u32 held = buffer[2].unk_00 | buffer[3].unk_00 | buffer[4].unk_00;
    u32 combo = held & 0x22;
    if (combo != 0x22) {
        return combo_not_matched(combo, 0x22, next_slot);
    }

    /* Combo completed: mark the buffer as done and report success in r0. */
    buffer->unk_00_u8 = 1;
    ComboResult matched = {1, 0x22, 0x22, 1};
    return matched;
}

/* battle_checkKeyComboBuffer(r0 = buffer, r1 = key) -> r0..r3 */
Next battle_checkKeyComboBuffer(void) {
    ComboResult res = check_key_combo_buffer(G(Rec_check_key_combo_buffer_buffer, R0), R1, R2);
    R0 = res.matched;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* Entry at loc_8012998: returns 0 with r1..r3 as they are. */
Next loc_8012998(void) {
    ComboResult res = combo_not_matched(R1, R2, R3);
    R0 = res.matched;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── battle_clearSixteenByteBlock_801299C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    return zero_fill_by_word(dest, size);
}

/* Size in bytes of the block this function clears. */
enum { CLEARED_BLOCK_SIZE = 0x10 };

/* Zero the 16-byte block at dest. */
void clear_16_byte_block(u32 dest) {
    return call_ZeroFillByWord(dest, CLEARED_BLOCK_SIZE);
}

/* battle_clearSixteenByteBlock_801299C(r0 = block address); r1-r3, C and V are left as ZeroFillByWord leaves them */
Next battle_clearSixteenByteBlock_801299C(void) {
    clear_16_byte_block(R0);
    R1 = CLEARED_BLOCK_SIZE;
    RETURN_TO_CALLER();
}

/* ── chip_copyDataFieldsToR7Block_80129A6 ── */
/*
 * chip_copyDataFieldsToR7Block_80129A6: Proposed name: chip_unpackDataRecord_80129A6. Looks up a chip's database record by chip ID and
 * copies several of its fields into a small local struct, returning one field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080129A6-080129F4 THUMB, bn6f asm00_2.s:9500). Contract: inputs r0 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80129A6_typed) */
static Next L_chip_copyDataFieldsToR7Block_80129A6(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r7 = R7, lr = LR;
    /* 080129A6: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 080129A8: strh r0, [r7,#0x14] */
    ST16(r7 + 0x14, r0);
    /* 080129AA: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    {
        SYNC_SNAP(R3, R7) LR = (u32)0x80129AE | 1u;
        CALL_LEAF(getChip8021DA8, 0x80129AE);
        SYNC_CHECK(0x80129AE, R3, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80129AE);
    }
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
    {
        u32 a = SP;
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
    run(L_chip_copyDataFieldsToR7Block_80129A6);
    LR = return_address;
}

/*
 * chip_copyDataFieldsToR7Block_80129A6(r0 = a0, r7 = a7) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next chip_copyDataFieldsToR7Block_80129A6(void) {
    sub_80129A6_typed(R0, R7);
    return DONE;
}

/* ── battle_pickRandomFilteredPanelByObjByte16_80129F4 ── */
/*
 * battle_pickRandomFilteredPanelByObjByte16_80129F4: Proposed name: battleObject_pickRandomFilteredPanel_80129F4. Picks one random battle panel that
 * matches a filter chosen from the object's type byte and returns its row and column packed in a byte.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080129F4-08012A38 THUMB, bn6f asm00_2.s:9538). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80129F4_typed) */
static Next L_battle_pickRandomFilteredPanelByObjByte16_80129F4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR;
    /* 080129F4: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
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
    {
        R2 = r2;
        R3 = r3;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x8012A0A | 1u;
        CALL_LEAF(object_getPanelsFiltered, 0x8012A0A);
        SYNC_CHECK(0x8012A0A, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8012A0A);
    }
    /* 08012A0A: mov r7, r0 */
    {
        u32 a = r0, b = 0;
        r7 = a + b;
        if ((u32)(a + b) == 0) {
            goto L_08012A20;
        }
    }
    /* 08012A0C: beq loc_8012A20 */
    /* 08012A0E: bl GetPositiveSignedRNG */
    {
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x8012A12 | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x8012A12);
        SYNC_CHECK(0x8012A12, R5);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8012A12);
    }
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
    {
        u32 a = SP;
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
    run(L_battle_pickRandomFilteredPanelByObjByte16_80129F4);
    LR = return_address;
}

/*
 * battle_pickRandomFilteredPanelByObjByte16_80129F4(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_pickRandomFilteredPanelByObjByte16_80129F4(void) {
    sub_80129F4_typed(R5);
    return DONE;
}

/* ── battle_aiClassifyChipCategory_8012A38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_classify_chip_category_chipData *call_getChip8021DA8_battle_aiClassifyChipCategory_8012A38(
    u32 which_chip) {
    return G(Rec_classify_chip_category_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

BattleEmotion forward_battle_emotion(u32 alliance);
typedef struct {
    u32 emotion;
    u32 mood;
} call_callPossiblyGetBattleEmotion_8015B54_result_battle_aiClassifyChipCategory_8012A38;
/* generated wrapper: callPossiblyGetBattleEmotion_8015B54 calls its typed function forward_battle_emotion directly (C values, no guest registers) */
static inline call_callPossiblyGetBattleEmotion_8015B54_result_battle_aiClassifyChipCategory_8012A38
call_callPossiblyGetBattleEmotion_8015B54_battle_aiClassifyChipCategory_8012A38(u32 alliance) {
    BattleEmotion result = forward_battle_emotion(alliance);
    return (call_callPossiblyGetBattleEmotion_8015B54_result_battle_aiClassifyChipCategory_8012A38){result.emotion,
                                                                                                    result.mood};
}

typedef struct {
    u32 r0, r2, r6;
} call_sub_8012AFA_result;
/* register form: generated wrapper: battle_isPowerAttackChipArmed_8012AFA has no typed C interface yet */
static inline call_sub_8012AFA_result call_sub_8012AFA(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_isPowerAttackChipArmed_8012AFA);
    return (call_sub_8012AFA_result){R0, R2, R6};
}

typedef struct {
    u32 r0, r2, r6;
} call_battle_chipMatchesHpFullRestoreAiBranch_8012B4E_result;
/* register form: generated wrapper: battle_chipMatchesHpFullRestoreAiBranch_8012B4E has no typed C interface yet */
static inline call_battle_chipMatchesHpFullRestoreAiBranch_8012B4E_result
call_battle_chipMatchesHpFullRestoreAiBranch_8012B4E(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_chipMatchesHpFullRestoreAiBranch_8012B4E);
    return (call_battle_chipMatchesHpFullRestoreAiBranch_8012B4E_result){R0, R2, R6};
}

typedef struct {
    u32 r0, r2, r6;
} call_ai_decidePowerAttack_8012BA2_result;
/* register form: generated wrapper: ai_decidePowerAttack_8012BA2 has no typed C interface yet */
static inline call_ai_decidePowerAttack_8012BA2_result call_ai_decidePowerAttack_8012BA2(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(ai_decidePowerAttack_8012BA2);
    return (call_ai_decidePowerAttack_8012BA2_result){R0, R2, R6};
}

typedef struct {
    u32 r0, r2, r6;
} call_battle_isChipSpecialDarkInvisQualifying_8012ABC_result;
/* register form: generated wrapper: battle_isChipSpecialDarkInvisQualifying_8012ABC has no typed C interface yet */
static inline call_battle_isChipSpecialDarkInvisQualifying_8012ABC_result
call_battle_isChipSpecialDarkInvisQualifying_8012ABC(u32 r0, BattleObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_isChipSpecialDarkInvisQualifying_8012ABC);
    return (call_battle_isChipSpecialDarkInvisQualifying_8012ABC_result){R0, R2, R6};
}

/* Byte 9 of ChipData holds flags; this bit marks a chip the AI may categorize. */
#define CHIP_FLAG_AI_CLASSIFIABLE 0x02
/* Set in the returned flags word when the chip got a category. */
#define AI_CHIP_CATEGORIZED 0x8000

/* Emotion values from callPossiblyGetBattleEmotion_8015B54 */
#define EMOTION_FULL_SYNCHRO 2
#define EMOTION_ANGRY        3

/* AI chip categories */
enum {
    AI_CHIP_CAT_NONE = 0,
    AI_CHIP_CAT_FULL_SYNCHRO = 1,
    AI_CHIP_CAT_ANGRY = 2,
    AI_CHIP_CAT_SPECIAL = 4,
    AI_CHIP_CAT_POWER = 6,
};

/* Classify a chip for the battle AI. If the chip's data marks it as
 * classifiable, the owner's emotion and several chip checks pick a category;
 * when one matches, bit 0x8000 is set in the flags word. */
ChipCategoryResult classify_chip_category(BattleObject *battleObject, u32 chipId, u32 flags, u32 extra) {
    ChipCategoryResult res = {flags, AI_CHIP_CAT_NONE, 0};
    Rec_classify_chip_category_chipData *chipData = call_getChip8021DA8_battle_aiClassifyChipCategory_8012A38(chipId);

    if ((chipData->unk_09 & CHIP_FLAG_AI_CLASSIFIABLE) == 0) {
        res.r2 = CHIP_FLAG_AI_CLASSIFIABLE; /* original leaves the mask in r2 */
        return res;
    }

    call_callPossiblyGetBattleEmotion_8015B54_result_battle_aiClassifyChipCategory_8012A38 emo =
        call_callPossiblyGetBattleEmotion_8015B54_battle_aiClassifyChipCategory_8012A38(battleObject->Alliance);
    res.r2 = emo.mood;

    if (emo.emotion == EMOTION_FULL_SYNCHRO) {
        res.category = AI_CHIP_CAT_FULL_SYNCHRO;
    } else if (emo.emotion == EMOTION_ANGRY) {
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
                    if (d.r0 == 0) {
                        return res; /* no category: flags unchanged */
                    }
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

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_special_dark_invis_qualifies_chip_data *
call_getChip8021DA8_battle_isChipSpecialDarkInvisQualifying_8012ABC(u32 which_chip) {
    return G(Rec_chip_special_dark_invis_qualifies_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

enum {
    EXCLUDED_BATTLE_MODE = 1,
    NAVI_STAT_FORM_OFFSET = 0x2C, /* NaviStats byte checked for the object's side */
    QUALIFYING_FORM_FIRST = 0x17,
    QUALIFYING_FORM_LAST = 0x18,
    CHIP_FLAG_EXCLUDING = 1,                                                /* must be clear in the chip's flags */
    CHIP_FLAG_REQUIRED_battle_isChipSpecialDarkInvisQualifying_8012ABC = 2, /* must be set in the chip's flags */
    QUALIFYING_CHIP_BYTE_06 = 0x0A
};

#define TESTED_FLAG_VALID 0xFFFFFFFFu

/* Battle-only check for the Dark Invis chip special. The chip at chip_index qualifies when the
 * battle mode is not 1, the side's NaviStats form byte is 0x17 or 0x18, and the chip's flags have
 * the required bit set and the excluding bit clear, with the chip data byte at +6 equal to 0x0A.
 *
 * The result holds, in order: whether it qualifies, the last chip flag bit tested, and a mask that
 * is all ones only when a flag bit was tested (zero on the early returns). */
ChipQualifyResult chip_special_dark_invis_qualifies(u32 chip_index, BattleObject *battle_object) {
    if (call_GetBattleMode_battle_isChipSpecialDarkInvisQualifying_8012ABC() == EXCLUDED_BATTLE_MODE) {
        return (ChipQualifyResult){0, 0, 0};
    }

    s32 form = get_alliance_navi_stats_byte(battle_object, NAVI_STAT_FORM_OFFSET);
    if (form < QUALIFYING_FORM_FIRST || form > QUALIFYING_FORM_LAST) {
        return (ChipQualifyResult){0, 0, 0};
    }

    Rec_chip_special_dark_invis_qualifies_chip_data *chip_data =
        call_getChip8021DA8_battle_isChipSpecialDarkInvisQualifying_8012ABC(chip_index);
    u32 chip_flags = chip_data->unk_09;

    if ((chip_flags & CHIP_FLAG_REQUIRED_battle_isChipSpecialDarkInvisQualifying_8012ABC) == 0) {
        return (ChipQualifyResult){0, CHIP_FLAG_REQUIRED_battle_isChipSpecialDarkInvisQualifying_8012ABC,
                                   TESTED_FLAG_VALID};
    }

    bool qualifies = (chip_flags & CHIP_FLAG_EXCLUDING) == 0 && chip_data->unk_06 == QUALIFYING_CHIP_BYTE_06;
    return (ChipQualifyResult){qualifies, CHIP_FLAG_EXCLUDING, TESTED_FLAG_VALID};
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
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
static bool pwr_atk_chip_ready_inner(u32 battle_object, u32 force_armed, BattleObject *owner_object) {
    u32 navi = navi_stats_byte(battle_object, NAVI_STAT_NAVI);
    if (navi != 7) {
        u32 form = navi_stats_byte(navi, NAVI_STAT_FORM); /* fed the first byte, like the original */
        if (form != 7 && form != 0x13) {                  /* the two qualifying navi/form ids */
            return false;
        }
    }

    u32 chip = get_chip_data(battle_object);
    u8 traits = LD8(chip + 9); /* trait bits of the chip */
    tst_mask_in_r2(0x02);
    if (!(traits & 0x02)) { /* trait bit 1 must be set ... */
        return false;
    }
    tst_mask_in_r2(0x01);
    if (traits & 0x01) { /* ... and trait bit 0 must be clear */
        return false;
    }
    if (LD8(chip + 4) != 4) { /* only chip kind 4 qualifies */
        return false;
    }

    if (force_armed != 0) {
        return true;
    }

    /* otherwise the power attack has to be armed on the owner's AI data */
    AIData *ai_data = owner_object->AIDataPtr;
    if (ai_data->PwrAtkState != 2) {
        return false;
    }
    return ai_data->PwrAtkButton == 1;
}

/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
bool pwr_atk_chip_ready(u32 battle_object, u32 force_armed, BattleObject *owner_object) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = (u32)(uintptr_t)owner_object;
    bool closed_result = pwr_atk_chip_ready_inner(battle_object, force_armed, owner_object);
    R5 = kept_r5;
    return closed_result;
}

/* battle_isPowerAttackChipArmed_8012AFA(r0 = battle object, r1 = force-armed flag, r5 = object owning the AI data) -> r0
 * (r2's trait-test mask is written inside via tst_mask_in_r2; r6/r7 are left alone) */
Next battle_isPowerAttackChipArmed_8012AFA(void) {
    R0 = pwr_atk_chip_ready(R0, R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_chipMatchesHpFullRestoreAiBranch_8012B4E ── */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_matches_hp_full_restore_ai_branch_chip *
call_getChip8021DA8_battle_chipMatchesHpFullRestoreAiBranch_8012B4E(u32 which_chip) {
    return G(Rec_chip_matches_hp_full_restore_ai_branch_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

enum {
    FIRST_GATE_STAT_OFFSET = 0x29,    /* NaviStats byte checked first */
    SECOND_GATE_STAT_OFFSET = 0x2C,   /* NaviStats byte checked if the first does not pass */
    GATE_STAT_PASS = 6,               /* passes in either byte */
    SECOND_GATE_STAT_ALT_PASS = 0x12, /* also passes in the second byte */

    CHIP_FLAG_REQUIRED = 2, /* chip data flag that must be set */
    CHIP_FLAG_EXCLUDED = 1, /* chip data flag that must be clear */
    CHIP_KIND_HP_FULL_RESTORE = 2,

    AI_POWER_ATTACK_STATE_CHARGED = 2,
    AI_POWER_ATTACK_BUTTON_REQUIRED = 1
};

/* Decide whether the chip chip_id qualifies for the HP-full-restore AI branch.
 * battle_object is the acting battle object; a non-zero skip_ai_state_check
 * counts as a match without testing the AI's power-attack state.
 * The result holds whether it matched, the last chip flag mask tested (the
 * entry value if the navi stats ruled the chip out first) and the
 * passed-through value. */
ChipFullRestoreAiResult chip_matches_hp_full_restore_ai_branch(u32 chip_id, u32 skip_ai_state_check,
                                                               BattleObject *battle_object, u32 entry_flag_mask,
                                                               u32 passthrough) {

    /* The branch only applies for certain values of two navi stats bytes. */
    u8 stat = get_alliance_navi_stats_byte(battle_object, FIRST_GATE_STAT_OFFSET);
    if (stat != GATE_STAT_PASS) {
        stat = get_alliance_navi_stats_byte(battle_object, SECOND_GATE_STAT_OFFSET);
        if (stat != GATE_STAT_PASS && stat != SECOND_GATE_STAT_ALT_PASS) {
            return (ChipFullRestoreAiResult){false, entry_flag_mask, passthrough};
        }
    }

    /* The chip itself must have the right flag pair and kind. */
    Rec_chip_matches_hp_full_restore_ai_branch_chip *chip =
        call_getChip8021DA8_battle_chipMatchesHpFullRestoreAiBranch_8012B4E(chip_id);
    u8 chip_flags = chip->unk_09;
    if ((chip_flags & CHIP_FLAG_REQUIRED) == 0) {
        return (ChipFullRestoreAiResult){false, CHIP_FLAG_REQUIRED, passthrough};
    }
    if ((chip_flags & CHIP_FLAG_EXCLUDED) != 0) {
        return (ChipFullRestoreAiResult){false, CHIP_FLAG_EXCLUDED, passthrough};
    }
    if (chip->unk_04 != CHIP_KIND_HP_FULL_RESTORE) {
        return (ChipFullRestoreAiResult){false, CHIP_FLAG_EXCLUDED, passthrough};
    }

    if (skip_ai_state_check != 0) {
        return (ChipFullRestoreAiResult){true, CHIP_FLAG_EXCLUDED, passthrough};
    }

    /* Otherwise match only while the AI is holding a charged power attack
     * on the required button. */
    AIData *ai = battle_object->AIDataPtr;
    bool matches =
        ai->PwrAtkState == AI_POWER_ATTACK_STATE_CHARGED && ai->PwrAtkButton == AI_POWER_ATTACK_BUTTON_REQUIRED;
    return (ChipFullRestoreAiResult){matches, CHIP_FLAG_EXCLUDED, passthrough};
}

Next battle_chipMatchesHpFullRestoreAiBranch_8012B4E(void) {
    ChipFullRestoreAiResult out = chip_matches_hp_full_restore_ai_branch(R0, R1, G(BattleObject, R5), R2, R6);
    R0 = out.matches;
    R2 = out.last_flag_mask;
    R6 = out.r6;
    RETURN_TO_CALLER();
}
