/*
 * battle/enemies/bomb_corn_ai.c
 * The AI of the virus BombCorn.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchAttackStep ── */
AiCommitResult commit_move_attack(BattleObject *obj, AIAttackVars *atk);
AttackStepResult_battle_attackUpdateOnHitFrame_8111A72 update_on_hit_frame(BattleObject *object,
                                                                           AIAttackVars *attackVars,
                                                                           BattleObject *objectAddr,
                                                                           AIAttackVars *attackVarsAddr,
                                                                           u32 *spriteAddr);
MovementStepResult battleObject_performMovementStep(BattleObject *object, AIAttackVars *aiVars);
ObjectSprite *anim_end_reset_attack(BattleObject *obj, AIAttackVars *vars);
ExitAttackResult tick_panel_choose_and_exit(BattleObject *object, AIAttackVars *vars, u32 keep_animation);

enum { MOVE_AND_HIT_FRAME_END_FLAG = 0x80 }; /* bit of the end frame of an animation */
/* AttackStep values (byte offsets into the handler table) */
enum {
    MOVE_AND_HIT_COMMIT = 0,
    MOVE_AND_HIT_HIT_FRAME = 4,
    MOVE_AND_HIT_MOVE = 8,
    MOVE_AND_HIT_ANIM_END = 0xC,
    MOVE_AND_HIT_EXIT = 0x10
};

/* Runs the current step of an attack that moves, hits and resets. Returns what the step leaves, which some
 * callers hand on. */
u32 dispatch_move_and_hit_step(BattleObject *object, AIAttackVars *vars) {
    u32 left_value = off_8111A14[vars->AttackStep / sizeof(*off_8111A14)];

    switch (vars->AttackStep) {
    case MOVE_AND_HIT_COMMIT:
        left_value = commit_move_attack(object, vars).step_value;
        break;
    case MOVE_AND_HIT_HIT_FRAME: {
        u32 sprite = 0;
        left_value = update_on_hit_frame(object, vars, object, vars, &sprite).stepValue;
        break;
    }
    case MOVE_AND_HIT_MOVE:
        left_value = battleObject_performMovementStep(object, vars).result;
        break;
    case MOVE_AND_HIT_ANIM_END:
        anim_end_reset_attack(object, vars);
        left_value = MOVE_AND_HIT_FRAME_END_FLAG; /* the original leaves it behind */
        break;
    case MOVE_AND_HIT_EXIT: {
        ExitAttackResult exit = tick_panel_choose_and_exit(object, vars, 0);
        left_value = (left_value & exit.goes_on) | exit.ai_or_collision_data;
        break;
    }
    default: /* past the handler table */
        break;
    }
    return left_value;
}

/* ai_dispatchAttackStep(r5 = battle object) -> r1 */
Next ai_dispatchAttackStep(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = dispatch_move_and_hit_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_commitMoveAttack ── */
bool object_can_move(BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void set_attack_velocity(BattleObject *battle_obj, AIAttackVars *attack_vars);
AttackStepResult_battle_attackUpdateOnHitFrame_8111A72 battle_object_attack_update(BattleObject *object,
                                                                                   AIAttackVars *attackVars,
                                                                                   BattleObject *objectAddr,
                                                                                   AIAttackVars *attackVarsAddr);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define KEEP_ALL_BITS_ai_commitMoveAttack 0xFFFFFFFF

enum {
    MOVE_ATTACK_BOOST2 = 0x10, /* AttackBoost2 value set when a move attack starts */
};

/* Give up on the planned move: clear the AI vars' AttackSucceeded flag and leave the
 * attack state. */
static AiCommitResult abandon_move_attack(BattleObject *obj, AIAttackVars *atk) {
    atk->AttackSucceeded = 0;
    ExitAttackResult exit = exit_attack_state_object_exitAttackState(obj);

    AiCommitResult out;
    out.step_value = exit.ai_or_collision_data;
    out.scratch_keep_mask = exit.keep_mask;
    out.scratch_bits = exit.ai_data;
    return out;
}

/* Commit the AI object's planned move and start its attack. */
AiCommitResult commit_move_attack(BattleObject *obj, AIAttackVars *atk) {
    /* The object must be able to move at all. */
    if (!object_can_move(obj)) {
        return abandon_move_attack(obj, atk);
    }

    u32 targetX = atk->TargetPanelX;
    u32 targetY = atk->TargetPanelY;
    u32 attackParm = atk->AiAttackParamWord;
    u32 panelFlags = atk->PanelParamFlags2;

    /* The target panel must still accept the move. */
    if (check_panel_flags(targetX, targetY, attackParm, panelFlags).result == 0) {
        AiCommitResult rejected = abandon_move_attack(obj, atk);
        /* Here the value being updated is the panel mask that had to be clear. */
        rejected.scratch_bits |= panelFlags & rejected.scratch_keep_mask;
        rejected.scratch_keep_mask = 0;
        return rejected;
    }

    /* Commit the move: stage the object onto the target panel and reserve it,
     * locking it in place (cannot slide) for the attack. */
    obj->FuturePanelX = targetX;
    obj->FuturePanelY = targetY;
    reserve_panel(targetX, targetY, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* Play the attack animation and restart the attack's steps. */
    obj->CurAnim = 1; /* animation: attack */
    atk->AttackBoost2 = MOVE_ATTACK_BOOST2;
    atk->StepAndInitFlag = AI_ATTACK_STEP_START;

    /* Fire the attack. */
    set_attack_velocity(obj, atk);
    AttackStepResult_battle_attackUpdateOnHitFrame_8111A72 after = battle_object_attack_update(obj, atk, obj, atk);

    /* The second scratch value stays as the attack's callees left it. */
    AiCommitResult out;
    out.step_value = after.stepValue;
    out.scratch_keep_mask = KEEP_ALL_BITS_ai_commitMoveAttack;
    out.scratch_bits = 0;
    return out;
}

Next ai_commitMoveAttack(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    AiCommitResult out = commit_move_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = out.step_value;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_attackUpdateOnHitFrame_8111A72 ── */
MovementStepResult battleObject_performMovementStep(BattleObject *object, AIAttackVars *aiVars);
typedef struct {
    u32 stepValue;
    u32 objectAddr;
} call_battleObject_performMovementStep_8111A8C_result;
/* generated wrapper: battleObject_performMovementStep_8111A8C calls its typed function battleObject_performMovementStep directly (C values, no guest registers) */
static inline call_battleObject_performMovementStep_8111A8C_result call_battleObject_performMovementStep_8111A8C(
    BattleObject *object, AIAttackVars *aiVars) {
    MovementStepResult result = battleObject_performMovementStep(object, aiVars);
    return (call_battleObject_performMovementStep_8111A8C_result){result.result, result.object};
}

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    /* Bit of the sprite frame parameters that marks the frame where the object attacks. */
    FRAME_PARAM_ATTACK_FRAME = 0x80,
    /* Attack step recorded in the AI attack vars on the attack frame. */
    ATTACK_FRAME_ATTACK_STEP = 8
};

/* AI attack update for a battle object.
 *
 * On the sprite frame flagged as the attack frame, the object switches to the
 * attack animation, the attack step is recorded in the AI attack vars and the
 * regular movement step runs. Otherwise nothing happens and the object and
 * the attack vars pass through unchanged.
 * The address of the sprite data found while reading the frame parameters is
 * stored in `spriteAddr` before the movement step runs. */
AttackStepResult_battle_attackUpdateOnHitFrame_8111A72 update_on_hit_frame(BattleObject *object,
                                                                           AIAttackVars *attackVars,
                                                                           BattleObject *objectAddr,
                                                                           AIAttackVars *attackVarsAddr,
                                                                           u32 *spriteAddr) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)objectAddr);
    *spriteAddr = (uintptr_t)frame.sprite;

    if (!(frame.attr_flags & FRAME_PARAM_ATTACK_FRAME)) {
        return (AttackStepResult_battle_attackUpdateOnHitFrame_8111A72){.stepValue = FRAME_PARAM_ATTACK_FRAME,
                                                                        .objectAddr = (uintptr_t)objectAddr,
                                                                        .attackVarsAddr = (uintptr_t)attackVarsAddr};
    }

    /* Attacking frame: switch to the attack animation and record the element
     * (attack step set, attack element cleared). */
    object->CurAnim = CUR_ANIM_SETTLE;
    attackVars->AttackStep = ATTACK_FRAME_ATTACK_STEP;
    attackVars->StepInitialized = 0;

    call_battleObject_performMovementStep_8111A8C_result step =
        call_battleObject_performMovementStep_8111A8C(objectAddr, attackVarsAddr);
    return (AttackStepResult_battle_attackUpdateOnHitFrame_8111A72){
        .stepValue = step.stepValue, .objectAddr = step.objectAddr, .attackVarsAddr = (uintptr_t)attackVarsAddr};
}

