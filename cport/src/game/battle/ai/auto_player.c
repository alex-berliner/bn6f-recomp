/*
 * battle/ai/auto_player.c
 * Lets the computer play a navi: chooses a target, moves and uses chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_clearAIDataStateBlock ── */
enum {
    AI_STATE_BLOCK_OFFSET = 0xF0 /* where the state block starts within the object's AI data */
};

/* A battle object's AI data, layout as this function uses it: a 16-byte state block. */
typedef struct {
    u8 pad_00[AI_STATE_BLOCK_OFFSET];
    u32 unk_F0;
    u32 unk_F4;
    u32 unk_F8;
    u32 unk_FC;
} AiStateRecord;

/* Zero the 16-byte state block in a battle object's AI data.
 * Returns the block's address. */
u32 clear_ai_state_block(BattleObject *object) {
    AiStateRecord *ai_data = (AiStateRecord *)object->AIDataPtr;

    ai_data->unk_F0 = 0;
    ai_data->unk_F4 = 0;
    ai_data->unk_F8 = 0;
    ai_data->unk_FC = 0;
    return (uintptr_t)&ai_data->unk_F0;
}

Next battle_clearAIDataStateBlock(void) {
    clear_ai_state_block(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_tickPlayerCustomState ── */
ChipStepOutcome try_attack_chip_on_target(AiCustomState *aiState, BattleObject *obj, u32 heldTarget, u32 heldOther,
                                          u32 callerCollision, u32 callerPointer, u32 callerValueA, u32 callerValueB,
                                          u32 *chipExtra);
u32 ai_pick_random_row_object(BattleObject *obj, AiCustomState *ai_state);
void pick_target_panel_and_start_attack(BattleObject *user, AiCustomState *ai_state, AIAttackVars *attack_vars,
                                        const u32 *default_filters, const u32 *alt_filters, u32 carried_value);

/* Selectors of off_802D34C (a byte offset; the ROM words, in order: 0x0802d359, 0x0802d3a9, 0x0802d3cb). */
enum {
    RUN_PLAYER_AI_STEP_TRY_ATTACK_CHIP_ON_TARGET = 0,
    RUN_BATTLE_AI_PICK_RANDOM_ROW_OBJECT = 4,
    RUN_AI_PICK_TARGET_PANEL_AND_START_ATTACK_ai_tickPlayerCustomState = 8,
};

/* Tick the player AI's custom screen state: start it with the step that picks a target panel, then run its step. */
u32 tick_player_custom_state(BattleObject *object) {
    /* what the handlers leave in these is not read after the call */
    u32 chipExtra = 0;
    AiCustomState *state = (AiCustomState *)object->AIDataPtr->pad_F0;
    AIAttackVars *attack = (AIAttackVars *)object->AIDataPtr->AttackVars;
    if (state->Started == 0) {
        state->Started = TRUE;
        state->Unk_00 = RUN_AI_PICK_TARGET_PANEL_AND_START_ATTACK_ai_tickPlayerCustomState;
    }
    switch (state->Step) {
    case RUN_PLAYER_AI_STEP_TRY_ATTACK_CHIP_ON_TARGET:
        return try_attack_chip_on_target(state, object, 0, (uintptr_t)attack, 0, 0, 0, 0, &chipExtra).started;
    case RUN_BATTLE_AI_PICK_RANDOM_ROW_OBJECT:
        return ai_pick_random_row_object(object, state);
    case RUN_AI_PICK_TARGET_PANEL_AND_START_ATTACK_ai_tickPlayerCustomState:
        pick_target_panel_and_start_attack(object, state, attack, byte_802D410, byte_802D420, 0);
        return AI_STEP_PICKED_PANEL;
    default: /* past the handler table */
        return 0;
    }
}

/* ai_tickPlayerCustomState(r5 = the object) */
Next ai_tickPlayerCustomState(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r11 = R11, saved_r12 = R12;
    R0 = tick_player_custom_state(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R11 = saved_r11, R12 = saved_r12;
    RETURN_TO_CALLER();
}

/* ── playerAI_stepTryAttackChipOnTarget ── */
AIFlagsResult set_ai_data_flags(u32 flag_bits, BattleObject *battle_object);
void get_target_object_pos(BattleObject *battleObject, u32 *outX, u32 *outY);
PanelActorSearch find_actor_with_collision_on_panel(u32 panel_x, u32 panel_y, u32 alliance);
CurChipLookup lookup_current_chip(BattleObject *battle_object);
AttackChipResult try_execute_attack_chip(BattleObject *battle_obj, u32 caller_r2, u32 caller_r4, u32 caller_r7,
                                         u32 caller_r8, u32 caller_r9, u32 caller_r11, u32 caller_r12);

/* Object flag (ObjectFlags1 bit 9): a target with this set is not attacked */
#define TARGET_NO_ATTACK_FLAG 0x200u
#define NO_CHIP               0xFFFFu

enum {
    LAST_TARGET_CHECK_PHASE = 3, /* the target is checked up to this phase */
    AI_FLAG_CHIP_ATTACK = 4,     /* AI data flag set before firing the chip */
    AI_STEP_GIVE_UP = 4,
    AI_STEP_ATTACK_STARTED = 8
};

/* What the attack step hands back to its caller */

/* AI step: unless the object at the target's panel is flagged as not attackable,
 * try to use the current chip. Moves to the "attack started" step on success,
 * otherwise to the "give up" step.
 * chipExtra receives the chip hand address or the attack boost; it is not
 * written when the target is protected. */
ChipStepOutcome try_attack_chip_on_target(AiCustomState *aiState, BattleObject *obj, u32 heldTarget, u32 heldOther,
                                          u32 callerCollision, u32 callerPointer, u32 callerValueA, u32 callerValueB,
                                          u32 *chipExtra) {
    ChipStepOutcome result;
    u32 searchedTarget = heldTarget;

    result.heldTarget = heldTarget;
    result.heldOther = heldOther;

    /* The target is only checked during the first phases */
    if (aiState->Unk_04 <= LAST_TARGET_CHECK_PHASE) {
        u32 targetX, targetY;
        get_target_object_pos(obj, &targetX, &targetY);

        PanelActorSearch found = find_actor_with_collision_on_panel(targetX, targetY, obj->Alliance);
        searchedTarget = (uintptr_t)found.actor;

        if (found.actor != NULL) {
            if (found.actor->CollisionDataPtr->ObjectFlags1 & TARGET_NO_ATTACK_FLAG) {
                aiState->Unk_00 = AI_STEP_GIVE_UP;
                result.started = 0;
                result.detail = TARGET_NO_ATTACK_FLAG;
                result.last = found.slot;
                return result;
            }
        }
    }

    CurChipLookup lookup = lookup_current_chip(obj);
    result.detail = lookup.offset;
    *chipExtra = (uintptr_t)lookup.hand;
    result.last = NO_CHIP;

    if (lookup.chip != NO_CHIP) {
        set_ai_data_flags(AI_FLAG_CHIP_ATTACK, obj);

        AttackChipResult attack = try_execute_attack_chip(obj, (uintptr_t)lookup.hand, searchedTarget, heldOther,
                                                          callerCollision, callerPointer, callerValueA, callerValueB);
        result.detail = attack.damage;
        *chipExtra = attack.attack_boost;

        if (attack.chip_id != NO_CHIP) {
            aiState->Unk_04 = 0;
            aiState->Unk_00 = AI_STEP_ATTACK_STARTED;
            result.started = 1;
            return result;
        }
    }

    /* No chip in hand, or it could not be executed */
    aiState->Unk_00 = AI_STEP_GIVE_UP;
    result.started = 0;
    return result;
}

/* playerAI_stepTryAttackChipOnTarget(r5 = battle object, r6 = AI step state) -> r0 */
Next playerAI_stepTryAttackChipOnTarget(void) {
    ChipStepOutcome result =
        try_attack_chip_on_target(G(AiCustomState, R6), G(BattleObject, R5), R4, R7, R8, R9, R11, R12, &R2);
    R0 = result.started;
    R4 = result.heldTarget;
    R7 = result.heldOther;
    RETURN_TO_CALLER();
}

/* ── battle_aiPickRandomRowObject ── */
RowPickRegs pick_random_row_object_field(u32 row, BattleObject *object);

enum {
    ROW_PICK_AI_ACTION = 8,     /* value this step writes to the AI work struct */
    ROW_PICK_ATTEMPT_LIMIT = 2, /* the picker is skipped once the counter is above this */
    ROW_PICK_RETRY = 0,
    ROW_PICK_DONE = 2
};

/* Try to pick a panel in the object's row. Done (with the counter reset) if the pick found one or the counter has
 * passed its limit; the limit check skips the pick. */
u32 ai_pick_random_row_object(BattleObject *obj, AiCustomState *ai_state) {
    ai_state->Unk_00 = ROW_PICK_AI_ACTION;
    if (ai_state->Unk_04 <= ROW_PICK_ATTEMPT_LIMIT &&
        pick_random_row_object_field(obj->PanelY, obj).column_or_count == 0) {
        return ROW_PICK_RETRY;
    }
    ai_state->Unk_04 = 0;
    return ROW_PICK_DONE;
}

/* battle_aiPickRandomRowObject(r5 = battle object, r6 = AI state) -> r0 */
Next battle_aiPickRandomRowObject(void) {
    R0 = ai_pick_random_row_object(G(BattleObject, R5), G(AiCustomState, R6));
    RETURN_TO_CALLER();
}

/* ── ai_pickTargetPanelAndStartAttack ── */
u32 object_read_flags(BattleObject *object);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
TargetPanel_battle_pickRandomTargetPanel pick_random_target_panel_battle_pickRandomTargetPanel(BattleObject *object,
                                                                                               u32 requiredFlags,
                                                                                               u32 forbiddenFlags);
SavedRegs_aiAttack_initVarsAndStart_80116AE init_attack_vars_and_start(u32 attackBoost2, u32 duration,
                                                                       u32 difficultyTier, BattleObject *battleObject,
                                                                       u32 r6, u32 savedR4, u32 savedR7);

enum {
    TARGETING_ALT_FLAG = 0x10, /* object flag that selects the second targeting table */
    PANEL_ATTACK_BOOST = 5,    /* AttackBoost2 of the started attack */
    PANEL_ATTACK_DURATION = 8, /* AttackDuration of the started attack */
    PANEL_ATTACK_TIER = 2      /* difficulty tier, stored as AttackVariant */
};

/* Pick a random target panel and start an attack against it, then advance the AI to its next step.
 * carried_value is handed on to the attack setup. */
void pick_target_panel_and_start_attack(BattleObject *user, AiCustomState *ai_state, AIAttackVars *attack_vars,
                                        const u32 *default_filters, const u32 *alt_filters, u32 carried_value) {
    u32 object_flags = object_read_flags(user);

    /* Panel requirements for the random pick; they depend on the object's flags and alliance. */
    const u32 *filter_table = default_filters;
    if (object_flags & TARGETING_ALT_FLAG) {
        filter_table = alt_filters;
    }

    PanelParamPair filters = get_alliance_dependent_panel_param_args(filter_table, user);
    TargetPanel_battle_pickRandomTargetPanel target =
        pick_random_target_panel_battle_pickRandomTargetPanel(user, filters.param, filters.args);

    attack_vars->TargetPanelX = target.x;
    attack_vars->TargetPanelY = target.y;
    attack_vars->TargetObjectPtr = NULL;
    attack_vars->ScratchVarWord = 0;

    init_attack_vars_and_start(PANEL_ATTACK_BOOST, PANEL_ATTACK_DURATION, PANEL_ATTACK_TIER, user, (uintptr_t)ai_state,
                               carried_value, (uintptr_t)attack_vars);

    /* Advance the AI to its next step and reset the halfword at the start of its state. */
    ai_state->Unk_04++;
    ai_state->Unk_00 = 0;
}

/* ai_pickTargetPanelAndStartAttack(r5 = object, r6 = AI state, r7 = attack vars) -> r0 = 3 */
Next ai_pickTargetPanelAndStartAttack(void) {
    u32 saved_r4 = R4, saved_r7 = R7, saved_r5 = R5;
    pick_target_panel_and_start_attack(G(BattleObject, R5), G(AiCustomState, R6), G(AIAttackVars, R7),
                                       G(u32, A_byte_802D410), G(u32, A_byte_802D420), R4);
    R4 = saved_r4;
    R7 = saved_r7;
    R0 = 3;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomTargetPanel ── */
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
RowPickRegs pick_random_row_object_field(u32 row, BattleObject *object);
PickedPanel pick_random_panel_along_row(u32 startX, u32 y, u32 requiredFlags, u32 forbiddenFlags, s32 ownedToSkip,
                                        BattleObject *obj);
u32 get_panels_in_row_filtered_with_checked_index(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out,
                                                  u32 *second_result, u32 *checked_index);
PositiveRngResult step_positive_rng(void);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

enum {
    TARGET_ROW_FIRST = 1,
    TARGET_ROW_LAST = 3,
    TARGET_CANDIDATES_MAX = 24,
    TARGET_ROW_SHIFT = 4, /* a candidate is its column, with its row above it */
    TARGET_COLUMN_MASK = 7
};

/* One random panel of each row that has a target. A row whose search fails leaves a 0 in the list, which is not counted. */
static u32 collect_target_panels(BattleObject *object, u32 required_flags, u32 forbidden_flags, u8 *candidates) {
    u32 count = 0;

    for (u32 row = TARGET_ROW_FIRST; row <= TARGET_ROW_LAST; row++) {
        RowPickRegs target = pick_random_row_object_field(row, object);
        if (target.column_or_count != 0) {
            PickedPanel panel = pick_random_panel_along_row(target.column_or_count, target.row, required_flags,
                                                            forbidden_flags, 0, object);
            *candidates = panel.x | panel.y << TARGET_ROW_SHIFT;
            count += *candidates != 0;
            candidates++;
        }
    }
    return count;
}

/* Every panel with these flags in the rows that have a target. */
static u32 collect_row_panels(BattleObject *object, u32 required_flags, u32 forbidden_flags, u8 *candidates) {
    u32 count = 0;
    u32 second_result, checked_index; /* not needed here */

    for (u32 row = TARGET_ROW_FIRST; row <= TARGET_ROW_LAST; row++) {
        if (pick_random_row_object_field(row, object).column_or_count != 0) {
            count += get_panels_in_row_filtered_with_checked_index(row, required_flags, forbidden_flags,
                                                                   &candidates[count], &second_result, &checked_index);
        }
    }
    return count;
}

/* Pick a panel to move to, in a row that has a target. Without one it is the object's own panel. */
TargetPanel_battle_pickRandomTargetPanel pick_random_target_panel_battle_pickRandomTargetPanel(BattleObject *object,
                                                                                               u32 requiredFlags,
                                                                                               u32 forbiddenFlags) {
    TargetPanel_battle_pickRandomTargetPanel target = {object->PanelX, object->PanelY};
    u8 candidates[TARGET_CANDIDATES_MAX];

    reserve_panel_with_lookup(object->PanelX, object->PanelY, (ObjectHeader *)object);
    u32 count = collect_target_panels(object, requiredFlags, forbiddenFlags, candidates);
    if (count == 0) {
        count = collect_row_panels(object, requiredFlags, forbiddenFlags, candidates);
    }
    if (count != 0) {
        u32 picked = candidates[step_positive_rng().value % count];
        target.x = picked & TARGET_COLUMN_MASK;
        target.y = picked >> TARGET_ROW_SHIFT;
    }
    release_panel_reservation(object->PanelX, object->PanelY, (uintptr_t)object);
    return target;
}

/* battle_pickRandomTargetPanel(r2 = required panel flags, r3 = forbidden ones, r5 = object) -> r0, r1 = panel */
Next battle_pickRandomTargetPanel(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    TargetPanel_battle_pickRandomTargetPanel target =
        pick_random_target_panel_battle_pickRandomTargetPanel(G(BattleObject, R5), R2, R3);
    R0 = target.x, R1 = target.y;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── playerAI_dispatchPickStateStep_802D4C6 ── */
AiChipChoice ai_decide_chip_attack(u32 sound_param, BattleObject *obj, AiCustomState *ai_state,
                                   AIAttackVars *attack_vars);
RowPickAttempt try_pick_row_object(BattleObject *battle_object, AiCustomState *pick_state, AIAttackVars *attack_vars);
void pick_target_panel_and_start_attack(BattleObject *user, AiCustomState *ai_state, AIAttackVars *attack_vars,
                                        const u32 *default_filters, const u32 *alt_filters, u32 carried_value);

/* Selectors of off_802D4E4 (a byte offset; the ROM words, in order: 0x0802d4f1, 0x0802d589, 0x0802d3cb). */
enum {
    RUN_PLAYER_AI_START_RANDOM_CHIP_UNLESS_TARGET_FLAG200 = 0,
    RUN_AI_TRY_PICK_ROW_OBJECT = 4,
    RUN_AI_PICK_TARGET_PANEL_AND_START_ATTACK = 8,
};

/* Run the current step of the player AI's chip choice. */
u32 dispatch_pick_state_step(BattleObject *object) {
    AiCustomState *state = (AiCustomState *)object->AIDataPtr->pad_F0;
    AIAttackVars *attack = (AIAttackVars *)object->AIDataPtr->AttackVars;
    switch (state->Step) {
    case RUN_PLAYER_AI_START_RANDOM_CHIP_UNLESS_TARGET_FLAG200:
        return ai_decide_chip_attack(0, object, state, attack).used_chip;
    case RUN_AI_TRY_PICK_ROW_OBJECT:
        return try_pick_row_object(object, state, attack).status;
    case RUN_AI_PICK_TARGET_PANEL_AND_START_ATTACK:
        pick_target_panel_and_start_attack(object, state, attack, byte_802D410, byte_802D420, 0);
        return AI_STEP_PICKED_PANEL;
    default: /* past the handler table */
        return 0;
    }
}

/* playerAI_dispatchPickStateStep_802D4C6(r5 = the object) */
Next playerAI_dispatchPickStateStep_802D4C6(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    R0 = dispatch_pick_state_step(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── playerAI_startRandomChipUnlessTargetFlag200_802D4F0 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void get_target_object_pos(BattleObject *battleObject, u32 *outX, u32 *outY);
PanelActorSearch find_actor_with_collision_on_panel(u32 panel_x, u32 panel_y, u32 alliance);
u32 pick_random_entry_by_stat_tier(BattleObject *battle_object, u32 *rollQuotient);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);

enum {
    AI_ATTACK_SOUND = 0x182,        /* played once when this AI step begins */
    MAX_COUNT_FOR_TARGET_CHECK = 3, /* the target's panel is only checked up to this count */
    TARGET_WAIT_FLAG = 1 << 9,      /* object flag of the target-panel actor that makes the AI wait */

    AI_STEP_WAIT = 4,
    AI_STEP_ATTACK = 8,

    NAVI_STAT_DELAY_SELECTOR = 0x2C, /* navi stats byte that is the wait time, but for two values */
    DELAY_SELECTOR_QUICK_FIRST = 0xB,
    DELAY_SELECTOR_QUICK_SECOND = 0xC,
    ATTACK_DELAY_QUICK = 2,

    CHIP_WITH_BORROWED_DAMAGE = 0x153, /* this chip takes its damage from the chip below */
    DAMAGE_SOURCE_CHIP = 0x52,
    EXTRA_DAMAGE_FLAG = 0x80,
    SET_ATTACK5_ATTACK_VARS_UNK_1C = 5 /* attack variable set when the attack starts */
};

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[10];
    u8 ExtraDamage;    /* 0x0A */
    u8 AttackType;     /* 0x0B */
    u8 DifficultyTier; /* 0x0C */
    u8 pad_0D[2];
    u8 PwrAtkState;  /* 0x0F */
    u32 AttackBoost; /* 0x10 */
    u8 pad_14[6];
    u16 Damage; /* 0x1A */
} RandomChipRecord;

/* Is there an actor on the target's panel with the wait flag set? */
static bool target_panel_has_flagged_actor(BattleObject *obj) {
    u32 target_x;
    u32 target_y;
    get_target_object_pos(obj, &target_x, &target_y);

    BattleObject *actor = find_actor_with_collision_on_panel(target_x, target_y, obj->Alliance).actor;
    if (actor == NULL) {
        return false;
    }

    return (actor->CollisionDataPtr->ObjectFlags1 & TARGET_WAIT_FLAG) != 0;
}

/* Roll a random chip and load its attack parameters into the attack variables. */
static AiChipChoice set_up_random_chip(BattleObject *obj, AiCustomState *ai_state, AIAttackVars *attack_vars) {
    ai_state->Unk_04 = 0;

    u32 roll_quotient;
    u32 chip_id = pick_random_entry_by_stat_tier(obj, &roll_quotient);
    attack_vars->ChipID = chip_id;

    const RandomChipRecord *chip = (const RandomChipRecord *)chip_data_ptr_getChip8021DA8(chip_id).addr;
    attack_vars->AttackVariant = chip->DifficultyTier;
    attack_vars->BoostTimerAndStepIndexes = chip->AttackBoost;
    attack_vars->Damage = chip->Damage;
    attack_vars->ExtraDamage = chip->ExtraDamage | EXTRA_DAMAGE_FLAG;

    if (attack_vars->ChipID == CHIP_WITH_BORROWED_DAMAGE) {
        const RandomChipRecord *damage_chip =
            (const RandomChipRecord *)chip_data_ptr_getChip8021DA8(DAMAGE_SOURCE_CHIP).addr;
        attack_vars->Damage = damage_chip->Damage;
    }

    set_object_attack(obj, chip->AttackType, SET_ATTACK5_ATTACK_VARS_UNK_1C);

    attack_vars->PwrAtkState = chip->PwrAtkState;
    ai_state->Unk_00 = AI_STEP_ATTACK;

    return (AiChipChoice){.used_chip = 1};
}

/* A flagged actor is on the target's panel: hold the chip and wait. */
static AiChipChoice wait_before_attacking(BattleObject *obj, AiCustomState *ai_state) {
    ai_state->Unk_00 = AI_STEP_WAIT;

    u8 delay_selector = get_alliance_navi_stats_byte(obj, NAVI_STAT_DELAY_SELECTOR);
    u32 delay = delay_selector;
    if (delay_selector == DELAY_SELECTOR_QUICK_FIRST || delay_selector == DELAY_SELECTOR_QUICK_SECOND) {
        delay = ATTACK_DELAY_QUICK;
    }
    ai_state->Unk_06 = delay;

    return (AiChipChoice){.used_chip = 0};
}

/* AI chip decision: play the sound once, then either wait or set up a random chip attack. */
AiChipChoice ai_decide_chip_attack(u32 sound_param, BattleObject *obj, AiCustomState *ai_state,
                                   AIAttackVars *attack_vars) {
    if (ai_state->Started == 0) {
        ai_state->Started = 1;
        play_sound_effect(AI_ATTACK_SOUND, sound_param);
    }

    if (ai_state->Unk_04 <= MAX_COUNT_FOR_TARGET_CHECK && target_panel_has_flagged_actor(obj)) {
        return wait_before_attacking(obj, ai_state);
    }

    return set_up_random_chip(obj, ai_state, attack_vars);
}

Next playerAI_startRandomChipUnlessTargetFlag200_802D4F0(void) {
    AiChipChoice choice = ai_decide_chip_attack(R2, G(BattleObject, R5), G(AiCustomState, R6), G(AIAttackVars, R7));
    R0 = choice.used_chip;
    RETURN_TO_CALLER();
}

/* ── ai_tryPickRowObject ── */
RowPickRegs pick_random_row_object_field(u32 row, BattleObject *object);

enum { PICK_FAILED = 0, PICK_KEEP_TRYING = 2, PICK_STATE_AFTER_GIVE_UP = 8 };

/* ai_tryPickRowObject: 0802D588-0802D5A8 THUMB, bn6f asm03_0.s:16471.
 * Picks a random object in the battle object's row and counts down the attempt
 * counter of the pick state. The status says to keep trying while attempts remain.
 * If nothing was picked or the attempts ran out, the pick state moves on and the
 * status is failure. The rest of the picker's result is handed back to the caller. */
RowPickAttempt try_pick_row_object(BattleObject *battle_object, AiCustomState *pick_state, AIAttackVars *attack_vars) {
    RowPickAttempt attempt;
    attempt.pick = pick_random_row_object_field(battle_object->PanelY, battle_object);

    if (attempt.pick.column_or_count == 0) {
        pick_state->Unk_00 = PICK_STATE_AFTER_GIVE_UP;
        attempt.status = PICK_FAILED;
        return attempt;
    }

    /* Count down one attempt. The 16-bit store truncates; the zero test uses the 32-bit difference. */
    u32 attempts_left = pick_state->Unk_06 - 1;
    pick_state->Unk_06 = attempts_left;
    if (attempts_left == 0) {
        pick_state->Unk_00 = PICK_STATE_AFTER_GIVE_UP;
        attempt.status = PICK_FAILED;
        return attempt;
    }

    attempt.status = PICK_KEEP_TRYING;
    return attempt;
}

/* ai_tryPickRowObject(r5 = battle object, r6 = pick state) -> r0 */
Next ai_tryPickRowObject(void) {
    u32 attack_vars = R7;
    RowPickAttempt attempt = try_pick_row_object(G(BattleObject, R5), G(AiCustomState, R6), G(AIAttackVars, R7));
    R0 = attempt.status;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomEntryByStatTier ── */
u32 navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset);

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG(void) {
    return step_positive_rng().value;
}

/* Navi stat whose value, in hundreds, selects the tier. */
#define TIER_STAT_ID  0x3E
#define STAT_PER_TIER 100

/* byte_802D5E4 holds halfword entries, three per tier. The top tier draws from
 * six, so it takes in the three entries that follow its own row. */
#define ENTRIES_PER_TIER 3
#define ENTRIES_TOP_TIER 6
#define TOP_TIER         9

/* Pick a random table entry for the tier given by the navi's stat:
 * below 200 is tier 0, then one tier per further 100, capped at 9.
 * *rollQuotient receives the magnitude of the quotient of the random roll, which the original also hands back. */
u32 pick_random_entry_by_stat_tier(BattleObject *battle_object, u32 *rollQuotient) {
    s32 stat = navi_stats_hword_for_object(battle_object, TIER_STAT_ID);
    s32 hundreds = stat / STAT_PER_TIER;

    s32 tier = 0;
    if (hundreds > 1) {
        tier = hundreds - 1;
        if (tier > TOP_TIER) {
            tier = TOP_TIER;
        }
    }

    const u16 *row = &byte_802D5E4[tier * ENTRIES_PER_TIER];

    s32 roll = call_GetPositiveSignedRNG();
    s32 choices = (tier == TOP_TIER) ? ENTRIES_TOP_TIER : ENTRIES_PER_TIER;
    s32 quotient = roll / choices;
    s32 index = roll % choices;

    *rollQuotient = quotient < 0 ? -quotient : quotient;
    return row[index];
}

Next battle_pickRandomEntryByStatTier(void) {
    u32 rollQuotient;
    R0 = pick_random_entry_by_stat_tier(G(BattleObject, R5), &rollQuotient);
    RETURN_TO_CALLER();
}

/* ── memBlock_ClearWorkArea_802D638 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Leftover values ZeroFillByWord leaves in the BIOS CpuSet control registers. */

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_memBlock_ClearWorkArea_802D638(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size of the memBlock work buffer in bytes. */
enum { MEMBLOCK_WORK_AREA_BYTES = 0x20 };

/* Clear the memBlock work area: zero-fill the 32-byte work buffer at byte_2000070. */
void clear_memblock_work_area(void) {
    call_ZeroFillByWord_memBlock_ClearWorkArea_802D638(A_byte_2000070, MEMBLOCK_WORK_AREA_BYTES);
}

/* memBlock_ClearWorkArea_802D638(lr) -> nothing; r2/r3 are left as the callee set them. */
Next memBlock_ClearWorkArea_802D638(void) {
    clear_memblock_work_area();
    RETURN_TO_CALLER();
}

/* ── battleObject_incrementCollisionRegion_802D644 ── */
enum {
    COLLISION_REGION_COUNT_MAX = 0xFF, /* the per-region counter is one byte */
    PALETTE_BUS_START = 0x05000000,    /* palette RAM and its mirrors */
    PALETTE_BUS_SIZE = 0x01000000
};

/* Increment the collision-region counter for this region index, saturating at
 * COLLISION_REGION_COUNT_MAX. The stored byte is updated only when the new value
 * fits in a byte, so a full counter stays full. Returns the incremented value
 * (one past the maximum when the counter was already full).
 * The index is not range-checked. If it reaches palette RAM, the hardware turns
 * a byte store into the same byte in both halves of the halfword, so both
 * bytes are written here. */
u32 increment_collision_region(u32 index) {
    u32 count = byte_2000070[index] + 1;
    if (count <= COLLISION_REGION_COUNT_MAX) {
        if (A_byte_2000070 + index - PALETTE_BUS_START < PALETTE_BUS_SIZE) {
            u32 halfword_start = index & ~1; /* the counter table starts on an even address */
            byte_2000070[halfword_start] = count;
            byte_2000070[halfword_start + 1] = count;
        } else {
            byte_2000070[index] = count;
        }
    }
    return count;
}

Next battleObject_incrementCollisionRegion_802D644(void) {
    increment_collision_region(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getSpawnSlotByte ── */
/* Byte `slot` of the spawn slot table in EWRAM, used by the battle's version-specific boss spawn check. */
u32 spawn_slot_byte(u32 slot) {
    return byte_2000070[slot];
}

/* battle_getSpawnSlotByte(r0 = slot) -> r0 = its byte */
Next battle_getSpawnSlotByte(void) {
    R0 = spawn_slot_byte(R0);
    RETURN_TO_CALLER();
}

/* ── storeByteToArray2000070_802D658 ── */
/*
 * storeByteToArray2000070_802D658: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0802D658-0802D65E
 * THUMB, bn6f asm03_0.s:16567). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_802D658_typed) */
static Next L_storeByteToArray2000070_802D658(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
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
    /* 0802D658: ldr r2, off_802D698 // =byte_2000070 */
    r2 = A_byte_2000070;
    /* 0802D65A: strb r1, [r2,r0] */
    ST8(r2 + r0, r1);
    /* 0802D65C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_802D658_typed(u32 a0, u32 a1) {
    R0 = a0;
    R1 = a1;
    u32 return_address = LR;
    run(L_storeByteToArray2000070_802D658);
    LR = return_address;
}

/*
 * storeByteToArray2000070_802D658(r0 = a0, r1 = a1) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next storeByteToArray2000070_802D658(void) {
    sub_802D658_typed(R0, R1);
    return DONE;
}

/* ── battle_clearObjectIndexedByte ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
EventFlagByte story_flag_test(u32 flag);
u32 set_indexed_table_byte(u32 index, u32 offset, u8 value);

enum {
    /* Event flag OBJECT_KEEP_FLAG_BASE + index protects that object index from being cleared. */
    OBJECT_KEEP_FLAG_BASE = 0x196,
    /* Object indices that are never cleared. */
    FIRST_EXEMPT_INDEX = 0xD,
    SECOND_EXEMPT_INDEX = 0xA,
    /* Entry of the 16-byte-per-entry table that holds one byte per object index. */
    OBJECT_BYTE_TABLE_ENTRY = 0xA
};

/* While event 0x1D8 is set, zero this object's byte in the object byte table entry,
 * unless the object's own keep flag is set or its index is exempt.
 * Returns what the last callee leaves for the caller: the address of the tested flag byte
 * after a flag test, or the result of the table write. */
u32 clear_object_indexed_byte(u32 index) {
    /* The event flag number is passed as its high and low bytes. */
    EventFlagByte gate = story_flag_test_from_immediate(EVENT_1D8 >> 8, EVENT_1D8 & 0xFF);
    if ((gate.value & gate.mask) == 0) {
        return gate.address;
    }

    EventFlagByte keep = story_flag_test(OBJECT_KEEP_FLAG_BASE + index);
    if ((keep.value & keep.mask) != 0) {
        return keep.address;
    }
    if (index == FIRST_EXEMPT_INDEX || index == SECOND_EXEMPT_INDEX) {
        return keep.address;
    }

    return set_indexed_table_byte(0, OBJECT_BYTE_TABLE_ENTRY, index);
}

/* battle_clearObjectIndexedByte(r0 = object index) -> r3 */
Next battle_clearObjectIndexedByte(void) {
    R3 = clear_object_indexed_byte(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initPlayerTracker_802D6A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PlayerSearch search_player_actor(u32 alliance, u32 version);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline u32 call_battle_findPlayer(u32 alliance, u32 *version) {
    PlayerSearch player_search = search_player_actor(alliance, *version);
    *version = player_search.version;
    return (u32)(uintptr_t)player_search.found.actor;
}

/* Reset the player tracker: clear the flag word, store the player objects
 * found for alliance 0 and 1, and set the active byte.
 * version is set from the last find_player_actor call; it stays as it is when there is none. */
void init_player_tracker_with_version(u32 *version) {
    /* Player tracker block */
    dword_203C970 = 0;

    u32 firstSide = call_battle_findPlayer(0, version);
    dword_203C978 = firstSide;

    u32 secondSide = call_battle_findPlayer(1, version);
    dword_203C97C = secondSide;
    byte_203C974 = 1;
}

/* The same for callers that do not need version. */
void init_player_tracker(void) {
    u32 version = 0;
    init_player_tracker_with_version(&version);
}

/* battle_initPlayerTracker_802D6A0 (0802D6A0): no arguments. The original pops
 * the saved registers before returning, so they hand back their entry values;
 * the callees' other results are left as the last call set them. */
Next battle_initPlayerTracker_802D6A0(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_player_tracker_with_version(&R2);
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_tickTwoSlotStateMachine_802D6C4 ── */
u32 zero_return_value(void);
u32 set_ai_data_unk44_flag_if_selected(BattleObject *battle_object, u32 incoming_ai_data);
AIUnk48FlagCheck check_ai_unk48_flag(BattleObject *object, u32 copy_on_entry, u32 ai_data_on_entry);

enum { GATE_KICK_OFF_PENDING = 0, GATE_KICKED_OFF = 4 };

/* The state byte of the two-slot machine, with what the AI calls on its two objects hand back. */

/* generated wrapper: sub_802DD1E calls its typed function zero_return_value directly (C values, no guest registers) */
static inline u32 call_sub_802DD1E_typed(void) {
    return zero_return_value();
}

/* Tick the two-slot state machine.
 * While the gate is pending, run the kick-off pass: flag the AI of each object the stub selects, then close the gate.
 * Afterwards poll both objects' AI flag and clear the state byte once both are idle. */
TwoSlotTick tick_two_slots(Rec_tick_state_base *base, u32 ai_flag_copy, u32 ai_data_address) {
    TwoSlotTick tick = {0, ai_flag_copy, ai_data_address};

    if (base->unk_03 == GATE_KICK_OFF_PENDING) {
        if (call_sub_802DD1E_typed() != 0) {
            tick.ai_data_address = set_ai_data_unk44_flag_if_selected(base->unk_08, tick.ai_data_address);
        }
        if (call_sub_802DD1E_typed() != 0) {
            tick.ai_data_address = set_ai_data_unk44_flag_if_selected(base->unk_0C, tick.ai_data_address);
        }
        base->unk_03 = GATE_KICKED_OFF;
    } else {
        AIUnk48FlagCheck check = check_ai_unk48_flag(base->unk_08, tick.ai_flag_copy, tick.ai_data_address);
        tick.ai_flag_copy = check.copy;
        tick.ai_data_address = check.ai_data_address;

        if (check.flag == 0) {
            check = check_ai_unk48_flag(base->unk_0C, tick.ai_flag_copy, tick.ai_data_address);
            tick.ai_flag_copy = check.copy;
            tick.ai_data_address = check.ai_data_address;

            if (check.flag == 0) {
                base->unk_04 = 0;
            }
        }
    }

    tick.state = base->unk_04;
    return tick;
}

/* Tick the two-slot state machine and return its state byte. */
u32 tick_state(Rec_tick_state_base *base) {
    return tick_two_slots(base, 0, 0).state;
}

Next battle_tickTwoSlotStateMachine_802D6C4(void) {
    TwoSlotTick tick = tick_two_slots(G(Rec_tick_state_base, A_dword_203C970), R2, R3);
    R0 = tick.state;
    R2 = tick.ai_flag_copy;
    R3 = tick.ai_data_address;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_applyHitElementEffect ── */
void ai_attackLandDelayedHitStep_body(BattleObject *obj, AIAttackVars *vars);
void change_navi_from_stats(BattleObject *object, AIAttackVars *attack_vars);
void step_attack_timer(BattleObject *object, AIAttackVars *attack_vars);
SpriteAnimRefresh refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(
    BattleObject *obj, ObjectHeader *objAddr, u32 paletteRecord, u32 lastUpdateValue, bool carry, bool overflow);

/* Run one step of the attack action that changes the navi, then keep its sprite up to date. */
void step_navi_change(BattleObject *object, AIAttackVars *attack_vars) {
    switch (attack_vars->AttackStep) {
    case NAVI_CHANGE_STEP_LEAVE:
        ai_attackLandDelayedHitStep_body(object, attack_vars);
        break;
    case NAVI_CHANGE_STEP_LOAD:
        change_navi_from_stats(object, attack_vars);
        break;
    case NAVI_CHANGE_STEP_WAIT:
        step_attack_timer(object, attack_vars);
        break;
    default:
        /* the game has no handler for any other step */
        break;
    }
    refresh_sprite_animation_battleObject_updateSpriteAnimIfChanged_801BCD0(object, (ObjectHeader *)object, 0, 0, false,
                                                                            false);
}

/* battle_applyHitElementEffect(r5 = battle object, r7 = attack vars) */
Next battle_applyHitElementEffect(void) {
    u32 caller_r4 = R4, object = R5, caller_r6 = R6, attack_vars = R7, caller_r8 = R8;
    step_navi_change(G(BattleObject, object), G(AIAttackVars, attack_vars));
    R4 = caller_r4, R5 = object, R6 = caller_r6, R7 = attack_vars, R8 = caller_r8;
    RETURN_TO_CALLER();
}

/* ── ai_attackLandDelayedHitStep ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 check_emerge_direction_flip(BattleObject *battleObject);
void refresh_sprite_and_arm(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    LANDING_CLEARED_FLAGS = 0x1C41, /* ObjectFlags1 bits dropped on landing */
    LANDING_CLEARED_FLAGS2 = 0x10,  /* ObjectFlags2 bit dropped on landing */
    LANDING_ANIMATION = 4,
    ATTACK_STEP_ACTIVE = 4 /* written when the delay after landing runs out */
};

/* Delayed-hit landing step of the attack AI. On the first call the attacker snaps onto its future
 * panel, refreshes its sprite and clears its related pointers. Every call then counts down the step
 * timer, and once it runs out the attack step is set. */
void ai_attackLandDelayedHitStep_body(BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        /* First call: land on the future panel. */
        u8 panelX = obj->FuturePanelX;
        obj->PanelX = panelX;
        u8 panelY = obj->FuturePanelY;
        obj->PanelY = panelY;
        remove_panel_reserve(panelX, panelY, (uintptr_t)obj);
        set_coordinates_from_panels(obj);
        *(u32 *)&obj->Z = 0; /* the whole word of the height is cleared */
        update_collision_panels_object_updateCollisionPanels(obj);
        obj->DirectionFlip = check_emerge_direction_flip(obj);
        refresh_sprite_and_arm(obj);
        clear_object_flags(LANDING_CLEARED_FLAGS, obj);
        clear_object_flags2(LANDING_CLEARED_FLAGS2, obj);
        set_object_animation_object_setAnimation(obj, LANDING_ANIMATION);
        obj->RelatedObject1Ptr = NULL;
        obj->AIDataPtr->TempAttackObjectPtr = NULL;
        set_collision_region_object_setCollisionRegion(obj, 1);
        vars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
        vars->StepInitialized = AI_STEP_INITIALIZED; /* nonzero StepInitialized: the landing has happened */
    }

    /* Count the step timer down. Once it is no longer positive, mark the attack step. */
    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;
    if (remaining <= 0) {
        *(u16 *)&vars->AttackStep = ATTACK_STEP_ACTIVE; /* halfword: also zeroes StepInitialized */
    }
}

/* ai_attackLandDelayedHitStep: r5 = battle object, r7 = AI attack vars. */
Next ai_attackLandDelayedHitStep(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    ai_attackLandDelayedHitStep_body(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}
