/*
 * battle/enemies/gunner_ai.c
 * The AI of the virus Gunner.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_dispatchAIAttackByElement ── */

/* the handlers of off_8112DB0 (typed functions, called directly) */
ai_panel_result ai_attack_tick_ai_attackStepChooseFrontPanel(BattleObject *object, AIAttackVars *ai_vars, u32 in_r1,
                                                             u32 in_r5);
BeastOutAttackRegs init_beast_out_attack(BattleObject *actor, AIAttackVars *ai_vars, u32 kept_first);
void ai_attack_step_sub_8112E7C(u32 carriedValueA, u32 battleObject, u32 carriedValueB, AIAttackVars *attack,
                                u32 *calleeValue, u32 *damageExtra);
AttackTickResult_aiAttack_tickAnimAndExitState_8112EC4 ai_attack_tick_sub_8112EC4(BattleObject *obj,
                                                                                  AIAttackVars *attack_vars,
                                                                                  u32 prev_anim_status,
                                                                                  u32 prev_anim_attributes);

/* Selectors of off_8112DB0 (a byte offset; the ROM words, in order: 0x08112dc1, 0x08112e35, 0x08112e7d, 0x08112ec5). */
enum {
    RUN_AI_ATTACK_STEP_CHOOSE_FRONT_PANEL = 0,
    RUN_BATTLE_INIT_BEAST_OUT_ATTACK_8112E34 = 4,
    RUN_AI_ATTACK_ADVANCE_SEQUENCE_STEP_8112E7C = 8,
    RUN_AI_ATTACK_TICK_ANIM_AND_EXIT_STATE_8112EC4 = 12,
};

/* Looks up the routine for the attacker's attack step and runs it. The routine
 * returns its own results, which stay in the registers. */
static void dispatch_ai_attack_by_element(AIAttackVars *attackVars, BattleObject *object, u32 carriedValueA,
                                          u32 carriedValueB, u32 prev_anim_attributes, u32 *last_value) {
    u32 hitElement = attackVars->AttackStep;
    /* AI attack routine jump table, indexed by the attack step byte */
    *last_value =
        off_8112DB0[hitElement / sizeof(*off_8112DB0)]; /* the original enters the handler with this in the register */
    switch (hitElement) {
    case RUN_AI_ATTACK_STEP_CHOOSE_FRONT_PANEL: {
        ai_panel_result res =
            ai_attack_tick_ai_attackStepChooseFrontPanel(object, attackVars, *last_value, (uintptr_t)object);
        *last_value = res.step_value;
        break;
    }
    case RUN_BATTLE_INIT_BEAST_OUT_ATTACK_8112E34: {
        BeastOutAttackRegs out = init_beast_out_attack(object, attackVars, *last_value);
        *last_value = out.kept_first;
        break;
    }
    case RUN_AI_ATTACK_ADVANCE_SEQUENCE_STEP_8112E7C: {
        u32 damageExtra = 0;
        ai_attack_step_sub_8112E7C(carriedValueA, (uintptr_t)object, carriedValueB, attackVars, last_value,
                                   &damageExtra);
        break;
    }
    case RUN_AI_ATTACK_TICK_ANIM_AND_EXIT_STATE_8112EC4: {
        AttackTickResult_aiAttack_tickAnimAndExitState_8112EC4 out =
            ai_attack_tick_sub_8112EC4(object, attackVars, *last_value, prev_anim_attributes);
        *last_value = out.exit_state.ai_or_collision_data;
        break;
    }
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b510) */
        break;
    }
}

/* battle_dispatchAIAttackByElement(r7 = attack vars) -> routine's registers.
 * Returns to the caller like the original's pop {pc}. */
Next battle_dispatchAIAttackByElement(void) {
    /* register form: the routine call overwrites LR; restore the caller's return address that the original pops */
    u32 returnAddr = LR;
    dispatch_ai_attack_by_element(G(AIAttackVars, R7), G(BattleObject, R5), R4, R6, R3, &R1);
    LR = returnAddr;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepChooseFrontPanel ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);
SpawnPanelObjectResult spawn_panel_object_sub_80E3CF2(u32 panel_x, u32 panel_y, u32 extra_vars, u32 spawn_z,
                                                      u32 spawn_params, BattleObject *source, u32 extra_word,
                                                      BattleObject *related);

enum { FRONT_ATTACK_WIND_UP_ANIM = 1, FRONT_ATTACK_SPAWN_Z = 12 << 16, FRONT_ATTACK_NEXT_STEP = 4 };

/* First step of an attack on the panels in front: wind up, then put an object on the first panel
 * ahead that passes the filter of the attacker's alliance, and go to the next step. The two other
 * values are handed back as long as it winds up. */
ai_panel_result ai_attack_tick_ai_attackStepChooseFrontPanel(BattleObject *object, AIAttackVars *ai_vars,
                                                             u32 step_value, u32 object_address) {
    if (ai_vars->StepInitialized == false) {
        ai_vars->StepInitialized = true;
        ai_vars->PanelChooseObject = NULL;
        ai_vars->StepTimer = ai_vars->AttackBoost2;
        object->CurAnim = FRONT_ATTACK_WIND_UP_ANIM;
    }
    s32 frames_left = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = frames_left;
    if (frames_left > 0) {
        return (ai_panel_result){step_value, object_address};
    }

    PanelParamPair flags = get_alliance_dependent_panel_param_args((const u32 *)(uintptr_t)A_byte_8112E24, object);
    PanelSearch_object_getFirstPanelInDirectionFiltered target = find_first_panel_in_direction(
        object->PanelX, object->PanelY, flags.param, flags.args, front_direction_of(object).facing_multiplier);
    /* the new object gets the addresses of the attack's target panel and of the attacker's link */
    SpawnPanelObjectResult spawn = spawn_panel_object_sub_80E3CF2(
        target.panelX, target.panelY, ai_vars->ScratchVarWord, FRONT_ATTACK_SPAWN_Z, ai_vars->AttackBoost2, object,
        (uintptr_t)&ai_vars->TargetPanelX, (BattleObject *)&object->RelatedObject1Ptr);

    ai_vars->PanelChooseCallback = spawn.object_address;
    ai_vars->StepAndInitFlag = FRONT_ATTACK_NEXT_STEP;
    return (ai_panel_result){spawn.panel_x_or_flags, spawn.source};
}

