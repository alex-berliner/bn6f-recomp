/*
 * battle/enemies/big_hat_ai.c
 * The AI of the virus BigHat.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_sweepAttackDispatch ── */
PanelListRegs sweep_highlight_step(BattleObject *battleObject, AIAttackVars *attackVars, u32 previousAddress);
SweepAttackStepResult run_sweep_attack_step(AIData *ai_data, BattleObject *obj, AIAttackVars *ai);
void exit_attack_state_after_delay(AIAttackVars *attack, bool keep_animation, BattleObject *object);

/* Byte offsets of the sweep attack steps, as stored in AttackStep. */
enum { STEP_HIGHLIGHT_PANELS = 0, STEP_FIRE_AND_RECOVER = 4, STEP_EXIT_AFTER_DELAY_ai_sweepAttackDispatch = 8 };

/* Run the current step of the sweep attack: highlight the panels, then fire and
 * recover, then leave the attack state after a delay.
 * stepValue and panelAddress keep what the step leaves in them. */
static void dispatch_sweep_attack(BattleObject *battleObject, AIAttackVars *attackVars, AIData *aiData, u32 objectValue,
                                  u32 *stepValue, u32 *panelAddress) {
    switch (attackVars->AttackStep) {
    case STEP_HIGHLIGHT_PANELS: {
        PanelListRegs highlight = sweep_highlight_step(battleObject, attackVars, *panelAddress);
        *stepValue = highlight.panel_row;
        *panelAddress = highlight.direction;
        break;
    }
    case STEP_FIRE_AND_RECOVER:
        SweepAttackStepResult step_result = run_sweep_attack_step(aiData, battleObject, attackVars);
        *panelAddress = (uintptr_t)step_result.sprite;
        *stepValue = step_result.step_value;
        break;
    case STEP_EXIT_AFTER_DELAY_ai_sweepAttackDispatch:
        /* the exit step's table entry stays as the step value unless the exit replaces it */
        *stepValue = off_8111230[STEP_EXIT_AFTER_DELAY_ai_sweepAttackDispatch / sizeof(*off_8111230)];
        exit_attack_state_after_delay(attackVars, true, (BattleObject *)(uintptr_t)objectValue);
        break;
    default:
        /* past the end of the step table: out of domain */
        break;
    }
}

/* ai_sweepAttackDispatch(r4 = AI data, r5 = battle object, r7 = AI attack vars) */
Next ai_sweepAttackDispatch(void) {
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    dispatch_sweep_attack(G(BattleObject, R5), G(AIAttackVars, R7), G(AIData, R4), R5, &R1, &R3);
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_sweepPanelHighlightStep ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    SWEEP_COUNTER_TIME = 0x18,                       /* counter time set when the step timer expires */
    SWEEP_STEP_FRAMES = 0xB,                         /* step timer value when re-armed */
    HIGHLIGHT_SKIP_TICK_BIT = 4,                     /* no highlight while this timer bit is set */
    BOOST_COLUMN_MASK = 7,                           /* low bits of the boost byte: base column */
    BOOST_ROW_SHIFT = 4,                             /* high nibble of the boost byte: base row */
    SWEEP_PANEL_LIST_ai_sweepPanelHighlightStep = 1, /* panel-offset list highlighted by the sweep */
    NO_COLLISION_ADDRESS = 0                         /* comes back if no counter time was written */
};

/* Sweep-panel attack AI step.
 * Counts down the step timer. When it reaches zero, the object switches to its
 * next animation and the timer is re-armed. Otherwise, while bit 2 of the timer
 * is clear, the panels are highlighted using the attack's boost bits.
 * The first and third values of the result are what the callers find afterwards;
 * the third starts as the value passed in. */
PanelListRegs sweep_highlight_step(BattleObject *battleObject, AIAttackVars *attackVars, u32 previousAddress) {
    if (--attackVars->StepTimer == 0) {
        /* Time is up: reset the counter, pick the next animation, re-arm. */
        CounterResult counter = set_counter_time(SWEEP_COUNTER_TIME, battleObject, NO_COLLISION_ADDRESS);
        u32 collisionAddress = counter.collision_address;
        if (collisionAddress == NO_COLLISION_ADDRESS) {
            collisionAddress = previousAddress;
        }
        u32 animIndex = battleObject->ExtraByte69;
        battleObject->CurAnim = off_8111288[animIndex];
        attackVars->StepTimer = SWEEP_STEP_FRAMES;
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_START; /* one halfword store over AttackStep */
        attackVars->StepInitialized = 0;
        return (PanelListRegs){A_off_8111288, 0, collisionAddress};
    }

    /* Only highlight on ticks where bit 2 of the timer is clear. */
    if (attackVars->StepTimer & HIGHLIGHT_SKIP_TICK_BIT) {
        return (PanelListRegs){HIGHLIGHT_SKIP_TICK_BIT, 0, previousAddress};
    }

    u32 boost = attackVars->AttackBoost2;
    u32 alliance = battleObject->Alliance;
    u32 directionFlip = battleObject->DirectionFlip;
    return highlight_panels_in_list(boost & BOOST_COLUMN_MASK, boost >> BOOST_ROW_SHIFT,
                                    SWEEP_PANEL_LIST_ai_sweepPanelHighlightStep, alliance ^ directionFlip);
}

