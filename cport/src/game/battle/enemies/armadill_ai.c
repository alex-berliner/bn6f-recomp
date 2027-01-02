/*
 * battle/enemies/armadill_ai.c
 * The AI of the virus Armadill.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_attackStepDispatch_81151A0 ── */
/* AI attack step dispatcher: the attack vars' AttackStep byte selects one of six
 * attack-step handlers (charge attack, lunge, move step, throw, hop, end of the
 * attack animation). The byte is used unscaled as the offset into the handler
 * table. */

enum {
    ATTACK_STEP_CHARGE_ai_attackStepDispatch_81151A0 = 0x0,
    ATTACK_STEP_LUNGE = 0x4,
    ATTACK_STEP_MOVE = 0x8,
    ATTACK_STEP_THROW = 0xC,
    ATTACK_STEP_HOP = 0x10,
    ATTACK_STEP_END_ANIMATION = 0x14
};

PanelListRegs charge_attack_init_and_step(BattleObject *object, AIAttackVars *attack);
PanelListRegs ai_attack_step_ai_attackLungeStep_811523C(const u32 *incomingSide, BattleObject *object,
                                                        AIAttackVars *attackVars);
PanelListRegs run_move_step(BattleObject *obj, AIAttackVars *vars);
u32 throw_object_step(BattleObject *object, AIAttackVars *attackVars);
hopStepUpdate_result hopStepUpdate(BattleObject *obj, AIAttackVars *aiVars);
ExitAttackResult update_attack_animation(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 anim_result_in,
                                         u32 *frame_param_out);

/* Run the current attack step. stepValue receives what the step hands back to
 * the caller (the handler's table entry unless the step replaces it);
 * objectValue changes only when the hop step replaces it. */
static void run_ai_attack_step(BattleObject *object, u32 context, AIAttackVars *attackVars, const u32 *incomingSide,
                               u32 *stepValue, u32 *objectValue) {
    u32 stepOffset = attackVars->AttackStep;

    *stepValue = off_81151B4[stepOffset / sizeof(*off_81151B4)];

    switch (stepOffset) {
    case ATTACK_STEP_CHARGE_ai_attackStepDispatch_81151A0:
        *stepValue = charge_attack_init_and_step(object, attackVars).panel_row;
        break;
    case ATTACK_STEP_LUNGE:
        *stepValue = ai_attack_step_ai_attackLungeStep_811523C(incomingSide, object, attackVars).panel_row;
        break;
    case ATTACK_STEP_MOVE:
        *stepValue = run_move_step(object, attackVars).panel_row;
        break;
    case ATTACK_STEP_THROW:
        *stepValue = throw_object_step(object, attackVars);
        break;
    case ATTACK_STEP_HOP: {
        hopStepUpdate_result hop = hopStepUpdate(object, attackVars);
        *stepValue = hop.step_value;
        *objectValue = hop.object_address;
        break;
    }
    case ATTACK_STEP_END_ANIMATION: {
        u32 frameParam = *incomingSide;
        *stepValue = update_attack_animation(object, attackVars, *stepValue, &frameParam).ai_or_collision_data;
        break;
    }
    default:
        /* past the end of the handler table: not a valid step */
        break;
    }
}

Next ai_attackStepDispatch_81151A0(void) {
    u32 kept_r4 = R4;
    u32 object = R5;
    run_ai_attack_step(G(BattleObject, object), R6, G(AIAttackVars, R7), &R3, &R1, &object);
    R5 = object;
    R4 = kept_r4;
    RETURN_TO_CALLER();
}

/* ── ai_chargeAttackInitAndStep ── */
PanelListRegs continue_move_step(BattleObject *obj, AIAttackVars *vars, u32 cut_value, u32 panel_side);
bool object_can_move(BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 get_battle_mode(void);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
PanelListRegs advance_attack_step_ai_attackStepHighlightFrontPanel_8115492(BattleObject *object, AIAttackVars *aiVars,
                                                                           u32 incomingSide);

enum {
    CHARGE_COLLISION_MODIFIER = 3, /* the collision data of the charge */
    CHARGE_COLLISION_SELF = 0x35,
    CHARGE_COLLISION_TARGET = 2,
    CHARGE_COUNTER_TIME_ai_chargeAttackInitAndStep = 0x10,
    BATTLE_MODE_WITHOUT_COUNTER_ai_chargeAttackInitAndStep = 6
};

/* One frame of an attack that charges forward: the first call sets it up, the others move on. Returns what the last call
 * leaves for the caller. */
PanelListRegs charge_attack_init_and_step(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized != 0) {
        return continue_move_step(object, attack, 0, 0);
    }
    attack->StepInitialized = 1;
    if (!object_can_move(object)) {
        ExitAttackResult exit = exit_attack_state_object_exitAttackState(object);
        return (PanelListRegs){.panel_row = exit.ai_or_collision_data, .direction = exit.ai_data};
    }
    refresh_collision_data(object, CHARGE_COLLISION_MODIFIER, CHARGE_COLLISION_SELF, CHARGE_COLLISION_TARGET);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
    if (get_battle_mode() != BATTLE_MODE_WITHOUT_COUNTER_ai_chargeAttackInitAndStep) {
        set_counter_time(CHARGE_COUNTER_TIME_ai_chargeAttackInitAndStep, object, 0);
    }
    attack->AiAttackParamWord = off_8115234[attack->AttackBoost2];
    object->CurAnim = CUR_ANIM_SETTLE;
    attack->StepTimer = AI_ATTACK_STEP_TIMER_SNAKE_ARM_PART_START;
    attack->TimerOrCycles = 1;
    attack->SubStepIndex = 1;
    attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    return advance_attack_step_ai_attackStepHighlightFrontPanel_8115492(object, attack, 0);
}

Next ai_chargeAttackInitAndStep(void) {
    PanelListRegs highlight = charge_attack_init_and_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = highlight.panel_row;
    R3 = highlight.direction;
    RETURN_TO_CALLER();
}

