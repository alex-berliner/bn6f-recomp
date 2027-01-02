/*
 * battle/chip_effects.c
 * The dispatcher of special chip effects with its handlers, and the spawn tables for linked objects.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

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
u32 is_battle_flag_0x40_set(void);
EntrySlotAddr entry_slot_address(u32 index, u8 *table_base);
u16 getCustGauge(void);

#define LEVEL_FULL 0x80u /* gauge level at which the gauge is full */

enum {
    ENTRY_GAUGE_BONUS = 0x1500, /* added to the per-alliance entry's gauge value */
    FULL_GAUGE_VALUE = 10,      /* ramp value once the gauge is full */

    LOW_END_LEVEL = 0x40, /* last level of the low segment */
    LOW_RISE = 0x16,
    LOW_SPAN = 0x40,
    LOW_BASE = 10,

    MIDDLE_END_LEVEL = 0x70, /* last level of the middle segment */
    MIDDLE_RISE = 0x60,
    MIDDLE_SPAN = 0x30,
    MIDDLE_BASE = 0x20,

    TOP_RISE = 0x80,
    TOP_SPAN = 0xF,
    TOP_BASE = 0x80
};

/* Ramp value for the customs gauge, plus the operands of the final flag-setting add.
 * value: the ramp value; leftover: the gauge level when full, else the division remainder;
 * flags are those of flagLhs + flagRhs. */
CustGaugeRampResult calc_cust_gauge_ramp(u32 alliance) {
    u32 gauge;
    /* Battle flag 0x40 clear: use the customs gauge. Set: use the alliance entry's gauge plus a bonus. */
    if (is_battle_flag_0x40_set() == 0) {
        gauge = getCustGauge();
    } else {
        EntrySlotAddr slot = entry_slot_address(alliance, (u8 *)&unk_2036120);
        Rec_calc_cust_gauge_ramp_entry *entry = (Rec_calc_cust_gauge_ramp_entry *)slot.sum;
        gauge = entry->unk_28 + ENTRY_GAUGE_BONUS;
    }

    u32 level = gauge >> 7;

    /* Full gauge: fixed value. The flags of "compare level with full" equal those of level + (-full). */
    if (level >= LEVEL_FULL) {
        return (CustGaugeRampResult){FULL_GAUGE_VALUE, level, level, -LEVEL_FULL};
    }

    /* Low segment of the ramp */
    if (level <= LOW_END_LEVEL) {
        BiosDivision ramp = bios_divide(LOW_RISE * level, LOW_SPAN);
        return (CustGaugeRampResult){ramp.quotient + LOW_BASE, ramp.remainder, ramp.quotient, LOW_BASE};
    }

    /* Middle segment */
    if (level <= MIDDLE_END_LEVEL) {
        BiosDivision ramp = bios_divide(MIDDLE_RISE * (level - LOW_END_LEVEL), MIDDLE_SPAN);
        return (CustGaugeRampResult){ramp.quotient + MIDDLE_BASE, ramp.remainder, ramp.quotient, MIDDLE_BASE};
    }

    /* Top segment, up to just below full */
    BiosDivision ramp = bios_divide(TOP_RISE * (level - MIDDLE_END_LEVEL), TOP_SPAN);
    return (CustGaugeRampResult){ramp.quotient + TOP_BASE, ramp.remainder, ramp.quotient, TOP_BASE};
}

typedef struct {
    CustGaugeRampResult ramp;
    u32 magnitude;
} CustGaugeRampOutputs;

/* The ramp, plus the quotient magnitude its division leaves behind.
 * A full gauge does no division, so the incoming magnitude is kept. */
static CustGaugeRampOutputs ramp_with_magnitude(u32 alliance, u32 magnitude) {
    CustGaugeRampResult ramp = calc_cust_gauge_ramp(alliance);
    if (ramp.flagRhs != -LEVEL_FULL) {
        magnitude = ramp.flagLhs; /* the quotient, never negative here */
    }
    return (CustGaugeRampOutputs){ramp, magnitude};
}

