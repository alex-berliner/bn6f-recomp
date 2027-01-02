/*
 * battle/enemies/scarecrow_ai.c
 * The AI of the virus ScarCrow.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchAttackState ── */
/* ai_dispatchAttackState: 0811037C-081103A0 THUMB, bn6f asm32.s:5254
 * Calls the attack-state handler selected by the attack's attack step byte,
 * which is used as a byte offset into the handler table off_8110390. */

AttackChargeRegs ai_attackChargeStep_impl(BattleObject *obj, AIAttackVars *vars, u32 r1, u32 r3);
DollThunderRelease release_doll_thunder_strike(BattleObject *battle_object, AIAttackVars *ai_vars);
u32 release_charged_attack(BattleObject *object, AIAttackVars *vars);
EndAttackOutcome end_attack_on_frame_flag(ObjectHeader *object_header, BattleObject *battle_object,
                                          AIAttackVars *attack);

/* byte offsets of the handlers in the table */
enum {
    ATTACK_STEP_CHARGE = 0,
    ATTACK_STEP_RELEASE_STRIKE = 4,
    ATTACK_STEP_RELEASE_CHARGED = 8,
    ATTACK_STEP_END_ON_FRAME_FLAG = 0xC
};

/* Returns what the selected handler reports. The charge step is also handed its
 * own table address and passes charge_step_value on to its callees. */
static u32 dispatch_attack_state_ai_dispatchAttackState(BattleObject *object, AIAttackVars *attack_vars,
                                                        u32 charge_step_value) {
    u32 hit_element = attack_vars->AttackStep;
    u32 handler_address = off_8110390[hit_element / sizeof(*off_8110390)];
    u32 handler_result = handler_address;
    AttackChargeRegs charge_outcome;

    switch (hit_element) {
    case ATTACK_STEP_CHARGE:
        charge_outcome = ai_attackChargeStep_impl(object, attack_vars, handler_address, charge_step_value);
        /* the first member is what the charge step reports to the caller */
        handler_result = *(const u32 *)&charge_outcome;
        break;
    case ATTACK_STEP_RELEASE_STRIKE:
        handler_result = release_doll_thunder_strike(object, attack_vars).extra_flag_result;
        break;
    case ATTACK_STEP_RELEASE_CHARGED:
        handler_result = release_charged_attack(object, attack_vars);
        break;
    case ATTACK_STEP_END_ON_FRAME_FLAG:
        handler_result =
            end_attack_on_frame_flag((ObjectHeader *)object, object, attack_vars).exit.ai_or_collision_data;
        break;
    default: /* past the table: out of domain */
        break;
    }
    return handler_result;
}

Next ai_dispatchAttackState(void) {
    u32 return_address = LR;
    u32 object_address = R5, saved_r4 = R4;
    R1 = dispatch_attack_state_ai_dispatchAttackState(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R4 = saved_r4;
    R5 = object_address;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargeStep ── */
FrontDirection front_direction_of(BattleObject *obj);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
DollThunderRelease release_doll_thunder_strike(BattleObject *battle_object, AIAttackVars *ai_vars);

enum {
    CHARGE_EFFECT_PARAMS = 0x45,
    CHARGE_OBJECT_ARG0 = 0x200000,
    CHARGE_OBJECT_ARG1 = 1,
    CHARGE_OBJECT_ARG2 = 5,
    CHARGE_OBJECT_ARG3 = 0,
    CHARGE_OBJECT_ARG4 = 0x10011104,
    CHARGE_START_SOUND = 0x12E,
    PANEL_FLASH_TICKS = 16,  /* the target panel flashes during the last ticks of the charge */
    PANEL_FLASH_OFF_BIT = 4, /* timer bit that blanks the flash */
    TARGET_PANEL_LIST = 8,   /* highlight offset list for the target panel */
    STRIKE_COUNTER_TIME = 0x1E
};

/* Doll Thunder charge step: on the first frame, spawn the charge effect and its owned object and play
 * the sounds. While the timer is low and the blink bit is clear, highlight the target panel. When the
 * timer runs out, set the counter time and release the strike. */
AttackChargeRegs ai_attackChargeStep_impl(BattleObject *obj, AIAttackVars *vars, u32 charge_outcome,
                                          u32 charge_detail) {
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = 1;
        obj->CurAnim = 1;

        /* effect spawned at the object's position */
        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, CHARGE_EFFECT_PARAMS);

        SpawnOwnedResult owned = spawn_owned_object54(CHARGE_OBJECT_ARG0, CHARGE_OBJECT_ARG1, CHARGE_OBJECT_ARG2,
                                                      CHARGE_OBJECT_ARG3, CHARGE_OBJECT_ARG4, obj);
        charge_detail = owned.third_param;

        /* remember the spawned object in the slot the panel-choose callback field points to */
        charge_outcome = vars->PanelChooseCallback;
        *vars->PanelChooseObjects = owned.object;

        play_sound_effect(CHARGE_START_SOUND, CHARGE_OBJECT_ARG2);
        play_sound_effect(SOUND_UNK_8A, CHARGE_OBJECT_ARG2);
    }

    u32 timer = vars->StepTimer;
    if (timer <= PANEL_FLASH_TICKS) {
        charge_outcome = PANEL_FLASH_OFF_BIT;
        if ((timer & PANEL_FLASH_OFF_BIT) == 0) {
            u32 panelX = front_direction_of(obj).facing_multiplier + obj->PanelX;
            u32 panelY = obj->PanelY;
            u32 flip = obj->DirectionFlip ^ obj->Alliance;
            PanelListRegs highlighted = highlight_panels_in_list(panelX, panelY, TARGET_PANEL_LIST, flip);
            charge_outcome = highlighted.panel_row;
            charge_detail = highlighted.direction;
        }
    }

    s32 timeLeft = vars->StepTimer - 1;
    vars->StepTimer = timeLeft;
    if (timeLeft > 0) {
        AttackChargeRegs charging = {charge_outcome, charge_detail};
        return charging;
    }

    charge_detail = set_counter_time(STRIKE_COUNTER_TIME, obj, charge_detail).collision_address;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    charge_outcome = release_doll_thunder_strike(obj, vars).extra_flag_result;

    AttackChargeRegs released = {charge_outcome, charge_detail};
    return released;
}