/* ai_sweepPanelHighlightStep (0811123C): r5 = battle object, r7 = AI attack vars */
Next ai_sweepPanelHighlightStep(void) {
    PanelListRegs result = sweep_highlight_step(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R1 = result.panel_row;
    R3 = result.direction;
    RETURN_TO_CALLER();
}

/* ── ai_sweepAttackFireAndRecover_811128C ── */
void spawn_front_attack(AIData *aiData, BattleObject *object, AIAttackVars *attackVars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

enum {
    SOUND_EFFECT_ATTACK_START = 0xB2,
    ATTACK_FRAME_EVENT = 0x80,   /* bit of the sprite frame's attributes that ends the attack */
    RECOVERY_CLEARED_FLAG = 0x40 /* object flag cleared when the attack ends */
};

/* AI attack step. While StepInitialized is clear, count down StepTimer; when it
 * reaches zero, spawn the attack in front of the object, play its sound, and set
 * StepInitialized. Then, if the current sprite frame has the event bit set, switch
 * the object to the animation from the lookup table, clear its extra word and an
 * object flag, reload StepTimer from AttackDuration and advance to the next step. */
SweepAttackStepResult run_sweep_attack_step(AIData *ai_data, BattleObject *obj, AIAttackVars *ai) {
    if (ai->StepInitialized == 0) {
        if (--ai->StepTimer == 0) {
            spawn_front_attack(ai_data, obj, ai);
            play_sound_effect(SOUND_EFFECT_ATTACK_START, 0);
            ai->StepInitialized = 1;
        }
    }

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);
    if ((frame.attr_flags & ATTACK_FRAME_EVENT) == 0) {
        return (SweepAttackStepResult){ATTACK_FRAME_EVENT, frame.sprite};
    }

    obj->CurAnim = off_81112D8[obj->ExtraByte69];
    obj->ExtraWord60 = 0;

    u32 cleared = clear_object_flags(RECOVERY_CLEARED_FLAG, obj).collision_data;

    ai->StepTimer = ai->AttackDuration;
    ai->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    return (SweepAttackStepResult){cleared, frame.sprite};
}

u32 attack_step_update(AIData *ai_data_addr, BattleObject *obj, AIAttackVars *ai) {
    return run_sweep_attack_step(ai_data_addr, obj, ai).step_value;
}

/* ai_sweepAttackFireAndRecover_811128C: thin adapter. */
Next ai_sweepAttackFireAndRecover_811128C(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    SweepAttackStepResult result = run_sweep_attack_step(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.step_value;
    R3 = (u32)(uintptr_t)result.sprite;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_sweepSpawnObjectInFront_81112DC ── */
FrontDirection front_direction_of(BattleObject *obj);
BattleObject *spawn_child_attack_sub_80D9CA4(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 damageWord);

enum {
    BOOST_LOW_BITS_MASK = 7, /* part of the attack boost packed below its high nibble */
    SPAWN_AHEAD_PIXELS = 16, /* distance in front of the attacker */
    SPAWN_HEIGHT_PIXELS = 32 /* height above the attacker */
};

/* Pack the AI attack flags into the spawned object's parameters.
 * Bits 0-7: table entry chosen by the AI version; bits 8-15: timer/cycles;
 * bits 16-18: low 3 bits of boost; bits 24-27: high nibble of boost. */
static u32 pack_attack_flags(AIData *aiData, AIAttackVars *attackVars) {
    u32 boost = attackVars->AttackBoost2;
    u32 version = aiData->Version_16;
    u32 tableEntry = byte_8111328[version];
    u32 timer = attackVars->TimerOrCycles;

    return tableEntry | ((boost & BOOST_LOW_BITS_MASK) << 16) | ((boost >> 4) << 24) | (timer << 8);
}

/* Damage in the low halfword, extra damage in the high halfword. */
static u32 pack_damage(AIAttackVars *attackVars) {
    u32 damage = attackVars->Damage;
    u32 extraDamage = attackVars->ExtraDamage;

    return damage | (extraDamage << 16);
}

/* Spawn the attack one step in front of the object and above it
 * (coordinates are 16.16 fixed point). */
void spawn_front_attack(AIData *aiData, BattleObject *object, AIAttackVars *attackVars) {
    u32 flagsWord = pack_attack_flags(aiData, attackVars);
    u32 facing = front_direction_of(object).facing_multiplier;

    u32 x = object->XCoord + ((facing * SPAWN_AHEAD_PIXELS) << 16);
    u32 z = object->ZCoord + (SPAWN_HEIGHT_PIXELS << 16);
    u32 y = object->YCoord;

    spawn_child_attack_sub_80D9CA4(x, y, z, flagsWord, object, pack_damage(attackVars));
}

/* aiAttack_sweepSpawnObjectInFront_81112DC(r4 = AI data, r5 = battle object, r7 = AI attack vars) */
Next aiAttack_sweepSpawnObjectInFront_81112DC(void) {
    u32 saved_r4 = R4, saved_r5 = R5; /* the callees leave these changed */
    spawn_front_attack(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_battlesweepUpdate ── */
u32 set_attack_zero(u32 attack, BattleObject *object);
u32 choose_ai_script(Rec_choose_ai_script_object *object, AIState *aiState);
void begin_anchored_attack(AIData *ai_data, BattleObject *obj, AIAttackVars *attack_vars, AIState *ai_state,
                           const u32 *panel_params, u32 *step_value, u32 *quotient_or_forbidden);
void sweep_attack_init(BattleObject *battleObj, AIData *aiData, AIState *aiState, AIAttackVars *attackVars,
                       u32 *searchSecondValue, u32 *searchFourthValue, u32 *objectAddress);

enum { BATTLESWEEP_ATTACK = 9, BATTLESWEEP_STEP_TIMER = 120 };

/* Selectors of off_81113B8 (AIState.ScriptId, a byte offset; the ROM words, in order: 0x081113c5, 0x081113e1, 0x08111439) */
enum { BATTLESWEEP_CHOOSE = 0, BATTLESWEEP_ANCHORED_ATTACK = 4, BATTLESWEEP_SWEEP = 8 };

/* One frame of this virus's thinking. When the object is armed for the battle sweep, that attack starts, once; otherwise
 * its script runs. `search_value` follows what the script's panel search leaves for the caller. */
static void ai_battlesweep_update(AIData *ai_data, BattleObject *obj, AIState *state, AIAttackVars *vars,
                                  u32 *search_value) {
    u32 step_value = 0, object_address = 0; /* nothing reads what the scripts leave here */

    if (obj->ExtraByte69 != 0 && obj->ExtraByte68 == 0) {
        obj->ExtraByte68 = 1;
        vars->StepTimer = BATTLESWEEP_STEP_TIMER;
        set_attack_zero(BATTLESWEEP_ATTACK, obj);
        return;
    }
    switch (state->ScriptId) {
    case BATTLESWEEP_CHOOSE:
        choose_ai_script((Rec_choose_ai_script_object *)obj, state);
        break;
    case BATTLESWEEP_ANCHORED_ATTACK:
        begin_anchored_attack(ai_data, obj, vars, state, anchored_attack_panels, &step_value, search_value);
        break;
    case BATTLESWEEP_SWEEP:
        sweep_attack_init(obj, ai_data, state, vars, &step_value, search_value, &object_address);
        break;
    default: /* past the handler table */
        break;
    }
}

Next ai_battlesweepUpdate(void) {
    u32 ai_data = R4, object = R5, ai_state = R6;
    ai_battlesweep_update(G(AIData, ai_data), G(BattleObject, object), G(AIState, ai_state), G(AIAttackVars, R7), &R3);
    R4 = ai_data, R5 = object, R6 = ai_state;
    RETURN_TO_CALLER();
}

/* ── battleAiChooseScript ── */

enum {
    AI_COUNTER_LIMIT = 4,
};

/* Choose the AI's next script: normally the default one, but once the object's
 * counter reaches the limit, reset it and switch to the other script.
 * Returns the counter value after the choice. */
u32 choose_ai_script(Rec_choose_ai_script_object *object, AIState *aiState) {
    u32 counter = object->unk_67;

    if (counter >= AI_COUNTER_LIMIT) {
        counter = 0;
        object->unk_67 = counter;
        aiState->ScriptId = AI_SCRIPT_WAIT;
    } else {
        aiState->ScriptId = AI_SCRIPT_ATTACK;
    }
    return counter;
}

/* battleAiChooseScript(r5 = battle object, r6 = AI state) -> r1 = counter */
Next battleAiChooseScript(void) {
    R1 = choose_ai_script(G(Rec_choose_ai_script_object, R5), G(AIState, R6));
    RETURN_TO_CALLER();
}

/* ── ai_beginAnchoredAttack ── */
u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_ai_beginAnchoredAttack(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

bool object_can_move(BattleObject *object);
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);
PanelArmStepResult panel_arm_attack_step(const u32 *panel_params, BattleObject *obj, AIAttackVars *attack_vars,
                                         u32 quotient_or_forbidden);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    ANCHORED_SEARCH_FIELD = oBattleObject_ExtraVars, /* actor field the search tests for a nonzero value */
    ANCHORED_SEARCH_SECOND_OFFSET = 0x6D,            /* second value handed to the actor search */
    ANCHORED_SEARCH_THIRD_OFFSET = 0x72,             /* third value handed to the actor search */
    ANCHORED_ATTACK_DURATION = 0x18,
    ANCHORED_ATTACK_ACTION = 0x0A /* action state that runs the anchored attack */
};

/* Starts the anchored attack for a battle object when it can move and no enemy
 * actor is already anchored (the actor search counts none). Fills the attack
 * variables from the AI data's version tables and picks a panel; if the pick
 * succeeds, the panel is packed into the attack boost and the attack begins.
 * The AI script id is cleared on every path.
 * step_value follows the value of the last step reached (immobile mask, actor
 * sum, panel row or collision data); quotient_or_forbidden is read by the panel
 * pick and updated by it. */
void begin_anchored_attack(AIData *ai_data, BattleObject *obj, AIAttackVars *attack_vars, AIState *ai_state,
                           const u32 *panel_params, u32 *step_value, u32 *quotient_or_forbidden) {
    bool can_move = object_can_move(obj);

    *step_value = OBJECT_IMMOBILE_FLAGS;

    if (can_move) {
        NonzeroParamSum anchored = find_nonzero_params(ANCHORED_SEARCH_FIELD, ANCHORED_SEARCH_SECOND_OFFSET,
                                                       ANCHORED_SEARCH_THIRD_OFFSET, obj);

        *step_value = anchored.sum;
        *quotient_or_forbidden = ACTORS_SEARCHED_PER_SIDE;
        if (anchored.count == 0) {
            u8 version = ai_data->Version_16;
            PanelArmStepResult target;

            attack_vars->AttackDuration = ANCHORED_ATTACK_DURATION;
            attack_vars->Damage = byte_8111374[version];
            attack_vars->ExtraDamage = byte_811137C[version];
            attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_SNAKE_ARM_PART_START;

            target = panel_arm_attack_step(panel_params, obj, attack_vars, *quotient_or_forbidden);
            *step_value = target.panel_y;
            *quotient_or_forbidden = target.quotient_or_forbidden;

            if (target.panel_x != 0) {
                SetFlagResult flagged;

                attack_vars->AttackBoost2 = target.panel_x | (target.panel_y << 4);
                obj->ExtraWord60 = 1;
                flagged = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
                *step_value = (uintptr_t)flagged.collisionData;
                call_object_setAttack0_ai_beginAnchoredAttack(ANCHORED_ATTACK_ACTION, obj);
            }
        }
    }

    ai_state->ScriptId = 0;
}

/* ai_beginAnchoredAttack: r4 = AI data, r5 = battle object,
 * r6 = AI state, r7 = attack variables. */
Next ai_beginAnchoredAttack(void) {
    u32 ai_data = R4, object = R5, ai_state = R6, attack_vars = R7;
    begin_anchored_attack(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7), G(AIState, R6),
                          G(u32, A_byte_8111740), &R1, &R3);
    R4 = ai_data;
    R5 = object;
    R6 = ai_state;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_sweepAttackInit ── */
SweepResult_ai_sweepTargetSelect sweep_target_select(BattleObject *obj, AIAttackVars *ai_vars);
PickedMoveTarget pick_move_target_ai_pickMoveTargetFromClosestEnemy_with_checked_index(BattleObject *battleObject,
                                                                                       u32 *checked_index);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
u32 set_attack_zero(u32 attack, BattleObject *object);
MoveToPanelResult sweep_attack_run_step(BattleObject *object, AIAttackVars *vars);

enum {
    SWEEPS_PER_ENEMY_PICK = 4,                    /* this sweep count aims from the closest enemy */
    SWEEP_ATTACK_ACTION_ai_sweepAttackInit = 0xB, /* attack state queued for the sweep */
    SWEEP_ATTACK_VARIANT_ai_sweepAttackInit = 3,
    SWEEP_ATTACK_BOOST = 0x14,
    SWEEP_TIMER_FRAMES = 0x15,
    FLAGGED_START_SUB_STEP = 3,
    FLAGGED_START_STEP = 3,
    NORMAL_START_STEP = 4
};

/* Start one sweep attack: store the callback and target, load the timing from
 * the AI tables, then run the first attack step. */
static MoveToPanelResult sweep_attack_begin(u32 callback, AIData *aiData, BattleObject *battleObj, AIState *aiState,
                                            AIAttackVars *attackVars) {
    ClosestEnemy enemy;
    u32 enemyAlliance;
    u32 param;

    attackVars->PanelChooseCallback = callback;

    /* Target the closest enemy of the opposing alliance. */
    enemyAlliance = battleObj->Alliance ^ 1;
    enemy = find_closest_enemy(enemyAlliance, battleObj);
    attackVars->TargetObjectPtr = enemy.object;

    /* Attack timing depends on the AI version. */
    attackVars->AttackDuration = byte_811136C[aiData->Version_16];
    attackVars->AttackVariant = SWEEP_ATTACK_VARIANT_ai_sweepAttackInit;
    attackVars->AttackBoost2 = SWEEP_ATTACK_BOOST;
    attackVars->TimerOrCycles = SWEEP_TIMER_FRAMES;

    /* A nonzero flag in the battle object changes the starting sub-step and step. */
    if (battleObj->ExtraByte68 != 0) {
        attackVars->SubStepIndex = FLAGGED_START_SUB_STEP;
        attackVars->AttackStepIndex = FLAGGED_START_STEP;
    } else {
        attackVars->SubStepIndex = 0;
        attackVars->AttackStepIndex = NORMAL_START_STEP;
    }

    param = byte_8111364[aiData->Version_16];
    attackVars->ScratchVarWord = param;
    attackVars->AiAttackParamWord = param;

    set_attack_zero(SWEEP_ATTACK_ACTION_ai_sweepAttackInit, battleObj);

    /* Run the first step, then clear the script so the AI moves on. */
    MoveToPanelResult left = sweep_attack_run_step(battleObj, attackVars);
    aiState->ScriptId = 0;
    return left;
}

/* Advance the sweep counter. On the fourth sweep, pick the target from the
 * closest enemy; otherwise use the target selector. If no target is found,
 * the script ends without starting an attack, and the values the failed search
 * hands back to the caller are stored through the out-parameters. */
void sweep_attack_init(BattleObject *battleObj, AIData *aiData, AIState *aiState, AIAttackVars *attackVars,
                       u32 *searchSecondValue, u32 *searchFourthValue, u32 *objectAddress) {
    MoveToPanelResult left;
    u32 sweepCount = battleObj->ExtraByte67 + 1;
    battleObj->ExtraByte67 = sweepCount;

    if (sweepCount == SWEEPS_PER_ENEMY_PICK) {
        PickedMoveTarget pick =
            pick_move_target_ai_pickMoveTargetFromClosestEnemy_with_checked_index(battleObj, searchFourthValue);
        if (pick.panelX == 0) {
            aiState->ScriptId = 0;
            *searchSecondValue = pick.panelY;
            *objectAddress = (uintptr_t)battleObj;
            return;
        }
        left = sweep_attack_begin(A_ai_pickMoveTargetFromClosestEnemy + 1, aiData, battleObj, aiState, attackVars);
    } else {
        SweepResult_ai_sweepTargetSelect selection;
        selection = sweep_target_select(battleObj, attackVars);
        if (selection.target_x == 0) {
            aiState->ScriptId = 0;
            *searchSecondValue = selection.target_y;
            *searchFourthValue = selection.facing_result;
            return;
        }
        left = sweep_attack_begin(A_ai_sweepTargetSelect + 1, aiData, battleObj, aiState, attackVars);
    }
    *searchSecondValue = left.value;
    *searchFourthValue = left.panelIndexOrAiData;
}

/* ai_sweepAttackInit(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars, r10 = toolkit) */
Next ai_sweepAttackInit(void) {
    sweep_attack_init(G(BattleObject, R5), G(AIData, R4), G(AIState, R6), G(AIAttackVars, R7), &R1, &R3, &R5);
    RETURN_TO_CALLER();
}

/* ── ai_sweepTargetSelect ── */
RandomPanelPick pick_random_panel_facing_adjacent(BattleObject *object, const u32 *panel_param_table);

PanelPick_ai_pickForwardRowPanel pick_forward_row_panel(BattleObject *obj, u32 unchanged_row, AIAttackVars *ai_vars);

TargetPanel_ai_setRandomPanelTarget pick_and_store_panel_target(BattleObject *ai, u32 *rng_shifted, u32 *rng_sign_bit);

u32 face_toward_target_ai_setFacingTowardTarget(u8 *work, u32 target_x, u32 target_y);
typedef struct {
    u32 target_x;
    u32 target_y;
    u32 result;
} call_ai_setFacingTowardTarget_result;
/* generated wrapper: ai_setFacingTowardTarget calls its typed function face_toward_target_ai_setFacingTowardTarget directly (C values, no guest registers) */
static inline call_ai_setFacingTowardTarget_result call_ai_setFacingTowardTarget(u32 target_x, u32 target_y,
                                                                                 BattleObject *work) {
    u32 result = face_toward_target_ai_setFacingTowardTarget((u8 *)(uintptr_t)work, target_x, target_y);
    return (call_ai_setFacingTowardTarget_result){target_x, target_y, result};
}

enum {
    /* Offset of the target row in the battle object, also handed back after facing the target. */
    OFF_FACING_TARGET = 0x66
};

/* Face toward the chosen panel and record the target in the battle object. */
static SweepResult_ai_sweepTargetSelect face_toward_target(BattleObject *obj, u32 column, u32 row) {
    call_ai_setFacingTowardTarget_result facing = call_ai_setFacingTowardTarget(column, row, obj);

    obj->ExtraByte65 = facing.target_x;
    obj->ExtraByte66 = facing.target_y;

    SweepResult_ai_sweepTargetSelect out = {facing.target_x, facing.target_y, OFF_FACING_TARGET, facing.result};
    return out;
}

/* Try the three panel selectors in order. The first one that yields a panel
 * is faced toward and recorded; if none does, the random-panel target is set. */
SweepResult_ai_sweepTargetSelect sweep_target_select(BattleObject *obj, AIAttackVars *ai_vars) {
    RandomPanelPick adjacent = pick_random_panel_facing_adjacent(obj, adjacent_panel_filters);
    if (adjacent.panel_x != 0) {
        return face_toward_target(obj, adjacent.panel_x, adjacent.panel_y);
    }

    PanelPick_ai_pickForwardRowPanel forward = pick_forward_row_panel(obj, adjacent.panel_y, ai_vars);
    if (forward.panel_x != 0) {
        return face_toward_target(obj, forward.panel_x, forward.panel_y);
    }

    u32 rng_shifted = 0;
    u32 rng_sign_bit = 0;
    TargetPanel_ai_setRandomPanelTarget random_panel = pick_and_store_panel_target(obj, &rng_shifted, &rng_sign_bit);
    SweepResult_ai_sweepTargetSelect out = {random_panel.x, random_panel.y, rng_shifted, rng_sign_bit};
    return out;
}

/* ai_sweepTargetSelect: 081114C8 (inputs r5 lr; outputs r0-r3, r4-r7 preserved) */
Next ai_sweepTargetSelect(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SweepResult_ai_sweepTargetSelect r = sweep_target_select(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = r.target_x;
    R1 = r.target_y;
    R3 = r.facing_result;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelFacingAdjacent ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
RandomPanelPick pick_random_panel_from_offset_list(u32 panel_x, u32 panel_y, u32 required_flags, u32 forbidden_flags,
                                                   u32 list_index, u32 direction);

enum {
    ADJACENT_PANEL_OFFSET_LIST = 1, /* which panel offset list the random pick uses */
};

/* battle_pickRandomPanelFacingAdjacent: 081114EE-0811152C, bn6f asm32.s:7518
 * Steps the object's panel one tile in the direction its facing index selects
 * (from a table of signed (dx, dy) pairs), then picks a random panel relative to
 * that spot for the object's alliance. The picked panel is what the pick leaves
 * behind. */
RandomPanelPick pick_random_panel_facing_adjacent(BattleObject *object, const u32 *panel_param_table) {
    /* The facing index selects a (dx, dy) pair; each entry is 2 bytes. */
    u32 facing = object->ExtraByte64;
    u32 step = facing << 1;
    s32 dx = byte_8111524[step];
    s32 dy = byte_8111524[step + 1];

    /* Panel one tile away in the facing direction. */
    u32 panel_x = object->PanelX + dx;
    u32 panel_y = object->PanelY + dy;

    /* Alliance-dependent panel parameters for this object. */
    PanelParamPair params = get_alliance_dependent_panel_param_args(panel_param_table, object);

    /* Random panel near that spot for this object's alliance. */
    return pick_random_panel_from_offset_list(panel_x, panel_y, params.param, params.args, ADJACENT_PANEL_OFFSET_LIST,
                                              object->Alliance);
}

/* Thin adapter: object pointer in, picked panel left by the pick, object pointer
 * and the two caller values kept. */
Next battle_pickRandomPanelFacingAdjacent(void) {
    u32 object_addr = R5, caller_saved_a = R4, caller_saved_b = R6;
    RandomPanelPick pick = pick_random_panel_facing_adjacent(G(BattleObject, object_addr), G(u32, A_byte_8111740));
    R0 = pick.panel_x, R1 = pick.panel_y, R2 = pick.match_count, R3 = pick.check_word, R4 = caller_saved_a;
    R5 = object_addr, R6 = caller_saved_b;
    RETURN_TO_CALLER();
}

/* ── ai_pickForwardRowPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RowPickRegs pick_random_row_object_field(u32 row, BattleObject *object);

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelDraw draw_flagged_panel(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table, BattleObject *enemy_object);

RandomPanelPick pick_random_panel_from_offset_list(u32 panel_x, u32 panel_y, u32 required_flags, u32 forbidden_flags,
                                                   u32 list_index, u32 direction);

/* Panel rows the picker handles. */
enum { ROW_FIRST = 1, ROW_MIDDLE = 2, ROW_LAST = 3 };

/* The column and row that ai_pickForwardRowPanel hands back. */
static PanelPick_ai_pickForwardRowPanel panel_pick(u32 column, u32 row) {
    PanelPick_ai_pickForwardRowPanel pick = {column, row};
    return pick;
}

static u32 panel_x_ai_pickForwardRowPanel(BattleObject *obj_addr) {
    BattleObject *obj = obj_addr;
    return obj->PanelX;
}
static u32 panel_y_ai_pickForwardRowPanel(BattleObject *obj_addr) {
    BattleObject *obj = obj_addr;
    return obj->PanelY;
}
static u32 alliance_of(BattleObject *obj_addr) {
    BattleObject *obj = obj_addr;
    return obj->Alliance;
}

/* Row y + dy, with dy = +1 or -1. */
static u32 offset_y(BattleObject *obj, s32 dy) {
    return panel_y_ai_pickForwardRowPanel(obj) + dy;
}

/* Flag-check parameter tables from the pointer list at off_8111624:
 * table 0 is byte_8111630; table 1 is the word at +4, byte_8111640. */
static const s8 *flag_table_0(void) {
    return forward_row_flag_tables[0];
}
static const s8 *flag_table_1(void) {
    return forward_row_flag_tables[1];
}

/* Check the panel flags at (x, y) with the given table. */
static PanelPick_ai_pickForwardRowPanel check_flags_at(BattleObject *obj, u32 x, u32 y, const s8 *flagTable) {
    PanelParamPair params = get_alliance_dependent_panel_param_args(adjacent_panel_filters, obj);
    PanelDraw check = draw_flagged_panel(x, y, params.param, params.args, flagTable, obj);
    /* the row stays when the check gives no second value */
    return panel_pick(check.panel.resultBits, (check.second_value & check.second_mask) | (y & ~check.second_mask));
}

/* Random panel at (x, y): step 1 and the object's alliance. */
static RandomPanelPick random_panel_at(BattleObject *obj, u32 x, u32 y) {
    PanelParamPair params = get_alliance_dependent_panel_param_args(adjacent_panel_filters, obj);
    return pick_random_panel_from_offset_list(x, y, params.param, params.args, 1, alliance_of(obj));
}

/* The first and last rows have one forward row (dy = +1 or -1). Pick a random
 * panel there if no object is picked in that row; otherwise check this panel's flags. */
static PanelPick_ai_pickForwardRowPanel pick_single_forward_row(BattleObject *obj, s32 dy, AIAttackVars *ai_vars) {
    RowPickRegs occupant = pick_random_row_object_field(offset_y(obj, dy), obj);
    if (occupant.column_or_count == 0) {
        RandomPanelPick found = random_panel_at(obj, panel_x_ai_pickForwardRowPanel(obj), offset_y(obj, dy));
        if (found.panel_x != 0) {
            return panel_pick(found.panel_x, found.panel_y);
        }
    }
    return check_flags_at(obj, panel_x_ai_pickForwardRowPanel(obj), panel_y_ai_pickForwardRowPanel(obj),
                          flag_table_1());
}

/* Random panel at row y + dy. If none is found, check this panel's
 * flags with table 1. */
static PanelPick_ai_pickForwardRowPanel random_at_row_or_flags(BattleObject *obj, s32 dy) {
    RandomPanelPick found = random_panel_at(obj, panel_x_ai_pickForwardRowPanel(obj), offset_y(obj, dy));
    if (found.panel_x == 0) {
        return check_flags_at(obj, panel_x_ai_pickForwardRowPanel(obj), panel_y_ai_pickForwardRowPanel(obj),
                              flag_table_1());
    }
    return panel_pick(found.panel_x, found.panel_y);
}

/* The middle row tries row y - 1 first, then row y + 1, then this panel's flags (table 0). */
static PanelPick_ai_pickForwardRowPanel pick_row_two(BattleObject *obj, AIAttackVars *ai_vars) {
    RowPickRegs minus_row = pick_random_row_object_field(offset_y(obj, -1), obj);
    if (minus_row.column_or_count != 0) {
        return random_at_row_or_flags(obj, +1);
    }

    RowPickRegs plus_row = pick_random_row_object_field(offset_y(obj, +1), obj);
    if (plus_row.column_or_count != 0) {
        return random_at_row_or_flags(obj, -1);
    }

    return check_flags_at(obj, panel_x_ai_pickForwardRowPanel(obj), panel_y_ai_pickForwardRowPanel(obj),
                          flag_table_0());
}

/* Returns the column/row pair that ai_pickForwardRowPanel leaves behind.
 * Off the three rows the column is 0 and the row is the one passed in. */
PanelPick_ai_pickForwardRowPanel pick_forward_row_panel(BattleObject *obj, u32 unchanged_row, AIAttackVars *ai_vars) {
    u32 y = panel_y_ai_pickForwardRowPanel(obj);

    if (y == ROW_FIRST) {
        return pick_single_forward_row(obj, +1, ai_vars);
    }
    if (y == ROW_MIDDLE) {
        return pick_row_two(obj, ai_vars);
    }
    if (y == ROW_LAST) {
        return pick_single_forward_row(obj, -1, ai_vars);
    }

    return panel_pick(0, unchanged_row);
}

/* ai_pickForwardRowPanel (0811152C): r5 = battle object; returns r0, r1.
 * The original pushes and pops r4-r7, so restore them after the calls. */
Next ai_pickForwardRowPanel(void) {
    u32 keepR4 = R4, keepR5 = R5, keepR6 = R6, keepR7 = R7;
    PanelPick_ai_pickForwardRowPanel result = pick_forward_row_panel(G(BattleObject, R5), R1, G(AIAttackVars, R7));
    R0 = result.panel_x;
    R1 = result.panel_y;
    R4 = keepR4, R5 = keepR5, R6 = keepR6, R7 = keepR7;
    RETURN_TO_CALLER();
}

/* ── ai_setRandomPanelTarget ── */
PickedPanel_sub_8015C48 pickRandomPanel(BattleObject *object);
RngStep advance_rng_GetRNG(void);

enum {
    TARGET_VARIANT_COUNT = 4 /* the stored random variant is 0..3 */
};

/* Pick a random target panel for the actor. If one is found, record it in the AI target fields along with a random
 * variant number. Returns the picked panel (X is 0 if none). The RNG work values are those of the last random
 * number; without a panel the first is left untouched. */
TargetPanel_ai_setRandomPanelTarget pick_and_store_panel_target(BattleObject *ai, u32 *rng_shifted, u32 *rng_sign_bit) {
    PickedPanel_sub_8015C48 picked = pickRandomPanel(ai);
    TargetPanel_ai_setRandomPanelTarget panel = {picked.x, picked.y};

    *rng_sign_bit = picked.third_left;
    if (panel.x != 0) {
        ai->ExtraByte65 = panel.x;
        ai->ExtraByte66 = panel.y;

        RngStep roll = advance_rng_GetRNG();
        ai->ExtraByte64 = roll.result & (TARGET_VARIANT_COUNT - 1);
        *rng_shifted = roll.shifted;
        *rng_sign_bit = roll.signBit;
    }
    return panel;
}

/* ai_setRandomPanelTarget(r5 = AI data) -> r0 = panel X (0 if none), r1 = panel Y;
 * r2/r3 are left as the last callee set them. */
Next ai_setRandomPanelTarget(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* the panel picker may overwrite these */
    TargetPanel_ai_setRandomPanelTarget panel = pick_and_store_panel_target(G(BattleObject, R5), &R2, &R3);
    R0 = panel.x;
    R1 = panel.y;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_pickMoveTargetFromClosestEnemy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_ai_pickMoveTargetFromClosestEnemy(u32 panel_x, u32 panel_y,
                                                                              ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_ai_pickMoveTargetFromClosestEnemy;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_pickMoveTargetFromClosestEnemy
call_GetAllianceDependentPanelParamArgs_ai_pickMoveTargetFromClosestEnemy(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_pickMoveTargetFromClosestEnemy){result.param,
                                                                                              result.args};
}

call_ai_pickRandomOffRowPanelFromOffsets_result pick_off_row_panel_from_list(u32 arg0, u32 arg1, u32 arg2, u32 arg3,
                                                                             u32 listIndex, BattleObject *object,
                                                                             u32 arg6);
typedef struct {
    u32 panelX;
    u32 panelY;
} call_ai_pickRandomOffRowPanelForIndex_8111750_result;
/* generated wrapper: ai_pickRandomOffRowPanelForIndex_8111750 calls its typed function pick_off_row_panel_from_list directly (C values, no guest registers) */
static inline call_ai_pickRandomOffRowPanelForIndex_8111750_result call_ai_pickRandomOffRowPanelForIndex_8111750(
    u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 listIndex, u32 object, u32 arg6) {
    call_ai_pickRandomOffRowPanelFromOffsets_result result =
        pick_off_row_panel_from_list(arg0, arg1, arg2, arg3, listIndex, G(BattleObject, object), arg6);
    return (call_ai_pickRandomOffRowPanelForIndex_8111750_result){result.r0, result.r1};
}

RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_ai_pickMoveTargetFromClosestEnemy(void) {
    return advance_rng_GetRNG().result;
}

RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

enum {
    FIRST_PANEL_COLUMN = 1,                                    /* column of alliance 0's back row of panels */
    BACK_COLUMN_SPACING_ai_pickMoveTargetFromClosestEnemy = 5, /* columns between the two sides' back panels */
    MIDDLE_PANEL_ROW = 2,
    MOVE_OFFSET_LIST_INDEX = 0xF, /* panel offset list used for this move */
    RANDOM_CHOICE_MASK = 3        /* random value 0..3 kept with the target */
};

/* The chosen panel (panelX is 0 if none was found) and the result of releasing the reservation. */

/* Reserve the unit's panel, find the closest enemy, pick a random off-row panel for the
 * move, and store the chosen panel and a random value in the unit.
 * checked_index is set from the last remove_panel_reserve call. */
PickedMoveTarget pick_move_target_ai_pickMoveTargetFromClosestEnemy_with_checked_index(BattleObject *battleObject,
                                                                                       u32 *checked_index) {
    PickedMoveTarget target;

    /* Reserve the panel the unit stands on while the target is chosen. */
    call_object_reservePanel_ai_pickMoveTargetFromClosestEnemy(battleObject->PanelX, battleObject->PanelY,
                                                               (ObjectHeader *)battleObject);

    /* Search from the opposite alliance for the closest enemy object. */
    u32 enemyAlliance = battleObject->Alliance ^ 1;
    ClosestEnemy closestEnemy = find_closest_enemy(enemyAlliance, battleObject);

    /* The search starts from the middle of the unit's own back column; the panel table is passed too. */
    u32 backColumn =
        battleObject->Alliance * BACK_COLUMN_SPACING_ai_pickMoveTargetFromClosestEnemy + FIRST_PANEL_COLUMN;
    call_GetAllianceDependentPanelParamArgs_result_ai_pickMoveTargetFromClosestEnemy panel =
        call_GetAllianceDependentPanelParamArgs_ai_pickMoveTargetFromClosestEnemy(A_byte_8111740, battleObject);
    u32 alliance = battleObject->Alliance;

    /* Choose a random off-row panel. The closest enemy is the object for this call. */
    call_ai_pickRandomOffRowPanelForIndex_8111750_result pick =
        call_ai_pickRandomOffRowPanelForIndex_8111750(backColumn, MIDDLE_PANEL_ROW, panel.param, panel.args,
                                                      MOVE_OFFSET_LIST_INDEX, (uintptr_t)closestEnemy.object, alliance);

    /* If a panel was found, record it and a random value in the unit. */
    if (pick.panelX != 0) {
        battleObject->ExtraByte65 = pick.panelX;
        battleObject->ExtraByte66 = pick.panelY;
        u32 randomChoice = call_GetRNG_ai_pickMoveTargetFromClosestEnemy() & RANDOM_CHOICE_MASK;
        battleObject->ExtraByte64 = randomChoice;
    }

    /* Release the reservation on the unit's own panel. */
    RemovePanelReserveOutcome reserve_outcome =
        release_panel_reservation(battleObject->PanelX, battleObject->PanelY, (uintptr_t)battleObject);
    *checked_index = reserve_outcome.checkedIndex;
    target.release = reserve_outcome.result;

    target.panelX = pick.panelX;
    target.panelY = pick.panelY;
    return target;
}

/* The same for callers that do not need checked_index. */
PickedMoveTarget pick_move_target_ai_pickMoveTargetFromClosestEnemy(BattleObject *battleObject) {
    u32 checked_index = 0;
    return pick_move_target_ai_pickMoveTargetFromClosestEnemy_with_checked_index(battleObject, &checked_index);
}

Next ai_pickMoveTargetFromClosestEnemy(void) {
    BattleObject *battleObject = G(BattleObject, R5);
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    PickedMoveTarget target = pick_move_target_ai_pickMoveTargetFromClosestEnemy_with_checked_index(battleObject, &R3);
    R0 = target.panelX, R1 = target.panelY, R2 = target.release.reserve_flag_or_lookup_address;
    R4 = savedR4, R5 = (u32)(uintptr_t)battleObject, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchPanelArmAttackStep_81116D2 ── */
u32 object_read_flags(BattleObject *object);
PanelPick_sub_8015C94 pick_random_panel_arm_attack_cycle(const u32 *panel_params, BattleObject *obj,
                                                         AIAttackVars *attack_vars);
PanelPos_ai_resetAttackTimerAheadPanel reset_attack_timer_ahead_panel(BattleObject *object_addr, BattleObject *object,
                                                                      AIAttackVars *attackVars);

enum {
    /* object flag bits that force the random panel pick */
    FORCE_RANDOM_PICK_FLAGS = 0xA000,
    /* byte offsets of the attack-cycle steps in the handler table */
    STEP_RESET_TIMER = 0,
    STEP_PICK_PANEL = 4
};

/* Attack-cycle step for one object. If the object's flags force it, pick a
 * random panel-arm attack cycle. Otherwise the object's attack-cycle index
 * selects between resetting the attack timer ahead panel and that same pick. */
PanelArmStepResult panel_arm_attack_step(const u32 *panel_params, BattleObject *obj, AIAttackVars *attack_vars,
                                         u32 quotient_or_forbidden) {
    PanelArmStepResult result = {0, 0, quotient_or_forbidden};
    u32 step = STEP_PICK_PANEL;

    if ((object_read_flags(obj) & FORCE_RANDOM_PICK_FLAGS) == 0) {
        step = obj->ExtraByte69 << 2;
    }

    switch (step) {
    case STEP_RESET_TIMER: {
        PanelPos_ai_resetAttackTimerAheadPanel target = reset_attack_timer_ahead_panel(obj, obj, attack_vars);
        result.panel_x = target.x;
        result.panel_y = target.y;
        break;
    }
    case STEP_PICK_PANEL: {
        PanelPick_sub_8015C94 pick = pick_random_panel_arm_attack_cycle(panel_params, obj, attack_vars);
        result.panel_x = pick.panel_x;
        result.panel_y = pick.panel_y;
        result.quotient_or_forbidden = pick.quotient_or_forbidden;
        break;
    }
    default:
        break; /* an index past the two-entry table does not occur */
    }
    return result;
}

/* ai_dispatchPanelArmAttackStep_81116D2(r5 = object, r7 = attack vars) -> r0 = panel x, r1 = panel y, r3 */
Next ai_dispatchPanelArmAttackStep_81116D2(void) {
    PanelArmStepResult result =
        panel_arm_attack_step(G(u32, A_byte_8111740), G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R0 = result.panel_x;
    R1 = result.panel_y;
    R3 = result.quotient_or_forbidden;
    RETURN_TO_CALLER();
}

/* ── ai_resetAttackTimerAheadPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_resetAttackTimerAheadPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Number of panels ahead of the object that are targeted */
#define PANELS_AHEAD 3

/* Find the panel three spaces in front of the object (same row), and clear the
 * attack timer if that panel's X coordinate is not zero.
 * object_addr is the object's guest address, which the getFrontDirection call needs. */
PanelPos_ai_resetAttackTimerAheadPanel reset_attack_timer_ahead_panel(BattleObject *object_addr, BattleObject *object,
                                                                      AIAttackVars *attackVars) {
    u32 facing_multiplier = call_object_getFrontDirection_ai_resetAttackTimerAheadPanel(object_addr);
    PanelPos_ai_resetAttackTimerAheadPanel target;

    target.x = object->PanelX + PANELS_AHEAD * facing_multiplier;
    target.y = object->PanelY;

    if (target.x != 0) {
        attackVars->TimerOrCycles = 0;
    }

    return target;
}

/* ai_resetAttackTimerAheadPanel(r5 = battle object, r7 = attack vars)
 * -> r0 = target panel X, r1 = target panel Y */
Next ai_resetAttackTimerAheadPanel(void) {
    PanelPos_ai_resetAttackTimerAheadPanel target =
        reset_attack_timer_ahead_panel(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = target.x;
    R1 = target.y;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelArmAttackCycle_8111726 ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* Pick a random panel other than the current one, using the panel masks for the
 * object's alliance. If the pick succeeds, set the AI's panel arm attack cycle.
 * Returns the pick, with seed_or_required replaced by 1 when the cycle was set
 * and flag_value saying whether it was. */
PanelPick_sub_8015C94 pick_random_panel_arm_attack_cycle(const u32 *panel_params, BattleObject *obj,
                                                         AIAttackVars *attack_vars) {
    PanelParamPair masks = get_alliance_dependent_panel_param_args(panel_params, obj);
    PanelPick_sub_8015C94 pick = pick_random_other_panel_sub_8015C94(masks.param, masks.args, obj);

    pick.flag_value = pick.panel_x;
    if (pick.panel_x != 0) {
        attack_vars->TimerOrCycles = 1;
        pick.seed_or_required = 1;
        pick.flag_value = 1;
    }
    return pick;
}

/* ai_pickRandomPanelArmAttackCycle_8111726(r5 = battle object, r7 = AI attack vars) -> r0, r1, r3 from the panel pick */
Next ai_pickRandomPanelArmAttackCycle_8111726(void) {
    PanelPick_sub_8015C94 pick =
        pick_random_panel_arm_attack_cycle(G(u32, A_byte_8111740), G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    R3 = pick.quotient_or_forbidden;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomOffRowPanelForIndex_8111750 ── */
u32 ai_pickRandomOffRowPanelFromOffsets_impl(u32 baseX, u32 baseY, u32 param2, u32 param3, u32 offsets,
                                             BattleObject *obj, u32 allianceObj, u32 *outY);

/* Pick a random off-row panel using the offset list selected by listIndex
 * from PanelOffsetListsPointerTable. The other arguments go straight through
 * to the picker, and the column and row it picks are returned. */
call_ai_pickRandomOffRowPanelFromOffsets_result pick_off_row_panel_from_list(u32 baseColumn, u32 baseRow,
                                                                             u32 requiredFlags, u32 forbiddenFlags,
                                                                             u32 listIndex, BattleObject *object,
                                                                             u32 allianceObj) {
    u32 offsetList = (uintptr_t)PanelOffsetListsPointerTable[listIndex];
    u32 row = baseRow;
    /* the callers hand the attacking object over as a plain address */
    u32 column = ai_pickRandomOffRowPanelFromOffsets_impl(baseColumn, baseRow, requiredFlags, forbiddenFlags,
                                                          offsetList, object, allianceObj, &row);

    return (call_ai_pickRandomOffRowPanelFromOffsets_result){column, row};
}

/* ai_pickRandomOffRowPanelForIndex_8111750(r0-r3, r4 = offset list index, r5, r6) -> r0, r1 */
Next ai_pickRandomOffRowPanelForIndex_8111750(void) {
    u32 listIndex = R4;
    call_ai_pickRandomOffRowPanelFromOffsets_result panel =
        pick_off_row_panel_from_list(R0, R1, R2, R3, listIndex, G(BattleObject, R5), R6);
    R0 = panel.r0;
    R1 = panel.r1;
    R4 = listIndex; /* r4 is preserved across this function */
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomOffRowPanelFromOffsets ── */
PanelPick_battle_pickRandomPanelFromOffsetList pick_random_panel_battle_pickRandomPanelFromOffsetList(
    u32 originX, u32 originY, u32 requiredFlags, u32 forbiddenFlags, u32 offsetList,
    Rec_pick_random_panel_object *object, u32 alliance);

/* The same pick as battle_pickRandomPanelFromOffsetList: the original has the routine twice.
 * Returns the column and stores the row; without a candidate the column is 0. */
u32 ai_pickRandomOffRowPanelFromOffsets_impl(u32 baseX, u32 baseY, u32 requiredFlags, u32 forbiddenFlags, u32 offsets,
                                             BattleObject *obj, u32 alliance, u32 *outY) {
    PanelPick_battle_pickRandomPanelFromOffsetList pick = pick_random_panel_battle_pickRandomPanelFromOffsetList(
        baseX, baseY, requiredFlags, forbiddenFlags, offsets, (Rec_pick_random_panel_object *)obj, alliance);
    *outY = pick.y;
    return pick.x;
}

/* r0 = base X, r1 = base Y, r2/r3 = panel flags, r4 = offset list,
 * r5 = object, r6 = alliance -> r0 = X, r1 = Y */
Next ai_pickRandomOffRowPanelFromOffsets(void) {
    u32 y;
    R0 = ai_pickRandomOffRowPanelFromOffsets_impl(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, &y);
    R1 = y;
    RETURN_TO_CALLER();
}

/* ── ai_setFacingTowardTarget ── */
enum { AI_FACING_UP = 0, AI_FACING_RIGHT = 1, AI_FACING_DOWN = 2, AI_FACING_LEFT = 3 };

enum { AI_WORK_FACING = 0x64, AI_WORK_TILE_X = 0x65, AI_WORK_TILE_Y = 0x66 };

/* Prefer horizontal facing. Keep the current facing on the same tile. */
u32 face_toward_target_ai_setFacingTowardTarget(u8 *work, u32 target_x, u32 target_y) {
    u32 tile_y = work[AI_WORK_TILE_Y];
    u32 dx = target_x - work[AI_WORK_TILE_X];
    u32 dy = target_y - tile_y;

    if (dx == 0) {
        if (dy == 0) {
            return tile_y;
        }

        if (dy == 1) {
            work[AI_WORK_FACING] = AI_FACING_DOWN;
        } else {
            work[AI_WORK_FACING] = AI_FACING_UP;
        }
    } else if (dx == 1) {
        work[AI_WORK_FACING] = AI_FACING_RIGHT;
    } else {
        work[AI_WORK_FACING] = AI_FACING_LEFT;
    }

    return tile_y;
}

Next ai_setFacingTowardTarget(void) {
    R3 = face_toward_target_ai_setFacingTowardTarget(G(u8, R5), R0, R1);
    RETURN_TO_CALLER();
}

/* ── battle_initRngPanelState ── */
RngStep advance_rng_GetRNG(void);

enum { PANEL_ROLL_MASK = 3 };

typedef struct {
    u32 clearedValue;
    u32 lastClearedOffset;
    u32 savedPanelYOffset;
    u32 rngSignBit;
    u32 rngSum;
} RngPanelInitResult;

/* Pick a random panel value and snapshot the object's starting position. */
static RngPanelInitResult init_rng_panel_state(BattleObject *object, u32 *extraVars) {
    *extraVars = 0;

    RngStep rng = advance_rng_GetRNG();
    object->ExtraByte64 = rng.result & PANEL_ROLL_MASK;

    /* Read both coordinates before saving the panel position. */
    u8 panelX = object->PanelX;
    u8 panelY = object->PanelY;
    object->ExtraByte65 = panelX;
    object->ExtraByte66 = panelY;

    /* Clear the remaining per-panel state. */
    object->ExtraByte67 = 0;
    object->ExtraByte68 = 0;
    object->ExtraByte69 = 0;

    return (RngPanelInitResult){.clearedValue = 0,
                                .lastClearedOffset = __builtin_offsetof(BattleObject, ExtraByte69),
                                .savedPanelYOffset = __builtin_offsetof(BattleObject, ExtraByte66),
                                .rngSignBit = rng.signBit,
                                .rngSum = rng.sum};
}

/* battle_initRngPanelState(r5 = panel object) */
Next battle_initRngPanelState(void) {
    RngPanelInitResult result = init_rng_panel_state(G(BattleObject, R5), G(u32, R5 + oBattleObject_ExtraVars));
    R0 = result.clearedValue;
    R1 = result.lastClearedOffset;
    R2 = result.savedPanelYOffset;
    R3 = result.rngSignBit;
    SET_FLAGS_ADD(result.rngSum, 1);
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── object_startFlinchState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleObject *spawn_child_object_sub_80BCB12(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

FlagUpdate clear_object_flags2(u32 clearMask, BattleObject *object);
/* generated wrapper: object_clearFlag2 calls its typed function clear_object_flags2 directly (C values, no guest registers) */
static inline void call_object_clearFlag2(u32 clearMask, BattleObject *object) {
    clear_object_flags2(clearMask, object);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_object_startFlinchState(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_startFlinchState(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_object_startFlinchState(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_object_startFlinchState(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);
/* generated wrapper: object_exitAttackState_801171C calls its typed function exit_attack_state_object_exitAttackState_801171C directly (C values, no guest registers) */
static inline void call_object_exitAttackState_801171C_object_startFlinchState(BattleObject *object) {
    exit_attack_state_object_exitAttackState_801171C(object);
}

/* Constants from object_startFlinchState. */
enum {
    FLINCH_HIT_FLAGS_MASK = 0xA00,   /* collision hit flags that can trigger a flinch */
    FLINCH_CLEAR_FLAGS = 0x501040,   /* flag bits cleared when the flinch starts */
    FLINCH_CLEAR_FLAG2_MASK = 0xC,   /* ObjectFlags2 bits cleared when the flinch starts */
    FLINCH_HIT_MODIFIER_MASK = 0x14, /* HitModifierFinal bits that pick the flinch variant */
    FLINCH_ANIM = 3,                 /* CurAnim value for the flinch animation */
    FLINCH_STARTED_RESULT = 0x69     /* second result once a flinch has started */
};
#define FLINCH_OBJECT_FLAG_GATE 0x80000000u /* ObjectFlags1 bit that blocks a flinch */

/* Start a flinch on an object if it is hit and not already locked.
 * The collision value passed in comes back unchanged when the object has no HP;
 * every other path replaces it with the value that path last examined. */
FlinchResult start_flinch_state(u32 collision_value, u32 spawn_z, u32 spawn_params, BattleObject *obj) {
    FlinchResult res;
    CollisionData *collision;
    u32 object_flags, hit_flags, hit_modifier, variant;
    u8 flinch_lock, future_x, future_y;

    res.next_collision_accumulator = collision_value;
    res.object = (uintptr_t)obj;

    /* Dead or zero-HP objects do nothing. */
    if (obj->HP == 0) {
        return res;
    }

    /* Objects with the gate flag set do nothing. */
    collision = obj->CollisionDataPtr;
    object_flags = collision->ObjectFlags1;
    if (object_flags & FLINCH_OBJECT_FLAG_GATE) {
        res.next_collision_accumulator = FLINCH_OBJECT_FLAG_GATE;
        return res;
    }

    /* Only hits with a flinch-capable hit flag start a flinch. */
    collision = obj->CollisionDataPtr;
    hit_flags = collision->FlagsFromCollision;
    res.next_collision_accumulator = hit_flags;
    if (hit_flags == 0) {
        return res;
    }
    if ((hit_flags & FLINCH_HIT_FLAGS_MASK) == 0) {
        return res;
    }

    /* Already in a flinch lock. */
    flinch_lock = obj->ExtraByte69;
    if (flinch_lock != 0) {
        res.next_collision_accumulator = flinch_lock;
        return res;
    }

    /* Pick the flinch variant from the final hit modifier and spawn its child object. */
    hit_modifier = collision->HitModifierFinal;
    variant = (hit_modifier & FLINCH_HIT_MODIFIER_MASK) != 0 ? 1 : 0;
    spawn_child_object_sub_80BCB12(variant, 0, spawn_z, spawn_params, obj);

    /* Reset per-object state. */
    obj->ExtraWord60 = 0;
    call_object_clearFlag2(FLINCH_CLEAR_FLAG2_MASK, obj);
    obj->AIType = 0;

    /* Snap the current panel to the future panel and release its reservation. */
    future_x = obj->FuturePanelX;
    future_y = obj->FuturePanelY;
    obj->PanelX = future_x;
    obj->PanelY = future_y;
    call_object_removePanelReserve_object_startFlinchState(future_x, future_y, (uintptr_t)obj);

    /* Recompute position and collision from the panels. */
    call_object_setCoordinatesFromPanels_object_startFlinchState(obj);
    call_object_updateCollisionPanels_object_startFlinchState(obj);
    call_object_clearFlag_object_startFlinchState(FLINCH_CLEAR_FLAGS, obj);
    call_object_exitAttackState_801171C_object_startFlinchState(obj);

    /* If a pending state action is set, clear it and adopt the current action instead. */
    if (obj->PendingStateAction != 0) {
        obj->PendingStateAction = 0;
        if (obj->PendingStateAction == 0) {
            obj->PendingStateAction = obj->CurStateActionPhaseAndPhaseInitialized;
        }
    }

    /* Play the flinch animation and lock further flinches. */
    obj->CurAnim = FLINCH_ANIM;
    obj->ExtraByte69 = 1;

    res.next_collision_accumulator = FLINCH_STARTED_RESULT;
    return res;
}

/* object_startFlinchState: r1 (unused on entry) r3 r4 r5 r6 r7 -> r1 r5 */
Next object_startFlinchState(void) {
    u32 object = R5;
    FlinchResult res = start_flinch_state(R1, R3, R4, G(BattleObject, object));
    R1 = res.next_collision_accumulator;
    R5 = object;
    RETURN_TO_CALLER();
}