/* The same attack update for callers that have no use for the sprite data. */
AttackStepResult_battle_attackUpdateOnHitFrame_8111A72 battle_object_attack_update(BattleObject *object,
                                                                                   AIAttackVars *attackVars,
                                                                                   BattleObject *objectAddr,
                                                                                   AIAttackVars *attackVarsAddr) {
    u32 spriteAddr;
    return update_on_hit_frame(object, attackVars, objectAddr, attackVarsAddr, &spriteAddr);
}

/* battle_attackUpdateOnHitFrame_8111A72(r5 = battle object, r7 = AI attack vars) -> r1 r3 r5 r7 */
Next battle_attackUpdateOnHitFrame_8111A72(void) {
    u32 object = R5;
    AttackStepResult_battle_attackUpdateOnHitFrame_8111A72 result =
        update_on_hit_frame(G(BattleObject, R5), G(AIAttackVars, R7), G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = result.stepValue;
    R5 = object;
    R7 = result.attackVarsAddr;
    RETURN_TO_CALLER();
}

/* ── battleObject_performMovementStep_8111A8C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function update_object_panels directly (C values, no guest registers) */
static inline u32 call_object_setPanelsFromCoordinates_battleObject_performMovementStep_8111A8C(BattleObject *obj) {
    update_object_panels(obj);
    return (u32)(uintptr_t)obj;
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_battleObject_performMovementStep_8111A8C(u32 gridX, u32 gridY,
                                                                                           u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_performMovementStep_8111A8C(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 set_collision_panels_to_current(BattleObject *object);
/* generated wrapper: object_setCollisionPanelsToCurrent calls its typed function set_collision_panels_to_current directly (C values, no guest registers) */
static inline void call_object_setCollisionPanelsToCurrent_battleObject_performMovementStep_8111A8C(
    BattleObject *object) {
    set_collision_panels_to_current(object);
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battleObject_performMovementStep_8111A8C(u32 clear_mask,
                                                                                  BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_battleObject_performMovementStep_8111A8C(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

enum {
    WALK_ANIM_STEP_TIMER = 4,       /* step timer value at which the walk animation starts */
    OBJECT_FLAG_MOVE_PENDING = 0x40 /* flag cleared once the move is committed */
};

/* Advance a battle object by one movement step:
 *   - apply velocity to X/Y,
 *   - sync panel data at the charge-cycle milestone,
 *   - set the walk animation at step 4,
 *   - decrement the step timer; if it expires, commit the move,
 *     clear the pending-move flag, set the "currently moving" flag, and mark
 *     the attack as having moved. */
MovementStepResult battleObject_performMovementStep(BattleObject *object, AIAttackVars *aiVars) {
    BattleObject *objectAddr = object;
    MovementStepResult out;
    out.object = (uintptr_t)objectAddr;

    /* Move by velocity (full 32-bit coordinates, the member is only the low half) */
    u32 *xCoord = (u32 *)&object->X;
    *xCoord += object->XVelocity;
    u32 *yCoord = (u32 *)&object->YFraction;
    *yCoord += object->YVelocity;

    /* At the charge-cycle boundary, recalculate which panels the object occupies */
    u16 stepTimer = aiVars->StepTimer;
    u16 chargeCycles = aiVars->ChargeCycles;
    if (stepTimer == chargeCycles) {
        out.object = call_object_setPanelsFromCoordinates_battleObject_performMovementStep_8111A8C(objectAddr);
        out.result = update_collision_panels_object_updateCollisionPanels(objectAddr).delta_y;
    } else {
        out.result = chargeCycles;
    }

    /* Switch to the walking animation at the right step */
    stepTimer = aiVars->StepTimer;
    if (stepTimer == WALK_ANIM_STEP_TIMER) {
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
    }

    /* Decrement the step timer; non-negative means the move is still in progress */
    s32 decremented = stepTimer - 1;
    aiVars->StepTimer = decremented;
    if (decremented >= 0) {
        return out;
    }

    /* Timer expired: commit the future panel as the current one */
    u32 panelX = object->FuturePanelX;
    object->PanelX = panelX;
    u32 panelY = object->FuturePanelY;
    object->PanelY = panelY;

    out.object = (uintptr_t)objectAddr;
    call_object_removePanelReserve_battleObject_performMovementStep_8111A8C(panelX, panelY, (uintptr_t)objectAddr);
    call_object_setCoordinatesFromPanels_battleObject_performMovementStep_8111A8C(objectAddr);
    call_object_setCollisionPanelsToCurrent_battleObject_performMovementStep_8111A8C(objectAddr);
    call_object_clearFlag_battleObject_performMovementStep_8111A8C(OBJECT_FLAG_MOVE_PENDING, objectAddr);
    out.result = call_object_setFlag1_battleObject_performMovementStep_8111A8C(1 << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT,
                                                                               objectAddr);

    aiVars->AttackSucceeded = 1;
    /* original stores a halfword over AttackStep/StepInitialized */
    aiVars->AttackStep = AI_ATTACK_STEP_INTRO;
    aiVars->StepInitialized = 0;

    return out;
}

/* battleObject_performMovementStep_8111A8C(r5 = object, r7 = aiVars) -> r1, r5 */
Next battleObject_performMovementStep_8111A8C(void) {
    MovementStepResult res = battleObject_performMovementStep(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = res.result;
    R5 = res.object;
    RETURN_TO_CALLER();
}

/* ── ai_animEndResetAttack ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    FRAME_END_FLAG = 0x80,                         /* bit in the frame parameters set on the animation's end frame */
    RESET_ATTACK_STEP_ai_animEndResetAttack = 0x10 /* attack step an attack goes back to when it is reset */
};

/* When the object's current animation reaches its end frame, reset the AI attack
 * state: back to the idle animation, restart the step timer from the attack
 * duration, and set the attack step to normal.
 * Returns the object's sprite data from the frame parameter lookup. */
ObjectSprite *anim_end_reset_attack(BattleObject *obj, AIAttackVars *vars) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);

    if (frame.attr_flags & FRAME_END_FLAG) {
        obj->CurAnim = 0; /* animation: idle */
        vars->StepTimer = vars->AttackDuration;
        vars->AttackStep = RESET_ATTACK_STEP_ai_animEndResetAttack;
        vars->StepInitialized = 0;
    }
    return frame.sprite;
}

/* ai_animEndResetAttack(battle object, AI attack vars) -> end-frame flag, sprite data */
Next ai_animEndResetAttack(void) {
    ObjectSprite *sprite = anim_end_reset_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = FRAME_END_FLAG; /* the original always leaves the end-frame flag here */
    RETURN_TO_CALLER();
}

/* ── battle_setAIAttackVelocity_8111B06 ── */
/* Distance between neighbouring panel centres on each axis, in fixed point. */
enum { ATTACK_PANEL_WIDTH_FIXED = 0x280000, ATTACK_PANEL_HEIGHT_FIXED = 0x180000 };

/* Set the AI attack movement: zero velocities, write step timer and charge cycles,
 * then compute per-axis velocity as (panel size / step timer) * panel_delta when the
 * target panel differs from the current one on that axis. */
void set_attack_velocity(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    /* Clear both velocity fields */
    battle_obj->XVelocity = 0;
    battle_obj->YVelocity = 0;

    /* The charge cycle count is half of the step timer */
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_VELOCITY_STEP;
    attack_vars->ChargeCycles = AI_ATTACK_STEP_TIMER_VELOCITY_STEP >> 1;

    /* Y axis: cover the panel distance over the step timer */
    u32 delta_y = attack_vars->TargetPanelY - battle_obj->PanelY;
    if (delta_y != 0) {
        u32 speed_y = ATTACK_PANEL_HEIGHT_FIXED / AI_ATTACK_STEP_TIMER_VELOCITY_STEP;
        battle_obj->YVelocity = speed_y * delta_y;
    }

    /* X axis: same, with the panel width */
    u32 delta_x = attack_vars->TargetPanelX - battle_obj->PanelX;
    if (delta_x != 0) {
        u32 speed_x = ATTACK_PANEL_WIDTH_FIXED / AI_ATTACK_STEP_TIMER_VELOCITY_STEP;
        battle_obj->XVelocity = speed_x * delta_x;
    }
}

/* battle_setAIAttackVelocity_8111B06(r5 = battle object, r7 = AI attack vars) -> void */
Next battle_setAIAttackVelocity_8111B06(void) {
    set_attack_velocity(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchHitElementAttack_8111B4A ── */
/*
 * AI attack dispatcher (ai_dispatchHitElementAttack_8111B4A).
 *
 * An AI attack in progress carries a "attack step" byte in the attacker's
 * attack vars.  It is a byte offset into the handler table off_8111B5C, and
 * selects the step of the charge attack to run this frame.
 */

enum {
    /* attack step values: byte offsets into the handler table */
    STEP_BEGIN_CHARGE = 0,
    STEP_TICK_CHARGE = 4,
    STEP_SET_ANIM_ON_FLAG = 8,
    STEP_RESET_ANIM_ON_FLAG = 0xC,
    STEP_EXIT_AFTER_DELAY = 0x10,

    RESET_FRAME_FLAG = 0x80 /* frame parameter bit that restarts the animation */
};

u32 ai_begin_charge(BattleObject *object, AIAttackVars *attack_vars);
void tick_charge(BattleObject *object, AIAttackVars *attack);
SetAnimAndHitElementResult set_anim_and_attack_step_on_flag(BattleObject *battleObject, AIAttackVars *attackVars);
ObjectSprite *ai_resetAnimOnFrameFlag_impl(BattleObject *object, AIAttackVars *aiVars);
ExitDelayResult exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(BattleObject *r5,
                                                                                          u32 useAltExit,
                                                                                          AIAttackVars *attackVars);

/* Read the attacker's attack step and run its handler.  handlerValue receives
 * the handler's table entry before the call, then any value the step produces;
 * spriteValue is only written by the two animation steps. */
static void dispatch_attack_step_handler_sub_8111B4A(BattleObject *object, u32 useAltExit, AIAttackVars *attackVars,
                                                     u32 *handlerValue, u32 *spriteValue) {
    u32 element = attackVars->AttackStep;

    *handlerValue = off_8111B5C[element / sizeof(*off_8111B5C)]; /* table indexed by byte offset */

    switch (element) {
    case STEP_BEGIN_CHARGE:
        *handlerValue = ai_begin_charge(object, attackVars);
        break;
    case STEP_TICK_CHARGE:
        tick_charge(object, attackVars);
        break;
    case STEP_SET_ANIM_ON_FLAG: {
        SetAnimAndHitElementResult result = set_anim_and_attack_step_on_flag(object, attackVars);
        *handlerValue = result.frameFlagMask;
        *spriteValue = (uintptr_t)result.sprite;
        break;
    }
    case STEP_RESET_ANIM_ON_FLAG: {
        ObjectSprite *sprite = ai_resetAnimOnFrameFlag_impl(object, attackVars);
        *handlerValue = RESET_FRAME_FLAG;
        *spriteValue = (uintptr_t)sprite;
        break;
    }
    case STEP_EXIT_AFTER_DELAY:
        exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(object, 0, attackVars);
        break;
    default:
        break; /* past the end of the table: never happens */
    }
}

/* inputs: r2 r5 r6 r7 r10 lr -> outputs: r1 r3 r5 r8 r9 r10 r11 r12 */
Next ai_dispatchHitElementAttack_8111B4A(void) {
    dispatch_attack_step_handler_sub_8111B4A(G(BattleObject, R5), R6, G(AIAttackVars, R7), &R1, &R3);
    RETURN_TO_CALLER();
}

/* ── ai_beginChargeAttack_8111B70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_sub_8111B70(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

/* Charge timer length in AI cycles. */
enum { CHARGE_ATTACK_CYCLES = 30 };

/* Boss AI: begin charging an attack.
 * Switches the battle object to animation 4, sets the charge timer to 30
 * cycles, marks the object's charge flag, and records attack step 4 in the
 * AI attack variables. Returns the flags word object_setFlag1 left behind. */
u32 ai_begin_charge(BattleObject *object, AIAttackVars *attack_vars) {
    object->CurAnim = CUR_ANIM_DESPAWN;
    attack_vars->ChargeCycles = CHARGE_ATTACK_CYCLES;

    u32 set = call_object_setFlag1_sub_8111B70(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

    /* The original's 16-bit store at offset 0 covers AttackStep (low byte)
     * and StepInitialized (high byte); written as two byte stores, low first. */
    attack_vars->AttackStep = AI_ATTACK_STEP_START;
    attack_vars->StepInitialized = AI_ATTACK_STEP_START >> 8;
    return set;
}

/* ai_beginChargeAttack_8111B70(r5 = battle object, r7 = AI attack vars, lr) -> r1
 * r1 is whatever object_setFlag1 leaves behind; flags are clobbered freely. */
Next ai_beginChargeAttack_8111B70(void) {
    R1 = ai_begin_charge(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_tickCharge ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void throw_attack_variants_ai_spawnFirstAttackVariant(u32 count, BattleObject *object, AIAttackVars *attack);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CHARGE_COUNTER_CYCLES = 17, /* cycles before the release at which the counter window opens */
    THROW_CHARGE_COUNTER_TIME = 20,
    CHARGE_RELEASE_SOUND = 0x180
};

/* One cycle of the charge. Near the end the counter window opens; after the last one the charged objects are thrown,
 * as many as the attack's variant says. */
void tick_charge(BattleObject *object, AIAttackVars *attack) {
    if (attack->ChargeCycles == CHARGE_COUNTER_CYCLES) {
        set_counter_time(THROW_CHARGE_COUNTER_TIME, object, 0);
    }
    s32 cycles_left = attack->ChargeCycles - 1;
    attack->ChargeCycles = cycles_left;
    if (cycles_left < 0) {
        throw_attack_variants_ai_spawnFirstAttackVariant(attack->AttackVariant, object, attack);
        play_sound_effect(CHARGE_RELEASE_SOUND, 0);
        attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
}

Next ai_tickCharge(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, attack_vars = R7;
    tick_charge(G(BattleObject, object), G(AIAttackVars, attack_vars));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_setCurAnimAndHitElementOnFlag ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    FRAME_ATTR_HIT_FLAG = 0x80,     /* sprite frame attribute bit that marks the flagged frame */
    FLAGGED_FRAME_ATTACK_STEP = 0xC /* attack step set on that frame */
};

/* On the flagged animation frame, switch to the attack animation and set the attack step.
 * Returns the tested flag mask and the object's sprite from the frame lookup. */
SetAnimAndHitElementResult set_anim_and_attack_step_on_flag(BattleObject *battleObject, AIAttackVars *attackVars) {
    struct sprite_frame_params_sprite_getFrameParameters frameParams =
        read_sprite_frame_params((ObjectHeader *)battleObject);

    if (frameParams.attr_flags & FRAME_ATTR_HIT_FLAG) {
        battleObject->CurAnim = CUR_ANIM_ATTACK_START;
        attackVars->StepAndInitFlag = FLAGGED_FRAME_ATTACK_STEP;
    }

    return (SetAnimAndHitElementResult){FRAME_ATTR_HIT_FLAG, frameParams.sprite};
}

Next ai_setCurAnimAndHitElementOnFlag(void) {
    SetAnimAndHitElementResult result = set_anim_and_attack_step_on_flag(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.frameFlagMask;
    RETURN_TO_CALLER();
}

/* ── ai_resetAnimOnFrameFlag ── */
enum {
    FRAME_PARAM_RESET_FLAG = 0x80,                   /* frame parameter bit that marks an animation's reset frame */
    RESET_ATTACK_STEP_ai_resetAnimOnFrameFlag = 0x10 /* attack step the attack gets when the animation restarts */
};

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* Restart the object's current animation and reset the attack's elements when the
 * animation is on its "reset" frame (bit 7 of the frame parameters).
 * Returns the object's sprite, as found by the frame parameter lookup. */
ObjectSprite *ai_resetAnimOnFrameFlag_impl(BattleObject *object, AIAttackVars *aiVars) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);

    if (frame.attr_flags & FRAME_PARAM_RESET_FLAG) {
        object->CurAnim = 0;
        /* attack step first, then the attack element */
        aiVars->AttackStep = RESET_ATTACK_STEP_ai_resetAnimOnFrameFlag;
        aiVars->StepInitialized = 0;
    }
    return frame.sprite;
}

Next ai_resetAnimOnFrameFlag(void) {
    ObjectSprite *sprite = ai_resetAnimOnFrameFlag_impl(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = FRAME_PARAM_RESET_FLAG;
    RETURN_TO_CALLER();
}

/* ── ai_spawnFirstAttackVariant ── */
bool spawn_attack_variant(u32 variant, BattleObject *object, AIAttackVars *attack);

enum { THROWN_ATTACK_VARIANTS = 5 };

/* Throw up to `count` objects, one for each of the attack's variants that finds a panel to land on. */
void throw_attack_variants_ai_spawnFirstAttackVariant(u32 count, BattleObject *object, AIAttackVars *attack) {
    attack->AttackBoost2 = 0;
    for (u32 variant = 0; variant < THROWN_ATTACK_VARIANTS; variant++) {
        if (spawn_attack_variant(variant, object, attack) && --count == 0) {
            break;
        }
    }
}

Next ai_spawnFirstAttackVariant(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, attack_vars = R7;
    throw_attack_variants_ai_spawnFirstAttackVariant(R0, G(BattleObject, object), G(AIAttackVars, attack_vars));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnVariant ── */
u32 object_read_flags(BattleObject *object);
PanelRegion alliance_panel_region(u8 *out_list, BattleObject *battle_obj);
ai_target_result ai_setClosestEnemyPanelTarget_body(u8 *target_panel_xy, BattleObject *attacker,
                                                    AIAttackVars *attack_vars, const u32 *panel_param_table);
u32 get_enemy_column_panels(u8 *panelList, BattleObject *object, AIAttackVars *attackVars, const u32 *filterTable,
                            u32 *filterSet, u32 *filterClear, u32 *panelInfo);
EnemyPanelCountResult count_enemy_filtered_panels(u8 *panelList, BattleObject *object, AIAttackVars *attackVars,
                                                  const u32 *filterTable);
PanelRegion enemy_side_panel_region(const u32 *panel_param_table, BattleObject *battle_object, u8 *out_list);
PanelRegion get_panel_region_from_alliance_param(const u32 *panel_param_table, BattleObject *object, u8 *out_list);
PositiveRngResult step_positive_rng(void);
FrontDirection front_direction_of(BattleObject *obj);
SpawnType5Result spawn_type5_from_object(u32 x, u32 y, u32 z, u32 params, BattleObject *sourceObject, u32 damage,
                                         BattleObject *relatedObject);

/* The ways to choose where the thrown object lands: indices of off_8111C74 (ai_setClosestEnemyPanelTarget,
 * ai_getEnemyColumnPanels, ai_countEnemyFilteredPanels, battle_getEnemySidePanelRegion,
 * ai_getPanelRegionFromAllianceParam) */
enum {
    LANDING_CLOSEST_ENEMY = 0,
    LANDING_ENEMY_BACK_COLUMN = 1,
    LANDING_ENEMY_MIDDLE_COLUMN = 2,
    LANDING_ENEMY_SIDE = 3,
    LANDING_ALLIANCE_REGION = 4
};
enum {
    FLAGS_LANDING_BY_ALLIANCE = 0xA000, /* with one of these object flags, the region of the alliance is used */
    LANDING_LIST_SIZE = 0x18,
    THROW_X_OFFSET = 3 << 16,
    THROW_Z_OFFSET = 0x0C << 16,
    THROW_FRAMES_ai_attackSpawnVariant = 0x28
};
/* A listed panel: y in the high four bits, x in the low three */
enum { LANDING_Y_SHIFT = 4, LANDING_X_MASK = 7 };
/* The parameters of the thrown object, from the low byte: step timer, frames, landing x, landing y */
enum { THROW_FRAMES_SHIFT = 8, THROW_X_SHIFT = 16, THROW_Y_SHIFT = 24 };

/* List the panels where the object may land. Returns their number. */
static u32 list_landing_panels(u32 variant, BattleObject *object, AIAttackVars *attack, u8 *panels) {
    if (object_read_flags(object) & FLAGS_LANDING_BY_ALLIANCE) {
        return alliance_panel_region(panels, object).count;
    }
    switch (variant) {
    case LANDING_CLOSEST_ENEMY:
        return ai_setClosestEnemyPanelTarget_body(panels, object, attack, landing_panel_filters).success;
    case LANDING_ENEMY_BACK_COLUMN: {
        u32 required, excluded, panel_info;
        return get_enemy_column_panels(panels, object, attack, landing_panel_filters, &required, &excluded,
                                       &panel_info);
    }
    case LANDING_ENEMY_MIDDLE_COLUMN:
        return count_enemy_filtered_panels(panels, object, attack, landing_panel_filters).count;
    case LANDING_ENEMY_SIDE:
        return enemy_side_panel_region(landing_panel_filters, object, panels).count;
    case LANDING_ALLIANCE_REGION:
        return get_panel_region_from_alliance_param(landing_region_filters, object, panels).count;
    default: /* no such way in the table */
        return 0;
    }
}

/* Throw an object at a random one of the panels that this variant allows. Returns whether there was one. */
bool spawn_attack_variant(u32 variant, BattleObject *object, AIAttackVars *attack) {
    u8 panels[LANDING_LIST_SIZE];
    u32 count = list_landing_panels(variant, object, attack, panels);
    if (count == 0) {
        return false;
    }
    u32 panel = panels[step_positive_rng().value % count];
    u32 params = (panel >> LANDING_Y_SHIFT) << THROW_Y_SHIFT | (panel & LANDING_X_MASK) << THROW_X_SHIFT |
                 THROW_FRAMES_ai_attackSpawnVariant << THROW_FRAMES_SHIFT | (u8)attack->StepTimer;
    u32 x = object->XCoord + front_direction_of(object).facing_multiplier * THROW_X_OFFSET;
    /* the callback field holds the related object of the thrown one here */
    spawn_type5_from_object(x, object->YCoord, object->ZCoord + THROW_Z_OFFSET, params, object,
                            attack->DamageAndExtraDamage, (BattleObject *)(uintptr_t)attack->PanelChooseCallback);
    return true;
}

/* ai_attackSpawnVariant(r0 = variant, r5 = battle object, r7 = AI attack vars) -> r0 = spawned */
Next ai_attackSpawnVariant(void) {
    R0 = spawn_attack_variant(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_setClosestEnemyPanelTarget ── */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

enum {
    PANEL_Y_SHIFT = 4 /* the target byte holds x in the low nibble and y above it */
};

/* Aim the calling AI's attack at the panel of the closest enemy, if that panel is legal. */
ai_target_result ai_setClosestEnemyPanelTarget_body(u8 *target_panel_xy, BattleObject *attacker,
                                                    AIAttackVars *attack_vars, const u32 *panel_param_table) {
    /* Flip the alliance to search the opposing team */
    BattleObject *enemy = find_closest_enemy(attacker->Alliance ^ 1, attacker).object;

    u32 enemy_x = enemy->PanelX;
    u32 enemy_y = enemy->PanelY;

    /* Get the alliance-dependent panel flag masks */
    PanelParamPair masks = get_alliance_dependent_panel_param_args(panel_param_table, attacker);

    /* Verify the enemy's panel is a legal target position */
    PanelCheckResult_object_checkPanelParameters check = check_panel_flags(enemy_x, enemy_y, masks.param, masks.args);

    ai_target_result target;

    if (check.result == 0) {
        target.success = 0;
        target.packed_y = check.panel_aux;
        return target;
    }

    /* Valid target: pack x and y into the attack-target byte */
    u32 target_x = enemy->PanelX;
    u32 shifted_y = enemy->PanelY << PANEL_Y_SHIFT;
    *target_panel_xy = target_x | shifted_y;

    /* Store the enemy's panel x as the attack-boost parameter */
    attack_vars->AttackBoost2 = enemy->PanelX;

    target.success = 1;
    target.packed_y = shifted_y;
    return target;
}

/* ai_setClosestEnemyPanelTarget: r4 r5 r7 r10 -> r0, r1 */
Next ai_setClosestEnemyPanelTarget(void) {
    ai_target_result result =
        ai_setClosestEnemyPanelTarget_body(G(u8, R4), G(BattleObject, R5), G(AIAttackVars, R7), G(u32, A_off_8111D70));
    R0 = result.success;
    R1 = result.packed_y;
    RETURN_TO_CALLER();
}

/* ── ai_getEnemyColumnPanels ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);

enum {
    FIRST_BACK_COLUMN = 1,                          /* back column of the left side */
    BACK_COLUMN_SPACING_ai_getEnemyColumnPanels = 5 /* columns between the two sides' back columns */
};

/* Find eligible panels in the enemy's back column, skipping the excluded column.
 * Returns the number of panels written to the list.
 * filterSet and filterClear receive the alliance's panel filter before the column is scanned
 * (the scan may leave other values there); they are not written when the column is excluded. */
u32 get_enemy_column_panels(u8 *panelList, BattleObject *object, AIAttackVars *attackVars, const u32 *filterTable,
                            u32 *filterSet, u32 *filterClear, u32 *panelInfo) {
    u32 alliance = object->Alliance;
    u32 enemyColumn = (alliance ^ 1u) * BACK_COLUMN_SPACING_ai_getEnemyColumnPanels + FIRST_BACK_COLUMN;
    u32 excludedColumn = attackVars->AttackBoost2;

    if (enemyColumn == excludedColumn) {
        *panelInfo = excludedColumn;
        return 0;
    }

    PanelParamPair filter = get_alliance_dependent_panel_param_args(filterTable, object);
    *filterSet = filter.param;
    *filterClear = filter.args;
    PanelColumnScan scan = scan_panel_column(enemyColumn, panelList, *filterSet, *filterClear);

    *panelInfo = scan.last_row_value;
    return scan.count;
}

Next ai_getEnemyColumnPanels(void) {
    u32 attackVars = R7;
    u32 panelInfo;
    R0 = get_enemy_column_panels(G(u8, R4), G(BattleObject, R5), G(AIAttackVars, attackVars), G(u32, A_off_8111D70),
                                 &R2, &R3, &panelInfo);
    R1 = panelInfo;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_countEnemyFilteredPanels ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);

enum {
    PANEL_COLUMNS_PER_SIDE = 3,
    FIRST_SIDE_MIDDLE_COLUMN = 2, /* middle column of alliance 0's side */
};

/* Count the panels in the middle column of the enemy's side that pass the
 * alliance's panel filter, listing their IDs in panelList. */
EnemyPanelCountResult count_enemy_filtered_panels(u8 *panelList, BattleObject *object, AIAttackVars *attackVars,
                                                  const u32 *filterTable) {
    u32 enemyAlliance = object->Alliance ^ 1u;
    u32 column = enemyAlliance * PANEL_COLUMNS_PER_SIDE + FIRST_SIDE_MIDDLE_COLUMN;
    u32 excludedColumn = attackVars->AttackBoost2;

    /* Skip the enemy's middle column if the attack excludes it. */
    if (column == excludedColumn) {
        return (EnemyPanelCountResult){0, excludedColumn};
    }

    PanelParamPair filter = get_alliance_dependent_panel_param_args(filterTable, object);
    PanelColumnScan scan = scan_panel_column(column, panelList, filter.param, filter.args);

    return (EnemyPanelCountResult){scan.count, scan.last_row_value};
}

Next ai_countEnemyFilteredPanels(void) {
    u32 attackVars = R7;
    EnemyPanelCountResult result =
        count_enemy_filtered_panels(G(u8, R4), G(BattleObject, R5), G(AIAttackVars, attackVars), G(u32, A_off_8111D70));
    R0 = result.count;
    R1 = result.columnResult;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── battle_getEnemySidePanelRegion ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelRegion get_panel_region(u32 x, u32 y, u32 required_flags, u32 forbidden_flags, u32 shape, u32 alliance,
                             u8 *out_list);

enum {
    REGION_CENTER_COLUMN_BASE = 3, /* center column is this plus the enemy alliance */
    REGION_CENTER_ROW = 2,
    ENEMY_SIDE_REGION_SHAPE = 0x21
};

/* battle_getEnemySidePanelRegion: collects the panels of the enemy side's region into out_list.
 * Gets the alliance-dependent panel params, then fetches the panel region for the
 * object's flipped alliance. */
PanelRegion enemy_side_panel_region(const u32 *panel_param_table, BattleObject *battle_object, u8 *out_list) {
    /* The center column is derived from the alliance before the first call. */
    u32 center_column = (battle_object->Alliance ^ 1) + REGION_CENTER_COLUMN_BASE;

    PanelParamPair params = get_alliance_dependent_panel_param_args(panel_param_table, battle_object);

    /* The alliance is read again after the first call. */
    u32 enemy_alliance = battle_object->Alliance ^ 1;

    return get_panel_region(center_column, REGION_CENTER_ROW, params.param, params.args, ENEMY_SIDE_REGION_SHAPE,
                            enemy_alliance, out_list);
}

/* Thin adapter: r4 = output panel list, r5 = battle object, r7 = caller's r7 (restored on return). */
Next battle_getEnemySidePanelRegion(void) {
    u32 caller_r7 = R7;
    PanelRegion region = enemy_side_panel_region(G(u32, A_off_8111D70), G(BattleObject, R5), G(u8, R4));
    R0 = region.count;
    R1 = region.r1_left;
    R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackGetAlliancePanelRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_ai_attackGetAlliancePanelRegion;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_attackGetAlliancePanelRegion
call_GetAllianceDependentPanelParamArgs_ai_attackGetAlliancePanelRegion(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_attackGetAlliancePanelRegion){result.param, result.args};
}

PanelRegion get_panel_region(u32 x, u32 y, u32 required_flags, u32 forbidden_flags, u32 shape, u32 alliance,
                             u8 *out_list);

enum {
    ALLIANCE_COLUMN_SPACING = 5, /* columns between the two sides' origin panels */
    ORIGIN_COLUMN = 1,           /* origin column for alliance 0 */
    ORIGIN_ROW = 2,
    ATTACK_PANEL_SHAPE = 0x23
};

/* ai_attackGetAlliancePanelRegion: 08111D28-08111D46 THUMB, bn6f asm32.s:8727
 *
 * Collects the panels of the attack's region for an object's side.
 * GetAllianceDependentPanelParamArgs picks the panel flag filters for the
 * object's alliance, and object_getPanelRegion writes the matching panels
 * around that side's origin panel to the output list.
 */
PanelRegion alliance_panel_region(u8 *out_list, BattleObject *battle_obj) {
    u32 origin_column = battle_obj->Alliance * ALLIANCE_COLUMN_SPACING + ORIGIN_COLUMN;

    /* Fetch the alliance-dependent panel flag filters. */
    call_GetAllianceDependentPanelParamArgs_result_ai_attackGetAlliancePanelRegion filters =
        call_GetAllianceDependentPanelParamArgs_ai_attackGetAlliancePanelRegion(A_off_8111D70, battle_obj);

    return get_panel_region(origin_column, ORIGIN_ROW, filters.param, filters.args, ATTACK_PANEL_SHAPE,
                            battle_obj->Alliance, out_list);
}

/* sub_08111D28(r4 = output panel list, r5 = battle object) -> r0, r1; r2, r3 as the region search leaves them; r5, r7 unchanged */
Next ai_attackGetAlliancePanelRegion(void) {
    PanelRegion region = alliance_panel_region(G(u8, R4), G(BattleObject, R5));
    R0 = region.count;
    R1 = region.r1_left;
    RETURN_TO_CALLER();
}

/* ── ai_getPanelRegionFromAllianceParam ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelRegion get_panel_region(u32 x, u32 y, u32 required_flags, u32 forbidden_flags, u32 shape, u32 alliance,
                             u8 *out_list);

enum {
    LEFT_BACK_COLUMN = 1,    /* back column of alliance 0 */
    BACK_COLUMN_SPACING = 5, /* columns from one side's back column to the other's */
    MIDDLE_ROW = 2,
    SEARCH_REGION_SHAPE = 0x23
};

/* ai_getPanelRegionFromAllianceParam (0x08111D46): collect the panels of a region
 * around the middle of the object's back column, filtered by the panel flags that
 * the table holds for its alliance. The panels are written to out_list. */
PanelRegion get_panel_region_from_alliance_param(const u32 *panel_param_table, BattleObject *object, u8 *out_list) {
    u32 column = object->Alliance * BACK_COLUMN_SPACING + LEFT_BACK_COLUMN;
    PanelParamPair params = get_alliance_dependent_panel_param_args(panel_param_table, object);

    return get_panel_region(column, MIDDLE_ROW, params.param, params.args, SEARCH_REGION_SHAPE, object->Alliance,
                            out_list);
}

/* ai_getPanelRegionFromAllianceParam: r0 and r1 are the region lookup's results, r2 and r3 stay as that
 * lookup left them, and the caller's r7 comes back unchanged. */
Next ai_getPanelRegionFromAllianceParam(void) {
    u32 caller_r7 = R7;
    PanelRegion region = get_panel_region_from_alliance_param(G(u32, A_byte_8111D80), G(BattleObject, R5), G(u8, R4));
    R0 = region.count;
    R1 = region.r1_left;
    R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── ai_beginNewTurn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object);
/* generated wrapper: battle_ResetObjectActionState_80165B8 calls its typed function reset_object_action_state_battle_ResetObjectActionState_80165B8 directly (C values, no guest registers) */
static inline void call_battle_ResetObjectActionState_80165B8(BattleObject *object) {
    reset_object_action_state_battle_ResetObjectActionState_80165B8(object);
}

/* Start of turn for an AI-controlled object: reset the turn counter to 1 and
 * clear the object's current action state. (battle_object = battle object, ai_state = AI state) */
static void ai_begin_new_turn(AIState *ai_state, BattleObject *battle_object) {
    /* 16-bit store covering TurnCounter (0x04) and AttackCounter (0x05): the header
     * has no u16 member at 0x04, so the width is kept through a u16 view of TurnCounter. */
    *(u16 *)&ai_state->TurnCounter = 1;
    call_battle_ResetObjectActionState_80165B8(battle_object);
}

Next ai_beginNewTurn(void) {
    ai_begin_new_turn(G(AIState, R6), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchSetupAttackPlan_8111DFC ── */
void setup_attack_plan(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);

/* Byte offsets into the AI script table, as held by the AI state's script id. */
enum { SCRIPT_SETUP_ATTACK_PLAN = 0 };

/* Run the AI script routine selected by this state's script id. */
static void run_ai_script_sub_8111DFC(AIData *ai_data, BattleObject *object, AIState *ai_state,
                                      AIAttackVars *attack_vars) {
    switch (ai_state->ScriptId) {
    case SCRIPT_SETUP_ATTACK_PLAN:
        setup_attack_plan(ai_data, object, ai_state, attack_vars);
        break;
    default:
        break; /* past the end of the script table: out of domain */
    }
}

/* ai_dispatchSetupAttackPlan_8111DFC(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack variables).
 * r4 and r6 are kept across the script routine; its other results stay in the registers. */
Next ai_dispatchSetupAttackPlan_8111DFC(void) {
    u32 ai_data = R4;
    u32 ai_state = R6;
    run_ai_script_sub_8111DFC(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R4 = ai_data;
    R6 = ai_state;
    RETURN_TO_CALLER();
}

/* ── ai_setupAttackPlan ── */
bool try_use_selected_chip_battleObject_tryUseSelectedChip_8111FAE(BattleObject *object, AIAttackVars *attack_vars,
                                                                   u32 *last_value);
FrontPanelCheck check_front_panel_side(BattleObject *object_addr, BattleObject *obj);
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);
u32 object_read_flags(BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);
check_panel_at_object_offset_result setup_sweep_direction(BattleObject *object_addr, BattleObject *object,
                                                          AIState *ai_state);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
u32 dispatch_move_and_hit_step(BattleObject *object, AIAttackVars *vars);

enum {
    /* offsets into the enemy actors handed to the actor count; the first is the special attack mark */
    SPECIAL_MARK_OFFSET = oBattleObject_ExtraVars,
    SECOND_PARAM_OFFSET = 0x73,
    THIRD_PARAM_OFFSET = 0x78,
    /* the special attack is refused once this many enemy actors are marked */
    SPECIAL_ATTACK_USER_LIMIT = 2,

    ACTION_SWEEP_ATTACK = 0xA,
    ACTION_SPECIAL_ATTACK = 0xB,

    STRONG_ENEMY_VERSION = 2,
    VARIANT_BASIC = 1,
    VARIANT_NORMAL = 2,
    VARIANT_STRONG = 3,

    FLAGS_FORCE_BASIC_VARIANT = 0xA000,
    FLAGS_LONGER_SWEEP = 0x8000,
    LONGER_SWEEP_EXTRA_FRAMES = 0x3C
};

/* True if the special attack can be used: the front panel side check passes and fewer than two
 * marked actors are on the field. The secondary values of the checks go to *last_value. */
static bool can_use_special_attack(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars,
                                   u32 *last_value) {
    FrontPanelCheck front = check_front_panel_side(object, object);
    *last_value = front.panel_attr;
    if (front.result == 0) {
        return false;
    }

    NonzeroParamSum actors = find_nonzero_params(SPECIAL_MARK_OFFSET, SECOND_PARAM_OFFSET, THIRD_PARAM_OFFSET, object);
    *last_value = actors.sum;
    return (s32)actors.count < SPECIAL_ATTACK_USER_LIMIT;
}

/* Set up the special attack and mark it as used for this turn. */
static void plan_special_attack(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;

    /* per-version damage and timings */
    u32 version = ai_data->Version_16;
    attack_vars->Damage = byte_8111F02[version];
    attack_vars->StepTimer = byte_8111EF6[version];
    attack_vars->AttackDuration = byte_8111EFC[version];

    attack_vars->PanelChooseCallback = (uintptr_t)&object->ExtraWord60;

    u32 variant = VARIANT_NORMAL;
    if (ai_data->Version_16 >= STRONG_ENEMY_VERSION) {
        variant = VARIANT_STRONG;
    }
    attack_vars->AttackVariant = variant;
    if (object_read_flags(object) & FLAGS_FORCE_BASIC_VARIANT) {
        attack_vars->AttackVariant = VARIANT_BASIC;
    }

    set_attack_zero(ACTION_SPECIAL_ATTACK, object);
    ai_state->TurnCounter = 1;
    object->ExtraWord60 = 1;
}

/* Regular attack setup: pick the target panel and its parameters, then start the first step. */
static void plan_sweep_attack(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars,
                              u32 *last_value) {
    ai_state->TurnCounter = 0;

    /* target the sweep's panel, or the object's own panel if there is none */
    check_panel_at_object_offset_result sweep = setup_sweep_direction(object, object, ai_state);
    *last_value = sweep.y;
    u32 target_x = sweep.x;
    u32 target_y = sweep.y;
    if (target_x == 0) {
        target_x = object->PanelX;
        target_y = object->PanelY;
    }
    attack_vars->TargetPanelX = target_x;
    attack_vars->TargetPanelY = target_y;

    PanelParamPair params = get_alliance_dependent_panel_param_args(byte_8111F60, object);
    attack_vars->AiAttackParamWord = params.param;
    attack_vars->PanelParamFlags2 = params.args;

    u32 version = ai_data->Version_16;
    attack_vars->AttackDuration = byte_8111EF0[version];
    if (object_read_flags(object) & FLAGS_LONGER_SWEEP) {
        attack_vars->AttackDuration += LONGER_SWEEP_EXTRA_FRAMES;
    }

    attack_vars->TargetObjectPtr = NULL;
    attack_vars->PanelChooseCallback = A_battle_hasTwoOrMoreActorsWithParam + 1;
    set_attack_zero(ACTION_SWEEP_ATTACK, object);
    *last_value = dispatch_move_and_hit_step(object, attack_vars);
}

/* Decide the AI's next attack, unless it uses its selected chip instead. The battle object's address
 * and the helpers' secondary values are stored as soon as each helper returns, so that anything a
 * later helper leaves there still takes precedence. */
static void plan_attack(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars,
                        u32 *last_value, u32 *object_address) {
    if (object->ExtraWord60 == 1) {
        object->ExtraWord60 = 0;
    }

    *object_address = (uintptr_t)object;
    if (try_use_selected_chip_battleObject_tryUseSelectedChip_8111FAE(object, attack_vars, last_value)) {
        return;
    }

    /* the special attack is only considered when the previous turn did not use it */
    if (ai_state->TurnCounter == 0 && can_use_special_attack(ai_data, object, ai_state, attack_vars, last_value)) {
        plan_special_attack(ai_data, object, ai_state, attack_vars);
    } else {
        plan_sweep_attack(ai_data, object, ai_state, attack_vars, last_value);
    }
}

/* Decide the AI's next attack, for callers that only need the memory effects. */
void setup_attack_plan(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    u32 last_value;
    u32 object_address;
    plan_attack(ai_data, object, ai_state, attack_vars, &last_value, &object_address);
}

/* ai_setupAttackPlan(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) */
Next ai_setupAttackPlan(void) {
    plan_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1, &R5);
    RETURN_TO_CALLER();
}

/* ── ai_setupSweepDirection ── */
FrontDirection front_direction_of(BattleObject *obj);
check_panel_at_object_offset_result check_panel_at_object_offset(u32 x_offset, BattleObject *object_addr,
                                                                 BattleObject *object);

/* Values of the AI's attack counter as used by the sweep attack. */
enum { SWEEP_FORWARD = 0, SWEEP_REVERSE = 1 };

/* A zero attack counter selects a forward sweep. Reverse when blocked,
 * then fall back to forward if the reverse panel is blocked too.
 * Returns the result of the last panel check made. */
check_panel_at_object_offset_result setup_sweep_direction(BattleObject *object_addr, BattleObject *object,
                                                          AIState *ai_state) {
    u32 front = front_direction_of(object).facing_multiplier;
    u8 sweep = ai_state->AttackCounter;
    check_panel_at_object_offset_result panel;

    if (sweep == SWEEP_FORWARD) {
        panel = check_panel_at_object_offset(front, object_addr, object);
        if (panel.x != 0) {
            ai_state->AttackCounter = sweep;
            return panel;
        }
        sweep = SWEEP_REVERSE;
    }

    panel = check_panel_at_object_offset(0u - front, object_addr, object);
    if (panel.x == 0) {
        sweep = SWEEP_FORWARD;
        panel = check_panel_at_object_offset(front, object_addr, object);
    }

    ai_state->AttackCounter = sweep;
    return panel;
}

Next ai_setupSweepDirection(void) {
    check_panel_at_object_offset_result panel =
        setup_sweep_direction(G(BattleObject, R5), G(BattleObject, R5), G(AIState, R6));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelAtObjectOffset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param_word;
    u32 args_addr;
} call_GetAllianceDependentPanelParamArgs_result_battle_checkPanelAtObjectOffset;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_checkPanelAtObjectOffset
call_GetAllianceDependentPanelParamArgs_battle_checkPanelAtObjectOffset(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_checkPanelAtObjectOffset){result.param, result.args};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* Result of battle_checkPanelAtObjectOffset: the coordinates that were checked
 * (x forced to 0 when the check fails). */

/* Check the panel at (object's panel x + x_offset, object's panel y) against the
 * alliance-dependent panel rules. Reports the checked x on success, 0 on failure.
 * object_addr is the object's guest address; object is the same object as a pointer. */
check_panel_at_object_offset_result check_panel_at_object_offset(u32 x_offset, BattleObject *object_addr,
                                                                 BattleObject *object) {
    u32 x = x_offset + object->PanelX;
    u32 y = object->PanelY;

    /* Panel rules that depend on which side owns the object. */
    call_GetAllianceDependentPanelParamArgs_result_battle_checkPanelAtObjectOffset rules =
        call_GetAllianceDependentPanelParamArgs_battle_checkPanelAtObjectOffset(A_byte_8111F60, object_addr);

    PanelCheckResult_object_checkPanelParameters check = check_panel_flags(x, y, rules.param_word, rules.args_addr);

    check_panel_at_object_offset_result out = {0};
    if (check.result != 0) {
        out.x = x;
    }
    out.y = y;
    out.side_result_b = (uintptr_t)object_addr;
    return out;
}

Next battle_checkPanelAtObjectOffset(void) {
    check_panel_at_object_offset_result res =
        check_panel_at_object_offset(R0, G(BattleObject, R5), G(BattleObject, R5));
    R0 = res.x;
    R1 = res.y;
    RETURN_TO_CALLER();
}

/* ── ai_checkFrontPanelSide ── */
/* Bit set in a panel's parameters for the back (blue) half of the field.
 * An alliance value of 1 is scaled by this same bit. */
#define PANEL_SIDE_BIT 0x20

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_checkFrontPanelSide(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Returns the status flags word of the panel at the given coordinates. */
u32 get_panel_parameters(u32 object, u32 extra);

/* Check whether the panel in front of an object lies on the object's own side of the field. The
 * panel's side is encoded in PANEL_SIDE_BIT of its panel parameters (set = back/blue half, clear =
 * front/red half); the object's alliance value holds the same encoding scaled by PANEL_SIDE_BIT. The
 * result is 0 when the two match (the panel is on the object's own side), else 1. side_mask is the
 * PANEL_SIDE_BIT constant the original keeps in its scratch operand register on every path. */

/* object_addr is the guest address the direction call takes; obj is the same
 * object as a typed pointer for the field reads. */
FrontPanelCheck check_front_panel_side(BattleObject *object_addr, BattleObject *obj) {
    FrontPanelCheck out;

    /* Direction the object faces, then the panel that lies in front of it. */
    u32 facing = call_object_getFrontDirection_ai_checkFrontPanelSide(object_addr);
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 attr = get_panel_parameters(facing + panel_x, panel_y);

    u32 side_bit = attr & PANEL_SIDE_BIT;
    u32 own_bit = obj->Alliance * PANEL_SIDE_BIT;

    if (side_bit == own_bit) {
        out.result = 0;
    } else {
        out.result = 1;
    }

    out.panel_attr = side_bit;
    out.side_bit = side_bit;
    out.own_bit = own_bit;
    out.side_mask = PANEL_SIDE_BIT;
    return out;
}

Next ai_checkFrontPanelSide(void) {
    FrontPanelCheck res = check_front_panel_side(G(BattleObject, R5), G(BattleObject, R5));
    R0 = res.result;
    R1 = res.panel_attr;
    R3 = res.side_mask;
    RETURN_TO_CALLER();
}

/* ── battle_hasTwoOrMoreActorsWithParam ── */
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);
FrontPanelCheck check_front_panel_side(BattleObject *object_addr, BattleObject *obj);

enum {
    SCAN_VALUE_OFFSET = 0x60, /* where in each actor the scan looks for a nonzero value */
    SCAN_INITIAL_SUM_battle_hasTwoOrMoreActorsWithParam = 0x73, /* sum argument handed to the actor scan */
    SCAN_THIRD_ARG = 0x78,                                      /* third argument handed to the actor scan */
    MIN_ACTORS_FOR_CHECK = 2, /* matching actors needed to run the front panel check */
};

/* Result values of battle_hasTwoOrMoreActorsWithParam. */
typedef struct {
    u32 result;
    u32 paramSum;
} BattleTwoActorsResult;

/* Count the enemy actors with a nonzero value in their extra variables. With at least
 * two, return the front panel side check of the object and store its side mask;
 * otherwise the result is 0, the sum comes from the scan and the side mask is left
 * as the scan left it. */
static BattleTwoActorsResult battle_has_two_or_more_actors(BattleObject *object, AIData *ai_data, AIState *ai_state,
                                                           AIAttackVars *attack_vars, u32 *side_mask_out) {
    NonzeroParamSum scan = find_nonzero_params(SCAN_VALUE_OFFSET, SCAN_INITIAL_SUM_battle_hasTwoOrMoreActorsWithParam,
                                               SCAN_THIRD_ARG, object);
    BattleTwoActorsResult out;
    *side_mask_out = ACTORS_SEARCHED_PER_SIDE;

    out.paramSum = scan.sum;

    if ((s32)scan.count < MIN_ACTORS_FOR_CHECK) {
        out.result = 0;
        return out;
    }

    FrontPanelCheck front = check_front_panel_side(object, object);
    out.result = front.result;
    out.paramSum = front.panel_attr;
    *side_mask_out = front.side_mask;
    return out;
}

Next battle_hasTwoOrMoreActorsWithParam(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7, saved_r5 = R5;
    BattleTwoActorsResult res = battle_has_two_or_more_actors(G(BattleObject, R5), G(AIData, saved_r4),
                                                              G(AIState, saved_r6), G(AIAttackVars, saved_r7), &R3);
    R0 = res.result;
    R1 = res.paramSum;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_tryUseSelectedChip_8111FAE ── */
ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
u32 battle_get_chip_use_frame_counter(void);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);
void decrement_chip_held_and_clear_chip(BattleObject *object);

enum { SELECTED_CHIP_USE_ID_MASK = 0x1FF, SELECTED_CHIP_USE_MIN_FRAMES = 300 };

/* Use the object's selected chip if it has one and the chip frame counter has reached 300 frames.
 * Returns whether it did. last_value receives the last thing looked at: the chip's use frames, the frame
 * limit, or the value the attack was cleared with. */
bool try_use_selected_chip_battleObject_tryUseSelectedChip_8111FAE(BattleObject *object, AIAttackVars *attack_vars,
                                                                   u32 *last_value) {
    ChipSelection_battle_getSelectedChipForUse_800ED90 selected =
        select_chip_for_use(object, 0, (Struct2035280 *)object, 0, (uintptr_t)attack_vars);
    *last_value = selected.chip_stat;
    if (selected.chips_held == 0) {
        return false;
    }

    *last_value = SELECTED_CHIP_USE_MIN_FRAMES;
    if ((s32)battle_get_chip_use_frame_counter() < SELECTED_CHIP_USE_MIN_FRAMES) {
        return false;
    }

    ChipParamsResult params = write_chip_params(selected.chip & SELECTED_CHIP_USE_ID_MASK, object, attack_vars, true);
    *last_value = set_object_attack(object, params.chipByteB, 0).targetClearValue;
    decrement_chip_held_and_clear_chip(object);
    return true;
}

/* battleObject_tryUseSelectedChip_8111FAE(r5 = battle object, r7 = attack vars) -> r0 = chip used, r1 */
Next battleObject_tryUseSelectedChip_8111FAE(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R0 = try_use_selected_chip_battleObject_tryUseSelectedChip_8111FAE(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}
