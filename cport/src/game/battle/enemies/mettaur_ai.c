/*
 * battle/enemies/mettaur_ai.c
 * The AI of the virus Mettaur.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_attackTimerTick_8109CBC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CompactResult remove_from_next_list(u32 entry, u32 value);
/* generated wrapper: battleObject_removeFromNextList_800AA40 calls its typed function remove_from_next_list directly (C values, no guest registers) */
static inline void call_battleObject_removeFromNextList_800AA40(u32 entry, u32 value) {
    remove_from_next_list(entry, value);
}

UniqueAddResult list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(u32 listArg, u32 value);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* battle_attackTimerTick_8109CBC: count down the attack step timer. While it is still
 * running, return. When it runs out: if the scratch word is set, move the object's
 * list entry (remove, then re-add) and clear the scratch word. Then exit the attack state.
 * The two pass-through values are unchanged while the timer runs; after the exit they
 * are what leaving the attack state leaves behind. */

static u32 attack_timer_tick_battle_attackTimerTick_8109CBC(BattleObject *object, AIAttackVars *ai, u32 state_value) {
    u32 out = state_value;

    /* Store the decremented timer (wraps to 0xFFFF when it was already 0). */
    if (ai->StepTimer-- != 0) {
        return out;
    }

    /* Timer expired. */
    if (*ai->ScratchWords != 0) {
        call_battleObject_removeFromNextList_800AA40(object->ExtraWord64, (uintptr_t)object);
        list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(object->ExtraWord64, (uintptr_t)object);
        *ai->ScratchWords = 0;
    }

    /* Exit the attack state; its leftovers are the final values for this path. */
    ExitAttackResult exit_attack_battle_attackTimerTick_8109CBC;
    exit_attack_battle_attackTimerTick_8109CBC = exit_attack_state_object_exitAttackState(object);
    out = exit_attack_battle_attackTimerTick_8109CBC.ai_or_collision_data;
    return out;
}

