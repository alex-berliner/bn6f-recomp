/*
 * battle/enemies/dark_mech_ai.c
 * The AI of the virus DarkMech.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_dispatchStepByHitElement_8113840 ── */
u32 set_attack_step_from_boost_table(AIAttackVars *attack_vars);
u32 ai_update_attack_step(BattleObject *battle_obj, AIAttackVars *attack_vars);
u32 windup_timer_tick(AIData *aiData, AIAttackVars *attack, BattleObject *object, u32 last_value);
u32 ai_sweepTimer_tick(BattleObject *obj, AIAttackVars *attackVars, u32 previousResult);
HitTargetResult ai_attack_hit_target(BattleObject *actor, AIAttackVars *attackVars, u32 *targetHP);
CollisionPanelsResult advance_attack_aiAttack_stepGlideToStoredPanel_8113984(BattleObject *object,
                                                                             AIAttackVars *attackVars);
PanelListRegs battle_aiAttackStepUpdate_step(BattleObject *battleObject, AIAttackVars *attackVars,
                                             u32 previousCollisionAddress);
u32 aiAttack_stepSequence(BattleObject *actor, AIAttackVars *vars);
RemovePanelReserveResult move_to_target_panel_start_attack(AIData *ai, BattleObject *obj, AIAttackVars *attack);
ExitDelayOutcome count_down_then_exit_attack(BattleObject *object, u32 useAltExit, AIAttackVars *attackVars,
                                             u32 incomingExitData, u32 incomingAiData);

/* AttackStep values (byte offsets into the handler table) */
enum {
    BOOST_ATTACK_BOOST_TABLE = 0,
    BOOST_ATTACK_HIT_FRAME = 4,
    BOOST_ATTACK_WIND_UP = 8,
    BOOST_ATTACK_SWEEP = 0xC,
    BOOST_ATTACK_HIT_TARGET = 0x10,
    BOOST_ATTACK_GLIDE = 0x14,
    BOOST_ATTACK_UPDATE = 0x18,
    BOOST_ATTACK_SEQUENCE = 0x1C,
    BOOST_ATTACK_START_ATTACK = 0x20,
    BOOST_ATTACK_EXIT = 0x24
};

/* Runs the current step of an attack that the boost table steers. Returns what the step leaves, which some
 * callers hand on. */
static u32 dispatch_boost_attack_step(AIData *ai_data, BattleObject *object, AIAttackVars *vars) {
    u32 left_value = off_8113854[vars->AttackStep / sizeof(*off_8113854)];

    switch (vars->AttackStep) {
    case BOOST_ATTACK_BOOST_TABLE:
        left_value = set_attack_step_from_boost_table(vars);
        break;
    case BOOST_ATTACK_HIT_FRAME:
        left_value = ai_update_attack_step(object, vars);
        break;
    case BOOST_ATTACK_WIND_UP:
        left_value = windup_timer_tick(ai_data, vars, object, left_value);
        break;
    case BOOST_ATTACK_SWEEP:
        left_value = ai_sweepTimer_tick(object, vars, left_value);
        break;
    case BOOST_ATTACK_HIT_TARGET: {
        u32 target_hp = 0;
        left_value = ai_attack_hit_target(object, vars, &target_hp).timer_or_panel;
        break;
    }
    case BOOST_ATTACK_GLIDE:
        left_value = advance_attack_aiAttack_stepGlideToStoredPanel_8113984(object, vars).delta_y;
        break;
    case BOOST_ATTACK_UPDATE:
        left_value = battle_aiAttackStepUpdate_step(object, vars, 0).panel_row;
        break;
    case BOOST_ATTACK_SEQUENCE:
        left_value = aiAttack_stepSequence(object, vars);
        break;
    case BOOST_ATTACK_START_ATTACK:
        left_value = move_to_target_panel_start_attack(ai_data, object, vars).panel_flags_or_owner;
        break;
    case BOOST_ATTACK_EXIT:
        left_value = count_down_then_exit_attack(object, true, vars, left_value, 0).exitData;
        break;
    default: /* past the handler table */
        break;
    }
    return left_value;
}

