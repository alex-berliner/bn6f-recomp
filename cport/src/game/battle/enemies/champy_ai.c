/*
 * battle/enemies/champy_ai.c
 * The AI of the viruses Champy and WindBox.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_runCurrentStepHandler_810C9B8 ── */
ExitAttackResult run_attack_or_exit(BattleObject *object, AIAttackVars *attackVars);
u32 step_target_panel_choose(BattleObject *object, AIAttackVars *vars);
u32 ai_attack_step_sub_810CA8E(BattleObject *obj, Rec_ai_attack_step_vars *vars, u32 *step_address);
void tick_attack_step_timer_battle_tickStepTimerSetHitElement10_810CB14(
    Rec_tick_attack_step_timer_attackVars *attackVars);
u32 ai_attack_step_sub_810CB2A(BattleObject *battleObj, AIAttackVars *attackVars, u32 soundParam);
TargetPanelStepValues run_attack_panel_step(BattleObject *object, AIAttackVars *vars, TargetPanelStepValues regs);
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
    u32 stepOffset = attackVars->AttackStep;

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
        *stepValue = step_target_panel_choose(object, attackVars);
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
        TargetPanelStepValues outcome =
            run_attack_panel_step(object, attackVars, (TargetPanelStepValues){*stepValue, passedOn});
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
    attackVars->StepInitialized = 1;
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
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);

enum { STEP_WITHOUT_TARGET_PANEL = 0x20 };

/* Counts down the attack's step timer. When it expires, asks the attack's chooser for a target panel. A valid panel is
 * stored and reserved, and the attack advances to its next step; otherwise the object's animation stops and the timer is
 * reset for a retry. The object is hidden on every path. Returns the value left in r1 (always the flag mask). */
u32 step_target_panel_choose(BattleObject *object, AIAttackVars *vars) {
    vars->StepTimer--;
    if (vars->StepTimer == 0) {
        AiPanelPosition panel =
            choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback, 0, 0, object, vars);
        if (panel.x != 0) {
            vars->TargetPanelX = panel.x;
            vars->TargetPanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER;
            vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        } else {
            object->CurAnim = 0;
            vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
            vars->StepAndInitFlag = STEP_WITHOUT_TARGET_PANEL;
        }
    }

    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    return OBJECT_FLAG_VISIBLE;
}

/* ai_stepTargetPanelChoose: r5 = object, r7 = attack vars. r1 always ends as the flag mask. */
Next ai_stepTargetPanelChoose(void) {
    R1 = step_target_panel_choose(G(BattleObject, R5), G(AIAttackVars, R7));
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
        vars->StepAndInitFlag = ATTACK_STEP_PANEL_BLOCKED;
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
    vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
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
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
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
 * and the attack step is set. */
enum {
    ATTACK_STARTED_FLAG = 1,
    ATTACK_SPAWN_TIMER = 3,
    ATTACK_ANIM_ID = 2,
    ATTACK_REGION_HARD = 1,
    ATTACK_REGION_NORMAL = 3,
    FRONT_PANEL_SOUND = 0xED,
    ATTACK_STEP = 0x14,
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
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = ATTACK_STARTED_FLAG;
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

    /* Flag seen: set the next timer (7 on the high tier, otherwise 3) and the attack step. */
    difficulty = attackVars->AttackVariant;
    {
        u32 nextTimer = NEXT_TIMER_NORMAL;
        if (difficulty == DIFFICULTY_TIER_HIGH) {
            nextTimer += NEXT_TIMER_HIGH_TIER_EXTRA;
        }
        attackVars->StepTimer = nextTimer;
    }
    attackVars->StepAndInitFlag = ATTACK_STEP;
    return difficulty;
}

Next aiAttack_stepSpawnFrontPanelRegion_810CB2A(void) {
    u32 result = ai_attack_step_sub_810CB2A(G(BattleObject, R5), G(AIAttackVars, R7), R2);
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepMoveToTargetPanel_810CB78 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    MOVE_EFFECT_LEAVE = 0x14,
    MOVE_EFFECT_ENTER = 0x15,
    MOVE_EFFECT_HEIGHT = 16 << 16 /* above the object, in pixels, 16.16 */
};

/* True when the object already stands on the attack's target panel. */
static bool object_on_target_panel(const BattleObject *object, const AIAttackVars *vars) {
    return object->PanelX == vars->TargetPanelX && object->PanelY == vars->TargetPanelY;
}

/* Look up the target panel and reserve it, and show the arrival effect if the object is not already on it. Without a new
 * panel, the last one stays the target. Returns r1/r3 as the original leaves them. */
static TargetPanelStepValues pick_target_panel(BattleObject *object, AIAttackVars *vars) {
    AiPanelPosition panel =
        choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->ScratchVarWord, 0, 0, object, vars);
    if (panel.x != 0) {
        vars->TargetPanelX = panel.x;
        vars->TargetPanelY = panel.y;
        reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
    }
    if (object_on_target_panel(object, vars)) {
        return (TargetPanelStepValues){vars->TargetPanelY, object->PanelY};
    }

    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(vars->TargetPanelX, vars->TargetPanelY);
    spawn_effect_object_0(pos.x, pos.y, MOVE_EFFECT_HEIGHT, MOVE_EFFECT_ENTER);
    return (TargetPanelStepValues){pos.x, MOVE_EFFECT_HEIGHT};
}

