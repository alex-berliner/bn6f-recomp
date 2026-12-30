/*
 * dat31.c: readable functions of bn6f dat31.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_dispatchHitElementHandler_810C448 ── */
/* aiAttack_dispatchHitElementHandler_810C448: run the handler for this attack's hit element.
 * The attack's HitElement byte is a byte offset into the handler table (unscaled). */

u32 attack_begin_or_end(BattleObject *obj, AIAttackVars *attack);
void spawn_attack_effect_and_hit(BattleObject *actor);
HitElementCheck apply_hit_element_if_flagged(BattleObject *battleObject, AIAttackVars *attackVars);
u32 end_attack_if_frame_flagged(BattleObject *object);

/* Byte offsets of the handlers in the hit element table. */
enum {
    HIT_HANDLER_BEGIN_ATTACK = 0,
    HIT_HANDLER_SPAWN_EFFECT = 4,
    HIT_HANDLER_APPLY_ON_FRAME_FLAG = 8,
    HIT_HANDLER_END_ON_FRAME_FLAG = 12
};

/* Calls the handler chosen by the attack's hit element. handlerValue and frameSprite
 * are written only when the chosen handler produces them; otherwise they keep what
 * the handler left there. */
static void dispatch_hit_element(BattleObject *object, AIAttackVars *attackVars, u32 *handlerValue, u32 *frameSprite) {
    switch (attackVars->HitElement) {
    case HIT_HANDLER_BEGIN_ATTACK:
        *handlerValue = attack_begin_or_end(object, attackVars);
        break;
    case HIT_HANDLER_SPAWN_EFFECT:
        spawn_attack_effect_and_hit(object);
        break;
    case HIT_HANDLER_APPLY_ON_FRAME_FLAG: {
        HitElementCheck check = apply_hit_element_if_flagged(object, attackVars);
        *handlerValue = check.triggerMask;
        *frameSprite = (uintptr_t)check.sprite;
        break;
    }
    case HIT_HANDLER_END_ON_FRAME_FLAG:
        *handlerValue = end_attack_if_frame_flagged(object);
        break;
    default:
        /* not a hit element of the table */
        break;
    }
}

/* aiAttack_dispatchHitElementHandler_810C448(r5 = object, r6 = AI data, r7 = attack vars) -> r1, r3 */
Next aiAttack_dispatchHitElementHandler_810C448(void) {
    u32 returnAddress = LR;
    dispatch_hit_element(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    LR = returnAddress;
    RETURN_TO_CALLER();
}

/* ── battle_attackStartAnim1WaitFrameFlag_810C46C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool object_can_move(BattleObject *object);
/* generated wrapper: object_canMove calls its typed function object_can_move directly (C values, no guest registers) */
static inline bool call_object_canMove(BattleObject *object) {
    bool result = object_can_move(object);
    return result == 0;
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_sub_810C46C(u32 flagBits, BattleObject *object) {
    return object_set_flag1(flagBits, object).flags;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    HIT_FRAME_FLAG = 0x80,       /* sprite frame flag on which the attack latches */
    ATTACK_START_SOUND = 0xC9,   /* sound effect played when the attack begins */
    ATTACK_COUNTER_FRAMES = 0x1E /* counter window opened by the attack */
};

/* Begin an attack if the object is free to move: lock sliding, set the attack
 * flags, play the attack sound and start the attack animation. If it cannot
 * move, end the attack state instead. If the attack is already running, latch
 * the hit element when the sprite frame has the hit flag set. */
static u32 start_attack_or_end(BattleObject *obj, u32 previous_data_address, AIAttackVars *attack) {
    BattleObject *object = obj; /* the callers pass the object as an address */
    u32 result;

    if (attack->AttackElement != 0) {
        struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
        if (frame.attr_flags & HIT_FRAME_FLAG) {
            attack->StepAndInitFlag = AI_ATTACK_STEP_START;
        }
        result = HIT_FRAME_FLAG;
        return result;
    }

    if (call_object_canMove(obj)) {
        /* The first word of the exit result is what the caller gets back. */
        ExitAttackResult ended;
        ended = exit_attack_state_object_exitAttackState(object);
        result = ended.ai_or_collision_data;
        return result;
    }

    attack->AttackElement = 1;
    call_object_setFlag1_sub_810C46C(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* The flags left by the second update are the sound call's second argument. */
    u32 object_flags = call_object_setFlag1_sub_810C46C(1 << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);

    play_sound_effect(ATTACK_START_SOUND, object_flags);

    CounterResult counter = set_counter_time(ATTACK_COUNTER_FRAMES, object, previous_data_address);
    object->CurAnim = 1;
    result = counter.actor_type_or_mask;
    return result;
}

/* The same attack step for callers that only use its return value. */
u32 attack_begin_or_end(BattleObject *obj, AIAttackVars *attack) {
    return start_attack_or_end(obj, 0, attack);
}

/* battle_attackStartAnim1WaitFrameFlag_810C46C(r5 = object, r7 = AI attack vars) */
Next battle_attackStartAnim1WaitFrameFlag_810C46C(void) {
    u32 result = start_attack_or_end(G(BattleObject, R5), R3, G(AIAttackVars, R7));
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnEffectAndHitObject_810C4B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1;
} call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){R0, R1};
}

typedef struct {
    BattleObject *r5;
    AIAttackVars *r7;
} call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){G(BattleObject, R5), G(AIAttackVars, R7)};
}

typedef struct {
    u32 r1, r2, r3, r5;
    AIAttackVars *r7;
} call_battle_spawnObject3COnPanel_result;
/* register form: generated wrapper: battle_spawnObject3COnPanel has no typed C interface yet */
static inline call_battle_spawnObject3COnPanel_result call_battle_spawnObject3COnPanel(u32 r0, u32 r1, u32 r2, u32 r3,
                                                                                       u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnObject3COnPanel);
    return (call_battle_spawnObject3COnPanel_result){R1, R2, R3, R5, G(AIAttackVars, R7)};
}

/* aiAttack_spawnEffectAndHitObject_810C4B4: 0810C4B4-0810C4EE THUMB, bn6f dat31.s:109.
 * Sets the actor's animation to 2, spawns an effect object on its panel
 * (effect ID depends on alliance XOR direction flip), then spawns the hit
 * object on the same panel with the effect's attack vars' damage and sets
 * the hit element to 8. The wrappers leave r1/r3/r5 (and r7) as the
 * original returns them. */
void spawn_attack_effect_and_hit(BattleObject *actor) {
    actor->CurAnim = CUR_ANIM_SETTLE;

    /* Effect object, spawned at the actor's panel. */
    call_object_getCoordinatesForPanels_result coords =
        call_object_getCoordinatesForPanels(actor->PanelX, actor->PanelY);

    u32 side = actor->Alliance ^ actor->DirectionFlip;
    u32 effectId = (side << 8) + 0x61;
    call_spawn_t1_0x0_EffectObject_result effect = call_spawn_t1_0x0_EffectObject(coords.r0, coords.r1, 0, effectId);

    /* The effect call returns the actor (r5) and attack vars (r7) used below. */
    BattleObject *hitActor = effect.r5;
    AIAttackVars *hitAttackVars = effect.r7;

    /* Hit object, spawned on the same panel with the attack's damage. */
    u32 panelX = hitActor->PanelX;
    u32 panelY = hitActor->PanelY;
    u32 damage = hitAttackVars->DamageAndExtraDamage;
    call_battle_spawnObject3COnPanel_result hit =
        call_battle_spawnObject3COnPanel(panelX, panelY, 0, 0x10u << 16, 0x10000, (u32)(uintptr_t)hitActor, damage);

    /* Store the hit element through the attack vars the hit call returned (r7). */
    hit.r7->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

Next aiAttack_spawnEffectAndHitObject_810C4B4(void) {
    /* The wrappers overwrite r4 and r6, but the original pushes and pops them,
     * so put back the entry values. */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    spawn_attack_effect_and_hit(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_setAnim3OnFrameBit80_810C4EE ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    FRAME_FLAG_ATTACK_TRIGGER = 0x80, /* bit of the frame's attribute flags that sets off the attack */
    TRIGGERED_HIT_ELEMENT = 0xC       /* hit element this attack takes on the flagged frame */
};

/* Waits for the flagged frame of the object's animation. On that frame, switches the object
 * to animation 3 and sets the attack's hit element. */
HitElementCheck apply_hit_element_if_flagged(BattleObject *battleObject, AIAttackVars *attackVars) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)battleObject);

    if (frame.attr_flags & FRAME_FLAG_ATTACK_TRIGGER) {
        battleObject->CurAnim = CUR_ANIM_ANIM_WAIT;
        attackVars->HitElement = TRIGGERED_HIT_ELEMENT;
    }
    return (HitElementCheck){FRAME_FLAG_ATTACK_TRIGGER, frame.sprite};
}

Next battle_setAnim3OnFrameBit80_810C4EE(void) {
    HitElementCheck check = apply_hit_element_if_flagged(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = check.triggerMask;
    RETURN_TO_CALLER();
}

/* ── battle_attackEndOnFrameFlag_810C508 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    ATTACK_END_FRAME_FLAG = 0x80 /* frame attribute bit that marks where the attack ends */
};

typedef struct {
    u32 flag_or_ai_data;   /* the tested frame flag, or what leaving the attack state returns */
    u32 sprite_or_ai_data; /* the object's sprite, updated by leaving the attack state */
} FrameFlagAttackEndResult;

/* Ends the attack state of an object whose current animation frame carries the attack-end flag. */
static FrameFlagAttackEndResult end_attack_on_flagged_frame(BattleObject *object) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
    FrameFlagAttackEndResult result;
    result.sprite_or_ai_data = (uintptr_t)frame.sprite;

    if ((frame.attr_flags & ATTACK_END_FRAME_FLAG) == 0) {
        result.flag_or_ai_data = ATTACK_END_FRAME_FLAG;
        return result;
    }

    /* Stop the current animation, clear the glide-end flag, then leave the attack state. */
    object->CurAnim = 0;
    clear_object_flags(OBJ_CLEAR_FLAG_GLIDE_END, object);
    ExitAttackResult exit_view;
    exit_view = exit_attack_state_object_exitAttackState(object);

    result.flag_or_ai_data = exit_view.ai_or_collision_data;
    result.sprite_or_ai_data = (result.sprite_or_ai_data & exit_view.keep_mask) | exit_view.ai_data;
    return result;
}

/* Entry point for other C code; the two attack data arguments are not used. */
u32 end_attack_if_frame_flagged(BattleObject *object) {
    return end_attack_on_flagged_frame(object).flag_or_ai_data;
}