/* ── ai_attackLungeStep_811523C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_811523C(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline u32 call_object_reservePanel(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    return reserve_panel(panel_x, panel_y, object).panel_flags_or_reserver;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

AttackVarsTickResult ai_attackVarsTimerTick16_tick(u32 effect_result, BattleObject *actor, AIAttackVars *vars);
PanelListRegs advance_attack_step_ai_attackStepHighlightFrontPanel_8115492(BattleObject *object, AIAttackVars *aiVars,
                                                                           u32 incomingSide);

/* Sound played when the object lunges at its target (0x88 + 0xFF in the original). */
#define SFX_PANEL_LUNGE 0x187u

/* One step of the lunge attack. Tick the step timer; while it still counts down
 * nothing else happens. Once it expires, give the object an X velocity of its
 * front direction times the scratch multiplier, mark the current panel as the one
 * it moves onto and reserve it, play the lunge sound and tag the attack step.
 * The highlight step runs on both paths, and its panel list values are returned.
 * The side value is read through a pointer only after the other calls, because
 * they can change it before the highlight step takes it. */
PanelListRegs ai_attack_step_ai_attackLungeStep_811523C(const u32 *incomingSide, BattleObject *object,
                                                        AIAttackVars *attackVars) {
    /* The tick only hands its first argument back, and that result is not used here. */
    ai_attackVarsTimerTick16_tick(0, object, attackVars);

    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;

    if (remaining < 0) {
        /* 32-bit scratch multiplier: ScratchVar is the low half, Unk_32 the high half */
        u32 scratchMultiplier = attackVars->ScratchVar | (attackVars->Unk_32 << 16);
        u32 xVelocity = call_object_getFrontDirection_sub_811523C(object) * scratchMultiplier;
        object->XVelocity = xVelocity;

        u32 panelX = object->PanelX;
        object->FuturePanelX = panelX;
        u32 panelY = object->PanelY;
        object->FuturePanelY = panelY;

        /* The sound call takes its second argument from reservePanel's leftover output. */
        u32 reserved = call_object_reservePanel(panelX, panelY, ((ObjectHeader *)object));
        call_PlaySoundEffect(SFX_PANEL_LUNGE, reserved);

        /* One halfword store over AttackStep and StepInitialized, written as two bytes. */
        const u16 nextStep = AI_ATTACK_STEP_NEXT_STEP;
        attackVars->AttackStep = nextStep & 0xFF;
        attackVars->StepInitialized = nextStep >> 8;
    }

    return advance_attack_step_ai_attackStepHighlightFrontPanel_8115492(object, attackVars, *incomingSide);
}

Next ai_attackLungeStep_811523C(void) {
    u32 savedR4 = R4, object = R5, attackVars = R7;
    PanelListRegs out =
        ai_attack_step_ai_attackLungeStep_811523C(&R3, G(BattleObject, object), G(AIAttackVars, attackVars));
    R4 = savedR4;
    R5 = object;
    R7 = attackVars;
    R1 = out.panel_row;
    RETURN_TO_CALLER();
}

/* ── ai_attackVars_runMoveStep_8115272 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
FrontDirection front_direction_of(BattleObject *obj);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
void ai_attack_substep_tick(AIAttackVars *attack_vars, BattleObject *attacker);
CutShortResult maybe_cut_short_animation(BattleObject *object, u32 test_value, u32 sprite_address);
AttackVarsTickResult ai_attackVarsTimerTick16_tick(u32 effect_result, BattleObject *actor, AIAttackVars *vars);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_collision_panels_to_current(BattleObject *object);
PanelListRegs advance_attack_step_ai_attackStepHighlightFrontPanel_8115492(BattleObject *object, AIAttackVars *aiVars,
                                                                           u32 incomingSide);

#define PANEL_STEP_DISTANCE        0x280000 /* width of one panel in object X units */
#define COLLISION_MOVE_BLOCK_FLAGS 0xC000000

/* End the movement: hold for the attack's duration and advance to the next attack state.
 * Returns what the front panel highlight reports. */
static PanelListRegs stop_moving(BattleObject *obj, AIAttackVars *vars, u32 panel_side) {
    vars->StepTimer = vars->AttackDuration;
    vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    return advance_attack_step_ai_attackStepHighlightFrontPanel_8115492(obj, vars, panel_side);
}

/* Slide toward the target panel for one frame (also the loc_81152CA entry) */
PanelListRegs continue_move_step(BattleObject *obj, AIAttackVars *vars, u32 cut_value, u32 panel_side) {
    if (vars->AttackBoost2 == 1) {
        ai_attack_substep_tick(vars, obj);
    }

    CutShortResult cut = maybe_cut_short_animation(obj, cut_value, panel_side);
    panel_side = cut.sprite_address;
    AttackVarsTickResult tick = ai_attackVarsTimerTick16_tick(cut.test_value, obj, vars);
    if (tick.effect_z != 0) {
        panel_side = tick.effect_z;
    }

    obj->XCoord = obj->XCoord + obj->XVelocity;

    /* halfway across: the object now occupies the new panel */
    if (vars->StepTimer == vars->ChargeCycles) {
        update_object_panels_with_row_magnitude(obj, &panel_side);
        CollisionPanelsResult panels = update_collision_panels_object_updateCollisionPanels(obj);
        if (panels.done_mask != 0) {
            panel_side = panels.old_y;
        }
    }

    u32 timer = vars->StepTimer;
    vars->StepTimer = timer - 1;

    if (timer == 0) {
        /* arrived: snap to the target panel */
        obj->PanelX = vars->TargetPanelX;
        obj->PanelY = vars->TargetPanelY;
        set_coordinates_from_panels(obj);
        set_collision_panels_to_current(obj);

        u32 steps_left = vars->AttackBoost2 - 1;
        vars->AttackBoost2 = steps_left;
        if (steps_left == 0) {
            return stop_moving(obj, vars, panel_side);
        }
        vars->StepInitialized = 0; /* set up the next step */
    }

    return advance_attack_step_ai_attackStepHighlightFrontPanel_8115492(obj, vars, panel_side);
}