/* ai_attackStepChooseFrontPanel(r5 = BattleObject, r7 = AIAttackVars) -> r1, r5 */
Next ai_attackStepChooseFrontPanel(void) {
    ai_panel_result res =
        ai_attack_tick_ai_attackStepChooseFrontPanel(G(BattleObject, R5), G(AIAttackVars, R7), R1, R5);
    R1 = res.step_value;
    R5 = res.object_address;
    RETURN_TO_CALLER();
}

/* ── battle_initBeastOutAttack_8112E34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);
/* generated wrapper: battle_spawnOwnedObject54 calls its typed function spawn_owned_object54 directly (C values, no guest registers) */
static inline BattleObject *call_battle_spawnOwnedObject54_battle_initBeastOutAttack_8112E34(u32 arg0, u32 arg1,
                                                                                             u32 arg2, u32 arg3,
                                                                                             u32 arg4,
                                                                                             BattleObject *owner) {
    return spawn_owned_object54(arg0, arg1, arg2, arg3, arg4, owner).object;
}

void set_object_extra_flag14(BattleObject *object);
/* generated wrapper: battle_SetObjectExtraFlag14_80C4086 calls its typed function set_object_extra_flag14 directly (C values, no guest registers) */
static inline void call_battle_SetObjectExtraFlag14_80C4086(BattleObject *object) {
    set_object_extra_flag14(object);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_initBeastOutAttack_8112E34(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline void call_object_setCounterTime_battle_initBeastOutAttack_8112E34(u32 value, BattleObject *obj) {
    set_counter_time(value, obj, 0);
}

/* Spawn parameter loaded from the literal pool at dword_8113074 (bn6f). */
#define BEAST_OUT_SPAWN_PARAM    0x12810
#define BEAST_OUT_COUNTER_FRAMES 0x1E

enum { BEAST_TIMER_FRAMES_PER_SUB_STEP = 10 };

/* Values the function hands back: two that it passes through unchanged, and the actor. */

/* Starts the beast-out attack when the actor's related object 1 pointer holds 1.
 * If the pointer is zero, the attack step is set back to the intro instead.
 * Any other value leaves the attack state unchanged. */
BeastOutAttackRegs init_beast_out_attack(BattleObject *actor, AIAttackVars *ai_vars, u32 kept_first) {
    BeastOutAttackRegs out = {kept_first, (uintptr_t)actor};
    BattleObject *related = actor->RelatedObject1Ptr;

    if (related == 1) {
        /* Switch the actor to the beast-out animation and clear the panel callback. */
        actor->CurAnim = CUR_ANIM_SETTLE;
        ai_vars->PanelChooseCallback = 0;

        /* Spawn the beast object and remember it for later steps. */
        BattleObject *beast =
            call_battle_spawnOwnedObject54_battle_initBeastOutAttack_8112E34(0, 0, 0, 0, BEAST_OUT_SPAWN_PARAM, actor);
        ai_vars->ScratchVarWord = (uintptr_t)beast;
        call_battle_SetObjectExtraFlag14_80C4086(beast);

        /* The beast's timer is staggered by the attack's sub-step index. */
        u8 sub_step = ai_vars->SubStepIndex;
        beast->Timer = sub_step * BEAST_TIMER_FRAMES_PER_SUB_STEP;

        /* Record the facing direction and start the counter. */
        u32 front = call_object_getFrontDirection_battle_initBeastOutAttack_8112E34(actor);
        ai_vars->AiAttackParamWord = front;

        call_object_setCounterTime_battle_initBeastOutAttack_8112E34(BEAST_OUT_COUNTER_FRAMES, actor);
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    } else if (related == NULL) {
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }

    return out;
}

/* battle_initBeastOutAttack_8112E34: r5 = actor, r7 = AI attack vars. */
Next battle_initBeastOutAttack_8112E34(void) {
    BeastOutAttackRegs out = init_beast_out_attack(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = out.kept_first;
    R5 = out.actor;
    RETURN_TO_CALLER();
}

/* ── aiAttack_advanceSequenceStep_8112E7C ── */
AiDealDamageRegs ai_deal_queued_attack_damage(u32 keep_a, u32 object_ref, u32 keep_b, AIAttackVars *vars);
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);

AttackTargetPanelCheck check_attack_target_panel(AIAttackVars *attackVars, BattleObject *object, const u32 *paramTable);
typedef struct {
    u32 targetValid;
    u32 leftover;
    u32 battleObject;
} call_ai_checkAttackTargetPanelState_result;
/* generated wrapper: ai_checkAttackTargetPanelState calls its typed function check_attack_target_panel directly (C values, no guest registers) */
static inline call_ai_checkAttackTargetPanelState_result call_ai_checkAttackTargetPanelState(u32 object,
                                                                                             AIAttackVars *attackVars) {
    AttackTargetPanelCheck result =
        check_attack_target_panel(attackVars, G(BattleObject, object), G(u32, A_byte_8112F24));
    return (call_ai_checkAttackTargetPanelState_result){result.passed, result.targetX, object};
}

/* Runs one tick of the multi-step AI attack. attack is the AI attack vars block and
 * battleObject is the attacker handed to the callees; the two carried values are handed
 * through to the damage routine. calleeValue holds what the last routine called leaves
 * behind for the caller. damageExtra is written only on the tick that deals the damage
 * (that tick calls nothing else). */
void ai_attack_step_sub_8112E7C(u32 carriedValueA, u32 battleObject, u32 carriedValueB, AIAttackVars *attack,
                                u32 *calleeValue, u32 *damageExtra) {
    /* First tick of the step: deal the queued damage and start the step timer. */
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = 1;
        AiDealDamageRegs dealt = ai_deal_queued_attack_damage(carriedValueA, battleObject, carriedValueB, attack);
        *calleeValue = dealt.object;
        *damageExtra = dealt.extra;
        attack->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
    }

    /* Count down the step timer; keep waiting while it is still positive. */
    s32 stepTimer = attack->StepTimer - 1;
    attack->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return;
    }

    /* Step finished: count down the remaining sub-steps. */
    u32 subStep = attack->SubStepIndex - 1;
    attack->SubStepIndex = subStep;

    /* Last sub-step: reset the object timer and set the attack step. */
    if (subStep == 0) {
        /* The object pointer is a full word starting at the scratch field. */
        BattleObject *timedObject = *(BattleObject **)&attack->ScratchVar;
        *calleeValue = set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(timedObject, *calleeValue);
        /* Halfword store: also clears the step-initialized flag byte. */
        *(u16 *)&attack->AttackStep = AI_ATTACK_STEP_INTRO;
        return;
    }

    /* Otherwise check the target panel. If it is not valid, mirror the attack
     * parameter and check again. */
    attack->StepInitialized = 0;
    call_ai_checkAttackTargetPanelState_result check = call_ai_checkAttackTargetPanelState(battleObject, attack);
    *calleeValue = check.leftover;
    battleObject = check.battleObject;
    if (check.targetValid != 0) {
        return;
    }

    /* The parameter is negated as a full word. */
    u32 attackParam = *(u32 *)&attack->AiAttackParam;
    *(u32 *)&attack->AiAttackParam = 0u - attackParam;
    check = call_ai_checkAttackTargetPanelState(battleObject, attack);
    *calleeValue = check.leftover;
}

