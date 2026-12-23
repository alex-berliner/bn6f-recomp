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
/* aiAttack_dispatchHitElementHandler_810C448: dispatch to the handler for this attack's hit element.
 * Looks up a code address in attackHitElementTablePtr_810C458's table by the
 * attack's HitElement byte (the original uses it as a byte offset, unscaled),
 * calls that handler with r0 = hit element and r7 = attack vars, then returns
 * to the caller. Returns the caller's return address, which the handler
 * clobbers through lr. */

/* Calls the handler at `handler` with r0 = hitElement and r7 = attackVars,
 * as the original's `mov lr, pc; bx r1` does. */
static void call_hit_element_handler(u32 handler, u32 hitElement, u32 attackVars) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = hitElement;
    R1 = handler;
    R7 = attackVars;
    GUEST_CALL_ADDR(handler);
}

/* Picks the handler for the attack's hit element, calls it, and returns the
 * caller's return address so the adapter can restore lr. */
static u32 dispatch_hit_element(AIAttackVars *attackVars, u32 returnAddress) {
    u32 hitElement = attackVars->HitElement;
    u32 handler = off_810C45C[hitElement / sizeof(*off_810C45C)];
    call_hit_element_handler(handler, hitElement, (uintptr_t)attackVars);
    return returnAddress;
}

/* aiAttack_dispatchHitElementHandler_810C448(r5, r6, r7 = attack vars, r10 = toolkit, lr = return address) */
Next aiAttack_dispatchHitElementHandler_810C448(void) {
    LR = dispatch_hit_element(G(AIAttackVars, R7), LR);
    RETURN_TO_CALLER();
}

