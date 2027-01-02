/*
 * battle/actor_dispatch.c
 * Chip parameters and base data of actors, and the calls that pick a handler by actor type and AI number.
 * The entry of battle object type 1 number 0: the actor of every enemy, navi and player. It stands in front of
 * the Colonel chip and does not belong to it.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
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
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
ChipBonus_battle_chipElementWeaknessBonus_800EF34 chip_element_weakness_bonus(u32 chip, u32 style_arg,
                                                                              BattleObject *battle_object);

enum {
    STATE_INFO_ACTOR_PLAYER = 2, /* the actor type that draws its chips from a battle hand */
    STATE_INFO_HAND_SLOTS = 6,   /* chips in a battle hand */
    STATE_INFO_HIGH_BYTE_SHIFT = 8
};

/* One side's battle hand: layout as this function uses it (parallel arrays indexed by the cursor). */
typedef struct {
    u8 Cursor;
    u8 pad_01[1];
    u16 ChipIds[STATE_INFO_HAND_SLOTS];
    u16 unk_0E[STATE_INFO_HAND_SLOTS];
    u16 AttackPowers[STATE_INFO_HAND_SLOTS];
    u16 AttackBoosts[STATE_INFO_HAND_SLOTS];
    u8 pad_32[0xC];
    u8 unk_3E[STATE_INFO_HAND_SLOTS];
    u8 unk_44[STATE_INFO_HAND_SLOTS];
} StateInfoHand;

/* The chip a battle object would use next. A player reports the chip at the cursor of its battle hand, with
 * the element bonus (style_arg goes to the bonus calculation) added to its attack; any other object reports the
 * chip it holds, and keeps unchanged_chip_word. */
BattleObjectStateInfo battle_object_state_info(BattleObject *object, u32 style_arg, u32 unchanged_chip_word) {
    if (unpack_ver_actor_type_and_ai_index(object->NameID).actor_type != STATE_INFO_ACTOR_PLAYER) {
        return (BattleObjectStateInfo){
            .chip_id = object->Chip, .bonus_kind_or_chips_held = object->ChipsHeld, .chip_word = unchanged_chip_word};
    }

    const StateInfoHand *hand =
        (const StateInfoHand *)get_battle_hand_addr_getBattleHandAddr_8010018(object->Alliance).entry_address;
    u32 cursor = hand->Cursor;
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 bonus =
        chip_element_weakness_bonus(hand->ChipIds[cursor], style_arg, object);

    return (BattleObjectStateInfo){
        .chip_id = hand->ChipIds[cursor],
        .chip_stat = hand->unk_0E[cursor],
        .attack_total = hand->AttackPowers[cursor] + bonus.damage + hand->AttackBoosts[cursor],
        .bonus_kind_or_chips_held = bonus.kind,
        .chip_word = (hand->unk_3E[cursor] << STATE_INFO_HIGH_BYTE_SHIFT) + hand->unk_44[cursor],
    };
}

/* getBattleObjectStateInfo_800EDD0(r0 = object, r1 = style argument, r4) -> r0 to r4 */
Next getBattleObjectStateInfo_800EDD0(void) {
    BattleObjectStateInfo info = battle_object_state_info(G(BattleObject, R0), R1, R4);
    R0 = info.chip_id;
    R1 = info.chip_stat;
    R2 = info.attack_total;
    R3 = info.bonus_kind_or_chips_held;
    R4 = info.chip_word;
    RETURN_TO_CALLER();
}

/* ── battle_getEnemyChipAttackParams ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
/* generated wrapper: unpackVerActorTyAndAIIdx_800F29C calls its typed function unpack_ver_actor_type_and_ai_index directly (C values, no guest registers) */
static inline u32 call_unpackVerActorTyAndAIIdx_800F29C_battle_getEnemyChipAttackParams(u32 enemy_index) {
    return unpack_ver_actor_type_and_ai_index(enemy_index).actor_type;
}

EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
void apply_enemy_chip_deduction(BattleObject *battle_obj, AIData *enemy, u16 *text_archive);
ChipBonus_battle_chipElementWeaknessBonus_800EF34 chip_element_weakness_bonus(u32 chip, u32 style_arg,
                                                                              BattleObject *battle_object);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
