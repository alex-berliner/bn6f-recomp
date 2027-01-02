/*
 * battle/enemies/catack_ai.c
 * The AI of the virus Catack.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_dispatchHitElementHandler_810C448 ── */
/* aiAttack_dispatchHitElementHandler_810C448: run the handler for this attack's attack step.
 * The attack's AttackStep byte is a byte offset into the handler table (unscaled). */

u32 attack_begin_or_end(BattleObject *obj, AIAttackVars *attack);
u32 spawn_effect_then_hit(BattleObject *actor, AIAttackVars *attackVars);
HitElementCheck apply_attack_step_if_flagged(BattleObject *battleObject, AIAttackVars *attackVars);
u32 end_attack_if_frame_flagged(BattleObject *object);

/* Byte offsets of the handlers in the attack step table. */
enum {
    HIT_HANDLER_BEGIN_ATTACK = 0,
    HIT_HANDLER_SPAWN_EFFECT = 4,
    HIT_HANDLER_APPLY_ON_FRAME_FLAG = 8,
    HIT_HANDLER_END_ON_FRAME_FLAG = 12
};

/* Calls the handler chosen by the attack's attack step. handlerValue and frameSprite
 * are written only when the chosen handler produces them; otherwise they keep what
 * the handler left there. */
static void dispatch_hit_element(BattleObject *object, AIAttackVars *attackVars, u32 *handlerValue, u32 *frameSprite) {
    switch (attackVars->AttackStep) {
    case HIT_HANDLER_BEGIN_ATTACK:
        *handlerValue = attack_begin_or_end(object, attackVars);
        break;
    case HIT_HANDLER_SPAWN_EFFECT:
        *handlerValue = spawn_effect_then_hit(object, (AIAttackVars *)object->AIDataPtr->AttackVars);
        break;
    case HIT_HANDLER_APPLY_ON_FRAME_FLAG: {
        HitElementCheck check = apply_attack_step_if_flagged(object, attackVars);
        *handlerValue = check.triggerMask;
        *frameSprite = (uintptr_t)check.sprite;
        break;
    }
    case HIT_HANDLER_END_ON_FRAME_FLAG:
        *handlerValue = end_attack_if_frame_flagged(object);
        break;
    default:
        /* not a attack step of the table */
        break;
    }
}

