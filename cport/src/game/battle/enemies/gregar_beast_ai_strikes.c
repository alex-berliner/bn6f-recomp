/*
 * battle/enemies/gregar_beast_ai_strikes.c
 * The AI of the navi GBeast: the attacks that strike and sweep panels, and the moves to a target panel.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_dispatchStepByHitElementTable_8107184 ── */
/* the handlers of off_8107198 (typed functions, called directly) */
void ai_attack_choose_panel_and_reserve(BattleObject *obj, AIAttackVars *ai);
StepResult_aiAttack_moveToTargetPanelTick_810721C aiAttack_moveToTargetPanelTick(BattleObject *obj, AIAttackVars *ai,
                                                                                 CollisionPanelsResult *panels);
void tick_attack_sweep(BattleObject *object, AIAttackVars *attackVars, u32 *timerBefore);
AttackElementStep step_attack_step_ai_attackElementStep(AIAttackVars *attack_vars, bool carry, bool overflow);
ChargeStrikeResult_ai_attackChargeStrike update_charge_strike(BattleObject *obj, AIAttackVars *vars, bool carry,
                                                              bool overflow);
ChargeStepResult_ai_attackStepElementCharge attack_step_element_charge(BattleObject *object, AIAttackVars *attack_vars,
                                                                       u32 previous_collision_address);
FrontStrikeResult_ai_updateFrontStrikeAttack update_front_strike_attack(BattleObject *battle_object,
                                                                        AIAttackVars *attack_vars, bool carry,
                                                                        bool overflow);
StrikeStepResult_ai_attackPanelStrikeStep attack_panel_strike_step(BattleObject *obj, AIAttackVars *vars,
                                                                   u32 previous_collision_address);
ChargeTickResult tick_charged_attack(AIAttackVars *attackVars, bool carryIn, bool overflowIn);
StepAttackOutcome step_attack_update_ai_updateStepAttack(u32 held_data_pointer, BattleObject *object,
                                                         AIAttackVars *vars);
/* Selectors of off_8107198 (a byte offset; the ROM words, in order: 0x081071c1, 0x0810721d, 0x08107245, 0x08107259, 0x08107279, 0x081072b9, 0x081072ff, 0x0810733f, 0x08107389, 0x081073a9). */
enum {
    RUN_AI_ATTACK_CHOOSE_PANEL_AND_RESERVE = 0,
    RUN_AI_ATTACK_MOVE_TO_TARGET_PANEL_TICK_810721C = 4,
    RUN_AI_ATTACK_SWEEP_TICK = 8,
    RUN_AI_ATTACK_STEP = 12,
    RUN_AI_ATTACK_CHARGE_STRIKE = 16,
    RUN_AI_ATTACK_STEP_ELEMENT_CHARGE = 20,
    RUN_AI_UPDATE_FRONT_STRIKE_ATTACK = 24,
    RUN_AI_ATTACK_PANEL_STRIKE_STEP = 28,
    RUN_AI_TICK_CHARGED_ATTACK = 32,
    RUN_AI_UPDATE_STEP_ATTACK = 36,
};

/* Look up the handler for the attack's attack step and run it. The table is indexed by the
 * raw element byte, not by element * 4, matching the original `ldr r1, [r1, r0]`. */
static void dispatch_attack_by_attack_step_sub_8107184(AIAttackVars *attackVars, BattleObject *obj) {
    u32 element = attackVars->AttackStep;
    switch (element) {
    case RUN_AI_ATTACK_CHOOSE_PANEL_AND_RESERVE:
        ai_attack_choose_panel_and_reserve(obj, attackVars);
        break;
    case RUN_AI_ATTACK_MOVE_TO_TARGET_PANEL_TICK_810721C: {
        CollisionPanelsResult panels = (CollisionPanelsResult)PANELS_NOT_UPDATED;
        aiAttack_moveToTargetPanelTick(obj, attackVars, &panels);
        break;
    }
    case RUN_AI_ATTACK_SWEEP_TICK: {
        u32 timerBefore;
        tick_attack_sweep(obj, attackVars, &timerBefore);
        break;
    }
    case RUN_AI_ATTACK_STEP:
        step_attack_step_ai_attackElementStep(attackVars, false, false);
        break;
    case RUN_AI_ATTACK_CHARGE_STRIKE:
        update_charge_strike(obj, attackVars, false, false);
        break;
    case RUN_AI_ATTACK_STEP_ELEMENT_CHARGE:
        attack_step_element_charge(obj, attackVars, 0);
        break;
    case RUN_AI_UPDATE_FRONT_STRIKE_ATTACK:
        update_front_strike_attack(obj, attackVars, false, false);
        break;
    case RUN_AI_ATTACK_PANEL_STRIKE_STEP:
        attack_panel_strike_step(obj, attackVars, 0);
        break;
    case RUN_AI_TICK_CHARGED_ATTACK:
        tick_charged_attack(attackVars, false, false);
        break;
    case RUN_AI_UPDATE_STEP_ATTACK:
        step_attack_update_ai_updateStepAttack(0, obj, attackVars);
        break;
    default: /* out of domain: byte offset 40 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf707b500) */
        break;
    }
}

/* aiAttack_dispatchStepByHitElementTable_8107184(attack vars pointer passed in R7) -> all registers as the handler leaves them.
 * R7 is preserved: the handler may change it, so restore the entry value as the original's
 * `pop {r7,pc}` does. */
