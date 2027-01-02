/*
 * battle/ai/attack_steps_command_swords.c
 * Attack steps of VarSwrd and NeoVari with their button codes, SonicBom, dash, Z Saver and rapid buster.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_dispatchVarSwrdsSelectStep_80EF62E ── */

/* the handlers of off_80EF640 (typed functions, called directly) */
PickResult setup_and_pick_attack_chip(BattleObject *battleObject, AIAttackVars *attackVars, u32 *roll_or_entry);
PickResult pick_attack_chip(BattleObject *battle, AIAttackVars *vars, u32 *roll_or_entry);

/* Selectors of off_80EF640 (a byte offset; the ROM words, in order: 0x080ef649, 0x080ef6fd). */
enum {
    RUN_AI_SETUP_VAR_SWRDS_CHIP_SELECT_80EF648 = 0,
    RUN_AI_PICK_ATTACK_CHIP = 4,
};

/* Run the current step of the AI's attack choice: off_80EF640 holds ai_setupVarSwrdsChipSelect_80EF648 (offset 0) and
 * ai_pickAttackChip (offset 4). The byte in the attack vars that selects the step is already a byte
 * offset into the table. */
static void run_attack_step_sub_80EF62E(AIAttackVars *attack_vars, BattleObject *object, u32 *last_value,
                                        u32 *roll_or_entry) {
    u32 table_offset = attack_vars->AttackStep;

    switch (table_offset) {
    case RUN_AI_SETUP_VAR_SWRDS_CHIP_SELECT_80EF648: {
        PickResult pick = setup_and_pick_attack_chip(object, attack_vars, roll_or_entry);
        *last_value = pick.last_value;
        break;
    }
    case RUN_AI_PICK_ATTACK_CHIP: {
        PickResult pick = pick_attack_chip(object, attack_vars, roll_or_entry);
        *last_value = pick.last_value;
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2030b500) */
        break;
    }
}

/* aiAttack_dispatchVarSwrdsSelectStep_80EF62E(r7 = AI attack vars); registers and flags are as the chosen handler leaves them */
Next aiAttack_dispatchVarSwrdsSelectStep_80EF62E(void) {
    run_attack_step_sub_80EF62E(G(AIAttackVars, R7), G(BattleObject, R5), &R1, &R3);
    RETURN_TO_CALLER();
}

/* ── ai_setupVarSwrdsChipSelect_80EF648 ── */
PickResult pick_attack_chip(BattleObject *battle, AIAttackVars *vars, u32 *roll_or_entry);

enum {
    /* Charge timer set when the chip selection starts. */
    CHIP_SELECT_CHARGE_FRAMES_ai_setupVarSwrdsChipSelect_80EF648 = 0x30,
    /* Size in bytes of one panel-choose table entry (five words). */
    AI_PANEL_TABLE_ENTRY_SIZE = 0x14
};

/* Reset the attack-picking state for a battle object, point its panel-choose
 * callback at the table entry for its facing, then pick the attack chip.
 * Returns what the chip pick returns; roll_or_entry is the value it reports on the side. */
PickResult setup_and_pick_attack_chip(BattleObject *battleObject, AIAttackVars *attackVars, u32 *roll_or_entry) {
    attackVars->ChargeCycles = CHIP_SELECT_CHARGE_FRAMES_ai_setupVarSwrdsChipSelect_80EF648;

    u32 directionFlip = battleObject->DirectionFlip;
    u32 panelTableEntry = A_off_80EF670 + directionFlip * AI_PANEL_TABLE_ENTRY_SIZE;
    attackVars->PanelChooseCallback = panelTableEntry;

    attackVars->ScratchVarWord = 0;
    attackVars->AiAttackParamWord = 0;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    return pick_attack_chip(battleObject, attackVars, roll_or_entry);
}

