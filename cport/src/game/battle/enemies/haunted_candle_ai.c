/*
 * battle/enemies/haunted_candle_ai.c
 * The AI of the virus HntdCndl.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_finishAttackByElement ── */
AttackFinishResult try_enter_attack_finish(BattleObject *obj, u32 previous_state);
void reset_attack_state(BattleObject *battle_object, AIAttackVars *attack_vars);
FreeExtraSlotsFlags free_battle_object_extra_slots(BattleObject *obj, bool carry, bool overflow);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);
u32 attack_charge_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 *collisionAddress);
AttackUpdateResult_ai_attackUpdate update_attack_ai(BattleObject *object, AIAttackVars *attack, u32 entry_value4,
                                                    u32 entry_value6, u32 leftover);
ExitDelayResult exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(BattleObject *r5,
                                                                                          u32 useAltExit,
                                                                                          AIAttackVars *attackVars);

enum {
    FINISH_STATE_INVALID_ANIM = 0xFF, /* the finish state was not entered */
    /* byte offsets of the hit-element handlers in off_810DE30 */
    HANDLER_CHARGE = 0,
    HANDLER_UPDATE = 4,
    HANDLER_EXIT_AFTER_DELAY = 8
};

/* Ends the current attack. If the attack-finish state was entered, set the
 * object's animation and script, reset the attack, and exit it. Otherwise hand
 * control to the handler for this attack's attack step.
 * `step_result` and `collisionAddress` are the two further values left for the caller. */
static void finish_attack_by_element(BattleObject *object, AIState *aiState, AIAttackVars *attackVars, u32 *step_result,
                                     u32 *collisionAddress, u32 entry_value) {
    /* Both paths below replace `step_result`, so none is handed in. */
    AttackFinishResult finish = try_enter_attack_finish(object, 0);

    if (finish.entered != FINISH_STATE_INVALID_ANIM) {
        object->CurAnim = finish.entered;
        aiState->ScriptId = AI_SCRIPT_ATTACK;
        reset_attack_state(object, attackVars);
        free_battle_object_extra_slots(object, false, false);

        ExitAttackResult exited = exit_attack_state_object_exitAttackState_801171C(object);
        *step_result = exited.ai_or_collision_data;
        *collisionAddress = (*collisionAddress & exited.keep_mask) | exited.ai_data;
        return;
    }

    u32 hitElement = attackVars->AttackStep;
    *step_result = off_810DE30[hitElement / sizeof(*off_810DE30)];

    switch (hitElement) {
    case HANDLER_CHARGE:
        *step_result = attack_charge_step(object, attackVars, collisionAddress);
        break;
    case HANDLER_UPDATE:
        update_attack_ai(object, attackVars, entry_value, (uintptr_t)aiState, *collisionAddress);
        break;
    case HANDLER_EXIT_AFTER_DELAY:
        exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(object, 0, attackVars);
        break;
    default: /* past the end of the table: never happens */
        break;
    }
}

Next ai_finishAttackByElement(void) {
    u32 object = R5;
    finish_attack_by_element(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1, &R3, R4);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_attackCharge ── */
void update_panel_pair(u32 packed, BattleObject *base);
HighlightAttackPanelsResult highlight_attack_area_panels(BattleObject *object, AIAttackVars *attack_vars);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    ATTACK_STEP_ARMED = 1,     /* the first-frame setup has been done */
    BOOST_HIGH_SHIFT = 4,      /* the boost packs two nibbles */
    CHARGE_COUNTER_TIME = 0x10 /* counter time given when the attack fires */
};

/* The values the panel highlight leaves behind that this step passes on. */
typedef struct {
    u32 value;
    u32 collisionAddress;
} call_ai_highlightAttackAreaPanels_result;
static inline call_ai_highlightAttackAreaPanels_result call_ai_highlightAttackAreaPanels(BattleObject *object,
                                                                                         AIAttackVars *attackVars) {
    HighlightAttackPanelsResult panels = highlight_attack_area_panels(object, attackVars);
    return (call_ai_highlightAttackAreaPanels_result){panels.r1, panels.r3};
}

/* ai_attackCharge: the attack-charge step for one battle object.
 * On the first frame it records the attack element and boost, runs the
 * setup callee, and switches the object to its charge animation. Each
 * frame it may highlight the attack panels, and when the step timer runs
 * out it fires the attack and resets the timer.
 * The collision address is updated only by the highlight and the counter
 * time calls; otherwise it keeps what was there, including anything the
 * setup callee left. */