Next aiAttack_dispatchStepByHitElementTable_8107184(void) {
    u32 saved_r5 = R5, saved_r4 = R4;
    u32 savedR7 = R7;
    dispatch_attack_by_attack_step_sub_8107184(G(AIAttackVars, R7), G(BattleObject, R5));
    R7 = savedR7;
    R5 = saved_r5; /* a handler may work on another object; the caller goes on with its own */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackChoosePanelAndReserve ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackChoosePanelAndReserve: 081071C0-0810721C THUMB, bn6f asm31.s:180590 */

/* Attack could not pick a panel: mark it as failed and leave the attack state. */
static void attack_end_without_move(BattleObject *obj, AIAttackVars *ai) {
    ai->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(obj);
}

/* Ask the attack's callback for a target panel, reserve it and the panel the object
 * stands on, lock the object in place and start the attack wind-up. */
void ai_attack_choose_panel_and_reserve(BattleObject *obj, AIAttackVars *ai) {
    AiPanelPosition target_panel;
    u32 current_x;
    u32 current_y;

    if (!object_can_move(obj)) {
        attack_end_without_move(obj, ai);
        return;
    }

    target_panel = choose_ai_target_panel((uintptr_t)ai->TargetObjectPtr, ai->PanelChooseCallback, dword_8107214.unk_00,
                                          dword_8107214.unk_04, obj, ai);
    /* Column 0 means the callback found no panel. */
    if (target_panel.x == 0) {
        attack_end_without_move(obj, ai);
        return;
    }

    /* Reserve the chosen panel as the target. */
    ai->TargetPanelX = target_panel.x;
    ai->TargetPanelY = target_panel.y;
    reserve_panel(target_panel.x, target_panel.y, (ObjectHeader *)obj);

    /* Stay on the current panel: make it the future panel and reserve it too. */
    current_x = obj->PanelX;
    current_y = obj->PanelY;
    obj->FuturePanelX = current_x;
    obj->FuturePanelY = current_y;
    reserve_panel(current_x, current_y, (ObjectHeader *)obj);

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
    obj->CurAnim = CUR_ANIM_DESPAWN;
    ai->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    ai->AttackSucceeded = 1;
    ai->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* ai_attackChoosePanelAndReserve(r5 = obj, r7 = AI vars) */
Next ai_attackChoosePanelAndReserve(void) {
    ai_attack_choose_panel_and_reserve(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToTargetPanelTick_810721C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_moveToTargetPanelTick_810721C(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Counts down the step timer of the AI attack. When it expires, the object moves to
 * the target panel and the AI attack arms its next attack step. */
StepResult_aiAttack_moveToTargetPanelTick_810721C aiAttack_moveToTargetPanelTick(BattleObject *obj, AIAttackVars *ai,
                                                                                 CollisionPanelsResult *panels) {
    StepResult_aiAttack_moveToTargetPanelTick_810721C result;
    s32 timer = ai->StepTimer - 1;
    ai->StepTimer = timer;

    if (timer > 0) {
        result.value = timer;
        result.stillCounting = true;
        return result;
    }

    /* Timer expired: move the object onto the target panel. */
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 panelX = ai->TargetPanelX;
    u8 panelY = ai->TargetPanelY;
    obj->PanelX = panelX;
    obj->PanelY = panelY;

    call_object_setCoordinatesFromPanels_aiAttack_moveToTargetPanelTick_810721C(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);

    ai->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    ai->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    ai->StepInitialized = 0;

    result.value = AI_ATTACK_STEP_NEXT_STEP;
    result.stillCounting = false;
    return result;
}

/* aiAttack_moveToTargetPanelTick_810721C(r5 = object, r7 = AI vars) -> r0, flags */
Next aiAttack_moveToTargetPanelTick_810721C(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 caller_r4 = R4, caller_r6 = R6, return_addr = LR;
    StepResult_aiAttack_moveToTargetPanelTick_810721C res =
        aiAttack_moveToTargetPanelTick(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = res.value, R4 = caller_r4, R6 = caller_r6, LR = return_addr;
    /* While counting, the decrement leaves C set and V clear; after the move, both stay as the
     * collision update left them. */
    SET_FLAGS_NZ(res.value);
    cpu.c = res.stillCounting || (panels.step_size >= 2);
    cpu.v = !res.stillCounting && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── ai_attackSweepTick ── */
/* Value left in the result register when the sweep ends (also the next AttackStep value). */
#define SWEEP_END_VALUE 0xC

/* Count down the sweep attack's step timer. When it runs out, put the attacker back on animation 0 and
 * write the end-of-sweep value to the attack variables. *timerBefore receives the timer's value from
 * before this tick (for the flags). */
void tick_attack_sweep(BattleObject *object, AIAttackVars *attackVars, u32 *timerBefore) {
    u32 timer = attackVars->StepTimer;
    u32 remaining = timer - 1;

    *timerBefore = timer;
    attackVars->StepTimer = remaining;
    if ((s32)remaining > 0) {
        return;
    }

    object->CurAnim = 0;
    /* the original writes one halfword: low byte AttackStep, high byte StepInitialized */
    attackVars->AttackStep = SWEEP_END_VALUE;
    attackVars->StepInitialized = 0;
}

Next ai_attackSweepTick(void) {
    u32 timerBefore;

    tick_attack_sweep(G(BattleObject, R5), G(AIAttackVars, R7), &timerBefore);
    RETURN_TO_CALLER();
}

/* ── ai_attackElementStep ── */
enum {
    ATTACK_STEP_FRAMES_ai_attackElementStep = 0xA, /* frames counted down before the hit */
    ATTACK_STEP_ai_attackElementStep = 0x10,       /* written when the countdown runs out */
};

/* Element attack step. The first call marks the step as started and sets the timer.
 * Later calls count the timer down and set the attack step once it runs out.
 * carry and overflow are passed through on the first call, which does no subtraction. */
AttackElementStep step_attack_step_ai_attackElementStep(AIAttackVars *attack_vars, bool carry, bool overflow) {
    AttackElementStep result = {carry, overflow};

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = ATTACK_STEP_FRAMES_ai_attackElementStep;
        return result;
    }

    u32 timer = attack_vars->StepTimer;
    s32 remaining = timer - 1;
    attack_vars->StepTimer = remaining;

    result.carry = timer >= 1;
    result.overflow = false; /* a 16-bit timer minus 1 cannot overflow */

    if (remaining <= 0) {
        /* 16-bit store starting at AttackStep, so it also clears StepInitialized */
        *(u16 *)&attack_vars->AttackStep = ATTACK_STEP_ai_attackElementStep;
    }
    return result;
}

Next ai_attackElementStep(void) {
    AttackElementStep r = step_attack_step_ai_attackElementStep(G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeStrike ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    /* Bit of the charge frame counter that hides the warning: 4 frames on, 4 off. */
    WARNING_BLINK_OFF_BIT = 4,
    /* Panel shape highlighted in front of the attacker. */
    WARNING_PANEL_SHAPE_ai_attackChargeStrike = 2,
    /* Written to AttackStep when the charge timer runs out. */
    CHARGE_STRIKE_EXPIRED_VALUE = 0x14
};

/* What the charge step leaves for its caller. */

/* Charge-up phase of a charge strike: warn the panel in front of the attacker
 * (blinking, 4 frames on and 4 off) until the charge timer runs out. */
ChargeStrikeResult_ai_attackChargeStrike update_charge_strike(BattleObject *obj, AIAttackVars *vars, bool carry,
                                                              bool overflow) {
    ChargeStrikeResult_ai_attackChargeStrike result;
    u32 cycles;
    u32 timer;
    u32 timeLeft;

    /* First frame: start the timer. */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = vars->AttackBoost2;
        vars->ChargeCycles = 0;
        result.value = 0;
        result.carry = carry;
        result.overflow = overflow;
        return result;
    }

    cycles = vars->ChargeCycles + 1;
    vars->ChargeCycles = cycles;

    if ((cycles & WARNING_BLINK_OFF_BIT) == 0) {
        u32 frontX = front_direction_of(obj).facing_multiplier + obj->PanelX;
        u32 panelY = obj->PanelY;

        highlight_panel_region(frontX, panelY, WARNING_PANEL_SHAPE_ai_attackChargeStrike,
                               obj->AllianceAndDirectionFlip);
    }

    timer = vars->StepTimer;
    timeLeft = timer - 1;
    vars->StepTimer = timeLeft;

    /* Carry and overflow come from the timer decrement on both outcomes;
     * a halfword timer cannot overflow. */
    result.value = timeLeft;
    result.carry = timer != 0;
    result.overflow = false;

    if ((s32)timeLeft <= 0) {
        vars->StepAndInitFlag = CHARGE_STRIKE_EXPIRED_VALUE;
        result.value = CHARGE_STRIKE_EXPIRED_VALUE;
    }
    return result;
}

Next ai_attackChargeStrike(void) {
    ChargeStrikeResult_ai_attackChargeStrike result =
        update_charge_strike(G(BattleObject, R5), G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    SET_FLAGS_NZ(R0 = result.value);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepElementCharge ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_attackStepElementCharge(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
BattleObject *spawn_front_panel_effect_object_spawnFrontPanelEffect(u32 effect_kind, BattleObject *object);
void spawn_attack_collision_sub_8107A00(u32 attack_index, BattleObject *attacker, AIAttackVars *attack_vars);

enum {
    CHARGE_ANIM_ai_attackStepElementCharge = 0x0C,
    CHARGE_COUNTER_TIME_ai_attackStepElementCharge = 0x18,
    CHARGE_SOUND_ai_attackStepElementCharge = 0xC6 + 0xFF,
    CHARGE_PANEL_EFFECT = 0,  /* entry of the front panel effect table */
    CHARGE_DURATION = 0x14,   /* frames */
    CHARGE_ACT_FRAME = 0x11,  /* timer value on which the attack fires */
    CHARGE_ATTACK_REGION = 0, /* entry of the attack region table */
    CHARGE_DONE_VALUE = 0x18  /* written to AttackStep when the timer runs out */
};

/* What the step leaves for its caller. On the firing frame the value and the condition
 * flags are the ones the attack spawn left; otherwise they are given here (the result is
 * positive and no signed overflow occurs). */

/* Attack step: charge up for an elemental attack.
 * The first frame starts the charge (pose, counter window, sound, panel effect).
 * Later frames count the step timer down. */
ChargeStepResult_ai_attackStepElementCharge attack_step_element_charge(BattleObject *object, AIAttackVars *attack_vars,
                                                                       u32 previous_collision_address) {
    s32 timer;

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = AI_STEP_INITIALIZED; /* any nonzero value: the charge has started */
        object->CurAnim = CHARGE_ANIM_ai_attackStepElementCharge;

        CounterResult counter =
            set_counter_time(CHARGE_COUNTER_TIME_ai_attackStepElementCharge, object, previous_collision_address);
        call_PlaySoundEffect_ai_attackStepElementCharge(CHARGE_SOUND_ai_attackStepElementCharge,
                                                        (uintptr_t)counter.ai_data);
        spawn_front_panel_effect_object_spawnFrontPanelEffect(CHARGE_PANEL_EFFECT, object);

        attack_vars->StepTimer = CHARGE_DURATION;
        return (ChargeStepResult_ai_attackStepElementCharge){0};
    }

    timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;

    if (timer == CHARGE_ACT_FRAME) {
        spawn_attack_collision_sub_8107A00(CHARGE_ATTACK_REGION, object, attack_vars);
        return (ChargeStepResult_ai_attackStepElementCharge){.fired = true};
    }

    /* comparing the timer with 0 leaves carry set */
    if (timer > 0) {
        return (ChargeStepResult_ai_attackStepElementCharge){.carry = true};
    }

    attack_vars->StepAndInitFlag = CHARGE_DONE_VALUE;
    return (ChargeStepResult_ai_attackStepElementCharge){.carry = true};
}

Next ai_attackStepElementCharge(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, return_addr = LR;
    ChargeStepResult_ai_attackStepElementCharge result =
        attack_step_element_charge(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, LR = return_addr;
    SET_FLAGS_NZ(((u32)(NEGATIVE_FLAG() && result.fired) << 31) | !(ZERO_FLAG() && result.fired));
    cpu.c = (CARRY_FLAG() && result.fired) || result.carry, cpu.v = OVERFLOW_FLAG() && result.fired;
    RETURN_TO_CALLER();
}

/* ── ai_updateFrontStrikeAttack ── */
FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    CHARGE_BLINK_OFF_BIT = 4, /* the warning is hidden while this bit of the charge count is set */
    STRIKE_WARNING_SHAPE = 4  /* panel shape highlighted in front of the attacker */
};

/* Result of one frame of the front strike AI.
 * value:     the frame's result value; it also gives the N and Z flags.
 * highlight: values left by the last panel highlight (else the incoming ones).
 * carry/overflow: flags of the step timer countdown (else the incoming ones). */

FrontStrikeResult_ai_updateFrontStrikeAttack update_front_strike_attack(BattleObject *battle_object,
                                                                        AIAttackVars *attack_vars, bool carry,
                                                                        bool overflow) {
    FrontStrikeResult_ai_updateFrontStrikeAttack out;
    u32 charge, step_timer, next_step;

    if (attack_vars->StepInitialized == 0) {
        /* Idle: start the strike with the timer the AI prepared. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = attack_vars->TimerOrCycles;
        attack_vars->ChargeCycles = 0;

        out.value = 0;
        out.carry = carry;
        out.overflow = overflow;
        return out;
    }

    /* Charging: count one more cycle. */
    charge = attack_vars->ChargeCycles + 1;
    attack_vars->ChargeCycles = charge;

    /* Blink the warning on the panels in front. */
    if ((charge & CHARGE_BLINK_OFF_BIT) == 0) {
        u32 direction = front_direction_of(battle_object).facing_multiplier;
        u32 panel_x = battle_object->PanelX;
        u32 panel_y = battle_object->PanelY;
        u32 flip = battle_object->AllianceAndDirectionFlip;
        highlight_panel_region(direction + panel_x, panel_y, STRIKE_WARNING_SHAPE, flip);
    }

    /* Count down the step timer. */
    step_timer = attack_vars->StepTimer;
    next_step = step_timer - 1;
    attack_vars->StepTimer = next_step;
    out.carry = step_timer >= 1;
    out.overflow = false; /* a halfword minus one cannot overflow */

    if (step_timer > 1) {
        out.value = next_step;
    } else {
        /* Timer expired: arm the attack step. */
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;
        out.value = AI_ATTACK_STEP_PANEL_MOVE;
    }
    return out;
}

/* ai_updateFrontStrikeAttack: r5 = battle object, r7 = AI attack vars */
Next ai_updateFrontStrikeAttack(void) {
    FrontStrikeResult_ai_updateFrontStrikeAttack res =
        update_front_strike_attack(G(BattleObject, R5), G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    SET_FLAGS_NZ(R0 = res.value);
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackPanelStrikeStep ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_attackPanelStrikeStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

BattleObject *spawn_front_panel_effect_object_spawnFrontPanelEffect(u32 effect_kind, BattleObject *object);

void spawn_attack_collision_sub_8107A00(u32 attack_index, BattleObject *attacker, AIAttackVars *attack_vars);

enum {
    STRIKE_ANIM_ai_attackPanelStrikeStep = 0x0C,
    STRIKE_COUNTER_TIME_ai_attackPanelStrikeStep = 0x18,
    STRIKE_SOUND_ai_attackPanelStrikeStep = 0xC7 + 0xFF,
    STRIKE_EFFECT_KIND = 1,     /* front panel effect shown when the swing starts */
    STRIKE_COLLISION_INDEX = 1, /* attack entry used for the hit's collision region */
    STRIKE_DURATION = 0x14,
    STRIKE_HIT_TICK = 0x11, /* timer value on which the hit is made */
    STRIKE_DONE = 0x20,     /* written to AttackStep once the timer runs out */
};

/* What the step leaves for its caller. On the hit tick the value and condition flags
 * are the ones the collision spawn left, selected by calleeMask. */

/* One frame of the panel strike attack. The first call starts the swing
 * (animation, counter window, sound, effect on the front panel); later calls
 * count the timer down, hit on one tick and flag the end of the step.
 * StepInitialized doubles as the "already started" marker here. */
StrikeStepResult_ai_attackPanelStrikeStep attack_panel_strike_step(BattleObject *obj, AIAttackVars *vars,
                                                                   u32 previous_collision_address) {
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = STRIKE_ANIM_ai_attackPanelStrikeStep;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* mismatched copy makes the animation restart */

        CounterResult counter =
            set_counter_time(STRIKE_COUNTER_TIME_ai_attackPanelStrikeStep, obj, previous_collision_address);
        call_PlaySoundEffect_ai_attackPanelStrikeStep(STRIKE_SOUND_ai_attackPanelStrikeStep,
                                                      (uintptr_t)counter.ai_data);
        spawn_front_panel_effect_object_spawnFrontPanelEffect(STRIKE_EFFECT_KIND, obj);

        vars->StepTimer = STRIKE_DURATION;
        return (StrikeStepResult_ai_attackPanelStrikeStep){STRIKE_DURATION, 0, false};
    }

    u32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;

    if (timer == STRIKE_HIT_TICK) {
        spawn_attack_collision_sub_8107A00(STRIKE_COLLISION_INDEX, obj, vars);
        return (StrikeStepResult_ai_attackPanelStrikeStep){0, -1, false};
    }

    u32 value = timer;
    if ((s32)timer <= 0) {
        vars->StepAndInitFlag = STRIKE_DONE;
        value = STRIKE_DONE;
    }
    return (StrikeStepResult_ai_attackPanelStrikeStep){value, 0, true};
}

Next ai_attackPanelStrikeStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, return_addr = LR;
    StrikeStepResult_ai_attackPanelStrikeStep result =
        attack_panel_strike_step(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    SET_FLAGS_NZ(((((u32)NEGATIVE_FLAG() << 31) | (u32)!ZERO_FLAG()) & result.calleeMask) | result.value);
    cpu.c = (CARRY_FLAG() && result.calleeMask != 0) || result.carry;
    cpu.v = OVERFLOW_FLAG() && result.calleeMask != 0;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7, LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_tickChargedAttack ── */
/* Signed 32-bit limits written as unsigned operands for the C/V comparison. */
#define U32_SIGN_BIT_ai_tickChargedAttack   0x80000000u
#define S32_MAX_AS_U32_ai_tickChargedAttack 0x7FFFFFFFu
#define U32_ALL_BITS_SET                    0xFFFFFFFFu

/* Attack step the charge writes into AttackStep when its timer runs out. */
enum { CHARGE_ATTACK_STEP_ai_tickChargedAttack = 0x24 };

/* The return value plus what the adapter needs to leave the flags as the original does:
 * N/Z come from nzValue, C/V from the comparison cmpLeft - cmpRight. */

/* Fill in a comparison that produces exactly the given C and V flags. */
void keep_carry_overflow(ChargeTickResult *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmpLeft = carry ? U32_SIGN_BIT_ai_tickChargedAttack : S32_MAX_AS_U32_ai_tickChargedAttack;
        result->cmpRight = carry ? 1u : U32_ALL_BITS_SET;
    } else {
        result->cmpLeft = 0;
        result->cmpRight = carry ? 0u : 1u;
    }
}

/* One tick of a charged attack: the first call starts the charge timer, later calls count it
 * down and set the attack step once it has run out. */
ChargeTickResult tick_charged_attack(AIAttackVars *attackVars, bool carryIn, bool overflowIn) {
    ChargeTickResult result;

    if (attackVars->StepInitialized == 0) {
        /* start charging: arm the attack element and load the timer with the attack duration */
        u32 duration;

        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        duration = attackVars->AttackDuration;
        attackVars->StepTimer = duration;

        result.returnValue = duration;
        result.nzValue = AI_STEP_INITIALIZED;
        keep_carry_overflow(&result, carryIn, overflowIn); /* C/V are untouched here */
    } else {
        u32 timer = attackVars->StepTimer;
        u32 remaining = timer - 1;

        attackVars->StepTimer = remaining;

        result.returnValue = remaining;
        if (timer <= 1) {
            /* charge time is over: fire the hit. The original stored 16 bits at AttackStep,
             * so the high byte (0) also clears StepInitialized. */
            result.returnValue = CHARGE_ATTACK_STEP_ai_tickChargedAttack;
            attackVars->AttackStep = result.returnValue;
            attackVars->StepInitialized = 0;
        }
        result.nzValue = result.returnValue;
        result.cmpLeft = timer;
        result.cmpRight = 1;
    }
    return result;
}

/* ai_tickChargedAttack(AI attack vars pointer) -> return value, nzcv */
Next ai_tickChargedAttack(void) {
    ChargeTickResult result = tick_charged_attack(G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.returnValue;
    SET_FLAGS_CMP(result.cmpLeft, result.cmpRight);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── ai_updateStepAttack ── */
#define KEEP_ALL_BITS_ai_updateStepAttack 0xFFFFFFFF

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_ai_updateStepAttack(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_updateStepAttack(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_updateStepAttack(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
typedef struct {
    u32 collisionData;
    u32 flags;
} call_object_setFlag1_result_ai_updateStepAttack;
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline call_object_setFlag1_result_ai_updateStepAttack call_object_setFlag1_ai_updateStepAttack(
    u32 flagBits, BattleObject *object) {
    SetFlagResult result = object_set_flag1(flagBits, object);
    return (call_object_setFlag1_result_ai_updateStepAttack){(u32)(uintptr_t)result.collisionData, result.flags};
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    STEP_START_CLEARED_FLAGS = 0x40, /* object flag bits dropped when the step begins */
};

/* ai_updateStepAttack: 081073A8-081073F6 THUMB, bn6f asm31.s:180904
 *
 * When the attack has not started yet (StepInitialized == 0), start the step:
 * mark the attack as active, move the object onto its future panel, and
 * reset the step timer. Otherwise count the timer down and leave the attack
 * state once it runs out.
 */

/* First frame of the attack step: mark the attack active, move the object
 * onto its future panel and reset the step timer. */
static StepAttackOutcome begin_attack_step_ai_updateStepAttack(BattleObject *object, AIAttackVars *vars) {
    vars->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_ANIM_WAIT;

    /* Release the current panel reservation. */
    call_object_removePanelReserve_ai_updateStepAttack(object->PanelX, object->PanelY, (uintptr_t)object);

    /* Move onto the future panel and release any reservation there. */
    u32 futureX = object->FuturePanelX;
    u32 futureY = object->FuturePanelY;
    object->PanelX = futureX;
    object->PanelY = futureY;
    call_object_removePanelReserve_ai_updateStepAttack(futureX, futureY, (uintptr_t)object);

    call_object_setCoordinatesFromPanels_ai_updateStepAttack(object);
    update_collision_panels_object_updateCollisionPanels(object);
    call_object_clearFlag_ai_updateStepAttack(STEP_START_CLEARED_FLAGS, object);
    call_object_setFlag1_result_ai_updateStepAttack moving =
        call_object_setFlag1_ai_updateStepAttack(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER;

    return (StepAttackOutcome){
        .timer = AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER,
        .data_pointer = moving.collisionData,
        .flags_keep_mask = 0,
        .object_flags = moving.flags,
        .ai_data_keep_mask = KEEP_ALL_BITS_ai_updateStepAttack,
        .ai_data = 0,
        .exit_mask = 0,
        .carry = false,
        .keeps_overflow = true,
    };
}

/* Later frames: count the timer down. While it stays positive, the attack
 * continues. Once it runs out, exit the attack state. */
static StepAttackOutcome count_down_attack_step_ai_updateStepAttack(u32 held_data_pointer, BattleObject *object,
                                                                    AIAttackVars *vars) {
    u32 timer = vars->StepTimer;
    u32 remaining = timer - 1;
    vars->StepTimer = remaining;

    if ((s32)remaining > 0) {
        return (StepAttackOutcome){
            .timer = remaining,
            .data_pointer = held_data_pointer,
            .flags_keep_mask = KEEP_ALL_BITS_ai_updateStepAttack,
            .object_flags = 0,
            .ai_data_keep_mask = KEEP_ALL_BITS_ai_updateStepAttack,
            .ai_data = 0,
            .exit_mask = 0,
            .carry = timer >= 1,
            .keeps_overflow = false,
        };
    }

    /* Time is up: leave the attack state. */
    ExitAttackResult exit_result = exit_attack_state_object_exitAttackState(object);
    return (StepAttackOutcome){
        .timer = 0,
        .data_pointer = exit_result.ai_or_collision_data,
        .flags_keep_mask = exit_result.keep_mask,
        .object_flags = exit_result.object_flags,
        .ai_data_keep_mask = exit_result.keep_mask,
        .ai_data = exit_result.ai_data,
        .exit_mask = KEEP_ALL_BITS_ai_updateStepAttack,
        .carry = exit_result.carry,
        .keeps_overflow = false,
    };
}

StepAttackOutcome step_attack_update_ai_updateStepAttack(u32 held_data_pointer, BattleObject *object,
                                                         AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        return begin_attack_step_ai_updateStepAttack(object, vars);
    }
    return count_down_attack_step_ai_updateStepAttack(held_data_pointer, object, vars);
}

/* ai_updateStepAttack(r5 = object, r7 = attack vars) */
Next ai_updateStepAttack(void) {
    u32 saved_r4 = R4, saved_r6 = R6, return_addr = LR;
    StepAttackOutcome outcome = step_attack_update_ai_updateStepAttack(R1, G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = outcome.timer, R1 = outcome.data_pointer, R2 = (R2 & outcome.flags_keep_mask) | outcome.object_flags,
    R3 = (R3 & outcome.ai_data_keep_mask) | outcome.ai_data;
    R4 = saved_r4, R6 = (R6 & outcome.exit_mask) | (saved_r6 & ~outcome.exit_mask), LR = return_addr;
    SET_FLAGS_NZ(outcome.timer);
    cpu.c = outcome.carry;
    cpu.v = OVERFLOW_FLAG() && outcome.keeps_overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchStepByHitElement_81073F6 ── */
void pick_target_panel_and_start_move(BattleObject *object, AIAttackVars *vars);
TeleportStepResult_ai_attackTeleportToTarget attack_teleport_to_target(BattleObject *battle_obj,
                                                                       AIAttackVars *attack_vars,
                                                                       CollisionPanelsResult *panels);
void step_timer_clear_attack_step(BattleObject *object, AIAttackVars *attackVars, u32 *oldTimer);
ChargeResult_ai_attackDispatchStepByHitElement_81073F6 ai_attack_charge_front_body(AIAttackVars *ai_vars,
                                                                                   BattleObject *object, bool carry,
                                                                                   bool overflow);
bool front_panel_strike_step(u32 sound_param, BattleObject *object, AIAttackVars *attack_vars, u32 *target_row,
                             u32 *scan_column, u32 *panel_y);
MoveBehindTargetResult step_move_behind_target(BattleObject *battleObj, AIAttackVars *aiVars, u32 maskValue);
AiStepResult_aiAttack_moveToTargetPanelStep_81075E8 move_to_target_panel_step(BattleObject *battleObject,
                                                                              AIAttackVars *attackVars,
                                                                              CollisionPanelsResult *panels);
void tick_attack_step_timer_sub_8107610(BattleObject *obj, AIAttackVars *attackVars, u32 *oldTimer);
CountdownResult tick_attack_countdown_sub_8107624(AIAttackVars *attack, bool carry, bool overflow);
void update_sustained_attack(u32 spawn_param, BattleObject *object, AIAttackVars *attack);
u32 delayed_element_strike(AIAttackVars *attackVars, bool carryIn, bool overflowIn);
AttackStepResult_ai_attackStepToTargetPanel ai_attack_step_to_target_panel(BattleObject *obj, AIAttackVars *vars,
                                                                           u32 data);

/* AttackStep values (byte offsets into the handler table) */
enum {
    TELEPORT_ATTACK_PICK = 0,
    TELEPORT_ATTACK_TELEPORT = 4,
    TELEPORT_ATTACK_TIMER_CLEAR = 8,
    TELEPORT_ATTACK_CHARGE_FRONT = 0xC,
    TELEPORT_ATTACK_FRONT_STRIKE = 0x10,
    TELEPORT_ATTACK_BEHIND = 0x14,
    TELEPORT_ATTACK_MOVE = 0x18,
    TELEPORT_ATTACK_IDLE = 0x1C,
    TELEPORT_ATTACK_ARM_HIT = 0x20,
    TELEPORT_ATTACK_SUSTAINED = 0x24,
    TELEPORT_ATTACK_DELAYED = 0x28,
    TELEPORT_ATTACK_TO_PANEL = 0x2C
};

/* Runs the current step of an attack that teleports to its target. */
static void dispatch_teleport_attack_step(BattleObject *object, AIAttackVars *vars, u32 sound_param) {
    switch (vars->AttackStep) {
    case TELEPORT_ATTACK_PICK:
        pick_target_panel_and_start_move(object, vars);
        break;
    case TELEPORT_ATTACK_TELEPORT: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        attack_teleport_to_target(object, vars, &panels);
        break;
    }
    case TELEPORT_ATTACK_TIMER_CLEAR: {
        u32 old_timer;
        step_timer_clear_attack_step(object, vars, &old_timer);
        break;
    }
    case TELEPORT_ATTACK_CHARGE_FRONT:
        ai_attack_charge_front_body(vars, object, false, false);
        break;
    case TELEPORT_ATTACK_FRONT_STRIKE: {
        u32 left_row = 0, left_column = 0, left_y = 0;
        front_panel_strike_step(sound_param, object, vars, &left_row, &left_column, &left_y);
        break;
    }
    case TELEPORT_ATTACK_BEHIND:
        step_move_behind_target(object, vars, 0);
        break;
    case TELEPORT_ATTACK_MOVE: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        move_to_target_panel_step(object, vars, &panels);
        break;
    }
    case TELEPORT_ATTACK_IDLE: {
        u32 old_timer;
        tick_attack_step_timer_sub_8107610(object, vars, &old_timer);
        break;
    }
    case TELEPORT_ATTACK_ARM_HIT:
        tick_attack_countdown_sub_8107624(vars, false, false);
        break;
    case TELEPORT_ATTACK_SUSTAINED:
        update_sustained_attack(sound_param, object, vars);
        break;
    case TELEPORT_ATTACK_DELAYED:
        delayed_element_strike(vars, false, false);
        break;
    case TELEPORT_ATTACK_TO_PANEL:
        ai_attack_step_to_target_panel(object, vars, 0);
        break;
    default: /* past the handler table */
        break;
    }
}

/* ai_attackDispatchStepByHitElement_81073F6(r5 = battle object), r7 = AI attack vars */
Next ai_attackDispatchStepByHitElement_81073F6(void) {
    u32 saved_r5 = R5, saved_r7 = R7;
    dispatch_teleport_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickTargetPanelAndStartMove_8107438 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* aiAttack_pickTargetPanelAndStartMove_8107438 (08107438-0810749C).
 * Picks a target panel with the AI's choose-panel callback, reserves it, and starts the move.
 * If no panel is chosen, or the object cannot move, it leaves the attack state instead. */

/* Failure exit: record that the attack did not succeed, then leave the attack state. */
static void exit_attack_state_after_failure(BattleObject *object, AIAttackVars *vars) {
    vars->AttackSucceeded = 0;
    exit_attack_state_object_exitAttackState(object);
}

void pick_target_panel_and_start_move(BattleObject *object, AIAttackVars *vars) {
    if (!object_can_move(object)) {
        exit_attack_state_after_failure(object, vars);
        return;
    }

    /* The panel flags the chooser requires and excludes are constants in ROM. */
    u32 required_flags = dword_8107494;
    u32 excluded_flags = dword_8107498;
    AiPanelPosition target = choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback,
                                                    required_flags, excluded_flags, object, vars);
    if (target.x == 0) {
        exit_attack_state_after_failure(object, vars);
        return;
    }

    /* Remember the chosen panel and reserve it. */
    vars->TargetPanelX = target.x;
    vars->TargetPanelY = target.y;
    reserve_panel(target.x, target.y, (ObjectHeader *)object);

    /* Reserve the object's current panel as its future panel. */
    u32 current_x = object->PanelX;
    u32 current_y = object->PanelY;
    object->FuturePanelX = current_x;
    object->FuturePanelY = current_y;
    reserve_panel(current_x, current_y, (ObjectHeader *)object);

    /* Start the move animation. */
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    object->CurAnim = CUR_ANIM_DESPAWN;

    vars->AiAttackParamWord = 0;
    vars->PanelParamFlags2 = 0;
    vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    vars->AttackSucceeded = 1;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

Next aiAttack_pickTargetPanelAndStartMove_8107438(void) {
    pick_target_panel_and_start_move(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackTeleportToTarget ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackTeleportToTarget(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* The attack step armed after the teleport. */
enum { TELEPORT_ATTACK_STEP = 0x8 };

/* Count down the step timer. When it runs out, snap the object onto the
 * target panel, reset the timer and set the attack step. */
TeleportStepResult_ai_attackTeleportToTarget attack_teleport_to_target(BattleObject *battle_obj,
                                                                       AIAttackVars *attack_vars,
                                                                       CollisionPanelsResult *panels) {
    s32 remaining = attack_vars->StepTimer - 1;

    attack_vars->StepTimer = remaining;

    if (remaining > 0) {
        return (TeleportStepResult_ai_attackTeleportToTarget){remaining, true};
    }

    /* Timer expired: move onto the target panel. */
    battle_obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    battle_obj->PanelX = attack_vars->TargetPanelX;
    battle_obj->PanelY = attack_vars->TargetPanelY;
    call_object_setCoordinatesFromPanels_ai_attackTeleportToTarget(battle_obj);
    *panels = update_collision_panels_object_updateCollisionPanels(battle_obj);

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack_vars->AttackStep = TELEPORT_ATTACK_STEP;
    attack_vars->StepInitialized = 0;

    return (TeleportStepResult_ai_attackTeleportToTarget){TELEPORT_ATTACK_STEP, false};
}

/* ai_attackTeleportToTarget: inputs are the battle object and the AI attack vars; returns a result and flags.
 * While counting down, the subtraction leaves carry set and overflow clear;
 * after teleporting, both stay as the callees left them. */
Next ai_attackTeleportToTarget(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 held_r4 = R4, held_r6 = R6, return_addr = LR;
    TeleportStepResult_ai_attackTeleportToTarget res =
        attack_teleport_to_target(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = res.value;
    SET_FLAGS_NZ(res.value);
    cpu.c = (panels.step_size >= 2) || res.still_counting, cpu.v = OVERFLOW_FLAG() && !res.still_counting;
    R4 = held_r4, R6 = held_r6, LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTimerClearHitElement ── */
/* Attack step written when an attack step's timer runs out. */
#define ATTACK_STEP_CLEARED 0xC

/* Count down the current attack step. When the timer runs out, put the user back into animation 0 and
 * set the attack's attack step to ATTACK_STEP_CLEARED. *oldTimer receives the timer value from before
 * the decrement (for the flags). */
void step_timer_clear_attack_step(BattleObject *object, AIAttackVars *attackVars, u32 *oldTimer) {
    u32 timer = attackVars->StepTimer;
    u32 remaining = timer - 1;

    *oldTimer = timer;
    attackVars->StepTimer = remaining;
    if ((s32)remaining > 0) {
        return;
    }

    object->CurAnim = 0;
    /* The original stored the attack step as a halfword, so the byte after it
     * (StepInitialized) is cleared as well. */
    attackVars->AttackStep = ATTACK_STEP_CLEARED;
    attackVars->StepInitialized = 0;
}

Next ai_attackStepTimerClearHitElement(void) {
    u32 oldTimer;
    step_timer_clear_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), &oldTimer);
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeFront ── */
/* ai_attackChargeFront (081074D8, bn6f): ramp up a charged attack, then count its step timer down. */

FrontDirection front_direction_of(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    CHARGE_WARNING_SHAPE = 2 /* panel shape highlighted in front of the object while charging */
};

ChargeResult_ai_attackDispatchStepByHitElement_81073F6 ai_attack_charge_front_body(AIAttackVars *ai_vars,
                                                                                   BattleObject *object, bool carry,
                                                                                   bool overflow) {
    ChargeResult_ai_attackDispatchStepByHitElement_81073F6 out;

    if (ai_vars->StepInitialized == 0) {
        /* First call: enter the charge state and arm the step timer. */
        ai_vars->StepInitialized = AI_STEP_INITIALIZED;
        ai_vars->StepTimer = ai_vars->AttackBoost2;
        ai_vars->ChargeCycles = 0;
        out.carry = carry;
        out.overflow = overflow;
        return out;
    }

    /* Charging: count one more cycle and flash the panel region in front of the object
     * while bit 2 of the count is clear. */
    u32 cycles = ai_vars->ChargeCycles + 1;
    ai_vars->ChargeCycles = cycles;
    if (((cycles >> 2) & 1) == 0) {
        u32 facing = front_direction_of(object).facing_multiplier;
        u32 front_column = facing + object->PanelX;
        highlight_panel_region(front_column, object->PanelY, CHARGE_WARNING_SHAPE, object->AllianceAndDirectionFlip);
    }

    /* Step timer: count down by one. A halfword minus one cannot overflow. */
    u32 step_before = ai_vars->StepTimer;
    u32 step_after = step_before - 1;
    ai_vars->StepTimer = step_after;
    out.carry = step_before >= 1;
    out.overflow = false;
    if ((s32)step_after > 0) {
        return out;
    }

    /* Timer ran out: trigger the hit. */
    ai_vars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
    return out;
}

Next ai_attackChargeFront(void) {
    ChargeResult_ai_attackDispatchStepByHitElement_81073F6 r =
        ai_attack_charge_front_body(G(AIAttackVars, R7), G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_frontPanelStrikeStep_8107518 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
BattleObject *spawn_front_panel_effect_object_spawnFrontPanelEffect(u32 effect_kind, BattleObject *object);
void spawn_front_panel_region_ai_spawnFrontPanelCollisionRegion(BattleObject *object, AIAttackVars *attack_vars);
TargetAheadResult check_target_two_panels_ahead(BattleObject *battleObj, AIAttackVars *aiVars);

enum {
    STRIKE_ANIM_sub_8107518 = 0xC,
    STRIKE_SOUND_sub_8107518 = 0x1C5,
    HIT_REGION_TIMER = 0x11,       /* timer value at which the hit region appears */
    NEXT_STEP_TARGET_AHEAD = 0x14, /* next step selector if the target was in reach */
    NEXT_STEP_NO_TARGET = 0x28     /* next step selector otherwise */
};

/* First tick: set the strike animation, play its sound, show the effect on the
 * panel in front and start the step timer. */
static bool start_front_panel_strike(u32 sound_param, BattleObject *object, AIAttackVars *attack_vars) {
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = STRIKE_ANIM_sub_8107518;

    play_sound_effect(STRIKE_SOUND_sub_8107518, sound_param);
    spawn_front_panel_effect_object_spawnFrontPanelEffect(0, object);

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
    return false;
}

/* Later ticks: count down; spawn the hit region partway through and pick the
 * next step when the timer runs out. The target check's details are written
 * out only on the tick that runs it. */
static bool continue_front_panel_strike(BattleObject *object, AIAttackVars *attack_vars, u32 *target_row,
                                        u32 *scan_column, u32 *panel_y) {
    u32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;

    if (timer == HIT_REGION_TIMER) {
        spawn_front_panel_region_ai_spawnFrontPanelCollisionRegion(object, attack_vars);
        TargetAheadResult target = check_target_two_panels_ahead(object, attack_vars);

        attack_vars->SubStepIndex = target.found;
        *target_row = target.targetRow;
        *scan_column = target.scanColumn;
        *panel_y = target.panelY;
        return false;
    }

    if ((s32)timer > 0) {
        return true;
    }

    /* timer expired: choose the next step from whether the target was ahead */
    u32 next_step;
    if (attack_vars->SubStepIndex != 0) {
        next_step = NEXT_STEP_TARGET_AHEAD;
    } else {
        next_step = NEXT_STEP_NO_TARGET;
    }

    attack_vars->StepAndInitFlag = next_step;
    return true;
}

bool front_panel_strike_step(u32 sound_param, BattleObject *object, AIAttackVars *attack_vars, u32 *target_row,
                             u32 *scan_column, u32 *panel_y) {
    if (attack_vars->StepInitialized == 0) {
        return start_front_panel_strike(sound_param, object, attack_vars);
    }
    return continue_front_panel_strike(object, attack_vars, target_row, scan_column, panel_y);
}

/* aiAttack_frontPanelStrikeStep_8107518: r2 r5 r7 in. */
Next aiAttack_frontPanelStrikeStep_8107518(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    bool res = front_panel_strike_step(R2, G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R2, &R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    cpu.c = res;
    cpu.v = false;
    RETURN_TO_CALLER();
}

/* ── ai_stepMoveBehindTarget ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
bool object_can_move(BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);

/* ai_stepMoveBehindTarget: 08107568-081075E8 THUMB, bn6f asm31.s:181159.
 * Tries to start a move onto the panel behind the target. Returns the AttackStep
 * value the AI stores: 0x18 if the move started, 0x28 if it did not. */

enum {
    HIT_ELEMENT_MOVE_STARTED = 0x18,
    HIT_ELEMENT_MOVE_FAILED = 0x28,
    FLAG_CLEARED_BEFORE_MOVE_ai_stepMoveBehindTarget = 0x40, /* ObjectFlags1 bit dropped before trying to move */
    TILES_BEHIND_TARGET = 3,
};

/* Returns true if the object reserved its destination panel and began moving. */
static bool try_start_move_behind_target(BattleObject *battleObj, AIAttackVars *aiVars, MoveBehindTargetResult *out) {
    u32 targetX = aiVars->TargetPanelX;
    u32 targetY = aiVars->TargetPanelY;
    remove_panel_reserve(targetX, targetY, (uintptr_t)battleObj);

    clear_object_flags(FLAG_CLEARED_BEFORE_MOVE_ai_stepMoveBehindTarget, battleObj);
    SetFlagResult movingFlag = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battleObj);

    if (!object_can_move(battleObj)) {
        out->detailValue = OBJECT_IMMOBILE_FLAGS;
        out->flagsValue = movingFlag.flags;
        out->cmpLhs = 0; /* C and V end up clear */
        out->cmpRhs = 1;
        return false;
    }

    /* Destination X: target's X offset by 3 steps against the front direction. */
    FrontDirection front = front_direction_of(battleObj);
    BattleObject *targetObj = aiVars->TargetObjectPtr;
    u32 destX = (0 - front.facing_multiplier) * TILES_BEHIND_TARGET + targetObj->PanelX;
    u32 destY = battleObj->PanelY;

    u32 futureX = battleObj->FuturePanelX;
    u32 futureY = battleObj->FuturePanelY;
    bool alreadyHeadingThere = (destX == futureX && destY == futureY);

    if (alreadyHeadingThere) {
        out->maskValue = futureY;
        out->cmpLhs = destY;
        out->cmpRhs = futureY;
    } else {
        /* Panel parameters come from the fixed table in ROM. */
        u32 wantedSet = dword_81075E0;
        u32 wantedClear = dword_81075E4;
        PanelCheckResult_object_checkPanelParameters check = check_panel_flags(destX, destY, wantedSet, wantedClear);
        out->maskValue = wantedClear;
        out->cmpLhs = check.cmp_lhs;
        out->cmpRhs = check.cmp_rhs;
        if (check.result == 0) {
            out->detailValue = destY;
            out->flagsValue = wantedSet;
            return false;
        }
    }

    aiVars->TargetPanelX = destX;
    aiVars->TargetPanelY = destY;
    reserve_panel(destX, destY, (ObjectHeader *)battleObj);
    SetFlagResult slideFlag = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battleObj);
    out->detailValue = (uintptr_t)slideFlag.collisionData;
    out->flagsValue = slideFlag.flags;

    battleObj->CurAnim = CUR_ANIM_DESPAWN;
    aiVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    aiVars->AttackSucceeded = 1;
    return true;
}

MoveBehindTargetResult step_move_behind_target(BattleObject *battleObj, AIAttackVars *aiVars, u32 maskValue) {
    MoveBehindTargetResult result;
    result.maskValue = maskValue; /* kept when the object cannot move */
    result.hitElement =
        try_start_move_behind_target(battleObj, aiVars, &result) ? HIT_ELEMENT_MOVE_STARTED : HIT_ELEMENT_MOVE_FAILED;
    aiVars->StepAndInitFlag = result.hitElement;
    return result;
}

/* r5 = battle object, r7 = AI attack vars. Returns r0 = AttackStep value.
 * N/Z come from the returned value; C/V from the last compare on the path taken. */
Next ai_stepMoveBehindTarget(void) {
    MoveBehindTargetResult result = step_move_behind_target(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R0 = result.hitElement;
    R1 = result.detailValue;
    R2 = result.flagsValue;
    R3 = result.maskValue;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.hitElement);
    RETURN_TO_CALLER();
}

/* ── aiAttack_moveToTargetPanelStep_81075E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_aiAttack_moveToTargetPanelStep_81075E8(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

AiStepResult_aiAttack_moveToTargetPanelStep_81075E8 move_to_target_panel_step(BattleObject *battleObject,
                                                                              AIAttackVars *attackVars,
                                                                              CollisionPanelsResult *panels) {
    AiStepResult_aiAttack_moveToTargetPanelStep_81075E8 result;

    /* Count the step timer down; keep going while it is still above zero. */
    s32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining > 0) {
        result.value = remaining;
        result.timerRunning = true;
        return result;
    }

    /* Timer expired: move the object onto the target panel. */
    battleObject->CurAnim = CUR_ANIM_ANIM_WAIT;
    u8 targetPanelX = attackVars->TargetPanelX;
    u8 targetPanelY = attackVars->TargetPanelY;
    battleObject->PanelX = targetPanelX;
    battleObject->PanelY = targetPanelY;
    call_object_setCoordinatesFromPanels_aiAttack_moveToTargetPanelStep_81075E8(battleObject);
    *panels = update_collision_panels_object_updateCollisionPanels(battleObject);

    /* Restart the timer and set the attack step. The original stores 16 bits
     * at the attack step, so the byte after it (StepInitialized) is cleared too. */
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->AttackStep = AI_ATTACK_STEP_PANEL_MOVE;
    attackVars->StepInitialized = 0;

    result.value = AI_ATTACK_STEP_PANEL_MOVE;
    result.timerRunning = false;
    return result;
}

/* aiAttack_moveToTargetPanelStep_81075E8(battle object, attack vars) */
Next aiAttack_moveToTargetPanelStep_81075E8(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR, caller_r4 = R4, caller_r6 = R6;
    AiStepResult_aiAttack_moveToTargetPanelStep_81075E8 res =
        move_to_target_panel_step(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R2 = (R2 & ~panels.done_mask) | panels.old_x, R0 = res.value;
    SET_FLAGS_NZ(res.value);
    /* A running timer leaves carry set and overflow clear; otherwise both stay as the callees left them. */
    cpu.c = res.timerRunning | (panels.step_size >= 2), cpu.v = !res.timerRunning & OVERFLOW_FLAG();
    R4 = caller_r4, R6 = caller_r6, LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttack_idleTimerEndStep_8107610 ── */
/* Value written to the attack's AttackStep field once the step timer runs out. */
#define STEP_DONE_ATTACK_STEP 0x20

/* Count down the attack's step timer. When it runs out, switch the battle object back to animation 0
 * and set AttackStep to 0x20. oldTimer receives the timer value from before the decrement. */
void tick_attack_step_timer_sub_8107610(BattleObject *obj, AIAttackVars *attackVars, u32 *oldTimer) {
    u32 timer = attackVars->StepTimer;
    u32 remaining = timer - 1;

    *oldTimer = timer;
    attackVars->StepTimer = remaining;
    if ((s32)remaining > 0) {
        return;
    }

    obj->CurAnim = 0;
    /* The original stored 0x20 as a 16-bit value at the start of the attack vars:
     * the low byte is AttackStep and the high byte is StepInitialized, so the same
     * bytes are written as two byte stores, low byte first. */
    attackVars->AttackStep = STEP_DONE_ATTACK_STEP;
    attackVars->StepInitialized = 0;
}

/* Adapter: battle object and AI attack vars come in as pointers; flags follow the result. */
Next aiAttack_idleTimerEndStep_8107610(void) {
    u32 oldTimer;

    tick_attack_step_timer_sub_8107610(G(BattleObject, R5), G(AIAttackVars, R7), &oldTimer);
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepTimerAndArmHit_8107624 ── */
/* First value written to the StepInitialized byte, which doubles as the "countdown started" mark. */
/* AttackStep value written once the countdown has run out. */
#define COUNTDOWN_EXPIRED_ATTACK_STEP 0x24
/* Operand values for the carry/overflow trick in operands_for_carry_overflow_sub_8107624. */
#define U32_SIGN_BIT  0x80000000
#define S32_MAX_VALUE 0x7FFFFFFF
#define U32_MINUS_ONE 0xFFFFFFFF

/* Operands of an addition that produces the given carry and overflow flags. */
static void operands_for_carry_overflow_sub_8107624(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry && overflow) {
        *lhs = U32_SIGN_BIT;
        *rhs = U32_SIGN_BIT;
    } else if (carry) {
        *lhs = U32_MINUS_ONE;
        *rhs = 1;
    } else if (overflow) {
        *lhs = S32_MAX_VALUE;
        *rhs = 1;
    } else {
        *lhs = 0;
        *rhs = 0;
    }
}

/* Attack countdown: the first call loads the step timer from TimerOrCycles,
 * later calls tick it down and set the attack step once it runs out. */
CountdownResult tick_attack_countdown_sub_8107624(AIAttackVars *attack, bool carry, bool overflow) {
    CountdownResult result;

    if (attack->StepInitialized == 0) {
        /* First call: mark the countdown as started and load the step timer. */
        attack->StepInitialized = AI_STEP_INITIALIZED;
        u8 timerOrCycles = attack->TimerOrCycles;
        attack->StepTimer = timerOrCycles;
        result.returnValue = timerOrCycles;
        operands_for_carry_overflow_sub_8107624(carry, overflow, &result.addLhs, &result.addRhs);
    } else {
        u16 timer = attack->StepTimer;
        u32 remaining = timer - 1;

        attack->StepTimer = remaining;
        result.returnValue = remaining;
        if ((s32)remaining <= 0) {
            result.returnValue = COUNTDOWN_EXPIRED_ATTACK_STEP;
            /* The original writes a halfword here, so the byte after AttackStep
             * (StepInitialized) is cleared as well. */
            attack->AttackStep = COUNTDOWN_EXPIRED_ATTACK_STEP;
            attack->StepInitialized = 0;
        }
        result.addLhs = timer;
        result.addRhs = U32_MINUS_ONE;
    }
    return result;
}

Next aiAttack_tickStepTimerAndArmHit_8107624(void) {
    CountdownResult result = tick_attack_countdown_sub_8107624(G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── ai_sustainedAttackUpdate ── */
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetField11Result set_entity_field_11_ff(BattleObject *entity, u32 currentValue);
SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE spawn_object_at_front_panel(u32 spawnParam, BattleObject *object,
                                                                                   AIAttackVars *attackVars,
                                                                                   u32 *spawned, u32 *spawned_param,
                                                                                   u32 *spawned_param_value);

enum {
    SUSTAINED_ATTACK_FRAMES = 0x5A,
    SUSTAINED_SHOT_INTERVAL = 5,
    SUSTAINED_ATTACK_SOUND = 0xAE,
    SUSTAINED_ATTACK_Z = 0xB00,
    SUSTAINED_FIRST_ATTACK_PARAMS = 0xB06,
    SUSTAINED_SECOND_ATTACK_PARAMS = 5
};

/* Fire a shot at the panel in front, with the attack's sound. */
static void fire_sustained_shot(u32 spawn_param, BattleObject *object, AIAttackVars *attack) {
    u32 spawned, spawned_param, spawned_value;
    spawn_object_at_front_panel(spawn_param, object, attack, &spawned, &spawned_param, &spawned_value);
    play_sound_effect(SUSTAINED_ATTACK_SOUND, 0);
}

/* Start the attack: fire the first shot and attach two temporary attack objects, which are kept in the attack
 * variables. */
static void start_sustained_attack(u32 spawn_param, BattleObject *object, AIAttackVars *attack) {
    attack->StepInitialized = AI_STEP_INITIALIZED;
    object->CurAnim = CUR_ANIM_DIM_ATTACK;
    u32 spawned, spawned_param, spawned_value;
    u32 spawn_z = SUSTAINED_ATTACK_Z;
    SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE shot =
        spawn_object_at_front_panel(spawn_param, object, attack, &spawned, &spawned_param, &spawned_value);
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 first =
        spawn_linked_temp_attack(shot.init_result, spawned_param, spawn_z, SUSTAINED_FIRST_ATTACK_PARAMS, object,
                                 (u32 *)&object->RelatedObject1Ptr, spawned, &spawn_z);
    attack->AiAttackParamObject = first.object;
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 second = spawn_linked_temp_attack(
        first.active_flags_or_incoming_value, first.header_flags_or_slot_mask, spawn_z, SUSTAINED_SECOND_ATTACK_PARAMS,
        object, (u32 *)&object->RelatedObject1Ptr, (uintptr_t)first.object, &spawn_z);
    attack->PanelParamFlags2 = (uintptr_t)second.object;
    play_sound_effect(SUSTAINED_ATTACK_SOUND, 0);
    attack->StepTimer = SUSTAINED_ATTACK_FRAMES;
    attack->ChargeCycles = SUSTAINED_SHOT_INTERVAL;
}

/* One frame of an attack that fires a shot every few frames until its step timer runs out. */
void update_sustained_attack(u32 spawn_param, BattleObject *object, AIAttackVars *attack) {
    if (attack->StepInitialized == 0) {
        start_sustained_attack(spawn_param, object, attack);
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left <= 0) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_MOTION;
        return;
    }
    s32 interval_left = attack->ChargeCycles - 1;
    attack->ChargeCycles = interval_left;
    if (interval_left > 0) {
        return;
    }
    attack->ChargeCycles = SUSTAINED_SHOT_INTERVAL;
    object->CurAnim = CUR_ANIM_DIM_ATTACK;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    fire_sustained_shot(spawn_param, object, attack);
    /* Restart the animations of the attached attack objects. */
    if (attack->AiAttackParamObject != NULL) {
        set_entity_field_11_ff(attack->AiAttackParamObject, 0);
    }
    BattleObject *second = (BattleObject *)(uintptr_t)attack->PanelParamFlags2; /* an object in this attack */
    if (second != NULL) {
        set_entity_field_11_ff(second, 0);
    }
}

/* ai_sustainedAttackUpdate(r2 = spawn parameter, r5 = battle object, r7 = attack vars) */
Next ai_sustainedAttackUpdate(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_sustained_attack(R2, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_delayedElementStrike ── */
/* Element written to the attack's AttackStep once the delay runs out. */
#define DELAYED_STRIKE_ATTACK_STEP 0x2C

/* On the first call, start the countdown from the attack's duration. On later calls, tick it down and
 * arm the elemental hit once it expires. */
u32 delayed_element_strike(AIAttackVars *attackVars, bool carryIn, bool overflowIn) {
    u32 result;

    if (attackVars->StepInitialized == 0) {
        u32 duration;

        /* Mark the countdown as started */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        duration = attackVars->AttackDuration;
        attackVars->StepTimer = duration;

        result = duration;
    } else {
        u32 timer = attackVars->StepTimer;
        u32 remaining = timer - 1;

        attackVars->StepTimer = remaining;

        result = remaining;

        if (timer <= 1) {
            /* The original stores the halfword DELAYED_STRIKE_ATTACK_STEP at AttackStep,
             * which also zeroes the byte after it (StepInitialized). */
            attackVars->AttackStep = DELAYED_STRIKE_ATTACK_STEP;
            attackVars->StepInitialized = 0;
            result = DELAYED_STRIKE_ATTACK_STEP;
        }
    }

    return result;
}

Next ai_delayedElementStrike(void) {
    u32 result = delayed_element_strike(G(AIAttackVars, R7), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── ai_attackStepToTargetPanel ── */
void set_coordinates_from_panels(BattleObject *battleObject);
#define KEEP_ALL_BITS_ai_attackStepToTargetPanel 0xFFFFFFFF

/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackStepToTargetPanel(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void reset_battle_object_phase(BattleObject *battle_object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackStepToTargetPanel: 081076EE-08107750 (THUMB, bn6f)
 * Steps the attacking object onto its target panel, waits for the step timer,
 * then leaves the attack state. */

enum {
    /* object flag dropped when the step starts */
    STEP_CLEARED_OBJECT_FLAG = 0x40
};

/* The data passed in is handed back unchanged while the step timer runs. */
AttackStepResult_ai_attackStepToTargetPanel ai_attack_step_to_target_panel(BattleObject *obj, AIAttackVars *vars,
                                                                           u32 data) {
    AttackStepResult_ai_attackStepToTargetPanel out;

    out.data = data;
    out.flagsKeepMask = KEEP_ALL_BITS_ai_attackStepToTargetPanel;
    out.objectFlags = 0;
    out.aiDataKeepMask = KEEP_ALL_BITS_ai_attackStepToTargetPanel;
    out.aiData = 0;

    if (vars->StepInitialized == 0) {
        /* First frame of the attack: switch the object to its attack animation,
         * release its old panel reservation, and move it onto the target panel. */
        vars->StepInitialized = AI_STEP_INITIALIZED;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;

        remove_panel_reserve(vars->TargetPanelX, vars->TargetPanelY, (uintptr_t)obj);

        u8 futureX = obj->FuturePanelX;
        u8 futureY = obj->FuturePanelY;
        obj->PanelX = futureX;
        obj->PanelY = futureY;
        RemovePanelReserveResult released = remove_panel_reserve(futureX, futureY, (uintptr_t)obj);

        call_object_setCoordinatesFromPanels_ai_attackStepToTargetPanel(obj);
        update_collision_panels_object_updateCollisionPanels(obj);

        clear_object_flags(STEP_CLEARED_OBJECT_FLAG, obj);
        SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
        out.data = (uintptr_t)moving.collisionData;
        out.flagsKeepMask = 0;
        out.objectFlags = moving.flags;
        vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER;

        /* Reset the phase counter of each object named by the attack parameters. */
        BattleObject *paramObject = vars->AiAttackParamObject;
        if (paramObject != 0) {

            reset_battle_object_phase(paramObject);
            out.data = PHASE_NOT_INITIALIZED;
        }

        BattleObject *panelObject = vars->PanelParamObject;
        out.value = (uintptr_t)panelObject;
        out.nzSource = (uintptr_t)panelObject;
        if (panelObject != 0) {

            reset_battle_object_phase(panelObject);
            out.data = PHASE_NOT_INITIALIZED;
            out.nzSource = PHASE_NOT_INITIALIZED;
        }

        /* The overflow flag is the one left by the last panel release's compare. */
        u32 left = released.cmp_a;
        u32 right = released.cmp_b;
        out.carry = false;
        out.overflow = (((left ^ right) & (left ^ (left - right))) >> 31) != 0;
    } else {
        /* Attack already started: count the step timer down. When it runs out,
         * leave the attack state. */
        u16 timer = vars->StepTimer;
        s32 remaining = timer - 1;
        vars->StepTimer = remaining;

        if (remaining > 0) {
            out.value = remaining;
            out.nzSource = remaining;
            out.carry = timer != 0;
            out.overflow = false;
        } else {
            ExitAttackResult exited = exit_attack_state_object_exitAttackState(obj);
            out.value = 0;
            out.data = exited.ai_or_collision_data;
            out.flagsKeepMask = exited.keep_mask;
            out.objectFlags = exited.object_flags;
            out.aiDataKeepMask = exited.keep_mask;
            out.aiData = exited.ai_data;
            out.nzSource = 0;
            out.carry = exited.carry != 0;
            out.overflow = false;
        }
    }

    return out;
}

Next ai_attackStepToTargetPanel(void) {
    u32 saved_r4 = R4, saved_r6 = R6, return_addr = LR;
    AttackStepResult_ai_attackStepToTargetPanel step =
        ai_attack_step_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R0 = step.value, R1 = step.data;
    R2 = (R2 & step.flagsKeepMask) | step.objectFlags, R3 = (R3 & step.aiDataKeepMask) | step.aiData;
    R4 = saved_r4, R6 = saved_r6, LR = return_addr;
    SET_FLAGS_NZ(step.nzSource);
    cpu.c = step.carry, cpu.v = step.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackTickByHitElement ── */
/*
 * ai_dispatchAttackTickByHitElement: Dispatches an AI attack tick to a per-element handler based on the hit
 * element stored in the AI attack vars.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08107750-0810777C THUMB, bn6f asm31.s:183460). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_dispatchAttackTickByHitElement_typed) */
static Next L_ai_dispatchAttackTickByHitElement(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R7 = r7;                                                                                                       \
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
L_08107750:;
    /* 08107750: push {r7,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r7);
        ST32(a + 4, lr);
    }
    /* 08107752: ldr r1, off_8107760 // =off_8107764 */
    r1 = A_off_8107764;
    /* 08107754: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 08107756: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 08107758: mov lr, pc */
    lr = 0x810775C;
    /* 0810775A: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x810775C, 0)) {
            RET_MISMATCH(0x810775C);
        }
    }
    /* 0810775C: pop {r7,pc} */
    {
        u32 a = SP;
        r7 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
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
static u32 ai_dispatchAttackTickByHitElement_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 ai_attack_vars, u32 a8,
                                                   u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = ai_attack_vars;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_ai_dispatchAttackTickByHitElement);
    LR = return_address;
    return R0;
}

/*
 * ai_dispatchAttackTickByHitElement(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = ai_attack_vars, r8 = a8,
 * r9 = a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results
 * its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_dispatchAttackTickByHitElement(void) {
    R0 = ai_dispatchAttackTickByHitElement_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── aiAttack_chooseAndReserveMovePanel_810777C ── */
/*
 * aiAttack_chooseAndReserveMovePanel_810777C: Proposed name: aiAttack_chooseFuturePanelAndReserve_810777C. Asks a panel chooser callback for a
 * target panel, reserves it for the object, and starts the move, or cancels the attack if no panel is found.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0810777C-081077CC THUMB, bn6f asm31.s:183483). Contract: inputs r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz
 * c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_810777C_typed) */
static Next L_aiAttack_chooseAndReserveMovePanel_810777C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0810777C:;
    /* 0810777C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0810777E: bl object_canMove */
    {
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x8107782 | 1u;
        CALL_LEAF(object_canMove, 0x8107782);
        SYNC_CHECK(0x8107782, R2, R3, R5, R7);
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8107782);
    }
    /* 08107782: beq loc_81077B6 */
    if (COND_EQ) {
        goto L_081077B6;
    }
    /* 08107784: ldr r1, off_81077C0 // =dword_81077C4 */
    r1 = A_dword_81077C4;
    /* 08107786: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 08107788: ldr r3, [r1,#0x4] // (dword_81077C8 - 0x81077c4) */
    r3 = LD32(r1 + (A_dword_81077C8 - 0x81077C4));
    /* 0810778A: ldr r0, [r7,#oAIAttackVars_TargetObjectPtr] */
    r0 = LD32(r7 + oAIAttackVars_TargetObjectPtr);
    /* 0810778C: ldr r1, [r7,#oAIAttackVars_PanelChooseCallback] */
    r1 = LD32(r7 + oAIAttackVars_PanelChooseCallback);
    /* 0810778E: mov lr, pc */
    lr = 0x8107792;
    /* 08107790: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r5 = R5;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x8107792, 0)) {
            RET_MISMATCH(0x8107792);
        }
    }
    /* 08107792: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_081077B6;
    }
    /* 08107794: beq loc_81077B6 */
    /* 08107796: strb r0, [r5,#oBattleObject_FuturePanelX] */
    ST8(r5 + oBattleObject_FuturePanelX, r0);
    /* 08107798: strb r1, [r5,#oBattleObject_FuturePanelY] */
    ST8(r5 + oBattleObject_FuturePanelY, r1);
    /* 0810779A: bl object_reservePanel */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x810779E | 1u;
        CALL_LEAF(object_reservePanel, 0x810779E);
        SYNC_CHECK(0x810779E, R5, R7);
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x810779E);
    }
    /* 0810779E: mov r0, #OBJECT_FLAGS_CANNOT_SLIDE */
    r0 = OBJECT_FLAGS_CANNOT_SLIDE;
    /* 081077A0: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R5, R7) LR = (u32)0x81077A4 | 1u;
        CALL_LEAF(object_setFlag1, 0x81077A4);
        SYNC_CHECK(0x81077A4, R3, R5, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x81077A4);
    }
    /* 081077A4: mov r0, #4 */
    r0 = 4;
    /* 081077A6: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 081077A8: mov r0, #3 */
    r0 = 3;
    /* 081077AA: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 081077AC: mov r0, #1 */
    r0 = 1;
    /* 081077AE: strb r0, [r7,#oAIAttackVars_AttackSucceeded] */
    ST8(r7 + oAIAttackVars_AttackSucceeded, r0);
    /* 081077B0: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 081077B2: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 081077B4: b locret_81077BE */
    goto L_081077BE;
L_081077B6:;
    /* 081077B6: mov r0, #0 */
    r0 = 0;
    /* 081077B8: strb r0, [r7,#oAIAttackVars_AttackSucceeded] */
    ST8(r7 + oAIAttackVars_AttackSucceeded, r0);
    /* 081077BA: bl object_exitAttackState */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        SYNC_SNAP(R5) LR = (u32)0x81077BE | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x81077BE, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x81077BE, 0)) {
            RET_MISMATCH(0x81077BE);
        }
    }
L_081077BE:;
    /* 081077BE: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r4,
 * r5, r6, r7, r8, r9, r11, r12, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_810777C_typed(u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12) {
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    u32 return_address = LR;
    run(L_aiAttack_chooseAndReserveMovePanel_810777C);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_chooseAndReserveMovePanel_810777C(r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12) -> r0. The other
 * results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as
 * the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_chooseAndReserveMovePanel_810777C(void) {
    R0 = sub_810777C_typed(R4, R5, R6, R7, R8, R9, R11, R12);
    return DONE;
}

/* ── aiAttack_commitFuturePanelMove_81077CC ── */
/*
 * aiAttack_commitFuturePanelMove_81077CC: Proposed name: aiAttack_commitFuturePanelMove_81077CC. Commit step
 * for a future panel move: it decrements a short step timer, and when that timer runs out it moves the object
 * onto its reserved future panel, releases the reservation, updates its pixel position and collision panels,
 * then resets the timer to 3 and sets AttackStep to 8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (081077CC-081077F8 THUMB, bn6f asm31.s:183528). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r6
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_commitFuturePanelMove_81077CC_typed) */
static Next L_aiAttack_commitFuturePanelMove_81077CC(void) {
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
L_081077CC:;
    /* 081077CC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 081077CE: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 081077D0: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 081077D2: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 081077D4: bgt locret_81077F6 */
    if (COND_GT) {
        goto L_081077F6;
    }
    /* 081077D6: mov r0, #3 */
    r0 = 3;
    /* 081077D8: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 081077DA: ldrb r0, [r5,#oBattleObject_FuturePanelX] */
    r0 = LD8(r5 + oBattleObject_FuturePanelX);
    /* 081077DC: ldrb r1, [r5,#oBattleObject_FuturePanelY] */
    r1 = LD8(r5 + oBattleObject_FuturePanelY);
    /* 081077DE: strb r0, [r5,#oBattleObject_PanelX] */
    ST8(r5 + oBattleObject_PanelX, r0);
    /* 081077E0: strb r1, [r5,#oBattleObject_PanelY] */
    ST8(r5 + oBattleObject_PanelY, r1);
    /* 081077E2: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x81077E6 | 1u;
        CALL_LEAF(object_removePanelReserve, 0x81077E6);
        SYNC_CHECK(0x81077E6, R5, R7);
        lr = LR;
        RET_ASSERT(0x81077E6);
    }
    /* 081077E6: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x81077EA | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x81077EA);
        SYNC_CHECK(0x81077EA, R5, R7);
        lr = LR;
        RET_ASSERT(0x81077EA);
    }
    /* 081077EA: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x81077EE | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x81077EE);
        SYNC_CHECK(0x81077EE, R5, R7);
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x81077EE);
    }
    /* 081077EE: mov r0, #3 */
    r0 = 3;
    /* 081077F0: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 081077F2: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 081077F4: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_081077F6:;
    /* 081077F6: pop {pc} */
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
static u32 aiAttack_commitFuturePanelMove_81077CC_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_commitFuturePanelMove_81077CC);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_commitFuturePanelMove_81077CC(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_commitFuturePanelMove_81077CC(void) {
    R0 = aiAttack_commitFuturePanelMove_81077CC_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_tickWaitThenStartMoving_81077F8 ── */
/*
 * aiAttack_tickWaitThenStartMoving_81077F8: Proposed name: aiAttack_tickWaitThenStartMoving_81077F8. Counts
 * down the attack step timer; when it reaches zero, clears object flag bit 0x40, sets the currently-moving
 * flag, and advances the hit element to stage 0xC.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (081077F8-08107816 THUMB, bn6f asm31.s:183554). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_tickWaitThenStartMoving_81077F8_typed) */
static Next L_aiAttack_tickWaitThenStartMoving_81077F8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_081077F8:;
    /* 081077F8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 081077FA: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 081077FC: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 081077FE: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08107800: bgt locret_8107814 */
    if (COND_GT) {
        goto L_08107814;
    }
    /* 08107802: mov r0, #0x40 */
    r0 = 0x40;
    /* 08107804: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x8107808 | 1u;
        CALL_LEAF(object_clearFlag, 0x8107808);
        SYNC_CHECK(0x8107808, R7);
        lr = LR;
        RET_ASSERT(0x8107808);
    }
    /* 08107808: mov r0, #1 */
    r0 = 1;
    /* 0810780A: lsl r0, r0, #OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT */
    {
        u32 t = (r0 << 19);
        c = ((r0 >> 13) & 1);
        r0 = t;
    }
    /* 0810780C: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x8107810 | 1u;
        CALL_LEAF(object_setFlag1, 0x8107810);
        SYNC_CHECK(0x8107810, R7);
        lr = LR;
        RET_ASSERT(0x8107810);
    }
    /* 08107810: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
    /* 08107812: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_08107814:;
    /* 08107814: pop {pc} */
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
static u32 aiAttack_tickWaitThenStartMoving_81077F8_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_tickWaitThenStartMoving_81077F8);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_tickWaitThenStartMoving_81077F8(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c
 * v r1 r2 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next aiAttack_tickWaitThenStartMoving_81077F8(void) {
    R0 = aiAttack_tickWaitThenStartMoving_81077F8_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_chargeHighlightFrontPanels_8107816 ── */
/*
 * aiAttack_chargeHighlightFrontPanels_8107816: Proposed name: aiAttack_chargeHighlightFrontPanels_8107816. On
 * first entry, sets the attack element to 4, loads the step timer from AttackBoost2 and resets the charge
 * counter. Later ticks highlight the panel region in front of the object at intervals, then advance the hit
 * element to 0x10 when the timer runs out.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08107816-08107856 THUMB, bn6f asm31.s:183574). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_chargeHighlightFrontPanels_8107816_typed) */
static Next L_aiAttack_chargeHighlightFrontPanels_8107816(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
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
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08107816:;
    /* 08107816: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08107818: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 0810781A: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0810782C;
    }
    /* 0810781C: bne loc_810782C */
    /* 0810781E: mov r0, #4 */
    r0 = 4;
    /* 08107820: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 08107822: ldrb r0, [r7,#oAIAttackVars_AttackBoost2] */
    r0 = LD8(r7 + oAIAttackVars_AttackBoost2);
    /* 08107824: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08107826: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 08107828: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 0810782A: b locret_8107854 */
    goto L_08107854;
L_0810782C:;
    /* 0810782C: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 0810782E: add r0, #1 */
    r0 = r0 + 1;
    /* 08107830: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 08107832: lsr r0, r0, #3 */
    {
        u32 t = (r0 >> 3);
        c = ((r0 >> 2) & 1);
        r0 = t;
    }
    /* 08107834: bcs loc_8107848 */
    if (COND_CS) {
        goto L_08107848;
    }
    /* 08107836: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R5, R7) LR = (u32)0x810783A | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x810783A, R2, R3, R5, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x810783A);
    }
    /* 0810783A: ldrb r1, [r5,#oBattleObject_PanelX] */
    r1 = LD8(r5 + oBattleObject_PanelX);
    /* 0810783C: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0810783E: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 08107840: mov r2, #0x1a */
    r2 = 0x1A;
    /* 08107842: ldrh r3, [r5,#oBattleObject_AllianceAndDirectionFlip] */
    r3 = LD16(r5 + oBattleObject_AllianceAndDirectionFlip);
    /* 08107844: bl object_highlightPanelRegion */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R5, R7) LR = (u32)0x8107848 | 1u;
        CALL_LEAF(object_highlightPanelRegion, 0x8107848);
        SYNC_CHECK(0x8107848, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8107848);
    }
L_08107848:;
    /* 08107848: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 0810784A: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 0810784C: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 0810784E: bgt locret_8107854 */
    if (COND_GT) {
        goto L_08107854;
    }
    /* 08107850: mov r0, #0x10 */
    r0 = 0x10;
    nz = r0;
    /* 08107852: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_08107854:;
    /* 08107854: pop {pc} */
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
static u32 aiAttack_chargeHighlightFrontPanels_8107816_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_chargeHighlightFrontPanels_8107816);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_chargeHighlightFrontPanels_8107816(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz
 * c v r1 r2 r3 r4 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_chargeHighlightFrontPanels_8107816(void) {
    R0 = aiAttack_chargeHighlightFrontPanels_8107816_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_spawnPanelPatternWithPulseTick_8107856 ── */
/*
 * aiAttack_spawnPanelPatternWithPulseTick_8107856: Proposed name:
 * aiAttack_spawnPanelPatternWithPulseTick_8107856. On first entry, sets the attack element to 4, sets animation
 * 0x12, spawns the panel hit pattern and plays a sound effect, then loads the step timer from TimerOrCycles.
 * Later ticks replay the sound every 16 ticks while the timer counts down, then advance the hit element to
 * 0x14.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08107856-0810789E THUMB, bn6f asm31.s:183613). Contract: inputs r2 r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_spawnPanelPatternWithPulseTick_8107856_typed) */
static Next L_aiAttack_spawnPanelPatternWithPulseTick_8107856(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08107856:;
    /* 08107856: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08107858: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 0810785A: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0810787C;
    }
    /* 0810785C: bne loc_810787C */
    /* 0810785E: mov r0, #4 */
    r0 = 4;
    /* 08107860: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 08107862: mov r0, #0x12 */
    r0 = 0x12;
    /* 08107864: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 08107866: bl ai_attackSpawnPanelPattern */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x810786A | 1u;
        CALL_LEAF(ai_attackSpawnPanelPattern, 0x810786A);
        SYNC_CHECK(0x810786A, R5, R7);
        lr = LR;
        RET_ASSERT(0x810786A);
    }
    /* 0810786A: mov r0, #0x2c */
    r0 = 0x2C;
    /* 0810786C: add r0, #0xff */
    r0 = r0 + 0xFF;
    /* 0810786E: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x8107872 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x8107872);
        SYNC_CHECK(0x8107872, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8107872);
    }
    /* 08107872: ldrb r0, [r7,#oAIAttackVars_TimerOrCycles] */
    r0 = LD8(r7 + oAIAttackVars_TimerOrCycles);
    /* 08107874: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08107876: mov r0, #0x10 */
    r0 = 0x10;
    nz = r0;
    /* 08107878: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 0810787A: b locret_810789C */
    goto L_0810789C;
L_0810787C:;
    /* 0810787C: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 0810787E: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08107880: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 08107882: bgt loc_8107890 */
    if (COND_GT) {
        goto L_08107890;
    }
    /* 08107884: mov r0, #0x2c */
    r0 = 0x2C;
    /* 08107886: add r0, #0xff */
    r0 = r0 + 0xFF;
    /* 08107888: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x810788C | 1u;
        CALL_LEAF(PlaySoundEffect, 0x810788C);
        SYNC_CHECK(0x810788C, R5, R7);
        lr = LR;
        RET_ASSERT(0x810788C);
    }
    /* 0810788C: mov r0, #0x10 */
    r0 = 0x10;
    /* 0810788E: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
L_08107890:;
    /* 08107890: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 08107892: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08107894: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 08107896: bgt locret_810789C */
    if (COND_GT) {
        goto L_0810789C;
    }
    /* 08107898: mov r0, #0x14 */
    r0 = 0x14;
    nz = r0;
    /* 0810789A: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_0810789C:;
    /* 0810789C: pop {pc} */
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
 * r5, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_spawnPanelPatternWithPulseTick_8107856_typed(u32 a2, u32 a5, u32 a7) {
    R2 = a2;
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_spawnPanelPatternWithPulseTick_8107856);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_spawnPanelPatternWithPulseTick_8107856(r2 = a2, r5 = a5, r7 = a7) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10 lr) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_spawnPanelPatternWithPulseTick_8107856(void) {
    R0 = aiAttack_spawnPanelPatternWithPulseTick_8107856_typed(R2, R5, R7);
    return DONE;
}

/* ── ai_defaultAttackTick ── */
/*
 * ai_defaultAttackTick: AI attack-state step handler for the default (element 4) attack: initializes its
 * timer/animation on entry, then counts down and leaves the attack state when done.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0810789E-081078C2 THUMB, bn6f asm31.s:183657). Contract: inputs r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_defaultAttackTick_typed) */
static Next L_ai_defaultAttackTick(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_0810789E:;
    /* 0810789E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 081078A0: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 081078A2: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_081078B4;
    }
    /* 081078A4: bne loc_81078B4 */
    /* 081078A6: mov r0, #4 */
    r0 = 4;
    /* 081078A8: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 081078AA: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 081078AC: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 081078AE: ldrh r0, [r7,#oAIAttackVars_AttackDuration] */
    r0 = LD16(r7 + oAIAttackVars_AttackDuration);
    /* 081078B0: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 081078B2: b locret_81078C0 */
    goto L_081078C0;
L_081078B4:;
    /* 081078B4: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 081078B6: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 081078B8: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 081078BA: bgt locret_81078C0 */
    if (COND_GT) {
        goto L_081078C0;
    }
    /* 081078BC: bl object_exitAttackState */
    {
        R0 = r0;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R5) LR = (u32)0x81078C0 | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x81078C0, R5);
        r0 = R0;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x81078C0, 0)) {
            RET_MISMATCH(0x81078C0);
        }
    }
L_081078C0:;
    /* 081078C0: pop {pc} */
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
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_defaultAttackTick_typed(u32 battle_object, u32 a6, u32 a7) {
    R5 = battle_object;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_defaultAttackTick);
    LR = return_address;
    return R0;
}

/*
 * ai_defaultAttackTick(r5 = battle_object, r6 = a6, r7 = a7) -> r0. The other results its contract lists (nz c
 * v r1 r2 r3 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ai_defaultAttackTick(void) {
    R0 = ai_defaultAttackTick_typed(R5, R6, R7);
    return DONE;
}

/* ── object_pickRandomPanelPosFiltered ── */
u32 scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(u32 column, u32 ignored_row, u32 required_flags,
                                                                u32 forbidden_flags, u8 *out_panels);
PickedPanelWithValue pick_listed_panel(const u8 *panels, u32 count);
/* Pick a random panel that passes the flags, outside the target's row and the object's column. If none does, the
 * object stays where it is. */
static PickedPanelWithValue pick_panel_off_row_and_column(BattleObject *target, u32 required, u32 forbidden,
                                                          BattleObject *object) {
    u8 panels[PANEL_PICK_LIST_SIZE];
    u32 count = 0;
    for (u32 column = 1; column <= PANEL_PICK_COLUMNS; column++) {
        if (column != object->PanelX) {
            count += scan_panel_column_object_getPanelsInColumnIgnoreRowFiltered(column, target->PanelY, required,
                                                                                 forbidden, panels + count);
        }
    }
    if (count == 0) {
        return (PickedPanelWithValue){object->PanelX, object->PanelY, forbidden};
    }
    return pick_listed_panel(panels, count);
}

/* object_pickRandomPanelPosFiltered(r0 = target, r2, r3 = panel flags, r5 = battle object) -> r0 = column, r1 = row, r3 */
Next object_pickRandomPanelPosFiltered(void) {
    PickedPanelWithValue pick = pick_panel_off_row_and_column(G(BattleObject, R0), R2, R3, G(BattleObject, R5));
    R0 = pick.column;
    R1 = pick.row;
    R3 = pick.last_value;
    RETURN_TO_CALLER();
}

/* ── battle_getPanelBehindOrRandomNearby_8107914 ── */
/*
 * battle_getPanelBehindOrRandomNearby_8107914: Proposed name: ai_pickRandomPanelFromRegion_8107914. Picks one random panel from a shape of
 * panels around a point and returns its packed position, if the front panel passes the flag check.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08107914-08107970 THUMB, bn6f asm31.s:183733). Contract: inputs r0 r2 r3 r5 lr; outputs nz c v r0 r1 r2 r3
 * r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8107914_typed) */
static Next L_battle_getPanelBehindOrRandomNearby_8107914(void) {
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
L_08107914:;
    /* 08107914: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 08107916: sub sp, sp, #0x20 */
    SP = SP - 0x20;
    /* 08107918: mov r4, r0 */
    r4 = r0;
    /* 0810791A: str r2, [sp] */
    ST32(SP, r2);
    /* 0810791C: str r3, [sp,#4] */
    ST32(SP + 4, r3);
    /* 0810791E: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x8107922 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x8107922, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8107922);
    }
    /* 08107922: neg r0, r0 */
    r0 = 0 - r0;
    /* 08107924: ldrb r1, [r4,#0x12] */
    r1 = LD8(r4 + 0x12);
    /* 08107926: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08107928: ldrb r1, [r4,#0x13] */
    r1 = LD8(r4 + 0x13);
    /* 0810792A: ldr r2, [sp] */
    r2 = LD32(SP);
    /* 0810792C: ldr r3, [sp,#4] */
    r3 = LD32(SP + 4);
    /* 0810792E: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 08107930: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x8107934 | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x8107934);
        SYNC_CHECK(0x8107934, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8107934);
    }
    /* 08107934: tst r0, r0 */
    nz = r0 & r0;
    /* 08107936: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 08107938: bne loc_810796C */
    if (COND_NE) {
        goto L_0810796C;
    }
    /* 0810793A: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x810793E | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x810793E, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x810793E);
    }
    /* 0810793E: neg r0, r0 */
    r0 = 0 - r0;
    /* 08107940: ldrb r1, [r4,#0x12] */
    r1 = LD8(r4 + 0x12);
    /* 08107942: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08107944: ldrb r1, [r4,#0x13] */
    r1 = LD8(r4 + 0x13);
    /* 08107946: ldr r2, [sp] */
    r2 = LD32(SP);
    /* 08107948: ldr r3, [sp,#4] */
    r3 = LD32(SP + 4);
    /* 0810794A: mov r4, #5 */
    r4 = 5;
    /* 0810794C: ldrb r6, [r5,#0x16] */
    r6 = LD8(r5 + 0x16);
    /* 0810794E: add r7, sp, #8 */
    r7 = SP + 8;
    /* 08107950: bl object_getPanelRegion */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x8107954 | 1u;
        CALL_LEAF(object_getPanelRegion, 0x8107954);
        SYNC_CHECK(0x8107954, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8107954);
    }
    /* 08107954: mov r6, r0 */
    r6 = ADDS(r0, 0);
    /* 08107956: tst r6, r6 */
    nz = r6 & r6;
    /* 08107958: beq loc_810796C */
    if (COND_EQ) {
        goto L_0810796C;
    }
    /* 0810795A: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x810795E | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x810795E);
        SYNC_CHECK(0x810795E, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x810795E);
    }
    /* 0810795E: mov r1, r6 */
    r1 = ADDS(r6, 0);
    /* 08107960: svc 6 */
    SWI(6);
    /* 08107962: add r0, sp, #8 */
    r0 = SP + 8;
    /* 08107964: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 08107966: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 08107968: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 0810796A: lsr r0, r0, #0x1d */
    {
        u32 t = (r0 >> 29);
        c = ((r0 >> 28) & 1);
        r0 = t;
    }
    nz = r0;
L_0810796C:;
    /* 0810796C: add sp, sp, #0x20 */
    SP = SP + 0x20;
    /* 0810796E: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r2, r3, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8107914_typed(u32 a0, u32 a2, u32 a3, u32 a5) {
    R0 = a0;
    R2 = a2;
    R3 = a3;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_getPanelBehindOrRandomNearby_8107914);
    LR = return_address;
    return R0;
}

/*
 * battle_getPanelBehindOrRandomNearby_8107914(r0 = a0, r2 = a2, r3 = a3, r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3
 * r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_getPanelBehindOrRandomNearby_8107914(void) {
    R0 = sub_8107914_typed(R0, R2, R3, R5);
    return DONE;
}

/* ── object_getRearPanelIfFlagsMatch ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

typedef struct {
    u32 panelX; /* column of the rear panel, or 0 if its flags don't match */
    u32 panelY; /* row of the rear panel (the object's own row) */
    u32 match;  /* result of the panel parameter check */
} RearPanel;

/* Find the panel directly behind the object and test its parameters against the
 * required and forbidden flag masks. The facing direction comes from facingObject.
 * checked_index is set from the last check_panel_flags call; it stays as it is when there is none. */
static RearPanel get_rear_panel_if_flags_match(BattleObject *object, u32 requiredFlags, u32 forbiddenFlags,
                                               BattleObject *facingObject, u32 *checked_index) {
    RearPanel panel;

    u32 frontDirection = front_direction_of(facingObject).facing_multiplier;
    u32 rearX = object->PanelX - frontDirection;
    panel.panelY = object->PanelY;

    PanelCheckResult_object_checkPanelParameters check =
        test_panel_with_checked_index(rearX, panel.panelY, requiredFlags, forbiddenFlags, checked_index).check;
    panel.match = check.result;
    panel.panelX = panel.match != 0 ? rearX : 0;
    return panel;
}

/* object_getRearPanelIfFlagsMatch: returns the rear panel's X (or 0 if its flags
 * don't match) and its Y; the Z flag is set when there is no match. */
Next object_getRearPanelIfFlagsMatch(void) {
    RearPanel panel = get_rear_panel_if_flags_match(G(BattleObject, R0), R2, R3, G(BattleObject, R5), &R3);
    R0 = panel.panelX;
    R1 = panel.panelY;
    RETURN_TO_CALLER();
}

/* ── ai_checkClosestRowPanelValid_8107994 ── */
/*
 * ai_checkClosestRowPanelValid_8107994: Proposed name: ai_checkClosestRowPanelValid_8107994. Finds the closest
 * matching panel row behind the enemy using a table-selected filter. It returns that row value only if the
 * panel passes the flag check, and clears the result to 0 when the panel fails the check or no row is found.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08107994-081079DC THUMB, bn6f asm31.s:183806). Contract: inputs r2 r3 r5 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_checkClosestRowPanelValid_8107994_typed) */
static Next L_ai_checkClosestRowPanelValid_8107994(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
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
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08107994:;
    /* 08107994: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 08107996: mov r4, r2 */
    r4 = r2;
    /* 08107998: mov r6, r3 */
    r6 = r3;
    /* 0810799A: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0810799C: mov r1, #2 */
    r1 = 2;
    /* 0810799E: ldrb r2, [r5,#0x16] */
    r2 = LD8(r5 + 0x16);
    /* 081079A0: lsl r2, r2, #3 */
    r2 = (r2 << 3);
    /* 081079A2: ldr r3, off_81079C8 // =byte_81079CC */
    r3 = A_byte_81079CC;
    /* 081079A4: add r3, r3, r2 */
    r3 = r3 + r2;
    /* 081079A6: ldr r2, [r3] */
    r2 = LD32(r3);
    /* 081079A8: ldr r3, [r3,#4] */
    r3 = LD32(r3 + 4);
    /* 081079AA: bl object_getClosestPanelMatchingRowFiltered */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6) LR = (u32)0x81079AE | 1u;
        CALL_LEAF(object_getClosestPanelMatchingRowFiltered, 0x81079AE);
        SYNC_CHECK(0x81079AE, R5, R6);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x81079AE);
    }
    /* 081079AE: tst r0, r0 */
    nz = r0 & r0;
    /* 081079B0: beq locret_81079C4 */
    if (COND_EQ) {
        goto L_081079C4;
    }
    /* 081079B2: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 081079B4: mov r2, r4 */
    r2 = r4;
    /* 081079B6: mov r3, r6 */
    r3 = r6;
    /* 081079B8: bl object_checkPanelParameters */
    {
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x81079BC | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x81079BC);
        SYNC_CHECK(0x81079BC, R4, R5, R6);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x81079BC);
    }
    /* 081079BC: tst r0, r0 */
    nz = r0 & r0;
    /* 081079BE: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 081079C0: bne locret_81079C4 */
    if (COND_NE) {
        goto L_081079C4;
    }
    /* 081079C2: mov r0, #0 */
    r0 = 0;
    nz = r0;
L_081079C4:;
    /* 081079C4: pop {r4,r6,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_checkClosestRowPanelValid_8107994_typed(u32 a2, u32 a3, u32 a5) {
    R2 = a2;
    R3 = a3;
    R5 = a5;
    u32 return_address = LR;
    run(L_ai_checkClosestRowPanelValid_8107994);
    LR = return_address;
    return R0;
}

/*
 * ai_checkClosestRowPanelValid_8107994(r2 = a2, r3 = a3, r5 = a5) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 lr) stay in the guest registers as the lifted body leaves them. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next ai_checkClosestRowPanelValid_8107994(void) {
    R0 = ai_checkClosestRowPanelValid_8107994_typed(R2, R3, R5);
    return DONE;
}

/* ── ai_spawnFrontPanelAttackRegion ── */
/*
 * ai_spawnFrontPanelAttackRegion: AI attack helper: spawns a damage collision region on the panel directly in
 * front of the acting battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (081079DC-08107A00 THUMB, bn6f asm31.s:183844). Contract: inputs r5 r7 lr; outputs r0 r1 r2 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_spawnFrontPanelAttackRegion_typed) */
static Next L_ai_spawnFrontPanelAttackRegion(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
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
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 081079DC: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 081079DE: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x81079E2 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x81079E2, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x81079E2);
    }
    /* 081079E2: ldrb r1, [r5,#oBattleObject_PanelX] */
    r1 = LD8(r5 + oBattleObject_PanelX);
    /* 081079E4: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 081079E6: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 081079E8: ldrb r2, [r7,#oAIAttackVars_HitElementFlags] */
    r2 = LD8(r7 + oAIAttackVars_HitElementFlags);
    /* 081079EA: mov r3, #0 */
    r3 = 0;
    /* 081079EC: ldr r4, dword_81079F8 // =0x7050104 */
    r4 = 0x7050104;
    /* 081079EE: ldr r6, [r7,#oAIAttackVars_Damage] */
    r6 = LD32(r7 + oAIAttackVars_Damage);
    /* 081079F0: ldr r7, dword_81079FC // =0x3 */
    r7 = 3;
    /* 081079F2: bl object_spawnCollisionRegion */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x81079F6 | 1u;
        CALL_LEAF(object_spawnCollisionRegion, 0x81079F6);
        SYNC_CHECK(0x81079F6, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x81079F6);
    }
    /* 081079F6: pop {r4,r6,r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_spawnFrontPanelAttackRegion_typed(u32 battle_object, u32 a7) {
    R5 = battle_object;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_spawnFrontPanelAttackRegion);
    LR = return_address;
    return R0;
}

/*
 * ai_spawnFrontPanelAttackRegion(r5 = battle_object, r7 = a7) -> r0. The other results its contract lists (r1
 * r2 r5 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next ai_spawnFrontPanelAttackRegion(void) {
    R0 = ai_spawnFrontPanelAttackRegion_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_spawnFrontPanelRegion_8107A00 ── */
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* Spawn a collision region on the panel in front of the attacker, using the region
 * parameters of this attack and the attack's element and damage. */
static CollisionRegionResult spawn_front_panel_region(u32 attack_index, BattleObject *attacker,
                                                      AIAttackVars *attack_vars) {
    u32 region_params = byte_8107A24[attack_index];
    u32 facing = front_direction_of(attacker).facing_multiplier;
    u32 panel_x = attacker->PanelX;
    u32 panel_y = attacker->PanelY;
    u32 element = attack_vars->HitElementFlags;

    /* Damage and ExtraDamage occupy one packed word. */
    u32 damage;
    __builtin_memcpy(&damage, &attack_vars->Damage, sizeof(damage));

    return spawn_collision_region_impl(panel_x + facing, panel_y, element, 0, region_params, attacker, damage, 1);
}

/* Spawn the elemental strike on the panel in front of the attacker.
 * The attacker's address is part of the interface; the object pointer is what is used. */
void spawn_attack_collision_sub_8107A00(u32 attack_index, BattleObject *attacker, AIAttackVars *attack_vars) {
    spawn_front_panel_region(attack_index, attacker, attack_vars);
}

Next aiAttack_spawnFrontPanelRegion_8107A00(void) {
    CollisionRegionResult res = spawn_front_panel_region(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── object_spawnFrontPanelEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_object_spawnFrontPanelEffect(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_spawnFrontPanelEffect(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_object_spawnFrontPanelEffect;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_object_spawnFrontPanelEffect
call_object_getCoordinatesForPanels_object_spawnFrontPanelEffect(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_object_spawnFrontPanelEffect){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    FRONT_PANEL_EFFECT_Z = 0x10 << 16 /* spawn height of the effect, 16.16 fixed point */
};

/* Spawns a type-0 effect on the panel in front of the battle object. The spawn
 * parameter is a table byte for the effect kind, plus the object's flip state in
 * the second byte. Returns the spawned effect object. */
BattleObject *spawn_front_panel_effect_object_spawnFrontPanelEffect(u32 effect_kind, BattleObject *object) {
    u32 spawn_param = dword_8107A60[effect_kind];
    spawn_param += call_object_getFlip_object_spawnFrontPanelEffect(object) << 8;

    u32 front_panel_x = call_object_getFrontDirection_object_spawnFrontPanelEffect(object) + object->PanelX;
    u32 panel_y = object->PanelY;

    call_object_getCoordinatesForPanels_result_object_spawnFrontPanelEffect panel =
        call_object_getCoordinatesForPanels_object_spawnFrontPanelEffect(front_panel_x, panel_y);

    return spawn_effect_object_0(panel.x, panel.y, FRONT_PANEL_EFFECT_Z, spawn_param);
}

/* sub_08107A30 entry: r0 = effect kind, r5 = battle object. r4 and r5 are kept
 * across the spawn. The flags are those of the spawn call's result. */
Next object_spawnFrontPanelEffect(void) {
    u32 saved_r4 = R4;
    BattleObject *object = G(BattleObject, R5);
    R0 = (u32)(uintptr_t)spawn_front_panel_effect_object_spawnFrontPanelEffect(R0, object);
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)object;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── ai_spawnFrontPanelCollisionRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_spawnFrontPanelCollisionRegion(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

typedef struct {
    u32 r2, r3, r5;
} call_object_spawnCollisionRegion_result_ai_spawnFrontPanelCollisionRegion;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_ai_spawnFrontPanelCollisionRegion
call_object_spawnCollisionRegion_ai_spawnFrontPanelCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                   BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_ai_spawnFrontPanelCollisionRegion){
        region.panel_y, region.element, (u32)(uintptr_t)region.template_object};
}

/* Fixed settings for the region this attack spawns */
#define FRONT_PANEL_REGION_PARAMS 0x405FF02
#define FRONT_PANEL_REGION_FLAGS  0x1001

/* Spawn the attack's collision region on the panel directly in front of the
 * attacking object, using the damage stored in the attack variables. */
void spawn_front_panel_region_ai_spawnFrontPanelCollisionRegion(BattleObject *object, AIAttackVars *attack_vars) {
    u32 front_x = call_object_getFrontDirection_ai_spawnFrontPanelCollisionRegion(object) + object->PanelX;
    u32 panel_y = object->PanelY;
    u32 init_flag = attack_vars->HitElementFlags;
    u32 damage = attack_vars->DamageAndExtraDamage;

    call_object_spawnCollisionRegion_ai_spawnFrontPanelCollisionRegion(
        front_x, panel_y, init_flag, 0, FRONT_PANEL_REGION_PARAMS, object, damage, FRONT_PANEL_REGION_FLAGS);
}

/* ai_spawnFrontPanelCollisionRegion(r5 = battle object, r7 = AI attack vars)
 * r4, r6 and r7 are returned unchanged, though the spawn call uses them for arguments. */
Next ai_spawnFrontPanelCollisionRegion(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_front_panel_region_ai_spawnFrontPanelCollisionRegion(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_isTargetWithinTwoPanelsAhead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_isTargetWithinTwoPanelsAhead(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* ai_isTargetWithinTwoPanelsAhead: 08107A88-08107AB2 THUMB, bn6f asm31.s:181934
 *
 * Returns 1 if the AI's target stands on one of the two panels directly in front
 * of this object (same row, one or two columns ahead), else 0.
 * r4 and r6 are preserved by the original and are not written here. */

TargetAheadResult check_target_two_panels_ahead(BattleObject *battleObj, AIAttackVars *aiVars) {
    TargetAheadResult res;
    u32 frontDir = call_object_getFrontDirection_ai_isTargetWithinTwoPanelsAhead(battleObj);
    BattleObject *targetObj = aiVars->TargetObjectPtr;
    u32 targetCol = targetObj->PanelX;
    u32 targetRow = targetObj->PanelY;
    u32 panelX = battleObj->PanelX;
    u32 panelY = battleObj->PanelY;
    u32 scanCol = panelX;
    u32 found = 0;

    res.targetRow = targetRow;
    res.panelY = panelY;

    /* Only panels in the same row can match. */
    if (targetRow == panelY) {
        scanCol = panelX + frontDir; /* first panel ahead */
        if (targetCol == scanCol) {
            found = 1;
        } else {
            scanCol = scanCol + frontDir; /* second panel ahead */
            if (targetCol == scanCol) {
                found = 1;
            }
        }
    }

    res.found = found;
    res.scanColumn = scanCol;
    return res;
}

/* ai_isTargetWithinTwoPanelsAhead(r5 = battle object, r7 = AI attack vars) -> r0 */
Next ai_isTargetWithinTwoPanelsAhead(void) {
    TargetAheadResult res = check_target_two_panels_ahead(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.found;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnPanelPattern ── */
/*
 * ai_attackSpawnPanelPattern: AI attack helper: spawns an attack hit on every panel of a fixed offset pattern
 * relative to the object's position, mirrored by facing direction.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08107AB2-08107B06 THUMB, bn6f asm31.s:183983). Contract: inputs r5 r7 lr; outputs r1 r2 r3 r4 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackSpawnPanelPattern_typed) */
static Next L_ai_attackSpawnPanelPattern(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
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
    /* 08107AB2: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 08107AB4: ldr r6, off_8107B20 // =PanelOffsetListsPointerTable */
    r6 = A_PanelOffsetListsPointerTable;
    /* 08107AB6: mov r0, #0x68 // (off_8019BE0 - 0x8019b78) */
    r0 = 0x68;
    /* 08107AB8: ldr r6, [r6,r0] */
    r6 = LD32(r6 + r0);
    /* 08107ABA: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x8107ABE | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x8107ABE, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8107ABE);
    }
    /* 08107ABE: mov r4, r0 */
    r4 = r0;
    /* 08107AC0: ldrb r1, [r5,#oBattleObject_PanelX] */
    r1 = LD8(r5 + oBattleObject_PanelX);
    /* 08107AC2: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 08107AC4: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
L_08107AC6:;
    /* 08107AC6: mov r2, #0 */
    r2 = 0;
    /* 08107AC8: ldrsb r2, [r6,r2] */
    r2 = LDS8(r6 + r2);
    /* 08107ACA: cmp r2, #0x7f */
    if (r2 == 0x7F) {
        goto L_08107B04;
    }
    /* 08107ACC: beq locret_8107B04 */
    /* 08107ACE: push {r0,r1,r4,r6} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r4);
        ST32(a + 12, r6);
    }
    /* 08107AD0: mul r2, r4 */
    r2 = r2 * r4;
    /* 08107AD2: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 08107AD4: mov r2, #1 */
    r2 = 1;
    /* 08107AD6: ldrsb r2, [r6,r2] */
    r2 = LDS8(r6 + r2);
    /* 08107AD8: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 08107ADA: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 08107ADC: bl object_isValidPanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x8107AE0 | 1u;
        CALL_LEAF(object_isValidPanel, 0x8107AE0);
        SYNC_CHECK(0x8107AE0, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x8107AE0);
    }
    /* 08107AE0: tst r0, r0 */
    nz = r0 & r0;
    /* 08107AE2: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 08107AE4: beq loc_8107AFE */
    if (COND_EQ) {
        goto L_08107AFE;
    }
    /* 08107AE6: ldrb r2, [r7,#oAIAttackVars_HitElementFlags] */
    r2 = LD8(r7 + oAIAttackVars_HitElementFlags);
    /* 08107AE8: mov r3, #0 */
    r3 = 0;
    /* 08107AEA: mov r4, #2 */
    r4 = 2;
    /* 08107AEC: ldrb r6, [r7,#oAIAttackVars_TimerOrCycles] */
    r6 = LD8(r7 + oAIAttackVars_TimerOrCycles);
    /* 08107AEE: lsl r6, r6, #8 */
    r6 = (r6 << 8);
    /* 08107AF0: orr r4, r6 */
    r4 = r4 | r6;
    /* 08107AF2: mov r6, #4 */
    r6 = 4;
    /* 08107AF4: lsl r6, r6, #0x10 */
    r6 = (r6 << 16);
    /* 08107AF6: orr r4, r6 */
    r4 = r4 | r6;
    /* 08107AF8: ldr r6, [r7,#oAIAttackVars_Damage] */
    r6 = LD32(r7 + oAIAttackVars_Damage);
    /* 08107AFA: bl ai_spawnPanelAttackHit_80D07A0 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5, R7) LR = (u32)0x8107AFE | 1u;
        CALL_LEAF(ai_spawnPanelAttackHit_80D07A0, 0x8107AFE);
        SYNC_CHECK(0x8107AFE, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8107AFE);
    }
L_08107AFE:;
    /* 08107AFE: pop {r0,r1,r4,r6} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r4 = LD32(a + 8);
        r6 = LD32(a + 12);
        SP = a + 16;
    }
    /* 08107B00: add r6, #2 */
    r6 = r6 + 2;
    /* 08107B02: b loc_8107AC6 */
    goto L_08107AC6;
L_08107B04:;
    /* 08107B04: pop {r4,r6,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, and LR is kept as GUEST_CALL keeps it
 */
static void ai_attackSpawnPanelPattern_typed(u32 battle_object, u32 a7) {
    R5 = battle_object;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_attackSpawnPanelPattern);
    LR = return_address;
}

/*
 * ai_attackSpawnPanelPattern(r5 = battle_object, r7 = a7) -> nothing. The other results its contract lists (r1
 * r2 r3 r4 r5 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ai_attackSpawnPanelPattern(void) {
    ai_attackSpawnPanelPattern_typed(R5, R7);
    return DONE;
}

/* ── ai_spawnObjectAtFrontPanel ── */
/* Spawn a type-3 battle object on the panel directly in front of `object`:
 * column = PanelX plus the facing direction (+1/-1), row = PanelY. */

FrontDirection front_direction_of(BattleObject *obj);
SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE spawn_and_init_type3(u32 init_arg0, u32 spawn_arg1,
                                                                            u32 spawn_arg2, u32 spawn_arg3,
                                                                            u32 spawn_arg4, BattleObject *preserved_a,
                                                                            u32 preserved_b);

enum {
    FRONT_OBJECT_SPAWN_HEIGHT = 16 << 16, /* fourth spawn argument, 16.0 in 16.16 fixed point */
    FRONT_OBJECT_SPAWN_PARAM = 0x1C       /* fifth spawn argument used by this attack step */
};

/* spawned is set from the last spawn_and_init_type3 call.
 * spawned_param is set from the last spawn_and_init_type3 call.
 * spawned_param_value is set from the last spawn_and_init_type3 call. */
SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE spawn_object_at_front_panel(u32 spawnParam, BattleObject *object,
                                                                                   AIAttackVars *attackVars,
                                                                                   u32 *spawned, u32 *spawned_param,
                                                                                   u32 *spawned_param_value) {
    u32 facing = front_direction_of(object).facing_multiplier;
    u32 column = facing + object->PanelX;
    u32 row = object->PanelY;
    u32 scratch = attackVars->ScratchVarWord;

    *spawned_param = row;
    *spawned_param_value = spawnParam;
    SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE init_result = spawn_and_init_type3(
        column, row, spawnParam, FRONT_OBJECT_SPAWN_HEIGHT, FRONT_OBJECT_SPAWN_PARAM, object, scratch);
    *spawned = init_result.spawned;
    return init_result;
}

/* ai_spawnObjectAtFrontPanel: r2, r5 (object), r7 (attack vars) in; spawns at the front panel. */
Next ai_spawnObjectAtFrontPanel(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE res =
        spawn_object_at_front_panel(R2, G(BattleObject, R5), G(AIAttackVars, R7), &R0, &R2, &R3);
    R1 = res.init_result;
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}