Next battle_attackTimerTick_8109CBC(void) {
    u32 out = attack_timer_tick_battle_attackTimerTick_8109CBC(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = out;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchSubStateHandler_8109CE6 ── */
/* AI attack state-machine dispatcher.
 *
 * Reads the attack's sub-state byte from the AIAttackVars struct and runs the
 * matching step: pick a panel and warp, commit the step move, count down, or
 * tick down the timer and leave the attack. The step's table entry is the
 * value each step starts from; what the step leaves of it is passed back. */

/* sub-states: byte offsets into the handler table off_8109CF8 */
enum { STEP_PICK_PANEL_AND_WARP = 0x0, STEP_COMMIT_MOVE = 0x4, STEP_COUNTDOWN = 0x8, STEP_TICK_DOWN_AND_EXIT = 0xC };

void start_panel_attack_aiAttack_pickPanelAndWarpStep_8109D08(BattleObject *obj, AIAttackVars *attack_vars,
                                                              u32 *exit_data);
CollisionPanelsResult commit_step_move_ai_commitStepMove(BattleObject *object, AIAttackVars *attackVars);
u32 ai_attack_countdown(AIAttackVars *vars, BattleObject *object, u32 previous_value);
ExitAttackResult ai_attack_tick_down_ai_attackTickDown_timerEndExit_8109DBA(BattleObject *battle_object,
                                                                            u32 passthrough_value,
                                                                            AIAttackVars *attack_vars);

/* Read the sub-state from the AI attack vars, look up its table entry and run
 * the matching step. */
static void run_ai_attack_step_sub_8109CE6(AIAttackVars *attackVars, BattleObject *object, u32 *exitData) {
    u32 subState = attackVars->AttackStep;
    /* ROM table of attack sub-state handlers */
    *exitData = off_8109CF8[subState / sizeof(*off_8109CF8)];

    switch (subState) {
    case STEP_PICK_PANEL_AND_WARP:
        start_panel_attack_aiAttack_pickPanelAndWarpStep_8109D08(object, attackVars, exitData);
        break;
    case STEP_COMMIT_MOVE: {
        CollisionPanelsResult panels = commit_step_move_ai_commitStepMove(object, attackVars);
        *exitData = (*exitData & ~panels.done_mask) | panels.delta_y;
        break;
    }
    case STEP_COUNTDOWN:
        *exitData = ai_attack_countdown(attackVars, object, *exitData);
        break;
    case STEP_TICK_DOWN_AND_EXIT: {
        ExitAttackResult result =
            ai_attack_tick_down_ai_attackTickDown_timerEndExit_8109DBA(object, *exitData, attackVars);
        *exitData = result.ai_or_collision_data;
        break;
    }
    default: /* past the end of the table: not a valid sub-state */
        break;
    }
}

Next aiAttack_dispatchSubStateHandler_8109CE6(void) {
    u32 object = R5, saved_r4 = R4;
    run_ai_attack_step_sub_8109CE6(G(AIAttackVars, R7), G(BattleObject, R5), &R1);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickPanelAndWarpStep_8109D08 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    WARP_EFFECT_HEIGHT = 8 << 16, /* effect is spawned 8 units above the object (16.16 fixed point) */
    WARP_EFFECT_PARAMS = 0x14     /* parameter word of the spawned type-0 effect object */
};

/* Ends the attack without a move: clear AttackSucceeded, then run the exit routine.
 * Hands back the AI data or collision data address the exit routine leaves behind. */
static void end_attack(BattleObject *obj, AIAttackVars *attack_vars, u32 *exit_data) {
    attack_vars->AttackSucceeded = 0;
    *exit_data = exit_attack_state_object_exitAttackState(obj).ai_or_collision_data;
}

/* If the object can move, ask the attack for a panel. If one is chosen, reserve it,
 * fire the attack effect, and set the step timer and next step. Otherwise end the attack.
 * exit_data is written only when the attack ends; after a move it is left as the
 * effect spawn leaves it. */
void start_panel_attack_aiAttack_pickPanelAndWarpStep_8109D08(BattleObject *obj, AIAttackVars *attack_vars,
                                                              u32 *exit_data) {
    if (!object_can_move(obj)) {
        end_attack(obj, attack_vars, exit_data);
        return;
    }

    /* Per-alliance table entry: the panel flags the chooser requires and excludes. */
    const Rec_byte_8109D60 *entry = &byte_8109D60[obj->Alliance];
    AiPanelPosition panel =
        choose_ai_target_panel((uintptr_t)attack_vars->TargetObjectPtr, attack_vars->PanelChooseCallback, entry->unk_00,
                               entry->unk_04, obj, attack_vars);

    if (panel.x == 0) {
        end_attack(obj, attack_vars, exit_data);
        return;
    }

    /* Remember the chosen panel, reserve it, and stop the object from sliding. */
    obj->FuturePanelX = panel.x;
    obj->FuturePanelY = panel.y;
    reserve_panel(panel.x, panel.y, (ObjectHeader *)obj);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    /* Spawn the effect just above the object's position. */
    *exit_data =
        spawn_effect_object_0_report(obj->XCoord, obj->YCoord, obj->ZCoord + WARP_EFFECT_HEIGHT, WARP_EFFECT_PARAMS)
            .list_head_or_slot_map;

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* aiAttack_pickPanelAndWarpStep_8109D08(r5 = object, r7 = attack vars) -> r1 */
Next aiAttack_pickPanelAndWarpStep_8109D08(void) {
    /* The callees may leave r4 to r7 changed; the original keeps them,
     * so put back the values they had on entry. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    start_panel_attack_aiAttack_pickPanelAndWarpStep_8109D08(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── ai_commitStepMove ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Move to the reserved panel when the step timer expires. */
CollisionPanelsResult commit_step_move_ai_commitStepMove(BattleObject *object, AIAttackVars *attackVars) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    if (--attackVars->StepTimer != 0) {
        return panels;
    }

    u8 panelX = object->FuturePanelX;
    object->PanelX = panelX;
    u8 panelY = object->FuturePanelY;
    object->PanelY = panelY;

    /* Release the reservation and update position and collision panels. */
    remove_panel_reserve(panelX, panelY, (uintptr_t)object);
    set_coordinates_from_panels(object);
    panels = update_collision_panels_object_updateCollisionPanels(object);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    return panels;
}

Next ai_commitStepMove(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = commit_step_move_ai_commitStepMove(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── aiAttackVars_countdownSub_8109D98 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Bit in ObjectFlags1 that marks the object as idle; cleared when the countdown expires. */
#define OBJECT_IDLE_FLAG_MASK 0x40

/* Count down the attack's step timer. When it expires, clear the object's idle flag,
 * mark it as currently moving, reload the timer from the attack duration and set the
 * attack step to the intro.
 * Returns the object's collision data address on expiry, else previous_value unchanged. */
u32 ai_attack_countdown(AIAttackVars *vars, BattleObject *object, u32 previous_value) {
    if (--vars->StepTimer != 0) {
        return previous_value;
    }

    clear_object_flags(OBJECT_IDLE_FLAG_MASK, object);
    SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);

    vars->StepTimer = vars->AttackDuration;
    /* The step is one halfword over AttackStep and StepInitialized, written low byte first. */
    vars->AttackStep = AI_ATTACK_STEP_INTRO & 0xFF;
    vars->StepInitialized = (AI_ATTACK_STEP_INTRO >> 8) & 0xFF;
    return (uintptr_t)moving.collisionData;
}

/* Entry point: runs one countdown tick on the AI-attack vars of the object. */
Next aiAttackVars_countdownSub_8109D98(void) {
    R1 = ai_attack_countdown(G(AIAttackVars, R7), G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackTickDown_timerEndExit_8109DBA ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Keep-mask that leaves every bit of the caller's value in place. */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* Counts down an AI attack step timer. When it reaches zero, clears the
 * object's current animation, marks the attack as succeeded, and exits the
 * attack state. While the timer is still running, the returned exit result
 * carries the caller's value through and keeps every bit of the other one. */
ExitAttackResult ai_attack_tick_down_ai_attackTickDown_timerEndExit_8109DBA(BattleObject *battle_object,
                                                                            u32 passthrough_value,
                                                                            AIAttackVars *attack_vars) {
    if (--attack_vars->StepTimer != 0) {
        return (ExitAttackResult){passthrough_value, 0, KEEP_ALL_BITS, 0, 0};
    }
    battle_object->CurAnim = 0;
    attack_vars->AttackSucceeded = 1;
    return exit_attack_state_object_exitAttackState(battle_object);
}

/* ai_attackTickDown_timerEndExit_8109DBA: r5 = battle object, r7 = AI attack vars. */
Next ai_attackTickDown_timerEndExit_8109DBA(void) {
    ExitAttackResult result =
        ai_attack_tick_down_ai_attackTickDown_timerEndExit_8109DBA(G(BattleObject, R5), R1, G(AIAttackVars, R7));
    R1 = result.ai_or_collision_data;
    RETURN_TO_CALLER();
}

/* ── aiAttackDispatch_8109DD2 ── */
u32 run_key_item_trap_step(u32 left_value, u32 spawn_y, BattleObject *obj, AIAttackVars *vars);
ExitAttackResult tick_ai_attack_timer(BattleObject *obj, u32 object_address, AIAttackVars *vars, u32 held_exit_data);

/* Steps of the key item trap attack: byte offsets into the handler table */
enum { TRAP_STEP_SPAWN = 0, TRAP_STEP_WAIT = 4 };

/* Run the handler of the current step. Returns what it leaves. */
static u32 run_key_item_trap_attack(BattleObject *object, AIAttackVars *attack, u32 spawn_y) {
    u32 step = attack->AttackStep;
    u32 handler = key_item_trap_handlers[step / sizeof(*key_item_trap_handlers)];
    switch (step) {
    case TRAP_STEP_SPAWN:
        return run_key_item_trap_step(handler, spawn_y, object, attack);
    case TRAP_STEP_WAIT:
        return tick_ai_attack_timer(object, (uintptr_t)object, attack, handler).ai_or_collision_data;
    default: /* past the end of the table */
        return handler;
    }
}

/* aiAttackDispatch_8109DD2(r2, r5 = battle object, r7 = attack vars) -> r1 */
Next aiAttackDispatch_8109DD2(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R1 = run_key_item_trap_attack(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttackVars_runKeyItemTrapStep_8109DEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline CollisionData *call_object_setFlag1_aiAttackVars_runKeyItemTrapStep_8109DEC(u32 flagBits,
                                                                                          BattleObject *object) {
    return object_set_flag1(flagBits, object).collisionData;
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_aiAttackVars_runKeyItemTrapStep_8109DEC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnKind16Result spawn_basic_object_kind_16(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler);

enum {
    KEY_ITEM_TRAP_START_TIMER = 0x40,
    KEY_ITEM_TRAP_COUNTER_FRAME = 0x32,
    KEY_ITEM_TRAP_COUNTER_WINDOW = 0x1E,
    KEY_ITEM_TRAP_SPAWN_FRAME = 0x1B
};

/* Key item trap attack step: on the first call set up the animation and timer, then count the timer
 * down. Open the counter window at its frame, spawn the trap object at the spawn frame, and end the
 * step when the timer reaches zero.
 * Returns the word the step leaves for its caller: the incoming one unless a call or the spawn
 * report replaced it. */
u32 run_key_item_trap_step(u32 left_value, u32 spawn_y, BattleObject *obj, AIAttackVars *vars) {
    u32 timer;

    if (vars->StepInitialized == 0) {
        /* First call: mark as started, flag the object, start the animation. */
        vars->StepInitialized = 1;
        left_value = (uintptr_t)call_object_setFlag1_aiAttackVars_runKeyItemTrapStep_8109DEC(
            1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
        obj->CurAnim = 1;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
        vars->StepTimer = KEY_ITEM_TRAP_START_TIMER;
    }

    timer = vars->StepTimer;
    if (timer == KEY_ITEM_TRAP_COUNTER_FRAME) {
        /* The collision address is only handed back when nothing is written, and this step
         * does not use it. */
        u32 collision_address = 0;
        CounterResult counter = set_counter_time(KEY_ITEM_TRAP_COUNTER_WINDOW, obj, collision_address);
        left_value = counter.actor_type_or_mask;
    } else if (timer == KEY_ITEM_TRAP_SPAWN_FRAME) {
        /* Spawn the trap object in front of the player. */
        u32 front = call_object_getFrontDirection_aiAttackVars_runKeyItemTrapStep_8109DEC(obj);
        u32 panel_x = front + obj->PanelX;
        u32 panel_y = obj->PanelY;
        u32 boost = vars->AttackBoost2;
        u32 damage = vars->DamageAndExtraDamage;

        spawn_basic_object_kind_16(panel_x, panel_y, spawn_y, 0, boost, obj, damage);
        /* Tell the caller the trap has been spawned. */
        left_value = vars->ScratchVarWord;
        *vars->ScratchWords = 1;
    }

    if (--vars->StepTimer == 0) {
        /* Timer expired: stop the animation and finish the step. */
        obj->CurAnim = 0;
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    return left_value;
}

Next aiAttackVars_runKeyItemTrapStep_8109DEC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R1 = run_key_item_trap_step(R1, R2, G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttackTimer_tick_8109E4A ── */
CompactResult remove_from_next_list(u32 entry, u32 value);
UniqueAddResult list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(u32 listArg, u32 value);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum { ATTACK_TIMER_STARTED = 1, ATTACK_DURATION_FRAMES = 40 };

/* What the tick hands back to its caller: the results of the two teardown steps,
 * or stand-ins holding the values passed in while the countdown is still running. */

/* Tick one AI attack countdown.
 * The first call starts the timer; every call counts one frame down.
 * When it reaches zero, the object's list entry is removed and added again,
 * the word the attack points to is cleared, and the object leaves its attack state. */
ExitAttackResult tick_ai_attack_timer(BattleObject *obj, u32 object_address, AIAttackVars *vars, u32 held_exit_data) {
    /* The all-ones keep mask makes the held AI data pass through unchanged. */
    ExitAttackResult result = {held_exit_data, 0, ~0u, 0, 0, 0};

    if (vars->StepInitialized == 0) {
        vars->StepInitialized = ATTACK_TIMER_STARTED;
        vars->StepTimer = ATTACK_DURATION_FRAMES;
    }

    if (--vars->StepTimer != 0) {
        return result;
    }

    /* Timer expired: tear down the attack. */
    remove_from_next_list(obj->ExtraWord64, object_address);
    list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(obj->ExtraWord64, object_address);

    *vars->ScratchWords = 0;

    result = exit_attack_state_object_exitAttackState(obj);
    return result;
}

Next aiAttackTimer_tick_8109E4A(void) {
    ExitAttackResult result = tick_ai_attack_timer(G(BattleObject, R5), R5, G(AIAttackVars, R7), R1);
    R1 = result.ai_or_collision_data;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackDispatch_8109E7A ── */
u32 ai_attack_step_sub_8109E98(BattleObject *obj, AIAttackVars *attack_vars, u32 incoming_result);
void beast_out_on_turn(BattleObject *battleObject, AIAttackVars *attackVars, u32 *collisionDataOut);
ExitAttackResult attack_timer_expire_exit(BattleObject *battle_object, AIAttackVars *attack_vars, u32 leftover_value,
                                          u32 ai_data);

/* The steps of the attack: byte offsets into off_8109E8C (aiAttack_countdownToGuardStep_8109E98,
 * battleObject_beastOutOnTurn_8109EC4, battle_attackTimerExpireExit) */
enum { GUARD_STEP_COUNTDOWN = 0, GUARD_STEP_BEAST_OUT = 4, GUARD_STEP_EXIT = 8 };

/* Run the current step of the attack. Returns what the step leaves for the caller. */
static u32 dispatch_ai_attack_handler_sub_8109E7A(BattleObject *object, AIAttackVars *attack) {
    /* a step is entered with its own address in the register that it leaves */
    u32 left_value = guard_attack_steps[attack->AttackStep / sizeof(*guard_attack_steps)];
    switch (attack->AttackStep) {
    case GUARD_STEP_COUNTDOWN:
        left_value = ai_attack_step_sub_8109E98(object, attack, left_value);
        break;
    case GUARD_STEP_BEAST_OUT:
        beast_out_on_turn(object, attack, &left_value);
        break;
    case GUARD_STEP_EXIT:
        left_value = attack_timer_expire_exit(object, attack, left_value, 0).ai_or_collision_data;
        break;
    default: /* no such step in the table */
        break;
    }
    return left_value;
}

/* battle_aiAttackDispatch_8109E7A(r5 = battle object, r7 = AI attack vars) */
Next battle_aiAttackDispatch_8109E7A(void) {
    R1 = dispatch_ai_attack_handler_sub_8109E7A(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── aiAttack_countdownToGuardStep_8109E98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_sub_8109E98(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

/* aiAttack_countdownToGuardStep_8109E98: AI attack step. On the first call the attack is armed (attack element = 1,
 * object animation 2, timer 0x22). Every call counts the timer down. When it reaches zero,
 * the object switches to animation 3, gets the guard flag, and the attack step is set to 4.
 * incoming_result is returned unchanged unless the guard flag call runs (its Result is returned).
 * Note: the disassembly stores AttackStep at [attack vars + oAIAttackVars_HitElement]; the machine
 * translation used offset 0, which was a translation error. This port follows the assembly. */
u32 ai_attack_step_sub_8109E98(BattleObject *obj, AIAttackVars *attack_vars, u32 incoming_result) {
    u32 flag_result;

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = 1;
        obj->CurAnim = CUR_ANIM_SETTLE;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_GUARD_COUNTDOWN;
    }

    if (--attack_vars->StepTimer != 0) {
        return incoming_result;
    }

    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    flag_result = call_object_setFlag1_sub_8109E98(OBJECT_FLAGS_GUARD, obj);
    /* The original is one halfword store at AttackStep (0x00). Its low byte is AttackStep and its
     * high byte is StepInitialized (0x01). AI_ATTACK_STEP_START is below 0x100, so that high byte is 0.
     * Written as two byte stores in the same order (little-endian), with the same result in memory. */
    attack_vars->AttackStep = AI_ATTACK_STEP_START;
    attack_vars->StepInitialized = 0;
    return flag_result;
}

/* aiAttack_countdownToGuardStep_8109E98(r5 = object, r7 = attack vars, r1 passed through) -> r1 */
Next aiAttack_countdownToGuardStep_8109E98(void) {
    R1 = ai_attack_step_sub_8109E98(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutOnTurn_8109EC4 ── */
CurrentTurnCheck check_current_turn(u32 entry_index, u32 object_address);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

/* Start the Beast Out animation when the battle object's turn arrives.
 * The output is the object's collision data then, else the base of the turn table. */
void beast_out_on_turn(BattleObject *battleObject, AIAttackVars *attackVars, u32 *collisionDataOut) {
    u32 turnObject = battleObject->ExtraWord64;
    CurrentTurnCheck turn = check_current_turn(turnObject, (uintptr_t)battleObject);
    *collisionDataOut = turn.table_base;
    if (!turn.is_current) {
        return;
    }

    battleObject->CurAnim = CUR_ANIM_DESPAWN;
    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_BEAST_TRANSFORM_FRAME;
    ObjectFlagsResult cleared = clear_object_flags(1, battleObject);
    *collisionDataOut = cleared.collision_data;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

Next battleObject_beastOutOnTurn_8109EC4(void) {
    beast_out_on_turn(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    RETURN_TO_CALLER();
}

/* ── battle_attackTimerExpireExit ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Count down the attack step timer. When it reaches zero, end the current
 * attack state. The leftover value and the AI data pointer handed in pass
 * through unchanged while the timer runs. */
ExitAttackResult attack_timer_expire_exit(BattleObject *battle_object, AIAttackVars *attack_vars, u32 leftover_value,
                                          u32 ai_data) {
    /* Timer still running: nothing else to do. */
    if (--attack_vars->StepTimer != 0) {
        ExitAttackResult unchanged = {leftover_value, 0, 0, 0, ai_data};
        return unchanged;
    }

    /* Timer expired: leave the current attack state. The AI data pointer is
     * either kept or replaced, as leaving the attack dictates. */
    ExitAttackResult exit_result = exit_attack_state_object_exitAttackState(battle_object);
    exit_result.ai_data = (ai_data & exit_result.keep_mask) | exit_result.ai_data;
    return exit_result;
}

Next battle_attackTimerExpireExit(void) {
    ExitAttackResult result = attack_timer_expire_exit(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.ai_or_collision_data;
    RETURN_TO_CALLER();
}

/* ── battle_objFirstPhaseInitAndCommonUpdate_8109F4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UniqueAddResult list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(u32 listArg, u32 value);
/* generated wrapper: list_tryAddUniqueEntry_800AA1A calls its typed function list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A directly (C values, no guest registers) */
static inline u32 call_list_tryAddUniqueEntry_800AA1A_battle_objFirstPhaseInitAndCommonUpdate_8109F4C(u32 listArg,
                                                                                                      u32 value) {
    return list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(listArg, value).lastWord;
}

u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object);
/* generated wrapper: battle_ResetObjectActionState_80165B8 calls its typed function reset_object_action_state_battle_ResetObjectActionState_80165B8 directly (C values, no guest registers) */
static inline void call_battle_ResetObjectActionState_80165B8_battle_objFirstPhaseInitAndCommonUpdate_8109F4C(
    BattleObject *object) {
    reset_object_action_state_battle_ResetObjectActionState_80165B8(object);
}

/* Register the object during phase zero and reset its action state every frame.
 * Preserve the incoming list word when registration is skipped. */
static u32 first_phase_init_and_common_update(BattleObject *obj, u32 lastWord) {
    if (obj->CurPhase == 0) {
        u32 facing = obj->Alliance ^ obj->DirectionFlip;
        obj->ExtraWord64 = facing;
        lastWord =
            call_list_tryAddUniqueEntry_800AA1A_battle_objFirstPhaseInitAndCommonUpdate_8109F4C(facing, (uintptr_t)obj);
        obj->Param4 = 0;
    }

    call_battle_ResetObjectActionState_80165B8_battle_objFirstPhaseInitAndCommonUpdate_8109F4C(obj);
    return lastWord;
}

/* battle_objFirstPhaseInitAndCommonUpdate_8109F4C: inputs r5 lr, outputs r1 */
Next battle_objFirstPhaseInitAndCommonUpdate_8109F4C(void) {
    R1 = first_phase_init_and_common_update(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_objectTickWithExtraHandler_8109F6A ── */
CompactResult remove_from_next_list(u32 entry, u32 value);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* battle_objectTickWithExtraHandler_8109F6A: 08109F6A-08109F7E THUMB, bn6f asm31.s:182885.
 * If the object is in phase 0, first remove its extra handler's entry from the
 * next list, then run the object's dispatch phase update.
 * After a removal, the list's end address is handed on to the dispatcher, and
 * the list's write address is stored before the dispatcher runs, so anything
 * the dispatcher leaves in its place wins. */
static void tick_object_with_extra_handler(BattleObject *object, u32 dispatchParam, u32 dispatchExtra,
                                           u32 *listWriteAddress) {
    if (object->CurPhase == 0) {
        CompactResult removed = remove_from_next_list(object->ExtraWord64, (uintptr_t)object);
        *listWriteAddress = removed.write_address;
        dispatchExtra = removed.end_address;
    }
    update_object_dispatch_phase(object, dispatchParam, dispatchExtra);
}

Next battle_objectTickWithExtraHandler_8109F6A(void) {
    u32 saved_r5 = R5;
    tick_object_with_extra_handler(G(BattleObject, R5), R2, R3, &R1);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_runAIDispatcher_8109F7E ── */
AiInitResult battleObject_initAndRunAI(BattleObject *obj, u32 aiData, u32 attackVars, u32 collisionData);
ActionEndCleanup clear_extra_vars_after_delay(BattleObject *battleObject, u32 listLastWord, CompactResult removal);

enum {
    AI_INIT_GATE_FLAG_MASK =
        0x800, /* object flag tested by the AI init; the cleanup starts with this as its list word */
};

typedef struct {
    u32 listLastWord;     /* left by the action-end cleanup */
    BattleObject *object; /* the object as the AI init leaves it */
} RunAiDispatcherResult;

/* battleObject_runAIDispatcher_8109F7E: run the object's AI init, then the action-8 end cleanup. */

/* Run the AI init for the object, then clear its action-8 extra vars.
 * The cleanup takes the object as the AI init left it. */
static RunAiDispatcherResult run_ai_dispatcher(BattleObject *obj, u32 aiData, u32 attackVars, u32 collisionData) {
    AiInitResult init = battleObject_initAndRunAI(obj, aiData, attackVars, collisionData);
    CompactResult removal = {AI_INIT_GATE_FLAG_MASK, 0};
    ActionEndCleanup cleanup = clear_extra_vars_after_delay(init.objectAddr, AI_INIT_GATE_FLAG_MASK, removal);
    return (RunAiDispatcherResult){cleanup.listLastWord, init.objectAddr};
}

/* battleObject_runAIDispatcher_8109F7E: 08109F7E-08109F8A THUMB */
Next battleObject_runAIDispatcher_8109F7E(void) {
    RunAiDispatcherResult res = run_ai_dispatcher(G(BattleObject, R5), R4, R7, R8);
    R1 = res.listLastWord;
    R5 = (u32)(uintptr_t)res.object;
    RETURN_TO_CALLER();
}

/* ── battle_commitStateAndEndAction8_8109F8A ── */
PendingCommitResult commit_pending_state(u32 ai_data, BattleObject *object, u32 ai_state, u32 collision_data,
                                         bool overflow);
ActionEndCleanup clear_extra_vars_after_delay(BattleObject *battleObject, u32 listLastWord, CompactResult removal);

enum {
    PENDING_COMMIT_HOLD_FLAG = 0x10000 /* object flag the state commit waits on */
};

/* Commit the battle object's pending state, then clear its extra variables at the end of action 8.
 * The caller only uses the last list word, so the list removal result starts empty. */
static ActionEndCleanup commit_state_and_end_action8(u32 ai_data, BattleObject *object, u32 ai_vars, u32 collision_data,
                                                     bool overflow) {
    commit_pending_state(ai_data, object, ai_vars, collision_data, overflow);

    return clear_extra_vars_after_delay(object, PENDING_COMMIT_HOLD_FLAG, (CompactResult){0});
}

/* Adapter: the arguments arrive in the registers, see commit_state_and_end_action8. */
Next battle_commitStateAndEndAction8_8109F8A(void) {
    ActionEndCleanup res = commit_state_and_end_action8(R4, G(BattleObject, R5), R7, R8, OVERFLOW_FLAG());
    R1 = res.listLastWord;
    RETURN_TO_CALLER();
}

/* ── battle_attackExitRunUpdateAndCleanup_8109F96 ── */
HoverBobResult hover_bob_update(BattleObject *object, u32 r7, u32 r8);
ActionEndCleanup clear_extra_vars_after_delay(BattleObject *battleObject, u32 listLastWord, CompactResult removal);

/* After the frame's hover bob, run the end-of-action-8 check that clears the
 * object's extra variables. Returns the list word the cleanup leaves, which is
 * the bob update's value when the cleanup adds nothing to the list. */
static u32 end_action_after_bob(BattleObject *object, u32 list_word, u32 removal_value) {
    ActionEndCleanup cleanup =
        clear_extra_vars_after_delay(object, list_word, (CompactResult){list_word, removal_value});

    return cleanup.listLastWord;
}

/* battle_attackExitRunUpdateAndCleanup_8109F96(r5 = battle object, r7, r8 = passed on to the hover bob update) */
Next battle_attackExitRunUpdateAndCleanup_8109F96(void) {
    u32 saved_r4 = R4;
    BattleObject *object = G(BattleObject, R5);
    HoverBobResult bob = hover_bob_update(object, R7, R8);
    R1 = end_action_after_bob(object, bob.collision_flags, R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_object_onAction8EndClearExtraVars_8109FA2 ── */
CompactResult remove_from_next_list(u32 entry, u32 value);
UniqueAddResult list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(u32 listArg, u32 value);

/* What the action-end cleanup leaves for its caller. */

/* If the object is in the delay-wait action and still holds extra variables,
 * drop the referenced entry from the next list, add it to the unique list, and
 * clear the extra variables and Param4. */
ActionEndCleanup clear_extra_vars_after_delay(BattleObject *battleObject, u32 listLastWord, CompactResult removal) {
    u32 curAction = battleObject->CurAction;

    if (curAction != CUR_ACTION_DELAY_WAIT) {
        return (ActionEndCleanup){curAction, listLastWord, removal, curAction, CUR_ACTION_DELAY_WAIT};
    }

    if (battleObject->ExtraWord60 == 0) {
        return (ActionEndCleanup){0, listLastWord, removal, 0, 0};
    }

    CompactResult removed = remove_from_next_list(battleObject->ExtraWord64, (uintptr_t)battleObject);
    UniqueAddResult added =
        list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(battleObject->ExtraWord64, (uintptr_t)battleObject);

    battleObject->ExtraWord60 = 0;
    battleObject->Param4 = 0;

    /* the flags end as a comparison of equal values */
    return (ActionEndCleanup){0, added.lastWord, removed, 0, 0};
}

Next battle_object_onAction8EndClearExtraVars_8109FA2(void) {
    ActionEndCleanup res = clear_extra_vars_after_delay(G(BattleObject, R5), R1, (CompactResult){R1, R3});
    R1 = res.listLastWord;
    RETURN_TO_CALLER();
}

/* ── battle_object_updatePhaseTick_8109FC4 ── */
void dispatch_move_phase(BattleObject *object, u32 ai_data, u32 attack_vars, u32 collision_data);

/* battle_object_updatePhaseTick_8109FC4 (08109FC4)
 * If the object's current phase is 0, clears its Param4, then runs the
 * battle object state dispatcher on it. The AI data, its attack variables and
 * the collision data are handed through to the dispatcher's handlers.
 */
static void battle_object_update_phase_tick(BattleObject *obj, u32 ai_data, u32 ai_vars, u32 collision_data) {
    /* Phase 0 means the object is starting a new phase: reset Param4. */
    if (obj->CurPhase == 0) {
        obj->Param4 = 0;
    }

    dispatch_move_phase(obj, ai_data, ai_vars, collision_data);
}

/* Adapter: passes the object and the values the dispatcher's handlers need. */
Next battle_object_updatePhaseTick_8109FC4(void) {
    u32 saved_r5 = R5;
    battle_object_update_phase_tick(G(BattleObject, R5), R4, R7, R8);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiDispatchByState_8109FD6 ── */

/* the handlers of off_8109FF0 (typed functions, called directly) */
void enemy_turn_attack_step(AIData *ai_data, BattleObject *battle_object, AIState *ai_state, AIAttackVars *attack_vars,
                            u32 *step_value);
void ai_attack_state_step(AIState *state, AIData *ai_data, AIAttackVars *attack_vars, BattleObject *object);
void run_ai_sub_state_handler(Rec_run_ai_sub_state_handler_ai_state *ai_state,
                              Rec_mettaur_begin_panel_choose_aiData *mettaur_begin_panel_choose_ai_data,
                              BattleObject *object,
                              Rec_mettaur_begin_panel_choose_attackVars *mettaur_begin_panel_choose_attack_vars,
                              u32 rng_seed_shl1, u32 rng_seed_sign, u32 *last_value);
void battle_aiSelectAndUseChip(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars);
void advance_ai_substate(AIState *state);

/* Selectors of off_8109FF0 (a byte offset; the ROM words, in order: 0x0810a005, 0x0810a081, 0x0810a0bb, 0x0810a127, 0x0810a205). */
enum {
    RUN_AI_ATTACK_METTAUR_TURN_ATTACK_STEP_TICK_810A004 = 0,
    RUN_AI_ATTACK_STATE_STEP_810A080 = 4,
    RUN_BATTLE_AI_METTAUR_DISPATCH_SUB_STATE_810A0BA = 8,
    RUN_BATTLE_AI_SELECT_AND_USE_CHIP_810A126 = 12,
    RUN_NPC_AI_ADVANCE_SUBSTATE_810A204 = 16,
};

/* Run the AI handler selected by the current script id of this battle object's AI state. */
static void ai_dispatch_by_state(BattleObject *battleObject, AIAttackVars *attack_vars, u32 rng_seed_shl1,
                                 u32 rng_seed_sign, u32 *last_value) {
    AIData *aiData = battleObject->AIDataPtr;
    AIState *aiState = &((AIDataBlocks *)aiData)->State;
    u32 scriptId = aiState->ScriptId; /* already a byte offset into the table */

    *last_value =
        off_8109FF0[scriptId / sizeof(*off_8109FF0)]; /* the original enters the handler with this in the register */
    switch (scriptId) {
    case RUN_AI_ATTACK_METTAUR_TURN_ATTACK_STEP_TICK_810A004:
        enemy_turn_attack_step(aiData, battleObject, aiState, attack_vars, last_value);
        break;
    case RUN_AI_ATTACK_STATE_STEP_810A080:
        ai_attack_state_step(aiState, aiData, attack_vars, battleObject);
        break;
    case RUN_BATTLE_AI_METTAUR_DISPATCH_SUB_STATE_810A0BA:
        run_ai_sub_state_handler((Rec_run_ai_sub_state_handler_ai_state *)aiState,
                                 (Rec_mettaur_begin_panel_choose_aiData *)aiData, battleObject,
                                 (Rec_mettaur_begin_panel_choose_attackVars *)attack_vars, rng_seed_shl1, rng_seed_sign,
                                 last_value);
        break;
    case RUN_BATTLE_AI_SELECT_AND_USE_CHIP_810A126:
        battle_aiSelectAndUseChip(aiData, battleObject, aiState, attack_vars);
        break;
    case RUN_NPC_AI_ADVANCE_SUBSTATE_810A204:
        advance_ai_substate(aiState);
        break;
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x6e68b500) */
        break;
    }
}

/* battle_aiDispatchByState_8109FD6(r5 = battle object) */
Next battle_aiDispatchByState_8109FD6(void) {
    ai_dispatch_by_state(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, &R1);
    RETURN_TO_CALLER();
}

/* ── aiAttack_mettaurTurnAttackStepTick_810A004 ── */
CurrentTurnCheck check_current_turn(u32 entry_index, u32 object_address);
u32 set_attack_zero(u32 attack, BattleObject *object);
u32 object_read_flags(BattleObject *object_addr);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);

enum {
    METTAUR_ACTION_ATTACK = 9,              /* action started on the first frame of the turn */
    METTAUR_ACTION_OFF_TURN = 0xC,          /* action of AI versions above 0 while it is not their turn */
    METTAUR_TURN_STARTED_PARAM = 0x1E,      /* Param4 value once the turn has started */
    METTAUR_FLAGS_WAIT = 0x4000,            /* object flag: the step waits while it is set */
    METTAUR_FLAGS_RETURN_TO_ATTACK = 0xA000 /* object flags: restart the attack script */
};

/* Switch the AI to a script and restart it. */
static void set_ai_script(AIState *ai_state, u8 script_id) {
    ai_state->ScriptId = script_id;
    /* one halfword store: clears SubState and the byte after it */
    *(u16 *)&ai_state->SubState = 0;
}

/* One step of the Mettaur's turn-taking attack. step_value is the original's second result:
 * it is written only when this step produces a value itself; the paths that only start an
 * action (or do nothing) keep what the turn check and action change leave there. */
void enemy_turn_attack_step(AIData *ai_data, BattleObject *battle_object, AIState *ai_state, AIAttackVars *attack_vars,
                            u32 *step_value) {
    u32 is_current_turn, flags, target_row;
    ClosestEnemy closest;

    CurrentTurnCheck turn = check_current_turn(battle_object->ExtraWord64, (uintptr_t)battle_object);
    is_current_turn = turn.is_current;
    *step_value = turn.table_base;

    if (is_current_turn == 0) {
        /* Not this Mettaur's turn: only AI versions above 0 change action. */
        if (ai_data->Version_16 != 0) {
            set_attack_zero(METTAUR_ACTION_OFF_TURN, battle_object);
        }
        return;
    }

    if (battle_object->Param4 == 0) {
        /* First frame of the turn: arm the step timer and scratch pointer, start the attack. */
        battle_object->Param4 = METTAUR_TURN_STARTED_PARAM;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        attack_vars->ScratchVarWord = (uintptr_t)battle_object->ExtraVars;
        set_attack_zero(METTAUR_ACTION_ATTACK, battle_object);
        return;
    }

    flags = object_read_flags(battle_object);
    if (flags & METTAUR_FLAGS_WAIT) {
        *step_value = METTAUR_FLAGS_WAIT;
        return;
    }

    if (flags & METTAUR_FLAGS_RETURN_TO_ATTACK) {
        set_ai_script(ai_state, AI_SCRIPT_ATTACK);
        *step_value = METTAUR_FLAGS_RETURN_TO_ATTACK;
        return;
    }

    /* Aim at the nearest enemy and pick the next script by its panel row. */
    closest = find_closest_enemy(battle_object->Alliance ^ 1, battle_object);
    target_row = closest.object->PanelY;

    if (battle_object->PanelY == target_row) {
        set_ai_script(ai_state, AI_SCRIPT_MOVE);
    } else {
        set_ai_script(ai_state, AI_SCRIPT_WAIT);
    }
    *step_value = target_row;
}

Next aiAttack_mettaurTurnAttackStepTick_810A004(void) {
    enemy_turn_attack_step(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1);
    RETURN_TO_CALLER();
}

/* ── ai_attackStateStep_810A080 ── */
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    AI_ATTACK_ACTION = 0x0A,    /* action state the AI's attack puts the object into */
    SUBSTATE_ATTACK_STARTED = 4 /* AI sub-state while the attack is under way */
};

/* ai_attackStateStep_810A080: AI attack state machine step.
 * First frame (SubState == 0): point the attack vars at the panel chooser, set the
 * attack duration from the AI version table, and start the attack. Later frames
 * finish the state: pick the next script based on whether the attack succeeded,
 * and reset the sub-state. */
void ai_attack_state_step(AIState *state, AIData *ai_data, AIAttackVars *attack_vars, BattleObject *object) {
    if (state->SubState == 0) {
        /* Choose a panel toward the enemy when placing the attack */
        attack_vars->PanelChooseCallback = A_battle_findApproachPanelTowardEnemy + 1;

        /* Attack duration is looked up from a table indexed by the AI version */
        u32 version = ai_data->Version_16;
        attack_vars->AttackDuration = byte_8109F46[version];

        set_attack_zero(AI_ATTACK_ACTION, object);

        state->SubState = SUBSTATE_ATTACK_STARTED;
        return;
    }

    if (attack_vars->AttackSucceeded == 0) {
        /* The attack did not succeed: go to the move script */
        state->ScriptId = AI_SCRIPT_MOVE;
    } else {
        /* The attack succeeded: end the script */
        state->ScriptId = 0;
    }
    /* Halfword store: resets the sub-state and the attack decision flag together */
    *(u16 *)&state->SubState = 0;
}

/* ai_attackStateStep_810A080(r4 = ai data, r5 = object, r6 = AI state, r7 = attack vars) -> r1 */
Next ai_attackStateStep_810A080(void) {
    ai_attack_state_step(G(AIState, R6), G(AIData, R4), G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiMettaurDispatchSubState_810A0BA ── */

/* the handlers of off_810A0CC (typed functions, called directly) */
u32 mettaur_begin_panel_choose(Rec_mettaur_begin_panel_choose_aiData *aiData, BattleObject *object,
                               Rec_mettaur_begin_panel_choose_aiState *aiState,
                               Rec_mettaur_begin_panel_choose_attackVars *attackVars);
AttackDecisionResult ai_attack_decision_step(Rec_ai_attack_decision_step_ai *ai, u32 roll_mask, u32 rng_seed_shl1,
                                             u32 rng_seed_sign);

/* Selectors of off_810A0CC (a byte offset; the ROM words, in order: 0x0810a0d5, 0x0810a0ef). */
enum {
    RUN_BATTLE_AI_METTAUR_BEGIN_PANEL_CHOOSE_810A0D4 = 0,
    RUN_BATTLE_AI_METTAUR_DECIDE_ATTACK_TICK_810A0EE = 4,
};

/* Runs the handler for the AI object's current sub-state. The table is indexed
 * by the raw sub-state byte used as a byte offset, as the original does (no scaling). */
void run_ai_sub_state_handler(Rec_run_ai_sub_state_handler_ai_state *ai_state,
                              Rec_mettaur_begin_panel_choose_aiData *mettaur_begin_panel_choose_ai_data,
                              BattleObject *object,
                              Rec_mettaur_begin_panel_choose_attackVars *mettaur_begin_panel_choose_attack_vars,
                              u32 rng_seed_shl1, u32 rng_seed_sign, u32 *last_value) {
    u32 sub_state = ai_state->SubState;
    *last_value =
        off_810A0CC[sub_state / sizeof(*off_810A0CC)]; /* the original enters the handler with this in the register */
    switch (sub_state) {
    case RUN_BATTLE_AI_METTAUR_BEGIN_PANEL_CHOOSE_810A0D4:
        mettaur_begin_panel_choose(mettaur_begin_panel_choose_ai_data, object,
                                   (Rec_mettaur_begin_panel_choose_aiState *)ai_state,
                                   mettaur_begin_panel_choose_attack_vars);
        break;
    case RUN_BATTLE_AI_METTAUR_DECIDE_ATTACK_TICK_810A0EE: {
        AttackDecisionResult s = ai_attack_decision_step((Rec_ai_attack_decision_step_ai *)ai_state, *last_value,
                                                         rng_seed_shl1, rng_seed_sign);
        *last_value = s.roll_mask;
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4876b500) */
        break;
    }
}

/* battle_aiMettaurDispatchSubState_810A0BA(r6 = AI state) -> returns to the caller. The handler overwrites LR,
 * so the caller's return address is saved and restored around the call (the original's
 * push {lr} / pop {pc}). */
Next battle_aiMettaurDispatchSubState_810A0BA(void) {
    u32 return_addr = LR;
    run_ai_sub_state_handler(G(Rec_run_ai_sub_state_handler_ai_state, R6), G(Rec_mettaur_begin_panel_choose_aiData, R4),
                             G(BattleObject, R5), G(Rec_mettaur_begin_panel_choose_attackVars, R7), R2, R3, &R1);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_aiMettaurBeginPanelChoose_810A0D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_battle_aiMettaurBeginPanelChoose_810A0D4(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

enum {
    METTAUR_PANEL_CHOOSE_ACTION = 0xA, /* action the Mettaur enters to choose a panel */
    SUB_STATE_AFTER_PANEL_CHOOSE_BEGIN = 4
};

/* Mettaur AI: begin choosing a panel. Installs the panel search callback, sets the attack
 * duration for this AI version, starts the action and advances the sub-state. */
u32 mettaur_begin_panel_choose(Rec_mettaur_begin_panel_choose_aiData *aiData, BattleObject *object,
                               Rec_mettaur_begin_panel_choose_aiState *aiState,
                               Rec_mettaur_begin_panel_choose_attackVars *attackVars) {
    attackVars->PanelChooseCallback = A_battle_findAcceptablePanelInColumn_810A254 + 1; /* +1: Thumb code address */

    u8 version = aiData->Version_16;
    u8 duration = byte_8109F46[version];
    attackVars->AttackDuration = duration;

    call_object_setAttack0_battle_aiMettaurBeginPanelChoose_810A0D4(METTAUR_PANEL_CHOOSE_ACTION, object);

    aiState->SubState = SUB_STATE_AFTER_PANEL_CHOOSE_BEGIN;
    return SUB_STATE_AFTER_PANEL_CHOOSE_BEGIN;
}

Next battle_aiMettaurBeginPanelChoose_810A0D4(void) {
    mettaur_begin_panel_choose(G(Rec_mettaur_begin_panel_choose_aiData, R4), G(BattleObject, R5),
                               G(Rec_mettaur_begin_panel_choose_aiState, R6),
                               G(Rec_mettaur_begin_panel_choose_attackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_aiMettaurDecideAttackTick_810A0EE ── */
PositiveRngResult step_positive_rng(void);

enum {
    ATTACK_ROLL_MASK = 0xF,    /* the decision roll is 0..15 */
    ATTACK_ROLL_THRESHOLD = 2, /* rolls below this attack at once */
    /* Has the value of AI_SCRIPT_MOVE, but for the Mettaur this roll picks its attack. */
    METTAUR_SCRIPT_ATTACK = 0x0C,
    ATTACK_WAIT_FRAMES_sub_810A0EE = 50 /* wait after a roll that does not attack */
};

/* What the decision step leaves for its caller. */

/* Mettaur attack decision. On the first frame of the decision, roll 0..15: a roll below 2
 * switches the AI to the attack script at once; otherwise a 50-frame timer is armed.
 * Each frame the timer counts down, and when it reaches zero the AI returns to script 0. */
AttackDecisionResult ai_attack_decision_step(Rec_ai_attack_decision_step_ai *ai, u32 roll_mask, u32 rng_seed_shl1,
                                             u32 rng_seed_sign) {
    AttackDecisionResult out;
    out.roll_mask = roll_mask;
    out.rng_seed_shl1 = rng_seed_shl1;
    out.rng_seed_sign = rng_seed_sign;

    if (ai->AttackDecisionFlag == 0) {
        ai->AttackDecisionFlag = 1;
        PositiveRngResult rng = step_positive_rng();
        u32 roll = rng.value & ATTACK_ROLL_MASK;
        out.roll_mask = ATTACK_ROLL_MASK;
        out.rng_seed_shl1 = rng.seed_shl1;
        out.rng_seed_sign = rng.seed_sign;

        if (roll < ATTACK_ROLL_THRESHOLD) {
            ai->ScriptId = METTAUR_SCRIPT_ATTACK;
            ai->SubState = 0;
            out.value = 0;
            out.flag_lhs = 0;
            out.flag_rhs = 0;
            return out;
        }
        ai->Timer = ATTACK_WAIT_FRAMES_sub_810A0EE;
    }

    /* Count the attack timer down by one frame. */
    u32 timer = ai->Timer;
    u32 remaining = timer - 1;
    ai->Timer = remaining;
    if (remaining == 0) {
        ai->ScriptId = 0;
        ai->SubState = 0;
    }

    out.value = remaining;
    /* Adding -1 gives the same flags as subtracting 1. */
    out.flag_lhs = timer;
    out.flag_rhs = -1;
    return out;
}

Next battle_aiMettaurDecideAttackTick_810A0EE(void) {
    AttackDecisionResult s = ai_attack_decision_step(G(Rec_ai_attack_decision_step_ai, R6), R1, R2, R3);
    R1 = s.roll_mask;
    RETURN_TO_CALLER();
}

/* ── battle_aiSelectAndUseChip_810A126 ── */
u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_aiSelectAndUseChip_810A126(void) {
    return battle_get_chip_use_frame_counter();
}

ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
EnemyPick pick_weakest_enemy(const BattleObject *self_obj);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
u32 set_attack_zero(u32 attack, BattleObject *object);
void decrement_chip_held_and_clear_chip(BattleObject *object);

enum {
    SELECTED_CHIP_ID_MASK = 0x1FF, /* chip id is the low 9 bits of the selection result */
    HP_CHECKED_CHIP_ID = 0x9F,     /* chip id: the one that gets the HP-quarter check */
    CHIP_USE_MIN_FRAMES_battle_aiSelectAndUseChip_810A126 = 0x12C, /* the chip-use frame counter must reach this */
    AI_SCRIPT_AFTER_CHIP = 0x10,                                   /* AI script the Navi moves to after using a chip */
    FALLBACK_ATTACK_ACTION = 0x0B                                  /* action used when no chip is used */
};

/* Write the chosen chip's parameters, set the attack, and spend the chip from the hand. */
static void commit_chip_attack(u32 chip, BattleObject *object, AIAttackVars *attack_vars) {
    ChipParamsResult params = write_chip_params(chip, object, attack_vars, true);
    set_attack_zero(params.chipByteB, object);
    decrement_chip_held_and_clear_chip(object);
}

/* Story-Navi AI turn: use the selected battle chip if the conditions allow it,
 * otherwise set up the basic attack. */
void battle_aiSelectAndUseChip(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack_vars) {
    ChipSelection_battle_getSelectedChipForUse_800ED90 selection = select_chip_for_use(
        object, (uintptr_t)ai_data, (Struct2035280 *)object, (uintptr_t)ai_state, (uintptr_t)attack_vars);
    u32 chip = selection.chip & SELECTED_CHIP_ID_MASK;
    bool use_chip_battle_aiSelectAndUseChip_810A126 = false;

    if (selection.chips_held != 0) {
        if (chip == HP_CHECKED_CHIP_ID) {
            /* Use the chip directly when HP is at or below a quarter of max HP;
             * otherwise only if some enemy is weak enough to be picked. */
            u32 hp = object->HP;
            u32 max_hp_quarter = object->MaxHP >> 2;
            if (hp <= max_hp_quarter) {
                use_chip_battle_aiSelectAndUseChip_810A126 = true;
            } else {
                EnemyPick pick = pick_weakest_enemy(object);
                if (pick.best != NULL) {
                    use_chip_battle_aiSelectAndUseChip_810A126 = true;
                }
            }
        } else {
            /* Other chips need the chip-use frame counter to be high enough. */
            u32 frames = call_battle_getStateUnk40_800A704_battle_aiSelectAndUseChip_810A126();
            use_chip_battle_aiSelectAndUseChip_810A126 =
                (s32)frames >= CHIP_USE_MIN_FRAMES_battle_aiSelectAndUseChip_810A126;
        }
    }

    if (use_chip_battle_aiSelectAndUseChip_810A126) {
        commit_chip_attack(chip, object, attack_vars);
        ai_state->ScriptId = AI_SCRIPT_AFTER_CHIP;
        *(u16 *)&ai_state->SubState = 0; /* also clears AttackDecisionFlag */
    } else {
        /* No chip this turn: set the default attack from the AI data tables. */
        u32 version = ai_data->Version_16;
        attack_vars->AttackBoost2 = byte_8109F40[version];
        attack_vars->DamageAndExtraDamage = byte_8109F28[version];
        attack_vars->ScratchVarWord = (uintptr_t)object->ExtraVars;
        set_attack_zero(FALLBACK_ATTACK_ACTION, object);
        ai_state->ScriptId = 0;
        *(u16 *)&ai_state->SubState = 0; /* also clears AttackDecisionFlag */
    }
}

Next battle_aiSelectAndUseChip_810A126(void) {
    u32 ai_data = R4; /* the AI data pointer arrives in r4 */
    u32 object = R5;
    u32 ai_state = R6;
    battle_aiSelectAndUseChip(G(AIData, ai_data), G(BattleObject, object), G(AIState, ai_state), G(AIAttackVars, R7));
    /* the callees run register code that can change these; the original keeps them */
    R4 = ai_data;
    R5 = object;
    R6 = ai_state;
    RETURN_TO_CALLER();
}

/* ── battle_ai_pickWeakestEnemy_810A1B4 ── */
u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex);
PositiveRngResult step_positive_rng(void);

/* Upper end of the name ID range: every enemy qualifies. */
#define MAX_ENEMY_NAME_ID 0x7FFFFFFF
/* Starting pick threshold: 1 << 16, above any HP value, so the first candidate always wins. */
#define PICK_THRESHOLD_INIT (1u << 16)

enum {
    /* Actor slots the enemy scan walks; the threshold result holds this when no enemy is found. */
    SCANNED_ENEMY_SLOTS = 4,
    /* Guest stack used: 16 bytes of saved registers plus the 16-byte enemy list. */
    PICK_STACK_BYTES = 0x20
};

/* Finds the enemy on the other side with the lowest HP among those at or below a quarter
 * of their max HP. Ties on HP are broken by a coin flip from the RNG. */
EnemyPick pick_weakest_enemy(const BattleObject *self_obj) {
    u32 enemies_space[PICK_STACK_BYTES / sizeof(u32)];
    BattleObject **enemies = (BattleObject **)enemies_space;
    /* Fill the list with every enemy on the opposing side. */
    s32 count = collect_enemies_in_name_range(enemies, 0, MAX_ENEMY_NAME_ID, self_obj->Alliance);
    BattleObject *best = NULL;

    if (count <= 0) {
        return (EnemyPick){best, SCANNED_ENEMY_SLOTS};
    }

    u32 threshold = PICK_THRESHOLD_INIT;
    for (s32 i = 0; i < count; i++) {
        BattleObject *enemy = enemies[i];
        u32 hp = enemy->HP;
        u32 quarter_max_hp = enemy->MaxHP >> 2;

        if (hp > quarter_max_hp) {
            continue; /* not weak enough */
        }
        if (hp > threshold) {
            continue; /* worse than the current pick */
        }

        /* Same HP as the current pick: the RNG decides. */
        if (hp < threshold || (step_positive_rng().value & 1) != 0) {
            threshold = hp;
            best = enemy;
        }
    }
    return (EnemyPick){best, threshold};
}

/* battle_ai_pickWeakestEnemy_810A1B4(r5 = battle object) -> r0 = chosen enemy, r3 = its HP threshold */
Next battle_ai_pickWeakestEnemy_810A1B4(void) {
    /* register form: the enemy list lives in guest stack memory and its address is passed
     * to the callee. The space covers the original's push and buffer, so the list sits at
     * the same guest address. */
    EnemyPick pick = pick_weakest_enemy(G(BattleObject, R5));
    R0 = (u32)(uintptr_t)pick.best;
    R3 = pick.threshold;
    RETURN_TO_CALLER();
}

/* ── npc_aiAdvanceSubstate_810A204 ── */
/* Ticks an AI phase runs before the actor switches to the move script. */
enum { AI_PHASE_TICKS = 40 };

/* Advance the AI actor's sub-state counter; when it reaches the phase length,
 * switch to the move script and reset the counter for the next phase. */
void advance_ai_substate(AIState *state) {
    u32 subState = state->SubState + 1;
    state->SubState = subState;

    if (subState >= AI_PHASE_TICKS) {
        state->ScriptId = AI_SCRIPT_MOVE;
        /* Clears SubState and the byte after it (AttackDecisionFlag), as the original 16-bit store did. */
        state->SubState = 0;
        state->AttackDecisionFlag = 0;
    }
}

/* npc_aiAdvanceSubstate_810A204(r6 = AI state block) -> nothing */
Next npc_aiAdvanceSubstate_810A204(void) {
    advance_ai_substate(G(AIState, R6));
    RETURN_TO_CALLER();
}

/* ── battle_findApproachPanelTowardEnemy ── */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* The panel one row nearer to the closest enemy, or x = 0 when that enemy is in the same row or the panel cannot be used. */
static ApproachPanel find_approach_panel_toward_enemy(BattleObject *object) {
    u32 own_row = object->PanelY;
    const BattleObject *enemy = find_closest_enemy(object->Alliance ^ 1, object).object;
    if (enemy == NULL || enemy->PanelY == own_row) { /* the original also reads the row when there is no enemy */
        return (ApproachPanel){0, own_row};
    }
    u32 new_row = enemy->PanelY < own_row ? own_row - 1 : own_row + 1;
    PanelParamPair flags = get_alliance_dependent_panel_param_args(approach_panel_flags, object);
    u32 checked_index;
    PanelTest test = test_panel_with_checked_index(object->PanelX, new_row, flags.param, flags.args, &checked_index);
    if (test.check.result == 0) {
        return (ApproachPanel){0, test.check.panel_aux};
    }
    return (ApproachPanel){object->PanelX, new_row};
}

/* battle_findApproachPanelTowardEnemy(r5 = battle object) -> r0 = panel X or 0, r1 = panel Y */
Next battle_findApproachPanelTowardEnemy(void) {
    ApproachPanel panel = find_approach_panel_toward_enemy(G(BattleObject, R5));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── battle_findAcceptablePanelInColumn_810A254 ── */
PositiveRngResult step_positive_rng(void);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

/* Result of the panel search, with the flag operands of the last flag-setting step:
 * the found row plus 0 on success, or the end-of-list compare when nothing was accepted. */
typedef struct {
    u32 outPanelX; /* the panel column found, or 0 if none */
    u32 outPanelY; /* the panel row found, or the last checked row if none */
} PanelSearchResult_sub_810A254;

/* Scans the signed row-offset list (starting at a random entry) around the object's panel
 * row and returns the first panel that the panel flag check accepts.
 * checked_index is set by the last of these calls: step_positive_rng, get_alliance_dependent_panel_param_args, check_panel_flags. */
static PanelSearchResult_sub_810A254 find_acceptable_panel_in_column(BattleObject *battleObject,
                                                                     const u32 *panelParamTable, u32 *checked_index) {
    PanelSearchResult_sub_810A254 result;
    PositiveRngResult rng = step_positive_rng();
    *checked_index = rng.seed_sign;
    /* The list is {1, -1, 1, 0} or {-1, 1, 0}; the random start picks one of the two. */
    const s8 *cursor = &dword_810A2A4[rng.value & 1];
    /* Row value the last check handed back; reported when the list runs out. */
    u32 lastCheckedRow = 0;

    for (;;) {
        s32 rowDelta = *cursor;
        cursor += 1;

        /* A zero entry terminates the list: no acceptable panel. Adding -1 and 1 gives the same flags. */
        if (rowDelta == 0) {
            result.outPanelX = 0;
            result.outPanelY = lastCheckedRow;
            return result;
        }

        u32 panelX = battleObject->PanelX;
        u32 panelY = battleObject->PanelY + rowDelta;

        PanelParamPair params = get_alliance_dependent_panel_param_args(panelParamTable, battleObject);
        *checked_index = params.args;

        PanelCheckResult_object_checkPanelParameters check =
            test_panel_with_checked_index(panelX, panelY, params.param, params.args, checked_index).check;
        lastCheckedRow = check.panel_aux;

        if (check.result != 0) {
            result.outPanelX = panelX;
            result.outPanelY = panelY;
            return result;
        }
    }
}

/* battle_findAcceptablePanelInColumn_810A254(r5 = battle object) -> r0 = panel column, r1 = panel row (see above) */
Next battle_findAcceptablePanelInColumn_810A254(void) {
    PanelSearchResult_sub_810A254 found =
        find_acceptable_panel_in_column(G(BattleObject, R5), G(u32, A_byte_810A290), &R3);
    R0 = found.outPanelX;
    R1 = found.outPanelY;
    RETURN_TO_CALLER();
}