/* ai_setupVarSwrdsChipSelect_80EF648(r5 = battle object, r7 = attack vars) */
Next ai_setupVarSwrdsChipSelect_80EF648(void) {
    u32 entry_r4 = R4;
    PickResult pick = setup_and_pick_attack_chip(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = pick.last_value;
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── ai_pickAttackChip ── */
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
PositiveRngResult step_positive_rng(void);
void advance_input_sequences(u32 tableBytes, u32 value, const u8 *const *sequenceTable, u8 *progressEnd,
                             SequenceMatch *match);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
u32 set_attack_zero(u32 attack, BattleObject *object);

/* ai_pickAttackChip (080EF6FC): pick this turn's AI attack chip, store it in the
 * AI attack vars and equip it.
 *
 * Each exit path leaves its own result, last value and flags. */

#define CHIP_ID_DEFAULT       0x47        /* chip used when the charge ends or the roll is 5 */
#define CHIP_ID_READY_CHK     0x173       /* compared with the equipped chip id before the charge-ready test */
#define CHARGE_READY_ACTION   0x41        /* battle object CurAction when a charge is ready */
#define BATTLE_STAT_PRIMARY   0x2C        /* navi stat used for the allegiance checks */
#define BATTLE_STAT_SECONDARY 0x29        /* navi stat used for the first check */
#define CHIP_CHECK_LOADED     0xFFFFFFFFu /* the exit comes after the chip id check was loaded */

enum {
    PANEL_INPUT_TABLE_BYTES = 0x14, /* size of the panel-select sequence table */
    PANEL_SEQUENCE_COUNT = 5,       /* one progress byte per sequence in the table */
    NO_SEQUENCE_MATCHED = 0xFF,
    ROLL_SIDES = 6,
    ROLL_DEFAULT_INDEX = 5,
    JOYPAD_A_HELD = 1,
    JOYPAD_KEY_BITS = 0x3FF,
    SECONDARY_STAT_NO_PICK = 0xB, /* secondary stat value that ends the pick early */
    PRIMARY_STAT_KEEP_CHARGING_LOW = 3,
    PRIMARY_STAT_KEEP_CHARGING_HIGH = 0xF,
    PRIMARY_STAT_POWER_FIRST = 0xB, /* first and last values that copy the power attack state */
    PRIMARY_STAT_POWER_LAST = 0x18,
    PRIMARY_STAT_RANDOM_FIRST = 0x17, /* the two values that pick a chip at random */
    PRIMARY_STAT_RANDOM_SECOND = 0x18
};

/* The chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[11];
    u8 AttackAction; /* action state the battle object is put into */
    u8 AttackVariant;
    u8 pad_0D[2];
    u8 PowerAttackState;
    u32 BoostSettings;
} PickedChipRecord;

/* The AI attack vars, layout of the button-sequence progress as this function uses it. */
typedef struct {
    u8 pad_00[0x30];
    u8 SequenceProgress[PANEL_SEQUENCE_COUNT];
} SequenceAttackVars;

static PickResult exit_before_chip_check(u32 result_value, u32 last_value, u32 flags_lhs, u32 flags_rhs) {
    PickResult result = {result_value, last_value, 0u, flags_lhs, flags_rhs};
    return result;
}

static PickResult exit_after_chip_check(u32 result_value, u32 last_value, u32 flags_lhs, u32 flags_rhs) {
    PickResult result = {result_value, last_value, CHIP_CHECK_LOADED, flags_lhs, flags_rhs};
    return result;
}

/* Copy the chip's power-attack state into the AI vars; returns it. */
static u32 copy_power_state(AIAttackVars *vars, const PickedChipRecord *chip) {
    u32 power_state = chip->PowerAttackState;
    vars->PwrAtkState = power_state;
    return power_state;
}

/* Chip id table: u16 entries at byte_80EF7D8, indexed by the roll 0..4. */
static u32 chip_id_from_table(u32 index) {
    return byte_80EF7D8[index];
}

/* Random pick: roll mod 6; the roll of 5 selects the default chip. */
static u32 roll_random_chip(u32 *roll_or_entry) {
    PositiveRngResult rng = step_positive_rng();
    BiosDivision roll = bios_divide(rng.value, ROLL_SIDES);
    *roll_or_entry = roll.magnitude;
    u32 index = roll.remainder;
    if (index == ROLL_DEFAULT_INDEX) {
        return CHIP_ID_DEFAULT;
    }
    return chip_id_from_table(index);
}

/* Store the chosen chip, copy its stats, then run the allegiance checks. */
static PickResult equip_chip(BattleObject *battle, AIAttackVars *vars, u32 chip_id) {
    vars->ChipID = chip_id;
    ChipDataPtr found = chip_data_ptr_getChip8021DA8(chip_id);
    const PickedChipRecord *chip = (const PickedChipRecord *)found.addr;
    vars->AttackVariant = chip->AttackVariant;
    vars->BoostTimerAndStepIndexes = chip->BoostSettings;
    set_attack_zero(chip->AttackAction, battle);

    /* An invincible AI skips the allegiance checks. The last value is the
     * zero attack slot value left by setting the attack. */
    u32 invincible = vars->IsInvincible;
    if (invincible != 0) {
        return exit_before_chip_check(copy_power_state(vars, chip), 0, invincible, 0);
    }

    AllianceNaviStat secondary = read_alliance_navi_stat(battle, BATTLE_STAT_SECONDARY);
    if (secondary.value == SECONDARY_STAT_NO_PICK) {
        return exit_before_chip_check(secondary.value, secondary.stats_table, secondary.value, SECONDARY_STAT_NO_PICK);
    }

    u32 alliance = read_alliance_navi_stat(battle, BATTLE_STAT_PRIMARY).value;

    /* The last value is the chip id, the charge-ready action, or 0, depending on the ready checks. */
    u32 chip_now = vars->ChipID;
    u32 last_value;
    if (chip_now == CHIP_ID_READY_CHK) {
        last_value = chip_now;
    } else if (vars->ChargeReadyFlag != 0) {
        battle->CurAction = CHARGE_READY_ACTION;
        last_value = CHARGE_READY_ACTION;
    } else {
        last_value = 0;
    }

    /* Only allegiance values inside the power range set the power state. */
    if (alliance < PRIMARY_STAT_POWER_FIRST) {
        return exit_after_chip_check(alliance, last_value, alliance, PRIMARY_STAT_POWER_FIRST);
    }
    if ((s32)alliance > PRIMARY_STAT_POWER_LAST) {
        return exit_after_chip_check(alliance, last_value, alliance, PRIMARY_STAT_POWER_LAST);
    }
    return exit_after_chip_check(copy_power_state(vars, chip), last_value, alliance, PRIMARY_STAT_POWER_LAST);
}

/* Charge path. Returns true with the chip to equip, or false with the early
 * exit result the original returns from this point. */
static bool choose_charged_chip(BattleObject *battle, AIAttackVars *vars, u32 *chip_id, PickResult *early_exit,
                                u32 *roll_or_entry) {
    /* Count the charge down; it finishes when the count reaches zero. */
    if (--vars->ChargeCycles == 0) {
        *chip_id = CHIP_ID_DEFAULT;
        return true;
    }

    /* Low 10 bits of the held buttons. */
    AIData *ai_data = battle->AIDataPtr;
    u32 joypad = ai_data->JoypadHeld & JOYPAD_KEY_BITS;

    if (joypad & JOYPAD_A_HELD) {
        /* A held: run the panel-select input sequence. */
        const u8 *const *sequence_table =
            (const u8 *const *)vars->PanelChooseWords; /* here the word points to the list of sequences */
        u8 *progress_end = ((SequenceAttackVars *)vars)->SequenceProgress + PANEL_SEQUENCE_COUNT;
        SequenceMatch match = {PANEL_INPUT_TABLE_BYTES, joypad, (u8 *)sequence_table, (uintptr_t)progress_end};
        advance_input_sequences(PANEL_INPUT_TABLE_BYTES, joypad, sequence_table, progress_end, &match);
        *roll_or_entry = match.entry;
        if (match.slot == NO_SEQUENCE_MATCHED) {
            *early_exit =
                exit_before_chip_check(NO_SEQUENCE_MATCHED, match.progress, NO_SEQUENCE_MATCHED, NO_SEQUENCE_MATCHED);
            return false;
        }
        play_sound_effect(SOUND_OK_8B, (uintptr_t)match.sequence);
        *chip_id = chip_id_from_table(match.slot);
        return true;
    }

    /* A not held: some stat values keep the charge from ending early. */
    u32 secondary = read_alliance_navi_stat(battle, BATTLE_STAT_SECONDARY).value;
    if (secondary == SECONDARY_STAT_NO_PICK) {
        *early_exit = exit_before_chip_check(joypad, secondary, secondary, SECONDARY_STAT_NO_PICK);
        return false;
    }

    u32 alliance = read_alliance_navi_stat(battle, BATTLE_STAT_PRIMARY).value;
    if (alliance == PRIMARY_STAT_KEEP_CHARGING_LOW) {
        *early_exit = exit_before_chip_check(joypad, alliance, alliance, PRIMARY_STAT_KEEP_CHARGING_LOW);
        return false;
    }
    if (alliance == PRIMARY_STAT_KEEP_CHARGING_HIGH) {
        *early_exit = exit_before_chip_check(joypad, alliance, alliance, PRIMARY_STAT_KEEP_CHARGING_HIGH);
        return false;
    }

    *chip_id = CHIP_ID_DEFAULT;
    return true;
}

/* Pick and equip the chip; also reports the roll quotient or the matched sequence entry, when either is produced. */
PickResult pick_attack_chip(BattleObject *battle, AIAttackVars *vars, u32 *roll_or_entry) {
    u32 alliance = read_alliance_navi_stat(battle, BATTLE_STAT_PRIMARY).value;

    /* Random pick for the two random allegiance values, or when the AI is invincible. */
    if (alliance == PRIMARY_STAT_RANDOM_FIRST || alliance == PRIMARY_STAT_RANDOM_SECOND || vars->IsInvincible != 0) {
        return equip_chip(battle, vars, roll_random_chip(roll_or_entry));
    }

    u32 chip_id = 0;
    PickResult early_exit;
    if (!choose_charged_chip(battle, vars, &chip_id, &early_exit, roll_or_entry)) {
        return early_exit;
    }
    return equip_chip(battle, vars, chip_id);
}

/* ai_pickAttackChip: thin adapter. */
Next ai_pickAttackChip(void) {
    u32 entry_r4 = R4;
    PickResult pick = pick_attack_chip(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R0 = pick.result;
    R1 = pick.last_value;

    R4 = entry_r4;
    SET_FLAGS_CMP(pick.flags_lhs, pick.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── ai_callChipSelectByHitElement ── */
/* AttackStep is a byte offset into the table of chip selectors. */
enum { SELECT_NAVI_CHIP_SETUP = 0, SELECT_NAVI_CHIP_INPUT = 4 };

ChipSelectExit setup_navi_chip_select(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *work_value);
ChipSelectExit ai_select_chip(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 *work_value);

/* Pick the AI's chip using the routine that matches the attack's attack step.
 * Returns what the chosen selector hands back to the caller; work_value receives its side value. */
static ChipSelectExit select_chip_by_attack_step(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                 u32 *work_value) {
    ChipSelectExit selection = {0};

    switch (attack_vars->AttackStep) {
    case SELECT_NAVI_CHIP_SETUP:
        selection = setup_navi_chip_select(battle_object, attack_vars, work_value);
        break;
    case SELECT_NAVI_CHIP_INPUT:
        selection = ai_select_chip(battle_object, attack_vars, work_value);
        break;
    default: /* past the end of the selector table: out of domain */
        break;
    }
    return selection;
}

/* ai_callChipSelectByHitElement(r5 = battle object, r7 = AI attack vars, r2 = value passed on to the selector)
 * -> r1, r3 from the selector */
Next ai_callChipSelectByHitElement(void) {
    ChipSelectExit out = select_chip_by_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = out.last_value;
    RETURN_TO_CALLER();
}

/* ── ai_setupNaviChipSelect_80EF7FC ── */
ChipSelectExit ai_select_chip(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 *work_value);

enum {
    CHIP_SELECT_CHARGE_FRAMES = 48, /* how long the chip-select input window lasts */
    PANEL_CALLBACK_STRIDE = 12      /* bytes per direction-flip row of the callback table */
};

/* Sets up the navi-chip selection state for an AI attack, then runs the first
 * selection step. The panel-choose callback is picked from a table by the
 * object's direction flip. Returns what the selection step leaves behind. */
ChipSelectExit setup_navi_chip_select(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *work_value) {
    u32 direction_flip = battle_object->DirectionFlip;
    u32 callback_entry = A_off_80EF824 + direction_flip * PANEL_CALLBACK_STRIDE;

    attack_vars->ChargeCycles = CHIP_SELECT_CHARGE_FRAMES;
    attack_vars->PanelChooseCallback = callback_entry;
    attack_vars->ScratchVarWord = 0;
    attack_vars->AiAttackParamWord = 0;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;

    return ai_select_chip(battle_object, attack_vars, work_value);
}

Next ai_setupNaviChipSelect_80EF7FC(void) {
    ChipSelectExit out = setup_navi_chip_select(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = out.last_value;
    RETURN_TO_CALLER();
}

/* ── ai_selectNaviChip ── */
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
PositiveRngResult step_positive_rng(void);
void advance_input_sequences(u32 tableBytes, u32 value, const u8 *const *sequenceTable, u8 *progressEnd,
                             SequenceMatch *match);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    NAVI_STAT_MOOD = 0x29,
    NAVI_STAT_FORM = 0x2C,
    MOOD_NO_CHIP = 0xB,
    FORM_SLASH_CROSS = 3,
    FORM_SLASH_BEAST = 0xF,
    FORM_BEAST_FIRST = 0xB,
    FORM_BEAST_LAST = 0x18,
    FORM_GREGAR_BEAST_OVER = 0x17,
    FORM_FALZAR_BEAST_OVER = 0x18,
    CHIP_SWORD = 0x47,
    CHIP_SPRSONIC = 0x177,
    SEQUENCE_CHIP_COUNT = 3,
    RANDOM_CHOICE_COUNT = 4,
    SEQUENCE_TABLE_BYTES = 0xC,
    SEQUENCE_NONE = 0xFF,
    JOYPAD_BUTTON_BITS = 0x3FF,
    ATTACK_SLOT_CLEARED = 0, /* what setting the attack leaves behind */
};

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x0B];
    u8 AttackAction;
    u8 AttackVariant;
    u8 pad_0D[2];
    u8 PwrAtkState;
    u32 AttackBoost;
} NaviChipAttackRecord;

/* Input sequence progress bytes inside the attack vars, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x30];
    u8 Progress[SEQUENCE_CHIP_COUNT];
} NaviChipSequenceRecord;

/* The exit value handed to the caller, with the operands of the last compare. */
static ChipSelectExit chip_exit(u32 left_value, u32 cmp_lhs, u32 cmp_rhs) {
    ChipSelectExit ex = {left_value, cmp_lhs, cmp_rhs};
    return ex;
}

/* Chip ID stored in the halfword table at byte_80EF958 for the given index. */
static u32 chip_id_at(u32 index) {
    return byte_80EF958[index];
}

/* Random branch: one of the three sequence chips, or Sword on the fourth roll. */
static u32 pick_chip_from_rng(u32 *work_value) {
    PositiveRngResult rng = step_positive_rng();
    BiosDivision roll = bios_divide(rng.value, RANDOM_CHOICE_COUNT);

    *work_value = roll.magnitude;
    if (roll.remainder == SEQUENCE_CHIP_COUNT) {
        return CHIP_SWORD;
    }
    return chip_id_at(roll.remainder);
}

/* Store the chip, load its data, set the attack, and pick the power-attack state. */
static ChipSelectExit finish_chip(u32 chip, BattleObject *battle_obj, AIAttackVars *attack_vars) {
    ChipDataPtr found;
    NaviChipAttackRecord *record;
    u32 invincible, form, chip_id, left_value;

    attack_vars->ChipID = chip;
    found = chip_data_ptr_getChip8021DA8(chip);
    record = (NaviChipAttackRecord *)found.addr;
    attack_vars->AttackVariant = record->AttackVariant;
    attack_vars->BoostTimerAndStepIndexes = record->AttackBoost;
    set_attack_zero(record->AttackAction, battle_obj);

    invincible = attack_vars->IsInvincible;
    if (invincible != 0) {
        attack_vars->PwrAtkState = record->PwrAtkState;
        return chip_exit(ATTACK_SLOT_CLEARED, invincible, 0);
    }

    AllianceNaviStat mood_stat = read_alliance_navi_stat(battle_obj, NAVI_STAT_MOOD);
    if (mood_stat.value == MOOD_NO_CHIP) {
        return chip_exit(mood_stat.stats_table, mood_stat.value, MOOD_NO_CHIP);
    }

    form = get_alliance_navi_stats_byte(battle_obj, NAVI_STAT_FORM);
    chip_id = attack_vars->ChipID;

    /* A charged chip other than SprSonic switches to the wave attack. */
    left_value = chip_id;
    if (chip_id != CHIP_SPRSONIC) {
        u32 charge_ready = attack_vars->ChargeReadyFlag;
        left_value = charge_ready;
        if (charge_ready != 0) {
            battle_obj->CurAction = CUR_ACTION_BEAST_WAVE_ATTACK;
            left_value = CUR_ACTION_BEAST_WAVE_ATTACK;
        }
    }

    /* Only the beast forms get the chip's power-attack state. */
    if (form < FORM_BEAST_FIRST) {
        return chip_exit(left_value, form, FORM_BEAST_FIRST);
    }
    if (form > FORM_BEAST_LAST) {
        return chip_exit(left_value, form, FORM_BEAST_LAST);
    }

    attack_vars->PwrAtkState = record->PwrAtkState;
    return chip_exit(left_value, form, FORM_BEAST_LAST);
}

/* Choose the navi chip: at random, by the player's input sequence, or Sword. */
ChipSelectExit ai_select_chip(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 *work_value) {
    u32 form = get_alliance_navi_stats_byte(battle_obj, NAVI_STAT_FORM);
    u32 joypad, mood;

    if (form == FORM_GREGAR_BEAST_OVER || form == FORM_FALZAR_BEAST_OVER || attack_vars->IsInvincible != 0) {
        return finish_chip(pick_chip_from_rng(work_value), battle_obj, attack_vars);
    }

    /* Charge countdown: when it runs out, use Sword. */
    if (--attack_vars->ChargeCycles == 0) {
        return finish_chip(CHIP_SWORD, battle_obj, attack_vars);
    }

    joypad = battle_obj->AIDataPtr->JoypadHeld & JOYPAD_BUTTON_BITS;

    if (joypad & 1) {
        /* A is held: advance the input sequences; a completed one picks its chip. */
        const u8 *const *sequences =
            (const u8 *const *)attack_vars->PanelChooseWords; /* here the word points to the list of sequences */
        u8 *progress_end = ((NaviChipSequenceRecord *)attack_vars)->Progress + SEQUENCE_CHIP_COUNT;
        SequenceMatch match = {SEQUENCE_TABLE_BYTES, joypad, (u8 *)sequences, (uintptr_t)progress_end};

        advance_input_sequences(SEQUENCE_TABLE_BYTES, joypad, sequences, progress_end, &match);
        *work_value = match.entry;
        if (match.slot == SEQUENCE_NONE) {
            return chip_exit(match.progress, match.slot, SEQUENCE_NONE);
        }
        play_sound_effect(SOUND_OK_8B, (uintptr_t)match.sequence);
        return finish_chip(chip_id_at(match.slot), battle_obj, attack_vars);
    }

    /* A released: Sword, unless the mood or the cross form says to wait. */
    mood = get_alliance_navi_stats_byte(battle_obj, NAVI_STAT_MOOD);
    if (mood == MOOD_NO_CHIP) {
        return chip_exit(mood, mood, MOOD_NO_CHIP);
    }

    form = get_alliance_navi_stats_byte(battle_obj, NAVI_STAT_FORM);
    if (form == FORM_SLASH_CROSS) {
        return chip_exit(form, form, FORM_SLASH_CROSS);
    }
    if (form == FORM_SLASH_BEAST) {
        return chip_exit(form, form, FORM_SLASH_BEAST);
    }

    return finish_chip(CHIP_SWORD, battle_obj, attack_vars);
}

/* ai_selectNaviChip (080EF87C) entry point. */
Next ai_selectNaviChip(void) {
    ChipSelectExit out = ai_select_chip(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = out.last_value;

    SET_FLAGS_CMP(out.cmp_lhs, out.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── ai_attackEndDispatchByHitElement ── */
u32 set_wood_charge(AIAttackVars *attack_vars);
void charged_shot_step(BattleObject *object, AIAttackVars *attack, u32 *last_value, u32 *last_address);
u32 attack_end_wait(BattleObject *object, u32 r1, AIAttackVars *attackVars);

/* Byte offsets into the attack-end handler table, as stored in AttackStep. */
enum { ATTACK_END_WOOD_CHARGE = 0, ATTACK_END_CHARGED_SHOT = 4, ATTACK_END_WAIT = 8 };

typedef struct {
    u32 value;               /* what the chosen handler returned */
    u32 caller_context_mask; /* all ones if the dispatcher's saved context must be put back */
} AttackEndResult;

/* Run the attack-end step chosen by the attack's attack step:
 * ai_setWoodCharge, ai_chargedShotStep or ai_attackEndWait.
 * AttackStep is already a byte offset into the pointer table. */
static AttackEndResult dispatch_attack_end_by_attack_step(BattleObject *obj, AIAttackVars *attack_vars,
                                                          u32 *last_address) {
    u32 element_offset = attack_vars->AttackStep;
    /* ROM table of attack-end handler addresses; the handlers also receive their own address */
    u32 handler = off_80EF984[element_offset / sizeof(*off_80EF984)];
    AttackEndResult result = {handler, 0};

    switch (element_offset) {
    case ATTACK_END_WOOD_CHARGE:
        result.value = set_wood_charge(attack_vars);
        break;
    case ATTACK_END_CHARGED_SHOT:
        charged_shot_step(obj, attack_vars, &result.value, last_address);
        result.caller_context_mask = -1;
        break;
    case ATTACK_END_WAIT:
        result.value = attack_end_wait(obj, handler, attack_vars);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return result;
}

/* ai_attackEndDispatchByHitElement(r5 = object, r7 = AI attack vars); results are whatever the handler leaves */
Next ai_attackEndDispatchByHitElement(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    AttackEndResult result = dispatch_attack_end_by_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = result.value;
    R4 = saved_r4;
    R6 = (saved_r6 & result.caller_context_mask) | (R6 & ~result.caller_context_mask);
    R7 = (saved_r7 & result.caller_context_mask) | (R7 & ~result.caller_context_mask);
    RETURN_TO_CALLER();
}

/* ── ai_setWoodCharge ── */
/* Element code stored in the attack's hit data. */
#define WOOD_ATTACK_STEP 4

/* Set up an AI's Wood charge attack: one charge cycle, Wood-element hit.
 * Returns the AI's difficulty tier. The original compares the tier with 0, but
 * every tier gets the same single charge cycle. */
u32 set_wood_charge(AIAttackVars *attack_vars) {
    u32 difficulty_tier = attack_vars->AttackVariant;

    attack_vars->ChargeCycles = 1;
    /* The original stores the element as a halfword, so the byte after
     * AttackStep (StepInitialized) is cleared as well. */
    attack_vars->AttackStep = WOOD_ATTACK_STEP;
    attack_vars->StepInitialized = 0;
    return difficulty_tier;
}

Next ai_setWoodCharge(void) {
    u32 difficulty_tier = set_wood_charge(G(AIAttackVars, R7));
    R1 = difficulty_tier;
    RETURN_TO_CALLER();
}

/* ── ai_chargedShotStep ── */
AttackTierResult ai_attack_tier(BattleObject *battle_obj, AIAttackVars *attack_vars);
FrontDirection front_direction_of(BattleObject *obj);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
NaviIdResult resolve_navi_id_from_actor(BattleObject *battleObj);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
SpawnObject58Result spawn_and_init_object58(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                            BattleObject *parent, u32 damage_counter_disabler);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
enum { CHARGED_SHOT_ANIMATION = 5, CHARGED_SHOT_SOUND = 0xB0, CHARGED_SHOT_X_VELOCITY = 8 << 16 };

/* Take the pose of a navi's shot: set the counter time, the animation and the sound, and attach the temporary attack
 * object of the navi. LAST_VALUE and LAST_ADDRESS get what the last calls leave. */
void start_navi_shot(BattleObject *object, AIAttackVars *attack, u32 *last_value, u32 *last_address) {
    CounterResult counter = reset_counter_time(object, *last_address);
    set_object_animation_object_setAnimation(object, CHARGED_SHOT_ANIMATION);
    play_sound_effect(CHARGED_SHOT_SOUND, 0);
    NaviIdResult navi = resolve_navi_id_from_actor(object);
    u32 navi_bits = navi.naviId << 8;
    *last_address = counter.collision_address;
    spawn_linked_temp_attack(navi.ai_index_or_stats_address, (uintptr_t)counter.ai_data, counter.collision_address,
                             ai_attack_tier(object, attack).value + navi_bits, object,
                             (u32 *)&object->RelatedObject1Ptr, navi_bits, last_address);
    *last_value = (uintptr_t)object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object).collisionData;
    attack->StepTimer = AI_ATTACK_STEP_TIMER_WINDUP_WAIT;
    attack->StepInitialized = AI_STEP_INITIALIZED;
}

/* Spawn the shot on the panel in front of the attacker and set it moving. */
static void fire_charged_shot(BattleObject *object, AIAttackVars *attack, u32 *last_value, u32 *last_address) {
    SpawnObject58Result shot =
        spawn_and_init_object58(front_direction_of(object).facing_multiplier + object->PanelX, object->PanelY,
                                attack->HitElementFlags, attack->AttackBoost, attack->BoostTimerAndStepIndexes, object,
                                attack->DamageAndExtraDamage + attack->AttackBoost);
    *last_value = shot.init_result;
    *last_address = shot.spawn_arg2;
    if (shot.object != NULL) {
        shot.object->XVelocity = CHARGED_SHOT_X_VELOCITY;
        *last_value = CHARGED_SHOT_X_VELOCITY;
    }
}

/* One frame of the charged shot: start it, fire when the step timer reaches 12, and when the timer has run out, begin
 * the next cycle or the next attack step. */
void charged_shot_step(BattleObject *object, AIAttackVars *attack, u32 *last_value, u32 *last_address) {
    if (attack->StepInitialized == 0) {
        start_navi_shot(object, attack, last_value, last_address);
    }
    if (attack->StepTimer == AI_ATTACK_STEP_TIMER_SNAKE_ARM_PART_START) {
        fire_charged_shot(object, attack, last_value, last_address);
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left >= 0) {
        return;
    }
    s32 cycles_left = attack->ChargeCycles - 1;
    attack->ChargeCycles = cycles_left;
    if (cycles_left <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return;
    }
    /* Drop the temporary attack object and start over next frame. */
    object->RelatedObject1Ptr = NULL;
    object->AIDataPtr->TempAttackObjectPtr = NULL;
    attack->StepInitialized = 0;
    *last_value = (uintptr_t)object->AIDataPtr;
}

/* ai_chargedShotStep(r5 = battle object, r7 = attack vars) -> r1, r3 */
Next ai_chargedShotStep(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    charged_shot_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackEndWait ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define WORD_ALL_ONES_ai_attackEndWait 0xFFFFFFFF /* a word with every bit set */

typedef struct {
    u32 value;     /* the caller's value, or what leaving the attack state produced */
    u32 keep_mask; /* all ones when the value held before the step stays */
    u32 ai_data;   /* the AI data pointer handed back by the exit, or 0 */
} AttackEndWaitStepResult;

/* Final step of an attack: wait a few frames, then drop the attack object references and
 * leave the attack state. StepInitialized is reused here as the "wait has started" marker. */
static AttackEndWaitStepResult attack_end_wait_step(BattleObject *object, u32 value, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    u32 timer = attackVars->StepTimer;
    attackVars->StepTimer = timer - 1;

    if (timer != 0) {
        /* Still waiting: everything the caller held stays. */
        return (AttackEndWaitStepResult){value, WORD_ALL_ONES_ai_attackEndWait, 0};
    }

    /* Wait is over. */
    object->RelatedObject1Ptr = NULL;
    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;

    ExitAttackResult exit = exit_attack_state_object_exitAttackState(object);
    return (AttackEndWaitStepResult){exit.ai_or_collision_data, exit.keep_mask, exit.ai_data};
}

/* Runs the same step for callers that only take its value. */
u32 attack_end_wait(BattleObject *object, u32 value, AIAttackVars *attackVars) {
    return attack_end_wait_step(object, value, attackVars).value;
}

/* ai_attackEndWait(r5 = battle object, r6, r7 = attack vars) */
Next ai_attackEndWait(void) {
    AttackEndWaitStepResult result = attack_end_wait_step(G(BattleObject, R5), R1, G(AIAttackVars, R7));
    R1 = result.value;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementStep_80EFA56 ── */
/*
 * aiAttack_dispatchHitElementStep_80EFA56: Proposed name: aiAttack_dispatchHitElementStep_80EFA56. Runs the
 * handler for the current hit element step of an AI attack, picked from a three-entry jump table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EFA56-080EFA74
 * THUMB, bn6f asm31.s:130526). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v
 * r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_dispatchHitElementStep_80EFA56_typed) */
static Next L_aiAttack_dispatchHitElementStep_80EFA56(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR;
L_080EFA56:;
    /* 080EFA56: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EFA58: ldr r1, off_80EFA64 // =off_80EFA68 */
    r1 = A_off_80EFA68;
    /* 080EFA5A: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 080EFA5C: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080EFA5E: mov lr, pc */
    lr = 0x80EFA62;
    /* 080EFA60: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80EFA62, 0)) {
            RET_MISMATCH(0x80EFA62);
        }
    }
    /* 080EFA62: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 aiAttack_dispatchHitElementStep_80EFA56_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9,
                                                         u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_aiAttack_dispatchHitElementStep_80EFA56);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_dispatchHitElementStep_80EFA56(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_dispatchHitElementStep_80EFA56(void) {
    R0 = aiAttack_dispatchHitElementStep_80EFA56_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── aiAttack_windUpThenStartDash_80EFA74 ── */
/*
 * aiAttack_windUpThenStartDash_80EFA74: Proposed name: aiAttack_windUpThenDashForward_80EFA74. On its first call sets up the attack
 * (flags, animation, timers); later it winds up, launches a forward dash, reserves the target panel and spawns
 * the attack hit.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EFA74-080EFB0C
 * THUMB, bn6f asm31.s:130545). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80EFA74_typed) */
static Next L_aiAttack_windUpThenStartDash_80EFA74(void) {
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
L_080EFA74:;
    /* 080EFA74: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080EFA76: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080EFA78: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080EFA9E;
    }
    /* 080EFA7A: bne loc_80EFA9E */
    /* 080EFA7C: mov r0, #1 */
    r0 = 1;
    /* 080EFA7E: lsl r0, r0, #OBJECT_FLAGS_UNK_BIT_22_BIT */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080EFA80: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EFA84 | 1u;
        CALL_LEAF(object_setFlag1, 0x80EFA84);
        SYNC_CHECK(0x80EFA84, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EFA84);
    }
    /* 080EFA84: mov r0, #OBJECT_FLAGS_CANNOT_SLIDE */
    r0 = OBJECT_FLAGS_CANNOT_SLIDE;
    /* 080EFA86: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EFA8A | 1u;
        CALL_LEAF(object_setFlag1, 0x80EFA8A);
        SYNC_CHECK(0x80EFA8A, R3, R4, R5, R6, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EFA8A);
    }
    /* 080EFA8A: mov r0, #0x14 */
    r0 = 0x14;
    /* 080EFA8C: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EFA90 | 1u;
        CALL_LEAF(object_setAnimation, 0x80EFA90);
        SYNC_CHECK(0x80EFA90, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EFA90);
    }
    /* 080EFA90: bl object_setDefaultCounterTime */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EFA94 | 1u;
        CALL_LEAF(object_setDefaultCounterTime, 0x80EFA94);
        SYNC_CHECK(0x80EFA94, R4, R5, R6, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EFA94);
    }
    /* 080EFA94: mov r0, #8 */
    r0 = 8;
    /* 080EFA96: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EFA98: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080EFA9A: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080EFA9C: b locret_80EFB0A */
    goto L_080EFB0A;
L_080EFA9E:;
    /* 080EFA9E: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EFAA0: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EFAA2: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EFAA4: bge locret_80EFB0A */
    if (COND_GE) {
        goto L_080EFB0A;
    }
    /* 080EFAA6: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EFAAA | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80EFAAA, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EFAAA);
    }
    /* 080EFAAA: ldr r1, dword_80EFC08 // =0xc0000 */
    r1 = 0xC0000;
    /* 080EFAAC: mul r0, r1 */
    r0 = r0 * r1;
    /* 080EFAAE: str r0, [r5,#oBattleObject_XVelocity] */
    ST32(r5 + oBattleObject_XVelocity, r0);
    /* 080EFAB0: ldr r0, dword_80EFC0C // =0x780000 */
    r0 = 0x780000;
    /* 080EFAB2: svc 6 */
    SWI(6);
    /* 080EFAB4: add r0, #1 */
    r0 = ADDS(r0, 1);
    /* 080EFAB6: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EFAB8: mov r0, #0xd */
    r0 = 0xD;
    /* 080EFABA: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080EFABC: mov r0, #0x15 */
    r0 = 0x15;
    /* 080EFABE: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EFAC2 | 1u;
        CALL_LEAF(object_setAnimation, 0x80EFAC2);
        SYNC_CHECK(0x80EFAC2, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EFAC2);
    }
    /* 080EFAC2: ldr r0, dword_80EFC10 // =0x10000 */
    r0 = 0x10000;
    /* 080EFAC4: ldr r1, [r5,#oBattleObject_YFraction] */
    r1 = LD32(r5 + oBattleObject_YFraction);
    /* 080EFAC6: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080EFAC8: str r1, [r5,#oBattleObject_YFraction] */
    ST32(r5 + oBattleObject_YFraction, r1);
    /* 080EFACA: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080EFACC: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080EFACE: strb r0, [r5,#oBattleObject_FuturePanelX] */
    ST8(r5 + oBattleObject_FuturePanelX, r0);
    /* 080EFAD0: strb r1, [r5,#oBattleObject_FuturePanelY] */
    ST8(r5 + oBattleObject_FuturePanelY, r1);
    /* 080EFAD2: bl object_reservePanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EFAD6 | 1u;
        CALL_LEAF(object_reservePanel, 0x80EFAD6);
        SYNC_CHECK(0x80EFAD6, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EFAD6);
    }
    /* 080EFAD6: push {r7} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r7);
    }
    /* 080EFAD8: ldrb r2, [r7,#oAIAttackVars_HitElementFlags] */
    r2 = LD8(r7 + oAIAttackVars_HitElementFlags);
    /* 080EFADA: mov r3, #0x18 */
    r3 = 0x18;
    /* 080EFADC: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080EFADE: mov r4, #1 */
    r4 = 1;
    /* 080EFAE0: lsl r4, r4, #8 */
    r4 = (r4 << 8);
    /* 080EFAE2: ldr r6, [r7,#oAIAttackVars_Damage] */
    r6 = LD32(r7 + oAIAttackVars_Damage);
    /* 080EFAE4: add r7, #0x30 */
    r7 = r7 + 0x30;
    /* 080EFAE6: bl battle_spawnType3AFChild_80DB666 */
    {
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80EFAEA | 1u;
        CALL_LEAF(battle_spawnType3AFChild_80DB666, 0x80EFAEA);
        SYNC_CHECK(0x80EFAEA, R5);
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EFAEA);
    }
    /* 080EFAEA: pop {r7} */
    {
        u32 a = SP;
        r7 = LD32(a);
        SP = a + 4;
    }
    /* 080EFAEC: mov r0, #0 */
    r0 = 0;
    /* 080EFAEE: ldr r1, [r5,#oBattleObject_CollisionDataPtr] */
    r1 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080EFAF0: strh r0, [r1,#oCollisionData_SelfDamage] */
    ST16(r1 + oCollisionData_SelfDamage, r0);
    /* 080EFAF2: mov r0, #0 */
    r0 = 0;
    /* 080EFAF4: bl battle_SetObjectHitModifier_8019F86 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EFAF8 | 1u;
        CALL_LEAF(battle_SetObjectHitModifier_8019F86, 0x80EFAF8);
        SYNC_CHECK(0x80EFAF8, R2, R3, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EFAF8);
    }
    /* 080EFAF8: mov r0, #0x88 */
    r0 = 0x88;
    /* 080EFAFA: add r0, #0xff */
    r0 = r0 + 0xFF;
    /* 080EFAFC: bl PlaySoundEffect */
    {
        R0 = r0;
        R7 = r7;
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x80EFB00 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80EFB00);
        SYNC_CHECK(0x80EFB00, R1, R2, R3, R4, R5, R6);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EFB00);
    }
    /* 080EFB00: ldr r0, dword_80EFC14 // =0xffff */
    r0 = 0xFFFF;
    /* 080EFB02: bl object_setInvulnerableTime */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EFB06 | 1u;
        CALL_LEAF(object_setInvulnerableTime, 0x80EFB06);
        SYNC_CHECK(0x80EFB06, R3, R4, R5, R6, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EFB06);
    }
    /* 080EFB06: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080EFB08: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080EFB0A:;
    /* 080EFB0A: pop {r4,r6,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80EFA74_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_windUpThenStartDash_80EFA74);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_windUpThenStartDash_80EFA74(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next aiAttack_windUpThenStartDash_80EFA74(void) {
    R0 = sub_80EFA74_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_dashSlideTickAndWarpAway_80EFB0C ── */
/*
 * aiAttack_dashSlideTickAndWarpAway_80EFB0C: Proposed name: aiAttack_dashSlideTickAndWarpAway_80EFB0C. Slides
 * the attacker along its dash each tick, halves its X velocity while ScratchVar is zero, and when the dash ends
 * spawns an effect, warps it to a fixed X of 0xB40000 and moves it to its future panel, then sets StepTimer to
 * 8 and AttackStep to 8 to hand off to the landing step.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EFB0C-080EFBA0
 * THUMB, bn6f asm31.s:130618). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_dashSlideTickAndWarpAway_80EFB0C_typed) */
static Next L_aiAttack_dashSlideTickAndWarpAway_80EFB0C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080EFB0C:;
    /* 080EFB0C: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080EFB0E: ldr r0, [r7,#oAIAttackVars_ScratchVar] */
    r0 = LD32(r7 + oAIAttackVars_ScratchVar);
    /* 080EFB10: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080EFB12: beq loc_80EFB1C */
    if (COND_EQ) {
        goto L_080EFB1C;
    }
    /* 080EFB14: ldr r0, [r5,#oBattleObject_CollisionDataPtr] */
    r0 = LD32(r5 + oBattleObject_CollisionDataPtr);
    /* 080EFB16: ldr r0, [r0,#oCollisionData_FlagsFromCollision] */
    r0 = LD32(r0 + oCollisionData_FlagsFromCollision);
    /* 080EFB18: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080EFB20;
    }
    /* 080EFB1A: beq loc_80EFB20 */
L_080EFB1C:;
    /* 080EFB1C: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x80EFB20 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80EFB20);
        SYNC_CHECK(0x80EFB20, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EFB20);
    }
L_080EFB20:;
    /* 080EFB20: ldr r0, [r7,#oAIAttackVars_ScratchVar] */
    r0 = LD32(r7 + oAIAttackVars_ScratchVar);
    /* 080EFB22: cmp r0, #0 */
    if (r0 != 0) {
        goto L_080EFB2C;
    }
    /* 080EFB24: bne loc_80EFB2C */
    /* 080EFB26: ldr r0, [r5,#oBattleObject_XVelocity] */
    r0 = LD32(r5 + oBattleObject_XVelocity);
    /* 080EFB28: asr r0, r0, #1 */
    r0 = (u32)((s32)r0 >> 1);
    /* 080EFB2A: str r0, [r5,#oBattleObject_XVelocity] */
    ST32(r5 + oBattleObject_XVelocity, r0);
L_080EFB2C:;
    /* 080EFB2C: ldr r0, [r5,#oBattleObject_X] */
    r0 = LD32(r5 + oBattleObject_X);
    /* 080EFB2E: ldr r1, [r5,#oBattleObject_XVelocity] */
    r1 = LD32(r5 + oBattleObject_XVelocity);
    /* 080EFB30: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080EFB32: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080EFB34: bl object_setPanelsFromCoordinates */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80EFB38 | 1u;
        CALL_LEAF(object_setPanelsFromCoordinates, 0x80EFB38);
        SYNC_CHECK(0x80EFB38, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EFB38);
    }
    /* 080EFB38: ldr r0, [r7,#oAIAttackVars_ScratchVar] */
    r0 = LD32(r7 + oAIAttackVars_ScratchVar);
    /* 080EFB3A: cmp r0, #0 */
    if (r0 != 0) {
        goto L_080EFB48;
    }
    /* 080EFB3C: bne loc_80EFB48 */
    /* 080EFB3E: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 080EFB40: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EFB42: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080EFB44: bgt locret_80EFB9E */
    if (COND_GT) {
        goto L_080EFB9E;
    }
    /* 080EFB46: b loc_80EFB74 */
    goto L_080EFB74;
L_080EFB48:;
    /* 080EFB48: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80EFB4C | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80EFB4C);
        SYNC_CHECK(0x80EFB4C, R4, R5, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EFB4C);
    }
    /* 080EFB4C: bl object_getFlag // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x80EFB50 | 1u;
        CALL_LEAF(object_getFlag, 0x80EFB50);
        SYNC_CHECK(0x80EFB50, R2, R3, R4, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EFB50);
    }
    /* 080EFB50: mov r1, #0x10 */
    r1 = 0x10;
    /* 080EFB52: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_080EFB64;
    }
    /* 080EFB54: bne loc_80EFB64 */
    /* 080EFB56: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080EFB58: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080EFB5A: bl object_getPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80EFB5E | 1u;
        CALL_LEAF(object_getPanelParameters, 0x80EFB5E);
        SYNC_CHECK(0x80EFB5E, R4, R5, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EFB5E);
    }
    /* 080EFB5E: mov r1, #0x10 */
    r1 = 0x10;
    /* 080EFB60: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_080EFB74;
    }
    /* 080EFB62: beq loc_80EFB74 */
L_080EFB64:;
    /* 080EFB64: bl object_isCurrentPanelValid */
    {
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x80EFB68 | 1u;
        CALL_LEAF(object_isCurrentPanelValid, 0x80EFB68);
        SYNC_CHECK(0x80EFB68, R2, R3, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EFB68);
    }
    /* 080EFB68: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080EFB74;
    }
    /* 080EFB6A: beq loc_80EFB74 */
    /* 080EFB6C: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EFB6E: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EFB70: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EFB72: bgt locret_80EFB9E */
    if (COND_GT) {
        goto L_080EFB9E;
    }
L_080EFB74:;
    /* 080EFB74: mov r0, #0x34 */
    r0 = 0x34;
    /* 080EFB76: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080EFB78: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080EFB7A: mov r4, #0x10 */
    r4 = 0x10;
    /* 080EFB7C: lsl r4, r4, #0x10 */
    r4 = (r4 << 16);
    /* 080EFB7E: add r3, r3, r4 */
    r3 = r3 + r4;
    /* 080EFB80: mov r4, #0x12 */
    r4 = 0x12;
    /* 080EFB82: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x80EFB86 | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x80EFB86);
        SYNC_CHECK(0x80EFB86, R5, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EFB86);
    }
    /* 080EFB86: ldr r0, dword_80EFC18 // =0xb40000 */
    r0 = 0xB40000;
    /* 080EFB88: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080EFB8A: ldrb r0, [r5,#oBattleObject_FuturePanelX] */
    r0 = LD8(r5 + oBattleObject_FuturePanelX);
    /* 080EFB8C: ldrb r1, [r5,#oBattleObject_FuturePanelY] */
    r1 = LD8(r5 + oBattleObject_FuturePanelY);
    /* 080EFB8E: strb r0, [r5,#oBattleObject_PanelX] */
    ST8(r5 + oBattleObject_PanelX, r0);
    /* 080EFB90: strb r1, [r5,#oBattleObject_PanelY] */
    ST8(r5 + oBattleObject_PanelY, r1);
    /* 080EFB92: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x80EFB96 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80EFB96);
        SYNC_CHECK(0x80EFB96, R2, R3, R4, R5, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EFB96);
    }
    /* 080EFB96: mov r0, #8 */
    r0 = 8;
    /* 080EFB98: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EFB9A: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 080EFB9C: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080EFB9E:;
    /* 080EFB9E: pop {r4,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_dashSlideTickAndWarpAway_80EFB0C_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_dashSlideTickAndWarpAway_80EFB0C);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_dashSlideTickAndWarpAway_80EFB0C(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c
 * v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_dashSlideTickAndWarpAway_80EFB0C(void) {
    R0 = aiAttack_dashSlideTickAndWarpAway_80EFB0C_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_landAtFuturePanelTick_80EFBA0 ── */
/*
 * aiAttack_landAtFuturePanelTick_80EFBA0: Proposed name: aiAttack_landAtFuturePanelTick_80EFBA0. Runs a timed
 * landing: at timer 3 it spawns an effect at the future panel's position, and when the timer runs out it
 * releases the panel reserve, snaps the object onto that panel, restores collision and ends the attack state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EFBA0-080EFC1C
 * THUMB, bn6f asm31.s:130697). Contract: inputs r5 r6 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_landAtFuturePanelTick_80EFBA0_typed) */
static Next L_aiAttack_landAtFuturePanelTick_80EFBA0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080EFBA0:;
    /* 080EFBA0: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080EFBA2: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EFBA4: cmp r0, #3 */
    if (r0 != 3) {
        goto L_080EFBBE;
    }
    /* 080EFBA6: bne loc_80EFBBE */
    /* 080EFBA8: ldrb r0, [r5,#oBattleObject_FuturePanelX] */
    r0 = LD8(r5 + oBattleObject_FuturePanelX);
    /* 080EFBAA: ldrb r1, [r5,#oBattleObject_FuturePanelY] */
    r1 = LD8(r5 + oBattleObject_FuturePanelY);
    /* 080EFBAC: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x80EFBB0 | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x80EFBB0);
        SYNC_CHECK(0x80EFBB0, R3, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EFBB0);
    }
    /* 080EFBB0: mov r2, r1 */
    r2 = r1;
    /* 080EFBB2: mov r1, r0 */
    r1 = r0;
    /* 080EFBB4: mov r3, #0x10 */
    r3 = 0x10;
    /* 080EFBB6: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080EFBB8: mov r4, #0x13 */
    r4 = 0x13;
    /* 080EFBBA: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x80EFBBE | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x80EFBBE);
        SYNC_CHECK(0x80EFBBE, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EFBBE);
    }
L_080EFBBE:;
    /* 080EFBBE: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EFBC0: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EFBC2: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EFBC4: bge locret_80EFC04 */
    if (COND_GE) {
        goto L_080EFC04;
    }
    /* 080EFBC6: ldrb r0, [r5,#oBattleObject_FuturePanelX] */
    r0 = LD8(r5 + oBattleObject_FuturePanelX);
    /* 080EFBC8: ldrb r1, [r5,#oBattleObject_FuturePanelY] */
    r1 = LD8(r5 + oBattleObject_FuturePanelY);
    /* 080EFBCA: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80EFBCE | 1u;
        CALL_LEAF(object_removePanelReserve, 0x80EFBCE);
        SYNC_CHECK(0x80EFBCE, R4, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EFBCE);
    }
    /* 080EFBCE: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x80EFBD2 | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80EFBD2);
        SYNC_CHECK(0x80EFBD2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EFBD2);
    }
    /* 080EFBD2: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80EFBD6 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80EFBD6);
        SYNC_CHECK(0x80EFBD6, R4, R5, R7);
        r3 = R3;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80EFBD6);
    }
    /* 080EFBD6: mov r0, #0 */
    r0 = 0;
    /* 080EFBD8: str r0, [r5,#oBattleObject_Z] */
    ST32(r5 + oBattleObject_Z, r0);
    /* 080EFBDA: mov r0, #1 */
    r0 = 1;
    /* 080EFBDC: lsl r0, r0, #0x16 */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080EFBDE: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x80EFBE2 | 1u;
        CALL_LEAF(object_clearFlag, 0x80EFBE2);
        SYNC_CHECK(0x80EFBE2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EFBE2);
    }
    /* 080EFBE2: mov r0, #0x40 */
    r0 = 0x40;
    /* 080EFBE4: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x80EFBE8 | 1u;
        CALL_LEAF(object_clearFlag, 0x80EFBE8);
        SYNC_CHECK(0x80EFBE8, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EFBE8);
    }
    /* 080EFBE8: bl object_clearInvulnerableTime */
    {
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x80EFBEC | 1u;
        CALL_LEAF(object_clearInvulnerableTime, 0x80EFBEC);
        SYNC_CHECK(0x80EFBEC, R3, R4, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EFBEC);
    }
    /* 080EFBEC: bl battle_applySelfDamageFromBattleEffect_80142C2 */
    {
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x80EFBF0 | 1u;
        CALL_LEAF(battle_applySelfDamageFromBattleEffect_80142C2, 0x80EFBF0);
        SYNC_CHECK(0x80EFBF0, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EFBF0);
    }
    /* 080EFBF0: bl battle_IsNoCustomPlusActive_80107C0 */
    {
        SYNC_SNAP(R2, R4, R5, R7) LR = (u32)0x80EFBF4 | 1u;
        CALL_LEAF(battle_IsNoCustomPlusActive_80107C0, 0x80EFBF4);
        SYNC_CHECK(0x80EFBF4, R2, R4, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EFBF4);
    }
    /* 080EFBF4: mov r0, r3 */
    r0 = ADDS(r3, 0);
    /* 080EFBF6: bl battle_SetObjectHitModifier_8019F86 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x80EFBFA | 1u;
        CALL_LEAF(battle_SetObjectHitModifier_8019F86, 0x80EFBFA);
        SYNC_CHECK(0x80EFBFA, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EFBFA);
    }
    /* 080EFBFA: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 080EFBFC: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x80EFC00 | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x80EFC00);
        SYNC_CHECK(0x80EFC00, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EFC00);
    }
    /* 080EFC00: bl object_exitAttackState */
    {
        R1 = r1;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R4, R5) LR = (u32)0x80EFC04 | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x80EFC04, R4, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80EFC04, 0)) {
            R4 = r4;
            RET_MISMATCH(0x80EFC04);
        }
    }