/* One frame of a panel-by-panel moving attack.
 * Returns what the front panel highlight reports. */
PanelListRegs run_move_step(BattleObject *obj, AIAttackVars *vars) {
    CollisionData *collision = obj->CollisionDataPtr;
    u32 panel_side = (uintptr_t)collision;

    if (collision->FlagsFromCollision & COLLISION_MOVE_BLOCK_FLAGS) {
        vars->PanelParamFlags2 = obj->PanelXY;
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    u32 panel_xy = obj->PanelXY;
    u32 cut_value = vars->PanelParamFlags2;
    if (panel_xy != cut_value) {
        cut_value = set_collision_region_object_setCollisionRegion(obj, 1);
    }

    /* StepInitialized is used here as the "step already set up" flag */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = 1;

        u32 target_x = front_direction_of(obj).facing_multiplier + obj->PanelX;
        u32 target_y = obj->PanelY;
        PanelParamPair params = get_alliance_dependent_panel_param_args(allianceDependentPanelFlags_8115330, obj);

        u32 checked_index = params.args;
        PanelTest test = test_panel_with_checked_index(target_x, target_y, params.param, params.args, &checked_index);
        if (test.check.result == 0) {
            return stop_moving(obj, vars, checked_index);
        }

        vars->TargetPanelX = target_x;
        vars->TargetPanelY = target_y;

        /* frames needed to cross one panel; ScratchVar is the speed */
        BiosDivision crossing = bios_divide(PANEL_STEP_DISTANCE, vars->ScratchVarWord);
        u32 step_frames = crossing.quotient;
        vars->StepTimer = step_frames;
        vars->ChargeCycles = step_frames >> 1;
        cut_value = crossing.remainder;
        panel_side = crossing.magnitude;
    }

    return continue_move_step(obj, vars, cut_value, panel_side);
}

Next ai_attackVars_runMoveStep_8115272(void) {
    u32 saved_r4 = R4, object = R5, attack_vars = R7;
    PanelListRegs highlight = run_move_step(G(BattleObject, object), G(AIAttackVars, attack_vars));
    R1 = highlight.panel_row;
    R3 = highlight.direction;
    R4 = saved_r4;
    R5 = object;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

Next loc_81152CA(void) {
    u32 saved_r4 = R4, object = R5, attack_vars = R7;
    PanelListRegs highlight = continue_move_step(G(BattleObject, object), G(AIAttackVars, attack_vars), R1, R3);
    R1 = highlight.panel_row;
    R3 = highlight.direction;
    R4 = saved_r4;
    R5 = object;
    R7 = attack_vars;
    RETURN_POP_FRAME(0);
}

/* ── ai_throwObjectStep ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_ai_throwObjectStep(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

CutShortResult maybe_cut_short_animation(BattleObject *object, u32 test_value, u32 sprite_address);
AttackVarsTickResult ai_attackVarsTimerTick16_tick(u32 effect_result, BattleObject *actor, AIAttackVars *vars);

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result){result.x, result.y};
}

ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

hopStepUpdate_result hopStepUpdate(BattleObject *obj, AIAttackVars *aiVars);
/* generated wrapper: ai_hopStepUpdate calls its typed function hopStepUpdate directly (C values, no guest registers) */
static inline u32 call_ai_hopStepUpdate(BattleObject *obj, AIAttackVars *aiVars) {
    return hopStepUpdate(obj, aiVars).step_value;
}

#define THROW_STEP_FRAMES  0x1E       /* frames before the next throw step */
#define THROW_GRAVITY      0xFFFF6000 /* vertical acceleration passed to the throw solver */
#define THROW_ANIM         4
#define THROW_ATTACK_STEP  0x10
#define COLLISION_HIT_MASK 0xC000000 /* collision flags that require clearing the region */

/* One step of an AI object that throws itself toward its target panel.
 * Counts the step timer down; when it expires, launches a hop toward the
 * future panel. Returns the leftover value of the last callee that reports one. */
u32 throw_object_step(BattleObject *object, AIAttackVars *attackVars) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 testValue = COLLISION_HIT_MASK;

    /* Drop the collision region if something hit us */
    if (collision->FlagsFromCollision & COLLISION_HIT_MASK) {
        call_object_clearCollisionRegion_ai_throwObjectStep(object);
        testValue = 0; /* the region it stored */
    }

    CutShortResult cut = maybe_cut_short_animation(object, testValue, (uintptr_t)collision);

    AttackVarsTickResult tick = ai_attackVarsTimerTick16_tick(cut.test_value, object, attackVars);

    /* Count the step timer down; keep waiting while it was still positive */
    if (attackVars->StepTimer-- != 0) {
        return tick.effect_result;
    }

    /* Timer expired: aim at the future panel and start the throw */
    call_object_getCoordinatesForPanels_result target =
        call_object_getCoordinatesForPanels(object->FuturePanelX, object->FuturePanelY);

    attackVars->StepTimer = THROW_STEP_FRAMES;

    /* the solver reads the start position from the object's coordinates */
    ThrowSpeeds speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&object->X, target.x, target.y, 0,
                                          THROW_STEP_FRAMES, THROW_GRAVITY);
    object->XVelocity = speeds.x;
    object->ZVelocity = speeds.z;

    call_object_clearCollisionRegion_ai_throwObjectStep(object);
    call_object_clearFlag(1, object);

    object->CurAnim = THROW_ANIM;
    /* one halfword write covering both element bytes */
    *(u16 *)&attackVars->AttackStep = THROW_ATTACK_STEP;

    return call_ai_hopStepUpdate(object, attackVars);
}