/* aiAttack_advanceSequenceStep_8112E7C: r5 and r7 in (r4 and r6 handed through to the damage
 * routine and kept), sequence advanced in memory; r1 and r3 are the callees' leftovers. */
Next aiAttack_advanceSequenceStep_8112E7C(void) {
    u32 carriedValueA = R4, carriedValueB = R6;
    u32 calleeValue = R1;
    ai_attack_step_sub_8112E7C(carriedValueA, R5, carriedValueB, G(AIAttackVars, R7), &calleeValue, &R3);
    R1 = calleeValue;
    R4 = carriedValueA;
    R6 = carriedValueB;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickAnimAndExitState_8112EC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Animation frame parameters of an object's current sprite frame. */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 frame_flags;
    u32 sprite_data;
} call_sprite_getFrameParameters_result_sub_8112EC4;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_sub_8112EC4 call_sprite_getFrameParameters_sub_8112EC4(
    ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result_sub_8112EC4){result.attr_flags, (u32)(uintptr_t)result.sprite};
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Frame flag: the animation ends once its frame parameters have this bit set. */
#define FRAME_FLAG_ANIM_STOP 0x80

/* Result of one attack-AI tick. */

/* Advance the attack state for one object.
 * obj:                the battle object
 * attack_vars:        the object's AI attack variables
 * prev_anim_status/
 * prev_anim_attributes: returned unchanged on paths that do not write them */
AttackTickResult_aiAttack_tickAnimAndExitState_8112EC4 ai_attack_tick_sub_8112EC4(BattleObject *obj,
                                                                                  AIAttackVars *attack_vars,
                                                                                  u32 prev_anim_status,
                                                                                  u32 prev_anim_attributes) {
    u32 anim_status = prev_anim_status;
    u32 anim_attributes = prev_anim_attributes;

    /* First tick of the attack: mark it started, switch the animation,
     * and load the step timer from the attack's duration. */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = 1;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        attack_vars->StepTimer = attack_vars->AttackDuration;
    }

    /* While an animation is playing, stop it once its frame parameters
     * have the stop flag set. */
    if (obj->CurAnim != 0) {
        call_sprite_getFrameParameters_result_sub_8112EC4 frame =
            call_sprite_getFrameParameters_sub_8112EC4((ObjectHeader *)obj);
        anim_status = FRAME_FLAG_ANIM_STOP;
        anim_attributes = frame.sprite_data;
        if (frame.frame_flags & FRAME_FLAG_ANIM_STOP) {
            obj->CurAnim = 0;
        }
    }

    AttackTickResult_aiAttack_tickAnimAndExitState_8112EC4 out = {{anim_status}, anim_attributes};

    /* Count the step timer down. Leave the attack state when it reaches zero
     * or below (signed comparison). */
    s32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining <= 0) {
        out.exit_state = exit_attack_state_object_exitAttackState(obj);
        /* Either the attributes survive the exit, or the AI data pointer replaces them. */
        out.anim_attributes = (out.anim_attributes & out.exit_state.keep_mask) | out.exit_state.ai_data;
    }
    return out;
}

/* aiAttack_tickAnimAndExitState_8112EC4: one tick of the attack AI for the object in R5,
 * with the attack variables in R7; returns R1 and R3. */
