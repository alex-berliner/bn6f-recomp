/*
 * menu/navicust_programs.c
 * The effect of every NaviCust program on the navi stats.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── applyNavicustPrograms_813C684 ── */
void set_ncp_battery_stats(void);
void set_navicust_ncp_millions(void);
void set_jungle_ncp_navi_stat(void);
void raise_mega_folder_limit(void);
void raise_meg_folder_limit(void);
void raise_custom_level_navicust_NCP_Custom1(void);
void raise_custom_level(void);
void raise_attack_plus1_level(void);
void ncp_slip_runr_apply(void);
void ncp_add_hp_plus_400(void);
void navicust_ncp_collect(void);
void enable_rush_support(void);
u8 enable_auto_heal(void);
void do_nothing_813C808(void);
u8 *bust_pack(void);
void apply_tango_program(void);
void apply_speed_plus_one(void);
NaviStatsSlot apply_speed_max(void);
void apply_sneak_run_program(void);
NaviStatsSlot apply_shield_program(void);
void apply_reflect_program(void);
void apply_oil_body(void);
u8 *apply_numbr_opn(void);
void apply_ncp_poem(void);
NaviStatsSlot apply_ncp_humor(void);
void apply_ncp_fish(void);
NaviStatsSlot apply_ncp_chip_shuffle(void);
void apply_hp_plus_500(void);
void apply_hp_plus_50(void);
u32 apply_hp_plus_200(u16 *bonus);
void apply_gig_folder1(void);
void apply_fldr_pak2(void);
void apply_fldr_pak1(void);
void apply_first_barrier_program(void);
void apply_charge_plus_one(void);
NaviStatsSlot apply_charge_max_program(void);
u8 apply_bug_stop_program(void);
NaviStatsSlot apply_body_pack(void);
void apply_beat_program(void);
void apply_attack_max_program(void);
u8 *apply_anti_dmg_program(void);
void add_hp_plus_300(void);
void add_hp_plus_100(void);
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
u8 *work_area_ptr_2006CF8(void);
u32 navicust_program_table_address(void);
u8 *work_area_address(void);
Unk2004190Lookup toolkit_unk2004190_entry_ptr(u32 index);
u8 *battle_object_slot_address(u32 index);
u32 store_base_stat_plus_counter(void);
u32 clear_oversized_reg_chip(u32 untouched);
NaviStatsSlot apply_super_armor_program(void);
NaviStatsSlot install_float_shoes(void);
NaviStatsSlot install_air_shoes(void);
NaviStatsSlot set_under_shirt_navi_stat(void);

enum {
    PROGRAM_NOTHING,
    PROGRAM_SUPER_ARMOR,
    PROGRAM_CUSTOM_1,
    PROGRAM_CUSTOM_2,
    PROGRAM_MEG_FLDR_1,
    PROGRAM_MEG_FLDR_2,
    PROGRAM_GIG_FLDR_1,
    PROGRAM_FST_BARR,
    PROGRAM_SHIELD,
    PROGRAM_REFLECT,
    PROGRAM_ANTI_DMG,
    PROGRAM_FLOT_SHOE,
    PROGRAM_AIR_SHOES,
    PROGRAM_UNDER_SHT,
    PROGRAM_CHP_SHUFL,
    PROGRAM_NUMBR_OPN,
    PROGRAM_SNEAK_RUN,
    PROGRAM_OIL_BODY,
    PROGRAM_FISH,
    PROGRAM_BATTERY,
    PROGRAM_JUNGLE,
    PROGRAM_COLLECT,
    PROGRAM_MILLIONS,
    PROGRAM_HUMOR,
    PROGRAM_POEM,
    PROGRAM_SLIP_RUNR,
    PROGRAM_AUTO_HEAL,
    PROGRAM_BUST_PACK,
    PROGRAM_BODY_PACK,
    PROGRAM_FLDR_PAK_1,
    PROGRAM_FLDR_PAK_2,
    PROGRAM_BUG_STOP,
    PROGRAM_RUSH,
    PROGRAM_BEAT,
    PROGRAM_TANGO,
    PROGRAM_ATTACK_PLUS_1,
    PROGRAM_SPEED_PLUS_1,
    PROGRAM_CHARGE_PLUS_1,
    PROGRAM_ATTACK_MAX,
    PROGRAM_SPEED_MAX,
    PROGRAM_CHARG_MAX,
    PROGRAM_HP_PLUS_50,
    PROGRAM_HP_PLUS_100,
    PROGRAM_HP_PLUS_200,
    PROGRAM_HP_PLUS_300,
    PROGRAM_HP_PLUS_400,
    PROGRAM_HP_PLUS_500,
    ACTIVE_PROGRAMS = 7, /* placed on the command line */
    ACTIVE_KINDS_BYTES = 8,
    NAVICUST_CELLS = 0x31,
    PROGRAM_COLOUR_BITS = 2 /* the low bits of a program's number */
};

/* Give the Navi what the program does. */
static void apply_program(u32 program) {
    switch (program) {
    case PROGRAM_SUPER_ARMOR:
        apply_super_armor_program();
        break;
    case PROGRAM_CUSTOM_1:
        raise_custom_level_navicust_NCP_Custom1();
        break;
    case PROGRAM_CUSTOM_2:
        raise_custom_level();
        break;
    case PROGRAM_MEG_FLDR_1:
        raise_meg_folder_limit();
        break;
    case PROGRAM_MEG_FLDR_2:
        raise_mega_folder_limit();
        break;
    case PROGRAM_GIG_FLDR_1:
        apply_gig_folder1();
        break;
    case PROGRAM_FST_BARR:
        apply_first_barrier_program();
        break;
    case PROGRAM_SHIELD:
        apply_shield_program();
        break;
    case PROGRAM_REFLECT:
        apply_reflect_program();
        break;
    case PROGRAM_ANTI_DMG:
        apply_anti_dmg_program();
        break;
    case PROGRAM_FLOT_SHOE:
        install_float_shoes();
        break;
    case PROGRAM_AIR_SHOES:
        install_air_shoes();
        break;
    case PROGRAM_UNDER_SHT:
        set_under_shirt_navi_stat();
        break;
    case PROGRAM_CHP_SHUFL:
        apply_ncp_chip_shuffle();
        break;
    case PROGRAM_NUMBR_OPN:
        apply_numbr_opn();
        break;
    case PROGRAM_SNEAK_RUN:
        apply_sneak_run_program();
        break;
    case PROGRAM_OIL_BODY:
        apply_oil_body();
        break;
    case PROGRAM_FISH:
        apply_ncp_fish();
        break;
    case PROGRAM_BATTERY:
        set_ncp_battery_stats();
        break;
    case PROGRAM_JUNGLE:
        set_jungle_ncp_navi_stat();
        break;
    case PROGRAM_COLLECT:
        navicust_ncp_collect();
        break;
    case PROGRAM_MILLIONS:
        set_navicust_ncp_millions();
        break;
    case PROGRAM_HUMOR:
        apply_ncp_humor();
        break;
    case PROGRAM_POEM:
        apply_ncp_poem();
        break;
    case PROGRAM_SLIP_RUNR:
        ncp_slip_runr_apply();
        break;
    case PROGRAM_AUTO_HEAL:
        enable_auto_heal();
        break;
    case PROGRAM_BUST_PACK:
        bust_pack();
        break;
    case PROGRAM_BODY_PACK:
        apply_body_pack();
        break;
    case PROGRAM_FLDR_PAK_1:
        apply_fldr_pak1();
        break;
    case PROGRAM_FLDR_PAK_2:
        apply_fldr_pak2();
        break;
    case PROGRAM_BUG_STOP:
        apply_bug_stop_program();
        break;
    case PROGRAM_RUSH:
        enable_rush_support();
        break;
    case PROGRAM_BEAT:
        apply_beat_program();
        break;
    case PROGRAM_TANGO:
        apply_tango_program();
        break;
    case PROGRAM_ATTACK_PLUS_1:
        raise_attack_plus1_level();
        break;
    case PROGRAM_SPEED_PLUS_1:
        apply_speed_plus_one();
        break;
    case PROGRAM_CHARGE_PLUS_1:
        apply_charge_plus_one();
        break;
    case PROGRAM_ATTACK_MAX:
        apply_attack_max_program();
        break;
    case PROGRAM_SPEED_MAX:
        apply_speed_max();
        break;
    case PROGRAM_CHARG_MAX:
        apply_charge_max_program();
        break;
    case PROGRAM_HP_PLUS_50:
        apply_hp_plus_50();
        break;
    case PROGRAM_HP_PLUS_100:
        add_hp_plus_100();
        break;
    case PROGRAM_HP_PLUS_200:
        apply_hp_plus_200(eToolkit.Unk2004334_Ptr);
        break;
    case PROGRAM_HP_PLUS_300:
        add_hp_plus_300();
        break;
    case PROGRAM_HP_PLUS_400:
        ncp_add_hp_plus_400();
        break;
    case PROGRAM_HP_PLUS_500:
        apply_hp_plus_500();
        break;
    case PROGRAM_NOTHING:
    default:
        do_nothing_813C808();
        break;
    }
}

/* The program, with its colour, that a cell of a list stands for; 0 if the cell is empty. */
static u32 listed_program(u32 cell) {
    return cell == 0 ? 0 : *(const u16 *)toolkit_unk2004190_entry_ptr(cell - 1).entry_ptr;
}

static bool kind_is_active_after(u32 kind, u32 cell) {
    for (u32 i = cell + 1; i < ACTIVE_KINDS_BYTES; i++) {
        if (byte_2006DD8[i] == kind) {
            return true;
        }
    }
    return false;
}

/* Run the programs on the command line from the last to the first. Of several programs of one kind only one works. */
static void apply_active_programs(const u8 *cells) {
    for (s32 i = ACTIVE_PROGRAMS - 1; i >= 0; i--) {
        u32 program = listed_program(cells[i]);
        if (program == 0) {
            continue;
        }
        u32 kind = *battle_object_slot_address(program);
        if (kind != 0) {
            byte_2006DD8[i] = kind;
            if (kind_is_active_after(kind, i)) {
                continue;
            }
        }
        apply_program(program >> PROGRAM_COLOUR_BITS);
    }
}

static void apply_listed_programs(const u8 *cells) {
    for (u32 i = 0; i < NAVICUST_CELLS; i++) {
        u32 program = listed_program(cells[i]);
        if (program != 0) {
            apply_program(program >> PROGRAM_COLOUR_BITS);
        }
    }
}

/* Apply all programs of the Navi Customizer to the Navi's stats, then take out a chip that has become too large to be
 * the regular chip. */
void apply_navicust_programs_with_oversized_reg_chip(u32 *oversized_reg_chip) {
    zero_fill_bytes_ZeroFillByByte(byte_2006DD8, ACTIVE_KINDS_BYTES);
    apply_active_programs(work_area_ptr_2006CF8());
    apply_listed_programs((const u8 *)(uintptr_t)navicust_program_table_address());
    apply_listed_programs(work_area_address());
    *oversized_reg_chip = clear_oversized_reg_chip(store_base_stat_plus_counter());
}