/* aiAttack_dispatchStepByHitElement_8113840(r5 = battle object) -> r1 */
Next aiAttack_dispatchStepByHitElement_8113840(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = dispatch_boost_attack_step(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_setHitElementFromBoostTable ── */
/* Set the attack's attack step from a ROM table indexed by AttackBoost2, and
 * clear its step-initialized flag. Returns the table's address, which the original
 * leaves in r1 for the caller. */
u32 set_attack_step_from_boost_table(AIAttackVars *attack_vars) {
    u32 boost = attack_vars->AttackBoost2;
    /* the table holds one pointer per boost level, each to an element byte */
    u8 *element_ptr = off_8113894[boost];

    attack_vars->AttackStep = *element_ptr;
    attack_vars->StepInitialized = 0;
    return A_off_8113894;
}

/* ai_setHitElementFromBoostTable(r7 = AIAttackVars) -> r1 = element table */
Next ai_setHitElementFromBoostTable(void) {
    R1 = set_attack_step_from_boost_table(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepAnimWaitForHitFrame_811389E ── */
void set_battle_object_anim(BattleObject *obj, u8 anim);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    LINKED_ANIM_WINDUP = 7, /* linked object's animation while waiting for the hit frame */
    LINKED_ANIM_STRIKE = 8, /* linked object's animation once the hit frame is reached */
    FRAME_ATTR_HIT = 0x80   /* frame parameter bit that marks the hit frame */
};

/* Attack-state step for a battle object's AI.
 * If no attack is in progress, start the first attack animation and mark the attack as started.
 * Otherwise, wait for the hit frame, then switch to the second animation and record the attack step. */
u32 ai_update_attack_step(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    if (attack_vars->StepInitialized == 0) {
        battle_obj->CurAnim = 1; /* animation: first attack pose */
        set_battle_object_anim(battle_obj->ExtraObject68, LINKED_ANIM_WINDUP);
        attack_vars->StepInitialized = 1;
        return LINKED_ANIM_WINDUP;
    }

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)battle_obj);

    if ((frame.attr_flags & FRAME_ATTR_HIT) == 0) {
        return FRAME_ATTR_HIT;
    }

    battle_obj->CurAnim = CUR_ANIM_SETTLE;
    set_battle_object_anim(battle_obj->ExtraObject68, LINKED_ANIM_STRIKE);
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    attack_vars->StepInitialized = 0;
    return LINKED_ANIM_STRIKE;
}

Next aiAttack_stepAnimWaitForHitFrame_811389E(void) {
    u32 result = ai_update_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── ai_windupTimerTick ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void set_battle_object_anim(BattleObject *obj, u8 anim);
ai_spawn_regs spawn_effect_at_object_panel_ai_spawnEffectAtObjectPanel(AIData *aiData, BattleObject *object,
                                                                       AIAttackVars *callerSavedValue);
u32 spawn_advancing_attacker_ahead(AIData *aiData, BattleObject *object, AIAttackVars *attackVars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    WINDUP_COUNTER_TIME = 0x18,    /* counter time set when the wind-up ends */
    WINDUP_LINKED_OBJECT_ANIM = 9, /* animation given to the linked object */
    WINDUP_ATTACK_SOUND = 0xBA     /* sound effect played as the attack launches */
};

/* Count down the wind-up timer. When it reaches zero, play the launch animation and sound, spawn the effect and the
 * advancing attacker, and start the next attack step. Returns the value the attacker's spawn leaves, or LAST_VALUE. */
u32 windup_timer_tick(AIData *aiData, AIAttackVars *attack, BattleObject *object, u32 last_value) {
    if (--attack->StepTimer != 0) {
        return last_value;
    }
    set_counter_time(WINDUP_COUNTER_TIME, object, 0);
    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    set_battle_object_anim(object->ExtraObject68, WINDUP_LINKED_OBJECT_ANIM);
    spawn_effect_at_object_panel_ai_spawnEffectAtObjectPanel(aiData, object, attack);
    last_value = spawn_advancing_attacker_ahead(aiData, object, attack);
    play_sound_effect(WINDUP_ATTACK_SOUND, 0);

    attack->StepTimer = attack->AttackDuration;
    attack->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    return last_value;
}

/* ai_windupTimerTick(r4, r5, r7) -> r1 */
Next ai_windupTimerTick(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R1 = windup_timer_tick(G(AIData, R4), G(AIAttackVars, R7), G(BattleObject, R5), R1);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_sweepTimerTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_battle_object_anim(BattleObject *obj, u8 anim);
/* generated wrapper: sub_80C00C2 calls its typed function set_battle_object_anim directly (C values, no guest registers) */
static inline void call_sub_80C00C2_ai_sweepTimerTick(BattleObject *obj, u32 anim) {
    set_battle_object_anim(obj, (u8)anim);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline u32 call_object_clearFlag_ai_sweepTimerTick(u32 clear_mask, BattleObject *object) {
    return clear_object_flags(clear_mask, object).collision_data;
}

enum { SWEEP_REQUEST_ANIM = 6, SWEEP_FLAG_TO_CLEAR = 0x40, SWEEP_HIT_AND_ATTACK_STEPS = 0x24 };

/* On timer expiry, stop the current animation and request the sweep. */
u32 ai_sweepTimer_tick(BattleObject *obj, AIAttackVars *attackVars, u32 previousResult) {
    if (--attackVars->StepTimer != 0) {
        return previousResult;
    }

    obj->CurAnim = 0;
    call_sub_80C00C2_ai_sweepTimerTick(obj->ExtraObject68, SWEEP_REQUEST_ANIM);

    attackVars->StepTimer = 1;
    u32 collisionData = call_object_clearFlag_ai_sweepTimerTick(SWEEP_FLAG_TO_CLEAR, obj);

    attackVars->StepAndInitFlag = SWEEP_HIT_AND_ATTACK_STEPS;
    attackVars->StepInitialized = 0;
    return collisionData;
}

/* ai_sweepTimerTick: r5 = battle object, r7 = attack vars, r1 passed through. */
Next ai_sweepTimerTick(void) {
    R1 = ai_sweepTimer_tick(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackHitTarget ── */
FrontOrBackResult check_target_panel_front_or_back(BattleObject *attacker, AIAttackVars *aiVars, u32 *targetHP);
void set_battle_object_anim(BattleObject *obj, u8 anim);
TowardPanelResult velocity_toward_target_panel(BattleObject *obj);
void spawn_hit_effect_on_target_panel(BattleObject *target, BattleObject *attacker, u32 *timer_out,
                                      u32 *timer_source_out, u32 *height_out);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    AI_ATTACK_STEP_MISSED = 0x20, /* attack step when there is no valid target panel */
    HIT_LINKED_OBJECT_ANIM = 10,  /* animation given to the actor's linked object on a hit */
    HIT_SOUND_EFFECT = 0xBD
};

/* Runs when an attack reaches its target. A valid target makes the actor
 * play its hit animation and start the hit effect. Otherwise the attack is
 * recorded as a miss. targetHP is shared with the target check and the hit
 * effect, and what they leave in it is part of the result. */
HitTargetResult ai_attack_hit_target(BattleObject *actor, AIAttackVars *attackVars, u32 *targetHP) {
    FrontOrBackResult check = check_target_panel_front_or_back(actor, attackVars, targetHP);

    if (check.flagsValue == 0) {
        /* No valid target: record a miss. */
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_MISSED;
        attackVars->StepInitialized = 0;
        return (HitTargetResult){check.panel_y_or_flip, *targetHP};
    }

    /* Hit: store the target panel, then switch to the hit animation. */
    actor->ExtraByte6c = check.panel_x_if_hit;
    actor->ExtraByte6d = check.panel_y_or_flip;
    actor->CurAnim = CUR_ANIM_DESPAWN;
    set_battle_object_anim(actor->ExtraObject68, HIT_LINKED_OBJECT_ANIM);
    actor->ExtraByte6e = 0;
    actor->ExtraByte6f = 0;

    /* Aim the actor at the target panel. */
    TowardPanelResult glide = velocity_toward_target_panel(actor);
    u32 effectTimer = glide.duration_or_remainder;
    u32 effectTimerSource = glide.duration_offset_or_divisor;
    *targetHP = glide.target_row_or_speed;

    /* Spawn the hit effect on the target object. */
    spawn_hit_effect_on_target_panel(attackVars->TargetObjectPtr, actor, &effectTimer, &effectTimerSource, targetHP);

    play_sound_effect(HIT_SOUND_EFFECT, effectTimerSource);

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_COUNTDOWN;
    attackVars->StepInitialized = 0;
    return (HitTargetResult){effectTimer, *targetHP};
}

/* r4 and r5 are put back as the original's pop does; r10 is never written. */
Next ai_attackHitTarget(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    HitTargetResult res = ai_attack_hit_target(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = res.timer_or_panel;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepGlideToStoredPanel_8113984 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
BattleObject *spawn_flip_illusion_at_object(BattleObject *object);
void set_object_field_60_battleObject_setField60IfNonNull_80C0136(Rec_set_object_field_60_object *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ObjectPanelUpdate update_object_panels(BattleObject *obj);

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_8113984(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

void refresh_sprite_and_arm(BattleObject *object);
/* generated wrapper: battleObject_refreshSpriteAndArm_800F2C6 calls its typed function refresh_sprite_and_arm directly (C values, no guest registers) */
static inline BattleObject *call_battleObject_refreshSpriteAndArm_800F2C6_sub_8113984(BattleObject *object) {
    refresh_sprite_and_arm(object);
    return object;
}

enum {
    FRAME_EVENT_BIT = 0x80,      /* sprite frame attribute: the frame counts toward the launch wait */
    WAIT_FRAMES_REQUIRED = 0x14, /* frames counted before the glide starts */
    FLIP_ILLUSION_MASK = 0x02,   /* spawn a flip illusion when this bit of the frames left is set */
    LANDED_COLLISION_REGION = 1, /* collision region set on arrival */
    STEP_AFTER_LANDING = 0x18    /* attack step that follows the glide */
};

/* One frame of the attack: wait, glide toward the stored panel, then land on it.
 * Returns the result of the final collision panel update. */
CollisionPanelsResult advance_attack_aiAttack_stepGlideToStoredPanel_8113984(BattleObject *object,
                                                                             AIAttackVars *attackVars) {
    bool launched = true;

    if (attackVars->StepInitialized == 0) {
        /* Launch wait: count frames whose sprite frame has the event bit set. */
        launched = false;
        if (read_sprite_frame_params((ObjectHeader *)object).attr_flags & FRAME_EVENT_BIT) {
            if (++object->ExtraByte6f == WAIT_FRAMES_REQUIRED) {
                attackVars->StepInitialized = 1;
                launched = true;
            }
        }
    }

    if (launched) {
        u32 framesLeft = object->ExtraByte6e - 1;
        object->ExtraByte6e = framesLeft;

        if (framesLeft != 0) {
            /* In flight: move by velocity, flicker an illusion on some frames. */
            object->XCoord += object->XVelocity;
            object->YCoord += object->YVelocity;

            if (framesLeft & FLIP_ILLUSION_MASK) {
                object = spawn_flip_illusion_at_object(object);
                set_object_field_60_battleObject_setField60IfNonNull_80C0136(
                    (Rec_set_object_field_60_object *)object->ExtraBytes68);
            }
            clear_collision_region_object_clearCollisionRegion(object);
        } else {
            /* Landed: snap to the target panel and set up the collision. */
            u8 panelX = object->ExtraByte6c;
            u8 panelY = object->ExtraByte6d;

            attackVars->TargetPanelX = panelX;
            object->PanelX = panelX;
            attackVars->TargetPanelY = panelY;
            object->PanelY = panelY;

            call_object_setCoordinatesFromPanels_sub_8113984(object);
            update_collision_panels_object_updateCollisionPanels(object);

            object->DirectionFlip = object->ExtraByte67;
            object = call_battleObject_refreshSpriteAndArm_800F2C6_sub_8113984(object);

            object->ExtraByte6e = 0;
            set_collision_region_object_setCollisionRegion(object, LANDED_COLLISION_REGION);
            attackVars->StepAndInitFlag = STEP_AFTER_LANDING;
            attackVars->StepInitialized = 0;
        }
    }

    /* Every path ends by resyncing panels and collision. */
    update_object_panels(object);
    return update_collision_panels_object_updateCollisionPanels(object);
}

Next aiAttack_stepGlideToStoredPanel_8113984(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    CollisionPanelsResult result =
        advance_attack_aiAttack_stepGlideToStoredPanel_8113984(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.delta_y;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStepUpdate ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void set_battle_object_anim(BattleObject *obj, u8 anim);
FrontDirection front_direction_of(BattleObject *obj);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

/* battle_aiAttackStepUpdate (0x08113A1C): advance one AI attack step. */

enum {
    AI_STEP_TIMER_MASK = 4,        /* the panel is highlighted while this timer bit is clear */
    AI_STEP_COUNTER_FRAMES = 0x10, /* counter time set when the step timer expires */
    LINKED_OBJECT_ATTACK_ANIM_battle_aiAttackStepUpdate = 0xB,
    HIGHLIGHT_OFFSET_LIST_battle_aiAttackStepUpdate = 1, /* which panel pattern to highlight */
    NO_COLLISION_ADDRESS_battle_aiAttackStepUpdate = 0   /* comes back when no counter time was written */
};

/* Returns the two values the step leaves for its caller: the first and last members.
 * The middle member is not used. On a tick that does nothing else, the last one is
 * the incoming collision address, unchanged. */
PanelListRegs battle_aiAttackStepUpdate_step(BattleObject *battleObject, AIAttackVars *attackVars,
                                             u32 previousCollisionAddress) {
    /* Mark the attack element as active the first time through. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = 1;
    }

    /* Count the step timer down by one. */
    u16 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;

    if (stepTimer == 0) {
        /* Step finished: set the counter time, switch animation, start the next phase. */
        CounterResult counter =
            set_counter_time(AI_STEP_COUNTER_FRAMES, battleObject, NO_COLLISION_ADDRESS_battle_aiAttackStepUpdate);
        u32 collisionAddress = counter.collision_address;
        /* Nothing written: the incoming address stays. */
        if (collisionAddress == NO_COLLISION_ADDRESS_battle_aiAttackStepUpdate) {
            collisionAddress = previousCollisionAddress;
        }
        battleObject->CurAnim = CUR_ANIM_ATTACK_START;

        set_battle_object_anim(battleObject->ExtraObject68, LINKED_OBJECT_ATTACK_ANIM_battle_aiAttackStepUpdate);

        attackVars->StepTimer = attackVars->AttackDuration;
        battleObject->ExtraByte6e = 0;
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_PANEL_MOVE;
        attackVars->StepInitialized = 0;

        return (PanelListRegs){0, 0, collisionAddress};
    }

    /* The panel is highlighted only while the timer bit is clear; other ticks return early. */
    if ((stepTimer & AI_STEP_TIMER_MASK) != 0) {
        return (PanelListRegs){AI_STEP_TIMER_MASK, 0, previousCollisionAddress};
    }

    /* Highlight the panel in front of the object. */
    FrontDirection front = front_direction_of(battleObject);
    return highlight_panels_in_list(front.facing_multiplier + battleObject->PanelX, battleObject->PanelY,
                                    HIGHLIGHT_OFFSET_LIST_battle_aiAttackStepUpdate,
                                    battleObject->Alliance ^ battleObject->DirectionFlip);
}

/* battle_aiAttackStepUpdate: r5 = battle object, r7 = attack vars. r5 is restored, as the original's
 * pop does. */
Next battle_aiAttackStepUpdate(void) {
    u32 object = R5;
    PanelListRegs left = battle_aiAttackStepUpdate_step(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R1 = left.panel_row;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_aiAttackSequence ── */
void spawn_front_collision_region_aiAttack_spawnFrontPanelCollisionRegion_8113BEC(BattleObject *object,
                                                                                  AIAttackVars *attack);
void spawn_front_panel_effect(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* object_aiAttackSequence: 08113A76-08113AB8 THUMB, bn6f asm32.s:12325
 *
 * Charges the object's attack: each tick of the object's charge counter
 * increments it, and on the third tick the front-panel effect and charge
 * sound fire once and the attack element is armed. Then, on every call whose
 * current sprite frame is flagged, the attack's step timer runs down; when it
 * reaches zero the attack moves on and disarms.
 * Returns the frame mask. */

enum { CHARGE_TRIGGER_TICKS = 3, CHARGE_SOUND = 0xB0, FRAME_ACTIVE_FLAG = 0x80, TIMER_DONE_STEP = 0x20 };

u32 aiAttack_stepSequence(BattleObject *actor, AIAttackVars *vars) {
    /* Not armed yet: count charge ticks, fire the charge once on the trigger tick */
    if (vars->StepInitialized == 0) {
        if (++actor->ExtraByte6e == CHARGE_TRIGGER_TICKS) {
            spawn_front_collision_region_aiAttack_spawnFrontPanelCollisionRegion_8113BEC(actor, vars);
            spawn_front_panel_effect(actor);
            /* the second argument only feeds the returned flags, unused here */
            play_sound_effect(CHARGE_SOUND, 0);
            vars->StepInitialized = 1;
        }
    }

    /* Only count the attack's timer on frames the sprite flags as active */
    if ((read_sprite_frame_params((ObjectHeader *)actor).attr_flags & FRAME_ACTIVE_FLAG) != 0) {
        /* Timer ran out: move the attack on and disarm it */
        if (--vars->StepTimer == 0) {
            vars->StepAndInitFlag = TIMER_DONE_STEP;
            vars->StepInitialized = 0;
        }
    }

    return FRAME_ACTIVE_FLAG;
}

/* object_aiAttackSequence(r5 = object, r7 = attack vars) -> r1 */
Next object_aiAttackSequence(void) {
    /* The callees can change r4..r7 while they run; the original pops them
     * back to their entry values on return, so restore them here. */
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R1 = aiAttack_stepSequence(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_moveToTargetPanelStartAttack ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
void set_battle_object_anim(BattleObject *obj, u8 anim);
void spawn_arrival_effect_at_panel(u32 panel_col, u32 panel_row, BattleObject *object);

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_moveToTargetPanelStartAttack(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void spawn_object_effect_sub_81141BC(BattleObject *object, u32 column, u32 row);
void refresh_sprite_and_arm(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

enum {
    ATTACK_START_CLEARED_FLAG = 0x40, /* object flag bit dropped when the attack starts */
    LINKED_OBJECT_ATTACK_ANIM = 6,    /* animation given to the linked object */
    ARMED_ATTACK_STEP = 0x24,         /* value stored in the attack vars to arm the attack */
};

/* Teleport the enemy onto its saved target panel and start the attack.
 * Returns what releasing the panel reservation returned. */
RemovePanelReserveResult move_to_target_panel_start_attack(AIData *ai, BattleObject *obj, AIAttackVars *attack) {
    /* Reset extra vars and the object's flags, then load the attack timing */
    obj->ExtraWord60 = 0;
    clear_object_flags(ATTACK_START_CLEARED_FLAG, obj);

    u8 duration = byte_8113D84[ai->Version_16];
    attack->AttackDuration = duration;
    attack->StepTimer = duration;
    obj->CurAnim = 0;

    set_battle_object_anim(obj->ExtraObject68, LINKED_OBJECT_ATTACK_ANIM);

    /* Show the arrival effect at the current panel */
    spawn_arrival_effect_at_panel(obj->PanelX, obj->PanelY, obj);

    /* Move the object onto its target panel and record it in the attack vars */
    u8 target_x = obj->ExtraByte64;
    attack->TargetPanelX = target_x;
    obj->PanelX = target_x;
    u8 target_y = obj->ExtraByte65;
    attack->TargetPanelY = target_y;
    obj->PanelY = target_y;

    call_object_setCoordinatesFromPanels_ai_moveToTargetPanelStartAttack(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    spawn_object_effect_sub_81141BC(obj, obj->ExtraByte64, obj->ExtraByte65);

    obj->DirectionFlip = 0;
    refresh_sprite_and_arm(obj);

    /* Release the panel reservation and arm the attack */
    RemovePanelReserveResult release = remove_panel_reserve(obj->ExtraByte64, obj->ExtraByte65, (uintptr_t)obj);
    attack->StepAndInitFlag = ARMED_ATTACK_STEP;
    return release;
}

/* ai_moveToTargetPanelStartAttack(r4 = AI data, r5 = object, r7 = attack vars)
 * r1 comes from the panel release; r3 is left as the callees leave it. */
Next ai_moveToTargetPanelStartAttack(void) {
    u32 ai_data = R4;
    u32 object = R5;
    u32 saved_r6 = R6;
    R1 =
        move_to_target_panel_start_attack(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7)).panel_flags_or_owner;
    R4 = ai_data;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_checkTargetPanelFrontOrBack_8113B20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
typedef struct {
    u32 facing_multiplier;
    u32 direction_flip;
} call_object_getFrontDirection_result_aiAttack_checkTargetPanelFrontOrBack_8113B20;
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline call_object_getFrontDirection_result_aiAttack_checkTargetPanelFrontOrBack_8113B20
call_object_getFrontDirection_aiAttack_checkTargetPanelFrontOrBack_8113B20(BattleObject *obj) {
    FrontDirection result = front_direction_of(obj);
    return (call_object_getFrontDirection_result_aiAttack_checkTargetPanelFrontOrBack_8113B20){result.facing_multiplier,
                                                                                               result.direction_flip};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
FrontFlagResult update_target_in_front_flag(u32 referenceX, u32 previousTargetHP, BattleObject *obj,
                                            AIAttackVars *aiVars);

enum {
    PANEL_REQUIRED_FLAG = 0x10,      /* must be set for a panel to qualify */
    PANEL_BLOCKING_FLAGS = 0xF800000 /* any of these disqualifies a panel */
};

/* A panel qualifies if the required flag is set and no blocking flag is. */
static bool panel_is_usable(u32 panelFlags) {
    return (panelFlags & PANEL_REQUIRED_FLAG) != 0 && (panelFlags & PANEL_BLOCKING_FLAGS) == 0;
}

/* Check whether there is a usable panel one step behind the AI's target, or else one step
 * in front of it (relative to the attacker's facing). If so, update the "target in front"
 * flag with that panel's column. The result holds, in order: the chosen column (0 if none),
 * the second value left for the caller, the target HP value, and the value that sets N/Z.
 * The target HP value is kept up to date in place: the panel lookups may change it, and
 * the flag update replaces it. */
FrontOrBackResult check_target_panel_front_or_back(BattleObject *attacker, AIAttackVars *aiVars, u32 *targetHP) {
    call_object_getFrontDirection_result_aiAttack_checkTargetPanelFrontOrBack_8113B20 front =
        call_object_getFrontDirection_aiAttack_checkTargetPanelFrontOrBack_8113B20(attacker);
    u32 step = -front.facing_multiplier;

    BattleObject *target = aiVars->TargetObjectPtr;
    if (target == NULL || target->HP == 0) {
        return (FrontOrBackResult){0, front.direction_flip, *targetHP, 0};
    }

    u32 targetX = target->PanelX;
    u32 targetY = target->PanelY;

    /* Panel one step behind the target */
    u32 panelX = targetX + step;
    if (!panel_is_usable(find_panel_parameters(panelX, targetY).flags)) {
        /* Panel one step in front of the target */
        panelX = targetX - step;
        if (!panel_is_usable(find_panel_parameters(panelX, targetY).flags)) {
            return (FrontOrBackResult){0, targetY, *targetHP, 0};
        }
    }

    FrontFlagResult flagResult = update_target_in_front_flag(panelX, *targetHP, attacker, aiVars);
    *targetHP = flagResult.targetHP;
    return (FrontOrBackResult){panelX, targetY, flagResult.targetHP, flagResult.updated};
}

/* r5 = attacker object, r7 = AI attack vars -> r0, r1, r3 (updated in place), flags */
Next aiAttack_checkTargetPanelFrontOrBack_8113B20(void) {
    FrontOrBackResult res = check_target_panel_front_or_back(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R0 = res.panel_x_if_hit;
    R1 = res.panel_y_or_flip;
    SET_FLAGS_NZ(res.flagsValue);
    RETURN_TO_CALLER();
}

/* ── ai_updateTargetInFrontFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_updateTargetInFrontFlag(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Leave the front flag untouched when the AI has no living target. */
FrontFlagResult update_target_in_front_flag(u32 referenceX, u32 previousTargetHP, BattleObject *obj,
                                            AIAttackVars *aiVars) {
    FrontFlagResult result = {previousTargetHP, false};
    BattleObject *target = aiVars->TargetObjectPtr;
    if (target == NULL) {
        return result;
    }

    result.targetHP = target->HP;
    if (result.targetHP == 0) {
        return result;
    }

    /* Measure the panel difference along the object's facing direction. */
    u32 relativeX = referenceX - target->PanelX;
    u32 facing = call_object_getFrontDirection_ai_updateTargetInFrontFlag(obj);
    s32 distance = relativeX * facing;
    obj->ExtraByte67 = distance > 0;
    result.updated = true;
    return result;
}

Next ai_updateTargetInFrontFlag(void) {
    FrontFlagResult result = update_target_in_front_flag(R0, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    SET_FLAGS_NZ(result.updated);
    RETURN_TO_CALLER();
}

/* ── battle_spawnAdvancingAttackerAhead_8113BAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_8113BAC;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_8113BAC call_object_getCoordinatesForPanels_sub_8113BAC(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_8113BAC){result.x, result.y};
}

u32 spawn_advancing_attacker(u32 x, u32 y, u32 z, u32 row_magnitude, u32 params, u32 spawner, u32 damage);

#define ADVANCING_ATTACKER_PARAM 0x1C0000

/* Spawn an advancing attacker in the panel in front of the object, using the
 * damage and target stored in the AI attack vars. Returns the spawn call's result. */
u32 spawn_advancing_attacker_ahead(AIData *aiData, BattleObject *object, AIAttackVars *attackVars) {
    /* Damage in the low half, extra damage in the high half */
    u32 damage = attackVars->Damage | (attackVars->ExtraDamage << 16);

    /* Pack AI version, alliance and direction flip into one word */
    u32 packed = aiData->Version_16 | (object->Alliance << 8) | (object->DirectionFlip << 16);

    /* Panel directly in front of the object */
    u32 frontDir = front_direction_of(object).facing_multiplier;
    u32 panelX = frontDir + object->PanelX;
    u32 panelY = object->PanelY;
    call_object_getCoordinatesForPanels_result_sub_8113BAC pos =
        call_object_getCoordinatesForPanels_sub_8113BAC(panelX, panelY);

    u32 initFlag = attackVars->HitElementFlags;
    u32 target = (uintptr_t)attackVars->TargetObjectPtr;

    return spawn_advancing_attacker(pos.x, pos.y, ADVANCING_ATTACKER_PARAM, initFlag, packed, target, damage);
}

Next battle_spawnAdvancingAttackerAhead_8113BAC(void) {
    u32 savedR4 = R4, savedR5 = R5;
    R1 = spawn_advancing_attacker_ahead(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4, R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnFrontPanelCollisionRegion_8113BEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_8113BEC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

typedef struct {
    u32 r2, r3;
} call_object_spawnCollisionRegion_result_sub_8113BEC;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_sub_8113BEC call_object_spawnCollisionRegion_sub_8113BEC(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_sub_8113BEC){region.panel_y, region.element};
}

/* Spawn the attack's collision region in front of the object.
 * The packed damage word holds Damage in the low half and ExtraDamage in the high half. */
#define COLLISION_REGION_PARAM 0x0707FF01u /* constant from the original's literal pool */
#define COLLISION_REGION_KIND  3u

void spawn_front_collision_region_aiAttack_spawnFrontPanelCollisionRegion_8113BEC(BattleObject *object,
                                                                                  AIAttackVars *attack) {
    /* Read the attack's damage first, before the calls that may change memory. */
    u32 damage = attack->Damage;
    u32 extra_damage = attack->ExtraDamage;
    u32 packed_damage = damage | (extra_damage << 16);

    /* The region is placed at the object's panel, offset by its front direction. */
    u32 front = call_object_getFrontDirection_sub_8113BEC(object);
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 init_flag = attack->HitElementFlags;

    call_object_spawnCollisionRegion_sub_8113BEC(front + panel_x, panel_y, init_flag, 0, COLLISION_REGION_PARAM, object,
                                                 packed_damage, COLLISION_REGION_KIND);
}

Next aiAttack_spawnFrontPanelCollisionRegion_8113BEC(void) {
    /* The original pushes and pops r4, r6 and r7, so they must come back unchanged. */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    AIAttackVars *saved_r7 = G(AIAttackVars, R7);

    spawn_front_collision_region_aiAttack_spawnFrontPanelCollisionRegion_8113BEC(G(BattleObject, R5),
                                                                                 G(AIAttackVars, R7));

    R4 = saved_r4;
    R6 = saved_r6;
    R7 = (u32)(uintptr_t)saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnFrontPanelEffect_8113C18 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

#define FRONT_PANEL_EFFECT_TYPE 0x16

/* Spawn the hit effect one panel ahead, facing the same way as the attacker. */
void spawn_front_panel_effect(BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 direction_flip = object->DirectionFlip;
    u32 facing_flags = (alliance ^ direction_flip) << 8;

    u32 direction = front_direction_of(object).facing_multiplier;
    u32 panel_x = object->PanelX + direction;
    u32 panel_y = object->PanelY;

    PanelPos_object_getCoordinatesForPanels screen = panel_to_screen_coords(panel_x, panel_y);

    spawn_effect_object_0(screen.x, screen.y, 0, FRONT_PANEL_EFFECT_TYPE | facing_flags);
}

Next aiAttack_spawnFrontPanelEffect_8113C18(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    spawn_front_panel_effect(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_spawnEffectAtObjectPanel ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void link_to_parent_object(BattleObject *object_addr, BattleObject *parent);

/* Effect flags for the spawn call: 0x55 in the low byte, then
 * (alliance ^ direction flip) in bits 8-15, and (version + bias) in bits 16-23. */
enum { EFFECT_SPAWN_BASE_FLAGS = 0x55, EFFECT_FLAG_VERSION_BIAS = 0x10 };

/* Spawns an effect at the object's current panel and, if the spawn succeeded,
 * links the effect to the object. Returns the three arguments unchanged, as the
 * caller expects them back. */
ai_spawn_regs spawn_effect_at_object_panel_ai_spawnEffectAtObjectPanel(AIData *aiData, BattleObject *object,
                                                                       AIAttackVars *callerSavedValue) {
    u32 versionBits = (aiData->Version_16 + EFFECT_FLAG_VERSION_BIAS) << 16;
    u32 sideBits = (object->Alliance ^ object->DirectionFlip) << 8;
    u32 effectFlags = EFFECT_SPAWN_BASE_FLAGS | sideBits | versionBits;

    /* Convert the object's panel position to screen coordinates. */
    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(object->PanelX, object->PanelY);

    /* Spawn the effect at those coordinates, with a zero third coordinate. */
    BattleObject *effect = spawn_effect_object_0(coords.x, coords.y, 0, effectFlags);

    if (effect != NULL) {
        link_to_parent_object(effect, object);
    }

    ai_spawn_regs regs = {aiData, object, callerSavedValue};
    return regs;
}

/* ai_spawnEffectAtObjectPanel: takes the AI data and the battle object,
 * and returns the same three values unchanged. */
Next ai_spawnEffectAtObjectPanel(void) {
    ai_spawn_regs out = spawn_effect_at_object_panel_ai_spawnEffectAtObjectPanel(G(AIData, R4), G(BattleObject, R5),
                                                                                 G(AIAttackVars, R7));
    R4 = (u32)out.aiData;
    R5 = (u32)out.object;
    R7 = (u32)(uintptr_t)out.callerSavedValue;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnPanelHitEffect_8113C84 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_HIT_EFFECT_HEIGHT_aiAttack_spawnPanelHitEffect_8113C84 = 0x110000, /* Z position of the spawned effect */
    PANEL_HIT_EFFECT_PARAMS = 0x20056,    /* effect parameters, OR'd with the side bit */
    PANEL_HIT_TIMER_SOURCE_OFFSET = 0x6E, /* offset of the attacker byte the timer comes from */
    PANEL_HIT_TIMER_BONUS = 0x20          /* added to that byte to get the effect's timer */
};

/* Spawns the panel-hit effect at the panel the target stands on, and gives it
 * a timer based on the attacker's timer byte. Does nothing if there is no
 * target or the target has no HP.
 * The three out values are written only on the paths that produce them:
 * otherwise they keep what they already hold (after a failed spawn, what the
 * spawn left there). */
void spawn_hit_effect_on_target_panel(BattleObject *target, BattleObject *attacker, u32 *timer_out,
                                      u32 *timer_source_out, u32 *height_out) {
    u32 side_bits;
    u32 timer;
    PanelPos_object_getCoordinatesForPanels coords;
    SpawnedBattleObject spawn;
    BattleObject *effect;

    if (target == NULL) {
        return;
    }

    if (target->HP == 0) {
        *timer_out = 0; /* the zero HP that was read is handed back */
        return;
    }

    /* Side bit: alliance XOR direction flip, moved up to bit 8. */
    side_bits = (attacker->Alliance ^ attacker->DirectionFlip) << 8;

    /* Convert the target's panel position to screen coordinates. */
    coords = panel_to_screen_coords(target->PanelX, target->PanelY);

    spawn =
        spawn_effect_object_0_report(coords.x, coords.y, PANEL_HIT_EFFECT_HEIGHT_aiAttack_spawnPanelHitEffect_8113C84,
                                     PANEL_HIT_EFFECT_PARAMS | side_bits);
    effect = spawn.object;
    *timer_out = spawn.list_head_or_slot_map;
    *timer_source_out = spawn.neighbor_or_slot_mask;
    *height_out = spawn.z_or_pool_end;
    if (effect == NULL) {
        return;
    }

    /* Give the new effect a timer derived from the attacker's byte. */
    timer = attacker->ExtraByte6e + PANEL_HIT_TIMER_BONUS;
    effect->Timer = timer;

    *timer_out = timer;
    *timer_source_out = PANEL_HIT_TIMER_SOURCE_OFFSET;
}

/* aiAttack_spawnPanelHitEffect_8113C84: r0 = target object, r5 = attacker object.
 * Outputs r1, r2 and r3; r7 is left alone. */
Next aiAttack_spawnPanelHitEffect_8113C84(void) {
    u32 saved_r4 = R4, saved_r5 = R5; /* the original pops both back */
    spawn_hit_effect_on_target_panel(G(BattleObject, R0), G(BattleObject, saved_r5), &R1, &R2, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_setVelocityTowardTargetPanel ── */
#define TOWARD_PANEL_SPEED_X 0x140000
#define TOWARD_PANEL_SPEED_Y 0x0C0000
#define TOWARD_PANEL_DIAG_Y  0x180000

enum {
    OBJ_TARGET_PANEL_X_OFS = 0x6C,
    OBJ_TARGET_PANEL_Y_OFS = 0x6D,
    OBJ_TRAVEL_LENGTH_OFS = 0x6E,
    TRAVEL_FRAMES_PER_PANEL = 2,
};

TowardPanelResult velocity_toward_target_panel(BattleObject *obj) {
    TowardPanelResult result;
    /* The target coordinates and duration have no named BattleObject members. */
    u8 *object_bytes = (u8 *)obj;
    s32 target_x = object_bytes[OBJ_TARGET_PANEL_X_OFS];
    s32 target_y = object_bytes[OBJ_TARGET_PANEL_Y_OFS];
    s32 dx = target_x - obj->PanelX;
    s32 dy = target_y - obj->PanelY;
    s32 duration;

    obj->XVelocity = 0;
    obj->YVelocity = 0;

    if (dx != 0) {
        /* Horizontal travel determines the duration of the move. */
        s32 speed_x = TOWARD_PANEL_SPEED_X;
        if (dx < 0) {
            dx = -dx;
            speed_x = -speed_x;
        }

        obj->XVelocity = speed_x;
        duration = dx * TRAVEL_FRAMES_PER_PANEL;
        object_bytes[OBJ_TRAVEL_LENGTH_OFS] = duration;

        if (dy == 0) {
            result.duration_or_remainder = 0;
            result.duration_offset_or_divisor = OBJ_TRAVEL_LENGTH_OFS;
            result.target_row_or_speed = target_y;
        } else {
            /* Scale vertical speed so both axes reach the target together. */
            s32 distance_y = dy * TOWARD_PANEL_DIAG_Y;
            s32 speed_y = distance_y / duration;
            s32 remainder = distance_y % duration;

            obj->YVelocity = speed_y;
            result.duration_or_remainder = remainder;
            result.duration_offset_or_divisor = duration;
            result.target_row_or_speed = speed_y < 0 ? -speed_y : speed_y;
        }
    } else if (dy == 0) {
        /* Already on the target panel. */
        object_bytes[OBJ_TRAVEL_LENGTH_OFS] = 1;
        result.duration_or_remainder = OBJ_TRAVEL_LENGTH_OFS;
        result.duration_offset_or_divisor = target_x;
        result.target_row_or_speed = target_y;
    } else {
        /* Move straight up or down at a fixed speed. */
        s32 speed_y = TOWARD_PANEL_SPEED_Y;
        if (dy < 0) {
            dy = -dy;
            speed_y = -speed_y;
        }

        obj->YVelocity = speed_y;
        duration = dy * TRAVEL_FRAMES_PER_PANEL;
        object_bytes[OBJ_TRAVEL_LENGTH_OFS] = duration;
        result.duration_or_remainder = duration;
        result.duration_offset_or_divisor = OBJ_TRAVEL_LENGTH_OFS;
        result.target_row_or_speed = target_y;
    }

    return result;
}

Next battle_setVelocityTowardTargetPanel(void) {
    TowardPanelResult result = velocity_toward_target_panel(G(BattleObject, R5));
    R1 = result.duration_or_remainder;
    R2 = result.duration_offset_or_divisor;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchScriptHandler ── */

/* the handlers of off_8113DEC (typed functions, called directly) */
u32 pick_target_via_opposite_alliance(BattleObject *battleObj, AIData *aiData, AIState *aiState,
                                      AIAttackVars *attackVars);
u32 init_targeted_attack(AIData *aiData, BattleObject *object, AIState *aiState, AIAttackVars *attackVars);
void ai_setup_melee_attack(AIData *ai_data, BattleObject *battle_object, AIState *ai_state, AIAttackVars *attack_vars,
                           u32 *blocking_mask);
void init_attack_vars_ai_initAttackVars(BattleObject *battleObj, AIAttackVars *attackVars, AIData *aiData,
                                        AIState *aiState);

/* Selectors of off_8113DEC (a byte offset; the ROM words, in order: 0x08113dfd, 0x08113e55, 0x08113ead, 0x08113f11). */
enum {
    RUN_AI_PICK_TARGET_VIA_OPPOSITE_ALLIANCE = 0,
    RUN_AI_INIT_TARGETED_ATTACK = 4,
    RUN_AI_SETUP_MELEE_ATTACK = 8,
    RUN_AI_INIT_ATTACK_VARS = 12,
};

/* Run the AI attack script step selected by the AI state:
 *   ai_pickTargetViaOppositeAlliance, ai_initTargetedAttack,
 *   ai_setupMeleeAttack or ai_initAttackVars.
 * ScriptId is already a byte offset into the table (0, 4, 8, 12). */
static void dispatch_ai_script_ai_dispatchScriptHandler(AIState *aiState, BattleObject *object, AIData *ai_data,
                                                        AIAttackVars *attack_vars, u32 *last_value) {
    u32 scriptId = aiState->ScriptId;

    *last_value =
        off_8113DEC[scriptId / sizeof(*off_8113DEC)]; /* the original enters the handler with this in the register */
    switch (scriptId) {
    case RUN_AI_PICK_TARGET_VIA_OPPOSITE_ALLIANCE:
        *last_value = pick_target_via_opposite_alliance(object, ai_data, aiState, attack_vars);
        break;
    case RUN_AI_INIT_TARGETED_ATTACK:
        *last_value = init_targeted_attack(ai_data, object, aiState, attack_vars);
        break;
    case RUN_AI_SETUP_MELEE_ATTACK:
        ai_setup_melee_attack(ai_data, object, aiState, attack_vars, last_value);
        break;
    case RUN_AI_INIT_ATTACK_VARS:
        init_attack_vars_ai_initAttackVars(object, attack_vars, ai_data, aiState);
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf706b5f0) */
        break;
    }
}

/* ai_dispatchScriptHandler(r6 = AI state); the outputs are whatever the handler leaves.
 * r4 and r6 are kept across the handler, as the original's push/pop does. */
Next ai_dispatchScriptHandler(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    dispatch_ai_script_ai_dispatchScriptHandler(G(AIState, R6), G(BattleObject, R5), G(AIData, R4), G(AIAttackVars, R7),
                                                &R1);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_pickTargetViaOppositeAlliance ── */
/* ai_pickTargetViaOppositeAlliance: 08113DFC-08113E54 THUMB, bn6f asm32.s:12803. */
u32 object_read_flags(BattleObject *object);
BattleObject *find_nearest_battle_actor(u32 alliance, BattleObject *source);
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);

enum {
    OPP_BLOCKING_FLAGS = 0xA000,            /* object flags that cancel the pick */
    LOCKON_PARAM = oBattleObject_ExtraVars, /* actor value that must be zero everywhere to lock a target */
    NONZERO_SUM_SEED = 0x91,                /* incoming sum handed to the nonzero-value search */
    NONZERO_EXTRA_ARG = 0x96,               /* third value handed to the nonzero-value search */
    FAILED_PICK_LIMIT = 3                   /* failed picks before the AI goes to waiting */
};

/* One AI step: lock the nearest actor of the opposite alliance as the attack target,
 * or count a failed pick. Returns the blocking flags, the target found, the new
 * failed-pick count, or 0 when that count reached its limit. */
u32 pick_target_via_opposite_alliance(BattleObject *battleObj, AIData *aiData, AIState *aiState,
                                      AIAttackVars *attackVars) {
    /* Bail out if the object carries one of the blocking flags. */
    if ((object_read_flags(battleObj) & OPP_BLOCKING_FLAGS) != 0) {
        return OPP_BLOCKING_FLAGS;
    }

    /* Look for a live object on the opposite alliance. */
    BattleObject *target = find_nearest_battle_actor(battleObj->Alliance ^ 1, battleObj);

    if (target != 0) {
        /* Found one: lock it in if no enemy actor has a nonzero lock-on value. */
        NonzeroParamSum busy = find_nonzero_params(LOCKON_PARAM, NONZERO_SUM_SEED, NONZERO_EXTRA_ARG, battleObj);
        if (busy.count == 0) {
            /* the actor search gives the target's address as a number */
            attackVars->TargetObjectPtr = target;
            battleObj->ExtraWord60 = 1;
            aiState->ScriptId = AI_SCRIPT_ATTACK;
        }
        return (uintptr_t)target;
    }

    /* Nothing found on the opposite side: bump this object's failed-pick counter. */
    u32 failedPicks = battleObj->ExtraByte66 + 1;
    if (failedPicks < FAILED_PICK_LIMIT) {
        battleObj->ExtraByte66 = failedPicks;
        aiState->ScriptId = AI_SCRIPT_MOVE;
        return failedPicks;
    }

    /* Limit reached: reset the counter and make the AI wait. */
    battleObj->ExtraByte66 = 0;
    aiState->ScriptId = AI_SCRIPT_WAIT;
    return 0;
}

Next ai_pickTargetViaOppositeAlliance(void) {
    u32 data = R4, object = R5, state = R6, vars = R7;
    R1 = pick_target_via_opposite_alliance(G(BattleObject, object), G(AIData, data), G(AIState, state),
                                           G(AIAttackVars, vars));
    R4 = data;
    R5 = object;
    R6 = state;
    R7 = vars;
    RETURN_TO_CALLER();
}

/* ── ai_initTargetedAttack ── */
bool object_can_move(BattleObject *object);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

enum { CLOSEST_ENEMY_ATTACK = 0xA };

/* Unless the object is held in place, aim at the closest enemy, load the attack's numbers for the navi's version
 * and start the attack. The AI script starts over either way.
 * Returns the value the attack was cleared with, or the flags that held the object in place. */
u32 init_targeted_attack(AIData *aiData, BattleObject *object, AIState *aiState, AIAttackVars *attackVars) {
    u32 clear_value_or_flags = OBJECT_IMMOBILE_FLAGS;

    if (object_can_move(object)) {
        attackVars->TargetObjectPtr = find_closest_enemy(object->Alliance ^ 1, object).object;
        u32 version = aiData->Version_16;
        attackVars->AttackDuration = byte_8113DB0[version];
        attackVars->Damage = byte_8113D8A[version];
        attackVars->ExtraDamage = byte_8113D98[version];
        attackVars->StepTimer = byte_8113DA8[version];
        attackVars->AttackBoost2 = 0;
        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
        clear_value_or_flags = set_object_attack(object, CLOSEST_ENEMY_ATTACK, 0).targetClearValue;
        attackVars->StepInitialized = 0;
    }

    aiState->ScriptId = 0;
    return clear_value_or_flags;
}

/* ai_initTargetedAttack(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) -> r1 */
Next ai_initTargetedAttack(void) {
    R1 = init_targeted_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_setupMeleeAttack ── */
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    MOVE_BLOCKING_FLAGS = 0x5040, /* value object_canMove leaves behind for the caller */
    MELEE_ATTACK_ACTION = 0xA     /* action state of the melee attack */
};

/* Sets up a melee attack for the object if it can move; otherwise clears its extra vars.
 * Both paths clear the AI script id.
 * blocking_mask is written only when the object cannot move; on the other path the caller
 * sees what the attack setup calls leave there. */
void ai_setup_melee_attack(AIData *ai_data, BattleObject *battle_object, AIState *ai_state, AIAttackVars *attack_vars,
                           u32 *blocking_mask) {
    if (!object_can_move(battle_object)) {
        /* Cannot move: clear the extra vars. */
        battle_object->ExtraWord60 = 0;
        *blocking_mask = MOVE_BLOCKING_FLAGS;
    } else {
        /* Remember the panel the object is on, then reserve it. */
        u32 panel_x = battle_object->PanelX;
        u32 panel_y = battle_object->PanelY;
        battle_object->ExtraByte64 = panel_x;
        battle_object->ExtraByte65 = panel_y;
        reserve_panel(panel_x, panel_y, (ObjectHeader *)battle_object);

        /* Attack parameters come from tables indexed by the AI version. */
        u32 version = ai_data->Version_16;
        attack_vars->AttackDuration = byte_8113DB8[version];
        attack_vars->Damage = byte_8113D90[version];
        attack_vars->ExtraDamage = byte_8113D98[version];
        attack_vars->StepTimer = byte_8113DA0[version];
        attack_vars->AttackBoost2 = 1;

        object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, battle_object);
        set_attack_zero(MELEE_ATTACK_ACTION, battle_object);

        attack_vars->StepInitialized = 0;
    }

    ai_state->ScriptId = 0;
}

/* ai_setupMeleeAttack(r4 = ai data, r5 = battle object, r6 = ai state, r7 = attack vars) -> r1 */
Next ai_setupMeleeAttack(void) {
    ai_setup_melee_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1);
    RETURN_TO_CALLER();
}

/* ── ai_initAttackVars ── */
/* ai_initAttackVars (0x08113F10): set up the attack variables for the AI's
 * teleporting attack, pick the nearest enemy as the target, and start the
 * attack's first teleport step. */

enum {
    TELEPORT_ATTACK_VARIANT = 2,
    TELEPORT_ATTACK_BOOST = 0x14,
    TELEPORT_TIMER_OR_CYCLES = 0x15,
    TELEPORT_SCRATCH_VALUE = 3,
    TELEPORT_ATTACK_PARAM = 3,
    TELEPORT_ATTACK_ACTION = 0xB,
};

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
u32 set_attack_zero(u32 attack, BattleObject *object);
u32 dispatch_teleport_step(BattleObject *object, AIAttackVars *vars);

void init_attack_vars_ai_initAttackVars(BattleObject *battleObj, AIAttackVars *attackVars, AIData *aiData,
                                        AIState *aiState) {
    ClosestEnemy target;

    /* Reset the caster's current animation. */
    battleObj->CurAnim = 0;

    /* Panel-choose callback is ai_pickMoveTargetPanel (+1 for Thumb). */
    attackVars->PanelChooseCallback = A_ai_pickMoveTargetPanel + 1;

    /* Target the closest unit on the opposite side. */
    target = find_closest_enemy(battleObj->Alliance ^ 1, battleObj);
    attackVars->TargetObjectPtr = target.object;

    /* Attack duration comes from a table indexed by the AI data version. */
    attackVars->AttackDuration = byte_8113D84[aiData->Version_16];

    /* Fixed tuning values for this attack. */
    attackVars->AttackVariant = TELEPORT_ATTACK_VARIANT;
    attackVars->AttackBoost2 = TELEPORT_ATTACK_BOOST;
    attackVars->TimerOrCycles = TELEPORT_TIMER_OR_CYCLES;
    attackVars->ScratchVarWord = TELEPORT_SCRATCH_VALUE;
    attackVars->AiAttackParamWord = TELEPORT_ATTACK_PARAM;

    /* Put the caster into the attack's action state. */
    set_attack_zero(TELEPORT_ATTACK_ACTION, battleObj);

    /* Start the teleport step, then clear the AI script id. */
    dispatch_teleport_step(battleObj, attackVars);
    aiState->ScriptId = 0;
}

/* ai_initAttackVars: r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars. */
Next ai_initAttackVars(void) {
    init_attack_vars_ai_initAttackVars(G(BattleObject, R5), G(AIAttackVars, R7), G(AIData, R4), G(AIState, R6));
    RETURN_TO_CALLER();
}

/* ── object_probePanelReserve ── */
/*
 * object_probePanelReserve: Temporarily reserves the panel tile at the object's coordinates, runs three checks,
 * then releases the reservation and returns the tile coordinates.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08113F60-08113F94
 * THUMB, bn6f asm32.s:13152). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_probePanelReserve_typed) */
static Next L_object_probePanelReserve(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08113F60: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08113F62: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 08113F64: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 08113F66: bl object_reservePanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8113F6A | 1u;
        CALL_LEAF(object_reservePanel, 0x8113F6A);
        SYNC_CHECK(0x8113F6A, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8113F6A);
    }
    /* 08113F6A: bl battle_startOffsetListTowardClosestEnemy_8113FC0 */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8113F6E | 1u;
        CALL_LEAF(battle_startOffsetListTowardClosestEnemy_8113FC0, 0x8113F6E);
        SYNC_CHECK(0x8113F6E, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8113F6E);
    }
    /* 08113F6E: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_08113F86;
    }
    /* 08113F70: bne loc_8113F86 */
    /* 08113F72: bl battle_pickRandomFilteredPanelAvoidingEnemyRow */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8113F76 | 1u;
        CALL_LEAF(battle_pickRandomFilteredPanelAvoidingEnemyRow, 0x8113F76);
        SYNC_CHECK(0x8113F76, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8113F76);
    }
    /* 08113F76: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_08113F86;
    }
    /* 08113F78: bne loc_8113F86 */
    /* 08113F7A: bl battle_pickAllianceRandomPanel */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8113F7E | 1u;
        CALL_LEAF(battle_pickAllianceRandomPanel, 0x8113F7E);
        SYNC_CHECK(0x8113F7E, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8113F7E);
    }
    /* 08113F7E: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_08113F86;
    }
    /* 08113F80: bne loc_8113F86 */
    /* 08113F82: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 08113F84: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
L_08113F86:;
    /* 08113F86: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 08113F88: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 08113F8A: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 08113F8C: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8113F90 | 1u;
        CALL_LEAF(object_removePanelReserve, 0x8113F90);
        SYNC_CHECK(0x8113F90, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x8113F90);
    }
    /* 08113F90: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 08113F92: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void object_probePanelReserve_typed(u32 object_ptr) {
    R5 = object_ptr;
    u32 return_address = LR;
    run(L_object_probePanelReserve);
    LR = return_address;
}

/*
 * object_probePanelReserve(r5 = object_ptr) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next object_probePanelReserve(void) {
    object_probePanelReserve_typed(R5);
    return DONE;
}

/* ── ai_pickMoveTargetPanel ── */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck pick_random_panel_effect_check(BattleObject *obj);
PanelFlagResult_panelFlagCheck_8015D80 pick_alliance_param_panel(BattleObject *object, const u32 *alliance_param_table,
                                                                 const s8 *panel_offsets);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

/* Panel coordinates chosen by pick_move_target_panel. */
typedef struct {
    u32 panelX;
    u32 panelY;
} PanelPos_ai_pickMoveTargetPanel;

/* Choose the panel an AI move targets. The object's own panel is reserved
 * while the random-effect and alliance-parameter pickers run. If neither
 * picker chooses a panel, the object's own panel is the target. The own-panel
 * reservation is released before returning.
 * checked_index is set from the last remove_panel_reserve call. */
static PanelPos_ai_pickMoveTargetPanel pick_move_target_panel(BattleObject *object, const u32 *alliance_param_table,
                                                              const s8 *panel_offsets, u32 *checked_index) {
    PanelPos_ai_pickMoveTargetPanel target;
    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);

    call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck effect = pick_random_panel_effect_check(object);
    if (effect.pickedX != 0) {
        target.panelX = effect.pickedX;
        target.panelY = effect.pickedY;
    } else {
        PanelFlagResult_panelFlagCheck_8015D80 alliance =
            pick_alliance_param_panel(object, alliance_param_table, panel_offsets);
        if (alliance.resultBits != 0) {
            target.panelX = alliance.resultBits;
            /* Bits outside the keep mask stay as the effect picker left them. */
            target.panelY = (alliance.pickedY & alliance.keepMask) | (effect.pickedY & ~alliance.keepMask);
        } else {
            /* Neither picker chose a panel: target the object's own panel. */
            target.panelX = object->PanelX;
            target.panelY = object->PanelY;
        }
    }

    /* Release the reservation on the object's own panel. */
    *checked_index = release_panel_reservation(object->PanelX, object->PanelY, (uintptr_t)object).checkedIndex;
    return target;
}

/* ai_pickMoveTargetPanel(object) -> panel X, panel Y */
Next ai_pickMoveTargetPanel(void) {
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    PanelPos_ai_pickMoveTargetPanel target =
        pick_move_target_panel(G(BattleObject, R5), G(u32, A_byte_8114160), G(s8, A_byte_8114150), &R3);
    R0 = target.panelX;
    R1 = target.panelY;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_startOffsetListTowardClosestEnemy_8113FC0 ── */
/*
 * battle_startOffsetListTowardClosestEnemy_8113FC0: Proposed name:
 * battle_startOffsetListTowardClosestEnemy_8113FC0. Finds the closest enemy battle object to the object's
 * panel, looks up alliance-dependent panel parameters for its panel coordinates, and starts panel offset list
 * 0x2C aimed at that enemy.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08113FC0-08113FE8
 * THUMB, bn6f asm32.s:13206). Contract: inputs r5 r10 lr; outputs r0 r1 r5.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_startOffsetListTowardClosestEnemy_8113FC0_typed) */
static Next L_battle_startOffsetListTowardClosestEnemy_8113FC0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08113FC0: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08113FC2: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 08113FC4: mov r1, #1 */
    r1 = 1;
    /* 08113FC6: eor r0, r1 */
    r0 = r0 ^ r1;
    /* 08113FC8: bl battleObject_findClosestEnemyBattleObject_80103F8 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8113FCC | 1u;
        CALL_LEAF(battleObject_findClosestEnemyBattleObject_80103F8, 0x8113FCC);
        SYNC_CHECK(0x8113FCC, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8113FCC);
    }
    /* 08113FCC: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08113FE6;
    }
    /* 08113FCE: beq locret_8113FE6 */
    /* 08113FD0: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 08113FD2: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 08113FD4: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 08113FD6: ldr r3, off_81143A4 // =byte_8114160 */
    r3 = A_byte_8114160;
    /* 08113FD8: bl GetAllianceDependentPanelParamArgs */
    {
        R3 = r3;
        SYNC_SNAP(R0, R1, R4, R5, R6, R7) LR = (u32)0x8113FDC | 1u;
        CALL_LEAF(GetAllianceDependentPanelParamArgs, 0x8113FDC);
        SYNC_CHECK(0x8113FDC, R0, R1, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8113FDC);
    }
    /* 08113FDC: mov r4, #0x2c */
    r4 = 0x2C;
    /* 08113FDE: ldrb r6, [r5,#0x16] */
    r6 = LD8(r5 + 0x16);
    /* 08113FE0: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 08113FE2: bl battleObject_startPanelOffsetList */
    {
        R0 = r0;
        R1 = r1;
        R4 = r4;
        R5 = r5;
        R6 = r6;
        SYNC_SNAP(R7) LR = (u32)0x8113FE6 | 1u;
        CALL_LEAF(battleObject_startPanelOffsetList, 0x8113FE6);
        SYNC_CHECK(0x8113FE6, R7);
        r0 = R0;
        r1 = R1;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8113FE6);
    }
L_08113FE6:;
    /* 08113FE6: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_startOffsetListTowardClosestEnemy_8113FC0_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_startOffsetListTowardClosestEnemy_8113FC0);
    LR = return_address;
    return R0;
}

/*
 * battle_startOffsetListTowardClosestEnemy_8113FC0(r5 = a5) -> r0. The other results its contract lists (r1 r5)
 * stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_startOffsetListTowardClosestEnemy_8113FC0(void) {
    R0 = battle_startOffsetListTowardClosestEnemy_8113FC0_typed(R5);
    return DONE;
}

/* ── battle_pickRandomFilteredPanelAvoidingEnemyRow ── */
/*
 * battle_pickRandomFilteredPanelAvoidingEnemyRow: Picks a random panel matching a per-team panel-effect
 * parameter, excluding the row of the caller's closest opponent's nearest battleObject, and returns its packed
 * coords (r0 = col, r1 = row).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08113FE8-08114030
 * THUMB, bn6f asm32.s:13232). Contract: inputs r5 r10 lr; outputs r0 r1 r5.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_pickRandomFilteredPanelAvoidingEnemyRow_typed) */
static Next L_battle_pickRandomFilteredPanelAvoidingEnemyRow(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08113FE8: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08113FEA: sub sp, sp, #0x18 */
    SP = SP - 0x18;
    /* 08113FEC: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 08113FEE: mov r1, #1 */
    r1 = 1;
    /* 08113FF0: eor r0, r1 */
    r0 = r0 ^ r1;
    /* 08113FF2: bl battleObject_findClosestEnemyBattleObject_80103F8 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8113FF6 | 1u;
        CALL_LEAF(battleObject_findClosestEnemyBattleObject_80103F8, 0x8113FF6);
        SYNC_CHECK(0x8113FF6, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8113FF6);
    }
    /* 08113FF6: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08114020;
    }
    /* 08113FF8: beq loc_8114020 */
    /* 08113FFA: ldrb r0, [r0,#0x13] */
    r0 = LD8(r0 + 0x13);
    /* 08113FFC: ldr r3, off_81143A8 // =byte_8114160 */
    r3 = A_byte_8114160;
    /* 08113FFE: bl GetAllianceDependentPanelParamArgs */
    {
        R3 = r3;
        SYNC_SNAP(R0, R1, R4, R5, R6, R7) LR = (u32)0x8114002 | 1u;
        CALL_LEAF(GetAllianceDependentPanelParamArgs, 0x8114002);
        SYNC_CHECK(0x8114002, R0, R1, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8114002);
    }
    /* 08114002: mov r7, sp */
    r7 = SP;
    /* 08114004: bl object_getPanelsIgnoreColumnFiltered */
    {
        R0 = r0;
        R7 = r7;
        SYNC_SNAP(R3, R4, R5, R6) LR = (u32)0x8114008 | 1u;
        CALL_LEAF(object_getPanelsIgnoreColumnFiltered, 0x8114008);
        SYNC_CHECK(0x8114008, R3, R4, R5, R6);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8114008);
    }
    /* 08114008: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_08114020;
    }
    /* 0811400A: beq loc_8114020 */
    /* 0811400C: push {r0} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r0);
    }
    /* 0811400E: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8114012 | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x8114012);
        SYNC_CHECK(0x8114012, R4, R5, R6, R7);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8114012);
    }
    /* 08114012: pop {r1} */
    {
        u32 a = SP;
        r1 = LD32(a);
        SP = a + 4;
    }
    /* 08114014: svc 6 */
    SWI(6);
    /* 08114016: add r0, sp, #0 */
    r0 = SP;
    /* 08114018: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 0811401A: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 0811401C: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 0811401E: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
L_08114020:;
    /* 08114020: add sp, sp, #0x18 */
    SP = SP + 0x18;
    /* 08114022: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_pickRandomFilteredPanelAvoidingEnemyRow_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_pickRandomFilteredPanelAvoidingEnemyRow);
    LR = return_address;
    return R0;
}

/*
 * battle_pickRandomFilteredPanelAvoidingEnemyRow(r5 = battle_object) -> r0. The other results its contract
 * lists (r1 r5) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next battle_pickRandomFilteredPanelAvoidingEnemyRow(void) {
    R0 = battle_pickRandomFilteredPanelAvoidingEnemyRow_typed(R5);
    return DONE;
}

/* ── battle_pickAllianceRandomPanel ── */
/*
 * battle_pickAllianceRandomPanel: Looks up an alliance-dependent panel parameter entry from table byte_8114160
 * via GetAllianceDependentPanelParamArgs, then calls sub_8015C94 to pick a random non-current panel.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08114030-08114040
 * THUMB, bn6f asm32.s:13269). Contract: inputs r5 lr; outputs r0 r1 r5.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_pickAllianceRandomPanel_typed) */
static Next L_battle_pickAllianceRandomPanel(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08114030: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08114032: ldr r3, off_81143AC // =byte_8114160 */
    r3 = A_byte_8114160;
    /* 08114034: bl GetAllianceDependentPanelParamArgs */
    {
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8114038 | 1u;
        CALL_LEAF(GetAllianceDependentPanelParamArgs, 0x8114038);
        SYNC_CHECK(0x8114038, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8114038);
    }
    /* 08114038: bl sub_8015C94 */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x811403C | 1u;
        CALL_LEAF(sub_8015C94, 0x811403C);
        SYNC_CHECK(0x811403C, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x811403C);
    }
    /* 0811403C: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_pickAllianceRandomPanel_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_pickAllianceRandomPanel);
    LR = return_address;
    return R0;
}

/*
 * battle_pickAllianceRandomPanel(r5 = a5) -> r0. The other results its contract lists (r1 r5) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_pickAllianceRandomPanel(void) {
    R0 = battle_pickAllianceRandomPanel_typed(R5);
    return DONE;
}

/* ── ai_pickRandomPanelEffectCheck ── */
PositiveRngResult step_positive_rng(void);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelDraw draw_flagged_panel(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table, BattleObject *enemy_object);

/* Number of entries in the panel-effect table (a power of two, so a mask picks one). */
enum { PANEL_EFFECT_COUNT = 16 };

/* Pick one of the random panel-effect offset lists and run the panel flag check
 * with it for the object's current panel, using the panel parameters that match
 * its alliance. Returns the check's two results. */
call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck pick_random_panel_effect_check(BattleObject *obj) {
    u32 index = step_positive_rng().value & (PANEL_EFFECT_COUNT - 1);
    const s8 *offset_list = off_8114100[index];
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    PanelParamPair params = get_alliance_dependent_panel_param_args(byte_8114160, obj);
    PanelDraw draw = draw_flagged_panel(panel_x, panel_y, params.param, params.args, offset_list, obj);
    /* the second result stays the object's row when the check does not write it */
    u32 picked_y = (draw.second_value & draw.second_mask) | (panel_y & ~draw.second_mask);

    return (call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck){draw.panel.resultBits, picked_y};
}

/* ai_pickRandomPanelEffectCheck(r5 = battle object) -> r0, r1 */
Next ai_pickRandomPanelEffectCheck(void) {
    /* r4 and r7 must come back unchanged */
    u32 saved_r4 = R4;
    u32 saved_r7 = R7;
    call_panelFlagCheck_8015D80_result_ai_pickRandomPanelEffectCheck result =
        pick_random_panel_effect_check(G(BattleObject, R5));
    R0 = result.pickedX;
    R1 = result.pickedY;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickAllianceParamPanel ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelDraw draw_flagged_panel_with_seed_sign(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                            BattleObject *enemy_object, u32 *seed_sign);

/* Pick a random panel for the battle object from a list of relative offsets,
 * filtering with the panel-flag parameters that match its alliance.
 * second_value is set from the last panel_flag_check call; it stays as it is when there is none. */
PanelFlagResult_panelFlagCheck_8015D80 pick_alliance_param_panel_with_second_value(BattleObject *object,
                                                                                   const u32 *alliance_param_table,
                                                                                   const s8 *panel_offsets,
                                                                                   u32 *second_value) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;

    /* choose the parameter arguments according to the object's alliance */
    PanelParamPair params = get_alliance_dependent_panel_param_args(alliance_param_table, object);

    u32 seed_sign = 0;
    PanelDraw panel_draw = draw_flagged_panel_with_seed_sign(panel_x, panel_y, params.param, params.args, panel_offsets,
                                                             object, &seed_sign);
    *second_value = (panel_draw.second_value & panel_draw.second_mask) | (panel_y & ~panel_draw.second_mask);
    return panel_draw.panel;
}

/* The same for callers that do not need second_value. */
PanelFlagResult_panelFlagCheck_8015D80 pick_alliance_param_panel(BattleObject *object, const u32 *alliance_param_table,
                                                                 const s8 *panel_offsets) {
    u32 second_value = 0;
    return pick_alliance_param_panel_with_second_value(object, alliance_param_table, panel_offsets, &second_value);
}

/* battle_pickAllianceParamPanel(r5 = battle object) -> r0 = chosen panel, r1 = picked row */
Next battle_pickAllianceParamPanel(void) {
    u32 preserved_table = R4; /* the caller's table pointer is kept */
    PanelFlagResult_panelFlagCheck_8015D80 result = pick_alliance_param_panel_with_second_value(
        G(BattleObject, R5), G(u32, A_byte_8114160), G(s8, A_byte_8114150), &R1);
    R0 = result.resultBits;
    R1 = (result.pickedY & result.keepMask) | (R1 & ~result.keepMask);
    R4 = preserved_table;
    RETURN_TO_CALLER();
}

/* ── battleObject_startPanelOffsetList ── */
/*
 * battleObject_startPanelOffsetList: Wrapper that picks a panel-offset list from PanelOffsetListsPointerTable
 * by index and hands it (plus r6) to ai_pickRandomPanel to run.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08114074-08114088
 * THUMB, bn6f asm32.s:13320). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_startPanelOffsetList_typed) */
static Next L_battleObject_startPanelOffsetList(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08114074: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 08114076: ldr r7, off_8114084 // =PanelOffsetListsPointerTable */
    r7 = A_PanelOffsetListsPointerTable;
    /* 08114078: lsl r4, r4, #2 */
    r4 = (r4 << 2);
    /* 0811407A: ldr r4, [r7,r4] */
    r4 = LD32(r7 + r4);
    /* 0811407C: bl ai_pickRandomPanel */
    {
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5, R6) LR = (u32)0x8114080 | 1u;
        CALL_LEAF(ai_pickRandomPanel, 0x8114080);
        SYNC_CHECK(0x8114080, R5, R6);
        lr = LR;
        RET_ASSERT(0x8114080);
    }
    /* 08114080: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_startPanelOffsetList_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 index, u32 a5,
                                                   u32 parameter_passed_through) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = index;
    R5 = a5;
    R6 = parameter_passed_through;
    u32 return_address = LR;
    run(L_battleObject_startPanelOffsetList);
    LR = return_address;
    return R0;
}

/*
 * battleObject_startPanelOffsetList(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = index, r5 = a5, r6 =
 * parameter_passed_through) -> r0. The other results its contract lists (r1) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_startPanelOffsetList(void) {
    R0 = battleObject_startPanelOffsetList_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── ai_pickRandomPanel ── */
/*
 * ai_pickRandomPanel: Picks a random valid panel from a caller-supplied list of {dx,dy} offsets around (r0,r1),
 * requiring/forbidding panel flags via object_checkPanelParameters, skipping the object's own row, and
 * mirroring dx by the caller's alliance direction.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08114088-08114170 THUMB, bn6f asm32.s:13338). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_pickRandomPanel_typed) */
static Next L_ai_pickRandomPanel(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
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
    /* 08114088: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0811408A: sub sp, sp, #0x38 */
    SP = SP - 0x38;
    /* 0811408C: str r0, [sp,#0x1c] */
    ST32(SP + 0x1C, r0);
    /* 0811408E: str r1, [sp,#0x20] */
    ST32(SP + 0x20, r1);
    /* 08114090: str r2, [sp,#0x24] */
    ST32(SP + 0x24, r2);
    /* 08114092: str r3, [sp,#0x28] */
    ST32(SP + 0x28, r3);
    /* 08114094: mov r0, r6 */
    r0 = r6;
    /* 08114096: bl object_getAllianceDirection */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x811409A | 1u;
        CALL_LEAF(object_getAllianceDirection, 0x811409A);
        SYNC_CHECK(0x811409A, R1, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x811409A);
    }
    /* 0811409A: str r0, [sp,#0x2c] */
    ST32(SP + 0x2C, r0);
    /* 0811409C: mov r6, #0 */
    r6 = 0;
L_0811409E:;
    /* 0811409E: mov r0, #0 */
    r0 = 0;
    /* 081140A0: ldrsb r0, [r4,r0] */
    r0 = LDS8(r4 + r0);
    /* 081140A2: cmp r0, #0x7f */
    if (r0 == 0x7F) {
        goto L_081140E0;
    }
    /* 081140A4: beq loc_81140E0 */
    /* 081140A6: mov r1, #1 */
    r1 = 1;
    /* 081140A8: ldrsb r1, [r4,r1] */
    r1 = LDS8(r4 + r1);
    /* 081140AA: ldr r2, [sp,#0x2c] */
    r2 = LD32(SP + 0x2C);
    /* 081140AC: mul r0, r2 */
    r0 = r0 * r2;
    /* 081140AE: ldr r2, [sp,#0x1c] */
    r2 = LD32(SP + 0x1C);
    /* 081140B0: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 081140B2: str r0, [sp,#0x30] */
    ST32(SP + 0x30, r0);
    /* 081140B4: ldr r2, [sp,#0x20] */
    r2 = LD32(SP + 0x20);
    /* 081140B6: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 081140B8: str r1, [sp,#0x34] */
    ST32(SP + 0x34, r1);
    /* 081140BA: ldr r2, [sp,#0x24] */
    r2 = LD32(SP + 0x24);
    /* 081140BC: ldr r3, [sp,#0x28] */
    r3 = LD32(SP + 0x28);
    /* 081140BE: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x81140C2 | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x81140C2);
        SYNC_CHECK(0x81140C2, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x81140C2);
    }
    /* 081140C2: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_081140DC;
    }
    /* 081140C4: beq loc_81140DC */
    /* 081140C6: ldr r0, [sp,#0x34] */
    r0 = LD32(SP + 0x34);
    /* 081140C8: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 081140CA: cmp r0, r1 */
    if (r0 == r1) {
        goto L_081140DC;
    }
    /* 081140CC: beq loc_81140DC */
    /* 081140CE: ldr r0, [sp,#0x30] */
    r0 = LD32(SP + 0x30);
    /* 081140D0: ldr r1, [sp,#0x34] */
    r1 = LD32(SP + 0x34);
    /* 081140D2: lsl r1, r1, #4 */
    r1 = (r1 << 4);
    /* 081140D4: orr r0, r1 */
    r0 = r0 | r1;
    /* 081140D6: add r1, sp, #0 */
    r1 = SP;
    /* 081140D8: strb r0, [r1,r6] */
    ST8(r1 + r6, r0);
    /* 081140DA: add r6, #1 */
    r6 = r6 + 1;
L_081140DC:;
    /* 081140DC: add r4, #2 */
    r4 = r4 + 2;
    /* 081140DE: b loc_811409E */
    goto L_0811409E;
L_081140E0:;
    /* 081140E0: mov r2, r6 */
    r2 = r6;
    /* 081140E2: mov r0, r6 */
    {
        u32 a = r6, b = 0;
        r0 = a + b;
        if ((u32)(a + b) == 0) {
            goto L_081140FA;
        }
    }
    /* 081140E4: beq loc_81140FA */
    /* 081140E6: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x81140EA | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x81140EA);
        SYNC_CHECK(0x81140EA, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x81140EA);
    }
    /* 081140EA: mov r1, r6 */
    r1 = r6;
    /* 081140EC: svc 6 */
    SWI(6);
    /* 081140EE: add r0, sp, #0 */
    r0 = SP;
    /* 081140F0: ldrb r0, [r0,r1] */
    r0 = LD8(r0 + r1);
    /* 081140F2: lsr r1, r0, #4 */
    r1 = (r0 >> 4);
    /* 081140F4: lsl r0, r0, #0x1d */
    r0 = (r0 << 29);
    /* 081140F6: lsr r0, r0, #0x1d */
    r0 = (r0 >> 29);
    /* 081140F8: mov r2, r6 */
    r2 = r6;
L_081140FA:;
    /* 081140FA: add sp, sp, #0x38 */
    SP = SP + 0x38;
    /* 081140FC: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r5, r6, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_pickRandomPanel_typed(u32 base_x, u32 base_y, u32 required_panel_flag, u32 forbidden_panel_flag, u32 list,
                                    u32 object_ptr, u32 alliance_id) {
    R0 = base_x;
    R1 = base_y;
    R2 = required_panel_flag;
    R3 = forbidden_panel_flag;
    R4 = list;
    R5 = object_ptr;
    R6 = alliance_id;
    u32 return_address = LR;
    run(L_ai_pickRandomPanel);
    LR = return_address;
    return R0;
}

/*
 * ai_pickRandomPanel(r0 = base_x, r1 = base_y, r2 = required_panel_flag, r3 = forbidden_panel_flag, r4 = list,
 * r5 = object_ptr, r6 = alliance_id) -> r0. The other results its contract lists (r1) stay in the guest
 * registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_pickRandomPanel(void) {
    R0 = ai_pickRandomPanel_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}

/* ── battle_spawnLinkedObj27AtOwnPanel ── */
SpawnLinkedResult_battle_spawnObj27LinkedToR5 spawn_obj27_linked(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);

/* Extra vars of the spawning object from +0x60, layout as this function uses it:
 * only the linked object's address is accessed through this type. */
typedef struct {
    u8 pad_00[8];
    u32 LinkedObject;
} SpawnerExtraVars;

/* Record the object's current panel in its extra vars, then spawn an object #27
 * linked to it and remember that object's address. The spawn z coordinate and
 * parameters are passed through to the spawn routine, whose result is returned. */
static SpawnLinkedResult_battle_spawnObj27LinkedToR5 spawn_linked_obj27_at_own_panel(BattleObject *self, u32 spawn_z,
                                                                                     u32 spawn_params) {
    self->ExtraWord60 = 0;

    u8 panel_x = self->PanelX;
    u8 panel_y = self->PanelY;
    self->ExtraByte64 = panel_x;
    self->ExtraByte65 = panel_y;
    self->ExtraByte66 = 0;

    SpawnLinkedResult_battle_spawnObj27LinkedToR5 spawned = spawn_obj27_linked(0, 0, spawn_z, spawn_params, self);

    /* stored through the object pointer as the spawn routine hands it back */
    SpawnerExtraVars *vars = (SpawnerExtraVars *)spawned.parent->ExtraVars;
    vars->LinkedObject = spawned.object;
    return spawned;
}

/* battle_spawnLinkedObj27AtOwnPanel(r5 = object, r3, r4 = spawn arguments) */
Next battle_spawnLinkedObj27AtOwnPanel(void) {
    u32 self = R5;
    SpawnLinkedResult_battle_spawnObj27LinkedToR5 result =
        spawn_linked_obj27_at_own_panel(G(BattleObject, self), R3, R4);
    R5 = self; /* the caller's object pointer is preserved */
    RETURN_TO_CALLER();
}

/* ── battle_spawnFlipIllusionAtObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);
/* generated wrapper: spawnIllusionObject_80E33FA calls its typed function spawn_illusion_object directly (C values, no guest registers) */
static inline void call_spawnIllusionObject_80E33FA(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                                    u32 extra1) {
    spawn_illusion_object(r1, r2, r3, r4, parent, extra0, extra1);
}

/* Illusion spawn parameters: fixed by the original spawn call. */
#define ILLUSION_SPAWN_R6_PARAM 0x83E0
#define ILLUSION_SPAWN_R7_PARAM 0x1010008
/* Tag ORed into the spawn word below the flip byte. */
#define ILLUSION_SPAWN_FLIP_TAG 0x41904

/* Spawn a flip illusion at the given object's position. The flip state
 * from object_getFlip goes into the top byte of the spawn word. */
BattleObject *spawn_flip_illusion_at_object(BattleObject *object) {
    u32 flip = call_object_getFlip(object);
    u32 spawn_word = (flip << 24) | ILLUSION_SPAWN_FLIP_TAG;

    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    call_spawnIllusionObject_80E33FA(x, y, z, spawn_word, object, ILLUSION_SPAWN_R6_PARAM, ILLUSION_SPAWN_R7_PARAM);
    return object;
}

/* battle_spawnFlipIllusionAtObject(r5 = object) -> r5 (unchanged).
 * The spawn call's wrapper overwrites r4, r6 and r7, which the original
 * pushes and pops, so the adapter restores them from its entry values. */
Next battle_spawnFlipIllusionAtObject(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R5 = (u32)(uintptr_t)spawn_flip_illusion_at_object(G(BattleObject, R5));

    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffect15AtPanel_81141BC ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    EFFECT_SPAWN_KIND = 0x15, /* kind of effect object to spawn */
    EFFECT_FLIP_SHIFT = 8,    /* facing bit sits above the kind in the spawn parameter */
    EFFECT_SPAWN_Z = 0        /* spawned at ground height */
};

/* Spawns effect 0x15 at the screen position of a battle panel. The spawn parameter carries the
 * effect kind in the low byte and (alliance XOR direction flip) from bit 8 up. */
void spawn_object_effect_sub_81141BC(BattleObject *object, u32 column, u32 row) {
    /* The facing bits are read before the coordinate lookup. */
    u32 alliance = object->Alliance;
    u32 direction_flip = object->DirectionFlip;
    u32 facing_bits = (alliance ^ direction_flip) << EFFECT_FLIP_SHIFT;

    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(column, row);
    spawn_effect_object_0(position.x, position.y, EFFECT_SPAWN_Z, EFFECT_SPAWN_KIND | facing_bits);
}

/* battle_spawnEffect15AtPanel_81141BC(r0 = panel column, r1 = panel row, r5 = battle object) -> r5, r7 unchanged.
 * The effect spawn can leave r4 and r5 changed, so both are restored before returning. */
Next battle_spawnEffect15AtPanel_81141BC(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    spawn_object_effect_sub_81141BC(G(BattleObject, R5), R0, R1);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_spawnArrivalEffectAtPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 screen_x;
    u32 screen_y;
} call_object_getCoordinatesForPanels_result_ai_spawnArrivalEffectAtPanel;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_ai_spawnArrivalEffectAtPanel
call_object_getCoordinatesForPanels_ai_spawnArrivalEffectAtPanel(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_ai_spawnArrivalEffectAtPanel){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

#define ARRIVAL_EFFECT_PARAMS 0x14

/* Spawn the arrival effect on the panel at (panel_col, panel_row) for `object`.
 * The effect parameter holds the object's alliance XOR direction flip in bits 8..15,
 * ORed with ARRIVAL_EFFECT_PARAMS. */
void spawn_arrival_effect_at_panel(u32 panel_col, u32 panel_row, BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 direction_flip = object->DirectionFlip;
    u32 flip_bits = (alliance ^ direction_flip) << 8;

    /* Convert the panel to screen pixel coordinates. */
    call_object_getCoordinatesForPanels_result_ai_spawnArrivalEffectAtPanel coords =
        call_object_getCoordinatesForPanels_ai_spawnArrivalEffectAtPanel(panel_col, panel_row);

    /* Spawn the effect at those coordinates, with no third coordinate. */
    spawn_effect_object_0(coords.screen_x, coords.screen_y, 0, ARRIVAL_EFFECT_PARAMS | flip_bits);
}

/* ai_spawnArrivalEffectAtPanel: the original's pop keeps R4 and R5 at their
 * entry values, so hold them across the spawn. */
Next ai_spawnArrivalEffectAtPanel(void) {
    u32 entry_r4 = R4;
    u32 object = R5;
    spawn_arrival_effect_at_panel(R0, R1, G(BattleObject, R5));
    R4 = entry_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_attackDispatchTeleportStep_8114214 ── */
u32 ai_moveToChosenPanel_body(BattleObject *object, AIAttackVars *attack_vars);
void teleport_to_future_panel_step(u32 *carried_value, BattleObject *obj, AIAttackVars *attack);
u32 tick_attack_step_timer_ai_attackWaitTimerThenSetMoving_81142F0(BattleObject *object, AIAttackVars *attack_vars,
                                                                   u32 previous_result);
ExitDelayOutcome count_down_then_exit_attack(BattleObject *object, u32 useAltExit, AIAttackVars *attackVars,
                                             u32 incomingExitData, u32 incomingAiData);

/* AttackStep values (byte offsets into the handler table) */
enum { TELEPORT_STEP_CHOOSE = 0, TELEPORT_STEP_TELEPORT = 4, TELEPORT_STEP_WAIT = 8, TELEPORT_STEP_EXIT = 0xC };

/* Runs the current step of an attack that teleports. Returns what the step leaves, which some
 * callers hand on. */
u32 dispatch_teleport_step(BattleObject *object, AIAttackVars *vars) {
    u32 left_value = off_8114228[vars->AttackStep / sizeof(*off_8114228)];

    switch (vars->AttackStep) {
    case TELEPORT_STEP_CHOOSE:
        left_value = ai_moveToChosenPanel_body(object, vars);
        break;
    case TELEPORT_STEP_TELEPORT:
        teleport_to_future_panel_step(&left_value, object, vars);
        break;
    case TELEPORT_STEP_WAIT:
        left_value = tick_attack_step_timer_ai_attackWaitTimerThenSetMoving_81142F0(object, vars, left_value);
        break;
    case TELEPORT_STEP_EXIT:
        left_value = count_down_then_exit_attack(object, false, vars, left_value, 0).exitData;
        break;
    default: /* past the handler table */
        break;
    }
    return left_value;
}

/* ai_attackDispatchTeleportStep_8114214(r5 = battle object) -> r1 */
Next ai_attackDispatchTeleportStep_8114214(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = dispatch_teleport_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_moveToChosenPanel ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_moveToChosenPanel (0x08114238): the AI picks a panel for the object to slide to.
 * If the object can move and the panel callback returns a panel, reserve that panel
 * and set up the attack timer. Otherwise clear HasMoved and exit the attack state. */

/* Marks the attack as not succeeded and exits the attack state.
 * Returns the AI or collision data address that the exit leaves behind. */
static u32 exit_attack_state_ai_moveToChosenPanel(BattleObject *object, AIAttackVars *attack_vars) {
    attack_vars->AttackSucceeded = 0;
    return exit_attack_state_object_exitAttackState(object).ai_or_collision_data;
}

/* Returns 1 on success, otherwise what the attack-state exit leaves behind. */
u32 ai_moveToChosenPanel_body(BattleObject *object, AIAttackVars *attack_vars) {
    if (!object_can_move(object)) {
        return exit_attack_state_ai_moveToChosenPanel(object, attack_vars);
    }

    BattleObject *target = attack_vars->TargetObjectPtr;
    u32 chooser = attack_vars->PanelChooseCallback;
    AiPanelPosition panel = choose_ai_target_panel((uintptr_t)target, chooser, 0, 0, object, attack_vars);
    if (panel.x == 0) {
        return exit_attack_state_ai_moveToChosenPanel(object, attack_vars);
    }

    object->FuturePanelX = panel.x;
    object->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* On odd difficulty tiers, the object takes the sub-step's animation */
    if (attack_vars->AttackVariant & 1) {
        object->CurAnim = attack_vars->SubStepIndex;
    }

    attack_vars->StepTimer = attack_vars->ScratchVarWord;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    return 1;
}

Next ai_moveToChosenPanel(void) {
    R1 = ai_moveToChosenPanel_body(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_teleportToFuturePanelStep_811427A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_811427A;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_811427A call_object_getCoordinatesForPanels_sub_811427A(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_811427A){result.x, result.y};
}

SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_811427A(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_811427A(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

ArmRefreshResult refresh_ai_sprite(BattleObject *battleObject);

enum {
    VARIANT_ANIM_FROM_STEP = 1,   /* AttackVariant bit: animation follows the attack step index */
    VARIANT_TELEPORT_EFFECTS = 2, /* AttackVariant bit: show effects around the teleport */
    EFFECT_HEIGHT = 0x10 << 16    /* 16.16 height added to the effects */
};

/* Spawn an effect above the panel the object is about to teleport to.
 * The effect's screen x goes into carried_value before the spawn, which may replace it. */
static void spawn_future_panel_effect(u32 *carried_value, BattleObject *obj, AIAttackVars *attack) {
    call_object_getCoordinatesForPanels_result_sub_811427A panel =
        call_object_getCoordinatesForPanels_sub_811427A(obj->FuturePanelX, obj->FuturePanelY);
    *carried_value =
        spawn_effect_object_0_report(panel.x, panel.y, EFFECT_HEIGHT, attack->TimerOrCycles).list_head_or_slot_map;
}

/* Spawn an effect above the object's current position, before it moves. */
static void spawn_old_position_effect(BattleObject *obj, AIAttackVars *attack) {
    u32 x = obj->XCoord;
    u32 y = obj->YCoord;
    u32 z = obj->ZCoord + EFFECT_HEIGHT;
    spawn_effect_object_0(x, y, z, attack->AttackBoost2);
}

/* One tick of the AI teleport step. carried_value receives the last value the step
 * worked with, which callers see; it is left alone if the step used none. */
void teleport_to_future_panel_step(u32 *carried_value, BattleObject *obj, AIAttackVars *attack) {
    /* Preview effect on the future panel, if the variant enables it. */
    if (attack->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        *carried_value = VARIANT_TELEPORT_EFFECTS;
        if (attack->AttackVariant & VARIANT_TELEPORT_EFFECTS) {
            spawn_future_panel_effect(carried_value, obj, attack);
        }
    }

    /* Count the step timer down. Only continue when it reaches zero. */
    if (--attack->StepTimer != 0) {
        return;
    }

    if (attack->AttackVariant & VARIANT_TELEPORT_EFFECTS) {
        spawn_old_position_effect(obj, attack);
    }

    /* Move the object onto the future panel and update its panel state. */
    u8 future_x = obj->FuturePanelX;
    obj->PanelX = future_x;
    u8 future_y = obj->FuturePanelY;
    obj->PanelY = future_y;
    remove_panel_reserve(future_x, future_y, (uintptr_t)obj);
    call_object_setCoordinatesFromPanels_sub_811427A(obj);
    call_object_updateCollisionPanels_sub_811427A(obj);
    refresh_ai_sprite(obj);

    if (attack->AttackVariant & VARIANT_ANIM_FROM_STEP) {
        obj->CurAnim = attack->AttackStepIndex;
    }

    /* Restart the step timer and go to the next step. */
    attack->StepTimer = attack->AiAttackParamWord;
    attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    *carried_value = VARIANT_ANIM_FROM_STEP;
}

Next aiAttack_teleportToFuturePanelStep_811427A(void) {
    /* The original keeps these; callees may change them, so restore them. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    teleport_to_future_panel_step(&R1, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitTimerThenSetMoving_81142F0 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    OBJECT_FLAG_CLEARED_ON_STEP = 0x40 /* object flag cleared when the step timer expires */
};

/* Ticks the AI attack step timer.
 * When the timer reaches zero it clears an object flag, sets the object's currently-moving
 * flag, reloads the timer from the attack duration, marks the attack as having moved, and
 * sets the attack step to 0xC. Otherwise it only stores the decremented timer.
 * Returns the object's collision data address when the flags were changed, else
 * previous_result unchanged. */
u32 tick_attack_step_timer_ai_attackWaitTimerThenSetMoving_81142F0(BattleObject *object, AIAttackVars *attack_vars,
                                                                   u32 previous_result) {
    /* Decrement as 32 bits so a loaded 0 wraps to non-zero, as the original's Z flag does. */
    u32 timer_after = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer_after;
    if (timer_after != 0) {
        return previous_result;
    }

    clear_object_flags(OBJECT_FLAG_CLEARED_ON_STEP, object);
    SetFlagResult set_result = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    attack_vars->StepTimer = attack_vars->AttackDuration;
    attack_vars->AttackSucceeded = 1;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    return (uintptr_t)set_result.collisionData;
}

/* ai_attackWaitTimerThenSetMoving_81142F0(r5 = object, r7 = attack vars) -> r1. r1 is the object's collision data on
 * the path where the flags are changed, and unchanged otherwise. */
Next ai_attackWaitTimerThenSetMoving_81142F0(void) {
    R1 = tick_attack_step_timer_ai_attackWaitTimerThenSetMoving_81142F0(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_findNearestActorOfAlliance_8114316 ── */
VerActorTyAndAIIdx unpack_ver_actor_type_and_ai_index(u32 enemy_index);
u32 object_read_flags(BattleObject *object_addr);
u32 dist_sq_to_point(u32 x, u32 y, const s32 *point);

enum {
    PANEL_COORDINATES = 2, /* column, row */
    ALLIANCES = 2,
    ACTORS_PER_ALLIANCE = 4,
    ACTOR_STATE_GONE = 8,
    LAST_NEAREST_ACTOR_TYPE = 2, /* actors of a higher type are not looked for */
    ACTOR_FLAG_WANTED = 0x800,
    ACTOR_FLAG_UNWANTED = 0x200
};

/* The battle's actors, one row per alliance; layout as this function uses it. */
typedef struct {
    u8 pad_00[oBattleState_BattleActors];
    u32 Actors[ALLIANCES][ACTORS_PER_ALLIANCE];
} BattleActorTable;

/* Whether the actor is one that the search may pick. */
static bool is_target_actor(BattleObject *actor) {
    if (actor == NULL || actor->CurState == ACTOR_STATE_GONE) {
        return false;
    }
    if (unpack_ver_actor_type_and_ai_index(actor->NameID).actor_type > LAST_NEAREST_ACTOR_TYPE) {
        return false;
    }
    u32 flags = object_read_flags(actor);
    return (flags & ACTOR_FLAG_WANTED) != 0 && (flags & ACTOR_FLAG_UNWANTED) == 0;
}

/* Find the alliance's actor nearest to the source object, or NULL. The first one wins a tie. */
BattleObject *find_nearest_battle_actor(u32 alliance, BattleObject *source) {
    const u32 *actors = ((const BattleActorTable *)eToolkit.BattleStatePtr)->Actors[alliance];
    s32 source_panel[PANEL_COORDINATES] = {source->PanelX, source->PanelY};
    BattleObject *nearest = NULL;
    s32 nearest_distance = 0;

    for (u32 i = 0; i < ACTORS_PER_ALLIANCE; i++) {
        BattleObject *actor = (BattleObject *)(uintptr_t)actors[i];
        if (!is_target_actor(actor)) {
            continue;
        }

        s32 distance = dist_sq_to_point(actor->PanelX, actor->PanelY, source_panel);
        if (nearest == NULL || distance < nearest_distance) {
            nearest = actor;
            nearest_distance = distance;
        }
    }
    return nearest;
}

/* ai_findNearestActorOfAlliance_8114316(r0 = alliance, r5 = source object) -> r0 = actor or 0 */
Next ai_findNearestActorOfAlliance_8114316(void) {
    R0 = (u32)(uintptr_t)find_nearest_battle_actor(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── calcDistSqToPoint ── */
/* Unsigned arithmetic preserves the GBA's wraparound for squared distances. */
u32 dist_sq_to_point(u32 x, u32 y, const s32 *point) {
    u32 dx = point[0] - x;
    u32 dy = point[1] - y;
    return dx * dx + dy * dy;
}

Next calcDistSqToPoint(void) {
    R0 = dist_sq_to_point(R0, R1, G(s32, R3));
    RETURN_TO_CALLER();
}