L_080EFC04:;
    /* 080EFC04: pop {r4,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r6,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_landAtFuturePanelTick_80EFBA0_typed(u32 a5, u32 a6, u32 a7) {
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_landAtFuturePanelTick_80EFBA0);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_landAtFuturePanelTick_80EFBA0(r5 = a5, r6 = a6, r7 = a7) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_landAtFuturePanelTick_80EFBA0(void) {
    R0 = aiAttack_landAtFuturePanelTick_80EFBA0_typed(R5, R6, R7);
    return DONE;
}

/* ── ai_dispatchShotOrReleaseStep_80EFC1C ── */

/* the handlers of off_80EFC30 (typed functions, called directly) */
void step_shot_attack(BattleObject *object, AIAttackVars *vars, u32 *leftData, u32 *spawnContext, u32 spawn_y,
                      u32 spawn_z);
ai_release_result release_attack_object(BattleObject *battleObj, AIAttackVars *attackVars, u32 passthroughFirst,
                                        u32 passthroughSecond);

/* Selectors of off_80EFC30 (a byte offset; the ROM words, in order: 0x080efc39, 0x080efc8f). */
enum {
    RUN_AI_STEP_SHOT_ATTACK = 0,
    RUN_AI_RELEASE_ATTACK_OBJECT = 4,
};