/* applyNavicustPrograms_813C684() -> r2 */
Next applyNavicustPrograms_813C684(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    apply_navicust_programs_with_oversized_reg_chip(&R2);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── navicust_doNothingProgramHandler_813C808 ── */
/* Empty stub in the original game: does nothing. */
void do_nothing_813C808(void) {
}

/* navicust_doNothingProgramHandler_813C808() */
Next navicust_doNothingProgramHandler_813C808(void) {
    do_nothing_813C808();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SuperArmor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline NaviStatsSlot call_SetCurPETNaviStatsByte_navicust_NCP_SuperArmor(u32 navi_arg, u32 offset, u32 value) {
    return store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Navi stats byte that turns on Super Armor (no flinching when hit). */
enum { NAVI_STAT_SUPER_ARMOR = 0x23 };

/* NaviCust program "SuperArmor": enable Super Armor in the current PET navi's stats. */
NaviStatsSlot apply_super_armor_program(void) {
    return call_SetCurPETNaviStatsByte_navicust_NCP_SuperArmor(0, NAVI_STAT_SUPER_ARMOR, 1);
}

Next navicust_NCP_SuperArmor(void) {
    NaviStatsSlot result = apply_super_armor_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Custom1 ── */
enum {
    CUSTOM1_STAT = 0xA, /* navi stat raised by the Custom+1 program */
    CUSTOM1_STAT_MAX = 8
};

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Raise the current navi's Custom stat by one, capped at 8. */
void raise_custom_level_navicust_NCP_Custom1(void) {
    s32 custom = find_curpet_navi_stats_byte(0, CUSTOM1_STAT).value + 1;

    if (custom > CUSTOM1_STAT_MAX) {
        custom = CUSTOM1_STAT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, CUSTOM1_STAT, custom);
}

/* NaviCust "Custom +1" program. */
void apply_custom1_program(void) {
    raise_custom_level_navicust_NCP_Custom1();
}

/* navicust_NCP_Custom1(): also leaves the new Custom stat and the navi's stats record */
Next navicust_NCP_Custom1(void) {
    raise_custom_level_navicust_NCP_Custom1();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Custom2 ── */
enum {
    CUSTOM_LEVEL_STAT = offsetof(NaviStats, CustomLevel), /* which navi stat byte is raised */
    CUSTOM_LEVEL_BONUS = 2,                               /* what this NaviCust program adds to the custom level */
    CUSTOM_LEVEL_MAX = 8                                  /* the raised custom level is capped here */
};

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Raises the selected PET navi's CustomLevel stat by 2, capped at 8. */
void raise_custom_level(void) {
    u32 level = find_curpet_navi_stats_byte(0, CUSTOM_LEVEL_STAT).value + CUSTOM_LEVEL_BONUS;
    if (level > CUSTOM_LEVEL_MAX) {
        level = CUSTOM_LEVEL_MAX;
    }
    store_cur_pet_navi_stats_byte(0, CUSTOM_LEVEL_STAT, level);
}

void navicust_NCP_Custom2_update(void) {
    raise_custom_level();
}

/* navicust_NCP_Custom2(void) at 0x0813C838: leaves the stored level and the navi's stats record. */
Next navicust_NCP_Custom2(void) {
    raise_custom_level();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_MegFldr1 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    MEG_FOLDER_STAT = 0xB, /* navi stat: number of MegaChips the folder may hold */
    MEG_FOLDER_STAT_MAX = 10
};

/* Raise the current navi's MegaChip folder limit by one, capped at 10. */
void raise_meg_folder_limit(void) {
    s32 limit = find_curpet_navi_stats_byte(0, MEG_FOLDER_STAT).value + 1;

    if (limit > MEG_FOLDER_STAT_MAX) {
        limit = MEG_FOLDER_STAT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, MEG_FOLDER_STAT, limit);
}

/* NaviCust program MegFldr1. */
void apply_meg_folder_1(void) {
    raise_meg_folder_limit();
}

Next navicust_NCP_MegFldr1(void) {
    raise_meg_folder_limit();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_MegFldr2 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STAT_MEGA_FOLDER_LIMIT = 0x0B, /* stat byte raised by the MegFldr2 program */
    MEGFLDR2_BONUS = 2,
    MEGA_FOLDER_LIMIT_MAX = 10
};

/* NaviCust program MegFldr2: raise the current Navi's Mega Chip folder limit
 * by 2, capped at 10. */
void raise_mega_folder_limit(void) {
    s32 limit = find_curpet_navi_stats_byte(0, NAVI_STAT_MEGA_FOLDER_LIMIT).value + MEGFLDR2_BONUS;

    if (limit > MEGA_FOLDER_LIMIT_MAX) {
        limit = MEGA_FOLDER_LIMIT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, NAVI_STAT_MEGA_FOLDER_LIMIT, limit);
}

void apply_megfldr2(void) {
    raise_mega_folder_limit();
}

Next navicust_NCP_MegFldr2(void) {
    raise_mega_folder_limit();
    RETURN_TO_CALLER();
}

/* ── navicust_GigFldr1 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* NaviStats byte that the GigFldr1 program raises: the folder's Giga chip limit */
enum { GIGFLDR1_STAT_GIGA_LIMIT = 0xC, GIGFLDR1_GIGA_LIMIT_MAX = 10 };

/* The new Giga chip limit and the navi stats record it was written to. */

/* NaviCust program GigFldr1: allow one more Giga chip in the folder, capped at 10. */
void apply_gig_folder1(void) {
    s32 limit = find_curpet_navi_stats_byte(0, GIGFLDR1_STAT_GIGA_LIMIT).value + 1;

    if (limit > GIGFLDR1_GIGA_LIMIT_MAX) {
        limit = GIGFLDR1_GIGA_LIMIT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, GIGFLDR1_STAT_GIGA_LIMIT, limit);
}

Next navicust_GigFldr1(void) {
    apply_gig_folder1();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_FstBarr ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_FstBarr(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Arguments to SetCurPETNaviStatsByte for the First Barrier program */
enum {
    FSTBARR_SET_STATS_ARG0 = 0, /* first argument of the stat setter */
    FSTBARR_STAT_OFFSET = 6,    /* navi stat byte that this program turns on */
    FSTBARR_STAT_ENABLED = 1
};

/* NaviCust "FstBarr" program: flag the current navi as having First Barrier. */
void apply_first_barrier_program(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_FstBarr(FSTBARR_SET_STATS_ARG0, FSTBARR_STAT_OFFSET, FSTBARR_STAT_ENABLED);
}

Next navicust_NCP_FstBarr(void) {
    apply_first_barrier_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Shield ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    SHIELD_NAVI = 0,              /* navi argument of the stats store */
    SHIELD_NAVI_STAT = 7,         /* navi stat field the Shield program overrides */
    SHIELD_NAVI_STAT_VALUE = 0x3B /* value that selects the Shield ability */
};

/* NaviCust "Shield" program: store the Shield ability in the current PET navi's stats.
 * Returns where the navi's stats record is. */
NaviStatsSlot apply_shield_program(void) {
    return store_cur_pet_navi_stats_byte(SHIELD_NAVI, SHIELD_NAVI_STAT, SHIELD_NAVI_STAT_VALUE);
}

Next navicust_NCP_Shield(void) {
    NaviStatsSlot slot = apply_shield_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Reflect ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* NaviCust "Reflect" program: arguments of the navi stats write. */
enum {
    REFLECT_NAVI_ARG = 0,     /* navi argument of the stats write */
    REFLECT_STAT_FIELD = 7,   /* navi stat byte the program changes */
    REFLECT_STAT_VALUE = 0x8B /* value that grants Reflect */
};

/* What applying the program hands back to its caller. */

/* Apply the Reflect program to the current PET navi's stats. */
void apply_reflect_program(void) {
    store_cur_pet_navi_stats_byte(REFLECT_NAVI_ARG, REFLECT_STAT_FIELD, REFLECT_STAT_VALUE);
}

Next navicust_NCP_Reflect(void) {
    apply_reflect_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AntiDmg ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Arguments of the stats write made by the AntiDmg NaviCust program. */
enum { ANTI_DMG_STATS_NAVI_ARG = 0, ANTI_DMG_STATS_FIELD = 0x07, ANTI_DMG_STATS_VALUE = 0x3D };

/* Apply the AntiDmg NaviCust program: set navi stats byte 0x07 of the current PET navi to 0x3D.
 * Returns the address of that navi's stats record. */
u8 *apply_anti_dmg_program(void) {
    NaviStatsSlot slot =
        store_cur_pet_navi_stats_byte(ANTI_DMG_STATS_NAVI_ARG, ANTI_DMG_STATS_FIELD, ANTI_DMG_STATS_VALUE);
    return slot.entry;
}

/* navicust_NCP_AntiDmg() -> r2 = value written, r3 = navi stats record */
Next navicust_NCP_AntiDmg(void) {
    R3 = (u32)(uintptr_t)apply_anti_dmg_program();
    R2 = ANTI_DMG_STATS_VALUE;
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_FlotShoe ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline NaviStatsSlot call_SetCurPETNaviStatsByte_navicust_NCP_FlotShoe(u32 navi_arg, u32 offset, u32 value) {
    return store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* NaviCust program "FlotShoe": give the current PET navi the Float Shoes ability
 * (its FloatShoes stat byte is set to 1).
 * SetCurPETNaviStatsByte takes the byte's offset inside NaviStats, so the offset
 * comes from the struct member rather than a named constant. */
NaviStatsSlot install_float_shoes(void) {
    return call_SetCurPETNaviStatsByte_navicust_NCP_FlotShoe(0, __builtin_offsetof(struct NaviStats, FloatShoes), 1);
}

Next navicust_NCP_FlotShoe(void) {
    NaviStatsSlot result = install_float_shoes();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AirShoes ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline NaviStatsSlot call_SetCurPETNaviStatsByte_navicust_NCP_AirShoes(u32 navi_arg, u32 offset, u32 value) {
    return store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* NaviCust program "AirShoes": give the current PET Navi the Air Shoes ability. */
NaviStatsSlot install_air_shoes(void) {
    return call_SetCurPETNaviStatsByte_navicust_NCP_AirShoes(0, offsetof(NaviStats, AirShoes), 1);
}

/* navicust_NCP_AirShoes(); the callee's results and flags are left as SetCurPETNaviStatsByte returns them */
Next navicust_NCP_AirShoes(void) {
    NaviStatsSlot result = install_air_shoes();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_UnderSht ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline NaviStatsSlot call_SetCurPETNaviStatsByte_navicust_NCP_UnderSht(u32 navi_arg, u32 offset, u32 value) {
    return store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* set_under_shirt_navi_stat: sets the under-shirt byte in the stat record of the
 * currently selected navi to 1. The callee takes the byte offset of the field
 * within the record, so the offset comes from the struct type. The callee's
 * result registers and flags are left as they are, as in the original. */
NaviStatsSlot set_under_shirt_navi_stat(void) {
    return call_SetCurPETNaviStatsByte_navicust_NCP_UnderSht(0, offsetof(struct NaviStats, UnderShirt), 1);
}

/* navicust_NCP_UnderSht: thin adapter, returns to the caller. */
Next navicust_NCP_UnderSht(void) {
    NaviStatsSlot result = set_under_shirt_navi_stat();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_ChpShufl ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STAT_CHIP_SHUFFLE = 0x60, /* offset of the navi stats byte that records the ChpShufl program */
    CHIP_SHUFFLE_ENABLED = 1
};

/* ChpShufl NaviCust program: enable chip shuffle for the current PET navi.
 * Returns the stats slot of the navi that was written. */
NaviStatsSlot apply_ncp_chip_shuffle(void) {
    /* first argument is 0, as in the original */
    return store_cur_pet_navi_stats_byte(0, NAVI_STAT_CHIP_SHUFFLE, CHIP_SHUFFLE_ENABLED);
}

Next navicust_NCP_ChpShufl(void) {
    NaviStatsSlot slot = apply_ncp_chip_shuffle();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_NumbrOpn ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STAT_NUMBER_OPEN = 0x61, /* Navi stat byte set by the NumbrOpn (Number Open) NaviCust program */
    NUMBER_OPEN_ENABLED = 1,
};

/* Install the NumbrOpn NaviCust program: switch its stat on for the current PET Navi.
 * Returns the address of that Navi's stats record. */
u8 *apply_numbr_opn(void) {
    return store_cur_pet_navi_stats_byte(0, NAVI_STAT_NUMBER_OPEN, NUMBER_OPEN_ENABLED).entry;
}

/* navicust_NCP_NumbrOpn() -> r2 = the value stored, r3 = the Navi's stats record */
Next navicust_NCP_NumbrOpn(void) {
    R3 = (u32)(uintptr_t)apply_numbr_opn();
    R2 = NUMBER_OPEN_ENABLED;
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SneakRun ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Navi stats byte switched on by the SneakRun NaviCust program. */
enum { NAVI_STAT_SNEAK_RUN = 0x1E, SNEAK_RUN_ENABLED = 1 };

/* What applying the program wrote: the flag value and the stats record of the navi that received it. */

/* NaviCust program "SneakRun": enable its flag in the current PET navi's stats. */
void apply_sneak_run_program(void) {
    store_cur_pet_navi_stats_byte(0, NAVI_STAT_SNEAK_RUN, SNEAK_RUN_ENABLED);
}

Next navicust_NCP_SneakRun(void) {
    apply_sneak_run_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_OilBody ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_OilBody(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

enum {
    NAVI_STATS_OIL_BODY_BYTE_OFFSET = 0x27, /* NaviStats byte written by the OilBody program */
    NAVI_STATS_OIL_BODY_VALUE = 2,          /* value written into that byte */
};

/* NaviCust program "OilBody": sets byte 0x27 of the current PET Navi's stats to 2. */
void apply_oil_body(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_OilBody(0, NAVI_STATS_OIL_BODY_BYTE_OFFSET, NAVI_STATS_OIL_BODY_VALUE);
}

Next navicust_NCP_OilBody(void) {
    apply_oil_body();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Fish ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_Fish(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

enum {
    FISH_STAT_OFFSET = 0x27, /* navi stats byte that the Fish program sets */
    FISH_STAT_VALUE = 4
};

/* NaviCust "Fish" program: set its byte in the current PET navi's stats.
 * The first argument of SetCurPETNaviStatsByte is passed as 0, as in the original. */
void apply_ncp_fish(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Fish(0, FISH_STAT_OFFSET, FISH_STAT_VALUE);
}

Next navicust_NCP_Fish(void) {
    apply_ncp_fish();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Battery ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Byte offset of the navi stat changed by this NaviCust program, and the value it is set to. */
enum {
    NCP_BATTERY_STAT_OFFSET = 0x27, /* offset of the stat byte in the NaviStats record */
    NCP_BATTERY_STAT_VALUE = 8,     /* new value of that stat byte */
};

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_Battery(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Sets the NCP battery navicust stats: the stat byte at NCP_BATTERY_STAT_OFFSET
 * of the currently selected navi is set to NCP_BATTERY_STAT_VALUE. */
void set_ncp_battery_stats(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Battery(0, NCP_BATTERY_STAT_OFFSET, NCP_BATTERY_STAT_VALUE);
}

/* navicust_NCP_Battery: no inputs or outputs. */
Next navicust_NCP_Battery(void) {
    set_ncp_battery_stats();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Jungle ── */
/* PET navi stat byte this NaviCust program sets, and the value it sets. */
enum {
    NAVI_STAT_JUNGLE_NCP_OFFSET = 0x27,
    NAVI_STAT_JUNGLE_NCP_VALUE = 0x10,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_Jungle(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* navicust_NCP_Jungle: sets the jungle NaviCust stat byte of the selected navi
 * to its jungle value, with the first argument 0.
 * Takes no inputs and returns nothing; the original's r0-r3 are clobbered anyway. */
void set_jungle_ncp_navi_stat(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Jungle(0, NAVI_STAT_JUNGLE_NCP_OFFSET, NAVI_STAT_JUNGLE_NCP_VALUE);
}

/* navicust_NCP_Jungle: no inputs, no outputs. */
Next navicust_NCP_Jungle(void) {
    set_jungle_ncp_navi_stat();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Collect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_navicust_NCP_Collect(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_Collect(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Navi-stats record: the byte holding the NCP-collected flag, and the bit that marks it. */
enum {
    NAVI_STATS_NCP_FLAGS_OFFSET = 0x26,
    NAVI_STATS_NCP_COLLECTED_BIT = 0x02,
};

/* navicust_NCP_Collect: set the NCP-collected bit in the PET navi-stats byte, keeping the other bits. */
void navicust_ncp_collect(void) {
    u32 stats = call_GetCurPETNaviStatsByte_navicust_NCP_Collect(0, NAVI_STATS_NCP_FLAGS_OFFSET);
    call_SetCurPETNaviStatsByte_navicust_NCP_Collect(0, NAVI_STATS_NCP_FLAGS_OFFSET,
                                                     NAVI_STATS_NCP_COLLECTED_BIT | stats);
}

/* navicust_NCP_Collect has no register outputs and leaves the flags to its callee. */
Next navicust_NCP_Collect(void) {
    navicust_ncp_collect();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Millions ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_Millions(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* NaviStats byte index for the NCP Millions flag. */
enum { NAVI_STAT_BYTE_NCP_MILLIONS = 0x33 };

/* Sets NaviStats byte NAVI_STAT_BYTE_NCP_MILLIONS of the navi selected in the PET to 1.
 * Returns nothing; the callee's results are discarded. */
void set_navicust_ncp_millions(void) {
    call_SetCurPETNaviStatsByte_navicust_NCP_Millions(0, NAVI_STAT_BYTE_NCP_MILLIONS, 1);
}

/* navicust_NCP_Millions: 0813C9B0, bn6f asm37_0.s:2696 (no register outputs) */
Next navicust_NCP_Millions(void) {
    set_navicust_ncp_millions();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Humor ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Navi stats byte switched on by the Humor program. */
enum { NCP_HUMOR_STAT_OFFSET = 0x25, NCP_HUMOR_ENABLED = 1 };

/* NaviCust program "Humor": turn on its flag in the current PET Navi's stats. */
NaviStatsSlot apply_ncp_humor(void) {
    return store_cur_pet_navi_stats_byte(0, NCP_HUMOR_STAT_OFFSET, NCP_HUMOR_ENABLED);
}

/* navicust_NCP_Humor(): leaves the stored value and the address of the Navi's stats record for the caller. */
Next navicust_NCP_Humor(void) {
    NaviStatsSlot slot = apply_ncp_humor();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Poem ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STAT_POEM = 0x5F, /* Navi stat byte set by the Poem NaviCust program */
    NCP_POEM_ENABLED = 1
};

/* NaviCust program "Poem": turn on its flag in the current PET Navi's stats. */
void apply_ncp_poem(void) {
    store_cur_pet_navi_stats_byte(0, NAVI_STAT_POEM, NCP_POEM_ENABLED);
}

Next navicust_NCP_Poem(void) {
    apply_ncp_poem();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SlipRunr ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* NaviCust program "SlipRunner": turn the program on in the current PET's
 * stats (SetCurPETNaviStatsByte(0, 0x35, 1)). r10 is untouched and flows
 * through to SetCurPETNaviStatsByte, which reads it as its hidden argument. */
enum {
    NAVI_STAT_SLIP_RUNNER_FLAG = 0x35 /* byte in the navi stats that enables SlipRunner */
};

void ncp_slip_runr_apply(void) {
    call_SetCurPETNaviStatsByte(0, NAVI_STAT_SLIP_RUNNER_FLAG, 1);
}

/* inputs: r10 lr; outputs: -; clobbers: nz c v r0 r1 r2 r3 lr */
Next navicust_NCP_SlipRunr(void) {
    ncp_slip_runr_apply();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AutoHeal ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Navi stats byte that the AutoHeal NaviCust program turns on */
enum { NAVI_STAT_AUTO_HEAL = 0x36 };

/* NaviCust program "AutoHeal": enable the AutoHeal ability in the current
 * PET Navi's stats. */
u8 enable_auto_heal(void) {
    u8 result;

    result = 1;
    store_cur_pet_navi_stats_byte(0, NAVI_STAT_AUTO_HEAL, result);
    return result;
}

Next navicust_NCP_AutoHeal(void) {
    u8 result = enable_auto_heal();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_BustPack ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* The three stat bytes that BustPack raises, and by how much. */
enum { BUSTER_FIRST_STAT = 1, BUSTER_LAST_STAT = 3, BUST_PACK_BONUS = 3, BUSTER_STAT_MAX = 4 };

/* BustPack: raise each of MegaMan's three buster stats by 3, up to 4. Returns the last stat's address. */
u8 *bust_pack(void) {
    u8 *entry = NULL;

    for (u32 stat = BUSTER_FIRST_STAT; stat <= BUSTER_LAST_STAT; stat++) {
        u32 value = find_curpet_navi_stats_byte(0, stat).value + BUST_PACK_BONUS;
        if (value > BUSTER_STAT_MAX) {
            value = BUSTER_STAT_MAX;
        }
        entry = store_cur_pet_navi_stats_byte(0, stat, value).entry;
    }
    return entry;
}

/* navicust_NCP_BustPack() -> r3 = address of the last stat */
Next navicust_NCP_BustPack(void) {
    R3 = (u32)(uintptr_t)bust_pack();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_BodyPack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot apply_super_armor_program(void);
/* generated wrapper: navicust_NCP_SuperArmor calls its typed function apply_super_armor_program directly (C values, no guest registers) */
static inline void call_navicust_NCP_SuperArmor(void) {
    apply_super_armor_program();
}

NaviStatsSlot install_float_shoes(void);
/* generated wrapper: navicust_NCP_FlotShoe calls its typed function install_float_shoes directly (C values, no guest registers) */
static inline void call_navicust_NCP_FlotShoe(void) {
    install_float_shoes();
}

NaviStatsSlot install_air_shoes(void);
/* generated wrapper: navicust_NCP_AirShoes calls its typed function install_air_shoes directly (C values, no guest registers) */
static inline void call_navicust_NCP_AirShoes(void) {
    install_air_shoes();
}

NaviStatsSlot set_under_shirt_navi_stat(void);
/* generated wrapper: navicust_NCP_UnderSht calls its typed function set_under_shirt_navi_stat directly (C values, no guest registers) */
static inline NaviStatsSlot call_navicust_NCP_UnderSht(void) {
    return set_under_shirt_navi_stat();
}

/* Body Pack: a NaviCust program that grants the effects of four others,
 * applied in this order: SuperArmor, FloatShoes, AirShoes and UnderShirt. */
NaviStatsSlot apply_body_pack(void) {
    call_navicust_NCP_SuperArmor();
    call_navicust_NCP_FlotShoe();
    call_navicust_NCP_AirShoes();
    return call_navicust_NCP_UnderSht();
}

/* navicust_NCP_BodyPack(r10 = toolkit) */
Next navicust_NCP_BodyPack(void) {
    NaviStatsSlot slot = apply_body_pack();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_FldrPak1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_meg_folder_1(void);
/* generated wrapper: navicust_NCP_MegFldr1 calls its typed function apply_meg_folder_1 directly (C values, no guest registers) */
static inline void call_navicust_NCP_MegFldr1(void) {
    apply_meg_folder_1();
}

void apply_custom1_program(void);
/* generated wrapper: navicust_NCP_Custom1 calls its typed function apply_custom1_program directly (C values, no guest registers) */
static inline void call_navicust_NCP_Custom1(void) {
    apply_custom1_program();
}

/* NaviCust program "FldrPak1": a bundle that grants the effects of
 * MegFldr1 followed by Custom1. */
void apply_fldr_pak1(void) {
    call_navicust_NCP_MegFldr1();
    call_navicust_NCP_Custom1();
}

/* navicust_NCP_FldrPak1(r10 = toolkit); r0-r3 and flags are left as Custom1 leaves them */
Next navicust_NCP_FldrPak1(void) {
    apply_fldr_pak1();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_FldrPak2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void apply_megfldr2(void);
/* generated wrapper: navicust_NCP_MegFldr2 calls its typed function apply_megfldr2 directly (C values, no guest registers) */
static inline void call_navicust_NCP_MegFldr2(void) {
    apply_megfldr2();
}

void navicust_NCP_Custom2_update(void);
/* generated wrapper: navicust_NCP_Custom2 calls its typed function navicust_NCP_Custom2_update directly (C values, no guest registers) */
static inline void call_navicust_NCP_Custom2(void) {
    navicust_NCP_Custom2_update();
}

/* NaviCust program "FldrPak2": a bundle that applies the MegaFolder 2 effect,
 * then the Custom 2 effect. Registers and flags are left as Custom 2 leaves them. */
void apply_fldr_pak2(void) {
    call_navicust_NCP_MegFldr2();
    call_navicust_NCP_Custom2();
}

Next navicust_NCP_FldrPak2(void) {
    apply_fldr_pak2();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_BugStop ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* NaviCust program "BugStop": set byte 0x1F of the current PET navi's stats to 1. */
enum { NAVI_STAT_BUG_STOP = 0x1F };

u8 apply_bug_stop_program(void) {
    u8 result;

    result = 1;
    store_cur_pet_navi_stats_byte(0, NAVI_STAT_BUG_STOP, result);
    return result;
}

Next navicust_NCP_BugStop(void) {
    u8 result = apply_bug_stop_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Rush ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Navi stats byte 0x0D holds the support-program flags; bit 0 is set by the Rush NaviCust part. */
enum { NCP_STATS_NAVI = 0, NCP_STAT_SUPPORT_FLAGS = 0x0D, NCP_SUPPORT_RUSH = 0x01 };

/* layout as this function uses it: the flags byte it stored and the stats record it went into */

/* NaviCust part "Rush": turn on Rush support in the current PET's navi stats. */
void enable_rush_support(void) {
    u32 support_flags = find_curpet_navi_stats_byte(NCP_STATS_NAVI, NCP_STAT_SUPPORT_FLAGS).value | NCP_SUPPORT_RUSH;
    store_cur_pet_navi_stats_byte(NCP_STATS_NAVI, NCP_STAT_SUPPORT_FLAGS, support_flags);
}

Next navicust_NCP_Rush(void) {
    enable_rush_support();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Beat ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Navi stats byte that the Beat NaviCust program marks, and Beat's bit in it. */
enum { NAVI_STAT_SUPPORT_PROGRAMS = 0x0D, SUPPORT_PROGRAM_BEAT = 0x02 };

/* NaviCust "Beat" program: set Beat's bit in the current navi's stats,
 * keeping the other bits of that byte. */
void apply_beat_program(void) {
    u32 programs = find_curpet_navi_stats_byte(0, NAVI_STAT_SUPPORT_PROGRAMS).value | SUPPORT_PROGRAM_BEAT;
    store_cur_pet_navi_stats_byte(0, NAVI_STAT_SUPPORT_PROGRAMS, programs);
}

Next navicust_NCP_Beat(void) {
    apply_beat_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_Tango ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Byte of the current navi's stats that holds NaviCust program flags, and Tango's bit in it. */
enum { TANGO_STATS_BYTE = 0x0D, TANGO_STATS_FLAG = 0x04 };

/* What applying the program leaves behind for the caller. */

/* NaviCust program "Tango": turn on its flag in the current PET navi's stats,
 * keeping the other bits of that byte. */
void apply_tango_program(void) {
    u32 program_flags = find_curpet_navi_stats_byte(0, TANGO_STATS_BYTE).value | TANGO_STATS_FLAG;
    store_cur_pet_navi_stats_byte(0, TANGO_STATS_BYTE, program_flags);
}

Next navicust_NCP_Tango(void) {
    apply_tango_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AttackPlus1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Max Attack+1 NCP level: the NCP stops being upgraded at this value. */
enum { ATTACK_PLUS1_MAX_LEVEL = 4 };

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_navicust_NCP_AttackPlus1(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_navicust_NCP_AttackPlus1(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* navicust_NCP_AttackPlus1: raise the stored Attack+1 NCP level by one, capped at the max level.
 * Arguments (0, 1) select the same stat byte for both the read and the write. */
void raise_attack_plus1_level(void) {
    u32 current_level = call_GetCurPETNaviStatsByte_navicust_NCP_AttackPlus1(0, 1);
    u32 next_level = current_level + 1;
    if ((s32)next_level > ATTACK_PLUS1_MAX_LEVEL) {
        next_level = ATTACK_PLUS1_MAX_LEVEL;
    }
    call_SetCurPETNaviStatsByte_navicust_NCP_AttackPlus1(0, 1, next_level);
}

/* navicust_NCP_AttackPlus1 (0813CADC): no register outputs; all of r0-r3 are clobbered. */
Next navicust_NCP_AttackPlus1(void) {
    raise_attack_plus1_level();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SpeedPlus1 ── */
/* NaviStats: the speed stat is byte 2 of the navi record; Speed Plus 1 stops at 4. */
enum {
    NAVI_SPEED_STAT_OFFSET = 2,
    NAVI_SPEED_STAT_CAP = 4,
};

NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Speed Plus 1 NCP: raise the current PET navi speed stat byte by one, capped at 4.
 * Navi 0 is the one currently selected on the PET. */
void apply_speed_plus_one(void) {
    s32 new_speed = find_curpet_navi_stats_byte(0, NAVI_SPEED_STAT_OFFSET).value + 1;
    if (new_speed > NAVI_SPEED_STAT_CAP) {
        new_speed = NAVI_SPEED_STAT_CAP;
    }
    store_cur_pet_navi_stats_byte(0, NAVI_SPEED_STAT_OFFSET, new_speed);
}

/* navicust_NCP_SpeedPlus1: 0813CAF8-0813CB14 THUMB */
Next navicust_NCP_SpeedPlus1(void) {
    apply_speed_plus_one();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_ChargePlus1 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    CHARGE_STAT_OFFSET = 3, /* navi stats byte raised by the Charge+1 program */
    CHARGE_STAT_MAX = 4
};

/* NaviCust "Charge +1": raise the current PET navi's Charge stat by one, up to 4. */
void apply_charge_plus_one(void) {
    s32 charge = find_curpet_navi_stats_byte(0, CHARGE_STAT_OFFSET).value + 1;

    if (charge > CHARGE_STAT_MAX) {
        charge = CHARGE_STAT_MAX;
    }

    store_cur_pet_navi_stats_byte(0, CHARGE_STAT_OFFSET, charge);
}

Next navicust_NCP_ChargePlus1(void) {
    apply_charge_plus_one();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_AttckMAX ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    ATTCK_MAX_NAVI = 0,        /* navi stats entry 0 (MegaMan) */
    ATTCK_MAX_STAT_ATTACK = 1, /* byte offset of the buster Attack stat */
    ATTCK_MAX_LEVEL = 4        /* highest stored Attack value */
};

/* NaviCust "AttckMAX" program: raise MegaMan's buster Attack to its maximum. */
void apply_attack_max_program(void) {
    store_cur_pet_navi_stats_byte(ATTCK_MAX_NAVI, ATTCK_MAX_STAT_ATTACK, ATTCK_MAX_LEVEL);
}

Next navicust_NCP_AttckMAX(void) {
    apply_attack_max_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_SpeedMAX ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STAT_SPEED = 2, /* byte of the navi's stats that holds the Speed level */
    NAVI_SPEED_MAX = 4   /* the Speed level SpeedMAX gives */
};

/* NaviCust program "SpeedMAX": set the current PET navi's Speed to its maximum.
 * Returns where the stats writer stored it. */
NaviStatsSlot apply_speed_max(void) {
    return store_cur_pet_navi_stats_byte(0, NAVI_STAT_SPEED, NAVI_SPEED_MAX);
}

Next navicust_NCP_SpeedMAX(void) {
    NaviStatsSlot slot = apply_speed_max();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_ChargMAX ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* NaviCust "ChargeMAX" program values */
enum {
    CHARGMAX_STAT_ARG0 = 0,   /* navi argument of the PET stats writer, always 0 here */
    CHARGMAX_STAT_CHARGE = 3, /* Navi stat byte: buster Charge level */
    CHARGMAX_CHARGE_LEVEL = 4 /* highest Charge level (zero-based) */
};

/* ChargeMAX program: max out the buster's Charge stat of the current PET Navi.
 * Returns the location of the Navi's stats record. */
NaviStatsSlot apply_charge_max_program(void) {
    return store_cur_pet_navi_stats_byte(CHARGMAX_STAT_ARG0, CHARGMAX_STAT_CHARGE, CHARGMAX_CHARGE_LEVEL);
}

Next navicust_NCP_ChargMAX(void) {
    NaviStatsSlot slot = apply_charge_max_program();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus50 ── */
#define HP_PLUS_50_AMOUNT 0x32

/* NaviCust program "HP+50": add 50 to the HP bonus, the first halfword of the
 * stats block the toolkit points to. */
void apply_hp_plus_50(void) {

    u16 *hpBonus = eToolkit.Unk2004334_Ptr;

    *hpBonus += HP_PLUS_50_AMOUNT;
}

/* navicust_NCP_HPPlus50 */
Next navicust_NCP_HPPlus50(void) {
    apply_hp_plus_50();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus100 ── */
#define HP_PLUS_100_BONUS 100

/* NaviCust "HP+100" program: raise the HP bonus halfword by 100. */
void add_hp_plus_100(void) {

    u16 *hpBonus = eToolkit.Unk2004334_Ptr;

    *hpBonus += HP_PLUS_100_BONUS;
}

/* navicust_NCP_HPPlus100: no arguments and no results. */
Next navicust_NCP_HPPlus100(void) {
    add_hp_plus_100();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus200 ── */
#define HP_PLUS_200_BONUS 200

/* Add the HP+200 program's bonus to the accumulated HP bonus. */
u32 apply_hp_plus_200(u16 *bonus) {
    u32 update;

    update = *bonus;
    *bonus = update + HP_PLUS_200_BONUS;
    return update;
}

Next navicust_NCP_HPPlus200(void) {
    /* pointer field Unk2004334_Ptr is still u32 */
    u32 update = apply_hp_plus_200(eToolkit.Unk2004334_Ptr);
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus300 ── */
#define NCP_HP_PLUS_300_BONUS 0x12C

/* NaviCust program "HP+300": add 300 to the accumulated max HP bonus. */
void add_hp_plus_300(void) {
    u16 *hpBonus = eToolkit.Unk2004334_Ptr;

    *hpBonus += NCP_HP_PLUS_300_BONUS;
}

Next navicust_NCP_HPPlus300(void) {
    add_hp_plus_300();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus400 ── */
/* Navicust program "HP+400": add 400 to the current max-HP bonus.
 * The bonus is the halfword that the toolkit's Unk2004334_Ptr field points to. */
enum {
    MAX_HP_PROGRAM_BONUS = 400 /* max HP granted by this Navicust program */
};

void ncp_add_hp_plus_400(void) {
    /* The G() stays until the header types this field: it is the only source of the bonus address. */
    u16 *maxHpBonus = eToolkit.Unk2004334_Ptr;

    *maxHpBonus += MAX_HP_PROGRAM_BONUS;
}

/* navicust_NCP_HPPlus400() -> nothing */
Next navicust_NCP_HPPlus400(void) {
    ncp_add_hp_plus_400();
    RETURN_TO_CALLER();
}

/* ── navicust_NCP_HPPlus500 ── */
#define NCP_HPPLUS500_BONUS 500

/* NaviCust program "HP+500": add 500 to the accumulated HP bonus (only the low 16 bits are kept). */
void apply_hp_plus_500(void) {
    u16 *hp_bonus = eToolkit.Unk2004334_Ptr;

    *hp_bonus += NCP_HPPLUS500_BONUS;
}

/* navicust_NCP_HPPlus500 -> the 500 bonus constant */
Next navicust_NCP_HPPlus500(void) {
    apply_hp_plus_500();
    RETURN_TO_CALLER();
}

/* ── pet_processPETNaviStatSlots_813CBCC ── */
EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
u32 cur_pet_navi_stat_1f_is_one(void);
void zero_stat_slot_buffer(void);
u32 get_unk200431c_byte_capped3(u32 index);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
u8 set_curNaviStatsFlag31(void);
NaviStatsSlot set_cur_navi_pet_bug_flag(u8 value);
u32 reset_cur_navi_stats_byte19(void);
NaviStatsSlot reset_cur_navi_round_stats(u32 *clear_arg);
u8 *clear_cur_navi_round_and_battle_flags(void);
u32 set_cur_navi_stats_byte63(void);
NaviStatsSlot clear_cur_navi_stats_byte63(void);
u32 clear_cur_navi_stats_byte63_sub_813CD70(void);
u8 clear_selected_pet_navi_stats(void);
NaviStatsSlot set_cur_navi_stat_flag_on(void);
NaviStatsSlot pet_select_bug_stat_slot_mode1(void);
Sub813CDC0Result sub_813CDC0_body(u32 first_word, u32 second_word);
NaviStatsSlot run_sub_813CDD8_with_defaults(void);
NaviStatsSlot set_navi_stats_byte_0d_to_ff(void);
void increment_navi_stats_byte18(void);
void increment_navi_stats_byte18_by_2(void);
void add_three_to_navi_stats_byte18(void);
u32 sub_813CE4C_typed(void);
u32 sub_813CE56_typed(void);
u32 sub_813CE60_typed(void);
u32 set_cur_navi_stat_1a(void);
u8 *reset_selected_pet_navi_stat(void);

/* EVENT_1720, split into the two arguments of the event flag functions */
#define EVENT_1720_HI_pet_processPETNaviStatSlots_813CBCC 0x17
#define EVENT_1720_LO_pet_processPETNaviStatSlots_813CBCC 0x20

#define NAVI_BUG_CATEGORY_END 0x10

/* byte offsets into the bug handler table: 16 * category + 4 * level */
enum {
    PROCESSING_BUG_LEVEL1 = 0x14,
    PROCESSING_BUG_LEVEL2 = 0x18,
    PROCESSING_BUG_LEVEL3 = 0x1C,
    FLAG24_BUG_LEVEL1 = 0x24,
    FLAG24_BUG_LEVEL2 = 0x28,
    FLAG24_BUG_LEVEL3 = 0x2C,
    BYTE19_BUG_LEVEL1 = 0x34,
    BYTE19_BUG_LEVEL2 = 0x38,
    BYTE19_BUG_LEVEL3 = 0x3C,
    BYTE63_BUG_LEVEL1 = 0x44,
    BYTE63_BUG_LEVEL2 = 0x48,
    BYTE63_BUG_LEVEL3 = 0x4C,
    FLAG28_BUG_LEVEL1 = 0x54,
    FLAG28_BUG_LEVEL2 = 0x58,
    FLAG28_BUG_LEVEL3 = 0x5C,
    FLAG26_BUG_LEVEL1 = 0x64,
    FLAG26_BUG_LEVEL2 = 0x68,
    FLAG26_BUG_LEVEL3 = 0x6C,
    STAT_PAIR_BUG_LEVEL1 = 0x74,
    STAT_PAIR_BUG_LEVEL2 = 0x78,
    STAT_PAIR_BUG_LEVEL3 = 0x7C,
    BYTE0D_BUG_LEVEL1 = 0x84,
    BYTE0D_BUG_LEVEL2 = 0x88,
    BYTE0D_BUG_LEVEL3 = 0x8C,
    BYTE18_BUG_LEVEL1 = 0x94,
    BYTE18_BUG_LEVEL2 = 0x98,
    BYTE18_BUG_LEVEL3 = 0x9C,
    BYTE62_BUG_LEVEL1 = 0xA4,
    BYTE62_BUG_LEVEL2 = 0xA8,
    BYTE62_BUG_LEVEL3 = 0xAC,
    BYTE1A_BUG_LEVEL1 = 0xB4,
    BYTE1A_BUG_LEVEL2 = 0xB8,
    BYTE1A_BUG_LEVEL3 = 0xBC,
    BYTE1A_RESET_BUG_LEVEL1 = 0xC4,
    BYTE1A_RESET_BUG_LEVEL2 = 0xC8,
    BYTE1A_RESET_BUG_LEVEL3 = 0xCC
};

/* the stat value each of these handlers passes to its stat writer */
enum {
    FLAG24_VALUE = 1,
    BYTE19_LEVEL3_VALUE = 4,
    BYTE63_LEVEL2_VALUE = 3,
    FLAG26_VALUE = 1,
    STAT_PAIR_LEVEL1_VALUE = 1,
    STAT_PAIR_LEVEL3_VALUE = 3,
    BYTE0D_VALUE = 0xFF,
    BYTE18_MARK_VALUE = 3,
    BYTE62_LEVEL1_VALUE = 3,
    BYTE62_LEVEL2_VALUE = 2,
    BYTE62_LEVEL3_VALUE = 1,
    BYTE1A_RESET_VALUE = 0x0A
};

/* Run the bug handler at this table offset. Returns the stat value the handler worked with. */
static u32 run_navi_bug_handler(u32 offset, s32 category) {
    u32 stat_value = 0;

    switch (offset) {
    case PROCESSING_BUG_LEVEL1:
    case PROCESSING_BUG_LEVEL2:
    case PROCESSING_BUG_LEVEL3:
        stat_value = set_curNaviStatsFlag31();
        break;
    case FLAG24_BUG_LEVEL1:
    case FLAG24_BUG_LEVEL2:
    case FLAG24_BUG_LEVEL3:
        set_cur_navi_pet_bug_flag(FLAG24_VALUE);
        stat_value = FLAG24_VALUE;
        break;
    case BYTE19_BUG_LEVEL1:
        stat_value = reset_cur_navi_stats_byte19();
        break;
    case BYTE19_BUG_LEVEL2:
        reset_cur_navi_round_stats(&stat_value);
        break;
    case BYTE19_BUG_LEVEL3:
        clear_cur_navi_round_and_battle_flags();
        stat_value = BYTE19_LEVEL3_VALUE;
        break;
    case BYTE63_BUG_LEVEL1:
        stat_value = set_cur_navi_stats_byte63();
        break;
    case BYTE63_BUG_LEVEL2:
        clear_cur_navi_stats_byte63();
        stat_value = BYTE63_LEVEL2_VALUE;
        break;
    case BYTE63_BUG_LEVEL3:
        stat_value = clear_cur_navi_stats_byte63_sub_813CD70();
        break;
    case FLAG28_BUG_LEVEL1:
    case FLAG28_BUG_LEVEL2:
    case FLAG28_BUG_LEVEL3:
        stat_value = clear_selected_pet_navi_stats();
        break;
    case FLAG26_BUG_LEVEL1:
    case FLAG26_BUG_LEVEL2:
    case FLAG26_BUG_LEVEL3:
        set_cur_navi_stat_flag_on();
        stat_value = FLAG26_VALUE;
        break;
    case STAT_PAIR_BUG_LEVEL1:
        pet_select_bug_stat_slot_mode1();
        stat_value = STAT_PAIR_LEVEL1_VALUE;
        break;
    case STAT_PAIR_BUG_LEVEL2:
        /* the first argument is only handed back, so it has no effect here */
        stat_value = sub_813CDC0_body(0, category).stat_value;
        break;
    case STAT_PAIR_BUG_LEVEL3:
        run_sub_813CDD8_with_defaults();
        stat_value = STAT_PAIR_LEVEL3_VALUE;
        break;
    case BYTE0D_BUG_LEVEL1:
    case BYTE0D_BUG_LEVEL2:
    case BYTE0D_BUG_LEVEL3:
        set_navi_stats_byte_0d_to_ff();
        stat_value = BYTE0D_VALUE;
        break;
    case BYTE18_BUG_LEVEL1:
        increment_navi_stats_byte18();
        stat_value = BYTE18_MARK_VALUE;
        break;
    case BYTE18_BUG_LEVEL2:
        increment_navi_stats_byte18_by_2();
        stat_value = BYTE18_MARK_VALUE;
        break;
    case BYTE18_BUG_LEVEL3:
        add_three_to_navi_stats_byte18();
        stat_value = BYTE18_MARK_VALUE;
        break;
    case BYTE62_BUG_LEVEL1:
        sub_813CE4C_typed();
        stat_value = BYTE62_LEVEL1_VALUE;
        break;
    case BYTE62_BUG_LEVEL2:
        sub_813CE56_typed();
        stat_value = BYTE62_LEVEL2_VALUE;
        break;
    case BYTE62_BUG_LEVEL3:
        sub_813CE60_typed();
        stat_value = BYTE62_LEVEL3_VALUE;
        break;
    case BYTE1A_BUG_LEVEL1:
    case BYTE1A_BUG_LEVEL2:
    case BYTE1A_BUG_LEVEL3:
        stat_value = set_cur_navi_stat_1a();
        break;
    case BYTE1A_RESET_BUG_LEVEL1:
    case BYTE1A_RESET_BUG_LEVEL2:
    case BYTE1A_RESET_BUG_LEVEL3:
        reset_selected_pet_navi_stat();
        stat_value = BYTE1A_RESET_VALUE;
        break;
    default:
        break; /* categories 1-15 with levels 1-3 do not reach any other offset that does work */
    }
    return stat_value;
}

/* Apply the NaviCust bug effects to the current navi: for each bug category with a
 * non-zero level (1-3), run that category and level's handler. EVENT_1720 is cleared
 * first and set again after any handler runs. Returns the last handler's stat value,
 * or the value passed in if no handler ran. */
u32 process_navi_bug_slots(u32 stat_value) {
    story_flag_clear_from_immediate(EVENT_1720_HI_pet_processPETNaviStatSlots_813CBCC,
                                    EVENT_1720_LO_pet_processPETNaviStatSlots_813CBCC);

    if (cur_pet_navi_stat_1f_is_one() == 1) {
        zero_stat_slot_buffer();
        return stat_value;
    }

    for (s32 category = 1; category < NAVI_BUG_CATEGORY_END; category++) {
        u32 level = get_unk200431c_byte_capped3(category);
        if (level == 0) {
            continue;
        }

        /* the table holds 4 handler pointers (levels 0-3) per category */
        u32 offset = (level << 2) + (category << 4);
        stat_value = run_navi_bug_handler(offset, category);
        story_flag_set_from_immediate(EVENT_1720_HI_pet_processPETNaviStatSlots_813CBCC,
                                      EVENT_1720_LO_pet_processPETNaviStatSlots_813CBCC);
    }
    return stat_value;
}

Next pet_processPETNaviStatSlots_813CBCC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = process_navi_bug_slots(R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── pet_nullStub_813CCE8 ── */
/*
 * pet_nullStub_813CCE8: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CCE8-0813CCEC THUMB, bn6f asm37_0.s:3194). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CCE8_typed) */
static Next L_pet_nullStub_813CCE8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CCE8:;
    /* 0813CCE8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CCEA: pop {pc} */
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
void sub_813CCE8_typed(void) {
    u32 return_address = LR;
    run(L_pet_nullStub_813CCE8);
    LR = return_address;
}

/*
 * pet_nullStub_813CCE8() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_nullStub_813CCE8(void) {
    sub_813CCE8_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsFlag31 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Byte offset in the current navi's NaviStats record holding the flag this part sets. */
enum { NAVI_STATS_FLAG_BYTE = 0x31 };

/* Set flag byte NAVI_STATS_FLAG_BYTE to 1 on the current PET navi (navi argument 0).
 * Returns the value stored, which the original leaves behind as its output. */
u8 set_curNaviStatsFlag31(void) {
    u8 flag_value = 1;

    store_cur_pet_navi_stats_byte(0, NAVI_STATS_FLAG_BYTE, flag_value);
    return flag_value;
}

/* pet_setCurNaviStatsFlag31(void) -> r2 = the flag value stored */
Next pet_setCurNaviStatsFlag31(void) {
    R2 = set_curNaviStatsFlag31();
    RETURN_TO_CALLER();
}

/* ── pet_emptyStub_813CCFC ── */
/*
 * pet_emptyStub_813CCFC: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CCFC-0813CD00 THUMB, bn6f asm37_0.s:3216). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CCFC_typed) */
static Next L_pet_emptyStub_813CCFC(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CCFC:;
    /* 0813CCFC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CCFE: pop {pc} */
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
void sub_813CCFC_typed(void) {
    u32 return_address = LR;
    run(L_pet_emptyStub_813CCFC);
    LR = return_address;
}

/*
 * pet_emptyStub_813CCFC() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_emptyStub_813CCFC(void) {
    sub_813CCFC_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsFlag24_813CD00 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    CUR_NAVI_ARG = 0,              /* navi argument used to store into the current PET navi's stats */
    NAVI_STATS_PET_BUG_FLAG = 0x24 /* offset of the stats flag set from the PET bug dispatch */
};

/* Set the PET bug flag in the current PET navi's stats; returns where the stats record is. */
NaviStatsSlot set_cur_navi_pet_bug_flag(u8 value) {
    return store_cur_pet_navi_stats_byte(CUR_NAVI_ARG, NAVI_STATS_PET_BUG_FLAG, value);
}

Next pet_setCurNaviStatsFlag24_813CD00(void) {
    NaviStatsSlot slot = set_cur_navi_pet_bug_flag(1);
    R2 = 1;
    RETURN_TO_CALLER();
}

/* ── pet_emptyStub_813CD10 ── */
/*
 * pet_emptyStub_813CD10: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD10-0813CD14 THUMB, bn6f asm37_0.s:3237). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD10_typed) */
static Next L_pet_emptyStub_813CD10(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CD10:;
    /* 0813CD10: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CD12: pop {pc} */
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
void sub_813CD10_typed(void) {
    u32 return_address = LR;
    run(L_pet_emptyStub_813CD10);
    LR = return_address;
}

/*
 * pet_emptyStub_813CD10() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_emptyStub_813CD10(void) {
    sub_813CD10_typed();
    return DONE;
}

/* ── pet_resetCurNaviStatsByte19 ── */
/* Passed to clear_cur_navi_stats_byte19; the call leaves it in place for the caller. */
enum { CLEAR_BYTE19_PASSTHROUGH_VALUE = 2 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_navi_stats_for_round(void);

NaviStatsSlot clear_cur_navi_stats_byte19(u32 value);

/* Re-initialize the current navi's per-round stats, then clear stats byte 19.
 * Returns the passthrough value and the address of the navi's stats record. */
u32 reset_cur_navi_stats_byte19(void) {
    init_navi_stats_for_round();
    clear_cur_navi_stats_byte19(CLEAR_BYTE19_PASSTHROUGH_VALUE);
    u32 result = CLEAR_BYTE19_PASSTHROUGH_VALUE;
    return result;
}

Next pet_resetCurNaviStatsByte19(void) {
    u32 result = reset_cur_navi_stats_byte19();
    R2 = result;
    RETURN_TO_CALLER();
}

/* ── pet_initRoundControlAndClearByte19_813CD22 ── */
void init_navi_stats_for_round(void);
NaviStatsSlot clear_cur_navi_stats_byte19(u32 value);

/* Value handed to clear_cur_navi_stats_byte19; callers still see it afterwards. */
#define NAVI_STATS_BYTE19_CLEAR_ARG_sub_813CD22 3

/* Per-round reset of the current navi's stats: set up round control, then
 * clear stats byte 0x19. Returns the current navi's stats slot and, through
 * clear_arg, the value that was handed to the clearing call. */
NaviStatsSlot reset_cur_navi_round_stats(u32 *clear_arg) {
    init_navi_stats_for_round();
    *clear_arg = NAVI_STATS_BYTE19_CLEAR_ARG_sub_813CD22;
    return clear_cur_navi_stats_byte19(*clear_arg);
}

Next pet_initRoundControlAndClearByte19_813CD22(void) {
    u32 clear_arg;
    NaviStatsSlot slot = reset_cur_navi_round_stats(&clear_arg);
    R2 = clear_arg;
    RETURN_TO_CALLER();
}

/* ── pet_clearCurNaviRoundAndBattleFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_navi_stats_for_round(void);
/* generated wrapper: pet_initCurNaviStatsRoundControl calls its typed function init_navi_stats_for_round directly (C values, no guest registers) */
static inline void call_pet_initCurNaviStatsRoundControl(void) {
    init_navi_stats_for_round();
}

NaviStatsSlot clear_cur_navi_stats_byte19(u32 value);

/* Value passed to the byte-19 clear. The callee leaves it unchanged. */
enum { NAVI_STATS_BYTE19_CLEAR_ARG = 4 };

/* Reset the current navi's per-round control stats and its battle flags
 * (byte 0x13 of the navi stats) for a new round. Returns the address of the
 * navi's stats record, as found by the byte-19 clear. */
u8 *clear_cur_navi_round_and_battle_flags(void) {
    call_pet_initCurNaviStatsRoundControl();
    NaviStatsSlot slot = clear_cur_navi_stats_byte19(NAVI_STATS_BYTE19_CLEAR_ARG);
    return slot.entry;
}

Next pet_clearCurNaviRoundAndBattleFlags(void) {
    u8 *stats_entry = clear_cur_navi_round_and_battle_flags();
    R2 = NAVI_STATS_BYTE19_CLEAR_ARG;
    RETURN_TO_CALLER();
}

/* ── pet_initCurNaviStatsRoundControl ── */
/* Byte offset of the round-control byte in the navi's NaviStats record. */
/* Value written to that byte when a round starts. */
enum {
    NAVI_STATS_ROUND_CONTROL_OFFSET = 0x12,
    ROUND_CONTROL_START_VALUE = 3,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline void call_SetCurPETNaviStatsByte_pet_initCurNaviStatsRoundControl(u32 navi_arg, u32 offset, u32 value) {
    store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Start of a round: set the current navi's round-control byte to the start value.
 * Navi 0 is the first navi. */
void init_navi_stats_for_round(void) {
    call_SetCurPETNaviStatsByte_pet_initCurNaviStatsRoundControl(0, NAVI_STATS_ROUND_CONTROL_OFFSET,
                                                                 ROUND_CONTROL_START_VALUE);
}

/* pet_initCurNaviStatsRoundControl() */
Next pet_initCurNaviStatsRoundControl(void) {
    init_navi_stats_for_round();
    RETURN_TO_CALLER();
}

/* ── pet_clearCurNaviStatsByte19 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum { NAVI_STATS_UNK_13_OFFSET = 0x13 };

/* Set byte 0x13 of the current PET Navi's stats to the value the caller supplies
 * (its low byte), and return where that Navi's stats record is. */
NaviStatsSlot clear_cur_navi_stats_byte19(u32 value) {
    return store_cur_pet_navi_stats_byte(0, NAVI_STATS_UNK_13_OFFSET, value);
}

Next pet_clearCurNaviStatsByte19(void) {
    NaviStatsSlot slot = clear_cur_navi_stats_byte19(R2);
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CD58 ── */
/*
 * pet_noOp_813CD58: Proposed name: pet_bugCategoryNoOpHandler_813CD58. Empty handler that returns at once, used as a
 * do-nothing entry in the NaviCust bug effect dispatch table
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD58-0813CD5C THUMB, bn6f asm37_0.s:3306). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD58_typed) */
static Next L_pet_noOp_813CD58(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CD58:;
    /* 0813CD58: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CD5A: pop {pc} */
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
void sub_813CD58_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CD58);
    LR = return_address;
}

/*
 * pet_noOp_813CD58() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CD58(void) {
    sub_813CD58_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsByte63 ── */
/* Value written into byte 0x63 of the selected PET navi's NaviStats record. */
#define NAVI_STAT_BYTE63_VALUE 4

NaviStatsSlot clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(u32 value);

/* Writes NAVI_STAT_BYTE63_VALUE into byte 0x63 of the selected PET navi's NaviStats record
 * (through pet_clearCurNaviStatsByte63) and returns the value written. */
u32 set_cur_navi_stats_byte63(void) {
    clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(NAVI_STAT_BYTE63_VALUE);
    return NAVI_STAT_BYTE63_VALUE;
}

/* pet_setCurNaviStatsByte63(void): leaves the written value as its result */
Next pet_setCurNaviStatsByte63(void) {
    R2 = set_cur_navi_stats_byte63();
    RETURN_TO_CALLER();
}

/* ── pet_callCurNaviStatByte63RoutineWith3_813CD66 ── */
NaviStatsSlot clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(u32 value);

/* Level argument that pet_clearCurNaviStatsByte63 takes for this stat clear. */
enum { NAVI_STAT_BYTE63_CLEAR_LEVEL = 3 };

/* Clear byte 0x63 of the current navi's stats at the clear level; returns where that navi's stats record is. */
NaviStatsSlot clear_cur_navi_stats_byte63(void) {
    return clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(NAVI_STAT_BYTE63_CLEAR_LEVEL);
}

/* pet_clearNaviStatByte63AtLevel3: the level and the stats record address are left for the caller */
Next pet_callCurNaviStatByte63RoutineWith3_813CD66(void) {
    NaviStatsSlot slot = clear_cur_navi_stats_byte63();
    R2 = NAVI_STAT_BYTE63_CLEAR_LEVEL;
    RETURN_TO_CALLER();
}

/* ── pet_callCurNaviStatByte63RoutineWith2_813CD70 ── */
NaviStatsSlot clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(u32 value);

/* Argument this caller hands to the byte 0x63 clearing routine. */
enum { CLEAR_BYTE63_CALLER_ARG = 2 };

/* Clear byte 0x63 of the current PET navi's stats record. */
u32 clear_cur_navi_stats_byte63_sub_813CD70(void) {
    clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(CLEAR_BYTE63_CALLER_ARG);
    return CLEAR_BYTE63_CALLER_ARG;
}

Next pet_callCurNaviStatByte63RoutineWith2_813CD70(void) {
    u32 result = clear_cur_navi_stats_byte63_sub_813CD70();
    R2 = result;
    RETURN_TO_CALLER();
}

/* ── pet_clearCurNaviStatsByte63 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Byte offset of the written field inside a NaviStats record. */
enum { NAVI_STATS_BYTE63_FIELD = 0x63 };

/* Store the given value in byte NAVI_STATS_BYTE63_FIELD of the NaviStats record
 * of the navi currently selected in the PET. Returns where that record is. */
NaviStatsSlot clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(u32 value) {
    return store_cur_pet_navi_stats_byte(0, NAVI_STATS_BYTE63_FIELD, value);
}

/* pet_clearCurNaviStatsByte63: passes the value through and leaves the record's address for the caller. */
Next pet_clearCurNaviStatsByte63(void) {
    NaviStatsSlot slot = clear_cur_navi_stats_byte63_pet_clearCurNaviStatsByte63(R2);
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CD88 ── */
/*
 * pet_noOp_813CD88: Proposed name: pet_bugCategoryNoOpHandler_813CD88. Empty handler that returns at once, used as a
 * do-nothing entry in the NaviCust bug effect dispatch table
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD88-0813CD8C THUMB, bn6f asm37_0.s:3358). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD88_typed) */
static Next L_pet_noOp_813CD88(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CD88:;
    /* 0813CD88: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CD8A: pop {pc} */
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
void sub_813CD88_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CD88);
    LR = return_address;
}

/*
 * pet_noOp_813CD88() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CD88(void) {
    sub_813CD88_typed();
    return DONE;
}

/* ── clearSelectedPETNaviStats ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    /* Byte offset within a NaviStats record of the flag that is set when the stats are cleared. */
    NAVI_STATS_CLEARED_OFFSET = 0x28
};

/* Set the cleared flag of the currently selected PET Navi's stats to 1.
 * Returns the flag value that was written. */
u8 clear_selected_pet_navi_stats(void) {
    u8 cleared = 1;

    store_cur_pet_navi_stats_byte(0, NAVI_STATS_CLEARED_OFFSET, cleared);
    return cleared;
}

/* clearSelectedPETNaviStats() -> r2 (the value written to the stats record) */
Next clearSelectedPETNaviStats(void) {
    R2 = clear_selected_pet_navi_stats();
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CD9C ── */
/*
 * pet_noOp_813CD9C: Proposed name: pet_bugCategoryNoOpHandler_813CD9C. Empty handler that returns at once, used as a
 * do-nothing entry in the NaviCust bug effect dispatch table
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CD9C-0813CDA0 THUMB, bn6f asm37_0.s:3380). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CD9C_typed) */
static Next L_pet_noOp_813CD9C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CD9C:;
    /* 0813CD9C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CD9E: pop {pc} */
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
void sub_813CD9C_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CD9C);
    LR = return_address;
}

/*
 * pet_noOp_813CD9C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CD9C(void) {
    sub_813CD9C_typed();
    return DONE;
}

/* ── pet_setCurNaviStatFlagOn_813CDA0 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    NAVI_STATS_INDEX_sub_813CDA0 = 0, /* navi argument passed to the stats store */
    NAVI_STATS_FLAG_OFFSET = 0x26,    /* offset of the stats byte being turned on */
    NAVI_STATS_FLAG_ON = 1
};

/* Turn on a flag byte in the stats record of the navi selected in the PET.
 * Returns where that record is. */
NaviStatsSlot set_cur_navi_stat_flag_on(void) {
    return store_cur_pet_navi_stats_byte(NAVI_STATS_INDEX_sub_813CDA0, NAVI_STATS_FLAG_OFFSET, NAVI_STATS_FLAG_ON);
}

Next pet_setCurNaviStatFlagOn_813CDA0(void) {
    NaviStatsSlot slot = set_cur_navi_stat_flag_on();
    R2 = NAVI_STATS_FLAG_ON;
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CDB0 ── */
/*
 * pet_noOp_813CDB0: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CDB0-0813CDB4 THUMB, bn6f asm37_0.s:3401). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CDB0_typed) */
static Next L_pet_noOp_813CDB0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CDB0:;
    /* 0813CDB0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CDB2: pop {pc} */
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
void sub_813CDB0_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CDB0);
    LR = return_address;
}

/*
 * pet_noOp_813CDB0() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CDB0(void) {
    sub_813CDB0_typed();
    return DONE;
}

/* ── pet_writeNaviStatPair6And1_813CDB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot set_pet_navi_stat_pair(u32 stat_a, u32 stat_b);
/* generated wrapper: pet_writeNaviStatPair_813CDD8 calls its typed function set_pet_navi_stat_pair directly (C values, no guest registers) */
static inline NaviStatsSlot call_pet_writeNaviStatPair_813CDD8(u32 stat_a, u32 stat_b) {
    return set_pet_navi_stat_pair(stat_a, stat_b);
}

enum { PET_BUG_STAT_SLOT = 6 };

/* Select the bug stat slot in mode 1 for the current PET Navi. */
NaviStatsSlot pet_select_bug_stat_slot_mode1(void) {
    return call_pet_writeNaviStatPair_813CDD8(PET_BUG_STAT_SLOT, 1);
}

Next pet_writeNaviStatPair6And1_813CDB4(void) {
    NaviStatsSlot slot = pet_select_bug_stat_slot_mode1();
    R2 = 1; /* the mode it stores */
    RETURN_TO_CALLER();
}

/* ── pet_writeNaviStatPair10And2_813CDC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot set_pet_navi_stat_pair(u32 stat_a, u32 stat_b);
/* generated wrapper: pet_writeNaviStatPair_813CDD8 calls its typed function set_pet_navi_stat_pair directly (C values, no guest registers) */
static inline u32 call_sub_813CDD8(u32 stat_a, u32 stat_b) {
    set_pet_navi_stat_pair(stat_a, stat_b);
    return stat_b;
}

/* Fixed stat values this front end writes into the currently selected PET navi. */
enum {
    FIXED_NAVI_STAT_A = 10,
    FIXED_NAVI_STAT_B = 2,
};

/* pet_writeNaviStatPair10And2_813CDC0: fixed-argument front end for pet_writeNaviStatPair_813CDD8.
 * It calls pet_writeNaviStatPair_813CDD8 with the fixed stat values, passes its result
 * through, and preserves the caller's two saved values: the original pushes them around
 * the call and pops them afterwards, so the caller's values survive the callee. */

/* Run the stat writer with its fixed arguments and report what the caller
 * sees afterwards: the callee's result plus the saved values it popped back. */
Sub813CDC0Result sub_813CDC0_body(u32 caller_a, u32 caller_b) {
    u32 res = call_sub_813CDD8(FIXED_NAVI_STAT_A, FIXED_NAVI_STAT_B);

    Sub813CDC0Result out;
    out.stat_value = res;
    out.caller_a = caller_a;
    out.caller_b = caller_b;
    return out;
}

/* pet_writeNaviStatPair10And2_813CDC0(inputs: lr; outputs: result and the saved values; preserved: the saved values) */
Next pet_writeNaviStatPair10And2_813CDC0(void) {
    Sub813CDC0Result out = sub_813CDC0_body(R4, R6);
    R2 = out.stat_value;
    R4 = out.caller_a;
    R6 = out.caller_b;
    RETURN_TO_CALLER();
}

/* ── pet_writeNaviStatPair13And3_813CDCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot set_pet_navi_stat_pair(u32 stat_a, u32 stat_b);
/* generated wrapper: pet_writeNaviStatPair_813CDD8 calls its typed function set_pet_navi_stat_pair directly (C values, no guest registers) */
static inline NaviStatsSlot call_sub_813CDD8_sub_813CDCC(u32 stat_a, u32 stat_b) {
    return set_pet_navi_stat_pair(stat_a, stat_b);
}

enum {
    SUB_813CDD8_ARG_R4 = 0xD,
    SUB_813CDD8_ARG_R6 = 3,
};

/* Run pet_writeNaviStatPair_813CDD8 with its fixed parameters (0xD, 3). */
NaviStatsSlot run_sub_813CDD8_with_defaults(void) {
    return call_sub_813CDD8_sub_813CDCC(SUB_813CDD8_ARG_R4, SUB_813CDD8_ARG_R6);
}

Next pet_writeNaviStatPair13And3_813CDCC(void) {
    NaviStatsSlot slot = run_sub_813CDD8_with_defaults();
    R2 = SUB_813CDD8_ARG_R6;
    RETURN_TO_CALLER();
}

/* ── pet_writeNaviStatPair_813CDD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: SetCurPETNaviStatsByte calls its typed function store_cur_pet_navi_stats_byte directly (C values, no guest registers) */
static inline NaviStatsSlot call_SetCurPETNaviStatsByte_sub_813CDD8(u32 navi_arg, u32 offset, u32 value) {
    return store_cur_pet_navi_stats_byte(navi_arg, offset, (u8)value);
}

/* Sets two stat bytes of the current PET navi: slot 0x14 from stat_a and slot 0x15 from stat_b. */
#define PET_NAVI_STAT_SLOT_A 0x14
#define PET_NAVI_STAT_SLOT_B 0x15

NaviStatsSlot set_pet_navi_stat_pair(u32 stat_a, u32 stat_b) {
    call_SetCurPETNaviStatsByte_sub_813CDD8(0, PET_NAVI_STAT_SLOT_A, stat_a);
    NaviStatsSlot result = call_SetCurPETNaviStatsByte_sub_813CDD8(0, PET_NAVI_STAT_SLOT_B, stat_b);
    return result;
}

Next pet_writeNaviStatPair_813CDD8(void) {
    NaviStatsSlot result = set_pet_navi_stat_pair(R4, R6);
    R2 = R6;
    RETURN_TO_CALLER();
}

/* ── pet_emptyStub_813CDF0 ── */
/*
 * pet_emptyStub_813CDF0: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CDF0-0813CDF4 THUMB, bn6f asm37_0.s:3460). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CDF0_typed) */
static Next L_pet_emptyStub_813CDF0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CDF0:;
    /* 0813CDF0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CDF2: pop {pc} */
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
void sub_813CDF0_typed(void) {
    u32 return_address = LR;
    run(L_pet_emptyStub_813CDF0);
    LR = return_address;
}

/*
 * pet_emptyStub_813CDF0() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_emptyStub_813CDF0(void) {
    sub_813CDF0_typed();
    return DONE;
}

/* ── pet_setCurNaviStatByte0DToFF_813CDF4 ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

enum {
    STATS_NAVI_INDEX = 0,     /* navi argument of the stats byte store */
    STATS_BYTE_OFFSET = 0x0D, /* which navi stats byte is written */
    STATS_BYTE_VALUE = 0xFF
};

/* Set navi stats byte 0x0D of the navi selected in the PET to 0xFF.
 * Returns the location of that navi's stats record. */
NaviStatsSlot set_navi_stats_byte_0d_to_ff(void) {
    return store_cur_pet_navi_stats_byte(STATS_NAVI_INDEX, STATS_BYTE_OFFSET, STATS_BYTE_VALUE);
}

Next pet_setCurNaviStatByte0DToFF_813CDF4(void) {
    NaviStatsSlot slot = set_navi_stats_byte_0d_to_ff();
    R2 = STATS_BYTE_VALUE;
    RETURN_TO_CALLER();
}

/* ── pet_emptyStub_813CE04 ── */
/*
 * pet_emptyStub_813CE04: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE04-0813CE08 THUMB, bn6f asm37_0.s:3481). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE04_typed) */
static Next L_pet_emptyStub_813CE04(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CE04:;
    /* 0813CE04: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE06: pop {pc} */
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
void sub_813CE04_typed(void) {
    u32 return_address = LR;
    run(L_pet_emptyStub_813CE04);
    LR = return_address;
}

/*
 * pet_emptyStub_813CE04() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_emptyStub_813CE04(void) {
    sub_813CE04_typed();
    return DONE;
}

/* ── pet_incrementNaviStatsByte18By1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount);
enum { NAVI_STATS_BYTE_MARK_pet_incrementNaviStatsByte18By1 = 3 };

/* generated wrapper: pet_addNaviStatsByte18AndMarkField16 calls its typed function add_to_navi_stats_byte18_and_mark_field16 directly (C values, no guest registers) */
static inline void call_pet_addNaviStatsByte18AndMarkField16(u32 amount) {
    add_to_navi_stats_byte18_and_mark_field16(amount);
}

/* Add 1 to byte 0x18 of the navi stats (the callee also marks field 0x16). */
void increment_navi_stats_byte18(void) {
    call_pet_addNaviStatsByte18AndMarkField16(1);
}

/* pet_incrementNaviStatsByte18By1() -> r2 */
Next pet_incrementNaviStatsByte18By1(void) {
    /* r4 carries the amount to the callee, so the caller's r4-r7 are restored afterwards */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    increment_navi_stats_byte18();
    R2 = NAVI_STATS_BYTE_MARK_pet_incrementNaviStatsByte18By1; /* what the call leaves there */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── pet_incrementNaviStatsByte18By2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount);
enum { NAVI_STATS_BYTE_MARK_pet_incrementNaviStatsByte18By2 = 3 };

/* generated wrapper: pet_addNaviStatsByte18AndMarkField16 calls its typed function add_to_navi_stats_byte18_and_mark_field16 directly (C values, no guest registers) */
static inline void call_pet_addNaviStatsByte18AndMarkField16_pet_incrementNaviStatsByte18By2(u32 amount) {
    add_to_navi_stats_byte18_and_mark_field16(amount);
}

enum { NAVI_STATS_BYTE18_INCREMENT = 2 };

/* Raise byte 0x18 of the Navi stats by 2 (the callee also marks field 0x16).
 * r0-r3 and the flags are left as the callee sets them. */
void increment_navi_stats_byte18_by_2(void) {
    call_pet_addNaviStatsByte18AndMarkField16_pet_incrementNaviStatsByte18By2(NAVI_STATS_BYTE18_INCREMENT);
}

/* pet_incrementNaviStatsByte18By2() -> r2; r4 preserved */
Next pet_incrementNaviStatsByte18By2(void) {
    u32 saved_r4 = R4; /* the callee takes its amount in r4, which our caller keeps */
    increment_navi_stats_byte18_by_2();
    R2 = NAVI_STATS_BYTE_MARK_pet_incrementNaviStatsByte18By2; /* what the call leaves there */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── pet_addThreeToNaviStatByte18_813CE1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount);
enum { NAVI_STATS_BYTE_MARK_pet_addThreeToNaviStatByte18_813CE1C = 3 };

/* generated wrapper: pet_addNaviStatsByte18AndMarkField16 calls its typed function add_to_navi_stats_byte18_and_mark_field16 directly (C values, no guest registers) */
static inline void call_pet_addNaviStatsByte18AndMarkField16_sub_813CE1C(u32 amount) {
    add_to_navi_stats_byte18_and_mark_field16(amount);
}

/* Value handed to pet_addNaviStatsByte18AndMarkField16 (in r4). */
#define NAVI_STATS_BYTE18_ARG 3

/* Apply a fixed 3 to byte 0x18 of the Navi stats and mark the related field.
 * r0-r3 and the flags are left as the callee sets them. */
void add_three_to_navi_stats_byte18(void) {
    call_pet_addNaviStatsByte18AndMarkField16_sub_813CE1C(NAVI_STATS_BYTE18_ARG);
}

/* pet_addThreeToNaviStatByte18_813CE1C() -> r2; r4 is preserved */
Next pet_addThreeToNaviStatByte18_813CE1C(void) {
    u32 saved_r4 = R4; /* the call below uses r4 for its argument */
    add_three_to_navi_stats_byte18();
    R2 = NAVI_STATS_BYTE_MARK_pet_addThreeToNaviStatByte18_813CE1C; /* what the call leaves there */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── pet_addNaviStatsByte18AndMarkField16 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
/* generated wrapper: GetCurPETNaviStatsByte calls its typed function find_curpet_navi_stats_byte directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsByte_pet_addNaviStatsByte18AndMarkField16(u32 pet_navi, u32 byte_offset) {
    return find_curpet_navi_stats_byte(pet_navi, byte_offset).value;
}

enum {
    CURRENT_PET_NAVI_pet_addNaviStatsByte18AndMarkField16 = 0, /* navi argument of the PET navi stats accessors */
    NAVI_STATS_MARKED_BYTE_OFFSET = 0x16,                      /* stats byte that gets marked after the addition */
    NAVI_STATS_ADDED_BYTE_OFFSET = 0x18,                       /* stats byte the amount is added to */
    NAVI_STATS_BYTE_MARK = 3
};

/* Add `amount` to stats byte 0x18 of the current PET navi, then mark stats byte 0x16 with 3. */
void add_to_navi_stats_byte18_and_mark_field16(u32 amount) {
    u32 value = call_GetCurPETNaviStatsByte_pet_addNaviStatsByte18AndMarkField16(
        CURRENT_PET_NAVI_pet_addNaviStatsByte18AndMarkField16, NAVI_STATS_ADDED_BYTE_OFFSET);

    store_cur_pet_navi_stats_byte(CURRENT_PET_NAVI_pet_addNaviStatsByte18AndMarkField16, NAVI_STATS_ADDED_BYTE_OFFSET,
                                  value + amount);
    store_cur_pet_navi_stats_byte(CURRENT_PET_NAVI_pet_addNaviStatsByte18AndMarkField16, NAVI_STATS_MARKED_BYTE_OFFSET,
                                  NAVI_STATS_BYTE_MARK);
}

/* pet_addNaviStatsByte18AndMarkField16(r4 = amount) -> r2 = the mark written by the last store */
Next pet_addNaviStatsByte18AndMarkField16(void) {
    add_to_navi_stats_byte18_and_mark_field16(R4);
    R2 = NAVI_STATS_BYTE_MARK;
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CE48 ── */
/*
 * pet_noOp_813CE48: Proposed name: pet_bugCategoryNoOpHandler_813CE48. Empty handler that returns at once, used as a
 * placeholder effect for a NaviCust bug category
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE48-0813CE4C THUMB, bn6f asm37_0.s:3543). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE48_typed) */
static Next L_pet_noOp_813CE48(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CE48:;
    /* 0813CE48: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE4A: pop {pc} */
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
void sub_813CE48_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CE48);
    LR = return_address;
}

/*
 * pet_noOp_813CE48() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CE48(void) {
    sub_813CE48_typed();
    return DONE;
}

/* ── pet_call813CE6AWithR2Is3_813CE4C ── */
/*
 * pet_call813CE6AWithR2Is3_813CE4C: Proposed name: pet_applyBugCountTier3_813CE4C. Applies the third-tier bug count effect for a
 * NaviCust bug category by calling the shared bug handler with level 3
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE4C-0813CE56 THUMB, bn6f asm37_0.s:3551). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE4C_typed) */
static Next L_pet_call813CE6AWithR2Is3_813CE4C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r2 = R2, lr = LR;
L_0813CE4C:;
    /* 0813CE4C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE4E: mov r2, #3 */
    r2 = 3;
    /* 0813CE50: bl pet_setCurNaviStatByte62_813CE6A */
    {
        R2 = r2;
        LR = (u32)0x813CE54 | 1u;
        CALL_LEAF(pet_setCurNaviStatByte62_813CE6A, 0x813CE54);
        lr = LR;
        RET_ASSERT(0x813CE54);
    }
    /* 0813CE54: pop {pc} */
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
u32 sub_813CE4C_typed(void) {
    u32 return_address = LR;
    run(L_pet_call813CE6AWithR2Is3_813CE4C);
    LR = return_address;
    return R0;
}

/*
 * pet_call813CE6AWithR2Is3_813CE4C() -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_call813CE6AWithR2Is3_813CE4C(void) {
    R0 = sub_813CE4C_typed();
    return DONE;
}

/* ── pet_call813CE6AWithR2Is2_813CE56 ── */
/*
 * pet_call813CE6AWithR2Is2_813CE56: Proposed name: pet_applyBugCountTier2_813CE56. Applies the second-tier bug count effect for a
 * NaviCust bug category by calling the shared bug handler with level 2
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE56-0813CE60 THUMB, bn6f asm37_0.s:3561). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE56_typed) */
static Next L_pet_call813CE6AWithR2Is2_813CE56(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r2 = R2, lr = LR;
L_0813CE56:;
    /* 0813CE56: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE58: mov r2, #2 */
    r2 = 2;
    /* 0813CE5A: bl pet_setCurNaviStatByte62_813CE6A */
    {
        R2 = r2;
        LR = (u32)0x813CE5E | 1u;
        CALL_LEAF(pet_setCurNaviStatByte62_813CE6A, 0x813CE5E);
        lr = LR;
        RET_ASSERT(0x813CE5E);
    }
    /* 0813CE5E: pop {pc} */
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
u32 sub_813CE56_typed(void) {
    u32 return_address = LR;
    run(L_pet_call813CE6AWithR2Is2_813CE56);
    LR = return_address;
    return R0;
}

/*
 * pet_call813CE6AWithR2Is2_813CE56() -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_call813CE6AWithR2Is2_813CE56(void) {
    R0 = sub_813CE56_typed();
    return DONE;
}

/* ── pet_setCurNaviStatByte62To1_813CE60 ── */
/*
 * pet_setCurNaviStatByte62To1_813CE60: Proposed name: pet_applyBugCountTier1_813CE60. Applies the first-tier bug count effect for a
 * NaviCust bug category by calling the shared bug handler with level 1
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE60-0813CE6A THUMB, bn6f asm37_0.s:3571). Contract: inputs r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE60_typed) */
static Next L_pet_setCurNaviStatByte62To1_813CE60(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r2 = R2, lr = LR;
L_0813CE60:;
    /* 0813CE60: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE62: mov r2, #1 */
    r2 = 1;
    /* 0813CE64: bl pet_setCurNaviStatByte62_813CE6A */
    {
        R2 = r2;
        LR = (u32)0x813CE68 | 1u;
        CALL_LEAF(pet_setCurNaviStatByte62_813CE6A, 0x813CE68);
        lr = LR;
        RET_ASSERT(0x813CE68);
    }
    /* 0813CE68: pop {pc} */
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
u32 sub_813CE60_typed(void) {
    u32 return_address = LR;
    run(L_pet_setCurNaviStatByte62To1_813CE60);
    LR = return_address;
    return R0;
}

/*
 * pet_setCurNaviStatByte62To1_813CE60() -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_setCurNaviStatByte62To1_813CE60(void) {
    R0 = sub_813CE60_typed();
    return DONE;
}

/* ── pet_setCurNaviStatByte62_813CE6A ── */
/*
 * pet_setCurNaviStatByte62_813CE6A: Proposed name: pet_setNaviStatByteTo0x62_813CE6A. Writes the fixed value 0x62 into one NaviStats
 * byte of the navi selected in the PET.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE6A-0813CE78 THUMB, bn6f asm37_0.s:3581). Contract: inputs r2 r10 lr; outputs nz c v r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE6A_typed) */
static Next L_pet_setCurNaviStatByte62_813CE6A(void) {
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
    /* 0813CE6A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE6C: mov r0, #0 */
    r0 = 0;
    /* 0813CE6E: mov r1, #0x62 */
    r1 = 0x62;
    /* 0813CE70: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        LR = (u32)0x813CE74 | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CE74);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813CE74);
    }
    /* 0813CE74: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_813CE6A_typed(u32 a2) {
    R2 = a2;
    u32 return_address = LR;
    run(L_pet_setCurNaviStatByte62_813CE6A);
    LR = return_address;
    return R0;
}

/*
 * pet_setCurNaviStatByte62_813CE6A(r2 = a2) -> r0. The other results its contract lists (nz c v r1 r2 r3 lr) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_setCurNaviStatByte62_813CE6A(void) {
    R0 = sub_813CE6A_typed(R2);
    return DONE;
}

/* ── pet_bugHandlerNoOp_813CE78 ── */
/*
 * pet_bugHandlerNoOp_813CE78: Proposed name: pet_bugCategoryNoOpHandler_813CE78. Empty handler that returns at once, used as a
 * placeholder effect for a NaviCust bug category
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE78-0813CE7C THUMB, bn6f asm37_0.s:3593). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE78_typed) */
static Next L_pet_bugHandlerNoOp_813CE78(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CE78:;
    /* 0813CE78: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE7A: pop {pc} */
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
void sub_813CE78_typed(void) {
    u32 return_address = LR;
    run(L_pet_bugHandlerNoOp_813CE78);
    LR = return_address;
}

/*
 * pet_bugHandlerNoOp_813CE78() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_bugHandlerNoOp_813CE78(void) {
    sub_813CE78_typed();
    return DONE;
}

/* ── pet_setCurNaviStatsByte1aTo9_813CE7C ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* The byte of the current navi's NaviStats record that this function sets,
 * and the value it writes there. */
enum {
    PATCHED_NAVI_STAT_OFFSET = 0x1A,
    PATCHED_NAVI_STAT_VALUE = 9,
};

/* Set one byte in the current PET navi's stats and return the value written. */
u32 set_cur_navi_stat_1a(void) {
    store_cur_pet_navi_stats_byte(0, PATCHED_NAVI_STAT_OFFSET, PATCHED_NAVI_STAT_VALUE);
    return PATCHED_NAVI_STAT_VALUE;
}

/* pet_setCurNaviStatsByte1aTo9_813CE7C() -> r2 (the value written to the stats byte) */
Next pet_setCurNaviStatsByte1aTo9_813CE7C(void) {
    R2 = set_cur_navi_stat_1a();
    RETURN_TO_CALLER();
}

/* ── pet_noOp_813CE8C ── */
/*
 * pet_noOp_813CE8C: Proposed name: pet_bugCategoryNoOpHandler_813CE8C. Empty handler that returns at once, used as a
 * placeholder effect for a NaviCust bug category
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CE8C-0813CE90 THUMB, bn6f asm37_0.s:3614). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CE8C_typed) */
static Next L_pet_noOp_813CE8C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0813CE8C:;
    /* 0813CE8C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CE8E: pop {pc} */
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
void sub_813CE8C_typed(void) {
    u32 return_address = LR;
    run(L_pet_noOp_813CE8C);
    LR = return_address;
}

/*
 * pet_noOp_813CE8C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_noOp_813CE8C(void) {
    sub_813CE8C_typed();
    return DONE;
}

/* ── clearSelectedPETNaviStat ── */
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);

/* Arguments of the stat reset. The meanings are inferred from how the byte store uses them. */
enum { PET_NAVI_STAT_SELECTOR = 0, PET_NAVI_STAT_OFFSET = 0x1A, PET_NAVI_STAT_RESET_VALUE = 0xA };

/* Reset byte 0x1A of the current PET navi's stats to its cleared value (10, not zero).
 * Returns the address of the navi's stats record. */
u8 *reset_selected_pet_navi_stat(void) {
    NaviStatsSlot slot =
        store_cur_pet_navi_stats_byte(PET_NAVI_STAT_SELECTOR, PET_NAVI_STAT_OFFSET, PET_NAVI_STAT_RESET_VALUE);
    return slot.entry;
}

/* clearSelectedPETNaviStat() -> r2 = value stored, r3 = the navi's stats record */
Next clearSelectedPETNaviStat(void) {
    R3 = (u32)(uintptr_t)reset_selected_pet_navi_stat();
    R2 = PET_NAVI_STAT_RESET_VALUE;
    RETURN_TO_CALLER();
}

/* ── battle_clearIncompatibleChipSlot_813CEA0 ── */
NaviStatsByteResult find_curpet_navi_stats_byte(u32 pet_navi, u32 byte_offset);
NaviStatsSlot store_cur_pet_navi_stats_byte(u32 navi_arg, u32 offset, u8 value);
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);

enum {
    CURRENT_PET_NAVI = 0,
    STAT_REG_MEMORY = 9, /* largest chip size allowed as Regular chip */
    STAT_EQUIPPED_FOLDER = 0x2D,
    STAT_FOLDER_REG_CHIP = 0x2E, /* one byte per folder: position of its Regular chip */
    NO_REG_CHIP = 0xFF,
    FOLDER_CHIP_COUNT = 30
};

/* layout as this function uses it: one folder of the chip folder table */
typedef struct {
    u16 chips[FOLDER_CHIP_COUNT];
} RegChipFolder;

/* layout as this function uses it: the memory size in a chip data record */
typedef struct {
    u8 pad_00[8];
    u8 memory_size;
} RegChipData;

/*
 * Unset the equipped folder's Regular chip if it is too big for the current
 * PET Navi's Regular Memory.
 * The result is the value the original leaves behind: `untouched` when there is
 * no Regular chip, the chip record size when the chip fits, and the "no chip"
 * marker when it was unset.
 */
u32 clear_oversized_reg_chip(u32 untouched) {
    u32 reg_memory = find_curpet_navi_stats_byte(CURRENT_PET_NAVI, STAT_REG_MEMORY).value;
    u32 folder = find_curpet_navi_stats_byte(CURRENT_PET_NAVI, STAT_EQUIPPED_FOLDER).value;
    u32 reg_chip_stat = folder + STAT_FOLDER_REG_CHIP;
    u32 reg_chip = find_curpet_navi_stats_byte(CURRENT_PET_NAVI, reg_chip_stat).value;

    if (reg_chip == NO_REG_CHIP) {
        return untouched;
    }

    const RegChipFolder *folders = (const RegChipFolder *)eToolkit.S_Chip_2002178_Ptr;

    /* the folder entry packs the chip ID in its low 9 bits */
    Bitfield9Split entry = split9BitsFromBitfield(folders[folder].chips[reg_chip]);
    ChipDataPtr chip = chip_data_ptr_getChip8021DA8(entry.low);
    const RegChipData *chip_data = (const RegChipData *)chip.addr;

    if (chip_data->memory_size <= reg_memory) {
        return chip.stride;
    }

    store_cur_pet_navi_stats_byte(CURRENT_PET_NAVI, reg_chip_stat, NO_REG_CHIP);
    return NO_REG_CHIP;
}

/* Entry for callers that only need the Regular chip check done. */
void check_chip_vs_navi_stat(void) {
    clear_oversized_reg_chip(0);
}

/* battle_clearIncompatibleChipSlot_813CEA0(r4, r5, r6, r7, r10, lr) -> r2 */
Next battle_clearIncompatibleChipSlot_813CEA0(void) {
    R2 = clear_oversized_reg_chip(R2);
    RETURN_TO_CALLER();
}

/* ── pet_setCurNaviStatsByte12To3ClearByte13_813CEF8 ── */
/*
 * pet_setCurNaviStatsByte12To3ClearByte13_813CEF8: Proposed name: pet_resetCurNaviStatsBytes_813CEF8. Resets two status bytes of the navi currently
 * selected in the PET, setting byte 0x12 and clearing byte 0x13.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CEF8-0813CF10
 * THUMB, bn6f asm37_0.s:3684). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CEF8_typed) */
static Next L_pet_setCurNaviStatsByte12To3ClearByte13_813CEF8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR;
    /* 0813CEF8: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0813CEFA: mov r4, r0 */
    r4 = r0;
    /* 0813CEFC: mov r2, r1 */
    r2 = r1;
    /* 0813CEFE: mov r0, #0 */
    r0 = 0;
    /* 0813CF00: mov r1, #0x12 */
    r1 = 0x12;
    /* 0813CF02: mov r2, #3 */
    r2 = 3;
    /* 0813CF04: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x813CF08 | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF08);
        SYNC_CHECK(0x813CF08, R4);
        lr = LR;
        RET_ASSERT(0x813CF08);
    }
    /* 0813CF08: mov r2, r4 */
    r2 = r4;
    /* 0813CF0A: bl pet_clearCurNaviStatsByte19 */
    {
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x813CF0E | 1u;
        CALL_LEAF(pet_clearCurNaviStatsByte19, 0x813CF0E);
        SYNC_CHECK(0x813CF0E, R4);
        lr = LR;
        RET_ASSERT(0x813CF0E);
    }
    /* 0813CF0E: pop {r4,pc} */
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
static void sub_813CEF8_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_pet_setCurNaviStatsByte12To3ClearByte13_813CEF8);
    LR = return_address;
}

/*
 * pet_setCurNaviStatsByte12To3ClearByte13_813CEF8(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_setCurNaviStatsByte12To3ClearByte13_813CEF8(void) {
    sub_813CEF8_typed(R0, R1);
    return DONE;
}

/* ── pet_writeNaviStatPairFromArgs_813CF10 ── */
/*
 * pet_writeNaviStatPairFromArgs_813CF10: Proposed name: pet_forwardNaviStatPairWrite_813CF10. Forwards two stat bytes unchanged to the
 * PET navi stat writer, so it acts as a thin wrapper around pet_writeNaviStatPair.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF10-0813CF1C
 * THUMB, bn6f asm37_0.s:3700). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CF10_typed) */
static Next L_pet_writeNaviStatPairFromArgs_813CF10(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r6 = R6, lr = LR;
    /* 0813CF10: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 0813CF12: mov r4, r0 */
    r4 = r0;
    /* 0813CF14: mov r6, r1 */
    r6 = r1;
    /* 0813CF16: bl pet_writeNaviStatPair_813CDD8 */
    {
        R4 = r4;
        R6 = r6;
        LR = (u32)0x813CF1A | 1u;
        CALL_LEAF(pet_writeNaviStatPair_813CDD8, 0x813CF1A);
        lr = LR;
        RET_ASSERT(0x813CF1A);
    }
    /* 0813CF1A: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CF10_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_pet_writeNaviStatPairFromArgs_813CF10);
    LR = return_address;
}

/*
 * pet_writeNaviStatPairFromArgs_813CF10(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_writeNaviStatPairFromArgs_813CF10(void) {
    sub_813CF10_typed(R0, R1);
    return DONE;
}

/* ── pet_setCurNaviStatsByte16 ── */
/*
 * pet_setCurNaviStatsByte16: Writes an 8-bit value at offset 0x16 of the PET's currently selected Navi's stats
 * record.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF1C-0813CF2C
 * THUMB, bn6f asm37_0.s:3712). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is pet_setCurNaviStatsByte16_typed) */
static Next L_pet_setCurNaviStatsByte16(void) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF1C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CF1E: mov r2, r0 */
    r2 = r0;
    /* 0813CF20: mov r0, #0 */
    r0 = 0;
    /* 0813CF22: mov r1, #0x16 */
    r1 = 0x16;
    /* 0813CF24: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x813CF28 | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF28);
        lr = LR;
        RET_ASSERT(0x813CF28);
    }
    /* 0813CF28: pop {pc} */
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
static void pet_setCurNaviStatsByte16_typed(u32 byte_value) {
    R0 = byte_value;
    u32 return_address = LR;
    run(L_pet_setCurNaviStatsByte16);
    LR = return_address;
}

/*
 * pet_setCurNaviStatsByte16(r0 = byte_value) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next pet_setCurNaviStatsByte16(void) {
    pet_setCurNaviStatsByte16_typed(R0);
    return DONE;
}

/* ── pet_setCurNaviStatHword54_813CF2C ── */
/*
 * pet_setCurNaviStatHword54_813CF2C: Proposed name: pet_setCurNaviStatHword_813CF2C. Stores a 16-bit value into a fixed stat field of
 * the navi currently selected on the PET.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF2C-0813CF3C
 * THUMB, bn6f asm37_0.s:3725). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CF2C_typed) */
static Next L_pet_setCurNaviStatHword54_813CF2C(void) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF2C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CF2E: mov r2, r0 */
    r2 = r0;
    /* 0813CF30: mov r0, #0 */
    r0 = 0;
    /* 0813CF32: mov r1, #0x54 */
    r1 = 0x54;
    /* 0813CF34: bl SetCurPETNaviStatsHword */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x813CF38 | 1u;
        CALL_LEAF(SetCurPETNaviStatsHword, 0x813CF38);
        lr = LR;
        RET_ASSERT(0x813CF38);
    }
    /* 0813CF38: pop {pc} */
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
static void sub_813CF2C_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_pet_setCurNaviStatHword54_813CF2C);
    LR = return_address;
}

/*
 * pet_setCurNaviStatHword54_813CF2C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_setCurNaviStatHword54_813CF2C(void) {
    sub_813CF2C_typed(R0);
    return DONE;
}

/* ── pet_setCurNaviStatByte24To1_813CF3C ── */
/*
 * pet_setCurNaviStatByte24To1_813CF3C: Proposed name: pet_setCurNaviStatByte24On_813CF3C. Sets one fixed flag byte in the selected PET
 * navi's stats record to 1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF3C-0813CF4C
 * THUMB, bn6f asm37_0.s:3738). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_813CF3C_typed) */
static Next L_pet_setCurNaviStatByte24To1_813CF3C(void) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF3C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CF3E: mov r0, #0 */
    r0 = 0;
    /* 0813CF40: mov r1, #0x24 */
    r1 = 0x24;
    /* 0813CF42: mov r2, #1 */
    r2 = 1;
    /* 0813CF44: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x813CF48 | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF48);
        lr = LR;
        RET_ASSERT(0x813CF48);
    }
    /* 0813CF48: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_813CF3C_typed(void) {
    u32 return_address = LR;
    run(L_pet_setCurNaviStatByte24To1_813CF3C);
    LR = return_address;
}

/*
 * pet_setCurNaviStatByte24To1_813CF3C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next pet_setCurNaviStatByte24To1_813CF3C(void) {
    sub_813CF3C_typed();
    return DONE;
}

/* ── pet_addCurNaviStat18 ── */
/*
 * pet_addCurNaviStat18: Adds a signed delta to the PET navi's NaviStats byte at offset 0x18, capping the result
 * at 7.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF4C-0813CF6C
 * THUMB, bn6f asm37_0.s:3752). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is pet_addCurNaviStat18_typed) */
static Next L_pet_addCurNaviStat18(void) {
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
    /* 0813CF4C: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0813CF4E: mov r4, r0 */
    r4 = r0;
    /* 0813CF50: mov r0, #0 */
    r0 = 0;
    /* 0813CF52: mov r1, #0x18 */
    r1 = 0x18;
    /* 0813CF54: bl GetCurPETNaviStatsByte // (int a1, int a2) -> u8 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R4) LR = (u32)0x813CF58 | 1u;
        CALL_LEAF(GetCurPETNaviStatsByte, 0x813CF58);
        SYNC_CHECK(0x813CF58, R2, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813CF58);
    }
    /* 0813CF58: mov r3, r0 */
    r3 = r0;
    /* 0813CF5A: mov r0, #0 */
    r0 = 0;
    /* 0813CF5C: mov r1, #0x18 */
    r1 = 0x18;
    /* 0813CF5E: add r2, r3, r4 */
    r2 = r3 + r4;
    /* 0813CF60: cmp r2, #7 */
    if ((s32)r2 <= (s32)7) {
        goto L_0813CF66;
    }
    /* 0813CF62: ble loc_813CF66 */
    /* 0813CF64: mov r2, #7 */
    r2 = 7;
L_0813CF66:;
    /* 0813CF66: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x813CF6A | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF6A);
        SYNC_CHECK(0x813CF6A, R4);
        lr = LR;
        RET_ASSERT(0x813CF6A);
    }
    /* 0813CF6A: pop {r4,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void pet_addCurNaviStat18_typed(u32 signed_delta) {
    R0 = signed_delta;
    u32 return_address = LR;
    run(L_pet_addCurNaviStat18);
    LR = return_address;
}

/*
 * pet_addCurNaviStat18(r0 = signed_delta) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next pet_addCurNaviStat18(void) {
    pet_addCurNaviStat18_typed(R0);
    return DONE;
}

/* ── pet_addCurNaviStatsByteCapped7 ── */
/*
 * pet_addCurNaviStatsByteCapped7: Adds r0 to a byte field (offset 0x19) of the currently selected PET navi's
 * NaviStats, clamping the result to a maximum of 7.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0813CF6C-0813CF8C
 * THUMB, bn6f asm37_0.s:3774). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is pet_addCurNaviStatsByteCapped7_typed) */
static Next L_pet_addCurNaviStatsByteCapped7(void) {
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
    /* 0813CF6C: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 0813CF6E: mov r4, r0 */
    r4 = r0;
    /* 0813CF70: mov r0, #0 */
    r0 = 0;
    /* 0813CF72: mov r1, #0x19 */
    r1 = 0x19;
    /* 0813CF74: bl GetCurPETNaviStatsByte // (int a1, int a2) -> u8 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R4) LR = (u32)0x813CF78 | 1u;
        CALL_LEAF(GetCurPETNaviStatsByte, 0x813CF78);
        SYNC_CHECK(0x813CF78, R2, R4);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x813CF78);
    }
    /* 0813CF78: mov r3, r0 */
    r3 = r0;
    /* 0813CF7A: mov r0, #0 */
    r0 = 0;
    /* 0813CF7C: mov r1, #0x19 */
    r1 = 0x19;
    /* 0813CF7E: add r2, r3, r4 */
    r2 = r3 + r4;
    /* 0813CF80: cmp r2, #7 */
    if ((s32)r2 <= (s32)7) {
        goto L_0813CF86;
    }
    /* 0813CF82: ble loc_813CF86 */
    /* 0813CF84: mov r2, #7 */
    r2 = 7;
L_0813CF86:;
    /* 0813CF86: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4) LR = (u32)0x813CF8A | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF8A);
        SYNC_CHECK(0x813CF8A, R4);
        lr = LR;
        RET_ASSERT(0x813CF8A);
    }
    /* 0813CF8A: pop {r4,pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void pet_addCurNaviStatsByteCapped7_typed(u32 amount) {
    R0 = amount;
    u32 return_address = LR;
    run(L_pet_addCurNaviStatsByteCapped7);
    LR = return_address;
}

/*
 * pet_addCurNaviStatsByteCapped7(r0 = amount) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next pet_addCurNaviStatsByteCapped7(void) {
    pet_addCurNaviStatsByteCapped7_typed(R0);
    return DONE;
}

/* ── petSetCurNaviStatId ── */
/*
 * petSetCurNaviStatId: Writes a supplied stat-record ID into the selected PET Navi's stats.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0813CF8C-0813D41C THUMB, bn6f asm37_0.s:3796). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is petSetCurNaviStatId_typed) */
static Next L_petSetCurNaviStatId(void) {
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
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0813CF8C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0813CF8E: mov r2, r0 */
    r2 = r0;
    /* 0813CF90: mov r0, #0 */
    r0 = 0;
    /* 0813CF92: mov r1, #0x1a */
    r1 = 0x1A;
    /* 0813CF94: bl SetCurPETNaviStatsByte // (int a1, int a2, int a3) -> void */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        LR = (u32)0x813CF98 | 1u;
        CALL_LEAF(SetCurPETNaviStatsByte, 0x813CF98);
        lr = LR;
        RET_ASSERT(0x813CF98);
    }
    /* 0813CF98: pop {pc} */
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
 * and LR is kept as GUEST_CALL keeps it
 */
static void petSetCurNaviStatId_typed(u32 statrecordid) {
    R0 = statrecordid;
    u32 return_address = LR;
    run(L_petSetCurNaviStatId);
    LR = return_address;
}

/*
 * petSetCurNaviStatId(r0 = statrecordid) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next petSetCurNaviStatId(void) {
    petSetCurNaviStatId_typed(R0);
    return DONE;
}
