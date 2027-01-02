/*
 * battle/enemies/cragger_ai.c
 * The AI of the virus Cragger.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_attackDispatchByHitElement6 ── */
void charge_target_panel_tick(BattleObject *attacker, AIAttackVars *attack);
void sweep_attack_tick(BattleObject *attacker, AIAttackVars *attackVars);
void update_sweep_attack(BattleObject *attacker, AIAttackVars *attackVars);
u32 wait_for_attack_action_frame(BattleObject *obj, AIAttackVars *attackVars);
u32 update_attack_step_sub_81158DC(BattleObject *object, AIAttackVars *attackVars, u32 previousMask);
ExitDelayResult exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(BattleObject *r5,
                                                                                          u32 useAltExit,
                                                                                          AIAttackVars *attackVars);

/* AttackStep is a byte offset into the attack handler table. */
enum {
    ATTACK_CHARGE_TARGET_PANEL = 0x0,
    ATTACK_SWEEP_TICK = 0x4,
    ATTACK_SWEEP_HIGHLIGHT = 0x8,
    ATTACK_WAIT_ACTION_FRAME = 0xC,
    ATTACK_DURATION_STEP = 0x10,
    ATTACK_EXIT_AFTER_DELAY = 0x14
};

/* Run the attack handler that matches the attack's attack step.
 * *handlerValue starts as the handler's table address; the handler may replace it. */
