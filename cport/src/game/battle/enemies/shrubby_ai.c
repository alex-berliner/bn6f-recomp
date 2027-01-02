/*
 * battle/enemies/shrubby_ai.c
 * The AI of the virus Shrubby.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_attackDispatchHitElementStep_81120E4 ── */
/* AI attack post-hit step (ai_attackDispatchHitElementStep_81120E4).
 *
 * The attack's variable block records which element the attack connected
 * with, and that byte selects one of three follow-up handlers from a small
 * jump table (no element / charged line attack / exit the attack state after
 * a delay).  This function just loads the entry and runs it; the handler
 * works on the AI state object passed in.
 *
 * Whatever the handler leaves in the guest register file afterwards is this
 * function's result, so it passes straight through. */

/* the handlers of off_81120F8 (typed functions, called directly) */
ChargeLineResult attack_charge_line_step(BattleObject *object, AIAttackVars *attack, u32 direction);
u32 falzar_attack_spawn_step(BattleObject *battle_obj, AIAttackVars *attack_vars);
ExitDelayOutcome count_down_then_exit_attack(BattleObject *object, u32 useAltExit, AIAttackVars *attackVars,
                                             u32 incomingExitData, u32 incomingAiData);

/* Selectors of off_81120F8 (a byte offset; the ROM words, in order: 0x08112105, 0x0811219d, 0x081097bb). */
enum {
    RUN_AI_ATTACK_CHARGE_LINE_STEP = 0,
    RUN_AI_FALZAR_ATTACK_SPAWN_STEP = 4,
    RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFTER_DELAY_81097BA = 8,
};

/* Typed view of the step: varsAddr points at the attack variable block and
 * aiState is the AI state object the handler operates on.  The toolkit is
 * always the global eToolkit, so it is handed to the handler from here
 * rather than taken as a parameter. */
static void attack_attack_step(AIAttackVars *varsAddr, BattleObject *object, u32 direction, u32 *last_value) {
    u32 element = varsAddr->AttackStep;
    *last_value =
        off_81120F8[element / sizeof(*off_81120F8)]; /* the original enters the handler with this in the register */
    switch (element) {
    case RUN_AI_ATTACK_CHARGE_LINE_STEP: {
        ChargeLineResult result = attack_charge_line_step(object, varsAddr, direction);
        *last_value = result.row;
        break;
    }
    case RUN_AI_FALZAR_ATTACK_SPAWN_STEP:
        *last_value = falzar_attack_spawn_step(object, varsAddr);
        break;
    case RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFTER_DELAY_81097BA: {
        ExitDelayOutcome outcome = count_down_then_exit_attack(object, 0, varsAddr, *last_value, direction);
        *last_value = outcome.exitData;
        break;
    }
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b510) */
        break;
    }
}

