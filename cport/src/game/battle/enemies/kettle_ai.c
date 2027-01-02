/*
 * battle/enemies/kettle_ai.c
 * The AI of the virus Kettle.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_throwObjectByAiAttack ── */
/* battle_throwObjectByAiAttack (0810E4D4): the AI attack's hit element picks how the thrown
 * object leaves: thrown away out of the fight, or one step of its arc. The value is a byte
 * offset into a two-entry handler table, so only 0 and 4 are meaningful. */

u32 throw_object_away(BattleObject *object, Rec_throw_object_away_ai_vars *ai_vars);
ArcStepResult step_arc_motion(BattleObject *object, AIAttackVars *attackVars);

enum { THROW_PATH_STRAIGHT_DROP = 0, THROW_PATH_ARC = 4 };

typedef struct {
    u32 thrownElement; /* straight drop only: what throwing the object away returns */
    ArcStepResult arc; /* arc path only: what the arc step returns */
    bool tookArc;      /* the arc path also defines the carry and overflow below */
    bool carry;
    bool overflow;
} ThrowResult;

static ThrowResult throw_object_by_ai_attack(BattleObject *object, AIAttackVars *attackVars) {
    ThrowResult result = {0};
    u32 hitElement = attackVars->AttackStep;

    switch (hitElement) {
    case THROW_PATH_STRAIGHT_DROP:
        result.thrownElement = throw_object_away(object, (Rec_throw_object_away_ai_vars *)attackVars);
        break;
    case THROW_PATH_ARC: {
        u32 timer;

        result.arc = step_arc_motion(object, attackVars);
        result.tookArc = true;
        /* flags of the step timer's decrement */
        timer = result.arc.timerBefore;
        result.carry = timer >= 1;
        result.overflow = (((timer ^ 1) & (timer ^ (timer - 1))) >> 31) != 0;
        break;
    }
    default: /* past the handler table: out of domain */
        break;
    }
    return result;
}