ChipEffectResult dispatch_chip_effect(u32 which_chip, u32 alliance, u32 leftover);

enum {
    ACTOR_TYPE_AI_RECORD_CHIP = 2,  /* actor type whose chip comes from the per-alliance record */
    CHIP_FLAG_ADDS_FIRST_BONUS = 2, /* chip takes the record's first stored bonus */
    CHIP_FLAG_ADDS_SECOND_BONUS = 4 /* chip takes the record's second stored bonus */
};

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[9];
    u8 BonusFlags; /* 0x09 */
    u8 pad_0A[5];
    u8 PwrAtkState; /* 0x0F */
} ChipAttackData;

/* Result of battle_getEnemyChipAttackParams. */
typedef struct {
    u32 chipId;       /* the actor's chip, or the record's chip on the attack path */
    u32 effectResult; /* value returned by the chip effect dispatcher */
    u32 bonusDamage;  /* weakness bonus plus the stored bonuses taken from the record */
    u32 weakBonus;    /* which weakness bonus applied; the actor's chips-held count when not an attack */
    u32 chipWord;     /* 0 on the attack path, otherwise the value passed in */
} EnemyChipAttackParams;

/* Gathers the chip attack parameters for an enemy actor. */
static EnemyChipAttackParams enemy_chip_attack_params(BattleObject *actor, u32 chipWord, AIAttackVars *attackVars,
                                                      u16 *deductionText) {
    EnemyChipAttackParams out;

    u32 actorType = call_unpackVerActorTyAndAIIdx_800F29C_battle_getEnemyChipAttackParams(actor->NameID);

    if (actorType != ACTOR_TYPE_AI_RECORD_CHIP) {
        /* Not an enemy chip attack: report the actor's own chip and chips held. */
        out.chipId = actor->Chip;
        out.effectResult = 0;
        out.bonusDamage = 0;
        out.weakBonus = actor->ChipsHeld;
        out.chipWord = chipWord;
        return out;
    }

    /* Attack path: find the record for this actor's alliance and apply the enemy deduction. */
    BattleAllianceEntry *slot = entry_slot_address(actor->Alliance, (u8 *)&unk_2036120).sum;
    Rec_enemy_chip_attack_params_entry *entry = (Rec_enemy_chip_attack_params_entry *)slot;

    apply_enemy_chip_deduction(actor, (AIData *)slot, deductionText);

    /* Element weakness bonus for the record's chip. */
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 weakness = chip_element_weakness_bonus(entry->unk_34, 0, actor);

    /* Store the chip's power attack state into the AI attack variables. */
    const ChipAttackData *chipData = (const ChipAttackData *)chip_data_ptr_getChip8021DA8(entry->unk_34).addr;
    attackVars->PwrAtkState = chipData->PwrAtkState;

    /* Run the chip's effect for the actor's alliance. The dispatcher's scratch value is not used here. */
    u32 effectResult = dispatch_chip_effect(entry->unk_34, actor->Alliance, 0).value;

    /* Add the stored bonuses selected by the chip's flag byte, and clear them. */
    u32 bonus = weakness.damage;
    const ChipAttackData *bonusData = (const ChipAttackData *)chip_data_ptr_getChip8021DA8(entry->unk_34).addr;
    u8 bonusFlags = bonusData->BonusFlags;
    if (bonusFlags & CHIP_FLAG_ADDS_FIRST_BONUS) {
        bonus += entry->unk_36;
        entry->unk_36 = 0;
    }
    if (bonusFlags & CHIP_FLAG_ADDS_SECOND_BONUS) {
        bonus += entry->unk_38;
        entry->unk_38 = 0;
    }

    out.chipId = entry->unk_34;
    out.effectResult = effectResult;
    out.bonusDamage = bonus;
    out.weakBonus = weakness.kind;
    out.chipWord = 0;
    return out;
}