Next ai_attackDispatchHitElementStep_81120E4(void) {
    attack_attack_step(G(AIAttackVars, R7), G(BattleObject, R5), R3, &R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeLineStep ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
FrontDirection front_direction_of(BattleObject *obj);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    TOP_ROW = 1,
    MIDDLE_ROW_ai_attackChargeLineStep = 2,
    BOTTOM_ROW = 3,
    LAST_COLUMN_ai_attackChargeLineStep = 6,
    FRAME_ATTR_ANIM_END = 0x80,
    PANEL_LIST_NORMAL = 1,     /* panel-offset list for the telegraph */
    PANEL_LIST_BOOSTED = 0x18, /* panel-offset list when AttackBoost2 is set */
    COUNTER_TIME_FRAMES = 0x1E
};

ChargeLineResult attack_charge_line_step(BattleObject *object, AIAttackVars *attack, u32 direction) {
    /* Without a telegraph this frame, the row result stays at the timer mask. */
    u32 row = AI_ATTACK_STEP_TIMER_TELEGRAPH;

    if (attack->StepInitialized == 0) {
        /* Choose the attack row when charging begins. */
        attack->StepInitialized = 1;
        u32 attackRow = object->PanelY;

        if (attack->AttackBoost2 && attackRow != BOTTOM_ROW) {
            if (attackRow == TOP_ROW) {
                attackRow = MIDDLE_ROW_ai_attackChargeLineStep;
            } else {
                BattleObject *target = attack->TargetObjectPtr;
                attackRow = target->PanelY > MIDDLE_ROW_ai_attackChargeLineStep ? BOTTOM_ROW
                                                                                : MIDDLE_ROW_ai_attackChargeLineStep;
            }
        }

        attack->AttackStepIndex = attackRow;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
    } else if (object->CurAnim == CUR_ANIM_SETTLE) {
        struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
        /* the sprite's address is left in the direction result */
        direction = (uintptr_t)frame.sprite;
        if (frame.attr_flags & FRAME_ATTR_ANIM_END) {
            object->CurAnim = CUR_ANIM_ANIM_WAIT;
        }
    }

    /* Flash the panels ahead in four-frame intervals. */
    if ((attack->StepTimer & AI_ATTACK_STEP_TIMER_TELEGRAPH) == 0) {
        u32 step = front_direction_of(object).facing_multiplier;
        direction = object->Alliance ^ object->DirectionFlip;
        u32 panelList = attack->AttackBoost2 ? PANEL_LIST_BOOSTED : PANEL_LIST_NORMAL;
        u32 x = object->PanelX + step;
        row = attack->AttackStepIndex;

        do {
            highlight_panels_in_list(x, row, panelList, direction);
            x += step;
        } while (x != 0 && (s32)x <= LAST_COLUMN_ai_attackChargeLineStep);
    }

    if (--attack->StepTimer == 0) {
        /* Release the attack and open the counter window. */
        object->CurAnim = CUR_ANIM_DESPAWN;
        CounterResult counter = set_counter_time(COUNTER_TIME_FRAMES, object, direction);
        attack->StepTimer = 0;
        attack->StepAndInitFlag = AI_ATTACK_STEP_START;
        return (ChargeLineResult){counter.actor_type_or_mask, counter.collision_address};
    }

    return (ChargeLineResult){row, direction};
}

Next ai_attackChargeLineStep(void) {
    ChargeLineResult result = attack_charge_line_step(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R1 = result.row;
    RETURN_TO_CALLER();
}

/* ── ai_falzarAttackSpawnStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_falzarAttackSpawnStep(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

spawn_object66_result spawn_object66_linked(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                            BattleObject *ownerObj, u32 damage, BattleObject *relatedObj);
/* generated wrapper: battle_spawnObject66Linked calls its typed function spawn_object66_linked directly (C values, no guest registers) */
static inline u32 call_battle_spawnObject66Linked(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                  BattleObject *ownerObj, u32 damage, u32 relatedObj) {
    return spawn_object66_linked(panelX, panelY, element, spawnZ, spawnParams, ownerObj, damage,
                                 G(BattleObject, relatedObj))
        .panel_y_or_link_flag;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline u32 call_PlaySoundEffect_ai_falzarAttackSpawnStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
    return sound_param;
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_ai_falzarAttackSpawnStep(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

enum {
    SPAWN_TICK = 25,              /* step timer value on which the projectile appears */
    PROJECTILE_ELEMENT = 4,       /* element given to the spawned projectile */
    PROJECTILE_SPAWN_Z = 0x80000, /* starting height of the projectile */
    SPAWN_SOUND_FIRST = 0x1A6,    /* the two sound effects played on the spawn tick */
    SPAWN_SOUND_SECOND = 0x1A7,
    SPRITE_FRAME_HIT_ACTIVE = 0x80 /* frame attribute bit: the attack is active */
};

/* One tick of Falzar's attack spawn animation.
 * Advances the step timer; on the spawn tick it spawns a linked battle object
 * in the front-facing direction and plays two attack sounds. Then checks the
 * sprite frame's "hit-active" bit; if set, restarts the timer to the attack
 * duration and moves the attack on to its next step.
 * Always returns the hit-active bit mask. */
u32 falzar_attack_spawn_step(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    /* Advance the 16-bit step timer. */
    if (++attack_vars->StepTimer == SPAWN_TICK) {
        /* Spawn tick: compute the front-panel position. */
        u32 direction = call_object_getFrontDirection_ai_falzarAttackSpawnStep(battle_obj);
        u32 panel_x = battle_obj->PanelX;
        u32 spawn_x = direction + panel_x;

        /* Gather spawn parameters from the attack-variables struct. */
        u32 step_idx = attack_vars->AttackStepIndex;
        u32 boost = (attack_vars->BoostTimerAndStepIndexes << 8) >> 8;
        u32 damage = attack_vars->DamageAndExtraDamage;
        u32 callback = attack_vars->PanelChooseCallback;

        u32 spawn = call_battle_spawnObject66Linked(spawn_x, step_idx, PROJECTILE_ELEMENT, PROJECTILE_SPAWN_Z, boost,
                                                    battle_obj, damage, callback);

        /* Play Falzar's two attack sound effects. */
        u32 first_sound_param = call_PlaySoundEffect_ai_falzarAttackSpawnStep(SPAWN_SOUND_FIRST, spawn);

        call_PlaySoundEffect_ai_falzarAttackSpawnStep(SPAWN_SOUND_SECOND, first_sound_param);
    }

    /* Check whether the sprite frame's hit-active bit is set. */
    u32 frame = call_sprite_getFrameParameters_ai_falzarAttackSpawnStep((ObjectHeader *)battle_obj);

    if (frame & SPRITE_FRAME_HIT_ACTIVE) {
        u16 duration = attack_vars->AttackDuration;
        attack_vars->StepTimer = duration;
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }

    return SPRITE_FRAME_HIT_ACTIVE;
}

/* ai_falzarAttackSpawnStep(r5=battle_obj, r7=attack_vars, r10) -> r1; r4, r6
 * and r7 come back as they were (the original pushes and pops r4 and r6 for the
 * whole function and r7 around battle_spawnObject66Linked, the call they carry
 * arguments to) */
Next ai_falzarAttackSpawnStep(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = falzar_attack_spawn_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_runStateDispatch ── */
ChipAttackResult_battleObject_tryStartChipAttack_8112600 try_chip_attack(BattleObject *object,
                                                                         AIAttackVars *attackVars);
CombatInitResult ai_setup_combat_init(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state,
                                      AIAttackVars *attack_vars);
TargetedAttackResult prepare_targeted_attack(AIData *ai_data, BattleObject *object, AIState *ai_state,
                                             AIAttackVars *attack_vars, const u32 *panel_params,
                                             const s8 *const *preferred_lists, const s8 *const *shared_lists);
void prepare_attack_after_move(AIData *aiData, BattleObject *object, AIState *aiState, AIAttackVars *attackVars,
                               u32 *left_value);

/* The scripts of this enemy: byte offsets into off_8112294 (battleObject_aiSetupCombatInit_81122A0,
 * ai_prepareTargetedAttack, sub_811239A) */
enum { SCRIPT_COMBAT_INIT = 0, SCRIPT_TARGETED_ATTACK = 4, SCRIPT_ATTACK_AFTER_MOVE = 8 };

/* The enemy's turn: start a chip attack if it can, or else run its script. Returns what the last call leaves for the
 * caller. */
static u32 run_chip_attack_or_script(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack) {
    ChipAttackResult_battleObject_tryStartChipAttack_8112600 chip = try_chip_attack(object, attack);
    u32 left_value = chip.chip_stat_or_min_frames;
    if (chip.started != 0) {
        return left_value;
    }
    left_value = off_8112294[ai_state->ScriptId / sizeof(*off_8112294)]; /* the address of the script */
    switch (ai_state->ScriptId) {
    case SCRIPT_COMBAT_INIT: {
        CombatInitResult init = ai_setup_combat_init(ai_data, object, ai_state, attack);
        left_value = (left_value & init.keep_mask) | init.value;
        break;
    }
    case SCRIPT_TARGETED_ATTACK: {
        TargetedAttackResult targeted = prepare_targeted_attack(ai_data, object, ai_state, attack, row_target_filters,
                                                                row_target_lists, shared_target_lists);
        left_value = (targeted.value & targeted.value_mask) | (left_value & ~targeted.value_mask);
        break;
    }
    case SCRIPT_ATTACK_AFTER_MOVE:
        prepare_attack_after_move(ai_data, object, ai_state, attack, &left_value);
        break;
    default: /* no such script in the table */
        break;
    }
    return left_value;
}

/* ai_runStateDispatch(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) -> r1 */
Next ai_runStateDispatch(void) {
    R1 = run_chip_attack_or_script(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_aiSetupCombatInit_81122A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battleObject_aiSetupCombatInit_81122A0(BattleObject *object) {
    return object_read_flags(object);
}

RandFilteredPanelResult battle_pickRandomFilteredPanel(BattleObject *object);
AIData *battle_ensure_aux_object(BattleObject *object, AIData *ai_data);

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_battleObject_aiSetupCombatInit_81122A0(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

void battle_clearAnimationAndFreeTimer(BattleObject *object);
/* generated wrapper: battle_clearAnimationAndFreeTimer_8112630 calls its typed function battle_clearAnimationAndFreeTimer directly (C values, no guest registers) */
static inline void call_battle_clearAnimationAndFreeTimer_8112630(BattleObject *object) {
    battle_clearAnimationAndFreeTimer(object);
}

PanelSideMask front_panel_side_mask(BattleObject *object, BattleObject *object_addr);
typedef struct {
    u32 value;
    u32 mask;
} call_battle_getFrontPanelFlagsByAlliance_81124D4_result;
/* generated wrapper: battle_getFrontPanelFlagsByAlliance_81124D4 calls its typed function front_panel_side_mask directly (C values, no guest registers) */
static inline call_battle_getFrontPanelFlagsByAlliance_81124D4_result call_battle_getFrontPanelFlagsByAlliance_81124D4(
    BattleObject *r5) {
    PanelSideMask result = front_panel_side_mask(r5, r5);
    return (call_battle_getFrontPanelFlagsByAlliance_81124D4_result){result.value, result.mask};
}

u32 ai_setupAttackBVars(BattleObject *object, AIAttackVars *attackVars);

NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);

enum {
    PRESET_ATTACK_FLAGS = 0xA000, /* object flags that skip the panel search */
    PRESET_STEP_TIMER = 0x3C,
    FALLBACK_TURN_COUNTER = 4, /* used when no panel can be picked */
    FIRST_ATTACK_ACTION = 9,
    TARGETED_ATTACK_DELAY_FRAMES = 0x3C,
    IMMEDIATE_ATTACK_DURATION = 0x12,
    TARGETED_ATTACK_DURATION = 5,
    ACTOR_SCAN_FIELD = oBattleObject_ExtraWord6c, /* actor word that marks an actor as busy */
    ACTOR_SCAN_SUM_SEED = 0x79,
    ACTOR_SCAN_EXTRA_ARG = 0x7E
};

/* What the setup hands back to its caller: `value`, plus the bits selected by `keep_mask`
 * of what starting an attack left behind. */

/* Shared tail of the preset and no-panel setups: step timer, first attack, wait script,
 * and the object's panel coordinates copied into its extra words. */
static void apply_step_and_panel_setup(u32 step_timer, BattleObject *battle_obj, AIState *ai_state,
                                       AIAttackVars *attack_vars) {
    attack_vars->StepTimer = step_timer;
    call_object_setAttack0_battleObject_aiSetupCombatInit_81122A0(FIRST_ATTACK_ACTION, battle_obj);
    ai_state->ScriptId = AI_SCRIPT_WAIT;
    battle_obj->ExtraWord60 = battle_obj->PanelX;
    battle_obj->ExtraWord64 = battle_obj->PanelY;
}

/* AI combat init: choose the handler and configure the first attack. */
CombatInitResult ai_setup_combat_init(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state,
                                      AIAttackVars *attack_vars) {
    u32 flags = call_object_getFlag_battleObject_aiSetupCombatInit_81122A0(battle_obj);

    if (flags & PRESET_ATTACK_FLAGS) {
        /* pre-set attack: fixed handler */
        *(u32 *)&ai_state->Unk_0c = A_byte_811223C;
        ai_state->TurnCounter = 1;
        apply_step_and_panel_setup(PRESET_STEP_TIMER, battle_obj, ai_state, attack_vars);
        ai_state->Timer = 0;
        return (CombatInitResult){battle_obj->PanelY, 0};
    }

    /* try to place on a random filtered panel */
    if (battle_pickRandomFilteredPanel(battle_obj).x == 0) {
        /* no panel: fallback handler, version-indexed step timer */
        *(u32 *)&ai_state->Unk_0c = A_byte_8112224;
        ai_state->TurnCounter = FALLBACK_TURN_COUNTER;
        AIData *data = battle_ensure_aux_object(battle_obj, ai_data);
        u32 step_timer = byte_8112260[data->Version_16];
        apply_step_and_panel_setup(step_timer, battle_obj, ai_state, attack_vars);
        ai_state->Timer = 0;
        return (CombatInitResult){battle_obj->PanelY, 0};
    }

    call_battle_clearAnimationAndFreeTimer_8112630(battle_obj);
    call_battle_getFrontPanelFlagsByAlliance_81124D4_result front =
        call_battle_getFrontPanelFlagsByAlliance_81124D4(battle_obj);

    if (front.value == 0) {
        /* immediate attack, choosing panels at random */
        attack_vars->AttackDuration = IMMEDIATE_ATTACK_DURATION;
        attack_vars->PanelChooseCallback = A_battle_randFilteredPanelXY + 1;
        u32 left_value = ai_setupAttackBVars(battle_obj, attack_vars);
        ai_state->Timer = 0;
        return (CombatInitResult){left_value, 0};
    }

    /* delayed attack: count the calls up to the threshold */
    if (++ai_state->Timer < TARGETED_ATTACK_DELAY_FRAMES) {
        return (CombatInitResult){front.mask, 0};
    }

    NonzeroParamSum actors =
        find_nonzero_params(ACTOR_SCAN_FIELD, ACTOR_SCAN_SUM_SEED, ACTOR_SCAN_EXTRA_ARG, battle_obj);
    if (actors.count != 0) {
        return (CombatInitResult){actors.sum, 0};
    }

    /* no other actor is busy: mark this one, target the closest enemy and attack */
    battle_obj->ExtraWord6c = 1;
    attack_vars->AttackDuration = TARGETED_ATTACK_DURATION;
    ClosestEnemy target = find_closest_enemy(battle_obj->Alliance ^ 1, battle_obj);
    attack_vars->TargetObjectPtr = target.object;
    attack_vars->PanelChooseCallback = A_ai_pickFilteredPanelOrRandom + 1;
    u32 left_value = ai_setupAttackBVars(battle_obj, attack_vars);
    ai_state->ScriptId = AI_SCRIPT_ATTACK;
    ai_state->Timer = 0;
    return (CombatInitResult){left_value, 0};
}

/* battleObject_aiSetupCombatInit_81122A0(r4=ai_data, r5=battle_obj, r6=ai_state, r7=attack_vars) -> r1 r5 */
Next battleObject_aiSetupCombatInit_81122A0(void) {
    u32 ai_data = R4, object = R5, ai_state = R6, attack_vars = R7;
    CombatInitResult result = ai_setup_combat_init(G(AIData, ai_data), G(BattleObject, object), G(AIState, ai_state),
                                                   G(AIAttackVars, attack_vars));
    R1 = (R1 & result.keep_mask) | result.value;
    R4 = ai_data;
    R5 = object;
    R6 = ai_state;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_prepareTargetedAttack ── */
PanelFlagResult_panelFlagCheck_8015D80 pick_target_panel(BattleObject *object, AIAttackVars *attack_vars,
                                                         const u32 *alliance_params, const s8 *const *preferred_lists,
                                                         const s8 *const *shared_lists);
E994Result classify_direction(u32 ax, u32 ay, u32 bx, u32 by, u32 alliance);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);
AiAttackStepResult dispatch_attack_step_aiAttack_dispatchAttackHandler_8109804(BattleObject *object, u32 ai,
                                                                               AIAttackVars *attack_vars,
                                                                               u32 *step_extra, u32 entry_object,
                                                                               u32 entry_ai);

enum {
    AI_TARGETED_ATTACK_ACTION = 0x0C /* action state the object enters to attack */
};

/* Prepare a targeted attack for the battle object's AI turn.
 * Counts down the turn counter, picks a target panel, classifies the direction to it,
 * sets the panel params and attack action, then runs the first attack step.
 * If the counter was already zero or there is no target, the AI script ID is cleared. */
TargetedAttackResult prepare_targeted_attack(AIData *ai_data, BattleObject *object, AIState *ai_state,
                                             AIAttackVars *attack_vars, const u32 *panel_params,
                                             const s8 *const *preferred_lists, const s8 *const *shared_lists) {
    u32 object_address = (uintptr_t)object;

    /* Abort if no turns were left. */
    if (ai_state->TurnCounter-- == 0) {
        ai_state->ScriptId = 0;
        return (TargetedAttackResult){0, 0, object_address};
    }

    PanelFlagResult_panelFlagCheck_8015D80 target =
        pick_target_panel(object, attack_vars, panel_params, preferred_lists, shared_lists);

    if (target.resultBits == 0) {
        ai_state->ScriptId = 0;
        return (TargetedAttackResult){target.pickedY, UINT32_MAX, object_address};
    }

    attack_vars->TargetPanelX = target.resultBits;
    attack_vars->TargetPanelY = target.pickedY;

    /* Facing side: alliance, mirrored by the direction flip. */
    u32 facing = object->Alliance ^ object->DirectionFlip;

    /* Remember the panel the object attacks from. */
    u32 panel_x = object->PanelX;
    object->ExtraWord60 = panel_x;
    u32 panel_y = object->PanelY;
    object->ExtraWord64 = panel_y;

    E994Result direction = classify_direction(target.resultBits, target.pickedY, panel_x, panel_y, facing);
    object->ExtraWord68 = direction.code;

    attack_vars->AttackVariant = 1;

    /* The AI state holds a pointer to a per-version table of words. */
    const u32 *version_table = *(const u32 *const *)&ai_state->Unk_0c;
    attack_vars->ScratchVarWord = version_table[ai_data->Version_16];

    PanelParamPair params = get_alliance_dependent_panel_param_args(panel_params, object);
    attack_vars->AiAttackParamWord = params.param;
    attack_vars->PanelParamFlags2 = params.args;

    set_attack_zero(AI_TARGETED_ATTACK_ACTION, object);

    u32 step_extra = params.args;
    u32 ai_state_address = (uintptr_t)ai_state;
    AiAttackStepResult step = dispatch_attack_step_aiAttack_dispatchAttackHandler_8109804(
        object, ai_state_address, attack_vars, &step_extra, object_address, ai_state_address);

    return (TargetedAttackResult){step.step_value, -1, step.object_address};
}

/* ai_prepareTargetedAttack(r4=AI data, r5=battle obj, r6=AI state, r7=attack vars)
 * → outputs r1, r5, r8-r12 */
Next ai_prepareTargetedAttack(void) {
    u32 saved_r6 = R6, saved_r7 = R7;
    TargetedAttackResult result = prepare_targeted_attack(
        G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), G(u32, A_byte_81125E0),
        G(const s8 *const, A_off_8112584), G(const s8 *const, A_off_811259C));
    R1 = (result.value & result.value_mask) | (R1 & ~result.value_mask);
    R5 = result.object;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_811239A ── */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

enum { AFTER_MOVE_ATTACK_ACTION = 10, AFTER_MOVE_EXTRA_DAMAGE = 10 };

/* After a successful move, set up attack 10 against the closest enemy; after a failed one, clear
 * the word the attack would have used. Either way the AI script is reset.
 * left_value receives what the attack start hands back; it is not written after a failed move. */
void prepare_attack_after_move(AIData *aiData, BattleObject *object, AIState *aiState, AIAttackVars *attackVars,
                               u32 *left_value) {
    if (!attackVars->AttackSucceeded) {
        object->ExtraWord6c = 0;
    } else {
        /* Load attack timing and damage for this version. */
        u32 version = aiData->Version_16;
        attackVars->BoostTimerAndStepIndexes = version;
        attackVars->StepTimer = byte_8112266[version];
        attackVars->AttackDuration = byte_811226C[version];
        attackVars->TimerOrCycles = byte_8112272[version];
        attackVars->SubStepIndex = byte_811225A[version];
        attackVars->Damage = byte_8112254[version];
        attackVars->ExtraDamage = AFTER_MOVE_EXTRA_DAMAGE;
        attackVars->PanelChooseWords = &object->ExtraWord6c;

        /* Target the closest object on the opposing side. */
        attackVars->TargetObjectPtr = find_closest_enemy(object->Alliance ^ 1, object).object;
        *left_value = set_object_attack(object, AFTER_MOVE_ATTACK_ACTION, 0).targetClearValue;
    }

    aiState->ScriptId = 0;
}

Next sub_811239A(void) {
    prepare_attack_after_move(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1);
    RETURN_TO_CALLER();
}

/* ── battle_randFilteredPanelXY ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
u32 filter_rebased_panels(u32 count, BattleObject *object, u8 *panels);
HighestHpPanelResult get_highest_hp_panels(BattleObject *object, HighestHpPanelWork *work, const u32 *panelParamTable);
PositiveRngResult step_positive_rng(void);

enum {
    PICKED_PANEL_X_MASK = 7,
    PICKED_PANEL_Y_SHIFT = 4,
    PICKED_LIST_OFFSET = offsetof(HighestHpPanelWork, panels) /* both searches put their panels here */
};

/* The work area of the two searches: a list of panels, or the enemies and the best panels. */
typedef union {
    u8 panels[sizeof(HighestHpPanelWork)];
    HighestHpPanelWork search;
} PanelPickWork;

/* Pick a random panel to attack from: one with an enemy's row in front, else one behind the enemy with the most HP.
 * x is 0 when there is none. */
RandFilteredPanelResult battle_pickRandomFilteredPanel(BattleObject *object) {
    PanelPickWork work;
    RandFilteredPanelResult picked = {0, 0, 0};

    u32 count = get_other_panels_filtered(OBJECT_FLAGS_UNK_24, 0, object, work.panels);
    if (count != 0) {
        count = filter_rebased_panels(count, object, work.panels);
    }
    if (count == 0) {
        HighestHpPanelResult behind = get_highest_hp_panels(object, &work.search, highest_hp_panel_params);
        count = behind.count;
        picked.y = behind.lastCandidateOrY;
        picked.search_value = behind.listEnd;
    }
    if (count != 0) {
        u32 random = step_positive_rng().value;
        u32 panel = work.panels[PICKED_LIST_OFFSET + random % count];
        picked.x = panel & PICKED_PANEL_X_MASK;
        picked.y = panel >> PICKED_PANEL_Y_SHIFT;
        picked.search_value = random / count;
    }
    return picked;
}

Next battle_randFilteredPanelXY(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    RandFilteredPanelResult picked = battle_pickRandomFilteredPanel(G(BattleObject, object));
    R0 = picked.x, R1 = picked.y, R3 = picked.search_value;
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_filterRebasedPanelRefs_8112426 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* A listed panel: y in the high four bits, x in the low three */
enum { REBASED_PANEL_Y_SHIFT = 4, REBASED_PANEL_X_MASK = 7 };
enum { REBASED_LIST_OFFSET = 0x10 }; /* the second list begins this far behind the first */

/* Move every listed panel one column toward the object, and write those where it can stand to a second list. Returns their
 * number. */
u32 filter_rebased_panels(u32 count, BattleObject *object, u8 *panels) {
    u32 direction = front_direction_of(object).facing_multiplier;
    PanelParamPair flags = get_alliance_dependent_panel_param_args(row_target_filters, object);
    u8 *rebased = panels + REBASED_LIST_OFFSET;
    u32 kept = 0;
    for (u32 i = 0; i < count; i++) {
        u32 x = (panels[i] & REBASED_PANEL_X_MASK) - direction;
        u32 y = panels[i] >> REBASED_PANEL_Y_SHIFT;
        u32 checked_index;
        if (test_panel_with_checked_index(x, y, flags.param, flags.args, &checked_index).check.result != 0) {
            rebased[kept++] = x | y << REBASED_PANEL_Y_SHIFT;
        }
    }
    return kept;
}

/* object_filterRebasedPanelRefs_8112426(r0 = count, r5 = battle object, r7 = panel list) -> r0 = panels kept */
Next object_filterRebasedPanelRefs_8112426(void) {
    R0 = filter_rebased_panels(R0, G(BattleObject, R5), G(u8, R7));
    RETURN_TO_CALLER();
}

/* ── battle_getHighestHpPanelCoordsOnParamPanel ── */
u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex);
FrontDirection front_direction_of(BattleObject *obj);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

enum { FIRST_ENEMY_NAME_ID = 1, LAST_ENEMY_NAME_ID = 0xAE, ACTOR_SLOTS_PER_SIDE = 4 };

/* List the panels behind enemies that pass the panel check and tie for the highest HP. */
HighestHpPanelResult get_highest_hp_panels(BattleObject *object, HighestHpPanelWork *work, const u32 *panelParamTable) {
    u8 alliance = object->Alliance;
    u32 enemyCount = collect_enemies_in_name_range(work->enemies, FIRST_ENEMY_NAME_ID, LAST_ENEMY_NAME_ID, alliance);

    /* With no enemies, the other two results are what the enemy search leaves behind. */
    HighestHpPanelResult result = {0, FIRST_ENEMY_NAME_ID, ACTOR_SLOTS_PER_SIDE};
    if (enemyCount == 0) {
        return result;
    }

    u32 direction = front_direction_of(object).facing_multiplier;
    work->panelCount = 0;
    work->highestHp = 0;

    BattleObject **entry = work->enemies;
    for (u32 remaining = enemyCount; remaining != 0; --remaining) {
        BattleObject *candidate = *entry++;
        result.lastCandidateOrY = (uintptr_t)candidate;
        if (candidate == object) {
            continue;
        }

        /* Check the panel one step behind the candidate. */
        u32 x = candidate->PanelX - direction;
        u32 y = candidate->PanelY;
        result.lastCandidateOrY = y;

        PanelParamPair params = get_alliance_dependent_panel_param_args(panelParamTable, object);
        if (check_panel_flags(x, y, params.param, params.args).result == 0) {
            continue;
        }

        /* The original always reads HP from the first object in the list. */
        s32 hp = work->enemies[0]->HP;
        s32 highestHp = work->highestHp;
        if (hp < highestHp) {
            continue;
        }

        if (hp != highestHp) {
            work->highestHp = hp;
            work->panelCount = 0;
        }

        /* Keep all panels tied for the highest HP. */
        u32 index = work->panelCount;
        result.lastCandidateOrY = y << 4;
        work->panelCount = index + 1;
        work->panels[index] = x | (y << 4);
    }

    result.listEnd = (uintptr_t)entry;
    result.count = work->panelCount;
    return result;
}

Next battle_getHighestHpPanelCoordsOnParamPanel(void) {
    u32 savedR4 = R4, object = R5;
    HighestHpPanelResult result =
        get_highest_hp_panels(G(BattleObject, R5), G(HighestHpPanelWork, R7), G(u32, A_byte_81125E0));
    R0 = result.count;
    R1 = result.lastCandidateOrY;
    R3 = result.listEnd;
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_getFrontPanelFlagsByAlliance_81124D4 ── */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_81124D4(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 get_panel_parameters(u32 object, u32 extra);

#define PANEL_MASK_ALLIANCE_ZERO  0x08800000u
#define PANEL_MASK_ALLIANCE_OTHER 0x04800000u

/* Check the panel directly ahead using the object's alliance mask. */
PanelSideMask front_panel_side_mask(BattleObject *object, BattleObject *object_addr) {
    u32 facing = call_object_getFrontDirection_sub_81124D4(object_addr);
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 panel_flags = get_panel_parameters(panel_x + facing, panel_y);

    PanelSideMask result;
    result.mask = object->Alliance == 0 ? PANEL_MASK_ALLIANCE_ZERO : PANEL_MASK_ALLIANCE_OTHER;
    result.value = panel_flags & result.mask;
    return result;
}

Next battle_getFrontPanelFlagsByAlliance_81124D4(void) {
    PanelSideMask result = front_panel_side_mask(G(BattleObject, R5), G(BattleObject, R5));
    R0 = result.value;
    R1 = result.mask;
    RETURN_TO_CALLER();
}

/* ── ai_pickFilteredPanelOrRandom ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
RelativePanelResult pick_random_relative_panel(u32 panel_x, u32 panel_y, u32 set_params, u32 clear_params,
                                               const s8 *offsets, u32 alliance, u32 *last_word);

enum { RANDOM_PANEL_OFFSET_LIST = 5 };

/* Pick the closest free panel in the target's row. When the object cannot stand there, pick a random one around it. x is 0
 * when there is none. */
static AiPanelPosition pick_filtered_panel_or_random(const BattleObject *target, BattleObject *object) {
    u32 facing = object->Alliance ^ object->DirectionFlip;
    u32 row = target->PanelY;
    PanelParamPair flags = get_alliance_dependent_panel_param_args(row_search_filters, object);
    u32 column =
        search_row_for_panel_object_getClosestPanelMatchingRowFiltered(facing, row, flags.param, flags.args, 0, object)
            .search.position;
    if (column == 0) {
        return (AiPanelPosition){0, row};
    }
    u32 checked_index;
    flags = get_alliance_dependent_panel_param_args(row_target_filters, object);
    if (test_panel_with_checked_index(column, row, flags.param, flags.args, &checked_index).check.result != 0) {
        return (AiPanelPosition){column, row};
    }
    RelativePanelResult picked =
        pick_random_relative_panel(column, row, flags.param, flags.args,
                                   PanelOffsetListsPointerTable[RANDOM_PANEL_OFFSET_LIST], facing, &checked_index);
    return (AiPanelPosition){picked.panel_x, picked.panel_y};
}

/* ai_pickFilteredPanelOrRandom(r0 = target, r5 = battle object) -> r0 = x, r1 = y */
Next ai_pickFilteredPanelOrRandom(void) {
    AiPanelPosition panel = pick_filtered_panel_or_random(G(BattleObject, R0), G(BattleObject, R5));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── ai_pickTargetObjectFromRow ── */
RowPickRegs pick_random_row_object_field(u32 row, BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 pick_random_panel_by_alliance(const u32 *alliance_params, const s8 *candidates,
                                                                     BattleObject *obj);

/* Target selection for AI actions: try to pick a panel for the battle object. If a panel of its row passes, its
 * preferred candidate list is tried first, then its shared list, and last the default (first) shared list. Both kinds
 * of list are selected by the object's ExtraVars word. */
PanelFlagResult_panelFlagCheck_8015D80 pick_target_panel(BattleObject *object, AIAttackVars *attack_vars,
                                                         const u32 *alliance_params, const s8 *const *preferred_lists,
                                                         const s8 *const *shared_lists) {
    PanelFlagResult_panelFlagCheck_8015D80 panel = {0};
    RowPickRegs in_row = pick_random_row_object_field(object->PanelY, object);

    if (in_row.column_or_count != 0) {
        panel = pick_random_panel_by_alliance(alliance_params, preferred_lists[object->ExtraWord68], object);
    }
    if (panel.resultBits == 0) {
        panel = pick_random_panel_by_alliance(alliance_params, shared_lists[object->ExtraWord68], object);
    }
    if (panel.resultBits == 0) {
        panel = pick_random_panel_by_alliance(alliance_params, shared_lists[0], object);
    }
    return panel;
}

/* ai_pickTargetObjectFromRow(r5 = battle object, r7 = attack vars) -> r0 = column, r1 = row */
Next ai_pickTargetObjectFromRow(void) {
    PanelFlagResult_panelFlagCheck_8015D80 panel = pick_target_panel(
        G(BattleObject, R5), G(AIAttackVars, R7), row_target_filters, row_target_lists, shared_target_lists);
    R0 = panel.resultBits;
    R1 = panel.pickedY;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelByAlliance ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);

/* Pick a random panel for a battle object, honouring its current alliance.
 *
 * The object's alliance selects the search parameters from alliance_params;
 * the panel flag check then picks among the relative offsets listed in
 * candidates, starting from the object's panel. */
PanelFlagResult_panelFlagCheck_8015D80 pick_random_panel_by_alliance(const u32 *alliance_params, const s8 *candidates,
                                                                     BattleObject *obj) {
    /* The panel square is read before the parameter lookup. */
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;

    PanelParamPair window = get_alliance_dependent_panel_param_args(alliance_params, obj);

    return panel_flag_check(panel_x, panel_y, window.param, window.args, candidates, obj);
}

Next battle_pickRandomPanelByAlliance(void) {
    PanelFlagResult_panelFlagCheck_8015D80 res =
        pick_random_panel_by_alliance(G(u32, A_byte_81125E0), G(s8, R4), G(BattleObject, R5));
    R0 = res.resultBits;
    R1 = (res.pickedY & res.keepMask) | (R1 & ~res.keepMask);
    RETURN_TO_CALLER();
}

/* ── battleObject_tryStartChipAttack_8112600 ── */
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 entry_r4,
                                                                       Struct2035280 *entry_r5, u32 entry_r6,
                                                                       u32 entry_r7);
u32 battle_get_chip_use_frame_counter(void);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
u32 set_attack_zero(u32 attack, BattleObject *object);
void decrement_chip_held_and_clear_chip(BattleObject *object_addr);

enum {
    CHIP_CODE_MASK = 0x1FF,     /* the chip code is the low 9 bits of the selected chip */
    CHIP_USE_MIN_FRAMES = 0x12C /* frame counter value needed before a chip may be used */
};

/* Try to launch the selected chip as an attack of the battle object. */
ChipAttackResult_battleObject_tryStartChipAttack_8112600 try_chip_attack(BattleObject *object,
                                                                         AIAttackVars *attackVars) {
    /* Look up the selected chip that may be used. The lookup only hands its second
     * argument back, and this function has no use for it. */
    ChipSelection_battle_getSelectedChipForUse_800ED90 selection =
        select_chip_for_use(object, 0, (Struct2035280 *)object, 0, (uintptr_t)attackVars);

    if (selection.chips_held == 0) {
        return (ChipAttackResult_battleObject_tryStartChipAttack_8112600){
            .started = 0, .chip_stat_or_min_frames = selection.chip_stat, .hasChip = selection.chips_held};
    }

    u32 chipCode = selection.chip & CHIP_CODE_MASK;

    /* Chips cannot fire until the battle's frame counter reaches the gate. */
    if ((s32)battle_get_chip_use_frame_counter() < CHIP_USE_MIN_FRAMES) {
        return (ChipAttackResult_battleObject_tryStartChipAttack_8112600){
            .started = 0, .chip_stat_or_min_frames = CHIP_USE_MIN_FRAMES, .hasChip = selection.chips_held};
    }

    /* Copy the chip's stats into the attack variables and count its use. */
    ChipParamsResult params = write_chip_params(chipCode, object, attackVars, true);

    /* Enter the attack state named by the chip data. */
    set_attack_zero(params.chipByteB, object);

    /* Consume the held chip. */
    decrement_chip_held_and_clear_chip(object);

    return (ChipAttackResult_battleObject_tryStartChipAttack_8112600){
        .started = 1, .chip_stat_or_min_frames = selection.chip_stat, .hasChip = selection.chips_held};
}

/* battleObject_tryStartChipAttack_8112600(r5, r7, r10) -> r0, r1, r3, r4-r12 */
Next battleObject_tryStartChipAttack_8112600(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    ChipAttackResult_battleObject_tryStartChipAttack_8112600 res =
        try_chip_attack(G(BattleObject, object), G(AIAttackVars, savedR7));
    R0 = res.started, R1 = res.chip_stat_or_min_frames, R3 = res.hasChip;
    R4 = savedR4, R5 = object, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_clearAnimationAndFreeTimer_8112630 ── */
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);

/* Clear a battle object's current animation and release its extra timer slot. */
void battle_clearAnimationAndFreeTimer(BattleObject *object) {
    object->CurAnim = 0;

    if (object->ExtraWord70 != 0) {

        set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(object->ExtraObject70, 0);
        object->ExtraWord70 = 0;
    }
}

/* battle_clearAnimationAndFreeTimer_8112630(r5 = object) */
Next battle_clearAnimationAndFreeTimer_8112630(void) {
    battle_clearAnimationAndFreeTimer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_ensureAuxObject54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);
/* generated wrapper: battle_spawnOwnedObject54 calls its typed function spawn_owned_object54 directly (C values, no guest registers) */
static inline u32 call_battle_spawnOwnedObject54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                                 BattleObject *owner) {
    SpawnOwnedResult result = spawn_owned_object54(arg0, arg1, arg2, arg3, arg4, owner);
    return (u32)(uintptr_t)result.object;
}

/* The owner's ExtraVars, layout as this function uses it: the cached handle of its aux helper. */
typedef struct {
    u8 pad_00[0x10];
    u32 AuxHandle;
} AuxOwnerVars;

/* Spawn arguments used for the aux helper object. */
enum { AUX_SPAWN_KIND = 5, AUX_SPAWN_ID = 0x11504 };

/* Point the object at its idle animation and make sure its aux helper
 * (object 0x11504) exists: the handle is cached in the object, so the
 * helper is spawned only once, owned by this object. The AI data pointer is
 * passed through untouched. */
AIData *battle_ensure_aux_object(BattleObject *object, AIData *ai_data) {
    object->CurAnim = 1;

    AuxOwnerVars *vars = (AuxOwnerVars *)object->ExtraVars;
    if (vars->AuxHandle == 0) {
        vars->AuxHandle = call_battle_spawnOwnedObject54(0, 0, AUX_SPAWN_KIND, 0, AUX_SPAWN_ID, object);
    }
    return ai_data;
}

/* battle_ensureAuxObject54(r5 = battle object) -> r4
 * r4 comes back as it entered; r5/r6/r7 are whatever the spawn call left
 * behind (it preserves r5), which the wrapper already left in place. */
Next battle_ensureAuxObject54(void) {
    AIData *ai_data = G(AIData, R4);
    R4 = (u32)(uintptr_t)battle_ensure_aux_object(G(BattleObject, R5), ai_data);
    RETURN_TO_CALLER();
}

/* ── ai_beginAttackB ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_ai_beginAttackB(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

/* Starting values of the AI attack variables for attack B. */
enum {
    ATTACK_B_ID = 0xB,
    ATTACK_B_VARIANT = 2,
    ATTACK_B_BOOST2 = 0x12,
    ATTACK_B_TIMER_OR_CYCLES = 0x13,
    ATTACK_B_SCRATCH_WORD = 3,
    ATTACK_B_PARAM_WORD = 3
};

/* Set up the AI attack variables for attack B, then put the object into that attack
 * with object_setAttack0, whose results are left for the caller. */
u32 ai_setupAttackBVars(BattleObject *object, AIAttackVars *attackVars) {
    attackVars->AttackVariant = ATTACK_B_VARIANT;
    attackVars->AttackBoost2 = ATTACK_B_BOOST2;
    attackVars->TimerOrCycles = ATTACK_B_TIMER_OR_CYCLES;
    attackVars->ScratchVarWord = ATTACK_B_SCRATCH_WORD;
    attackVars->AiAttackParamWord = ATTACK_B_PARAM_WORD;
    return set_object_attack(object, ATTACK_B_ID, 0).targetClearValue;
}

/* ai_beginAttackB: r5 = object, r7 = attack vars. Outputs r1 from object_setAttack0. */
Next ai_beginAttackB(void) {
    R1 = ai_setupAttackBVars(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}