Next ai_attackChargeStep(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    AttackChargeRegs res = ai_attackChargeStep_impl(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = res.r1;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_releaseDollThunderStrike_8110416 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_aiAttack_releaseDollThunderStrike_8110416(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

FrontDirection front_direction_of(BattleObject *obj);
u32 spawn_doll_thunder(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                       u32 damage, u32 extra_vars);
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);
u32 set_object_extra_flag_sub_80C4090(BattleObject *object, u32 r1_in);

enum {
    DOLL_THUNDER_RELATED_ANIM = 6, /* animation given to the object held in the attack's slot */
    DOLL_THUNDER_ELEMENT = 3,      /* element of the spawned strike */
    DOLL_THUNDER_CHARGE_SHIFT = 8, /* charge cycles sit in the second byte of the spawn parameters */
    DOLL_THUNDER_HELPER_PARAM = 4, /* third parameter stashed in the helper object */
    DOLL_THUNDER_ATTACK_STEP = 8,
    DOLL_THUNDER_SOUND_ID = 0x19A,
    DOLL_THUNDER_OWNED_FLAGS = 0x10011104
};

/* The block the attack parameter points to (layout as this function uses it). */

/* Doll Thunder strike release: spawn the strike one panel in front of the attacker and a
 * helper object tethered to the attacker, then play the sound and set the attack step. */
DollThunderRelease release_doll_thunder_strike(BattleObject *battle_object, AIAttackVars *ai_vars) {
    /* Change the animation of the object in the attack's slot and of the attacker. */
    BattleObject **related_slot = ai_vars->PanelChooseObjects;
    (*related_slot)->CurAnim = DOLL_THUNDER_RELATED_ANIM;
    battle_object->CurAnim = CUR_ANIM_SETTLE;

    /* One panel in front of the attacker, on the same row. */
    u32 column = front_direction_of(battle_object).facing_multiplier + battle_object->PanelX;
    u32 row = battle_object->PanelY;

    /* Strike parameters: damage, and charge cycles shifted into the second byte, plus 1. */
    u32 damage = ai_vars->DamageAndExtraDamage;
    u32 charge_cycles = ai_vars->ChargeCycles;
    u32 spawn_params = (charge_cycles << DOLL_THUNDER_CHARGE_SHIFT) + 1;
    u32 attack_param = ai_vars->AiAttackParamWord;

    spawn_doll_thunder(column, row, DOLL_THUNDER_ELEMENT, 0, spawn_params, battle_object, damage, attack_param);

    /* Spawn the helper object, remember it and flag it. */
    SpawnOwnedResult helper =
        spawn_owned_object54(0, 0, DOLL_THUNDER_HELPER_PARAM, 0, DOLL_THUNDER_OWNED_FLAGS, battle_object);
    BattleObject *record = ai_vars->AiAttackParamObject;
    record->Params = (uintptr_t)helper.object;

    DollThunderRelease result;
    result.extra_flag_result = set_object_extra_flag_sub_80C4090(helper.object, (uintptr_t)&record->Params);

    /* Play the Doll Thunder sound, then set the attack step in the vars block. */
    call_PlaySoundEffect_aiAttack_releaseDollThunderStrike_8110416(DOLL_THUNDER_SOUND_ID, DOLL_THUNDER_HELPER_PARAM);
    ai_vars->StepAndInitFlag = DOLL_THUNDER_ATTACK_STEP;

    result.hit_element = DOLL_THUNDER_ATTACK_STEP;
    return result;
}

/* aiAttack_releaseDollThunderStrike_8110416: inputs r5 (battle object), r7 (AI attack vars). r4 to r7
 * keep their entry values, as in the original. */
Next aiAttack_releaseDollThunderStrike_8110416(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    DollThunderRelease res = release_doll_thunder_strike(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = res.extra_flag_result;
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── ai_releaseChargedAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_releaseChargedAttack(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);

/* ai_releaseChargedAttack: 0811046A-081104B2 THUMB
 * Object flag bit 12 set, or no charge in progress, releases the held attack.
 * Returns the flag mask while the charge is still running, else the result of
 * the second held object's timer reset. */

#define OBJECT_FLAG_BIT12 0x1000u

/* The words the attack parameter points to, as this function uses them: two held objects. */
typedef struct {
    BattleObject *First;
    BattleObject *Second;
} HeldAttackObjects;

/* The word the panel choose callback field points to, as this function uses it: a held object. */

/* Returns true while the charge is still running. Decrements ChargeCycles
 * when it does and stores the result back as a halfword. */
static bool still_charging(BattleObject *object, AIAttackVars *vars) {
    if (call_object_getFlag_ai_releaseChargedAttack(object) & OBJECT_FLAG_BIT12) {
        return false; /* flag set: release now */
    }

    HeldAttackObjects *held = (HeldAttackObjects *)vars->AiAttackParams;
    if (held->First == NULL) {
        return false; /* nothing held: release */
    }

    /* Signed decrement: keep counting while > 0. */
    s32 cycles_left = vars->ChargeCycles - 1;
    vars->ChargeCycles = cycles_left;
    return cycles_left > 0;
}

u32 release_charged_attack(BattleObject *object, AIAttackVars *vars) {
    if (still_charging(object, vars)) {
        return OBJECT_FLAG_BIT12;
    }

    /* Clear the held attack and its callback slot. */
    HeldAttackObjects *held = (HeldAttackObjects *)vars->AiAttackParams;
    held->First = NULL;

    BattleObject **callback_slot = vars->PanelChooseObjects;
    BattleObject *callback_object = (*callback_slot);
    (*callback_slot) = NULL;
    set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(callback_object, 0);

    /* Clear the second held object and reset its timer. The result of this
     * call is what the function returns. */
    held = (HeldAttackObjects *)vars->AiAttackParams;
    BattleObject *second_object = held->Second;
    held->Second = NULL;
    u32 reset_result = set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(second_object, 0);

    /* Set the object's waiting animation and restart the attack step. */
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;

    return reset_result;
}

/* Thin adapter: object and attack vars in, one result out (no flags). */
Next ai_releaseChargedAttack(void) {
    R1 = release_charged_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_endAttackWhenFrameFlagSet ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 attr_flags;
    u32 anim_index;
    u32 sprite_address;
    bool c;
    bool v;
} call_sprite_getFrameParameters_result_battle_endAttackWhenFrameFlagSet;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_battle_endAttackWhenFrameFlagSet
call_sprite_getFrameParameters_battle_endAttackWhenFrameFlagSet(ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result_battle_endAttackWhenFrameFlagSet){
        result.attr_flags, result.anim_index, (u32)(uintptr_t)result.sprite, true, false};
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* battle_endAttackWhenFrameFlagSet: when the current animation frame carries the
 * end-attack attribute bit, clear the word the AI attack scratch variable points to
 * and exit the attack state. */
enum { FRAME_FLAG_END_ATTACK = 0x80 };

#define KEEP_ALL_BITS_battle_endAttackWhenFrameFlagSet                                                                 \
    0xFFFFFFFFu /* keep mask that leaves the frame values as they are */

EndAttackOutcome end_attack_on_frame_flag(ObjectHeader *object_header, BattleObject *battle_object,
                                          AIAttackVars *attack) {
    call_sprite_getFrameParameters_result_battle_endAttackWhenFrameFlagSet frame =
        call_sprite_getFrameParameters_battle_endAttackWhenFrameFlagSet(object_header);
    EndAttackOutcome outcome;

    outcome.anim_index = frame.anim_index;
    outcome.sprite_address = frame.sprite_address;

    if ((frame.attr_flags & FRAME_FLAG_END_ATTACK) == 0) {
        outcome.status = frame.attr_flags;
        /* Nothing is exited: the tested bit is passed on, the carry is the frame
         * lookup's, and the frame values are kept. */
        outcome.exit = (ExitAttackResult){.ai_or_collision_data = FRAME_FLAG_END_ATTACK,
                                          .carry = frame.c,
                                          .keep_mask = KEEP_ALL_BITS_battle_endAttackWhenFrameFlagSet,
                                          .object_flags = 0,
                                          .ai_data = 0,
                                          .goes_on = 0};
        return outcome;
    }

    *attack->ScratchWords = 0;

    outcome.status = 0;
    outcome.exit = exit_attack_state_object_exitAttackState(battle_object);
    outcome.anim_index = (outcome.anim_index & outcome.exit.keep_mask) | outcome.exit.object_flags;
    outcome.sprite_address = (outcome.sprite_address & outcome.exit.keep_mask) | outcome.exit.ai_data;
    return outcome;
}

Next battle_endAttackWhenFrameFlagSet(void) {
    EndAttackOutcome outcome = end_attack_on_frame_flag(G(ObjectHeader, R5), G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = outcome.exit.ai_or_collision_data;
    /* Z set, N and V clear, C from the carry. */
    RETURN_TO_CALLER();
}

/* ── battle_resetLinkedChildTimersAndUpdate ── */
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* battle_resetLinkedChildTimersAndUpdate (0x08110518)
 * In phase 0, clear both linked child timers, resetting each non-zero child
 * to 8 first. Then run the object's dispatch update in every phase. */
static void reset_linked_child_timers_and_update(BattleObject *obj, u32 dispatch_flags, u32 battle_state) {
    if (obj->CurPhase == 0) {
        obj->ExtraWord68 = 0;

        BattleObject *first_child = obj->ExtraObject6c;
        if (first_child != NULL) {
            /* pointer field ExtraWord6c is still u32 */
            set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(first_child, 0);
            obj->ExtraWord6c = 0;
        }

        BattleObject *second_child = obj->ExtraObject64;
        if (second_child != NULL) {
            /* pointer field ExtraWord64 is still u32 */
            set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(second_child, 0);
            obj->ExtraWord64 = 0;
        }
    }

    update_object_dispatch_phase(obj, dispatch_flags, battle_state);
}

Next battle_resetLinkedChildTimersAndUpdate(void) {
    u32 object = R5;
    reset_linked_child_timers_and_update(G(BattleObject, R5), R2, R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_clearExtraVarsTimers ── */
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);

/* Clears the battle object's extra counter. If it links an auxiliary object, resets that object's
 * timer to 8 and drops the link. */
static void clear_extra_vars_timers(BattleObject *battle_object, u32 previous_value) {
    battle_object->ExtraWord68 = 0;

    BattleObject *linked_object = battle_object->ExtraObject6c;
    if (linked_object == 0) {
        return;
    }

    set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(linked_object, previous_value);
    battle_object->ExtraWord6c = 0;
}

Next battle_clearExtraVarsTimers(void) {
    clear_extra_vars_timers(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── ai_snakearmDispatchTick ── */
u32 snake_arm_attack_tick(u32 r1_in, AIData *ai_data, BattleObject *obj, AIState *ai_state, AIAttackVars *attack);

/* Byte offsets into the tick handler table. */
enum { TICK_SNAKE_ARM_ATTACK = 0 };

/* Runs the SnakeArm AI tick handler selected by the object's AI state.
 * Returns what the handler returns, else the handler address. */
static u32 snakearm_dispatch_tick(AIData *aiData, BattleObject *obj, AIState *aiState, AIAttackVars *attack) {
    u32 scriptId = aiState->ScriptId;
    u32 handler = off_8110570[scriptId / sizeof(*off_8110570)];

    switch (scriptId) {
    case TICK_SNAKE_ARM_ATTACK:
        return snake_arm_attack_tick(handler, aiData, obj, aiState, attack);
    default: /* past the end of the table: out of domain */
        break;
    }
    return handler;
}

Next ai_snakearmDispatchTick(void) {
    u32 savedR4 = R4;
    u32 aiState = R6;
    R1 = snakearm_dispatch_tick(G(AIData, R4), G(BattleObject, R5), G(AIState, aiState), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = aiState;
    RETURN_TO_CALLER();
}

/* ── battle_aiSnakeArmAttack_tick_8110574 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);
QueueResult apply_hp_recovery(u32 amount, u32 can_be_countered, u32 attack_params, BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

/* Snake arm attack AI tick (08110574).
 * First frame of the sub-state: arms the wind-up timer from the AI data.
 * While the timer runs, flashes the target panel. When it runs out, restores
 * HP unless flagged, then fills in the attack parameters, starts the attack and
 * resets the sub-state.
 * The returned value is the panel row / timer bit left for the caller; it is
 * passed through unchanged when nothing here sets it. */

#define SNAKE_FLAG_EXTEND_TIMER     0x2000 /* object flag: lengthen the wind-up timer */
#define SNAKE_FLAG_SKIP_HP_RECOVERY 0x8000 /* object flag: skip HP restore at timer end */
#define SNAKE_TIMER_HIGHLIGHT_MAX   0x3C   /* highlight only while timer <= this */
#define SNAKE_TIMER_HIGHLIGHT_BIT   0x4    /* ...and only on frames where this bit is set */
#define SNAKE_WINDUP_FRAME_ADD      0x78
#define SNAKE_TARGET_PANEL_LIST     1    /* panel offset list that is highlighted */
#define SNAKE_ARM_ATTACK_ACTION     0x0A /* action the object is put into to attack */

u32 snake_arm_attack_tick(u32 panel_row, AIData *ai_data, BattleObject *obj, AIState *ai_state, AIAttackVars *attack) {
    /* First frame: arm the wind-up timer. */
    if (ai_state->SubState == 0) {
        ai_state->SubState = 1;
        u32 version = ai_data->Version_16;
        ai_state->Timer = byte_8110506[version];
        if (call_object_getFlag(obj) & SNAKE_FLAG_EXTEND_TIMER) {
            ai_state->Timer += SNAKE_WINDUP_FRAME_ADD;
        }
        panel_row = SNAKE_FLAG_EXTEND_TIMER;
    }

    /* Wind-up and timer-end handling only apply when no extra variables are set. */
    if (obj->ExtraWord60 == 0) {
        /* Flash the target panel near the end of the wind-up. */
        u32 timer = ai_state->Timer;
        if (timer <= SNAKE_TIMER_HIGHLIGHT_MAX) {
            panel_row = SNAKE_TIMER_HIGHLIGHT_BIT;
            if (timer & SNAKE_TIMER_HIGHLIGHT_BIT) {
                PanelListRegs highlight = highlight_panels_in_list(obj->PanelX, obj->PanelY, SNAKE_TARGET_PANEL_LIST,
                                                                   obj->Alliance ^ obj->DirectionFlip);
                panel_row = highlight.panel_row;
            }
        }

        /* Count down. While the timer is still positive, keep winding up. */
        s32 new_timer = ai_state->Timer - 1;
        ai_state->Timer = new_timer;
        if (new_timer > 0) {
            return panel_row;
        }

        /* Timer ran out: restore HP unless the object is flagged not to. */
        if (!(call_object_getFlag(obj) & SNAKE_FLAG_SKIP_HP_RECOVERY)) {
            apply_hp_recovery(obj->MaxHP, 0, (uintptr_t)ai_data, obj);
        }
    }

    /* Fill in the attack parameters for this AI version and start the attack. */
    u32 version = ai_data->Version_16;
    attack->Damage = byte_8110500[version];
    attack->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;
    attack->StepTimer = byte_811050C[version];
    attack->ChargeCycles = byte_8110512[version];
    attack->ScratchVarWord = (uintptr_t)&obj->ExtraWord60;
    attack->AiAttackParamWord = (uintptr_t)&obj->ExtraWord68;
    attack->PanelChooseCallback = (uintptr_t)&obj->ExtraWord64;

    set_attack_zero(SNAKE_ARM_ATTACK_ACTION, obj);
    ai_state->SubState = 0;
    return 0; /* the attack slot value used to start the attack */
}

/* r1 is read here because the original can pass its entry value through to the caller. */
Next battle_aiSnakeArmAttack_tick_8110574(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = snake_arm_attack_tick(R1, G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_setObjectExtraVarsWordTo1_811060A ── */
/* Set the object's ExtraVars word to 1. Used as a per-object flag by the battle code. */
void set_battle_object_extra_flag(Rec_set_battle_object_extra_flag_battle_object *battle_object) {
    battle_object->ExtraVars = 1;
}

/* battle_setObjectExtraVarsWordTo1_811060A(r5 = battle object) -> nothing; clobbers r0 */
Next battle_setObjectExtraVarsWordTo1_811060A(void) {
    set_battle_object_extra_flag(G(Rec_set_battle_object_extra_flag_battle_object, R5));
    RETURN_TO_CALLER();
}
