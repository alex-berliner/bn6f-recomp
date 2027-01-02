/*
 * battle/ai/form_attacks_spout_tomahawk_tengu.c
 * The charge attacks of the Spout, Tomahawk and Tengu forms.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchAttackStep_80F153C ── */
/* the handlers of off_80F1550 (typed functions, called directly) */
void attack_ai_step(BattleObject *obj, AIAttackVars *vars, u32 r3_in);
ExitAttackResult ai_attackWaitEnd_body(BattleObject *battleObject, AIAttackVars *attackVars);
/* ai_dispatchAttackStep_80F153C -- AI attack dispatcher (bn6f asm31.s). Reads the current attack step
 * from the AI attack-vars block and runs the matching handler from the table at off_80F1550 (start the
 * attack, or wait for it to end). The handler's outputs are this function's outputs: the guest call
 * leaves them in place, so they never pass through C values here. */

/* Selectors of off_80F1550 (a byte offset; the ROM words, in order: 0x080f1559, 0x080f15ab). */
enum {
    RUN_AI_ATTACK_CAST_ATTACK_ON_TIMER_STEP_80F1558 = 0,
    RUN_AI_ATTACK_WAIT_END = 4,
};

/* Pick the handler for the current AI attack step and run it.  The three values
 * after the attack vars are handed to the handler untouched. */
static void dispatch_ai_attack_sub_80F153C(AIAttackVars *attackVars, u32 handlerParam, u32 attackObject,
                                           u32 handlerData, BattleObject *obj) {
    u32 attackStep = attackVars->AttackStep; /* byte offset into the handler table */
    switch (attackStep) {
    case RUN_AI_ATTACK_CAST_ATTACK_ON_TIMER_STEP_80F1558:
        attack_ai_step(obj, attackVars, handlerParam);
        break;
    case RUN_AI_ATTACK_WAIT_END:
        ai_attackWaitEnd_body(obj, attackVars);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b550) */
        break;
    }
}

/* ai_dispatchAttackStep_80F153C(r3, r5, r6, r7 = attack vars) -> r5, r8, r9, r10, r11, r12 */
Next ai_dispatchAttackStep_80F153C(void) {
    u32 saved_r4 = R4;
    dispatch_ai_attack_sub_80F153C(G(AIAttackVars, R7), R3, R5, R6, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_castAttackOnTimerStep_80F1558 ── */
ObjectFlip read_object_flip(BattleObject *obj);
BattleObject *spawn_attack_object_with_source(u32 panelX, u32 panelY, u32 element, u32 spawnParam3, u32 spawnParam4,
                                              u32 damageDisabler, BattleObject *sourceObj);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CAST_ATTACK_SPAWN_PARAM = 2, /* fifth argument of the attack object spawn */
    CAST_EFFECT_PARAM = 0x2A,    /* parameter of the cast effect; the facing goes in bits 8 and up */
    CAST_HIT_SOUND = 0x12D       /* sound effect played when the attack is cast */
};

/* Attack-object AI step (bn6f aiAttack_castAttackOnTimerStep_80F1558).
 * While the step timer runs, count it down. When it expires, cast the attack,
 * spawn its effect and play the hit sound. */
void attack_ai_step(BattleObject *obj, AIAttackVars *vars, u32 r3_in) {
    /* First frame: arm the attack and start the countdown. */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_DASH;
        vars->StepTimer = AI_ATTACK_STEP_TIMER_PHASE_CHANGE;
        return;
    }

    /* Count down. Keep waiting while the timer is still positive (signed 32-bit
     * compare of the decremented value). */
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer > 0) {
        return;
    }

    /* Timer expired: play the attack animation and spawn the attack object. */
    obj->CurAnim = CUR_ANIM_PANEL_WAIT;
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 element = vars->HitElementFlags;
    u32 damage = vars->DamageAndExtraDamage;
    obj = spawn_attack_object_with_source(panel_x, panel_y, element, r3_in, CAST_ATTACK_SPAWN_PARAM, damage, obj);

    /* Effect at the object's position. */
    u32 flip = read_object_flip(obj).flipped;
    u32 effect_param = CAST_EFFECT_PARAM | (flip << 8);
    u32 pos_x = obj->XCoord;
    u32 pos_y = obj->YCoord;
    spawn_effect_object_0(pos_x, pos_y, 0, effect_param);

    /* Hit sound effect. */
    play_sound_effect(CAST_HIT_SOUND, 0);

    /* Mark the hit element. */
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* aiAttack_castAttackOnTimerStep_80F1558: inputs r3, r5 = battle object, r7 = attack vars.
 * The callees run code that can leave r4 to r6 changed, while the original keeps
 * them, so save them on entry and restore them. */