Next battle_calcCustGaugeRamp(void) {
    CustGaugeRampOutputs out = ramp_with_magnitude(R1, R3);
    R0 = out.ramp.value;
    R1 = out.ramp.leftover;
    R3 = out.magnitude;
    SET_FLAGS_ADD(out.ramp.flagLhs, out.ramp.flagRhs);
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
FindPlayerResult find_player_actor(u32 alliance);

#define HP_DIGIT_MODULUS 100
#define SIGN_BIT_32      0x80000000u
#define UNSIGNED_MAX_32  0xFFFFFFFFu
#define SIGNED_MAX_32    0x7FFFFFFFu

typedef struct {
    PlayerHpMod100 hp;
    u32 hpHundreds;
} PlayerHpLookup;

/* BIOS Div: returns the remainder. */
u32 bios_mod(u32 number, u32 divisor) {
    return bios_divide(number, divisor).remainder;
}

/* Split the player's HP into the last two decimal digits (zero if absent) and the
 * hundreds above them. Without a player, the hundreds value passed in is kept. */
static PlayerHpLookup look_up_player_hp(u32 alliance, u32 hpHundreds) {
    PlayerHpLookup lookup = {{0, 0, 0}, hpHundreds};
    FindPlayerResult search = find_player_actor(alliance);

    if (search.actor != NULL) {
        BiosDivision division = bios_divide(search.actor->HP, HP_DIGIT_MODULUS);
        lookup.hp.hpMod100 = division.remainder;
        lookup.hpHundreds = division.magnitude;
        return lookup;
    }

    /* A failed search preserves its carry and overflow flags. */
    u32 compared = search.flags_lhs;
    u32 against = search.flags_rhs;
    bool carry = compared >= against;
    bool overflow = (((compared ^ against) & (compared ^ (compared - against))) >> 31) != 0;

    if (carry && overflow) {
        lookup.hp.flagA = SIGN_BIT_32;
        lookup.hp.flagB = SIGN_BIT_32;
    } else if (carry) {
        lookup.hp.flagA = UNSIGNED_MAX_32;
        lookup.hp.flagB = 1;
    } else if (overflow) {
        lookup.hp.flagA = SIGNED_MAX_32;
        lookup.hp.flagB = 1;
    }
    return lookup;
}

/* Return the last two decimal digits of the player's HP, or zero if absent. */
PlayerHpMod100 get_player_hp_mod_100(u32 alliance) {
    return look_up_player_hp(alliance, 0).hp;
}

/* battle_getPlayerHpMod100(r1 = alliance) -> r0 */
Next battle_getPlayerHpMod100(void) {
    PlayerHpLookup lookup = look_up_player_hp(R1, R3);
    R0 = lookup.hp.hpMod100;
    R3 = lookup.hpHundreds;
    SET_FLAGS_ADD(lookup.hp.flagA, lookup.hp.flagB);
    SET_FLAGS_NZ(lookup.hp.hpMod100);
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

BeastScaledPower add_scaled_base_from_index_with_beast_out_counter(u32 index, BattleObject *battle_object,
                                                                   u32 *beast_out_counter);

enum {
    /* subtracted from the chip's value at 0x1A to get the index of its power-attack base entry */
    CHARGE_ATTACK_INDEX_BASE = 0x3FF
};

/* Find the player object on the given side. If there is one, add the scaled
 * power-attack base selected by the chip and return the new total; with no
 * player object, return 0.
 * beast_out_counter is set from the last add_scaled_base_from_index call; it stays as it is when there is none. */
u32 charge_power_attack_with_beast_out_counter(u32 alliance, u32 chip_id, u32 *beast_out_counter) {
    BattleObject *player = call_battle_findPlayer_battle_chargePwrAtk_8010C50(alliance);
    if (player == 0) {
        return (uintptr_t)player;
    }

    Rec_charge_power_attack_chip *chip = call_getChip8021DA8_battle_chargePwrAtk_8010C50(chip_id);
    u32 base_index = chip->unk_1A - CHARGE_ATTACK_INDEX_BASE;

    return add_scaled_base_from_index_with_beast_out_counter(base_index, player, beast_out_counter).total;
}

/* The same for callers that do not need beast_out_counter. */
u32 charge_power_attack(u32 alliance, u32 chip_id) {
    u32 beast_out_counter = 0;
    return charge_power_attack_with_beast_out_counter(alliance, chip_id, &beast_out_counter);
}

/* battle_chargePwrAtk_8010C50(r0 = chip index, r1 = alliance) -> r0; r5 and r6 keep their entry values */
Next battle_chargePwrAtk_8010C50(void) {
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    R0 = charge_power_attack_with_beast_out_counter(R1, R0, &R3);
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
BeastScaledPower add_scaled_base_with_beast_out_counter(u32 base, u32 scale, BattleObject *battle_object,
                                                        u32 *battle_object_out, u32 *beast_out_counter);

/* Looks up the beast power-Atk entry for `index` (two bytes: base damage and scale) and adds the
 * scaled base to the running damage total for the given battle object.
 * beast_out_counter is set from the last add_scaled_base call; it stays as it is when there is none. */
BeastScaledPower add_scaled_base_from_index_with_beast_out_counter(u32 index, BattleObject *battle_object,
                                                                   u32 *beast_out_counter) {
    const Rec_beastPwrAtkScaledBaseTable_80212D4 *entry = &beastPwrAtkScaledBaseTable_80212D4[index];
    u32 base = entry->unk_00;
    u32 scale = entry->unk_01;
    u32 unchanged_object; /* this function's caller keeps its own battle object */
    return add_scaled_base_with_beast_out_counter(base, scale, battle_object, &unchanged_object, beast_out_counter);
}

/* The same for callers that do not need beast_out_counter. */
BeastScaledPower add_scaled_base_from_index(u32 index, BattleObject *battle_object) {
    u32 beast_out_counter = 0;
    return add_scaled_base_from_index_with_beast_out_counter(index, battle_object, &beast_out_counter);
}

Next battle_beastPwrAtk_addScaledBaseFromIndex_8010D04(void) {
    BeastScaledPower power = add_scaled_base_from_index_with_beast_out_counter(R0, G(BattleObject, R5), &R3);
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
    u32 r1, r2, r4, r7;
} call_sub_800F4B2_result;
/* register form: generated wrapper: battle_spendAllianceBugfrags_800F4B2 has no typed C interface yet */
static inline call_sub_800F4B2_result call_sub_800F4B2(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_spendAllianceBugfrags_800F4B2);
    return (call_sub_800F4B2_result){R1, R2, R4, R7};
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
static DispatchResult dispatch_handler_by_id(u32 id, AIData *r4, u32 object, u32 entry_r7) {
    /* the guest calls below take these registers from here */
    R4 = (u32)(uintptr_t)r4;
    R5 = object;
    R7 = entry_r7;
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
    DispatchResult result = dispatch_handler_by_id(R0, G(AIData, R4), R5, R7);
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
ActorChipInfo get_actor_chip_info(u32 chipId, BattleObject *object);

enum { CHIP_9A = 0x9A };

/* Use parameters (frames, damage and more) of chip 0x9A for the object. */
static ActorChipInfo get_chip_9a_use_params(BattleObject *object) {
    return get_actor_chip_info(CHIP_9A, object);
}

/* battle_call800EF02With9A_8010DAC(r5 = battle object) -> r0, r1, r2 */
Next battle_call800EF02With9A_8010DAC(void) {
    ActorChipInfo info = get_chip_9a_use_params(G(BattleObject, R5));
    R0 = info.r0, R1 = info.r1, R2 = info.r2;
    RETURN_TO_CALLER();
}

/* ── battle_getChipUseParamsForChipB1_8010DB6 ── */
ActorChipInfo get_actor_chip_info(u32 chipId, BattleObject *object);

enum { CHIP_B1 = 0xB1 };

/* Use parameters (frames, damage and more) of chip 0xB1 for the object. */
static ActorChipInfo get_chip_b1_use_params(BattleObject *object) {
    return get_actor_chip_info(CHIP_B1, object);
}

/* battle_getChipUseParamsForChipB1_8010DB6(r5 = battle object) -> r0, r1, r2 */
Next battle_getChipUseParamsForChipB1_8010DB6(void) {
    ActorChipInfo info = get_chip_b1_use_params(G(BattleObject, R5));
    R0 = info.r0, R1 = info.r1, R2 = info.r2;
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
linked_spawn_result spawn_related_object56_variant(u32 x, u32 param, u32 z, BattleObject *owner);
SpawnedBattleObject spawn_linked_and_store(BattleObject *owner, u32 x, u32 y, u32 z);
BattleObject *spawn_delayed_object56(u32 x, u32 y, u32 z, BattleObject *owner);
linked_spawn_result spawn_object56_into_related_object2(BattleObject *owner, u32 x, u32 variant, u32 z);
BattleObject *spawn_paired_objects(u32 spawn_x, u32 parent_tag, u32 spawn_z, BattleObject *owner);
BattleObject *spawn_object56_with_rom_param(u32 x, u32 variant, u32 z, BattleObject *owner);
BattleObject *spawn_object56_as_related2(u32 x, u32 kind, u32 z, BattleObject *owner);
BattleObject *spawn_object56_at_y_offset(u32 x, u32 y_offset, u32 z, BattleObject *owner);
Object56Spawn battle_spawnObj56Variant104(u32 spawn_param, u32 high_arg, u32 extra_param, BattleObject *owner);
Object56Spawn spawn_obj56_variant_108(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner);
Object56Spawn spawn_obj56_from_10a(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner);
Object56Spawn spawn_related_object56(u32 param1, u32 param2, u32 param3, BattleObject *owner);
Object56Spawn spawn_related_object2_sub_8011308(u32 spawn_arg1, u32 high_arg, u32 spawn_arg3, BattleObject *owner);
void spawn_obj56_with_param(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner);
void spawn_related_object_fwd(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *owner);
void spawn_obj56_variant_109(u32 spawner_arg, u32 spawner_high_arg, u32 spawner_last_arg, BattleObject *parent_object);
void spawn_related_object_10d(u32 x, u32 y, u32 z, BattleObject *owner);
void spawn_obj56_112(u32 x, u32 y, u32 z, BattleObject *owner);
ChildSpawn spawn_related_object2_battle_spawnRelatedObject2(u32 x, u32 params_high, u32 variant, BattleObject *object);
ChildSpawn spawn_related_object2_variant2(u32 x, u32 params_high, BattleObject *object);
ChildSpawn spawn_related_object2(u32 spawnArg, u32 param, BattleObject *parent);
ChildSpawn spawn_related_object2_variant6(u32 spawnArg, u32 param, BattleObject *object);
ChildSpawn spawn_related_object2_variant8(BattleObject *object, u32 spawner_arg, u32 halfword_param);
ChildSpawn spawn_related_object2_variant10(u32 spawnerArg, u32 halfwordParam, BattleObject *battleObject);

/* Helper kinds of the actor types other than 0: the places of off_8010EA4 and, from HELPER_KIND_VARIANT_104 on, of
 * off_8010F08, which follows it in the ROM. The places that are left out hold a function that does nothing. */
enum {
    HELPER_KIND_OBJECT56_VARIANT_2 = 1,
    HELPER_KIND_OBJECT55 = 6,
    HELPER_KIND_DELAYED = 9,
    HELPER_KIND_OBJECT56_VARIANT_3 = 13,
    HELPER_KIND_PAIR = 14,
    HELPER_KIND_ROM_PARAM = 16,
    HELPER_KIND_RELATED_2 = 18,
    HELPER_KIND_Y_OFFSET = 19,
    HELPER_KIND_GENERIC_24 = 24,
    HELPER_KIND_VARIANT_104 = 25,
    HELPER_KIND_VARIANT_108 = 26,
    HELPER_KIND_VARIANT_10A = 27,
    HELPER_KIND_VARIANT_10C = 28,
    HELPER_KIND_VARIANT_111 = 29,
    HELPER_KIND_VARIANT_105 = 30,
    HELPER_KIND_VARIANT_10E = 31,
    HELPER_KIND_VARIANT_109 = 32,
    HELPER_KIND_VARIANT_10D = 33,
    HELPER_KIND_VARIANT_112 = 34,
    HELPER_KIND_GENERIC_36 = 36,
    HELPER_KIND_GENERIC_VARIANT_2 = 42,
    HELPER_KIND_GENERIC_VARIANT_4 = 43,
    HELPER_KIND_GENERIC_VARIANT_6 = 44,
    HELPER_KIND_GENERIC_VARIANT_8 = 45,
    HELPER_KIND_GENERIC_VARIANT_10 = 46,
    HELPER_KIND_GENERIC_48 = 48
};

/* What an object 56 helper leaves. */
static SpawnHelperRest rest_of_linked(linked_spawn_result spawn, u32 z) {
    return (SpawnHelperRest){spawn.flag_mask, z, false};
}

/* What a generic (object 47) helper leaves. */
static SpawnHelperRest rest_of_generic(ChildSpawn spawn) {
    return (SpawnHelperRest){spawn.flagBitOrFirstVar, spawn.extra_var1, true};
}

/* Spawn the helper object that goes with an actor of this type (group) and AI index (kind). The helpers of group 0
 * do nothing. The original hands each helper its own table offset and address as x and z; the helper then follows its owner. */
SpawnHelperRest run_spawn_helper(u32 group, u32 kind, u32 spawn_arg, BattleObject *owner) {
    /* a table of tables: one word per group, the address of its helpers */
    const u32 *helpers = (const u32 *)(uintptr_t)off_8010E0C[group];
    u32 x = kind * sizeof(*helpers);
    u32 z = helpers[kind];
    SpawnHelperRest rest = {spawn_arg, z, false};

    if (group == 0) {
        return rest;
    }
    switch (kind) {
    case HELPER_KIND_OBJECT56_VARIANT_2:
        return rest_of_linked(spawn_related_object56_variant(x, spawn_arg, z, owner), z);
    case HELPER_KIND_OBJECT55: {
        SpawnedBattleObject spawn = spawn_linked_and_store(owner, x, spawn_arg, z);
        return (SpawnHelperRest){spawn.neighbor_or_slot_mask, spawn.z_or_pool_end, false};
    }
    case HELPER_KIND_DELAYED:
        spawn_delayed_object56(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_OBJECT56_VARIANT_3:
        return rest_of_linked(spawn_object56_into_related_object2(owner, x, spawn_arg, z), z);
    case HELPER_KIND_PAIR:
        spawn_paired_objects(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_ROM_PARAM:
        spawn_object56_with_rom_param(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_RELATED_2:
        spawn_object56_as_related2(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_Y_OFFSET:
        spawn_object56_at_y_offset(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_VARIANT_104:
        battle_spawnObj56Variant104(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_VARIANT_108:
        spawn_obj56_variant_108(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_VARIANT_10A:
        spawn_obj56_from_10a(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_VARIANT_10C:
        spawn_related_object56(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_VARIANT_111:
        spawn_related_object2_sub_8011308(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_VARIANT_105:
        spawn_obj56_with_param(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_VARIANT_10E:
        spawn_related_object_fwd(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_VARIANT_109:
        spawn_obj56_variant_109(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_VARIANT_10D:
        spawn_related_object_10d(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_VARIANT_112:
        spawn_obj56_112(x, spawn_arg, z, owner);
        return rest;
    case HELPER_KIND_GENERIC_24:
    case HELPER_KIND_GENERIC_36:
    case HELPER_KIND_GENERIC_48:
        return rest_of_generic(spawn_related_object2_battle_spawnRelatedObject2(x, spawn_arg, 0, owner));
    case HELPER_KIND_GENERIC_VARIANT_2:
        return rest_of_generic(spawn_related_object2_variant2(x, spawn_arg, owner));
    case HELPER_KIND_GENERIC_VARIANT_4:
        return rest_of_generic(spawn_related_object2(x, spawn_arg, owner));
    case HELPER_KIND_GENERIC_VARIANT_6:
        return rest_of_generic(spawn_related_object2_variant6(x, spawn_arg, owner));
    case HELPER_KIND_GENERIC_VARIANT_8:
        return rest_of_generic(spawn_related_object2_variant8(owner, x, spawn_arg));
    case HELPER_KIND_GENERIC_VARIANT_10:
        return rest_of_generic(spawn_related_object2_variant10(x, spawn_arg, owner));
    default:
        return rest;
    }
}

/* Spawn the helper object that goes with an actor of this type (group) and AI index (kind). */
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawn_arg, BattleObject *owner) {
    run_spawn_helper(group, kind, spawn_arg, owner);
}

/* battle_dispatchSpawnHelperByKind_8010DF6(r0 = group, r1 = kind, r2 = argument, r5 = owner) -> r2, r3, c */
Next battle_dispatchSpawnHelperByKind_8010DF6(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SpawnHelperRest rest = run_spawn_helper(R0, R1, R2, G(BattleObject, R5));
    R2 = rest.second, R3 = rest.third;
    SET_FLAGS_CMP(rest.carry, true);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_42 ── */
/* nullsub_42 (0x08010F68): an empty stub. The original only returns to its caller. */
void nullsub_42_body(void) {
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
linked_spawn_result spawn_related_object56_variant(u32 x, u32 param, u32 z, BattleObject *owner) {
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
    R2 = result.flag_mask;
    R4 = saved_r4, R5 = owner;
    SET_FLAGS_ADD(result.nz_value, 0);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedRelatedObject2_8010F7A ── */
SpawnedBattleObject spawn_linked_object_object_spawnType55Linked(BattleObject *parent, u32 x, u32 y, u32 z, u32 params);

/* Spawn a type-55 object linked to the owner (with params = 0) and keep it in the owner's
 * RelatedObject2 slot. Returns the new object. */
SpawnedBattleObject spawn_linked_and_store(BattleObject *owner, u32 x, u32 y, u32 z) {
    SpawnedBattleObject spawn = spawn_linked_object_object_spawnType55Linked(owner, x, y, z, 0);
    owner->RelatedObject2Ptr = spawn.object;
    return spawn;
}

/* battleObject_spawnLinkedRelatedObject2_8010F7A(r1 r2 r3 r4 r5) -> r0, r3, r4, r5 */
Next battleObject_spawnLinkedRelatedObject2_8010F7A(void) {
    u32 saved_r4 = R4;
    BattleObject *owner = G(BattleObject, R5);
    R0 = (u32)(uintptr_t)spawn_linked_and_store(owner, R1, R2, R3).object;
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
BattleObject *spawn_delayed_object56(u32 x, u32 y, u32 z, BattleObject *owner) {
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
linked_spawn_result spawn_object56_into_related_object2(BattleObject *owner, u32 x, u32 variant, u32 z) {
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
    R0 = (u32)(uintptr_t)result.spawned, R1 = result.header_flags, R2 = result.flag_mask;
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
BattleObject *spawn_object56_as_related2(u32 x, u32 kind, u32 z, BattleObject *owner) {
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
BattleObject *spawn_object56_at_y_offset(u32 x, u32 y_offset, u32 z, BattleObject *owner) {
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
BattleObject *spawn_paired_objects(u32 spawn_x, u32 parent_tag, u32 spawn_z, BattleObject *owner) {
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
BattleObject *spawn_object56_with_rom_param(u32 x, u32 variant, u32 z, BattleObject *owner) {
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
void call_actor_action_handler(u32 enemy_idx, BattleObject *actor);

/* Runs the action handler that belongs to the battle object's NameID on the object. */
void battle_getObjectNameID(BattleObject *battleObject) {
    call_actor_action_handler(battleObject->NameID, battleObject);
}

/* battle_getObjectNameID_8011020(r5 = battle object, kept) */
Next battle_getObjectNameID_8011020(void) {
    battle_getObjectNameID(G(BattleObject, R5));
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
static void run_action_handler(u32 handler, u32 type_offset, u32 ai_offset, bool overflow, BattleObject *actor) {
    R0 = handler;
    R1 = type_offset;
    R2 = ai_offset;
    R5 = (u32)(uintptr_t)actor;
    /* 0x7FFFFFFF + 1 gives C=0, V=1; 0 + 0 gives C=0, V=0 */
    SET_FLAGS_ADD(overflow ? 0x7FFFFFFFu : 0u, overflow ? 1u : 0u);
    SET_FLAGS_NZ(ai_offset);
    GUEST_CALL_ADDR(handler);
}

/* Call the action handler for an enemy, selected by its actor type and then its AI index.
 * The handler's registers and flags are what the caller gets back. */
void call_actor_action_handler(u32 enemy_idx, BattleObject *actor) {
    /* info.r0 points to { u8 version; u8 actor_type; u8 ai_index; } */
    call_GetVerActorTyAndAIIdx_80182B4_result_battle_callActorActionHandler_801102A info =
        call_GetVerActorTyAndAIIdx_80182B4_battle_callActorActionHandler_801102A(enemy_idx);
    u32 type_offset = LD8((u32)(uintptr_t)info.r0 + 1) * 4;
    u32 ai_offset = LD8((u32)(uintptr_t)info.r0 + 2) * 4;

    u32 ai_handlers = LD32(A_off_801105C + type_offset);
    u32 handler = LD32(ai_handlers + ai_offset);

    run_action_handler(handler, type_offset, ai_offset, info.v, actor);
}

/* battle_callActorActionHandler_801102A(r0 = enemy index, r5 = actor, passed to the handler) */
Next battle_callActorActionHandler_801102A(void) {
    call_actor_action_handler(R0, G(BattleObject, R5));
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
void nullsub_42_body(void);
Object56Spawn battle_spawnObj56Variant104(u32 spawn_param, u32 high_arg, u32 extra_param, BattleObject *owner);
Object56Spawn spawn_obj56_variant_108(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner);
Object56Spawn spawn_obj56_from_10a(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner);
Object56Spawn spawn_related_object56(u32 param1, u32 param2, u32 param3, BattleObject *owner);
Object56Spawn spawn_related_object2_sub_8011308(u32 spawn_arg1, u32 high_arg, u32 spawn_arg3, BattleObject *owner);
void spawn_obj56_with_param(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner);
void spawn_related_object_fwd(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *owner);
void spawn_obj56_variant_109(u32 spawner_arg, u32 spawner_high_arg, u32 spawner_last_arg, BattleObject *parent_object);
void spawn_related_object_10d(u32 x, u32 y, u32 z, BattleObject *owner);
void spawn_obj56_112(u32 x, u32 y, u32 z, BattleObject *owner);
void nullsub_43_body(void);
ChildSpawn spawn_related_object2_battle_spawnRelatedObject2(u32 x, u32 params_high, u32 variant, BattleObject *object);
ChildSpawn spawn_related_object2_variant2(u32 spawnArg, u32 param, BattleObject *object);
ChildSpawn spawn_related_object2(u32 spawnArg, u32 param, BattleObject *parent);
ChildSpawn spawn_related_object2_variant6(u32 spawnArg, u32 param, BattleObject *object);
ChildSpawn spawn_related_object2_variant8(BattleObject *object, u32 spawner_arg, u32 halfword_param);
ChildSpawn spawn_related_object2_variant10(u32 spawnerArg, u32 halfwordParam, BattleObject *battleObject);

/* Selectors of off_801127C (an index; the ROM words, in order: 0x08010f69, 0x080112e1, 0x080112eb, 0x080112f5, 0x080112ff, 0x08011309, 0x08011313, 0x08011331, 0x0801131d, 0x08011327, 0x0801133b, 0x080114d5, 0x08011367, 0x080114d5, 0x080114d5, 0x080114d5, 0x080114d5, 0x080114d5, 0x08011353, 0x08011357, 0x0801135b, 0x0801135f, 0x08011363, 0x080114d5, 0x08011367). */
enum {
    RUN_NULLSUB_42 = 0,
    RUN_BATTLE_SPAWN_OBJ56_VARIANT104 = 1,
    RUN_BATTLE_SPAWN_OBJ56_VARIANT108 = 2,
    RUN_BATTLE_SPAWN_OBJ56_FROM10A = 3,
    RUN_BATTLE_SPAWN_OBJ56_WITH_ARG10_C = 4,
    RUN_BATTLE_SPAWN_OBJ56_PARAM111 = 5,
    RUN_BATTLE_SPAWN_OBJ56_PARAM105 = 6,
    RUN_BATTLE_SPAWN_RELATED_OBJECT_10_E = 7,
    RUN_BATTLE_SPAWN_OBJ56_VARIANT109 = 8,
    RUN_BATTLE_SPAWN_OBJ56_PARAM10_D = 9,
    RUN_BATTLE_SPAWN_OBJ56_PARAM112 = 10,
    RUN_NULLSUB_43 = 11,
    RUN_BATTLE_SPAWN_RELATED_OBJECT2 = 12,
    RUN_NULLSUB_43_13 = 13,
    RUN_NULLSUB_43_14 = 14,
    RUN_NULLSUB_43_15 = 15,
    RUN_NULLSUB_43_16 = 16,
    RUN_NULLSUB_43_17 = 17,
    RUN_BATTLE_SPAWN_RELATED_OBJECT2_VARIANT2 = 18,
    RUN_BATTLE_SPAWN_RELATED_OBJECT2_ARG4 = 19,
    RUN_BATTLE_SPAWN_RELATED_OBJECT2_VARIANT6 = 20,
    RUN_BATTLE_SPAWN_RELATED_OBJECT2_VARIANT8 = 21,
    RUN_BATTLE_SPAWN_RELATED_OBJECT2_VARIANT10 = 22,
    RUN_NULLSUB_43_23 = 23,
    RUN_BATTLE_SPAWN_RELATED_OBJECT2_24 = 24,
};

/* Spawn the linked object of MODE beside OBJECT. The spawn data holds what the original has in r1 and r2: the address
 * of its own handler table, and 0. */
void dispatch_mode_dispatchMode_8011268(u32 mode, u32 spawn_z, BattleObject *object) {
    switch (mode) {
    case RUN_NULLSUB_42:
        nullsub_42_body();
        break;
    case RUN_BATTLE_SPAWN_OBJ56_VARIANT104:
        battle_spawnObj56Variant104(A_off_801127C, 0, spawn_z, object);
        break;
    case RUN_BATTLE_SPAWN_OBJ56_VARIANT108:
        spawn_obj56_variant_108(A_off_801127C, 0, spawn_z, object);
        break;
    case RUN_BATTLE_SPAWN_OBJ56_FROM10A:
        spawn_obj56_from_10a(A_off_801127C, 0, spawn_z, object);
        break;
    case RUN_BATTLE_SPAWN_OBJ56_WITH_ARG10_C:
        spawn_related_object56(A_off_801127C, 0, spawn_z, object);
        break;
    case RUN_BATTLE_SPAWN_OBJ56_PARAM111:
        spawn_related_object2_sub_8011308(A_off_801127C, 0, spawn_z, object);
        break;
    case RUN_BATTLE_SPAWN_OBJ56_PARAM105:
        spawn_obj56_with_param(A_off_801127C, 0, spawn_z, object);
        break;
    case RUN_BATTLE_SPAWN_RELATED_OBJECT_10_E:
        spawn_related_object_fwd(A_off_801127C, 0, spawn_z, object);
        break;
    case RUN_BATTLE_SPAWN_OBJ56_VARIANT109:
        spawn_obj56_variant_109(A_off_801127C, 0, spawn_z, object);
        break;
    case RUN_BATTLE_SPAWN_OBJ56_PARAM10_D:
        spawn_related_object_10d(A_off_801127C, 0, spawn_z, object);
        break;
    case RUN_BATTLE_SPAWN_OBJ56_PARAM112:
        spawn_obj56_112(A_off_801127C, 0, spawn_z, object);
        break;
    case RUN_NULLSUB_43:
        nullsub_43_body();
        break;
    case RUN_BATTLE_SPAWN_RELATED_OBJECT2:
        spawn_related_object2_battle_spawnRelatedObject2(A_off_801127C, 0, 0, object);
        break;
    case RUN_NULLSUB_43_13:
    case RUN_NULLSUB_43_14:
    case RUN_NULLSUB_43_15:
    case RUN_NULLSUB_43_16:
    case RUN_NULLSUB_43_17:
        nullsub_43_body();
        break;
    case RUN_BATTLE_SPAWN_RELATED_OBJECT2_VARIANT2:
        spawn_related_object2_variant2(A_off_801127C, 0, object);
        break;
    case RUN_BATTLE_SPAWN_RELATED_OBJECT2_ARG4:
        spawn_related_object2(A_off_801127C, 0, object);
        break;
    case RUN_BATTLE_SPAWN_RELATED_OBJECT2_VARIANT6:
        spawn_related_object2_variant6(A_off_801127C, 0, object);
        break;
    case RUN_BATTLE_SPAWN_RELATED_OBJECT2_VARIANT8:
        spawn_related_object2_variant8(object, A_off_801127C, 0);
        break;
    case RUN_BATTLE_SPAWN_RELATED_OBJECT2_VARIANT10:
        spawn_related_object2_variant10(A_off_801127C, 0, object);
        break;
    case RUN_NULLSUB_43_23:
        nullsub_43_body();
        break;
    case RUN_BATTLE_SPAWN_RELATED_OBJECT2_24:
        spawn_related_object2_battle_spawnRelatedObject2(A_off_801127C, 0, 0, object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* dispatchMode_8011268(r0 = mode, r3 = spawn z, r5 = battle object) */
Next dispatchMode_8011268(void) {
    u32 saved_r4 = R4;
    dispatch_mode_dispatchMode_8011268(R0, R3, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Variant104_80112E0 ── */
Object56Spawn store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    OBJ56_VARIANT_SPAWN_ARG = 0x104 /* fixed low spawn argument of this type 0x56 variant */
};

/* Spawn the fixed variant of battle object type 0x56 for the owner; the shared
 * helper stores the new object in the owner's RelatedObject2Ptr. */
Object56Spawn battle_spawnObj56Variant104(u32 spawn_param, u32 high_arg, u32 extra_param, BattleObject *owner) {
    return store_related_object2(OBJ56_VARIANT_SPAWN_ARG, spawn_param, high_arg, extra_param, owner);
}

/* Entry point: the three spawn arguments and the owner are passed through. */
Next battle_spawnObj56Variant104_80112E0(void) {
    u32 saved_r4 = R4;
    Object56Spawn spawn = battle_spawnObj56Variant104(R1, R2, R3, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)spawn.linked.spawned, R1 = spawn.linked.header_flags, R2 = spawn.linked.flag_mask;
    R3 = spawn.z_or_pool_end, R4 = saved_r4;
    SET_FLAGS_ADD(spawn.linked.nz_value, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Variant108_80112EA ── */
Object56Spawn store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    SPAWN_PACKED_VARIANT = 0x108 /* fixed first argument of the type 0x56 spawner for this variant */
};

/* Spawn a type 0x56 battle object with the variant 0x108 parameter; the shared spawner stores
 * the new object in the owner's related object slot. The other arguments are forwarded as given. */
Object56Spawn spawn_obj56_variant_108(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner) {
    return store_related_object2(SPAWN_PACKED_VARIANT, second_arg, high_arg, fourth_arg, owner);
}

/* battle_spawnObj56Variant108_80112EA(r1, r2, r3, r5)
 * Result registers and flags are whatever the spawner leaves. */
Next battle_spawnObj56Variant108_80112EA(void) {
    u32 saved_r4 = R4;
    Object56Spawn spawn = spawn_obj56_variant_108(R1, R2, R3, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)spawn.linked.spawned, R1 = spawn.linked.header_flags, R2 = spawn.linked.flag_mask;
    R3 = spawn.z_or_pool_end, R4 = saved_r4;
    SET_FLAGS_ADD(spawn.linked.nz_value, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56From10a ── */
Object56Spawn store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    RELATED_OBJECT_LOW_ARG = 0x10A /* low argument this caller gives the object 0x56 spawner */
};

/* Spawn battle object type 0x56 linked to the owner, which keeps it in
 * RelatedObject2Ptr. */
Object56Spawn spawn_obj56_from_10a(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner) {
    return store_related_object2(RELATED_OBJECT_LOW_ARG, second_arg, high_arg, fourth_arg, owner);
}

/* battle_spawnObj56From10a(r1, r2, r3, r5, lr) -> the spawner's outputs */
Next battle_spawnObj56From10a(void) {
    u32 saved_r4 = R4;
    Object56Spawn spawn = spawn_obj56_from_10a(R1, R2, R3, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)spawn.linked.spawned, R1 = spawn.linked.header_flags, R2 = spawn.linked.flag_mask;
    R3 = spawn.z_or_pool_end, R4 = saved_r4;
    SET_FLAGS_ADD(spawn.linked.nz_value, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56WithArg10C_80112FE ── */
Object56Spawn store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    OBJECT56_SPAWN_ARG = 0x10C /* first spawn argument this caller passes for the type 0x56 object */
};

/* Spawn a type 0x56 battle object linked to the owner, which keeps the new object
 * as its second related object. The other spawn parameters are passed through. */
Object56Spawn spawn_related_object56(u32 param1, u32 param2, u32 param3, BattleObject *owner) {
    return store_related_object2(OBJECT56_SPAWN_ARG, param1, param2, param3, owner);
}

/* battle_spawnObj56WithArg10C_80112FE(r1, r2, r3, r5): r0-r3 and flags are as the spawn leaves them */
Next battle_spawnObj56WithArg10C_80112FE(void) {
    u32 saved_r4 = R4;
    Object56Spawn spawn = spawn_related_object56(R1, R2, R3, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)spawn.linked.spawned, R1 = spawn.linked.header_flags, R2 = spawn.linked.flag_mask;
    R3 = spawn.z_or_pool_end, R4 = saved_r4;
    SET_FLAGS_ADD(spawn.linked.nz_value, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Param111_8011308 ── */
Object56Spawn store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    RELATED_OBJECT2_SPAWN_ARG = 0x111, /* first spawn argument this caller uses for the type 0x56 object */
};

/* Spawn a type 0x56 battle object linked to the owner and store it in the
 * owner's RelatedObject2Ptr. The other spawn arguments are passed through
 * unchanged from the caller. */
Object56Spawn spawn_related_object2_sub_8011308(u32 spawn_arg1, u32 high_arg, u32 spawn_arg3, BattleObject *owner) {
    return store_related_object2(RELATED_OBJECT2_SPAWN_ARG, spawn_arg1, high_arg, spawn_arg3, owner);
}

/* battle_spawnObj56Param111_8011308(r1, r2, r3 = spawn arguments, r5 = owner): whatever the spawn
 * leaves in the other registers and flags is the result. */
Next battle_spawnObj56Param111_8011308(void) {
    u32 saved_r4 = R4;
    Object56Spawn spawn = spawn_related_object2_sub_8011308(R1, R2, R3, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)spawn.linked.spawned, R1 = spawn.linked.header_flags, R2 = spawn.linked.flag_mask;
    R3 = spawn.z_or_pool_end, R4 = saved_r4;
    SET_FLAGS_ADD(spawn.linked.nz_value, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj56Param105_8011312 ── */
Object56Spawn store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

/* Spawn parameter that object-56 spawns take as their first argument. Its game-side
 * meaning is not known yet, so it is named by its role in the call only. */
enum { OBJ56_SPAWN_PARAM = 0x105 };

/* Spawns an object of type 0x56 linked to the owner, with the spawn parameter above,
 * and passes the caller's other arguments through unchanged. */
void spawn_obj56_with_param(u32 second_arg, u32 high_arg, u32 fourth_arg, BattleObject *owner) {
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
Object56Spawn store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

enum {
    SPAWN_OBJ56_VARIANT_109 = 0x109 /* low argument of the object 0x56 spawner for this variant */
};

/* Spawn battle object 0x56, variant 0x109, and store it in the parent's second related object.
 * The other arguments are passed through unchanged to the spawner. */
void spawn_obj56_variant_109(u32 spawner_arg, u32 spawner_high_arg, u32 spawner_last_arg, BattleObject *parent_object) {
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
Object56Spawn store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

/* Spawn parameter word this function always passes to the object spawner. */
#define RELATED_OBJECT_SPAWN_PARAM 0x10D

/* Spawn a type 0x56 battle object with parameter 0x10D and link it to `owner`.
 * x, y and z are forwarded unchanged to the spawner (presumably the spawn position). */
void spawn_related_object_10d(u32 x, u32 y, u32 z, BattleObject *owner) {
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
Object56Spawn store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

/* Object id of the related object that this stub spawns. */
static const u32 SPAWN_RELATED_OBJECT_ID = 0x10E;

/* Spawn a related object for the owner with a fixed object id; the other three
 * spawn arguments are passed on unchanged. */
void spawn_related_object_fwd(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *owner) {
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
Object56Spawn store_related_object2(u32 low_arg, u32 r1, u32 high_arg, u32 r3, BattleObject *owner);

/* First argument of the type-56 spawn used here. */
#define SPAWN_OBJ56_PARAM_sub_801133A 0x112

/* Spawn a type-56 battle object with parameter 0x112 at the given position,
 * linked to the object that is spawning it. */
void spawn_obj56_112(u32 x, u32 y, u32 z, BattleObject *owner) {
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
Object56Spawn spawn_and_link_object56(BattleObject *owner, u32 x, u32 y, u32 z, u32 params);

/* Spawns battle object type 0x56 linked to the owner and remembers it as the
 * owner's second related object. The spawn parameters are packed with y in the
 * high half-word on top of the low argument. */
Object56Spawn store_related_object2(u32 low_arg, u32 x, u32 y, u32 z, BattleObject *owner) {
    u32 packed_params = (y << 16) + low_arg;
    Object56Spawn spawn = spawn_and_link_object56(owner, x, y, z, packed_params);
    spawn.owner->RelatedObject2Ptr = spawn.linked.spawned;
    return spawn;
}

/* battle_spawnObj56StoreRelatedObject2: 08011344-08011352 THUMB, bn6f asm00_2.s:5646
 * inputs:  r0 r1 r2 r3 r5 lr
 * outputs: c r0 r1 r2 r3 r4 r5 r6 r7 lr
 * preserved: r4 r5 r6 r7 */
Next battle_spawnObj56StoreRelatedObject2(void) {
    Object56Spawn result = store_related_object2(R0, R1, R2, R3, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)result.linked.spawned;
    R1 = result.linked.header_flags;
    R2 = result.linked.flag_mask;
    R3 = result.z_or_pool_end;
    SET_FLAGS_ADD(result.linked.nz_value, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2Variant2 ── */
enum {
    RELATED_VARIANT_2 = 2,           /* entry-point variant; only variant 0 also sets an object flag */
    RELATED_2_SPAWN_PARAMS = 0x0A0C, /* low halfword of the spawn parameter word */
};

ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent);

/* Spawn a t1 battle object (kind 0x47) carrying the caller's halfword parameter and
 * remember it as the battle object's second related object. Returns the spawn result. */
ChildSpawn spawn_related_object2_variant2(u32 spawnArg, u32 param, BattleObject *object) {
    u32 params = RELATED_2_SPAWN_PARAMS | (param << 16);
    ChildSpawn spawn =
        spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(spawnArg, 1, RELATED_VARIANT_2, params, object);

    object->RelatedObject2Ptr = spawn.object;
    return spawn;
}

/* battle_spawnRelatedObject2Variant2(r1 = spawner arg, r2 = halfword param, r5 = battle object) -> r0 = spawned object */
Next battle_spawnRelatedObject2Variant2(void) {
    u32 savedR4 = R4, object = R5; /* the spawn code can leave both changed */
    ChildSpawn spawn = spawn_related_object2_variant2(R1, R2, G(BattleObject, object));
    R0 = (u32)(uintptr_t)spawn.object;
    R1 = spawn.flagsOrListHead, R2 = spawn.flagBitOrFirstVar, R3 = spawn.extra_var1;
    R4 = savedR4, R5 = object;
    SET_FLAGS_CMP(RELATED_VARIANT_2, 0); /* the original ends on "cmp variant, #0" */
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
ChildSpawn spawn_related_object2(u32 spawnArg, u32 param, BattleObject *parent) {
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
    R0 = (u32)(uintptr_t)spawn.object, R1 = spawn.flagsOrListHead;
    R2 = spawn.flagBitOrFirstVar, R3 = spawn.extra_var1;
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
ChildSpawn spawn_related_object2_variant6(u32 spawnArg, u32 param, BattleObject *object) {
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
    R1 = spawn.flagsOrListHead, R2 = spawn.flagBitOrFirstVar, R3 = spawn.extra_var1;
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
ChildSpawn spawn_related_object2_variant8(BattleObject *object, u32 spawner_arg, u32 halfword_param) {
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
    R1 = spawn.flagsOrListHead;
    R2 = spawn.flagBitOrFirstVar;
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
ChildSpawn spawn_related_object2_variant10(u32 spawnerArg, u32 halfwordParam, BattleObject *battleObject) {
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
    R1 = spawn.flagsOrListHead;
    R2 = spawn.flagBitOrFirstVar;
    R3 = spawn.extra_var1;
    SET_FLAGS_CMP(SPAWN_VARIANT_TEN, 0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedObject2 ── */
ChildSpawn spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *parent);
u32 object_setFlag_impl(BattleObject *battleObject);

enum {
    RELATED_OBJECT_PARAMS = 0xA0C, /* low halfword of the params of the spawned object */
};

/* battle_spawnRelatedObject2 (0x08011366) and its entry at loc_8011368 (bn6f).
 *
 * Spawns the related object of a battle object and links it as RelatedObject2Ptr.
 * The caller's halfword goes in the high half of the spawn params. For variant 0,
 * the new object also gets its flag set. */
ChildSpawn spawn_related_object2_battle_spawnRelatedObject2(u32 x, u32 params_high, u32 variant, BattleObject *object) {
    u32 params = RELATED_OBJECT_PARAMS | (params_high << 16);
    ChildSpawn spawn = spawn_child_object_spawn_t1_0x47_probablyGeneric_80C468C(x, 1, variant, params, object);

    object->RelatedObject2Ptr = spawn.object;

    if (variant == 0) {
        spawn.flagsOrListHead = object_setFlag_impl(spawn.object);
    }
    return spawn;
}

/* battle_spawnRelatedObject2: the variant-0 entry. */
Next battle_spawnRelatedObject2(void) {
    ChildSpawn spawn = spawn_related_object2_battle_spawnRelatedObject2(R1, R2, 0, G(BattleObject, R5));
    SET_FLAGS_CMP(0u, 0u);
    R0 = (u32)(uintptr_t)spawn.object;
    R1 = spawn.flagsOrListHead;
    R2 = spawn.flagBitOrFirstVar;
    R3 = spawn.extra_var1;
    RETURN_TO_CALLER();
}

/* loc_8011368: same body, with the variant supplied by the caller. */
Next loc_8011368(void) {
    ChildSpawn spawn = spawn_related_object2_battle_spawnRelatedObject2(R1, R2, R3, G(BattleObject, R5));
    SET_FLAGS_CMP(R3, 0u);
    R0 = (u32)(uintptr_t)spawn.object;
    R1 = spawn.flagsOrListHead;
    R2 = spawn.flagBitOrFirstVar;
    R3 = spawn.extra_var1;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchDetachRelatedObject_8011384 ── */
/* Battle-object "detach related object" dispatch: the object's type index picks how
 * its related object 2 is detached or released, following the game's handler table. */

u32 battle_object_detach_related_object2(BattleObject *object, u32 passthrough);
u32 release_related_object2_sub_80113FC(BattleObject *obj, u32 prev_value);
void nullsub_43_body(void);
release_link_result release_related_object_sub_801140E(BattleObject *self, u32 action_phase);

/* Object type indices, grouped by the handler they share. */
enum {
    TYPE_DETACH = 0,        /* run the removal routine of the related object */
    TYPE_RELEASE_FIRST = 1, /* release the related object */
    TYPE_RELEASE_LAST = 10,
    TYPE_NO_LINK_A = 11,      /* nothing to do */
    TYPE_RELEASE_LINK_A = 12, /* release through the second release routine */
    TYPE_NO_LINK_B_FIRST = 13,
    TYPE_NO_LINK_B_LAST = 17,
    TYPE_RELEASE_LINK_B_FIRST = 18,
    TYPE_RELEASE_LINK_B_LAST = 22,
    TYPE_NO_LINK_C = 23,
    TYPE_RELEASE_LINK_C = 24
};

/* Dispatch on the object type. Every handler is handed the address of the
 * handler table as its second value, as the game does. */
void detach_related_object_dispatch(u32 type_index, BattleObject *object) {
    switch (type_index) {
    case TYPE_DETACH:
        battle_object_detach_related_object2(object, A_off_8011398);
        break;
    case TYPE_RELEASE_FIRST ... TYPE_RELEASE_LAST:
        release_related_object2_sub_80113FC(object, A_off_8011398);
        break;
    case TYPE_NO_LINK_A:
    case TYPE_NO_LINK_B_FIRST ... TYPE_NO_LINK_B_LAST:
    case TYPE_NO_LINK_C:
        nullsub_43_body();
        break;
    case TYPE_RELEASE_LINK_A:
    case TYPE_RELEASE_LINK_B_FIRST ... TYPE_RELEASE_LINK_B_LAST:
    case TYPE_RELEASE_LINK_C:
        release_related_object_sub_801140E(object, A_off_8011398);
        break;
    default:
        /* past the end of the table: out of domain */
        break;
    }
}

/* battle_dispatchDetachRelatedObject_8011384(r0 = type index, r5 = object) */
Next battle_dispatchDetachRelatedObject_8011384(void) {
    detach_related_object_dispatch(R0, G(BattleObject, R5));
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
void dispatch_mode_dispatchMode_8011268(u32 mode, u32 spawn_z, BattleObject *object);
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);

enum {
    /* helper category table used by the "by kind" spawn dispatch */
    SPAWN_CATEGORY_HELPER = 2,
    /* masks telling whether the calling object is still the current one afterwards */
    OBJECT_FROM_CALLEE = 0,
    OBJECT_FROM_CALLER = -1
};

/* A zero selector runs the mode handler for mode_value. Any other selector is the kind
 * of a helper to spawn for the object.
 * Returns which object is current afterwards: a mode handler may switch to another one,
 * while a helper spawn always keeps the caller's. */
u32 dispatch_mode_or_spawn_helper(u32 selector, u32 mode_value, u32 helper_arg, u32 spawn_z, BattleObject *object) {
    if (selector == 0) {
        dispatch_mode_dispatchMode_8011268(mode_value, spawn_z, object);
        return OBJECT_FROM_CALLEE;
    }
    dispatch_spawn_helper(SPAWN_CATEGORY_HELPER, selector, helper_arg, object);
    return OBJECT_FROM_CALLER;
}

/* battle_dispatchModeOrCategory2Spawn_8011420(r0 = selector, r1, r2, r3, r5) */
Next battle_dispatchModeOrCategory2Spawn_8011420(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 keep = dispatch_mode_or_spawn_helper(R0, R1, R2, R3, G(BattleObject, R5));
    R5 = (R5 & ~keep) | (object & keep);
    R4 = saved_r4;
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
void nullsub_43_body(void);
u32 invalidate_anim_copy(BattleObject *obj, u32 previous_result);
EndAnimFlags end_object_current_anim(BattleObject *object, bool carry, bool overflow);
void battle_end_related_object_anims(BattleObject *obj);
u32 invalidate_anim_copy(BattleObject *obj, u32 previous_result);

/* Selectors of off_8011470 (an index; the ROM words, in order: 0x080c44d3, 0x080c44d3, 0x080114d5, 0x080114d5, 0x080114d5, 0x080114d5, 0x080114d5, 0x080114d5, 0x080114d5, 0x080c44d3, 0x080114d5, 0x080114d5, 0x080114d5, 0x080c44d3, 0x080ff669, 0x080114d5, 0x080c44d3, 0x080114d5, 0x080c44d3, 0x080c44d3, 0x080114d5, 0x080114d5, 0x080114d5, 0x080114d5, 0x080c46b7). */
enum {
    RUN_BATTLE_END_OBJECT_CURRENT_ANIM = 0,
    RUN_BATTLE_END_OBJECT_CURRENT_ANIM_1 = 1,
    RUN_NULLSUB_43_8011450 = 2,
    RUN_NULLSUB_43_3 = 3,
    RUN_NULLSUB_43_4 = 4,
    RUN_NULLSUB_43_5 = 5,
    RUN_NULLSUB_43_6 = 6,
    RUN_NULLSUB_43_7 = 7,
    RUN_NULLSUB_43_8 = 8,
    RUN_BATTLE_END_OBJECT_CURRENT_ANIM_9 = 9,
    RUN_NULLSUB_43_10 = 10,
    RUN_NULLSUB_43_11 = 11,
    RUN_NULLSUB_43_12 = 12,
    RUN_BATTLE_END_OBJECT_CURRENT_ANIM_13 = 13,
    RUN_BATTLE_END_RELATED_OBJECT_ANIMS = 14,
    RUN_NULLSUB_43_15_8011450 = 15,
    RUN_BATTLE_END_OBJECT_CURRENT_ANIM_16 = 16,
    RUN_NULLSUB_43_17_8011450 = 17,
    RUN_BATTLE_END_OBJECT_CURRENT_ANIM_18 = 18,
    RUN_BATTLE_END_OBJECT_CURRENT_ANIM_19 = 19,
    RUN_NULLSUB_43_20 = 20,
    RUN_NULLSUB_43_21 = 21,
    RUN_NULLSUB_43_22 = 22,
    RUN_NULLSUB_43_23_8011450 = 23,
    RUN_BATTLE_OBJECT_INVALIDATE_ANIM_COPY = 24,
};

/* End the animations of what the actor has linked to it: picked by the actor's AI index. Only actors of a type other
 * than 0 have linked objects. */
AiDispatchRegs run_ai_handler_battle_RunObjectActorEndHandler_8011450(BattleObject *object) {
    const AIData *aiData = object->AIDataPtr;
    u32 aiIndex = aiData->AIIndex;
    AiDispatchRegs dispatched = {.ai_index = aiIndex, .ai_data_address = (uintptr_t)aiData};
    if (aiData->ActorType == 0) {
        return dispatched;
    }
    switch (aiIndex) {
    case RUN_BATTLE_END_OBJECT_CURRENT_ANIM:
    case RUN_BATTLE_END_OBJECT_CURRENT_ANIM_1:
        end_object_current_anim(object->RelatedObject2Ptr, false, false);
        break;
    case RUN_NULLSUB_43_8011450:
    case RUN_NULLSUB_43_3:
    case RUN_NULLSUB_43_4:
    case RUN_NULLSUB_43_5:
    case RUN_NULLSUB_43_6:
    case RUN_NULLSUB_43_7:
    case RUN_NULLSUB_43_8:
        nullsub_43_body();
        break;
    case RUN_BATTLE_END_OBJECT_CURRENT_ANIM_9:
        end_object_current_anim(object->RelatedObject2Ptr, false, false);
        break;
    case RUN_NULLSUB_43_10:
    case RUN_NULLSUB_43_11:
    case RUN_NULLSUB_43_12:
        nullsub_43_body();
        break;
    case RUN_BATTLE_END_OBJECT_CURRENT_ANIM_13:
        end_object_current_anim(object->RelatedObject2Ptr, false, false);
        break;
    case RUN_BATTLE_END_RELATED_OBJECT_ANIMS:
        battle_end_related_object_anims(object);
        break;
    case RUN_NULLSUB_43_15_8011450:
        nullsub_43_body();
        break;
    case RUN_BATTLE_END_OBJECT_CURRENT_ANIM_16:
        end_object_current_anim(object->RelatedObject2Ptr, false, false);
        break;
    case RUN_NULLSUB_43_17_8011450:
        nullsub_43_body();
        break;
    case RUN_BATTLE_END_OBJECT_CURRENT_ANIM_18:
    case RUN_BATTLE_END_OBJECT_CURRENT_ANIM_19:
        end_object_current_anim(object->RelatedObject2Ptr, false, false);
        break;
    case RUN_NULLSUB_43_20:
    case RUN_NULLSUB_43_21:
    case RUN_NULLSUB_43_22:
    case RUN_NULLSUB_43_23_8011450:
        nullsub_43_body();
        break;
    case RUN_BATTLE_OBJECT_INVALIDATE_ANIM_COPY:
        invalidate_anim_copy(object->RelatedObject2Ptr, 0);
        break;
    default: /* past the handler table */
        break;
    }
    return dispatched;
}

/* battle_RunObjectActorEndHandler_8011450(r5 = battle object) */
Next battle_RunObjectActorEndHandler_8011450(void) {
    u32 saved_r5 = R5;
    AiDispatchRegs dispatched = run_ai_handler_battle_RunObjectActorEndHandler_8011450(G(BattleObject, R5));
    R1 = dispatched.ai_index, R2 = dispatched.ai_data_address;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}