Next aiAttack_tickAnimAndExitState_8112EC4(void) {
    AttackTickResult_aiAttack_tickAnimAndExitState_8112EC4 out =
        ai_attack_tick_sub_8112EC4(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = out.exit_state.ai_or_collision_data;
    RETURN_TO_CALLER();
}

/* ── ai_checkAttackTargetPanelState ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* ai_checkAttackTargetPanelState: 08112EFA-08112F34 THUMB, bn6f asm32.s:10743
 *
 * Sums the AI attack offset into the target panel X, looks up the panel
 * parameters for the current alliance, and if the target panel passes the
 * check, stores the new target panel X and Y in the attack vars. */
AttackTargetPanelCheck check_attack_target_panel(AIAttackVars *attackVars, BattleObject *object,
                                                 const u32 *paramTable) {
    /* The attack offset is a 32-bit value: the u16 at AiAttackParam
     * and the u16 after it. */
    u32 offsetHigh = attackVars->Unk_36;
    u32 targetX = attackVars->TargetPanelX + (attackVars->AiAttackParam | (offsetHigh << 16));
    u32 targetY = attackVars->TargetPanelY;

    PanelParamPair params = get_alliance_dependent_panel_param_args(paramTable, object);

    PanelCheckResult_object_checkPanelParameters check = check_panel_flags(targetX, targetY, params.param, params.args);

    /* Only commit the new target panel if the check passed. */
    if (check.result != 0) {
        attackVars->TargetPanelX = targetX;
        attackVars->TargetPanelY = targetY;
    }
    return (AttackTargetPanelCheck){check.result, targetX};
}

/* Entry point: battle object and attack vars pointer in; check result and
 * new target X out */
Next ai_checkAttackTargetPanelState(void) {
    AttackTargetPanelCheck check =
        check_attack_target_panel(G(AIAttackVars, R7), G(BattleObject, R5), G(u32, A_byte_8112F24));
    R0 = check.passed;
    R1 = check.targetX;
    RETURN_TO_CALLER();
}

/* ── ai_DealQueuedAttackDamage_8112F34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnTypeD3Result spawn_typeD3_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 spawnParams,
                                      BattleObject *sourceObj, u32 damage);
typedef struct {
    u32 object;
    u32 status;
    u32 extra;
    u32 flags;
} call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result;
/* generated wrapper: battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84 calls its typed function spawn_typeD3_object directly (C values, no guest registers) */
static inline call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result
call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84(u32 panelX, u32 panelY, u32 element, u32 z,
                                                               u32 spawnParams, u32 sourceObj, u32 damage) {
    SpawnTypeD3Result result =
        spawn_typeD3_object(panelX, panelY, element, z, spawnParams, G(BattleObject, sourceObj), damage);
    return (call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result){result.panelX, result.panelY,
                                                                                   result.r3, result.sourceObj};
}

/* Base key of the damage object's spawn; the attack step is added to it. */
enum { DAMAGE_SPAWN_KEY_BASE = 0xA00 };

/* Results written back to the guest registers. keep_a and keep_b are the
 * values the caller passed in; they come back unchanged (the original pops them). */

/* Spawn the queued attack's damage object on the attacker's target panel.
 * The spawn key is the base plus the attack step index; the damage value is
 * the 32-bit word formed by the Damage and ExtraDamage halfwords. */
AiDealDamageRegs ai_deal_queued_attack_damage(u32 keep_a, u32 object_ref, u32 keep_b, AIAttackVars *vars) {
    u32 panel_x = vars->TargetPanelX;
    u32 panel_y = vars->TargetPanelY;
    u32 step = vars->AttackStepIndex;
    u32 damage = vars->Damage | (vars->ExtraDamage << 16);
    u32 spawn_key = DAMAGE_SPAWN_KEY_BASE + step;

    call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result res =
        call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84(panel_x, panel_y, 0, 0, spawn_key, object_ref,
                                                                       damage);

    AiDealDamageRegs out = {res.object, res.status, res.extra, keep_a, res.flags, keep_b};
    return out;
}

/* ai_DealQueuedAttackDamage_8112F34: thin adapter. */
Next ai_DealQueuedAttackDamage_8112F34(void) {
    AiDealDamageRegs out = ai_deal_queued_attack_damage(R4, R5, R6, G(AIAttackVars, R7));
    R1 = out.object, R2 = out.status, R3 = out.extra, R4 = out.keep_a, R5 = out.flags, R6 = out.keep_b;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_8112F4E ── */
/* Routine table indexed by attack step. The index is a byte offset, not a
 * scaled entry number. Entries carry the Thumb bit (+1), which the
 * code-address call handles. */

/* the handlers of off_8112F60 (typed functions, called directly) */
PanelAttackResult ai_step_panel_attack(u32 entry_value, BattleObject *obj, AIAttackVars *attackVars, u32 kept_first,
                                       u32 kept_second);
u32 do_ai_special_attack(BattleObject *attacker, AIAttackVars *ai_vars, u32 other_value);
AiDealDamageRegs repeat_queued_attack_tick(u32 object, u32 extra, u32 keep_a, u32 object_ref, u32 keep_b,
                                           AIAttackVars *attackVars);
u32 step_attack_state_ai_8113038(BattleObject *object, AIAttackVars *attack, u32 carried);

/* Selectors of off_8112F60 (a byte offset; the ROM words, in order: 0x08112f71, 0x08112fbb, 0x08113003, 0x08113039). */
enum {
    RUN_AI_STEP_PANEL_ATTACK = 0,
    RUN_AI_ATTACK_STATE_SETUP_SPECIAL_8112FBA = 4,
    RUN_AI_REPEAT_QUEUED_ATTACK_TICK = 8,
    RUN_AI_8113038 = 12,
};

/* Looks up the handler for this attack's attack step and runs it. */
void dispatch_attack_by_attack_step(AIAttackVars *attack_vars, BattleObject *object, u32 kept_first, u32 kept_second,
                                    u32 extra, u32 *last_value) {
    u32 hit_element = attack_vars->AttackStep;
    /* Attack step handler table in ROM (byte-offset index) */
    *last_value =
        off_8112F60[hit_element / sizeof(*off_8112F60)]; /* the original enters the handler with this in the register */
    switch (hit_element) {
    case RUN_AI_STEP_PANEL_ATTACK: {
        PanelAttackResult res = ai_step_panel_attack(*last_value, object, attack_vars, kept_first, kept_second);
        *last_value = res.last_value;
        break;
    }
    case RUN_AI_ATTACK_STATE_SETUP_SPECIAL_8112FBA:
        *last_value = do_ai_special_attack(object, attack_vars, *last_value);
        break;
    case RUN_AI_REPEAT_QUEUED_ATTACK_TICK: {
        AiDealDamageRegs out =
            repeat_queued_attack_tick(*last_value, extra, kept_first, (uintptr_t)object, kept_second, attack_vars);
        *last_value = out.object;
        break;
    }
    case RUN_AI_8113038:
        *last_value = step_attack_state_ai_8113038(object, attack_vars, *last_value);
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b510) */
        break;
    }
}

/* aiAttack_dispatchHitElementHandler_8112F4E: input is the attack vars pointer.
 * The handler's own outputs are left in place by the call.
 * The return address is restored so the return goes back to the original caller. */
Next aiAttack_dispatchHitElementHandler_8112F4E(void) {
    u32 return_addr = LR;
    dispatch_attack_by_attack_step(G(AIAttackVars, R7), G(BattleObject, R5), R4, R6, R3, &R1);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_stepPanelAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 attr_flags;
    u32 value;
} call_sprite_getFrameParameters_result_ai_stepPanelAttack;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_ai_stepPanelAttack
call_sprite_getFrameParameters_ai_stepPanelAttack(ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result_ai_stepPanelAttack){result.attr_flags, (u32)(uintptr_t)result.sprite};
}