/* ── sub_810C46C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool object_can_move(BattleObject *object);
/* generated wrapper: object_canMove calls its typed function object_can_move directly (C values, no guest registers) */
static inline bool call_object_canMove(u32 object) {
    bool result = object_can_move(G(BattleObject, object));
    return result == 0;
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_sub_810C46C(u32 flagBits, u32 object) {
    return object_set_flag1(flagBits, G(BattleObject, object)).flags;
}

typedef struct { u32 r3, r4; BattleObject *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_sub_810C46C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810C46C call_PlaySoundEffect_sub_810C46C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810C46C){ R3, R4, G(BattleObject, R5), R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_object_setCounterTime_result_sub_810C46C;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_sub_810C46C call_object_setCounterTime_sub_810C46C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_sub_810C46C){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result call_object_exitAttackState(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result call_sprite_getFrameParameters(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Begin an attack if the object is free to move: lock sliding, set the attack
 * flags, play the attack sound and start the attack animation. If it cannot
 * move, end the attack state instead. If the attack is already running, latch
 * the hit element when the sprite frame has flag 0x80 set.
 * Returns the value the original leaves in r1 on each path: 0x80 for the
 * running-attack path (the tst mask), otherwise the r1 returned by the last callee. */
static u32 attack_begin_or_end(u32 obj, u32 param_r6, AIAttackVars *attack) {
    if (attack->AttackElement != 0) {
        call_sprite_getFrameParameters_result frame = call_sprite_getFrameParameters(obj);
        if (frame.r0 & 0x80)
            attack->HitElementAndAttackElement = AI_ATTACK_STEP_START;
        return 0x80;
    }

    if (call_object_canMove(obj)) {
        call_object_exitAttackState_result exit_result =
            call_object_exitAttackState(obj, param_r6, (uintptr_t)attack);
        return exit_result.r1;
    }

    attack->AttackElement = 1;
    call_object_setFlag1_sub_810C46C(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* The second setFlag1's r2 is the value PlaySoundEffect receives in r2. */
    u32 flags2 =
        call_object_setFlag1_sub_810C46C(1 << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);

    /* PlaySoundEffect may change r5, so later steps use the r5 it returns. */
    call_PlaySoundEffect_result_sub_810C46C sfx = call_PlaySoundEffect_sub_810C46C(0xC9, flags2);

    call_object_setCounterTime_result_sub_810C46C counter = call_object_setCounterTime_sub_810C46C(0x1E, (u32)(uintptr_t)sfx.r5);
    sfx.r5->CurAnim = 1;
    return counter.r1;
}

/* sub_810C46C(r5 = object, r6 = extra, r7 = AI attack vars) */
Next sub_810C46C(void) {
    R1 = attack_begin_or_end(R5, R6, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnEffectAndHitObject_810C4B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){ R0, R1 };
}

typedef struct { BattleObject *r5; AIAttackVars *r7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ G(BattleObject, R5), G(AIAttackVars, R7) };
}

typedef struct { u32 r1, r2, r3, r5; AIAttackVars *r7; } call_battle_spawnObject3COnPanel_result;
/* register form: generated wrapper: battle_spawnObject3COnPanel has no typed C interface yet */
static inline call_battle_spawnObject3COnPanel_result call_battle_spawnObject3COnPanel(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_spawnObject3COnPanel);
    return (call_battle_spawnObject3COnPanel_result){ R1, R2, R3, R5, G(AIAttackVars, R7) };
}

/* aiAttack_spawnEffectAndHitObject_810C4B4: 0810C4B4-0810C4EE THUMB, bn6f dat31.s:109.
 * Sets the actor's animation to 2, spawns an effect object on its panel
 * (effect ID depends on alliance XOR direction flip), then spawns the hit
 * object on the same panel with the effect's attack vars' damage and sets
 * the hit element to 8. The wrappers leave r1/r3/r5 (and r7) as the
 * original returns them. */
static void spawn_attack_effect_and_hit(BattleObject *actor) {
    actor->CurAnim = CUR_ANIM_SETTLE;

    /* Effect object, spawned at the actor's panel. */
    call_object_getCoordinatesForPanels_result coords = call_object_getCoordinatesForPanels(
        actor->PanelX,
        actor->PanelY);

    u32 side = actor->Alliance ^ actor->DirectionFlip;
    u32 effectId = (side << 8) + 0x61;
    call_spawn_t1_0x0_EffectObject_result effect = call_spawn_t1_0x0_EffectObject(
        coords.r0, coords.r1, 0, effectId);

    /* The effect call returns the actor (r5) and attack vars (r7) used below. */
    BattleObject *hitActor = effect.r5;
    AIAttackVars *hitAttackVars = effect.r7;

    /* Hit object, spawned on the same panel with the attack's damage. */
    u32 panelX = hitActor->PanelX;
    u32 panelY = hitActor->PanelY;
    u32 damage = hitAttackVars->DamageAndExtraDamage;
    call_battle_spawnObject3COnPanel_result hit = call_battle_spawnObject3COnPanel(
        panelX, panelY, 0, 0x10u << 16, 0x10000, (u32)(uintptr_t)hitActor, damage);

    /* Store the hit element through the attack vars the hit call returned (r7). */
    hit.r7->HitElementAndAttackElement = AI_ATTACK_STEP_NEXT_STEP;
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

/* ── sub_810C4EE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_sub_810C4EE;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_810C4EE call_sprite_getFrameParameters_sub_810C4EE(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_810C4EE){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Hit-element check for sub_810C4EE (bn6f 0810C4EE).
 * Calls sprite_getFrameParameters on the battle object. If bit 0x80 of its result is set,
 * switches the object to animation 3 and stores element 0xC in the attack vars.
 * Returns 0x80, the value the original leaves in r1 on both paths. */
static u32 apply_hit_element_if_flagged(BattleObject *battleObject, u16 *attackVars) {
    u32 frameParams = call_sprite_getFrameParameters_sub_810C4EE((u32)(uintptr_t)battleObject).r0;

    if (frameParams & 0x80) {
        battleObject->CurAnim = CUR_ANIM_ANIM_WAIT;
        *attackVars = AI_ATTACK_STEP_INTRO;
    }
    return 0x80;
}

/* sub_810C4EE(r5 = battle object, r7 = attack vars) -> r1; r3 is left as the callee set it */
Next sub_810C4EE(void) {
    R1 = apply_hit_element_if_flagged(G(BattleObject, R5), G(u16, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810C508 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_sub_810C508;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_810C508 call_sprite_getFrameParameters_sub_810C508(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_810C508){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag(u32 clear_mask, u32 object) {
    clear_object_flags(clear_mask, G(BattleObject, object));
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_810C508;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_810C508 call_object_exitAttackState_sub_810C508(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_810C508){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Ends the attack state of an object whose current frame has flag 0x80 set.
 * Returns the value r1 holds on return: 0x80 when the flag is clear (the
 * original sets r1 = 0x80 before its test), else r1 from object_exitAttackState. */
static u32 end_attack_if_frame_flagged(BattleObject *object, u32 r6, u32 r7) {
    call_sprite_getFrameParameters_result_sub_810C508 frame = call_sprite_getFrameParameters_sub_810C508((uintptr_t)object);
    if ((frame.r0 & 0x80) == 0)
        return 0x80;

    /* Stop the current animation, clear the 0x40 flag, then leave the attack state. */
    object->CurAnim = 0;
    call_object_clearFlag(OBJ_CLEAR_FLAG_GLIDE_END, (uintptr_t)object);
    return call_object_exitAttackState_sub_810C508((uintptr_t)object, r6, r7).r1;
}

/* sub_810C508(r5 = object, r6, r7, lr) -> r1 (r3 left by the last callee) */
Next sub_810C508(void) {
    R1 = end_attack_if_frame_flagged(G(BattleObject, R5), R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_810C524 ── */
/* Run the hit element handler for the current attack.
 * The handler table is at A_off_810C538 (the literal pool at A_off_810C534 holds its address).
 * The index is a raw byte offset, not scaled by 4, so it is kept as is.
 * The handler gets the element and its own address; the attack variables pointer is left unchanged. */

/* register form: the handler is reached through a code address (mov lr, pc; bx rN),
 * so it has no typed signature. Whatever it leaves in the guest registers is the result. */
static void run_hit_handler(u32 element, u32 handler) {
    R0 = element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_hit_element_sub_810C524(AIAttackVars *attack_vars) {
    u32 element = attack_vars->HitElement;
    u32 handler = off_810C538[element / sizeof(*off_810C538)]; /* Hit element handler table, byte-indexed */
    run_hit_handler(element, handler);
}

Next sub_810C524(void) {
    dispatch_hit_element_sub_810C524(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810C544 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r4; bool z, n; } call_object_canMove_result_sub_810C544;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_810C544 call_object_canMove_sub_810C544(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_810C544){ R1, R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_810C544;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810C544 call_PlaySoundEffect_sub_810C544(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810C544){ R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r4, r6, r7; bool z, n, c, v; } call_object_updateCollisionData_result;
/* register form: generated wrapper: object_updateCollisionData has no typed C interface yet */
static inline call_object_updateCollisionData_result call_object_updateCollisionData(u32 r1, u32 r2, u32 r3, u32 r5) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(object_updateCollisionData);
    return (call_object_updateCollisionData_result){ R2, R3, R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_object_getPanelParameters_result_sub_810C544;
/* register form: generated wrapper: object_getPanelParameters has no typed C interface yet */
static inline call_object_getPanelParameters_result_sub_810C544 call_object_getPanelParameters_sub_810C544(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getPanelParameters);
    return (call_object_getPanelParameters_result_sub_810C544){ R0, R3 };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_810C544;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_810C544 call_object_reservePanel_sub_810C544(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_810C544){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_sub_810C544(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_object_setPanelAlliance_result;
/* register form: generated wrapper: object_setPanelAlliance has no typed C interface yet */
static inline call_object_setPanelAlliance_result call_object_setPanelAlliance(u32 r0, u32 r1, u32 r2, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R7 = r7;
    GUEST_CALL(object_setPanelAlliance);
    return (call_object_setPanelAlliance_result){ R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: object_setPanelAllianceTimerLong has no typed C interface yet */
static inline void call_object_setPanelAllianceTimerLong(u32 r0) {
    R0 = r0;
    GUEST_CALL(object_setPanelAllianceTimerLong);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_object_exitAttackState_result_sub_810C544;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_810C544 call_object_exitAttackState_sub_810C544(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_810C544){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_810C544: attack step. Picks a target panel with the AI callback, reserves the panel,
 * then either starts the move (sets velocity, animation 4) or ends the attack state.
 * Entry: r2 = sound argument, r5 = battle object, r6 = entry value passed on to exit,
 * r7 = AI attack vars. r1 is the dx value only on the attack path; elsewhere it is the
 * value the last callee left. */

#define PANEL_PARAM_ALLIANCE_BIT       0x20u
#define PANEL_PARAM_USE_OWN_PANEL_MASK 0x0F880080u

typedef struct {
    bool write_r1;   /* true: the original leaves r1 = dx on this path */
    u32 r1;
} AttackStepResult;

typedef struct {
    u32 panel_x;     /* r0 returned by the panel-choice callback */
    u32 panel_y;     /* r1 returned by the panel-choice callback */
    u32 r6;          /* r6 the callback left; the exit path passes it on */
} PanelChoice_sub_810C544;

/* register form: a call through a code address (mov lr, pc; bx r1); no wrapper covers it.
 * r0 = target object pointer, r1 = callback address. Returns r0, r1 and the r6 the callee left. */
static PanelChoice_sub_810C544 call_panel_choose_callback(u32 target_object, u32 callback) {
    R0 = target_object;
    R1 = callback;
    GUEST_CALL_ADDR(callback);
    return (PanelChoice_sub_810C544){ R0, R1, R6 };
}

/* register form: GBA BIOS Div (SWI 6). r0 = numerator, r1 = denominator; returns quotient in r0. */
static u32 bios_div(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Object cannot move, or no panel was chosen: clear HasMoved and leave the attack state. */
static AttackStepResult end_attack_state(u32 obj, u32 r6_value, AIAttackVars *vars) {
    vars->HasMoved = 0;
    call_object_exitAttackState_sub_810C544(obj, r6_value, (uintptr_t)vars);
    return (AttackStepResult){ false, 0 };
}

/* Mark the panel the object will move onto, then reserve it. */
static void reserve_future_panel(BattleObject *obj, u32 panel_x, u32 panel_y) {
    obj->FuturePanelX = panel_x;
    obj->FuturePanelY = panel_y;
    call_object_reservePanel_sub_810C544(panel_x, panel_y, (uintptr_t)obj);
}

static AttackStepResult attack_choose_and_reserve_panel(u32 sound_arg, BattleObject *obj,
                                                        u32 entry_r6, AIAttackVars *vars) {
    u32 current_r6 = entry_r6;   /* r6 as the callees leave it */

    if (call_object_canMove_sub_810C544((uintptr_t)obj).z)
        return end_attack_state((uintptr_t)obj, current_r6, vars);

    current_r6 = call_PlaySoundEffect_sub_810C544(0xC8, sound_arg).r6;
    current_r6 = call_object_updateCollisionData(0x35, 2, 3, (uintptr_t)obj).r6;

    /* Ask the AI callback which panel to target. */
    PanelChoice_sub_810C544 choice = call_panel_choose_callback(
        (uintptr_t)vars->TargetObjectPtr,
        vars->PanelChooseCallback);
    current_r6 = choice.r6;
    if (choice.panel_x == 0)
        return end_attack_state((uintptr_t)obj, current_r6, vars);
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
        reserve_future_panel(obj, obj->PanelX,
                             obj->PanelY);
        vars->HitElementAndAttackElement = AI_ATTACK_STEP_NEXT_STEP;
    } else {
        reserve_future_panel(obj, vars->TargetPanelX,
                             vars->TargetPanelY);
        vars->HitElementAndAttackElement = AI_ATTACK_STEP_START;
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
    u32 speed_quotient = bios_div(0x28u << 16, scratch);
    obj->XVelocity = speed_quotient * dx;
    obj->CurAnim = CUR_ANIM_DESPAWN;
    return (AttackStepResult){ true, dx };
}

/* sub_810C544(r2 = sound arg, r5 = object, r6 = entry r6, r7 = attack vars) */
Next sub_810C544(void) {
    /* The original pushes and pops r4, r6 and r7, so undo any changes the callees made. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    AttackStepResult step = attack_choose_and_reserve_panel(R2, G(BattleObject, R5), R6, G(AIAttackVars, R7));
    /* Only the attack path sets r1 = dx; elsewhere keep the r1 the last callee left. */
    u32 take_dx = 0u - (u32)step.write_r1;
    R1 = (step.r1 & take_dx) | (R1 & ~take_dx);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_810C604 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion(u32 battle_object) {
    clear_collision_region_object_clearCollisionRegion(G(BattleObject, battle_object));
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion(u32 region, u32 object) {
    set_collision_region_object_setCollisionRegion(G(BattleObject, object), (u8)region);
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates(u32 obj) {
    set_panels_from_object(G(BattleObject, obj));
}

typedef struct { u32 r1, r2, r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result call_object_updateCollisionPanels(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result){ R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels(u32 battleObject) {
    set_coordinates_from_panels(G(BattleObject, battleObject));
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_810C604(u32 clear_mask, u32 object) {
    clear_object_flags(clear_mask, G(BattleObject, object));
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_810C604(u32 flagBits, u32 object) {
    object_set_flag1(flagBits, G(BattleObject, object));
}

u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
/* generated wrapper: object_updateCollisionData calls its typed function update_collision_data directly (C values, no guest registers) */
static inline void call_object_updateCollisionData_sub_810C604(u32 self_table_arg, u32 target_table_arg, u32 hit_modifier_base, u32 obj) {
    update_collision_data(G(BattleObject, obj), hit_modifier_base, self_table_arg, target_table_arg);
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_810C604;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_810C604 call_object_exitAttackState_sub_810C604(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_810C604){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Results sub_810C604 leaves in r1 and r3 for its callers. */
typedef struct {
    u32 r1;
    u32 r3;
} AttackStepResult_sub_810C604;

#define COLLISION_FLAG_MASK 0x0C000000

/* One frame of a panel-to-panel move: slide the object, count the step timer
 * down, and when it runs out, settle the object on its target panel and end
 * the attack state. Returns the r1/r3 values the original leaves behind. */
static AttackStepResult_sub_810C604 advance_attack_step(BattleObject *obj, u32 r6, AIAttackVars *attack) {
    AttackStepResult_sub_810C604 result;
    call_object_updateCollisionPanels_result panels;
    call_object_exitAttackState_result_sub_810C604 exitState;
    CollisionData *collisionData = obj->CollisionDataPtr;
    u32 r1 = 0;
    u32 r3 = (uintptr_t)collisionData;
    u32 panelXY;
    u32 stepTimer;
    u32 chargeCycles;
    u32 remaining;
    u32 futureX;
    u32 futureY;

    /* Standing on a collision-flagged tile: release the old region. */
    if (collisionData->FlagsFromCollision & COLLISION_FLAG_MASK) {
        attack->ScratchPointerOrPanel = obj->PanelXY;
        call_object_clearCollisionRegion((uintptr_t)obj);
    }

    /* If the object is on a different panel than before, claim the new region. */
    panelXY = obj->PanelXY;
    if (panelXY != attack->ScratchPointerOrPanel)
        call_object_setCollisionRegion(1, (uintptr_t)obj);

    /* Move the object by its horizontal velocity. */
    obj->XCoord = obj->XCoord + obj->XVelocity;

    /* Halfway through the move, snap the panel bookkeeping to the coordinates. */
    stepTimer = attack->StepTimer;
    chargeCycles = attack->ChargeCycles;
    r1 = chargeCycles;
    r3 = (uintptr_t)collisionData;
    if (stepTimer == chargeCycles) {
        call_object_setPanelsFromCoordinates((uintptr_t)obj);
        panels = call_object_updateCollisionPanels((uintptr_t)obj);
        r1 = panels.r1;
        r3 = panels.r3;
    }

    /* Count the step timer down (16-bit). Keep going while it was not yet zero. */
    remaining = (stepTimer - 1) & 0xFFFF;
    attack->StepTimer = remaining;
    if (stepTimer != 0) {
        result.r1 = r1;
        result.r3 = r3;
        return result;
    }

    /* Timer expired: land on the target panel and finish the move. */
    futureX = obj->FuturePanelX;
    obj->PanelX = futureX;
    futureY = obj->FuturePanelY;
    obj->PanelY = futureY;
    call_object_removePanelReserve(futureX, futureY, (uintptr_t)obj);
    call_object_setCoordinatesFromPanels((uintptr_t)obj);
    call_object_updateCollisionPanels((uintptr_t)obj);
    call_object_clearFlag_sub_810C604(0x40, (uintptr_t)obj);
    call_object_setFlag1_sub_810C604(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, (uintptr_t)obj);
    call_object_setCollisionRegion(1, (uintptr_t)obj);
    attack->HasMoved = 1;
    obj->CurAnim = 0;
    call_object_updateCollisionData_sub_810C604(1, 2, 3, (uintptr_t)obj);

    /* Leaving the attack state is the last call, so its r1/r3 are the final ones. */
    exitState = call_object_exitAttackState_sub_810C604((uintptr_t)obj, r6, (uintptr_t)attack);
    result.r1 = exitState.r1;
    result.r3 = exitState.r3;
    return result;
}

/* sub_810C604(r5 = object, r6 = r6 input, r7 = attack vars) -> r1, r3 */
Next sub_810C604(void) {
    AttackStepResult_sub_810C604 result = advance_attack_step(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R1 = result.r1;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── sub_810C686 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_810C686(u32 battle_object) {
    clear_collision_region_object_clearCollisionRegion(G(BattleObject, battle_object));
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_810C686(u32 region, u32 object) {
    set_collision_region_object_setCollisionRegion(G(BattleObject, object), (u8)region);
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_sub_810C686(u32 obj) {
    set_panels_from_object(G(BattleObject, obj));
}

typedef struct { u32 r1, r2, r3, r4, r6; } call_object_updateCollisionPanels_result_sub_810C686;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_810C686 call_object_updateCollisionPanels_sub_810C686(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_810C686){ R1, R2, R3, R4, R6 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_810C686;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810C686 call_PlaySoundEffect_sub_810C686(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810C686){ R2, R3, R4, R5, R6, R7, R10 };
}

/* What the slide step leaves in r1 and r3, which callers read. */
typedef struct {
    u32 r1;
    u32 r3;
} SlideStepRegs;

/* One step of a battle object sliding horizontally.
 * Updates its collision region, moves it by its X velocity and counts down the step timer.
 * When the timer equals the charge cycle count, it updates the object's panels,
 * plays a sound and reverses the X velocity. */
static SlideStepRegs step_sliding_object(BattleObject *object, Rec_step_sliding_object_attackVars *attackVars) {
    SlideStepRegs regs;
    CollisionData *collisionData = object->CollisionDataPtr;

    /* On these collision flags, remember the current panel and clear the region there. */
    if (collisionData->FlagsFromCollision & 0xC000000) {
        attackVars->ScratchPointerOrPanel = object->PanelXY;
        call_object_clearCollisionRegion_sub_810C686((uintptr_t)object);
    }

    /* Restore the collision region unless still on the remembered panel. */
    if (object->PanelXY !=
        attackVars->ScratchPointerOrPanel)
        call_object_setCollisionRegion_sub_810C686(1, (uintptr_t)object);

    u32 xVelocity = object->XVelocity;
    object->XCoord = object->XCoord + xVelocity;

    u32 stepTimer = attackVars->StepTimer;
    u32 chargeCycles = attackVars->ChargeCycles;

    if (stepTimer == chargeCycles) {
        attackVars->StepTimer = stepTimer + 1;
        call_object_setPanelsFromCoordinates_sub_810C686((uintptr_t)object);
        call_object_updateCollisionPanels_result_sub_810C686 panels =
            call_object_updateCollisionPanels_sub_810C686((uintptr_t)object);
        call_PlaySoundEffect_result_sub_810C686 sound = call_PlaySoundEffect_sub_810C686(0xC8, panels.r2);

        /* Turn around. */
        object->XVelocity = object->XVelocity * 0xFFFFFFFFu;
        attackVars->HitElement = AI_ATTACK_STEP_START;

        regs.r1 = 0xFFFFFFFFu;
        regs.r3 = sound.r3;
    } else {
        attackVars->StepTimer = attackVars->StepTimer - 1;

        regs.r1 = chargeCycles;
        regs.r3 = (uintptr_t)collisionData;
    }
    return regs;
}

/* sub_810C686(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next sub_810C686(void) {
    SlideStepRegs regs = step_sliding_object(G(BattleObject, R5), G(Rec_step_sliding_object_attackVars, R7));
    R1 = regs.r1;
    R3 = regs.r3;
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
/* Start the attack script for an object. Its AI state's script id picks an
 * init handler from the table at A_off_810C748. The handler is called with
 * the object, AI data and AI state in r5, r4 and r6. */
static void call_attack_init_handler(u32 handler, u32 script_id, u32 object,
                                     u32 ai_data, u32 ai_state) {
    /* register form: the original calls the handler through a code address
     * (mov lr, pc; bx r1) and restores r4, r6 and lr from the stack after it.
     * The caller's values are kept in locals and written back after the call. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_lr = LR;
    R0 = script_id;
    R1 = handler;
    R4 = ai_data;
    R5 = object;
    R6 = ai_state;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
    R6 = saved_r6;
    LR = saved_lr;
}

static void run_attack_script_init(BattleObject *object) {
    AIData *ai_data = object->AIDataPtr;
    AIState *ai_state = G(AIState, (uintptr_t)ai_data + 0x80);
    u32 script_id = ai_state->ScriptId;
    /* The literal pool word at aiAttackScriptInitTablePtr_810C744 is the
     * address of the table itself. */
    u32 table = A_off_810C748;
    u32 handler = LD32(table + script_id);
    call_attack_init_handler(handler, script_id, (uintptr_t)object, (uintptr_t)ai_data, (uintptr_t)ai_state);
}

/* aiAttack_dispatchScriptInitHandler_810C72E: dispatch to the attack script init handler for object r5.
 * Nothing is returned; r1, r3, r5, r8-r12 are left by the handler. */
Next aiAttack_dispatchScriptInitHandler_810C72E(void) {
    run_attack_script_init(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initSniperAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool c, v; } call_object_setAttack0_result_object_initSniperAttack;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_object_initSniperAttack call_object_setAttack0_object_initSniperAttack(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_object_initSniperAttack){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack number handed to object_setAttack0 and the AI script step used by a Sniper attack. */
#define SNIPER_ATTACK_NUMBER 9
#define SNIPER_ATTACK_SCRIPT_ID 4

/* Start a Sniper style attack: load the first step timer for this enemy version,
 * set up the object's attack and switch the AI to the sniper attack script. */
static void init_sniper_attack(AIData *ai_data, u32 object, AIState *ai_state, AIAttackVars *attack_vars) {
    u8 version = ai_data->Version_16;

    /* One step timer per version: 120, 100, 80, 60, 60, 60 */
    attack_vars->StepTimer = byte_810C770[version];

    call_object_setAttack0_object_initSniperAttack(SNIPER_ATTACK_NUMBER, object);

    ai_state->ScriptId = SNIPER_ATTACK_SCRIPT_ID;
}

/* object_initSniperAttack(r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars)
 * -> r1 as left by object_setAttack0 */
Next object_initSniperAttack(void) {
    init_sniper_attack(G(AIData, R4), R5, G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810C776 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_useSelectedChip_result;
/* register form: generated wrapper: battle_useSelectedChip has no typed C interface yet */
static inline call_battle_useSelectedChip_result call_battle_useSelectedChip(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_useSelectedChip);
    return (call_battle_useSelectedChip_result){ R0, R1, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_810C776(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setAttack0_result_sub_810C776;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_sub_810C776 call_object_setAttack0_sub_810C776(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_sub_810C776){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sniper attack setup. Clears the object's extra vars and uses the selected chip. If no chip
 * was used, it arms the panel-choose callback, sets the attack scratch value and the attack-0
 * action, then moves the AI to script 8. The chip call returns the object in r5, and the
 * original uses that r5 for the later calls. */
static void setup_sniper_attack(Rec_setup_sniper_attack_ai_data *ai_data, BattleObject *battle_object, u8 *ai_state, Rec_setup_sniper_attack_attack_vars *attack_vars) {
    battle_object->ExtraWord60 = 0;

    call_battle_useSelectedChip_result chip = call_battle_useSelectedChip((uintptr_t)battle_object, (uintptr_t)attack_vars);
    if (chip.r0 != 0)
        return;     /* a chip was used, so there is nothing more to set up */

    /* The original reuses r5 as returned by the chip call for the calls below */
    u32 object = chip.r5;

    attack_vars->PanelChooseCallback = A_sub_810C850 + 1;

    /* Shift by 1 if the object has any of the 0xA000 flag bits set, else by 0 */
    u32 shift = (call_object_getFlag_sub_810C776(object) & 0xA000) != 0;

    /* Per-version value from the byte table (off_810C7AC holds the address A_byte_810C7B0) */
    u32 version = ai_data->Version_16;
    u32 scratch_value = (u32)byte_810C7B0[version] << shift;
    attack_vars->ScratchVar = scratch_value;

    call_object_setAttack0_sub_810C776(0xA, object);
    *ai_state = AI_SCRIPT_ATTACK;
}

Next sub_810C776(void) {
    setup_sniper_attack(G(Rec_setup_sniper_attack_ai_data, R4), G(BattleObject, R5), G(u8, R6), G(Rec_setup_sniper_attack_attack_vars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810C7B6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; AIData *r4; BattleObject *r5; AIState *r6; AIAttackVars *r7; } call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result;
/* register form: generated wrapper: FindBattleActorsWithNonzeroParam_ReturnCountAndSum has no typed C interface yet */
static inline call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum(u32 r0, u32 r1, u32 r2, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(FindBattleActorsWithNonzeroParam_ReturnCountAndSum);
    return (call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result){ R0, R3, G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7) };
}

typedef struct { u32 r1, r2; bool c, v; } call_object_setAttack0_result_sub_810C7B6;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_sub_810C7B6 call_object_setAttack0_sub_810C7B6(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_sub_810C7B6){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag_sub_810C7B6(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

/* Attack setup of the AI routine at 0810C7B6 (bn6f dat31.s). */

#define FLAG_MASK_DOUBLE_TIMER 0xA000u  /* battle object flag bits that double the step timer */

/* ARM register shifts use only the low byte of the amount and give 0 for 32 and up. */
static u32 lsl_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= 32)
        return 0;
    return value << amount;
}

/* Shared tail (entry loc_810C7F4): set the attack step timer from the AI version's table
 * entry, doubled when shift is 1, queue attack 9, then set the AI script to 4. Returns 4. */
static u32 set_step_timer_and_script(Rec_set_step_timer_and_script_aiData *aiData, u32 battleObj, u8 *aiState,
                                     Rec_set_step_timer_and_script_attackVars *attackVars, u32 shift) {
    u32 version = aiData->Version_16;
    u32 baseTimer = byte_810C814[version];

    attackVars->StepTimer = lsl_reg(baseTimer, shift);
    call_object_setAttack0_sub_810C7B6(9, battleObj);
    *aiState = AI_SCRIPT_WAIT;
    return 4;
}

/* Taken when ExtraVars is already set or the scan found other actors: clear the current
 * animation, then pick the timer shift from the battle object's flags. */
static u32 set_step_timer_from_flags(Rec_set_step_timer_and_script_aiData *aiData, BattleObject *battleObj, u8 *aiState, Rec_set_step_timer_and_script_attackVars *attackVars) {
    u32 shift = 0;

    battleObj->CurAnim = 0;
    if ((call_object_getFlag_sub_810C7B6((uintptr_t)battleObj) & FLAG_MASK_DOUBLE_TIMER) != 0)
        shift = 1;
    return set_step_timer_and_script(aiData, (uintptr_t)battleObj, aiState, attackVars, shift);
}

/* Attack setup for sub_810C7B6. When the battle object has no ExtraVars yet and no other
 * actor matches the scan, fill in the damage values, queue attack 11 and mark ExtraVars
 * as done (returns 1). */
static u32 ai_attack_setup(BattleObject *battleObj, AIData *aiData, AIState *aiState, AIAttackVars *attackVars) {
    call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum_result scan;

    if (battleObj->ExtraWord60 != 0)
        return set_step_timer_from_flags(G(Rec_set_step_timer_and_script_aiData, aiData), battleObj, (u8 *)aiState, G(Rec_set_step_timer_and_script_attackVars, attackVars));

    scan = call_FindBattleActorsWithNonzeroParam_ReturnCountAndSum(0x60, 0x25, 0x2A, battleObj);
    /* The scan leaves these registers changed; the rest of the routine uses the new values. */
    battleObj = scan.r5;
    aiData = scan.r4;
    aiState = scan.r6;
    attackVars = scan.r7;

    if (scan.r0 != 0)
        return set_step_timer_from_flags(G(Rec_set_step_timer_and_script_aiData, aiData), battleObj, (u8 *)aiState, G(Rec_set_step_timer_and_script_attackVars, attackVars));

    /* No other actor matched: set the damage values and queue attack 11. */
    attackVars->Damage = byte_810C81A[aiData->Version_16];
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;
    call_object_setAttack0_sub_810C7B6(11, (u32)(uintptr_t)battleObj);
    battleObj->ExtraWord60 = 1;
    return 1;
}

/* sub_810C7B6(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) -> r0 */
Next sub_810C7B6(void) {
    R0 = ai_attack_setup(G(BattleObject, R5), G(AIData, R4), G(AIState, R6), G(AIAttackVars, R7));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* loc_810C7F4(r2 = timer shift, r4..r7 as above) -> r0. The jumper's {lr} is on the guest stack. */
Next loc_810C7F4(void) {
    R0 = set_step_timer_and_script(G(Rec_set_step_timer_and_script_aiData, R4), R5, G(u8, R6), G(Rec_set_step_timer_and_script_attackVars, R7), R2);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(0);
}

/* ── battle_useSelectedChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChip;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChip call_battle_getSelectedChipForUse_800ED90_battle_useSelectedChip(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChip){ R0, R1, R2, R3, R5, R6, R7 };
}

u32 battle_get_chip_use_frame_counter(Toolkit *toolkit);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_useSelectedChip(void) {
    return battle_get_chip_use_frame_counter(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_somethingWriteChipParams_80126E4_result_battle_useSelectedChip;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result_battle_useSelectedChip call_somethingWriteChipParams_80126E4_battle_useSelectedChip(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result_battle_useSelectedChip){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_object_setAttack0_result_battle_useSelectedChip;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_useSelectedChip call_object_setAttack0_battle_useSelectedChip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_useSelectedChip){ R1, R2 };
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
typedef struct {
    u32 result;   /* 1 if the selected chip was used, else 0 */
    u32 r1;       /* r1 as the original leaves it on the path taken */
    u32 r4;
    u32 r6;
} UseChipResult;

/* Use the chip selected for this turn, if one is selected and the battle state allows it.
 * Returns the outcome together with the saved registers to restore. */
static UseChipResult use_selected_chip(u32 selector, u32 entry_r4, u32 entry_r6) {
    UseChipResult out = { 0, 0, entry_r4, entry_r6 };

    call_battle_getSelectedChipForUse_800ED90_result_battle_useSelectedChip sel =
        call_battle_getSelectedChipForUse_800ED90_battle_useSelectedChip(selector);
    out.r1 = sel.r1;
    if (sel.r3 == 0)                       /* no chip selected */
        return out;

    u32 chip_index = sel.r0 & CHIP_INDEX_MASK;

    if ((s32)call_battle_getStateUnk40_800A704_battle_useSelectedChip() < CHIP_USE_MIN_STATE) {
        out.r1 = CHIP_USE_MIN_STATE;       /* the compared value stays in r1 */
        return out;                        /* battle state too low to use a chip */
    }

    call_somethingWriteChipParams_80126E4_result_battle_useSelectedChip wrote =
        call_somethingWriteChipParams_80126E4_battle_useSelectedChip(chip_index, sel.r5, sel.r7);
    call_object_setAttack0_result_battle_useSelectedChip attack = call_object_setAttack0_battle_useSelectedChip(wrote.r0, wrote.r5);
    call_battleObject_decrementChipHeldAndClearChip_800F322_battle_useSelectedChip(wrote.r5);

    out.r1 = attack.r1;
    out.result = 1;
    return out;
}

/* battle_useSelectedChip: 0810C820-0810C850 THUMB.
 * Returns r0 = 1 if a chip was used, else 0. r4 and r6 are restored to their entry values. */
Next battle_useSelectedChip(void) {
    UseChipResult res = use_selected_chip(R5, R4, R6);
    R0 = res.result;
    R1 = res.r1;
    R4 = res.r4;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── sub_810C850 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_810C850(BattleObject *object) {
    return object_read_flags(object);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_810C850(u32 obj) {
    return front_direction_of(G(BattleObject, obj)).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct { u32 param; u32 args; } call_GetAllianceDependentPanelParamArgs_result;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result call_GetAllianceDependentPanelParamArgs(u32 table, u32 object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), G(BattleObject, object));
    return (call_GetAllianceDependentPanelParamArgs_result){ result.param, result.args };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result_sub_810C850;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_810C850 call_object_checkPanelParameters_sub_810C850(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_810C850){ R0, R2, R3, R4, R5 };
}

/* Panel choose callback (battlePanelChooseCallback_810C8C0). Picks the panel the
 * object attacks: first the panel ahead of it, then the panel behind it. */

#define OBJECT_FLAG_PANEL_LOCKED 0x4000u   /* object may not choose a panel */

/* Guest registers left by the callback. */
typedef struct {
    u32 r0;   /* chosen panel X, or 0 when no panel is usable */
    u32 r1;   /* chosen panel Y */
    u32 r3;   /* r3 as the last check (or the entry value when locked) leaves it */
    u32 r5;   /* the object, unchanged */
} PanelPick;

/* Outcome of object_checkPanelParameters for one candidate panel. */
typedef struct {
    bool usable;
    u32 r3;   /* r3 as the check leaves it */
} PanelCheck;

static PanelCheck check_panel(u32 panelX, u32 panelY, u32 object) {
    /* The alliance-dependent argument set: the original loads r3 from off_810C8AC,
     * which holds the address of byte_810C8B0. */
    call_GetAllianceDependentPanelParamArgs_result params =
        call_GetAllianceDependentPanelParamArgs(A_byte_810C8B0, object);
    call_object_checkPanelParameters_result_sub_810C850 check =
        call_object_checkPanelParameters_sub_810C850(panelX, panelY, params.param, params.args);
    PanelCheck result = { check.r0 != 0, check.r3 };
    return result;
}

static PanelPick pick_attack_panel(BattleObject *object, u32 entryR3) {
    PanelPick pick;
    pick.r5 = (uintptr_t)object;

    /* Locked objects choose no panel; the lock test leaves r3 as it was on entry. */
    if (call_object_getFlag_sub_810C850(object) & OBJECT_FLAG_PANEL_LOCKED) {
        pick.r0 = 0;
        pick.r1 = OBJECT_FLAG_PANEL_LOCKED;
        pick.r3 = entryR3;
        return pick;
    }

    /* First candidate: the panel ahead, facing direction + panel X. */
    u32 frontDir = call_object_getFrontDirection_sub_810C850((uintptr_t)object);
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 aheadX = frontDir + panelX;
    PanelCheck ahead = check_panel(aheadX, panelY, (uintptr_t)object);
    if (ahead.usable) {
        pick.r0 = aheadX;
        pick.r1 = panelY;
        pick.r3 = ahead.r3;
        return pick;
    }

    /* Second candidate: the panel behind, panel X - facing direction. */
    frontDir = call_object_getFrontDirection_sub_810C850((uintptr_t)object);
    panelX = object->PanelX;
    panelY = object->PanelY;
    u32 behindX = panelX - frontDir;
    PanelCheck behind = check_panel(behindX, panelY, (uintptr_t)object);

    pick.r1 = panelY;
    pick.r3 = behind.r3;
    if (behind.usable) {
        pick.r0 = behindX;
    } else {
        pick.r0 = 0;   /* no usable panel */
    }
    return pick;
}

Next sub_810C850(void) {
    PanelPick pick = pick_attack_panel(G(BattleObject, R5), R3);
    R0 = pick.r0;
    R1 = pick.r1;
    R3 = pick.r3;
    R5 = pick.r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentStepHandler_810C9B8 ── */
/* Step handlers of this AI attack, indexed by the byte offset stored in
 * the attack vars (sub_810C9F4, ai_stepTargetPanelChoose, ..., object_releasePanelAndEffect,
 * genericAI_exitAttackStateAfterDelay_81097BA). */
#define AI_ATTACK_STEP_TABLE A_off_810C9CC

/* Call one step handler through its code address, as `mov lr, pc; bx r1` does.
 * The handler gets r0 = step offset and r1 = its own address. It also gets the
 * object registers r4/r5/r7/r10, which this code never touches. Its results in
 * r1/r3/r5/r8..r12 are left for our caller.
 * register form: indirect call through a jump table; the original also
 * pushes/pops r6 around the call, so r6 is restored afterwards. */
static void call_attack_step_handler(u32 stepOffset, u32 handler) {
    u32 savedR6 = R6;
    R0 = stepOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R6 = savedR6;
}

/* Run the current step of this AI attack state machine. */
static void run_attack_step(AIAttackVars *attackVars) {
    u32 stepOffset = attackVars->HitElement;
    u32 handler = LD32(AI_ATTACK_STEP_TABLE + stepOffset);
    call_attack_step_handler(stepOffset, handler);
}

/* aiAttack_runCurrentStepHandler_810C9B8(r7 = AI attack vars; r4/r5/r6/r10 pass through to the step handler) */
Next aiAttack_runCurrentStepHandler_810C9B8(void) {
    run_attack_step(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810C9F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool object_can_move(BattleObject *object);
/* generated wrapper: object_canMove calls its typed function object_can_move directly (C values, no guest registers) */
static inline bool call_object_canMove_sub_810C9F4(u32 object) {
    bool result = object_can_move(G(BattleObject, object));
    return result == 0;
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_810C9F4;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_810C9F4 call_object_exitAttackState_sub_810C9F4(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_810C9F4){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_810C9F4(u32 flagBits, u32 object) {
    object_set_flag1(flagBits, G(BattleObject, object));
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_sub_810C9F4(u32 panel_x, u32 panel_y, u32 object) {
    reserve_panel(panel_x, panel_y, G(ObjectHeader, object));
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_spawn_t1_0x0_EffectObject_result_sub_810C9F4;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_810C9F4 call_spawn_t1_0x0_EffectObject_sub_810C9F4(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_810C9F4){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_810C9F4(u32 battle_object) {
    clear_collision_region_object_clearCollisionRegion(G(BattleObject, battle_object));
}

u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);
typedef struct { u32 value; u32 value2; } call_battle_statusListReleaseSlot_801DD34_result;
/* generated wrapper: battle_statusListReleaseSlot_801DD34 calls its typed function release_matching_slot directly (C values, no guest registers) */
static inline call_battle_statusListReleaseSlot_801DD34_result call_battle_statusListReleaseSlot_801DD34(u32 target) {
    u32 slot;
    u32 remaining;
    release_matching_slot(target, &slot, &remaining);
    return (call_battle_statusListReleaseSlot_801DD34_result){ 1, remaining };
}

/* sub_810C9F4 outputs: the registers the caller reads after the routine. */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} AttackPathResult;

/* Starts the attack on the object's current panel and records the attack state. */
static AttackPathResult start_attack(BattleObject *object, AIAttackVars *attackVars) {
    AttackPathResult result;

    /* Block sliding and mark the attack element. */
    call_object_setFlag1_sub_810C9F4(OBJECT_FLAGS_CANNOT_SLIDE, (u32)(uintptr_t)object);
    attackVars->AttackElement = 1;
    call_object_setFlag1_sub_810C9F4(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, (u32)(uintptr_t)object);

    /* The object's future panel is its current panel; reserve it. */
    u32 panelX = object->PanelX;
    object->FuturePanelX = panelX;
    u32 panelY = object->PanelY;
    object->FuturePanelY = panelY;
    call_object_reservePanel_sub_810C9F4(panelX, panelY, (u32)(uintptr_t)object);

    /* Spawn the attack effect from the object's effect data, raised by 0x10 pixels. */
    Rec_start_attack_effectBase *effectBase = G(Rec_start_attack_effectBase, (u32)(uintptr_t)object + 0x34);
    u32 effectR1 = effectBase->unk_00;
    u32 effectR2 = effectBase->unk_04;
    u32 effectR3 = effectBase->unk_08 + (0x10u << 16);
    call_spawn_t1_0x0_EffectObject_sub_810C9F4(effectR1, effectR2, effectR3, 0x14);

    call_object_clearCollisionRegion_sub_810C9F4((u32)(uintptr_t)object);
    call_battle_statusListReleaseSlot_801DD34_result slot =
        call_battle_statusListReleaseSlot_801DD34((u32)(uintptr_t)object);

    /* Step timer is the remaining timer minus 10, or 1 if that is not positive. */
    s32 remaining = (u32)attackVars->TimerOrCycles - 10;
    if (remaining > 0) {
        attackVars->StepTimer = remaining;
    } else {
        attackVars->StepTimer = 1;
    }
    attackVars->HitElementAndAttackElement = AI_ATTACK_STEP_START;

    result.r1 = slot.value;
    result.r3 = slot.value2;
    result.r5 = (u32)(uintptr_t)object;
    return result;
}

/* If object_canMove sets Z, the attack is over: exit the attack state.
 * Otherwise start the attack. The object register is preserved either way. */
static AttackPathResult run_attack_or_exit(BattleObject *object, u32 r6, AIAttackVars *attackVars) {
    bool canMove = call_object_canMove_sub_810C9F4((u32)(uintptr_t)object);
    AttackPathResult result;

    if (canMove) {
        call_object_exitAttackState_result_sub_810C9F4 exited =
            call_object_exitAttackState_sub_810C9F4((u32)(uintptr_t)object, r6, (u32)(uintptr_t)attackVars);
        result.r1 = exited.r1;
        result.r3 = exited.r3;
        result.r5 = (u32)(uintptr_t)object;
        return result;
    }
    return start_attack(object, attackVars);
}

/* sub_810C9F4(r5 = object, r6, r7 = attack vars) -> r1, r3, r5 */
Next sub_810C9F4(void) {
    AttackPathResult out = run_attack_or_exit(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R1 = out.r1;
    R3 = out.r3;
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── ai_stepTargetPanelChoose ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_object_reservePanel_result;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result call_object_reservePanel(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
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
    PanelChoice choice = { R0, R1 };
    return choice;
}

/* Counts down the attack's step timer. When it expires, asks the callback for a
 * target panel. A valid panel is stored and reserved, and the attack advances to
 * its next step; otherwise the object's animation stops and the timer is reset
 * for a retry. The object's busy flag is cleared on every path.
 * Returns the value left in r1 (always the flag mask). */
static u32 step_target_panel_choose(BattleObject *object, Rec_step_target_panel_choose_attack_vars *attack_vars) {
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
typedef struct { u32 x; u32 y; } call_object_getCoordinatesForPanels_result_sub_810CA8E;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_810CA8E call_object_getCoordinatesForPanels_sub_810CA8E(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_810CA8E){ result.x, result.y };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_sub_810CA8E;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_810CA8E call_spawn_t1_0x0_EffectObject_sub_810CA8E(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_810CA8E){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5; } call_object_checkPanelParameters_result_sub_810CA8E;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_810CA8E call_object_checkPanelParameters_sub_810CA8E(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_810CA8E){ R0, R3, R4, R5 };
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline u32 call_object_removePanelReserve_sub_810CA8E(u32 gridX, u32 gridY, u32 reserver) {
    return remove_panel_reserve(gridX, gridY, reserver).r1;
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_810CA8E(u32 battleObject) {
    set_coordinates_from_panels(G(BattleObject, battleObject));
}

u32 update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_810CA8E(u32 object) {
    update_collision_panels_object_updateCollisionPanels(G(BattleObject, object));
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_810CA8E(u32 region, u32 object) {
    set_collision_region_object_setCollisionRegion(G(BattleObject, object), (u8)region);
}

typedef struct { u32 r3, r4, r6, r7; } call_battle_statusListClaimSlot_801DC7C_result_sub_810CA8E;
/* register form: generated wrapper: battle_statusListClaimSlot_801DC7C has no typed C interface yet */
static inline call_battle_statusListClaimSlot_801DC7C_result_sub_810CA8E call_battle_statusListClaimSlot_801DC7C_sub_810CA8E(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_statusListClaimSlot_801DC7C);
    return (call_battle_statusListClaimSlot_801DC7C_result_sub_810CA8E){ R3, R4, R6, R7 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_object_setCounterTime_result_sub_810CA8E;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_sub_810CA8E call_object_setCounterTime_sub_810CA8E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_sub_810CA8E){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_810CA8E: per-frame step of the AI attack that targets a panel.
 *   r5 = battle object, r7 = AI attack vars.
 * Returns the value r1 must hold on exit: 2 on the paths that return early
 * (the original sets r1 = 2 there), otherwise the r1 the last callee left behind. */
static u32 ai_attack_step(BattleObject *obj, Rec_ai_attack_step_vars *vars) {
    u32 timer = vars->StepTimer;

    /* Frame 3 of the attack: spawn the effect at the targeted panel */
    if (timer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        call_object_getCoordinatesForPanels_result_sub_810CA8E coords = call_object_getCoordinatesForPanels_sub_810CA8E(
            vars->TargetPanelX,
            vars->TargetPanelY);
        call_spawn_t1_0x0_EffectObject_sub_810CA8E(coords.x, coords.y, 0x10 << 16, 0x15);
    }

    /* Clear bit 1 of the object's header flags */
    obj->Flags = obj->Flags & ~2u;

    /* Count the step timer down; keep stepping while it is not yet zero */
    timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer != 0)
        return 2;

    /* Timer expired: check whether the targeted panel can be reserved */
    call_object_checkPanelParameters_result_sub_810CA8E check = call_object_checkPanelParameters_sub_810CA8E(
        vars->TargetPanelX,
        vars->TargetPanelY,
        0x10,
        0xF800000);

    if (check.r0 == 0) {
        /* Panel is free: release the reservation and go to the wait phase */
        u32 release = call_object_removePanelReserve_sub_810CA8E(
            vars->TargetPanelX,
            vars->TargetPanelY,
            (uintptr_t)obj);
        obj->CurAnim = 0;
        vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        vars->HitElement = 0x20;
        return release;
    }

    /* Panel is usable: move the object onto it and start the attack */
    obj->PanelX = vars->TargetPanelX;
    obj->PanelY = vars->TargetPanelY;
    call_object_setCoordinatesFromPanels_sub_810CA8E((uintptr_t)obj);
    call_object_updateCollisionPanels_sub_810CA8E((uintptr_t)obj);
    obj->CurAnim = 1;
    vars->StepTimer = vars->AttackBoost2;
    call_object_setCollisionRegion_sub_810CA8E(1, (uintptr_t)obj);
    call_battle_statusListClaimSlot_801DC7C_sub_810CA8E(0, 0, (uintptr_t)obj);
    call_object_setCounterTime_result_sub_810CA8E counter = call_object_setCounterTime_sub_810CA8E(0x10, (uintptr_t)obj);
    vars->HitElement = AI_ATTACK_STEP_INTRO;
    return counter.r1;
}

/* sub_810CA8E: push {r4,lr} ... pop {r4,pc}; r1 is the result of the step. */
Next sub_810CA8E(void) {
    u32 saved_r4 = R4;                 /* the original pushes and pops r4 */
    R1 = ai_attack_step(G(BattleObject, R5), G(Rec_ai_attack_step_vars, R7));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sub_810CB14 ── */
/* Counts down the attack's step timer. When it reaches zero, sets the hit
 * element to 0x10. Does nothing once the timer has already run out. */
static void tick_attack_step_timer(Rec_tick_attack_step_timer_attackVars *attackVars) {
    /* The original's cmp #0xA / bne has no effect: both paths reach the same
     * decrement, so it is omitted. The timer is read as a 32-bit value, so
     * decrementing from 0 wraps to a nonzero value and does not reset the element. */
    u32 remaining = attackVars->StepTimer - 1;
    attackVars->StepTimer = remaining;
    if (remaining != 0)
        return;
    attackVars->HitElement = AI_ATTACK_STEP_MOVE;
}

/* sub_810CB14(r7 = attack vars) */
Next sub_810CB14(void) {
    tick_attack_step_timer(G(Rec_tick_attack_step_timer_attackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810CB2A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; BattleObject *r5; AIAttackVars *r7; } call_aiAttack_spawnFrontPanelRegion_810CD38_result;
/* register form: generated wrapper: aiAttack_spawnFrontPanelRegion_810CD38 has no typed C interface yet */
static inline call_aiAttack_spawnFrontPanelRegion_810CD38_result call_aiAttack_spawnFrontPanelRegion_810CD38(u32 r0, u32 r5, AIAttackVars *r7) {
    R0 = r0;
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(aiAttack_spawnFrontPanelRegion_810CD38);
    return (call_aiAttack_spawnFrontPanelRegion_810CD38_result){ R2, G(BattleObject, R5), G(AIAttackVars, R7) };
}

typedef struct { u32 r4; BattleObject *r5; u32 r6; AIAttackVars *r7; u32 r10; } call_PlaySoundEffect_result_sub_810CB2A;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810CB2A call_PlaySoundEffect_sub_810CB2A(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810CB2A){ R4, G(BattleObject, R5), R6, G(AIAttackVars, R7), R10 };
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_sub_810CB2A;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_810CB2A call_sprite_getFrameParameters_sub_810CB2A(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_810CB2A){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Front-panel attack step (sub_810CB2A, bn6f 0810CB2A-0810CB78).
 * The first frame starts the attack and sets the object's animation to 2.
 * Each frame advances the step timer. On the frame the timer reaches 3, a front-panel
 * region spawns and a sound plays. Once the frame flag 0x80 is seen, the timer is reset
 * and the hit element is set. Returns the final r1 value. */
#define ATTACK_STARTED_FLAG    1
#define ATTACK_SPAWN_TIMER     3
#define ATTACK_ANIM_ID         2
#define ATTACK_REGION_HARD     1
#define ATTACK_REGION_NORMAL   3
#define FRONT_PANEL_SOUND      0xED
#define ATTACK_HIT_ELEMENT     0x14
#define FRAME_FLAG_TRIGGER     0x80
#define DIFFICULTY_TIER_HIGH   2

static u32 ai_attack_step_sub_810CB2A(BattleObject *battleObj, AIAttackVars *attackVars) {
    u32 timer;
    u32 region;
    u32 difficulty;
    call_aiAttack_spawnFrontPanelRegion_810CD38_result spawn;
    call_PlaySoundEffect_result_sub_810CB2A sound;
    call_sprite_getFrameParameters_result_sub_810CB2A frame;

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
        difficulty = attackVars->AiDifficultyTier;
        region = (difficulty > 1) ? ATTACK_REGION_HARD : ATTACK_REGION_NORMAL;

        spawn = call_aiAttack_spawnFrontPanelRegion_810CD38(region, (u32)(uintptr_t)battleObj, attackVars);
        battleObj = spawn.r5;
        attackVars = spawn.r7;

        sound = call_PlaySoundEffect_sub_810CB2A(FRONT_PANEL_SOUND, spawn.r2);
        battleObj = sound.r5;
        attackVars = sound.r7;
    }

    /* Wait for the animation frame flag. The original leaves r1 = 0x80 on this path. */
    frame = call_sprite_getFrameParameters_sub_810CB2A((u32)(uintptr_t)battleObj);
    if ((frame.r0 & FRAME_FLAG_TRIGGER) == 0)
        return FRAME_FLAG_TRIGGER;

    /* Flag seen: set the next timer (7 on the high tier, otherwise 3) and the hit element. */
    difficulty = attackVars->AiDifficultyTier;
    {
        u32 nextTimer = 3;
        if (difficulty == DIFFICULTY_TIER_HIGH)
            nextTimer += 4;
        attackVars->StepTimer = nextTimer;
    }
    attackVars->HitElementAndAttackElement = ATTACK_HIT_ELEMENT;
    return difficulty;
}

/* sub_810CB2A(r5 = battle object, r7 = attack vars) -> r1 */
Next sub_810CB2A(void) {
    R1 = ai_attack_step_sub_810CB2A(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810CB78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline void call_object_reservePanel_sub_810CB78(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
}

typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_sub_810CB78;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_sub_810CB78 call_object_getCoordinatesForPanels_sub_810CB78(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_sub_810CB78){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_sub_810CB78;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_810CB78 call_spawn_t1_0x0_EffectObject_sub_810CB78(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_810CB78){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_sub_810CB78;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_810CB78 call_object_removePanelReserve_sub_810CB78(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_810CB78){ R3 };
}

/* register form: generated wrapper: object_setCoordinatesFromPanels has no typed C interface yet */
static inline void call_object_setCoordinatesFromPanels_sub_810CB78(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_setCoordinatesFromPanels);
}

typedef struct { u32 r1, r2, r3, r6; bool c, v; } call_object_updateCollisionPanels_result_sub_810CB78;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_810CB78 call_object_updateCollisionPanels_sub_810CB78(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_810CB78){ R1, R2, R3, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel coordinates the scratch routine returns in r0 (x) and r1 (y). */
typedef struct {
    u32 x;
    u32 y;
} PanelCoords;

/* The guest r1 and r3 values the original leaves at a return point. */
typedef struct {
    u32 r1;
    u32 r3;
} LeftoverRegs;

/* Calls the guest routine at fn_addr with r0 = target_object; returns its r0 and r1. */
static PanelCoords call_scratch_routine(u32 target_object, u32 fn_addr) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = target_object;
    R1 = fn_addr;
    GUEST_CALL_ADDR(fn_addr);
    return (PanelCoords){ R0, R1 };
}

/* True when the object already stands on the attack's target panel. */
static bool object_on_target_panel(BattleObject *object, Rec_object_on_target_panel_vars *vars) {
    return object->PanelX == vars->TargetPanelX &&
           object->PanelY == vars->TargetPanelY;
}

/* Step 3: look up the target panel, store and reserve it, and start the move-toward
 * effect if the object is not already on it. Returns r1/r3 as the original leaves them. */
static LeftoverRegs pick_target_panel(BattleObject *object, Rec_object_on_target_panel_vars *vars) {
    PanelCoords found = call_scratch_routine(vars->TargetObjectPtr,
                                             vars->ScratchVar);
    if (found.x != 0) {
        vars->TargetPanelX = found.x;
        vars->TargetPanelY = found.y;
        call_object_reservePanel_sub_810CB78(found.x, found.y, (uintptr_t)object);
    }

    /* The original reloads the panel bytes for the compare: r1 = target Y, r3 = object Y. */
    LeftoverRegs regs = { vars->TargetPanelY,
                          object->PanelY };
    if (!object_on_target_panel(object, vars)) {
        call_object_getCoordinatesForPanels_result_sub_810CB78 pos =
            call_object_getCoordinatesForPanels_sub_810CB78(vars->TargetPanelX,
                                                vars->TargetPanelY);
        call_spawn_t1_0x0_EffectObject_result_sub_810CB78 fx =
            call_spawn_t1_0x0_EffectObject_sub_810CB78(pos.r0, pos.r1, 0x100000, 0x15);
        regs.r1 = fx.r1;
        regs.r3 = fx.r3;
    }
    return regs;
}

/* Starts the departure effect from the object's position block (3 words at +0x34). */
static void spawn_effect_at_object(u32 object) {
    Rec_spawn_effect_at_object_block *block = G(Rec_spawn_effect_at_object_block, object + 0x34);
    call_spawn_t1_0x0_EffectObject_sub_810CB78(block->unk_00, block->unk_04,
                                   block->unk_08 + 0x100000, 0x14);
}

/* One step of the attack's panel movement. regs holds r1/r3 on entry and is
 * returned unchanged on the paths where the original does not touch them. */
static LeftoverRegs run_attack_panel_step(BattleObject *object, Rec_object_on_target_panel_vars *vars, LeftoverRegs regs) {
    /* On step 3, pick the target panel first. */
    if (vars->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE)
        regs = pick_target_panel(object, vars);

    /* Count the timer down; the move completes when it reaches zero. */
    u32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer != 0)
        return regs;

    /* Start the departure effect and release the old reservation if the object moves. */
    if (!object_on_target_panel(object, vars))
        spawn_effect_at_object((uintptr_t)object);
    if (!object_on_target_panel(object, vars))
        call_object_removePanelReserve_sub_810CB78(object->PanelX,
                                       object->PanelY, (uintptr_t)object);

    /* Move the object onto the target panel and refresh its position and collision. */
    object->PanelX = vars->TargetPanelX;
    object->PanelY = vars->TargetPanelY;
    call_object_setCoordinatesFromPanels_sub_810CB78((uintptr_t)object);
    call_object_updateCollisionPanels_result_sub_810CB78 upd = call_object_updateCollisionPanels_sub_810CB78((uintptr_t)object);

    /* Mark the attack's hit element. */
    vars->HitElement = AI_ATTACK_STEP_HIT;

    /* The last callee's r1 and r3 are what the original returns. */
    return (LeftoverRegs){ upd.r1, upd.r3 };
}

/* sub_810CB78(r5 = battle object, r7 = AI attack vars); r1/r3 leftovers are passed
 * through and r4 is preserved, as the original's push/pop does. */
Next sub_810CB78(void) {
    u32 saved_r4 = R4;
    LeftoverRegs regs = run_attack_panel_step(G(BattleObject, R5), G(Rec_object_on_target_panel_vars, R7), (LeftoverRegs){ R1, R3 });
    R1 = regs.r1;
    R3 = regs.r3;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sub_810CC0A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r5, r7; } call_aiAttack_spawnFrontPanelRegion_810CD38_result_sub_810CC0A;
/* register form: generated wrapper: aiAttack_spawnFrontPanelRegion_810CD38 has no typed C interface yet */
static inline call_aiAttack_spawnFrontPanelRegion_810CD38_result_sub_810CC0A call_aiAttack_spawnFrontPanelRegion_810CD38_sub_810CC0A(u32 r0, u32 r5, AIAttackVars *r7) {
    R0 = r0;
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(aiAttack_spawnFrontPanelRegion_810CD38);
    return (call_aiAttack_spawnFrontPanelRegion_810CD38_result_sub_810CC0A){ R2, R5, R7 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_810CC0A(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_sprite_getFrameParameters_result_sub_810CC0A;
/* register form: generated wrapper: sprite_getFrameParameters has no typed C interface yet */
static inline call_sprite_getFrameParameters_result_sub_810CC0A call_sprite_getFrameParameters_sub_810CC0A(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_getFrameParameters);
    return (call_sprite_getFrameParameters_result_sub_810CC0A){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* AI attack timeline, bn6f sub_810CC0A. */
#define AI_FIRST_TICK_SFX      0xEE  /* sound effect played when the step timer reaches AI_STRIKE_STEP */
#define AI_STRIKE_STEP         5     /* step-timer value that spawns the front-panel region */
#define AI_STRIKE_REGION_KIND  3     /* argument for aiAttack_spawnFrontPanelRegion_810CD38 */
#define AI_FRAME_FLAG_BIT      0x80  /* bit 7 of the sprite frame parameters, tested after each step */
#define AI_HIT_ELEMENT_VALUE   0x1C  /* written to HitElement when the attack ends */

/* Ends the attack: stop the battle object's animation, arm the hit window. */
static void aiAttack_finish(BattleObject *battleObj, AIAttackVars *attackVars) {
    battleObj->CurAnim = 0;
    attackVars->StepTimer = attackVars->AttackDuration;
    attackVars->HitElementAndAttackElement = AI_HIT_ELEMENT_VALUE;
}

/* Runs one step of the attack. Returns the r1 value the original leaves:
 * r1 is passed in and returned unchanged on the early exits, and is 0x80 once
 * the frame flag has been tested. */
static u32 aiAttack_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 r1In) {
    /* Not started yet: a low difficulty tier skips the attack entirely. */
    if (attackVars->AttackElement == 0) {
        if (attackVars->AiDifficultyTier <= 1) {
            aiAttack_finish(battleObj, attackVars);
            return r1In;
        }
        /* Start the attack: switch to the active element and play its animation. */
        attackVars->AttackElement = 1;
        battleObj->CurAnim = CUR_ANIM_DESPAWN;
        attackVars->StepTimer = 0;
        return r1In;
    }

    /* Attack in progress: advance the step timer. */
    u32 stepTimer = attackVars->StepTimer + 1;
    attackVars->StepTimer = stepTimer;

    if (stepTimer == AI_STRIKE_STEP) {
        /* The strike step spawns the front-panel region, then plays the cue sound.
         * The sound's r2 argument is the value the spawn call returned in r2. */
        call_aiAttack_spawnFrontPanelRegion_810CD38_result_sub_810CC0A spawn =
            call_aiAttack_spawnFrontPanelRegion_810CD38_sub_810CC0A(AI_STRIKE_REGION_KIND, (uintptr_t)battleObj, attackVars);
        call_PlaySoundEffect_sub_810CC0A(AI_FIRST_TICK_SFX, spawn.r2);
    }

    /* Finish the attack once the sprite frame flag is set. */
    call_sprite_getFrameParameters_result_sub_810CC0A frame = call_sprite_getFrameParameters_sub_810CC0A((uintptr_t)battleObj);
    if (frame.r0 & AI_FRAME_FLAG_BIT)
        aiAttack_finish(battleObj, attackVars);
    return AI_FRAME_FLAG_BIT;
}

/* sub_810CC0A(r5 = battle object, r7 = AI attack vars, r1 passed through) -> r1 */
Next sub_810CC0A(void) {
    R1 = aiAttack_step(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── sub_810CC54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct { u32 x; u32 y; } call_object_getCoordinatesForPanels_result_sub_810CC54;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_810CC54 call_object_getCoordinatesForPanels_sub_810CC54(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_810CC54){ result.x, result.y };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_sub_810CC54;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_810CC54 call_spawn_t1_0x0_EffectObject_sub_810CC54(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_810CC54){ R1, R2, R3, R4, R5, R6, R7 };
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

typedef struct { u32 r3, r4, r6; bool c, v; } call_object_updateCollisionPanels_result_sub_810CC54;
/* register form: generated wrapper: object_updateCollisionPanels has no typed C interface yet */
static inline call_object_updateCollisionPanels_result_sub_810CC54 call_object_updateCollisionPanels_sub_810CC54(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_updateCollisionPanels);
    return (call_object_updateCollisionPanels_result_sub_810CC54){ R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_sub_810CC54(u32 clear_mask, u32 object) {
    clear_object_flags(clear_mask, G(BattleObject, object));
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_sub_810CC54(u32 flagBits, u32 object) {
    object_set_flag1(flagBits, G(BattleObject, object));
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_810CC54;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_810CC54 call_object_exitAttackState_sub_810CC54(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_810CC54){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result of one AI step: the registers the original leaves behind (r1, r3) and the object pointer (r5). */
typedef struct {
    u32 r1;
    u32 r3;
    u32 r5;
} PanelMoveStepResult;

/* True while the object's destination panel differs from the panel it stands on. */
static bool heading_to_other_panel(BattleObject *obj) {
    return obj->FuturePanelX != obj->PanelX
        || obj->FuturePanelY != obj->PanelY;
}

/* Attack step for a panel move. Three steps before landing, a marker is spawned at the
 * destination panel. When the step timer runs out, the object moves onto the destination
 * panel, updates its reservations and collision, and exits the attack state.
 * r1 and r3 are passed in because the original leaves them unchanged on the early-return paths. */
static PanelMoveStepResult attack_step_move_to_future_panel(BattleObject *obj, AIAttackVars *attack, u32 r1, u32 r3) {
    PanelMoveStepResult out = { r1, r3, (uintptr_t)obj };
    u16 timer = attack->StepTimer;

    /* Three steps before landing: show the marker at the destination, if it differs */
    if (timer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE && heading_to_other_panel(obj)) {
        u32 targetX = obj->FuturePanelX;
        u32 targetY = obj->FuturePanelY;
        call_object_getCoordinatesForPanels_result_sub_810CC54 pos =
            call_object_getCoordinatesForPanels_sub_810CC54(targetX, targetY);
        call_spawn_t1_0x0_EffectObject_result_sub_810CC54 marker =
            call_spawn_t1_0x0_EffectObject_sub_810CC54(pos.x, pos.y, 0x10u << 16, 0x15);
        out.r1 = marker.r1;
        out.r3 = marker.r3;
    }

    /* Count the step down; keep waiting while the timer is still running */
    timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer != 0)
        return out;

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
    call_object_updateCollisionPanels_result_sub_810CC54 collision = call_object_updateCollisionPanels_sub_810CC54((uintptr_t)obj);

    /* Clear flag 0x40 and set the currently-moving flag */
    call_object_clearFlag_sub_810CC54(0x40, (uintptr_t)obj);
    call_object_setFlag1_sub_810CC54(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, (uintptr_t)obj);

    /* Leave the attack state; the callee's r1 and r3 are what the original returns */
    call_object_exitAttackState_result_sub_810CC54 exited =
        call_object_exitAttackState_sub_810CC54((uintptr_t)obj, collision.r6, (uintptr_t)attack);
    out.r1 = exited.r1;
    out.r3 = exited.r3;
    return out;
}

/* sub_810CC54: AI attack step for a panel move */
Next sub_810CC54(void) {
    PanelMoveStepResult res = attack_step_move_to_future_panel(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── object_releasePanelAndEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_object_releasePanelAndEffect;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_object_releasePanelAndEffect call_object_getCoordinatesForPanels_object_releasePanelAndEffect(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_object_releasePanelAndEffect){ R0, R1 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_object_releasePanelAndEffect;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_object_releasePanelAndEffect call_spawn_t1_0x0_EffectObject_object_releasePanelAndEffect(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_object_releasePanelAndEffect){ R2, R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_object_releasePanelAndEffect(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline void call_object_setFlag1_object_releasePanelAndEffect(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
}

typedef struct { u32 r2, r3; bool c, v; } call_object_removePanelReserve_result_object_releasePanelAndEffect;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_object_releasePanelAndEffect call_object_removePanelReserve_object_releasePanelAndEffect(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_object_releasePanelAndEffect){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_object_releasePanelAndEffect(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

typedef struct { u32 r1, r2, r3, r4, r6, r7; bool c, v; } call_battle_statusListClaimSlot_801DC7C_result;
/* register form: generated wrapper: battle_statusListClaimSlot_801DC7C has no typed C interface yet */
static inline call_battle_statusListClaimSlot_801DC7C_result call_battle_statusListClaimSlot_801DC7C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_statusListClaimSlot_801DC7C);
    return (call_battle_statusListClaimSlot_801DC7C_result){ R1, R2, R3, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Register and flag results of object_releasePanelAndEffect. C and V are given as the
 * operands of a compare; N and Z come from a value passed to SET_FLAGS_NZ. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmp_lhs;   /* SET_FLAGS_CMP operands: their difference gives the final C and V */
    u32 cmp_rhs;
    u32 zn_value;  /* value that gives the final N and Z */
} panel_release_result;

typedef struct {
    u32 lhs;
    u32 rhs;
} cmp_operands;

/* Pick compare operands whose subtraction gives the requested carry and overflow flags. */
static cmp_operands cmp_operands_for_flags_object_releasePanelAndEffect(bool carry, bool overflow) {
    cmp_operands ops;
    if (carry) {
        ops.lhs = overflow ? 0x80000000u : 1u;
        ops.rhs = overflow ? 1u : 0u;
    } else {
        ops.lhs = overflow ? 0x7FFFFFFFu : 0u;
        ops.rhs = overflow ? 0x80000000u : 1u;
    }
    return ops;
}

/* Object finishing its panel attack. On step 3 it spawns the release effect at its panel.
 * Then it counts the step timer down. When the timer runs out, it releases the panel
 * reservation, sets the collision region, and starts the next attack phase. */
static panel_release_result release_panel_and_effect(BattleObject *object, Rec_release_panel_and_effect_attack_vars *attack_vars) {
    panel_release_result out;

    /* On step 3, spawn the release effect at the object's current panel. */
    if (attack_vars->StepTimer == 3) {
        call_object_getCoordinatesForPanels_result_object_releasePanelAndEffect pos =
            call_object_getCoordinatesForPanels_object_releasePanelAndEffect(object->PanelX,
                                                object->PanelY);
        call_spawn_t1_0x0_EffectObject_object_releasePanelAndEffect(pos.r0, pos.r1, 0x10u << 16, 0x15);
    }

    /* Clear the object's bit 1 flag. */
    object->Flags = (u8)(object->Flags & ~2u);

    /* Count the step timer down. */
    u32 timer_before = attack_vars->StepTimer;
    u32 timer_after = timer_before - 1;
    attack_vars->StepTimer = timer_after;

    if (timer_after != 0) {
        /* Still counting down: the flags are those of the subtraction. */
        out.r0 = timer_after;
        out.r1 = 2;
        out.cmp_lhs = timer_before;
        out.cmp_rhs = 1;
        out.zn_value = timer_after;
        return out;
    }

    /* Timer ran out: release the panel and start the next phase. */
    call_object_clearFlag_object_releasePanelAndEffect(0x40, (u32)(uintptr_t)object);
    call_object_setFlag1_object_releasePanelAndEffect(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, (u32)(uintptr_t)object);
    call_object_removePanelReserve_object_releasePanelAndEffect(object->FuturePanelX,
                                   object->FuturePanelY,
                                   (u32)(uintptr_t)object);
    call_object_setCollisionRegion_object_releasePanelAndEffect(1, object);

    call_battle_statusListClaimSlot_801DC7C_result claim =
        call_battle_statusListClaimSlot_801DC7C(0, 0, (u32)(uintptr_t)object);
    cmp_operands carry_operands = cmp_operands_for_flags_object_releasePanelAndEffect(claim.c, claim.v);

    attack_vars->StepTimer = attack_vars->AttackDuration;
    attack_vars->HitElement = 0x24;

    /* Final flags: C and V come from the claim call. N and Z come from the 0x24 move. */
    out.r0 = 0x24;
    out.r1 = claim.r1;
    out.cmp_lhs = carry_operands.lhs;
    out.cmp_rhs = carry_operands.rhs;
    out.zn_value = 0x24;
    return out;
}

/* object_releasePanelAndEffect: r5 = object, r7 = attack vars -> r0, r1, flags */
Next object_releasePanelAndEffect(void) {
    panel_release_result res = release_panel_and_effect(G(BattleObject, R5), G(Rec_release_panel_and_effect_attack_vars, R7));
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    SET_FLAGS_NZ(res.zn_value);
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnFrontPanelRegion_810CD38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection(u32 obj) {
    return front_direction_of(G(BattleObject, obj)).facing_multiplier;
}

typedef struct { u32 r1, r2, r3, r5; } call_object_spawnCollisionRegion_result;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result call_object_spawnCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result){ R1, R2, R3, R5 };
}

/* Constants handed to object_spawnCollisionRegion for this attack. */
#define FRONT_REGION_PARAMS 0x4050101
#define FRONT_REGION_R2     1
#define FRONT_REGION_R3     0x100000

/* Spawn a collision region on the panel directly in front of the attacker,
 * carrying the attack's damage. region_arg is forwarded to the region as is. */
static void spawn_front_panel_region(u32 region_arg, BattleObject *object, AIAttackVars *attack_vars) {
    u32 damage = attack_vars->DamageAndExtraDamage;

    /* one column ahead of the attacker, in the same row */
    u32 panel_x = call_object_getFrontDirection((uintptr_t)object);
    panel_x += object->PanelX;
    u32 panel_y = object->PanelY;

    call_object_spawnCollisionRegion(panel_x, panel_y, FRONT_REGION_R2, FRONT_REGION_R3,
                                     FRONT_REGION_PARAMS, (uintptr_t)object, damage, region_arg);
}

/* aiAttack_spawnFrontPanelRegion_810CD38(r0 = region argument, r5 = attacking object, r7 = AI attack vars) */
Next aiAttack_spawnFrontPanelRegion_810CD38(void) {
    /* r4, r6 and r7 carry arguments to the callee but must come back unchanged */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_front_panel_region(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_810CDC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r7; bool c, v; } call_GetPositiveSignedRNG_result_sub_810CDC0;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result_sub_810CDC0 call_GetPositiveSignedRNG_sub_810CDC0(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result_sub_810CDC0){ R0, R2, R3, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object);
/* generated wrapper: battle_ResetObjectActionState_80165B8 calls its typed function reset_object_action_state_battle_ResetObjectActionState_80165B8 directly (C values, no guest registers) */
static inline void call_battle_ResetObjectActionState_80165B8_sub_810CDC0(u32 object) {
    reset_object_action_state_battle_ResetObjectActionState_80165B8(G(BattleObject, object));
}

/* sub_810CDC0: start of a battle object's turn. In phase 0 the object is marked as moved,
 * and its AI step counter is set from its panel row: row 3 gives 0, row 1 gives 1, and any
 * other row gives a random 0 or 1. The object's action state is then reset.
 * Returns r1 (the original leaves it as the panel row, 1 after the random roll, or unchanged
 * outside phase 0). */
static u32 object_begin_turn(BattleObject *obj, Rec_object_begin_turn_attack_vars *attack_vars, Rec_object_begin_turn_ai_state *ai_state, u32 r1) {
    u32 out_r1 = r1;

    if (obj->CurPhase == 0) {
        attack_vars->HasMoved = 1;

        u32 panel_y = obj->PanelY;
        u32 step;
        if (panel_y == 3) {
            step = 0;
            out_r1 = panel_y;
        } else if (panel_y == 1) {
            step = 1;
            out_r1 = panel_y;
        } else {
            step = call_GetPositiveSignedRNG_sub_810CDC0().r0 & 1;
            out_r1 = 1;
        }
        ai_state->StepCounter = step;
    }

    call_battle_ResetObjectActionState_80165B8_sub_810CDC0((u32)(uintptr_t)obj);
    return out_r1;
}

/* sub_810CDC0(r1 = entry r1, r5 = object, r6 = AI state, r7 = attack vars) -> r1 */
Next sub_810CDC0(void) {
    R1 = object_begin_turn(G(BattleObject, R5), G(Rec_object_begin_turn_attack_vars, R7), G(Rec_object_begin_turn_ai_state, R6), R1);
    RETURN_TO_CALLER();
}

/* ── sub_810CDEA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_object_removePanelReserve_result_sub_810CDEA;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_810CDEA call_object_removePanelReserve_sub_810CDEA(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_810CDEA){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3, r5, r8, r9, r10, r11, r12; } call_battle_objectUpdateDispatchPhase_80165C2_result;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result call_battle_objectUpdateDispatchPhase_80165C2(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result){ R1, R3, R5, R8, R9, R10, R11, R12 };
}

/* Panel-reservation tail of the battle object update (sub_810CDEA).
 * If the object is idle (phase 0) and has an extra-vars block, release the panel it
 * occupies. If the AI's target panel is not the panel the object now stands on, release
 * the target panel's reservation too. The object's dispatch routine then runs with the
 * panel coordinates left in r2/r3 (the original leaves them as the last release call set them).
 * The dispatch routine's result is returned as is. */
static call_battle_objectUpdateDispatchPhase_80165C2_result
update_panel_reserve_and_dispatch(u32 r2_in, u32 r3_in, u32 r4_in, BattleObject *object,
                                  u32 r6_in, Rec_update_panel_reserve_and_dispatch_attack *attack, u32 r8_in, u32 r9_in,
                                  u32 r11_in, u32 r12_in)
{
    u32 dispatch_r2 = r2_in;
    u32 dispatch_r3 = r3_in;
    u32 target_x, target_y;

    if (object->CurPhase == 0 &&
        object->ExtraWord60 != 0) {
        /* Release the reservation on the object's own panel. */
        call_object_removePanelReserve_sub_810CDEA(object->PanelX,
                                       object->PanelY,
                                       (uintptr_t)object);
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
    return call_battle_objectUpdateDispatchPhase_80165C2(dispatch_r2, dispatch_r3, r4_in,
                                                         (uintptr_t)object, r6_in, (uintptr_t)attack, r8_in,
                                                         r9_in, r11_in, r12_in);
}

/* sub_810CDEA: panel reservation tail of the battle object update.
 * Output registers come straight from the dispatch routine's result. */
Next sub_810CDEA(void) {
    call_battle_objectUpdateDispatchPhase_80165C2_result res =
        update_panel_reserve_and_dispatch(R2, R3, R4, G(BattleObject, R5), R6, G(Rec_update_panel_reserve_and_dispatch_attack, R7), R8, R9, R11, R12);
    R1 = res.r1, R3 = res.r3, R5 = res.r5, R8 = res.r8,
    R9 = res.r9, R10 = res.r10, R11 = res.r11, R12 = res.r12;
    RETURN_TO_CALLER();
}

/* ── battleObject_aiActionStep_810CE1A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool c, v; } call_object_setAttack0_result;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result call_object_setAttack0(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battle_pickRandomRowObjectFields_810971A_result;
/* register form: generated wrapper: battle_pickRandomRowObjectFields_810971A has no typed C interface yet */
static inline call_battle_pickRandomRowObjectFields_810971A_result call_battle_pickRandomRowObjectFields_810971A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_pickRandomRowObjectFields_810971A);
    return (call_battle_pickRandomRowObjectFields_810971A_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r4, r6; } call_ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486_result;
/* register form: generated wrapper: ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486 has no typed C interface yet */
static inline call_ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486_result call_ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486);
    return (call_ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486_result){ R0, R2, R3, R4, R6 };
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_ai_setupAttackOnTargetPanel_810CF4A_result;
/* register form: generated wrapper: battle_ai_setupAttackOnTargetPanel_810CF4A has no typed C interface yet */
static inline call_battle_ai_setupAttackOnTargetPanel_810CF4A_result call_battle_ai_setupAttackOnTargetPanel_810CF4A(u32 r5, u32 r7) {
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_ai_setupAttackOnTargetPanel_810CF4A);
    return (call_battle_ai_setupAttackOnTargetPanel_810CF4A_result){ R0, R1, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; } call_sub_810CEAE_result;
/* register form: generated wrapper: sub_810CEAE has no typed C interface yet */
static inline call_sub_810CEAE_result call_sub_810CEAE(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_810CEAE);
    return (call_sub_810CEAE_result){ R0, R1, R3, R4, R5, R6, R7 };
}

/* register form: generated wrapper: object_getFlag has no typed C interface yet */
static inline u32 call_object_getFlag(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFlag);
    return R0;
}

typedef struct { u32 r0, r2, r3; bool c, v; } call_GetPositiveSignedRNG_result;
/* register form: generated wrapper: GetPositiveSignedRNG has no typed C interface yet */
static inline call_GetPositiveSignedRNG_result call_GetPositiveSignedRNG(void) {
    GUEST_CALL(GetPositiveSignedRNG);
    return (call_GetPositiveSignedRNG_result){ R0, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_aiActionStep_810CE1A (0810CE1A-0810CEAE): per-step AI for one battle object.
 * aiData = AI data block (r4), obj = battle object (r5),
 * aiState = AI state block (r6), attackVars = AI attack vars (r7). */

/* Load the attack tuning for the AI difficulty tier, then start the attack on the target. */
static void battle_ai_setup_attack_params(Rec_battle_ai_action_step_aiData *aiData, u32 obj, Rec_battle_ai_setup_attack_params_aiState *aiState, Rec_battle_ai_action_step_attackVars *attackVars, u32 target) {
    u32 tier = aiData->Version_16;   /* AI difficulty tier indexes the tables */

    attackVars->TargetObjectPtr = target;
    attackVars->PanelParamFlags2 = call_object_getFlag(obj);
    attackVars->PanelChooseCallback = A_sub_810CEAE + 1;
    attackVars->ScratchVar = A_battleObject_getPanelPos_810CF40 + 1;
    attackVars->AiAttackParam = A_sub_810CF46 + 1;

    attackVars->AiDifficultyTier = tier;
    attackVars->AttackDuration = aiAttackDurationTable_810CD9C[tier];
    attackVars->AttackBoost2 = byte_810CD96[tier];
    attackVars->TimerOrCycles = battleAttackTimerTable_810CDA2[tier];
    attackVars->Damage = byte_810CDAE[tier];
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;

    call_object_setAttack0(11, obj);

    /* Random 0 or 1 for the state's step counter. */
    aiState->StepCounter = call_GetPositiveSignedRNG().r0 & 1;
}

/* Returns true only on the path that reaches the RNG step (the original then leaves r1 = 1). */
static bool battle_ai_action_step(Rec_battle_ai_action_step_aiData *aiData, BattleObject *obj, Rec_battle_ai_setup_attack_params_aiState *aiState, Rec_battle_ai_action_step_attackVars *attackVars) {
    u32 tier;
    call_battle_pickRandomRowObjectFields_810971A_result row;
    u32 target;

    /* An attack is already set up: reset the step timer, cancel it, clear the flag. */
    if (obj->ExtraWord60 != 0) {
        tier = aiData->Version_16;
        attackVars->StepTimer = battleAiAttackStepTimerTable_810CDA8[tier];
        call_object_setAttack0(9, (uintptr_t)obj);
        obj->ExtraWord60 = 0;
        return false;
    }

    /* Pick a target row from the object's panel row; no row means nothing to do. */
    row = call_battle_pickRandomRowObjectFields_810971A(obj->PanelY, (uintptr_t)obj);
    if (row.r0 == 0)
        return false;

    target = call_ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486(
                 row.r0, row.r1, obj->Alliance).r0;

    /* A nonzero result from the panel setup just marks the object and stops. */
    if (call_battle_ai_setupAttackOnTargetPanel_810CF4A((uintptr_t)obj, (uintptr_t)attackVars).r0 != 0) {
        obj->ExtraWord60 = 1;
        return false;
    }

    attackVars->PanelParamFlags2 = 0;

    /* No valid target: leave the object's flag unchanged. */
    if (call_sub_810CEAE(target, (uintptr_t)obj, (uintptr_t)attackVars).r0 == 0)
        return false;

    battle_ai_setup_attack_params(aiData, (uintptr_t)obj, aiState, attackVars, target);
    obj->ExtraWord60 = 1;
    return true;
}

/* battleObject_aiActionStep_810CE1A: r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars.
 * Only the RNG path leaves r1 = 1 (the original's "mov r1, #1"); every other path keeps the
 * r1 left by its last callee, so the adapter reads R1 back and overwrites it only on that path. */
Next battleObject_aiActionStep_810CE1A(void) {
    u32 rng_path_mask = 0u - (u32)battle_ai_action_step(G(Rec_battle_ai_action_step_aiData, R4), G(BattleObject, R5), G(Rec_battle_ai_setup_attack_params_aiState, R6), G(Rec_battle_ai_action_step_attackVars, R7));
    R1 = (R1 & ~rng_path_mask) | (1u & rng_path_mask);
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
static inline u32 call_object_getFrontDirection_sub_810CEAE(u32 obj) {
    return front_direction_of(G(BattleObject, obj)).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct { u32 param; u32 args; } call_GetAllianceDependentPanelParamArgs_result_sub_810CEAE;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_810CEAE call_GetAllianceDependentPanelParamArgs_sub_810CEAE(u32 table, u32 object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), G(BattleObject, object));
    return (call_GetAllianceDependentPanelParamArgs_result_sub_810CEAE){ result.param, result.args };
}

typedef struct { u32 r0, r2, r3, r5; } call_object_checkPanelParameters_result_sub_810CEAE;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result_sub_810CEAE call_object_checkPanelParameters_sub_810CEAE(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result_sub_810CEAE){ R0, R2, R3, R5 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_sub_8015C94_result;
/* register form: generated wrapper: sub_8015C94 has no typed C interface yet */
static inline call_sub_8015C94_result call_sub_8015C94(u32 r2, u32 r3, u32 r5) {
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_8015C94);
    return (call_sub_8015C94_result){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel parameter flags tested by the original (values are the bits it tests). */
#define OBJ_FLAG_SKIP_PANEL      0x4000u  /* object flag: skip the panel check */
#define PARAM_FLAG_REJECT        0x2000u  /* panel parameter flag: reject the panel */
#define PARAM_FLAG_ALLIANCE_PATH 0x8000u  /* panel parameter flag: alliance-specific check */

/* Everything sub_810CEAE leaves in registers r0, r1, r3, r5, r6, r7. */
typedef struct {
    u32 r0, r1, r3, r5, r6, r7;
} PanelCheckResult;

/* Decide whether `target` is a valid panel target for `actor`.
 * Returns 0 when rejected, the actor-relative X when accepted, or the
 * alliance check's result. r3_in, r6_in and ai_vars are passed through unless a path changes them. */
static PanelCheckResult check_panel_for_target(Rec_check_panel_for_target_actor *actor, BattleObject *target, u32 r3_in, u32 r6_in, Rec_battle_ai_action_step_attackVars *ai_vars) {
    PanelCheckResult out;
    u32 flags;
    u32 facing;
    u32 front_x;
    u32 target_y;

    /* Defaults: registers the original leaves as they came in. */
    out.r0 = 0;
    out.r1 = 0;
    out.r3 = r3_in;
    out.r5 = (uintptr_t)target;
    out.r6 = r6_in;
    out.r7 = (uintptr_t)ai_vars;

    /* Object flag and AI parameter flags decide the early exits. */
    flags = call_object_getFlag_sub_810CEAE(target);
    if (flags & OBJ_FLAG_SKIP_PANEL) {
        out.r1 = OBJ_FLAG_SKIP_PANEL;
        return out;
    }
    flags |= ai_vars->PanelParamFlags2;
    if (flags & PARAM_FLAG_REJECT) {
        out.r1 = PARAM_FLAG_REJECT;
        return out;
    }

    /* Alliance-specific path: its own parameter table, then sub_8015C94 decides everything. */
    if (flags & PARAM_FLAG_ALLIANCE_PATH) {
        call_GetAllianceDependentPanelParamArgs_result_sub_810CEAE args =
            call_GetAllianceDependentPanelParamArgs_sub_810CEAE(A_byte_810CFC0, (uintptr_t)target);
        call_sub_8015C94_result s = call_sub_8015C94(args.param, args.args, (uintptr_t)target);
        out.r0 = s.r0;
        out.r1 = s.r1;
        out.r3 = s.r3;
        out.r6 = s.r6;
        out.r7 = s.r7;
        return out;
    }

    /* Default path: the actor's X shifted by the target's front direction must match the target's X. */
    facing = call_object_getFrontDirection_sub_810CEAE((uintptr_t)target);
    front_x = actor->PanelX - facing;   /* 32-bit wrap, as in the original */
    target_y = target->PanelY;
    out.r0 = front_x;
    out.r1 = target_y;

    if (front_x == target->PanelX) {
        /* The original compares the target's Y with itself here (the actor's Y load was
         * overwritten), so only the X match decides this path. */
        return out;
    }

    /* X mismatch: run the parameter check. Accept only if it returns nonzero. */
    {
        call_GetAllianceDependentPanelParamArgs_result_sub_810CEAE args =
            call_GetAllianceDependentPanelParamArgs_sub_810CEAE(A_byte_810CFAC, (uintptr_t)target);
        call_object_checkPanelParameters_result_sub_810CEAE check =
            call_object_checkPanelParameters_sub_810CEAE(front_x, target_y, args.param, args.args);
        out.r0 = (check.r0 != 0) ? front_x : 0;
        out.r3 = check.r3;
        out.r5 = check.r5;
        return out;
    }
}

/* sub_810CEAE(r0 = actor, r5 = target, r3, r6, r7 = ai vars) -> r0 r1 r3 r5 r6 r7 */
Next sub_810CEAE(void) {
    PanelCheckResult res = check_panel_for_target(G(Rec_check_panel_for_target_actor, R0), G(BattleObject, R5), R3, R6, G(Rec_battle_ai_action_step_attackVars, R7));
    R0 = res.r0;
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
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

/* ── sub_810CF46 ── */
/* sub_810CF46: a bare register-restore epilogue. The original pushes r4, r7 and lr,
 * then pops them back with lr going into pc. Net effect: r4 and r7 are unchanged,
 * and control returns to the caller. Nothing is computed, so there is no work to do here. */
static void return_to_caller_unchanged(void) {
    /* Nothing to compute: r4 and r7 keep their values and the return uses lr. */
}

/* sub_810CF46: push {r4,r7,lr} / pop {r4,r7,pc}; returns to lr, preserving r4 and r7. */
Next sub_810CF46(void) {
    return_to_caller_unchanged();
    RETURN_TO_CALLER();
}

/* ── battle_ai_setupAttackOnTargetPanel_810CF4A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; Struct2035280 *r5; u32 r6, r7; } call_battle_getSelectedChipForUse_800ED90_result;
/* register form: generated wrapper: battle_getSelectedChipForUse_800ED90 has no typed C interface yet */
static inline call_battle_getSelectedChipForUse_800ED90_result call_battle_getSelectedChipForUse_800ED90(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getSelectedChipForUse_800ED90);
    return (call_battle_getSelectedChipForUse_800ED90_result){ R0, R1, R2, R3, G(Struct2035280, R5), R6, R7 };
}

u32 battle_get_chip_use_frame_counter(Toolkit *toolkit);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    return battle_get_chip_use_frame_counter(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_somethingWriteChipParams_80126E4_result;
/* register form: generated wrapper: somethingWriteChipParams_80126E4 has no typed C interface yet */
static inline call_somethingWriteChipParams_80126E4_result call_somethingWriteChipParams_80126E4(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(somethingWriteChipParams_80126E4);
    return (call_somethingWriteChipParams_80126E4_result){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2; } call_object_setAttack0_result_battle_ai_setupAttackOnTargetPanel_810CF4A;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_battle_ai_setupAttackOnTargetPanel_810CF4A call_object_setAttack0_battle_ai_setupAttackOnTargetPanel_810CF4A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_battle_ai_setupAttackOnTargetPanel_810CF4A){ R1, R2 };
}

/* register form: generated wrapper: battleObject_decrementChipHeldAndClearChip_800F322 has no typed C interface yet */
static inline void call_battleObject_decrementChipHeldAndClearChip_800F322(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_decrementChipHeldAndClearChip_800F322);
}

/* Chip id that checks the battle state value instead of the HP limit. */
#define CHIP_ID_MASK        0x1FF   /* chip id is the low 9 bits of the selected-chip word */
#define CHIP_ID_NEEDS_STATE 0x9B
#define STATE_VALUE_MIN     0x12C

/* result: 1 if the chip was set up against the target panel, else 0.
 * r1_set: the original writes r1 itself on this path, to r1. Otherwise r1 is
 * whatever the last callee left, and the adapter must not touch it. */
typedef struct {
    u32  result;
    u32  r1;
    bool r1_set;
} attack_target_setup;

static attack_target_setup battle_ai_setupAttackOnTargetPanel(u32 battle_object) {
    call_battle_getSelectedChipForUse_800ED90_result sel =
        call_battle_getSelectedChipForUse_800ED90(battle_object);

    /* No chip selected for use: nothing to do, r1 left as the callee set it. */
    if (sel.r3 == 0)
        return (attack_target_setup){0, 0, false};

    Struct2035280 *object  = sel.r5;
    u32 chip_id = sel.r0 & CHIP_ID_MASK;

    if (chip_id == CHIP_ID_NEEDS_STATE) {
        /* This chip is allowed only when the battle state value reaches the threshold. */
        if ((s32)call_battle_getStateUnk40_800A704() < STATE_VALUE_MIN)
            return (attack_target_setup){0, STATE_VALUE_MIN, true};
    } else {
        /* Otherwise the object's HP must not exceed half its max HP. */
        u32 hp_limit = G(BattleObject, object)->MaxHP >> 1;
        if ((u32)G(BattleObject, object)->HP > hp_limit)
            return (attack_target_setup){0, hp_limit, true};
    }

    /* Commit the attack: write the chip params, set the attack, and clear the held chip. */
    call_somethingWriteChipParams_80126E4_result wrote =
        call_somethingWriteChipParams_80126E4(chip_id, (u32)(uintptr_t)object, sel.r7);
    call_object_setAttack0_battle_ai_setupAttackOnTargetPanel_810CF4A(wrote.r0, wrote.r5);
    call_battleObject_decrementChipHeldAndClearChip_800F322(wrote.r5);
    return (attack_target_setup){1, 0, false};
}

/* battle_ai_setupAttackOnTargetPanel_810CF4A: r5 = battle object -> r0 = 1 if set up, else 0 */
Next battle_ai_setupAttackOnTargetPanel_810CF4A(void) {
    attack_target_setup res = battle_ai_setupAttackOnTargetPanel(R5);
    u32 take_r1 = 0u - (u32)res.r1_set;   /* all ones when this path sets r1 */
    R0 = res.result;
    R1 = (R1 & ~take_r1) | (res.r1 & take_r1);
    RETURN_TO_CALLER();
}

/* ── sub_810D118 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: entity_resetTimerAndCounter_80E5410 has no typed C interface yet */
static inline void call_entity_resetTimerAndCounter_80E5410(u32 r0) {
    R0 = r0;
    GUEST_CALL(entity_resetTimerAndCounter_80E5410);
}

typedef struct { u32 r1, r3, r5, r8, r9, r10, r11, r12; } call_battle_objectUpdateDispatchPhase_80165C2_result_sub_810D118;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result_sub_810D118 call_battle_objectUpdateDispatchPhase_80165C2_sub_810D118(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result_sub_810D118){ R1, R3, R5, R8, R9, R10, R11, R12 };
}

/* sub_810D118: 0810D118-0810D130 THUMB, bn6f dat31.s:1782
 * If the object is in phase 0 and has ExtraVars, reset its timer and counter.
 * Then always run the object's phase dispatcher.
 * Note: the dispatcher receives the entry values of r2-r12. The original passes
 * whatever is live after the reset call, so this assumes that call leaves
 * r2-r12 unchanged. */
static void update_object_phase(u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7,
                                u32 r8, u32 r9, u32 r11, u32 r12) {
    u8 curPhase = r5->CurPhase;
    if (curPhase == 0) {
        u32 extraVars = r5->ExtraWord60;
        if (extraVars != 0)
            call_entity_resetTimerAndCounter_80E5410(extraVars);
    }
    call_battle_objectUpdateDispatchPhase_80165C2_sub_810D118(r2, r3, r4, (u32)(uintptr_t)r5, r6, r7,
                                                  r8, r9, r11, r12);
}

/* sub_810D118(r2..r12) -> r1 r3 r5 r8 r9 r10 r11 r12 (left by the dispatcher call) */
Next sub_810D118(void) {
    update_object_phase(R2, R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battleObject_runAiScriptStateHandler_810D130 ── */
/* The AI state block sits this far into the object's AI data. */
#define AI_STATE_OFFSET 0x80

/* register form: the handler is reached through a jump table and expects the AI
 * data in r4 and the AI state block in r6, which this function must preserve. */
static void call_state_handler(u32 handler, u32 script_id, u32 ai_data) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;

    R0 = script_id;
    R1 = handler;
    R4 = ai_data;
    R6 = ai_data + AI_STATE_OFFSET;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R6 = saved_r6;
}

/* Run the handler for the object's current AI script:
 * object_initType41State or aiScript_emptyStateHandler_810D168. The script ID is a byte offset into the table. */
static void run_ai_script_state(BattleObject *object) {
    u32 ai_data = (uintptr_t)object->AIDataPtr;
    u32 script_id = LD8(ai_data + AI_STATE_OFFSET + oAIState_ScriptId);
    u32 handler = aiScriptStateHandlerTable_810D148[script_id / sizeof(*aiScriptStateHandlerTable_810D148)];

    call_state_handler(handler, script_id, ai_data);
}

/* battleObject_runAiScriptStateHandler_810D130(r5 = battle object); r3, r5 and r10 pass through to the handler */
Next battleObject_runAiScriptStateHandler_810D130(void) {
    run_ai_script_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initType41State ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; } call_object_spawnLinkedType41Helper_result;
/* register form: generated wrapper: object_spawnLinkedType41Helper has no typed C interface yet */
static inline call_object_spawnLinkedType41Helper_result call_object_spawnLinkedType41Helper(u32 r3, u32 r4, u32 r5) {
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(object_spawnLinkedType41Helper);
    return (call_object_spawnLinkedType41Helper_result){ R0, R1, R2, R3, R5, R6, R7 };
}

/* Set up an object of type 41: spawn its linked helper object (variant chosen by
 * bit 0 of the AI data's version byte), store the helper in the object's
 * extra vars, then switch the AI to script 4 at sub-state 0. */
static void init_type41_state(u32 helperArg, AIData *aiData, BattleObject *object, AIState *aiState) {
    u32 variant = aiData->Version_16 & 1;
    u32 linkedHelper = call_object_spawnLinkedType41Helper(helperArg, variant, (uintptr_t)object).r0;

    object->ExtraWord60 = linkedHelper;
    aiState->ScriptId = AI_SCRIPT_WAIT;
    ST16((uintptr_t)aiState + oAIState_SubState, 0);
}

/* object_initType41State(r3 = helper arg, r4 = AI data, r5 = battle object, r6 = AI state)
 * r1/r3/r5 are left behind by the helper call. The helper call passes the variant in
 * r4, so r4 is restored afterwards (the original pushes/pops it). */
Next object_initType41State(void) {
    u32 aiData = R4;
    init_type41_state(R3, G(AIData, aiData), G(BattleObject, R5), G(AIState, R6));
    R4 = aiData;
    RETURN_TO_CALLER();
}

/* ── aiScript_emptyStateHandler_810D168 ── */
/* Empty hook: does nothing in the original game (just returns to its caller). */
static void sub_810D168_stub(void) {
}

/* aiScript_emptyStateHandler_810D168() */
Next aiScript_emptyStateHandler_810D168(void) {
    sub_810D168_stub();
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementHandler_810D258 ── */
/* Calls the attack handler at code address `handler` with r0 = hit element and
 * r1 = handler address, as the original sets them. The handler may clobber r6 and
 * lr, so both are pushed on the guest stack around the call and popped afterwards
 * (r6 for the caller, lr for the return); the handler sees the same SP as in the original. */
/* register form: calls through a code address (mov lr, pc; bx r1) with r6 and lr pushed on the guest stack */
static void call_attack_handler_sub_810D258(u32 handler, u32 hit_element) {
    SP -= 8;
    ST32(SP, R6);
    ST32(SP + 4, LR);
    R0 = hit_element;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R6 = LD32(SP);
    LR = LD32(SP + 4);
    SP += 8;
}

/* Picks the attack handler by the attack's hit element and runs it.
 * The table is indexed by the raw byte value, as the original does. */
static void run_attack_hit_handler(AIAttackVars *attack_vars) {
    u32 hit_element = attack_vars->HitElement;
    u32 handler = off_810D26C[hit_element / sizeof(*off_810D26C)];
    call_attack_handler_sub_810D258(handler, hit_element);
}

/* aiAttack_dispatchHitElementHandler_810D258(r7 = attack vars): runs the handler for the attack's hit element.
 * The handler's results stay in the registers; r6 and lr are kept for the return. */
Next aiAttack_dispatchHitElementHandler_810D258(void) {
    run_attack_hit_handler(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810D280 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; bool z, n; } call_object_canMove_result_sub_810D280;
/* register form: generated wrapper: object_canMove has no typed C interface yet */
static inline call_object_canMove_result_sub_810D280 call_object_canMove_sub_810D280(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_canMove);
    return (call_object_canMove_result_sub_810D280){ R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; bool c, v; } call_object_reservePanel_result_sub_810D280;
/* register form: generated wrapper: object_reservePanel has no typed C interface yet */
static inline call_object_reservePanel_result_sub_810D280 call_object_reservePanel_sub_810D280(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_reservePanel);
    return (call_object_reservePanel_result_sub_810D280){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_810D280;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_810D280 call_object_setFlag1_sub_810D280(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_810D280){ R1, R2 };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_810D280;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_810D280 call_object_exitAttackState_sub_810D280(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_810D280){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel-choice callback result: panel X in r0, panel Y in r1. r6 is returned too, because the
 * callback may change it and the no-panel path passes r6 on to object_exitAttackState. */
typedef struct {
    u32 panelX;
    u32 panelY;
    u32 r6AfterCall;
} panel_choice;

/* Result registers of this routine: the adapter writes r1 and r3 from these. */
typedef struct {
    u32 r1;
    u32 r3;
} attack_result;

/* register form: calls the AI panel-choice callback through its code address.
 * r0 = target object, r1 = callback address, r2/r3 = alliance parameter words.
 * The callback returns two values (r0, r1), and the caller also needs r6 as it was left. */
static panel_choice invoke_panel_chooser(u32 chooser, u32 target, u32 paramWord0, u32 paramWord1) {
    R0 = target;
    R1 = chooser;
    R2 = paramWord0;
    R3 = paramWord1;
    GUEST_CALL_ADDR(chooser);
    return (panel_choice){ R0, R1, R6 };
}

/* Ends this attack attempt without starting an attack. */
static attack_result end_attack_attempt(u32 battleObject, u32 extraArg, AIAttackVars *aiVars) {
    aiVars->HasMoved = 0;
    call_object_exitAttackState_result_sub_810D280 exit =
        call_object_exitAttackState_sub_810D280(battleObject, extraArg, (uintptr_t)aiVars);
    return (attack_result){ exit.r1, exit.r3 };
}

/* Tries to start an attack for this battle object. Ends the attempt if the object cannot
 * move or if the AI picks no panel. Otherwise reserves the chosen panel and starts the attack. */
static attack_result try_start_attack(BattleObject *battleObject, u32 extraArg, AIAttackVars *aiVars) {
    if (call_object_canMove_sub_810D280((uintptr_t)battleObject).z)
        return end_attack_attempt((uintptr_t)battleObject, extraArg, aiVars);

    /* Per-alliance parameter table, 8 bytes per alliance. The original loads the table
     * address from a literal, so the table itself is at A_byte_810D2D4. */
    Rec_byte_810D2D4 *paramTable = byte_810D2D4;
    u32 alliance = battleObject->Alliance;
    Rec_byte_810D2D4 *paramEntry = G(Rec_byte_810D2D4, (u32)(uintptr_t)paramTable + alliance * 8);
    u32 paramWord0 = paramEntry->unk_00;
    u32 paramWord1 = paramEntry->unk_04;

    panel_choice choice = invoke_panel_chooser(
        aiVars->PanelChooseCallback,
        (uintptr_t)aiVars->TargetObjectPtr,
        paramWord0,
        paramWord1);

    if (choice.panelX == 0)
        return end_attack_attempt((uintptr_t)battleObject, choice.r6AfterCall, aiVars);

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
    aiVars->HitElementAndAttackElement = AI_ATTACK_STEP_START;

    return (attack_result){ flags.r1, reserve.r3 };
}

/* sub_810D280: thin adapter over try_start_attack. */
Next sub_810D280(void) {
    attack_result result = try_start_attack(G(BattleObject, R5), R6, G(AIAttackVars, R7));
    R1 = result.r1;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── sub_810D2E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result_sub_810D2E4;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result_sub_810D2E4 call_object_getCoordinatesForPanels_sub_810D2E4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result_sub_810D2E4){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result_sub_810D2E4;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_810D2E4 call_spawn_t1_0x0_EffectObject_sub_810D2E4(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_810D2E4){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r3; } call_object_removePanelReserve_result_sub_810D2E4;
/* register form: generated wrapper: object_removePanelReserve has no typed C interface yet */
static inline call_object_removePanelReserve_result_sub_810D2E4 call_object_removePanelReserve_sub_810D2E4(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_removePanelReserve);
    return (call_object_removePanelReserve_result_sub_810D2E4){ R3 };
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_810D2E4(u32 battleObject) {
    set_coordinates_from_panels(G(BattleObject, battleObject));
}

u32 update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_810D2E4(u32 object) {
    update_collision_panels_object_updateCollisionPanels(G(BattleObject, object));
}

/* register form: generated wrapper: object_clearFlag has no typed C interface yet */
static inline void call_object_clearFlag_sub_810D2E4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_clearFlag);
}

typedef struct { u32 r1, r2; } call_object_setFlag1_result_sub_810D2E4;
/* register form: generated wrapper: object_setFlag1 has no typed C interface yet */
static inline call_object_setFlag1_result_sub_810D2E4 call_object_setFlag1_sub_810D2E4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setFlag1);
    return (call_object_setFlag1_result_sub_810D2E4){ R1, R2 };
}

/* Spawn effect 0x15 over the panel the object is moving to. Called while the step timer is 3. */
static void spawn_future_panel_effect(BattleObject *obj) {
    u32 futureX = obj->FuturePanelX;
    u32 futureY = obj->FuturePanelY;
    call_object_getCoordinatesForPanels_result_sub_810D2E4 coords =
        call_object_getCoordinatesForPanels_sub_810D2E4(futureX, futureY);
    /* Effect 0x15, with its high half offset by 0x10 */
    call_spawn_t1_0x0_EffectObject_sub_810D2E4(coords.r0, coords.r1, 0x10u << 16, 0x15);
}

/* Count down the attack's step timer. When it reaches zero, commit the object's
 * future panel and start its next animation. */
static void update_attack_step(BattleObject *obj, Rec_update_attack_step_attack_vars *attack_vars) {
    if (attack_vars->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE)
        spawn_future_panel_effect(obj);

    /* Read the timer again: the effect above may have run. */
    if (--attack_vars->StepTimer != 0)
        return;

    /* Timer expired: spawn effect 0x14 from the object's position block (+0x34..+0x3F). */
    u32 posX = obj->XCoord;
    u32 posY = obj->YCoord;
    u32 posZ = obj->ZCoord + (0x10u << 16);
    call_spawn_t1_0x0_EffectObject_sub_810D2E4(posX, posY, posZ, 0x14);

    /* Commit the future panel as the current panel and release its reservation. */
    u32 futureX = obj->FuturePanelX;
    obj->PanelX = futureX;
    u32 futureY = obj->FuturePanelY;
    obj->PanelY = futureY;
    call_object_removePanelReserve_sub_810D2E4(futureX, futureY, (uintptr_t)obj);

    call_object_setCoordinatesFromPanels_sub_810D2E4((uintptr_t)obj);
    call_object_updateCollisionPanels_sub_810D2E4((uintptr_t)obj);
    call_object_clearFlag_sub_810D2E4(0x40, (uintptr_t)obj);
    call_object_setFlag1_sub_810D2E4(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, (uintptr_t)obj);

    /* Switch to animation 3 and reset the attack's timer and hit element. */
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    attack_vars->HitElement = AI_ATTACK_STEP_NEXT_STEP;
}

/* The original pushes and pops r4, and the effect spawn wrapper overwrites it,
 * so the adapter restores r4 to its entry value before returning. */
Next sub_810D2E4(void) {
    u32 saved_r4 = R4;
    update_attack_step(G(BattleObject, R5), G(Rec_update_attack_step_attack_vars, R7));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_updateAttackStepTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_object_setCounterTime_result_object_updateAttackStepTimer;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result_object_updateAttackStepTimer call_object_setCounterTime_object_updateAttackStepTimer(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result_object_updateAttackStepTimer){ R1, R2, R3 };
}

/* object_updateAttackStepTimer (0810D34C): counts down the attack step timer.
 * At step 10 it restarts the battery counter with 0x14. When the timer reaches 0 it switches
 * the object to animation 4, reloads the timer from AttackDuration, and resets the charge
 * cycles, scratch var and hit element. The original reads the hit element offset from the
 * disassembly (oAIAttackVars_HitElement); the older machine-translated C wrote to offset 0. */
static void update_attack_step_timer(BattleObject *battery_object, Rec_update_attack_step_timer_attack_vars *attack_vars) {
    if (attack_vars->StepTimer == AI_ATTACK_STEP_TIMER_INTRO_WAIT)
        call_object_setCounterTime_object_updateAttackStepTimer(0x14, (uintptr_t)battery_object);

    /* Reload the timer: the call above may have changed it. The zero test is on the
     * 32-bit difference, so it is true only when the loaded value was 1. */
    u32 remaining = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = remaining;
    if (remaining != 0)
        return;

    /* Timer expired: start the next attack phase. */
    battery_object->CurAnim = CUR_ANIM_DESPAWN;
    attack_vars->StepTimer = attack_vars->AttackDuration;
    attack_vars->ChargeCycles = 0;
    attack_vars->ScratchVar = 1;
    attack_vars->HitElement = AI_ATTACK_STEP_INTRO;
}

/* object_updateAttackStepTimer: r5 = battery object, r7 = attack vars. The adapter does not
 * write r1/r3: they are untouched on the timer-running path and keep the callee's values
 * from object_setCounterTime otherwise. */
Next object_updateAttackStepTimer(void) {
    update_attack_step_timer(G(BattleObject, R5), G(Rec_update_attack_step_timer_attack_vars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810D378 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_810D378;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810D378 call_PlaySoundEffect_sub_810D378(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810D378){ R1, R2, R3, R4, R5, R6, R7, R10 };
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
static void update_difficulty_attack(AIAttackVars *attack_vars, BattleObject *battle_object) {
    SP -= 4;
    ST32(SP, LR);

    u32 tier = LD8((u32)(uintptr_t)attack_vars + oAIAttackVars_AiDifficultyTier);
    u32 handler = LD32(A_aiDifficultyAttackHandlers_810D3B8 + tier * 4);
    u32 handler_r2 = run_difficulty_handler(handler, A_aiDifficultyAttackHandlers_810D3B8);

    /* ScratchVar counts down to the next sound effect */
    u32 sfx_countdown = LD32((u32)(uintptr_t)attack_vars + oAIAttackVars_ScratchVar) - 1;
    ST32((u32)(uintptr_t)attack_vars + oAIAttackVars_ScratchVar, sfx_countdown);
    if (sfx_countdown == 0) {
        ST32((u32)(uintptr_t)attack_vars + oAIAttackVars_ScratchVar, 0x40);
        /* the tier is read again, as the handler has run since the first read */
        u32 sfx_tier = LD8((u32)(uintptr_t)attack_vars + oAIAttackVars_AiDifficultyTier);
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

/* sub_810D378(r5 = battle object, r7 = AI attack vars) */
Next sub_810D378(void) {
    update_difficulty_attack(G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_810D3EA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_object_clearAiAttackInvulnerables_result;
/* register form: generated wrapper: object_clearAiAttackInvulnerables has no typed C interface yet */
static inline call_object_clearAiAttackInvulnerables_result call_object_clearAiAttackInvulnerables(BattleObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(object_clearAiAttackInvulnerables);
    return (call_object_clearAiAttackInvulnerables_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_810D4BA_result;
/* register form: generated wrapper: sub_810D4BA has no typed C interface yet */
static inline call_sub_810D4BA_result call_sub_810D4BA(u32 r5, AIAttackVars *r7) {
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(sub_810D4BA);
    return (call_sub_810D4BA_result){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: the callees leave a stack address in r3 (an output of this function), so they
 * must run with SP lowered by the original's push {lr}. */
/* Attack step: on the step timer's last tick, clear the attack's invulnerability flags and
 * write 0 to the word PanelParamFlags2 points at. Before that, run sub_810D4BA once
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

/* sub_810D3EA(r5 = battle object, r7 = AI attack vars) -> r1; r2/r3/r5/r7 as the callees leave them */
Next sub_810D3EA(void) {
    R1 = update_attack_step_sub_810D3EA(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── sub_810D414 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_810D476_result;
/* register form: generated wrapper: sub_810D476 has no typed C interface yet */
static inline call_sub_810D476_result call_sub_810D476(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_810D476);
    return (call_sub_810D476_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_810D476 with r0 = 0x23, forwarding r3 and r5 unchanged. Returns the callee's r0.
 * The other results (r1-r7, flags, lr) are left in place by the wrapper call. */
static u32 call_sub_810D476_with_type_0x23(u32 r3, u32 r5) {
    return call_sub_810D476(0x23, r3, r5).r0;
}

/* sub_810D414(r3, r5) -> r0 via sub_810D476(0x23, r3, r5) */
Next sub_810D414(void) {
    R0 = call_sub_810D476_with_type_0x23(R3, R5);
    RETURN_TO_CALLER();
}

/* ── sub_810D41E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: camera_initShakeEffect_80302a8 has no typed C interface yet */
static inline void call_camera_initShakeEffect_80302a8_sub_810D41E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_initShakeEffect_80302a8);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_810D476_result_sub_810D41E;
/* register form: generated wrapper: sub_810D476 has no typed C interface yet */
static inline call_sub_810D476_result_sub_810D41E call_sub_810D476_sub_810D41E(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_810D476);
    return (call_sub_810D476_result_sub_810D41E){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance the charge counter in the AI attack vars by one tick. On the first tick
 * (counter was 0) play the charge-up camera shake. Once the counter reaches 0x16
 * it wraps back to 0. Then run the per-frame attack update with mode 0x43. */
static void advance_charge_cycle(Rec_advance_charge_cycle_attack_vars *attack_vars, u32 r3, u32 r5) {
    u16 cycles = (u16)((u32)attack_vars->ChargeCycles + 1);
    attack_vars->ChargeCycles = cycles;

    if (cycles == 1) {
        call_camera_initShakeEffect_80302a8_sub_810D41E(3, 0x12);
    } else if (cycles >= 0x16) {
        attack_vars->ChargeCycles = 0;
    }

    /* The callee leaves r0-r7 and the flags as its own last instructions set them,
     * so the adapter does not need to write them back. */
    call_sub_810D476_sub_810D41E(0x43, r3, r5);
}

/* sub_810D41E(r3, r5, r7 = attack vars) -> r0-r7, flags as left by sub_810D476 */
Next sub_810D41E(void) {
    advance_charge_cycle(G(Rec_advance_charge_cycle_attack_vars, R7), R3, R5);
    RETURN_TO_CALLER();
}

/* ── sub_810D444 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_810D476_result_sub_810D444;
/* register form: generated wrapper: sub_810D476 has no typed C interface yet */
static inline call_sub_810D476_result_sub_810D444 call_sub_810D476_sub_810D444(u32 r0, u32 r3, u32 r5) {
    R0 = r0;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_810D476);
    return (call_sub_810D476_result_sub_810D444){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_810D444: sets r0 = 0x33 and calls sub_810D476 with the caller's r3 and r5.
 * The callee's results (r0..r7 and the flags) are left in place by the wrapper call. */
static void sub_810D444_forward(u32 r3, u32 r5) {
    call_sub_810D476_sub_810D444(0x33, r3, r5);
}

/* sub_810D444(r3, r5) -> whatever sub_810D476 returns (r0..r7, nz, c, v) */
Next sub_810D444(void) {
    sub_810D444_forward(R3, R5);
    RETURN_TO_CALLER();
}

/* ── sub_810D44E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_sub_810D516_result;
/* register form: generated wrapper: sub_810D516 has no typed C interface yet */
static inline call_sub_810D516_result call_sub_810D516(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_810D516);
    return (call_sub_810D516_result){ R0, R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attack-phase step 0x19: when the attack element is clear and the step timer is
 * exactly 0x19, mark the battle object's phase as initialized and hand off to
 * sub_810D516. Otherwise leave everything alone.
 *
 * Returns r0 as the original leaves it, plus the operands of the last compare the
 * original performs on each early-exit path, so the adapter can set the flags.
 *
 * Known gap: on the hand-off path the original's flags come from sub_810D516, not
 * from a compare. SET_FLAGS_CMP cannot reproduce those, so the adapter below does
 * not restore them. Resolve this before relying on the result. */
typedef struct {
    u32 r0;
    u32 cmp_a;
    u32 cmp_b;
} AttackStepResult_sub_810D44E;

static AttackStepResult_sub_810D44E attack_step_check(Rec_attack_step_check_attackVars *attackVars, BattleObject *battleObj) {
    /* The element byte must be zero for the step to run. */
    u8 element = attackVars->AttackElement;
    if (element != 0)
        return (AttackStepResult_sub_810D44E){element, element, 0};

    /* The step timer must be exactly 0x19. */
    u16 stepTimer = attackVars->StepTimer;
    if (stepTimer != 0x19)
        return (AttackStepResult_sub_810D44E){stepTimer, stepTimer, 0x19};

    /* Mark this object's phase as initialized, then run the phase handler. */
    battleObj->PhaseInitialized = 1;
    u32 handlerResult = call_sub_810D516((u32)(uintptr_t)battleObj).r0;

    /* Flags on this path come from the callee (see known gap above); operands unset. */
    return (AttackStepResult_sub_810D44E){handlerResult, 0, 0};
}

/* sub_810D44E(r5 = battle object, r7 = AI attack vars) -> r0, flags */
Next sub_810D44E(void) {
    AttackStepResult_sub_810D44E res = attack_step_check(G(Rec_attack_step_check_attackVars, R7), G(BattleObject, R5));
    R0 = res.r0;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── sub_810D466 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6, r7; bool z, n, c, v; } call_object_exitAttackState_result_sub_810D466;
/* register form: generated wrapper: object_exitAttackState has no typed C interface yet */
static inline call_object_exitAttackState_result_sub_810D466 call_object_exitAttackState_sub_810D466(u32 r5, u32 r6, u32 r7) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_exitAttackState);
    return (call_object_exitAttackState_result_sub_810D466){ R0, R1, R2, R3, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Count down the attack step timer in the AI attack vars (r7). When it reaches
 * zero, end the current attack state. Callers only need r1/r3 from the callee's
 * path; the wrapper call leaves them in place, so nothing is written here. */
static void tick_attack_step_timer_sub_810D466(AIAttackVars *attack_vars, u32 r5, u32 r6) {
    u32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer != 0)
        return;
    call_object_exitAttackState_sub_810D466(r5, r6, (uintptr_t)attack_vars);
}

/* sub_810D466(r5, r6, r7 = attack vars) -> r1 r3 (as set by object_exitAttackState) */
Next sub_810D466(void) {
    tick_attack_step_timer_sub_810D466(G(AIAttackVars, R7), R5, R6);
    RETURN_TO_CALLER();
}

/* ── sub_810D476 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_object_spawnCollisionRegion_result_sub_810D476;
/* register form: generated wrapper: object_spawnCollisionRegion has no typed C interface yet */
static inline call_object_spawnCollisionRegion_result_sub_810D476 call_object_spawnCollisionRegion_sub_810D476(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_spawnCollisionRegion);
    return (call_object_spawnCollisionRegion_result_sub_810D476){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_spawnCollisionRegion takes the region parameter in r7 (shifted left 8),
 * a filter word derived from the object's alliance, its element in r2, and the
 * object in r5. r3 passes through unchanged. */
static void spawn_battle_target_region(u32 param, u32 r3, BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 element = object->Element;
    u32 filterWord = 0x2D00FF00u + (0x85u - alliance);

    call_object_spawnCollisionRegion_sub_810D476(1, 1, element, r3, filterWord, (u32)(uintptr_t)object, 0, param << 8);
}

/* sub_810D476(r0 = param, r3 = r3, r5 = object) -> r0..r3, r5 and flags from the callee.
 * The callee's results are already in the guest registers. The wrapper overwrites
 * r4, r6, r7 and lr, so restore them to their entry values before returning. */
Next sub_810D476(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, savedLR = LR;
    spawn_battle_target_region(R0, R3, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── battle_getAttackTargetCountByNameRange ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 count, alliance, arrayCursor, attackerAddr, loopState, slotState; } call_object_getEnemyByNameRange_result;
/* register form: generated wrapper: object_getEnemyByNameRange has no typed C interface yet */
static inline call_object_getEnemyByNameRange_result call_object_getEnemyByNameRange(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(object_getEnemyByNameRange);
    return (call_object_getEnemyByNameRange_result){ R0, R3, R4, R5, R6, R7 };
}

/* Name ID ranges of the two categories of enemy objects that are counted. */
enum {
    FIRST_NAME_RANGE_LOW = 1,
    FIRST_NAME_RANGE_HIGH = 0x36,
    SECOND_NAME_RANGE_LOW = 0x3D,
    SECOND_NAME_RANGE_HIGH = 0x184
};

/* Result of battle_getAttackTargetCountByNameRange: the summed target count, plus
 * the incoming values of two registers that the original restores on return. */
struct AttackTargetCount {
    u32 count;
    u32 savedArrayCursor;
    u32 savedLoopState;
};

/* Counts the enemy objects matching two name ranges for the attacker's alliance.
 * The pointers of the first category are written to the output array first; the
 * second category continues after them (the array advances by 4 bytes per entry).
 * The attacker object is the same one for both searches. */
static struct AttackTargetCount count_attack_targets(u32 outputArray, u32 incomingCursor, BattleObject *attacker, u32 attackerAddr, u32 incomingLoopState, u32 incomingSlotState) {
    struct AttackTargetCount out;

    /* First category. */
    call_object_getEnemyByNameRange_result first =
        call_object_getEnemyByNameRange(outputArray, FIRST_NAME_RANGE_LOW, FIRST_NAME_RANGE_HIGH, attacker->Alliance,
                                        outputArray, attackerAddr, incomingLoopState, incomingSlotState);
    u32 firstCount = first.count;

    /* Second category, appended after the first one's entries. */
    u32 secondAlliance = attacker->Alliance;
    call_object_getEnemyByNameRange_result second =
        call_object_getEnemyByNameRange((firstCount << 2) + first.arrayCursor, SECOND_NAME_RANGE_LOW, SECOND_NAME_RANGE_HIGH, secondAlliance,
                                        first.arrayCursor, first.attackerAddr, firstCount, first.slotState);

    out.count = second.count + firstCount;
    out.savedArrayCursor = incomingCursor;
    out.savedLoopState = incomingLoopState;
    return out;
}

/* battle_getAttackTargetCountByNameRange(output array, saved cursor, attacker, loop state, slot state) -> count */
Next battle_getAttackTargetCountByNameRange(void) {
    struct AttackTargetCount res = count_attack_targets(R0, R4, G(BattleObject, R5), R5, R6, R7);
    R0 = res.count;
    R4 = res.savedArrayCursor;
    R6 = res.savedLoopState;
    RETURN_TO_CALLER();
}

/* ── sub_810D4BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; BattleObject *r5; u32 r6, r7; } call_battle_getAttackTargetCountByNameRange_result_sub_810D4BA;
/* register form: generated wrapper: battle_getAttackTargetCountByNameRange has no typed C interface yet */
static inline call_battle_getAttackTargetCountByNameRange_result_sub_810D4BA call_battle_getAttackTargetCountByNameRange_sub_810D4BA(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_getAttackTargetCountByNameRange);
    return (call_battle_getAttackTargetCountByNameRange_result_sub_810D4BA){ R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7 };
}

void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames);
/* generated wrapper: object_setInvulnerableTime calls its typed function set_invulnerable_time_object_setInvulnerableTime directly (C values, no guest registers) */
static inline void call_object_setInvulnerableTime(u32 frames, u32 obj) {
    set_invulnerable_time_object_setInvulnerableTime(G(BattleObject, obj), (u16)frames);
}

/* Registers the routine leaves behind (r0 is always 0 by the time it returns). */
typedef struct {
    u32 r0, r1, r2, r3; BattleObject *r5;
} InvulnerableTargetsResult;

#define INVULNERABLE_TIME_MAX 0xFFFF
/* 0x20-byte target list plus the word the original uses to save lr */
#define TARGET_LIST_FRAME 0x24

/* register form: the target list is a stack buffer whose guest address is passed to
 * battle_getAttackTargetCountByNameRange, so SP has to be moved to reserve it. */
static InvulnerableTargetsResult make_targets_invulnerable(u32 obj, AIAttackVars *attack_vars) {
    SP -= TARGET_LIST_FRAME;
    u32 target_list = SP;

    call_battle_getAttackTargetCountByNameRange_result_sub_810D4BA found =
        call_battle_getAttackTargetCountByNameRange_sub_810D4BA(target_list, obj);
    InvulnerableTargetsResult result = { found.r0, found.r1, found.r2, found.r3, found.r5 };

    if (found.r0 != 0) {
        /* flag in the attack's parameter that there is at least one target */
        ST32((u32)(uintptr_t)attack_vars + oAIAttackVars_AiAttackParam, 1);

        u32 entry = target_list;
        u32 remaining = found.r0;
        do {
            u32 target = LD32(entry);
            call_object_setInvulnerableTime(INVULNERABLE_TIME_MAX, target);
            entry += 4;
            remaining--;
        } while (remaining != 0);

        result.r0 = 0;
        result.r1 = 1;
        result.r3 = entry;   /* one past the last target in the list */
    }

    SP += TARGET_LIST_FRAME;
    return result;
}

/* sub_810D4BA(r5 = acting object, r7 = its AI attack vars) */
Next sub_810D4BA(void) {
    InvulnerableTargetsResult result = make_targets_invulnerable(R5, G(AIAttackVars, R7));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    R3 = result.r3;
    R5 = (u32)(uintptr_t)result.r5;
    SET_FLAGS_CMP(result.r0, 0);   /* r0 is 0 on both paths: Z set, C set, V clear */
    RETURN_TO_CALLER();
}

/* ── object_clearAiAttackInvulnerables ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battle_getAttackTargetCountByNameRange_result;
/* register form: generated wrapper: battle_getAttackTargetCountByNameRange has no typed C interface yet */
static inline call_battle_getAttackTargetCountByNameRange_result call_battle_getAttackTargetCountByNameRange(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_getAttackTargetCountByNameRange);
    return (call_battle_getAttackTargetCountByNameRange_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

void clear_invulnerable_time(BattleObject *object);
/* generated wrapper: object_clearInvulnerableTime calls its typed function clear_invulnerable_time directly (C values, no guest registers) */
static inline void call_object_clearInvulnerableTime(BattleObject *object) {
    clear_invulnerable_time(object);
}

/* Registers the original leaves behind after clearing the AI attack's invulnerabilities. */
typedef struct {
    u32 r2;
    u32 r3;
    BattleObject *r5;
} ClearAiAttackResult;

/* Clears the invulnerability timer of every target in the AI attack's name range.
 * targetBuf is the 0x20-byte stack buffer that the battle call fills with target ids.
 * The saved lr sits directly above it, where the original's push {lr} puts it.
 * Returns the registers the original leaves: r3 is the end of the target list when
 * targets were visited, the battle call's r3 when it found none, and otherwise the
 * r3 passed in. r2 is the battle call's r2 on every path that reaches the call,
 * since the original's loop restores it. */
static ClearAiAttackResult clear_ai_attack_invulnerables(Rec_clear_ai_attack_invulnerables_attackVars *attackVars, u32 nameRange,
                                                         u32 targetBuf, u32 r2In,
                                                         u32 r3In, BattleObject *r5In, u32 linkReg) {
    ClearAiAttackResult result;
    call_battle_getAttackTargetCountByNameRange_result battle;
    u32 count;
    u32 cursor;
    u32 remaining;

    /* The original's push {lr} writes the return address just above the buffer. */
    ST32(targetBuf + 0x20, linkReg);

    result.r2 = r2In;
    result.r3 = r3In;
    result.r5 = r5In;

    /* Only act once per AI attack param: consume the flag first. */
    if (attackVars->AiAttackParam == 0)
        return result;
    attackVars->AiAttackParam = 0;

    /* The battle call fills targetBuf with target ids and returns how many. */
    battle = call_battle_getAttackTargetCountByNameRange(targetBuf, nameRange);
    count = battle.r0;
    result.r2 = battle.r2;
    result.r3 = battle.r3;
    if (count == 0)
        return result;

    /* Clear the invulnerability timer of each listed target. */
    cursor = targetBuf;
    for (remaining = count; remaining != 0; remaining--) {
        call_object_clearInvulnerableTime(G(BattleObject, LD32(cursor)));
        cursor += 4;
    }
    result.r3 = cursor;
    return result;
}

/* Thin adapter. The 0x24 bytes cover the original's pushed lr slot plus the 0x20-byte
 * target buffer, so the buffer lands at the same guest address as in the original. */
Next object_clearAiAttackInvulnerables(void) {
    /* register form: the battle call writes into a stack buffer whose guest address is passed on */
    SP -= 0x24;
    ClearAiAttackResult res = clear_ai_attack_invulnerables(G(Rec_clear_ai_attack_invulnerables_attackVars, R7), R5, SP, R2, R3, G(BattleObject, R5), LR);
    SP += 0x24;
    R2 = res.r2;
    R3 = res.r3;
    R5 = (u32)(uintptr_t)res.r5;
    /* Every path ends with C set and V clear (no borrow, no overflow). Z and N are clobbered. */
    SET_FLAGS_CMP(1, 0);
    RETURN_TO_CALLER();
}

/* ── sub_810D516 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battle_getAttackTargetCountByNameRange_result_sub_810D516;
/* register form: generated wrapper: battle_getAttackTargetCountByNameRange has no typed C interface yet */
static inline call_battle_getAttackTargetCountByNameRange_result_sub_810D516 call_battle_getAttackTargetCountByNameRange_sub_810D516(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(battle_getAttackTargetCountByNameRange);
    return (call_battle_getAttackTargetCountByNameRange_result_sub_810D516){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4; BattleObject *r5; u32 r6, r7; } call_spawn_t1_0x0_EffectObject_result_sub_810D516;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result_sub_810D516 call_spawn_t1_0x0_EffectObject_sub_810D516(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result_sub_810D516){ R2, R3, R4, G(BattleObject, R5), R6, R7 };
}

/* register form: generated wrapper: object_addHP has no typed C interface yet */
static inline void call_object_addHP(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_addHP);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_sub_810D516;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_810D516 call_PlaySoundEffect_sub_810D516(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_810D516){ R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    TARGET_LIST_BYTES = 0x10,       /* room for four object pointers */
    FRAME_BYTES = 4 + 0x10,         /* saved lr slot + target list */
    OBJECT_POSITION = 0x34,         /* X, Y, Z words of a battle object */
    HEAL_EFFECT_ID = 6
};

/* Fully heal every battle object found by the name-range target search,
 * with an effect on each one and a single sound if there were any. */
/* register form: the target list is a stack buffer whose guest address is passed to the
 * search routine, and r1/r3/r5 must be restored around the per-target calls as the
 * original does, since they are left for PlaySoundEffect and the caller. */
static void heal_targets_in_name_range(u32 self) {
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
        SET_FLAGS_CMP(1, 1);        /* flags of the final loop decrement */
        call_PlaySoundEffect_sub_810D516(SOUND_UNK_8A, found.r2);
    }

    SP += FRAME_BYTES;
}

/* sub_810D516(r5 = battle object) */
Next sub_810D516(void) {
    heal_targets_in_name_range(R5);
    RETURN_TO_CALLER();
}

/* ── sub_810D590 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; BattleObject *r5; u32 r6, r7; bool c, v; } call_object_clearAiAttackInvulnerables_result_sub_810D590;
/* register form: generated wrapper: object_clearAiAttackInvulnerables has no typed C interface yet */
static inline call_object_clearAiAttackInvulnerables_result_sub_810D590 call_object_clearAiAttackInvulnerables_sub_810D590(BattleObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(object_clearAiAttackInvulnerables);
    return (call_object_clearAiAttackInvulnerables_result_sub_810D590){ R2, R3, R4, G(BattleObject, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3, r5, r8, r9, r10, r11, r12; } call_battle_objectUpdateDispatchPhase_80165C2_result_sub_810D590;
/* register form: generated wrapper: battle_objectUpdateDispatchPhase_80165C2 has no typed C interface yet */
static inline call_battle_objectUpdateDispatchPhase_80165C2_result_sub_810D590 call_battle_objectUpdateDispatchPhase_80165C2_sub_810D590(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_objectUpdateDispatchPhase_80165C2);
    return (call_battle_objectUpdateDispatchPhase_80165C2_result_sub_810D590){ R1, R3, R5, R8, R9, R10, R11, R12 };
}

/* Per-frame update of a battle object's phase. While its current phase is 0, clear its
 * AI attack invulnerability and reset its extra variables. Then always run the phase
 * dispatcher with the (possibly updated) registers. */
static void update_battle_object_phase(u32 r2, u32 r3, u32 r4, BattleObject *object, u32 r6,
                                       u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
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
    call_battle_objectUpdateDispatchPhase_80165C2_sub_810D590(r2, r3, r4, (u32)(uintptr_t)object, r6, r7, r8, r9, r11, r12);
}

/* sub_810D590: thin adapter. The dispatcher wrapper leaves its results in the guest
 * registers, so nothing needs to be copied back here. */
Next sub_810D590(void) {
    update_battle_object_phase(R2, R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── sub_810D5A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; BattleObject *r5; u32 r6, r7; bool c, v; } call_object_clearAiAttackInvulnerables_result_sub_810D5A6;
/* register form: generated wrapper: object_clearAiAttackInvulnerables has no typed C interface yet */
static inline call_object_clearAiAttackInvulnerables_result_sub_810D5A6 call_object_clearAiAttackInvulnerables_sub_810D5A6(BattleObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(object_clearAiAttackInvulnerables);
    return (call_object_clearAiAttackInvulnerables_result_sub_810D5A6){ R2, R3, R4, G(BattleObject, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4; BattleObject *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battleObject_initAndRunAI_8016B02_result;
/* register form: generated wrapper: battleObject_initAndRunAI_8016B02 has no typed C interface yet */
static inline call_battleObject_initAndRunAI_8016B02_result call_battleObject_initAndRunAI_8016B02(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battleObject_initAndRunAI_8016B02);
    return (call_battleObject_initAndRunAI_8016B02_result){ R1, R2, R3, R4, G(BattleObject, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4; BattleObject *r5; u32 r6, r7; bool z, n, c, v; } call_sub_810D4BA_result_sub_810D5A6;
/* register form: generated wrapper: sub_810D4BA has no typed C interface yet */
static inline call_sub_810D4BA_result_sub_810D5A6 call_sub_810D4BA_sub_810D5A6(u32 r5, AIAttackVars *r7) {
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(sub_810D4BA);
    return (call_sub_810D4BA_result_sub_810D5A6){ R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Per-frame AI step for one battle object (sub_810D5A6).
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

/* sub_810D5A6(r4, r5 = object, r7, r8) -> r5 */
Next sub_810D5A6(void) {
    R5 = battle_object_ai_step(R4, G(BattleObject, R5), G(AIAttackVars, R7), R8);
    RETURN_TO_CALLER();
}

/* ── battle_objThinkCustom ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; bool c, v; } call_object_clearAiAttackInvulnerables_result_battle_objThinkCustom;
/* register form: generated wrapper: object_clearAiAttackInvulnerables has no typed C interface yet */
static inline call_object_clearAiAttackInvulnerables_result_battle_objThinkCustom call_object_clearAiAttackInvulnerables_battle_objThinkCustom(BattleObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(object_clearAiAttackInvulnerables);
    return (call_object_clearAiAttackInvulnerables_result_battle_objThinkCustom){ R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_objectStatePendingCommit_result;
/* register form: generated wrapper: battle_objectStatePendingCommit has no typed C interface yet */
static inline call_battle_objectStatePendingCommit_result call_battle_objectStatePendingCommit(u32 r4, u32 r5, u32 r7, u32 r8) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_objectStatePendingCommit);
    return (call_battle_objectStatePendingCommit_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_810D4BA_result_battle_objThinkCustom;
/* register form: generated wrapper: sub_810D4BA has no typed C interface yet */
static inline call_sub_810D4BA_result_battle_objThinkCustom call_sub_810D4BA_battle_objThinkCustom(u32 r5, AIAttackVars *r7) {
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(sub_810D4BA);
    return (call_sub_810D4BA_result_battle_objThinkCustom){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_objThinkCustom: per-object AI think step.
 *  1. On the first think of a phase (PhaseInitialized == 0) for an object that has
 *     ExtraVars, clear its AI attack invulnerabilities.
 *  2. Always commit the pending object state.
 *  3. Unless the current action is 6 or there are no ExtraVars, run the custom think.
 * r0 is the action-6 value (6), 0 when there are no ExtraVars, or sub_810D4BA's r0.
 * The original's push {lr} lowers SP for the callees, so the adapter moves SP and
 * this function stores the saved LR at the new SP. */
#define CUR_ACTION_NO_THINK 6

static u32 think_custom_pass(u32 r4, BattleObject *r5, AIAttackVars *r7, u32 r8, u32 *frame_sp, u32 saved_lr) {
    /* push {lr}: the saved LR sits at the lowered SP. */
    *frame_sp = saved_lr;

    if (r5->PhaseInitialized == 0 &&
        r5->ExtraWord60 != 0)
        call_object_clearAiAttackInvulnerables_battle_objThinkCustom(r5, (u32)(uintptr_t)r7);

    call_battle_objectStatePendingCommit(r4, (u32)(uintptr_t)r5, (u32)(uintptr_t)r7, r8);

    if (r5->CurAction == CUR_ACTION_NO_THINK)
        return CUR_ACTION_NO_THINK;
    if (r5->ExtraWord60 == 0)
        return 0;

    /* Known gap: on this path the original's flags are sub_810D4BA's own, which the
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

/* ── sub_810D5F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; bool c, v; } call_object_clearAiAttackInvulnerables_result_sub_810D5F6;
/* register form: generated wrapper: object_clearAiAttackInvulnerables has no typed C interface yet */
static inline call_object_clearAiAttackInvulnerables_result_sub_810D5F6 call_object_clearAiAttackInvulnerables_sub_810D5F6(BattleObject *r5, u32 r7) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    GUEST_CALL(object_clearAiAttackInvulnerables);
    return (call_object_clearAiAttackInvulnerables_result_sub_810D5F6){ R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_hoverBobObjectUpdate_result;
/* register form: generated wrapper: battle_hoverBobObjectUpdate has no typed C interface yet */
static inline call_battle_hoverBobObjectUpdate_result call_battle_hoverBobObjectUpdate(BattleObject *r5, u32 r7, u32 r8) {
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    R8 = r8;
    GUEST_CALL(battle_hoverBobObjectUpdate);
    return (call_battle_hoverBobObjectUpdate_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_810D4BA_result_sub_810D5F6;
/* register form: generated wrapper: sub_810D4BA has no typed C interface yet */
static inline call_sub_810D4BA_result_sub_810D5F6 call_sub_810D4BA_sub_810D5F6(u32 r5, AIAttackVars *r7) {
    R5 = r5;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(sub_810D4BA);
    return (call_sub_810D4BA_result_sub_810D5F6){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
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

static ObjectStepResult_sub_810D5F6 battle_object_step_sub_810D5F6(BattleObject *obj, AIAttackVars *r7_context, u32 hover_arg) {
    /* Clear AI attack invulnerabilities once per object, while its phase is uninitialized. */
    if (obj->PhaseInitialized == 0 &&
        obj->ExtraWord60 != 0) {
        call_object_clearAiAttackInvulnerables_sub_810D5F6(obj, (u32)(uintptr_t)r7_context);
    }

    call_battle_hoverBobObjectUpdate(obj, (u32)(uintptr_t)r7_context, hover_arg);

    /* Action 7 ends here: the flags are those of "cmp CurAction, #7". */
    u32 cur_action = obj->CurAction;
    if (cur_action == 7) {
        return (ObjectStepResult_sub_810D5F6){ .r0 = cur_action, .cmpLhs = cur_action, .cmpRhs = 7 };
    }

    /* No extra vars: the flags are those of "cmp ExtraVars, #0". */
    u32 extra_vars = obj->ExtraWord60;
    if (extra_vars == 0) {
        return (ObjectStepResult_sub_810D5F6){ .r0 = extra_vars, .cmpLhs = extra_vars, .cmpRhs = 0 };
    }

    /* Extra-vars step. Its flags are left by the callee in CPU state, and this
     * struct cannot reproduce them with SET_FLAGS_CMP. KNOWN GAP: the adapter's
     * SET_FLAGS_CMP below overwrites them with an N/Z-only approximation, so C and V
     * are not exact on this path. Needs a register-form note or a different
     * flag-return mechanism. */
    call_sub_810D4BA_result_sub_810D5F6 step = call_sub_810D4BA_sub_810D5F6((u32)(uintptr_t)obj, r7_context);
    return (ObjectStepResult_sub_810D5F6){ .r0 = step.r0, .cmpLhs = step.r0, .cmpRhs = 0 };
}

/* The original does `push {lr}` on entry and `pop {pc}` on exit. The callees run with SP
 * 4 lower, and a callee can leave a stack address in r3, so the frame must be reproduced.
 * register form: SP is adjusted around the callees and LR is stored at the new top of
 * stack, exactly as push {lr} does; the matching pop is the SP += 4. */
static ObjectStepResult_sub_810D5F6 battle_object_step_framed(BattleObject *obj, AIAttackVars *r7_context, u32 hover_arg, u32 lr) {
    SP -= 4;
    ST32(SP, lr);
    ObjectStepResult_sub_810D5F6 step = battle_object_step_sub_810D5F6(obj, r7_context, hover_arg);
    SP += 4;
    return step;
}

/* sub_810D5F6(r5 = object, r7, r8 = hover arg, lr = return address) -> r0 */
Next sub_810D5F6(void) {
    ObjectStepResult_sub_810D5F6 step = battle_object_step_framed(G(BattleObject, R5), G(AIAttackVars, R7), R8, LR);
    R0 = step.r0;
    SET_FLAGS_CMP(step.cmpLhs, step.cmpRhs);
    RETURN_TO_CALLER();
}

/* ── sub_810D61E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_810D61E(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 r0, r1, r2; bool z, n, c, v; } call_object_setAttack0_result_sub_810D61E;
/* register form: generated wrapper: object_setAttack0 has no typed C interface yet */
static inline call_object_setAttack0_result_sub_810D61E call_object_setAttack0_sub_810D61E(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setAttack0);
    return (call_object_setAttack0_result_sub_810D61E){ R0, R1, R2, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Panel-choose callback used by every AI attack: sub_810D69A, with the Thumb bit set. */
static void set_panel_choose_callback(Rec_set_panel_choose_callback_attackVars *attackVars) {
    attackVars->PanelChooseCallback = A_sub_810D69A + 1;
}

/* Starts the next AI attack for a battle object. attackVars is the AI attack-vars block (r7).
 * Every path ends in an object_setAttack0 call, which leaves r1 for the caller. */
static void start_ai_attack(BattleObject *battleObject, Rec_set_panel_choose_callback_attackVars *attackVars) {
    AIData *aiData = battleObject->AIDataPtr;
    AIState *aiState = G(AIState, (uintptr_t)aiData + 0x80);
    u8 aiVersion = aiData->Version_16;
    u8 attackCounter = aiState->AttackCounter;

    if (attackCounter >= 3) {
        /* Every fourth attack: reset the counter, then pick the flagged or plain variant. */
        aiState->AttackCounter = 0;

        if (call_object_getFlag_sub_810D61E(battleObject) & 0xA000) {
            /* Flagged object: short timed attack 9. */
            attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
            call_object_setAttack0_sub_810D61E(9, (uintptr_t)battleObject);
        } else {
            /* Plain variant: attack 11, duration from the per-version table. */
            set_panel_choose_callback(attackVars);
            attackVars->AiDifficultyTier = aiVersion;
            attackVars->AttackDuration = byte_810D58A[aiVersion];
            attackVars->PanelParamFlags2 = (uintptr_t)battleObject + 0x60;
            call_object_setAttack0_sub_810D61E(11, (uintptr_t)battleObject);
        }
    } else {
        /* Normal attack 10: advance the counter and set up the full attack state. */
        aiState->AttackCounter = attackCounter + 1;
        set_panel_choose_callback(attackVars);
        attackVars->AttackDuration = aiAttackDurationByVersion_810D584[aiVersion];
        attackVars->AiDifficultyTier = 3;
        attackVars->AttackBoost2 = 0x14;
        attackVars->TimerOrCycles = 0x15;
        attackVars->SubStepIndex = 1;
        attackVars->AttackStepIndex = 2;
        attackVars->ScratchVar = 0xC;
        attackVars->AiAttackParam = 0xE;
        call_object_setAttack0_sub_810D61E(10, (uintptr_t)battleObject);
    }
}

/* sub_810D61E(r5 = battle object, r7 = AI attack vars) -> r1 (left by object_setAttack0) */
Next sub_810D61E(void) {
    start_ai_attack(G(BattleObject, R5), G(Rec_set_panel_choose_callback_attackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810D69A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_810D69A(BattleObject *object) {
    return object_read_flags(object);
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result_sub_810D69A;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_810D69A call_GetAllianceDependentPanelParamArgs_sub_810D69A(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_810D69A){ R2, R3 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r7; bool c, v; } call_panelFlagCheck_8015D80_result;
/* register form: generated wrapper: panelFlagCheck_8015D80 has no typed C interface yet */
static inline call_panelFlagCheck_8015D80_result call_panelFlagCheck_8015D80(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(panelFlagCheck_8015D80);
    return (call_panelFlagCheck_8015D80_result){ R0, R1, R2, R3, R4, R5, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object flag bit 14: when set, the object stands on the panel it reports in its own
 * PanelX/PanelY fields. When clear, the panel comes from the alliance-dependent check. */
#define OBJECT_FLAG_DIRECT_PANEL (1u << 14)

typedef struct {
    u32 x;
    u32 y;
} PanelPosition;

/* Returns the panel an object should choose. The alliance-dependent flag check
 * (used when OBJECT_FLAG_DIRECT_PANEL is clear) may replace the position with
 * its own result, otherwise the object's own panel is returned. */
static PanelPosition chooseObjectPanel(BattleObject *object) {
    PanelPosition panel;
    u32 objectFlags = call_object_getFlag_sub_810D69A(object);

    /* Flag set: the object is already on its panel. */
    if (objectFlags & OBJECT_FLAG_DIRECT_PANEL) {
        panel.x = object->PanelX;
        panel.y = object->PanelY;
        return panel;
    }

    /* Flag clear: look up alliance-dependent panel parameters and run the panel flag check. */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    call_GetAllianceDependentPanelParamArgs_result_sub_810D69A params =
        call_GetAllianceDependentPanelParamArgs_sub_810D69A(A_byte_810D6D4, (uintptr_t)object);
    call_panelFlagCheck_8015D80_result check =
        call_panelFlagCheck_8015D80(panelX, panelY, params.r2, params.r3,
                                    A_byte_810D6C8, (uintptr_t)object);

    /* Check returned non-zero: use its result position. */
    if (check.r0 != 0) {
        panel.x = check.r0;
        panel.y = check.r1;
        return panel;
    }

    /* Check returned zero: fall back to the object's own panel. */
    panel.x = object->PanelX;
    panel.y = object->PanelY;
    return panel;
}

/* sub_810D69A: r5 = battle object -> r0 = panel X, r1 = panel Y */
Next sub_810D69A(void) {
    PanelPosition panel = chooseObjectPanel(G(BattleObject, R5));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runCurrentStep_810D7E4 ── */
/* The attack-step state of an AI attack vars block is stored as a byte offset
 * into a table of 4-byte handler pointers (0, 4, 8, 12):
 *   0: ai_attackVars_stepChargeAndShoot_810D808
 *   4: battleAiAttackTick
 *   8: sub_810D8EA
 *  12: genericAI_exitAttackStateAfterDelay_81097BA */

/* Look up the step handler in the jump table and call it at its code address.
 * The handlers work on the caller's live registers and leave their results
 * in the output registers, which pass straight through. */
static void call_attack_step_handler_sub_810D7E4(u32 stepOffset) {
    /* register form: the original saves r6 around the jump-table call
       (push {r6,lr} / pop {r6,pc}), so it must survive whatever the handler does;
       the table is ROM data with no struct, so the lookup stays here */
    u32 savedR6 = R6;
    u32 handler = LD32(A_off_810D7F8 + stepOffset);
    R0 = stepOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    R6 = savedR6;
}

/* Run the current step of this AI attack: look up its handler and call it. */
static void run_attack_step_sub_810D7E4(AIAttackVars *attackVars) {
    u32 stepOffset = attackVars->HitElement;
    call_attack_step_handler_sub_810D7E4(stepOffset);
}

/* aiAttack_runCurrentStep_810D7E4(AI attack vars in R7; other live registers passed through to the step handler)
 * -> outputs as the handler leaves them */
Next aiAttack_runCurrentStep_810D7E4(void) {
    run_attack_step_sub_810D7E4(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackVars_stepChargeAndShoot_810D808 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1(u32 flagBits, u32 object) {
    object_set_flag1(flagBits, G(BattleObject, object));
}

typedef struct { u32 r2, r3; } call_object_setCounterTime_result;
/* register form: generated wrapper: object_setCounterTime has no typed C interface yet */
static inline call_object_setCounterTime_result call_object_setCounterTime(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(object_setCounterTime);
    return (call_object_setCounterTime_result){ R2, R3 };
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackVars_stepChargeAndShoot_810D808(u32 obj) {
    return front_direction_of(G(BattleObject, obj)).facing_multiplier;
}

typedef struct { u32 r1, r2, r3, r5; } call_battle_spawnType4WithExtraVars_result;
/* register form: generated wrapper: battle_spawnType4WithExtraVars has no typed C interface yet */
static inline call_battle_spawnType4WithExtraVars_result call_battle_spawnType4WithExtraVars(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_spawnType4WithExtraVars);
    return (call_battle_spawnType4WithExtraVars_result){ R1, R2, R3, R5 };
}

/* register form: generated wrapper: battle_ResetObjectTimerTo8_80C4072 has no typed C interface yet */
static inline void call_battle_ResetObjectTimerTo8_80C4072(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ResetObjectTimerTo8_80C4072);
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; bool z, n, c, v; } call_highlightPanelIfSomeCondition_8109660_result;
/* register form: generated wrapper: highlightPanelIfSomeCondition_8109660 has no typed C interface yet */
static inline call_highlightPanelIfSomeCondition_8109660_result call_highlightPanelIfSomeCondition_8109660(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(highlightPanelIfSomeCondition_8109660);
    return (call_highlightPanelIfSomeCondition_8109660_result){ R0, R1, R2, R3, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Registers the step leaves behind. r1/r3/r5 are outputs. r4/r6/r7 are preserved
 * by the original, but the wrapped calls overwrite them, so they are returned
 * here and the adapter writes them back. */
typedef struct {
    u32 r1, r3, r5;
    u32 r4, r6, r7;
} ChargeStepRegs;

/* r3 and r5 left by the spawn call. */
typedef struct {
    u32 r3, r5;
} SpawnRegs;

/* Start a charge: mark the attack as charging, set the charge timer, and
 * set the panel-chooser's target flag to 5 if a chooser callback is attached.
 * Returns r3 as left by object_setCounterTime. */
static u32 begin_charge(BattleObject *battleObj, Rec_begin_charge_attackVars *attackVars) {
    attackVars->AttackElement = 1;
    call_object_setFlag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, (u32)(uintptr_t)battleObj);
    attackVars->ChargeCycles = 0x26;
    battleObj->CurAnim = 1;
    u32 r3 = call_object_setCounterTime(0x1E, (u32)(uintptr_t)battleObj).r3;

    u32 *callback = attackVars->PanelChooseCallback;
    Rec_begin_charge_target *target = G(Rec_begin_charge_target, *callback);
    if (target != 0)
        target->unk_10 = 5;
    return r3;
}

/* Charge finished: fire the type-4 shot aimed one panel ahead of the object,
 * then reset the panel chooser and the scratch flag. */
static SpawnRegs fire_charged_shot(Rec_fire_charged_shot_aiData *aiData, BattleObject *battleObj, Rec_begin_charge_attackVars *attackVars) {
    /* Pack the shot parameters: version in bits 16+, boost-1 in bits 8+,
     * a fixed flag bit 24, and the step timer in the low halfword. */
    u32 versionBits = (u32)aiData->Version_16 << 16;
    u32 boostBits = ((u32)attackVars->AttackBoost2 - 1u) << 8;
    u32 packed = versionBits | boostBits | (1u << 24)
               | attackVars->StepTimer;

    u32 spawnX = call_object_getFrontDirection_ai_attackVars_stepChargeAndShoot_810D808((u32)(uintptr_t)battleObj);
    spawnX += battleObj->PanelX;
    u32 spawnY = battleObj->PanelY;
    u32 damage = attackVars->Damage;
    u32 scratch = (u32)(uintptr_t)attackVars->ScratchVar;
    call_battle_spawnType4WithExtraVars_result spawn =
        call_battle_spawnType4WithExtraVars(spawnX, spawnY, 1, 0, packed,
                                            (u32)(uintptr_t)battleObj, damage, scratch);

    attackVars->SubStepIndex = 1;
    battleObj->CurAnim = CUR_ANIM_SETTLE;

    /* If the chooser has a live target, reset its timer and clear it. */
    u32 *callback = attackVars->PanelChooseCallback;
    u32 target = *callback;
    if (target != 0) {
        call_battle_ResetObjectTimerTo8_80C4072(target);
        *callback = 0;
    }

    *attackVars->ScratchVar = 1;
    attackVars->HitElement = AI_ATTACK_STEP_START;

    SpawnRegs out = { spawn.r3, spawn.r5 };
    return out;
}

/* One step of the charge-and-shoot attack. The panel highlight is skipped
 * when bit 2 of the cycle count is set, and r1 is then left at 4. */
static ChargeStepRegs step_charge_and_shoot(Rec_fire_charged_shot_aiData *aiData, BattleObject *battleObj,
                                            Rec_begin_charge_attackVars *attackVars, u32 r3, u32 r6) {
    /* Defaults: r1 = 4, r3 and r5 unchanged, r4/r6/r7 passed through. */
    ChargeStepRegs out = { 4, r3, (u32)(uintptr_t)battleObj, (u32)(uintptr_t)aiData, r6, (u32)(uintptr_t)attackVars };

    if (attackVars->AttackElement == 0)
        out.r3 = begin_charge(battleObj, attackVars);

    /* Count the charge down; the shot fires when it reaches zero. */
    u32 cycles = (u32)attackVars->ChargeCycles - 1u;
    attackVars->ChargeCycles = cycles;
    if (cycles == 0) {
        SpawnRegs spawn = fire_charged_shot(aiData, battleObj, attackVars);
        out.r3 = spawn.r3;
        out.r5 = spawn.r5;
    }

    if (attackVars->ChargeCycles & 4)
        return out;

    /* Highlight the target panel one step ahead of the object. */
    u32 panelX = call_object_getFrontDirection_ai_attackVars_stepChargeAndShoot_810D808((u32)(uintptr_t)battleObj);
    panelX += battleObj->PanelX;
    u32 panelY = battleObj->PanelY;
    u32 flip = battleObj->Alliance
             ^ battleObj->DirectionFlip;
    u32 timerOrCycles = attackVars->TimerOrCycles;
    call_highlightPanelIfSomeCondition_8109660_result highlight =
        call_highlightPanelIfSomeCondition_8109660(panelX, panelY, timerOrCycles, flip);
    out.r1 = highlight.r1;
    out.r3 = highlight.r3;
    out.r5 = highlight.r5;
    return out;
}

/* ai_attackVars_stepChargeAndShoot_810D808 (0810D808-0810D8B2):
 * r4 = AI data, r5 = battle object, r7 = attack vars, r3/r6 passed through. */
Next ai_attackVars_stepChargeAndShoot_810D808(void) {
    ChargeStepRegs out = step_charge_and_shoot(G(Rec_fire_charged_shot_aiData, R4), G(BattleObject, R5), G(Rec_begin_charge_attackVars, R7), R3, R6);
    R1 = out.r1;
    R3 = out.r3;
    R5 = out.r5;
    R4 = out.r4;
    R6 = out.r6;
    R7 = out.r7;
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
    ATTACK_TICK_SOUND = 0x2C + 0xFF,  /* sound effect repeated during the countdown */
    ATTACK_TICK_SOUND_PERIOD = 0x10,  /* frames between repeats */
    ATTACK_NEXT_ANIM = 3,
    ATTACK_NEXT_CHARGE_CYCLES = 0x16,
    ATTACK_NEXT_HIT_ELEMENT = 8,
};

/* One frame of the AI attack countdown. While the watched word is non-zero, play a
 * periodic sound and run the step timer down; once the timer expires (or the word is
 * zero), set up the object and attack vars for the next phase.
 * Returns the watched word, which the original leaves in r1 on every path. */
static u32 tick_ai_attack(Rec_tick_ai_attack_object *object, Rec_tick_ai_attack_vars *vars, u32 sound_r2) {
    u32 watched = *vars->ScratchVar;

    if (watched != 0) {
        u8 sound_delay = (u32)vars->SubStepIndex - 1;
        vars->SubStepIndex = sound_delay;
        if (sound_delay == 0) {
            vars->SubStepIndex = ATTACK_TICK_SOUND_PERIOD;
            call_PlaySoundEffect(ATTACK_TICK_SOUND, sound_r2);
        }

        u16 step_timer = (u32)vars->StepTimer - 1;
        vars->StepTimer = step_timer;
        if (step_timer != 0)
            return watched;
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

/* ── sub_810D8EA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battleObject_spawnOwnedObjectOnce_810DCCE_result;
/* register form: generated wrapper: battleObject_spawnOwnedObjectOnce_810DCCE has no typed C interface yet */
static inline call_battleObject_spawnOwnedObjectOnce_810DCCE_result call_battleObject_spawnOwnedObjectOnce_810DCCE(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_spawnOwnedObjectOnce_810DCCE);
    return (call_battleObject_spawnOwnedObjectOnce_810DCCE_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: the original calls the spawn routine with the scratch pointer still in r1, and the
 * callee can return with r1 untouched, so r1 must hold that pointer on entry (the wrapper only sets r5). */
static void spawn_owned_object_once_sub_810D8EA(BattleObject *battleObject, u32 scratchVar) {
    R1 = scratchVar;
    call_battleObject_spawnOwnedObjectOnce_810DCCE(battleObject);
}

/* sub_810D8EA: AI attack step. Counts down the step timer and the charge counter. When the
 * charge counter runs out, it stops the object's animation, arms the scratch flag, spawns the
 * owned object once, and sets the hit element to 0xC.
 * r5 = battle object, r7 = AI attack vars. When the charge counter has run out, r1 is the scratch
 * pointer unless the callee changes it, and r3 is as the callee leaves it; otherwise both are
 * unchanged. The adapter does not write them. */
static void run_attack_step_sub_810D8EA(BattleObject *battleObject, Rec_run_attack_step_sub_810D8EA_attackVars *attackVars) {
    u16 stepTimer = attackVars->StepTimer;
    attackVars->StepTimer = stepTimer - 1;

    u32 chargeLeft = (u32)attackVars->ChargeCycles - 1u;
    attackVars->ChargeCycles = chargeLeft;
    if (chargeLeft != 0)
        return;                                   /* still charging */

    battleObject->CurAnim = 0;

    u32 *scratchVar = attackVars->ScratchVar;
    *scratchVar = 1;

    spawn_owned_object_once_sub_810D8EA(battleObject, (u32)(uintptr_t)scratchVar);

    attackVars->HitElement = AI_ATTACK_STEP_INTRO;
}

/* Thin adapter: r5 = battle object, r7 = AI attack vars. */
Next sub_810D8EA(void) {
    run_attack_step_sub_810D8EA(G(BattleObject, R5), G(Rec_run_attack_step_sub_810D8EA_attackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battleInitObjectExtraVarsFromVersion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; BattleObject *r5; u32 r6, r7; } call_sub_810DCCE_result;
/* register form: generated wrapper: battleObject_spawnOwnedObjectOnce_810DCCE has no typed C interface yet */
static inline call_sub_810DCCE_result call_sub_810DCCE(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_spawnOwnedObjectOnce_810DCCE);
    return (call_sub_810DCCE_result){ R3, R4, G(BattleObject, R5), R6, R7 };
}

/* Entries per half of the version table: the second value sits this far past the first. */
#define VERSION_TABLE_STRIDE 6

typedef struct {
    u32 secondValue;   /* last value written, to ExtraVars+4 */
    u8 *table;         /* address of the version table */
    u32 version;       /* AI version used to index the table */
} VersionExtraVars;

/* Set a battle object's first two extra vars according to its AI version. */
static VersionExtraVars init_extra_vars_from_version(BattleObject *object) {
    VersionExtraVars result;
    BattleObject *battleObject = call_sub_810DCCE(object).r5;
    AIData *aiData = G(AIData, G(BattleObject, battleObject)->AIDataPtr);

    result.version = aiData->Version_16;
    result.table = battleAiVersionExtraVarTable_810D964;

    battleObject->ExtraWord60 = result.table[result.version];

    result.secondValue = result.table[result.version + 6];
    battleObject->ExtraWord64 = result.secondValue;

    return result;
}

/* battleInitObjectExtraVarsFromVersion(r5 = battle object) */
Next battleInitObjectExtraVarsFromVersion(void) {
    VersionExtraVars result = init_extra_vars_from_version(G(BattleObject, R5));
    R0 = result.secondValue;
    R1 = (u32)(uintptr_t)result.table;
    R2 = result.version + VERSION_TABLE_STRIDE;
    SET_FLAGS_ADD(result.version, VERSION_TABLE_STRIDE);
    RETURN_TO_CALLER();
}