/* aiAttack_dispatchHitElementHandler_810C448(r5 = object, r6 = AI data, r7 = attack vars) -> r1, r3 */
Next aiAttack_dispatchHitElementHandler_810C448(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    u32 returnAddress = LR;
    dispatch_hit_element(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    LR = returnAddress;
    R4 = saved_r4, R6 = saved_r6;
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
 * the attack step when the sprite frame has the hit flag set. */
static u32 start_attack_or_end(BattleObject *obj, u32 previous_data_address, AIAttackVars *attack) {
    BattleObject *object = obj; /* the callers pass the object as an address */
    u32 result;

    if (attack->StepInitialized != 0) {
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

    attack->StepInitialized = 1;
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
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SpawnOnPanelResult spawn_object3C_on_panel(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                           BattleObject *parent, u32 damage);

enum {
    ATTACK_EFFECT_ID = 0x61,  /* effect spawned on the attacker's panel */
    EFFECT_SIDE_SHIFT = 8,    /* the side bit sits above the effect ID */
    HIT_SPAWN_Z = 0x10 << 16, /* 16.16 height of the hit object */
    HIT_SPAWN_PARAMS = 0x10000
};

/* Sets the actor's animation, spawns an effect object on its panel (the variant
 * depends on alliance XOR direction flip), then spawns the hit object on the
 * same panel with the attack's damage and advances the attack step.
 * Returns the panel column that the hit spawn hands back. */
u32 spawn_effect_then_hit(BattleObject *actor, AIAttackVars *attackVars) {
    actor->CurAnim = CUR_ANIM_SETTLE;

    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(actor->PanelX, actor->PanelY);

    u32 side = actor->Alliance ^ actor->DirectionFlip;
    spawn_effect_object_0(pos.x, pos.y, 0, (side << EFFECT_SIDE_SHIFT) + ATTACK_EFFECT_ID);

    SpawnOnPanelResult hit = spawn_object3C_on_panel(actor->PanelX, actor->PanelY, 0, HIT_SPAWN_Z, HIT_SPAWN_PARAMS,
                                                     actor, attackVars->DamageAndExtraDamage);

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    return hit.panel_x;
}

void spawn_attack_effect_and_hit(BattleObject *actor) {
    spawn_effect_then_hit(actor, (AIAttackVars *)actor->AIDataPtr->AttackVars);
}

Next aiAttack_spawnEffectAndHitObject_810C4B4(void) {
    /* The spawns can change these registers, but the original keeps them. */
    u32 savedR4 = R4;
    u32 object = R5;
    u32 savedR6 = R6;
    R1 = spawn_effect_then_hit(G(BattleObject, object), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_setAnim3OnFrameBit80_810C4EE ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    FRAME_FLAG_ATTACK_TRIGGER = 0x80, /* bit of the frame's attribute flags that sets off the attack */
    TRIGGERED_ATTACK_STEP = 0xC       /* attack step this attack takes on the flagged frame */
};

/* Waits for the flagged frame of the object's animation. On that frame, switches the object
 * to animation 3 and sets the attack's attack step. */
HitElementCheck apply_attack_step_if_flagged(BattleObject *battleObject, AIAttackVars *attackVars) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)battleObject);

    if (frame.attr_flags & FRAME_FLAG_ATTACK_TRIGGER) {
        battleObject->CurAnim = CUR_ANIM_ANIM_WAIT;
        attackVars->AttackStep = TRIGGERED_ATTACK_STEP;
        attackVars->StepInitialized = 0;
    }
    return (HitElementCheck){FRAME_FLAG_ATTACK_TRIGGER, frame.sprite};
}

Next battle_setAnim3OnFrameBit80_810C4EE(void) {
    HitElementCheck check = apply_attack_step_if_flagged(G(BattleObject, R5), G(AIAttackVars, R7));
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
/* Run the current attack's step handler, chosen by the attack variables' AttackStep byte.
 * The byte is a raw byte offset into the handler table at off_810C538, not scaled by 4. */

AttackStepResult_battle_startSlideToChosenPanel_810C544 attack_choose_and_reserve_panel(u32 sound_arg,
                                                                                        BattleObject *obj,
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

static HandlerSecondResult dispatch_attack_step_sub_810C524(u32 sound_arg, BattleObject *obj,
                                                            AIAttackVars *attack_vars) {
    HandlerSecondResult second = {~0u, 0};

    switch (attack_vars->AttackStep) {
    case HANDLER_START_SLIDE: {
        AttackStepResult_battle_startSlideToChosenPanel_810C544 outcome =
            attack_choose_and_reserve_panel(sound_arg, obj, attack_vars);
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
    u32 saved_r6 = R6, saved_r7 = R7;
    u32 return_addr = LR;
    HandlerSecondResult second = dispatch_attack_step_sub_810C524(R2, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & second.keep_mask) | second.value;
    LR = return_addr;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_startSlideToChosenPanel_810C544 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 update_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg, u32 target_table_arg);
u32 get_panel_parameters(u32 panelX, u32 panelY);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
PanelAllianceResult set_panel_alliance(u32 panelX, u32 panelY, u32 alliance, u32 preservedFirst,
                                       BattleObject *preservedSecond, u32 preservedThird, u32 context);
u32 set_panel_alliance_timer_long(u32 panel);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    SOUND_SLIDE = 0xC8,
    SLIDE_HIT_MODIFIER = 3,
    SLIDE_SELF_COLLISION = 0x35,
    SLIDE_TARGET_COLLISION = 2,
    PANEL_ALLIANCE_BIT = 0x20,
    PANEL_CANNOT_SLIDE_ONTO = 0x0F880080,
    LAST_PANEL_COLUMN = 6,
    SLIDE_PANEL_WIDTH = 40 << 16 /* in pixels, 16.16 */
};

/* Object cannot move, or no panel was chosen: leave the attack state. */
static AttackStepResult_battle_startSlideToChosenPanel_810C544 end_attack_state(BattleObject *object,
                                                                                AIAttackVars *vars) {
    vars->AttackSucceeded = 0;
    return (AttackStepResult_battle_startSlideToChosenPanel_810C544){
        true, exit_attack_state_object_exitAttackState(object).ai_or_collision_data};
}

/* Whether the object must come to rest on its own panel: the target panel is in the last column on the other side, or
 * nothing can stand on it. */
static bool stays_on_own_panel(const BattleObject *object, u32 panel_x, u32 panel_y) {
    u32 last_column = object->Alliance == 0 ? LAST_PANEL_COLUMN : 1;
    return panel_x == last_column || (get_panel_parameters(panel_x, panel_y) & PANEL_CANNOT_SLIDE_ONTO) != 0;
}

/* Attack step: pick a target panel with the attack's chooser, reserve the panel the slide ends on, claim it for the
 * object's side and start the slide. */
AttackStepResult_battle_startSlideToChosenPanel_810C544 attack_choose_and_reserve_panel(u32 sound_arg,
                                                                                        BattleObject *object,
                                                                                        AIAttackVars *vars) {
    if (!object_can_move(object)) {
        return end_attack_state(object, vars);
    }

    play_sound_effect(SOUND_SLIDE, sound_arg);
    update_collision_data(object, SLIDE_HIT_MODIFIER, SLIDE_SELF_COLLISION, SLIDE_TARGET_COLLISION);

    AiPanelPosition panel =
        choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback, 0, 0, object, vars);
    if (panel.x == 0) {
        return end_attack_state(object, vars);
    }
    vars->TargetPanelX = panel.x;
    vars->TargetPanelY = panel.y;

    if (stays_on_own_panel(object, panel.x, panel.y)) {
        object->FuturePanelX = object->PanelX;
        object->FuturePanelY = object->PanelY;
        vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    } else {
        object->FuturePanelX = vars->TargetPanelX;
        object->FuturePanelY = vars->TargetPanelY;
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
    reserve_panel(object->FuturePanelX, object->FuturePanelY, (ObjectHeader *)object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    /* Claim the panel if it belongs to the other side. */
    u32 alliance = object->Alliance;
    u32 panel_flags = get_panel_parameters(object->FuturePanelX, object->FuturePanelY);
    if ((panel_flags & PANEL_ALLIANCE_BIT) != PANEL_ALLIANCE_BIT * alliance) {
        set_panel_alliance(object->FuturePanelX, object->FuturePanelY, alliance, 0, object, 0, (uintptr_t)vars);
        set_panel_alliance_timer_long(object->FuturePanelX);
    }

    u32 dx = vars->TargetPanelX - object->PanelX;
    u32 frames = vars->ScratchVarWord;
    vars->StepTimer = frames;
    vars->ChargeCycles = frames >> 1;
    object->XVelocity = bios_divide(SLIDE_PANEL_WIDTH, frames).quotient * dx;
    object->CurAnim = CUR_ANIM_DESPAWN;
    return (AttackStepResult_battle_startSlideToChosenPanel_810C544){true, dx};
}

/* battle_startSlideToChosenPanel_810C544(r2 = sound arg, r5 = object, r7 = attack vars) -> r1 */
Next battle_startSlideToChosenPanel_810C544(void) {
    R1 = attack_choose_and_reserve_panel(R2, G(BattleObject, R5), G(AIAttackVars, R7)).dx;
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
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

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
void init_sniper_attack(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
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
        init_sniper_attack(ai_data, object, ai_state, attack_vars);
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
    u32 saved_r4 = R4, saved_r5 = R5;
    u32 saved_r6 = R6;
    run_attack_script_init(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_initSniperAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_object_initSniperAttack(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

enum {
    SNIPER_ATTACK_ACTION = 9 /* action state handed to object_setAttack0 */
};

/* Start a Sniper style attack: load the first step timer for this enemy version,
 * set up the object's attack and switch the AI to the wait script. */
void init_sniper_attack(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    u8 version = ai_data->Version_16;

    /* One step timer per version: 120, 100, 80, 60, 60, 60 */
    attack_vars->StepTimer = byte_810C770[version];

    call_object_setAttack0_object_initSniperAttack(SNIPER_ATTACK_ACTION, object);

    ai_state->ScriptId = AI_SCRIPT_WAIT;
}

/* object_initSniperAttack(r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars)
 */
Next object_initSniperAttack(void) {
    init_sniper_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_useChipOrSetupAttack0A_810C776 ── */
SelectedChipUse use_selected_chip(BattleObject *object, AIAttackVars *attack_vars);
u32 object_read_flags(BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    VALUE_DOUBLING_FLAGS = 0xA000, /* object flags that double the stored per-version value */
    SNIPER_ATTACK_ACTION_battle_useChipOrSetupAttack0A_810C776 =
        0xA /* action the object enters for the Sniper attack */
};

/* Sniper attack setup. Clears the object's extra vars and uses the selected chip. If no chip
 * was used, it arms the panel-choose callback, sets the attack value and the attack-0
 * action, then moves the AI to script 8. Returns the chip use's frame value if a chip was used,
 * else 0 (what setting up the attack leaves behind). */
static u32 prepare_sniper_attack(Rec_setup_sniper_attack_ai_data *ai_data, BattleObject *battle_object, u8 *ai_state,
                                 Rec_setup_sniper_attack_attack_vars *attack_vars) {
    battle_object->ExtraWord60 = 0;

    SelectedChipUse chip = use_selected_chip(battle_object, (AIAttackVars *)attack_vars);
    if (chip.used != 0) {
        return chip.targetClearOrFrames; /* a chip was used, so there is nothing more to set up */
    }

    attack_vars->PanelChooseCallback = A_battle_chooseFrontOrBackPanel_810C850 + 1;

    /* Shift by 1 if the object has any of the doubling flag bits set, else by 0 */
    u32 shift = (object_read_flags(battle_object) & VALUE_DOUBLING_FLAGS) != 0;

    /* Per-version value from the byte table (off_810C7AC holds the address A_byte_810C7B0) */
    u32 version = ai_data->Version_16;
    u32 attack_value = byte_810C7B0[version] << shift;
    attack_vars->ScratchVar = attack_value;

    set_attack_zero(SNIPER_ATTACK_ACTION_battle_useChipOrSetupAttack0A_810C776, battle_object);
    *ai_state = AI_SCRIPT_ATTACK;
    return 0;
}

void setup_sniper_attack(Rec_setup_sniper_attack_ai_data *ai_data, BattleObject *battle_object, u8 *ai_state,
                         Rec_setup_sniper_attack_attack_vars *attack_vars) {
    prepare_sniper_attack(ai_data, battle_object, ai_state, attack_vars);
}

Next battle_useChipOrSetupAttack0A_810C776(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R1 = prepare_sniper_attack(G(Rec_setup_sniper_attack_ai_data, R4), G(BattleObject, R5), G(u8, R6),
                               G(Rec_setup_sniper_attack_attack_vars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_aiSetAttackBOrAttack9_810C7B6 ── */
/* Attack setup of the AI routine at 0810C7B6 (bn6f dat31.s). */

NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);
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
    set_attack_zero(ATTACK_TIMED_STEP, battleObj);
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
    scan =
        find_nonzero_params(offsetof(BattleObject, ExtraWord60), ACTOR_SCAN_SUM_START, ACTOR_SCAN_THIRD_ARG, battleObj);

    if (scan.count != 0) {
        return set_step_timer_from_flags(aiData, battleObj, aiState, attackVars);
    }

    /* No other actor matched: set the damage values and queue attack 11. */
    attackVars->Damage = byte_810C81A[aiData->Version_16];
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;
    set_attack_zero(ATTACK_WITH_DAMAGE, battleObj);
    battleObj->ExtraWord60 = 1;
    return 1;
}

Next battle_aiSetAttackBOrAttack9_810C7B6(void) {
    u32 aiData = R4, saved_r5 = R5, aiState = R6, attackVars = R7;
    ai_attack_setup(G(BattleObject, R5), G(AIData, aiData), G(AIState, aiState), G(AIAttackVars, attackVars));
    R4 = aiData, R6 = aiState, R7 = attackVars, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* The jumper's {lr} is on the guest stack. */
Next loc_810C7F4(void) {
    R0 = set_step_timer_and_script(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R2);
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(0);
}

/* ── battle_useSelectedChip ── */
u32 battle_get_chip_use_frame_counter(void);
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);
void decrement_chip_held_and_clear_chip(BattleObject *object);

enum {
    /* The chip-use frame counter must have reached this before a chip can be used. */
    CHIP_USE_MIN_FRAMES = 0x12C,
    /* Low 9 bits of the selected-chip value hold the chip ID. */
    CHIP_ID_MASK_battle_useSelectedChip = 0x1FF
};

/* Use the chip the battle object has selected, if there is one and enough frames have passed:
 * load its parameters into the attack variables, start its attack and take it off the held chips. */
SelectedChipUse use_selected_chip(BattleObject *object, AIAttackVars *attack_vars) {
    SelectedChipUse out = {0, 0};
    u32 chip_id = 0; /* no chip picked yet */

    ChipSelection_battle_getSelectedChipForUse_800ED90 selection =
        select_chip_for_use(object, chip_id, (Struct2035280 *)object, 0, (uintptr_t)attack_vars);
    out.targetClearOrFrames = selection.chip_stat;
    if (selection.chips_held == 0) { /* no chip selected */
        return out;
    }

    chip_id = selection.chip & CHIP_ID_MASK_battle_useSelectedChip;

    if ((s32)battle_get_chip_use_frame_counter() < CHIP_USE_MIN_FRAMES) {
        out.targetClearOrFrames = CHIP_USE_MIN_FRAMES;
        return out;
    }

    ChipParamsResult params = write_chip_params(chip_id, object, attack_vars, true);
    out.targetClearOrFrames = set_object_attack(object, params.chipByteB, 0).targetClearValue;
    decrement_chip_held_and_clear_chip(object);

    out.used = 1;
    return out;
}

/* battle_useSelectedChip: 0810C820-0810C850 THUMB.
 * Returns r0 = 1 if a chip was used, else 0. r4 and r6 are restored to their entry values. */
Next battle_useSelectedChip(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    SelectedChipUse res = use_selected_chip(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.used;
    R1 = res.targetClearOrFrames;
    R4 = saved_r4;
    R6 = saved_r6;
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