Next battle_attackEndOnFrameFlag_810C508(void) {
    FrameFlagAttackEndResult result = end_attack_on_flagged_frame(G(BattleObject, R5));
    R1 = result.flag_or_ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_callAttackHandlerByVarsByte_810C524 ── */
/* Run the current attack's step handler, chosen by the attack variables' HitElement byte.
 * The byte is a raw byte offset into the handler table at off_810C538, not scaled by 4. */

AttackStepResult_battle_startSlideToChosenPanel_810C544 attack_choose_and_reserve_panel(u32 sound_arg,
                                                                                        BattleObject *obj, u32 entry_r6,
                                                                                        AIAttackVars *vars);
SlideStepResult_sub_810C604 advance_attack_step_sub_810C604(BattleObject *obj, AIAttackVars *attack,
                                                            CollisionPanelsResult *panels);
u32 step_sliding_object(BattleObject *object, Rec_step_sliding_object_attackVars *attackVars);

/* Byte offsets of the handlers in the table */
enum { HANDLER_START_SLIDE = 0, HANDLER_SLIDE_TO_FUTURE_PANEL = 4, HANDLER_MOVE_X_AND_REVERSE = 8 };

/* How the handler's second result combines with what its callees left behind */
typedef struct {
    u32 keep_mask; /* bits that stay as the callees left them */
    u32 value;     /* bits the handler produces */
} HandlerSecondResult;

static HandlerSecondResult dispatch_hit_element_sub_810C524(u32 sound_arg, BattleObject *obj, u32 slide_context,
                                                            AIAttackVars *attack_vars) {
    HandlerSecondResult second = {~0u, 0};

    switch (attack_vars->HitElement) {
    case HANDLER_START_SLIDE: {
        AttackStepResult_battle_startSlideToChosenPanel_810C544 outcome =
            attack_choose_and_reserve_panel(sound_arg, obj, slide_context, attack_vars);
        if (outcome.has_dx) {
            second.keep_mask = 0;
            second.value = outcome.dx;
        }
        break;
    }
    case HANDLER_SLIDE_TO_FUTURE_PANEL: {
        CollisionPanelsResult panels = {0};
        SlideStepResult_sub_810C604 step = advance_attack_step_sub_810C604(obj, attack_vars, &panels);
        second.keep_mask = ~panels.done_mask & step.timing_keep_mask;
        second.value = (panels.delta_y & step.timing_keep_mask) | step.timing_value | step.exit.ai_or_collision_data;
        break;
    }
    case HANDLER_MOVE_X_AND_REVERSE:
        second.keep_mask = 0;
        second.value = step_sliding_object(obj, (Rec_step_sliding_object_attackVars *)attack_vars);
        break;
    default: /* past the table: out of domain */
        break;
    }
    return second;
}

Next battle_callAttackHandlerByVarsByte_810C524(void) {
    u32 return_addr = LR;
    HandlerSecondResult second = dispatch_hit_element_sub_810C524(R2, G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R1 = (R1 & second.keep_mask) | second.value;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_startSlideToChosenPanel_810C544 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r1, r4;
    bool z, n;
} call_object_canMove_result_sub_810C544;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_810C544 call_object_canMove_sub_810C544(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_810C544){R1, R4, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r4, r5, r6, r7, r10;
} call_PlaySoundEffect_result_sub_810C544;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810C544 call_PlaySoundEffect_sub_810C544(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810C544){R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r4, r6, r7;
    bool z, n, c, v;
} call_object_updateCollisionData_result;
/* register form: generated wrapper: object_updateCollisionData has no typed C interface yet */
static inline call_object_updateCollisionData_result call_object_updateCollisionData(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_updateCollisionData);
    return (call_object_updateCollisionData_result){
        R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r3;
} call_object_getPanelParameters_result_sub_810C544;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_sub_810C544 call_object_getPanelParameters_sub_810C544(u32 r0,
                                                                                                           u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_sub_810C544){R0, R3};
}

typedef struct {
    u32 r3;
    bool c, v;
} call_object_reservePanel_result_sub_810C544;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_810C544 call_object_reservePanel_sub_810C544(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_810C544){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_sub_810C544(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

/* register form: generated wrapper: object_setPanelAlliance has no typed C interface yet */
static inline void call_object_setPanelAlliance(u32 r0, u32 r1, u32 r2, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    GUEST_CALL(object_setPanelAlliance);
}

/* register form: generated wrapper: object_setPanelAllianceTimerLong has no typed C interface yet */
static inline void call_object_setPanelAllianceTimerLong(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_setPanelAllianceTimerLong);
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_object_exitAttackState_result_sub_810C544;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_810C544 call_object_exitAttackState_sub_810C544(u32 r5, u32 r6,
                                                                                                     u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_810C544){
        R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battle_startSlideToChosenPanel_810C544: attack step. Picks a target panel with the AI callback, reserves the panel,
 * then either starts the move (sets velocity, animation 4) or ends the attack state.
 * Entry: r2 = sound argument, r5 = battle object, r6 = entry value passed on to exit,
 * r7 = AI attack vars. r1 is the dx value only on the attack path; elsewhere it is the
 * value the last callee left. */

#define PANEL_PARAM_ALLIANCE_BIT       0x20u
#define PANEL_PARAM_USE_OWN_PANEL_MASK 0x0F880080u

typedef struct {
    u32 panel_x; /* r0 returned by the panel-choice callback */
    u32 panel_y; /* r1 returned by the panel-choice callback */
    u32 r6;      /* r6 the callback left; the exit path passes it on */
} PanelChoice_sub_810C544;

/* register form: a call through a code address (mov lr, pc; bx r1); no wrapper covers it.
 * r0 = target object pointer, r1 = callback address. Returns r0, r1 and the r6 the callee left. */
static PanelChoice_sub_810C544 call_panel_choose_callback(u32 target_object, u32 callback) {
    R0 = target_object;
    R1 = callback;
    GUEST_CALL_ADDR(callback);
    return (PanelChoice_sub_810C544){R0, R1, R6};
}

/* Object cannot move, or no panel was chosen: clear HasMoved and leave the attack state. */
static AttackStepResult_battle_startSlideToChosenPanel_810C544 end_attack_state(u32 obj, u32 r6_value,
                                                                                AIAttackVars *vars) {
    vars->AttackSucceeded = 0;
    call_object_exitAttackState_sub_810C544(obj, r6_value, (uintptr_t)vars);
    return (AttackStepResult_battle_startSlideToChosenPanel_810C544){false, 0};
}

/* Mark the panel the object will move onto, then reserve it. */
static void reserve_future_panel(BattleObject *obj, u32 panel_x, u32 panel_y) {
    obj->FuturePanelX = panel_x;
    obj->FuturePanelY = panel_y;
    call_object_reservePanel_sub_810C544(panel_x, panel_y, (uintptr_t)obj);
}

AttackStepResult_battle_startSlideToChosenPanel_810C544 attack_choose_and_reserve_panel(u32 sound_arg,
                                                                                        BattleObject *obj, u32 entry_r6,
                                                                                        AIAttackVars *vars) {
    u32 current_r6 = entry_r6; /* r6 as the callees leave it */

    if (call_object_canMove_sub_810C544((uintptr_t)obj).z) {
        return end_attack_state((uintptr_t)obj, current_r6, vars);
    }

    current_r6 = call_PlaySoundEffect_sub_810C544(0xC8, sound_arg).r6;
    current_r6 = call_object_updateCollisionData(0x35, 2, 3, (uintptr_t)obj).r6;

    /* Ask the AI callback which panel to target. */
    PanelChoice_sub_810C544 choice =
        call_panel_choose_callback((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback);
    current_r6 = choice.r6;
    if (choice.panel_x == 0) {
        return end_attack_state((uintptr_t)obj, current_r6, vars);
    }
    vars->TargetPanelX = choice.panel_x;
    vars->TargetPanelY = choice.panel_y;

    /* Column on the far side of the field for this object's alliance. */
    u32 own_column = (obj->Alliance ^ 1u) * 5u + 1u;
    bool reserve_own_panel = (choice.panel_x == own_column);
    if (!reserve_own_panel) {
        u32 target_x = vars->TargetPanelX;
        u32 target_y = vars->TargetPanelY;
        u32 target_params = call_object_getPanelParameters_sub_810C544(target_x, target_y).r0;
        reserve_own_panel = (target_params & PANEL_PARAM_USE_OWN_PANEL_MASK) != 0;
    }

    if (reserve_own_panel) {
        reserve_future_panel(obj, obj->PanelX, obj->PanelY);
        vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    } else {
        reserve_future_panel(obj, vars->TargetPanelX, vars->TargetPanelY);
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    call_object_setFlag1_sub_810C544(OBJECT_FLAGS_CANNOT_SLIDE, (uintptr_t)obj);

    /* If the future panel's alliance bit does not match this object, claim the panel. */
    u32 future_x = obj->FuturePanelX;
    u32 future_y = obj->FuturePanelY;
    u32 future_params = call_object_getPanelParameters_sub_810C544(future_x, future_y).r0;
    u32 alliance = obj->Alliance;
    if ((future_params & PANEL_PARAM_ALLIANCE_BIT) != PANEL_PARAM_ALLIANCE_BIT * alliance) {
        call_object_setPanelAlliance(future_x, future_y, alliance, (uintptr_t)vars);
        call_object_setPanelAllianceTimerLong(future_x);
    }

    /* Attack: set the horizontal velocity toward the target column. */
    u32 dx = vars->TargetPanelX - obj->PanelX;
    u32 scratch = vars->ScratchVarWord;
    vars->StepTimer = scratch;
    vars->ChargeCycles = scratch >> 1;
    u32 speed_quotient = (u32)bios_divide(0x28u << 16, scratch).quotient;
    obj->XVelocity = speed_quotient * dx;
    obj->CurAnim = CUR_ANIM_DESPAWN;
    return (AttackStepResult_battle_startSlideToChosenPanel_810C544){true, dx};
}

/* battle_startSlideToChosenPanel_810C544(r2 = sound arg, r5 = object, r6 = entry r6, r7 = attack vars) */
Next battle_startSlideToChosenPanel_810C544(void) {
    /* The original pushes and pops r4, r6 and r7, so undo any changes the callees made. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    AttackStepResult_battle_startSlideToChosenPanel_810C544 step =
        attack_choose_and_reserve_panel(R2, G(BattleObject, R5), R6, G(AIAttackVars, R7));
    /* Only the attack path sets r1 = dx; elsewhere keep the r1 the last callee left. */
    u32 take_dx = 0u - (u32)step.has_dx;
    R1 = (step.dx & take_dx) | (R1 & ~take_dx);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_810C604 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    COLLISION_FLAG_MASK = 0x0C000000,   /* collision flags that make the object leave its region */
    MOVE_COLLISION_REGION = 1,          /* region taken once off the saved panel, and on landing */
    LANDING_CLEARED_OBJECT_FLAG = 0x40, /* object flag dropped when the move ends */
    LANDING_SELF_TABLE_ARG = 1,
    LANDING_TARGET_TABLE_ARG = 2,
    LANDING_HIT_MODIFIER_BASE = 3,
    KEEP_CALLEE_VALUE = -1 /* all-ones keep mask */
};

/* The two values a step hands back to its callers. An all-ones keep mask (with a
 * value of 0) leaves what the step's calls left there; 0 replaces it with the value. */

/* One frame of a panel-to-panel move: slide the object, count the step timer
 * down, and when it runs out, settle the object on its target panel and end
 * the attack state. */
SlideStepResult_sub_810C604 advance_attack_step_sub_810C604(BattleObject *obj, AIAttackVars *attack,
                                                            CollisionPanelsResult *panels) {
    SlideStepResult_sub_810C604 result = {0};
    CollisionData *collision_data = obj->CollisionDataPtr;
    u32 step_timer;
    u32 charge_cycles;
    u32 future_x;
    u32 future_y;

    /* Standing on a collision-flagged tile: release the old region. */
    if (collision_data->FlagsFromCollision & COLLISION_FLAG_MASK) {
        attack->ScratchPointerOrPanel = obj->PanelXY;
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    /* If the object is on a different panel than before, claim the new region. */
    if (obj->PanelXY != attack->ScratchPointerOrPanel) {
        set_collision_region_object_setCollisionRegion(obj, MOVE_COLLISION_REGION);
    }

    /* Move the object by its horizontal velocity. */
    obj->XCoord += obj->XVelocity;

    /* Halfway through the move, snap the panel bookkeeping to the coordinates. */
    step_timer = attack->StepTimer;
    charge_cycles = attack->ChargeCycles;
    result.timing_value = charge_cycles;
    result.data_value = (uintptr_t)collision_data;
    if (step_timer == charge_cycles) {
        set_panels_from_object(obj);
        *panels = update_collision_panels_object_updateCollisionPanels(obj);
        result.timing_keep_mask = KEEP_CALLEE_VALUE;
        result.timing_value = 0;
        result.data_keep_mask = KEEP_CALLEE_VALUE;
        result.data_value = 0;
    }

    /* Count the step timer down. Keep going while it was not yet zero. */
    attack->StepTimer = step_timer - 1;
    if (step_timer != 0) {
        return result;
    }

    /* Timer expired: land on the target panel and finish the move. */
    future_x = obj->FuturePanelX;
    obj->PanelX = future_x;
    future_y = obj->FuturePanelY;
    obj->PanelY = future_y;
    remove_panel_reserve(future_x, future_y, (uintptr_t)obj);
    set_coordinates_from_panels(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);
    clear_object_flags(LANDING_CLEARED_OBJECT_FLAG, obj);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    set_collision_region_object_setCollisionRegion(obj, MOVE_COLLISION_REGION);
    attack->AttackSucceeded = 1;
    obj->CurAnim = 0;
    update_collision_data(obj, LANDING_HIT_MODIFIER_BASE, LANDING_SELF_TABLE_ARG, LANDING_TARGET_TABLE_ARG);

    /* Leaving the attack state is the last call, so its values are the final ones. */
    result.exit = exit_attack_state_object_exitAttackState(obj);
    result.timing_keep_mask = 0;
    result.timing_value = 0;
    result.data_keep_mask = result.exit.keep_mask;
    result.data_value = result.exit.ai_data;
    return result;
}

/* sub_810C604(r5 = object, r7 = attack vars) -> r1, r3 */
Next sub_810C604(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    SlideStepResult_sub_810C604 result =
        advance_attack_step_sub_810C604(G(BattleObject, R5), G(AIAttackVars, R7), &panels);
    R1 = (R1 & ~panels.done_mask) | panels.delta_y,
    R1 = (R1 & result.timing_keep_mask) | result.timing_value | result.exit.ai_or_collision_data,
    R3 = (R3 & result.data_keep_mask) | result.data_value;
    R4 = caller_r4;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_moveXAndReverseAtStepLimit_810C686 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    REGION_CLEARING_COLLISION_FLAGS = 0xC000000, /* collision flags that take the object out of its region */
    BOUNCE_SOUND = 0xC8                          /* sound effect played when the slide turns around */
};

/* The values the slide step leaves behind for its callers. */

/* One step of a battle object sliding horizontally.
 * Updates its collision region, moves it by its X velocity and counts down the step timer.
 * When the timer equals the charge cycle count, it updates the object's panels,
 * plays a sound and reverses the X velocity. */
u32 step_sliding_object(BattleObject *object, Rec_step_sliding_object_attackVars *attackVars) {
    u32 result;
    CollisionData *collisionData = object->CollisionDataPtr;

    /* On these collision flags, remember the current panel and clear the region there. */
    if (collisionData->FlagsFromCollision & REGION_CLEARING_COLLISION_FLAGS) {
        attackVars->ScratchPointerOrPanel = object->PanelXY;
        clear_collision_region_object_clearCollisionRegion(object);
    }

    /* Restore the collision region unless still on the remembered panel. */
    if (object->PanelXY != attackVars->ScratchPointerOrPanel) {
        set_collision_region_object_setCollisionRegion(object, 1);
    }

    object->XCoord += object->XVelocity;

    u32 stepTimer = attackVars->StepTimer;
    u32 chargeCycles = attackVars->ChargeCycles;

    if (stepTimer == chargeCycles) {
        attackVars->StepTimer = stepTimer + 1;
        set_panels_from_object(object);
        CollisionPanelsResult panels = update_collision_panels_object_updateCollisionPanels(object);
        play_sound_effect(BOUNCE_SOUND, panels.old_x);

        /* Turn around. */
        object->XVelocity = -object->XVelocity;
        attackVars->HitElement = AI_ATTACK_STEP_START;

        result = -1;
    } else {
        attackVars->StepTimer--;

        result = chargeCycles;
    }
    return result;
}

Next battle_moveXAndReverseAtStepLimit_810C686(void) {
    u32 result = step_sliding_object(G(BattleObject, R5), G(Rec_step_sliding_object_attackVars, R7));
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── sub_810C720 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object);
/* generated wrapper: battle_ResetObjectActionState_80165B8 calls its typed function reset_object_action_state_battle_ResetObjectActionState_80165B8 directly (C values, no guest registers) */
static inline void call_battle_ResetObjectActionState_80165B8(BattleObject *object) {
    reset_object_action_state_battle_ResetObjectActionState_80165B8(object);
}

/* Value written to the collision data's stamina damage counter disabler. */
#define STAMINA_COUNTER_DISABLE_VALUE 0xA

/* Disable the object's stamina damage counter, then reset its action state.
 * Returns the value written, which the original leaves in r1 for its caller. */
static u32 disable_stamina_counter_and_reset_action(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    u32 value = STAMINA_COUNTER_DISABLE_VALUE;

    collision->StaminaDamageCounterDisabler = value;
    call_battle_ResetObjectActionState_80165B8(object);
    return value;
}

/* sub_810C720(r5 = battle object) -> r1 */
Next sub_810C720(void) {
    R1 = disable_stamina_counter_and_reset_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchScriptInitHandler_810C72E ── */
void init_sniper_attack(AIData *ai_data, u32 object, AIState *ai_state, AIAttackVars *attack_vars);
void setup_sniper_attack(Rec_setup_sniper_attack_ai_data *ai_data, BattleObject *battle_object, u8 *ai_state,
                         Rec_setup_sniper_attack_attack_vars *attack_vars);
u32 ai_attack_setup(BattleObject *battleObj, AIData *aiData, AIState *aiState, AIAttackVars *attackVars);

enum {
    AI_STATE_OFFSET = 0x80, /* the AI state sits this far into the object's AI data */

    /* script ids: byte offsets into the init handler table */
    SCRIPT_INIT_SNIPER = 0,
    SCRIPT_INIT_CHIP_OR_SETUP = 4,
    SCRIPT_INIT_ATTACK_B_OR_9 = 8
};

/* AI data block with its AI state, layout as this function uses it. */
typedef struct {
    u8 pad_00[AI_STATE_OFFSET];
    AIState State;
} AIDataWithState_aiAttack_dispatchScriptInitHandler_810C72E;

/* Start the attack script for an object: its AI state's script id picks the
 * init handler. */
static void run_attack_script_init(BattleObject *object, AIAttackVars *attack_vars) {
    AIData *ai_data = object->AIDataPtr;
    AIState *ai_state = &((AIDataWithState_aiAttack_dispatchScriptInitHandler_810C72E *)ai_data)->State;

    switch (ai_state->ScriptId) {
    case SCRIPT_INIT_SNIPER:
        init_sniper_attack(ai_data, (uintptr_t)object, ai_state, attack_vars);
        break;
    case SCRIPT_INIT_CHIP_OR_SETUP:
        setup_sniper_attack((Rec_setup_sniper_attack_ai_data *)ai_data, object, (u8 *)ai_state,
                            (Rec_setup_sniper_attack_attack_vars *)attack_vars);
        break;
    case SCRIPT_INIT_ATTACK_B_OR_9:
        ai_attack_setup(object, ai_data, ai_state, attack_vars);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
}

/* aiAttack_dispatchScriptInitHandler_810C72E: dispatch to the attack script init handler for object r5.
 * Nothing is returned; r1, r3, r5, r8-r12 are left by the handler. */
Next aiAttack_dispatchScriptInitHandler_810C72E(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    run_attack_script_init(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_initSniperAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_attack_zero(u32 attack, u32 object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_object_initSniperAttack(u32 attack, u32 object) {
    set_attack_zero(attack, object);
}

enum {
    SNIPER_ATTACK_ACTION = 9 /* action state handed to object_setAttack0 */
};

/* Start a Sniper style attack: load the first step timer for this enemy version,
 * set up the object's attack and switch the AI to the wait script. */
void init_sniper_attack(AIData *ai_data, u32 object, AIState *ai_state, AIAttackVars *attack_vars) {
    u8 version = ai_data->Version_16;

    /* One step timer per version: 120, 100, 80, 60, 60, 60 */
    attack_vars->StepTimer = byte_810C770[version];

    call_object_setAttack0_object_initSniperAttack(SNIPER_ATTACK_ACTION, object);

    ai_state->ScriptId = AI_SCRIPT_WAIT;
}

/* object_initSniperAttack(r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars)
 * -> r1 as left by object_setAttack0 */
Next object_initSniperAttack(void) {
    init_sniper_attack(G(AIData, R4), R5, G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_useChipOrSetupAttack0A_810C776 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r3, r4, r5, r6, r8, r9, r10, r11, r12;
} call_battle_useSelectedChip_result;
/* register form: generated wrapper: battle_useSelectedChip has no typed C interface yet */
static inline call_battle_useSelectedChip_result call_battle_useSelectedChip(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_useSelectedChip);
    return (call_battle_useSelectedChip_result){R0, R1, R3, R4, R5, R6, R8, R9, R10, R11, R12};
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_810C776(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct {
    u32 r1, r2;
    bool c, v;
} call_object_setAttack0_result_sub_810C776;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_sub_810C776 call_object_setAttack0_sub_810C776(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_sub_810C776){R1, R2, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Sniper attack setup. Clears the object's extra vars and uses the selected chip. If no chip
 * was used, it arms the panel-choose callback, sets the attack scratch value and the attack-0
 * action, then moves the AI to script 8. The chip call returns the object in r5, and the
 * original uses that r5 for the later calls. */
void setup_sniper_attack(Rec_setup_sniper_attack_ai_data *ai_data, BattleObject *battle_object, u8 *ai_state,
                         Rec_setup_sniper_attack_attack_vars *attack_vars) {
    battle_object->ExtraWord60 = 0;

    call_battle_useSelectedChip_result chip =
        call_battle_useSelectedChip((uintptr_t)battle_object, (uintptr_t)attack_vars);
    if (chip.r0 != 0) {
        return; /* a chip was used, so there is nothing more to set up */
    }

    /* The original reuses r5 as returned by the chip call for the calls below */
    u32 object = chip.r5;

    attack_vars->PanelChooseCallback = A_battle_chooseFrontOrBackPanel_810C850 + 1;

    /* Shift by 1 if the object has any of the 0xA000 flag bits set, else by 0 */
    u32 shift = (call_object_getFlag_sub_810C776(object) & 0xA000) != 0;

    /* Per-version value from the byte table (off_810C7AC holds the address A_byte_810C7B0) */
    u32 version = ai_data->Version_16;
    u32 scratch_value = byte_810C7B0[version] << shift;
    attack_vars->ScratchVar = scratch_value;

    call_object_setAttack0_sub_810C776(0xA, object);
    *ai_state = AI_SCRIPT_ATTACK;
}

Next battle_useChipOrSetupAttack0A_810C776(void) {
    setup_sniper_attack(G(Rec_setup_sniper_attack_ai_data, R4), G(BattleObject, R5), G(u8, R6),
                        G(Rec_setup_sniper_attack_attack_vars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiSetAttackBOrAttack9_810C7B6 ── */
/* Attack setup of the AI routine at 0810C7B6 (bn6f dat31.s). */

NonzeroParamSum find_nonzero_params(u32 offset, u32 sum_in, u32 r2_in, BattleObject *battle_object, AIData *entry_r4,
                                    AIState *entry_r6, AIAttackVars *entry_r7);
u32 set_attack_zero(u32 attack, u32 object);
u32 object_read_flags(BattleObject *object);

#define FLAG_MASK_DOUBLE_TIMER 0xA000u /* battle object flag bits that double the step timer */

enum {
    SHIFT_LIMIT = 32,            /* shifting a word this far or further gives 0 */
    ACTOR_SCAN_SUM_START = 0x25, /* starting sum handed to the actor scan */
    ACTOR_SCAN_THIRD_ARG = 0x2A, /* third argument of the actor scan */
    ATTACK_TIMED_STEP = 9,       /* attack queued together with the step timer */
    ATTACK_WITH_DAMAGE = 11      /* attack queued together with the damage values */
};

/* ARM register shifts use only the low byte of the amount and give 0 for 32 and up. */
static u32 lsl_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= SHIFT_LIMIT) {
        return 0;
    }
    return value << amount;
}

/* Shared tail (entry loc_810C7F4): set the attack step timer from the AI version's table
 * entry, doubled when shift is 1, queue attack 9, then set the AI script to wait.
 * Returns that script id. */
static u32 set_step_timer_and_script(AIData *aiData, BattleObject *battleObj, AIState *aiState,
                                     AIAttackVars *attackVars, u32 shift) {
    u32 baseTimer = byte_810C814[aiData->Version_16];

    attackVars->StepTimer = lsl_reg(baseTimer, shift);
    set_attack_zero(ATTACK_TIMED_STEP, (uintptr_t)battleObj);
    aiState->ScriptId = AI_SCRIPT_WAIT;
    return AI_SCRIPT_WAIT;
}

/* Taken when ExtraVars is already set or the scan found other actors: clear the current
 * animation, then pick the timer shift from the battle object's flags. */
static u32 set_step_timer_from_flags(AIData *aiData, BattleObject *battleObj, AIState *aiState,
                                     AIAttackVars *attackVars) {
    u32 shift = 0;

    battleObj->CurAnim = 0;
    if ((object_read_flags(battleObj) & FLAG_MASK_DOUBLE_TIMER) != 0) {
        shift = 1;
    }
    return set_step_timer_and_script(aiData, battleObj, aiState, attackVars, shift);
}

/* Attack setup for battle_aiSetAttackBOrAttack9_810C7B6. When the battle object has no ExtraVars yet and no other
 * actor matches the scan, fill in the damage values, queue attack 11 and mark ExtraVars
 * as done (returns 1). */
u32 ai_attack_setup(BattleObject *battleObj, AIData *aiData, AIState *aiState, AIAttackVars *attackVars) {
    NonzeroParamSum scan;

    if (battleObj->ExtraWord60 != 0) {
        return set_step_timer_from_flags(aiData, battleObj, aiState, attackVars);
    }

    /* Count the actors whose first extra word is nonzero. */
    scan = find_nonzero_params(offsetof(BattleObject, ExtraWord60), ACTOR_SCAN_SUM_START, ACTOR_SCAN_THIRD_ARG,
                               battleObj, aiData, aiState, attackVars);

    if (scan.count != 0) {
        return set_step_timer_from_flags(aiData, battleObj, aiState, attackVars);
    }

    /* No other actor matched: set the damage values and queue attack 11. */
    attackVars->Damage = byte_810C81A[aiData->Version_16];
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;
    set_attack_zero(ATTACK_WITH_DAMAGE, (uintptr_t)battleObj);
    battleObj->ExtraWord60 = 1;
    return 1;
}

Next battle_aiSetAttackBOrAttack9_810C7B6(void) {
    u32 aiData = R4;
    u32 aiState = R6;
    u32 attackVars = R7;
    ai_attack_setup(G(BattleObject, R5), G(AIData, aiData), G(AIState, aiState), G(AIAttackVars, attackVars));
    R4 = aiData;
    R6 = aiState;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* The jumper's {lr} is on the guest stack. */
Next loc_810C7F4(void) {
    R0 = set_step_timer_and_script(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R2);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(0);
}

/* ── battle_useSelectedChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r5, r6, r7;
} call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChip;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChip
call_battle_getSelectedChipForUse_800ED90_battle_useSelectedChip(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChip){R0, R1, R2, R3, R5, R6, R7};
}

u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_useSelectedChip(void) {
    return battle_get_chip_use_frame_counter();
}

typedef struct {
    u32 r0, r3, r4, r5, r6, r8, r9, r10, r11, r12;
} call_somethingWriteChipParams_80126E4_result_battle_useSelectedChip;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result_battle_useSelectedChip
call_somethingWriteChipParams_80126E4_battle_useSelectedChip(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result_battle_useSelectedChip){R0, R3, R4,  R5,  R6,
                                                                                 R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r1, r2;
} call_object_setAttack0_result_battle_useSelectedChip;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_useSelectedChip call_object_setAttack0_battle_useSelectedChip(
    u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_useSelectedChip){R1, R2};
}

/* register form: generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 has no typed C interface yet */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322_battle_useSelectedChip(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_decrementChipHeldAndClearChip_800F322);
}

/* Battle-state threshold below which a selected chip cannot be used (original: ldr 0x12C). */
#define CHIP_USE_MIN_STATE 0x12C
/* Low 9 bits of the selected-chip value hold the chip index. */
#define CHIP_INDEX_MASK 0x1FF

/* Result of battle_useSelectedChip. r4 and r6 are returned as they were on entry, because
 * the original pops them from the stack before returning. */

/* Use the chip selected for this turn, if one is selected and the battle state allows it.
 * Returns the outcome together with the saved registers to restore. */
UseChipResult_battle_useSelectedChip use_selected_chip(u32 selector, u32 entry_r4, u32 entry_r6) {
    UseChipResult_battle_useSelectedChip out = {0, 0, entry_r4, entry_r6};

    call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChip sel =
        call_battle_getSelectedChipForUse_800ED90_battle_useSelectedChip(selector);
    out.r1 = sel.r1;
    if (sel.r3 == 0) { /* no chip selected */
        return out;
    }

    u32 chip_index = sel.r0 & CHIP_INDEX_MASK;

    if ((s32)call_battle_getStateUnk40_800A704_battle_useSelectedChip() < CHIP_USE_MIN_STATE) {
        out.r1 = CHIP_USE_MIN_STATE; /* the compared value stays in r1 */
        return out;                  /* battle state too low to use a chip */
    }

    call_somethingWriteChipParams_80126E4_result_battle_useSelectedChip wrote =
        call_somethingWriteChipParams_80126E4_battle_useSelectedChip(chip_index, sel.r5, sel.r7);
    call_object_setAttack0_result_battle_useSelectedChip attack =
        call_object_setAttack0_battle_useSelectedChip(wrote.r0, wrote.r5);
    call_battleObject_decrementChipHeldAndClearChip_800F322_battle_useSelectedChip(wrote.r5);

    out.r1 = attack.r1;
    out.result = 1;
    return out;
}

/* battle_useSelectedChip: 0810C820-0810C850 THUMB.
 * Returns r0 = 1 if a chip was used, else 0. r4 and r6 are restored to their entry values. */
Next battle_useSelectedChip(void) {
    UseChipResult_battle_useSelectedChip res = use_selected_chip(R5, R4, R6);
    R0 = res.result;
    R1 = res.r1;
    R4 = res.r4;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── battle_chooseFrontOrBackPanel_810C850 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);

FrontDirection front_direction_of(BattleObject *obj);

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result call_GetAllianceDependentPanelParamArgs(
    u32 table, BattleObject *object, u32 *args_value) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    *args_value = result.args;
    return (call_GetAllianceDependentPanelParamArgs_result){result.param, result.args};
}

PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* Panel choose callback (battlePanelChooseCallback_810C8C0). Picks the panel the
 * object attacks: first the panel ahead of it, then the panel behind it. */

#define OBJECT_FLAG_PANEL_LOCKED 0x4000u /* object may not choose a panel */

/* What the callback hands back to its caller. */
typedef struct {
    u32 panel_x; /* chosen panel X, or 0 when no panel is usable */
    u32 panel_y; /* chosen panel Y */
} PanelPick;

/* Whether the candidate panel passes the alliance-dependent parameter check. */
static bool is_panel_usable(u32 panel_x, u32 panel_y, BattleObject *object, u32 *args_value) {
    /* The alliance-dependent argument set comes from the table byte_810C8B0. */
    call_GetAllianceDependentPanelParamArgs_result params =
        call_GetAllianceDependentPanelParamArgs(A_byte_810C8B0, object, args_value);
    return test_panel_with_checked_index(panel_x, panel_y, params.param, params.args, args_value).check.result != 0;
}

/* args_value is set by the last of these calls: check_panel_flags, get_alliance_dependent_panel_param_args; it stays as it is when there is none. */
static PanelPick pick_attack_panel(BattleObject *object, u32 *args_value) {
    PanelPick pick;

    /* Locked objects choose no panel. */
    if (object_read_flags(object) & OBJECT_FLAG_PANEL_LOCKED) {
        pick.panel_x = 0;
        pick.panel_y = OBJECT_FLAG_PANEL_LOCKED;
        return pick;
    }

    /* First candidate: the panel ahead, facing direction + panel X. */
    u32 front_dir = front_direction_of(object).facing_multiplier;
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 ahead_x = front_dir + panel_x;
    if (is_panel_usable(ahead_x, panel_y, object, args_value)) {
        pick.panel_x = ahead_x;
        pick.panel_y = panel_y;
        return pick;
    }

    /* Second candidate: the panel behind, panel X - facing direction. */
    front_dir = front_direction_of(object).facing_multiplier;
    panel_x = object->PanelX;
    panel_y = object->PanelY;
    u32 behind_x = panel_x - front_dir;
    bool behind_usable = is_panel_usable(behind_x, panel_y, object, args_value);

    pick.panel_y = panel_y;
    if (behind_usable) {
        pick.panel_x = behind_x;
    } else {
        pick.panel_x = 0; /* no usable panel */
    }
    return pick;
}

Next battle_chooseFrontOrBackPanel_810C850(void) {
    u32 object = R5;
    PanelPick pick = pick_attack_panel(G(BattleObject, object), &R3);
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentStepHandler_810C9B8 ── */
ExitAttackResult run_attack_or_exit(BattleObject *object, AIAttackVars *attackVars);
u32 step_target_panel_choose(BattleObject *object, Rec_step_target_panel_choose_attack_vars *attack_vars);
u32 ai_attack_step_sub_810CA8E(BattleObject *obj, Rec_ai_attack_step_vars *vars, u32 *step_address);
void tick_attack_step_timer_battle_tickStepTimerSetHitElement10_810CB14(
    Rec_tick_attack_step_timer_attackVars *attackVars);
u32 ai_attack_step_sub_810CB2A(BattleObject *battleObj, AIAttackVars *attackVars, u32 soundParam);
TargetPanelStepValues run_attack_panel_step(BattleObject *object, Rec_object_on_target_panel_vars *vars,
                                            TargetPanelStepValues regs);
u32 aiAttack_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 passedValue, u32 soundParam);
PanelMoveStepResult attack_step_move_to_future_panel(BattleObject *obj, AIAttackVars *attack, u32 r1);
u32 release_panel_and_effect(BattleObject *object, Rec_release_panel_and_effect_attack_vars *attack_vars);
ExitDelayResult exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(BattleObject *r5,
                                                                                          u32 useAltExit,
                                                                                          AIAttackVars *attackVars);

/* Byte offsets of the steps in the step handler table (off_810C9CC), as stored in the attack vars. */
enum {
    STEP_INIT_OR_EXIT = 0x0,
    STEP_CHOOSE_TARGET_PANEL = 0x4,
    STEP_HIDDEN_MOVE_TO_PANEL = 0x8,
    STEP_TICK_TIMER = 0xC,
    STEP_SPAWN_FRONT_PANEL_REGION = 0x10,
    STEP_MOVE_TO_TARGET_PANEL = 0x14,
    STEP_FRONT_REGION_ATTACK = 0x18,
    STEP_MOVE_TO_FUTURE_PANEL = 0x1C,
    STEP_RELEASE_PANEL = 0x20,
    STEP_EXIT_AFTER_DELAY = 0x24,
    USE_NORMAL_EXIT = 0
};

/* Run the current step of this AI attack state machine.
 * stepValue receives what the step leaves for our caller; it starts as the handler's address.
 * objectValue holds the object's address on entry and receives what the step leaves in its place. */
static void run_attack_step(BattleObject *object, AIAttackVars *attackVars, u32 soundParam, u32 passedOn,
                            u32 *stepValue, u32 *objectValue) {
    u32 stepOffset = attackVars->HitElement;

    *stepValue = off_810C9CC[stepOffset / sizeof(u32)];

    switch (stepOffset) {
    case STEP_INIT_OR_EXIT: {
        u32 objectAddress = *objectValue;
        ExitAttackResult exitResult = run_attack_or_exit(object, attackVars);
        *stepValue = exitResult.ai_or_collision_data;
        *objectValue = objectAddress;
        break;
    }
    case STEP_CHOOSE_TARGET_PANEL:
        *stepValue = step_target_panel_choose(object, (Rec_step_target_panel_choose_attack_vars *)attackVars);
        break;
    case STEP_HIDDEN_MOVE_TO_PANEL: {
        u32 objectAddress = *objectValue;
        u32 stepAddress = 0;
        *stepValue = ai_attack_step_sub_810CA8E(object, (Rec_ai_attack_step_vars *)attackVars, &stepAddress);
        *objectValue = objectAddress;
        break;
    }
    case STEP_TICK_TIMER:
        tick_attack_step_timer_battle_tickStepTimerSetHitElement10_810CB14(
            (Rec_tick_attack_step_timer_attackVars *)attackVars);
        break;
    case STEP_SPAWN_FRONT_PANEL_REGION:
        *stepValue = ai_attack_step_sub_810CB2A(object, attackVars, soundParam);
        break;
    case STEP_MOVE_TO_TARGET_PANEL: {
        TargetPanelStepValues outcome = run_attack_panel_step(object, (Rec_object_on_target_panel_vars *)attackVars,
                                                              (TargetPanelStepValues){*stepValue, passedOn});
        *stepValue = outcome.step_value;
        break;
    }
    case STEP_FRONT_REGION_ATTACK:
        *stepValue = aiAttack_step(object, attackVars, *stepValue, soundParam);
        break;
    case STEP_MOVE_TO_FUTURE_PANEL: {
        PanelMoveStepResult outcome = attack_step_move_to_future_panel(object, attackVars, *stepValue);
        *stepValue = outcome.step_value;
        *objectValue = outcome.object_address;
        break;
    }
    case STEP_RELEASE_PANEL:
        *stepValue = release_panel_and_effect(object, (Rec_release_panel_and_effect_attack_vars *)attackVars);
        break;
    case STEP_EXIT_AFTER_DELAY:
        exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(object, USE_NORMAL_EXIT, attackVars);
        break;
    default:
        break; /* past the step table: not a valid step */
    }
}

/* aiAttack_runCurrentStepHandler_810C9B8(r7 = AI attack vars; r5 = object) */
Next aiAttack_runCurrentStepHandler_810C9B8(void) {
    u32 savedR6 = R6;
    run_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, &R1, &R5);
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_initAttackStepOrExit_810C9F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);
typedef struct {
    u32 value;
    u32 value2;
} call_battle_statusListReleaseSlot_801DD34_result;
/* generated wrapper: battle_statusListReleaseSlot_801DD34 calls its typed function release_matching_slot directly (C values, no guest registers) */
static inline call_battle_statusListReleaseSlot_801DD34_result call_battle_statusListReleaseSlot_801DD34(u32 target) {
    u32 slot;
    u32 remaining;
    release_matching_slot(target, &slot, &remaining);
    return (call_battle_statusListReleaseSlot_801DD34_result){1, remaining};
}

bool object_can_move(BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    ATTACK_START_EFFECT = 0x14,     /* effect spawned where the attack starts */
    ATTACK_EFFECT_RAISE = 16 << 16, /* the effect appears 16 pixels above the object (16.16 fixed point) */
    STEP_TIMER_LEAD_FRAMES = 10     /* the first step ends this many frames before the attack timer */
};

/* Starts the attack on the object's current panel and records the attack state.
 * The result has the shape of the exit path's: the slot release's two values, nothing kept from entry. */
static ExitAttackResult start_attack(BattleObject *object, AIAttackVars *attackVars) {
    /* Block sliding and mark the attack element. */
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    attackVars->AttackElement = 1;
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

    /* The object's future panel is its current panel; reserve it. */
    u32 panelX = object->PanelX;
    object->FuturePanelX = panelX;
    u32 panelY = object->PanelY;
    object->FuturePanelY = panelY;
    reserve_panel(panelX, panelY, (ObjectHeader *)object);

    /* Spawn the attack effect above the object. */
    spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord + ATTACK_EFFECT_RAISE, ATTACK_START_EFFECT);

    clear_collision_region_object_clearCollisionRegion(object);
    call_battle_statusListReleaseSlot_801DD34_result slot =
        call_battle_statusListReleaseSlot_801DD34((uintptr_t)object);

    /* Step timer is the attack timer minus the lead, or 1 if that is not positive. */
    s32 remaining = attackVars->TimerOrCycles - STEP_TIMER_LEAD_FRAMES;
    if (remaining > 0) {
        attackVars->StepTimer = remaining;
    } else {
        attackVars->StepTimer = 1;
    }
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    return (ExitAttackResult){slot.value, 0, 0, 0, slot.value2};
}

/* If the object cannot move, the attack is over: exit the attack state. Otherwise start the attack. */
ExitAttackResult run_attack_or_exit(BattleObject *object, AIAttackVars *attackVars) {
    if (!object_can_move(object)) {
        return exit_attack_state_object_exitAttackState(object);
    }
    return start_attack(object, attackVars);
}

Next battle_initAttackStepOrExit_810C9F4(void) {
    u32 object = R5;
    ExitAttackResult out = run_attack_or_exit(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = out.ai_or_collision_data;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_stepTargetPanelChoose ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3;
    bool c, v;
} call_object_reservePanel_result;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result call_object_reservePanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result){R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Panel-choose callback result: chosen panel X (r0) and Y (r1). */
typedef struct {
    u32 x;
    u32 y;
} PanelChoice;

#define OBJECT_FLAG_BUSY 2u

/* register form: the callback takes the target object in r0 and returns the
 * chosen panel X in r0 and Y in r1, so both must be read back from registers. */
static PanelChoice call_panel_choose(u32 target_object, u32 callback) {
    R0 = target_object;
    GUEST_CALL_ADDR(callback);
    PanelChoice choice = {R0, R1};
    return choice;
}

/* Counts down the attack's step timer. When it expires, asks the callback for a
 * target panel. A valid panel is stored and reserved, and the attack advances to
 * its next step; otherwise the object's animation stops and the timer is reset
 * for a retry. The object's busy flag is cleared on every path.
 * Returns the value left in r1 (always the flag mask). */
u32 step_target_panel_choose(BattleObject *object, Rec_step_target_panel_choose_attack_vars *attack_vars) {
    u32 timer = (u32)attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;

    if (timer == 0) {
        u32 target = attack_vars->TargetObjectPtr;
        u32 callback = attack_vars->PanelChooseCallback;
        PanelChoice choice = call_panel_choose(target, callback);

        if (choice.x != 0) {
            /* A panel was chosen: remember it, reserve it, and move to the next step. */
            attack_vars->TargetPanelX = choice.x;
            attack_vars->TargetPanelY = choice.y;
            call_object_reservePanel(choice.x, choice.y, (u32)(uintptr_t)object);
            attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER;
            attack_vars->HitElement = AI_ATTACK_STEP_NEXT_STEP;
        } else {
            /* No panel: stop the object's animation and wait before retrying. */
            object->CurAnim = 0;
            attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
            attack_vars->HitElement = 0x20;
        }
    }

    /* Clear the busy bit in the object header on every path. */
    u32 flags = object->Flags & ~OBJECT_FLAG_BUSY;
    object->Flags = flags;
    return OBJECT_FLAG_BUSY;
}

/* ai_stepTargetPanelChoose: r5 = object, r7 = attack vars. r1 always ends as the flag mask. */
Next ai_stepTargetPanelChoose(void) {
    R1 = step_target_panel_choose(G(BattleObject, R5), G(Rec_step_target_panel_choose_attack_vars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810CA8E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_810CA8E;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_810CA8E call_object_getCoordinatesForPanels_sub_810CA8E(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_810CA8E){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline u32 call_object_removePanelReserve_sub_810CA8E(u32 gridX, u32 gridY, u32 reserver) {
    return remove_panel_reserve(gridX, gridY, reserver).panel_flags_or_owner;
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_810CA8E(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_810CA8E(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_810CA8E(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    WARNING_EFFECT_HEIGHT = 0x10 << 16, /* 16.16 fixed-point height of the target panel effect */
    WARNING_EFFECT_PARAMS = 0x15,       /* effect shown on the target panel */
    TARGET_PANEL_REQUIRED_FLAGS = 0x10,
    TARGET_PANEL_FORBIDDEN_FLAGS = 0xF800000,
    ATTACK_STEP_PANEL_BLOCKED = 0x20, /* next attack step when the target panel fails the check */
    ATTACK_COUNTER_TIME_FRAMES = 0x10
};

/* Per-frame step of the AI attack that targets a panel: hide the object while the step timer
 * counts down, then move it onto the target panel if that panel passes the check.
 * Returns the visibility bit while counting down, else what the last callee left.
 * step_address receives the effect height or the collision data address on the paths that
 * produce one, and is otherwise left as it is. */
u32 ai_attack_step_sub_810CA8E(BattleObject *obj, Rec_ai_attack_step_vars *vars, u32 *step_address) {
    /* Shortly before the timer runs out: show the effect on the targeted panel */
    if (vars->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        call_object_getCoordinatesForPanels_result_sub_810CA8E coords =
            call_object_getCoordinatesForPanels_sub_810CA8E(vars->TargetPanelX, vars->TargetPanelY);
        spawn_effect_object_0(coords.x, coords.y, WARNING_EFFECT_HEIGHT, WARNING_EFFECT_PARAMS);
        *step_address = WARNING_EFFECT_HEIGHT;
    }

    /* Keep the object hidden */
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;

    /* Count the step timer down; keep stepping while it is not yet zero */
    if (--vars->StepTimer != 0) {
        return OBJECT_FLAG_VISIBLE;
    }

    /* Timer expired: check the targeted panel */
    PanelCheckResult_object_checkPanelParameters check = check_panel_flags(
        vars->TargetPanelX, vars->TargetPanelY, TARGET_PANEL_REQUIRED_FLAGS, TARGET_PANEL_FORBIDDEN_FLAGS);

    if (check.result == 0) {
        /* Panel fails the check: release the reservation and go to the wait step */
        u32 release =
            call_object_removePanelReserve_sub_810CA8E(vars->TargetPanelX, vars->TargetPanelY, (uintptr_t)obj);
        obj->CurAnim = 0;
        vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        vars->HitElement = ATTACK_STEP_PANEL_BLOCKED;
        return release;
    }

    /* Panel is usable: move the object onto it and start the attack */
    obj->PanelX = vars->TargetPanelX;
    obj->PanelY = vars->TargetPanelY;
    call_object_setCoordinatesFromPanels_sub_810CA8E(obj);
    call_object_updateCollisionPanels_sub_810CA8E(obj);
    obj->CurAnim = 1;
    vars->StepTimer = vars->AttackBoost2;
    call_object_setCollisionRegion_sub_810CA8E(1, obj);
    AddStatusResult claim = status_list_add(0, 0, obj);
    CounterResult counter = set_counter_time(ATTACK_COUNTER_TIME_FRAMES, obj, claim.slots_left_or_new_kind);
    vars->HitElement = AI_ATTACK_STEP_INTRO;
    *step_address = counter.collision_address;
    return counter.actor_type_or_mask;
}

/* sub_810CA8E: run the attack step for the current object and its attack vars. */
Next sub_810CA8E(void) {
    u32 saved_r4 = R4; /* the original pushes and pops r4 */
    u32 object = R5;   /* spawning the effect can change r5 */
    R1 = ai_attack_step_sub_810CA8E(G(BattleObject, object), G(Rec_ai_attack_step_vars, R7), &R3);
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_tickStepTimerSetHitElement10_810CB14 ── */
/* Counts down the attack's step timer. When it reaches zero, sets the hit
 * element to 0x10. Does nothing once the timer has already run out. */
void tick_attack_step_timer_battle_tickStepTimerSetHitElement10_810CB14(
    Rec_tick_attack_step_timer_attackVars *attackVars) {
    /* The original's cmp #0xA / bne has no effect: both paths reach the same
     * decrement, so it is omitted. The timer is read as a 32-bit value, so
     * decrementing from 0 wraps to a nonzero value and does not reset the element. */
    u32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining != 0) {
        return;
    }
    attackVars->HitElement = AI_ATTACK_STEP_MOVE;
}

/* battle_tickStepTimerSetHitElement10_810CB14(r7 = attack vars) */
Next battle_tickStepTimerSetHitElement10_810CB14(void) {
    tick_attack_step_timer_battle_tickStepTimerSetHitElement10_810CB14(G(Rec_tick_attack_step_timer_attackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepSpawnFrontPanelRegion_810CB2A ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void spawn_front_panel_region_aiAttack_spawnFrontPanelRegion_810CD38(u32 region_arg, BattleObject *object,
                                                                     AIAttackVars *attack_vars,
                                                                     CollisionRegionResult *region);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* Front-panel attack step (aiAttack_stepSpawnFrontPanelRegion_810CB2A, bn6f 0810CB2A-0810CB78).
 * The first frame starts the attack and sets the object's animation to 2.
 * Each frame advances the step timer. On the frame the timer reaches 3, a front-panel
 * region spawns and a sound plays. Once the frame flag 0x80 is seen, the timer is reset
 * and the hit element is set. */
enum {
    ATTACK_STARTED_FLAG = 1,
    ATTACK_SPAWN_TIMER = 3,
    ATTACK_ANIM_ID = 2,
    ATTACK_REGION_HARD = 1,
    ATTACK_REGION_NORMAL = 3,
    FRONT_PANEL_SOUND = 0xED,
    ATTACK_HIT_ELEMENT = 0x14,
    FRAME_FLAG_TRIGGER = 0x80,
    DIFFICULTY_TIER_HIGH = 2,
    NEXT_TIMER_NORMAL = 3,
    NEXT_TIMER_HIGH_TIER_EXTRA = 4
};

u32 ai_attack_step_sub_810CB2A(BattleObject *battleObj, AIAttackVars *attackVars, u32 soundParam) {
    u32 timer;
    u32 difficulty;
    struct sprite_frame_params_sprite_getFrameParameters frame;

    /* First frame: mark the attack as started and switch the object's animation. */
    if (attackVars->AttackElement == 0) {
        attackVars->AttackElement = ATTACK_STARTED_FLAG;
        battleObj->CurAnim = ATTACK_ANIM_ID;
        attackVars->StepTimer = 0;
    }

    /* Advance the step timer by one frame. */
    timer = attackVars->StepTimer + 1;
    attackVars->StepTimer = timer;

    /* On the spawn frame, pick the region by difficulty and spawn it with its sound. */
    if (timer == ATTACK_SPAWN_TIMER) {
        u32 regionKind = (attackVars->AttackVariant > 1) ? ATTACK_REGION_HARD : ATTACK_REGION_NORMAL;
        CollisionRegionResult spawned = {0};

        spawn_front_panel_region_aiAttack_spawnFrontPanelRegion_810CD38(regionKind, battleObj, attackVars, &spawned);
        /* The sound takes the value the spawn produced, keeping the incoming bits it did not set. */
        play_sound_effect(FRONT_PANEL_SOUND, (soundParam & ~spawned.done_mask) | spawned.panel_y);
    }

    /* Wait for the animation frame flag. */
    frame = read_sprite_frame_params((ObjectHeader *)battleObj);
    if ((frame.attr_flags & FRAME_FLAG_TRIGGER) == 0) {
        return FRAME_FLAG_TRIGGER;
    }

    /* Flag seen: set the next timer (7 on the high tier, otherwise 3) and the hit element. */
    difficulty = attackVars->AttackVariant;
    {
        u32 nextTimer = NEXT_TIMER_NORMAL;
        if (difficulty == DIFFICULTY_TIER_HIGH) {
            nextTimer += NEXT_TIMER_HIGH_TIER_EXTRA;
        }
        attackVars->StepTimer = nextTimer;
    }
    attackVars->StepAndInitFlag = ATTACK_HIT_ELEMENT;
    return difficulty;
}

Next aiAttack_stepSpawnFrontPanelRegion_810CB2A(void) {
    u32 result = ai_attack_step_sub_810CB2A(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepMoveToTargetPanel_810CB78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline void call_object_reservePanel_sub_810CB78(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
}

typedef struct {
    u32 r0, r1;
} call_object_getCoordinatesForPanels_result_sub_810CB78;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_sub_810CB78 call_object_getCoordinatesForPanels_sub_810CB78(
    u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_sub_810CB78){R0, R1};
}

typedef struct {
    u32 r1, r3, r5, r6, r7;
} call_spawn_t1_0x0_EffectObject_result_sub_810CB78;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_810CB78 call_spawn_t1_0x0_EffectObject_sub_810CB78(u32 r1,
                                                                                                           u32 r2,
                                                                                                           u32 r3,
                                                                                                           u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_810CB78){R1, R3, R5, R6, R7};
}

typedef struct {
    u32 r3;
} call_object_removePanelReserve_result_sub_810CB78;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_810CB78 call_object_removePanelReserve_sub_810CB78(u32 r0,
                                                                                                           u32 r1,
                                                                                                           u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_810CB78){R3};
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_810CB78(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct {
    u32 r1, r2, r3, r6;
    bool c, v;
} call_object_updateCollisionPanels_result_sub_810CB78;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_810CB78 call_object_updateCollisionPanels_sub_810CB78(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_810CB78){R1, R2, R3, R6, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Panel coordinates the scratch routine returns in r0 (x) and r1 (y). */
typedef struct {
    u32 x;
    u32 y;
} PanelCoords;

/* The guest r1 and r3 values the original leaves at a return point. */

/* Calls the guest routine at fn_addr with r0 = target_object; returns its r0 and r1. */
static PanelCoords call_scratch_routine(
    u32 target_object, u32 fn_addr) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = target_object;
    R1 = fn_addr;
    GUEST_CALL_ADDR(fn_addr);
    return (PanelCoords){R0, R1};
}

/* True when the object already stands on the attack's target panel. */
static bool object_on_target_panel(BattleObject *object, Rec_object_on_target_panel_vars *vars) {
    return object->PanelX == vars->TargetPanelX && object->PanelY == vars->TargetPanelY;
}

/* Step 3: look up the target panel, store and reserve it, and start the move-toward
 * effect if the object is not already on it. Returns r1/r3 as the original leaves them. */
static TargetPanelStepValues pick_target_panel(BattleObject *object, Rec_object_on_target_panel_vars *vars) {
    PanelCoords found = call_scratch_routine(vars->TargetObjectPtr, vars->ScratchVar);
    if (found.x != 0) {
        vars->TargetPanelX = found.x;
        vars->TargetPanelY = found.y;
        call_object_reservePanel_sub_810CB78(found.x, found.y, (uintptr_t)object);
    }

    /* The original reloads the panel bytes for the compare: r1 = target Y, r3 = object Y. */
    TargetPanelStepValues regs = {vars->TargetPanelY, object->PanelY};
    if (!object_on_target_panel(object, vars)) {
        call_object_getCoordinatesForPanels_result_sub_810CB78 pos =
            call_object_getCoordinatesForPanels_sub_810CB78(vars->TargetPanelX, vars->TargetPanelY);
        call_spawn_t1_0x0_EffectObject_result_sub_810CB78 fx =
            call_spawn_t1_0x0_EffectObject_sub_810CB78(pos.r0, pos.r1, 0x100000, 0x15);
        regs.step_value = fx.r1;
        regs.panel_y = fx.r3;
    }
    return regs;
}

/* Starts the departure effect from the object's position block (3 words at +0x34). */
static void spawn_effect_at_object(u32 object) {
    Rec_spawn_effect_at_object_block *block = G(Rec_spawn_effect_at_object_block, object + 0x34);
    call_spawn_t1_0x0_EffectObject_sub_810CB78(block->unk_00, block->unk_04, block->unk_08 + 0x100000, 0x14);
}

/* One step of the attack's panel movement. regs holds r1/r3 on entry and is
 * returned unchanged on the paths where the original does not touch them. */
TargetPanelStepValues run_attack_panel_step(BattleObject *object, Rec_object_on_target_panel_vars *vars,
                                            TargetPanelStepValues regs) {
    /* On step 3, pick the target panel first. */
    if (vars->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        regs = pick_target_panel(object, vars);
    }

    /* Count the timer down; the move completes when it reaches zero. */
    u32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer != 0) {
        return regs;
    }

    /* Start the departure effect and release the old reservation if the object moves. */
    if (!object_on_target_panel(object, vars)) {
        spawn_effect_at_object((uintptr_t)object);
    }
    if (!object_on_target_panel(object, vars)) {
        call_object_removePanelReserve_sub_810CB78(object->PanelX, object->PanelY, (uintptr_t)object);
    }

    /* Move the object onto the target panel and refresh its position and collision. */
    object->PanelX = vars->TargetPanelX;
    object->PanelY = vars->TargetPanelY;
    call_object_setCoordinatesFromPanels_sub_810CB78((uintptr_t)object);
    call_object_updateCollisionPanels_result_sub_810CB78 upd =
        call_object_updateCollisionPanels_sub_810CB78((uintptr_t)object);

    /* Mark the attack's hit element. */
    vars->HitElement = AI_ATTACK_STEP_HIT;

    /* The last callee's r1 and r3 are what the original returns. */
    return (TargetPanelStepValues){upd.r1, upd.r3};
}

/* aiAttack_stepMoveToTargetPanel_810CB78(r5 = battle object, r7 = AI attack vars); r1/r3 leftovers are passed
 * through and r4 is preserved, as the original's push/pop does. */
Next aiAttack_stepMoveToTargetPanel_810CB78(void) {
    u32 saved_r4 = R4;
    TargetPanelStepValues regs = run_attack_panel_step(G(BattleObject, R5), G(Rec_object_on_target_panel_vars, R7),
                                                       (TargetPanelStepValues){R1, R3});
    R1 = regs.step_value;
    R3 = regs.panel_y;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sub_810CC0A ── */
/* AI attack timeline, bn6f sub_810CC0A. */
#define AI_FIRST_TICK_SFX     0xEE /* sound effect played when the step timer reaches AI_STRIKE_STEP */
#define AI_STRIKE_STEP        5    /* step-timer value that spawns the front-panel region */
#define AI_STRIKE_REGION_KIND 3    /* argument for aiAttack_spawnFrontPanelRegion_810CD38 */
#define AI_FRAME_FLAG_BIT     0x80 /* bit 7 of the sprite frame parameters, tested after each step */
#define AI_HIT_ELEMENT_VALUE  0x1C /* written to HitElement when the attack ends */

void spawn_front_panel_region_aiAttack_spawnFrontPanelRegion_810CD38(u32 region_arg, BattleObject *object,
                                                                     AIAttackVars *attack_vars,
                                                                     CollisionRegionResult *region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* Ends the attack: stop the battle object's animation, arm the hit window. */
static void aiAttack_finish(BattleObject *battleObj, AIAttackVars *attackVars) {
    battleObj->CurAnim = 0;
    attackVars->StepTimer = attackVars->AttackDuration;
    attackVars->StepAndInitFlag = AI_HIT_ELEMENT_VALUE;
}

/* Runs one step of the attack. Returns passedValue unchanged on the early exits,
 * and AI_FRAME_FLAG_BIT once the frame flag has been tested. soundParam is the
 * second argument of the cue sound, unless the region spawn replaces it. */
u32 aiAttack_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 passedValue, u32 soundParam) {
    /* Not started yet: a low attack variant skips the attack entirely. */
    if (attackVars->AttackElement == 0) {
        if (attackVars->AttackVariant <= 1) {
            aiAttack_finish(battleObj, attackVars);
            return passedValue;
        }
        /* Start the attack: mark it started and play its animation. */
        attackVars->AttackElement = 1;
        battleObj->CurAnim = CUR_ANIM_DESPAWN;
        attackVars->StepTimer = 0;
        return passedValue;
    }

    /* Attack in progress: advance the step timer. */
    u32 stepTimer = attackVars->StepTimer + 1;
    attackVars->StepTimer = stepTimer;

    if (stepTimer == AI_STRIKE_STEP) {
        /* The strike step spawns the front-panel region, then plays the cue sound.
         * A spawned region supplies its panel row in the sound's second argument. */
        CollisionRegionResult region = {0};
        spawn_front_panel_region_aiAttack_spawnFrontPanelRegion_810CD38(AI_STRIKE_REGION_KIND, battleObj, attackVars,
                                                                        &region);
        play_sound_effect(AI_FIRST_TICK_SFX, (soundParam & ~region.done_mask) | region.panel_y);
    }

    /* Finish the attack once the sprite frame flag is set. */
    u32 frame = read_sprite_frame_params((ObjectHeader *)battleObj).attr_flags;
    if (frame & AI_FRAME_FLAG_BIT) {
        aiAttack_finish(battleObj, attackVars);
    }
    return AI_FRAME_FLAG_BIT;
}

/* sub_810CC0A(r5 = battle object, r7 = AI attack vars, r1 passed through) -> r1 */
Next sub_810CC0A(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = aiAttack_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_810CC54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_810CC54;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_810CC54 call_object_getCoordinatesForPanels_sub_810CC54(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_810CC54){result.x, result.y};
}

typedef struct {
    u32 r1, r5, r6, r7;
} call_spawn_t1_0x0_EffectObject_result_sub_810CC54;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_810CC54 call_spawn_t1_0x0_EffectObject_sub_810CC54(u32 r1,
                                                                                                           u32 r2,
                                                                                                           u32 r3,
                                                                                                           u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_810CC54){R1, R5, R6, R7};
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_sub_810CC54(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_810CC54(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

typedef struct {
    u32 r3, r4, r6;
    bool c, v;
} call_object_updateCollisionPanels_result_sub_810CC54;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_810CC54 call_object_updateCollisionPanels_sub_810CC54(
    u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_810CC54){R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG()};
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_810CC54(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_810CC54(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
/* generated wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline u32 call_object_exitAttackState_sub_810CC54(BattleObject *battle_object) {
    return exit_attack_state_object_exitAttackState(battle_object).ai_or_collision_data;
}

/* True while the object's destination panel differs from the panel it stands on. */
static bool heading_to_other_panel(BattleObject *obj) {
    return obj->FuturePanelX != obj->PanelX || obj->FuturePanelY != obj->PanelY;
}

/* Attack step for a panel move. Three steps before landing, a marker is spawned at the destination
 * panel. When the step timer runs out, the object moves onto the destination panel, updates its
 * reservations and collision, and exits the attack state. */
PanelMoveStepResult attack_step_move_to_future_panel(BattleObject *obj, AIAttackVars *attack, u32 r1) {
    PanelMoveStepResult out = {r1, (uintptr_t)obj};
    u16 timer = attack->StepTimer;

    /* Three steps before landing: show the marker at the destination, if it differs */
    if (timer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE && heading_to_other_panel(obj)) {
        u32 targetX = obj->FuturePanelX;
        u32 targetY = obj->FuturePanelY;
        call_object_getCoordinatesForPanels_result_sub_810CC54 pos =
            call_object_getCoordinatesForPanels_sub_810CC54(targetX, targetY);
        call_spawn_t1_0x0_EffectObject_result_sub_810CC54 marker =
            call_spawn_t1_0x0_EffectObject_sub_810CC54(pos.x, pos.y, 0x10u << 16, 0x15);
        out.step_value = marker.r1;
    }

    /* Count the step down; keep waiting while the timer is still running */
    timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer != 0) {
        return out;
    }

    /* Timer expired: spawn an effect at the object if it is still moving */
    if (heading_to_other_panel(obj)) {
        u32 posX = obj->XCoord;
        u32 posY = obj->YCoord;
        u32 posZ = obj->ZCoord + (0x10u << 16);
        call_spawn_t1_0x0_EffectObject_sub_810CC54(posX, posY, posZ, 0x14);
    }

    /* Release the old panel reservation and take the destination panel */
    u32 oldX = obj->PanelX;
    u32 oldY = obj->PanelY;
    call_object_removePanelReserve_sub_810CC54(oldX, oldY, (uintptr_t)obj);

    u32 newX = obj->FuturePanelX;
    obj->PanelX = newX;
    u32 newY = obj->FuturePanelY;
    obj->PanelY = newY;
    call_object_removePanelReserve_sub_810CC54(newX, newY, (uintptr_t)obj);

    call_object_setCoordinatesFromPanels_sub_810CC54(obj);
    call_object_updateCollisionPanels_result_sub_810CC54 collision =
        call_object_updateCollisionPanels_sub_810CC54((uintptr_t)obj);

    /* Clear flag 0x40 and set the currently-moving flag */
    call_object_clearFlag_sub_810CC54(0x40, obj);
    call_object_setFlag1_sub_810CC54(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

    /* Leave the attack state */
    u32 exited = call_object_exitAttackState_sub_810CC54(obj);
    out.step_value = exited;
    return out;
}

/* sub_810CC54: AI attack step for a panel move */
Next sub_810CC54(void) {
    PanelMoveStepResult res = attack_step_move_to_future_panel(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = res.step_value;
    R5 = res.object_address;
    RETURN_TO_CALLER();
}

/* ── object_releasePanelAndEffect ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
StatusSlotClaim claim_status_slot(u32 param0, u32 param1, BattleObject *object);

enum {
    /* Step timer value on which the effect appears (a trigger point, not the length of a pause). */
    RELEASE_EFFECT_TIMER = 3,
    RELEASE_EFFECT_HEIGHT_PIXELS = 16,
    RELEASE_EFFECT_ID = 0x15,
    HEADER_FLAG_VISIBLE = 2,
    RELEASE_CLEARED_COLLISION_FLAG = 0x40,
    NEXT_PHASE_HIT_ELEMENT = 0x24
};

/* Object finishing its panel attack. When the step timer reaches the effect point, it spawns
 * the release effect at its panel. Then it hides the object and counts the step timer down.
 * When the timer runs out, it releases the panel reservation, sets the collision region,
 * and starts the next attack phase. */
u32 release_panel_and_effect(BattleObject *object, Rec_release_panel_and_effect_attack_vars *attack_vars) {
    /* Spawn the release effect above the object's current panel. */
    if (attack_vars->StepTimer == RELEASE_EFFECT_TIMER) {
        PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(object->PanelX, object->PanelY);
        spawn_effect_object_0(pos.x, pos.y, RELEASE_EFFECT_HEIGHT_PIXELS << 16, RELEASE_EFFECT_ID);
    }

    object->Flags &= ~HEADER_FLAG_VISIBLE;

    /* While still counting down, the result is the header flag mask just used. */
    if (--attack_vars->StepTimer != 0) {
        return HEADER_FLAG_VISIBLE;
    }

    /* Timer ran out: release the panel and start the next phase. */
    clear_object_flags(RELEASE_CLEARED_COLLISION_FLAG, object);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    remove_panel_reserve(object->FuturePanelX, object->FuturePanelY, (uintptr_t)object);
    set_collision_region_object_setCollisionRegion(object, 1);

    StatusSlotClaim claim = claim_status_slot(0, 0, object);

    attack_vars->StepTimer = attack_vars->AttackDuration;
    attack_vars->HitElement = NEXT_PHASE_HIT_ELEMENT;

    return claim.request_base;
}

Next object_releasePanelAndEffect(void) {
    u32 res = release_panel_and_effect(G(BattleObject, R5), G(Rec_release_panel_and_effect_attack_vars, R7));
    R1 = res;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnFrontPanelRegion_810CD38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

typedef struct {
    u32 r1, r2, r3, r5;
} call_object_spawnCollisionRegion_result;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result call_object_spawnCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3,
                                                                                       u32 r4, BattleObject *r5, u32 r6,
                                                                                       u32 r7,
                                                                                       CollisionRegionResult *region) {
    *region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result){region->panel_x, region->panel_y, region->element,
                                                     (u32)(uintptr_t)region->template_object};
}

/* Constants handed to object_spawnCollisionRegion for this attack. */
#define FRONT_REGION_PARAMS 0x4050101
#define FRONT_REGION_R2     1
#define FRONT_REGION_R3     0x100000

/* Spawn a collision region on the panel directly in front of the attacker,
 * carrying the attack's damage. region_arg is forwarded to the region as is. */
void spawn_front_panel_region_aiAttack_spawnFrontPanelRegion_810CD38(u32 region_arg, BattleObject *object,
                                                                     AIAttackVars *attack_vars,
                                                                     CollisionRegionResult *region) {
    u32 damage = attack_vars->DamageAndExtraDamage;

    /* one column ahead of the attacker, in the same row */
    u32 panel_x = call_object_getFrontDirection(object);
    panel_x += object->PanelX;
    u32 panel_y = object->PanelY;

    call_object_spawnCollisionRegion(panel_x, panel_y, FRONT_REGION_R2, FRONT_REGION_R3, FRONT_REGION_PARAMS, object,
                                     damage, region_arg, region);
}

/* aiAttack_spawnFrontPanelRegion_810CD38(r0 = region argument, r5 = attacking object, r7 = AI attack vars) */
Next aiAttack_spawnFrontPanelRegion_810CD38(void) {
    CollisionRegionResult region = REGION_NOT_SPAWNED;
    /* r4, r6 and r7 carry arguments to the callee but must come back unchanged */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_front_panel_region_aiAttack_spawnFrontPanelRegion_810CD38(R0, G(BattleObject, R5), G(AIAttackVars, R7),
                                                                    &region);
    R2 = (R2 & ~region.done_mask) | region.panel_y;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectPickBitByPanelRow_810CDC0 ── */
u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object);
PositiveRngResult step_positive_rng(void);

enum { TOP_PANEL_ROW = 1, BOTTOM_PANEL_ROW = 3 };

/* Start of a battle object's turn. In phase 0 the object is marked as moved,
 * and its AI step counter is set from its panel row: the bottom row gives 0, the top row
 * gives 1, and any other row gives a random 0 or 1. The object's action state is then reset.
 * The two incoming values are returned unchanged on the paths that do not set them. */
static u32 object_begin_turn(BattleObject *obj, AIAttackVars *attack_vars, AIState *ai_state, u32 row_value) {
    u32 result = row_value;

    if (obj->CurPhase == 0) {
        attack_vars->AttackSucceeded = 1;

        u32 panel_y = obj->PanelY;
        u32 step;
        if (panel_y == BOTTOM_PANEL_ROW) {
            step = 0;
            result = panel_y;
        } else if (panel_y == TOP_PANEL_ROW) {
            step = 1;
            result = panel_y;
        } else {
            PositiveRngResult rng = step_positive_rng();
            step = rng.value & 1;
            result = 1;
        }
        ai_state->StepCounter = step;
    }

    reset_object_action_state_battle_ResetObjectActionState_80165B8(obj);
    return result;
}

Next battle_objectPickBitByPanelRow_810CDC0(void) {
    u32 res = object_begin_turn(G(BattleObject, R5), G(AIAttackVars, R7), G(AIState, R6), R1);
    R1 = res;
    RETURN_TO_CALLER();
}

/* ── sub_810CDEA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3;
    bool c, v;
} call_object_removePanelReserve_result_sub_810CDEA;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_810CDEA call_object_removePanelReserve_sub_810CDEA(u32 r0,
                                                                                                           u32 r1,
                                                                                                           u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_810CDEA){R2, R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r3, r5, r8, r9, r10, r11, r12;
} call_battle_objectUpdateDispatchPhase_80165C2_result;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result call_battle_objectUpdateDispatchPhase_80165C2(
    u32 r2, u32 r3, u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result){R1, R3, R5, R8, R9, R10, R11, R12};
}

/* Panel-reservation tail of the battle object update (sub_810CDEA).
 * If the object is idle (phase 0) and has an extra-vars block, release the panel it
 * occupies. If the AI's target panel is not the panel the object now stands on, release
 * the target panel's reservation too. The object's dispatch routine then runs with the
 * panel coordinates left in r2/r3 (the original leaves them as the last release call set them).
 * The dispatch routine's result is returned as is. */
static call_battle_objectUpdateDispatchPhase_80165C2_result update_panel_reserve_and_dispatch(
    u32 r2_in, u32 r3_in, BattleObject *object, Rec_update_panel_reserve_and_dispatch_attack *attack, u32 r8_in,
    u32 r9_in, u32 r11_in, u32 r12_in) {
    u32 dispatch_r2 = r2_in;
    u32 dispatch_r3 = r3_in;
    u32 target_x, target_y;

    if (object->CurPhase == 0 && object->ExtraWord60 != 0) {
        /* Release the reservation on the object's own panel. */
        call_object_removePanelReserve_sub_810CDEA(object->PanelX, object->PanelY, (uintptr_t)object);
        dispatch_r2 = object->PanelX;
        dispatch_r3 = object->PanelY;

        /* If the AI's target panel differs from the object's panel, release it as well. */
        target_x = attack->TargetPanelX;
        target_y = attack->TargetPanelY;
        if (target_x != dispatch_r2 || target_y != dispatch_r3) {
            call_object_removePanelReserve_result_sub_810CDEA released =
                call_object_removePanelReserve_sub_810CDEA(target_x, target_y, (uintptr_t)object);
            dispatch_r2 = released.r2;
            dispatch_r3 = released.r3;
        }
    }

    /* Hand the object to its dispatch routine for the current phase. */
    return call_battle_objectUpdateDispatchPhase_80165C2(dispatch_r2, dispatch_r3, (uintptr_t)object, r8_in, r9_in,
                                                         r11_in, r12_in);
}

/* sub_810CDEA: panel reservation tail of the battle object update.
 * Output registers come straight from the dispatch routine's result. */
Next sub_810CDEA(void) {
    call_battle_objectUpdateDispatchPhase_80165C2_result res = update_panel_reserve_and_dispatch(
        R2, R3, G(BattleObject, R5), G(Rec_update_panel_reserve_and_dispatch_attack, R7), R8, R9, R11, R12);
    R1 = res.r1, R3 = res.r3, R5 = res.r5, R8 = res.r8, R9 = res.r9, R10 = res.r10, R11 = res.r11, R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_aiActionStep_810CE1A ── */
u32 set_attack_zero(u32 attack, u32 object);
RowPickRegs pick_random_row_object_field(u32 r0_in, BattleObject *r5_in, AIAttackVars *saved_r7);
PanelActorSearch find_actor_with_collision_on_panel(u32 panel_x, u32 panel_y, u32 layer);
TargetPanelAttackSetup battle_ai_setupAttackOnTargetPanel(BattleObject *object, u32 attack_vars);
PanelCheckResult_sub_810CEAE check_panel_for_target(Rec_check_panel_for_target_actor *actor, BattleObject *target,
                                                    u32 r3_in, u32 r6_in,
                                                    Rec_battle_ai_action_step_attackVars *ai_vars);
u32 object_read_flags(BattleObject *object);

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG(void) {
    return step_positive_rng().value;
}

/* battleObject_aiActionStep_810CE1A (0810CE1A-0810CEAE): per-step AI for one battle object.
 * aiData = AI data block, obj = battle object,
 * aiState = AI state block, attackVars = AI attack vars. */

enum {
    FOLLOW_UP_ACTION = 9,      /* action started when an attack is already set up */
    PANEL_ATTACK_ACTION = 0x0B /* action started when the attack is set up here */
};

/* Value the decision step hands back besides its memory writes, when it has one. */
typedef struct {
    u32 value;
    bool has_value;
} AiStepOutcome;

/* Load the attack tuning for the AI difficulty tier, then start the attack on the target. */
static void battle_ai_setup_attack_params(Rec_battle_ai_action_step_aiData *aiData, BattleObject *obj,
                                          Rec_battle_ai_setup_attack_params_aiState *aiState,
                                          Rec_battle_ai_action_step_attackVars *attackVars, BattleObject *target) {
    u32 tier = aiData->Version_16; /* AI difficulty tier indexes the tables */

    attackVars->TargetObjectPtr = (uintptr_t)target;
    attackVars->PanelParamFlags2 = object_read_flags(obj);
    attackVars->PanelChooseCallback = A_sub_810CEAE + 1;
    attackVars->ScratchVar = A_battleObject_getPanelPos_810CF40 + 1;
    attackVars->AiAttackParam = A_nullsub_810CF46 + 1;

    attackVars->AiDifficultyTier = tier;
    attackVars->AttackDuration = aiAttackDurationTable_810CD9C[tier];
    attackVars->AttackBoost2 = byte_810CD96[tier];
    attackVars->TimerOrCycles = battleAttackTimerTable_810CDA2[tier];
    attackVars->Damage = byte_810CDAE[tier];
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;

    set_attack_zero(PANEL_ATTACK_ACTION, (uintptr_t)obj);

    /* Random 0 or 1 for the state's step counter. */
    aiState->StepCounter = call_GetPositiveSignedRNG() & 1;
}

/* One decision step. The outcome carries the last lookup's detail value, or 1 after an attack
 * is started here; it has none when an already set up attack was handled. */
static AiStepOutcome battle_ai_action_step(Rec_battle_ai_action_step_aiData *aiData, BattleObject *obj,
                                           Rec_battle_ai_setup_attack_params_aiState *aiState,
                                           Rec_battle_ai_action_step_attackVars *attackVars) {
    /* An attack is already set up: reset the step timer, cancel it, clear the flag. */
    if (obj->ExtraWord60 != 0) {
        u32 tier = aiData->Version_16;
        attackVars->StepTimer = battleAiAttackStepTimerTable_810CDA8[tier];
        set_attack_zero(FOLLOW_UP_ACTION, (uintptr_t)obj);
        obj->ExtraWord60 = 0;
        return (AiStepOutcome){0, false};
    }

    /* Pick a target panel from the object's panel row; no column means nothing to do. */
    RowPickRegs picked = pick_random_row_object_field(obj->PanelY, obj, (AIAttackVars *)attackVars);
    if (picked.column_or_count == 0) {
        return (AiStepOutcome){picked.row, true};
    }

    PanelActorSearch found = find_actor_with_collision_on_panel(picked.column_or_count, picked.row, obj->Alliance);
    BattleObject *target = found.actor;

    /* A nonzero result from the panel setup just marks the object and stops. */
    TargetPanelAttackSetup setup = battle_ai_setupAttackOnTargetPanel(obj, (uintptr_t)attackVars);
    if (setup.result != 0) {
        obj->ExtraWord60 = 1;
        return (AiStepOutcome){setup.detail, true};
    }

    attackVars->PanelParamFlags2 = 0;

    /* No valid target: leave the object's flag unchanged. */
    PanelCheckResult_sub_810CEAE check = check_panel_for_target((Rec_check_panel_for_target_actor *)target, obj,
                                                                found.slot, (uintptr_t)aiState, attackVars);
    if (check.target_column == 0) {
        return (AiStepOutcome){check.row_or_reject_flag, true};
    }

    battle_ai_setup_attack_params(aiData, obj, aiState, attackVars, target);
    obj->ExtraWord60 = 1;
    return (AiStepOutcome){1, true};
}

/* battleObject_aiActionStep_810CE1A: r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars.
 * r1 is written only when the step has a value for it; the object and attack vars registers
 * are put back after the callees. */
Next battleObject_aiActionStep_810CE1A(void) {
    u32 object = R5;
    u32 attack_vars = R7;
    AiStepOutcome outcome = battle_ai_action_step(G(Rec_battle_ai_action_step_aiData, R4), G(BattleObject, R5),
                                                  G(Rec_battle_ai_setup_attack_params_aiState, R6),
                                                  G(Rec_battle_ai_action_step_attackVars, R7));
    u32 value_mask = 0u - (u32)outcome.has_value;
    R1 = (R1 & ~value_mask) | (outcome.value & value_mask);
    R5 = object;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── sub_810CEAE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_810CEAE(BattleObject *object) {
    return object_read_flags(object);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_810CEAE(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_sub_810CEAE;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_810CEAE
call_GetAllianceDependentPanelParamArgs_sub_810CEAE(u32 *table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(table, object);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_810CEAE){result.param, result.args};
}

typedef struct {
    u32 r0, r3, r5;
} call_object_checkPanelParameters_result_sub_810CEAE;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_810CEAE call_object_checkPanelParameters_sub_810CEAE(u32 r0,
                                                                                                               u32 r1,
                                                                                                               u32 r2,
                                                                                                               u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_810CEAE){R0, R3, R5};
}

typedef struct {
    u32 r0, r1, r3, r6, r7;
    bool z, n, c, v;
} call_sub_8015C94_result;
/* register form: generated wrapper: sub_8015C94 has no typed C interface yet */
static inline call_sub_8015C94_result call_sub_8015C94(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_8015C94);
    return (call_sub_8015C94_result){R0, R1, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Panel parameter flags tested by the original (values are the bits it tests). */
#define OBJ_FLAG_SKIP_PANEL      0x4000u /* object flag: skip the panel check */
#define PARAM_FLAG_REJECT        0x2000u /* panel parameter flag: reject the panel */
#define PARAM_FLAG_ALLIANCE_PATH 0x8000u /* panel parameter flag: alliance-specific check */

/* Everything sub_810CEAE leaves in registers r0, r1, r3, r5, r6, r7. */

/* Decide whether `target` is a valid panel target for `actor`.
 * Returns 0 when rejected, the actor-relative X when accepted, or the
 * alliance check's result. r3_in, r6_in and ai_vars are passed through unless a path changes them. */
PanelCheckResult_sub_810CEAE check_panel_for_target(Rec_check_panel_for_target_actor *actor, BattleObject *target,
                                                    u32 r3_in, u32 r6_in,
                                                    Rec_battle_ai_action_step_attackVars *ai_vars) {
    PanelCheckResult_sub_810CEAE out;
    u32 flags;
    u32 facing;
    u32 front_x;
    u32 target_y;

    /* Defaults: registers the original leaves as they came in. */
    out.target_column = 0;
    out.row_or_reject_flag = 0;
    out.r3 = r3_in;
    out.object_address = (uintptr_t)target;
    out.r6 = r6_in;
    out.attack_vars_address = (uintptr_t)ai_vars;

    /* Object flag and AI parameter flags decide the early exits. */
    flags = call_object_getFlag_sub_810CEAE(target);
    if (flags & OBJ_FLAG_SKIP_PANEL) {
        out.row_or_reject_flag = OBJ_FLAG_SKIP_PANEL;
        return out;
    }
    flags |= ai_vars->PanelParamFlags2;
    if (flags & PARAM_FLAG_REJECT) {
        out.row_or_reject_flag = PARAM_FLAG_REJECT;
        return out;
    }

    /* Alliance-specific path: its own parameter table, then sub_8015C94 decides everything. */
    if (flags & PARAM_FLAG_ALLIANCE_PATH) {
        call_GetAllianceDependentPanelParamArgs_result_sub_810CEAE args =
            call_GetAllianceDependentPanelParamArgs_sub_810CEAE(G(u32, A_byte_810CFC0), target);
        call_sub_8015C94_result s = call_sub_8015C94(args.param, args.args, (uintptr_t)target);
        out.target_column = s.r0;
        out.row_or_reject_flag = s.r1;
        out.r3 = s.r3;
        out.r6 = s.r6;
        out.attack_vars_address = s.r7;
        return out;
    }

    /* Default path: the actor's X shifted by the target's front direction must match the target's X. */
    facing = call_object_getFrontDirection_sub_810CEAE(target);
    front_x = actor->PanelX - facing; /* 32-bit wrap, as in the original */
    target_y = target->PanelY;
    out.target_column = front_x;
    out.row_or_reject_flag = target_y;

    if (front_x == target->PanelX) {
        /* The original compares the target's Y with itself here (the actor's Y load was
         * overwritten), so only the X match decides this path. */
        return out;
    }

    /* X mismatch: run the parameter check. Accept only if it returns nonzero. */
    {
        call_GetAllianceDependentPanelParamArgs_result_sub_810CEAE args =
            call_GetAllianceDependentPanelParamArgs_sub_810CEAE(G(u32, A_byte_810CFAC), target);
        call_object_checkPanelParameters_result_sub_810CEAE check =
            call_object_checkPanelParameters_sub_810CEAE(front_x, target_y, args.param, args.args);
        out.target_column = (check.r0 != 0) ? front_x : 0;
        out.r3 = check.r3;
        out.object_address = check.r5;
        return out;
    }
}

/* sub_810CEAE(r0 = actor, r5 = target, r3, r6, r7 = ai vars) -> r0 r1 r3 r5 r6 r7 */
Next sub_810CEAE(void) {
    PanelCheckResult_sub_810CEAE res =
        check_panel_for_target(G(Rec_check_panel_for_target_actor, R0), G(BattleObject, R5), R3, R6,
                               G(Rec_battle_ai_action_step_attackVars, R7));
    R0 = res.target_column;
    R1 = res.row_or_reject_flag;
    R3 = res.r3;
    R5 = res.object_address;
    R6 = res.r6;
    R7 = res.attack_vars_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_getPanelPos_810CF40 ── */
/* Panel coordinates of a battle object. */
typedef struct {
    u32 panelX;
    u32 panelY;
} PanelPos;

/* Read the object's current panel column and row. */
static PanelPos get_object_panel(BattleObject *object) {
    PanelPos pos;
    pos.panelX = object->PanelX;
    pos.panelY = object->PanelY;
    return pos;
}

/* battleObject_getPanelPos_810CF40(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battleObject_getPanelPos_810CF40(void) {
    PanelPos pos = get_object_panel(G(BattleObject, R5));
    R0 = pos.panelX;
    R1 = pos.panelY;
    RETURN_TO_CALLER();
}

/* ── nullsub_810CF46 ── */
/* nullsub_810CF46: a bare register-restore epilogue. The original pushes r4, r7 and lr,
 * then pops them back with lr going into pc. Net effect: r4 and r7 are unchanged,
 * and control returns to the caller. Nothing is computed, so there is no work to do here. */
static void return_to_caller_unchanged(void) {
    /* Nothing to compute: r4 and r7 keep their values and the return uses lr. */
}

/* nullsub_810CF46: push {r4,r7,lr} / pop {r4,r7,pc}; returns to lr, preserving r4 and r7. */
Next nullsub_810CF46(void) {
    return_to_caller_unchanged();
    RETURN_TO_CALLER();
}

/* ── battle_ai_setupAttackOnTargetPanel_810CF4A ── */
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 entry_r4,
                                                                       Struct2035280 *entry_r5, u32 entry_r6,
                                                                       u32 entry_r7);
ChipParamsResult write_chip_params(u32 chipId, u32 object, u32 attackVars, bool countUse);
u32 set_attack_zero(u32 attack, u32 object);
void decrement_chip_held_and_clear_chip(BattleObject *object);

u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    return battle_get_chip_use_frame_counter();
}

enum {
    CHIP_ID_MASK = 0x1FF,        /* chip id is the low 9 bits of the selected-chip word */
    CHIP_ID_NEEDS_FRAMES = 0x9B, /* chip that checks the battle's frame counter instead of HP */
    CHIP_USE_FRAMES_MIN = 0x12C  /* frame counter value that chip needs */
};

/* AI attack step: stage the selected chip as the object's attack if its condition holds. */
TargetPanelAttackSetup battle_ai_setupAttackOnTargetPanel(BattleObject *object, u32 attack_vars) {
    ChipSelection_battle_getSelectedChipForUse_800ED90 selection;
    /* The second argument is only handed back by the lookup, and this step does not use it. */
    selection = select_chip_for_use(object, 0, (Struct2035280 *)object, 0, attack_vars);

    /* No chip selected for use: nothing to do. */
    if (selection.chips_held == 0) {
        return (TargetPanelAttackSetup){0, selection.chip_stat, selection.chips_held};
    }

    u32 chip_id = selection.chip & CHIP_ID_MASK;

    if (chip_id == CHIP_ID_NEEDS_FRAMES) {
        /* This chip is allowed only once the frame counter reaches the threshold. */
        if ((s32)call_battle_getStateUnk40_800A704() < CHIP_USE_FRAMES_MIN) {
            return (TargetPanelAttackSetup){0, CHIP_USE_FRAMES_MIN, selection.chips_held};
        }
    } else {
        /* Otherwise the object's HP must not exceed half its max HP. */
        u32 hp_limit = object->MaxHP >> 1;
        if (object->HP > hp_limit) {
            return (TargetPanelAttackSetup){0, hp_limit, selection.chips_held};
        }
    }

    /* Commit the attack: write the chip params, set the attack, and clear the held chip. */
    ChipParamsResult params = write_chip_params(chip_id, (uintptr_t)object, attack_vars, true);
    set_attack_zero(params.chipByteB, (uintptr_t)object);
    decrement_chip_held_and_clear_chip(object);
    return (TargetPanelAttackSetup){1, selection.chip_stat, selection.chips_held};
}

/* battle_ai_setupAttackOnTargetPanel_810CF4A: r5 = battle object -> r0 = 1 if set up, else 0 */
Next battle_ai_setupAttackOnTargetPanel_810CF4A(void) {
    TargetPanelAttackSetup res = battle_ai_setupAttackOnTargetPanel(G(BattleObject, R5), R7);
    R0 = res.result;
    R1 = res.detail;
    RETURN_TO_CALLER();
}

/* ── sub_810D118 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: entity_resetTimerAndCounter_80E5410 has no typed C interface yet */
static inline void call_entity_resetTimerAndCounter_80E5410(u32 r0) {
    R0 = r0;
    GUEST_CALL(entity_resetTimerAndCounter_80E5410);
}

/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline void call_battle_objectUpdateDispatchPhase_80165C2_sub_810D118(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
}

/* sub_810D118: 0810D118-0810D130 THUMB, bn6f dat31.s:1782
 * If the object is in phase 0 and has ExtraVars, reset its timer and counter.
 * Then always run the object's phase dispatcher.
 * Note: the dispatcher receives the entry values of r2-r12. The original passes
 * whatever is live after the reset call, so this assumes that call leaves
 * r2-r12 unchanged. */
static void update_object_phase(u32 r2, u32 r3, BattleObject *r5) {
    u8 curPhase = r5->CurPhase;
    if (curPhase == 0) {
        u32 extraVars = r5->ExtraWord60;
        if (extraVars != 0) {
            call_entity_resetTimerAndCounter_80E5410(extraVars);
        }
    }
    call_battle_objectUpdateDispatchPhase_80165C2_sub_810D118(r2, r3, (uintptr_t)r5);
}

/* sub_810D118(r2..r12) -> r1 r3 r5 r8 r9 r10 r11 r12 (left by the dispatcher call) */
Next sub_810D118(void) {
    update_object_phase(R2, R3, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runAiScriptStateHandler_810D130 ── */
/* Byte offsets into aiScriptStateHandlerTable_810D148, as the script ID stores them. */
enum {
    SCRIPT_INIT_TYPE41 = 0,
    SCRIPT_EMPTY = 4,
};

enum {
    /* The table's word for the empty handler: its code address with the Thumb bit. */
    EMPTY_STATE_HANDLER_ADDRESS = 0x0810D169,
};

/* The object's AI data with its AI state block, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    AIState State;
} AIDataStateRecord;

SpawnedBattleObject spawn_type41_helper_and_wait(u32 helperZ, AIData *aiData, BattleObject *object, AIState *aiState);
void sub_810D168_stub(void);

/* Run the handler for the object's current AI script:
 * object_initType41State or aiScript_emptyStateHandler_810D168. The script ID is a byte offset into the table.
 * list_head_or_slot_map is set from the last init_type41_state call; it stays as it is when there is none. */
static void run_ai_script_state(u32 helper_arg, BattleObject *object, u32 *list_head_or_slot_map) {
    AIData *ai_data = object->AIDataPtr;
    AIState *ai_state = &((AIDataStateRecord *)ai_data)->State;

    switch (ai_state->ScriptId) {
    case SCRIPT_INIT_TYPE41:
        *list_head_or_slot_map =
            spawn_type41_helper_and_wait(helper_arg, ai_data, object, ai_state).list_head_or_slot_map;
        break;
    case SCRIPT_EMPTY:
        sub_810D168_stub();
        break;
    default:
        break; /* past the two entry table: out of domain */
    }
}

/* battleObject_runAiScriptStateHandler_810D130(r3 = helper argument, r5 = battle object) */
Next battleObject_runAiScriptStateHandler_810D130(void) {
    u32 saved_r4 = R4;
    /* The table lookup leaves the handler's address in r1: the empty handler keeps it,
     * the init handler overwrites it. */
    R1 = EMPTY_STATE_HANDLER_ADDRESS;
    run_ai_script_state(R3, G(BattleObject, R5), &R1);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_initType41State ── */
SpawnedBattleObject spawn_linked_type41_object(u32 spawnZ, u32 spawnParams, BattleObject *owner);

/* Spawn the object's linked type-41 helper (variant chosen by bit 0 of the AI
 * data's version byte), store the helper in the object's extra vars, then switch
 * the AI to script 4 at sub-state 0. Returns what the spawn reported. */
SpawnedBattleObject spawn_type41_helper_and_wait(u32 helperZ, AIData *aiData, BattleObject *object, AIState *aiState) {
    u32 variant = aiData->Version_16 & 1;
    SpawnedBattleObject spawned = spawn_linked_type41_object(helperZ, variant, object);

    object->ExtraWord60 = (uintptr_t)spawned.object;
    aiState->ScriptId = AI_SCRIPT_WAIT;
    /* one halfword store: clears the sub-state and the attack decision flag after it */
    *(u16 *)&aiState->SubState = 0;
    return spawned;
}

void init_type41_state(u32 helperArg, AIData *aiData, BattleObject *object, AIState *aiState) {
    spawn_type41_helper_and_wait(helperArg, aiData, object, aiState);
}

/* object_initType41State(r3 = helper Z, r4 = AI data, r5 = battle object, r6 = AI state)
 * r1 is what the helper spawn leaves behind; r4 and r5 are kept across it. */
Next object_initType41State(void) {
    u32 aiData = R4;
    u32 object = R5;
    SpawnedBattleObject spawned =
        spawn_type41_helper_and_wait(R3, G(AIData, aiData), G(BattleObject, object), G(AIState, R6));
    R1 = spawned.list_head_or_slot_map;
    R4 = aiData;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiScript_emptyStateHandler_810D168 ── */
/* Empty hook: does nothing in the original game (just returns to its caller). */
void sub_810D168_stub(void) {
}

/* aiScript_emptyStateHandler_810D168() */
Next aiScript_emptyStateHandler_810D168(void) {
    sub_810D168_stub();
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_810D258 ── */

/* the handlers of off_810D26C (typed functions, called directly) */
attack_result try_start_attack_battle_attackChooseAndReservePanel_810D280(BattleObject *battleObject, u32 extraArg,
                                                                          AIAttackVars *aiVars);
void update_attack_step(BattleObject *obj, Rec_update_attack_step_attack_vars *attack_vars, u32 *effectXOrCollision,
                        u32 *effectZ);
u32 update_attack_step_timer_object_updateAttackStepTimer(BattleObject *battery_object, AIAttackVars *attack_vars,
                                                          u32 actor_type_or_mask, u32 collision_address);
void update_difficulty_attack(AIAttackVars *attack_vars, BattleObject *battle_object);
AttackTimerExitOutputs tick_attack_step_timer_sub_810D466(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                          AttackTimerExitOutputs outputs);

/* Selectors of off_810D26C (a byte offset; the ROM words, in order: 0x0810d281, 0x0810d2e5, 0x0810d34d, 0x0810d379, 0x0810d467). */
enum {
    RUN_BATTLE_ATTACK_CHOOSE_AND_RESERVE_PANEL_810D280 = 0,
    RUN_BATTLE_ATTACK_WARP_TO_RESERVED_PANEL_810D2E4 = 4,
    RUN_OBJECT_UPDATE_ATTACK_STEP_TIMER = 8,
    RUN_BATTLE_ATTACK_RUN_TIER_HANDLER_WITH_SFX_810D378 = 12,
    RUN_BATTLE_TICK_STEP_TIMER_AND_EXIT_ATTACK_810D466 = 16,
};

/* Picks the attack handler by the attack's hit element and runs it.
 * The table is indexed by the raw byte value, as the original does. */
static void run_attack_hit_handler(AIAttackVars *attack_vars, BattleObject *object, u32 extraArg, u32 effectZ,
                                   u32 *last_value) {
    u32 hit_element = attack_vars->HitElement;
    *last_value =
        off_810D26C[hit_element / sizeof(*off_810D26C)]; /* the original enters the handler with this in the register */
    switch (hit_element) {
    case RUN_BATTLE_ATTACK_CHOOSE_AND_RESERVE_PANEL_810D280: {
        attack_result result =
            try_start_attack_battle_attackChooseAndReservePanel_810D280(object, extraArg, attack_vars);
        *last_value = result.last_value;
        break;
    }
    case RUN_BATTLE_ATTACK_WARP_TO_RESERVED_PANEL_810D2E4: {
        u32 effectZ_out = effectZ;
        update_attack_step(object, (Rec_update_attack_step_attack_vars *)attack_vars, last_value, &effectZ_out);
        break;
    }
    case RUN_OBJECT_UPDATE_ATTACK_STEP_TIMER: {
        u32 result = update_attack_step_timer_object_updateAttackStepTimer(object, attack_vars, *last_value, effectZ);
        *last_value = result;
        break;
    }
    case RUN_BATTLE_ATTACK_RUN_TIER_HANDLER_WITH_SFX_810D378:
        update_difficulty_attack(attack_vars, object);
        break;
    case RUN_BATTLE_TICK_STEP_TIMER_AND_EXIT_ATTACK_810D466: {
        AttackTimerExitOutputs result =
            tick_attack_step_timer_sub_810D466(object, attack_vars, (AttackTimerExitOutputs){*last_value, effectZ});
        *last_value = result.exit_value;
        break;
    }
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf701b500) */
        break;
    }
}

/* aiAttack_dispatchHitElementHandler_810D258(r7 = attack vars): runs the handler for the attack's hit element.
 * The handler's results stay in the registers; r6 and lr are kept for the return. */
Next aiAttack_dispatchHitElementHandler_810D258(void) {
    u32 saved_r6 = R6;
    run_attack_hit_handler(G(AIAttackVars, R7), G(BattleObject, R5), R6, R3, &R1);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_attackChooseAndReservePanel_810D280 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4;
    bool z, n;
} call_object_canMove_result_sub_810D280;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_810D280 call_object_canMove_sub_810D280(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_810D280){R4, ZERO_FLAG(), NEGATIVE_FLAG()};
}

typedef struct {
    u32 r3;
    bool c, v;
} call_object_reservePanel_result_sub_810D280;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_810D280 call_object_reservePanel_sub_810D280(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_810D280){R3, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2;
} call_object_setFlag1_result_sub_810D280;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_810D280 call_object_setFlag1_sub_810D280(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_810D280){R1, R2};
}

typedef struct {
    u32 r0, r1, r2, r3;
    bool z, n, c, v;
} call_object_exitAttackState_result_sub_810D280;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_810D280 call_object_exitAttackState_sub_810D280(u32 r5, u32 r6,
                                                                                                     u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_810D280){
        R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Panel-choice callback result: panel X in r0, panel Y in r1. r6 is returned too, because the
 * callback may change it and the no-panel path passes r6 on to object_exitAttackState. */
typedef struct {
    u32 panelX;
    u32 panelY;
    u32 r6AfterCall;
} panel_choice;

/* Result registers of this routine: the adapter writes r1 and r3 from these. */

/* register form: calls the AI panel-choice callback through its code address.
 * r0 = target object, r1 = callback address, r2/r3 = alliance parameter words.
 * The callback returns two values (r0, r1), and the caller also needs r6 as it was left. */
static panel_choice invoke_panel_chooser(u32 chooser, u32 target, u32 paramWord0, u32 paramWord1) {
    R0 = target;
    R1 = chooser;
    R2 = paramWord0;
    R3 = paramWord1;
    GUEST_CALL_ADDR(chooser);
    return (panel_choice){R0, R1, R6};
}

/* Ends this attack attempt without starting an attack. */
static attack_result end_attack_attempt(u32 battleObject, u32 extraArg, AIAttackVars *aiVars) {
    aiVars->AttackSucceeded = 0;
    call_object_exitAttackState_result_sub_810D280 exit =
        call_object_exitAttackState_sub_810D280(battleObject, extraArg, (uintptr_t)aiVars);
    return (attack_result){exit.r1, exit.r3};
}

/* Tries to start an attack for this battle object. Ends the attempt if the object cannot
 * move or if the AI picks no panel. Otherwise reserves the chosen panel and starts the attack. */
attack_result try_start_attack_battle_attackChooseAndReservePanel_810D280(BattleObject *battleObject, u32 extraArg,
                                                                          AIAttackVars *aiVars) {
    if (call_object_canMove_sub_810D280((uintptr_t)battleObject).z) {
        return end_attack_attempt((uintptr_t)battleObject, extraArg, aiVars);
    }

    /* Per-alliance parameter table, 8 bytes per alliance. The original loads the table
     * address from a literal, so the table itself is at A_byte_810D2D4. */
    Rec_byte_810D2D4 *paramTable = byte_810D2D4;
    u32 alliance = battleObject->Alliance;
    Rec_byte_810D2D4 *paramEntry = G(Rec_byte_810D2D4, (uintptr_t)paramTable + alliance * 8);
    u32 paramWord0 = paramEntry->unk_00;
    u32 paramWord1 = paramEntry->unk_04;

    panel_choice choice =
        invoke_panel_chooser(aiVars->PanelChooseCallback, (uintptr_t)aiVars->TargetObjectPtr, paramWord0, paramWord1);

    if (choice.panelX == 0) {
        return end_attack_attempt((uintptr_t)battleObject, choice.r6AfterCall, aiVars);
    }

    /* Remember the chosen panel and reserve it. */
    battleObject->FuturePanelX = choice.panelX;
    battleObject->FuturePanelY = choice.panelY;
    call_object_reservePanel_result_sub_810D280 reserve =
        call_object_reservePanel_sub_810D280(choice.panelX, choice.panelY, (uintptr_t)battleObject);

    /* Set the attack-state flags. */
    call_object_setFlag1_sub_810D280(OBJECT_FLAGS_CANNOT_SLIDE, (uintptr_t)battleObject);
    call_object_setFlag1_result_sub_810D280 flags =
        call_object_setFlag1_sub_810D280(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, (uintptr_t)battleObject);

    battleObject->CurAnim = 1;
    aiVars->StepTimer = AI_ATTACK_STEP_TIMER_SNAKE_ARM_PART_START;
    aiVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    return (attack_result){flags.r1, reserve.r3};
}

/* battle_attackChooseAndReservePanel_810D280: thin adapter over try_start_attack_battle_attackChooseAndReservePanel_810D280. */
Next battle_attackChooseAndReservePanel_810D280(void) {
    attack_result result =
        try_start_attack_battle_attackChooseAndReservePanel_810D280(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R1 = result.last_value;
    R3 = result.last_address;
    RETURN_TO_CALLER();
}

/* ── battle_attackWarpToReservedPanel_810D2E4 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    FUTURE_PANEL_EFFECT = 0x15,    /* effect shown over the destination panel */
    DEPARTURE_EFFECT = 0x14,       /* effect left where the object was before moving */
    EFFECT_HEIGHT = 16 << 16,      /* 16 pixels in 16.16 fixed point */
    FLAG_CLEARED_ON_ARRIVAL = 0x40 /* object flag dropped once the move is done */
};

/* Spawn an effect over the panel the object is moving to.
 * The effect's position is stored for the caller before spawning, since the spawn may replace it. */
static void spawn_future_panel_effect(BattleObject *obj, u32 *effectXOrCollision, u32 *effectZ) {
    u32 futureX = obj->FuturePanelX;
    u32 futureY = obj->FuturePanelY;
    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(futureX, futureY);
    *effectXOrCollision = coords.x;
    *effectZ = EFFECT_HEIGHT;
    spawn_effect_object_0(coords.x, coords.y, EFFECT_HEIGHT, FUTURE_PANEL_EFFECT);
}

/* Count down the attack's step timer. When it reaches zero, commit the object's
 * future panel and start its next animation.
 * The two output words are left alone unless an effect is spawned or the move is committed. */
void update_attack_step(BattleObject *obj, Rec_update_attack_step_attack_vars *attack_vars, u32 *effectXOrCollision,
                        u32 *effectZ) {
    if (attack_vars->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        spawn_future_panel_effect(obj, effectXOrCollision, effectZ);
    }

    /* Read the timer again: the effect above may have run. */
    if (--attack_vars->StepTimer != 0) {
        return;
    }

    /* Timer expired: spawn an effect just above the object's position. */
    u32 posX = obj->XCoord;
    u32 posY = obj->YCoord;
    u32 posZ = obj->ZCoord + EFFECT_HEIGHT;
    *effectXOrCollision = posX;
    *effectZ = posZ;
    spawn_effect_object_0(posX, posY, posZ, DEPARTURE_EFFECT);

    /* Commit the future panel as the current panel and release its reservation. */
    u32 futureX = obj->FuturePanelX;
    obj->PanelX = futureX;
    u32 futureY = obj->FuturePanelY;
    obj->PanelY = futureY;
    remove_panel_reserve(futureX, futureY, (uintptr_t)obj);

    set_coordinates_from_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
    clear_object_flags(FLAG_CLEARED_ON_ARRIVAL, obj);
    SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    *effectXOrCollision = (uintptr_t)moving.collisionData;

    /* Switch to the waiting animation and reset the attack's timer and hit element. */
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    attack_vars->HitElement = AI_ATTACK_STEP_NEXT_STEP;
}

/* The original keeps r4 and r5, which the effect spawn code can change,
 * so the adapter restores both to their entry values before returning. */
Next battle_attackWarpToReservedPanel_810D2E4(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    update_attack_step(G(BattleObject, R5), G(Rec_update_attack_step_attack_vars, R7), &R1, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_updateAttackStepTimer ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    ATTACK_COUNTER_TIME = 0x14, /* counter time given to the object at the intro wait step */
};

/* Values the counter time setup leaves for the caller; passed through when it does not run. */

/* object_updateAttackStepTimer (0810D34C): counts down the attack step timer.
 * At the intro wait step it sets the object's counter time. When the timer reaches 0 it
 * switches the object to animation 4, reloads the timer from AttackDuration, and resets the
 * charge cycles, scratch var and hit element. */
u32 update_attack_step_timer_object_updateAttackStepTimer(BattleObject *battery_object, AIAttackVars *attack_vars,
                                                          u32 actor_type_or_mask, u32 collision_address) {
    u32 result = actor_type_or_mask;

    if (attack_vars->StepTimer == AI_ATTACK_STEP_TIMER_INTRO_WAIT) {
        CounterResult counter = set_counter_time(ATTACK_COUNTER_TIME, battery_object, collision_address);
        result = counter.actor_type_or_mask;
    }

    /* The timer is read again here: the call above may have changed it. */
    if (--attack_vars->StepTimer != 0) {
        return result;
    }

    /* Timer expired: start the next attack phase. */
    battery_object->CurAnim = CUR_ANIM_DESPAWN;
    attack_vars->StepTimer = attack_vars->AttackDuration;
    attack_vars->ChargeCycles = 0;
    attack_vars->ScratchVarWord = 1;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    return result;
}

Next object_updateAttackStepTimer(void) {
    u32 result =
        update_attack_step_timer_object_updateAttackStepTimer(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── battle_attackRunTierHandlerWithSfx_810D378 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline void call_PlaySoundEffect_sub_810D378(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: the handler is reached through a code address from a table, and the
 * r2 it leaves behind is an argument of the sound effect call that may follow.
 * It gets its own address in r0 and the table address in r1, as in the original. */
static u32 run_difficulty_handler(u32 handler, u32 table) {
    R0 = handler;
    R1 = table;
    GUEST_CALL_ADDR(handler);
    return R2;
}

/* AI attack step: run the handler for this difficulty tier, play the tier's sound
 * effect every time the sound countdown expires, and when the step timer runs out
 * reset the object's animation and set up the next step. */
/* register form: the callees leave stack addresses in output registers (r3), so they
 * must run at the original's stack depth (push {lr}); and PlaySoundEffect leaves r1,
 * an output of this function, holding the sound table address loaded before the call. */
void update_difficulty_attack(AIAttackVars *attack_vars, BattleObject *battle_object) {
    SP -= 4;
    ST32(SP, LR);

    u32 tier = LD8((u32)(uintptr_t)attack_vars + oAIAttackVars_AttackVariant);
    u32 handler = LD32(A_aiDifficultyAttackHandlers_810D3B8 + tier * 4);
    u32 handler_r2 = run_difficulty_handler(handler, A_aiDifficultyAttackHandlers_810D3B8);

    /* ScratchVar counts down to the next sound effect */
    u32 sfx_countdown = LD32((u32)(uintptr_t)attack_vars + oAIAttackVars_ScratchVar) - 1;
    ST32((u32)(uintptr_t)attack_vars + oAIAttackVars_ScratchVar, sfx_countdown);
    if (sfx_countdown == 0) {
        ST32((u32)(uintptr_t)attack_vars + oAIAttackVars_ScratchVar, 0x40);
        /* the tier is read again, as the handler has run since the first read */
        u32 sfx_tier = LD8((u32)(uintptr_t)attack_vars + oAIAttackVars_AttackVariant);
        u32 sfx_id = LD16(A_aiDifficultySfxIdTable_810D3DE + sfx_tier * 2);
        R1 = A_aiDifficultySfxIdTable_810D3DE;
        call_PlaySoundEffect_sub_810D378(sfx_id, handler_r2);
    }

    u32 step_timer = LD16((u32)(uintptr_t)attack_vars + oAIAttackVars_StepTimer) - 1;
    ST16((u32)(uintptr_t)attack_vars + oAIAttackVars_StepTimer, step_timer);
    if (step_timer == 0) {
        ST8((u32)(uintptr_t)battle_object + oBattleObject_CurAnim, 0);
        ST16((u32)(uintptr_t)attack_vars + oAIAttackVars_StepTimer, 0x28);
        ST16((u32)(uintptr_t)attack_vars + oAIAttackVars_HitElement, 0x10);
    }

    LR = LD32(SP);
    SP += 4;
}

/* battle_attackRunTierHandlerWithSfx_810D378(r5 = battle object, r7 = AI attack vars) */
Next battle_attackRunTierHandlerWithSfx_810D378(void) {
    update_difficulty_attack(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStepTimerHandler_810D3EA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearAiAttackInvulnerables has no typed C interface yet */
static inline void call_object_clearAiAttackInvulnerables(BattleObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(object_clearAiAttackInvulnerables);
}

/* register form: generated wrapper: battle_setTargetsInvulnerableTimeMax_810D4BA has no typed C interface yet */
static inline void call_sub_810D4BA(u32 r5, AIAttackVars *r7) {
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_setTargetsInvulnerableTimeMax_810D4BA);
}

/* register form: the callees leave a stack address in r3 (an output of this function), so they
 * must run with SP lowered by the original's push {lr}. */
/* Attack step: on the step timer's last tick, clear the attack's invulnerability flags and
 * write 0 to the word PanelParamFlags2 points at. Before that, run battle_setTargetsInvulnerableTimeMax_810D4BA once
 * (AttackElement serves as the "already done" flag) and write 1 to that word.
 * r1 is left holding the value written, or unchanged if nothing was written. */
static u32 update_attack_step_sub_810D3EA(BattleObject *r5, AIAttackVars *attack_vars, u32 r1) {
    SP -= 4;
    ST32(SP, LR);

    if (LD16((u32)(uintptr_t)attack_vars + oAIAttackVars_StepTimer) == 1) {
        call_object_clearAiAttackInvulnerables(r5, (u32)(uintptr_t)attack_vars);
        r1 = 0;
        ST32(LD32((u32)(uintptr_t)attack_vars + oAIAttackVars_PanelParamFlags2), r1);
    } else if (LD8((u32)(uintptr_t)attack_vars + oAIAttackVars_AttackElement) == 0) {
        ST8((u32)(uintptr_t)attack_vars + oAIAttackVars_AttackElement, 1);
        call_sub_810D4BA((u32)(uintptr_t)r5, attack_vars);
        r1 = 1;
        ST32(LD32((u32)(uintptr_t)attack_vars + oAIAttackVars_PanelParamFlags2), r1);
    }

    SP += 4;
    return r1;
}

/* battle_aiAttackStepTimerHandler_810D3EA(r5 = battle object, r7 = AI attack vars) -> r1; r2/r3/r5/r7 as the callees leave them */
Next battle_aiAttackStepTimerHandler_810D3EA(void) {
    R1 = update_attack_step_sub_810D3EA(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackHandlerArg23_810D414 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
    bool z, n, c, v;
} call_sub_810D476_result;
/* register form: generated wrapper: battle_spawnCollisionRegionWithArgShl8_810D476 has no typed C interface yet */
static inline call_sub_810D476_result call_sub_810D476(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(battle_spawnCollisionRegionWithArgShl8_810D476);
    return (call_sub_810D476_result){
        R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battle_spawnCollisionRegionWithArgShl8_810D476 with r0 = 0x23, forwarding r3 and r5 unchanged. Returns the callee's r0.
 * The other results (r1-r7, flags, lr) are left in place by the wrapper call. */
static u32 call_sub_810D476_with_type_0x23(u32 r3, u32 r5) {
    return call_sub_810D476(0x23, r3, r5).r0;
}

/* battle_aiAttackHandlerArg23_810D414(r3, r5) -> r0 via battle_spawnCollisionRegionWithArgShl8_810D476(0x23, r3, r5) */
Next battle_aiAttackHandlerArg23_810D414(void) {
    R0 = call_sub_810D476_with_type_0x23(R3, R5);
    RETURN_TO_CALLER();
}

/* ── battle_tickChargeCyclesWithShake_810D41E ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
CollisionRegionResult spawn_target_region(u32 param, u32 spawn_z, BattleObject *object);

enum {
    CHARGE_FIRST_TICK = 1,
    CHARGE_CYCLE_TICKS = 0x16,
    CHARGE_SHAKE_MAGNITUDE = 3,
    CHARGE_SHAKE_DURATION = 0x12,
    CHARGE_REGION_PARAM = 0x43,
};

/* Advance the charge counter in the AI attack vars by one tick. On the first tick
 * (counter was 0) start the charge-up camera shake. Once the counter reaches the
 * end of the cycle it wraps back to 0. Then spawn the attack's target region.
 * Returns panel_x, from spawn_target_region(). */
static u32 advance_charge_cycle(Rec_advance_charge_cycle_attack_vars *attack_vars, u32 region_arg,
                                BattleObject *object) {
    u32 cycles = attack_vars->ChargeCycles + 1;
    attack_vars->ChargeCycles = cycles;

    if (cycles == CHARGE_FIRST_TICK) {
        camera_initShakeEffect(CHARGE_SHAKE_MAGNITUDE, CHARGE_SHAKE_DURATION);
    } else if (cycles >= CHARGE_CYCLE_TICKS) {
        attack_vars->ChargeCycles = 0;
    }

    return spawn_target_region(CHARGE_REGION_PARAM, region_arg, object).panel_x;
}

/* battle_tickChargeCyclesWithShake_810D41E(r3, r5 = object, r7 = attack vars) -> r0-r3 and flags as left by the region spawn */
Next battle_tickChargeCyclesWithShake_810D41E(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, savedLR = LR;
    R1 = advance_charge_cycle(G(Rec_advance_charge_cycle_attack_vars, R7), R3, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── battle_callSub810D476With33_810D444 ── */
CollisionRegionResult spawn_target_region(u32 param, u32 spawn_z, BattleObject *object);

enum {
    TARGET_REGION_PARAM = 0x33, /* the parameter this AI routine gives its target region */
};

/* Spawn a battle target region for the object, with this routine's fixed parameter.
 * The second argument of the spawn is passed on from the caller unchanged.
 * Returns panel_x, from spawn_target_region(). */
static u32 spawn_ai_target_region(u32 region_arg, BattleObject *object) {
    return spawn_target_region(TARGET_REGION_PARAM, region_arg, object).panel_x;
}

/* battle_callSub810D476With33_810D444(r3, r5 = object) */
Next battle_callSub810D476With33_810D444(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, savedLR = LR;
    R1 = spawn_ai_target_region(R3, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── battle_aiCallSub810D516AtTimer19_810D44E ── */
void heal_targets_in_name_range(u32 self);

enum {
    HEAL_STEP_TIMER = 0x19 /* step timer value on which the targets are healed */
};

/* Attack step: when the attack element is 0 and the step timer is exactly
 * HEAL_STEP_TIMER, mark the battle object's phase as initialized and heal the
 * targets. Otherwise write no memory and call nothing.
 *
 * result receives the value that failed a check. It is not written on the heal
 * path, so it keeps what the heal routine left there.
 *
 * Known gap: on the heal path the original's flags come from the heal routine;
 * here they are reported as an equal compare. */
static void attack_step_check(const Rec_attack_step_check_attackVars *attackVars, BattleObject *battleObj,
                              u32 battleObjAddr, u32 *result) {
    u8 element = attackVars->AttackElement;
    if (element != 0) {
        *result = element;
        return;
    }

    u16 stepTimer = attackVars->StepTimer;
    if (stepTimer != HEAL_STEP_TIMER) {
        *result = stepTimer;
        return;
    }

    battleObj->PhaseInitialized = 1;
    heal_targets_in_name_range(battleObjAddr);
}

/* battle_aiCallSub810D516AtTimer19_810D44E(r5 = battle object, r7 = AI attack vars) -> r0, flags */
Next battle_aiCallSub810D516AtTimer19_810D44E(void) {
    attack_step_check(G(Rec_attack_step_check_attackVars, R7), G(BattleObject, R5), R5, &R0);
    RETURN_TO_CALLER();
}

/* ── battle_tickStepTimerAndExitAttack_810D466 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* The two values the caller gets back from ticking the attack step timer. */

/* Count down the attack step timer in the AI attack vars. When it reaches zero,
 * end the current attack state. While the timer runs, both values stay as passed in. */
AttackTimerExitOutputs tick_attack_step_timer_sub_810D466(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                          AttackTimerExitOutputs outputs) {
    if (--attack_vars->StepTimer == 0) {
        ExitAttackResult exited = exit_attack_state_object_exitAttackState(battle_object);
        outputs.exit_value = exited.ai_or_collision_data;
        outputs.ai_data = (outputs.ai_data & exited.keep_mask) | exited.ai_data;
    }
    return outputs;
}

/* battle_tickStepTimerAndExitAttack_810D466(r5 = battle object, r7 = attack vars) -> r1 r3 */
Next battle_tickStepTimerAndExitAttack_810D466(void) {
    AttackTimerExitOutputs result =
        tick_attack_step_timer_sub_810D466(G(BattleObject, R5), G(AIAttackVars, R7), (AttackTimerExitOutputs){R1, R3});
    R1 = result.exit_value;
    R3 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_spawnCollisionRegionWithArgShl8_810D476 ── */
/* object_spawnCollisionRegion: its result type comes from the headers */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    TARGET_REGION_PARAMS_BASE = 0x2D00FF00,  /* fixed part of the region's spawn parameter word */
    TARGET_REGION_ALLIANCE_COMPLEMENT = 0x85 /* the owner's alliance is subtracted from this and added to the word */
};

/* Spawn a collision region at panel (1, 1) with the object's element and no damage.
 * The spawn parameter word depends on the object's alliance. */
CollisionRegionResult spawn_target_region(u32 param, u32 spawn_z, BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 element = object->Element;
    u32 spawn_params = TARGET_REGION_PARAMS_BASE + (TARGET_REGION_ALLIANCE_COMPLEMENT - alliance);

    return spawn_collision_region_impl(1, 1, element, spawn_z, spawn_params, object, 0, param << 8);
}

/* The same spawn for callers that need nothing back. */
void spawn_battle_target_region(u32 param, u32 spawn_z, BattleObject *object) {
    spawn_target_region(param, spawn_z, object);
}

/* battle_spawnCollisionRegionWithArgShl8_810D476(r0 = param, r3 = spawn z, r5 = object) -> r1 */
Next battle_spawnCollisionRegionWithArgShl8_810D476(void) {
    u32 savedLR = LR;
    CollisionRegionResult res = spawn_target_region(R0, R3, G(BattleObject, R5));
    R1 = res.panel_x;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── battle_getAttackTargetCountByNameRange ── */
u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex);

enum {
    /* Name ID ranges of the two categories of enemy objects that are counted. */
    FIRST_NAME_RANGE_LOW = 1,
    FIRST_NAME_RANGE_HIGH = 0x36,
    SECOND_NAME_RANGE_LOW = 0x3D,
    SECOND_NAME_RANGE_HIGH = 0x184,
    /* Actor slots of the opposing side that each search scans. */
    SCANNED_ENEMY_SLOTS = 4
};

/* Counts the enemy objects matching two name ranges for the attacker's alliance.
 * The pointers of the first category are written to the output list first; the
 * second category continues after them (4 bytes per entry). */
u32 count_attack_targets(BattleObject **outList, BattleObject *attacker) {
    u32 firstCount =
        collect_enemies_in_name_range(outList, FIRST_NAME_RANGE_LOW, FIRST_NAME_RANGE_HIGH, attacker->Alliance);
    u32 secondCount = collect_enemies_in_name_range(outList + firstCount, SECOND_NAME_RANGE_LOW, SECOND_NAME_RANGE_HIGH,
                                                    attacker->Alliance);

    return secondCount + firstCount;
}

/* battle_getAttackTargetCountByNameRange(output list, attacker) -> count;
 * also leaves the second search's name range and the scanned slot count behind */
Next battle_getAttackTargetCountByNameRange(void) {
    R0 = count_attack_targets(G(BattleObject *, R0), G(BattleObject, R5));
    R1 = SECOND_NAME_RANGE_LOW;
    R2 = SECOND_NAME_RANGE_HIGH;
    R3 = SCANNED_ENEMY_SLOTS;
    RETURN_TO_CALLER();
}

/* ── battle_setTargetsInvulnerableTimeMax_810D4BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7;
} call_battle_getAttackTargetCountByNameRange_result_sub_810D4BA;
/* register form: generated wrapper: battle_getAttackTargetCountByNameRange has no typed C interface yet */
static inline call_battle_getAttackTargetCountByNameRange_result_sub_810D4BA
call_battle_getAttackTargetCountByNameRange_sub_810D4BA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_getAttackTargetCountByNameRange);
    return (call_battle_getAttackTargetCountByNameRange_result_sub_810D4BA){R0, R1, R2, R3, R4, G(BattleObject, R5),
                                                                            R6, R7};
}

void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames);
/* generated wrapper: object_setInvulnerableTime calls its typed function set_invulnerable_time_object_setInvulnerableTime directly (C values, no guest registers) */
static inline void call_object_setInvulnerableTime(u32 frames, BattleObject *obj) {
    set_invulnerable_time_object_setInvulnerableTime(obj, (u16)frames);
}

/* Registers the routine leaves behind (r0 is always 0 by the time it returns). */

#define INVULNERABLE_TIME_MAX 0xFFFF
/* 0x20-byte target list plus the word the original uses to save lr */
#define TARGET_LIST_FRAME 0x24

/* register form: the target list is a stack buffer whose guest address is passed to
 * battle_getAttackTargetCountByNameRange, so SP has to be moved to reserve it. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
InvulnerableTargetsResult make_targets_invulnerable(u32 obj, AIAttackVars *attack_vars) {
    u32 kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R7 = (u32)(uintptr_t)attack_vars;
    SP -= TARGET_LIST_FRAME;
    u32 target_list = SP;

    call_battle_getAttackTargetCountByNameRange_result_sub_810D4BA found =
        call_battle_getAttackTargetCountByNameRange_sub_810D4BA(target_list, obj);
    InvulnerableTargetsResult result = {found.r0, found.r1, found.r2, found.r3, found.r5};

    if (found.r0 != 0) {
        /* flag in the attack's parameter that there is at least one target */
        ST32((u32)(uintptr_t)attack_vars + oAIAttackVars_AiAttackParam, 1);

        u32 entry = target_list;
        u32 remaining = found.r0;
        do {
            u32 target = LD32(entry);
            call_object_setInvulnerableTime(INVULNERABLE_TIME_MAX, G(BattleObject, target));
            entry += 4;
            remaining--;
        } while (remaining != 0);

        result.r0 = 0;
        result.r1 = 1;
        result.r3 = entry; /* one past the last target in the list */
    }

    SP += TARGET_LIST_FRAME;
    InvulnerableTargetsResult closed_result = result;
    R7 = kept_r7;
    return closed_result;
}

/* battle_setTargetsInvulnerableTimeMax_810D4BA(r5 = acting object, r7 = its AI attack vars) */
Next battle_setTargetsInvulnerableTimeMax_810D4BA(void) {
    InvulnerableTargetsResult result = make_targets_invulnerable(R5, G(AIAttackVars, R7));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R5 = (u32)(uintptr_t)result.r5;
    SET_FLAGS_CMP(result.r0, 0); /* r0 is 0 on both paths: Z set, C set, V clear */
    RETURN_TO_CALLER();
}

/* ── object_clearAiAttackInvulnerables ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 count_attack_targets(BattleObject **outList, BattleObject *attacker);
typedef struct {
    u32 result;
    u32 value;
    u32 value2;
} call_battle_getAttackTargetCountByNameRange_result;
/* generated wrapper: battle_getAttackTargetCountByNameRange calls its typed function count_attack_targets directly (C values, no guest registers) */
static inline call_battle_getAttackTargetCountByNameRange_result call_battle_getAttackTargetCountByNameRange(
    BattleObject **outList, BattleObject *attacker) {
    u32 result = count_attack_targets(outList, attacker);
    return (call_battle_getAttackTargetCountByNameRange_result){result, 0x184, 4};
}

void clear_invulnerable_time(BattleObject *object);
/* generated wrapper: object_clearInvulnerableTime calls its typed function clear_invulnerable_time directly (C values, no guest registers) */
static inline void call_object_clearInvulnerableTime(BattleObject *object) {
    clear_invulnerable_time(object);
}

/* Values the original leaves behind after clearing the AI attack's invulnerabilities. */
typedef struct {
    u32 countLeftover; /* left by the target count; else as passed in */
    u32 listCursor;    /* end of the visited target list, when there were targets */
    u32 attacker;      /* the attacking object, always handed back to the caller */
} ClearAiAttackResult;

/* Clears the invulnerability timer of every target in the AI attack's name range.
 * targets is the stack buffer that the battle call fills with target objects, and
 * targetListAddr is that buffer's guest address.
 * The two leftover values are returned unchanged if the attack was already handled.
 * With no targets found, both are what the target count left behind. */
static ClearAiAttackResult clear_ai_attack_invulnerables(Rec_clear_ai_attack_invulnerables_attackVars *attackVars,
                                                         BattleObject *attacker, u32 targetListAddr,
                                                         BattleObject **targets, u32 countLeftover, u32 listCursor) {
    ClearAiAttackResult result;
    call_battle_getAttackTargetCountByNameRange_result battle;
    u32 count;

    result.countLeftover = countLeftover;
    result.listCursor = listCursor;
    result.attacker = (uintptr_t)attacker;

    /* Only act once per AI attack param: consume the flag first. */
    if (attackVars->AiAttackParam == 0) {
        return result;
    }
    attackVars->AiAttackParam = 0;

    /* The battle call fills the buffer with targets and returns how many. */
    battle = call_battle_getAttackTargetCountByNameRange(targets, attacker);
    count = battle.result;
    result.countLeftover = battle.value;
    result.listCursor = battle.value2;
    if (count == 0) {
        return result;
    }

    /* Clear the invulnerability timer of each listed target. */
    for (u32 i = 0; i < count; i++) {
        call_object_clearInvulnerableTime(targets[i]);
    }
    result.listCursor = targetListAddr + count * sizeof(*targets);
    return result;
}

/* Thin adapter. The 0x24 bytes cover the original's pushed return address slot plus the
 * 0x20-byte target buffer, so the buffer lands at the same guest address as in the original. */
Next object_clearAiAttackInvulnerables(void) {
    /* register form: the battle call writes into a stack buffer whose guest address is passed on */
    SP -= 0x24;
    ClearAiAttackResult res = clear_ai_attack_invulnerables(G(Rec_clear_ai_attack_invulnerables_attackVars, R7),
                                                            G(BattleObject, R5), SP, G(BattleObject *, SP), R2, R3);
    SP += 0x24;
    R2 = res.countLeftover;
    R3 = res.listCursor;
    R5 = res.attacker;
    /* Every path ends with C set and V clear (no borrow, no overflow). Z and N are clobbered. */
    SET_FLAGS_CMP(1, 0);
    RETURN_TO_CALLER();
}

/* ── battle_addMaxHPToTargetsWithEffect_810D516 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
} call_battle_getAttackTargetCountByNameRange_result_sub_810D516;
/* register form: generated wrapper: battle_getAttackTargetCountByNameRange has no typed C interface yet */
static inline call_battle_getAttackTargetCountByNameRange_result_sub_810D516
call_battle_getAttackTargetCountByNameRange_sub_810D516(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_getAttackTargetCountByNameRange);
    return (call_battle_getAttackTargetCountByNameRange_result_sub_810D516){R0, R1, R2, R3, R4, R5, R6, R7};
}

typedef struct {
    u32 r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7;
} call_spawn_t1_0x0_EffectObject_result_sub_810D516;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_810D516 call_spawn_t1_0x0_EffectObject_sub_810D516(u32 r1,
                                                                                                           u32 r2,
                                                                                                           u32 r3,
                                                                                                           u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_810D516){R2, R3, R4, G(BattleObject, R5), R6, R7};
}

/* register form: generated wrapper: object_addHP has no typed C interface yet */
static inline void call_object_addHP(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_addHP);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_810D516(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    TARGET_LIST_BYTES = 0x10, /* room for four object pointers */
    FRAME_BYTES = 4 + 0x10,   /* saved lr slot + target list */
    OBJECT_POSITION = 0x34,   /* X, Y, Z words of a battle object */
    HEAL_EFFECT_ID = 6
};

/* Fully heal every battle object found by the name-range target search,
 * with an effect on each one and a single sound if there were any. */
/* register form: the target list is a stack buffer whose guest address is passed to the
 * search routine, and r1/r3/r5 must be restored around the per-target calls as the
 * original does, since they are left for PlaySoundEffect and the caller. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void heal_targets_in_name_range(u32 self) {
    u32 kept_r5 = R5;
    /* the guest calls below take these registers from here */
    R5 = self;
    SP -= FRAME_BYTES;
    u32 targetList = SP;

    call_battle_getAttackTargetCountByNameRange_result_sub_810D516 found =
        call_battle_getAttackTargetCountByNameRange_sub_810D516(targetList, self);
    u32 count = found.r0;
    SET_FLAGS_CMP(count, 0);

    if (count != 0) {
        u32 entry = targetList;
        u32 remaining = count;
        do {
            Rec_heal_targets_in_name_range_target *target = G(Rec_heal_targets_in_name_range_target, LD32(entry));
            u32 x = LD32((u32)(uintptr_t)target + OBJECT_POSITION);
            u32 y = LD32((u32)(uintptr_t)target + OBJECT_POSITION + 4);
            u32 z = LD32((u32)(uintptr_t)target + OBJECT_POSITION + 8);

            R5 = (u32)(uintptr_t)target;
            call_spawn_t1_0x0_EffectObject_result_sub_810D516 spawned =
                call_spawn_t1_0x0_EffectObject_sub_810D516(x, y, z, HEAL_EFFECT_ID);
            /* adding MaxHP fills the HP bar */
            call_object_addHP(LD16((u32)(uintptr_t)spawned.r5 + oBattleObject_MaxHP), (u32)(uintptr_t)spawned.r5);

            entry += 4;
            remaining--;
        } while (remaining != 0);

        R1 = found.r1;
        R3 = entry;
        R5 = found.r5;
        SET_FLAGS_CMP(1, 1); /* flags of the final loop decrement */
        call_PlaySoundEffect_sub_810D516(SOUND_UNK_8A, found.r2);
    }

    SP += FRAME_BYTES;
    R5 = kept_r5;
}

/* battle_addMaxHPToTargetsWithEffect_810D516(r5 = battle object) */
Next battle_addMaxHPToTargetsWithEffect_810D516(void) {
    heal_targets_in_name_range(R5);
    RETURN_TO_CALLER();
}

/* ── sub_810D590 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7;
    bool c, v;
} call_object_clearAiAttackInvulnerables_result_sub_810D590;
/* register form: generated wrapper: object_clearAiAttackInvulnerables has no typed C interface yet */
static inline call_object_clearAiAttackInvulnerables_result_sub_810D590
call_object_clearAiAttackInvulnerables_sub_810D590(BattleObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(object_clearAiAttackInvulnerables);
    return (call_object_clearAiAttackInvulnerables_result_sub_810D590){R2, R3, R4,           G(BattleObject, R5),
                                                                       R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline void call_battle_objectUpdateDispatchPhase_80165C2_sub_810D590(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6,
                                                                             u32 r7) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
}

/* Per-frame update of a battle object's phase. While its current phase is 0, clear its
 * AI attack invulnerability and reset its extra variables. Then always run the phase
 * dispatcher with the (possibly updated) registers. */
static void update_battle_object_phase(u32 r2, u32 r3, u32 r4, BattleObject *object, u32 r6, u32 r7) {
    if (object->CurPhase == 0) {
        call_object_clearAiAttackInvulnerables_result_sub_810D590 cleared =
            call_object_clearAiAttackInvulnerables_sub_810D590(object, r7);
        /* The callee's registers carry into the dispatcher call. */
        r2 = cleared.r2;
        r3 = cleared.r3;
        r4 = cleared.r4;
        object = cleared.r5;
        r6 = cleared.r6;
        r7 = cleared.r7;
        object->ExtraWord60 = 0;
    }
    call_battle_objectUpdateDispatchPhase_80165C2_sub_810D590(r2, r3, r4, (uintptr_t)object, r6, r7);
}

/* sub_810D590: thin adapter. The dispatcher wrapper leaves its results in the guest
 * registers, so nothing needs to be copied back here. */
Next sub_810D590(void) {
    update_battle_object_phase(R2, R3, R4, G(BattleObject, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_runAiFrameAndPostStep_810D5A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7;
    bool c, v;
} call_object_clearAiAttackInvulnerables_result_sub_810D5A6;
/* register form: generated wrapper: object_clearAiAttackInvulnerables has no typed C interface yet */
static inline call_object_clearAiAttackInvulnerables_result_sub_810D5A6
call_object_clearAiAttackInvulnerables_sub_810D5A6(BattleObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(object_clearAiAttackInvulnerables);
    return (call_object_clearAiAttackInvulnerables_result_sub_810D5A6){R2, R3, R4,           G(BattleObject, R5),
                                                                       R6, R7, CARRY_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r1, r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7, r8, r9, r10, r11, r12;
} call_battleObject_initAndRunAI_8016B02_result;
/* register form: generated wrapper: battleObject_initAndRunAI_8016B02 has no typed C interface yet */
static inline call_battleObject_initAndRunAI_8016B02_result call_battleObject_initAndRunAI_8016B02(u32 r4, u32 r5,
                                                                                                   u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battleObject_initAndRunAI_8016B02);
    return (call_battleObject_initAndRunAI_8016B02_result){R1, R2,  R3,  R4, G(BattleObject, R5), R6, R7, R8,
                                                           R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2, r3, r4;
    BattleObject *r5;
    u32 r6, r7;
    bool z, n, c, v;
} call_sub_810D4BA_result_sub_810D5A6;
/* register form: generated wrapper: battle_setTargetsInvulnerableTimeMax_810D4BA has no typed C interface yet */
static inline call_sub_810D4BA_result_sub_810D5A6 call_sub_810D4BA_sub_810D5A6(u32 r5, AIAttackVars *r7) {
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_setTargetsInvulnerableTimeMax_810D4BA);
    return (call_sub_810D4BA_result_sub_810D5A6){
        R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Per-frame AI step for one battle object (battleObject_runAiFrameAndPostStep_810D5A6).
 *   1. On the first pass (phase not initialized, has extra vars), clear the AI attack invulnerabilities.
 *   2. Run the object's AI.
 *   3. Unless the object is in action 4, or has no extra vars, run the post-AI routine.
 * Returns the object pointer as the original leaves it in r5. */
/* register form: the callees leave stack addresses in output registers (r3), so they must run at the
 * original's stack depth (one word pushed). */
static u32 battle_object_ai_step(u32 r4, BattleObject *object, AIAttackVars *r7, u32 r8) {
    SP -= 4;

    /* First-pass setup: clear attack invulnerabilities. */
    if (LD8((u32)(uintptr_t)object + oBattleObject_PhaseInitialized) == 0 &&
        LD32((u32)(uintptr_t)object + oBattleObject_ExtraVars) != 0) {
        call_object_clearAiAttackInvulnerables_result_sub_810D5A6 cleared =
            call_object_clearAiAttackInvulnerables_sub_810D5A6(object, (u32)(uintptr_t)r7);
        r4 = cleared.r4;
        object = cleared.r5;
        r7 = G(AIAttackVars, cleared.r7);
    }

    /* Run the object's AI. */
    call_battleObject_initAndRunAI_8016B02_result ai =
        call_battleObject_initAndRunAI_8016B02(r4, (u32)(uintptr_t)object, (u32)(uintptr_t)r7, r8);
    object = ai.r5;
    r7 = G(AIAttackVars, ai.r7);

    /* Post-AI routine, skipped for action 4 and for objects without extra vars. */
    if (LD8((u32)(uintptr_t)object + oBattleObject_CurAction) != CUR_ACTION_WAIT_ANIM &&
        LD32((u32)(uintptr_t)object + oBattleObject_ExtraVars) != 0) {
        call_sub_810D4BA_result_sub_810D5A6 post = call_sub_810D4BA_sub_810D5A6((u32)(uintptr_t)object, r7);
        object = post.r5;
    }

    SP += 4;
    return (u32)(uintptr_t)object;
}

/* battleObject_runAiFrameAndPostStep_810D5A6(r4, r5 = object, r7, r8) -> r5 */
Next battleObject_runAiFrameAndPostStep_810D5A6(void) {
    R5 = battle_object_ai_step(R4, G(BattleObject, R5), G(AIAttackVars, R7), R8);
    RETURN_TO_CALLER();
}

/* ── battle_objThinkCustom ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearAiAttackInvulnerables has no typed C interface yet */
static inline void call_object_clearAiAttackInvulnerables_battle_objThinkCustom(BattleObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(object_clearAiAttackInvulnerables);
}

/* register form: generated wrapper: battle_objectStatePendingCommit has no typed C interface yet */
static inline void call_battle_objectStatePendingCommit(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_objectStatePendingCommit);
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
    bool z, n, c, v;
} call_sub_810D4BA_result_battle_objThinkCustom;
/* register form: generated wrapper: battle_setTargetsInvulnerableTimeMax_810D4BA has no typed C interface yet */
static inline call_sub_810D4BA_result_battle_objThinkCustom call_sub_810D4BA_battle_objThinkCustom(u32 r5,
                                                                                                   AIAttackVars *r7) {
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_setTargetsInvulnerableTimeMax_810D4BA);
    return (call_sub_810D4BA_result_battle_objThinkCustom){
        R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* battle_objThinkCustom: per-object AI think step.
 *  1. On the first think of a phase (PhaseInitialized == 0) for an object that has
 *     ExtraVars, clear its AI attack invulnerabilities.
 *  2. Always commit the pending object state.
 *  3. Unless the current action is 6 or there are no ExtraVars, run the custom think.
 * r0 is the action-6 value (6), 0 when there are no ExtraVars, or battle_setTargetsInvulnerableTimeMax_810D4BA's r0.
 * The original's push {lr} lowers SP for the callees, so the adapter moves SP and
 * this function stores the saved LR at the new SP. */
#define CUR_ACTION_NO_THINK 6

static u32 think_custom_pass(u32 r4, BattleObject *r5, AIAttackVars *r7, u32 r8, u32 *frame_sp, u32 saved_lr) {
    /* push {lr}: the saved LR sits at the lowered SP. */
    *frame_sp = saved_lr;

    if (r5->PhaseInitialized == 0 && r5->ExtraWord60 != 0) {
        call_object_clearAiAttackInvulnerables_battle_objThinkCustom(r5, (u32)(uintptr_t)r7);
    }

    call_battle_objectStatePendingCommit(r4, (u32)(uintptr_t)r5, (u32)(uintptr_t)r7, r8);

    if (r5->CurAction == CUR_ACTION_NO_THINK) {
        return CUR_ACTION_NO_THINK;
    }
    if (r5->ExtraWord60 == 0) {
        return 0;
    }

    /* Known gap: on this path the original's flags are battle_setTargetsInvulnerableTimeMax_810D4BA's own, which the
     * adapter below overwrites with the compare-equal flags. Not verified. */
    return call_sub_810D4BA_battle_objThinkCustom((u32)(uintptr_t)r5, r7).r0;
}

/* Thin adapter. The SP adjustment is a register-form exception: the original's
 * push {lr} makes the callees run on a lower stack, and their results depend on SP.
 * The early-return paths compare equal values (cmp 6,6 or cmp 0,0), which is
 * Z=1 N=0 C=1 V=0 and what SET_FLAGS_CMP(R0, R0) sets. */
Next battle_objThinkCustom(void) {
    /* register form: push {lr} moves SP for the callees, so SP changes here. */
    SP -= 4;
    R0 = think_custom_pass(R4, G(BattleObject, R5), G(AIAttackVars, R7), R8, G(u32, SP), LR);
    SP += 4;
    SET_FLAGS_CMP(R0, R0);
    RETURN_TO_CALLER();
}

/* ── battle_virusHoverBobHandler_810D5F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_clearAiAttackInvulnerables has no typed C interface yet */
static inline void call_object_clearAiAttackInvulnerables_sub_810D5F6(BattleObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(object_clearAiAttackInvulnerables);
}

/* register form: generated wrapper: battle_hoverBobObjectUpdate has no typed C interface yet */
static inline void call_battle_hoverBobObjectUpdate(BattleObject *r5, u32 r7, u32 r8) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_hoverBobObjectUpdate);
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6, r7;
    bool z, n, c, v;
} call_sub_810D4BA_result_sub_810D5F6;
/* register form: generated wrapper: battle_setTargetsInvulnerableTimeMax_810D4BA has no typed C interface yet */
static inline call_sub_810D4BA_result_sub_810D5F6 call_sub_810D4BA_sub_810D5F6(u32 r5, AIAttackVars *r7) {
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(battle_setTargetsInvulnerableTimeMax_810D4BA);
    return (call_sub_810D4BA_result_sub_810D5F6){
        R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* Per-frame step for a battle object. It clears the object's AI attack invulnerabilities
 * once, when the phase is not yet initialized and the object has extra vars. It then runs
 * the hover/bob update. Unless the object is in action 7, it runs the extra-vars step.
 * The result is r0, plus the operands whose compare sets the flags the original leaves. */
typedef struct {
    u32 r0;
    u32 cmpLhs;
    u32 cmpRhs;
} ObjectStepResult_sub_810D5F6;

static ObjectStepResult_sub_810D5F6 battle_object_step_sub_810D5F6(BattleObject *obj, AIAttackVars *r7_context,
                                                                   u32 hover_arg) {
    /* Clear AI attack invulnerabilities once per object, while its phase is uninitialized. */
    if (obj->PhaseInitialized == 0 && obj->ExtraWord60 != 0) {
        call_object_clearAiAttackInvulnerables_sub_810D5F6(obj, (u32)(uintptr_t)r7_context);
    }

    call_battle_hoverBobObjectUpdate(obj, (u32)(uintptr_t)r7_context, hover_arg);

    /* Action 7 ends here: the flags are those of "cmp CurAction, #7". */
    u32 cur_action = obj->CurAction;
    if (cur_action == 7) {
        return (ObjectStepResult_sub_810D5F6){.r0 = cur_action, .cmpLhs = cur_action, .cmpRhs = 7};
    }

    /* No extra vars: the flags are those of "cmp ExtraVars, #0". */
    u32 extra_vars = obj->ExtraWord60;
    if (extra_vars == 0) {
        return (ObjectStepResult_sub_810D5F6){.r0 = extra_vars, .cmpLhs = extra_vars, .cmpRhs = 0};
    }

    /* Extra-vars step. Its flags are left by the callee in CPU state, and this
     * struct cannot reproduce them with SET_FLAGS_CMP. KNOWN GAP: the adapter's
     * SET_FLAGS_CMP below overwrites them with an N/Z-only approximation, so C and V
     * are not exact on this path. Needs a register-form note or a different
     * flag-return mechanism. */
    call_sub_810D4BA_result_sub_810D5F6 step = call_sub_810D4BA_sub_810D5F6((u32)(uintptr_t)obj, r7_context);
    return (ObjectStepResult_sub_810D5F6){.r0 = step.r0, .cmpLhs = step.r0, .cmpRhs = 0};
}

/* The original does `push {lr}` on entry and `pop {pc}` on exit. The callees run with SP
 * 4 lower, and a callee can leave a stack address in r3, so the frame must be reproduced.
 * register form: SP is adjusted around the callees and LR is stored at the new top of
 * stack, exactly as push {lr} does; the matching pop is the SP += 4. */
static ObjectStepResult_sub_810D5F6 battle_object_step_framed(BattleObject *obj, AIAttackVars *r7_context,
                                                              u32 hover_arg, u32 lr) {
    SP -= 4;
    ST32(SP, lr);
    ObjectStepResult_sub_810D5F6 step = battle_object_step_sub_810D5F6(obj, r7_context, hover_arg);
    SP += 4;
    return step;
}

/* battle_virusHoverBobHandler_810D5F6(r5 = object, r7, r8 = hover arg, lr = return address) -> r0 */
Next battle_virusHoverBobHandler_810D5F6(void) {
    ObjectStepResult_sub_810D5F6 step = battle_object_step_framed(G(BattleObject, R5), G(AIAttackVars, R7), R8, LR);
    R0 = step.r0;
    SET_FLAGS_CMP(step.cmpLhs, step.cmpRhs);
    RETURN_TO_CALLER();
}

/* ── battle_aiSetAttackByCounter_810D61E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_810D61E(BattleObject *object) {
    return object_read_flags(object);
}

u32 set_attack_zero(u32 attack, u32 object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_sub_810D61E(u32 attack, u32 object) {
    set_attack_zero(attack, object);
}

enum {
    COUNTED_ATTACKS_PER_CYCLE = 3,        /* counted attacks before the cycle's special one */
    SPECIAL_ATTACK_OBJECT_FLAGS = 0xA000, /* object flags that select the timed special attack */

    ATTACK_TIMED_SPECIAL = 9,
    ATTACK_COUNTED = 10,
    ATTACK_PLAIN_SPECIAL = 11,

    COUNTED_DIFFICULTY_TIER = 3,
    COUNTED_ATTACK_BOOST = 0x14,
    COUNTED_TIMER_OR_CYCLES = 0x15,
    COUNTED_STEP_INDEX = 2,
    COUNTED_SCRATCH_VALUE = 0xC,
    COUNTED_ATTACK_PARAM = 0xE
};

/* AI data block with the AI state that follows the AI data header, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    AIState State;
} AIDataWithState;

/* Panel-choose callback used by every AI attack: virusAI_choosePanel_810D69A, with the Thumb bit set. */
static void set_panel_choose_callback(Rec_set_panel_choose_callback_attackVars *attackVars) {
    attackVars->PanelChooseCallback = A_virusAI_choosePanel_810D69A + 1;
}

/* Starts the next AI attack for a battle object, filling the AI attack-vars block.
 * Every path ends by setting the object's attack. */
static void start_ai_attack(BattleObject *battleObject, Rec_set_panel_choose_callback_attackVars *attackVars) {
    AIData *aiData = battleObject->AIDataPtr;
    AIState *aiState = &((AIDataWithState *)aiData)->State;
    u8 aiVersion = aiData->Version_16;
    u8 attackCounter = aiState->AttackCounter;

    if (attackCounter >= COUNTED_ATTACKS_PER_CYCLE) {
        /* Every fourth attack: reset the counter, then pick the flagged or plain variant. */
        aiState->AttackCounter = 0;

        if (call_object_getFlag_sub_810D61E(battleObject) & SPECIAL_ATTACK_OBJECT_FLAGS) {
            /* Flagged object: short timed attack. */
            attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
            call_object_setAttack0_sub_810D61E(ATTACK_TIMED_SPECIAL, (uintptr_t)battleObject);
        } else {
            /* Plain variant: duration from the per-version table. */
            set_panel_choose_callback(attackVars);
            attackVars->AiDifficultyTier = aiVersion;
            attackVars->AttackDuration = byte_810D58A[aiVersion];
            attackVars->PanelParamFlags2 = (uintptr_t)battleObject->ExtraVars;
            call_object_setAttack0_sub_810D61E(ATTACK_PLAIN_SPECIAL, (uintptr_t)battleObject);
        }
    } else {
        /* Normal attack: advance the counter and set up the full attack state. */
        aiState->AttackCounter = attackCounter + 1;
        set_panel_choose_callback(attackVars);
        attackVars->AttackDuration = aiAttackDurationByVersion_810D584[aiVersion];
        attackVars->AiDifficultyTier = COUNTED_DIFFICULTY_TIER;
        attackVars->AttackBoost2 = COUNTED_ATTACK_BOOST;
        attackVars->TimerOrCycles = COUNTED_TIMER_OR_CYCLES;
        attackVars->SubStepIndex = 1;
        attackVars->AttackStepIndex = COUNTED_STEP_INDEX;
        attackVars->ScratchVar = COUNTED_SCRATCH_VALUE;
        attackVars->AiAttackParam = COUNTED_ATTACK_PARAM;
        call_object_setAttack0_sub_810D61E(ATTACK_COUNTED, (uintptr_t)battleObject);
    }
}

/* battle_aiSetAttackByCounter_810D61E(r5 = battle object, r7 = AI attack vars) -> r1 (left by object_setAttack0) */
Next battle_aiSetAttackByCounter_810D61E(void) {
    start_ai_attack(G(BattleObject, R5), G(Rec_set_panel_choose_callback_attackVars, R7));
    RETURN_TO_CALLER();
}

/* ── virusAI_choosePanel_810D69A ── */
u32 object_read_flags(BattleObject *object);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelDraw draw_flagged_panel_with_seed_sign(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                            BattleObject *enemy_object, u32 *seed_sign);

/* Object flag bit 14: when set, the object stands on the panel it reports in its own
 * PanelX/PanelY fields. When clear, the panel comes from the alliance-dependent check. */
#define OBJECT_FLAG_DIRECT_PANEL (1u << 14)

typedef struct {
    u32 x;
    u32 y;
    u32 yMask;        /* bits of y to report; the others stay as the panel check left them */
    u32 quotient;     /* random quotient from the panel check */
    u32 quotientMask; /* bits of quotient to report; the others stay as they were left */
} PanelChoice_virusAI_choosePanel_810D69A;

/* Returns the panel an object should choose. The alliance-dependent flag check
 * (used when OBJECT_FLAG_DIRECT_PANEL is clear) may replace the position with
 * its own result, otherwise the object's own panel is returned. The offset list
 * address keeps the value passed in when the check does not run.
 * quotient_value is set from the last panel_flag_check call; it stays as it is when there is none. */
static PanelChoice_virusAI_choosePanel_810D69A chooseObjectPanel(BattleObject *object, const u32 *paramTable,
                                                                 const s8 *offsetTable, u32 *quotient_value) {
    PanelChoice_virusAI_choosePanel_810D69A choice;
    choice.yMask = ~0u;
    choice.quotient = 0;
    choice.quotientMask = 0;

    u32 objectFlags = object_read_flags(object);

    /* Flag set: the object is already on its panel. */
    if (objectFlags & OBJECT_FLAG_DIRECT_PANEL) {
        choice.x = object->PanelX;
        choice.y = object->PanelY;
        return choice;
    }

    /* Flag clear: look up alliance-dependent panel parameters and run the panel flag check. */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    PanelParamPair params = get_alliance_dependent_panel_param_args(paramTable, object);
    u32 seed_sign = 0;
    PanelDraw panel_draw =
        draw_flagged_panel_with_seed_sign(panelX, panelY, params.param, params.args, offsetTable, object, &seed_sign);
    *quotient_value =
        (panel_draw.panel.quotient & panel_draw.panel.keepMask) | (seed_sign & ~panel_draw.panel.keepMask);
    PanelFlagResult_panelFlagCheck_8015D80 check = panel_draw.panel;

    choice.quotient = check.quotient;
    choice.quotientMask = check.keepMask;

    /* Check returned non-zero: use its result position. */
    if (check.resultBits != 0) {
        choice.x = check.resultBits;
        choice.y = check.pickedY;
        choice.yMask = check.keepMask;
        return choice;
    }

    /* Check returned zero: fall back to the object's own panel. */
    choice.x = object->PanelX;
    choice.y = object->PanelY;
    return choice;
}

/* virusAI_choosePanel_810D69A: r5 = battle object -> r0 = panel X, r1 = panel Y */
Next virusAI_choosePanel_810D69A(void) {
    PanelChoice_virusAI_choosePanel_810D69A choice =
        chooseObjectPanel(G(BattleObject, R5), G(u32, A_byte_810D6D4), G(s8, A_byte_810D6C8), &R3);
    R0 = choice.x;
    R1 = (choice.y & choice.yMask) | (R1 & ~choice.yMask);
    R3 = (choice.quotient & choice.quotientMask) | (R3 & ~choice.quotientMask);
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentStep_810D7E4 ── */
/* The attack-step state of an AI attack vars block is stored as a byte offset
 * into the game's table of 4-byte step handlers. */
enum {
    STEP_CHARGE_AND_SHOOT = 0,
    STEP_ATTACK_TICK = 4,
    STEP_COUNTDOWN_AND_SPAWN = 8,
    STEP_EXIT_AFTER_DELAY_aiAttack_runCurrentStep_810D7E4 = 12,

    /* Thumb code addresses of handlers, as the handler table holds them */
    COUNTDOWN_AND_SPAWN_HANDLER = 0x0810D8EB,
    EXIT_AFTER_DELAY_HANDLER = 0x081097BB
};

u32 charge_and_shoot_step(Rec_fire_charged_shot_aiData *aiData, BattleObject *battleObj,
                          Rec_begin_charge_attackVars *attackVars);
u32 tick_ai_attack(Rec_tick_ai_attack_object *object, Rec_tick_ai_attack_vars *vars, u32 sound_r2);
void run_attack_step_sub_810D8EA(BattleObject *battleObject, Rec_run_attack_step_sub_810D8EA_attackVars *attackVars,
                                 u32 *scratchAddressOut);
ExitDelayResult exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(BattleObject *object,
                                                                                          u32 useAltExit,
                                                                                          AIAttackVars *attackVars);

/* Run the current step of this AI attack. stepValueOut receives the value the
 * step leaves behind: its own value, or else the handler's code address. */
static void run_attack_step_sub_810D7E4(AIAttackVars *attackVars, Rec_fire_charged_shot_aiData *aiData,
                                        BattleObject *battleObject, u32 soundArg, u32 *stepValueOut) {
    switch (attackVars->HitElement) {
    case STEP_CHARGE_AND_SHOOT:
        *stepValueOut = charge_and_shoot_step(aiData, battleObject, (Rec_begin_charge_attackVars *)attackVars);
        break;
    case STEP_ATTACK_TICK:
        *stepValueOut =
            tick_ai_attack((Rec_tick_ai_attack_object *)battleObject, (Rec_tick_ai_attack_vars *)attackVars, soundArg);
        break;
    case STEP_COUNTDOWN_AND_SPAWN:
        *stepValueOut = COUNTDOWN_AND_SPAWN_HANDLER;
        run_attack_step_sub_810D8EA(battleObject, (Rec_run_attack_step_sub_810D8EA_attackVars *)attackVars,
                                    stepValueOut);
        break;
    case STEP_EXIT_AFTER_DELAY_aiAttack_runCurrentStep_810D7E4:
        *stepValueOut = EXIT_AFTER_DELAY_HANDLER;
        exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(battleObject, 0, attackVars);
        break;
    default:
        /* past the end of the handler table: not a valid step */
        break;
    }
}

/* aiAttack_runCurrentStep_810D7E4(r2 = sound argument, r4 = AI data, r5 = battle object, r7 = AI attack vars)
 * -> r1 as the step leaves it */
Next aiAttack_runCurrentStep_810D7E4(void) {
    u32 objectAddress = R5, savedValue = R6;
    run_attack_step_sub_810D7E4(G(AIAttackVars, R7), G(Rec_fire_charged_shot_aiData, R4), G(BattleObject, R5), R2, &R1);
    R5 = objectAddress;
    R6 = savedValue;
    RETURN_TO_CALLER();
}

/* ── ai_attackVars_stepChargeAndShoot_810D808 ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
FrontDirection front_direction_of(BattleObject *obj);
SpawnType4Result spawn_type4_with_extra_vars(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler, u32 extraVars);
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    CHARGE_FRAMES = 38,         /* length of the windup countdown */
    COUNTER_WINDOW_FRAMES = 30, /* counter time given at the start of the windup */
    CHARGE_OBJECT_ANIM = 5,     /* animation given to the attached object when the charge starts */
    HIGHLIGHT_BLINK_BIT = 4,    /* countdown bit: the target panel is not highlighted while it is set */
    SHOT_PARAMS_FLAG = 1 << 24  /* fixed flag in the shot's parameter word */
};

/* Start a charge: mark the attack as charging, set the charge countdown and counter window,
 * and switch the attached object (if any) to its charging animation. */
static void begin_charge(BattleObject *battleObj, Rec_begin_charge_attackVars *attackVars) {
    attackVars->AttackElement = 1;
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battleObj);
    attackVars->ChargeCycles = CHARGE_FRAMES;
    battleObj->CurAnim = 1; /* animation: windup */
    set_counter_time(COUNTER_WINDOW_FRAMES, battleObj, 0);

    /* The slot holds a pointer to a battle object. */
    BattleObject **attachedSlot = (BattleObject **)attackVars->PanelChooseCallback;
    BattleObject *attached = *attachedSlot;
    if (attached != NULL) {
        attached->CurAnim = CHARGE_OBJECT_ANIM;
    }
}

/* Charge finished: fire the type-4 shot aimed one panel ahead of the object,
 * then release the attached object and advance the attack. */
static void fire_charged_shot(Rec_fire_charged_shot_aiData *aiData, BattleObject *battleObj,
                              Rec_begin_charge_attackVars *attackVars) {
    /* Pack the shot parameters: version in bits 16+, boost-1 in bits 8+,
     * a fixed flag bit, and the step timer in the low halfword. */
    u32 versionBits = aiData->Version_16 << 16;
    u32 boostBits = (attackVars->AttackBoost2 - 1u) << 8;
    u32 shotParams = versionBits | boostBits | SHOT_PARAMS_FLAG | attackVars->StepTimer;

    u32 spawnX = front_direction_of(battleObj).facing_multiplier;
    spawnX += battleObj->PanelX;
    u32 spawnY = battleObj->PanelY;
    u32 damage = attackVars->Damage;
    u32 scratch = (uintptr_t)attackVars->ScratchVar;
    spawn_type4_with_extra_vars(spawnX, spawnY, 1, 0, shotParams, battleObj, damage, scratch);

    attackVars->SubStepIndex = 1;
    battleObj->CurAnim = CUR_ANIM_SETTLE;

    /* If there is still an attached object, start destroying it and forget it. */
    BattleObject **attachedSlot = (BattleObject **)attackVars->PanelChooseCallback;
    BattleObject *attached = *attachedSlot;
    if (attached != NULL) {
        set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(attached, 0);
        *attachedSlot = NULL;
    }

    *attackVars->ScratchVar = 1;
    attackVars->HitElement = AI_ATTACK_STEP_START;
}

/* One step of the charge-and-shoot attack. Returns the last highlighted panel row,
 * or the blink bit if the highlight was skipped. */
u32 charge_and_shoot_step(Rec_fire_charged_shot_aiData *aiData, BattleObject *battleObj,
                          Rec_begin_charge_attackVars *attackVars) {
    if (attackVars->AttackElement == 0) {
        begin_charge(battleObj, attackVars);
    }

    /* Count the charge down; the shot fires when it reaches zero. */
    if (--attackVars->ChargeCycles == 0) {
        fire_charged_shot(aiData, battleObj, attackVars);
    }

    if (attackVars->ChargeCycles & HIGHLIGHT_BLINK_BIT) {
        return HIGHLIGHT_BLINK_BIT;
    }

    /* Highlight the target panel one step ahead of the object. */
    u32 panelX = front_direction_of(battleObj).facing_multiplier;
    panelX += battleObj->PanelX;
    u32 panelY = battleObj->PanelY;
    u32 mirror = battleObj->Alliance ^ battleObj->DirectionFlip;
    u32 panelList = attackVars->TimerOrCycles;
    return highlight_panels_in_list(panelX, panelY, panelList, mirror).panel_row;
}

Next ai_attackVars_stepChargeAndShoot_810D808(void) {
    u32 aiDataAddress = R4, objectAddress = R5, savedValue = R6, attackVarsAddress = R7;
    R1 = charge_and_shoot_step(G(Rec_fire_charged_shot_aiData, R4), G(BattleObject, R5),
                               G(Rec_begin_charge_attackVars, R7));
    R4 = aiDataAddress;
    R5 = objectAddress;
    R6 = savedValue;
    R7 = attackVarsAddress;
    RETURN_TO_CALLER();
}

/* ── battleAiAttackTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    ATTACK_TICK_SOUND = 0x2C + 0xFF, /* sound effect repeated during the countdown */
    ATTACK_TICK_SOUND_PERIOD = 0x10, /* frames between repeats */
    ATTACK_NEXT_ANIM = 3,
    ATTACK_NEXT_CHARGE_CYCLES = 0x16,
    ATTACK_NEXT_HIT_ELEMENT = 8,
};

/* One frame of the AI attack countdown. While the watched word is non-zero, play a
 * periodic sound and run the step timer down; once the timer expires (or the word is
 * zero), set up the object and attack vars for the next phase.
 * Returns the watched word, which the original leaves in r1 on every path. */
u32 tick_ai_attack(Rec_tick_ai_attack_object *object, Rec_tick_ai_attack_vars *vars, u32 sound_r2) {
    u32 watched = *vars->ScratchVar;

    if (watched != 0) {
        if (--vars->SubStepIndex == 0) {
            vars->SubStepIndex = ATTACK_TICK_SOUND_PERIOD;
            call_PlaySoundEffect(ATTACK_TICK_SOUND, sound_r2);
        }

        if (--vars->StepTimer != 0) {
            return watched;
        }
    }

    object->CurAnim = ATTACK_NEXT_ANIM;
    vars->StepTimer = vars->AttackDuration;
    vars->ChargeCycles = ATTACK_NEXT_CHARGE_CYCLES;
    vars->HitElement = ATTACK_NEXT_HIT_ELEMENT;
    return watched;
}

/* battleAiAttackTick(r5 = battle object, r7 = AI attack vars, r2 passed to the sound call) -> r1 */
Next battleAiAttackTick(void) {
    R1 = tick_ai_attack(G(Rec_tick_ai_attack_object, R5), G(Rec_tick_ai_attack_vars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_countdownThenSpawnOwnedObject_810D8EA ── */
u32 spawn_owned_object_once(BattleObject *object);

/* AI attack step: counts down the step timer and the charge counter. When the charge counter
 * runs out, it stops the object's animation, sets the scratch flag, spawns the object's owned
 * auxiliary object (only once) and writes the hit element.
 * When the charge runs out, the scratch flag's address is stored in *scratchAddressOut before
 * the spawn call, which may replace it; otherwise *scratchAddressOut is left unchanged. */
void run_attack_step_sub_810D8EA(BattleObject *battleObject, Rec_run_attack_step_sub_810D8EA_attackVars *attackVars,
                                 u32 *scratchAddressOut) {
    attackVars->StepTimer--;

    if (--attackVars->ChargeCycles != 0) {
        return; /* still charging */
    }

    battleObject->CurAnim = 0;

    u32 *scratchVar = attackVars->ScratchVar;
    *scratchVar = 1;

    *scratchAddressOut = (uintptr_t)scratchVar;
    spawn_owned_object_once(battleObject);

    attackVars->HitElement = AI_ATTACK_STEP_INTRO;
}

/* Thin adapter: r5 = battle object, r7 = AI attack vars; r1 receives the scratch flag address. */
Next aiAttack_countdownThenSpawnOwnedObject_810D8EA(void) {
    u32 savedR4 = R4;
    run_attack_step_sub_810D8EA(G(BattleObject, R5), G(Rec_run_attack_step_sub_810D8EA_attackVars, R7), &R1);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleInitObjectExtraVarsFromVersion ── */
u32 spawn_owned_object_once(BattleObject *object);

/* Entries per half of the version table: the second value sits this far past the first. */
enum { VERSION_TABLE_STRIDE = 6 };

typedef struct {
    u32 secondValue; /* last value written, to the second extra var */
    u8 *table;       /* address of the version table */
    u32 version;     /* AI version used to index the table */
} VersionExtraVars;

/* Spawn the object's auxiliary entity if it has none yet, then set the battle
 * object's first two extra vars according to its AI version. */
static VersionExtraVars init_extra_vars_from_version(BattleObject *object) {
    VersionExtraVars result;

    spawn_owned_object_once(object);

    result.version = object->AIDataPtr->Version_16;
    result.table = battleAiVersionExtraVarTable_810D964;

    object->ExtraWord60 = result.table[result.version];

    result.secondValue = result.table[result.version + VERSION_TABLE_STRIDE];
    object->ExtraWord64 = result.secondValue;

    return result;
}

/* battleInitObjectExtraVarsFromVersion(r5 = battle object) */
Next battleInitObjectExtraVarsFromVersion(void) {
    u32 saved_r4 = R4;
    VersionExtraVars result = init_extra_vars_from_version(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}
