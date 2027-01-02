/*
 * battle/ai/form_attacks_ground_dust.c
 * The charge attacks of the Ground and Dust forms.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchAttackStepByHitElement_80F1BA8 ── */
/* Step routines of off_80F1BBC. The raw hit-element byte is used as the byte
 * offset into that table, so these are byte offsets. */
enum { STEP_FRONT_COLUMN_ATTACK = 0, STEP_TIMER = 4 };

AttackStep_sub_80F1BC4 attack_front_column_step(Rec_attack_front_column_step_battleObj *battleObj,
                                                Rec_attack_front_column_step_aiVars *aiVars);
AttackStepResult_ai_attackStepTimer attack_step_timer_ai_attackStepTimer(BattleObject *object,
                                                                         AIAttackVars *attack_vars,
                                                                         u32 incoming_ai_data, bool carry,
                                                                         bool overflow);

/* Runs the attack step routine selected by the attack's attack step. */
static void dispatch_attack_step_by_attack_step_ai_dispatchAttackStepByHitElement_80F1BA8(BattleObject *object,
                                                                                          AIAttackVars *attackVars,
                                                                                          bool carry, bool overflow) {
    u32 hitElement = attackVars->AttackStep;
    u32 handler = off_80F1BBC[hitElement / sizeof(*off_80F1BBC)];

    switch (hitElement) {
    case STEP_FRONT_COLUMN_ATTACK:
        attack_front_column_step((Rec_attack_front_column_step_battleObj *)object,
                                 (Rec_attack_front_column_step_aiVars *)attackVars);
        break;
    case STEP_TIMER:
        /* The timer step takes the routine's address as its incoming AI data. */
        attack_step_timer_ai_attackStepTimer(object, attackVars, handler, carry, overflow);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
}

/* ai_dispatchAttackStepByHitElement_80F1BA8 (080F1BA8): r5 = battle object, r7 = attack vars. */
Next ai_dispatchAttackStepByHitElement_80F1BA8(void) {
    u32 attackVarsAddr = R7;
    dispatch_attack_step_by_attack_step_ai_dispatchAttackStepByHitElement_80F1BA8(
        G(BattleObject, R5), G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    R7 = attackVarsAddr;
    RETURN_TO_CALLER();
}

/* ── battle_attackFrontColumnStep_80F1BC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void attackFrontColumn(BattleObject *attacker, AIAttackVars *attackVars);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_sub_80F1BC4;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_sub_80F1BC4 call_PlaySoundEffect_sub_80F1BC4(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_sub_80F1BC4){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

/* One step of the front-column attack. */

enum {
    ANIM_FRONT_COLUMN_ATTACK = 15,     /* animation of the attacker during this attack */
    SOUND_FRONT_COLUMN_ATTACK = 0x14C, /* sound effect played as the attack starts */
    SOUND_PARAM_NONE = 0,
    ATTACK_WAIT_FRAMES_battle_attackFrontColumnStep_80F1BC4 = 70,
    ATTACK_STEP_AFTER_WAIT_battle_attackFrontColumnStep_80F1BC4 = 4 /* step entered once the wait is over */
};

/* Operands whose compare yields a wanted carry/overflow pair */
#define COMPARE_S32_MIN 0x80000000u
#define COMPARE_S32_MAX 0x7FFFFFFFu

static AttackStep_sub_80F1BC4 flags_from_carry_overflow(bool carry, bool overflow) {
    AttackStep_sub_80F1BC4 step;
    if (overflow) {
        if (carry) {
            step.flagLhs = COMPARE_S32_MIN;
            step.flagRhs = 1;
        } else {
            step.flagLhs = COMPARE_S32_MAX;
            step.flagRhs = -1;
        }
    } else {
        if (carry) {
            step.flagLhs = 1;
            step.flagRhs = 0;
        } else {
            step.flagLhs = 0;
            step.flagRhs = 1;
        }
    }
    step.result = 0;
    return step;
}

AttackStep_sub_80F1BC4 attack_front_column_step(Rec_attack_front_column_step_battleObj *battleObj,
                                                Rec_attack_front_column_step_aiVars *aiVars) {
    AttackStep_sub_80F1BC4 step;
    u32 timer;
    u32 remaining;

    if (aiVars->StepInitialized == 0) {
        /* First frame of the attack: lock the element, start the animation, hit the column and play the sound */
        call_PlaySoundEffect_result_sub_80F1BC4 sound;

        aiVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = ANIM_FRONT_COLUMN_ATTACK;
        attackFrontColumn((BattleObject *)battleObj, (AIAttackVars *)aiVars);
        sound = call_PlaySoundEffect_sub_80F1BC4(SOUND_FRONT_COLUMN_ATTACK, SOUND_PARAM_NONE);
        aiVars->StepTimer = ATTACK_WAIT_FRAMES_battle_attackFrontColumnStep_80F1BC4;

        step = flags_from_carry_overflow(sound.c, sound.v);
        step.result = ATTACK_WAIT_FRAMES_battle_attackFrontColumnStep_80F1BC4;
        return step;
    }

    /* Attack in progress: count the step timer down; when it runs out, move on to the next step */
    timer = aiVars->StepTimer;
    remaining = timer - 1;
    aiVars->StepTimer = remaining;
    step.flagLhs = timer;
    step.flagRhs = 1;

    if ((s32)remaining > 0) {
        step.result = remaining;
    } else {
        aiVars->StepAndInitFlag = ATTACK_STEP_AFTER_WAIT_battle_attackFrontColumnStep_80F1BC4;
        step.result = ATTACK_STEP_AFTER_WAIT_battle_attackFrontColumnStep_80F1BC4;
    }
    return step;
}

Next battle_attackFrontColumnStep_80F1BC4(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    attack_front_column_step(G(Rec_attack_front_column_step_battleObj, R5), G(Rec_attack_front_column_step_aiVars, R7));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTimer ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    STEP_ANIM_ai_attackStepTimer = 7,
    STEP_DURATION = 0x14,
    KEEP_ALL_BITS_ai_attackStepTimer = -1,
};

/* One attack step: on the first frame, start the animation and a 20-frame timer;
 * afterwards count the timer down, and when it runs out reset the animation and
 * leave the attack state. StepInitialized doubles as the "step started" marker. */
AttackStepResult_ai_attackStepTimer attack_step_timer_ai_attackStepTimer(BattleObject *object,
                                                                         AIAttackVars *attack_vars,
                                                                         u32 incoming_ai_data, bool carry,
                                                                         bool overflow) {
    AttackStepResult_ai_attackStepTimer step = {0,     incoming_ai_data, KEEP_ALL_BITS_ai_attackStepTimer, 0, 0,
                                                carry, overflow};

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = STEP_ANIM_ai_attackStepTimer;
        attack_vars->StepTimer = STEP_DURATION;
        step.value = STEP_DURATION;
        return step;
    }

    u32 timer = attack_vars->StepTimer;
    u32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;
    if ((s32)remaining > 0) {
        step.value = remaining;
        step.carry = timer >= 1;
        step.overflow = false; /* a 16-bit timer minus one cannot overflow */
        return step;
    }

    object->CurAnim = 0;
    ExitAttackResult exit_result = exit_attack_state_object_exitAttackState(object);
    step.ai_data = exit_result.ai_or_collision_data;
    step.keep_mask = exit_result.keep_mask;
    step.object_flags = exit_result.object_flags;
    step.ai_data_copy = exit_result.ai_data;
    step.carry = exit_result.carry != 0;
    step.overflow = false;
    return step;
}

/* ai_attackStepTimer(r5 = battle object, r7 = attack vars) -> r0-r3, flags */
Next ai_attackStepTimer(void) {
    AttackStepResult_ai_attackStepTimer step = attack_step_timer_ai_attackStepTimer(
        G(BattleObject, R5), G(AIAttackVars, R7), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = step.value;
    R1 = step.ai_data;
    R2 = (R2 & step.keep_mask) | step.object_flags, R3 = (R3 & step.keep_mask) | step.ai_data_copy;
    SET_FLAGS_NZ(step.value);
    cpu.c = step.carry;
    cpu.v = step.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementState_80F1C1C ── */
/* the handlers of off_80F1C30 (typed functions, called directly) */
WoodAttackStep wood_attack_state(u32 incomingBoost, BattleObject *attackerObj, AIAttackVars *attackVars);
DashTickResult dash_across_panels_tick(BattleObject *obj, Rec_setup_dash_attack_vars *attack);
void step_repeat_element_panel_attack(BattleObject *object, AIAttackVars *attack);
AttackStepResult_sub_80F1D6C update_attack_step_sub_80F1D6C(BattleObject *obj, AIAttackVars *vars, u32 despawnValue,
                                                            bool carry, bool overflow);
StrikeStepResult_ai_attackTeleportToStrike teleport_to_strike(BattleObject *obj, AIAttackVars *attack,
                                                              u32 collisionData, u32 objectFlags,
                                                              CollisionPanelsResult *panels);
void windup_step_idle(BattleObject *object, AIAttackVars *attack);
/* aiAttack_dispatchHitElementState_80F1C1C: 080F1C1C-080F1C48 THUMB */

/* Selectors of off_80F1C30 (a byte offset; the ROM words, in order: 0x080f1c49, 0x080f1c79, 0x080f1d31, 0x080f1d6d, 0x080f1d9b, 0x080f1de5). */
enum {
    RUN_AI_WOOD_ATTACK_STATE = 0,
    RUN_AI_ATTACK_DASH_ACROSS_PANELS_TICK_80F1C78 = 4,
    RUN_AI_STEP_REPEAT_ELEMENT_PANEL_ATTACK = 8,
    RUN_AI_ATTACK_WAIT4_FRAMES_THEN_SET_STATE10_80F1D6C = 12,
    RUN_AI_ATTACK_TELEPORT_TO_STRIKE = 16,
    RUN_AI_ATTACK_WINDUP_STEP_IDLE20 = 20,
};

/* Looks up the hit-element state handler for this attack's AttackStep byte and runs it.
 * The A_off_80F1C30 is indexed by the raw byte, not by element * 4, because the original ldr has no shift. */
static void dispatch_hit_element_state(u8 *attack_vars, BattleObject *attackerObj, AIAttackVars *attackVars,
                                       Rec_setup_dash_attack_vars *attack) {
    u32 element = *attack_vars;
    switch (element) {
    case RUN_AI_WOOD_ATTACK_STATE:
        wood_attack_state(0, attackerObj, attackVars);
        break;
    case RUN_AI_ATTACK_DASH_ACROSS_PANELS_TICK_80F1C78:
        dash_across_panels_tick(attackerObj, attack);
        break;
    case RUN_AI_STEP_REPEAT_ELEMENT_PANEL_ATTACK:
        step_repeat_element_panel_attack(attackerObj, attackVars);
        break;
    case RUN_AI_ATTACK_WAIT4_FRAMES_THEN_SET_STATE10_80F1D6C:
        update_attack_step_sub_80F1D6C(attackerObj, attackVars, 0, false, false);
        break;
    case RUN_AI_ATTACK_TELEPORT_TO_STRIKE: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        teleport_to_strike(attackerObj, attackVars, 0, 0, &panels);
        break;
    }
    case RUN_AI_ATTACK_WINDUP_STEP_IDLE20:
        windup_step_idle(attackerObj, attackVars);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b500) */
        break;
    }
}

/* r7 = attack vars. The handler's r0-r1, flags, and lr are left as the handler set them.
 * r7 is restored to its entry value, as the original's pop {r7,pc} does. */
Next aiAttack_dispatchHitElementState_80F1C1C(void) {
    u32 saved_r4 = R4;
    u32 attack_vars = R7;
    dispatch_hit_element_state(G(u8, attack_vars), G(BattleObject, R5), G(AIAttackVars, R7),
                               G(Rec_setup_dash_attack_vars, R7));
    R7 = attack_vars;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiWoodAttackState ── */
/* aiWoodAttackState (080F1C48): wood attack AI state. First frame (StepInitialized == 0): switch the
 * attack to the wood element, add the element boost to the damage, start the attack animation, and arm
 * the step timer. Later frames: count the step timer down; when it runs out, set AttackStep to wood.
 * Comparing (0 - 1) also gives C=0 and V=0, so the adapter can use the same compare sequence for both
 * paths. */
enum { ATTACK_ELEMENT_WOOD = 4, WOOD_ATTACK_SECOND_BOOST = 9, WOOD_ATTACK_STEP_FRAMES = 12 };

WoodAttackStep wood_attack_state(u32 incomingBoost, BattleObject *attackerObj, AIAttackVars *attackVars) {
    WoodAttackStep out;
    out.elementBoost = incomingBoost;

    if (attackVars->StepInitialized == 0) {
        /* First frame of the wood attack. */
        u32 damage = attackVars->Damage;
        u32 boost = attackVars->AttackBoost;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->Damage = damage + boost;
        attackVars->AttackBoost2 = WOOD_ATTACK_SECOND_BOOST;
        attackerObj->CurAnim = CUR_ANIM_STEP_BACK;
        attackVars->StepTimer = WOOD_ATTACK_STEP_FRAMES;

        out.stepValue = WOOD_ATTACK_STEP_FRAMES;
        out.elementBoost = boost;
        out.cmpLeft = 0; /* 0 - 1: C = 0, V = 0 */
        out.nzResult = WOOD_ATTACK_STEP_FRAMES;
        return out;
    }

    /* Later frames: count the step timer down. */
    {
        u32 timer = attackVars->StepTimer;
        s32 remaining = timer - 1;
        attackVars->StepTimer = remaining;

        out.cmpLeft = timer; /* the flags of timer - 1 */
        if (remaining > 0) {
            /* Timer still running: the flags come from the subtraction. */
            out.stepValue = remaining;
            out.nzResult = remaining;
        } else {
            /* Timer expired: the flags come from the element value. */
            attackVars->StepAndInitFlag = ATTACK_ELEMENT_WOOD;
            out.stepValue = ATTACK_ELEMENT_WOOD;
            out.nzResult = ATTACK_ELEMENT_WOOD;
        }
    }
    return out;
}

Next aiWoodAttackState(void) {
    WoodAttackStep s = wood_attack_state(R1, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dashAcrossPanelsTick_80F1C78 ── */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames);
DashSetupResult setup_dash(u32 speed_factor, BattleObject *object, Rec_setup_dash_attack_vars *attack_vars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
LinkedChildSpawn_80E7896 spawn_linked_child_80E7896(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
void spawn_ai_attack_hitbox(u32 panel_x, u32 panel_y, BattleObject *attacker,
                            Rec_spawn_ai_attack_hitbox_attack_vars *attack_vars);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    DASH_SPEED_FACTOR = 0x40000,
    DASH_INVULNERABLE_FRAMES = 0xFFFF,
    DASH_START_SOUND = 0x1C0,
    DASH_END_SOUND = 0xE5,
    DASH_CHILD_Z = 0xA00,
    DASH_CHILD_PARAMS = 0xA00,
    DASH_STEP_BLOCKED = 0xC /* attack step when the dash cannot go on; not a transformation intro */
};

/* First tick: reserve the current panel, make the attacker unslidable and
 * invulnerable, set up the dash and spawn the linked child object. */
static void dash_start(BattleObject *obj, Rec_setup_dash_attack_vars *attack) {
    AIAttackVars *vars = (AIAttackVars *)attack;

    vars->StepInitialized = AI_STEP_INITIALIZED; /* marks the dash as started */
    obj->CurAnim = CUR_ANIM_PANEL_MOVE;

    u8 panel_x = obj->PanelX;
    u8 panel_y = obj->PanelY;
    obj->FuturePanelX = panel_x;
    obj->FuturePanelY = panel_y;
    reserve_panel(panel_x, panel_y, (ObjectHeader *)obj);

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
    set_invulnerable_time_object_setInvulnerableTime(obj, DASH_INVULNERABLE_FRAMES);

    DashSetupResult dash = setup_dash(DASH_SPEED_FACTOR, obj, attack);
    play_sound_effect(DASH_START_SOUND, dash.scale);

    /* the child's position arguments are the values the dash setup left behind */
    LinkedChildSpawn_80E7896 child =
        spawn_linked_child_80E7896(dash.remainder, dash.scale, DASH_CHILD_Z, DASH_CHILD_PARAMS, obj);
    *(u32 *)&vars->ScratchVar = (uintptr_t)child.spawned.object;
}

/* Later ticks: move along X, drop a hitbox on each newly entered panel, and
 * end the dash when the next panel is not allowed or the step timer runs out. */
static void dash_move(BattleObject *obj, Rec_setup_dash_attack_vars *attack) {
    AIAttackVars *vars = (AIAttackVars *)attack;
    u8 old_panel_x = obj->PanelX;
    u32 *x_position = (u32 *)&obj->X; /* the whole position word */

    *x_position += obj->XVelocity;

    PanelPosition_convertXYToPanelXY_800E258 panel = position_to_panel(*x_position, *(s32 *)&obj->YFraction);
    if (panel.column != old_panel_x) {
        spawn_ai_attack_hitbox(panel.column, panel.row, obj, (Rec_spawn_ai_attack_hitbox_attack_vars *)attack);
    }

    /* one filter per alliance */
    const DashPanelFilter *filters = dash_panel_filters;
    const DashPanelFilter *filter = &filters[obj->Alliance];
    if (check_panel_flags(panel.column, panel.row, filter->required, filter->forbidden).result == 0) {
        /* halfword store: sets the step and clears the started mark */
        *(u16 *)&vars->AttackStep = DASH_STEP_BLOCKED;
        return;
    }

    update_object_panels(obj);
    CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(obj);

    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    play_sound_effect(DASH_END_SOUND, collision.old_x);
    *(u16 *)&vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
}

DashTickResult dash_across_panels_tick(BattleObject *obj, Rec_setup_dash_attack_vars *attack) {
    if (((AIAttackVars *)attack)->StepInitialized == 0) {
        dash_start(obj, attack);
    } else {
        dash_move(obj, attack);
    }
    return (DashTickResult){0}; /* no caller reads the result */
}

/* aiAttack_dashAcrossPanelsTick_80F1C78(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_dashAcrossPanelsTick_80F1C78(void) {
    u32 saved_r4 = R4;
    DashTickResult result = dash_across_panels_tick(G(BattleObject, R5), G(Rec_setup_dash_attack_vars, R7));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_stepRepeatElementPanelAttack ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
void attack_random_panel(BattleObject *object, AIAttackVars *vars);

enum { PANEL_ATTACK_SHAKE_FRAMES = 0x14, PANEL_ATTACK_END_STEP = 0xC };

/* One frame of a repeated attack on random panels: attack and shake the camera, wait, then attack again until
 * AttackBoost2 runs out. */
void step_repeat_element_panel_attack(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        attack_random_panel(object, attack);
        camera_initShakeEffect(1, PANEL_ATTACK_SHAKE_FRAMES);
        attack->StepTimer = PANEL_ATTACK_SHAKE_FRAMES;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left > 0) {
        return;
    }
    s32 attacks_left = attack->AttackBoost2 - 1;
    attack->AttackBoost2 = attacks_left;
    if (attacks_left > 0) {
        attack->StepInitialized = 0;
    } else {
        attack->StepAndInitFlag = PANEL_ATTACK_END_STEP;
    }
}

/* ai_stepRepeatElementPanelAttack(r5 = battle object, r7 = attack vars) */
Next ai_stepRepeatElementPanelAttack(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    step_repeat_element_panel_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_wait4FramesThenSetState10_80F1D6C ── */
SetWordResult request_object_despawn(BattleObject *object, u32 previousValue);

enum {
    WAIT_ANIM_sub_80F1D6C = 4,   /* animation shown while waiting */
    WAIT_FRAMES_sub_80F1D6C = 4, /* length of the wait */
    NEXT_ATTACK_STATE = 0x10     /* attack state entered when the wait ends */
};

/* Run one frame of the attack. The first frame sets up the wait and despawns the
 * scratch object, if any; later frames count the step timer down. */
AttackStepResult_sub_80F1D6C update_attack_step_sub_80F1D6C(BattleObject *obj, AIAttackVars *vars, u32 despawnValue,
                                                            bool carry, bool overflow) {
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = WAIT_ANIM_sub_80F1D6C;
        vars->StepTimer = WAIT_FRAMES_sub_80F1D6C;

        /* the scratch variable holds a whole object pointer in this attack */
        BattleObject *scratchObject = *(BattleObject **)&vars->ScratchVar;
        u32 scratchValue = (uintptr_t)scratchObject;
        u32 flagsValue = scratchValue;
        if (scratchObject != NULL) {
            SetWordResult despawn = request_object_despawn(scratchObject, despawnValue);
            despawnValue = despawn.outValue;
            flagsValue = despawn.flagValue;
        }
        return (AttackStepResult_sub_80F1D6C){scratchValue, despawnValue, flagsValue, carry, overflow};
    }

    u32 timer = vars->StepTimer;
    u32 remaining = timer - 1;
    vars->StepTimer = remaining;

    /* carry/overflow of timer - 1; a halfword timer can never overflow */
    bool noBorrow = timer >= 1;
    if ((s32)remaining > 0) {
        return (AttackStepResult_sub_80F1D6C){remaining, despawnValue, remaining, noBorrow, false};
    }

    /* halfword store: sets the new state and clears the started marker after it */
    *(u16 *)&vars->AttackStep = NEXT_ATTACK_STATE;
    return (AttackStepResult_sub_80F1D6C){NEXT_ATTACK_STATE, despawnValue, NEXT_ATTACK_STATE, noBorrow, false};
}

Next aiAttack_wait4FramesThenSetState10_80F1D6C(void) {
    AttackStepResult_sub_80F1D6C r =
        update_attack_step_sub_80F1D6C(G(BattleObject, R5), G(AIAttackVars, R7), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackTeleportToStrike ── */
void set_coordinates_from_panels(BattleObject *battleObject);
void clear_invulnerable_time(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

enum {
    /* Animation shown while the strike winds up. CUR_ANIM_ANIM_WAIT is not used: the wait here
     * is timed by StepTimer, and the value only picks the animation. */
    STRIKE_WINDUP_ANIM = 3,
    STRIKE_WINDUP_FRAMES = 9,
    /* Attack step that signals the strike. AI_ATTACK_STEP_COUNTDOWN is not used: this is not a
     * wait phase. */
    STRIKE_ATTACK_STEP_ai_attackTeleportToStrike = 0x14,
    /* The two ObjectFlags1 bits cleared after the teleport. */
    FIRST_CLEARED_OBJECT_FLAG = 0x40,
    SECOND_CLEARED_OBJECT_FLAG = 1 << 22,
};

/* Result of one step of the teleport-to-strike attack.
 * The condition flags are those of CMP(cmpA, cmpB), which gives the same N, Z, C and V as the
 * original's last flag-setting instructions. */

/* First step: move the attacker onto its reserved panel and start the strike animation.
 * Later steps: count the step timer down, and when it runs out set the attack step.
 * collisionData and objectFlags come back unchanged on the later steps. */
StrikeStepResult_ai_attackTeleportToStrike teleport_to_strike(BattleObject *obj, AIAttackVars *attack,
                                                              u32 collisionData, u32 objectFlags,
                                                              CollisionPanelsResult *panels) {
    StrikeStepResult_ai_attackTeleportToStrike res;
    u32 timer;
    u32 newTimer;

    res.collisionData = collisionData;
    res.objectFlags = objectFlags;

    if (attack->StepInitialized == 0) {
        /* Mark the attack as started, then move to the future panel. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        u32 futureX = obj->FuturePanelX;
        u32 futureY = obj->FuturePanelY;
        obj->PanelX = futureX;
        obj->PanelY = futureY;

        remove_panel_reserve(futureX, futureY, (uintptr_t)obj);
        set_coordinates_from_panels(obj);
        *panels = update_collision_panels_object_updateCollisionPanels(obj);
        clear_object_flags(FIRST_CLEARED_OBJECT_FLAG, obj);
        ObjectFlagsResult cleared = clear_object_flags(SECOND_CLEARED_OBJECT_FLAG, obj);
        clear_invulnerable_time(obj);

        obj->CurAnim = STRIKE_WINDUP_ANIM;
        attack->StepTimer = STRIKE_WINDUP_FRAMES;

        res.value = STRIKE_WINDUP_FRAMES;
        res.collisionData = cleared.collision_data;
        res.objectFlags = cleared.flags;
        /* N, Z, C and V all clear: 0 - (0 - frames) borrows and does not overflow. */
        res.cmpA = 0;
        res.cmpB = -STRIKE_WINDUP_FRAMES;
        return res;
    }

    /* Later steps: count the timer down. */
    timer = attack->StepTimer;
    newTimer = timer - 1;
    attack->StepTimer = newTimer;

    res.value = newTimer;
    res.cmpA = timer;
    res.cmpB = 1;
    if ((s32)newTimer > 0) {
        return res; /* timer still running */
    }

    /* Timer expired: one 16-bit store sets the attack step and clears the step-initialized flag
     * after it, which unmarks the attack as started. */
    *(u16 *)&attack->AttackStep = STRIKE_ATTACK_STEP_ai_attackTeleportToStrike;
    res.value = STRIKE_ATTACK_STEP_ai_attackTeleportToStrike;
    /* N and Z are clear; C and V stay those of the timer subtraction. */
    if (timer >= 1) {
        res.cmpA = STRIKE_ATTACK_STEP_ai_attackTeleportToStrike; /* C set, V clear */
        res.cmpB = 0;
    } else {
        res.cmpA = STRIKE_ATTACK_STEP_ai_attackTeleportToStrike - 1; /* C clear, V clear */
        res.cmpB = -1;
    }
    return res;
}

/* ai_attackTeleportToStrike: 080F1D9A-080F1DE4 THUMB, bn6f asm31.s:135657 */
Next ai_attackTeleportToStrike(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 returnAddr = LR, savedR4 = R4, savedR6 = R6;
    StrikeStepResult_ai_attackTeleportToStrike res =
        teleport_to_strike(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2, &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R0 = res.value, R1 = res.collisionData, R2 = res.objectFlags;
    R4 = savedR4, R6 = savedR6;
    LR = returnAddr;
    SET_FLAGS_CMP(res.cmpA, res.cmpB);
    RETURN_TO_CALLER();
}

/* ── ai_attackWindupStepIdle20 ── */
enum { WINDUP_IDLE_FRAMES = 0x14 };

/* Last step of an attack: the object goes back to its idle animation and waits for a fixed time. Then it leaves the attack state. */
void windup_step_idle(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attack->StepTimer = WINDUP_IDLE_FRAMES;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        exit_attack_state_object_exitAttackState(object);
    }
}

/* ai_attackWindupStepIdle20(r5 = battle object, r7 = attack vars) */
Next ai_attackWindupStepIdle20(void) {
    windup_step_idle(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackFrontColumn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackFrontColumn(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_ai_attackFrontColumn(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

SpawnColumnResult spawn_column_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             u32 damage, Rec_spawn_column_attack_object_parent *parent);

enum {
    SPAWN_PARAMS_ENTRY_BYTES = 2 /* byte stride of the per-row entries in the spawn parameter table */
};

/* Check the three panels in the attacker's front column (rows -1, 0, +1). Each valid panel
 * gets a column attack, using the per-row spawn parameters from the lookup table. */
void attackFrontColumn(BattleObject *attacker, AIAttackVars *attackVars) {
    s32 row;

    for (row = -1; row <= 1; row++) {
        u32 panelX = call_object_getFrontDirection_ai_attackFrontColumn(attacker) + attacker->PanelX;
        u32 panelY = attacker->PanelY + row;

        if (call_object_isValidPanel_ai_attackFrontColumn(panelX, panelY) != 0) {
            u32 tableOffset = (row + 1) * SPAWN_PARAMS_ENTRY_BYTES;
            u32 element = attackVars->HitElementFlags;
            u32 spawnParams = byte_80F1E48[tableOffset / sizeof(*byte_80F1E48)];
            u32 damage = attackVars->DamageAndExtraDamage;

            /* the table offset is also passed on as the spawn height */
            spawn_column_attack_object(panelX, panelY, element, tableOffset, spawnParams, damage,
                                       (Rec_spawn_column_attack_object_parent *)attacker);
        }
    }
}

/* ai_attackFrontColumn: r5 = attacker object, r7 = attack vars. */
Next ai_attackFrontColumn(void) {
    u32 saved_r4 = R4, saved_r6 = R6; /* the original pushes and pops them */
    attackFrontColumn(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_setupDash ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_setupDash(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum {
    ALLIANCE_0_TARGET_COLUMN = 6, /* far edge of the field for alliance 0 */
    ALLIANCE_1_TARGET_COLUMN = 1, /* far edge of the field for alliance 1 */
    DASH_PANEL_WIDTH = 0x28 << 16 /* distance covered per panel column (16.16 fixed point) */
};

/* ai_setupDash: starts a dash. Sets the object's X velocity to its facing
 * direction times the speed factor, and sets the dash step timer to
 * distance * DASH_PANEL_WIDTH / speed, where distance runs from the object's
 * panel column to the far edge column of the opposing side. */

DashSetupResult setup_dash(u32 speed_factor, BattleObject *object, Rec_setup_dash_attack_vars *attack_vars) {
    /* Velocity: facing direction (-1, 0 or 1) times the speed factor. */
    u32 facing = call_object_getFrontDirection_ai_setupDash(object);
    object->XVelocity = facing * speed_factor;

    /* The target column depends on the side. */
    s32 target_column = (object->Alliance == 0) ? ALLIANCE_0_TARGET_COLUMN : ALLIANCE_1_TARGET_COLUMN;
    s32 distance = target_column - object->PanelX;
    if (distance < 0) {
        distance = -distance;
    }

    /* Step timer = distance * panel width / speed, as the BIOS signed Div
     * computes it (truncating quotient, remainder with the dividend's sign).
     * A zero speed factor would hang the BIOS Div; here it is undefined. */
    const u32 scale = DASH_PANEL_WIDTH;
    u32 product = distance * scale;
    s32 divisor = speed_factor;
    s32 step_timer = (s32)product / divisor;
    s32 remainder = (s32)product % divisor;
    attack_vars->StepTimer = step_timer;

    DashSetupResult result;
    result.remainder = remainder;
    result.scale = scale;
    return result;
}

/* ai_setupDash(r0 = speed factor, r5 = object, r7 = AI attack vars) -> r1, r2 */
Next ai_setupDash(void) {
    DashSetupResult out = setup_dash(R0, G(BattleObject, R5), G(Rec_setup_dash_attack_vars, R7));
    R1 = out.remainder;
    R2 = out.scale;
    RETURN_TO_CALLER();
}

/* ── object_spawnAIAttackHitbox ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    AI_HITBOX_SPAWN_PARAMS = 0x6050A01, /* packed spawn parameter word of the AI attack's collision region */
    AI_HITBOX_ATTACK_PARAM = 0x63       /* fixed value handed to the region spawner along with the damage */
};

/* Spawn the collision region of an AI attack on the given panel. The attack's
 * InitFlag is passed as the region's element, and the attacker is the template
 * object. */
void spawn_ai_attack_hitbox(u32 panel_x, u32 panel_y, BattleObject *attacker,
                            Rec_spawn_ai_attack_hitbox_attack_vars *attack_vars) {
    u32 element = attack_vars->InitFlag;

    spawn_collision_region_impl(panel_x, panel_y, element, 0, AI_HITBOX_SPAWN_PARAMS, attacker, attack_vars->Damage,
                                AI_HITBOX_ATTACK_PARAM);
}

/* object_spawnAIAttackHitbox(r0 = panel x, r1 = panel y, r5 = attacker, r7 = attack vars) */
Next object_spawnAIAttackHitbox(void) {
    spawn_ai_attack_hitbox(R0, R1, G(BattleObject, R5), G(Rec_spawn_ai_attack_hitbox_attack_vars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackRandomPanel ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
PositiveRngResult step_positive_rng(void);
AttackSpawnResult_object_spawnAttackObject spawn_attack_object_object_spawnAttackObject(u32 panelX, u32 panelY,
                                                                                        u32 element, u32 arg3, u32 arg4,
                                                                                        BattleObject *parent,
                                                                                        u32 damage);

enum {
    PANEL_LIST_SIZE_ai_attackRandomPanel = 24,
    /* a packed panel position: X in the low bits, Y from this bit up */
    PANEL_X_MASK_ai_attackRandomPanel = 7,
    PANEL_Y_SHIFT_ai_attackRandomPanel = 4,
    /* spawn parameters of the attack object: 0x0A in the low byte, the other three bytes 0 */
    ATTACK_SPAWN_PARAMS = 0x0A
};

/* Spawn the AI's attack object on a random panel, chosen among the panels (other than
 * the current one) that pass the filter for the attacker's alliance. */
void attack_random_panel(BattleObject *object, AIAttackVars *vars) {
    u8 panels[PANEL_LIST_SIZE_ai_attackRandomPanel];
    const Rec_off_80F1EF0 *filter = &off_80F1EF0[object->Alliance];
    u32 panelCount = get_other_panels_filtered(filter->unk_00, filter->unk_04, object, panels);

    /* No candidate panel: nothing is spawned. */
    if (panelCount == 0) {
        return;
    }

    u32 panel = panels[bios_divide(step_positive_rng().value, panelCount).remainder];

    /* The damage is passed on as the whole word that starts at the Damage field. */
    spawn_attack_object_object_spawnAttackObject(panel & PANEL_X_MASK_ai_attackRandomPanel,
                                                 panel >> PANEL_Y_SHIFT_ai_attackRandomPanel, vars->HitElementFlags, 0,
                                                 ATTACK_SPAWN_PARAMS, object, *(u32 *)&vars->Damage);
}

/* ai_attackRandomPanel(r5 = battle object, r7 = AI attack vars) */
Next ai_attackRandomPanel(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, vars = R7;
    attack_random_panel(G(BattleObject, object), G(AIAttackVars, vars));
    R4 = savedR4, R5 = object, R6 = savedR6, R7 = vars;
    RETURN_TO_CALLER();
}

/* ── ai_attackHitElementTickDispatch ── */
/* Table offsets held in AttackStep: which tick handler runs */
enum { TICK_SPAWN_LINKED_EFFECT = 0, TICK_RECOVERY = 4 };

typedef struct {
    u32 value;
    bool spawnStepRan; /* carry and overflow below come from the spawn step */
    bool carry;
    bool overflow;
} AttackStepTickResult;

LinkedEffectStepResult spawn_linked_effect_step(u32 incoming_x, u32 incoming_y, u32 spawn_param, BattleObject *attacker,
                                                AIAttackVars *attack_vars);
void tick_attack_recovery_ai_attackRecoveryTick(BattleObject *object, AIAttackVars *attack);

/* Run this frame's tick for the attack, chosen by its attack step:
 * the linked effect spawn step, or the recovery pause. */
static AttackStepTickResult tick_attack_by_attack_step(BattleObject *attacker, AIAttackVars *attackVars, u32 *x, u32 *y,
                                                       u32 *spawnParam, u32 *aiState) {
    /* AttackStep is already a byte offset into the table of code pointers */
    u32 hitElement = attackVars->AttackStep;
    u32 handler = off_80F1F2C[hitElement / sizeof(*off_80F1F2C)];
    AttackStepTickResult result = {hitElement, false, false, false};

    switch (hitElement) {
    case TICK_SPAWN_LINKED_EFFECT: {
        u32 savedAiState = *aiState;
        LinkedEffectStepResult step = spawn_linked_effect_step(handler, *y, *spawnParam, attacker, attackVars);

        *aiState = savedAiState;
        result.value = step.value;
        result.spawnStepRan = true;
        result.carry = step.carry;
        result.overflow = step.overflow;
        *x = step.x;
        *y = step.y;
        *spawnParam = step.z;
        break;
    }
    case TICK_RECOVERY:
        /* the handler address is what stays behind unless the recovery tick replaces it */
        *x = handler;
        tick_attack_recovery_ai_attackRecoveryTick(attacker, attackVars);
        break;
    default: /* past the end of the two-entry table: out of domain */
        break;
    }
    return result;
}

/* ai_attackHitElementTickDispatch(r5 = attacker, r7 = AIAttackVars); results are whatever the handler leaves */
Next ai_attackHitElementTickDispatch(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    AttackStepTickResult result =
        tick_attack_by_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R2, &R3, &R6);
    R0 = result.value;
    SET_FLAGS_NZ(result.value);
    cpu.c = (result.spawnStepRan && result.carry) || (!result.spawnStepRan && CARRY_FLAG());
    cpu.v = (result.spawnStepRan && result.overflow) || (!result.spawnStepRan && OVERFLOW_FLAG());
    R4 = savedR4, R5 = savedR5, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnLinkedEffectStep_80F1F34 ── */
ObjectFlip read_object_flip(BattleObject *obj);
LinkedCopyResult spawn_linked_copy(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                   BattleObject *parent, u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SPAWN_EFFECT_SOUND = 0xFF, /* sound played when the linked copy appears */
};

/* What the step leaves for its caller: the step's value, the carry and overflow flags
 * (N and Z follow the value) and the three position words. */

/* Attack step: on the first frame, start the attacker's animation, spawn the linked
 * copy and play the effect. On later frames, count down the step timer and move the
 * attack on when it runs out. The position words are the attacker's position on the
 * first frame and stay as passed in afterwards. */
LinkedEffectStepResult spawn_linked_effect_step(u32 incoming_x, u32 incoming_y, u32 spawn_param, BattleObject *attacker,
                                                AIAttackVars *attack_vars) {
    LinkedEffectStepResult result;

    /* The StepInitialized byte doubles as this step's "already started" marker. */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attacker->CurAnim = CUR_ANIM_RISING_SHOT;

        spawn_linked_copy(attacker->PanelX, attacker->PanelY, attack_vars->HitElementFlags, spawn_param, 0, attacker,
                          attack_vars->DamageAndExtraDamage);

        read_object_flip(attacker);

        result.x = attacker->XCoord;
        result.y = attacker->YCoord;
        result.z = attacker->ZCoord;
        SoundQueueFlags sound = play_sound_effect(SPAWN_EFFECT_SOUND, result.y);

        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_SELECT_PANEL;
        result.value = AI_ATTACK_STEP_TIMER_SELECT_PANEL;

        /* Carry and overflow stay as the sound call's addition left them. */
        u32 sum = sound.lhs + sound.rhs;
        result.carry = sum < sound.lhs;
        result.overflow = (((sound.lhs ^ sum) & (sound.rhs ^ sum)) >> 31) != 0;
        return result;
    }

    u32 timer = attack_vars->StepTimer;
    s32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;

    result.x = incoming_x;
    result.y = incoming_y;
    result.z = spawn_param;
    result.value = remaining;
    /* Carry and overflow come from the timer decrement, which cannot overflow. */
    result.carry = timer >= 1;
    result.overflow = false;

    if (remaining <= 0) {
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        result.value = AI_ATTACK_STEP_START;
    }
    return result;
}

/* ai_attackSpawnLinkedEffectStep_80F1F34(r3 = passed to the spawn, r5 = attacker,
 * r7 = attack vars) -> r0-r3, flags; r4 to r7 are preserved */
Next ai_attackSpawnLinkedEffectStep_80F1F34(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    LinkedEffectStepResult result = spawn_linked_effect_step(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.value, R1 = result.x, R2 = result.y, R3 = result.z;
    SET_FLAGS_NZ(result.value);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackRecoveryTick ── */
enum { RECOVERY_FRAMES = 0x1E };

/* Last step of an attack: the object goes back to its idle animation and waits for a fixed time. Then it leaves the attack state. */
void tick_attack_recovery_ai_attackRecoveryTick(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        attack->StepTimer = RECOVERY_FRAMES;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        exit_attack_state_object_exitAttackState(object);
    }
}

/* ai_attackRecoveryTick(r5 = battle object, r7 = attack vars) */
Next ai_attackRecoveryTick(void) {
    tick_attack_recovery_ai_attackRecoveryTick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchHitElementTick_80F1FA0 ── */
void aiWoodChargeAttack(BattleObject *battleObject, AIAttackVars *aiVars, u32 r2);
AttackStepResult_sub_80F2004 attack_step_sub_80F2004(u32 arg1, u32 arg2, u32 arg3, BattleObject *battle_obj,
                                                     AIAttackVars *attack_vars);
AttackStepResult_ai_attackTimedStep attack_timed_step(BattleObject *object, AIAttackVars *attackVars);

/* Byte offsets into the attack step table off_80F1FB4. */
enum { STEP_WOOD_CHARGE = 0, STEP_FRONT_PANEL_HIT = 4, STEP_TIMED = 8 };

/* The condition flags the dispatcher hands back to its caller. */
typedef struct {
    u32 zeroNegativeSource; /* value whose sign and zeroness give N and Z */
    bool carry;
    bool overflow;
    bool leftByHandler; /* the step reports no flags: keep those it left behind */
} AttackStepFlags;

/* Run the handler for the attack's current step. The step is stored as a byte
 * offset into the table at off_80F1FB4 (the disassembly names the field
 * AttackStep).
 * stepValue receives the step offset, then the handler's result if it has one.
 * handlerAddress receives the table entry of the step.
 * The flags are the handler's. */
static AttackStepFlags run_attack_step_sub_80F1FA0(BattleObject *object, AIAttackVars *attackVars, u32 *stepValue,
                                                   u32 *handlerAddress, u32 stepArg2, u32 stepArg3) {
    AttackStepFlags flags = {0, false, false, false};
    u32 stepOffset = attackVars->AttackStep;
    u32 handler = off_80F1FB4[stepOffset / sizeof(*off_80F1FB4)]; /* Attack step handler table in ROM */

    *stepValue = stepOffset;
    *handlerAddress = handler;

    switch (stepOffset) {
    case STEP_WOOD_CHARGE:
        aiWoodChargeAttack(object, attackVars, stepArg2);
        flags.leftByHandler = true;
        break;
    case STEP_FRONT_PANEL_HIT: {
        AttackStepResult_sub_80F2004 result = attack_step_sub_80F2004(handler, stepArg2, stepArg3, object, attackVars);
        u32 difference = result.cmp_a - result.cmp_b;

        *stepValue = result.ret_value;
        flags.zeroNegativeSource = result.zn_value;
        flags.carry = result.cmp_a >= result.cmp_b;
        flags.overflow = (((result.cmp_a ^ result.cmp_b) & (result.cmp_a ^ difference)) >> 31) != 0;
        break;
    }
    case STEP_TIMED: {
        AttackStepResult_ai_attackTimedStep result = attack_timed_step(object, attackVars);
        u32 sum = result.flags.lhs + result.flags.rhs;

        *stepValue = result.value;
        flags.zeroNegativeSource = sum;
        flags.carry = sum < result.flags.lhs;
        flags.overflow = ((~(result.flags.lhs ^ result.flags.rhs) & (result.flags.lhs ^ sum)) >> 31) != 0;
        break;
    }
    default:
        flags.leftByHandler = true; /* past the end of the table: never happens */
        break;
    }
    return flags;
}

/* ai_attackDispatchHitElementTick_80F1FA0(r5 = BattleObject, r7 = AIAttackVars) */
Next ai_attackDispatchHitElementTick_80F1FA0(void) {
    u32 savedR4 = R4, attackVars = R7;
    AttackStepFlags flags = run_attack_step_sub_80F1FA0(G(BattleObject, R5), G(AIAttackVars, R7), &R0, &R1, R2, R3);
    SET_FLAGS_NZ(flags.zeroNegativeSource |
                 (-(u32)flags.leftByHandler & (((u32)NEGATIVE_FLAG() << 31) | !ZERO_FLAG())));
    cpu.c = flags.carry | (flags.leftByHandler & CARRY_FLAG());
    cpu.v = flags.overflow | (flags.leftByHandler & OVERFLOW_FLAG());
    R7 = attackVars; /* the caller's attack vars pointer survives whatever the handler did */
    RETURN_TO_CALLER();
}

/* ── battle_aiWoodChargeAttack ── */
SpawnedBattleObject spawn_alliance_linked_effect(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnRowsResult spawn_row_collisions(BattleObject *object, u32 entry_r4, u32 entry_r6, u32 entry_r7);

enum { CHARGE_EFFECT_Z = 0xA00, CHARGE_EFFECT_PARAMS = 0xA00, WOOD_CHARGE_SOUND_battle_aiWoodChargeAttack = 0xAD };

/* Wood Charge attack AI step. The first frame (element not yet set) boosts the
 * attack, plays the charge effect and starts the step timer. Later frames count
 * the timer down and, when it runs out, set the attack step.
 * Every frame lays down the row collisions. stepArg2 is handed on to the spawned
 * charge effect. */
void aiWoodChargeAttack(BattleObject *battleObject, AIAttackVars *aiVars, u32 stepArg2) {
    if (aiVars->StepInitialized == 0) {
        u16 attackBoost = aiVars->AttackBoost;
        u16 damage = aiVars->Damage + attackBoost;

        /* Become a Wood-element attack and add the boost to the damage once. */
        aiVars->StepInitialized = AI_STEP_INITIALIZED;
        aiVars->Damage = damage;

        /* Play the charge animation on the attacker. */
        battleObject->CurAnim = CUR_ANIM_PANEL_MOVE;

        /* Spawn the charge effect and remember it in the scratch variable. */
        SpawnedBattleObject effect =
            spawn_alliance_linked_effect(attackBoost, stepArg2, CHARGE_EFFECT_Z, CHARGE_EFFECT_PARAMS, battleObject);
        aiVars->ScratchVarWord = (uintptr_t)effect.object;

        /* The sound parameter is what the effect spawn left behind. */
        play_sound_effect(WOOD_CHARGE_SOUND_battle_aiWoodChargeAttack, effect.neighbor_or_slot_mask);

        aiVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    } else {
        /* Count the charge down; once it expires, switch the attack step to Wood. */
        s32 timer = aiVars->StepTimer - 1;
        aiVars->StepTimer = timer;
        if (timer <= 0) {
            aiVars->StepAndInitFlag = AI_ATTACK_STEP_START;
        }
    }

    /* Spawn the row collisions for this object's alliance. The values it would
     * hand back unchanged are not used here. */
    spawn_row_collisions(battleObject, 0, 0, (uintptr_t)aiVars);
}

/* battle_aiWoodChargeAttack (0x080F1FC0): r2 r5 r7 -> r4, r6, r7.
 * The original pushes r4 at entry and pops it on return, and keeps r6 and r7,
 * so all three are restored here after the calls. */
Next battle_aiWoodChargeAttack(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    aiWoodChargeAttack(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_frontPanelHitStepTick_80F2004 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkedSpawn spawn_linked_type4_object(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
typedef struct {
    u32 value;
    bool c;
    bool v;
} call_setRelatedObject1FromR5_result;
/* generated wrapper: setRelatedObject1FromR5 calls its typed function spawn_linked_type4_object directly (C values, no guest registers) */
static inline call_setRelatedObject1FromR5_result call_setRelatedObject1FromR5(u32 x, u32 y, u32 z, u32 params,
                                                                               BattleObject *parent) {
    LinkedSpawn result = spawn_linked_type4_object(x, y, z, params, parent);
    return (call_setRelatedObject1FromR5_result){(u32)(uintptr_t)result.spawned.object, false, false};
}

DestroyObjectResult_sub_80E8894 destroy_object_if_present(BattleObject *object, u32 previousStateWord);
typedef struct {
    bool z;
    bool n;
} call_sub_80E8894_result;
/* generated wrapper: battleObject_destroyIfPresent_80E8894 calls its typed function destroy_object_if_present directly (C values, no guest registers) */
static inline call_sub_80E8894_result call_sub_80E8894(BattleObject *object) {
    DestroyObjectResult_sub_80E8894 result = destroy_object_if_present(object, 0);
    return (call_sub_80E8894_result){result.flagValue == 0, (s32)result.flagValue < 0};
}

CollisionRegionResult spawn_front_panel_collision(BattleObject *object, AIAttackVars *attackVars);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool z;
    bool n;
    bool c;
    bool v;
} call_PlaySoundEffect_result_sub_80F2004;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_sub_80F2004 call_PlaySoundEffect_sub_80F2004(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_sub_80F2004){
        (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0,
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

/* aiAttack_frontPanelHitStepTick_80F2004: one step of an AI attack. Element 0 starts the attack.
 * Otherwise the step timer counts down: on the cue frame the front-panel collision spawns and its sound
 * plays, and when the timer runs out the attack step is set. Each path returns operands that reproduce
 * whichever instruction set the flags last on that path. */

enum {
    ATTACK_SPAWN_PARAMS_sub_80F2004 = 10,  /* params of the linked object spawned at the start */
    ATTACK_START_TIMER_sub_80F2004 = 0x28, /* step timer length in frames */
    ATTACK_CUE_TIMER = 0x1E,               /* timer value at which the collision spawns */
    ATTACK_CUE_SOUND = 0x7C + 0xFF,        /* front-panel cue sound effect ID */
    ATTACK_STEP_sub_80F2004 = 8
};

/* Compare operands that give a wanted carry and overflow. */
#define CMP_MOST_NEGATIVE_aiAttack_frontPanelHitStepTick_80F2004 0x80000000u /* minus 1: carry and overflow */
#define CMP_MOST_POSITIVE_aiAttack_frontPanelHitStepTick_80F2004 0x7FFFFFFFu /* minus all ones: overflow only */
#define CMP_ALL_ONES_aiAttack_frontPanelHitStepTick_80F2004                                                            \
    0xFFFFFFFFu                 /* subtrahend that overflows the most positive value */
#define CMP_ABOVE_SUBTRAHEND 2u /* minus 1: carry only */
/* A value that only has the sign bit, for a negative, non-zero result. */
#define NEGATIVE_RESULT 0x80000000u

typedef struct {
    u32 a;
    u32 b;
} CmpOperands_sub_80F2004;

static CmpOperands_sub_80F2004 cmp_operands_for_cv_sub_80F2004(bool carry_flag, bool overflow_flag) {
    CmpOperands_sub_80F2004 ops;
    if (overflow_flag) {
        ops.a = carry_flag ? CMP_MOST_NEGATIVE_aiAttack_frontPanelHitStepTick_80F2004
                           : CMP_MOST_POSITIVE_aiAttack_frontPanelHitStepTick_80F2004;
        ops.b = carry_flag ? 1u : CMP_ALL_ONES_aiAttack_frontPanelHitStepTick_80F2004;
    } else {
        ops.a = carry_flag ? CMP_ABOVE_SUBTRAHEND : 0u;
        ops.b = 1u;
    }
    return ops;
}

static u32 zn_operand_for(bool zero_flag, bool negative_flag) {
    if (zero_flag) {
        return 0;
    }
    return negative_flag ? NEGATIVE_RESULT : 1u;
}

/* Element was 0: start the attack. */
static AttackStepResult_sub_80F2004 attack_start(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *battle_obj,
                                                 AIAttackVars *attack_vars) {
    AttackStepResult_sub_80F2004 res;
    call_setRelatedObject1FromR5_result setup;
    CmpOperands_sub_80F2004 cv;
    BattleObject *spawned;

    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    battle_obj->CurAnim = CUR_ANIM_PANEL_WAIT;
    setup = call_setRelatedObject1FromR5(spawn_x, spawn_y, spawn_z, ATTACK_SPAWN_PARAMS_sub_80F2004, battle_obj);
    attack_vars->AiAttackParamWord = setup.value;
    attack_vars->StepTimer = ATTACK_START_TIMER_sub_80F2004;
    spawned = attack_vars->ScratchObject;

    cv = cmp_operands_for_cv_sub_80F2004(setup.c, setup.v);
    res.cmp_a = cv.a;
    res.cmp_b = cv.b;
    res.ret_value = (uintptr_t)spawned;

    if (spawned == NULL) {
        res.zn_value = 0;
    } else {
        call_sub_80E8894_result destroyed = call_sub_80E8894(spawned);
        res.zn_value = zn_operand_for(destroyed.z, destroyed.n);
    }
    return res;
}

/* Element was set: count the timer down and act on it. */
static AttackStepResult_sub_80F2004 attack_countdown(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    AttackStepResult_sub_80F2004 res;
    CmpOperands_sub_80F2004 cv;
    u32 timer = attack_vars->StepTimer - 1;

    attack_vars->StepTimer = timer;

    if (timer == ATTACK_CUE_TIMER) {
        /* Cue frame: spawn the front-panel collision, then play its sound.
         * The sound parameter is the panel row the spawn reported. */
        CollisionRegionResult spawn = spawn_front_panel_collision(battle_obj, attack_vars);
        call_PlaySoundEffect_result_sub_80F2004 sound =
            call_PlaySoundEffect_sub_80F2004(ATTACK_CUE_SOUND, spawn.panel_y);

        cv = cmp_operands_for_cv_sub_80F2004(sound.c, sound.v);
        res.cmp_a = cv.a;
        res.cmp_b = cv.b;
        res.zn_value = zn_operand_for(sound.z, sound.n);
        res.ret_value = ATTACK_CUE_SOUND;
        return res;
    }

    res.cmp_a = timer;
    res.cmp_b = 0;
    res.zn_value = timer;
    res.ret_value = timer;

    if ((s32)timer <= 0) {
        /* Timer expired: set the attack step. */
        attack_vars->StepAndInitFlag = ATTACK_STEP_sub_80F2004;
        res.ret_value = ATTACK_STEP_sub_80F2004;
        res.zn_value = ATTACK_STEP_sub_80F2004;
    }
    return res;
}

AttackStepResult_sub_80F2004 attack_step_sub_80F2004(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *battle_obj,
                                                     AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        return attack_start(spawn_x, spawn_y, spawn_z, battle_obj, attack_vars);
    }
    return attack_countdown(battle_obj, attack_vars);
}

Next aiAttack_frontPanelHitStepTick_80F2004(void) {
    u32 saved_r4 = R4;
    AttackStepResult_sub_80F2004 res = attack_step_sub_80F2004(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackTimedStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
typedef struct {
    bool carry;
    bool overflow;
} call_object_exitAttackState_result_ai_attackTimedStep;
/* generated wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline call_object_exitAttackState_result_ai_attackTimedStep call_object_exitAttackState_ai_attackTimedStep(
    BattleObject *battle_object) {
    ExitAttackResult result = exit_attack_state_object_exitAttackState(battle_object);
    return (call_object_exitAttackState_result_ai_attackTimedStep){
        (u32)(0u - result.carry) + (u32)result.carry < (u32)(0u - result.carry),
        ((~((u32)(0u - result.carry) ^ (u32)result.carry) &
          ((u32)(0u - result.carry) ^ ((u32)(0u - result.carry) + (u32)result.carry))) >>
         31) != 0};
}

u32 set_attack_param_cooldown(BattleObject *attackParams, u32 *cooldown);
typedef struct {
    bool zero;
    bool negative;
} call_ai_setAttackParamCooldown_result;
/* generated wrapper: ai_setAttackParamCooldown calls its typed function set_attack_param_cooldown directly (C values, no guest registers) */
static inline call_ai_setAttackParamCooldown_result call_ai_setAttackParamCooldown(u32 attackParams) {
    u32 cooldown = 0;
    u32 result = set_attack_param_cooldown(G(BattleObject, attackParams), &cooldown);
    return (call_ai_setAttackParamCooldown_result){result == 0, (s32)result < 0};
}

static const u32 OPERAND_SIGN_BIT = 0x80000000u;
static const u32 OPERAND_BIT_30 = 0x40000000u;
static const u32 OPERAND_TOP_TWO_BITS = 0xC0000000u;
static const u32 OPERAND_ALL_BITS = 0xFFFFFFFFu;
static const u32 OPERAND_TWO = 2u;
static const u32 ATTACK_STEP_ENTRY_RESULT = 0x1E;

/* ai_attackTimedStep: takes the battle object, the AI attack vars and the exit argument, returns the
 * result value and flags nz c v. */

static AddFlagOperands_ai_attackTimedStep flag_operands(bool n, bool z, bool carry, bool overflow) {
    AddFlagOperands_ai_attackTimedStep f;

    if (z) {
        if (!carry) {
            f.lhs = 0;
            f.rhs = 0; /* 0 + 0: Z, no carry */
        } else if (overflow) {
            f.lhs = OPERAND_SIGN_BIT;
            f.rhs = OPERAND_SIGN_BIT; /* Z, carry, overflow */
        } else {
            f.lhs = OPERAND_ALL_BITS;
            f.rhs = 1; /* Z, carry */
        }
    } else if (!n) {
        if (!carry) {
            f.lhs = 1;
            f.rhs = OPERAND_TWO; /* small positive sum */
        } else if (!overflow) {
            f.lhs = OPERAND_ALL_BITS;
            f.rhs = OPERAND_TWO; /* positive sum with carry */
        } else {
            f.lhs = OPERAND_SIGN_BIT;
            f.rhs = OPERAND_SIGN_BIT | 1u; /* positive sum, carry, overflow */
        }
    } else {
        if (!carry) {
            if (!overflow) {
                f.lhs = OPERAND_SIGN_BIT;
                f.rhs = 1; /* negative sum, no carry */
            } else {
                f.lhs = OPERAND_BIT_30;
                f.rhs = OPERAND_BIT_30; /* negative sum, overflow */
            }
        } else {
            f.lhs = OPERAND_TOP_TWO_BITS;
            f.rhs = OPERAND_TOP_TWO_BITS; /* negative sum with carry */
        }
    }
    return f;
}

AttackStepResult_ai_attackTimedStep attack_timed_step(BattleObject *object, AIAttackVars *attackVars) {
    AttackStepResult_ai_attackTimedStep res;
    u16 timer;
    s32 nextTimer;
    u32 aiAttackParam;
    call_object_exitAttackState_result_ai_attackTimedStep exitRes;
    call_ai_setAttackParamCooldown_result cooldown;

    if (attackVars->StepInitialized == 0) {
        /* First step: enter the timed phase */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        res.value = ATTACK_STEP_ENTRY_RESULT;
        /* The original leaves N=0, Z=0. */
        res.flags = flag_operands(false, false, false, false);
        return res;
    }

    /* Count the timer down. */
    timer = attackVars->StepTimer;
    nextTimer = timer - 1;
    attackVars->StepTimer = nextTimer;

    if (nextTimer > 0) {
        /* Still counting: flags from the countdown */
        res.value = nextTimer;
        res.flags.lhs = timer;
        res.flags.rhs = OPERAND_ALL_BITS;
        return res;
    }

    /* Timer expired: stop the animation and leave the attack state */
    object->CurAnim = 0;
    exitRes = call_object_exitAttackState_ai_attackTimedStep(object);

    /* The attack parameter is a 32-bit value spanning two 16-bit fields */
    aiAttackParam = attackVars->AiAttackParam | (attackVars->Unk_36 << 16);
    if (aiAttackParam == 0) {
        /* Nothing to cool down. N=0, Z=1. */
        res.value = 0;
        res.flags = flag_operands(false, true, exitRes.carry, exitRes.overflow);
        return res;
    }

    /* Start the cooldown. */
    cooldown = call_ai_setAttackParamCooldown(aiAttackParam);
    res.value = aiAttackParam;
    res.flags = flag_operands(cooldown.negative, cooldown.zero, exitRes.carry, exitRes.overflow);
    return res;
}

Next ai_attackTimedStep(void) {
    AttackStepResult_ai_attackTimedStep res = attack_timed_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_spawnFrontPanelCollision ── */
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* Packed color bytes that the spawner stores in the region's extra vars. */
#define COLLISION_REGION_COLOR_BYTES 0x6050A01

/* Battle object type 3 is the collision region object. */
#define COLLISION_REGION_OBJECT_TYPE 3

/* Spawns a collision region on the panel in front of the object, with the
 * attack's InitFlag as its element. The object is also the template for the
 * region's alliance and direction flip. */
CollisionRegionResult spawn_front_panel_collision(BattleObject *object, AIAttackVars *attackVars) {
    u32 frontDirection = front_direction_of(object).facing_multiplier;
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 element = attackVars->HitElementFlags;

    return spawn_collision_region_impl(frontDirection + panelX, panelY, element, 0, COLLISION_REGION_COLOR_BYTES,
                                       object, attackVars->Damage | (attackVars->ExtraDamage << 16),
                                       COLLISION_REGION_OBJECT_TYPE);
}

/* ai_spawnFrontPanelCollision(r5 = object, r7 = attack vars) -> r1, r2, r3 */
Next ai_spawnFrontPanelCollision(void) {
    CollisionRegionResult spawn = spawn_front_panel_collision(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = spawn.panel_x, R2 = spawn.panel_y, R3 = spawn.element;
    RETURN_TO_CALLER();
}

/* ── battle_spawnRowCollisionsByAlliance ── */
PanelTest test_panel(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* battle_spawnRowCollisionsByAlliance: 080F20A0-080F20F8 THUMB, bn6f asm31.s:134486
 *
 * For columns 1..6 of the object's row, checks whether the panel passes the flag masks
 * of the object's alliance. Each panel that passes gets a collision region.
 * The alliance table holds two words (8 bytes) per alliance: the masks passed to the check. */

#define COLUMN_COUNT_battle_spawnRowCollisionsByAlliance 6
#define COLLISION_REGION_SPAWN_PARAMS                    0x1E05FF01u
#define COLLISION_REGION_COLORS                          0x10u

SpawnRowsResult spawn_row_collisions(BattleObject *object, u32 saved_column, u32 saved_damage,
                                     u32 attack_vars_address) {
    u32 last_value = 0;
    u32 last_panel_y = 0;
    u32 column;

    for (column = 1; column <= COLUMN_COUNT_battle_spawnRowCollisionsByAlliance; column++) {
        u32 panel_y = object->PanelY;
        u32 alliance = object->Alliance;
        const Rec_byte_80F20E0 *masks = &byte_80F20E0[alliance];
        PanelTest test = test_panel(column, panel_y, masks->unk_00, masks->unk_04);

        if (test.check.result == 0) {
            last_value = column;
            last_panel_y = panel_y;
        } else {
            CollisionRegionResult region = spawn_collision_region_impl(
                column, panel_y, 0, 0, COLLISION_REGION_SPAWN_PARAMS, object, 0, COLLISION_REGION_COLORS);
            last_value = (uintptr_t)region.object;
            last_panel_y = region.panel_x;
            object = region.template_object;
        }
    }
    /* The last column's values, then the caller's values that this function keeps. */
    return (SpawnRowsResult){last_value, last_panel_y, saved_column, saved_damage, attack_vars_address};
}

Next battle_spawnRowCollisionsByAlliance(void) {
    SpawnRowsResult res = spawn_row_collisions(G(BattleObject, R5), R4, R6, R7);
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackHitElementTick_80F20F8 ── */
u32 start_attack_step(u32 stepArg, BattleObject *object, AIAttackVars *attack_vars);
u32 update_charge_attack_ai_chargeAttackUpdate(BattleObject *object, AIAttackVars *attack_vars);
u32 react_to_hit(AIData *aiData, BattleObject *object, AIAttackVars *attackVars);
struct attack_step_hitbox_result attack_step_activate_hitbox(ObjectHeader *object, AIAttackVars *attackVars,
                                                             BattleObject *battleObject);
void tick_hit_element(BattleObject *obj, AIAttackVars *attack, u32 *x_or_countdown, u32 *z_position);
ExitAttackResult end_attack_return_to_idle(BattleObject *object);

/* Handlers of the hit-element table, as byte offsets into it. */
enum {
    STEP_START_ATTACK = 0,
    STEP_CHARGE_ATTACK = 4,
    STEP_REACT_TO_HIT = 8,
    STEP_ACTIVATE_HITBOX = 0xC,
    STEP_TICK_ATTACK_STEP = 0x10,
    STEP_END_ATTACK = 0x14
};

/* Run the attack step selected by this attack's attack step.
 * Each step replaces only the result values it produces. */
static void dispatch_attack_attack_step_tick(AIAttackVars *attackVars, BattleObject *object, AIData *aiData,
                                             u32 stepArg, u32 *resultValue, u32 *resultExtra,
                                             ExitAttackResult *exitResult, const u32 *exitValue) {
    u8 hitElement = attackVars->AttackStep;

    /* AttackStep is a byte offset into the ROM handler table. */
    *resultValue = off_80F210C[hitElement / sizeof(*off_80F210C)];

    switch (hitElement) {
    case STEP_START_ATTACK:
        *resultValue = start_attack_step(stepArg, object, attackVars);
        break;

    case STEP_CHARGE_ATTACK:
        *resultValue = update_charge_attack_ai_chargeAttackUpdate(object, attackVars);
        break;

    case STEP_REACT_TO_HIT:
        *resultValue = react_to_hit(aiData, object, attackVars);
        break;

    case STEP_ACTIVATE_HITBOX: {
        struct attack_step_hitbox_result hitbox =
            attack_step_activate_hitbox((ObjectHeader *)object, attackVars, object);
        *resultValue = hitbox.value;
        *resultExtra = (uintptr_t)hitbox.sprite;
        break;
    }

    case STEP_TICK_ATTACK_STEP:
        tick_hit_element(object, attackVars, resultValue, resultExtra);
        break;

    case STEP_END_ATTACK:
        *exitResult = end_attack_return_to_idle(object);
        *resultValue = *exitValue;
        *resultExtra = (*resultExtra & exitResult->keep_mask) | exitResult->ai_data;
        break;

    default:
        /* Offsets between entries or past the table are outside the attack sequence. */
        break;
    }
}

/* Preserve the attack variables pointer and caller's return address across handlers. */
Next ai_dispatchAttackHitElementTick_80F20F8(void) {
    u32 savedR7 = R7, saved_r4 = R4, saved_r6 = R6;
    u32 callerReturn = LR;
    ExitAttackResult exitResult;
    dispatch_attack_attack_step_tick(G(AIAttackVars, R7), G(BattleObject, R5), G(AIData, R4), R2, &R1, &R3, &exitResult,
                                     &exitResult.ai_or_collision_data);
    R7 = savedR7;
    LR = callerReturn;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startAttackStepSetHitElement_80F2124 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void set_charge_attack_stage_1(BattleObject *obj);

enum {
    ATTACK_STEP_SOUND_aiAttack_startAttackStepSetHitElement_80F2124 = 0xAD,
    ATTACK_STEP_ANIM_aiAttack_startAttackStepSetHitElement_80F2124 = 0x1C,
    ATTACK_STEP = 4,
    ATTACK_MARK_FIELD_OFFSET = 0x76 /* offset of the battle object field set to 1 here */
};

/* Starts this attack step: plays its sound, switches the object's animation,
 * sets the charge attack stage of the object linked in ExtraVars+0x10, marks
 * the attacking object and sets the attack's attack step.
 * Returns the offset of the marked field, which the original leaves behind. */
u32 start_attack_step(u32 sound_param, BattleObject *object, AIAttackVars *attack_vars) {
    play_sound_effect(ATTACK_STEP_SOUND_aiAttack_startAttackStepSetHitElement_80F2124, sound_param);

    object->CurAnim = ATTACK_STEP_ANIM_aiAttack_startAttackStepSetHitElement_80F2124;

    set_charge_attack_stage_1(object->ExtraObject70);

    object->ExtraHalf76 = 1;
    attack_vars->StepAndInitFlag = ATTACK_STEP;

    return ATTACK_MARK_FIELD_OFFSET;
}

Next aiAttack_startAttackStepSetHitElement_80F2124(void) {
    start_attack_step(R2, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargeAttackUpdate ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void set_charge_attack_stage_1(BattleObject *obj);

enum {
    CHARGE_ANIM_ai_chargeAttackUpdate = 0x1D, /* object animation while a count is pending */
    CHARGE_EFFECT_ID = 0x5E,                  /* effect spawned at the object's position */
    CHARGE_RESULT_SPAWNED = 8,                /* attack vars value after the effect is spawned */
    CHARGE_RESULT_RELEASE = 0x10              /* attack vars value when A is no longer held */
};

/* One update of a charging attack. With a pending count, store count - 1, switch to the charge
 * animation, spawn an effect at the object's position and report it in the attack vars. Otherwise
 * set the charge stage on the linked object and report when the A button is let go.
 * The adapter does not use the result. */
u32 update_charge_attack_ai_chargeAttackUpdate(BattleObject *object, AIAttackVars *attack_vars) {
    u32 count = object->ExtraByte74;

    if (count != 0) {
        object->ExtraByte75 = count - 1;
        object->CurAnim = CHARGE_ANIM_ai_chargeAttackUpdate;

        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z = object->ZCoord;
        spawn_effect_object_0(x, y, z, CHARGE_EFFECT_ID);

        attack_vars->StepAndInitFlag = CHARGE_RESULT_SPAWNED;
        return x;
    }
    set_charge_attack_stage_1(object->ExtraObject70);

    Joypad *joypad = eToolkit.JoypadPtr;
    if ((joypad->Held & JOYPAD_A) == 0) {
        attack_vars->StepAndInitFlag = CHARGE_RESULT_RELEASE;
    }

    return JOYPAD_A;
}

Next ai_chargeAttackUpdate(void) {
    u32 caller_r4 = R4; /* the effect spawn can leave these two registers changed */
    u32 caller_r5 = R5;
    update_charge_attack_ai_chargeAttackUpdate(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = caller_r4;
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_resolveOnFrameFlagByKind_80F2180 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_sub_80F2180(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
u32 apply_hp_and_handle_special(u32 hp, u32 checkSpecial, u32 savedR4, BattleObject *obj);
u32 spawn_hit_impact_sprite(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    HIT_FRAME_FLAG = 0x80, /* animation frame flag: the reaction happens on this frame */

    /* reaction kinds (ExtraByte75 of the battle object) */
    REACTION_GUARD_FIRST = 0,
    REACTION_APPLY_HP = 1,
    REACTION_GUARD_SECOND = 2,
    REACTION_SELF_DAMAGE_SMALL = 3,
    REACTION_SELF_DAMAGE_LARGE = 4,

    REACTION_HP_AMOUNT = 30,
    GUARD_SOUND = 0x1A4,
    SELF_DAMAGE_ANIMATION = 0x1F,
    SELF_DAMAGE_STEP_FRAMES = 0xFF
};

/* Resolve the attack's reaction on the animation frame that carries the hit flag.
 * `result` gets the hit flag value or what the reaction leaves behind; `sound_param` and
 * `sprite_data` carry the values from the sprite frame lookup and the later calls. */
static void resolve_hit_frame(AIData *ai, BattleObject *obj, AIAttackVars *attack, u32 *result, u32 *sound_param,
                              u32 *sprite_data) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);
    *result = HIT_FRAME_FLAG;
    *sound_param = frame.anim_index;
    *sprite_data = (uintptr_t)frame.sprite;
    if ((frame.attr_flags & HIT_FRAME_FLAG) == 0) {
        return;
    }

    u32 kind = obj->ExtraByte75;

    /* Guard reactions: play the guard sound and move to the countdown step. */
    if (kind == REACTION_GUARD_FIRST || kind == REACTION_GUARD_SECOND) {
        play_sound_effect(GUARD_SOUND, *sound_param);
        attack->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        return;
    }

    /* Apply the HP change with its special-case handling, then count down. */
    if (kind == REACTION_APPLY_HP) {
        *result = 0;
        apply_hp_and_handle_special(REACTION_HP_AMOUNT, 0, (uintptr_t)ai, obj);
        attack->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
        return;
    }

    /* Self damage: take the table amount from HP (floored at 0), show the hit
     * animation and impact, play the hit sound and leave the collision region. */
    if (kind == REACTION_SELF_DAMAGE_SMALL || kind == REACTION_SELF_DAMAGE_LARGE) {
        u32 damage = byte_80F21F0[kind];
        s32 hp = obj->HP - damage;
        if (hp < 0) {
            hp = 0;
        }
        obj->HP = hp;
        obj->CurAnim = SELF_DAMAGE_ANIMATION;

        *sprite_data = spawn_hit_impact_sprite(obj);
        play_sound_effect(SOUND_HIT_6B, *sound_param);

        *result = call_object_clearCollisionRegion_sub_80F2180(obj);
        attack->StepTimer = SELF_DAMAGE_STEP_FRAMES;
        attack->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        return;
    }

    /* Any other kind: only move to the countdown step. */
    attack->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
}

/* Hit-frame reaction of the attack; returns the value the reaction leaves behind. */
u32 react_to_hit(AIData *ai, BattleObject *obj, AIAttackVars *attack) {
    u32 result;
    u32 sound_param;
    u32 sprite_data;
    resolve_hit_frame(ai, obj, attack, &result, &sound_param, &sprite_data);
    return result;
}

/* aiAttack_resolveOnFrameFlagByKind_80F2180(r4, r5, r7) -> r1, r3. The callees may change the saved
 * registers, so they are restored here. */
Next aiAttack_resolveOnFrameFlagByKind_80F2180(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    resolve_hit_frame(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R2, &R3);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepActivateHitbox ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

#define ATTACK_TIMER_TICK_BIT    0x02
#define OBJECT_FLAG_ACTIVE_CLEAR 0x02
#define FRAME_FLAG_HITBOX_ON     0x80
#define ATTACK_STEP_ON_ACTIVATE  0x14

/* What the attack step leaves for its caller. */

/* Enable the collision region when the attack animation reaches its hitbox frame. */
struct attack_step_hitbox_result attack_step_activate_hitbox(ObjectHeader *object, AIAttackVars *attackVars,
                                                             BattleObject *battleObject) {
    if (--attackVars->StepTimer & ATTACK_TIMER_TICK_BIT) {
        object->Flags &= ~OBJECT_FLAG_ACTIVE_CLEAR;
    }

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params(object);
    if (!(frame.attr_flags & FRAME_FLAG_HITBOX_ON)) {
        return (struct attack_step_hitbox_result){FRAME_FLAG_HITBOX_ON, frame.sprite};
    }

    u32 collisionData = set_collision_region_object_setCollisionRegion(battleObject, 1);
    attackVars->StepTimer = 0;

    /* The original halfword store sets AttackStep and clears StepInitialized together. */
    const u16 elements = ATTACK_STEP_ON_ACTIVATE;
    __builtin_memcpy(&attackVars->AttackStep, &elements, sizeof(elements));

    return (struct attack_step_hitbox_result){collisionData, frame.sprite};
}

Next ai_attackStepActivateHitbox(void) {
    struct attack_step_hitbox_result result =
        attack_step_activate_hitbox(G(ObjectHeader, R5), G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_tickAttackHitElem ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* ai_tickAttackHitElem (0x080F222C): drive the attack's attack step for a battle object.
 * While hits are pending, record one less hit remaining, play the hit animation, spawn the
 * hit effect at the object and set the attack's attack step to ACTIVE. Otherwise tick the
 * countdown; when it runs out, hold it at zero and set the attack step to NONE. */

enum {
    HIT_EFFECT_ANIM = 0x1D,   /* animation played during the hit */
    HIT_EFFECT_PARAMS = 0x5E, /* parameters of the spawned hit effect */
    HIT_ELEM_ACTIVE = 8,
    HIT_ELEM_NONE = 0x14
};

/* x_or_countdown and z_position are values the caller gets back. A spawn fills them with the
 * effect's position before the call, and whatever the spawn leaves there is kept. The
 * countdown fills only the first. */
void tick_hit_element(BattleObject *obj, AIAttackVars *attack, u32 *x_or_countdown, u32 *z_position) {
    u8 pending = obj->ExtraByte74;
    if (pending != 0) {
        /* Spawn the hit effect at the object's position. */
        obj->ExtraByte75 = pending - 1;
        obj->CurAnim = HIT_EFFECT_ANIM;
        u32 x = obj->XCoord;
        u32 y = obj->YCoord;
        u32 z = obj->ZCoord;
        *x_or_countdown = x;
        *z_position = z;
        spawn_effect_object_0(x, y, z, HIT_EFFECT_PARAMS);
        attack->StepAndInitFlag = HIT_ELEM_ACTIVE;
        return;
    }

    /* Tick the countdown. */
    s32 remaining = obj->ExtraHalf76 - 1;
    obj->ExtraHalf76 = remaining;
    if (remaining >= 0) {
        *x_or_countdown = remaining;
        return;
    }

    /* The countdown ran out: hold it at zero and clear the attack step. */
    obj->ExtraHalf76 = 0;
    attack->StepAndInitFlag = HIT_ELEM_NONE;
    *x_or_countdown = 0;
}

/* ai_tickAttackHitElem: r5 = battle object, r7 = attack vars -> r1, r3, r5 */
Next ai_tickAttackHitElem(void) {
    u32 entry_r4 = R4;
    u32 object = R5;
    tick_hit_element(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R5 = object;
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── battle_endAttackReturnToIdle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* End a battle object's attack: switch back to the idle animation (0) and
 * leave the attack state. */
ExitAttackResult end_attack_return_to_idle(BattleObject *object) {
    object->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(object);
}

Next battle_endAttackReturnToIdle(void) {
    ExitAttackResult result = end_attack_return_to_idle(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_callHitElementHandler ── */
u32 attack_step_wait_for_frame(BattleObject *battleObject, AIAttackVars *attackVars);
ExitAttackResult default_attack_step(BattleObject *object, AIAttackVars *attack_vars);

/* AttackStep is a byte offset into the handler table off_80F2288. */
enum { ATTACK_STEP_WAIT_FOR_FRAME = 0, ATTACK_STEP_DEFAULT_ATTACK = 4 };

/* Run the handler for the current attack's attack step.
 * *handler_value is set to the handler's table address before the call. The wait-for-frame step
 * replaces it with its result; the default handler's result is returned. */
static ExitAttackResult run_attack_step_handler(BattleObject *object, AIAttackVars *attack_vars, u32 *handler_value) {
    u32 element = attack_vars->AttackStep;

    *handler_value = off_80F2288[element / sizeof(*off_80F2288)];

    switch (element) {
    case ATTACK_STEP_WAIT_FOR_FRAME:
        *handler_value = attack_step_wait_for_frame(object, attack_vars);
        break;
    case ATTACK_STEP_DEFAULT_ATTACK:
        return default_attack_step(object, attack_vars);
    default:
        /* past the end of the table: out of domain */
        break;
    }
    return ATTACK_GOES_ON;
}

Next battle_callHitElementHandler(void) {
    u32 attack_vars = R7;
    ExitAttackResult result = run_attack_step_handler(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_elementStepWaitForFrame_80F2290 ── */
/* aiAttack_elementStepWaitForFrame_80F2290 (080F2290-080F22C2, THUMB)
 *
 * The attack's element step, in two parts:
 *  - No element chosen yet (StepInitialized == 0): set the element, play the element
 *    wait animation and switch the effect object to action 4.
 *  - Element already set: wait for the sprite's trigger frame (bit 0x80). On that
 *    frame, stop the wait animation and record the attack step.
 */

u32 set_object_action_4(BattleObject *object, u32 value_if_null);
void set_object_field_60(Rec_set_object_field_60_object_2 *object);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum { ELEMENT_OF_ATTACK = 4, ANIM_NONE = 0, ANIM_ELEMENT_WAIT = 0x20, FRAME_TRIGGER_BIT = 0x80 };

/* What the step leaves for its caller besides the memory it writes. */

static u32 element_step_wait_for_frame(BattleObject *battleObject, AIAttackVars *attackVars, u32 value_if_no_effect) {
    u32 result;

    if (attackVars->StepInitialized == 0) {
        /* First step: pick the element, set the wait animation, start the effect. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = ANIM_ELEMENT_WAIT;

        result = set_object_action_4(battleObject->ExtraObject78, 0);
        if (battleObject->ExtraWord78 == 0) {
            /* No effect object: the switch did nothing, so the incoming value stays. */
            result = value_if_no_effect;
        }
        return result;
    }

    /* Element already set: wait for the trigger frame. */

    set_object_field_60((Rec_set_object_field_60_object_2 *)battleObject->ExtraWords70);

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)battleObject);
    if ((frame.attr_flags & FRAME_TRIGGER_BIT) != 0) {
        /* Trigger frame reached: stop the wait animation and record the attack step. */
        battleObject->CurAnim = ANIM_NONE;
        attackVars->StepAndInitFlag = ELEMENT_OF_ATTACK;
    }
    result = FRAME_TRIGGER_BIT;
    return result;
}

u32 attack_step_wait_for_frame(BattleObject *battleObject, AIAttackVars *attackVars) {
    return element_step_wait_for_frame(battleObject, attackVars, 0);
}

Next aiAttack_elementStepWaitForFrame_80F2290(void) {
    u32 result = element_step_wait_for_frame(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_defaultAttackElement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Default handler for an attack: on the first call (no attack element yet), set the element
 * and switch the object to animation 0. On a later call, leave the attack state.
 * The extra argument is only passed through to object_exitAttackState. */
ExitAttackResult default_attack_step(BattleObject *object, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = 0;
        return ATTACK_GOES_ON;
    }
    return exit_attack_state_object_exitAttackState(object);
}

/* ai_defaultAttackElement(battle object, extra argument, attack vars)
 * The output words are left as object_exitAttackState sets them, or unchanged if it is not called. */
Next ai_defaultAttackElement(void) {
    ExitAttackResult result = default_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_spawnHitImpactSprite ── */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
BattleObject *spawn_object_and_link_related(u32 a1, u32 a2, u32 a3, u32 a4, BattleObject *related);

/* Arm attachment point requested from getBattleArmPositionMaybe for the impact. */
enum { HIT_IMPACT_ARM_POINT = 5 };

/* Spawn the hit-impact sprite at the battle object's arm position, linked to that object.
 * Returns the third spawn coordinate (the arm's vertical offset in 16.16 fixed point),
 * which is handed back to the caller. */
u32 spawn_hit_impact_sprite(BattleObject *object) {
    ArmPosition_getBattleArmPositionMaybe_8018810 arm =
        get_battle_arm_position(object->NameID, HIT_IMPACT_ARM_POINT, object->Alliance, object->DirectionFlip);

    /* The spawner takes the arm offsets in 16.16 fixed point. */
    u32 height = arm.y << 16;
    spawn_object_and_link_related(arm.x << 16, 0, height, 0, object);
    return height;
}

/* battle_spawnHitImpactSprite(r5 = battle object) */
Next battle_spawnHitImpactSprite(void) {
    u32 object = R5;
    spawn_hit_impact_sprite(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_storeMode9Extras ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_storeMode9Extras(void) {
    return get_battle_mode();
}

RelatedChildSpawn spawn_related_child(u32 spawn_params, BattleObject *parent);
Type28ChildSpawn spawn_type28_child(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

/* battle_storeMode9Extras (080F22F8): in battle mode 9, spawn two child objects
 * and store their handles in the battle object's extra vars. */

#define BATTLE_MODE_STORE_EXTRAS 9

/* Returns the second spawn's Z coordinate (or pool end if it failed) in mode 9,
 * else the value passed in unchanged. */
static u32 store_mode9_extras(u32 spawn_params, BattleObject *parent, u32 z_or_pool_end) {
    if (call_GetBattleMode_battle_storeMode9Extras() != BATTLE_MODE_STORE_EXTRAS) {
        return z_or_pool_end;
    }

    RelatedChildSpawn related = spawn_related_child(spawn_params, parent);
    parent->ExtraWord70 = (uintptr_t)related.object;

    /* The second spawn takes its position from what the first one left behind. */
    Type28ChildSpawn linked =
        spawn_type28_child(related.header_flag, related.header_flags, related.z_or_pool_end, spawn_params, parent);
    linked.parent->ExtraWord78 = (uintptr_t)linked.outcome.object;

    return linked.outcome.z_or_pool_end;
}

Next battle_storeMode9Extras(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R3 = store_mode9_extras(saved_r4, G(BattleObject, saved_r5), R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