SpawnPanelObjectResult spawn_panel_object_sub_80E3CF2(u32 panel_x, u32 panel_y, u32 extra_vars, u32 spawn_z,
                                                      u32 spawn_params, BattleObject *source, u32 extra_word,
                                                      BattleObject *related);

enum {
    FRAME_ATTR_ATTACK_TRIGGER = 0x80, /* animation frame on which the attack is spawned */
    ATTACK_SPAWN_Z = 0xC << 16,       /* spawn height of the panel attack */
    ATTACK_SPAWN_PARAM_FLAG = 0x100   /* set on top of the attack boost in the spawn parameters */
};

/* AI step for a panel attack: the first call marks the step initialized and
 * starts animation 1; later calls wait for the trigger frame of the animation,
 * then spawn the panel attack and store its object as the panel-choose
 * callback. */
PanelAttackResult ai_step_panel_attack(u32 last_value, BattleObject *obj, AIAttackVars *attackVars, u32 first_value,
                                       u32 second_value) {
    PanelAttackResult out;
    out.last_value = last_value;
    out.object_address = (uintptr_t)obj;
    out.kept_first = first_value;
    out.kept_second = second_value;
    out.kept_third = (uintptr_t)attackVars;

    if (attackVars->StepInitialized == 0) {
        /* First step: mark initialized, clear callback, start animation 1 */
        attackVars->StepInitialized = 1;
        attackVars->PanelChooseCallback = 0;
        obj->CurAnim = 1;
        return out;
    }

    call_sprite_getFrameParameters_result_ai_stepPanelAttack frame =
        call_sprite_getFrameParameters_ai_stepPanelAttack((ObjectHeader *)obj);
    out.last_value = FRAME_ATTR_ATTACK_TRIGGER;
    if ((frame.attr_flags & FRAME_ATTR_ATTACK_TRIGGER) == 0) {
        return out;
    }

    /* Animation reached its trigger frame: spawn the attack on the object's panel */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 extraVars = attackVars->ScratchVarWord;
    u32 spawnParams = attackVars->AttackBoost2 | ATTACK_SPAWN_PARAM_FLAG;

    SpawnPanelObjectResult spawned =
        spawn_panel_object_sub_80E3CF2(panelX, panelY, extraVars, ATTACK_SPAWN_Z, spawnParams, obj,
                                       (uintptr_t)&attackVars->TargetPanelX, (BattleObject *)&obj->RelatedObject1Ptr);

    attackVars->PanelChooseCallback = spawned.object_address;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    out.last_value = spawned.panel_x_or_flags;
    out.object_address = spawned.source;
    return out;
}

Next ai_stepPanelAttack(void) {
    u32 object = R5;
    PanelAttackResult res = ai_step_panel_attack(R1, G(BattleObject, R5), G(AIAttackVars, R7), R4, R6);
    R1 = res.last_value;
    R5 = object;
    R4 = res.kept_first;
    R6 = res.kept_second;
    R7 = res.kept_third;
    RETURN_TO_CALLER();
}

/* ── ai_attackState_SetupSpecial_8112FBA ── */
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);
void set_object_extra_flag14(BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    SPECIAL_SPAWN_PAYLOAD = 0x12810,    /* fifth parameter of the spawned helper object */
    SPAWNED_TIMER_FRAMES_PER_STEP = 10, /* spawned object's timer per attack sub-step index */
    SPECIAL_COUNTER_FRAMES = 30         /* counter time given to the attacker */
};

/* "Special" attack setup of an AI attacker, selected by the value held in its RelatedObject1Ptr:
 *   1: set the attacker's animation, spawn the helper object and set its extra flag and timer,
 *      remember the attacker's front direction, open the counter window and go to the next step.
 *   0: go to the intro step.
 *   anything else: do nothing.
 * Returns what set_counter_time reports (actor type or effect mask) after a setup,
 * else other_value unchanged. */
u32 do_ai_special_attack(BattleObject *attacker, AIAttackVars *ai_vars, u32 other_value) {
    u32 setup_selector = (uintptr_t)attacker->RelatedObject1Ptr;

    if (setup_selector == 1) {
        attacker->CurAnim = CUR_ANIM_SETTLE;
        ai_vars->PanelChooseCallback = 0;

        SpawnOwnedResult spawned = spawn_owned_object54(0, 0, 0, 0, SPECIAL_SPAWN_PAYLOAD, attacker);
        ai_vars->ScratchVarWord = (uintptr_t)spawned.object;

        set_object_extra_flag14(spawned.object);
        spawned.object->Timer = ai_vars->SubStepIndex * SPAWNED_TIMER_FRAMES_PER_STEP;

        ai_vars->AiAttackParamWord = front_direction_of(attacker).facing_multiplier;

        /* the collision address reported back is not used, so there is no previous one to keep */
        CounterResult counter = set_counter_time(SPECIAL_COUNTER_FRAMES, attacker, 0);
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return counter.actor_type_or_mask;
    }

    if (setup_selector == 0) {
        ai_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }

    return other_value;
}