/* One step of the attack's move to its target panel: pick the panel, and when the timer runs out, put the object there.
 * regs holds r1/r3 on entry and is returned unchanged on the paths where the original does not touch them. */
TargetPanelStepValues run_attack_panel_step(BattleObject *object, AIAttackVars *vars, TargetPanelStepValues regs) {
    if (vars->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        regs = pick_target_panel(object, vars);
    }

    vars->StepTimer--;
    if (vars->StepTimer != 0) {
        return regs;
    }

    if (!object_on_target_panel(object, vars)) {
        spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord + MOVE_EFFECT_HEIGHT, MOVE_EFFECT_LEAVE);
        remove_panel_reserve(object->PanelX, object->PanelY, (uintptr_t)object);
    }
    object->PanelX = vars->TargetPanelX;
    object->PanelY = vars->TargetPanelY;
    set_coordinates_from_panels(object);
    CollisionPanelsResult panels = update_collision_panels_object_updateCollisionPanels(object);
    vars->StepAndInitFlag = AI_ATTACK_STEP_HIT;
    return (TargetPanelStepValues){panels.delta_y, panels.old_y};
}

/* aiAttack_stepMoveToTargetPanel_810CB78(r5 = object, r7 = attack vars, r1/r3 passed through) -> r1, r3 */
Next aiAttack_stepMoveToTargetPanel_810CB78(void) {
    u32 saved_r4 = R4; /* the effect spawner changes it */
    TargetPanelStepValues regs =
        run_attack_panel_step(G(BattleObject, R5), G(AIAttackVars, R7), (TargetPanelStepValues){R1, R3});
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
#define AI_ATTACK_STEP_VALUE  0x1C /* written to AttackStep when the attack ends */

void spawn_front_panel_region_aiAttack_spawnFrontPanelRegion_810CD38(u32 region_arg, BattleObject *object,
                                                                     AIAttackVars *attack_vars,
                                                                     CollisionRegionResult *region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* Ends the attack: stop the battle object's animation, arm the hit window. */
static void aiAttack_finish(BattleObject *battleObj, AIAttackVars *attackVars) {
    battleObj->CurAnim = 0;
    attackVars->StepTimer = attackVars->AttackDuration;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_VALUE;
}

/* Runs one step of the attack. Returns passedValue unchanged on the early exits,
 * and AI_FRAME_FLAG_BIT once the frame flag has been tested. soundParam is the
 * second argument of the cue sound, unless the region spawn replaces it. */
u32 aiAttack_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 passedValue, u32 soundParam) {
    /* Not started yet: a low attack variant skips the attack entirely. */
    if (attackVars->StepInitialized == 0) {
        if (attackVars->AttackVariant <= 1) {
            aiAttack_finish(battleObj, attackVars);
            return passedValue;
        }
        /* Start the attack: mark it started and play its animation. */
        attackVars->StepInitialized = 1;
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

SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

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

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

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

enum {
    EFFECT_HEIGHT_OFFSET = 0x10 << 16,     /* 16.16 fixed-point height added to the effects */
    DESTINATION_MARKER_EFFECT = 0x15,      /* effect shown at the destination panel before landing */
    DEPARTURE_EFFECT_sub_810CC54 = 0x14,   /* effect shown at the object's position as it leaves */
    OBJECT_FLAG_CLEARED_ON_ARRIVAL = 0x40, /* object flag dropped when the move lands */
};

/* The value a step hands on: the bits of the previous step value that survive, plus new bits. */
typedef struct {
    u32 keep_mask;
    u32 value;
} PanelMoveStepValue;

/* True while the object's destination panel differs from the panel it stands on. */
static bool heading_to_other_panel(BattleObject *obj) {
    return obj->FuturePanelX != obj->PanelX || obj->FuturePanelY != obj->PanelY;
}

/* Attack step for a panel move. Three steps before landing, a marker is spawned at the destination
 * panel. When the step timer runs out, the object moves onto the destination panel, updates its
 * reservations and collision, and exits the attack state. */
static PanelMoveStepValue step_move_to_future_panel(BattleObject *obj, AIAttackVars *attack) {
    PanelMoveStepValue step_value = {-1, 0};
    u16 timer = attack->StepTimer;

    /* Three steps before landing: show the marker at the destination, if it differs */
    if (timer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        if (heading_to_other_panel(obj)) {
            u32 targetX = obj->FuturePanelX;
            u32 targetY = obj->FuturePanelY;
            call_object_getCoordinatesForPanels_result_sub_810CC54 pos =
                call_object_getCoordinatesForPanels_sub_810CC54(targetX, targetY);
            SpawnedBattleObject marker =
                spawn_effect_object_0_report(pos.x, pos.y, EFFECT_HEIGHT_OFFSET, DESTINATION_MARKER_EFFECT);
            step_value = (PanelMoveStepValue){0, marker.list_head_or_slot_map};
        } else {
            step_value = (PanelMoveStepValue){0, obj->FuturePanelY};
        }
    }

    /* Count the step down; keep waiting while the timer is still running */
    timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer != 0) {
        return step_value;
    }

    /* Timer expired: spawn an effect at the object if it is still moving */
    if (heading_to_other_panel(obj)) {
        u32 posX = obj->XCoord;
        u32 posY = obj->YCoord;
        u32 posZ = obj->ZCoord + EFFECT_HEIGHT_OFFSET;
        spawn_effect_object_0(posX, posY, posZ, DEPARTURE_EFFECT_sub_810CC54);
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
    update_collision_panels_object_updateCollisionPanels(obj);

    /* Drop the arrival flag and set the currently-moving flag */
    call_object_clearFlag_sub_810CC54(OBJECT_FLAG_CLEARED_ON_ARRIVAL, obj);
    call_object_setFlag1_sub_810CC54(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);

    /* Leave the attack state */
    u32 exit_data = exit_attack_state_object_exitAttackState(obj).ai_or_collision_data;
    return (PanelMoveStepValue){0, exit_data};
}

/* The same step for C callers: takes the previous step value and returns it with the object. */
PanelMoveStepResult attack_step_move_to_future_panel(BattleObject *obj, AIAttackVars *attack, u32 previous_step_value) {
    PanelMoveStepValue step_value = step_move_to_future_panel(obj, attack);
    return (PanelMoveStepResult){(previous_step_value & step_value.keep_mask) | step_value.value, (uintptr_t)obj};
}

/* sub_810CC54: AI attack step for a panel move */
Next sub_810CC54(void) {
    u32 object = R5;
    PanelMoveStepValue step_value = step_move_to_future_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & step_value.keep_mask) | step_value.value;
    R5 = object;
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
    NEXT_PHASE_ATTACK_STEP = 0x24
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
    attack_vars->StepAndInitFlag = NEXT_PHASE_ATTACK_STEP;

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
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* Panel-reservation tail of the battle object update (sub_810CDEA).
 * If the object is idle (phase 0) and has an extra-vars block, release the panel it
 * occupies. If the AI's target panel is not the panel the object now stands on, release
 * the target panel's reservation too. The object's dispatch routine then runs; after a
 * release it is handed the panel values left by that step, otherwise the ones given here. */
static void update_panel_reserve_and_dispatch(BattleObject *object,
                                              Rec_update_panel_reserve_and_dispatch_attack *attack, u32 panel_x,
                                              u32 panel_y) {
    if (object->CurPhase == 0 && object->ExtraWord60 != 0) {
        /* Release the reservation on the object's own panel. */
        remove_panel_reserve(object->PanelX, object->PanelY, (uintptr_t)object);
        panel_x = object->PanelX;
        panel_y = object->PanelY;

        /* If the AI's target panel differs from the object's panel, release it as well. */
        u32 target_x = attack->TargetPanelX;
        u32 target_y = attack->TargetPanelY;
        if (target_x != panel_x || target_y != panel_y) {
            RemovePanelReserveResult released = remove_panel_reserve(target_x, target_y, (uintptr_t)object);
            panel_x = released.reserve_flag_or_lookup_address;
        }
    }

    /* Hand the object to its dispatch routine for the current phase. */
    update_object_dispatch_phase(object, panel_x, panel_y);
}

/* sub_810CDEA: panel reservation tail of the battle object update.
 * Output registers are the ones the dispatch routine leaves. */
Next sub_810CDEA(void) {
    u32 saved_r5 = R5;
    update_panel_reserve_and_dispatch(G(BattleObject, R5), G(Rec_update_panel_reserve_and_dispatch_attack, R7), R2, R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_aiActionStep_810CE1A ── */
u32 set_attack_zero(u32 attack, BattleObject *object);
RowPickRegs pick_random_row_object_field(u32 row, BattleObject *object);
PanelActorSearch find_actor_with_collision_on_panel(u32 panel_x, u32 panel_y, u32 alliance);
TargetPanelAttackSetup battle_ai_setupAttackOnTargetPanel(BattleObject *object, AIAttackVars *attack_vars);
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

    set_attack_zero(PANEL_ATTACK_ACTION, obj);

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
        set_attack_zero(FOLLOW_UP_ACTION, obj);
        obj->ExtraWord60 = 0;
        return (AiStepOutcome){0, false};
    }

    /* Pick a target panel from the object's panel row; no column means nothing to do. */
    RowPickRegs picked = pick_random_row_object_field(obj->PanelY, obj);
    if (picked.column_or_count == 0) {
        return (AiStepOutcome){picked.row, true};
    }

    PanelActorSearch found = find_actor_with_collision_on_panel(picked.column_or_count, picked.row, obj->Alliance);
    BattleObject *target = found.actor;

    /* A nonzero result from the panel setup just marks the object and stops. */
    TargetPanelAttackSetup setup = battle_ai_setupAttackOnTargetPanel(obj, (AIAttackVars *)attackVars);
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
u32 object_read_flags(BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* Panel parameter flags tested by the original (values are the bits it tests). */
#define OBJ_FLAG_SKIP_PANEL      0x4000u /* object flag: skip the panel check */
#define PARAM_FLAG_REJECT        0x2000u /* panel parameter flag: reject the panel */
#define PARAM_FLAG_ALLIANCE_PATH 0x8000u /* panel parameter flag: alliance-specific check */

/* Decide whether `target` is a valid panel target for `actor`.
 * The result holds, in order: the column (0 when rejected, the actor's column shifted by the
 * target's front direction when accepted, or the random pick's column), the row or the flag that
 * rejected it, the panel search value, the target's address, the AI state address and the
 * attack variables' address. The search value and AI state stay as given unless a path changes them. */
PanelCheckResult_sub_810CEAE check_panel_for_target(Rec_check_panel_for_target_actor *actor, BattleObject *target,
                                                    u32 search_value, u32 ai_state_address,
                                                    Rec_battle_ai_action_step_attackVars *ai_vars) {
    u32 flags;
    u32 facing;
    u32 front_x;
    u32 target_y;

    /* Object flag and AI parameter flags decide the early exits. */
    flags = object_read_flags(target);
    if (flags & OBJ_FLAG_SKIP_PANEL) {
        return (PanelCheckResult_sub_810CEAE){
            0, OBJ_FLAG_SKIP_PANEL, search_value, (uintptr_t)target, ai_state_address, (uintptr_t)ai_vars};
    }
    flags |= ai_vars->PanelParamFlags2;
    if (flags & PARAM_FLAG_REJECT) {
        return (PanelCheckResult_sub_810CEAE){
            0, PARAM_FLAG_REJECT, search_value, (uintptr_t)target, ai_state_address, (uintptr_t)ai_vars};
    }

    /* Alliance-specific path: its own parameter table, then the random panel picker decides everything. */
    if (flags & PARAM_FLAG_ALLIANCE_PATH) {
        PanelParamPair params = get_alliance_dependent_panel_param_args(target_panel_filters_a, target);
        PanelPick_sub_8015C94 pick = pick_random_other_panel_sub_8015C94(params.param, params.args, target);
        return (PanelCheckResult_sub_810CEAE){pick.panel_x,      pick.panel_y,     pick.quotient_or_forbidden,
                                              (uintptr_t)target, ai_state_address, (uintptr_t)ai_vars};
    }

    /* Default path: the actor's X shifted by the target's front direction must match the target's X. */
    facing = front_direction_of(target).facing_multiplier;
    front_x = actor->PanelX - facing; /* 32-bit wrap, as in the original */
    target_y = target->PanelY;

    if (front_x == target->PanelX) {
        /* The original compares the target's Y with itself here (the actor's Y load was
         * overwritten), so only the X match decides this path. */
        return (PanelCheckResult_sub_810CEAE){front_x,           target_y,         search_value,
                                              (uintptr_t)target, ai_state_address, (uintptr_t)ai_vars};
    }

    /* X mismatch: run the parameter check. Accept only if it returns nonzero. */
    {
        PanelParamPair params = get_alliance_dependent_panel_param_args(target_panel_filters_b, target);
        u32 checked_index = params.args;
        PanelTest test = test_panel_with_checked_index(front_x, target_y, params.param, params.args, &checked_index);
        u32 column = (test.check.result != 0) ? front_x : 0;
        return (PanelCheckResult_sub_810CEAE){column,           target_y,          checked_index, (uintptr_t)target,
                                              ai_state_address, (uintptr_t)ai_vars};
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
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);
u32 set_attack_zero(u32 attack, BattleObject *object);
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
TargetPanelAttackSetup battle_ai_setupAttackOnTargetPanel(BattleObject *object, AIAttackVars *attack_vars) {
    ChipSelection_battle_getSelectedChipForUse_800ED90 selection;
    /* The second argument is only handed back by the lookup, and this step does not use it. */
    selection = select_chip_for_use(object, 0, (Struct2035280 *)object, 0, (uintptr_t)attack_vars);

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
    ChipParamsResult params = write_chip_params(chip_id, object, attack_vars, true);
    set_attack_zero(params.chipByteB, object);
    decrement_chip_held_and_clear_chip(object);
    return (TargetPanelAttackSetup){1, selection.chip_stat, selection.chips_held};
}

/* battle_ai_setupAttackOnTargetPanel_810CF4A: r5 = battle object -> r0 = 1 if set up, else 0 */
Next battle_ai_setupAttackOnTargetPanel_810CF4A(void) {
    TargetPanelAttackSetup res = battle_ai_setupAttackOnTargetPanel(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = res.result;
    R1 = res.detail;
    RETURN_TO_CALLER();
}

/* ── sub_810D118 ── */
u32 reset_entity_fields(BattleObject *entity);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* sub_810D118: 0810D118-0810D130 THUMB, bn6f dat31.s:1782
 * If the object is in phase 0 and has ExtraVars, reset its timer and counter.
 * Then always run the object's phase dispatcher, which gets context_a and context_b. */
static void update_object_phase(BattleObject *object, u32 context_a, u32 context_b) {
    if (object->CurPhase == 0 && object->ExtraWord60 != 0) {
        reset_entity_fields(object->ExtraObject60);
    }
    update_object_dispatch_phase(object, context_a, context_b);
}

/* sub_810D118(r2..r12) -> r1 r3 r5 r8 r9 r10 r11 r12 (left by the dispatcher call) */
Next sub_810D118(void) {
    u32 saved_r5 = R5;
    update_object_phase(G(BattleObject, R5), R2, R3);
    R5 = saved_r5;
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