/* battle_getEnemyChipAttackParams: 0800EE26-0800EE98 THUMB, bn6f asm00_2.s:114
 * inputs: r0 (actor), r4, r7 (AI attack vars); r5-r7 are written back as they were on entry */
Next battle_getEnemyChipAttackParams(void) {
    u32 savedR5 = R5, savedR6 = R6, savedR7 = R7;
    EnemyChipAttackParams p =
        enemy_chip_attack_params(G(BattleObject, R0), R4, G(AIAttackVars, R7), G(u16, A_TextScript86F0374));
    (R0 = p.chipId, R1 = p.effectResult, R2 = p.bonusDamage, R3 = p.weakBonus, R4 = p.chipWord);
    (R5 = savedR5, R6 = savedR6, R7 = savedR7);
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
void apply_enemy_chip_deduction(BattleObject *battle_obj, AIData *enemy, u16 *text_archive) {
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
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
ChipBonus_battle_chipElementWeaknessBonus_800EF34 chip_element_weakness_bonus(u32 chip, u32 style_arg,
                                                                              BattleObject *battle_object);
ChipEffectResult dispatch_chip_effect(u32 which_chip, u32 alliance, u32 leftover);

enum { ACTOR_TYPE_WITH_CHIP_EFFECTS = 2, NO_STYLE_ARGUMENT = 0, UNUSED_EFFECT_LEFTOVER = 0 };

/* Apply the element weakness bonus to a chip, then run its chip effects.
 * Reports the chip ID, the chip's value, and the bonus damage and element. */
static ActorChipInfo evaluate_actor_chip(u32 chipId, BattleObject *object) {
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 bonus =
        chip_element_weakness_bonus(chipId, NO_STYLE_ARGUMENT, object);
    /* the dispatcher's leftover scratch value is not part of this function's result */
    ChipEffectResult effect = dispatch_chip_effect(chipId, object->Alliance, UNUSED_EFFECT_LEFTOVER);
    ActorChipInfo info = {chipId, effect.value, bonus.damage, bonus.kind};

    /* carry and overflow end up clear (0 compared with 1); negative/zero follow the chip ID */
    info.cmpLeft = 0;
    info.cmpRight = 1;
    info.nzValue = chipId;
    return info;
}

/* Get the chip data for a battle object.
 * Actors of type 2 evaluate the requested chip; all others just report the chip they are holding. */
ActorChipInfo get_actor_chip_info(u32 chipId, BattleObject *object) {
    u32 actorType = unpack_ver_actor_type_and_ai_index(object->NameID).actor_type;

    if (actorType == ACTOR_TYPE_WITH_CHIP_EFFECTS) {
        return evaluate_actor_chip(chipId, object);
    }

    /* held chip, no chip value, no bonus damage, number of chips held */
    ActorChipInfo info = {object->Chip, 0, 0, object->ChipsHeld};

    /* carry and overflow come from the actor type check; the zero flag is set */
    info.cmpLeft = actorType;
    info.cmpRight = ACTOR_TYPE_WITH_CHIP_EFFECTS;
    info.nzValue = 0;
    return info;
}

/* battle_getChipUseParams_800EF02(r0 = chip ID, r5 = battle object) -> r0, r1, r2 */
Next battle_getChipUseParams_800EF02(void) {
    u32 object = R5, saved_r6 = R6;
    ActorChipInfo info = get_actor_chip_info(R0, G(BattleObject, object));
    R0 = info.r0;
    R1 = info.r1;
    R2 = info.r2;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_chipElementWeaknessBonus_800EF34 ── */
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

AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
NaviStatBoost navi_cust_style_stat_boost(u32 chip_id, BattleObject *battle_object);

/* Navi stat bytes read by this function */
#define NAVI_STAT_STYLE_BOOST                                  0x29 /* nonzero: use the NaviCust style boost instead */
#define NAVI_STAT_FORM_battle_chipElementWeaknessBonus_800EF34 0x2C /* current cross / beast form */

/* Chip data fields */
#define CHIP_FLAG_EXCLUDES   0x01 /* set: the cross bonus does not apply */
#define CHIP_FLAG_HAS_DAMAGE 0x02

#define NO_CHIP 0xFFFF

enum {
    /* forms with a cross bonus: each cross and its beast version */
    BONUS_FORM_HEAT_CROSS = 1,
    BONUS_FORM_ELEC_CROSS = 2,
    BONUS_FORM_SLASH_CROSS = 3,
    BONUS_FORM_ERASE_CROSS = 4,
    BONUS_FORM_TENGU_CROSS = 8,
    BONUS_FORM_GROUND_CROSS = 9,
    BONUS_FORM_HEAT_BEAST = 13,
    BONUS_FORM_ELEC_BEAST = 14,
    BONUS_FORM_SLASH_BEAST = 15,
    BONUS_FORM_ERASE_BEAST = 16,
    BONUS_FORM_TENGU_BEAST = 20,
    BONUS_FORM_GROUND_BEAST = 21,

    /* range of forms that get the beast bonus */
    BONUS_FORM_FIRST_BEAST = 11,
    BONUS_FORM_LAST_BEAST = 22,

    /* chip elements */
    BONUS_ELEMENT_FIRE = 0,
    BONUS_ELEMENT_ELEC = 2,
    BONUS_ELEMENT_SWORD = 5,
    BONUS_ELEMENT_CURSOR = 6,
    BONUS_ELEMENT_WIND = 8,
    BONUS_ELEMENT_BREAK = 9,
    BONUS_ELEMENT_NONE = 10,

    /* extra damage */
    HEAT_BONUS_DAMAGE = 50,
    ELEC_BONUS_DAMAGE = 50,
    SLASH_BONUS_DAMAGE = 50,
    TENGU_BONUS_DAMAGE = 10,
    ERASE_BONUS_DAMAGE = 30,
    GROUND_BONUS_DAMAGE = 10,
    BEAST_BONUS_DAMAGE = 30,

    /* bonus kind reported with the damage */
    HEAT_BONUS_KIND = 2,
    ELEC_BONUS_KIND = 6,
    SLASH_BONUS_KIND = 6,
    TENGU_BONUS_KIND = 7,
    ERASE_BONUS_KIND = 8,
    GROUND_BONUS_KIND = 8,
    BEAST_BONUS_KIND = 9,

    BATTLE_MODE_WITHOUT_BEAST_BONUS = 1
};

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
    u32 form = read_alliance_navi_stat(battle_object, NAVI_STAT_FORM_battle_chipElementWeaknessBonus_800EF34).value;
    u32 current_form;

    if (form == BONUS_FORM_HEAT_CROSS || form == BONUS_FORM_HEAT_BEAST) {
        if (chip_qualifies(chip, BONUS_ELEMENT_FIRE, CHIP_FLAG_EXCLUDES)) {
            bonus.damage = HEAT_BONUS_DAMAGE;
            bonus.kind = HEAT_BONUS_KIND;
            return bonus;
        }
    } else if (form == BONUS_FORM_ELEC_BEAST || form == BONUS_FORM_ELEC_CROSS) {
        if (chip_qualifies(chip, BONUS_ELEMENT_ELEC, CHIP_FLAG_EXCLUDES)) {
            bonus.damage = ELEC_BONUS_DAMAGE;
            bonus.kind = ELEC_BONUS_KIND;
            return bonus;
        }
    } else if (form == BONUS_FORM_SLASH_BEAST || form == BONUS_FORM_SLASH_CROSS) {
        if (chip_qualifies(chip, BONUS_ELEMENT_SWORD, CHIP_FLAG_EXCLUDES)) {
            bonus.damage = SLASH_BONUS_DAMAGE;
            bonus.kind = SLASH_BONUS_KIND;
            return bonus;
        }
    } else if (form == BONUS_FORM_TENGU_BEAST || form == BONUS_FORM_TENGU_CROSS) {
        if (chip_qualifies(chip, BONUS_ELEMENT_WIND, CHIP_FLAG_EXCLUDES)) {
            bonus.damage = TENGU_BONUS_DAMAGE;
            bonus.kind = TENGU_BONUS_KIND;
            return bonus;
        }
    } else if (form == BONUS_FORM_ERASE_BEAST || form == BONUS_FORM_ERASE_CROSS) {
        /* this cross has no excluded chips */
        if (chip_qualifies(chip, BONUS_ELEMENT_CURSOR, 0)) {
            bonus.damage = ERASE_BONUS_DAMAGE;
            bonus.kind = ERASE_BONUS_KIND;
            return bonus;
        }
    } else if (form == BONUS_FORM_GROUND_BEAST || form == BONUS_FORM_GROUND_CROSS) {
        if (chip_qualifies(chip, BONUS_ELEMENT_BREAK, CHIP_FLAG_EXCLUDES)) {
            bonus.damage = GROUND_BONUS_DAMAGE;
            bonus.kind = GROUND_BONUS_KIND;
            return bonus;
        }
    }

    /* no cross bonus: beast forms boost non-elemental chips, except in one battle mode */
    current_form = read_alliance_navi_stat(battle_object, NAVI_STAT_FORM_battle_chipElementWeaknessBonus_800EF34).value;
    if (current_form < BONUS_FORM_FIRST_BEAST || current_form > BONUS_FORM_LAST_BEAST) {
        return none;
    }
    if (!chip_qualifies(chip, BONUS_ELEMENT_NONE, CHIP_FLAG_EXCLUDES)) {
        return none;
    }
    if (call_GetBattleMode_battle_chipElementWeaknessBonus_800EF34() == BATTLE_MODE_WITHOUT_BEAST_BONUS) {
        return none;
    }

    bonus.damage = BEAST_BONUS_DAMAGE;
    bonus.kind = BEAST_BONUS_KIND;
    return bonus;
}

/* Extra damage for the chip being used, including the adjustment against barriers.
 * The style argument does not affect the result. */
ChipBonus_battle_chipElementWeaknessBonus_800EF34 chip_element_weakness_bonus(u32 chip, u32 style_arg,
                                                                              BattleObject *battle_object) {
    ChipBonus_battle_chipElementWeaknessBonus_800EF34 bonus = {0, 0};

    if (read_alliance_navi_stat(battle_object, NAVI_STAT_STYLE_BOOST).value != 0) {
        NaviStatBoost style = navi_cust_style_stat_boost(chip, battle_object);
        bonus.damage = style.boost;
        bonus.kind = style.stat_slot;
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
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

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
 * Returns the boost value and the granted stat slot (0 = none). */

enum {
    NO_CHIP_battle_getNaviCustStyleStatBoostFromChip_800F09E = 0xFFFF,
    NAVI_STAT_STYLE = 0x29, /* offset of the style byte in the navi stats */
    NO_TEAM = 0xFF,

    /* styles that have a chip pairing */
    STYLE_HEAT = 1,
    STYLE_ELEC = 2,
    STYLE_SLASH = 3,
    STYLE_ERASE = 4,
    STYLE_TENGU = 8,
    STYLE_GROUND = 9,
    STYLE_DUST = 10,

    /* chip elements the styles pair with */
    CHIP_ELEMENT_FIRE = 0,
    CHIP_ELEMENT_ELEC = 2,
    CHIP_ELEMENT_SWORD = 5,
    CHIP_ELEMENT_CURSOR = 6,
    CHIP_ELEMENT_WIND = 8,
    CHIP_ELEMENT_BREAK = 9,

    /* chip data flags */
    CHIP_FLAG_BLOCKS_BOOST = 1,
    CHIP_FLAG_BOOSTABLE = 2,

    /* stat slot granted by each style, in boost table row order */
    STAT_SLOT_HEAT = 0xC,
    STAT_SLOT_ELEC = 0xD,
    STAT_SLOT_SLASH = 0xE,
    STAT_SLOT_ERASE = 0xF,
    STAT_SLOT_TENGU = 0x10,
    STAT_SLOT_GROUND = 0x11,
    STAT_SLOT_DUST = 0x12,
    FIRST_STAT_SLOT = STAT_SLOT_HEAT,

    BOOST_TABLE_STRIDE = 0xF /* bytes per stat slot in the boost table */
};

/* Returns the stat slot a chip grants for this style, or 0 if the chip
 * does not qualify. */
static u32 stat_slot_for_style(u32 style, u32 chip_id) {
    u32 required_element;
    u32 slot;
    bool can_be_blocked = true; /* the blocking chip flag must be clear */
    Rec_stat_slot_for_alliance_chip *chip;
    u32 flags;

    switch (style) {
    case STYLE_HEAT:
        required_element = CHIP_ELEMENT_FIRE;
        slot = STAT_SLOT_HEAT;
        break;
    case STYLE_ELEC:
        required_element = CHIP_ELEMENT_ELEC;
        slot = STAT_SLOT_ELEC;
        break;
    case STYLE_SLASH:
        required_element = CHIP_ELEMENT_SWORD;
        slot = STAT_SLOT_SLASH;
        break;
    case STYLE_ERASE:
        required_element = CHIP_ELEMENT_CURSOR;
        slot = STAT_SLOT_ERASE;
        can_be_blocked = false;
        break;
    case STYLE_TENGU:
        required_element = CHIP_ELEMENT_WIND;
        slot = STAT_SLOT_TENGU;
        break;
    case STYLE_GROUND:
        required_element = CHIP_ELEMENT_BREAK;
        slot = STAT_SLOT_GROUND;
        break;
    case STYLE_DUST:
        required_element = CHIP_ELEMENT_BREAK;
        slot = STAT_SLOT_DUST;
        break;
    default:
        return 0;
    }

    chip = call_getChip8021DA8_battle_getNaviCustStyleStatBoostFromChip_800F09E(chip_id);
    flags = chip->unk_09;
    if ((flags & CHIP_FLAG_BOOSTABLE) == 0) {
        return 0;
    }
    if (chip->unk_06 != required_element) {
        return 0;
    }
    if (can_be_blocked && (flags & CHIP_FLAG_BLOCKS_BOOST) != 0) {
        return 0;
    }
    return slot;
}

NaviStatBoost navi_cust_style_stat_boost(u32 chip_id, BattleObject *battle_object) {
    NaviStatBoost out = {0, 0};
    u32 style;
    u32 slot;
    u32 team;

    if (chip_id == NO_CHIP_battle_getNaviCustStyleStatBoostFromChip_800F09E) {
        return out;
    }

    style = get_alliance_navi_stats_byte(battle_object, NAVI_STAT_STYLE);
    slot = stat_slot_for_style(style, chip_id);
    if (slot == 0) {
        return out;
    }

    out.stat_slot = slot;
    team = call_battle_getObjectAllianceTeam_800F49E(battle_object);
    if (team != NO_TEAM) {
        /* Boost table: one row per stat slot, indexed by team. */
        out.boost = byte_8021300[team + (slot - FIRST_STAT_SLOT) * BOOST_TABLE_STRIDE];
    }
    return out;
}

Next battle_getNaviCustStyleStatBoostFromChip_800F09E(void) {
    NaviStatBoost out = navi_cust_style_stat_boost(R0, G(BattleObject, R5));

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
    /* Animation copy value meaning "no animation pending / not yet applied" */
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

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
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
AIStepDeltaX computeAIStepForwardDeltaX(u32 pairIndex, BattleObject *object);
GaugeAnimResult set_gauge_anim_for_key(u32 param_a, u32 param_b, u32 key);
ArmRefreshResult refresh_tracked_arm_pos(BattleObject *object, u32 r1_in);

enum {
    GAUGE_STEP_PAIR_INDEX = 3 /* forward-step table pair that drives the gauge bar animation */
};

/* Refresh the object's sprite flip, then its arm: a player actor drives the custom gauge
 * bar with a forward-step delta, any other AI actor refreshes its tracked arm position.
 * An object without AI data only gets the flip.
 * The result carries the leftovers of the last routine run, which the entry point hands back:
 * for a player actor and an object without AI data they come from other routines than the members' names say. */
ArmRefreshResult refresh_flip_and_arm(BattleObject *object) {
    u32 facing = read_object_flip(object).flipped;
    SpriteFlipResult flip = set_sprite_flip_sprite_setFlip(facing, (uintptr_t)object);

    AIData *aiData = object->AIDataPtr;
    if (aiData == NULL) {
        return (ArmRefreshResult){flip.frame, flip.sprite};
    }

    u32 actorType = aiData->ActorType;
    if (actorType != ACTOR_TYPE_PLAYER) {
        return refresh_tracked_arm_pos(object, actorType);
    }

    AIStepDeltaX step = computeAIStepForwardDeltaX(GAUGE_STEP_PAIR_INDEX, object);
    /* the gauge panel index is the negated second value of the step pair */
    GaugeAnimResult gauge = set_gauge_anim_for_key(step.delta, 0u - step.pairSecond, (uintptr_t)object);
    return (ArmRefreshResult){gauge.panel_index_or_param_b, gauge.slots_left};
}

/* battleObject_refreshSpriteAndArm_800F2C6: refresh the object's sprite flip and arm. */
void refresh_sprite_and_arm(BattleObject *object) {
    refresh_flip_and_arm(object);
}

Next battleObject_refreshSpriteAndArm_800F2C6(void) {
    ArmRefreshResult result = refresh_flip_and_arm(G(BattleObject, R5));
    R1 = result.arm_y;
    R3 = result.table_offset;
    RETURN_TO_CALLER();
}

/* ── ai_followTargetObject_800F2F0 ── */
void turn_to_target_with_flip_and_arm_value(BattleObject *targetObj, BattleObject *obj, u32 *sameColumnDelta,
                                            u32 *sameColumn, u32 *flip_and_arm_value);

/* Turns the battle object that owns this AI's data block to face the target on its row.
 * selfObject is the battle object whose AI is running. arm_table_offset is set when the object had to turn. */
void follow_ai_battle_object(BattleObject *selfObject, u32 *arm_table_offset) {
    AIData *aiData = selfObject->AIDataPtr;
    BattleObject *ownerObject = aiData->BattleObjectPtr;

    u32 columnDelta, column;
    turn_to_target_with_flip_and_arm_value(ownerObject, selfObject, &columnDelta, &column, arm_table_offset);
}

Next ai_followTargetObject_800F2F0(void) {
    follow_ai_battle_object(G(BattleObject, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_faceTargetObject_800F2FC ── */
ArmRefreshResult refresh_flip_and_arm(BattleObject *object);

/* Turn an object to face a target object on the same row. If they share a panel column, nothing about
 * the object changes, and the zero column difference and the shared column are stored through the
 * out-pointers. Otherwise the sprite is flipped when the target is to the left, XORed with the object's
 * alliance, and the sprite is refreshed; the out-pointers are then not written, so whatever the refresh
 * left in those places stays.
 * flip_and_arm_value is set from the last refresh_flip_and_arm call; it stays as it is when there is none. */
void turn_to_target_with_flip_and_arm_value(BattleObject *targetObj, BattleObject *obj, u32 *sameColumnDelta,
                                            u32 *sameColumn, u32 *flip_and_arm_value) {
    u8 column = obj->PanelX;
    s32 columnDelta = targetObj->PanelX - column;

    if (columnDelta == 0) {
        *sameColumnDelta = 0;
        *sameColumn = column;
        return;
    }

    bool targetIsLeft = columnDelta < 0;
    obj->DirectionFlip = targetIsLeft ^ obj->Alliance;
    ArmRefreshResult refresh_result = refresh_flip_and_arm(obj);
    *flip_and_arm_value = refresh_result.table_offset;
    *sameColumnDelta = refresh_result.arm_y;
}

/* The same for callers that do not need flip_and_arm_value. */
void turn_to_target(BattleObject *targetObj, BattleObject *obj, u32 *sameColumnDelta, u32 *sameColumn) {
    u32 flip_and_arm_value = 0;
    turn_to_target_with_flip_and_arm_value(targetObj, obj, sameColumnDelta, sameColumn, &flip_and_arm_value);
}

/* Face the target, for callers that take no column values. */
void face_target(BattleObject *targetObj, BattleObject *obj) {
    u32 flip_and_arm_value = 0;
    u32 columnDelta;
    u32 column;

    turn_to_target_with_flip_and_arm_value(targetObj, obj, &columnDelta, &column, &flip_and_arm_value);
}

/* battleObject_faceTargetObject_800F2FC(r0 = target object, r5 = object) -> r1, r2, r3 */
Next battleObject_faceTargetObject_800F2FC(void) {
    turn_to_target_with_flip_and_arm_value(G(BattleObject, R0), G(BattleObject, R5), &R1, &R2, &R3);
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

/* battle_dispatchActorAIByTypeAndAIIdx_800F394(r4, r5, r7, r8, r10) -> r3, r5, r7, r8, r9, r10, r11, r12. r10 passes through unchanged. */
Next battle_dispatchActorAIByTypeAndAIIdx_800F394(void) {
    dispatch_actor_ai_by_type_and_ai_idx(R4, G(BattleObject, R5), R7, R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchAiHandler_800F3B0 ── */
AiDispatchResult run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 *actorTable,
                                                                             BattleObject *battleObject, u32 entry_r4,
                                                                             u32 entry_r7, u32 entry_r8);

/* Run this routine's AI handler for the battle object: the dispatcher picks one of the
 * three per-actor-type handler tables in off_800F3C0, then the entry for the object's
 * AI index. The AI data, AI state and collision data are handed through to the handler. */
void dispatch_actor_ai_handler(u32 aiData, BattleObject *battleObject, u32 aiState, u32 collisionData) {
    run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(off_800F3C0, battleObject, aiData, aiState,
                                                                collisionData);
}

/* battleObject_dispatchAiHandler_800F3B0(r4, r5 = battle object, r7, r8) -> r3-r12 as left by the handler */
Next battleObject_dispatchAiHandler_800F3B0(void) {
    dispatch_actor_ai_handler(R4, G(BattleObject, R5), R7, R8);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchActorAIHandlers ── */
AiDispatchResult run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(u32 *actorTable,
                                                                             BattleObject *battleObject, u32 entry_r4,
                                                                             u32 entry_r7, u32 entry_r8);

/* Run the handler that the object's kind has for the start of a hover or a jump. The last three parameters are for the
 * handler. */
void dispatch_actor_ai_handlers(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data) {
    run_ai_handler_indexByActorTypeAndAIIdxThenDispatch_800F420(actor_ai_tables, object, ai_data, attack_vars,
                                                                collision_data);
}

Next battle_dispatchActorAIHandlers(void) {
    dispatch_actor_ai_handlers(G(BattleObject, R5), R4, R7, R8);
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

/* ── t1_0x0_80B81EC ── */
void run_virus_object(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data);
void run_navi_object(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data);
void run_player_object(BattleObject *object, u32 ai_data, u32 reset_value, u32 attack_vars, u32 collision_data);

/* Indexes into off_80B8204 (the ROM words, in order: battleObject_dispatch_8108F50,
 * battle_object_updateByState_80F2330, playerObject_main_80EA460) */
enum { ACTOR_KIND_VIRUS = ACTOR_TYPE_VIRUS, ACTOR_KIND_NAVI = 1, ACTOR_KIND_PLAYER = ACTOR_TYPE_PLAYER };

/* One frame of a virus, a navi or the player. The values after the object are for the handlers of its kind when it starts. */
static void update_battle_actor(BattleObject *object, u32 reset_value, u32 attack_vars, u32 collision_data) {
    AIData *ai_data = object->AIDataPtr;
    switch (ai_data->ActorType) {
    case ACTOR_KIND_VIRUS:
        run_virus_object(object, (uintptr_t)ai_data, attack_vars, collision_data);
        break;
    case ACTOR_KIND_NAVI:
        run_navi_object(object, (uintptr_t)ai_data, attack_vars, collision_data);
        break;
    case ACTOR_KIND_PLAYER:
        run_player_object(object, (uintptr_t)ai_data, reset_value, attack_vars, collision_data);
        break;
    }
}

Next t1_0x0_80B81EC(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    update_battle_actor(G(BattleObject, object), saved_r6, saved_r7, R8);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}