Next ai_attackState_SetupSpecial_8112FBA(void) {
    R1 = do_ai_special_attack(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_repeatQueuedAttackTick ── */
AiDealDamageRegs ai_deal_queued_attack_damage(u32 keep_a, u32 object_ref, u32 keep_b, AIAttackVars *vars);
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);

/* Repeat the queued attack: deal its damage, wait, and repeat until no attacks are left.
 * The values passed in are handed back unless a callee replaces them. */
AiDealDamageRegs repeat_queued_attack_tick(u32 object, u32 extra, u32 keep_a, u32 object_ref, u32 keep_b,
                                           AIAttackVars *attackVars) {
    AiDealDamageRegs result = {
        .object = object,
        .extra = extra,
        .keep_a = keep_a,
        .flags = object_ref,
        .keep_b = keep_b,
    };

    /* Deal damage once at the start of each ten-tick interval. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = 1;
        result = ai_deal_queued_attack_damage(keep_a, object_ref, keep_b, attackVars);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
    }

    s32 ticksLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = ticksLeft;
    if (ticksLeft > 0) {
        return result;
    }

    u32 attacksLeft = attackVars->SubStepIndex - 1;
    attackVars->SubStepIndex = attacksLeft;
    if (attacksLeft != 0) {
        /* Allow the next attack to deal damage on the next tick. */
        attackVars->StepInitialized = 0;
        return result;
    }

    /* Finish the sequence and reset the saved object's timer. */
    result.object =
        set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(attackVars->ScratchObject, result.object);
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    return result;
}

Next ai_repeatQueuedAttackTick(void) {
    u32 keep_a = R4, object_ref = R5, keep_b = R6;
    AiDealDamageRegs out = repeat_queued_attack_tick(R1, R3, keep_a, object_ref, keep_b, G(AIAttackVars, R7));
    R1 = out.object, R3 = out.extra;
    R4 = keep_a, R5 = object_ref, R6 = keep_b;
    RETURN_TO_CALLER();
}

/* ── ai_8113038 ── */
#define ANIM_END_MARKER 0x80 /* frame-parameter bit marking the end of an animation */

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Advance a battle object's attack state by one frame (its AIAttackVars at `attack`).
 * The first frame marks the attack started, switches the object to animation 3
 * and loads the duration from Unk_18 into the countdown at Unk_10.  Each frame,
 * a running animation is stopped once its frame parameters report the end
 * marker, and when the countdown expires the object leaves the attack state.
 * Returns the value the caller reads back: the end-marker mask once the
 * animation check has run, otherwise the carried-in value or whatever the
 * exit call left behind. */
u32 step_attack_state_ai_8113038(BattleObject *object, AIAttackVars *attack, u32 carried) {
    u32 result = carried; /* what the caller reads back unless a step below sets it */

    if (attack->StepInitialized == 0) {
        /* first frame of the attack */
        attack->StepInitialized = 1;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
        attack->StepTimer = attack->AttackDuration;
    }

    if (object->CurAnim != 0) {
        result = ANIM_END_MARKER; /* the test mask the caller reads back */
        if (read_sprite_frame_params((ObjectHeader *)object).attr_flags & ANIM_END_MARKER) {
            object->CurAnim = 0; /* animation finished: stop it */
        }
    }

    u32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if ((s32)frames_left <= 0) {
        result = exit_attack_state_object_exitAttackState(object)
                     .ai_or_collision_data; /* countdown expired: leave the attack state */
    }
    return result;
}