u32 attack_charge_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 *collisionAddress) {
    u32 value;

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = ATTACK_STEP_ARMED;

        /* Boost is the high nibble from byte 0x7A and the low nibble from byte 0x7B. */
        attackVars->AttackBoost2 = (battleObj->ExtraByte7a << BOOST_HIGH_SHIFT) | battleObj->ExtraByte7b;

        update_panel_pair(attackVars->AttackBoost2, battleObj);

        battleObj->CurAnim = CUR_ANIM_DESPAWN;
        battleObj->ExtraWord68 = 0;
        battleObj->ExtraWord6c = 0;
        battleObj->ExtraWord70 = 0;
        battleObj->ExtraWord74 = 0;
    }

    /* Unless something below replaces it, the step returns the telegraph timer mask. */
    value = AI_ATTACK_STEP_TIMER_TELEGRAPH;

    /* Highlight the attack panels on every frame where the telegraph bit of the timer is clear. */
    if ((attackVars->StepTimer & AI_ATTACK_STEP_TIMER_TELEGRAPH) == 0) {
        call_ai_highlightAttackAreaPanels_result panels = call_ai_highlightAttackAreaPanels(battleObj, attackVars);
        value = panels.value;
        *collisionAddress = panels.collisionAddress;
    }

    /* Count the step timer down. Keep going until it reaches zero. */
    if (--attackVars->StepTimer != 0) {
        return value;
    }

    /* Timer expired: fire the attack, then reset the timer and attack state. */
    {
        CounterResult counter;

        battleObj->CurAnim = CUR_ANIM_ATTACK_START;
        counter = set_counter_time(CHARGE_COUNTER_TIME, battleObj, *collisionAddress);
        value = counter.actor_type_or_mask;
        *collisionAddress = counter.collision_address;
    }
    attackVars->StepTimer = attackVars->AttackDuration;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
    attackVars->StepInitialized = 0;
    return value;
}

/* ai_attackCharge: r5 = battle object, r7 = attack variables.
 * r1 receives the step's value; the step updates r3 in place.
 * r4-r7 are put back after the callees. */
