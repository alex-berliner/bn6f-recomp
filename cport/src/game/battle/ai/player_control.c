/*
 * battle/ai/player_control.c
 * The player object and its frame: input, chips, power attack steps and panel moves.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── playerObject_main_80EA460 ── */
void init_player_object(BattleObject *object, u32 ai_data, u32 reset_value, u32 attack_vars, u32 collision_data);
void player_object_update(BattleObject *object);
u32 destroy_battle_object_battleObject_destroy_8016C4E(BattleObject *obj);
void battle_object_update_sprite_battleObject_animationAndSpriteUpdate_801BCF4(BattleObject *obj);

/* Run the player's object by its state, then its sprite. The handlers of the object's kind get the other parameters when
 * it starts. */
void run_player_object(BattleObject *object, u32 ai_data, u32 reset_value, u32 attack_vars, u32 collision_data) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_player_object(object, ai_data, reset_value, attack_vars, collision_data);
        break;
    case CUR_STATE_UPDATE:
        player_object_update(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_battle_object_battleObject_destroy_8016C4E(object);
        break;
    default:
        break; /* the table has no handler for other states */
    }
    battle_object_update_sprite_battleObject_animationAndSpriteUpdate_801BCF4(object);
}

/* playerObject_main_80EA460(r5 = player battle object) */
Next playerObject_main_80EA460(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_player_object(G(BattleObject, object), R4, R6, R7, R8);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── playerObject_update_80EA484 ── */
void player_ai_update(BattleObject *battleObject);
void update_navi_ai(BattleObject *object);
void process_player_collision(BattleObject *obj, u32 hit_sound_arg, u32 alliance_stat_carry);
void update_ai_object(u32 *action_handlers, BattleObject *object, u32 spawn_params);
void battleObject_aiHandleChipsAndFlinchZ(BattleObject *obj);
u32 per_frame_ai_update(u32 preserved_value, BattleObject *battle_object_ptr);
BattleObject *player_counter_spawn_pink_ring_if_ready(u32 ringParams, BattleObject *obj);
NaviPaletteRefresh refresh_navi_sprite_palette(BattleObject *object_address, BattleObject *battle_object,
                                               u32 *last_operand);
BattlePauseQuery query_battle_paused(void);
u32 present_collision_data(BattleObject *battle_object);

/* AI indexes whose entry in playerObjectUpdateJumptable_80EA93C does something (the ROM words, in order:
 * battleObject_aiHandleChipsAndFlinchZ_80F0608, nullsub_104 four times, battleObject_aiHandleChipsAndFlinchZ_80F0608,
 * then nullsub_104) */
enum { PLAYER_AI_MEGAMAN = 0, PLAYER_AI_WITH_CHIP_FLINCH = 5 };

/* One frame of a player's object: read the input or the AI, take the hits, run the action, then the counters, the ring
 * after a counter hit, the palette and the collision. */
void player_object_update(BattleObject *object) {
    player_ai_update(object);
    update_navi_ai(object);
    process_player_collision(object, 0, 0);

    u32 ai_index = object->AIDataPtr->AIIndex;
    u32 spawn_params = ai_index << 2;
    update_ai_object(PlayerObjectAIAttackJumptables[ai_index], object, spawn_params);
    if (ai_index == PLAYER_AI_MEGAMAN || ai_index == PLAYER_AI_WITH_CHIP_FLINCH) {
        battleObject_aiHandleChipsAndFlinchZ(object);
    }
    per_frame_ai_update(spawn_params, object);
    player_counter_spawn_pink_ring_if_ready(spawn_params, object);
    u32 unused_operand = 0;
    refresh_navi_sprite_palette(object, object, &unused_operand);
    if (query_battle_paused().paused == 0) {
        present_collision_data(object);
    }
}

Next playerObject_update_80EA484(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    player_object_update(G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── playerAI_update_80EA734 ── */
BattleOverResult check_battle_over(void);
AIDataFlags read_ai_data_flags(BattleObject *battle_object);
u32 use_chip_attack(u32 chip_flags, u32 use_delay, u32 difficulty_tier, BattleObject *battle);
u32 set_attack_zero(u32 attack, BattleObject *object);
u32 clear_pwr_atk_state_and_flags(BattleObject *battle_object);
StatusClearResult reset_object_status(BattleObject *object);
DispatchResult_dispatch_801DACC run_update_handlers_dispatch_801DACC(u32 requested, bool entry_overflow);
AllianceAiResult battle_alliance_ai_check(BattleObject *battleObjectAddr);
void player_ai_turn(BattleObject *object);

enum {
    PLAYER_INPUT_CHIP_ATTACK = 0x8600, /* AIData.Unk_44 */
    PLAYER_INPUT_ACTION_49 = 0x80000,
    PLAYER_ACTION_49 = 0x49,
    PLAYER_ACTION_BATTLE_WON = 0x4D,
    PLAYER_INTERFACE_WINDOWS = 0x42 /* interface routines that end with the battle */
};

/* The player's default action: start what the input asks for. After the battle the player only takes its closing pose. */
void run_player_action(BattleObject *object) {
    if (check_battle_over().result != 0) {
        clear_pwr_atk_state_and_flags(object);
        reset_object_status(object);
        run_update_handlers_dispatch_801DACC(PLAYER_INTERFACE_WINDOWS, false);
        if (battle_alliance_ai_check(object).activeAndFlagged != 0) {
            ((AIDataBlocks *)object->AIDataPtr)->AttackVars.AttackVariant = 1;
            set_attack_zero(PLAYER_ACTION_BATTLE_WON, object);
        } else {
            object->CurAnim = 0;
        }
        return;
    }
    u32 input = read_ai_data_flags(object).flags;
    if (input & PLAYER_INPUT_CHIP_ATTACK) {
        use_chip_attack(input, 0, 0, object);
    } else if (input & PLAYER_INPUT_ACTION_49) {
        set_attack_zero(PLAYER_ACTION_49, object);
    } else {
        player_ai_turn(object); /* JumpTable80EA7B0 has this routine for every kind of enemy */
    }
}

Next playerAI_update_80EA734(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_player_action(G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_103 ── */
/*
 * nullsub_103: An empty routine (nullsub) the disassembly names by number; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080EA7A0-080EAC5C THUMB, bn6f asm31.s:119104). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is nullsub_103_typed) */
static Next L_nullsub_103(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
    /* 080EA7A0: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void nullsub_103_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_103);
    LR = return_address;
}

/*
 * nullsub_103() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_103(void) {
    nullsub_103_typed();
    return DONE;
}

/* ── nullsub_105 ── */
/* nullsub_105: an empty stub (part of the AI attack jumptable region; the real
 * handlers are the routines whose addresses follow it in the table).
 * It does nothing and returns immediately. */

/* No-op stub — nothing to do in the typed function. */
static void nullsub_105_body(void) {
}

Next nullsub_105(void) {
    nullsub_105_body();
    RETURN_TO_CALLER();
}

/* ── battle_runPwrAtkStep ── */
void commit_pwr_atk_move(PwrAtkMove *move, BattleObject *obj, u32 *checked_index);
void slash_wave_update(PwrAtkMove *move, BattleObject *obj, AIAttackVars *attackVars, u32 *firstResult,
                       u32 *secondResult, u32 *scratchResult);
void end_power_attack_action(BattleObject *object);

/* Selectors of off_80EADD0 (a byte offset; the ROM words, in order: battle_commitPanelMove,
 * battleObject_slashBeastWaveUpdate_80EAE28, object_endPwrAtkAction_80EAF36) */
enum { PWR_ATK_COMMIT_MOVE = 0x0, PWR_ATK_JUMP_TO_TARGET = 0x4, PWR_ATK_END = 0x8 };

/* One frame of a power attack: run its step, then count the input lock down. Once the lock is over, a press of A is
 * remembered; it lets the next chip follow at once. */
void run_pwr_atk_step(BattleObject *object) {
    AIDataBlocks *ai = (AIDataBlocks *)object->AIDataPtr;
    PwrAtkMove *move = pwr_atk_move(&ai->AttackVars);
    u32 unused = 0;
    u32 jump_x = 0; /* the jump keeps its target in these; nothing reads them afterwards */
    u32 jump_y = 0;

    switch (move->step) {
    case PWR_ATK_COMMIT_MOVE:
        commit_pwr_atk_move(move, object, &unused);
        break;
    case PWR_ATK_JUMP_TO_TARGET:
        slash_wave_update(move, object, &ai->AttackVars, &jump_x, &jump_y, &unused);
        break;
    case PWR_ATK_END:
        end_power_attack_action(object);
        break;
    }
    if (move->input_lock != 0) {
        move->input_lock--;
    } else if (object->AIDataPtr->JoypadPressed & JOYPAD_A) {
        move->a_pressed = 1;
    }
}

Next battle_runPwrAtkStep(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_pwr_atk_step(G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_commitPanelMove ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
ReservePanelAttempt reserve_panel_with_lookup(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    PANEL_MOVE_PENDING_FLAG = 1 << 22, /* object flag: a panel move is queued */
    PANEL_STEP_FLAGS = 0x1040,         /* object flags: step/slide bookkeeping */
    PANEL_STEP_FLAGS2 = 0x10,          /* second flag word: cleared when the move commits */
    MOVE_REQUEST_DONE_STATE = 4,       /* move request state after the commit */
    MOVE_WAIT_FRAMES = 12              /* wait timer of the move request */
};

/*
 * Commit a battle object's queued panel move: the panel the object was moving
 * to becomes its current panel, the reservation on the old panel is released,
 * position and collision data are refreshed, the new panel is reserved and
 * sliding is locked until the move animation has played. Also resets the
 * move request. Returns the object's collision data.

 * checked_index is set from the last reserve_panel call. */
void commit_pwr_atk_move(PwrAtkMove *move, BattleObject *obj, u32 *checked_index) {
    clear_object_flags(PANEL_MOVE_PENDING_FLAG, obj);

    /* The planned panel becomes the current panel. */
    u8 x = obj->FuturePanelX;
    obj->PanelX = x;
    u8 y = obj->FuturePanelY;
    obj->PanelY = y;

    /* Give up the old panel's reservation, then recompute the object's
     * pixel coordinates and collision panels from its new panel. */
    remove_panel_reserve(x, y, (uintptr_t)obj);
    set_coordinates_from_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    /* Clear the step/slide bookkeeping flags. */
    clear_object_flags(PANEL_STEP_FLAGS, obj);
    clear_object_flags2(PANEL_STEP_FLAGS2, obj);

    /* Reserve the panel we now stand on, keeping the planned coordinates
     * in step with the current ones. */
    x = obj->PanelX;
    y = obj->PanelY;
    obj->FuturePanelX = x;
    obj->FuturePanelY = y;
    *checked_index = reserve_panel_with_lookup(x, y, (ObjectHeader *)obj).checkedIndex;

    /* Forbid further sliding until the move has finished. */
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* Reset the move request: step index, wait timer and state. */
    move->a_pressed = 0;
    move->input_lock = MOVE_WAIT_FRAMES;
    move->step = MOVE_REQUEST_DONE_STATE;
    move->started = 0;
}

/* battle_commitPanelMove(r3 = move-request struct, r5 = battle object)
 * r4 and r6 are kept. */
Next battle_commitPanelMove(void) {
    u32 savedR4 = R4; /* preserved overall, but a callee may change it */
    u32 savedR6 = R6; /* preserved overall, but a callee may change it */
    commit_pwr_atk_move(G(PwrAtkMove, R3), G(BattleObject, R5), &R3);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_slashBeastWaveUpdate_80EAE28 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
u32 flag_ai_target(BattleObject *battleObject);
MysteryCheckResult check_mystery_data(BattleObject *battle_object, AIAttackVars *attack_vars, u32 entry_mask,
                                      u32 *ai_data_address);
void try_change_navi_panel(u32 x, u32 y, BattleObject *battleObject);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 object_read_flags(BattleObject *object);
u32 get_action_result(BattleObject *object);
u32 get_lockon_type(BattleObject *objectPtr, AIAttackVars *aiVarsPtr);
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
void get_target_object_pos(BattleObject *battleObject, u32 *outX, u32 *outY);
LockOnResult run_lockon_check(u32 x, u32 y, u32 mode, u32 entry_r4, BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 get_battle_panel_column_pattern(void);
void turn_to_target(BattleObject *targetObj, BattleObject *obj, u32 *sameColumnDelta, u32 *sameColumn);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
u32 spawn_battle_illusion(u32 x, u32 y, u32 z, u32 variant, BattleObject *obj);

/* Slash Beast Wave update (battleObject_slashBeastWaveUpdate_80EAE28).
 * The wave keeps a small state block with a started flag, the panel the
 * beast came from, and a countdown. When the countdown ends, the beast jumps
 * to its target panel and leaves illusions along the way. */

enum {
    WINDUP_ANIMATION_battleObject_slashBeastWaveUpdate_80EAE28 = 4,
    WINDUP_FRAMES = 3,
    WAVE_PHASE_DONE = 8,
    NAVI_STAT_FORM_battleObject_slashBeastWaveUpdate_80EAE28 = 0x2C, /* NaviStats byte: the navi's current form */
    FORM_KEEPS_LOCKON_FIRST = 0x17,                                  /* these two forms lock on even when flagged */
    FORM_KEEPS_LOCKON_SECOND = 0x18,
    LOCKON_BLOCKING_FLAGS = 0xA000,   /* object flags that cancel the lock-on */
    TURN_COLUMN_PATTERN_FIRST = 0x31, /* column patterns that make the beast face its target */
    TURN_COLUMN_PATTERN_SECOND = 0x23,
    TURN_COLUMN_PATTERN_THIRD = 0x33,
    OLD_PANEL_ILLUSION_VARIANT = 8
};

/* Chip data record, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x17];
    u8 LockOnType;
} SlashWaveChipRecord;

/* Lock-on type for the jump: 0 if the object is flagged, otherwise a guard
 * action, a lock-on override, or the chip's own lock-on type. */
static u32 slash_wave_pick_lock_type(BattleObject *obj, AIAttackVars *attackVars) {
    u32 form = get_alliance_navi_stats_byte(obj, NAVI_STAT_FORM_battleObject_slashBeastWaveUpdate_80EAE28);
    if (form != FORM_KEEPS_LOCKON_FIRST && form != FORM_KEEPS_LOCKON_SECOND &&
        (object_read_flags(obj) & LOCKON_BLOCKING_FLAGS) != 0) {
        return 0;
    }

    u32 guardAction = get_action_result(obj);
    if (guardAction != 0) {
        return guardAction;
    }

    u32 lockOnOverride = get_lockon_type(obj, attackVars);
    if (lockOnOverride != 0) {
        return lockOnOverride;
    }

    ChipDataPtr chip = chip_data_ptr_getChip8021DA8(attackVars->ChipID);
    return ((const SlashWaveChipRecord *)chip.addr)->LockOnType;
}

/* Draws two illusions: one at the old panel, one halfway to the new position.
 * Returns the value the second spawn leaves. */
static u32 spawn_panel_illusions(u32 fromPanelX, u32 fromPanelY, BattleObject *obj) {
    PanelPos_object_getCoordinatesForPanels from = panel_to_screen_coords(fromPanelX, fromPanelY);
    u32 startZ = obj->ZCoord;
    spawn_battle_illusion(from.x, from.y, startZ, OLD_PANEL_ILLUSION_VARIANT, obj);

    u32 midX = (s32)(from.x + obj->XCoord) >> 1;
    u32 midY = (s32)(from.y + obj->YCoord) >> 1;
    u32 midZ = (s32)(startZ + obj->ZCoord) >> 1;
    return spawn_battle_illusion(midX, midY, midZ, 0, obj);
}

/* firstResult and secondResult receive the panel chosen by the lock-on check;
 * secondResult and scratchResult also carry what the update leaves for its caller. */
void slash_wave_update(PwrAtkMove *move, BattleObject *obj, AIAttackVars *attackVars, u32 *firstResult,
                       u32 *secondResult, u32 *scratchResult) {
    /* First update: start the wave and arm the countdown */
    if (move->started == 0) {
        move->started = 1;
        u32 aiTarget = flag_ai_target(obj);
        MysteryCheckResult mystery = check_mystery_data(obj, attackVars, aiTarget, scratchResult);
        *secondResult = mystery.test_mask;
        if (mystery.verdict != 0) {
            *secondResult = set_object_animation_object_setAnimation(
                                obj, WINDUP_ANIMATION_battleObject_slashBeastWaveUpdate_80EAE28)
                                .nameId;
        }
        move->windup = WINDUP_FRAMES;
    }

    /* Count down; act only on the frame it reaches zero */
    if (--move->windup != 0) {
        return;
    }

    /* Move the beast to its target panel */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    try_change_navi_panel(panelX, panelY, obj);

    u32 lockType = slash_wave_pick_lock_type(obj, attackVars);
    u32 targetX, targetY;
    get_target_object_pos(obj, &targetX, &targetY);
    *firstResult = targetX;
    *secondResult = targetY;
    LockOnResult target = run_lockon_check(targetX, targetY, lockType, lockType, obj);
    *firstResult = target.first;
    *secondResult = target.second;

    u32 newX, newY;
    if (*firstResult != 0) {
        newX = *firstResult;
        newY = *secondResult;
    } else {
        newX = obj->PanelX;
        newY = obj->PanelY;
    }

    /* Remember where the beast was, then move it */
    u32 oldX = obj->PanelX;
    u32 oldY = obj->PanelY;
    move->old_panel_x = oldX;
    move->old_panel_y = oldY;
    obj->PanelX = newX;
    obj->PanelY = newY;

    set_coordinates_from_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    /* Certain panel patterns on a targeted object also trigger a follow-up */
    if (attackVars->TargetObjectPtr != NULL) {
        u32 column = get_battle_panel_column_pattern();
        if (column == TURN_COLUMN_PATTERN_FIRST || column == TURN_COLUMN_PATTERN_SECOND ||
            column == TURN_COLUMN_PATTERN_THIRD) {
            u32 sameColumnDelta = 0;
            u32 sameColumn = 0;
            turn_to_target(attackVars->TargetObjectPtr, obj, &sameColumnDelta, &sameColumn);
        }
    }

    /* If the beast actually moved, leave illusions along the path */
    u32 prevX = move->old_panel_x;
    u32 prevY = move->old_panel_y;
    u32 curX = obj->PanelX;
    u32 curY = obj->PanelY;
    *scratchResult = curY;
    if (prevX != curX || prevY != curY) {
        *scratchResult = spawn_panel_illusions(prevX, prevY, obj);
    }

    /* Finish: return to the idle animation and set the phase word */
    *secondResult = set_object_animation_object_setAnimation(obj, 0).nameId;
    move->step = WAVE_PHASE_DONE;
    move->started = 0;
}

Next battleObject_slashBeastWaveUpdate_80EAE28(void) {
    /* the callees can leave r4, r6 and r7 changed, but the original keeps them as on entry */
    u32 keepR4 = R4, keepR6 = R6, keepR7 = R7;
    slash_wave_update(G(PwrAtkMove, R3), G(BattleObject, R5), G(AIAttackVars, R7), &R0, &R1, &R3);
    R4 = keepR4;
    R6 = keepR6;
    R7 = keepR7;
    RETURN_TO_CALLER();
}

/* ── battle_objectCheckGuardAction_80EAF1A ── */
enum {
    GUARD_RESULT_GUARDING = 0xC /* result while the object is in its guard action */
};

/* Check the battle object's current action: return GUARD_RESULT_GUARDING when
 * the object is performing the guard/shield-style action, otherwise 0. */
u32 get_action_result(BattleObject *object) {
    if (object->CurAction == CUR_ACTION_GUARD) {
        return GUARD_RESULT_GUARDING;
    }
    return 0;
}

/* battle_objectCheckGuardAction_80EAF1A(r5 = battle object) -> r0 */
Next battle_objectCheckGuardAction_80EAF1A(void) {
    R0 = get_action_result(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── getSlashBeastWaveAttackLockonTypeMaybe_80EAF26 ── */
/* If the object's current action is "slash beast wave attack" (0x41), return the
 * lock-on type from a per-AI-difficulty lookup table; otherwise return 0. */
u32 get_lockon_type(BattleObject *objectPtr, AIAttackVars *aiVarsPtr) {
    if (objectPtr->CurAction != CUR_ACTION_BEAST_WAVE_ATTACK) {
        return 0;
    }
    return byte_80EB028[aiVarsPtr->AttackVariant];
}

/* getSlashBeastWaveAttackLockonTypeMaybe_80EAF26(r5 = battle object, r7 = AI attack vars, lr) -> r0 */
Next getSlashBeastWaveAttackLockonTypeMaybe_80EAF26(void) {
    R0 = get_lockon_type(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── object_endPwrAtkAction_80EAF36 ── */
void run_common_action(BattleObject *object, u32 sound_param, u32 spawn_z);
u32 try_use_chip_attack(BattleObject *object);
CardDrawResult draw_card_to_hand(BattleObject *object, u32 empty_marker);
u32 clear_ai_target_fields(BattleObject *battle_object);
ClearPwrAtkResult clear_pwr_atk_fields(BattleObject *battleObj);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
MysteryCheckResult check_mystery_data(BattleObject *battle_object, AIAttackVars *attack_vars, u32 entry_mask,
                                      u32 *ai_data_address);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

enum {
    PWR_ATK_ACTION_ATTACK_CHOICE = 8, /* CurAction: the attack is over, the object chooses its next action */
    PWR_ATK_STEP_JUMP = 4,            /* battleObject_slashBeastWaveUpdate_80EAE28 */
    PWR_ATK_NO_CHIP = 0xFFFF,
    PWR_ATK_NEXT_CHIP_COUNTER = 12, /* AIState.AttackCounter */
    PWR_ATK_MOVE_FLAGS = 0x40
};

/* Go on with the next chip of the hand when A was pressed in time. */
static bool follow_with_next_chip(BattleObject *object, AIDataBlocks *ai) {
    PwrAtkMove *move = pwr_atk_move(&ai->AttackVars);
    if (move->a_pressed == 0 || try_use_chip_attack(object) == PWR_ATK_NO_CHIP) {
        return false;
    }
    draw_card_to_hand(object, 0);
    move->step = PWR_ATK_STEP_JUMP;
    move->started = 0;
    move->a_pressed = 0;
    ai->State.AttackCounter = PWR_ATK_NEXT_CHIP_COUNTER;
    clear_ai_target_fields(object);
    return true;
}

/* Last step of a power attack: run the attack itself. When it is over, either the next chip follows or the object goes back
 * to the panel it came from. */
void end_power_attack_action(BattleObject *object) {
    AIDataBlocks *ai = (AIDataBlocks *)object->AIDataPtr;
    if (object->CurAction >= CUR_ACTION_PLAY_ANIM_WAIT) {
        /* the original leaves the address of the step record as the start height, and the state it tested last (1) */
        run_common_action(object, ai->AttackVars.PwrAtkState, (uintptr_t)pwr_atk_move(&ai->AttackVars));
        if (object->CurAction != PWR_ATK_ACTION_ATTACK_CHOICE || follow_with_next_chip(object, ai)) {
            return;
        }
    }
    clear_pwr_atk_fields(object);
    object->PanelX = object->FuturePanelX;
    object->PanelY = object->FuturePanelY;
    remove_panel_reserve(object->PanelX, object->PanelY, (uintptr_t)object);
    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
    clear_object_flags(PWR_ATK_MOVE_FLAGS, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    u32 unused_address = 0;
    if (check_mystery_data(object, &ai->AttackVars, 0, &unused_address).verdict != 0) {
        exit_attack_state_object_exitAttackState(object);
    } else {
        exit_attack_state_object_exitAttackState_801171C(object);
    }
}

Next object_endPwrAtkAction_80EAF36(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    end_power_attack_action(G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── spawnBattleIllusion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

illusion_spawn_result spawn_illusion_object(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 extra0,
                                            u32 extra1);

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

void battle_object_set_extra_var_c(BattleObject *object, u32 value);
/* generated wrapper: battle_objectSetExtraVar3_80E341E calls its typed function battle_object_set_extra_var_c directly (C values, no guest registers) */
static inline void call_sub_80E341E(BattleObject *object, u32 value) {
    battle_object_set_extra_var_c(object, value);
}

/*
 * Spawn a holographic illusion copy of a battle object, then program its
 * flicker rate from the owning navi's stats.
 */

enum {
    SPAWN_EXTRA0 = 0x83E0,         /* first extra var of the illusion */
    SPAWN_EXTRA1_BASE = 0x1010014, /* second extra var, minus the variant */
    SPAWN_PARAMS_LOW_BYTE = 0xFF,  /* low byte of the spawn parameters */
    DEFAULT_PALETTE = 0xF,         /* palette slot used by most name IDs */
    SPECIAL_PALETTE = 0,
    NAME_ID_BASE = 0xFF,
    SPECIAL_NAME_FIRST = 0xA2, /* special name IDs 0x1A1..0x1AB */
    SPECIAL_NAME_LAST = 0xAC,
    NAVI_STATS_FLICKER_OFFSET = 0x2C, /* navi stats byte queried for flicker */
    FAST_FLICKER_STAT_MIN = 0xB,
    FAST_FLICKER_STAT_MAX = 0x18,
    FLICKER_FAST = 1,
    FLICKER_SLOW = 2
};

/* Spawn parameters of the illusion: flip state in the top byte, then the
 * palette slot, which is 0xF unless the object's name ID falls in the
 * special 0x1A1-0x1AB range, where it becomes 0. */
static u32 illusion_params(BattleObject *obj) {
    u32 flip = call_object_getFlip(obj);
    u32 palette = DEFAULT_PALETTE;

    s32 name_index = obj->NameID - NAME_ID_BASE;
    if (name_index >= SPECIAL_NAME_FIRST && name_index <= SPECIAL_NAME_LAST) {
        palette = SPECIAL_PALETTE;
    }

    return (((flip << 8) + palette) << 16) + SPAWN_PARAMS_LOW_BYTE;
}

/* Returns the value the spawner leaves behind (its Z position or pool end). */
u32 spawn_battle_illusion(u32 x, u32 y, u32 z, u32 variant, BattleObject *obj) {
    u32 params = illusion_params(obj);
    u32 extra1 = SPAWN_EXTRA1_BASE - variant;

    illusion_spawn_result spawned = spawn_illusion_object(x, y, z, params, obj, SPAWN_EXTRA0, extra1);

    if (spawned.object != NULL) {
        /* Pick the flicker rate from the navi stats of the alliance. */

        u32 alliance = spawned.parent->Alliance;
        s32 stat = call_GetBattleNaviStatsByte(alliance, NAVI_STATS_FLICKER_OFFSET);

        u32 flicker;
        if (stat >= FAST_FLICKER_STAT_MIN && stat <= FAST_FLICKER_STAT_MAX) {
            flicker = FLICKER_FAST;
        } else {
            flicker = FLICKER_SLOW;
        }
        call_sub_80E341E(spawned.object, flicker);
    }

    return spawned.z_or_pool_end;
}

/* spawnBattleIllusion(r0-r3 = spawn arguments, r5 = battle object) -> r3 */
Next spawnBattleIllusion(void) {
    R3 = spawn_battle_illusion(R0, R1, R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}