/* ai_8113038(r5 = battle object, r7 = its AI attack vars) -> r1 */
Next ai_8113038(void) {
    R1 = step_attack_state_ai_8113038(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedAndRunAI_81130E4 ── */
void clear_related_object1(BattleObject *battle_object_addr);
AiInitResult battleObject_initAndRunAI(BattleObject *obj, u32 aiData, u32 attackVars, u32 collisionData);

enum {
    AI_STEP_GATE_FLAG = 0x800 /* object flag bit the AI step tests; it is also left as a result */
};

/* Clear the battle object's first related-object pointer, then initialise it if needed and run its AI. */
static AiInitResult clear_related_object_and_run_ai(BattleObject *obj, u32 ai_data, u32 attack_vars,
                                                    u32 collision_data) {
    clear_related_object1(obj);
    return battleObject_initAndRunAI(obj, ai_data, attack_vars, collision_data);
}

/* battleObject_clearRelatedAndRunAI_81130E4: the adapter writes the flag mask and the object pointer that the
 * AI step leaves; the other outputs are left as the callees leave them. */
Next battleObject_clearRelatedAndRunAI_81130E4(void) {
    AiInitResult res = clear_related_object_and_run_ai(G(BattleObject, R5), R4, R7, R8);
    R1 = AI_STEP_GATE_FLAG;
    R5 = (u32)(uintptr_t)res.objectAddr;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedAndDispatchState_81130F0 ── */
void clear_related_object1(BattleObject *battle_object_addr);
void dispatch_move_phase(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data);

/* Per-frame tick of a battle object: clear its first related-object pointer, then run
 * the handler for its current state. The AI values are handed on to that handler. */
void dispatch_battle_object_state(u32 ai_vars, BattleObject *battle_object, u32 ai_data, u32 dispatch_arg) {
    clear_related_object1(battle_object);
    dispatch_move_phase(battle_object, ai_vars, ai_data, dispatch_arg);
}

/* battleObject_clearRelatedAndDispatchState_81130F0: thin adapter. Inputs r4 r5 r7 r8 (r10 passes through to the callees). */
Next battleObject_clearRelatedAndDispatchState_81130F0(void) {
    u32 saved_r5 = R5;
    dispatch_battle_object_state(R4, G(BattleObject, R5), R7, R8);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedAndCommitState_81130FC ── */
PendingCommitResult commit_pending_state(u32 ai_data, BattleObject *object, u32 ai_state, u32 collision_data,
                                         bool overflow);
void clear_related_object1(BattleObject *battle_object);

/* Object flag that commit_pending_state waits on; the adapter reports it with the commit result. */
enum { COMMIT_WAIT_OBJECT_FLAG = 0x10000 };

/* Clear the object's related-object pointer, then commit its pending object state.
 * Returns the result of the commit. */
static PendingCommitResult update_and_commit_object_state(u32 ai_data, BattleObject *object, u32 commit_state,
                                                          u32 commit_action, bool overflow) {
    clear_related_object1(object);
    return commit_pending_state(ai_data, object, commit_state, commit_action, overflow);
}

/* battleObject_clearRelatedAndCommitState_81130FC(r4, r5, r7, r8) -> registers and flags of battle_objectStatePendingCommit */
Next battleObject_clearRelatedAndCommitState_81130FC(void) {
    PendingCommitResult result = update_and_commit_object_state(R4, G(BattleObject, R5), R7, R8, OVERFLOW_FLAG());
    R1 = COMMIT_WAIT_OBJECT_FLAG;
    u32 overflow_operand = (u32)result.overflow << 30;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedAndTickHover_8113108 ── */
void clear_related_object1(BattleObject *battle_object);
HoverBobResult hover_bob_update(BattleObject *object, u32 r7, u32 r8);

/* Per-frame update of a hovering battle object: drop its related object pointer,
 * then apply the shared hover-bob motion. */
static HoverBobResult update_hovering_object(BattleObject *obj, u32 attack_vars, u32 collision_data) {
    clear_related_object1(obj);
    return hover_bob_update(obj, attack_vars, collision_data);
}

/* battleObject_clearRelatedAndTickHover_8113108(r4, r5 = battle object, r7, r8) */
Next battleObject_clearRelatedAndTickHover_8113108(void) {
    u32 saved_r4 = R4;
    HoverBobResult result = update_hovering_object(G(BattleObject, R5), R7, R8);
    R1 = result.collision_flags;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_clearRelatedObject1Ptr_8113114 ── */
/* Clears the related-object-1 pointer of a battle object. The original reads the
 * AI data version bit and branches, but both branches go to the same store, so
 * the bit does not change the result. */
void clear_related_object1(BattleObject *battle_object) {
    battle_object->RelatedObject1Ptr = NULL;
}

/* battleObject_clearRelatedObject1Ptr_8113114(r4 = AI data, r5 = battle object) -> no outputs */
Next battleObject_clearRelatedObject1Ptr_8113114(void) {
    clear_related_object1(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_object_dispatchAIState_8113124 ── */
LowHpChipResult try_use_chip_when_low_hp(BattleObject *object, Struct2035280 *object_state, AIAttackVars *attack_vars,
                                         u32 *selection_flag);
u32 object_read_flags(BattleObject *object_addr);
void pack_obj_state_bit_to_attr_code(AIData *obj, AIState *out_addr);
u32 init_attack_from_preset(BattleObject *obj, AIData *ai, AIAttackVars *attack_vars);
u32 init_sweep_attack_params(AIData *ai_data, AIAttackVars *attack_vars, BattleObject *object);

enum {
    /* object flags that suppress AI script dispatch */
    AI_DISPATCH_BLOCK_FLAGS = 0xA000,

    /* ScriptId values: byte offsets into the handler table */
    AI_SCRIPT_SET_ATTR_CODE = 0,
    AI_SCRIPT_ATTACK_FROM_PRESET = 4,
    AI_SCRIPT_SWEEP_ATTACK = 8,

    /* the attribute code handler leaves this as the dispatch result */
    ATTR_CODE_DISPATCH_RESULT = 1
};

/* Let a low-HP object use its chip; otherwise, unless its flags block it, run the current AI script.
  * Returns the value that the chip check or the script left last. */
u32 dispatch_object_ai(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    u32 selection_flag;
    LowHpChipResult chip = try_use_chip_when_low_hp(object, (Struct2035280 *)object, attack_vars, &selection_flag);
    if (chip.used) {
        return chip.aux1;
    }

    if (object_read_flags(object) & AI_DISPATCH_BLOCK_FLAGS) {
        return AI_DISPATCH_BLOCK_FLAGS;
    }

    u32 script_id = ai_state->ScriptId;

    switch (script_id) {
    case AI_SCRIPT_SET_ATTR_CODE:
        pack_obj_state_bit_to_attr_code(ai_data, ai_state);
        return ATTR_CODE_DISPATCH_RESULT;
    case AI_SCRIPT_ATTACK_FROM_PRESET:
        return init_attack_from_preset(object, ai_data, attack_vars);
    case AI_SCRIPT_SWEEP_ATTACK:
        return init_sweep_attack_params(ai_data, attack_vars, object);
    default: /* past the end of the handler table: never happens */
        return script_id;
    }
}

Next battle_object_dispatchAIState_8113124(void) {
    u32 ai_data = R4, object = R5, ai_state = R6;
    R1 = dispatch_object_ai(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R4 = ai_data;
    R5 = object;
    R6 = ai_state;
    RETURN_TO_CALLER();
}

/* ── battle_packObjStateBitToAttrCode_8113154 ── */
enum { ATTR_CODE_BASE = 4 };

/* Pack the low state bit into the attribute code for the AI script. */
void pack_obj_state_bit_to_attr_code(AIData *obj, AIState *out_addr) {
    u32 state_bit = obj->Version_16 & 1;
    out_addr->ScriptId = (state_bit << 2) + ATTR_CODE_BASE;
}

Next battle_packObjStateBitToAttrCode_8113154(void) {
    pack_obj_state_bit_to_attr_code(G(AIData, R4), G(AIState, R6));
    R1 = 1;
    RETURN_TO_CALLER();
}

/* ── battle_initAttackFromPreset_8113162 ── */
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

RowPickRegs pick_random_row_object_field(u32 row, BattleObject *object);

enum { PRESET_ATTACK_ACTION = 0xA };

/* battle_initAttackFromPreset_8113162: 08113162-081131A2 THUMB (bn6f).
 * Picks a random row object in the object's row. If one is found, fills the
 * attack vars from the preset tables, indexed by the AI data's version byte,
 * then sets the attack with object_setAttack0.
 * Returns the row reported by the pick. */
u32 init_attack_from_preset(BattleObject *obj, AIData *ai, AIAttackVars *attack_vars) {
    RowPickRegs pick = pick_random_row_object_field(obj->PanelY, obj);

    if (pick.column_or_count == 0) {
        return pick.row;
    }

    u32 preset = ai->Version_16;

    /* Per-preset byte fields of the attack vars. */
    attack_vars->AttackStepIndex = byte_81130DE[preset];
    attack_vars->SubStepIndex = byte_81130D8[preset];
    attack_vars->AttackBoost2 = byte_81130C6[preset];
    /* only the low byte: the original leaves the high one as it is */
    *(u8 *)&attack_vars->AttackDuration = byte_81130D2[preset];

    /* Damage comes from the table; the extra damage is fixed. */
    attack_vars->Damage = byte_81130C0[preset];
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;

    /* The preset's word entry fills all four bytes starting at the scratch variable. */
    attack_vars->ScratchVarWord = byte_81130A8[preset];

    return set_object_attack(obj, PRESET_ATTACK_ACTION, 0).targetClearValue;
}

/* r4 = AI data, r5 = object, r7 = attack vars -> r1 = picked row */
Next battle_initAttackFromPreset_8113162(void) {
    u32 saved_attack_vars = R7;
    R1 = init_attack_from_preset(G(BattleObject, R5), G(AIData, R4), G(AIAttackVars, R7));
    R7 = saved_attack_vars;
    RETURN_TO_CALLER();
}

/* ── battle_initSweepAttackParams ── */
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

enum {
    SWEEP_ATTACK_ACTION = 0xB /* attack state the object is put into */
};

/* Set up the sweep attack: fill the attack vars from the preset tables, indexed by the AI
 * data's version byte, then set the attack with object_setAttack0.
 * Returns the second value that setting the attack hands back. */
u32 init_sweep_attack_params(AIData *ai_data, AIAttackVars *attack_vars, BattleObject *object) {
    u32 preset = ai_data->Version_16;

    attack_vars->AttackStepIndex = byte_81130DE[preset];
    attack_vars->SubStepIndex = byte_81130D8[preset];
    attack_vars->AttackBoost2 = byte_81130C6[preset];
    /* only the low byte: the original leaves the high one as it is */
    *(u8 *)&attack_vars->AttackDuration = byte_81130D2[preset];
    attack_vars->Damage = byte_81130C0[preset];
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;
    attack_vars->ScratchVarWord = byte_81130A8[preset];

    return set_object_attack(object, SWEEP_ATTACK_ACTION, 0).targetClearValue;
}

/* battle_initSweepAttackParams(r4 = AI data, r5 = object, r7 = attack vars) -> r1 */
Next battle_initSweepAttackParams(void) {
    R1 = init_sweep_attack_params(G(AIData, R4), G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_object_tryUseChipWhenLowHP_81131D8 ── */
u32 set_attack_zero(u32 attack, BattleObject *object);
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
void decrement_chip_held_and_clear_chip(BattleObject *object_addr);

enum {
    SELECTED_CHIP_ID_MASK_battle_object_tryUseChipWhenLowHP_81131D8 =
        0x1FF /* the chip id part of the selected-chip value */
};

/* If the object has a chip selected and is at or below half HP, use that chip:
 * load its parameters, start the attack and consume it from the held chips.
 * selection_flag receives the chip lookup's "has a chip" value. */
LowHpChipResult try_use_chip_when_low_hp(BattleObject *object, Struct2035280 *object_state, AIAttackVars *attack_vars,
                                         u32 *selection_flag) {
    /* the lookup only carries its second and fourth arguments through, so both are zero here */
    ChipSelection_battle_getSelectedChipForUse_800ED90 selected =
        select_chip_for_use(object, 0, object_state, 0, (uintptr_t)attack_vars);
    LowHpChipResult result = {0, selected.chip_stat, (Struct2035280 *)object};

    *selection_flag = selected.chips_held;
    if (selected.chips_held == 0) {
        return result;
    }

    u32 chip_id = selected.chip & SELECTED_CHIP_ID_MASK_battle_object_tryUseChipWhenLowHP_81131D8;
    u32 hp = object->HP;
    u32 half_max_hp = object->MaxHP >> 1;

    if (hp > half_max_hp) {
        result.aux1 = half_max_hp;
        return result;
    }

    ChipParamsResult params = write_chip_params(chip_id, object, attack_vars, true);
    /* the chip data byte returned above is the attack's action state */
    set_attack_zero(params.chipByteB, object);
    decrement_chip_held_and_clear_chip(object);

    result.used = 1;
    return result;
}

/* battle_object_tryUseChipWhenLowHP_81131D8(r5 = battle object, r7 = attack vars) -> r0 = chip used */
Next battle_object_tryUseChipWhenLowHP_81131D8(void) {
    u32 saved_r4 = R4, saved_r6 = R6, object = R5;
    u32 selection_flag;
    LowHpChipResult result =
        try_use_chip_when_low_hp(G(BattleObject, R5), G(Struct2035280, R5), G(AIAttackVars, R7), &selection_flag);
    R0 = result.used;
    R1 = result.aux1, R3 = selection_flag;
    R4 = saved_r4;
    R5 = object, R6 = saved_r6;
    RETURN_TO_CALLER();
}