Next ai_attackCharge(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = attack_charge_step(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackUpdate ── */
FourPanelSpawn spawn_four_panel_objects(BattleObject *battle_obj, AIAttackVars *ai_vars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void reset_attack_state(BattleObject *battle_object, AIAttackVars *attack_vars);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Sound effect played when an attack starts (sound ID 0xF7; no named ID exists yet). */
enum { SFX_ATTACK_START = 0xF7 };

/* Mask that keeps a whole previous value. */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* Values the attack step leaves behind for its caller. */

enum { SWEEP_CELL_COUNT_ai_attackUpdate = 4 };

/* Attack AI step for one battle object (object = the battle object,
 * attack = its AIAttackVars).
 * On the first frame (StepInitialized == 0) it marks the attack as started, runs
 * the setup and plays the sound effect. Every frame it counts the step timer
 * down; when the timer hits zero it clears the animation and exits the attack.
 * ai_or_collision_data is set by the last of these calls: sweep_attack_cells, exit_attack_state_object_exitAttackState; it stays as it is when there is none. */
AttackUpdateResult_ai_attackUpdate update_attack_ai_with_ai_or_collision_data(BattleObject *object,
                                                                              AIAttackVars *attack, u32 entry_value4,
                                                                              u32 entry_value6, u32 leftover,
                                                                              u32 *ai_or_collision_data) {
    AttackUpdateResult_ai_attackUpdate result = {.exit_keep_mask = KEEP_ALL_BITS, .leftover = leftover};

    if (attack->StepInitialized == 0) {
        attack->StepInitialized = 1;
        FourPanelSpawn panel_spawn = spawn_four_panel_objects(object, attack);
        *ai_or_collision_data = panel_spawn.last_spawn_value;
        AttackSweepResult setup = (AttackSweepResult){(uintptr_t)panel_spawn.pattern,
                                                      SWEEP_CELL_COUNT_ai_attackUpdate,
                                                      (uintptr_t)object,
                                                      (uintptr_t)attack,
                                                      entry_value4,
                                                      entry_value6};
        play_sound_effect(SFX_ATTACK_START, setup.pattern);
        result.leftover = setup.cell_count;
    }

    /* Count the timer down. A timer already at 0 wraps to 0xFFFF, so it does not
     * fire; only a 1 -> 0 step reaches zero. */
    if (--attack->StepTimer != 0) {
        return result;
    }

    object->CurAnim = 0;
    reset_attack_state(object, attack);
    ExitAttackResult attack_result = exit_attack_state_object_exitAttackState(object);
    *ai_or_collision_data = attack_result.ai_or_collision_data;
    result.exit_state = attack_result;
    result.exit_keep_mask = 0;
    result.leftover = (result.leftover & result.exit_state.keep_mask) | result.exit_state.ai_data;
    return result;
}

/* The same for callers that do not need ai_or_collision_data. */
AttackUpdateResult_ai_attackUpdate update_attack_ai(BattleObject *object, AIAttackVars *attack, u32 entry_value4,
                                                    u32 entry_value6, u32 leftover) {
    u32 ai_or_collision_data = 0;
    return update_attack_ai_with_ai_or_collision_data(object, attack, entry_value4, entry_value6, leftover,
                                                      &ai_or_collision_data);
}

Next ai_attackUpdate(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    AttackUpdateResult_ai_attackUpdate result = update_attack_ai_with_ai_or_collision_data(
        G(BattleObject, R5), G(AIAttackVars, R7), saved_r4, saved_r6, R3, &R1);
    R1 = (R1 & result.exit_keep_mask) | result.exit_state.ai_or_collision_data;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackResetState ── */
/* Clear the attack timers and the battle object's extra vars.
 * attack_vars is the AI attack-vars block (r7), battle_object is the battle object (r5). */
void reset_attack_state(BattleObject *battle_object, AIAttackVars *attack_vars) {
    attack_vars->AttackDuration = 0;
    attack_vars->StepTimer = 0;
    battle_object->ExtraWord60 = 0;
}

/* ai_attackResetState(r5 = battle object, r7 = attack vars); r4 and r6 are preserved. */
Next ai_attackResetState(void) {
    reset_attack_state(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_highlightAttackAreaPanels ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    ATTACK_PANEL_COUNT = 4,    /* panel offsets in one attack-area shape */
    ATTACK_BOOST_ROW_MASK = 7, /* AttackBoost2: low bits hold the base row, high nibble the base column */
    HIGHLIGHT_PANEL_LIST = 1   /* panel offset list highlighted around each shape entry */
};

/* Highlights the attack area: for each panel offset of the shape picked by the
 * object's two shape indices (ExtraByte78, ExtraByte79), highlights the panel
 * list around the attack's base panel plus that offset. */
HighlightAttackPanelsResult highlight_attack_area_panels(BattleObject *object, AIAttackVars *attack_vars) {
    u32 shape_group = object->ExtraByte78;
    u32 shape_index = object->ExtraByte79;
    Rec_highlight_attack_area_panels_shape_row_table *shape =
        (Rec_highlight_attack_area_panels_shape_row_table *)(off_810DF98[shape_group][shape_index]);

    u32 last_panel_row = 0; /* always set by the first panel call, since the loop runs */

    for (u32 i = 0; i < ATTACK_PANEL_COUNT; i++) {
        u32 attack_boost = attack_vars->AttackBoost2;
        u32 base_column = attack_boost >> 4;
        u32 base_row = attack_boost & ATTACK_BOOST_ROW_MASK;

        /* Panel offset for this entry: (column, row) byte pair. */
        u32 column_offset = shape[i].unk_00;
        u32 row_offset = shape[i].unk_01;
        u32 panel_column = (base_column + column_offset) & 0xFF;
        u32 panel_row = (base_row + row_offset) & 0xFF;

        /* The panel call does not take the facing direction computed here. */
        front_direction_of(object);

        u32 mirror_side = object->Alliance ^ object->DirectionFlip;

        PanelListRegs highlighted =
            highlight_panels_in_list(panel_column, panel_row, HIGHLIGHT_PANEL_LIST, mirror_side);
        last_panel_row = highlighted.panel_row;
    }

    /* The loop counter ends at ATTACK_PANEL_COUNT. */
    HighlightAttackPanelsResult out = {last_panel_row, ATTACK_PANEL_COUNT, object, attack_vars};
    return out;
}

Next ai_highlightAttackAreaPanels(void) {
    HighlightAttackPanelsResult res = highlight_attack_area_panels(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = res.r1;
    R5 = (u32)(uintptr_t)res.r5;
    R7 = (u32)(uintptr_t)res.r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnFourPanelObjects_810DF2E ── */
u32 spawn_linked_object_sub_80D8400(u32 panelX, u32 panelY, u32 element, u32 *slot, u32 spawnParam,
                                    BattleObject *parent, u32 damage);

enum {
    SWEEP_CELL_COUNT = 4,
    PANEL_Y_MASK_aiAttack_spawnFourPanelObjects_810DF2E = 7, /* low bits of AttackBoost2: panel Y */
    PANEL_OBJECT_SPAWN_PARAM = 0x7800
};

/* What spawning the four panel objects produces. */

/* Spawns a type 3 object 0x97 on each of the four panels of the attack pattern, offset from the panel packed
 * in AttackBoost2. Each object gets its own slot in the attacker's extra words. */
FourPanelSpawn spawn_four_panel_objects(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    /* Two index bytes select a row, then a pattern, from a two-level pointer table. */
    u32 row_index = battle_obj->ExtraByte78;
    u32 col_index = battle_obj->ExtraByte79;
    Rec_sweep_attack_cells_pattern *const *row_table = (Rec_sweep_attack_cells_pattern *const *)off_810DF98[row_index];
    const Rec_sweep_attack_cells_pattern *pattern = row_table[col_index];
    u32 last_spawn_value;
    u32 i = 0;

    do {
        u32 packed_panel = ai_vars->AttackBoost2;
        u32 x = (packed_panel >> 4) + pattern[i].unk_00;
        u32 y = (packed_panel & PANEL_Y_MASK_aiAttack_spawnFourPanelObjects_810DF2E) + pattern[i].unk_01;
        u32 damage = ai_vars->Damage | (ai_vars->ExtraDamage << 16);
        u32 *slot = &battle_obj->ExtraWord68 + i;

        last_spawn_value = spawn_linked_object_sub_80D8400(x, y, battle_obj->Element, slot, PANEL_OBJECT_SPAWN_PARAM,
                                                           battle_obj, damage);
        i++;
    } while (i < SWEEP_CELL_COUNT);

    return (FourPanelSpawn){.pattern = pattern, .last_spawn_value = last_spawn_value};
}

/* Spawns the four panel objects for a caller that also carries two saved values through the attack. */
AttackSweepResult sweep_attack_cells(BattleObject *battle_obj, AIAttackVars *ai_vars, u32 saved_param,
                                     u32 saved_damage) {
    FourPanelSpawn spawn = spawn_four_panel_objects(battle_obj, ai_vars);

    return (AttackSweepResult){
        (uintptr_t)spawn.pattern, SWEEP_CELL_COUNT, (uintptr_t)battle_obj,
        (uintptr_t)ai_vars,       saved_param,      saved_damage,
    };
}

/* aiAttack_spawnFourPanelObjects_810DF2E: r5 = battle object, r7 = AI attack vars.
 * The original pushes and pops r4 and r6, so they are handed back unchanged. */
Next aiAttack_spawnFourPanelObjects_810DF2E(void) {
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    FourPanelSpawn spawn = spawn_four_panel_objects(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = spawn.last_spawn_value;
    R4 = entry_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_choosePatternIndices_810DFD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_810DFD0(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
RngStep advance_rng_GetRNG(void);

/* Picks the two pattern indices of an attack aimed at a panel. `packed` carries
 * the panel X in bits 4 and up and the panel Y in bits 0-2. */

enum {
    PANEL_X_SHIFT = 4,
    PANEL_Y_MASK = 7,
    FAR_EDGE_DISTANCE = 5, /* panels between the two edge columns of the field */
    RANDOM_TABLE_MASK = 7  /* each pattern table has 8 entries */
};

/* Random entry of `table`. Also hands back the sign bit of the RNG step. */
static u32 random_table_pick(const u8 *table, u32 *rng_sign_bit) {
    RngStep step = advance_rng_GetRNG();
    *rng_sign_bit = step.signBit;
    return table[step.result & RANDOM_TABLE_MASK];
}

/* Pattern table of a panel Y (1 based). */
static u8 *pattern_table(u32 panel_y) {
    return off_810E0A4[panel_y - 1];
}

/* Stores both indices in the battle object. */
static void choose_pattern_indices(u32 packed, BattleObject *obj) {
    u32 panel_x = packed >> PANEL_X_SHIFT;
    u32 panel_y = packed & PANEL_Y_MASK;
    u32 alliance = obj->Alliance;
    u32 far_edge_x = (1 ^ alliance) * FAR_EDGE_DISTANCE + 1;
    u32 first, second;
    u32 rng_sign_bit;

    if (far_edge_x == panel_x) {
        first = random_table_pick(pattern_table(panel_y), &rng_sign_bit);
        second = 1 ^ alliance;
    } else {
        u32 front = call_object_getFrontDirection_sub_810DFD0(obj);
        PanelParamPair params = get_alliance_dependent_panel_param_args(byte_810E090, obj);
        /* check the panel one step behind the target, as seen by the object */
        PanelCheckResult_object_checkPanelParameters check =
            check_panel_flags(panel_x - front, panel_y, params.param, params.args);

        first = random_table_pick(pattern_table(panel_y), &rng_sign_bit);

        if (check.result != 0) {
            second = 1 - (1 ^ obj->Alliance);
        } else {
            second = random_table_pick(byte_810E0CC, &rng_sign_bit);
        }
    }

    obj->ExtraByte78 = first;
    obj->ExtraByte79 = second;
}

void update_panel_pair(u32 packed, BattleObject *base) {
    choose_pattern_indices(packed, base);
}

Next aiAttack_choosePatternIndices_810DFD0(void) {
    /* The original restores r4-r7 from its stack on return, but the callees may
     * leave them changed, so save them here and put them back. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    choose_pattern_indices(R0, G(BattleObject, saved_r5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_freeBattleObjectExtraSlots ── */
u32 start_free_extra_slot(BattleObject *object);

enum {
    EXTRA_SLOT_COUNT = 4,
    EXTRA_SLOT_FREE_ACTION = 8, /* ai_freeExtraSlot compares the slot's previous action with this */
};

/* Layout of a battle object's ExtraVars as this function uses it: four attached extra-slot objects. */
typedef struct {
    u8 pad_00[8];
    BattleObject *Slots[EXTRA_SLOT_COUNT];
} ExtraSlotVars;

/* The carry and overflow flags left by the last slot release. */

/* Release the extra slots attached to a battle object and clear each pointer to them.
 * The flags are those of the last release's "previous action - free action" compare;
 * with no slot attached, the incoming flags are returned unchanged. */
FreeExtraSlotsFlags free_battle_object_extra_slots(BattleObject *obj, bool carry, bool overflow) {
    ExtraSlotVars *vars = (ExtraSlotVars *)obj->ExtraVars;
    FreeExtraSlotsFlags flags = {carry, overflow};

    for (u32 i = 0; i < EXTRA_SLOT_COUNT; i++) {
        BattleObject *slot = vars->Slots[i];
        if (slot == NULL) {
            continue;
        }

        u32 previous_action = start_free_extra_slot(slot);
        u32 difference = previous_action - EXTRA_SLOT_FREE_ACTION;
        flags.carry = previous_action >= EXTRA_SLOT_FREE_ACTION;
        flags.overflow = (((previous_action ^ EXTRA_SLOT_FREE_ACTION) & (previous_action ^ difference)) >> 31) != 0;

        vars->Slots[i] = NULL;
    }

    return flags;
}

/* Entry point: the battle object comes in r5; C and V are left as the original leaves them. */
Next ai_freeBattleObjectExtraSlots(void) {
    FreeExtraSlotsFlags flags = free_battle_object_extra_slots(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = flags.carry;
    cpu.v = flags.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_updateBehavior ── */
ChipUseResult try_use_selected_chip_ai_tryUseSelectedChip(BattleObject *object, Struct2035280 *object_view,
                                                          AIAttackVars *attack_vars);
AttackFinishResult try_enter_attack_finish(BattleObject *obj, u32 second_value);
FreeExtraSlotsFlags free_battle_object_extra_slots(BattleObject *obj, bool carry, bool overflow);
u32 idle_wait_then_switch_script(u32 step_value, BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars,
                                 AIData *ai_data);
u32 ai_setup_attack(AIData *aiData, BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars);
EndSelectNextAnimResult battle_end_select_next_anim(BattleObject *obj, AIState *aiState);

enum {
    NO_FINISH_ANIM = 0xFF, /* no attack-finish state was entered */
};

/* AI script ids: byte offsets into the handler table. */
enum {
    AI_STEP_IDLE_WAIT = 0,
    AI_STEP_SETUP_ATTACK = 4,
    AI_STEP_ANIM_END = 8,
};

/* One AI tick: use the selected chip if possible. Otherwise enter the attack-finish
 * state if one is due, or else run the current AI script.
 * The result pairs the finishing animation (if any) with the second value of
 * whichever step ran last; `previous_value` is what the attack-finish check
 * receives when no chip use is attempted. */
static AttackFinishResult update_ai_behavior(AIData *aiData, BattleObject *object, AIState *aiState,
                                             AIAttackVars *attackVars, u32 previous_value) {
    if (object->ExtraByte66 == 0) {
        ChipUseResult chip = try_use_selected_chip_ai_tryUseSelectedChip(object, (Struct2035280 *)object, attackVars);
        if (chip.used != 0) {
            return (AttackFinishResult){NO_FINISH_ANIM, chip.chip_stat_or_min_frames};
        }
        previous_value = chip.chip_stat_or_min_frames;
    }

    AttackFinishResult finish = try_enter_attack_finish(object, previous_value);

    if (finish.entered != NO_FINISH_ANIM) {
        /* Play the finishing animation, then wait for it to end. */
        object->CurAnim = finish.entered;
        free_battle_object_extra_slots(object, false, false);
        aiState->ScriptId = AI_SCRIPT_ATTACK;
        return finish;
    }

    u32 scriptId = aiState->ScriptId;
    u32 stepValue = off_810E1B0[scriptId / sizeof(*off_810E1B0)];

    switch (scriptId) {
    case AI_STEP_IDLE_WAIT:
        stepValue = idle_wait_then_switch_script(stepValue, object, aiState, attackVars, aiData);
        break;
    case AI_STEP_SETUP_ATTACK:
        stepValue = ai_setup_attack(aiData, object, aiState, attackVars);
        break;
    case AI_STEP_ANIM_END:
        stepValue = battle_end_select_next_anim(object, aiState).status;
        break;
    default:
        break; /* past the end of the table: not a valid script id */
    }
    return (AttackFinishResult){NO_FINISH_ANIM, stepValue};
}

/* ai_updateBehavior(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars); r4 and r6 are preserved. */
Next ai_updateBehavior(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    R1 = update_ai_behavior(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R1).leftover;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_idleWaitIntervalThenSwitchScript4_810E1BC ── */
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);

enum {
    SCAN_PARAM_FIELD = oBattleObject_ExtraVars, /* actor field the scan tests for a nonzero value */
    SCAN_INITIAL_SUM = 0x43,                    /* starting sum handed to the actor scan */
    SCAN_THIRD_ARGUMENT = 0x48,                 /* third argument of the actor scan */
};

/* AI script step: waits while the actor is idle. Once the step timer reaches
 * the actor's wait interval, it resets the timer and scans for other battle
 * actors. If none are found, it sets the actor's extra var to 1 and moves the
 * AI to the wait script.
 *
 * Returns the wait interval while still waiting, the scan's sum after a scan,
 * or step_value unchanged when the actor is busy. */
u32 idle_wait_then_switch_script(u32 step_value, BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars,
                                 AIData *ai_data) {
    /* Only tick while the actor's busy byte is clear. */
    if (battle_obj->ExtraByte66 != 0) {
        return step_value;
    }

    s32 timer = attack_vars->StepTimer + 1;
    attack_vars->StepTimer = timer;

    /* The interval is the low halfword of this extra var. */
    s32 interval = (u16)battle_obj->ExtraWord7c;
    if (timer < interval) {
        return interval;
    }

    /* Interval reached: restart the step timer and scan for actors. */
    attack_vars->StepTimer = 0;
    NonzeroParamSum scan = find_nonzero_params(SCAN_PARAM_FIELD, SCAN_INITIAL_SUM, SCAN_THIRD_ARGUMENT, battle_obj);

    /* Nothing found: switch scripts with the extra var set. */
    if (scan.count == 0) {
        battle_obj->ExtraWord60 = 1;
        ai_state->ScriptId = AI_SCRIPT_WAIT;
    }
    return scan.sum;
}

/* ai_idleWaitIntervalThenSwitchScript4_810E1BC(r1 = attack-step value, r5 = battle object, r6 = AI state,
 *             r7 = attack vars) -> r1 */
Next ai_idleWaitIntervalThenSwitchScript4_810E1BC(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7, saved_r5 = R5;
    R1 = idle_wait_then_switch_script(R1, G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), G(AIData, R4));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_setupAttackVarsAndTarget_810E1F0 ── */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_810E1F0(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_sub_810E1F0(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PanelPick_aiAttack_pickRandomAlliancePanel_810E3A0 pick_random_alliance_panel(BattleObject *obj);

enum {
    RANDOM_PANEL_OBJECT_FLAGS = 0xA000, /* object flags that make the attack aim at a random panel */
    RANDOM_PANEL_EXTRA_FRAMES = 0x3C,   /* added to the attack timer when aiming at a random panel */
    TARGETED_ATTACK_ACTION = 0xA        /* action state entered once a target panel is stored */
};

/* AI attack setup: load the per-version attack timing and damage, find the closest enemy and store
 * the panel to attack. The returned value is the last one the setup looked at: it
 * depends on how far the setup got (0 once the attack state has been entered). */
u32 ai_setup_attack(AIData *aiData, BattleObject *battleObj, AIState *aiState, AIAttackVars *attackVars) {
    u32 version = aiData->Version_16;
    /* the object's attack timer is the low halfword of its extra word */
    u16 *attackTimer = (u16 *)&battleObj->ExtraWord7c;
    ClosestEnemy closest;
    u32 last_value;

    /* Per-version attack parameters */
    *attackTimer = byte_810E174[version];
    attackVars->StepTimer = byte_810E16C[version];
    attackVars->AttackDuration = byte_810E174[version];
    attackVars->Damage = byte_810E154[version];
    attackVars->ExtraDamage = byte_810E15C[version];

    /* Find the closest enemy to attack */
    closest = find_closest_enemy(battleObj->Alliance ^ 1, battleObj);
    attackVars->TargetObjectPtr = closest.object;
    last_value = closest.indexOrDistance;

    if (closest.object != NULL) {
        if (call_object_getFlag_sub_810E1F0(battleObj) & RANDOM_PANEL_OBJECT_FLAGS) {
            /* Flagged: aim at a random alliance panel, if one can be picked */
            PanelPick_aiAttack_pickRandomAlliancePanel_810E3A0 pick = pick_random_alliance_panel(battleObj);

            last_value = pick.panel_y;
            if (pick.panel_x != 0) {
                battleObj->ExtraByte7a = pick.panel_x;
                battleObj->ExtraByte7b = pick.panel_y;
                *attackTimer += RANDOM_PANEL_EXTRA_FRAMES;
                call_object_setAttack0_sub_810E1F0(TARGETED_ATTACK_ACTION, battleObj);
                last_value = 0; /* entering the attack state leaves 0 behind */
            }
        } else {
            /* Not flagged: aim at the target's panel */
            BattleObject *target = attackVars->TargetObjectPtr;

            battleObj->ExtraByte7a = target->PanelX;
            battleObj->ExtraByte7b = target->PanelY;
            call_object_setAttack0_sub_810E1F0(TARGETED_ATTACK_ACTION, battleObj);
            last_value = 0; /* entering the attack state leaves 0 behind */
        }
    }

    aiState->ScriptId = 0;
    return last_value;
}

Next aiAttack_setupAttackVarsAndTarget_810E1F0(void) {
    R1 = ai_setup_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_animEndSelectNextAnim ── */
/* sprite_getFrameParameters */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    FRAME_END_FLAG_battle_animEndSelectNextAnim =
        0x80,                    /* bit of the frame's attribute flags: the animation reached its end */
    ANIM_COMPANION_QUEUE_A = 2,  /* companion byte that goes with the animation queued in slot A */
    QUEUE_CONSUMED_RESULT = 0x65 /* value left for the caller when a request was consumed */
};

/* If the sprite's current frame has the end flag set, consume one queued animation request:
 * slot A takes priority over slot B. Both queue entries and the AI script id are cleared. */
EndSelectNextAnimResult battle_end_select_next_anim(BattleObject *obj, AIState *aiState) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);
    EndSelectNextAnimResult result = {FRAME_END_FLAG_battle_animEndSelectNextAnim, frame.sprite};

    if ((frame.attr_flags & FRAME_END_FLAG_battle_animEndSelectNextAnim) == 0) {
        return result;
    }

    if (obj->ExtraByte64 != 0) {
        obj->CurAnim = CUR_ANIM_SETTLE;
        obj->ExtraByte66 = ANIM_COMPANION_QUEUE_A;
    } else if (obj->ExtraByte65 != 0) {
        obj->CurAnim = 0;
        obj->ExtraByte66 = 0;
    } else {
        return result;
    }

    obj->ExtraByte64 = 0;
    obj->ExtraByte65 = 0;
    aiState->ScriptId = 0;
    result.status = QUEUE_CONSUMED_RESULT;
    return result;
}

Next battle_animEndSelectNextAnim(void) {
    EndSelectNextAnimResult result = battle_end_select_next_anim(G(BattleObject, R5), G(AIState, R6));
    R1 = result.status;
    RETURN_TO_CALLER();
}

/* ── ai_collisionHook_setHitFlag64Or65_810E2A6 ── */
enum { HIT_FLAG_64_COLLISION_MASK = 0xA00, HIT_FLAG_64_BLOCK_MASK = 0x03, HIT_FLAG_65_BLOCK_MASK = 0x10 };

/* Set the virus's hit flag and return the last mask or field offset tested.
 * With no collision, leave the incoming value unchanged. */
u32 set_hit_flag_64_or_65(BattleObject *battle_obj, u32 incoming_value) {
    CollisionData *collision_data = battle_obj->CollisionDataPtr;
    u32 collision_flags = collision_data->FlagsFromCollision;

    if (collision_flags == 0) {
        return incoming_value;
    }

    if (collision_flags & HIT_FLAG_64_COLLISION_MASK) {
        if (battle_obj->ExtraByte66 & HIT_FLAG_64_BLOCK_MASK) {
            return HIT_FLAG_64_BLOCK_MASK;
        }

        battle_obj->ExtraByte64 = 1;
        return __builtin_offsetof(BattleObject, ExtraByte64);
    }

    /* Other collisions require both the enable byte and a nonzero hit state. */
    if (battle_obj->ExtraByte67 == 0) {
        return HIT_FLAG_64_COLLISION_MASK;
    }

    u8 hit_state = battle_obj->ExtraByte66;
    if (hit_state == 0) {
        return __builtin_offsetof(BattleObject, ExtraByte66);
    }

    if (hit_state & HIT_FLAG_65_BLOCK_MASK) {
        return HIT_FLAG_65_BLOCK_MASK;
    }

    battle_obj->ExtraByte65 = 1;
    return __builtin_offsetof(BattleObject, ExtraByte65);
}

/* ai_collisionHook_setHitFlag64Or65_810E2A6(r5 = battle object, lr) -> r1 */
Next ai_collisionHook_setHitFlag64Or65_810E2A6(void) {
    R1 = set_hit_flag_64_or_65(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── ai_tryEnterAttackFinishState ── */
/* ai_tryEnterAttackFinishState: 0810E2EC-0810E336
 * Moves a battle object's AI into an attack-finish sub-state (ExtraByte66).
 * ExtraByte64 and ExtraByte65 are the two finish requests; the halfword at 0x7C is the wait timer. */
enum {
    FINISH_STATE_DONE = 1,    /* sub-state entered on the first request */
    FINISH_STATE_WAIT = 0x10, /* sub-state entered on the second request */

    FINISH_NOTHING_ENTERED = 0xFF,
    FINISH_ENTERED_DONE = 1,
    FINISH_ENTERED_WAIT = 3,

    FINISH_STATE_FIELD_OFFSET = 0x66,
    FINISH_TIMER_FIELD_OFFSET = 0x7C
};

/* The leftover value is passed through unchanged on paths that never set it. */
AttackFinishResult try_enter_attack_finish(BattleObject *obj, u32 previous_leftover) {
    AttackFinishResult result = {FINISH_NOTHING_ENTERED, previous_leftover};

    if (obj->ExtraByte64 != 0) {
        /* First request: enter the done state unless already in it. */
        if (obj->ExtraByte66 == FINISH_STATE_DONE) {
            result.leftover = FINISH_STATE_DONE;
        } else {
            obj->ExtraByte66 = FINISH_STATE_DONE;
            result.entered = FINISH_ENTERED_DONE;
            result.leftover = FINISH_STATE_FIELD_OFFSET;
        }
        return result;
    }

    /* Otherwise the second request must be set. */
    if (obj->ExtraByte65 == 0) {
        return result;
    }

    if (obj->ExtraByte66 == FINISH_STATE_WAIT) {
        result.leftover = FINISH_STATE_WAIT;
        return result;
    }

    /* Enter the wait state and load its timer from the version-dependent table. */
    obj->ExtraByte66 = FINISH_STATE_WAIT;
    {
        AIData *ai_data = obj->AIDataPtr;
        u32 version = ai_data->Version_16;
        u16 *wait_timer = (u16 *)&obj->ExtraWord7c;

        *wait_timer = byte_810E174[version];
    }
    result.entered = FINISH_ENTERED_WAIT;
    result.leftover = FINISH_TIMER_FIELD_OFFSET;
    return result;
}

Next ai_tryEnterAttackFinishState(void) {
    AttackFinishResult result = try_enter_attack_finish(G(BattleObject, R5), R1);
    R0 = result.entered;
    R1 = result.leftover;
    RETURN_TO_CALLER();
}

/* ── battle_setByte67ToOne ── */
/* Set the battle object's extra flag. */
void set_battle_flag_67(BattleObject *battle_obj) {
    battle_obj->ExtraByte67 = 1;
}

/* battle_setByte67ToOne(r5 = battle object) -> no outputs */
Next battle_setByte67ToOne(void) {
    set_battle_flag_67(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearObjByte67 ── */

/* Reset byte 0x67 of a battle object to zero. */
void clear_battle_object_byte67(BattleObject *obj) {
    obj->ExtraByte67 = 0;
}

/* battle_clearObjByte67(r5 = battle object) */
Next battle_clearObjByte67(void) {
    clear_battle_object_byte67(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_tryUseSelectedChip ── */
u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_ai_tryUseSelectedChip(void) {
    return battle_get_chip_use_frame_counter();
}

ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 entry_r4,
                                                                       Struct2035280 *entry_r5, u32 entry_r6,
                                                                       u32 entry_r7);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
u32 set_attack_zero(u32 attack, BattleObject *object);
void decrement_chip_held_and_clear_chip(BattleObject *object);

enum {
    SELECTED_CHIP_ID_MASK = 0x1FF,     /* the chip id is the low 9 bits of the selection */
    MIN_CHIP_USE_FRAME_COUNTER = 0x12C /* battle frame counter needed before a chip can be used */
};

/* Use the object's selected chip, if it has one and the battle has run long enough:
 * set up the attack from the chip, start the attack action and take the chip from the held ones. */
ChipUseResult try_use_selected_chip_ai_tryUseSelectedChip(BattleObject *object, Struct2035280 *object_view,
                                                          AIAttackVars *attack_vars) {
    /* the selection does not depend on any earlier value from the caller of this function */
    ChipSelection_battle_getSelectedChipForUse_800ED90 selected =
        select_chip_for_use(object, 0, object_view, 0, (uintptr_t)attack_vars);
    if (selected.chips_held == 0) {
        return (ChipUseResult){0, selected.chip_stat, selected.chips_held};
    }

    u32 chip_id = selected.chip & SELECTED_CHIP_ID_MASK;
    if ((s32)call_battle_getStateUnk40_800A704_ai_tryUseSelectedChip() < MIN_CHIP_USE_FRAME_COUNTER) {
        return (ChipUseResult){0, MIN_CHIP_USE_FRAME_COUNTER, selected.chips_held};
    }

    ChipParamsResult chip_params = write_chip_params(chip_id, object, attack_vars, true);
    set_attack_zero(chip_params.chipByteB, object);
    decrement_chip_held_and_clear_chip(object);
    return (ChipUseResult){1, selected.chip_stat, selected.chips_held};
}

/* Adapter: returns 1 if a chip was used, else 0. */
Next ai_tryUseSelectedChip(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    ChipUseResult result =
        try_use_selected_chip_ai_tryUseSelectedChip(G(BattleObject, R5), G(Struct2035280, R5), G(AIAttackVars, R7));
    R0 = result.used;
    R1 = result.chip_stat_or_min_frames;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_cleanupAndUpdateObject ── */
FreeExtraSlotsFlags free_battle_object_extra_slots(BattleObject *obj, bool carry, bool overflow);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* Clean up a battle object's extra slots, then run its update for this frame's dispatch phase.
 * The dispatch flags and mode go to the update dispatcher unchanged. */
static void cleanup_and_update_object(BattleObject *object, u32 dispatch_flags, u32 dispatch_mode, bool carry,
                                      bool overflow) {
    free_battle_object_extra_slots(object, carry, overflow);
    update_object_dispatch_phase(object, dispatch_flags, dispatch_mode);
}

/* battle_cleanupAndUpdateObject(r5 = battle object); r4-r7 are preserved for the caller */
Next battle_cleanupAndUpdateObject(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    cleanup_and_update_object(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_clearExtraVarsAndLoadTimer_810E386 ── */
/* Clear four of the object's extra variable words, then load the 16-bit value for the AI's version
 * from a table into the low half of the extra word at 0x7C. */
static void init_version_value(BattleObject *object) {
    object->ExtraWord68 = 0;
    object->ExtraWord6c = 0;
    object->ExtraWord70 = 0;
    object->ExtraWord74 = 0;

    AIData *ai_data = object->AIDataPtr;
    u8 version = ai_data->Version_16;
    u8 value = byte_810E174[version];

    /* only a halfword is written; the upper half of the word is kept */
    *(u16 *)&object->ExtraWord7c = value;
}

Next ai_clearExtraVarsAndLoadTimer_810E386(void) {
    init_version_value(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickRandomAlliancePanel_810E3A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_aiAttack_pickRandomAlliancePanel_810E3A0;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_aiAttack_pickRandomAlliancePanel_810E3A0
call_GetAllianceDependentPanelParamArgs_aiAttack_pickRandomAlliancePanel_810E3A0(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_aiAttack_pickRandomAlliancePanel_810E3A0){result.param,
                                                                                                     result.args};
}

PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* Fetch the alliance-dependent panel parameters from the static table, then pick a
 * random panel other than the object's current one that satisfies them. */
PanelPick_aiAttack_pickRandomAlliancePanel_810E3A0 pick_random_alliance_panel(BattleObject *obj) {
    call_GetAllianceDependentPanelParamArgs_result_aiAttack_pickRandomAlliancePanel_810E3A0 params =
        call_GetAllianceDependentPanelParamArgs_aiAttack_pickRandomAlliancePanel_810E3A0(A_byte_810E3B0, obj);
    PanelPick_sub_8015C94 pick = pick_random_other_panel_sub_8015C94(params.param, params.args, obj);

    PanelPick_aiAttack_pickRandomAlliancePanel_810E3A0 result = {pick.panel_x, pick.panel_y,
                                                                 pick.quotient_or_forbidden};
    return result;
}

Next aiAttack_pickRandomAlliancePanel_810E3A0(void) {
    PanelPick_aiAttack_pickRandomAlliancePanel_810E3A0 pick = pick_random_alliance_panel(G(BattleObject, R5));
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    RETURN_TO_CALLER();
}