/* Run the current step of this attack: 0 steps the shot attack, 4 releases the
 * attack object. The step is kept in the AttackStep byte of the attack variables
 * and is already a byte offset into the handler table. */
static void run_attack_step_sub_80EFC1C(AIAttackVars *attackVars, BattleObject *object, u32 *last_value,
                                        u32 *last_address, u32 spawn_y, u32 spawn_z) {
    u32 stepOffset = attackVars->AttackStep;
    /* ROM table of step handler addresses. */

    *last_value =
        off_80EFC30[stepOffset / sizeof(*off_80EFC30)]; /* the original enters the handler with this in the register */
    switch (stepOffset) {
    case RUN_AI_STEP_SHOT_ATTACK:
        step_shot_attack(object, attackVars, last_value, last_address, spawn_y, spawn_z);
        break;
    case RUN_AI_RELEASE_ATTACK_OBJECT: {
        ai_release_result out = release_attack_object(object, attackVars, *last_value, *last_address);
        *last_value = out.last_value;
        *last_address = out.last_address;
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* ai_dispatchShotOrReleaseStep_80EFC1C(r7 = AI attack vars); the other registers pass through to the handler */
Next ai_dispatchShotOrReleaseStep_80EFC1C(void) {
    run_attack_step_sub_80EFC1C(G(AIAttackVars, R7), G(BattleObject, R5), &R1, &R3, R8, R9);
    RETURN_TO_CALLER();
}

/* ── ai_stepShotAttack ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
void clear_attack_var(BattleObject *actor, u32 spawn_y, u32 spawn_z);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
LinkedCopyResult spawn_linked_copy(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                   BattleObject *parent, u32 damage);

enum {
    SHOT_ATTACK_ANIMATION = 0x0E,
    SHOT_ATTACK_SOUND = 0xFF,
    SHOT_SPAWN_TICK = 1,
    SHOT_LAST_TICK = 4,
};

/* ai_stepShotAttack: one step of the shot attack. On the first step (StepInitialized == 0)
 * start the shot: play the animation, clear the attack vars, set the flag, play the sound,
 * and mark the attack as running. When StepTimer == 1, spawn the linked shot copy.
 * Then advance StepTimer, and once it passes 4 set AttackStep to 4.
 * leftData and spawnContext are only written on the paths that produce new values for them. */
void step_shot_attack(BattleObject *object, AIAttackVars *vars, u32 *leftData, u32 *spawnContext, u32 spawn_y,
                      u32 spawn_z) {
    if (vars->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, SHOT_ATTACK_ANIMATION);
        clear_attack_var(object, spawn_y, spawn_z);
        *spawnContext = reset_counter_time(object, spawn_z).collision_address;
        SetFlagResult flag = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

        /* the sound parameter is the flag word left by setting the flag */
        play_sound_effect(SHOT_ATTACK_SOUND, flag.flags);
        *leftData = (uintptr_t)flag.collisionData;

        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = 0;
    }

    if (vars->StepTimer == SHOT_SPAWN_TICK) {
        /* Shot spawns at the front panel of the object */
        FrontDirection front = front_direction_of(object);
        u32 spawnX = front.facing_multiplier + object->PanelX;
        u32 spawnY = object->PanelY;
        u32 element = vars->HitElementFlags;
        u32 damage = vars->DamageAndExtraDamage;
        LinkedCopyResult spawned = spawn_linked_copy(spawnX, spawnY, element, *spawnContext, 0, object, damage);
        *leftData = spawned.panel_x_or_header_flag;
        *spawnContext = spawned.element_or_facing;
    }

    /* Advance the step timer, comparing the unwrapped value as the original does */
    u32 nextTimer = vars->StepTimer + 1;
    vars->StepTimer = nextTimer;
    if (nextTimer > SHOT_LAST_TICK) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
}

/* ai_stepShotAttack: r3 r5 r7 in; the typed body does the work. */
Next ai_stepShotAttack(void) {
    u32 object = R5;
    step_shot_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3, R8, R9);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_releaseAttackObject ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_releaseAttackObject: count down the attack's timer, then detach the temporary attack object
 * and leave the attack state. The two passthrough values are returned unchanged unless the attack
 * state is exited. */

ai_release_result release_attack_object(BattleObject *battleObj, AIAttackVars *attackVars, u32 passthroughFirst,
                                        u32 passthroughSecond) {
    ai_release_result unchanged = {passthroughFirst, passthroughSecond};

    /* First visit: start the attack's timer and mark its element as active. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Tick the timer down. Keep waiting while it was not yet zero before this tick. */
    {
        u32 ticks = attackVars->StepTimer;
        attackVars->StepTimer = ticks - 1;
        if (ticks != 0) {
            return unchanged;
        }
    }

    /* Timer ran out: detach the attack object and leave the attack state. */
    battleObj->RelatedObject1Ptr = NULL;
    {
        AIData *aiData = battleObj->AIDataPtr;
        aiData->TempAttackObjectPtr = NULL;
    }
    {
        ExitAttackResult exited = exit_attack_state_object_exitAttackState(battleObj);
        ai_release_result result = {exited.ai_or_collision_data,
                                    (passthroughSecond & exited.keep_mask) | exited.ai_data};
        return result;
    }
}

/* ai_releaseAttackObject(r5, r6, r7) -> r1, r3 */
Next ai_releaseAttackObject(void) {
    ai_release_result out = release_attack_object(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = out.last_value;
    R3 = out.last_address;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchElementAttackEndStep_80EFCB4 ── */
/* What ai_dispatchElementAttackEndStep_80EFCB4 leaves behind for its caller. */
typedef struct {
    u32 step_data;      /* the scratch mark if it was written, else what the handler left */
    u32 data_keep_mask; /* bits of the caller's held data pointer that survive the step */
    u32 data_new_bits;  /* bits the step adds to the held data pointer */
} AttackUpdateResult;

enum {
    STEP_SPAWN_EFFECT = 0, /* jump table byte offsets */
    STEP_END_TIMER = 4,
    SCRATCH_END_MARK = 2 /* written to the scratch object after the step */
};

void attack_step_aiAttack_spawnEffectThenForEachObject_80EFCD8(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                               u32 *last_value, u32 *last_address);
ExitAttackResult tick_attack_end_timer(BattleObject *object, AIAttackVars *attack_vars, u32 held_data);

/* Run the attack's step (spawn the effect, or tick the end timer), picked by the AttackStep
 * byte, which is used directly as a table offset. Then mark the scratch object, if there is one. */
static AttackUpdateResult update_attack_and_mark_scratch(BattleObject *object, AIAttackVars *attack_vars,
                                                         u32 *last_address) {
    AttackUpdateResult result;

    u32 step_offset = attack_vars->AttackStep;
    u32 handler = off_80EFCD0[step_offset / sizeof(*off_80EFCD0)];

    result.step_data = handler;
    result.data_keep_mask = -1;
    result.data_new_bits = 0;

    switch (step_offset) {
    case STEP_SPAWN_EFFECT:
        attack_step_aiAttack_spawnEffectThenForEachObject_80EFCD8(object, attack_vars, &result.step_data, last_address);
        break;
    case STEP_END_TIMER: {
        ExitAttackResult exit = tick_attack_end_timer(object, attack_vars, handler);
        result.step_data = exit.ai_or_collision_data;
        result.data_keep_mask = exit.keep_mask;
        result.data_new_bits = exit.ai_data;
        break;
    }
    default:
        break; /* past the table: out of domain */
    }

    BattleObject *scratch = attack_vars->ScratchObject;
    if (scratch != NULL) {
        scratch->Timer = SCRATCH_END_MARK;
        result.step_data = SCRATCH_END_MARK;
    }
    return result;
}

Next ai_dispatchElementAttackEndStep_80EFCB4(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    AttackUpdateResult result = update_attack_and_mark_scratch(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = result.step_data;
    R3 = (R3 & result.data_keep_mask) | result.data_new_bits;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnEffectThenForEachObject_80EFCD8 ── */
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void for_each_battle_object(const BattleObject *caller, u32 *last_value);

/* aiAttack_spawnEffectThenForEachObject_80EFCD8: one tick of an AI attack. Starts the attack when the step-initialized flag is clear, counts
 * the step timer down, and fires the hit window when the timer runs out. */

enum {
    NAVI_STAT_ATTACK_VARIANT = 0x2C, /* navi stats byte that selects the pose and effect position */
    SPECIAL_ATTACK_VARIANT = 0x16,
    ANIM_NORMAL_ATTACK = 0x17,
    ANIM_SPECIAL_ATTACK = 0x19,
    NORMAL_EFFECT_DISTANCE = 7, /* distance of the effect behind the facing direction */
    SPECIAL_EFFECT_DISTANCE = 3,
    NORMAL_EFFECT_Y_OFFSET = 4,
    SPECIAL_EFFECT_Y_RAISE = 10,
    COORD_FRACTION_BITS = 16,
    ATTACK_EFFECT_PARAMS = 0x63, /* effect 0x63; the alliance goes in the next byte */
    ATTACK_START_SOUND = 0xAD,
    EFFECT_CLEARED_FLAGS = 0x14, /* flag bits removed from the spawned effect */
    ATTACK_STEP_FRAMES = 9,
    HIT_WINDOW_FRAMES = 0xB,
    ATTACK_STEP_OPEN = 4
};

/* Begin an attack: set the pose, spawn the effect, play the sound. Returns the effect's new flags. */
static u8 start_attack_aiAttack_spawnEffectThenForEachObject_80EFCD8(BattleObject *battle_object,
                                                                     AIAttackVars *attack_vars, u32 *last_address) {
    u8 variant = get_alliance_navi_stats_byte(battle_object, NAVI_STAT_ATTACK_VARIANT);
    bool special = (variant == SPECIAL_ATTACK_VARIANT);

    set_object_animation_object_setAnimation(battle_object, special ? ANIM_SPECIAL_ATTACK : ANIM_NORMAL_ATTACK);
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battle_object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battle_object);

    u32 facing = front_direction_of(battle_object).facing_multiplier;
    u32 distance = special ? SPECIAL_EFFECT_DISTANCE : NORMAL_EFFECT_DISTANCE;
    u32 y_offset = special ? -SPECIAL_EFFECT_Y_RAISE : NORMAL_EFFECT_Y_OFFSET;
    u32 spawn_x = battle_object->XCoord - ((facing * distance) << COORD_FRACTION_BITS);
    u32 spawn_y = battle_object->YCoord + (y_offset << COORD_FRACTION_BITS);
    u32 spawn_z = battle_object->ZCoord;
    u32 spawn_params = ATTACK_EFFECT_PARAMS | (battle_object->Alliance << 8);

    SpawnedBattleObject spawn = spawn_effect_object_0_report(spawn_x, spawn_y, spawn_z, spawn_params);
    BattleObject *effect = spawn.object;
    *last_address = spawn.z_or_pool_end;
    attack_vars->ScratchVarWord = (uintptr_t)effect;

    u8 effect_flags = effect->Flags & ~(OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);
    effect->Flags = effect_flags;

    /* the sound parameter is the mask that was just used on the effect's flags */
    play_sound_effect(ATTACK_START_SOUND, EFFECT_CLEARED_FLAGS);

    attack_vars->StepTimer = ATTACK_STEP_FRAMES;
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    return effect_flags;
}

/* One step of the attack. LAST_VALUE gets what the start of the attack or the flagged objects leave. */
void attack_step_aiAttack_spawnEffectThenForEachObject_80EFCD8(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                               u32 *last_value, u32 *last_address) {
    if (attack_vars->StepInitialized == 0) {
        *last_value =
            start_attack_aiAttack_spawnEffectThenForEachObject_80EFCD8(battle_object, attack_vars, last_address);
    }
    /* Count the timer down. */
    if (attack_vars->StepTimer-- != 0) {
        return;
    }
    /* Timer ran out: open the hit window. */
    for_each_battle_object(battle_object, last_value);
    *last_address = 0;
    attack_vars->StepTimer = HIT_WINDOW_FRAMES;
    attack_vars->StepAndInitFlag = ATTACK_STEP_OPEN;
}

/* aiAttack_spawnEffectThenForEachObject_80EFCD8(r5 = battle object, r7 = attack vars) -> r1, r3 */
Next aiAttack_spawnEffectThenForEachObject_80EFCD8(void) {
    u32 saved_r4 = R4;
    attack_step_aiAttack_spawnEffectThenForEachObject_80EFCD8(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackEndTimerTick ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define WORD_ALL_ONES_ai_attackEndTimerTick 0xFFFFFFFF /* a word with every bit set */

/* Flag that is cleared on the object when its attack's end timer runs out. */
#define ATTACK_END_CLEARED_FLAG 0x40

/* Count down the delay at the end of an attack; when it runs out, clear the object's flag and
 * end its attack state. While it is still running, the result keeps everything the caller held,
 * including the data value passed in. */
ExitAttackResult tick_attack_end_timer(BattleObject *object, AIAttackVars *attack_vars, u32 held_data) {
    s32 ticks_left = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = ticks_left;

    if (ticks_left > 0) {
        /* Still waiting: the held data, no carry, keep all, add nothing. */
        return (ExitAttackResult){held_data, 0, WORD_ALL_ONES_ai_attackEndTimerTick, 0, 0};
    }

    clear_object_flags(ATTACK_END_CLEARED_FLAG, object);
    return exit_attack_state_object_exitAttackState(object);
}

Next ai_attackEndTimerTick(void) {
    ExitAttackResult result = tick_attack_end_timer(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_forEachBattleObject ── */
void flag_object_if_eligible(BattleObject **slot, const BattleObject *caller, u32 *last_checked_value);

enum { BATTLE_OBJECT_LIST_SLOTS = 8 };

/* Flag every eligible battle object for the caller's alliance. LAST_VALUE gets the last thing looked
 * at. */
void for_each_battle_object(const BattleObject *caller, u32 *last_value) {
    BattleObjectListState *list = (BattleObjectListState *)eToolkit.BattleStatePtr;
    for (u32 i = 0; i < BATTLE_OBJECT_LIST_SLOTS; i++) {
        flag_object_if_eligible(&list->Objects[i], caller, last_value);
    }
}

/* battle_forEachBattleObject(r5 = battle object) -> r1, r3 */
Next battle_forEachBattleObject(void) {
    for_each_battle_object(G(BattleObject, R5), &R1);
    R3 = 0; /* the loop counter has run out */
    RETURN_TO_CALLER();
}

/* ── battle_callSub800F8B0IfEligible_80EFD8C ── */
u32 flag_target_for_alliance(BattleObject *target, const BattleObject *caller, u32 previous_value);

enum {
    SKIPPED_NAME_ID = 0xDA,            /* objects with this name id are never flagged */
    BLOCKING_OBJECT_FLAGS2 = 0x348000, /* any of these collision flags blocks the call */
};

/* Flags the object in the given list slot for the caller's alliance, unless the slot is empty,
 * the object has the skipped name id or no collision data, or a blocking collision flag is set.
 * last_checked_value receives the last value tested on the object; it is left alone for an empty
 * slot, and the flagging routine may replace it. */
void flag_object_if_eligible(BattleObject **slot, const BattleObject *caller, u32 *last_checked_value) {
    BattleObject *obj = *slot;
    if (obj == NULL) {
        return;
    }

    u16 name_id = obj->NameID;
    if (name_id == SKIPPED_NAME_ID) {
        *last_checked_value = name_id;
        return;
    }

    CollisionData *collision = obj->CollisionDataPtr;
    if (collision == NULL) {
        *last_checked_value = 0;
        return;
    }

    u32 collision_flags = collision->ObjectFlags2;
    *last_checked_value = collision_flags;
    if ((collision_flags & BLOCKING_OBJECT_FLAGS2) != 0) {
        return;
    }

    *last_checked_value = flag_target_for_alliance(obj, caller, collision_flags);
}

/* battle_callSub800F8B0IfEligible_80EFD8C: r0 = object list slot, r5 = caller's object. r0 and r5 keep their entry values.
 * The flagging routine still runs register code that expects the slot's object in r0 and r5,
 * so both hold it for the duration of the call. */
Next battle_callSub800F8B0IfEligible_80EFD8C(void) {
    u32 slot_address = R0;
    u32 caller_address = R5;
    R0 = R5 = (u32)(uintptr_t)*G(BattleObject *, slot_address);
    flag_object_if_eligible(G(BattleObject *, slot_address), G(BattleObject, caller_address), &R1);
    R0 = slot_address;
    R5 = caller_address;
    RETURN_TO_CALLER();
}

/* ── ai_attackTeleportToFuturePanel ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FinalPaletteResult force_white_palette_sprite_forceWhitePalette(ObjectHeader *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 check_emerge_direction_flip(BattleObject *battleObject);
void refresh_sprite_and_arm(BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
void clear_invulnerable_time(BattleObject *object);
void set_object_invisible(BattleObject *object);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* AI data layout as this function uses it: only the current attack's variables. */
typedef struct {
    u8 pad_00[0xA0];
    AIAttackVars AttackVars;
} TeleportAIData;

#define TELEPORT_SOUND         0x8E
#define TELEPORT_EFFECT_PARAMS 3
#define TELEPORT_EFFECT_HEIGHT (0x14 << 16)
/* flags dropped when the object arrives on the future panel */
#define TELEPORT_ARRIVE_CLEAR_FLAGS    0x80011C40
#define TELEPORT_ARRIVE_CLEAR_FLAGS2   0x10
#define TELEPORT_ARRIVE_CLEAR_AI_FLAGS 0x200000
/* AI flags dropped when the teleport ends */
#define TELEPORT_END_CLEAR_AI_FLAGS 0x1001003D
/* NaviStats byte raised by each finished teleport, up to a cap */
#define TELEPORT_NAVI_STAT      0x18
#define TELEPORT_NAVI_STAT_GAIN 4
#define TELEPORT_NAVI_STAT_MAX  7

/* What the attack leaves behind for its caller. */
typedef struct {
    ExitAttackResult leftover;
    u32 sprite_or_ai_data;
} TeleportStepResult;

/* AI attack: on the first frame, move to the reserved future panel with an effect and
 * start the wait. Every frame, count the wait down; when it runs out, restore
 * collision, release the panel reservation and leave the attack state. */
static TeleportStepResult attack_teleport_to_future_panel_step(BattleObject *object) {
    TeleportStepResult out;
    ObjectHeader *header = (ObjectHeader *)object;
    AIAttackVars *attackVars = &((TeleportAIData *)object->AIDataPtr)->AttackVars;

    FinalPaletteResult white = force_white_palette_sprite_forceWhitePalette(header);

    if (attackVars->StepInitialized == 0) {
        /* First frame: teleport onto the future panel. */
        play_sound_effect(TELEPORT_SOUND, white.mask);

        clear_collision_region_object_clearCollisionRegion(object);
        u32 panelX = object->FuturePanelX;
        object->PanelX = panelX;
        u32 panelY = object->FuturePanelY;
        object->PanelY = panelY;
        reserve_panel(panelX, panelY, header);
        set_coordinates_from_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);

        object->DirectionFlip = check_emerge_direction_flip(object);
        refresh_sprite_and_arm(object);

        /* Spawn the effect above the object. */
        BattleObject *effect = spawn_effect_object_0(object->XCoord, object->YCoord,
                                                     object->ZCoord + TELEPORT_EFFECT_HEIGHT, TELEPORT_EFFECT_PARAMS);
        effect->Flags |= OBJECT_FLAG_PAUSE_UPDATE;

        clear_object_flags(TELEPORT_ARRIVE_CLEAR_FLAGS, object);
        clear_object_flags2(TELEPORT_ARRIVE_CLEAR_FLAGS2, object);
        clear_ai_data_flags_ClearAIDataUnk0x48Flag(TELEPORT_ARRIVE_CLEAR_AI_FLAGS, object);
        set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
        white = force_white_palette_sprite_forceWhitePalette(header);

        /* Start the countdown and mark the attack as begun. */
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        /* Still waiting: the palette bits and sprite address are what is left behind. */
        out.leftover = (ExitAttackResult){white.palette};
        out.sprite_or_ai_data = (uintptr_t)white.sprite;
        return out;
    }

    /* Timer expired: restore collision, release the panel and leave the attack state. */
    set_collision_region_object_setCollisionRegion(object, 1);
    u32 reservedX = object->FuturePanelX;
    u32 reservedY = object->FuturePanelY;
    remove_panel_reserve(reservedX, reservedY, (uintptr_t)object);
    ClearAIFlagsResult cleared = clear_ai_data_flags_ClearAIData_Unk_44_Flag(TELEPORT_END_CLEAR_AI_FLAGS, object);
    clear_invulnerable_time(object);
    set_object_invisible(object);

    s32 stat = get_alliance_navi_stats_byte(object, TELEPORT_NAVI_STAT) + TELEPORT_NAVI_STAT_GAIN;
    if (stat > TELEPORT_NAVI_STAT_MAX) {
        stat = TELEPORT_NAVI_STAT_MAX;
    }
    set_navi_stats_byte_for_object(object, TELEPORT_NAVI_STAT, stat);

    out.leftover = exit_attack_state_object_exitAttackState(object);
    out.sprite_or_ai_data = (cleared.ai_data & out.leftover.keep_mask) | out.leftover.ai_data;
    return out;
}

/* The original pushes and pops r4, r6 and r7, so their entry values come back on return. */
Next ai_attackTeleportToFuturePanel(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7, returnAddr = LR;
    TeleportStepResult step = attack_teleport_to_future_panel_step(G(BattleObject, R5));
    R1 = step.leftover.ai_or_collision_data;
    R3 = step.sprite_or_ai_data;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7, LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatch ── */
AIDataFlags read_ai_data_flags(BattleObject *battle_object);
void begin_ai_attack(u32 attack_flags, u32 chip_use_delay, u32 difficulty_tier, u32 damage, BattleObject *object);
ExitAttackResult ai_attackWoodElementUpdate_body(BattleObject *object, AIAttackVars *attack_vars, u32 flags,
                                                 u32 ai_data_addr);

enum {
    /* Attack flags from the AI data that select the normal attack path. */
    AI_ATTACK_PATH_FLAGS = 0x600,
    /* Byte offset of the wood-element handler in the element attack table. */
    ELEMENT_HANDLER_WOOD = 0
};

typedef struct {
    u32 handlerAiData;     /* AI data address left by the element handler, else 0 */
    u32 handlerAiDataMask; /* all ones when the element handler ran, else 0 */
} AttackDispatchResult;

/* Start a normal attack or run the update handler for the attack step. */
static AttackDispatchResult dispatch_attack_ai_attackDispatch(AIAttackVars *attackVars, BattleObject *object) {
    AIDataFlags aiInfo = read_ai_data_flags(object);
    AttackDispatchResult result = {0, 0};

    if (aiInfo.flags & AI_ATTACK_PATH_FLAGS) {
        u32 chipUseDelay = attackVars->ChipUseDelay;
        u32 difficultyTier = attackVars->AttackVariant;
        begin_ai_attack(aiInfo.flags, chipUseDelay, difficultyTier, attackVars->DamageAndExtraDamage, object);
    } else {
        switch (attackVars->AttackStep) {
        case ELEMENT_HANDLER_WOOD: {
            /* The handler also receives its own table entry and the AI data address. */
            ExitAttackResult exitResult =
                ai_attackWoodElementUpdate_body(object, attackVars, off_80EFEA8[0], (uintptr_t)aiInfo.ai_data);

            result.handlerAiData = exitResult.ai_data;
            result.handlerAiDataMask = -1;
            break;
        }
        default: /* past the end of the handler table: out of domain */
            break;
        }
    }
    return result;
}

/* Preserve the attack-vars pointer across either attack handler. */
Next ai_attackDispatch(void) {
    u32 caller_r5 = R5;
    u32 savedR7 = R7;
    AttackDispatchResult result = dispatch_attack_ai_attackDispatch(G(AIAttackVars, R7), G(BattleObject, R5));
    R3 = (result.handlerAiData & result.handlerAiDataMask) | (R3 & ~result.handlerAiDataMask);
    R7 = savedR7;
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── ai_attackWoodElementUpdate ── */
/* ai_attackWoodElementUpdate (0x080EFEAC) Wood-element attack tick. On the first tick, raise the
 * object's attack flag and the AI data flag, then mark the element as started. Every tick, count the
 * step timer down, and end the attack when it has run out. */

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    AI_DATA_FLAG_WOOD_ATTACK = 0x800 /* AI data flag held while the attack runs */
};

ExitAttackResult ai_attackWoodElementUpdate_body(BattleObject *object, AIAttackVars *attack_vars, u32 flags,
                                                 u32 ai_data_addr) {
    /* While the attack goes on, the caller gets back the latest flag word and AI data address. */
    ExitAttackResult result = {flags, 0, 0, 0, ai_data_addr};

    /* First tick: the element has not been set yet. */
    if (attack_vars->StepInitialized == 0) {
        object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        AIDataFlagsResult raised = set_ai_data_flag_bits(AI_DATA_FLAG_WOOD_ATTACK, object);
        result = (ExitAttackResult){raised.flags, 0, 0, 0, (uintptr_t)raised.ai_data};
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the step timer down; the attack goes on until it was already zero. */
    if (attack_vars->StepTimer-- != 0) {
        return result;
    }

    /* Timer expired: drop the AI data flag and leave the attack state. */
    ClearAIFlagResult cleared = clear_ai_data_flags_ClearAIDataUnk0x48Flag(AI_DATA_FLAG_WOOD_ATTACK, object);
    result = exit_attack_state_object_exitAttackState(object);
    result.ai_data |= (uintptr_t)cleared.ai_data & result.keep_mask;
    return result;
}

Next ai_attackWoodElementUpdate(void) {
    ExitAttackResult result = ai_attackWoodElementUpdate_body(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.ai_or_collision_data;
    R3 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_80EFEE0 ── */
void reset_attack_vars(u32 scratchVarAddr, AIAttackVars *attackVars, BattleObject *object);
ChargeStepResult_battle_chargeAttackStep charge_attack_step_battle_chargeAttackStep(u32 step_value,
                                                                                    BattleObject *object,
                                                                                    AIAttackVars *attack_vars,
                                                                                    u32 *z_value);
WaitStepResult_ai_attackStepWaitForObject wait_for_attack_object(BattleObject *object, AIAttackVars *attackVars);

/* Byte offsets of the steps in the handler table. */
enum { STEP_RESET = 0, STEP_CHARGE = 4, STEP_WAIT_FOR_OBJECT = 8 };

/* Size of the block the reset step clears last; the step leaves it as its value. */
enum { RESET_CLEARED_BYTES = 0x10 };

/* Run the current step of this AI attack:
 *   reset the attack variables, charge the attack, or wait for the attack object.
 * The step byte (AttackStep) is a byte offset into the handler table.
 * handler_value receives the handler's address before the call. The result carries
 * the value the step leaves in its place: the charge step's own result, or else
 * whatever the handler left there. The charge step keeps the AI data, AI state
 * and attack vars values as they were; z_value is the height its spawns use and leave. */
static ChargeStepResult_battle_chargeAttackStep run_attack_step_sub_80EFEE0(
    AIAttackVars *attack_vars, BattleObject *object, BattleObject *object_address, u32 scratch_var_address,
    u32 *handler_value, u32 *ai_data_value, u32 *ai_state_value, u32 *attack_vars_address, u32 *z_value) {
    u32 step = attack_vars->AttackStep;
    u32 handler = off_80EFEF4[step / sizeof(*off_80EFEF4)]; /* Handler table indexed by step offset */

    *handler_value = handler;

    switch (step) {
    case STEP_RESET:
        reset_attack_vars(scratch_var_address, attack_vars, object_address);
        *handler_value = RESET_CLEARED_BYTES;
        break;
    case STEP_CHARGE: {
        u32 saved_ai_data = *ai_data_value;
        u32 saved_ai_state = *ai_state_value;
        u32 saved_attack_vars = *attack_vars_address;
        ChargeStepResult_battle_chargeAttackStep charge =
            charge_attack_step_battle_chargeAttackStep(handler, object_address, attack_vars, z_value);

        *ai_data_value = saved_ai_data;
        *ai_state_value = saved_ai_state;
        *attack_vars_address = saved_attack_vars;
        return charge;
    }
    case STEP_WAIT_FOR_OBJECT:
        wait_for_attack_object(object, attack_vars);
        break;
    default: /* past the handler table: never happens */
        break;
    }

    ChargeStepResult_battle_chargeAttackStep unchanged = {0, *handler_value};
    return unchanged;
}

/* aiAttack_dispatchHitElementHandler_80EFEE0(AI attack vars in the seventh register); all results are whatever the step handler leaves. */
Next aiAttack_dispatchHitElementHandler_80EFEE0(void) {
    u32 caller_r4 = R4;
    R1 = run_attack_step_sub_80EFEE0(G(AIAttackVars, R7), G(BattleObject, R5), G(BattleObject, R5),
                                     R7 + oAIAttackVars_ScratchVar, &R1, &R4, &R6, &R7, &R3)
             .last_value;
    R4 = caller_r4;
    RETURN_TO_CALLER();
}

/* ── ai_resetAttackVars ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_ai_resetAttackVars(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

void clear_16_byte_block(u32 dest);
/* generated wrapper: battle_clearSixteenByteBlock_801299C calls its typed function clear_16_byte_block directly (C values, no guest registers) */
static inline void call_battle_clearSixteenByteBlock_801299C(u32 dest) {
    clear_16_byte_block(dest);
}

/* Element restored on reset. Not AI_ATTACK_STEP_START: this is an element, not an attack step. */
enum {
    AI_DEFAULT_ATTACK_STEP = 4,
    /* Default value of Unk_40 on reset (meaning not yet known) */
    AI_ATTACK_VARS_UNK_40_DEFAULT = 3,
    /* Keeps the high byte of ChargeCycles and clears the low byte (the original stores one byte there) */
    AI_CHARGE_CYCLES_KEEP_HIGH_BYTE_MASK = 0xFF00
};

/* Resets the attack state in an AI object's attack-vars block. scratchVarAddr is the guest address of
 * the ScratchVar field (start of the 16-byte block to clear). */
void reset_attack_vars(u32 scratchVarAddr, AIAttackVars *attackVars, BattleObject *object) {
    /* Set bit 22 of the object's flags */
    call_object_setFlag1_ai_resetAttackVars(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

    /* The original stores one byte here; ChargeCycles is a u16, so only its low byte is cleared */
    attackVars->ChargeCycles &= AI_CHARGE_CYCLES_KEEP_HIGH_BYTE_MASK;
    attackVars->Unk_40 = AI_ATTACK_VARS_UNK_40_DEFAULT;
    attackVars->StepTimer = 0;

    /* Clear the 16-byte block that starts at ScratchVar */
    call_battle_clearSixteenByteBlock_801299C(scratchVarAddr);

    attackVars->ExtraSwingInputState = 0;
    /* The original stores a halfword: this sets AttackStep and clears the byte after it (StepInitialized) */
    attackVars->AttackStep = AI_DEFAULT_ATTACK_STEP;
    attackVars->StepInitialized = 0;
}

Next ai_resetAttackVars(void) {
    reset_attack_vars(R7 + oAIAttackVars_ScratchVar, G(AIAttackVars, R7), G(BattleObject, R5));
    R1 = 0x10; /* size of the block cleared last */
    RETURN_TO_CALLER();
}

/* ── battle_chargeAttackStep ── */
void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58_battle_chargeAttackStep(BattleObject *battle_object) {
    reset_battle_object_phase(battle_object);
}

typedef struct {
    u32 r2, r4, r5;
    bool c, v;
} call_object_spawnCollisionRegion_result_battle_chargeAttackStep;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_chargeAttackStep
call_object_spawnCollisionRegion_battle_chargeAttackStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5,
                                                         u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_chargeAttackStep){
        region.panel_y, r4, (u32)(uintptr_t)region.template_object, region.flag_b != 0, false};
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_chargeAttackStep;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_chargeAttackStep
call_object_getCoordinatesForPanels_battle_chargeAttackStep(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_chargeAttackStep){result.x, result.y};
}

KeyComboResult check_key_combo_buffer(Rec_check_key_combo_buffer_buffer *buffer, u32 key);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
AiDispatchRegs run_ai_handler_battle_RunObjectActorEndHandler_8011450(BattleObject *object);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
AttackTierResult ai_attack_tier(BattleObject *battle_obj, AIAttackVars *attack_vars);
NaviIdResult resolve_navi_id_from_actor(BattleObject *battleObj);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
FrontDirection front_direction_of(BattleObject *obj);
ObjectFlip read_object_flip(BattleObject *obj);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
SpawnObject58Result spawn_and_init_object58(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                            BattleObject *parent, u32 damage_counter_disabler);

enum {
    EXTRA_SWING_INPUT_CLOSED = 0xFF, /* extra swing input state: no more inputs taken */
    SOUND_CHARGE_SWING = 0x131,      /* played when a new swing starts */
    SWING_ANIMATION = 5,
    SWING_FRAMES = 0x15,        /* frames in one swing */
    SWING_HIT_FRAME = 0xC,      /* timer value at which the swing hits */
    EXTRA_INPUT_OPEN_CYCLE = 2, /* swing whose hit starts taking extra swing inputs */
    FINAL_SWING_CYCLE = 3,      /* from this swing on, the wave object replaces the slash */
    SLASH_EFFECT_HEIGHT_battle_chargeAttackStep = 0x100000,
    WAVE_SPAWN_PARAMS = 0x203,
    WAVE_X_VELOCITY = 0x80000,
    STEP_AFTER_LAST_SWING = 8
};

/* Attack vars of the charge attack, layout as this function uses it: the key history of the button combo. */
typedef struct {
    u8 pad_00[0x30];
    u8 keyHistory;
} ChargeAttackKeyRecord;

/* Each correct button combo input adds one more swing to the attack.
 * Returns the step value, updated if the combo buffer was checked. */
static u32 check_extra_swing_input(u32 step_value, u32 sound_param, u32 *z_value, AIAttackVars *vars, AIData *aiData) {
    u32 comboState = vars->ExtraSwingInputState;
    if (comboState == EXTRA_SWING_INPUT_CLOSED || comboState == 0) {
        return step_value;
    }

    ChargeAttackKeyRecord *record = (ChargeAttackKeyRecord *)vars;
    KeyComboResult combo =
        check_key_combo_buffer((Rec_check_key_combo_buffer_buffer *)&record->keyHistory, aiData->JoypadPressed);
    *z_value = combo.latch_or_slot;
    if (combo.matched == 0) {
        return combo.keys;
    }

    u32 swingCount = vars->Unk_40 + 1;
    vars->Unk_40 = swingCount;
    play_sound_effect(SOUND_OK_8B, sound_param);
    return swingCount;
}

/* Start a swing: restart the animation and spawn the sword attached to the user.
 * Returns the step value left by the sword spawn. */
static u32 start_swing(u32 *z_value, BattleObject *obj, AIAttackVars *vars) {
    call_battle_resetObjectPhaseCounter_80B8E58_battle_chargeAttackStep(obj->AIDataPtr->TempAttackObjectPtr);
    set_object_animation_object_setAnimation(obj, SWING_ANIMATION);
    run_ai_handler_battle_RunObjectActorEndHandler_8011450(obj);

    CounterResult counter = reset_counter_time(obj, *z_value);
    *z_value = counter.collision_address;
    u32 aiDataAddress = (uintptr_t)counter.ai_data;
    play_sound_effect(SOUND_CHARGE_SWING, aiDataAddress);

    u32 attackValue = ai_attack_tier(obj, vars).value;
    NaviIdResult navi = resolve_navi_id_from_actor(obj);
    u32 naviBits = navi.naviId << 8;
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 sword =
        spawn_linked_temp_attack(navi.ai_index_or_stats_address, aiDataAddress, *z_value, attackValue + naviBits, obj,
                                 (u32 *)&obj->AIDataPtr->TempAttackObjectPtr, naviBits, z_value);

    vars->StepTimer = SWING_FRAMES;
    vars->StepInitialized = AI_STEP_INITIALIZED;
    return sword.active_flags_or_incoming_value;
}

/* Ordinary swing: hit the panels in front and show the slash effect.
 * Returns the effect's screen x. */
static u32 slash(u32 *z_value, BattleObject *obj, AIAttackVars *vars) {
    u32 panelX = front_direction_of(obj).facing_multiplier + obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 cycle = vars->ChargeCycles;

    u32 regionParams = byte_80F004C[cycle];
    u32 element = vars->HitElementFlags;
    u32 damage = vars->DamageAndExtraDamage + vars->AttackBoost;
    call_object_spawnCollisionRegion_battle_chargeAttackStep(panelX, panelY, element, 0, regionParams, obj, damage, 1);

    u32 effectId = (read_object_flip(obj).flipped << 8) + dword_80F0064[cycle];
    call_object_getCoordinatesForPanels_result_battle_chargeAttackStep pos =
        call_object_getCoordinatesForPanels_battle_chargeAttackStep(panelX, panelY);
    SpawnedBattleObject spawn =
        spawn_effect_object_0_report(pos.x, pos.y, SLASH_EFFECT_HEIGHT_battle_chargeAttackStep, effectId);
    *z_value = SLASH_EFFECT_HEIGHT_battle_chargeAttackStep;
    return spawn.list_head_or_slot_map;
}

/* Last swing: send a moving attack object forward from the front panel.
 * Returns the wave's velocity, or the spawn's result if there was no free slot. */
static u32 launch_wave(u32 *z_value, BattleObject *obj, AIAttackVars *vars) {
    u32 panelX = front_direction_of(obj).facing_multiplier + obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 element = vars->HitElementFlags;
    u32 baseDamage = vars->DamageAndExtraDamage;
    u32 boost = vars->AttackBoost;

    SpawnObject58Result wave =
        spawn_and_init_object58(panelX, panelY, element, boost, WAVE_SPAWN_PARAMS, obj, baseDamage + boost);
    *z_value = wave.spawn_arg2;
    if (wave.object == NULL) {
        return wave.init_result;
    }

    wave.object->XVelocity = WAVE_X_VELOCITY;
    return WAVE_X_VELOCITY;
}

/* One frame of the multi-swing charge attack. */
static ChargeStepResult_battle_chargeAttackStep run_charge_attack_frame(u32 step_value, u32 sound_param, u32 *z_value,
                                                                        BattleObject *object,
                                                                        AIAttackVars *attack_vars) {
    ChargeStepResult_battle_chargeAttackStep frame;
    frame.last_value = check_extra_swing_input(step_value, sound_param, z_value, attack_vars, object->AIDataPtr);

    if (attack_vars->StepInitialized == 0) {
        frame.last_value = start_swing(z_value, object, attack_vars);
    }

    if (attack_vars->StepTimer == SWING_HIT_FRAME) {
        if (attack_vars->ChargeCycles < FINAL_SWING_CYCLE) {
            if (attack_vars->ChargeCycles == EXTRA_INPUT_OPEN_CYCLE) {
                attack_vars->ExtraSwingInputState = 1;
            }
            frame.last_value = slash(z_value, object, attack_vars);
        } else {
            frame.last_value = launch_wave(z_value, object, attack_vars);
        }
    }

    u32 timer = attack_vars->StepTimer;
    attack_vars->StepTimer = timer - 1;
    if (timer != 0) {
        frame.timer_or_next_step = timer - 1;
        return frame;
    }

    /* Swing finished: begin the next one, or move on when all are done */
    u32 cycles = attack_vars->ChargeCycles + 1;
    attack_vars->ChargeCycles = cycles;
    u32 swingCount = attack_vars->Unk_40;
    frame.last_value = swingCount;
    if ((s32)cycles < (s32)swingCount) {
        frame.timer_or_next_step = 0;
        attack_vars->StepInitialized = frame.timer_or_next_step;
    } else {
        frame.timer_or_next_step = STEP_AFTER_LAST_SWING;
        attack_vars->StepAndInitFlag = frame.timer_or_next_step;
    }
    return frame;
}

/* One frame of the charge attack, for the attack step dispatcher. z_value is the height of the next spawn
 * and receives the last one used. */
ChargeStepResult_battle_chargeAttackStep charge_attack_step_battle_chargeAttackStep(u32 step_value,
                                                                                    BattleObject *object,
                                                                                    AIAttackVars *attack_vars,
                                                                                    u32 *z_value) {
    return run_charge_attack_frame(step_value, 0, z_value, object, attack_vars);
}

/* battle_chargeAttackStep(r5 = battle object, r7 = attack vars).
 * On the slash frame r1 stays as the effect spawn left it.
 * r4 to r7 are restored because the calls made along the way can overwrite them. */
Next battle_chargeAttackStep(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    u32 z_value = R3;
    ChargeStepResult_battle_chargeAttackStep res =
        run_charge_attack_frame(R1, R2, &z_value, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = res.last_value;
    R3 = z_value;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWaitForObject ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Object flag cleared when the wait begins, and the number of frames to wait. */
#define WAIT_CLEARED_OBJECT_FLAG               0x40
#define WAIT_FRAMES_ai_attackStepWaitForObject 5
/* Stored in the StepInitialized byte to mark that the wait has been set up. */
/* Mask with every bit set: as a keep mask it leaves a value as it was. */
#define ALL_BITS 0xFFFFFFFFu

/* Attack step: count down the step timer while the attack's object does its work,
 * then drop the references to that object and leave the attack state.
 * framesLeft receives the counted down timer while waiting, and 0 once the attack has ended.
 * While waiting, the returned record keeps the caller's values, apart from the collision
 * data that setting up the wait hands back in place of carriedPointer. */
static ExitAttackResult step_attack_wait(BattleObject *object, AIAttackVars *attackVars, u32 carriedPointer,
                                         s32 *framesLeft) {
    if (attackVars->StepInitialized == 0) {
        /* First frame: set up the wait. */
        carriedPointer = clear_object_flags(WAIT_CLEARED_OBJECT_FLAG, object).collision_data;
        attackVars->StepTimer = WAIT_FRAMES_ai_attackStepWaitForObject;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;

    if (remaining >= 0) {
        /* Still waiting: the timer decrement leaves the carry set. */
        *framesLeft = remaining;
        return (ExitAttackResult){carriedPointer, 1, ALL_BITS, 0, 0};
    }

    object->RelatedObject1Ptr = NULL;
    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;

    *framesLeft = 0;
    return exit_attack_state_object_exitAttackState(object);
}

/* The attack wait step for typed callers: returns the frames left and the flags it ends with. */
WaitStepResult_ai_attackStepWaitForObject wait_for_attack_object(BattleObject *object, AIAttackVars *attackVars) {
    s32 framesLeft;
    ExitAttackResult outcome = step_attack_wait(object, attackVars, 0, &framesLeft);
    bool carry = outcome.carry != 0;

    /* The value, a value with the step's N and Z flags, and two addends that give its C and V flags. */
    WaitStepResult_ai_attackStepWaitForObject result = {
        framesLeft,
        framesLeft == 0 ? 0 : 1,
        carry ? ALL_BITS : 0,
        carry ? 1 : 0,
    };

    return result;
}

Next ai_attackStepWaitForObject(void) {
    s32 framesLeft;
    ExitAttackResult outcome = step_attack_wait(G(BattleObject, R5), G(AIAttackVars, R7), R1, &framesLeft);
    R1 = outcome.ai_or_collision_data;
    R3 = (R3 & outcome.keep_mask) | outcome.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchOnHitElement ── */
/*
 * aiAttack_dispatchOnHitElement: Dispatches an AI attack's update to one of two handlers chosen by the attack's
 * AttackStep flag, tail-calling either the hit handler (aiAttack_spawnType46ObjectStep_80F00B0) or the per-frame timer tick
 * (aiAttack_tickTimerAndExitWhenDone).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F0094-080F00B0 THUMB, bn6f asm31.s:131394). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_dispatchOnHitElement_typed) */
static Next L_aiAttack_dispatchOnHitElement(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR;
L_080F0094:;
    /* 080F0094: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080F0096: ldr r1, off_80F00A4 // =off_80F00A8 */
    r1 = A_off_80F00A8;
    /* 080F0098: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 080F009A: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080F009C: mov lr, pc */
    lr = 0x80F00A0;
    /* 080F009E: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80F00A0, 0)) {
            RET_MISMATCH(0x80F00A0);
        }
    }
    /* 080F00A0: pop {pc} */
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
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 aiAttack_dispatchOnHitElement_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 attack_object, u32 a8,
                                               u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = attack_object;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_aiAttack_dispatchOnHitElement);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_dispatchOnHitElement(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = attack_object, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_dispatchOnHitElement(void) {
    R0 = aiAttack_dispatchOnHitElement_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── aiAttack_spawnType46ObjectStep_80F00B0 ── */
/*
 * aiAttack_spawnType46ObjectStep_80F00B0: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F00B0-080F00F2 THUMB, bn6f asm31.s:131413). Contract: inputs r1 r2 r3 r5 r7 r10 lr; outputs nz c v r0 r1
 * r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80F00B0_typed) */
static Next L_aiAttack_spawnType46ObjectStep_80F00B0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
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
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r4 = R4, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080F00B0:;
    /* 080F00B0: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080F00B2: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080F00B4: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080F00D2;
    }
    /* 080F00B6: bne loc_80F00D2 */
    /* 080F00B8: mov r0, #0xc */
    r0 = 0xC;
    /* 080F00BA: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80F00BE | 1u;
        CALL_LEAF(object_setAnimation, 0x80F00BE);
        SYNC_CHECK(0x80F00BE, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x80F00BE);
    }
    /* 080F00BE: bl object_setDefaultCounterTime */
    {
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80F00C2 | 1u;
        CALL_LEAF(object_setDefaultCounterTime, 0x80F00C2);
        SYNC_CHECK(0x80F00C2, R4, R6, R7);
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80F00C2);
    }
    /* 080F00C2: mov r0, #1 */
    r0 = 1;
    /* 080F00C4: lsl r0, r0, #OBJECT_FLAGS_UNK_BIT_22_BIT */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080F00C6: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80F00CA | 1u;
        CALL_LEAF(object_setFlag1, 0x80F00CA);
        SYNC_CHECK(0x80F00CA, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x80F00CA);
    }
    /* 080F00CA: mov r0, #0xf */
    r0 = 0xF;
    /* 080F00CC: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F00CE: mov r0, #4 */
    r0 = 4;
    /* 080F00D0: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
L_080F00D2:;
    /* 080F00D2: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080F00D4: cmp r0, #0xd */
    if (r0 != 0xD) {
        goto L_080F00E0;
    }
    /* 080F00D6: bne loc_80F00E0 */
    /* 080F00D8: ldr r4, [r7,#oAIAttackVars_AttackBoost2] */
    r4 = LD32(r7 + oAIAttackVars_AttackBoost2);
    /* 080F00DA: ldr r6, [r7,#oAIAttackVars_Damage] */
    r6 = LD32(r7 + oAIAttackVars_Damage);
    /* 080F00DC: bl battle_spawnType46LinkedObject */
    {
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R7) LR = (u32)0x80F00E0 | 1u;
        CALL_LEAF(battle_spawnType46LinkedObject, 0x80F00E0);
        SYNC_CHECK(0x80F00E0, R7);
        lr = LR;
        RET_ASSERT(0x80F00E0);
    }
L_080F00E0:;
    /* 080F00E0: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080F00E2: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080F00E4: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F00E6: bge locret_80F00F0 */
    if (COND_GE) {
        goto L_080F00F0;
    }
    /* 080F00E8: mov r0, #0xf */
    r0 = 0xF;
    /* 080F00EA: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F00EC: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080F00EE: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080F00F0:;
    /* 080F00F0: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r5, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80F00B0_typed(u32 a1, u32 a2, u32 a3, u32 a5, u32 a7) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_spawnType46ObjectStep_80F00B0);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_spawnType46ObjectStep_80F00B0(r1 = a1, r2 = a2, r3 = a3, r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_spawnType46ObjectStep_80F00B0(void) {
    R0 = sub_80F00B0_typed(R1, R2, R3, R5, R7);
    return DONE;
}

/* ── aiAttack_dispatchRapidBusterStep_80F00F2 ── */
/*
 * aiAttack_dispatchRapidBusterStep_80F00F2: Proposed name: aiAttack_dispatchRapidBusterStep_80F00F2. Dispatches the current rapid buster
 * attack step by AttackStep index into a three-entry jump table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F00F2-080F0110 THUMB, bn6f asm31.s:131451). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80F00F2_typed) */
static Next L_aiAttack_dispatchRapidBusterStep_80F00F2(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR;
L_080F00F2:;
    /* 080F00F2: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080F00F4: ldr r1, off_80F0100 // =off_80F0104 */
    r1 = A_off_80F0104;
    /* 080F00F6: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 080F00F8: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080F00FA: mov lr, pc */
    lr = 0x80F00FE;
    /* 080F00FC: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80F00FE, 0)) {
            RET_MISMATCH(0x80F00FE);
        }
    }
    /* 080F00FE: pop {pc} */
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
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 sub_80F00F2_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                             u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_aiAttack_dispatchRapidBusterStep_80F00F2);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_dispatchRapidBusterStep_80F00F2(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_dispatchRapidBusterStep_80F00F2(void) {
    R0 = sub_80F00F2_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── ai_selectRapidBusterPattern ── */
/*
 * ai_selectRapidBusterPattern: RNG-selects one of six 3-byte rapid-buster patterns from byte_80F0138, stores
 * its pointer in oAIAttackVars_ScratchVar, sets AttackStep=4, then jumps to ai_attackRapidBuster.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F0110-080F014C THUMB, bn6f asm31.s:131472). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r8 r9 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_selectRapidBusterPattern_typed) */
static Next L_ai_selectRapidBusterPattern(void) {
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, c = cpu.c, v = cpu.v;
L_080F0110:;
    /* 080F0110: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080F0112: mov r0, #0 */
    r0 = 0;
    /* 080F0114: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F0116: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R7) LR = (u32)0x80F011A | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x80F011A);
        SYNC_CHECK(0x80F011A, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F011A);
    }
    /* 080F011A: mov r1, #6 */
    r1 = 6;
    /* 080F011C: svc 6 */
    SWI(6);
    /* 080F011E: mov r0, #3 */
    r0 = 3;
    /* 080F0120: mul r0, r1 */
    r0 = r0 * r1;
    /* 080F0122: ldr r1, off_80F0134 // =byte_80F0138 */
    r1 = A_byte_80F0138;
    /* 080F0124: add r0, r0, r1 */
    r0 = ADDS(r0, r1);
    /* 080F0126: str r0, [r7,#oAIAttackVars_ScratchVar] */
    ST32(r7 + oAIAttackVars_ScratchVar, r0);
    /* 080F0128: mov r0, #4 */
    r0 = 4;
    /* 080F012A: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 080F012C: bl ai_attackRapidBuster */
    {
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x80F0130 | 1u;
        CALL_LEAF(ai_attackRapidBuster, 0x80F0130);
        SYNC_CHECK(0x80F0130, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80F0130);
    }
    /* 080F0130: pop {pc} */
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
static u32 ai_selectRapidBusterPattern_typed(u32 a5, u32 ai_attacker_object) {
    R5 = a5;
    R7 = ai_attacker_object;
    u32 return_address = LR;
    run(L_ai_selectRapidBusterPattern);
    LR = return_address;
    return R0;
}

/*
 * ai_selectRapidBusterPattern(r5 = a5, r7 = ai_attacker_object) -> r0. The other results its contract lists (nz
 * c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 lr) stay in the guest registers as the lifted body leaves them. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_selectRapidBusterPattern(void) {
    R0 = ai_selectRapidBusterPattern_typed(R5, R7);
    return DONE;
}

/* ── ai_attackRapidBuster ── */
/*
 * ai_attackRapidBuster: Enemy AI attack state that repeatedly fires buster shots (up to ~9 shots on a
 * step/charge cycle counter) then ends the attack.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F014C-080F01E8 THUMB, bn6f asm31.s:131500). Contract: inputs r2 r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 r8 r9 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackRapidBuster_typed) */
static Next L_ai_attackRapidBuster(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R3 = r3;                                                                                                       \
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
    u32 r0 = R0, r1 = R1, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080F014C:;
    /* 080F014C: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080F014E: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080F0150: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080F0188;
    }
    /* 080F0152: bne loc_80F0188 */
    /* 080F0154: mov r0, #0xe */
    r0 = 0xE;
    /* 080F0156: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80F015A | 1u;
        CALL_LEAF(object_setAnimation, 0x80F015A);
        SYNC_CHECK(0x80F015A, R3, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80F015A);
    }
    /* 080F015A: mov r0, #0xff */
    r0 = 0xFF;
    /* 080F015C: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 080F015E: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 080F0160: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080F0162: bne loc_80F016A */
    if (COND_NE) {
        goto L_080F016A;
    }
    /* 080F0164: bl ai_clearAttackVar */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80F0168 | 1u;
        CALL_LEAF(ai_clearAttackVar, 0x80F0168);
        SYNC_CHECK(0x80F0168, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80F0168);
    }
    /* 080F0168: b loc_80F0178 */
    goto L_080F0178;
L_080F016A:;
    /* 080F016A: ldr r0, [r5,#oBattleObject_AIDataPtr] */
    r0 = LD32(r5 + oBattleObject_AIDataPtr);
    /* 080F016C: ldr r0, [r0,#oAIData_TempAttackObjectPtr] */
    r0 = LD32(r0 + oAIData_TempAttackObjectPtr);
    /* 080F016E: bl battle_setEntityField11FF */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80F0172 | 1u;
        CALL_LEAF(battle_setEntityField11FF, 0x80F0172);
        SYNC_CHECK(0x80F0172, R3, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80F0172);
    }
    /* 080F0172: ldr r0, [r5,#oBattleObject_RelatedObject2Ptr] */
    r0 = LD32(r5 + oBattleObject_RelatedObject2Ptr);
    /* 080F0174: bl battle_EndObjectCurrentAnim_80C44D2 */
    {
        R0 = r0;
        cpu.v = v;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80F0178 | 1u;
        CALL_LEAF(battle_EndObjectCurrentAnim_80C44D2, 0x80F0178);
        SYNC_CHECK(0x80F0178, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80F0178);
    }
L_080F0178:;
    /* 080F0178: mov r0, #1 */
    r0 = 1;
    /* 080F017A: lsl r0, r0, #OBJECT_FLAGS_UNK_BIT_22_BIT */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080F017C: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80F0180 | 1u;
        CALL_LEAF(object_setFlag1, 0x80F0180);
        SYNC_CHECK(0x80F0180, R3, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80F0180);
    }
    /* 080F0180: mov r0, #0 */
    r0 = 0;
    /* 080F0182: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F0184: mov r0, #4 */
    r0 = 4;
    /* 080F0186: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
L_080F0188:;
    /* 080F0188: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080F018A: cmp r0, #1 */
    if (r0 != 1) {
        goto L_080F01C8;
    }
    /* 080F018C: bne loc_80F01C8 */
    /* 080F018E: mov r0, #SOUND_BUSTER_6A */
    r0 = SOUND_BUSTER_6A;
    /* 080F0190: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R3, R4, R5, R6, R7) LR = (u32)0x80F0194 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80F0194);
        SYNC_CHECK(0x80F0194, R1, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80F0194);
    }
    /* 080F0194: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 080F0196: mov r1, #3 */
    r1 = 3;
    /* 080F0198: svc 6 */
    SWI(6);
    /* 080F019A: ldr r0, [r7,#oAIAttackVars_ScratchVar] */
    r0 = LD32(r7 + oAIAttackVars_ScratchVar);
    /* 080F019C: ldrsb r0, [r0,r1] */
    r0 = LDS8(r0 + r1);
    /* 080F019E: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080F01A0: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080F01A2: push {r1} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r1);
    }
    /* 080F01A4: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80F01A8 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80F01A8, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80F01A8);
    }
    /* 080F01A8: ldrb r1, [r5,#oBattleObject_PanelX] */
    r1 = LD8(r5 + oBattleObject_PanelX);
    /* 080F01AA: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080F01AC: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 080F01AE: mov r3, #0x18 */
    r3 = 0x18;
    /* 080F01B0: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080F01B2: ldrh r4, [r7,#oAIAttackVars_AttackBoost2] */
    r4 = LD16(r7 + oAIAttackVars_AttackBoost2);
    /* 080F01B4: ldr r6, [r7,#oAIAttackVars_Damage] */
    r6 = LD32(r7 + oAIAttackVars_Damage);
    /* 080F01B6: bl battle_SpawnAndInitObjectType3_80C4FFE */
    {
        R0 = r0;
        R1 = r1;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F01BA | 1u;
        CALL_LEAF(battle_SpawnAndInitObjectType3_80C4FFE, 0x80F01BA);
        SYNC_CHECK(0x80F01BA, R5, R7);
        r0 = R0;
        r1 = R1;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80F01BA);
    }
    /* 080F01BA: push {r7} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r7);
    }
    /* 080F01BC: mov r4, #5 */
    r4 = 5;
    /* 080F01BE: mov r7, #0x4c */
    r7 = 0x4C;
    /* 080F01C0: add r7, r7, r5 */
    r7 = r7 + r5;
    /* 080F01C2: bl spawn_t1_0x5_tempAttackObject_80B8E30 */
    {
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5, R6) LR = (u32)0x80F01C6 | 1u;
        CALL_LEAF(spawn_t1_0x5_tempAttackObject_80B8E30, 0x80F01C6);
        SYNC_CHECK(0x80F01C6, R5, R6);
        r1 = R1;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80F01C6);
    }
    /* 080F01C6: pop {r7} */
    {
        u32 a = SP;
        r7 = LD32(a);
        SP = a + 4;
    }
L_080F01C8:;
    /* 080F01C8: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080F01CA: add r0, #1 */
    r0 = r0 + 1;
    /* 080F01CC: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F01CE: cmp r0, #5 */
    nz = SUBS(r0, 5);
    /* 080F01D0: ble locret_80F01E6 */
    if (COND_LE) {
        goto L_080F01E6;
    }
    /* 080F01D2: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 080F01D4: add r0, #1 */
    r0 = r0 + 1;
    /* 080F01D6: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080F01D8: cmp r0, #9 */
    nz = SUBS(r0, 9);
    /* 080F01DA: bge loc_80F01E2 */
    if (COND_GE) {
        goto L_080F01E2;
    }
    /* 080F01DC: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080F01DE: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080F01E0: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
L_080F01E2:;
    /* 080F01E2: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 080F01E4: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080F01E6:;
    /* 080F01E6: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r5, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_attackRapidBuster_typed(u32 a2, u32 battle_object, u32 ai_attack_vars) {
    R2 = a2;
    R5 = battle_object;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_attackRapidBuster);
    LR = return_address;
    return R0;
}

/*
 * ai_attackRapidBuster(r2 = a2, r5 = battle_object, r7 = ai_attack_vars) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 lr) stay in the guest registers as the lifted body leaves them.
 * The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackRapidBuster(void) {
    R0 = ai_attackRapidBuster_typed(R2, R5, R7);
    return DONE;
}

/* ── ai_attackCountdownExit ── */
/*
 * ai_attackCountdownExit: AI attack wind-up tick: on first run, writes 5 to oAIAttackVars_StepTimer and 4 to
 * oAIAttackVars_AttackElement as a 'done' flag; subsequent calls decrement StepTimer and return while it stays
 * ≥ 0 (6 ticks total); when it goes negative, clears oBattleObject_RelatedObject1Ptr and
 * oAIData_TempAttackObjectPtr, then calls object_exitAttackState.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F01E8-080F020E THUMB, bn6f asm31.s:131583). Contract: inputs r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r4
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackCountdownExit_typed) */
static Next L_ai_attackCountdownExit(void) {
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
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080F01E8:;
    /* 080F01E8: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080F01EA: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080F01EC: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080F01F8;
    }
    /* 080F01EE: bne loc_80F01F8 */
    /* 080F01F0: mov r0, #5 */
    r0 = 5;
    /* 080F01F2: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F01F4: mov r0, #4 */
    r0 = 4;
    /* 080F01F6: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
L_080F01F8:;
    /* 080F01F8: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080F01FA: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080F01FC: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F01FE: bge locret_80F020C */
    if (COND_GE) {
        goto L_080F020C;
    }
    /* 080F0200: mov r0, #0 */
    r0 = 0;
    /* 080F0202: str r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    ST32(r5 + oBattleObject_RelatedObject1Ptr, r0);
    /* 080F0204: ldr r1, [r5,#oBattleObject_AIDataPtr] */
    r1 = LD32(r5 + oBattleObject_AIDataPtr);
    /* 080F0206: str r0, [r1,#oAIData_TempAttackObjectPtr] */
    ST32(r1 + oAIData_TempAttackObjectPtr, r0);
    /* 080F0208: bl object_exitAttackState */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R4, R5) LR = (u32)0x80F020C | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x80F020C, R4, R5);
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80F020C, 0)) {
            R4 = r4;
            RET_MISMATCH(0x80F020C);
        }
    }
L_080F020C:;
    /* 080F020C: pop {r4,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_attackCountdownExit_typed(u32 battle_object_ptr, u32 a6, u32 ai_attack_vars) {
    R5 = battle_object_ptr;
    R6 = a6;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_attackCountdownExit);
    LR = return_address;
    return R0;
}

/*
 * ai_attackCountdownExit(r5 = battle_object_ptr, r6 = a6, r7 = ai_attack_vars) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackCountdownExit(void) {
    R0 = ai_attackCountdownExit_typed(R5, R6, R7);
    return DONE;
}

/* ── aiAttack_dispatchChargeProjectileStep_80F020E ── */
/*
 * aiAttack_dispatchChargeProjectileStep_80F020E: Proposed name: aiAttack_dispatchHitElementPair_80F020E. Dispatches an AI attack step by
 * AttackStep index into a two-entry jump table.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F020E-080F0228 THUMB, bn6f asm31.s:131609). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80F020E_typed) */
static Next L_aiAttack_dispatchChargeProjectileStep_80F020E(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR;
L_080F020E:;
    /* 080F020E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080F0210: ldr r1, off_80F021C // =off_80F0220 */
    r1 = A_off_80F0220;
    /* 080F0212: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 080F0214: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080F0216: mov lr, pc */
    lr = 0x80F021A;
    /* 080F0218: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80F021A, 0)) {
            RET_MISMATCH(0x80F021A);
        }
    }
    /* 080F021A: pop {pc} */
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
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 sub_80F020E_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                             u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_aiAttack_dispatchChargeProjectileStep_80F020E);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_dispatchChargeProjectileStep_80F020E(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_dispatchChargeProjectileStep_80F020E(void) {
    R0 = sub_80F020E_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── aiAttack_beginChargeAndSpawnProjectile_80F0228 ── */
/*
 * aiAttack_beginChargeAndSpawnProjectile_80F0228: Proposed name:
 * aiAttack_beginChargeAndSpawnProjectile_80F0228. Starts a charge attack: sets animation 0xF, resets the
 * counter time, sets a flag bit, loads the step timer and charge cycles (16), spawns a type E object at a panel
 * position derived from alliance, and sets AttackStep to 4.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F0228-080F0262 THUMB, bn6f asm31.s:131627). Contract: inputs r3 r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_beginChargeAndSpawnProjectile_80F0228_typed) */
static Next L_aiAttack_beginChargeAndSpawnProjectile_80F0228(void) {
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
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c;
L_080F0228:;
    /* 080F0228: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080F022A: mov r0, #0xf */
    r0 = 0xF;
    /* 080F022C: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x80F0230 | 1u;
        CALL_LEAF(object_setAnimation, 0x80F0230);
        SYNC_CHECK(0x80F0230, R2, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80F0230);
    }
    /* 080F0230: bl object_setDefaultCounterTime */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80F0234 | 1u;
        CALL_LEAF(object_setDefaultCounterTime, 0x80F0234);
        SYNC_CHECK(0x80F0234, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80F0234);
    }
    /* 080F0234: mov r0, #1 */
    r0 = 1;
    /* 080F0236: lsl r0, r0, #OBJECT_FLAGS_UNK_BIT_22_BIT */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080F0238: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80F023C | 1u;
        CALL_LEAF(object_setFlag1, 0x80F023C);
        SYNC_CHECK(0x80F023C, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80F023C);
    }
    /* 080F023C: ldrb r0, [r7,#oAIAttackVars_TimerOrCycles] */
    r0 = LD8(r7 + oAIAttackVars_TimerOrCycles);
    /* 080F023E: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F0240: mov r0, #0x10 */
    r0 = 0x10;
    /* 080F0242: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080F0244: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080F0246: mov r1, #1 */
    r1 = 1;
    /* 080F0248: eor r0, r1 */
    r0 = r0 ^ r1;
    /* 080F024A: mov r1, #3 */
    r1 = 3;
    /* 080F024C: mul r0, r1 */
    r0 = r0 * r1;
    /* 080F024E: add r0, #2 */
    r0 = r0 + 2;
    /* 080F0250: mov r1, #2 */
    r1 = 2;
    /* 080F0252: mov r2, #0 */
    r2 = 0;
    /* 080F0254: ldr r4, [r7,#oAIAttackVars_AttackBoost2] */
    r4 = LD32(r7 + oAIAttackVars_AttackBoost2);
    /* 080F0256: ldr r6, [r7,#oAIAttackVars_Damage] */
    r6 = LD32(r7 + oAIAttackVars_Damage);
    /* 080F0258: bl object_spawnTypeEFromSourceObject */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F025C | 1u;
        CALL_LEAF(object_spawnTypeEFromSourceObject, 0x80F025C);
        SYNC_CHECK(0x80F025C, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        c = cpu.c;
        RET_ASSERT(0x80F025C);
    }
    /* 080F025C: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080F025E: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 080F0260: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r3,
 * r5, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_beginChargeAndSpawnProjectile_80F0228_typed(u32 a3, u32 a5, u32 a7) {
    R3 = a3;
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_beginChargeAndSpawnProjectile_80F0228);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_beginChargeAndSpawnProjectile_80F0228(r3 = a3, r5 = a5, r7 = a7) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them.
 * The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_beginChargeAndSpawnProjectile_80F0228(void) {
    R0 = aiAttack_beginChargeAndSpawnProjectile_80F0228_typed(R3, R5, R7);
    return DONE;
}

/* ── aiAttack_tickChargeWobbleAndExit_80F0262 ── */
/*
 * aiAttack_tickChargeWobbleAndExit_80F0262: Proposed name: aiAttack_tickChargeWobbleAndExit_80F0262. Per-frame
 * update for a charging attack. It counts charge cycles and plays sound effect 0x128 each time the count passes
 * 0x10. On alternate frames it moves the object to its panel position and adds a random X jitter. When the step
 * timer goes below zero it snaps to the panel position and ends the attack.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080F0262-080F02A2 THUMB, bn6f asm31.s:131658). Contract: inputs r2 r3 r5 r6 r7 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_tickChargeWobbleAndExit_80F0262_typed) */
static Next L_aiAttack_tickChargeWobbleAndExit_80F0262(void) {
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
L_080F0262:;
    /* 080F0262: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080F0264: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 080F0266: add r0, #1 */
    r0 = r0 + 1;
    /* 080F0268: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080F026A: cmp r0, #0x10 */
    if ((s32)r0 <= (s32)0x10) {
        goto L_080F027A;
    }
    /* 080F026C: ble loc_80F027A */
    /* 080F026E: mov r0, #0 */
    r0 = 0;
    /* 080F0270: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080F0272: mov r0, #0x29 */
    r0 = 0x29;
    /* 080F0274: add r0, #0xff */
    r0 = r0 + 0xFF;
    /* 080F0276: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R1, R5, R7) LR = (u32)0x80F027A | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80F027A);
        SYNC_CHECK(0x80F027A, R1, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F027A);
    }
L_080F027A:;
    /* 080F027A: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080F027C: mov r1, #2 */
    r1 = 2;
    /* 080F027E: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_080F0290;
    }
    /* 080F0280: bne loc_80F0290 */
    /* 080F0282: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80F0286 | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80F0286);
        SYNC_CHECK(0x80F0286, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F0286);
    }
    /* 080F0286: ldr r1, [r5,#oBattleObject_X] */
    r1 = LD32(r5 + oBattleObject_X);
    /* 080F0288: mov r0, #3 */
    r0 = 3;
    /* 080F028A: bl AddRandomVarianceToTwoCoords */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x80F028E | 1u;
        CALL_LEAF(AddRandomVarianceToTwoCoords, 0x80F028E);
        SYNC_CHECK(0x80F028E, R5, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80F028E);
    }
    /* 080F028E: str r1, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r1);
L_080F0290:;
    /* 080F0290: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080F0292: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080F0294: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080F0296: bge locret_80F02A0 */
    if (COND_GE) {
        goto L_080F02A0;
    }
    /* 080F0298: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80F029C | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80F029C);
        SYNC_CHECK(0x80F029C, R5, R7);
        lr = LR;
        RET_ASSERT(0x80F029C);
    }
    /* 080F029C: bl object_exitAttackState */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R5) LR = (u32)0x80F02A0 | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x80F02A0, R5);
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80F02A0, 0)) {
            RET_MISMATCH(0x80F02A0);
        }
    }
L_080F02A0:;
    /* 080F02A0: pop {pc} */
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
 * r3, r5, r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_tickChargeWobbleAndExit_80F0262_typed(u32 a2, u32 a3, u32 a5, u32 a6, u32 a7) {
    R2 = a2;
    R3 = a3;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_tickChargeWobbleAndExit_80F0262);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_tickChargeWobbleAndExit_80F0262(r2 = a2, r3 = a3, r5 = a5, r6 = a6, r7 = a7) -> r0. The other
 * results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_tickChargeWobbleAndExit_80F0262(void) {
    R0 = aiAttack_tickChargeWobbleAndExit_80F0262_typed(R2, R3, R5, R6, R7);
    return DONE;
}