Next ai_throwObjectStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    BattleObject *object = G(BattleObject, R5);
    R1 = throw_object_step(object, G(AIAttackVars, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_hopStepUpdate ── */
enum {
    HOP_GRAVITY = -0xA000,         /* added to the Z velocity every tick */
    FLAG_CLEARED_ON_LANDING = 0x40 /* object flag dropped when the hop ends */
};

ObjectPanelUpdate update_object_panels(BattleObject *obj);
SpawnedBattleObject spawnHopRearEffect(BattleObject *actor);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline u32 call_object_updateCollisionPanels_ai_hopStepUpdate(BattleObject *object) {
    return update_collision_panels_object_updateCollisionPanels(object).delta_y;
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_hopStepUpdate(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_hopStepUpdate(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_ai_hopStepUpdate(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_hopStepUpdate(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_ai_hopStepUpdate(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

/* Advance the hopper one physics tick; land and reset if the step timer expires. */
hopStepUpdate_result hopStepUpdate(BattleObject *obj, AIAttackVars *aiVars) {
    /* Integrate velocity into world position */
    obj->XCoord = obj->XCoord + obj->XVelocity;
    u32 zVelocity = obj->ZVelocity;
    obj->ZCoord = obj->ZCoord + zVelocity;

    /* Apply downward gravity to Z velocity */
    obj->ZVelocity = zVelocity + HOP_GRAVITY;

    /* Refresh the grid cell the object occupies */
    update_object_panels(obj);

    /* Recompute collision panels; the Y delta is handed on to the caller */
    u32 handedBack = call_object_updateCollisionPanels_ai_hopStepUpdate(obj);

    /* Switch to the landing animation when the hop reaches its apex */
    if (aiVars->StepTimer == AI_ATTACK_STEP_TIMER_PHASE_CHANGE) {
        obj->CurAnim = CUR_ANIM_ATTACK_START;
    }

    /* Count down the step timer; land when it runs out */
    s32 remaining = aiVars->StepTimer - 1;
    aiVars->StepTimer = remaining;

    if (remaining >= 0) {
        return (hopStepUpdate_result){handedBack, (uintptr_t)obj};
    }

    /* --- Timer expired: land on the reserved panel --- */
    u32 panelX = obj->FuturePanelX;
    u32 panelY = obj->FuturePanelY;
    obj->PanelX = panelX;
    obj->PanelY = panelY;
    call_object_removePanelReserve_ai_hopStepUpdate(panelX, panelY, (uintptr_t)obj);

    /* Snap to ground and rebuild the spatial data */
    obj->ZCoord = 0;
    call_object_setCoordinatesFromPanels_ai_hopStepUpdate(obj);
    call_object_updateCollisionPanels_ai_hopStepUpdate(obj);

    /* Mark the object as in-region and set movement flags */
    call_object_setCollisionRegion_ai_hopStepUpdate(1, obj);
    call_object_clearFlag_ai_hopStepUpdate(FLAG_CLEARED_ON_LANDING, obj);
    call_object_setFlag1_ai_hopStepUpdate(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

    /* Spawn the rear dust-cloud effect */
    SpawnedBattleObject effect = spawnHopRearEffect(obj);

    /* Reset the idle timer and set the hit-reaction element */
    aiVars->StepTimer = AI_ATTACK_STEP_TIMER_CHARGE_FIRE;
    aiVars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;

    return (hopStepUpdate_result){effect.list_head_or_slot_map, (uintptr_t)obj};
}

/* ai_hopStepUpdate(r5 = battle object, r7 = AI attack vars) -> r1, r5 */
Next ai_hopStepUpdate(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    hopStepUpdate_result res = hopStepUpdate(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R1 = res.step_value;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_advanceAttackAnimStep_8115404 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 FrameFlags;
    u32 FrameAttr3;
} call_sprite_getFrameParameters_result_sub_8115404;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_sub_8115404 call_sprite_getFrameParameters_sub_8115404(
    ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result_sub_8115404){result.attr_flags, (u32)(uintptr_t)result.sprite};
}

u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    FRAME_FLAG_ANIM_DONE = 0x80, /* bit 7 of the frame parameters: animation finished */
    ANIM_PLAYING_RESULT = 0x80,  /* value handed back while an animation was playing */
    COLLISION_HIT_MODIFIER_BASE = 3,
    COLLISION_SELF_TABLE_ARG = 1,
    COLLISION_TARGET_TABLE_ARG = 2
};

/* Advance the attack animation: clear the current animation if it has finished,
 * decrement the step timer, and on expiry update collision and exit the attack state.
 * Returns an exit-state result whose first member is the animation result value (or what
 * leaving the attack state produced); *frame_param_out is passed in and updated with the
 * last frame/exit parameter value produced on the path taken. */
ExitAttackResult update_attack_animation(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 anim_result_in,
                                         u32 *frame_param_out) {
    u32 anim_result = anim_result_in;

    /* If an animation is playing, check whether its frame has finished. */
    if (battle_obj->CurAnim != 0) {
        call_sprite_getFrameParameters_result_sub_8115404 params =
            call_sprite_getFrameParameters_sub_8115404((ObjectHeader *)battle_obj);
        if (params.FrameFlags & FRAME_FLAG_ANIM_DONE) {
            battle_obj->CurAnim = 0; /* animation complete - clear it */
        }
        anim_result = ANIM_PLAYING_RESULT;
        *frame_param_out = params.FrameAttr3;
    }

    /* Decrement the AI attack step timer. */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;

    /* When the timer expires (goes below zero), update collision and leave the state. */
    if (timer < 0) {
        update_collision_data(battle_obj, COLLISION_HIT_MODIFIER_BASE, COLLISION_SELF_TABLE_ARG,
                              COLLISION_TARGET_TABLE_ARG);
        ExitAttackResult exit_state = exit_attack_state_object_exitAttackState(battle_obj);
        /* the hit modifier base stays if the exit keeps it, else the AI data pointer replaces it */
        *frame_param_out = (COLLISION_HIT_MODIFIER_BASE & exit_state.keep_mask) | exit_state.ai_data;
        return exit_state;
    }

    /* still in the attack: only the animation result (first member) is meaningful */
    ExitAttackResult still_attacking = {anim_result};
    return still_attacking;
}

Next battle_advanceAttackAnimStep_8115404(void) {
    u32 frame_param = R3;
    ExitAttackResult result = update_attack_animation(G(BattleObject, R5), G(AIAttackVars, R7), R1, &frame_param);
    R1 = result.ai_or_collision_data;
    RETURN_TO_CALLER();
}

/* ── ai_attackVarsTimerTick16 ── */
SpawnedBattleObject spawnHopRearEffect(BattleObject *actor);

/* Countdown timer in the AI attack-vars block: each tick decrements TimerOrCycles;
 * when it reaches 0 it is reloaded to AI_ATTACK_TIMER_RESET and the hop-rear effect
 * is spawned behind the actor.
 * On the plain countdown path the effect result and the actor are passed in and
 * returned unchanged. */

AttackVarsTickResult ai_attackVarsTimerTick16_tick(u32 effect_result, BattleObject *actor, AIAttackVars *vars) {
    if (--vars->TimerOrCycles != 0) { /* still counting down */
        return (AttackVarsTickResult){effect_result, actor, (uintptr_t)vars, 0};
    }

    vars->TimerOrCycles = AI_ATTACK_TIMER_RESET; /* reload the timer */
    SpawnedBattleObject effect = spawnHopRearEffect(actor);
    return (AttackVarsTickResult){effect.list_head_or_slot_map, actor, (uintptr_t)vars, effect.z_or_pool_end};
}

/* (actor, attack vars, return address) -> effect result; actor and attack vars are kept */
Next ai_attackVarsTimerTick16(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    AttackVarsTickResult res = ai_attackVarsTimerTick16_tick(R1, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = res.effect_result;
    R3 = set_or_kept(res.effect_z != 0, res.effect_z, R3);
    R4 = savedR4, R5 = savedR5, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_spawnHopRearEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_spawnHopRearEffect(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

/* Distances in 16.16 fixed point. */
#define HOP_STEP          (14 << 16) /* how far behind the actor the effect appears */
#define HOP_EFFECT_HEIGHT (8 << 16)  /* how far the effect is raised above the actor */
enum { HOP_EFFECT_PARAMS = 1 };

/* Spawn the dust/landing effect (kind 1) one hop-step behind the actor. */
SpawnedBattleObject spawnHopRearEffect(BattleObject *actor) {
    /* +1 or -1: the effect goes opposite to the way the actor faces. */
    u32 facing = call_object_getFrontDirection_ai_spawnHopRearEffect(actor);

    return spawn_effect_object_0_report(actor->XCoord - HOP_STEP * facing, actor->YCoord,
                                        actor->ZCoord + HOP_EFFECT_HEIGHT, HOP_EFFECT_PARAMS);
}

/* ai_spawnHopRearEffect(r5 = actor) -> r1 as the spawner leaves it */
Next ai_spawnHopRearEffect(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    SpawnedBattleObject effect = spawnHopRearEffect(G(BattleObject, R5));
    R1 = effect.list_head_or_slot_map, R3 = effect.z_or_pool_end;
    R4 = savedR4, R5 = savedR5, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_attackSubstepSlashTick_8115466 ── */
FrontDirection front_direction_of(BattleObject *obj);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Distances in 16.16 fixed point. */
#define SLASH_DISTANCE (14 << 16) /* how far in front of the attacker the slash appears */
#define SLASH_HEIGHT   (8 << 16)

enum { SUBSTEP_RELOAD = 4, SLASH_EFFECT_KIND = 1 };

/* An object's position in fixed point; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x34];
    u32 X;
    u32 Y;
    u32 Z;
} ObjectFixedPosition;

/* Count down the attack's sub-step. At zero, reload it and spawn a slash effect in front of
 * the attacker. */
void ai_attack_substep_tick(AIAttackVars *attack_vars, BattleObject *attacker) {
    attack_vars->SubStepIndex--;
    if (attack_vars->SubStepIndex != 0) {
        return;
    }
    attack_vars->SubStepIndex = SUBSTEP_RELOAD;

    const ObjectFixedPosition *position = (const ObjectFixedPosition *)attacker;
    u32 facing = front_direction_of(attacker).facing_multiplier;
    spawn_effect_object_0(position->X + facing * SLASH_DISTANCE, position->Y, position->Z + SLASH_HEIGHT,
                          SLASH_EFFECT_KIND);
}

/* battle_attackSubstepSlashTick_8115466(r5 = attacker, r7 = AI attack vars) */
Next battle_attackSubstepSlashTick_8115466(void) {
    u32 saved_r4 = R4;
    ai_attack_substep_tick(G(AIAttackVars, R7), G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepHighlightFrontPanel_8115492 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_8115492(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    ATTACK_STEP_SKIP_BIT = 4 /* set in the step counter: no highlight on this step */
};

/* Advance the enemy's attack-step counter and, on the steps that attack,
 * highlight the panels of the attack's panel list.
 *
 * The counter is incremented on every call; the attack runs only while the
 * skip bit of the new count is clear (four steps out of every eight). The list
 * is anchored one panel in front of the object, on the object's own row, and
 * mirrored by its alliance XOR its direction flip; the AI attack parameter
 * selects the list.
 *
 * Returns what the highlight call leaves behind. On a skipped step the first
 * value is the skip bit itself and the last one is the caller's incomingSide,
 * unchanged. */
PanelListRegs advance_attack_step_ai_attackStepHighlightFrontPanel_8115492(BattleObject *object, AIAttackVars *aiVars,
                                                                           u32 incomingSide) {
    u32 step = aiVars->AttackStepIndex + 1;
    aiVars->AttackStepIndex = step;

    if ((step & ATTACK_STEP_SKIP_BIT) != 0) {
        return (PanelListRegs){ATTACK_STEP_SKIP_BIT, 0, incomingSide};
    }

    u32 facing = call_object_getFrontDirection_sub_8115492(object);
    u32 targetColumn = facing + object->FuturePanelX;
    u32 targetRow = object->PanelY;
    u32 side = object->Alliance ^ object->DirectionFlip;
    u32 panelListIndex = aiVars->AiAttackParamWord;

    return highlight_panels_in_list(targetColumn, targetRow, panelListIndex, side);
}

Next ai_attackStepHighlightFrontPanel_8115492(void) {
    PanelListRegs regs =
        advance_attack_step_ai_attackStepHighlightFrontPanel_8115492(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R1 = regs.panel_row;
    R3 = regs.direction;
    RETURN_TO_CALLER();
}

/* ── battle_checkCutShortChargeAnimSetGuard_81154B8 ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* Animations used by this check, and the frame mark that triggers it. */
enum {
    ANIM_CHARGE_RELEASE = 2, /* the animation that can be cut short here */
    ANIM_FORCE_IDLE = 3,     /* the animation forced on when cut short */
    FRAME_CUTOFF_BIT = 0x80  /* frame-parameter bit meaning "cut short now" */
};

/* Values this check leaves behind for its caller. */

/*
 * If the battle object is playing the charge release animation and the current
 * animation frame is marked "cut short", end the animation early: switch to the
 * follow-up animation and raise the object's guard flag.
 *
 * In any other animation, both incoming values are handed back unchanged.
 */
CutShortResult maybe_cut_short_animation(BattleObject *object, u32 test_value, u32 sprite_address) {
    CutShortResult result = {test_value, sprite_address};

    if (object->CurAnim != ANIM_CHARGE_RELEASE) {
        return result;
    }

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
    result.test_value = FRAME_CUTOFF_BIT;
    result.sprite_address = (uintptr_t)frame.sprite;
    if (!(frame.attr_flags & FRAME_CUTOFF_BIT)) {
        return result;
    }

    object->CurAnim = ANIM_FORCE_IDLE;
    result.test_value = (uintptr_t)object_set_flag1(OBJECT_FLAGS_GUARD, object).collisionData;
    return result;
}

Next battle_checkCutShortChargeAnimSetGuard_81154B8(void) {
    CutShortResult result = maybe_cut_short_animation(G(BattleObject, R5), R1, R3);
    R1 = result.test_value;
    R3 = result.sprite_address;
    RETURN_TO_CALLER();
}

/* ── battle_objectPickRandomSignAndResetAction ── */
u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object);
PositiveRngResult step_positive_rng(void);

enum {
    /* Value that turns off the stamina damage counter in the collision data. */
    STAMINA_DAMAGE_COUNTER_DISABLE_VALUE = 10,
    /* Bit of the random value that picks the sign: clear gives -1, set gives +1. */
    RANDOM_SIGN_BIT = 2
};

/* Disable a battle object's stamina damage counter, give it a random direction
 * sign (-1 or +1), zero its extra halfword and reset its action state. */
static u32 pick_random_sign_and_reset_action(BattleObject *battle_object) {
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    collision_data->StaminaDamageCounterDisabler = STAMINA_DAMAGE_COUNTER_DISABLE_VALUE;

    PositiveRngResult rng = step_positive_rng();
    battle_object->ExtraWord60 = (rng.value & RANDOM_SIGN_BIT) - 1;

    battle_object->ExtraHalf6c = 0;

    reset_object_action_state_battle_ResetObjectActionState_80165B8(battle_object);

    return offsetof(BattleObject, ExtraHalf6c);
}

/* battle_objectPickRandomSignAndResetAction: r5 = battle object. */
Next battle_objectPickRandomSignAndResetAction(void) {
    u32 result = pick_random_sign_and_reset_action(G(BattleObject, R5));
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchScriptState ── */
u32 ai_select_attack_impl(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
ScriptTimerTick tick_script_timer(Rec_tick_script_timer_ai_object *ai_object, u8 *ai_state);

/* Byte offsets of the AI script handlers, as ScriptId holds them. */
enum { SCRIPT_SELECT_ATTACK = 0, SCRIPT_RESET_TIMER_TICK = 4 };

/* Run the current AI script's handler (attack selection or the reset-timer tick).
 * ScriptId is a byte offset into the handler list. Returns the handler's secondary
 * result: the attack selection's value, or the script timer after counting up. */
static u32 dispatch_script_state(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    u32 script_result = 0;

    switch (ai_state->ScriptId) {
    case SCRIPT_SELECT_ATTACK:
        script_result = ai_select_attack_impl(ai_data, object, ai_state, attack_vars);
        break;
    case SCRIPT_RESET_TIMER_TICK:
        script_result = tick_script_timer((Rec_tick_script_timer_ai_object *)object, &ai_state->ScriptId).timer;
        break;
    default: /* no handler: not a valid script id */
        break;
    }
    return script_result;
}

/* ai_dispatchScriptState(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack variables) -> r1;
 * r4 and r6 are handed back unchanged */
Next ai_dispatchScriptState(void) {
    u32 ai_data = R4, saved_r5 = R5;
    u32 ai_state = R6;
    R1 = dispatch_script_state(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R4 = ai_data;
    R6 = ai_state;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_selectAttack ── */
u32 object_read_flags(BattleObject *object);
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);
RowPickRegs pick_random_row_object_field(u32 row, BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 select_adjacent_panel(const u32 *alliance_panel_flags,
                                                             const s8 *adjacent_offsets, BattleObject *battle_object,
                                                             u32 *second_value);
RowShiftResult negate_extra_vars(BattleObject *object);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
AiAttackStepResult dispatch_attack_step_aiAttack_dispatchAttackHandler_8109804(BattleObject *object, u32 ai,
                                                                               AIAttackVars *attack_vars,
                                                                               u32 *step_extra, u32 entry_object,
                                                                               u32 entry_ai);

enum {
    /* Object flag masks (bits of the first object-flag word). */
    OBJ_FLAG_MASK_A000 = 0xA000,
    OBJ_FLAG_MASK_8000 = 0x8000,
    /* A shift of this many bits or more leaves no row bit. */
    ROW_BIT_LIMIT = 32,
    /* The per-object word that holds the row bit of a running row attack. */
    ROW_CLAIM_FIELD = oBattleObject_ExtraVars + 8,
    /* Further arguments of the scan that sums the claimed rows. */
    ROW_CLAIM_SUM_START = 0x9D,
    ROW_CLAIM_SCAN_PARAM = 0xA2,
    /* Attacks this decision step can set. */
    ATTACK_ON_ROW = 0xB,
    ATTACK_ON_TARGET_PANEL = 0xA,
    /* Row value the adjacent-panel search starts from after the wait reset. */
    SEARCH_ROW_AFTER_WAIT_RESET = 0x6C
};

/* Bit for a panel row; rows past the word width have none. */
static u32 panel_row_bit(u32 panel_y) {
    return panel_y < ROW_BIT_LIMIT ? (1u << panel_y) : 0;
}

/* Target panel from the fallback search. x == 0 means no target;
 * y is the row the search ended with either way. */
typedef struct {
    u32 x;
    u32 y;
} TargetPanel_ai_selectAttack;

/* What the decision step hands back to its caller. */
typedef struct {
    u32 row_or_step;    /* panel row, or the attack step's value once an attack step ran */
    u32 object_address; /* the acting object, as the attack step leaves it */
} AttackSelection_ai_selectAttack;

/* Try to start an attack on a row that has a target. Returns true if one was set up. */
static bool try_start_attack(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    u32 claimed_rows;
    u32 version;

    if ((object_read_flags(object) & OBJ_FLAG_MASK_A000) != 0) {
        return false;
    }

    claimed_rows = find_nonzero_params(ROW_CLAIM_FIELD, ROW_CLAIM_SUM_START, ROW_CLAIM_SCAN_PARAM, object).sum;
    if ((panel_row_bit(object->PanelY) & claimed_rows) != 0) {
        return false;
    }

    if (pick_random_row_object_field(object->PanelY, object).column_or_count == 0) {
        return false;
    }

    /* Attack setup: per-AI-version tables fill the attack variables. */
    version = ai_data->Version_16;
    attack_vars->AttackBoost2 = byte_8115556[version];
    attack_vars->AttackDuration = byte_8115550[version];
    attack_vars->ScratchVarWord = byte_8115538[version];
    set_attack_zero(ATTACK_ON_ROW, object);
    object->ExtraWord68 = panel_row_bit(object->PanelY);
    return true;
}

/* Fallback search: adjacent panel or negated extra vars, depending on the object flags. */
static TargetPanel_ai_selectAttack pick_fallback_target(AIState *ai_state, BattleObject *object, u32 flags) {
    TargetPanel_ai_selectAttack target;

    if ((flags & OBJ_FLAG_MASK_A000) != 0) {
        u32 search_row = OBJ_FLAG_MASK_8000;
        PanelFlagResult_panelFlagCheck_8015D80 pick;

        if ((flags & OBJ_FLAG_MASK_8000) != 0) {
            object->ExtraHalf6c = 0;
            ai_state->ScriptId = AI_SCRIPT_WAIT;
            search_row = SEARCH_ROW_AFTER_WAIT_RESET;
        }
        pick = select_adjacent_panel(allianceDependentPanelFlags_81156D0, byte_81156C4, object, &search_row);
        target.x = pick.resultBits;
        target.y = (pick.pickedY & pick.keepMask) | (search_row & ~pick.keepMask);
    } else {
        RowShiftResult destination = negate_extra_vars(object);
        target.x = destination.panel_x;
        target.y = destination.row;
    }
    return target;
}

/* The whole decision step: start a row attack, else attack a chosen target panel. */
static AttackSelection_ai_selectAttack select_attack(AIData *ai_data, BattleObject *object, AIState *ai_state,
                                                     AIAttackVars *attack_vars) {
    AttackSelection_ai_selectAttack selection;
    TargetPanel_ai_selectAttack target;
    PanelParamPair params;
    AiAttackStepResult step;
    u32 flags;
    u32 step_extra;

    selection.object_address = (uintptr_t)object;
    object->ExtraWord68 = 0;
    if (try_start_attack(ai_data, object, ai_state, attack_vars)) {
        selection.row_or_step = object->PanelY;
        return selection;
    }

    attack_vars->AttackSucceeded = 0;
    flags = object_read_flags(object);
    target = pick_fallback_target(ai_state, object, flags);
    if (target.x == 0) {
        object->ExtraWord64 = 0;
        selection.row_or_step = target.y;
        return selection;
    }

    /* Record the chosen target and its row relation. */
    attack_vars->TargetPanelX = target.x;
    attack_vars->TargetPanelY = target.y;
    object->ExtraWord64 = object->PanelY ^ target.y;
    attack_vars->AttackVariant = 1;
    attack_vars->ScratchVarWord = byte_8115520[ai_data->Version_16];

    /* Alliance-dependent panel parameters, then the attack and the follow-up step. */
    params = get_alliance_dependent_panel_param_args(allianceDependentPanelFlags_81156D0, object);
    attack_vars->AiAttackParamWord = params.param;
    attack_vars->PanelParamFlags2 = params.args;
    set_attack_zero(ATTACK_ON_TARGET_PANEL, object);
    step_extra = params.args;
    step = dispatch_attack_step_aiAttack_dispatchAttackHandler_8109804(
        object, (uintptr_t)ai_state, attack_vars, &step_extra, (uintptr_t)object, (uintptr_t)ai_state);
    object->CurAnim = 1;
    selection.row_or_step = step.step_value;
    selection.object_address = step.object_address;
    return selection;
}

/* Body of ai_selectAttack for typed callers. */
u32 ai_select_attack_impl(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    return select_attack(ai_data, object, ai_state, attack_vars).row_or_step;
}

/* ai_selectAttack: r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars -> r1, r5 */
Next ai_selectAttack(void) {
    AttackSelection_ai_selectAttack selection =
        select_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R1 = selection.row_or_step;
    R5 = selection.object_address;
    RETURN_TO_CALLER();
}

/* ── ai_scriptResetTimerTick ── */
/* ai_scriptResetTimerTick (08115654): advances the 16-bit script timer at +0x6C of the AI object (r5).
 * Once the timer reaches 60 ticks, clears the AI's script id (r6). */

#define AI_SCRIPT_TIMER_OFFSET 0x6C /* halfword timer inside the AI object */
#define AI_SCRIPT_TIMER_LIMIT  0x3C /* 60 ticks */

ScriptTimerTick tick_script_timer(Rec_tick_script_timer_ai_object *ai_object, u8 *ai_state) {
    ScriptTimerTick result;
    u32 timer = (u32)ai_object->unk_6C + 1;

    ai_object->unk_6C = timer;
    result.timer = timer;

    if (timer < AI_SCRIPT_TIMER_LIMIT) {
        result.r0_value = AI_SCRIPT_TIMER_OFFSET;
        result.flag_source = timer - AI_SCRIPT_TIMER_LIMIT;
        return result;
    }

    /* Time is up: clear the script id. */
    *ai_state = 0;
    result.r0_value = 0;
    result.flag_source = 0;
    return result;
}

Next ai_scriptResetTimerTick(void) {
    ScriptTimerTick tick = tick_script_timer(G(Rec_tick_script_timer_ai_object, R5), G(u8, R6));
    R1 = tick.timer;
    RETURN_TO_CALLER();
}

/* ── ai_negateExtraVars ── */
RowShiftResult check_row_shift_destination(BattleObject *object);

/* If the object's one-step row shift has no valid destination, negate its
 * ExtraVars word (AI state value) and check again, so the caller sees the
 * result for the updated state. A valid destination is returned as is. */
RowShiftResult negate_extra_vars(BattleObject *object) {
    RowShiftResult destination = check_row_shift_destination(object);
    if (destination.panel_x != 0) {
        return destination;
    }

    object->ExtraWord60 = -object->ExtraWord60;

    return check_row_shift_destination(object);
}

Next ai_negateExtraVars(void) {
    RowShiftResult destination = negate_extra_vars(G(BattleObject, R5));
    R0 = destination.panel_x;
    R1 = destination.row;
    RETURN_TO_CALLER();
}

/* ── battle_checkRowShiftDestination ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_battle_checkRowShiftDestination;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_checkRowShiftDestination
call_GetAllianceDependentPanelParamArgs_battle_checkRowShiftDestination(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_checkRowShiftDestination){result.param, result.args};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

enum { MIDDLE_PANEL_ROW_battle_checkRowShiftDestination = 2 };

/* Row shift check for a battle object (battle_checkRowShiftDestination).
 * Picks the row step from the object's panel row (the middle row keeps the
 * stored step), saves it in ExtraVars, then asks the panel check whether the
 * destination is valid. Returns the panel column if valid, 0 if not, along
 * with the destination row and the panel argument word. */

RowShiftResult check_row_shift_destination(BattleObject *object) {
    RowShiftResult result;
    u32 panel_y = object->PanelY;
    u32 previous_shift = object->ExtraWord60;
    u32 shift;

    /* Middle row keeps the stored shift, row 1 shifts by +1,
     * every other row shifts by -1. */
    if (panel_y == MIDDLE_PANEL_ROW_battle_checkRowShiftDestination) {
        shift = previous_shift;
    } else if (panel_y == 1) {
        shift = 1;
    } else {
        shift = -1;
    }

    object->ExtraWord60 = shift;

    {
        u32 row = panel_y + shift;
        u32 panel_x = object->PanelX;
        call_GetAllianceDependentPanelParamArgs_result_battle_checkRowShiftDestination params =
            call_GetAllianceDependentPanelParamArgs_battle_checkRowShiftDestination(
                A_allianceDependentPanelFlags_81156D0, object);
        PanelCheckResult_object_checkPanelParameters check = check_panel_flags(panel_x, row, params.param, params.args);

        /* Valid destination returns the column, otherwise 0. */
        if (check.result != 0) {
            result.panel_x = panel_x;
        } else {
            result.panel_x = 0;
        }
        result.row = row;
        result.param_ptr = params.args;
    }
    return result;
}

/* battle_checkRowShiftDestination(r5 = object) -> r0 r1; r3 stays as the panel check leaves it */
Next battle_checkRowShiftDestination(void) {
    RowShiftResult result = check_row_shift_destination(G(BattleObject, R5));
    R0 = result.panel_x;
    R1 = result.row;
    RETURN_TO_CALLER();
}

/* ── ai_selectAdjacentPanel ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelDraw draw_flagged_panel_with_seed_sign(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                            BattleObject *enemy_object, u32 *seed_sign);

/* Randomly picks the panel next to the battle object (column offset 0, row offset -1 or +1
 * pairs in `adjacent_offsets`), filtered by the panel flags for the object's alliance.
 * second_value is set from the last panel_flag_check call; it stays as it is when there is none. */
PanelFlagResult_panelFlagCheck_8015D80 select_adjacent_panel(const u32 *alliance_panel_flags,
                                                             const s8 *adjacent_offsets, BattleObject *battle_object,
                                                             u32 *second_value) {
    u32 panel_x = battle_object->PanelX;
    u32 panel_y = battle_object->PanelY;

    PanelParamPair panel_params = get_alliance_dependent_panel_param_args(alliance_panel_flags, battle_object);

    u32 seed_sign = 0;
    PanelDraw panel_draw = draw_flagged_panel_with_seed_sign(panel_x, panel_y, panel_params.param, panel_params.args,
                                                             adjacent_offsets, battle_object, &seed_sign);
    *second_value = (panel_draw.second_value & panel_draw.second_mask) | (panel_y & ~panel_draw.second_mask);
    return panel_draw.panel;
}

Next ai_selectAdjacentPanel(void) {
    /* The original pushes and pops r4, so the caller's r4 comes back unchanged. */
    u32 entry_r4 = R4;
    PanelFlagResult_panelFlagCheck_8015D80 pick = select_adjacent_panel(
        G(u32, A_allianceDependentPanelFlags_81156D0), G(s8, A_byte_81156C4), G(BattleObject, R5), &R1);
    R0 = pick.resultBits;
    /* Where the keep mask is zero, what the panel check left behind stays. */
    R1 = (pick.pickedY & pick.keepMask) | (R1 & ~pick.keepMask);
    R4 = entry_r4;
    RETURN_TO_CALLER();
}