/* battle_throwObjectByAiAttack(r5 = object, r7 = attack vars) -> registers and flags as left by the handler */
Next battle_throwObjectByAiAttack(void) {
    u32 entry_r4 = R4, entry_r6 = R6;
    ThrowResult result = throw_object_by_ai_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = entry_r4, R6 = entry_r6;
    R0 = result.arc.r0 | result.thrownElement;
    R1 = result.arc.r1 | (R1 & ~-(u32)result.tookArc);
    SET_FLAGS_NZ(R0);
    cpu.c = (result.tookArc & result.carry) | (!result.tookArc & CARRY_FLAG()),
    cpu.v = (result.tookArc & result.overflow) | (!result.tookArc & OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_throwObjectAway ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(BattleObject *battle_object);
/* generated wrapper: battle_ClearObjectCollisionResult_801A5E2 calls its typed function clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2 directly (C values, no guest registers) */
static inline void call_battle_ClearObjectCollisionResult_801A5E2_battle_throwObjectAway(BattleObject *battle_object) {
    clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(battle_object);
}

void battle_resetCollisionState(BattleObject *battleObject);
/* generated wrapper: battle_resetCollisionState_80101C4 calls its typed function battle_resetCollisionState directly (C values, no guest registers) */
static inline void call_battle_resetCollisionState_80101C4_battle_throwObjectAway(BattleObject *battleObject) {
    battle_resetCollisionState(battleObject);
}

void clear_AI_data_and_barrier(BattleObject *battleObject);
/* generated wrapper: battle_clearAIDataAndBarrier_801A7F4 calls its typed function clear_AI_data_and_barrier directly (C values, no guest registers) */
static inline void call_battle_clearAIDataAndBarrier_801A7F4_battle_throwObjectAway(BattleObject *battleObject) {
    clear_AI_data_and_barrier(battleObject);
}

void request_battle_end(void);
/* generated wrapper: battle_setPendingBattleEndAction1_800AAE8 calls its typed function request_battle_end directly (C values, no guest registers) */
static inline void call_sub_800AAE8(void) {
    request_battle_end();
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
SlotReleaseResult release_slot_by_value(u32 value);
RemoveActorScan remove_alive_actor(u32 actor_id);
u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);

enum {
    NO_CHIP = 0xFFFF,
    THROW_DISTANCE_X = 0xF00000, /* 240 pixels in 16.16 fixed point */
    THROW_FRAMES = 0x28,
    THROWN_ATTACK_STEP = 4
};

#define THROW_GRAVITY_battle_throwObjectAway 0xFFFF8000u /* -0.5 pixels per frame squared, 16.16 fixed point */

/* Throw an object away from its panel: clear its collision and battle links,
 * then launch it toward the target with computed throw speeds.
 * Stores the launch speeds in *speeds and returns the attack step. */
static u32 launch_object_away(BattleObject *object, Rec_throw_object_away_ai_vars *ai_vars, ThrowSpeeds *speeds) {
    u32 status_slot;
    u32 status_slots_remaining;

    /* Release the object from collision, AI, and battle lists. */
    clear_collision_region_object_clearCollisionRegion(object);
    call_battle_ClearObjectCollisionResult_801A5E2_battle_throwObjectAway(object);
    call_battle_resetCollisionState_80101C4_battle_throwObjectAway(object);
    release_slot_by_value((uintptr_t)object);

    /* Clear chip-held state: no chips held, no chip selected, no related object. */
    object->ChipsHeld = 0;
    object->Chip = NO_CHIP;
    object->RelatedObject1Ptr = NULL;

    call_battle_clearAIDataAndBarrier_801A7F4_battle_throwObjectAway(object);
    remove_alive_actor((uintptr_t)object);
    release_matching_slot((uintptr_t)object, &status_slot, &status_slots_remaining);
    call_sub_800AAE8();

    /* Work out the landing point: the panel position, shifted by the throw
     * distance against the facing direction. */
    u32 facing_offset = THROW_DISTANCE_X * front_direction_of(object).facing_multiplier;
    PanelPos_object_getCoordinatesForPanels panel_position = panel_to_screen_coords(object->PanelX, object->PanelY);
    u32 target_x = panel_position.x - facing_offset;
    u32 target_y = panel_position.y;

    /* Set the airborne timer, then compute the throw arc from the object's position. */
    ai_vars->StepTimer = THROW_FRAMES;
    *speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&object->X, target_x, target_y, 0, THROW_FRAMES,
                               THROW_GRAVITY_battle_throwObjectAway);

    object->XVelocity = speeds->x;
    object->ZVelocity = speeds->z;

    ai_vars->StepAndInitFlag = THROWN_ATTACK_STEP;
    return THROWN_ATTACK_STEP;
}

/* Throw an object away; returns the attack step it now has. */
u32 throw_object_away(BattleObject *object, Rec_throw_object_away_ai_vars *ai_vars) {
    ThrowSpeeds speeds;
    return launch_object_away(object, ai_vars, &speeds);
}

/* battle_throwObjectAway: r5 = object, r7 = AI attack vars. */
Next battle_throwObjectAway(void) {
    ThrowSpeeds speeds;
    launch_object_away(G(BattleObject, R5), G(Rec_throw_object_away_ai_vars, R7), &speeds);
    RETURN_TO_CALLER();
}

/* ── battle_stepArcMotion ── */
#define ARC_GRAVITY_PER_FRAME   0xFFFF8000u /* -0.5 in 16.16 fixed point */
#define ARC_OBJECT_FLAG_VISIBLE 0x02

/* Move a battle object one frame along its arc; destroy it when the step timer runs out.
 * The result holds, in order: the value left by the timer or destroy step, the new Z velocity
 * (or the visible flag bit on destroy), and the timer before its decrement. */
ArcStepResult step_arc_motion(BattleObject *object, AIAttackVars *attackVars) {
    u32 xVelocity = object->XVelocity;
    u32 x = object->XCoord;
    object->XCoord = x + xVelocity;

    u32 zVelocity = object->ZVelocity;
    u32 z = object->ZCoord;
    object->ZCoord = z + zVelocity;

    zVelocity += ARC_GRAVITY_PER_FRAME;
    object->ZVelocity = zVelocity;

    u32 timerBefore = attackVars->StepTimer;
    u32 timer = timerBefore - 1;
    attackVars->StepTimer = timer;

    if (timer == 0) {
        u32 flags = object->Flags;
        object->Flags = flags & ~OBJECT_FLAG_VISIBLE;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

        return (ArcStepResult){CUR_STATE_DESTROY, ARC_OBJECT_FLAG_VISIBLE, timerBefore};
    }

    return (ArcStepResult){timer, zVelocity, timerBefore};
}

Next battle_stepArcMotion(void) {
    ArcStepResult result = step_arc_motion(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackByType ── */
/* the handlers of off_810E590 (typed functions, called directly) */
CommitPanelResult commit_target_panel(BattleObject *battleObject, AIAttackVars *attackVars);
AiAttack810E5F4Result tick_windup_then_wait_anim(u32 lastValue, u32 spriteAddress, u32 soundParam,
                                                 BattleObject *battleObj, AIAttackVars *aiVars);
void step_attack_timer_sub_810E63C(BattleObject *battleObject, AIAttackVars *aiVars);
void charged_panel_strike_update(BattleObject *obj, AIAttackVars *attackVars, u32 soundParam);
void reset_attack_step_and_timer(AIAttackVars *attack_vars);
void tick_step_timer_then_set_elements(AIAttackVars *attackVars);
void move_object_to_target_panel(BattleObject *object, AIAttackVars *vars);
void exit_attack_state_after_delay(AIAttackVars *attack, bool keep_animation, BattleObject *object);
/* Selectors of off_810E590 (a byte offset; the ROM words, in order: 0x0810e5b1, 0x0810e5f5, 0x0810e63d, 0x0810e667, 0x0810e6d3, 0x0810e6e3, 0x0810e6f7, 0x081097b5). */
enum {
    RUN_SUB_810E5B0 = 0,
    RUN_AI_ATTACK_TICK_WINDUP_THEN_WAIT_ANIM_810E5F4 = 4,
    RUN_SUB_810E63C = 8,
    RUN_AI_CHARGED_PANEL_STRIKE_UPDATE = 12,
    RUN_AI_RESET_ATTACK_STEP_AND_TIMER = 16,
    RUN_AI_ATTACK_TICK_STEP_TIMER_AND_ARM_HIT_810E6E2 = 20,
    RUN_SUB_810E6F6 = 24,
    RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFFTER_DELAY_81097B4_OFF_810E590 = 28,
};

/* Run this frame's update for the current attack. The AttackStep byte of the attack
 * variables selects the handler: it is a byte offset into the table of code pointers. */
static void dispatch_attack_by_type(AIAttackVars *attackVars, BattleObject *battleObject, u32 soundParam,
                                    u32 spriteAddress) {
    u32 tableOffset = attackVars->AttackStep;

    switch (tableOffset) {
    case RUN_SUB_810E5B0:
        commit_target_panel(battleObject, attackVars);
        break;
    case RUN_AI_ATTACK_TICK_WINDUP_THEN_WAIT_ANIM_810E5F4:
        /* the first value is the handler's address, which the original leaves in its register */
        tick_windup_then_wait_anim(off_810E590[RUN_AI_ATTACK_TICK_WINDUP_THEN_WAIT_ANIM_810E5F4 / sizeof(*off_810E590)],
                                   spriteAddress, soundParam, battleObject, attackVars);
        break;
    case RUN_SUB_810E63C:
        step_attack_timer_sub_810E63C(battleObject, attackVars);
        break;
    case RUN_AI_CHARGED_PANEL_STRIKE_UPDATE:
        charged_panel_strike_update(battleObject, attackVars, soundParam);
        break;
    case RUN_AI_RESET_ATTACK_STEP_AND_TIMER:
        reset_attack_step_and_timer(attackVars);
        break;
    case RUN_AI_ATTACK_TICK_STEP_TIMER_AND_ARM_HIT_810E6E2:
        tick_step_timer_then_set_elements(attackVars);
        break;
    case RUN_SUB_810E6F6:
        move_object_to_target_panel(battleObject, attackVars);
        break;
    case RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFFTER_DELAY_81097B4_OFF_810E590:
        exit_attack_state_after_delay(attackVars, true, battleObject);
        break;
    default: /* out of domain: byte offset 32 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ca8b5f0) */
        break;
    }
}

/* ai_dispatchAttackByType(r7 = AI attack vars); r2, r5 and r6 pass through to the handler */
Next ai_dispatchAttackByType(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    dispatch_attack_by_type(G(AIAttackVars, R7), G(BattleObject, R5), R2, R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_810E5B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_sub_810E5B0(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_810E5B0(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_810E5B0(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

void spawn_panel_effect_for_side(u32 panelColumn, u32 panelRow, BattleObject *battleObject);
BattleObject *spawn_panel_hit_effect(u32 panelX, u32 panelY, BattleObject *object);
RegenSpawnValues spawn_regen_effect(BattleObject *object, u32 second, u32 fourth);

/* Commit an attack's target panel: reserve and show the panel, move the object
 * onto the target panel stored on it, then spawn the hit and regen effects.
 * The attack vars are reset for the next step. */

CommitPanelResult commit_target_panel(BattleObject *battleObject, AIAttackVars *attackVars) {
    /* Reserve and show the panel the object is standing on. */
    call_object_reservePanel_sub_810E5B0(battleObject->PanelX, battleObject->PanelY, (ObjectHeader *)battleObject);
    spawn_panel_effect_for_side(battleObject->PanelX, battleObject->PanelY, battleObject);

    /* Move the object onto the target panel stored on the object. */
    u32 targetX = battleObject->ExtraByte77;
    u32 targetY = battleObject->ExtraByte78;
    attackVars->TargetPanelX = targetX;
    battleObject->PanelX = targetX;
    attackVars->TargetPanelY = targetY;
    battleObject->PanelY = targetY;
    call_object_setCoordinatesFromPanels_sub_810E5B0(battleObject);
    call_object_updateCollisionPanels_sub_810E5B0(battleObject);

    /* Spawn the hit effect on the (new) panel. */
    u32 panelColumn = battleObject->PanelX;
    u32 panelRow = battleObject->PanelY;
    spawn_panel_hit_effect(panelColumn, panelRow, battleObject);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;

    /* Spawn the regen effect at height 0; the caller sees its second value. */
    RegenSpawnValues regen = spawn_regen_effect(battleObject, panelRow, 0);

    /* Reset the attack vars for the next step. */
    attackVars->AttackStep = AI_ATTACK_STEP_START;
    attackVars->StepInitialized = 0;

    CommitPanelResult result = {regen.second};
    return result;
}

Next sub_810E5B0(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    CommitPanelResult out = commit_target_panel(G(BattleObject, object), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickWindupThenWaitAnim_810E5F4 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* Windup/attack state machine for one battle AI attack.
 * Counts down the windup timer. When it runs out, plays the attack sound and
 * switches the object to the waiting animation. In the next phase, once the current
 * animation reports its ready frame, starts the attack timer and clears the windup state. */

#define SFX_ATTACK_WINDUP_END 0x184 /* 0x85 + 0xFF in the original */

enum {
    SPRITE_FRAME_READY = 0x80,       /* bit 7 of the frame's attribute flags */
    EXTRA_VARS_STATE_WINDUP_OVER = 8 /* state given to the extra-vars sub-object */
};

/* Windup timer ran out: start the attack sound and switch to the waiting animation.
 * If the object has an extra-vars sub-object, tell it that the windup is over.
 * Returns the animation number, or the sub-object's new state if there is one. */
static u32 start_attack_after_windup(BattleObject *battleObj, u32 soundParam, AIAttackVars *aiVars) {
    u32 lastValue;

    aiVars->StepInitialized = 1;
    play_sound_effect(SFX_ATTACK_WINDUP_END, soundParam);

    battleObj->CurAnim = CUR_ANIM_ANIM_WAIT;
    lastValue = CUR_ANIM_ANIM_WAIT;

    Rec_start_attack_after_windup_extraVars *extraVars =
        (Rec_start_attack_after_windup_extraVars *)battleObj->ExtraBytes64;
    if (extraVars != NULL) {
        extraVars->unk_10 = EXTRA_VARS_STATE_WINDUP_OVER;
        lastValue = EXTRA_VARS_STATE_WINDUP_OVER;
    }
    return lastValue;
}

/* Attack is waiting on its animation: once it reaches its ready frame,
 * switch to the next animation, load the attack timer, and clear the windup state.
 * The last value is the ready-frame bit whether or not the frame has been reached. */
static AiAttack810E5F4Result wait_for_windup_frame(BattleObject *battleObj, AIAttackVars *aiVars) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)battleObj);
    AiAttack810E5F4Result result = {SPRITE_FRAME_READY, (uintptr_t)frame.sprite};

    if ((frame.attr_flags & SPRITE_FRAME_READY) == 0) {
        return result;
    }

    battleObj->CurAnim = CUR_ANIM_DESPAWN;
    aiVars->StepTimer = aiVars->Unk_32;
    aiVars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    aiVars->StepInitialized = 0;
    return result;
}

/* The last value and sprite address passed in are handed back unchanged on the paths
 * that do not produce new ones. */
AiAttack810E5F4Result tick_windup_then_wait_anim(u32 lastValue, u32 spriteAddress, u32 soundParam,
                                                 BattleObject *battleObj, AIAttackVars *aiVars) {
    if (aiVars->StepInitialized == 0) {
        AiAttack810E5F4Result result = {lastValue, spriteAddress};
        s32 remaining = aiVars->StepTimer - 1;
        aiVars->StepTimer = remaining;

        if (remaining >= 0) {
            return result;
        }

        result.last_value = start_attack_after_windup(battleObj, soundParam, aiVars);
        return result;
    }

    return wait_for_windup_frame(battleObj, aiVars);
}

Next aiAttack_tickWindupThenWaitAnim_810E5F4(void) {
    AiAttack810E5F4Result result = tick_windup_then_wait_anim(R1, R3, R2, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810E63C ── */
void blink_object_panel(BattleObject *obj);

enum {
    LINKED_OBJECT_ATTACK_ANIM_sub_810E63C = 9 /* animation given to the linked object when the step ends */
};

/* sub_810E63C: AI attack step timer. Counts down the attack's step timer. When it has already run out,
 * switches the battle object to the attack start animation, changes the linked object's animation if
 * there is one, reloads the timer from AiAttackParam, moves to the next phase and clears the attack
 * element. The object's panel blinks every frame. */
void step_attack_timer_sub_810E63C(BattleObject *battleObject, AIAttackVars *aiVars) {
    if (aiVars->StepTimer-- == 0) {
        battleObject->CurAnim = CUR_ANIM_ATTACK_START;

        if (battleObject->ExtraObject64 != NULL) {
            battleObject->ExtraObject64->CurAnim = LINKED_OBJECT_ATTACK_ANIM_sub_810E63C;
        }

        aiVars->StepTimer = aiVars->AiAttackParam;
        aiVars->AttackStep = AI_ATTACK_STEP_INTRO;
        aiVars->StepInitialized = 0;
    }
    blink_object_panel(battleObject);
}

Next sub_810E63C(void) {
    step_attack_timer_sub_810E63C(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargedPanelStrikeUpdate ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result);
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void blink_object_panel(BattleObject *obj);

enum {
    STRIKE_STEP = 8,                   /* step timer value on which the strike lands */
    STRIKE_REGION_ELEMENT = 2,         /* element of the damaging collision region */
    STRIKE_REGION_PARAMS = 0x0405FF10, /* word at byte_810E7A8 */
    STRIKE_REGION_COLORS = 3,          /* region color setting of the collision region */
    STRIKE_PANEL_EFFECT = 0x32,        /* effect shown on the struck panel */
    STRIKE_PANEL_EFFECT_SPEC = 0x10,   /* panel selection spec of that effect */
    CHARGE_SOUND_CYCLE = 4,            /* update on which the sound plays */
    SOUND_CHARGED_STRIKE = 0x185,
    ATTACK_STEP_AFTER_DONE = 0x10
};

/* Hit the object's own panel, show the panel effect and release the charge effect.
 * Returns the value the panel effects leave behind, which the sound effect later receives. */
static u32 charged_panel_strike_hit(BattleObject *obj, AIAttackVars *attackVars) {
    spawn_collision_region_impl(obj->PanelX, obj->PanelY, STRIKE_REGION_ELEMENT, 0, STRIKE_REGION_PARAMS, obj,
                                attackVars->DamageAndExtraDamage, STRIKE_REGION_COLORS);

    u32 side = obj->Alliance ^ obj->DirectionFlip;
    PanelEffectsResult effects;
    spawn_panel_effects(obj->PanelX, obj->PanelY, STRIKE_PANEL_EFFECT, STRIKE_PANEL_EFFECT_SPEC, side, 0, &effects);
    set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(obj->ExtraObject64, effects.panelY);
    obj->ExtraWord64 = 0;

    return effects.effectOrRequired;
}

/* Per-frame update of the charged panel strike attack.
 * soundParam is only forwarded to the sound effect, unless the strike replaces it. */
void charged_panel_strike_update(BattleObject *obj, AIAttackVars *attackVars, u32 soundParam) {
    if (attackVars->StepTimer == STRIKE_STEP) {
        soundParam = charged_panel_strike_hit(obj, attackVars);
    }

    if (++attackVars->ChargeCycles == CHARGE_SOUND_CYCLE) {
        play_sound_effect(SOUND_CHARGED_STRIKE, soundParam);
    }

    /* Count down; once the timer runs out, reset the charge count and elements. */
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer < 0) {
        attackVars->ChargeCycles = 0;
        attackVars->AttackStep = ATTACK_STEP_AFTER_DONE;
        attackVars->StepInitialized = 0;
    }

    blink_object_panel(obj);
}

/* ai_chargedPanelStrikeUpdate(r5 = battle object, r7 = AI attack vars, r2 = sound argument)
 * The callees can leave r4, r6 and r7 different, so they are saved and restored here. */
Next ai_chargedPanelStrikeUpdate(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    charged_panel_strike_update(G(BattleObject, R5), G(AIAttackVars, savedR7), R2);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_resetAttackElementAndTimer ── */
/* Value written to the attack step when an attack's element is reset. */
#define RESET_ATTACK_STEP 0x14

/* Restart the step timer from the attack's duration and reset the attack's
 * element fields. */
void reset_attack_step_and_timer(AIAttackVars *attack_vars) {
    u16 duration = attack_vars->AttackDuration;

    attack_vars->StepTimer = duration;
    attack_vars->AttackStep = RESET_ATTACK_STEP;
    attack_vars->StepInitialized = 0;
}

/* ai_resetAttackElementAndTimer(r7 = AI attack vars) */
Next ai_resetAttackElementAndTimer(void) {
    reset_attack_step_and_timer(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickStepTimerAndArmHit_810E6E2 ── */
/* Attack step value written when the step timer runs out. */
#define HIT_ELEMENT_ARMED 0x18

/* Count down the attack's step timer; on the frame it reaches zero,
 * arm the attack step and clear the step-initialized flag. */
void tick_step_timer_then_set_elements(AIAttackVars *attackVars) {
    if (--attackVars->StepTimer != 0) {
        return;
    }

    attackVars->AttackStep = HIT_ELEMENT_ARMED;
    attackVars->StepInitialized = 0;
}

/* aiAttack_tickStepTimerAndArmHit_810E6E2(r7 = AI attack vars) */
Next aiAttack_tickStepTimerAndArmHit_810E6E2(void) {
    tick_step_timer_then_set_elements(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810E6F6 ── */
void spawn_panel_effect_for_side(u32 panelColumn, u32 panelRow, BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
BattleObject *spawn_panel_hit_effect(u32 panelX, u32 panelY, BattleObject *object);

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_810E6F6(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

enum {
    PANEL_MOVE_ATTACK_STEP = 0x1C /* attack step the attack is left with after the move */
};

/* Moves the object onto its target panel, spawns the panel effects, releases the
 * panel reservations, and resets the attack variables. */
void move_object_to_target_panel(BattleObject *object, AIAttackVars *vars) {
    spawn_panel_effect_for_side(object->PanelX, object->PanelY, object);

    /* Copy the target panel (held in the object's extra bytes) into the object's panel and the attack vars. */
    u32 targetX = object->ExtraByte75;
    u32 targetY = object->ExtraByte76;
    vars->TargetPanelX = targetX;
    object->PanelX = targetX;
    vars->TargetPanelY = targetY;
    object->PanelY = targetY;

    call_object_setCoordinatesFromPanels_sub_810E6F6(object);
    update_collision_panels_object_updateCollisionPanels(object);

    /* Hit effect at the new panel. */
    spawn_panel_hit_effect(object->PanelX, object->PanelY, object);

    /* Release the reservations on the object's new panel and on the second panel held in its extra bytes. */
    call_object_removePanelReserve(object->PanelX, object->PanelY, (uintptr_t)object);
    call_object_removePanelReserve(object->ExtraByte77, object->ExtraByte78, (uintptr_t)object);

    /* Reload the step timer, clear the extra variable and set the elements. */
    vars->StepTimer = vars->ScratchVar;
    object->ExtraWord7c = 0;
    vars->AttackStep = PANEL_MOVE_ATTACK_STEP;
    vars->StepInitialized = 0;
}

/* sub_810E6F6(r5 = object, r7 = attack vars); r4 and r5 are kept across the callees. */
Next sub_810E6F6(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    move_object_to_target_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelHitEffect ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Effect id for the panel hit; the object's facing bits are OR'd into the spawn parameter. */
#define PANEL_HIT_EFFECT_ID 0x15

/* The panel hit effect is spawned at ground level. */
enum { PANEL_HIT_EFFECT_HEIGHT = 0 };

/* Spawn the panel hit effect on the panel at (panelX, panelY) for an object.
 * The effect variant comes from the object's alliance XOR direction flip, in bits 8..15. */
BattleObject *spawn_panel_hit_effect(u32 panelX, u32 panelY, BattleObject *object) {
    /* Read the facing before the panel lookup, as the original does. */
    u32 facingBits = (object->Alliance ^ object->DirectionFlip) << 8;

    /* Convert the panel position to screen coordinates. */
    PanelPos_object_getCoordinatesForPanels screen = panel_to_screen_coords(panelX, panelY);

    return spawn_effect_object_0(screen.x, screen.y, PANEL_HIT_EFFECT_HEIGHT, PANEL_HIT_EFFECT_ID | facingBits);
}

/* battle_spawnPanelHitEffect(r0 = panel X, r1 = panel Y, r5 = object) -> r0 = effect object, r3 = spawn height */
Next battle_spawnPanelHitEffect(void) {
    u32 entryR4 = R4, entryR5 = R5;
    R0 = (u32)(uintptr_t)spawn_panel_hit_effect(R0, R1, G(BattleObject, R5));
    R3 = PANEL_HIT_EFFECT_HEIGHT;
    R4 = entryR4;
    R5 = entryR5;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── spawn_panelEffectForSide ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Spawn an effect object at a field panel, tagged with the source object's side.
 * The side bit is (Alliance ^ DirectionFlip), placed above the base effect parameters.
 * The effect appears at the panel's screen coordinates with zero height. */
enum { PANEL_EFFECT_BASE_PARAMS = 0x14, PANEL_EFFECT_SIDE_SHIFT = 8 };

void spawn_panel_effect_for_side(u32 panelColumn, u32 panelRow, BattleObject *battleObject) {
    u32 alliance = battleObject->Alliance;
    u32 directionFlip = battleObject->DirectionFlip;
    u32 sideBits = (alliance ^ directionFlip) << PANEL_EFFECT_SIDE_SHIFT;

    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(panelColumn, panelRow);

    spawn_effect_object_0(coords.x, coords.y, 0, PANEL_EFFECT_BASE_PARAMS | sideBits);
}

/* spawn_panelEffectForSide: r0 r1 = panel column and row, r5 = battle object.
 * The original restores r4 and r5 to their entry values, so hold them across the call. */
Next spawn_panelEffectForSide(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    spawn_panel_effect_for_side(R0, R1, G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnTetheredAuxObject_810E81E ── */
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);

void set_object_extra_flag_sub_80C407C(BattleObject *object);
/* generated wrapper: battleObject_setExtraVar10_80C407C calls its typed function set_object_extra_flag_sub_80C407C directly (C values, no guest registers) */
static inline void call_sub_80C407C(BattleObject *object) {
    set_object_extra_flag_sub_80C407C(object);
}

/* aiAttack_spawnTetheredAuxObject_810E81E: spawn an owned auxiliary object (pool constant 0x12D10),
 * give it this object's alliance as its direction flip, run its setup, then clear this object's tether
 * byte and extra-vars slot. */

enum {
    TETHERED_AUX_SPAWN_PARAM = 0x12D10 /* fifth spawn parameter used by this attack */
};

/* Returns the spawn result, whose leftover values the caller of this attack can see. */
static SpawnOwnedResult spawn_tethered_aux_object(BattleObject *self) {
    SpawnOwnedResult spawn = spawn_owned_object54(0, 0, 0, 1, TETHERED_AUX_SPAWN_PARAM, self);
    BattleObject *spawned = spawn.object;

    self->ExtraWord60 = (uintptr_t)spawned;
    spawned->DirectionFlip = self->Alliance;

    call_sub_80C407C(spawned);

    /* Clear the tether byte and the extra-vars slot. */
    self->ExtraByte74 = 0;
    self->ExtraWord7c = 0;

    return spawn;
}

/* aiAttack_spawnTetheredAuxObject_810E81E: r5 = owner object, r4 preserved. */
Next aiAttack_spawnTetheredAuxObject_810E81E(void) {
    SpawnOwnedResult spawn = spawn_tethered_aux_object(G(BattleObject, R5));
    R3 = spawn.third_param;
    RETURN_TO_CALLER();
}

/* ── battle_regenEnemyUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isPaused_result_battle_regenEnemyUpdate;
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline call_battle_isPaused_result_battle_regenEnemyUpdate call_battle_isPaused_battle_regenEnemyUpdate(void) {
    BattlePauseQuery result = query_battle_paused();
    return (call_battle_isPaused_result_battle_regenEnemyUpdate){(u32)(uintptr_t)result.game_state, result.paused == 0};
}

u32 battle_time_stop_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isTimeStop_result_battle_regenEnemyUpdate;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battle_regenEnemyUpdate call_battle_isTimeStop_battle_regenEnemyUpdate(
    void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battle_regenEnemyUpdate){4, result == 0};
}

RegenSpawnValues spawn_regen_effect(BattleObject *object, u32 second, u32 fourth);
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);

/* battle_regenEnemyUpdate: 0810E854-0810E8DA THUMB, bn6f asm32.s:1921
 *
 * Regen for an enemy object. While the battle is not paused or time-stopped,
 * a regen timer counts up to 4. Then the enemy heals 1 HP per tick, or the
 * timer resets. Once the regen gate is clear, the HP band picks an animation
 * and an effect from a table in ROM.
 */

enum {
    REGEN_PERIOD_FRAMES = 4,
    HEALTHY_HP_ABOVE = 0x50,
    HURT_HP_ABOVE = 0x1E,
    ANIM_LEVEL_HEALTHY = 0,
    ANIM_LEVEL_HURT = 1,
    ANIM_LEVEL_CRITICAL = 2,
    ANIM_ENTRY_BYTES = 2,
    NO_EFFECT = 0xFF
};

/* HP bands for the regen animation. */
static u32 regen_anim_level(u16 hp) {
    if (hp > HEALTHY_HP_ABOVE) {
        return ANIM_LEVEL_HEALTHY;
    }
    if (hp > HURT_HP_ABOVE) {
        return ANIM_LEVEL_HURT;
    }
    return ANIM_LEVEL_CRITICAL;
}

/* Advance the regen timer for an enemy that is neither paused nor time-stopped.
 * Until the period is reached the timer just counts up. Then it is cleared, and
 * an enemy with HP below max gains 1 HP. Returns the max HP on the healing
 * path, otherwise the leftover value unchanged. */
static u32 tick_regen_timer(BattleObject *enemy, u32 leftover) {
    u32 timer = enemy->ExtraWord70 + 1;
    if ((s32)timer < REGEN_PERIOD_FRAMES) {
        enemy->ExtraWord70 = timer;
        return leftover;
    }

    u16 hp = enemy->HP;
    if (hp == 0) {
        enemy->ExtraWord70 = 0;
        return leftover;
    }

    u16 maxHp = enemy->MaxHP;
    if (hp < maxHp) {
        enemy->HP = hp + 1;
    }
    enemy->ExtraWord70 = 0;
    return maxHp;
}

regen_enemy_result regen_enemy_update(BattleObject *enemy) {
    /* The value the last step leaves behind, which the caller receives. */
    u32 leftover;

    /* Skip the timer while paused or time-stopped. */
    call_battle_isPaused_result_battle_regenEnemyUpdate paused = call_battle_isPaused_battle_regenEnemyUpdate();
    leftover = paused.value;
    if (paused.z) {
        call_battle_isTimeStop_result_battle_regenEnemyUpdate stopped =
            call_battle_isTimeStop_battle_regenEnemyUpdate();
        leftover = stopped.value;
        if (stopped.z) {
            leftover = tick_regen_timer(enemy, leftover);
        }
    }

    /* Animation and effect only run while the regen gate is clear. */
    if (enemy->ExtraWord7c == 0) {
        u16 hp = enemy->HP;
        u32 level = regen_anim_level(hp);
        leftover = level;

        /* At 0 HP there is nothing to play. */
        if (hp != 0) {
            /* One {animation, effect animation} pair per level. */
            const Rec_byte_810E8D4 *entry = &byte_810E8D4[level];
            u8 anim = entry->unk_00;
            u8 effectAnim = entry->unk_01;
            leftover = level * ANIM_ENTRY_BYTES + 1;

            enemy->CurAnim = anim;

            /* The effect object attached to this enemy, if any. */
            BattleObject *effect = enemy->ExtraObject64;

            if (effectAnim == NO_EFFECT) {
                /* No effect: stop the attached effect object. */
                if (effect != NULL) {
                    leftover = set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(effect, leftover);
                    enemy->ExtraWord64 = 0;
                }
            } else if (effect != NULL) {
                effect->CurAnim = effectAnim;
            } else {
                RegenSpawnValues spawned = spawn_regen_effect(enemy, leftover, effectAnim);
                leftover = spawned.second;
            }
        }
    }

    regen_enemy_result result = {leftover};
    return result;
}

/* battle_regenEnemyUpdate(r5 = enemy object) -> r1 */
Next battle_regenEnemyUpdate(void) {
    u32 saved_r4 = R4;
    regen_enemy_result result = regen_enemy_update(G(BattleObject, R5));
    R1 = result.next_collision_accumulator;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_objectRunPhaseHandlerTable ── */
u32 object_read_flags(BattleObject *object);
u32 battle_time_stop_flag(void);
BattlePauseQuery query_battle_paused(void);
void dispatch_defeat_phase(BattleObject *object, u32 carried_value, u32 *checked_battle_flag, u32 *remaining);
void update_object_dispatch_phase(BattleObject *object, u32 handler_param_a, u32 handler_param_b);
void resetObjectForRegenStart(BattleObject *object);
u32 battle_object_anim_step(BattleObject *obj, AIData *aiData, u32 sound_param);
void tick_timer_then_advance_phase(BattleObject *obj);
void tick_battle_object(BattleObject *obj, AIData *aiData, u32 soundParam, u32 *helperValue, u32 *effectSpec);
u32 clear_record_and_reset_phase(BattleObject *battle_object);

enum { REGEN_OBJECT_DEFEATED = 0x40000000 /* object flag: run the defeat phases */ };

/* Selectors of off_810E914 (BattleObject.CurPhase, a byte offset; the ROM words, in order: 0x0810e929, 0x0810e97b, 0x0810e9b7, 0x0810e9d5, 0x0810ea3f) */
enum {
    REGEN_PHASE_RESET = 0x00,
    REGEN_PHASE_SPAWN_ANIM = 0x04,
    REGEN_PHASE_WAIT = 0x08,
    REGEN_PHASE_PANEL_HIT = 0x0C,
    REGEN_PHASE_DONE = 0x10
};

/* One frame of the phase that brings the object back. */
static void run_regen_phase(AIData *ai_data, BattleObject *object, u32 sound_param) {
    u32 helper_value = 0, effect_spec = 0; /* nothing reads what the panel hit leaves here */

    switch (object->CurPhase) {
    case REGEN_PHASE_RESET:
        resetObjectForRegenStart(object);
        break;
    case REGEN_PHASE_SPAWN_ANIM:
        battle_object_anim_step(object, ai_data, sound_param);
        break;
    case REGEN_PHASE_WAIT:
        tick_timer_then_advance_phase(object);
        break;
    case REGEN_PHASE_PANEL_HIT:
        tick_battle_object(object, ai_data, sound_param, &helper_value, &effect_spec);
        break;
    case REGEN_PHASE_DONE:
        clear_record_and_reset_phase(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* One frame of an object that can come back once: its defeat phases, or, while the battle runs, the phases that bring it
 * back, or after that the ordinary ones. The two parameters are for the phase handlers. */
static void run_object_with_regen(AIData *ai_data, BattleObject *object, u32 handler_param_a, u32 handler_param_b) {
    if (object_read_flags(object) & REGEN_OBJECT_DEFEATED) {
        u32 checked_battle_flag = 0, remaining = 0; /* not read after the call */
        dispatch_defeat_phase(object, 0, &checked_battle_flag, &remaining);
        return;
    }
    if (battle_time_stop_flag() || query_battle_paused().paused) {
        return;
    }
    if (object->ExtraWord68 != 0) {
        update_object_dispatch_phase(object, handler_param_a, handler_param_b);
    } else {
        run_regen_phase(ai_data, object, handler_param_a);
    }
}

Next battle_objectRunPhaseHandlerTable(void) {
    u32 ai_data = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_object_with_regen(G(AIData, ai_data), G(BattleObject, object), R2, R3);
    R4 = ai_data, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_resetForRegenStart_810E928 ── */
void clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(BattleObject *battle_object);
void battleObject_resetCollisionState(BattleObject *object);
void battle_resetCollisionState(BattleObject *battleObject_addr);
void clear_AI_data_and_barrier(BattleObject *battleObject_addr);
DispatchDestroyResult dispatch_destroy_events(BattleObject *dispatch_state);
void clear_alliance_target_slot_if_self(BattleObject *battle_object_addr);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 clear_flags_and_reset_status_timer(BattleObject *battleObject);
HitClearState clear_hit_state(BattleObject *object);
SlotReleaseResult release_slot_by_value(u32 value);
RegenSpawnValues spawn_regen_effect(BattleObject *object, u32 second, u32 fourth);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

/* battleObject_resetForRegenStart_810E928 (0810E928): reset an object's combat
 * state as it starts regenerating, then re-place it on its panel. */

#define REGEN_START_CLEAR_FLAGS 0x100C00 /* bitfield cleared by object_clearFlag */

void resetObjectForRegenStart(BattleObject *object) {
    /* Clear collision, hit and AI state left over from the previous life. */
    clear_collision_region_object_clearCollisionRegion(object);
    clear_object_collision_result_battle_ClearObjectCollisionResult_801A5E2(object);
    clear_flags_and_reset_status_timer(object);
    HitClearState hitState = clear_hit_state(object);
    battleObject_resetCollisionState(object);
    battle_resetCollisionState(object);
    SlotReleaseResult released = release_slot_by_value((uintptr_t)object);

    /* No chip held, and no related object. */
    object->ChipsHeld = 0;
    object->Chip = -1; /* no chip */
    object->RelatedObject1Ptr = NULL;

    /* Clear AI and destroy-event state, and drop any alliance target that is this object. */
    clear_AI_data_and_barrier(object);
    dispatch_destroy_events(object);
    clear_alliance_target_slot_if_self(object);
    spawn_regen_effect(object, hitState.flags2_update.collisionData, released.remaining);

    /* Re-reserve the object's panel at its stored position. */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    reserve_panel(panelX, panelY, (ObjectHeader *)object);

    /* Mark the object as initialized, clear its flags, and enter phase 4. */
    object->ExtraWord6c = 1;
    clear_object_flags(REGEN_START_CLEAR_FLAGS, object);
    object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

/* Thin adapter. The fourth output is left as the callees leave it. */
Next battleObject_resetForRegenStart_810E928(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    resetObjectForRegenStart(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickSpawnAnimPhase_810E97A ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 attr_flags;
    u32 value;
} call_sprite_getFrameParameters_result_sub_810E97A;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_sub_810E97A call_sprite_getFrameParameters_sub_810E97A(
    ObjectHeader *object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(object);
    return (call_sprite_getFrameParameters_result_sub_810E97A){result.attr_flags, (u32)(uintptr_t)result.sprite};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Battle-object animation step (battleObject_tickSpawnAnimPhase_810E97A).
 * First entry: mark the object initialized, play the start sound, switch to animation 3,
 * and set the extra-vars byte to 8.
 * Later entries: wait for sprite frame flag 0x80, then switch to animation 4 and load
 * the timer from the per-version byte table. */
enum {
    SFX_ANIM_START = 0x184, /* 0x85 + 0xFF in the original */
    FRAME_FLAG_READY = 0x80,
    ANIM_START = 3,
    ANIM_ACTIVE = 4,
    EXTRA_VARS_INIT = 8,
    PHASE_NEXT = 8
};

u32 battle_object_anim_step(BattleObject *obj, AIData *aiData, u32 sound_param) {
    if (obj->PhaseInitialized == 0) {
        /* First entry: mark initialized before the sound call, as the original does. */
        obj->PhaseInitialized = 1;

        play_sound_effect(SFX_ANIM_START, sound_param);

        obj->CurAnim = ANIM_START;

        Rec_battle_object_anim_step_extraVars *extraVars = (Rec_battle_object_anim_step_extraVars *)obj->ExtraBytes64;
        extraVars->unk_10 = EXTRA_VARS_INIT;

        return EXTRA_VARS_INIT;
    }

    /* Later entries: wait for the frame-ready flag before advancing. */
    call_sprite_getFrameParameters_result_sub_810E97A frame =
        call_sprite_getFrameParameters_sub_810E97A(((ObjectHeader *)obj));
    if ((frame.attr_flags & FRAME_FLAG_READY) == 0) {
        return FRAME_FLAG_READY;
    }

    obj->CurAnim = ANIM_ACTIVE;

    /* Timer comes from a per-version byte table. */
    u32 versionIndex = aiData->Version_16;
    obj->Timer = byte_810E7FC[versionIndex];
    obj->CurPhaseAndPhaseInitialized = PHASE_NEXT;

    return versionIndex;
}

Next battleObject_tickSpawnAnimPhase_810E97A(void) {
    u32 res = battle_object_anim_step(G(BattleObject, R5), G(AIData, R4), R2);
    RETURN_TO_CALLER();
}

/* ── battle_tickTimerThenAdvancePhase ── */
enum {
    /* value stored in byte 0x10 of the linked record when the timer expires */
    LINKED_STATE_TIMER_EXPIRED = 9
};

/* Count the object's timer down. When it runs out, switch to the attack-start animation, mark the
 * linked record (ExtraVars+4) as expired, restart the timer and move to the action phase. */
void tick_timer_then_advance_phase(BattleObject *obj) {
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer >= 0) {
        return;
    }

    obj->CurAnim = CUR_ANIM_ATTACK_START;

    Rec_tick_timer_then_advance_phase_linked *linked = (Rec_tick_timer_then_advance_phase_linked *)obj->ExtraBytes64;
    linked->unk_10 = LINKED_STATE_TIMER_EXPIRED;
    obj->Timer = BATTLE_OBJECT_TIMER_SPAWN_DELAY;
    /* halfword write: sets the phase and clears the phase-initialized byte */
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
}

Next battle_tickTimerThenAdvancePhase(void) {
    tick_timer_then_advance_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_countdownPanelHitPhase_810E9D4 ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result);
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void blink_object_panel(BattleObject *obj);

enum {
    PANEL_HIT_REGION_ELEMENT = 2,
    PANEL_HIT_REGION_SPAWN_PARAM = 0,
    PANEL_HIT_REGION_PROPERTIES = 0x482AFF10,
    PANEL_HIT_REGION_DAMAGE_FLAG = 0x800000,
    PANEL_HIT_REGION_COLORS = 3,
    PANEL_HIT_EFFECT = 0x32,
    PANEL_HIT_EFFECT_SPEC = 0x10,
    PANEL_HIT_EFFECT_LIST_ARG = 0,
    PANEL_HIT_WARNING_SOUND = 0x185
};

/* Per-frame step of a timed panel hit: counts the timer down, hits the panel at one
 * point of the countdown and plays a warning sound at another.
 * helperValue and effectSpec are updated as soon as the panel effects or the object
 * reset helper produce them, before the final panel blink, which may replace them.
 * soundParam is the value held on entry, replaced when the panel is hit. */
void tick_battle_object(BattleObject *obj, AIData *aiData, u32 soundParam, u32 *helperValue, u32 *effectSpec) {
    /* Spawn this panel's collision region and effects, then reset the held object's timer. */
    if (obj->Timer == BATTLE_OBJECT_TIMER_EIGHT_FRAME_STEP) {
        u32 panelX = obj->PanelX;
        u32 panelY = obj->PanelY;
        u32 version = aiData->Version_16;
        u32 damage = byte_810E7E4[version] | PANEL_HIT_REGION_DAMAGE_FLAG;

        spawn_collision_region_impl(panelX, panelY, PANEL_HIT_REGION_ELEMENT, PANEL_HIT_REGION_SPAWN_PARAM,
                                    PANEL_HIT_REGION_PROPERTIES, obj, damage, PANEL_HIT_REGION_COLORS);

        panelX = obj->PanelX;
        panelY = obj->PanelY;
        u32 side = obj->Alliance ^ obj->DirectionFlip;
        PanelEffectsResult effects;
        spawn_panel_effects(panelX, panelY, PANEL_HIT_EFFECT, PANEL_HIT_EFFECT_SPEC, side, PANEL_HIT_EFFECT_LIST_ARG,
                            &effects);
        soundParam = effects.effectOrRequired;
        *effectSpec = effects.specOrForbidden;
        *helperValue = effects.panelY;

        *helperValue = set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(obj->ExtraObject64, *helperValue);
        obj->ExtraWord64 = 0;
    }

    if (obj->Timer == BATTLE_OBJECT_TIMER_ATTACK_DELAY) {
        play_sound_effect(PANEL_HIT_WARNING_SOUND, soundParam);
    }

    /* Count down. When the timer runs out, reset the other held object and change phase. */
    u16 oldTimer = obj->Timer;
    obj->Timer = oldTimer - 1;
    if (oldTimer == 0) {
        *helperValue = set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(obj->ExtraObject60, *helperValue);
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_WAIT;
    }

    blink_object_panel(obj);
}

/* battleObject_countdownPanelHitPhase_810E9D4: thin adapter. The original preserves r4, r6 and r7,
 * so hold them across the call. */
Next battleObject_countdownPanelHitPhase_810E9D4(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    tick_battle_object(G(BattleObject, R5), G(AIData, R4), R2, &R1, &R3);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_clearRecordAndResetPhase ── */
u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);

/* Set the object's third extra-var word, release the object's slot in the four-slot status list, then
 * restart its phase state machine (current phase and "initialized" byte both back to 0).
 * Returns the remaining-slot count that the slot release reports. */
u32 clear_record_and_reset_phase(BattleObject *battle_object) {
    u32 slot, remaining;

    battle_object->ExtraWord68 = 1;
    release_matching_slot((uintptr_t)battle_object, &slot, &remaining);
    battle_object->CurPhaseAndPhaseInitialized = 0;
    return remaining;
}

Next battle_clearRecordAndResetPhase(void) {
    u32 remaining = clear_record_and_reset_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchSweepState ── */
u32 branch_script_on_actors_with_nonzero_param(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state,
                                               AIAttackVars *attack_vars, u32 previous_value);
void epilogue_return_to_caller(void);
void init_attack_sweep(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
void try_start_panel_reserve_attack(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state,
                                    AIAttackVars *attack_vars, u32 *search_panel_flags);

/* Byte offsets of the sweep steps in the handler table */
enum {
    SWEEP_STEP_CHECK_ACTORS = 0x0,
    SWEEP_STEP_IDLE = 0x4,
    SWEEP_STEP_INIT_ATTACK = 0x8,
    SWEEP_STEP_PANEL_RESERVE_ATTACK = 0xC
};

/* Run the current step of the AI's attack sweep.
 * ScriptId is a byte offset into the table of step handlers:
 * branch on actors, do nothing, start the sweep attack, or try to start a panel-reserve attack.
 * The three out-values receive what the step leaves for the caller; a step that
 * sets them itself (the sweep attack start) is not overwritten. */
static void dispatch_sweep_state(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state,
                                 AIAttackVars *attack_vars, u32 object_address, u32 *scratch_out, u32 *extra_out,
                                 u32 *object_out) {
    u32 script_id = ai_state->ScriptId;
    /* ROM jump table of sweep step handlers, indexed by byte offset */
    u32 handler = off_810EA60[script_id / sizeof(*off_810EA60)];

    switch (script_id) {
    case SWEEP_STEP_CHECK_ACTORS:
        *scratch_out = branch_script_on_actors_with_nonzero_param(ai_data, battle_obj, ai_state, attack_vars, handler);
        break;
    case SWEEP_STEP_IDLE:
        epilogue_return_to_caller();
        /* the (u32)(uintptr_t)handler's address is what remains for the caller */
        *scratch_out = handler;
        break;
    case SWEEP_STEP_INIT_ATTACK:
        init_attack_sweep(ai_data, battle_obj, ai_state, attack_vars);
        *object_out = object_address;
        break;
    case SWEEP_STEP_PANEL_RESERVE_ATTACK:
        try_start_panel_reserve_attack(ai_data, battle_obj, ai_state, attack_vars, extra_out);
        break;
    default:
        /* past the end of the table: out of domain */
        break;
    }
}

/* ai_dispatchSweepState(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) -> r1, r3, r5 */
Next ai_dispatchSweepState(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    u32 saved_r6 = R6, caller_return = LR;
    dispatch_sweep_state(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R5, &R1, &R3, &R5);
    R4 = saved_r4;
    R6 = saved_r6, LR = caller_return;
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_branchScriptOnActorsWithNonzeroParam ── */
/* ai_branchScriptOnActorsWithNonzeroParam: 0810EA70-0810EAA2 THUMB.
 * Counts up to a check on a per-actor counter in the battle object. Once it
 * reaches the check interval, it resets the counter and asks whether any enemy
 * actor has a nonzero param. If none does, it sets the object's own param and
 * jumps the AI to the move script; otherwise it jumps to the attack script.
 * Returns the sum of the params after a search, the counter's offset when the
 * interval is not reached, and the passed-in value when the AI is disabled. */

enum {
    TICKS_PER_ACTOR_CHECK = 3,
    TICK_COUNTER_OFFSET = 0x74, /* where the tick counter sits in the battle object */
    ACTOR_PARAM_OFFSET_ai_branchScriptOnActorsWithNonzeroParam = 0x7C, /* the param looked at on each enemy actor */
    ACTOR_SEARCH_SUM_SEED = 0x49,
    ACTOR_SEARCH_EXTRA_ARG = 0x4E
};

NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);

u32 branch_script_on_actors_with_nonzero_param(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state,
                                               AIAttackVars *attack_vars, u32 previous_value) {
    /* AI data version 0 means this script is disabled. */
    if (ai_data->Version_16 == 0) {
        return previous_value;
    }

    /* Not enough ticks yet: just jump to the attack script. */
    if (battle_obj->ExtraByte74 < TICKS_PER_ACTOR_CHECK) {
        ai_state->ScriptId = AI_SCRIPT_ATTACK;
        return TICK_COUNTER_OFFSET;
    }

    /* Reset the counter, then check the actors. */
    battle_obj->ExtraByte74 = 0;
    NonzeroParamSum found = find_nonzero_params(ACTOR_PARAM_OFFSET_ai_branchScriptOnActorsWithNonzeroParam,
                                                ACTOR_SEARCH_SUM_SEED, ACTOR_SEARCH_EXTRA_ARG, battle_obj);

    if (found.count == 0) {
        /* No actor matched: flag it and jump to the move script. */
        battle_obj->ExtraWord7c = 1;
        ai_state->ScriptId = AI_SCRIPT_MOVE;
    } else {
        ai_state->ScriptId = AI_SCRIPT_ATTACK;
    }
    return found.sum;
}

Next ai_branchScriptOnActorsWithNonzeroParam(void) {
    u32 ai_data = R4, ai_state = R6, attack_vars = R7, saved_r5 = R5;
    branch_script_on_actors_with_nonzero_param(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7),
                                               R1);
    R4 = ai_data;
    R6 = ai_state;
    R7 = attack_vars;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_sweepStateNoOp_810EAA2 ── */
/* ai_sweepStateNoOp_810EAA2: 0810EAA2-0810EAA6 THUMB, bn6f asm32.s:2275
 * Bare epilogue: pop {r4-r7,pc}. The saved r4-r7 are the values they already
 * hold, so nothing needs restoring. Control returns to the caller through lr. */
void epilogue_return_to_caller(void) {
    /* Nothing to do: the callee-saved registers are unchanged and the
     * return address is taken from lr by the adapter. */
}

Next ai_sweepStateNoOp_810EAA2(void) {
    epilogue_return_to_caller();
    RETURN_TO_CALLER();
}

/* ── ai_initAttackSweep ── */
u32 set_attack_zero(u32 attack, BattleObject *object);
MoveToPanelResult genericAI_movementRelated(BattleObject *object, AIAttackVars *vars);

enum {
    SWEEP_ATTACK_VARIANT_ai_initAttackSweep = 2,
    SWEEP_ATTACK_BOOST_ai_initAttackSweep = 0x14,
    SWEEP_TIMER_OR_CYCLES_ai_initAttackSweep = 0x15,
    SWEEP_VAR_WORD = 3,
    SWEEP_ATTACK_PARAM = 3,
    SWEEP_ACTION = 0x0B,
    SCRIPT_START = 0
};

/* Set up the AI's sweep attack: fill in the attack variables, switch the
 * object to the sweep action and restart the AI script from the beginning. */
void init_attack_sweep(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *vars) {

    object->ExtraByte74++; /* bumped each time this attack is set up */

    vars->PanelChooseCallback = A_battle_getObjPanelXy + 1;
    /* attack duration depends on the enemy's version */
    vars->AttackDuration = byte_810E804[ai_data->Version_16];
    vars->AttackVariant = SWEEP_ATTACK_VARIANT_ai_initAttackSweep;
    vars->AttackBoost2 = SWEEP_ATTACK_BOOST_ai_initAttackSweep;
    vars->TimerOrCycles = SWEEP_TIMER_OR_CYCLES_ai_initAttackSweep;
    vars->ScratchVarWord = SWEEP_VAR_WORD;
    vars->AiAttackParamWord = SWEEP_ATTACK_PARAM;

    set_attack_zero(SWEEP_ACTION, object);
    genericAI_movementRelated(object, vars);
    ai_state->ScriptId = SCRIPT_START;
}

/* ai_initAttackSweep(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) */
Next ai_initAttackSweep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7; /* the original pushes and pops r4-r7 and lr */
    u32 saved_r6 = R6;
    u32 saved_lr = LR;
    init_attack_sweep(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R6 = saved_r6; /* preserved for the caller */
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── ai_tryStartPanelReserveAttack ── */
PanelPick_ai_pickRandomPanelNearEnemyPanel pick_panel_near_enemy(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    ACTION_PANEL_RESERVE_ATTACK = 0xC, /* action started once a panel is reserved */
    ACTION_NO_PANEL_FALLBACK = 9       /* action started when no panel was found */
};

/* Start a panel-reserve attack if a free panel was found near the enemy panel,
 * otherwise schedule the fallback attack and a retry timer.
 * search_panel_flags receives the flags from the panel search before any later call. */
void try_start_panel_reserve_attack(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state,
                                    AIAttackVars *attack_vars, u32 *search_panel_flags) {
    PanelPick_ai_pickRandomPanelNearEnemyPanel pick = pick_panel_near_enemy(battle_obj);
    *search_panel_flags = pick.panel_flags;

    if (pick.row != 0) {
        /* Remember the panel we are reserving, then reserve it. */
        battle_obj->ExtraByte77 = pick.row;
        battle_obj->ExtraByte78 = pick.column;
        reserve_panel(pick.row, pick.column, (ObjectHeader *)battle_obj);

        /* Record the object's current panel as the start panel. */
        battle_obj->ExtraByte75 = battle_obj->PanelX;
        battle_obj->ExtraByte76 = battle_obj->PanelY;

        /* Look up this AI version's attack parameters. */
        u32 version = ai_data->Version_16;
        attack_vars->AiAttackParam = byte_810E80A[version];
        attack_vars->AttackDuration = byte_810E810[version];
        attack_vars->ScratchVar = byte_810E818[version];
        attack_vars->Unk_32 = byte_810E7FC[version];
        attack_vars->DamageAndExtraDamage = byte_810E7E4[version];

        /* Start the attack and stop the AI script. */
        set_attack_zero(ACTION_PANEL_RESERVE_ATTACK, battle_obj);
        ai_state->ScriptId = 0;
    } else {
        /* No panel found: clear the reserve and wait before retrying. */
        battle_obj->ExtraWord7c = 0;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
        ai_state->ScriptId = 0;
        set_attack_zero(ACTION_NO_PANEL_FALLBACK, battle_obj);
    }
}

/* ai_tryStartPanelReserveAttack(r4 = AI data, r5 = battle object, r6 = AI state,
 *                               r7 = attack vars) -> r3 */
Next ai_tryStartPanelReserveAttack(void) {
    u32 saved_r4 = R4;
    try_start_panel_reserve_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_regenSpawnEffectObject ── */
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);

/* The spawned effect, and the two spawn values this function's caller gets back. */
typedef struct {
    BattleObject *effect;
    u32 second;
    u32 fourth;
} call_battle_spawnOwnedObject54_result_battle_regenSpawnEffectObject;

static inline call_battle_spawnOwnedObject54_result_battle_regenSpawnEffectObject
call_battle_spawnOwnedObject54_battle_regenSpawnEffectObject(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                                             BattleObject *owner) {
    SpawnOwnedResult res = spawn_owned_object54(arg0, arg1, arg2, arg3, arg4, owner);
    return (call_battle_spawnOwnedObject54_result_battle_regenSpawnEffectObject){res.object, res.first_param,
                                                                                 res.third_param};
}

enum {
    REGEN_EFFECT_VARIANT = 7,     /* third spawn parameter for the regen effect */
    REGEN_EFFECT_PARAMS = 0x10D04 /* fifth spawn parameter for the regen effect */
};

/* The second and fourth spawn values, which the caller of this function gets back. */

/* Spawn the "regen" effect object for a battle object, once: its handle is kept
 * in ExtraVars+4, and nothing happens while that slot is occupied.
 * The two values come back unchanged unless the effect is spawned. */
RegenSpawnValues spawn_regen_effect(BattleObject *object, u32 second, u32 fourth) {
    RegenSpawnValues values = {second, fourth};

    if (object->ExtraWord64 != 0) {
        return values;
    }

    call_battle_spawnOwnedObject54_result_battle_regenSpawnEffectObject spawned =
        call_battle_spawnOwnedObject54_battle_regenSpawnEffectObject(0, 0, REGEN_EFFECT_VARIANT, 0, REGEN_EFFECT_PARAMS,
                                                                     object);

    object->ExtraWord64 = (uintptr_t)spawned.effect;
    values.second = spawned.second;
    values.fourth = spawned.fourth;
    return values;
}

/* battle_regenSpawnEffectObject(r5 = battle object) */
Next battle_regenSpawnEffectObject(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    RegenSpawnValues values = spawn_regen_effect(G(BattleObject, object), R1, R3);
    R1 = values.second;
    R4 = saved_r4; /* the original's pop restores r4 and r5 */
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sub_810EB5C ── */
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    BLINK_OFF_BIT = 1 << 2,       /* timer bit: 4 frames highlighted, 4 frames not */
    HIGHLIGHT_OFFSET_LIST = 0x10, /* panel-offset list the highlight draws */
};

/* Tick the object's Timer2 and blink a highlight on the panel it occupies.
 * Returns what the highlight helper leaves behind; on frames without a highlight,
 * the incoming row and direction pass through unchanged. */
static PanelListRegs tick_panel_blink(BattleObject *obj, u32 incomingRow, u32 incomingDirection) {
    PanelListRegs leftover = {incomingRow, 0, incomingDirection};

    obj->Timer2++;

    if (!(obj->Timer2 & BLINK_OFF_BIT)) {
        leftover = highlight_panels_in_list(obj->PanelX, obj->PanelY, HIGHLIGHT_OFFSET_LIST, 0);
    }
    return leftover;
}

/* Per-frame panel blink for callers that need no leftover values. */
void blink_object_panel(BattleObject *obj) {
    tick_panel_blink(obj, 0, 0);
}

/* sub_810EB5C(battle object) */
Next sub_810EB5C(void) {
    PanelListRegs regs = tick_panel_blink(G(BattleObject, R5), R1, R3);
    RETURN_TO_CALLER();
}

/* ── battle_getObjPanelXy ── */
PanelPickResult_battle_pickRandomPanelForObject_810EB86
pick_random_panel_for_object_battle_pickRandomPanelForObject_810EB86(const u32 *panel_param_table,
                                                                     BattleObject *object);

typedef struct {
    u32 x;
    u32 y;
    u32 picked_extra;
} PanelXy;

/* Get the panel (column, row) for a battle object. The random panel picker gets the
 * first say: if it returns a nonzero column, its column and row are the answer.
 * Otherwise the answer is the panel the object is on. The picker's two other
 * results are handed on to the caller unchanged. */
static PanelXy get_obj_panel_xy(const u32 *panel_param_table, BattleObject *obj) {
    PanelPickResult_battle_pickRandomPanelForObject_810EB86 picked =
        pick_random_panel_for_object_battle_pickRandomPanelForObject_810EB86(panel_param_table, obj);
    PanelXy panel = {picked.panel, picked.picked_index, picked.picked_extra};

    if (picked.panel == 0) {
        panel.x = obj->PanelX;
        panel.y = obj->PanelY;
    }
    return panel;
}

/* battle_getObjPanelXy(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_getObjPanelXy(void) {
    u32 obj = R5;
    PanelXy panel = get_obj_panel_xy(G(u32, A_byte_810EBA0), G(BattleObject, obj));
    R0 = panel.x;
    R1 = panel.y;
    R3 = panel.picked_extra;
    R5 = obj; /* the caller's object is preserved */
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelForObject_810EB86 ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* Battle panel pick: look up the object's alliance-dependent panel parameters
 * in the given table, then run the random panel picker with those parameters
 * and the object. Returns the picker's four results. */

PanelPickResult_battle_pickRandomPanelForObject_810EB86
pick_random_panel_for_object_battle_pickRandomPanelForObject_810EB86(const u32 *panel_param_table,
                                                                     BattleObject *object) {
    PanelParamPair params = get_alliance_dependent_panel_param_args(panel_param_table, object);
    PanelPick_sub_8015C94 pick = pick_random_other_panel_sub_8015C94(params.param, params.args, object);

    PanelPickResult_battle_pickRandomPanelForObject_810EB86 result = {pick.panel_x, pick.panel_y, pick.seed_or_required,
                                                                      pick.quotient_or_forbidden};
    return result;
}

/* battle_pickRandomPanelForObject_810EB86: object -> panel results (object is unchanged). */
Next battle_pickRandomPanelForObject_810EB86(void) {
    PanelPickResult_battle_pickRandomPanelForObject_810EB86 picked =
        pick_random_panel_for_object_battle_pickRandomPanelForObject_810EB86(G(u32, A_byte_810EBA0),
                                                                             G(BattleObject, R5));
    R0 = picked.panel;
    R1 = picked.picked_index;
    R3 = picked.picked_extra;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelNearEnemyPanelThunk ── */
PanelPick_ai_pickRandomPanelNearEnemyPanel pick_random_panel_near_enemy_panel(BattleObject *object);

/* Pick a random panel near an enemy panel for the given battle object.
 * Returns the picked panel's row and column and the panel flags as the picker reports them. */
PanelPick_ai_pickRandomPanelNearEnemyPanel pick_panel_near_enemy(BattleObject *object) {
    return pick_random_panel_near_enemy_panel(object);
}

Next ai_pickRandomPanelNearEnemyPanelThunk(void) {
    u32 saved_r4 = R4;
    PanelPick_ai_pickRandomPanelNearEnemyPanel pick = pick_panel_near_enemy(G(BattleObject, R5));
    R0 = pick.row;
    R1 = pick.column;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelNearEnemyPanel ── */
/* Battle grid row the enemy-panel search starts from, and the panel filter it applies. */
enum {
    PANEL_SEARCH_ROW = 2,
    PANEL_SEARCH_FILTER = 0x20,
};

PanelSearchResult_object_getClosestPanelMatchingRowFiltered
find_closest_panel_object_getClosestPanelMatchingRowFiltered(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                                             u32 callerValueA, BattleObject *callerValueB);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);

/* Find the closest panel on the side opposite the object's alliance in the search row.
 * If one is found, load the alliance-specific panel effect args and run the
 * AI panel picker on them. Otherwise return the first search's results. */
PanelPick_ai_pickRandomPanelNearEnemyPanel pick_random_panel_near_enemy_panel(BattleObject *object) {
    u32 opposite_side = object->Alliance ^ 1;

    /* The search only hands the second-to-last argument back, and it is not used here. */
    PanelSearchResult_object_getClosestPanelMatchingRowFiltered found =
        find_closest_panel_object_getClosestPanelMatchingRowFiltered(opposite_side, PANEL_SEARCH_ROW, 0,
                                                                     PANEL_SEARCH_FILTER, 0, object);

    PanelPick_ai_pickRandomPanelNearEnemyPanel pick = {found.position, found.filterArg1, found.filterArg3};
    if (found.position == 0) { /* no panel qualified */
        return pick;
    }

    PanelParamPair args = get_alliance_dependent_panel_param_args(byte_810EC30, object);

    PanelFlagResult_panelFlagCheck_8015D80 checked =
        panel_flag_check(found.position, found.filterArg1, args.param, args.args, byte_810EBE4, object);

    /* The picker's keep mask says whether it produced a new row nibble and quotient. */
    pick.row = checked.resultBits;
    pick.column = (checked.pickedY & checked.keepMask) | (found.filterArg1 & ~checked.keepMask);
    pick.panel_flags = (checked.quotient & checked.keepMask) | (args.args & ~checked.keepMask);
    return pick;
}

/* Thin adapter: R5 is the object pointer. Writes the result registers and restores r4,
 * which the original pushes and pops. */
Next ai_pickRandomPanelNearEnemyPanel(void) {
    u32 saved_r4 = R4;
    PanelPick_ai_pickRandomPanelNearEnemyPanel pick = pick_random_panel_near_enemy_panel(G(BattleObject, R5));
    R0 = pick.row;
    R1 = pick.column;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── dead_810EBF4 ── */
PanelSearchResult_object_getClosestPanelMatchingRowFiltered
find_closest_panel_object_getClosestPanelMatchingRowFiltered(u32 object, u32 filterArg1, u32 filterArg2, u32 filterArg3,
                                                             u32 callerValueA, BattleObject *callerValueB);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);

/* dead_810EBF4: 0810EBF4-0810ED70 THUMB, bn6f asm32.s:2486 */

enum { PANEL_SEARCH_ROW_dead_810EBF4 = 2, PANEL_SEARCH_FILTER_ARG = 0x20 };

/* Looks for the closest matching panel in row 2 for the side opposite to the
 * object's alliance. If one is found, runs the panel flag check using the
 * alliance-dependent parameters. */
static void apply_panel_flag_for_object(BattleObject *object, const u32 *param_table) {
    u32 search_side = object->Alliance ^ 1;
    /* The search only hands its fifth argument back, and that is not used here. */
    PanelSearchResult_object_getClosestPanelMatchingRowFiltered found =
        find_closest_panel_object_getClosestPanelMatchingRowFiltered(search_side, PANEL_SEARCH_ROW_dead_810EBF4, 0,
                                                                     PANEL_SEARCH_FILTER_ARG, 0, object);
    if (found.position == 0) {
        return;
    }
    PanelParamPair params = get_alliance_dependent_panel_param_args(param_table, object);
    panel_flag_check(found.position, found.filterArg1, params.param, params.args, byte_810EC24, object);
}

/* The original pushes r4 on entry and pops it on return, so r4 is unchanged
 * on every path. Callees may overwrite it, so save it here and restore it
 * before returning. */
Next dead_810EBF4(void) {
    u32 saved_r4 = R4;
    apply_panel_flag_for_object(G(BattleObject, R5), G(u32, A_byte_810EC30));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}