static void dispatch_attack_by_attack_step_ai_attackDispatchByHitElement6(BattleObject *attackerAddr,
                                                                          BattleObject *attacker, u32 useAltExit,
                                                                          AIAttackVars *attackVars, u32 *handlerValue) {
    u8 hitElement = attackVars->AttackStep;
    u32 handler = off_8115804[hitElement / sizeof(*off_8115804)];

    /* set before the call: handlers without a result leave their own value here */
    *handlerValue = handler;

    switch (hitElement) {
    case ATTACK_CHARGE_TARGET_PANEL:
        charge_target_panel_tick(attacker, attackVars);
        break;
    case ATTACK_SWEEP_TICK:
        sweep_attack_tick(attackerAddr, attackVars);
        break;
    case ATTACK_SWEEP_HIGHLIGHT:
        update_sweep_attack(attacker, attackVars);
        break;
    case ATTACK_WAIT_ACTION_FRAME:
        *handlerValue = wait_for_attack_action_frame(attacker, attackVars);
        break;
    case ATTACK_DURATION_STEP:
        *handlerValue = update_attack_step_sub_81158DC(attacker, attackVars, handler);
        break;
    case ATTACK_EXIT_AFTER_DELAY:
        exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(attackerAddr, 0, attackVars);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

Next ai_attackDispatchByHitElement6(void) {
    dispatch_attack_by_attack_step_ai_attackDispatchByHitElement6(G(BattleObject, R5), G(BattleObject, R5), R6,
                                                                  G(AIAttackVars, R7), &R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_chargeTargetPanelTick_811581C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_aiAttack_chargeTargetPanelTick_811581C(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

PanelPick_sub_8015C94 pick_random_other_panel_battle_pickRandomOtherPanel(BattleObject *obj);
typedef struct {
    u32 panel_x;
    u32 panel_y;
} call_battle_pickRandomOtherPanel_result;
/* generated wrapper: battle_pickRandomOtherPanel calls its typed function pick_random_other_panel_battle_pickRandomOtherPanel directly (C values, no guest registers) */
static inline call_battle_pickRandomOtherPanel_result call_battle_pickRandomOtherPanel(BattleObject *obj) {
    PanelPick_sub_8015C94 result = pick_random_other_panel_battle_pickRandomOtherPanel(obj);
    return (call_battle_pickRandomOtherPanel_result){result.panel_x, result.panel_y};
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline u32 call_object_setCounterTime_aiAttack_chargeTargetPanelTick_811581C(u32 value, BattleObject *obj) {
    CounterResult result = set_counter_time(value, obj, 0);
    return (uintptr_t)result.ai_data;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_aiAttack_chargeTargetPanelTick_811581C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

PanelListRegs sweep_highlight_target_panel(BattleObject *attacker, AIAttackVars *attackVars, u32 previousDirection);
/* generated wrapper: ai_sweepHighlightTargetPanel calls its typed function sweep_highlight_target_panel directly (C values, no guest registers) */
static inline void call_ai_sweepHighlightTargetPanel(BattleObject *attacker, AIAttackVars *attackVars) {
    sweep_highlight_target_panel(attacker, attackVars, 0);
}

enum {
    CHARGE_FLAG_RANDOM_PANEL = 0x2000, /* object flag: charge at a random other panel, not at the target */
    CHARGE_COUNTER_FRAMES = 0x3C,
    PANEL_CHARGE_SOUND = 0x188,
};

void charge_target_panel_tick(BattleObject *attacker, AIAttackVars *attack) {
    /* Lock onto a panel on the first tick. */
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = 1;
        attacker->CurAnim = 1;

        u32 panelX = 0;
        u32 panelY = 0;

        if (call_object_getFlag_aiAttack_chargeTargetPanelTick_811581C(attacker) & CHARGE_FLAG_RANDOM_PANEL) {
            call_battle_pickRandomOtherPanel_result panel = call_battle_pickRandomOtherPanel(attacker);
            panelX = panel.panel_x;
            panelY = panel.panel_y;
        }

        /* Fall back to the target's current panel. */
        if (panelX == 0) {
            BattleObject *target = attack->TargetObjectPtr;
            panelX = target->PanelX;
            panelY = target->PanelY;
        }

        attack->TargetPanelX = panelX;
        attack->TargetPanelY = panelY;
    }

    u32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;

    if (timer == 0) {
        /* Begin charging and open the counter window. */
        attacker->CurAnim = CUR_ANIM_SETTLE;
        u32 counter =
            call_object_setCounterTime_aiAttack_chargeTargetPanelTick_811581C(CHARGE_COUNTER_FRAMES, attacker);

        attack->StepTimer = attack->ChargeCycles;
        call_PlaySoundEffect_aiAttack_chargeTargetPanelTick_811581C(PANEL_CHARGE_SOUND, counter);
        attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    call_ai_sweepHighlightTargetPanel(attacker, attack);
}

Next aiAttack_chargeTargetPanelTick_811581C(void) {
    charge_target_panel_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_sweepAttackTick ── */
void init_backstep_dash(BattleObject *object_address, BattleObject *obj, u32 damage, u32 panel_x, u32 panel_y);
PanelListRegs sweep_highlight_target_panel(BattleObject *attacker, AIAttackVars *attackVars, u32 previousDirection);

/* Step-timer reload after the backstep dash. */
enum { SWEEP_RECOVERY_TIMER = 0x3F };

/* Per-frame tick of the sweep attack: counts down to the backstep dash and highlights the target panel.
 * The dash takes a 32-bit damage word, which the header splits into Damage and ExtraDamage.
 * The next-step value covers the two byte fields AttackStep and StepInitialized. */
void sweep_attack_tick(BattleObject *attacker, AIAttackVars *attackVars) {

    /* Count the step timer down; the dash starts when it reaches zero. */
    if (--attackVars->StepTimer == 0) {
        BattleObject *dashingObject = attackVars->PanelChooseObject;
        u32 damage = attackVars->Damage | (attackVars->ExtraDamage << 16);
        u8 targetX = attackVars->TargetPanelX;
        u8 targetY = attackVars->TargetPanelY;

        init_backstep_dash(dashingObject, dashingObject, damage, targetX, targetY);
        attackVars->StepTimer = SWEEP_RECOVERY_TIMER;
        attackVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP & 0xFF;
        attackVars->StepInitialized = AI_ATTACK_STEP_NEXT_STEP >> 8;
    }

    sweep_highlight_target_panel(attacker, attackVars, 0);
}

Next ai_sweepAttackTick(void) {
    u32 attackerAddr = R5;
    sweep_attack_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = attackerAddr;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackSweepHighlightCountdown_81158A4 ── */
PanelListRegs sweep_highlight_target_panel(BattleObject *attacker, AIAttackVars *attackVars, u32 previousDirection);

enum { SWEEP_HIGHLIGHT_THRESHOLD_FRAMES = 60 };

/* Run one tick of the sweep countdown. Returns the values left by the panel highlight,
 * or the incoming ones when the timer is below the highlight threshold. */
static PanelListRegs advance_sweep_attack(BattleObject *attacker, AIAttackVars *attackVars, u32 previousListValue,
                                          u32 previousDirection) {
    PanelListRegs sweep = {previousListValue, 0, previousDirection};

    if (attackVars->StepTimer >= SWEEP_HIGHLIGHT_THRESHOLD_FRAMES) {
        sweep = sweep_highlight_target_panel(attacker, attackVars, previousDirection);
    }

    /* Start the attack animation when the countdown expires. */
    if (--attackVars->StepTimer == 0) {
        attacker->CurAnim = CUR_ANIM_ANIM_WAIT;

        /* The attack step occupies both element bytes in this state. */
        u16 attackStep = AI_ATTACK_STEP_INTRO;
        __builtin_memcpy(&attackVars->AttackStep, &attackStep, sizeof(attackStep));
    }
    return sweep;
}

void update_sweep_attack(BattleObject *attacker, AIAttackVars *attackVars) {
    advance_sweep_attack(attacker, attackVars, 0, 0);
}

Next battle_aiAttackSweepHighlightCountdown_81158A4(void) {
    PanelListRegs sweep = advance_sweep_attack(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitActionFrame ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    ACTION_FRAME_MASK = 0x80,
    /* This object uses animation 4 to start its attack, not to despawn. */
    ATTACK_START_ANIM = 4
};

/* Start the attack animation when the sprite reaches its action frame.
 * Also hands back the object's sprite from the frame lookup. */
static u32 check_attack_action_frame(BattleObject *obj, AIAttackVars *attackVars) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);

    if (frame.attr_flags & ACTION_FRAME_MASK) {
        const u16 attackStep = AI_ATTACK_STEP_MOVE;

        obj->CurAnim = ATTACK_START_ANIM;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;

        /* The attack step occupies both element bytes. */
        __builtin_memcpy(&attackVars->AttackStep, &attackStep, sizeof(attackStep));
    }

    return ACTION_FRAME_MASK;
}

u32 wait_for_attack_action_frame(BattleObject *obj, AIAttackVars *attackVars) {
    return check_attack_action_frame(obj, attackVars);
}

Next ai_attackWaitActionFrame(void) {
    u32 result = check_attack_action_frame(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStartDurationStep_81158DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void transition_object_to_state4(BattleObject *object);
/* generated wrapper: object_transitionToState4 calls its typed function transition_object_to_state4 directly (C values, no guest registers) */
static inline void call_object_transitionToState4(BattleObject *object) {
    transition_object_to_state4(object);
}

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_81158DC(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

/* Frames added to the attack duration for objects with the extended-duration flag. */
enum { EXTENDED_DURATION_BONUS_FRAMES = 60 };

/* When the panel choosing timer runs out, enter state 4 and start the attack duration timer.
 * Objects with flag 0x2000 get 60 extra frames. */
u32 update_attack_step_sub_81158DC(BattleObject *object, AIAttackVars *attackVars, u32 previousMask) {
    const u32 extendedDurationFlag = 0x2000;

    if (--attackVars->StepTimer != 0) {
        return previousMask;
    }

    call_object_transitionToState4(attackVars->PanelChooseObject);
    object->CurAnim = 0;

    attackVars->StepTimer = attackVars->AttackDuration;

    /* the wrapper takes the object's guest address */
    if (call_object_getFlag_sub_81158DC(object) & extendedDurationFlag) {
        attackVars->StepTimer = attackVars->AttackDuration + EXTENDED_DURATION_BONUS_FRAMES;
    }

    /* the original stores 16 bits at AttackStep: the low byte goes to AttackStep,
     * the high byte to the StepInitialized byte after it */
    attackVars->AttackStep = AI_ATTACK_STEP_COUNTDOWN & 0xFF;
    attackVars->StepInitialized = AI_ATTACK_STEP_COUNTDOWN >> 8;
    return extendedDurationFlag;
}

Next battle_aiAttackStartDurationStep_81158DC(void) {
    update_attack_step_sub_81158DC(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_sweepHighlightTargetPanel ── */
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    SWEEP_BLINK_OFF_BIT = 4, /* bit of the tick counter that marks the "off" half of the blink */
    SWEEP_PANEL_LIST = 4     /* panel-offset list that the sweep highlights */
};

/* Blink the sweep's target panel four frames on, four frames off.
 * Hands back what the panel highlighter leaves behind; when blinked off, the blink mask and the
 * caller's own direction value instead (the unused middle value is just zero). */
PanelListRegs sweep_highlight_target_panel(BattleObject *attacker, AIAttackVars *attackVars, u32 previousDirection) {
    u32 counter = ++attackVars->AttackBoost2;

    if (counter & SWEEP_BLINK_OFF_BIT) {
        return (PanelListRegs){SWEEP_BLINK_OFF_BIT, 0, previousDirection};
    }

    u32 column = attackVars->TargetPanelX;
    u32 row = attackVars->TargetPanelY;
    u32 direction = attacker->DirectionFlip ^ attacker->Alliance;

    return highlight_panels_in_list(column, row, SWEEP_PANEL_LIST, direction);
}

Next ai_sweepHighlightTargetPanel(void) {
    PanelListRegs result = sweep_highlight_target_panel(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomOtherPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomOtherPanel;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomOtherPanel
call_GetAllianceDependentPanelParamArgs_battle_pickRandomOtherPanel(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomOtherPanel){result.param, result.args};
}

PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* Looks up the panel filter parameters for the object's alliance, then picks a
 * random panel other than the object's current one that passes the filter. */
PanelPick_sub_8015C94 pick_random_other_panel_battle_pickRandomOtherPanel(BattleObject *obj) {
    call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomOtherPanel filter =
        call_GetAllianceDependentPanelParamArgs_battle_pickRandomOtherPanel(A_byte_8115938, obj);
    return pick_random_other_panel_sub_8015C94(filter.param, filter.args, obj);
}

Next battle_pickRandomOtherPanel(void) {
    PanelPick_sub_8015C94 picked = pick_random_other_panel_battle_pickRandomOtherPanel(G(BattleObject, R5));
    R0 = picked.panel_x;
    R1 = picked.panel_y;
    RETURN_TO_CALLER();
}

/* ── battle_aiDispatchByVersion_81159B0 ── */
LinkedChild spawn_linked_child(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

/* The object's extra variables; layout as this function uses it. */
typedef struct {
    u32 LinkedChild; /* address of the object's child */
} LinkedChildVars;

/* Spawn the child object for the AI's version, and remember it in the object's extra variables. */
static LinkedChild spawn_child_for_version(u32 spawn_y, u32 spawn_z, BattleObject *object) {
    u32 version = object->AIDataPtr->Version_16;
    LinkedChild spawned = spawn_linked_child(version * sizeof(u32), spawn_y, spawn_z, version, object);

    ((LinkedChildVars *)object->ExtraVars)->LinkedChild = (uintptr_t)spawned.child;
    return spawned;
}

/* battle_aiDispatchByVersion_81159B0(r5 = battle object, r2, r3 = handed on) -> r0 = child, r1, r3, flags */
Next battle_aiDispatchByVersion_81159B0(void) {
    u32 saved_r4 = R4;
    LinkedChild spawned = spawn_child_for_version(R2, R3, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)spawned.child;
    R1 = G(BattleObject, R5)->AIDataPtr->Version_16 * sizeof(u32);
    R3 = spawned.z_or_pool_end;
    R4 = saved_r4;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdatePhaseThenExtraVars_81159C4 ── */
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);
u32 set_field_to_8(BattleObject *object);

/* battle_objectUpdatePhaseThenExtraVars_81159C4: run one update-dispatch phase for the battle object,
 * then, if that left the object in the destroy state while it still has a linked object in its
 * extra vars, put the linked object in the destroy state too.
 *
 * The phase parameter and the collision data address are only handed on to the dispatcher. */
static void update_phase_then_extra_vars(BattleObject *object, u32 phase_param, u32 collision_address) {
    update_object_dispatch_phase(object, phase_param, collision_address);

    if (object->CurStateActionPhaseAndPhaseInitialized == CUR_STATE_DESTROY) {
        BattleObject *linked_object = object->ExtraObject60;
        if (linked_object != 0) {
            set_field_to_8(linked_object);
        }
    }
}

/* inputs: c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 * outputs: r5 r8 r9 r10 r11 r12
 * clobbers: nz c v r0 r1 r2 r3 r4 r6 r7 lr */
Next battle_objectUpdatePhaseThenExtraVars_81159C4(void) {
    u32 saved_r5 = R5;
    update_phase_then_extra_vars(G(BattleObject, R5), R2, R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickColorShaderFromExtraVars_81159DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isPaused_result;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result call_battle_isPaused(void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result){(u32)(uintptr_t)result.game_state, result.paused == 0};
}

u32 battle_time_stop_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isTimeStop_result;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result call_battle_isTimeStop(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result){4, result == 0};
}

u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* Byte offset of the 32-bit color-shader timer inside BattleObject.ExtraVars,
 * and the layout of a little-endian 32-bit word in that byte array. */
enum {
    COLOR_SHADER_TIMER_OFFSET = 4,
    /* Timer bit that is clear on every 4th tick: the shader is reapplied on the others. */
    COLOR_SHADER_REFRESH_BIT = 2,
    /* Shader id reapplied while the battle runs. */
    COLOR_SHADER_REAPPLY_ID = 0xF,
    /* Returned in r1 when the tick ran to completion. */
    TICK_RESULT_RUNNING = 2,
    BYTES_PER_WORD = 4,
    BITS_PER_BYTE = 8,
};

/* Little-endian 32-bit read from a byte array, as the game's word load does. */
static u32 read_u32_le(const u8 *bytes, u32 index) {
    u32 value = 0;
    for (u32 i = 0; i < BYTES_PER_WORD; i++) {
        value |= bytes[index + i] << (i * BITS_PER_BYTE);
    }
    return value;
}

/* Little-endian 32-bit write into a byte array, low byte first. */
static void write_u32_le(u8 *bytes, u32 index, u32 value) {
    for (u32 i = 0; i < BYTES_PER_WORD; i++) {
        bytes[index + i] = value >> (i * BITS_PER_BYTE);
    }
}

/* battleObject_tickColorShaderFromExtraVars_81159DC (0x081159DC).
 * Counts down the color-shader timer in ExtraVars while the battle is not paused
 * or stopped. On ticks where the timer's refresh bit is set after the decrement,
 * it reapplies the shader 0xF.
 * Returns r1: the early-exit value from the pause/time-stop checks, else TICK_RESULT_RUNNING.
 *
 * Caveat: the original leaves r1 as sprite_setColorShader leaves it. The wrapper does
 * not return r1, so this port returns TICK_RESULT_RUNNING, which is correct only if that
 * callee preserves r1. Confirm against the real callee before relying on it. */
u32 tick_color_shader_timer(BattleObject *obj) {
    call_battle_isPaused_result paused = call_battle_isPaused();
    if (!paused.z) {
        return paused.value;
    }

    call_battle_isTimeStop_result time_stop = call_battle_isTimeStop();
    if (!time_stop.z) {
        return time_stop.value;
    }

    u32 timer = read_u32_le(obj->ExtraVars, COLOR_SHADER_TIMER_OFFSET);
    if (timer == 0) {
        return time_stop.value;
    }

    timer -= 1;
    write_u32_le(obj->ExtraVars, COLOR_SHADER_TIMER_OFFSET, timer);

    /* Reapply the shader only on ticks where the refresh bit of the remaining count is set. */
    if ((timer & COLOR_SHADER_REFRESH_BIT) == 0) {
        return TICK_RESULT_RUNNING;
    }

    /* BattleObject begins with its ObjectHeader; the same address is passed on. */
    call_sprite_setColorShader(COLOR_SHADER_REAPPLY_ID, (ObjectHeader *)obj);
    return TICK_RESULT_RUNNING;
}

/* Thin adapter: r5 = battle object, r1 = result. */
Next battleObject_tickColorShaderFromExtraVars_81159DC(void) {
    R1 = tick_color_shader_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchBeastSpHandler ── */
u32 object_read_flags(BattleObject *object);
void start_attack_at_panel(BattleObject *object, AIState *aiState, AIAttackVars *attackVars);
void setup_versioned_attack(u32 version, BattleObject *object, AIState *state, AIAttackVars *vars);
void init_attack_target_nearest_enemy(AIData *aiData, BattleObject *obj, AIState *aiState, AIAttackVars *attackVars);

/* The scripts of this enemy: byte offsets into off_8115A20 (aiAttack_selectPanelScriptAndStart_8115A2C,
 * ai_setupVersionedAttack, ai_initAttackTargetNearestEnemy) */
enum { SCRIPT_ATTACK_PANEL = 0, SCRIPT_VERSIONED_ATTACK = 4, SCRIPT_ATTACK_NEAREST = 8 };

enum { OBJECT_FLAG_NO_SCRIPT = 0x8000 };

/* Run the enemy's script, unless the object has the flag that suppresses it. */
static void dispatch_beast_sp_handler(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack) {
    if (object_read_flags(object) & OBJECT_FLAG_NO_SCRIPT) {
        return;
    }
    switch (ai_state->ScriptId) {
    case SCRIPT_ATTACK_PANEL:
        start_attack_at_panel(object, ai_state, attack);
        break;
    case SCRIPT_VERSIONED_ATTACK:
        setup_versioned_attack(ai_data->Version_16, object, ai_state, attack);
        break;
    case SCRIPT_ATTACK_NEAREST:
        init_attack_target_nearest_enemy(ai_data, object, ai_state, attack);
        break;
    default: /* no such script in the table */
        break;
    }
}

/* ai_dispatchBeastSpHandler(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) */
Next ai_dispatchBeastSpHandler(void) {
    dispatch_beast_sp_handler(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_selectPanelScriptAndStart_8115A2C ── */
u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_aiAttack_selectPanelScriptAndStart_8115A2C(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

FrontDirection front_direction_of(BattleObject *obj);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);

enum {
    PANEL_MASK_ALLIANCE_0 = 0x8000000,     /* panel flag tested for alliance 0 */
    PANEL_MASK_OTHER_ALLIANCE = 0x4000000, /* panel flag tested for any other alliance */
    SCRIPT_PANEL_CLEAR = 4,                /* AI script when the tested flag is not set */
    SCRIPT_PANEL_FLAGGED = 8,              /* AI script when the tested flag is set */
    ATTACK_STEP_TIMER_FRAMES = 0xF0,
    PANEL_ATTACK_ACTION = 9 /* action started through object_setAttack0 */
};

/* Look at the panel in front of the object and pick the AI script from its alliance-dependent status
 * flag, then set the attack step timer and start the attack. */
void start_attack_at_panel(BattleObject *object, AIState *aiState, AIAttackVars *attackVars) {
    u32 facing = front_direction_of(object).facing_multiplier;
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 panelFlags = find_panel_parameters(facing + panelX, panelY).flags;

    u32 mask = (object->Alliance == 0) ? PANEL_MASK_ALLIANCE_0 : PANEL_MASK_OTHER_ALLIANCE;
    u32 scriptId = ((panelFlags & mask) != 0) ? SCRIPT_PANEL_FLAGGED : SCRIPT_PANEL_CLEAR;

    aiState->ScriptId = scriptId;
    /* the timer is written as a whole word, which also clears the halfword after it */
    *(u32 *)&attackVars->StepTimer = ATTACK_STEP_TIMER_FRAMES;

    call_object_setAttack0_aiAttack_selectPanelScriptAndStart_8115A2C(PANEL_ATTACK_ACTION, object);
}

/* aiAttack_selectPanelScriptAndStart_8115A2C: r5 = object, r6 = AI state, r7 = attack vars. */
Next aiAttack_selectPanelScriptAndStart_8115A2C(void) {
    start_attack_at_panel(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_setupVersionedAttack ── */
u32 set_attack_zero(u32 attack, BattleObject *object);
MoveToPanelResult genericAI_movementRelated(BattleObject *object, AIAttackVars *vars);

enum {
    VERSIONED_ATTACK_ACTION = 0x0B, /* action state the enemy is put into */
    VERSIONED_ATTACK_VARIANT = 2,
    VERSIONED_ATTACK_BOOST = 0x12,
    VERSIONED_ATTACK_CYCLES = 0x13,
    VERSIONED_ATTACK_PARAM = 3,
};

/* ai_setupVersionedAttack (0x08115A5C): when the AI data has a version, set the
 * attack timing and callbacks, start the attack, and run the movement helper.
 * Always marks the AI state as running the attack script. */
void setup_versioned_attack(u32 version, BattleObject *object, AIState *state, AIAttackVars *vars) {
    if (version != 0) {
        /* Attack duration comes from the per-version table. */
        vars->AttackDuration = byte_8115998[version];
        vars->AttackVariant = VERSIONED_ATTACK_VARIANT;
        vars->AttackBoost2 = VERSIONED_ATTACK_BOOST;
        vars->TimerOrCycles = VERSIONED_ATTACK_CYCLES;

        /* Version is never 0 on this path, so the panel callback is always
         * ai_pickPanelInFrontOfEnemies; the alternate callback is unreachable. */
        vars->PanelChooseCallback = A_ai_pickPanelInFrontOfEnemies + 1;
        vars->ScratchVarWord = VERSIONED_ATTACK_PARAM;
        vars->AiAttackParamWord = VERSIONED_ATTACK_PARAM;

        set_attack_zero(VERSIONED_ATTACK_ACTION, object);
        genericAI_movementRelated(object, vars);
    }

    state->ScriptId = AI_SCRIPT_ATTACK;
}

/* ai_setupVersionedAttack(r4 = AI data, r5, r6 = AI state, r7 = attack vars) -> r1 */
Next ai_setupVersionedAttack(void) {
    u32 saved_lr = LR;
    /* r1 holds the version unless the movement helper leaves something else there */
    R1 = G(AIData, R4)->Version_16;
    setup_versioned_attack(R1, G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── ai_initAttackTargetNearestEnemy ── */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

enum { NEAREST_ENEMY_ATTACK_ACTION = 0xA, NEAREST_ENEMY_SCRIPT = 4 };

/* Set up an AI attack aimed at the nearest enemy: load the timing and damage for this
 * AI version, pick the target, then start the attack script. */
void init_attack_target_nearest_enemy(AIData *aiData, BattleObject *obj, AIState *aiState, AIAttackVars *attackVars) {
    u32 version = aiData->Version_16;

    /* per-version attack parameters */
    attackVars->StepTimer = byte_811599E[version];
    attackVars->ChargeCycles = byte_81159A4[version];
    attackVars->AttackDuration = byte_81159AA[version];
    attackVars->DamageAndExtraDamage = byte_8115980[version];
    attackVars->PanelChooseCallback = obj->ExtraWord60;

    /* target the closest object of the opposing alliance */
    attackVars->TargetObjectPtr = find_closest_enemy(obj->Alliance ^ 1, obj).object;
    set_object_attack(obj, NEAREST_ENEMY_ATTACK_ACTION, 0);
    aiState->ScriptId = NEAREST_ENEMY_SCRIPT;
}

/* ai_initAttackTargetNearestEnemy(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) */
Next ai_initAttackTargetNearestEnemy(void) {
    init_attack_target_nearest_enemy(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_pickPanelInFrontOfEnemies ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex);
PickedPanel_sub_8015C48 pickRandomPanel(BattleObject *object);
PositiveRngResult step_positive_rng(void);

enum {
    FRONT_PANEL_FIRST_NAME_ID = 1, /* every virus and navi */
    FRONT_PANEL_LAST_NAME_ID = 0xAE,
    FRONT_PANEL_HIGHEST_HP = 0xFFFF,
    FRONT_PANEL_LIST_SIZE = 8
};
/* A listed panel: y in the high four bits, x in the low ones */
enum { FRONT_PANEL_Y_SHIFT = 4, FRONT_PANEL_X_MASK = 7 };

static u32 pack_listed_panel(u32 x, u32 y) {
    return x | y << FRONT_PANEL_Y_SHIFT;
}

/* List the free panels in front of the weakest others of the object's side. Returns their number. */
static u32 list_panels_in_front(BattleObject *object, BattleObject *const *others, u32 other_count, u8 *panels) {
    u32 direction = front_direction_of(object).facing_multiplier;
    u32 lowest_hp = FRONT_PANEL_HIGHEST_HP;
    u32 count = 0;
    for (u32 i = 0; i < other_count; i++) {
        const BattleObject *other = others[i];
        if (other == object) {
            continue;
        }
        u32 x = other->PanelX + direction;
        PanelParamPair flags = get_alliance_dependent_panel_param_args(front_panel_filters, object);
        u32 checked_index;
        if (test_panel_with_checked_index(x, other->PanelY, flags.param, flags.args, &checked_index).check.result ==
                0 ||
            other->HP > lowest_hp) {
            continue;
        }
        if (other->HP < lowest_hp) {
            lowest_hp = other->HP;
            count = 0;
        }
        panels[count++] = pack_listed_panel(x, other->PanelY);
    }
    return count;
}

/* Take every entry of this panel out of the list. Returns the new number of panels. */
static u32 remove_panel(u8 *panels, u32 count, u32 panel) {
    u32 kept = 0;
    for (u32 i = 0; i < count; i++) {
        if (panels[i] != panel) {
            panels[kept++] = panels[i];
        }
    }
    return kept;
}

/* Pick a panel in front of the weakest other object of this side, where the object does not stand yet; x is 0 when it
 * already stands on the only one. Without such a panel, pick any free one. others: room for the objects of one side. */
static AiPanelPosition pick_panel_in_front_of_enemies(BattleObject *object, BattleObject **others) {
    u8 panels[FRONT_PANEL_LIST_SIZE];
    u32 other_count =
        collect_enemies_in_name_range(others, FRONT_PANEL_FIRST_NAME_ID, FRONT_PANEL_LAST_NAME_ID, object->Alliance);
    u32 count = list_panels_in_front(object, others, other_count, panels);
    if (count == 0) {
        PickedPanel_sub_8015C48 any = pickRandomPanel(object);
        return (AiPanelPosition){any.x, any.y};
    }
    u32 own_panel = pack_listed_panel(object->PanelX, object->PanelY);
    count = remove_panel(panels, count, own_panel);
    if (count == 0) {
        return (AiPanelPosition){0, own_panel};
    }
    u32 panel = panels[step_positive_rng().value % count];
    return (AiPanelPosition){panel & FRONT_PANEL_X_MASK, panel >> FRONT_PANEL_Y_SHIFT};
}

/* ai_pickPanelInFrontOfEnemies(r5 = battle object, r7 = list for the objects) -> r0 = x, r1 = y */
Next ai_pickPanelInFrontOfEnemies(void) {
    AiPanelPosition panel = pick_panel_in_front_of_enemies(G(BattleObject, R5), G(BattleObject *, R7));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── ai_setExtraVar24 ── */
enum { AI_SECOND_EXTRA_VAR_VALUE = 24 };

/* Set the battle object's second extra variable. */
void set_extra_var_24(BattleObject *battleObject) {
    battleObject->ExtraWord64 = AI_SECOND_EXTRA_VAR_VALUE;
}

Next ai_setExtraVar24(void) {
    set_extra_var_24(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