Next aiAttack_castAttackOnTimerStep_80F1558(void) {
    u32 entry_r4 = R4;
    u32 object = R5;
    u32 entry_r6 = R6;
    attack_ai_step(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R4 = entry_r4;
    R5 = object;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitEnd ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackWaitEnd (080F15AA): attack wait step. First call: set the attack element to 4 and arm a 30-frame
 * wait timer. Later calls: count the timer down. When it runs out, clear the object's animation and leave the
 * attack state. */

#define ATTACK_WAIT_FRAMES 0x1E

ExitAttackResult ai_attackWaitEnd_body(BattleObject *battleObject, AIAttackVars *attackVars) {
    u32 element = attackVars->StepInitialized;

    if (element == 0) {
        /* Start the wait: switch to the wait-end element and arm the timer. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = ATTACK_WAIT_FRAMES;
        return ATTACK_GOES_ON;
    }

    /* Count the timer down; the stored value is 16 bits, the branch test is signed. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        return ATTACK_GOES_ON;
    }

    /* Timer expired: stop the animation and leave the attack state. */
    battleObject->CurAnim = 0;
    return exit_attack_state_object_exitAttackState(battleObject);
}

Next ai_attackWaitEnd(void) {
    ExitAttackResult result = ai_attackWaitEnd_body(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStep_80F15CE ── */
/* AI attack dispatcher. The AI attack vars hold a selector that picks one of
 * seven attack step handlers (the byte offsets of the table at off_80F15E0).
 * What the handler leaves behind passes through to the dispatcher's caller. */

enum {
    ATTACK_STEP_WOOD = 0x00,
    ATTACK_STEP_LUNGE_FORWARD = 0x04,
    ATTACK_STEP_MOVE_TO_TARGET_PANEL = 0x08,
    ATTACK_STEP_PHASE_TICK = 0x0C,
    ATTACK_STEP_HIT_EFFECT = 0x10,
    ATTACK_STEP_BEAST_SPIKE = 0x14,
    ATTACK_STEP_BLINK = 0x18
};

void ai_attack_step_wood(BattleObject *battleObj, AIAttackVars *attackVars);
u32 ai_lunge_forward(BattleObject *obj, AIAttackVars *ai_vars);
AttackStepResult_ai_stepMoveAttackToTargetPanel step_move_attack_to_target_panel(BattleObject *attackerObjAddr,
                                                                                 BattleObject *attackerObj,
                                                                                 AIAttackVars *attackVars,
                                                                                 u32 panelUpdateAIn,
                                                                                 u32 panelUpdateCIn);
ExitAttackResult ai_attack_phase_tick(BattleObject *battleObj, AIAttackVars *attackVars);
void ai_attack_step_sub_80F16E0(BattleObject *object, AIAttackVars *attack);
u32 beast_spike_tick_impl(BattleObject *object, AIAttackVars *attackVars, u32 collisionDataAddr);
AttackBlinkStepResult attack_blink_step(BattleObject *battleObject, AIAttackVars *attackVars, u32 r1, u32 r3);

/* Read the attack selector from the AI attack vars and run the matching
 * handler. The object address and the two panel update values are updated in
 * place, only where the handler produces them. */
static void run_ai_attack_sub_80F15CE(BattleObject *battleObj, AIAttackVars *attackVars, u32 *objectAddr,
                                      u32 *panelUpdateA, u32 *panelUpdateC) {
    /* the selector is a byte offset into the handler table */
    u32 selector = attackVars->AttackStep;

    /* the handler's address is what the handlers find as their first panel update value */
    *panelUpdateA = off_80F15E0[selector / sizeof(off_80F15E0[0])];

    switch (selector) {
    case ATTACK_STEP_WOOD:
        ai_attack_step_wood(battleObj, attackVars);
        break;
    case ATTACK_STEP_LUNGE_FORWARD:
        *panelUpdateA = ai_lunge_forward(battleObj, attackVars);
        break;
    case ATTACK_STEP_MOVE_TO_TARGET_PANEL: {
        AttackStepResult_ai_stepMoveAttackToTargetPanel moved =
            step_move_attack_to_target_panel(battleObj, battleObj, attackVars, *panelUpdateA, *panelUpdateC);
        *objectAddr = moved.attackerObjAddr;
        *panelUpdateA = moved.panelUpdateA;
        *panelUpdateC = moved.panelUpdateC;
        break;
    }
    case ATTACK_STEP_PHASE_TICK:
        ai_attack_phase_tick(battleObj, attackVars);
        break;
    case ATTACK_STEP_HIT_EFFECT:
        ai_attack_step_sub_80F16E0(battleObj, attackVars);
        break;
    case ATTACK_STEP_BEAST_SPIKE:
        beast_spike_tick_impl(battleObj, attackVars, *panelUpdateA);
        break;
    case ATTACK_STEP_BLINK: {
        AttackBlinkStepResult blinked;
        blinked = attack_blink_step(battleObj, attackVars, *panelUpdateA, *panelUpdateC);
        *panelUpdateA = blinked.collision_data;
        *panelUpdateC = blinked.old_panel_y;
        break;
    }
    default: /* past the end of the handler table: never selected */
        break;
    }
}

/* ai_dispatchAttackStep_80F15CE(r5 = battle object, r6, r7 = AI attack vars) */
Next ai_dispatchAttackStep_80F15CE(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    /* r7 comes back as it was: the original pushes and pops it around the handler it calls
     * through the table, and the handlers may change it */
    u32 saved_r7 = R7;
    run_ai_attack_sub_80F15CE(G(BattleObject, R5), G(AIAttackVars, R7), &R5, &R1, &R3);
    R7 = saved_r7;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWood ── */
/* Wood attack AI step. The first call arms the attack. Later calls count the
 * step timer down, switch the battle object's animation at the midpoint, and
 * set the attack step once the timer has run out.
 * Inputs: the battle object and its attack vars. Flags are clobbered. */

enum {
    ELEMENT_WOOD = 4,
    ANIM_WOOD_START = 0x11,
    ANIM_WOOD_MIDPOINT = 0x12,
    WOOD_STEP_TIMER_START = 0x23,
    WOOD_STEP_TIMER_MIDPOINT = 0x1E,
};

void ai_attack_step_wood(BattleObject *battleObj, AIAttackVars *attackVars) {
    u32 timer;

    if (attackVars->StepInitialized == 0) {
        /* First call: arm the attack and start the animation and timer. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObj->CurAnim = ANIM_WOOD_START;
        attackVars->StepTimer = WOOD_STEP_TIMER_START;
        return;
    }

    /* Count down. The comparisons use the full 32-bit result, so a timer
     * of 0 wraps to -1 and takes the hit path below. */
    timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer == WOOD_STEP_TIMER_MIDPOINT) {
        battleObj->CurAnim = ANIM_WOOD_MIDPOINT;
        return;
    }
    if ((s32)timer > 0) {
        return;
    }

    /* Timer exhausted: mark the attack step. The original stores the element
     * as a halfword at AttackStep, which also writes the byte after it
     * (StepInitialized) with the high byte of ELEMENT_WOOD, which is 0. */
    attackVars->AttackStep = ELEMENT_WOOD;
    attackVars->StepInitialized = 0;
}

Next ai_attackStepWood(void) {
    ai_attack_step_wood(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_lungeForwardThreePanels ── */
enum {
    LUNGE_PANEL_DISTANCE = 3 /* panels covered by the lunge, in the facing direction */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool object_can_move(BattleObject *object);
typedef struct {
    u32 value;
    bool z;
} call_object_canMove_result_ai_lungeForwardThreePanels;
/* generated wrapper: object_canMove calls its typed function object_can_move directly (C values, no guest registers) */
static inline call_object_canMove_result_ai_lungeForwardThreePanels call_object_canMove_ai_lungeForwardThreePanels(
    BattleObject *object) {
    bool result = object_can_move(object);
    return (call_object_canMove_result_ai_lungeForwardThreePanels){0x5040, result == 0};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_lungeForwardThreePanels(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_ai_lungeForwardThreePanels(u32 object, u32 aux, u32 wanted_set,
                                                                              u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_ai_lungeForwardThreePanels(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_ai_lungeForwardThreePanels(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_lungeForwardThreePanels(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

/* AI lunge: attempt to move the battle object 3 panels straight ahead. If the object can't move,
 * or the destination panel fails validation, the attack step is reset to the intro and nothing else
 * happens. On success the target panel is recorded, both the target and the object's current panel
 * are reserved, the collision region is cleared, the object is marked CANNOT_SLIDE so the engine
 * won't try to reposition it, and the attack advances to its next step. */
u32 ai_lunge_forward(BattleObject *obj, AIAttackVars *ai_vars) {
    call_object_canMove_result_ai_lungeForwardThreePanels can_move =
        call_object_canMove_ai_lungeForwardThreePanels(obj);
    if (can_move.z) {
        /* Object cannot move this tick: record a no-action step. */
        ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        return can_move.value;
    }

    /* Candidate panel: the same row, the lunge distance ahead. */
    u32 target_x = call_object_getFrontDirection_ai_lungeForwardThreePanels(obj) * LUNGE_PANEL_DISTANCE + obj->PanelX;
    u32 target_y = obj->PanelY;

    /* Validate the candidate against the stored panel parameters. */
    u32 required_set = dword_80F168C;
    u32 required_clear = dword_80F1690;
    u32 panel_ok =
        call_object_checkPanelParameters_ai_lungeForwardThreePanels(target_x, target_y, required_set, required_clear);

    if (panel_ok == 0) {
        ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        return target_y;
    }

    /* Panel is valid: record the target, then reserve both target and current. */
    ai_vars->TargetPanelX = target_x;
    ai_vars->TargetPanelY = target_y;
    call_object_reservePanel_ai_lungeForwardThreePanels(target_x, target_y, (ObjectHeader *)obj);

    u32 current_x = obj->PanelX;
    u32 current_y = obj->PanelY;
    obj->FuturePanelX = current_x;
    obj->FuturePanelY = current_y;
    call_object_reservePanel_ai_lungeForwardThreePanels(current_x, current_y, (ObjectHeader *)obj);

    /* Drop the old collision footprint and lock the object in place. */
    call_object_clearCollisionRegion_ai_lungeForwardThreePanels(obj);
    u32 collision_data = call_object_setFlag1_ai_lungeForwardThreePanels(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* Success: move on to the next attack step. */
    ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_START_STEP;
    ai_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    return collision_data;
}

Next ai_lungeForwardThreePanels(void) {
    ai_lunge_forward(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_stepMoveAttackToTargetPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_stepMoveAttackToTargetPanel(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* What one step of the attack leaves behind: the attacker object address (unchanged),
 * and the two panel-update values the caller passes on. */

/* ai_stepMoveAttackToTargetPanel: count down the attack's step timer.
 * While the timer is still running (more than 1 before this step), do nothing.
 * When it runs out, snap the attacker onto the target panel, refresh its
 * position and collision panels, and set its attack step to AI_ATTACK_STEP_MOVE.
 * The panel-update values pass through unchanged when the timer is still running. */
AttackStepResult_ai_stepMoveAttackToTargetPanel step_move_attack_to_target_panel(BattleObject *attackerObjAddr,
                                                                                 BattleObject *attackerObj,
                                                                                 AIAttackVars *attackVars,
                                                                                 u32 panelUpdateAIn,
                                                                                 u32 panelUpdateCIn) {
    AttackStepResult_ai_stepMoveAttackToTargetPanel result = {(uintptr_t)attackerObjAddr, panelUpdateAIn,
                                                              panelUpdateCIn};

    /* Decrement the timer as a signed value so 0 becomes -1, as the original's SUBS does.
     * The step happens only when the result is not above 0. */
    s32 stepTimerLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimerLeft;
    if (stepTimerLeft > 0) {
        return result;
    }

    /* Read both target coordinates before writing, as the original does. */
    u8 targetX = attackVars->TargetPanelX;
    u8 targetY = attackVars->TargetPanelY;
    attackerObj->PanelX = targetX;
    attackerObj->PanelY = targetY;

    call_object_setCoordinatesFromPanels_ai_stepMoveAttackToTargetPanel(attackerObjAddr);
    CollisionPanelsResult panelUpdate = update_collision_panels_object_updateCollisionPanels(attackerObjAddr);
    result.panelUpdateA = panelUpdate.delta_y;
    result.panelUpdateC = panelUpdate.old_y;

    /* The original stores AI_ATTACK_STEP_MOVE as a halfword at AttackStep,
     * so the byte after it (StepInitialized) is written as 0 as well. */
    attackVars->AttackStep = AI_ATTACK_STEP_MOVE;
    attackVars->StepInitialized = 0;
    return result;
}

/* ai_stepMoveAttackToTargetPanel: the attacker object and attack vars come in;
 * the attacker object address and the two panel-update values go back out. */
Next ai_stepMoveAttackToTargetPanel(void) {
    AttackStepResult_ai_stepMoveAttackToTargetPanel result =
        step_move_attack_to_target_panel(G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R5 = result.attackerObjAddr;
    RETURN_TO_CALLER();
}

/* ── ai_attackPhaseStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Decrements the step timer and stores it back. */
static bool tick_step_timer_ai_attackPhaseStep(AIAttackVars *attackVars) {
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    return remaining > 0;
}

/* Attack-phase step. The wind-up element (0) runs its timer, then switches the object to animation 3, reloads
 * the timer to 8 and advances to element 4. */
ExitAttackResult ai_attack_phase_tick(BattleObject *battleObj, AIAttackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        if (tick_step_timer_ai_attackPhaseStep(attackVars)) {
            return ATTACK_GOES_ON;
        }
        battleObj->CurAnim = CUR_ANIM_ANIM_WAIT;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_PHASE_CHANGE;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        return ATTACK_GOES_ON;
    }
    if (tick_step_timer_ai_attackPhaseStep(attackVars)) {
        return ATTACK_GOES_ON;
    }
    return exit_attack_state_object_exitAttackState(battleObj);
}

Next ai_attackPhaseStep(void) {
    ExitAttackResult result = ai_attack_phase_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStep_80F16E0 ── */
void spawn_linked_object_sub_80C92CC(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                     BattleObject *parent, u32 damage);

enum {
    HIT_EFFECT_PARAMS_battle_aiAttackStep_80F16E0 = 0xA0204,
    HIT_EFFECT_Z = 0xA0000,
    HIT_EFFECT_FRAMES = 0x5A, /* 10 frames for each of the 4 * 2 hits, and 10 more */
    HIT_EFFECT_END_STEP = 0x14
};

/* Attack step: add the boost to the damage and spawn the hit effect on the object's panel, then wait until the effect
 * is over. */
void ai_attack_step_sub_80F16E0(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        attack->Damage += attack->AttackBoost;
        spawn_linked_object_sub_80C92CC(object->PanelX, object->PanelY, attack->HitElementFlags, HIT_EFFECT_Z,
                                        HIT_EFFECT_PARAMS_battle_aiAttackStep_80F16E0, object,
                                        attack->DamageAndExtraDamage);
        attack->StepTimer = HIT_EFFECT_FRAMES;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        attack->StepAndInitFlag = HIT_EFFECT_END_STEP;
    }
}

/* battle_aiAttackStep_80F16E0(r5 = battle object, r7 = attack vars) */
Next battle_aiAttackStep_80F16E0(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    ai_attack_step_sub_80F16E0(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_beastSpikeTick ── */
/* Beast spike AI tick.
 * First tick: arm the attack (element 4, animation 4, cannot slide) and start a 6-tick timer.
 * Later ticks: count the timer down. When it reaches zero, set the attack step to 0x18. */
#define BEAST_SPIKE_ANIM        4
#define BEAST_SPIKE_TIMER_START 6
#define BEAST_SPIKE_ATTACK_STEP 0x18

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Returns the object's collision data address on the arming tick (from setting the flag),
 * otherwise the value passed in, unchanged. */
u32 beast_spike_tick_impl(BattleObject *object, AIAttackVars *attackVars, u32 collisionDataAddr) {
    if (attackVars->StepInitialized == 0) {
        /* First tick: arm the attack and stop the object from sliding. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = BEAST_SPIKE_ANIM;
        SetFlagResult flagResult = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
        attackVars->StepTimer = BEAST_SPIKE_TIMER_START;
        return (uintptr_t)flagResult.collisionData;
    }

    /* Count down. The original compares the 32-bit result signed, so a timer
     * of 0 becomes -1 and is treated as expired. */
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer > 0) {
        return collisionDataAddr;
    }

    /* The original stores the attack step as a halfword: the low byte goes to
     * AttackStep and the high byte, 0, goes to the byte after it (StepInitialized). */
    attackVars->AttackStep = BEAST_SPIKE_ATTACK_STEP;
    attackVars->StepInitialized = 0;
    return collisionDataAddr;
}

Next ai_beastSpikeTick(void) {
    beast_spike_tick_impl(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackBlinkStep ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum { BLINK_COLLISION_REGION = 1, BLINK_CLEARED_OBJECT_FLAG = 0x40, BLINK_LAST_CLEARED_FLAG_BIT = 0x16 };

/* ai_attackBlinkStep: 080F1756-080F17C4 THUMB, bn6f asm31.s:130235
 *
 * Attack-blink AI step. On the first step, claim the attack element, play
 * animation 3, move the object from its current panel to its future panel,
 * and arm an 8-frame timer. On later steps, count the timer down and end the
 * attack once it runs out.
 *
 * The collision data value and the panel Y value passed in are returned
 * unchanged while the timer is still running.
 */
AttackBlinkStepResult attack_blink_step(BattleObject *battleObject, AIAttackVars *attackVars, u32 collisionData,
                                        u32 oldPanelY) {
    if (attackVars->StepInitialized == 0) {
        /* First step: mark the element as claimed and start animation 3. */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = CUR_ANIM_ANIM_WAIT;

        /* Release the current panel reservation. */
        u8 panelX = battleObject->PanelX;
        u8 panelY = battleObject->PanelY;
        remove_panel_reserve(panelX, panelY, (uintptr_t)battleObject);

        /* Move onto the future panel and release its reservation. */
        u8 futureX = battleObject->FuturePanelX;
        u8 futureY = battleObject->FuturePanelY;
        battleObject->PanelX = futureX;
        battleObject->PanelY = futureY;
        remove_panel_reserve(futureX, futureY, (uintptr_t)battleObject);

        /* Refresh the object's position and collision state. */
        set_coordinates_from_panels(battleObject);
        oldPanelY = update_collision_panels_object_updateCollisionPanels(battleObject).old_y;
        set_collision_region_object_setCollisionRegion(battleObject, BLINK_COLLISION_REGION);

        /* Update the object's movement flags. */
        clear_object_flags(BLINK_CLEARED_OBJECT_FLAG, battleObject);
        object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battleObject);
        collisionData = clear_object_flags(1u << BLINK_LAST_CLEARED_FLAG_BIT, battleObject).collision_data;

        /* Arm the step timer. */
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_PHASE_CHANGE;
    } else {
        /* Later steps: count the timer down; end the attack when it reaches zero. */
        s32 remaining = attackVars->StepTimer - 1;
        attackVars->StepTimer = remaining;
        if (remaining <= 0) {
            ExitAttackResult exitState = exit_attack_state_object_exitAttackState(battleObject);
            collisionData = exitState.ai_or_collision_data;
            oldPanelY = (oldPanelY & exitState.keep_mask) | exitState.ai_data;
        }
    }

    return (AttackBlinkStepResult){collisionData, oldPanelY};
}

Next ai_attackBlinkStep(void) {
    AttackBlinkStepResult result = attack_blink_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_aiDispatchAttack_80F17C4 ── */
/* the handlers of off_80F17D8 (typed functions, called directly) */
void step_ai_attack(BattleObject *obj, AIAttackVars *atk);
void snake_arm_ai_step(u32 sound_param, BattleObject *battle_obj, AIAttackVars *attack_vars);
ExitTimerResult battleObject_attackVars_tickExitTimer(u32 previous_exit_value, u32 previous_ai_data,
                                                      BattleObject *object, AIAttackVars *vars);
/*
 * AI attack dispatch for a battle object.
 *
 * The object's "attack step" byte selects one of three attack handlers from
 * the table at off_80F17D8 via an unscaled word load (table base + element),
 * so valid element bytes step through the table in 4-byte strides exactly as
 * the original does. The handler is then called (not tail-called: the original
 * returns here first and restores the caller's saved state). It is entered with
 *   first argument  = attack step
 *   second argument = its own entry address (left over from the table load)
 *   the remaining argument registers untouched from this dispatch's caller,
 * and whatever it leaves in its output registers is this function's output state.
 */

/* Selectors of off_80F17D8 (a byte offset; the ROM words, in order: 0x080f17e5, 0x080f1809, 0x080f1889). */
enum {
    RUN_BATTLE_AI_ATTACK_WINDUP_STEP_WOOD_80F17E4 = 0,
    RUN_BATTLE_OBJECT_AI_SPAWN_SNAKE_ARM_ATTACK_80F1808 = 4,
    RUN_BATTLE_OBJECT_ATTACK_VARS_TICK_EXIT_TIMER_80F1888 = 8,
};

/* Look up and invoke the attack handler for the object's current attack step. */
static void dispatch_attack(AIAttackVars *self, u32 self_addr, BattleObject *obj) {
    u32 hitElement = self->AttackStep;
    /* Attack handler table, indexed by the raw attack step byte */
    switch (hitElement) {
    case RUN_BATTLE_AI_ATTACK_WINDUP_STEP_WOOD_80F17E4:
        step_ai_attack(obj, self);
        break;
    case RUN_BATTLE_OBJECT_AI_SPAWN_SNAKE_ARM_ATTACK_80F1808:
        snake_arm_ai_step(0, obj, self);
        break;
    case RUN_BATTLE_OBJECT_ATTACK_VARS_TICK_EXIT_TIMER_80F1888:
        battleObject_attackVars_tickExitTimer(0, 0, obj, self);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b550) */
        break;
    }
}

Next battleObject_aiDispatchAttack_80F17C4(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r7 = R7;
    dispatch_attack(G(AIAttackVars, R7), R7, G(BattleObject, R5));
    R7 = saved_r7;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackWindupStepWood_80F17E4 ── */
/* AI attack step handler (obj = battle object, atk = AI attack vars).
 *
 * First invocation (StepInitialized == 0): initialize the attack: pick element
 * 4, play animation 0xF on the object, and load the step timer from the
 * attack's boost byte.
 * Later invocations: count the step timer down; once it reaches 0, write
 * element 4 into AttackStep to mark the attack's hit phase. */
void step_ai_attack(BattleObject *obj, AIAttackVars *atk) {
    if (atk->StepInitialized == 0) {
        /* Wind-up not started yet: begin the attack. */
        atk->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_WAIT_TIMER;
        atk->StepTimer = atk->AttackBoost2;
    } else {
        /* Tick the step timer. It is compared as a signed value, so a timer
         * that is already 0 goes negative and counts as expired. */
        s32 remaining = atk->StepTimer - 1;
        atk->StepTimer = remaining;
        if (remaining <= 0) {
            /* The original stores AI_ATTACK_STEP_START as one halfword at
             * AttackStep, which also writes StepInitialized (the high byte).
             * Both bytes are written here so the result is the same. */
            atk->AttackStep = AI_ATTACK_STEP_START & 0xFF;
            atk->StepInitialized = AI_ATTACK_STEP_START >> 8;
        }
    }
}

/* battle_aiAttackWindupStepWood_80F17E4(r5 = battle object, r7 = AI attack vars) -> nothing */
Next battle_aiAttackWindupStepWood_80F17E4(void) {
    step_ai_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_aiSpawnSnakeArmAttack_80F1808 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
ObjectFlip read_object_flip(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* battleObject_aiSpawnSnakeArmAttack_80F1808 (bn6f, 080F1808-080F1888)
 *
 * Snake-arm attack AI step. If the attack is not armed yet, arm it, set the
 * windup animation, play the arm sound and start the step timer. Once armed,
 * count the timer down: at the spawn time, spawn the snake-arm collision region
 * and effect; when the timer runs out (<= 0), set the hit element. */

enum {
    SNAKE_ARM_ANIM_WINDUP = 0x10, /* animation: arm windup */
    SNAKE_ARM_SOUND = 0x10A,      /* sound effect: arm windup */
    SNAKE_ARM_STEP_TIMER_START = 0x1E,
    SNAKE_ARM_STEP_TIMER_SPAWN = 0x14,
    SNAKE_ARM_HIT_ELEMENT_ON = 8,
    SNAKE_ARM_REGION_PARAMS = 0x0700FF11,
    SNAKE_ARM_EFFECT_FLIP_BITS = 0x33,
    SNAKE_ARM_EFFECT_Z = 0x00100000 /* 16.16 fixed-point height */
};

/* Spawn the collision region and the effect for the snake-arm attack. */
static void spawn_snake_arm_attack(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    u32 front = front_direction_of(battle_obj).facing_multiplier;
    u32 panel_x = battle_obj->PanelX;
    u32 panel_y = battle_obj->PanelY;
    u32 element = attack_vars->HitElementFlags;
    u32 damage = attack_vars->DamageAndExtraDamage;
    u32 attack_boost = attack_vars->AttackBoost;

    /* Collision region at the panel in front of the attacker. */
    spawn_collision_region_impl(front + panel_x, panel_y, element, 0, SNAKE_ARM_REGION_PARAMS, battle_obj,
                                attack_boost + damage, 1);

    /* Effect at the panel in front of the attacker, with the facing flip in its parameters. */
    u32 flip = read_object_flip(battle_obj).flipped;
    u32 effect_params = (flip << 8) + SNAKE_ARM_EFFECT_FLIP_BITS;

    u32 front_offset = front_direction_of(battle_obj).facing_multiplier;
    u32 target_x = front_offset + battle_obj->PanelX;
    u32 target_y = battle_obj->PanelY;
    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(target_x, target_y);

    spawn_effect_object_0(coords.x, coords.y, SNAKE_ARM_EFFECT_Z, effect_params);
}

void snake_arm_ai_step(u32 sound_param, BattleObject *battle_obj, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        /* Not armed yet: start the windup and the step timer. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        battle_obj->CurAnim = SNAKE_ARM_ANIM_WINDUP;
        play_sound_effect(SNAKE_ARM_SOUND, sound_param);
        attack_vars->StepTimer = SNAKE_ARM_STEP_TIMER_START;
        return;
    }

    /* Armed: count the timer down. The signed 32-bit result is kept so that a
     * timer of 0 gives -1 in the test below. */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;

    if (timer == SNAKE_ARM_STEP_TIMER_SPAWN) {
        spawn_snake_arm_attack(battle_obj, attack_vars);
        return;
    }
    if (timer > 0) {
        return;
    }

    /* Timer expired: set the hit element. */
    attack_vars->StepAndInitFlag = SNAKE_ARM_HIT_ELEMENT_ON;
}

Next battleObject_aiSpawnSnakeArmAttack_80F1808(void) {
    /* The callees can leave r4 to r7 different; the original keeps them, so
     * hold the entry values and write them back. */
    u32 saved_r4 = R4, saved_r5 = R5;
    u32 saved_r6 = R6, saved_r7 = R7;
    snake_arm_ai_step(R2, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_attackVars_tickExitTimer_80F1888 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* The two values the exit timer hands back to its caller. */

/* Tick an AI attack's exit timer.
 *
 * While an attack is winding down its exit element has not been chosen yet
 * (StepInitialized == 0): choose element 4, switch the object to anim 7 and
 * load the step timer with the attack's cycle count. Otherwise the step timer
 * counts down each tick; when it expires the object leaves its attack state.
 *
 * The incoming values are returned unchanged while the attack is not exited. */
ExitTimerResult battleObject_attackVars_tickExitTimer(u32 previous_exit_value, u32 previous_ai_data,
                                                      BattleObject *object, AIAttackVars *vars) {
    ExitTimerResult result = {previous_exit_value, previous_ai_data};

    if (vars->StepInitialized == 0) {
        /* First tick of the exit: set up the exit element, anim and timer. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = CUR_ANIM_CHARGE_HOLD;
        vars->StepTimer = vars->TimerOrCycles;
        return result;
    }

    /* Count the step timer down one tick and store the new value. */
    s32 ticks_left = vars->StepTimer - 1;
    vars->StepTimer = ticks_left;

    /* Still counting down: nothing else to do this tick. */
    if (ticks_left > 0) {
        return result;
    }

    /* Timer expired: let the object leave its attack state. */
    ExitAttackResult exit = exit_attack_state_object_exitAttackState(object);
    const u32 *exit_value = (const u32 *)&exit; /* the first member of the exit result */
    result.exit_value = *exit_value;
    result.ai_data = (previous_ai_data & exit.keep_mask) | exit.ai_data;
    return result;
}

Next battleObject_attackVars_tickExitTimer_80F1888(void) {
    ExitTimerResult result = battleObject_attackVars_tickExitTimer(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchHitElementAttack ── */
enum {
    /* byte offsets into the hit-element handler table */
    ATTACK_STEP_SPAWN_CHILD = 0,
    ATTACK_STEP_SWEEP_FRONT_ROW = 4,
    HIT_ELEMENT_WOOD = 8
};

/* What the chosen hit-element handler leaves behind for the caller. */

AttackStepResult_sub_80F18CC ai_attack_step_sub_80F18CC(u32 spawn_result, u32 spawn_param_a, u32 spawn_param_b,
                                                        BattleObject *obj, AIAttackVars *vars);
SweepTickResult sweep_front_row_tick(BattleObject *object, AIAttackVars *attackVars, u32 r1, u32 r2, bool carry,
                                     bool overflow);
WoodAttackResult begin_wood_attack(BattleObject *object, AIAttackVars *attackVars, u32 r1);

/* Run the attack routine that matches the AI attack's attack step.
 * AttackStep is already a byte offset into the handler table. */
static void dispatch_attack_step_attack(BattleObject *object, AIAttackVars *attack_vars, u32 spawn_param_a,
                                        u32 spawn_param_b, bool entry_carry, bool entry_overflow) {
    u32 element_offset = attack_vars->AttackStep;
    u32 handler = off_80F18C0[element_offset / sizeof(*off_80F18C0)]; /* Hit-element handler table in ROM */

    switch (element_offset) {
    case ATTACK_STEP_SPAWN_CHILD: {
        ai_attack_step_sub_80F18CC(handler, spawn_param_a, spawn_param_b, object, attack_vars);
        break;
    }
    case ATTACK_STEP_SWEEP_FRONT_ROW: {
        sweep_front_row_tick(object, attack_vars, handler, spawn_param_a, entry_carry, entry_overflow);
        /* carry and overflow of adding the operand to itself */
        break;
    }
    case HIT_ELEMENT_WOOD: {
        begin_wood_attack(object, attack_vars, handler);
        break;
    }
    default: /* past the handler table: out of domain */
        break;
    }
}

/* ai_dispatchHitElementAttack(attack_vars = AI attack vars) */
Next ai_dispatchHitElementAttack(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, attack_vars = R7;
    dispatch_attack_step_attack(G(BattleObject, object), G(AIAttackVars, attack_vars), R2, R3, CARRY_FLAG(),
                                OVERFLOW_FLAG());
    R5 = object;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnChildThenWaitStep_80F18CC ── */
u32 spawn_linked_child_battleObject_spawnLinkedChildAtOwnerPos_80E40C2(u32 r1, u32 r2, u32 r3, u32 r4,
                                                                       BattleObject *owner, u16 *extra_vars_addr);

/* aiAttack_spawnChildThenWaitStep_80F18CC: AI attack step. Each frame it either launches the attack (first frame,
 * when StepInitialized is 0) or counts down StepTimer and arms the attack step when it runs out.
 *
 * The condition flags come from different instructions on each path: the launch path keeps the
 * carry and overflow left by the spawn call, the countdown path takes them from the timer
 * subtraction (which can never overflow). */

AttackStepResult_sub_80F18CC ai_attack_step_sub_80F18CC(u32 spawn_result, u32 spawn_param_a, u32 spawn_param_b,
                                                        BattleObject *obj, AIAttackVars *vars) {
    AttackStepResult_sub_80F18CC out;

    if (vars->StepInitialized == 0) {
        /* First frame: set the attack element and add the boost to the damage */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        u16 damage = vars->Damage;
        u16 boost = vars->AttackBoost;
        vars->Damage = damage + boost;
        obj->CurAnim = CUR_ANIM_STEP_BACK;

        /* Spawn the attack effect child at the owner's position */
        out.spawn_result = spawn_linked_child_battleObject_spawnLinkedChildAtOwnerPos_80E40C2(
            boost, spawn_param_a, spawn_param_b, 1, obj, (u16 *)&vars->ScratchVarWord);
        vars->StepTimer = AI_ATTACK_STEP_TIMER_VELOCITY_STEP;

        out.value = AI_ATTACK_STEP_TIMER_VELOCITY_STEP;
        out.spawned = true;
        out.timer_carry = false;
    } else {
        /* Count the step timer down; when it runs out, switch the attack step */
        u16 timer = vars->StepTimer;
        u32 timer_next = timer - 1;
        vars->StepTimer = timer_next;
        out.timer_carry = timer != 0;

        if ((s32)timer_next > 0) {
            out.value = timer_next;
        } else {
            vars->StepAndInitFlag = AI_ATTACK_STEP_START;
            out.value = AI_ATTACK_STEP_START;
        }
        out.spawn_result = spawn_result;
        out.spawned = false;
    }
    return out;
}

Next aiAttack_spawnChildThenWaitStep_80F18CC(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6;
    AttackStepResult_sub_80F18CC res =
        ai_attack_step_sub_80F18CC(R1, R2, R3, G(BattleObject, object), G(AIAttackVars, R7));
    SET_FLAGS_NZ(res.value);
    cpu.c = res.timer_carry || (res.spawned && CARRY_FLAG());
    cpu.v = res.spawned && OVERFLOW_FLAG();
    R0 = res.value, R1 = res.spawn_result;
    R4 = saved_r4, R5 = object, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_sweepFrontRowTick_80F1902 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline u32 call_camera_initShakeEffect_80302a8_aiAttack_sweepFrontRowTick_80F1902(u32 magnitude, u32 duration) {
    return camera_initShakeEffect((u16)magnitude, (u16)duration);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void attack_sweep_front_row(BattleObject *obj, AIAttackVars *attack_vars);

enum {
    SWEEP_PHASE_INIT = 0,
    SWEEP_ANIM = 0x12,
    SWEEP_DURATION = 0x1E,    /* frames the tick state lasts */
    SWEEP_STRIKE_TIME = 0x14, /* timer value at which the row is hit */
    SWEEP_SFX = 0x10C,
    SWEEP_SHAKE_STRENGTH = 2,
    SWEEP_SHAKE_DURATION = 0x1E,
    SWEEP_END_STEP = 8 /* written to the step when the timer runs out */
};

/* Record linked through the attack's scratch variable; layout as this function uses it. */
typedef struct {
    u8 pad_00[9];
    u8 unk_09;
} SweepLinkedRecord;

/* Encode a carry/overflow pair as the operand x of the flag-setting addition x + x. */
static u32 carry_overflow_operand(bool carry, bool overflow) {
    return (carry << 31) | ((carry ^ overflow) << 30);
}

/* One frame of the front-row sweep attack. The first frame starts the animation and timer;
 * later frames count down, shaking the screen and hitting the front row partway through.
 * The incoming carry and overflow are kept on the first frame. */
SweepTickResult sweep_front_row_tick(BattleObject *object, AIAttackVars *attackVars, u32 handlerAddress, u32 spawnParam,
                                     bool carry, bool overflow) {
    SweepTickResult result;

    if (attackVars->StepInitialized == SWEEP_PHASE_INIT) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = SWEEP_ANIM;
        attackVars->StepTimer = SWEEP_DURATION;

        u32 linkedAddress = attackVars->ScratchVarWord;
        result.timer = SWEEP_DURATION;
        result.nzValue = linkedAddress;
        if (linkedAddress != 0) {
            ((SweepLinkedRecord *)attackVars->ScratchObject)->unk_09 = 1;
            result.nzValue = 1;
        }
        result.cvOperand = carry_overflow_operand(carry, overflow);
        return result;
    }

    u32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer == SWEEP_STRIKE_TIME) {
        u32 shake = call_camera_initShakeEffect_80302a8_aiAttack_sweepFrontRowTick_80F1902(SWEEP_SHAKE_STRENGTH,
                                                                                           SWEEP_SHAKE_DURATION);
        SoundQueueFlags sound = play_sound_effect(SWEEP_SFX, shake);
        attack_sweep_front_row(object, attackVars);

        /* the flags are those of the sound queue's final addition */
        u32 sum = sound.lhs + sound.rhs;
        bool soundCarry = sum < sound.lhs;
        bool soundOverflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;

        result.timer = SWEEP_SFX;
        result.nzValue = sum;
        result.cvOperand = carry_overflow_operand(soundCarry, soundOverflow);
        return result;
    }

    result.timer = timer;
    if ((s32)timer <= 0) {
        attackVars->StepAndInitFlag = SWEEP_END_STEP;
        result.timer = SWEEP_END_STEP;
    }
    result.nzValue = result.timer;
    /* comparing the timer with zero leaves carry set and overflow clear */
    result.cvOperand = carry_overflow_operand(true, false);
    return result;
}

/* aiAttack_sweepFrontRowTick_80F1902(r5 = battle object, r7 = attack vars) */
Next aiAttack_sweepFrontRowTick_80F1902(void) {
    u32 object = R5;
    SweepTickResult result =
        sweep_front_row_tick(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_beginWoodAttack ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    WOOD_ATTACK_ANIM = 7,
    WOOD_ATTACK_FRAMES = 30,
    LINKED_OBJECT_ACTION_ATTACK = 2 /* action given to the object held in ScratchVar */
};

/* Wood attack: the first frame sets the element, animation and duration (and signals the
 * linked object, if any). Later frames count down and leave the attack state at zero.
 * The incoming linked state is passed through on the paths that do not change it. */
WoodAttackResult begin_wood_attack(BattleObject *object, AIAttackVars *attackVars, u32 incoming_linked_state) {
    WoodAttackResult result = {0, incoming_linked_state};

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = WOOD_ATTACK_ANIM;
        attackVars->StepTimer = WOOD_ATTACK_FRAMES;
        result.timer = WOOD_ATTACK_FRAMES;

        if (attackVars->ScratchVarWord != 0) {
            result.linked_state = LINKED_OBJECT_ACTION_ATTACK;
            attackVars->ScratchObject->CurAction = result.linked_state;
        }
        return result;
    }

    result.timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = result.timer;

    if ((s32)result.timer <= 0) {
        ExitAttackResult exitState = exit_attack_state_object_exitAttackState(object);
        result.timer = 0;
        result.linked_state = exitState.ai_or_collision_data;
    }
    return result;
}

/* ai_beginWoodAttack(r5 = battle object, r7 = attack vars) */
Next ai_beginWoodAttack(void) {
    WoodAttackResult result = begin_wood_attack(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R0 = result.timer;
    R1 = result.linked_state;
    RETURN_TO_CALLER();
}

/* ── ai_attackSweepFrontRow ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelStrikeResult spawn_type6a_panel_strike(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                            BattleObject *parent, u32 damageWord);

/* ai_attackSweepFrontRow: 080F197A-080F19D4 THUMB
 *
 * Sweeps the 6 panels in front of the attacker along its row. Each panel that
 * is on the grid gets a panel-strike attack, each one 5 frames after the one
 * before. The first panel off the grid ends the sweep early.
 */

enum {
    SWEEP_LENGTH = 6,                              /* panels reached in front of the attacker */
    HIT_STAGGER_FRAMES = 5,                        /* delay between neighbouring strikes */
    STRIKE_PARAM_BYTE1_ai_attackSweepFrontRow = 7, /* fixed byte 1 of the strike's parameter word */
    STRIKE_PARAM_BYTE2_ai_attackSweepFrontRow = 5  /* fixed byte 2 of the strike's parameter word */
};

/* fixed top byte of the strike's parameter word; also passed on its own */
#define STRIKE_PARAM_TOP (0xFFu << 24)

void attack_sweep_front_row(BattleObject *obj, AIAttackVars *attack_vars) {
    for (u32 distance = 1; distance <= SWEEP_LENGTH; distance++) {
        u32 front = front_direction_of(obj).facing_multiplier;
        u32 column = front * distance + obj->PanelX;
        u32 panel_y = obj->PanelY;

        if (!panel_on_grid(column, panel_y).valid) {
            break;
        }

        /* The low byte of the parameter word is this strike's delay. */
        u32 strike_params = (distance - 1) * HIT_STAGGER_FRAMES | (STRIKE_PARAM_BYTE1_ai_attackSweepFrontRow << 8) |
                            (STRIKE_PARAM_BYTE2_ai_attackSweepFrontRow << 16) | STRIKE_PARAM_TOP;

        spawn_type6a_panel_strike(column, panel_y, attack_vars->HitElementFlags, STRIKE_PARAM_TOP, strike_params, obj,
                                  attack_vars->DamageAndExtraDamage);
    }
}

/* Thin adapter: the attacker object stays where the caller keeps it. */
Next ai_attackSweepFrontRow(void) {
    u32 object = R5;
    attack_sweep_front_row(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchFrontAttackStep_80F19D4 ── */
FrontAttackStepResult front_attack_step(Rec_front_attack_step_battleObject *battleObject,
                                        Rec_front_attack_step_attackVars *attackVars);
void run_timed_attack_anim(BattleObject *object, AIAttackVars *attack);

/* Byte offsets into the attack-step table, as held in the attack step. */
enum { STEP_FRONT_ATTACK = 0, STEP_TIMED_ANIM = 4 };

typedef struct {
    u32 value;        /* what the step routine returned */
    bool isFrontStep; /* the front attack step ran, so its flags apply */
    bool carry;       /* carry of the front step's final addition, else false */
    bool overflow;    /* overflow of that addition, else false */
} AttackStepResult;

/* Runs the attack-step routine that the attacker's attack step selects.
 * The routine's table address is stored in *stepAddress before it runs. */
static AttackStepResult dispatch_attack_step_sub_80F19D4(BattleObject *object, AIAttackVars *attackVars,
                                                         u32 *stepAddress) {
    AttackStepResult step = {attackVars->AttackStep, false, false, false};

    *stepAddress = off_80F19E8[step.value / sizeof(*off_80F19E8)];
    switch (step.value) {
    case STEP_FRONT_ATTACK: {
        FrontAttackStepResult front = front_attack_step((Rec_front_attack_step_battleObject *)object,
                                                        (Rec_front_attack_step_attackVars *)attackVars);
        u32 sum = front.flagA + front.flagB;

        step.value = front.timer_or_next_step;
        step.isFrontStep = true;
        step.carry = sum < front.flagA;
        step.overflow = (~(front.flagA ^ front.flagB) & (front.flagA ^ sum)) >> 31;
        break;
    }
    case STEP_TIMED_ANIM:
        run_timed_attack_anim(object, attackVars);
        break;
    default:
        break; /* past the two-entry table: out of domain */
    }
    return step;
}

Next aiAttack_dispatchFrontAttackStep_80F19D4(void) {
    u32 savedAttackVars = R7;
    AttackStepResult step = dispatch_attack_step_sub_80F19D4(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R0 = step.value, R7 = savedAttackVars;
    SET_FLAGS_NZ(step.isFrontStep | ((((u32)NEGATIVE_FLAG() << 31) | !ZERO_FLAG()) & (step.isFrontStep - 1)));
    cpu.c = step.carry | (!step.isFrontStep & CARRY_FLAG());
    cpu.v = step.overflow | (!step.isFrontStep & OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── ai_frontAttackStep ── */
void spawn_front_attack_regions(BattleObject *object, Rec_front_attack_step_attackVars *attack_vars,
                                CollisionRegionResult *region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    FRONT_ATTACK_ANIM = 0x16,
    FRONT_ATTACK_SOUND = 0xFB,
    /* Written over the whole step halfword once the delay ends. It is a later step,
     * not the starting one that AI_ATTACK_STEP_START names. */
    FRONT_ATTACK_STEP_AFTER_DELAY = 4
};

/* Addition operands: every bit set, only the sign bit set, or every bit but the sign bit set. */
#define ADD_OPERAND_ALL_ONES     0xFFFFFFFFu
#define ADD_OPERAND_SIGN_BIT     0x80000000u
#define ADD_OPERAND_MAX_POSITIVE 0x7FFFFFFFu

/* Picks two addends whose sum produces the wanted carry and overflow. */
static void carry_overflow_operands_ai_frontAttackStep(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry) {
        *a = overflow ? ADD_OPERAND_SIGN_BIT : ADD_OPERAND_ALL_ONES;
        *b = overflow ? ADD_OPERAND_SIGN_BIT : 1u;
    } else {
        *a = overflow ? ADD_OPERAND_MAX_POSITIVE : 0u;
        *b = overflow ? 1u : 0u;
    }
}

/* Front attack, one step per frame.
 * First call: mark the attack as started, play the front attack animation and
 * sound, and arm the step timer (30 frames). Later calls: count the timer down,
 * and when it runs out, move the attack on to its next step. */
FrontAttackStepResult front_attack_step(Rec_front_attack_step_battleObject *battleObject,
                                        Rec_front_attack_step_attackVars *attackVars) {
    FrontAttackStepResult out;

    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        battleObject->CurAnim = FRONT_ATTACK_ANIM;

        CollisionRegionResult region = {0};
        spawn_front_attack_regions((BattleObject *)battleObject, attackVars, &region);

        /* The sound call is given the panel row the region spawn ended on. */
        SoundQueueFlags sound = play_sound_effect(FRONT_ATTACK_SOUND, region.panel_y);

        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        out.timer_or_next_step = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;

        /* Carry and signed overflow of the addition the sound call reports. */
        u32 sum = sound.lhs + sound.rhs;
        bool carry = sum < sound.lhs;
        bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
        carry_overflow_operands_ai_frontAttackStep(carry, overflow, &out.flagA, &out.flagB);
    } else {
        u32 timer = attackVars->StepTimer;
        u32 remaining = timer - 1;
        attackVars->StepTimer = remaining;

        if ((s32)remaining > 0) {
            out.timer_or_next_step = remaining;
        } else {
            attackVars->StepAndInitFlag = FRONT_ATTACK_STEP_AFTER_DELAY;
            out.timer_or_next_step = FRONT_ATTACK_STEP_AFTER_DELAY;
        }

        carry_overflow_operands_ai_frontAttackStep(timer != 0, false, &out.flagA, &out.flagB);
    }
    return out;
}

/* ai_frontAttackStep: r5 = battle object, r7 = attack vars. */
Next ai_frontAttackStep(void) {
    FrontAttackStepResult result =
        front_attack_step(G(Rec_front_attack_step_battleObject, R5), G(Rec_front_attack_step_attackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_playAnim7ThenExitAttackStep_80F1A1E ── */
enum { TIMED_ANIM_ANIMATION = 7, TIMED_ANIM_FRAMES = 0x14 };

/* Last step of an attack: the object plays one animation and waits for a fixed time. Then it leaves the attack state, idle. */
void run_timed_attack_anim(BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = TIMED_ANIM_ANIMATION;
        attack->StepTimer = TIMED_ANIM_FRAMES;
        return;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        object->CurAnim = 0;
        exit_attack_state_object_exitAttackState(object);
    }
}

/* battle_playAnim7ThenExitAttackStep_80F1A1E(r5 = battle object, r7 = attack vars) */
Next battle_playAnim7ThenExitAttackStep_80F1A1E(void) {
    run_timed_attack_anim(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchHitElementAction ── */
StrikeTickOutcome strike_front_panels_tick(BattleObject *obj,
                                           Rec_count_down_step_timer_aiAttack_strikeFrontPanelsTick_80F1A60_vars *vars);
TimedAttackStep timed_attack_step_update(BattleObject *object, AIAttackVars *attack_vars, u32 exit_leftover, bool carry,
                                         bool overflow);

/* The attack's AttackStep is a byte offset into the handler table at off_80F1A58. */
enum { ACTION_STRIKE_FRONT_PANELS = 0, ACTION_TIMED_ATTACK_STEP = 4 };

/* Runs the attack action selected by the attack's AttackStep value. */
static void dispatch_attack_step_action(BattleObject *object, AIAttackVars *attack_vars, bool carry, bool overflow) {
    u8 action = attack_vars->AttackStep;
    u32 handler_address = off_80F1A58[action / sizeof(*off_80F1A58)];

    switch (action) {
    case ACTION_STRIKE_FRONT_PANELS:
        strike_front_panels_tick(object,
                                 (Rec_count_down_step_timer_aiAttack_strikeFrontPanelsTick_80F1A60_vars *)attack_vars);
        break;
    case ACTION_TIMED_ATTACK_STEP:
        timed_attack_step_update(object, attack_vars, handler_address, carry, overflow);
        break;
    default: /* past the end of the two-entry table: out of domain */
        break;
    }
}

/* ai_dispatchHitElementAction: r5 = the attacking object, r7 = attack vars (kept across the call). */
Next ai_dispatchHitElementAction(void) {
    u32 attack_vars = R7, saved_r4 = R4;
    dispatch_attack_step_action(G(BattleObject, R5), G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    R7 = attack_vars;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_strikeFrontPanelsTick_80F1A60 ── */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_aiAttack_strikeFrontPanelsTick_80F1A60(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_aiAttack_strikeFrontPanelsTick_80F1A60;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_aiAttack_strikeFrontPanelsTick_80F1A60
call_object_getCoordinatesForPanels_aiAttack_strikeFrontPanelsTick_80F1A60(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_aiAttack_strikeFrontPanelsTick_80F1A60){result.x, result.y};
}

void damage_flagged_panels_in_front(BattleObject *obj, AIAttackVars *attack_vars);
CollisionRegionResult spawn_fixed_collision_region(BattleObject *template_obj, u32 damage, u32 region_colors);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    STRIKE_SOUND_aiAttack_strikeFrontPanelsTick_80F1A60 = 0xB8,
    STRIKE_EFFECT_PARAMS = 0x41, /* low byte of the spawn effect's parameters; facing goes above it */
    STRIKE_EFFECT_HEIGHT_aiAttack_strikeFrontPanelsTick_80F1A60 =
        0x200000,                  /* 16.16 fixed-point height of the spawn effect */
    ATTACK_STEP_AFTER_STRIKE = 0x4 /* attack step selected once the strike timer runs out */
};

#define MOST_NEGATIVE_S32 0x80000000u

/* Carry clear with overflow set cannot be produced by a compare with this result; it is approximated
 * as carry clear, overflow clear. */
static CmpOperands_aiAttack_strikeFrontPanelsTick_80F1A60 cmp_operands_for_flags_aiAttack_strikeFrontPanelsTick_80F1A60(
    u32 result, bool carry, bool overflow) {
    CmpOperands_aiAttack_strikeFrontPanelsTick_80F1A60 ops;
    if (carry && overflow) {
        /* negative minus positive wraps into the wrong sign: signed overflow, no borrow */
        ops.a = MOST_NEGATIVE_S32;
        ops.b = MOST_NEGATIVE_S32 - result;
    } else if (carry) {
        ops.a = result;
        ops.b = 0;
    } else {
        /* result wraps around, so there is a borrow and carry is clear */
        ops.a = 0;
        ops.b = 0u - result;
    }
    return ops;
}

/* Strike phase: lock the attack, boost damage, hit the panels, play the sound and spawn the effect. */
static StrikeTickOutcome strike_front_panels(BattleObject *obj, AIAttackVars *attack_vars) {
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    obj->CurAnim = CUR_ANIM_COUNTDOWN;
    attack_vars->Damage += attack_vars->AttackBoost;

    damage_flagged_panels_in_front(obj, attack_vars);

    CollisionRegionResult region = spawn_fixed_collision_region(obj, 0, 0);

    /* The sound call's parameter is whatever the region spawn produced as its panel row. */
    play_sound_effect(STRIKE_SOUND_aiAttack_strikeFrontPanelsTick_80F1A60, region.panel_y);

    /* Effect parameter: facing in the high byte */
    u32 facing = call_object_getFlip_aiAttack_strikeFrontPanelsTick_80F1A60(obj);
    u32 effect_params = (facing << 8) + STRIKE_EFFECT_PARAMS;

    call_object_getCoordinatesForPanels_result_aiAttack_strikeFrontPanelsTick_80F1A60 panel =
        call_object_getCoordinatesForPanels_aiAttack_strikeFrontPanelsTick_80F1A60(obj->PanelX, obj->PanelY);
    spawn_effect_object_0(panel.x, panel.y, STRIKE_EFFECT_HEIGHT_aiAttack_strikeFrontPanelsTick_80F1A60, effect_params);

    /* The effect spawn leaves carry and overflow clear. */
    CmpOperands_aiAttack_strikeFrontPanelsTick_80F1A60 flags =
        cmp_operands_for_flags_aiAttack_strikeFrontPanelsTick_80F1A60(AI_ATTACK_STEP_TIMER_WAIT_STANDARD, false, false);
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    return (StrikeTickOutcome){AI_ATTACK_STEP_TIMER_WAIT_STANDARD, flags};
}

/* Countdown phase: tick the step timer; when it runs out, switch the attack step. */
static StrikeTickOutcome count_down_step_timer_aiAttack_strikeFrontPanelsTick_80F1A60(
    Rec_count_down_step_timer_aiAttack_strikeFrontPanelsTick_80F1A60_vars *vars) {
    u32 timer = vars->StepTimer;
    s32 remaining = (s32)timer - 1;
    vars->StepTimer = remaining;

    if (remaining > 0) {
        CmpOperands_aiAttack_strikeFrontPanelsTick_80F1A60 flags;
        flags.a = timer;
        flags.b = 1;
        return (StrikeTickOutcome){remaining, flags};
    }

    vars->StepAndInitFlag = ATTACK_STEP_AFTER_STRIKE;
    return (StrikeTickOutcome){ATTACK_STEP_AFTER_STRIKE, cmp_operands_for_flags_aiAttack_strikeFrontPanelsTick_80F1A60(
                                                             ATTACK_STEP_AFTER_STRIKE, timer >= 1, false)};
}

StrikeTickOutcome strike_front_panels_tick(
    BattleObject *obj, Rec_count_down_step_timer_aiAttack_strikeFrontPanelsTick_80F1A60_vars *vars) {
    if (vars->StepInitialized == 0) {
        return strike_front_panels(obj, (AIAttackVars *)vars);
    }
    return count_down_step_timer_aiAttack_strikeFrontPanelsTick_80F1A60(vars);
}

Next aiAttack_strikeFrontPanelsTick_80F1A60(void) {
    /* These registers come back with their entry values. */
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    strike_front_panels_tick(G(BattleObject, R5),
                             G(Rec_count_down_step_timer_aiAttack_strikeFrontPanelsTick_80F1A60_vars, R7));
    R4 = entryR4, R5 = entryR5;
    R6 = entryR6, R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── ai_timedAttackStepUpdate ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    TIMED_ATTACK_ANIM = 7,
    TIMED_ATTACK_IDLE_ANIM = 0,
    TIMED_ATTACK_FRAMES_ai_timedAttackStepUpdate = 20,
    KEEP_ALL_ai_timedAttackStepUpdate = -1, /* keep mask: every bit of the caller's value stays */
};

/* One frame of a fixed-length attack: the first call starts the animation and the
 * timer, later calls count down, and the last one leaves the attack state. */
TimedAttackStep timed_attack_step_update(BattleObject *object, AIAttackVars *attack_vars, u32 exit_leftover, bool carry,
                                         bool overflow) {
    /* until the attack state is left, the caller's values are all kept */
    TimedAttackStep step = {0, carry, overflow, {exit_leftover, 0, KEEP_ALL_ai_timedAttackStepUpdate, 0, 0}};

    /* the StepInitialized byte doubles as this step's "started" flag */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        object->CurAnim = TIMED_ATTACK_ANIM;
        attack_vars->StepTimer = TIMED_ATTACK_FRAMES_ai_timedAttackStepUpdate;
        step.value = TIMED_ATTACK_FRAMES_ai_timedAttackStepUpdate;
        return step;
    }

    u32 timer = attack_vars->StepTimer;
    u32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;
    if ((s32)remaining > 0) {
        step.value = remaining;
        step.carry = timer >= 1;
        step.overflow = false;
        return step;
    }

    object->CurAnim = TIMED_ATTACK_IDLE_ANIM;
    step.exit = exit_attack_state_object_exitAttackState(object);
    step.carry = step.exit.carry;
    step.overflow = false;
    return step;
}

/* ai_timedAttackStepUpdate(r5 = battle object, r7 = attack vars) -> r0-r3, flags */
Next ai_timedAttackStepUpdate(void) {
    u32 held_r6 = R6;
    TimedAttackStep step =
        timed_attack_step_update(G(BattleObject, R5), G(AIAttackVars, R7), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = step.value, R6 = held_r6;
    R1 = step.exit.ai_or_collision_data;
    R2 = (R2 & step.exit.keep_mask) | step.exit.object_flags, R3 = (R3 & step.exit.keep_mask) | step.exit.ai_data;
    SET_FLAGS_NZ(R0);
    cpu.c = step.carry, cpu.v = step.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_spawnFrontAttackRegions ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_spawnFrontAttackRegions(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

typedef struct {
    u32 r1, r2, r3;
    BattleObject *object;
} call_object_spawnCollisionRegion_result_ai_spawnFrontAttackRegions;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_ai_spawnFrontAttackRegions
call_object_spawnCollisionRegion_ai_spawnFrontAttackRegions(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5,
                                                            u32 r6, u32 r7, CollisionRegionResult *region) {
    *region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_ai_spawnFrontAttackRegions){
        region->panel_x, region->panel_y, region->element, region->template_object};
}

/* Spawn a collision region on each of the three panels in front of the object
 * (distance 1..3 along its facing direction). Each region takes its shape word
 * from the table at byte_80F1B18 and the attack's damage. The object pointer
 * for the next panel is the one each spawn call hands back. */
#define FRONT_REGION_FLAGS 0x0400FF01

enum { FRONT_REGION_COUNT = 3 };

void spawn_front_attack_regions(BattleObject *object, Rec_front_attack_step_attackVars *attack_vars,
                                CollisionRegionResult *region) {
    for (u32 distance = 1; distance <= FRONT_REGION_COUNT; distance++) {
        u32 facing = call_object_getFrontDirection_ai_spawnFrontAttackRegions(object);
        u32 panel_x = facing * distance + object->PanelX;
        u32 panel_y = object->PanelY;
        u32 element = attack_vars->InitFlag;
        u32 damage = attack_vars->Damage;
        u32 shape = byte_80F1B18[(distance - 1)];

        call_object_spawnCollisionRegion_result_ai_spawnFrontAttackRegions spawned =
            call_object_spawnCollisionRegion_ai_spawnFrontAttackRegions(
                panel_x, panel_y, element, 0, FRONT_REGION_FLAGS, object, damage, shape, region);
        object = spawned.object;
    }
}

/* The loop saved and restored r4, r6 and r7 on the stack; the spawn calls
 * overwrite them, so put their entry values back. */
Next ai_spawnFrontAttackRegions(void) {
    CollisionRegionResult region = REGION_NOT_SPAWNED;
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    spawn_front_attack_regions(G(BattleObject, R5), G(Rec_front_attack_step_attackVars, R7), &region);
    R3 = (R3 & ~region.done_mask) | region.element, R1 = (R1 & ~region.done_mask) | region.panel_x,
    R2 = (R2 & ~region.done_mask) | region.panel_y, R4 = saved_r4, R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_damageFlaggedPanelsInFront ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_damageFlaggedPanelsInFront(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_ai_damageFlaggedPanelsInFront(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

BattleObject *spawn_panel_damage_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                        BattleObject *sourceObj, u32 damageCounterDisabler);

/* ai_damageFlaggedPanelsInFront: 080F1B24-080F1B78 THUMB, bn6f asm31.s:135296
 *
 * For each panel in a 6-column by 3-row area, if the panel lies in front of the
 * battle object (its signed offset times the facing direction is negative) and
 * the panel's flag bits for the object's alliance are set, spawn a panel damage
 * object there.
 */
enum { SCAN_COL_FIRST = 1, SCAN_COL_LAST = 6, SCAN_ROW_FIRST = 1, SCAN_ROW_LAST = 3 };

/* Scans the flagged panels in front of the object, row by row, and spawns damage
 * objects. */
void damage_flagged_panels_in_front(BattleObject *obj, AIAttackVars *attack_vars) {
    for (u32 row = SCAN_ROW_FIRST; row <= SCAN_ROW_LAST; row++) {
        for (u32 column = SCAN_COL_FIRST; column <= SCAN_COL_LAST; column++) {
            /* Facing direction of the object: +1 or -1 */
            u32 facing = call_object_getFrontDirection_ai_damageFlaggedPanelsInFront(obj);
            u32 column_offset = obj->PanelX - column;

            /* Panel is in front of the object when facing * offset is negative */
            if ((s32)(facing * column_offset) < 0) {
                u32 panel_flags = call_object_getPanelParameters_ai_damageFlaggedPanelsInFront(column, row);
                /* Per-alliance flag mask, a word table indexed by alliance */
                u32 flag_mask = byte_80F1B70[obj->Alliance];

                if (panel_flags & flag_mask) {
                    u32 element = attack_vars->HitElementFlags;
                    u32 damage = attack_vars->DamageAndExtraDamage;
                    /* The mask table's address goes in as the spawn Z,
                     * and the column as the spawn parameters */
                    spawn_panel_damage_object(column, row, element, A_byte_80F1B70, column, obj, damage);
                }
            }
        }
    }
}

/* ai_damageFlaggedPanelsInFront: inputs r5 r7; outputs r5 r6 r7, all as they
 * went in. */
Next ai_damageFlaggedPanelsInFront(void) {
    u32 object = R5;
    damage_flagged_panels_in_front(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnCollisionRegionFixedArgs_80F1B78 ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* fixed parameter word this attack hands to every collision region it spawns */
#define FIXED_COLLISION_REGION_PARAMS 0x102FF80u

/* Spawns a collision region with all-zero placement and element arguments and the
 * fixed parameter word, using the attacking object as the template. */
CollisionRegionResult spawn_fixed_collision_region(BattleObject *template_obj, u32 damage, u32 region_colors) {
    return spawn_collision_region_impl(0, 0, 0, 0, FIXED_COLLISION_REGION_PARAMS, template_obj, damage, region_colors);
}

/* battle_spawnCollisionRegionFixedArgs_80F1B78(r5 = template object) -> r2; r4 to r7 are restored to the caller's values.
 * The spawn code still reads the fixed word and the two zero arguments from r4, r6 and r7. */
Next battle_spawnCollisionRegionFixedArgs_80F1B78(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R4 = FIXED_COLLISION_REGION_PARAMS;
    R6 = R7 = 0;
    CollisionRegionResult result = spawn_fixed_collision_region(G(BattleObject, R5), R6, R7);
    R2 = result.panel_y;
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}
