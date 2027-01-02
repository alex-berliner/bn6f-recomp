/*
 * battle/chips/eraseman_chip.c
 * The EraseMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x15_80BB608 ── */
/* the handlers of off_80BB620 (typed functions, called directly) */
void reload_sprite_state(BattleObject *obj);
void dispatch_cur_action_phase(BattleObject *object, u32 sound_param);
UnscalableResult release_battle_object_memory(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Main routine of battle object type 1, index 0x15: run the handler for the
 * object's current state, then update its sprite (respecting timestop). */
static void update_type1_object_0x15(BattleObject *object, u32 sound_param) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        reload_sprite_state(object);
        break;
    case CUR_STATE_UPDATE:
        dispatch_cur_action_phase(object, sound_param);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: the table has only these three handlers */
        break;
    }
    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
}

Next t1_0x15_80BB608(void) {
    u32 object = R5;
    update_type1_object_0x15(G(BattleObject, object), R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_reloadSpriteState ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

/* arguments of sprite_load when a battle object's sprite is reloaded */
enum { RELOAD_SPRITE_LOAD_FLAGS = 0x80, RELOAD_SPRITE_CATEGORY = 8, RELOAD_SPRITE_INDEX = 4 };

/* Rebuild a battle object's sprite from scratch: snap it to its panel on the ground, load its sprite,
 * restart animation 0 with palette 0 and the right facing, then put the object into its update state. */
void reload_sprite_state(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;

    /* load the sprite and its animation data */
    load_object_sprite_sprite_load(RELOAD_SPRITE_LOAD_FLAGS, RELOAD_SPRITE_CATEGORY, RELOAD_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* restart from animation 0 */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* default palette, flipped to match the object's facing */
    set_sprite_palette(0, header);
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* also resets the action, phase and phase-initialized bytes */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next object_reloadSpriteState(void) {
    reload_sprite_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectDispatchCurActionPhaseHandler ── */
/* the handlers of off_80BB67C (typed functions, called directly) */
void hole_check_phase(BattleObject *object, u32 sound_param);
WaitStepResult_battle_objectPhase4WaitStep object_phase4_wait_step(BattleObject *object, bool carry, bool overflow);
u32 update_line_sweep(BattleObject *obj);
void run_timed_anim_phase(BattleObject *object);
AnimDelayResult play_anim_delay_phase(BattleObject *obj);
void update_vanish(BattleObject *object);
/* Selectors of off_80BB67C (a byte offset; the ROM words, in order: 0x080bb695, 0x080bb6e9, 0x080bb711, 0x080bb773, 0x080bb79b, 0x080bb7cd). */
enum {
    RUN_BATTLE_OBJECT_HOLE_CHECK_PHASE_HANDLER = 0,
    RUN_BATTLE_OBJECT_PHASE4_WAIT_STEP = 4,
    RUN_BATTLE_OBJECT_RUN_LINE_SWEEP_ATTACK_TICK_80BB710 = 8,
    RUN_BATTLE_OBJECT_TICK_TIMED_ANIM_PHASE_80BB772 = 12,
    RUN_BATTLE_OBJECT_PLAY_ANIM_DELAY_PHASE_HANDLER = 16,
    RUN_BATTLE_OBJECT_VANISH_UPDATE = 20,
};

/* Dispatch the battle object's current action to its phase handler
 * (hole check, wait step, animation delay, vanish, ...). Whatever the handler
 * leaves in the registers and flags is passed back to the caller. */
void dispatch_cur_action_phase(BattleObject *object, u32 sound_param) {
    /* CurAction is stored as a byte offset into the handler table */
    u32 action = object->CurAction;
    /* ROM table of phase handler code addresses */

    switch (action) {
    case RUN_BATTLE_OBJECT_HOLE_CHECK_PHASE_HANDLER:
        hole_check_phase(object, sound_param);
        break;
    case RUN_BATTLE_OBJECT_PHASE4_WAIT_STEP:
        object_phase4_wait_step(object, false, false);
        break;
    case RUN_BATTLE_OBJECT_RUN_LINE_SWEEP_ATTACK_TICK_80BB710:
        update_line_sweep(object);
        break;
    case RUN_BATTLE_OBJECT_TICK_TIMED_ANIM_PHASE_80BB772:
        run_timed_anim_phase(object);
        break;
    case RUN_BATTLE_OBJECT_PLAY_ANIM_DELAY_PHASE_HANDLER:
        play_anim_delay_phase(object);
        break;
    case RUN_BATTLE_OBJECT_VANISH_UPDATE:
        update_vanish(object);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7aa8b500) */
        break;
    }
}

/* battle_objectDispatchCurActionPhaseHandler(r5 = battle object) */
Next battle_objectDispatchCurActionPhaseHandler(void) {
    dispatch_cur_action_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectHoleCheckPhaseHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_objectHoleCheckPhaseHandler;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_objectHoleCheckPhaseHandler
call_PlaySoundEffect_battle_objectHoleCheckPhaseHandler(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_objectHoleCheckPhaseHandler){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_objectHoleCheckPhaseHandler(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

#define HOLE_CHECK_SOUND                                         0x94
#define HOLE_CHECK_DELAY                                         3
#define PANEL_HOLE_CHECK_MASK_battle_objectHoleCheckPhaseHandler 0x10010

/* Phase 0 starts the animation and sound with a short delay. Once the delay
 * runs out, the panel under the object picks its next action. */
void hole_check_phase(BattleObject *object, u32 sound_param) {
    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
        call_PlaySoundEffect_battle_objectHoleCheckPhaseHandler(HOLE_CHECK_SOUND, sound_param);
        object->Flags |= OBJECT_FLAG_VISIBLE;
        object->TimerAndTimer2 = HOLE_CHECK_DELAY;
        return;
    }

    u32 remaining = object->Timer - 1;
    object->Timer = remaining;
    if ((s32)remaining > 0) {
        return;
    }

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 panel_bits = call_object_getPanelParameters_battle_objectHoleCheckPhaseHandler(panel_x, panel_y) &
                     PANEL_HOLE_CHECK_MASK_battle_objectHoleCheckPhaseHandler;

    if (panel_bits == PANEL_HOLE_CHECK_MASK_battle_objectHoleCheckPhaseHandler) {
        object->CurAction = CUR_ACTION_WAIT_ANIM;
    } else {
        object->CurAction = CUR_ACTION_MOVE_FINISH;
    }
    object->CurPhaseAndPhaseInitialized = 0;
}

/* battle_objectHoleCheckPhaseHandler(r5 = battle object) */
Next battle_objectHoleCheckPhaseHandler(void) {
    hole_check_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhase4WaitStep ── */
enum {
    WAIT_PHASE = 4,                                   /* phase value while the wait is running */
    WAIT_FRAMES_battle_objectPhase4WaitStep = 30,     /* length of the wait */
    ACTION_AFTER_WAIT_battle_objectPhase4WaitStep = 8 /* action entered once the wait is over */
};

/* Top bit of a u32 (the most negative s32), the largest positive s32 and the all-ones u32. */
#define U32_TOP_BIT                               0x80000000u
#define S32_MAX_VALUE_battle_objectPhase4WaitStep 0x7FFFFFFFu
#define U32_ALL_ONES_battle_objectPhase4WaitStep  0xFFFFFFFFu

/* Operands of an addition that yields a given carry / overflow pair. */
typedef struct {
    u32 a;
    u32 b;
} WaitFlagOperands;

static WaitFlagOperands operands_for_carry_overflow_battle_objectPhase4WaitStep(bool carry, bool overflow) {
    WaitFlagOperands ops = {0, 0};

    if (carry && overflow) {
        ops.a = U32_TOP_BIT;
        ops.b = U32_TOP_BIT;
    } else if (carry) {
        ops.a = U32_ALL_ONES_battle_objectPhase4WaitStep;
        ops.b = 1;
    } else if (overflow) {
        ops.a = S32_MAX_VALUE_battle_objectPhase4WaitStep;
        ops.b = 1;
    }
    return ops;
}

/* Phase 4 of a battle object: hold still for 30 frames, then move on to action 8.
 * The phase input, carry and overflow are returned unchanged where the object is not touched. */
WaitStepResult_battle_objectPhase4WaitStep object_phase4_wait_step(BattleObject *object, bool carry, bool overflow) {
    WaitStepResult_battle_objectPhase4WaitStep result = {carry, overflow};
    u32 timer;

    if (object->CurPhase == 0) {
        /* First frame: set up the wait. */
        object->CurPhase = WAIT_PHASE;
        object->CurAnim = 0;
        object->TimerAndTimer2 = WAIT_FRAMES_battle_objectPhase4WaitStep;
        return result;
    }

    /* Count down one frame. */
    timer = object->Timer;
    object->Timer = timer - 1;
    result.carry = timer >= 1; /* no borrow from timer - 1 */
    result.overflow = false;

    if ((s32)(timer - 1) > 0) {
        return result;
    }

    /* Wait finished: change action and restart its phase. */
    object->CurAction = ACTION_AFTER_WAIT_battle_objectPhase4WaitStep;
    object->CurPhaseAndPhaseInitialized = 0;
    return result;
}

/* battle_objectPhase4WaitStep(battle object, phase in, carry, overflow) -> frames left, phase, flags */
Next battle_objectPhase4WaitStep(void) {
    WaitStepResult_battle_objectPhase4WaitStep result =
        object_phase4_wait_step(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    WaitFlagOperands ops = operands_for_carry_overflow_battle_objectPhase4WaitStep(result.carry, result.overflow);
    RETURN_TO_CALLER();
}

/* ── battleObject_runLineSweepAttackTick_80BB710 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* The sweep result's sound_arg is the value that feeds PlaySoundEffect's second argument. */
SweepResult_battle_sweepLinePanels sweep_line_panels(BattleObject *object, u32 caller_value);
/* generated wrapper: battle_sweepLinePanels calls its typed function sweep_line_panels directly (C values, no guest registers) */
static inline u32 call_battle_sweepLinePanels(BattleObject *object) {
    return sweep_line_panels(object, 0).r2;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* pressed_a is 1 when the related object's player pressed A this frame during a time stop */
TimeStopMirrorState check_time_stop_mirror(BattleObject *battle_object);

/* battle_selectNextSweepPhase has no typed C interface, so its call stays in the generated
 * wrapper. The game leaves the object address in R5, and the adapter writes it back. */
void select_next_sweep_phase(BattleObject *obj_addr);
/* generated wrapper: battle_selectNextSweepPhase calls its typed function select_next_sweep_phase directly (C values, no guest registers) */
static inline void call_battle_selectNextSweepPhase(BattleObject *obj_addr) {
    select_next_sweep_phase(obj_addr);
}

enum {
    SWEEP_SOUND_EFFECT = 0xF + 0xFF,
    SWEEP_DURATION = 0x168, /* total frames the attack keeps sweeping */
    SWEEP_PHASE_RUNNING = 4,
    SWEEP_INITIAL_STEP = 3, /* sweep sequence position before the first advance */
    SWEEP_NEXT_ACTION = 0xC
};

/* Extra variables of the sweeping object, layout as this function uses it. */
typedef struct {
    u32 StepIndex; /* position in the sweep-panel sequence */
} LineSweepVars;

/* Advance to the next sweep phase, apply it to the line of panels and play the sweep sound. */
static void perform_line_sweep(BattleObject *obj) {
    call_battle_selectNextSweepPhase(obj);
    u32 sound_param = call_battle_sweepLinePanels(obj);
    play_sound_effect(SWEEP_SOUND_EFFECT, sound_param);
}

/* Attack state of a battle object that sweeps a line of panels every Param1 frames,
 * until its overall timer runs out or a time-stop mirror is active.
 * Returns the last value the state worked with: the new countdown, or 0 when it ends. */
u32 update_line_sweep(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* First frame: sweep right away and start both timers. */
        obj->CurPhase = SWEEP_PHASE_RUNNING;
        ((LineSweepVars *)obj->ExtraVars)->StepIndex = SWEEP_INITIAL_STEP;
        perform_line_sweep(obj);
        obj->Timer = SWEEP_DURATION;

        u32 interval = obj->Param1;
        obj->Timer2 = interval;
        return interval;
    }

    /* The overall timer does not tick on the frame a time-stop mirror ends the attack. */
    if (check_time_stop_mirror(obj).active != 0 || obj->Timer-- <= 1) {
        /* Leave this action and reset the phase for the next one. */
        obj->CurAction = SWEEP_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
        return 0;
    }

    /* Count down to the next sweep. */
    u32 countdown = obj->Timer2;
    obj->Timer2 = countdown - 1;
    if (countdown > 1) {
        return countdown - 1;
    }

    perform_line_sweep(obj);
    u32 interval = obj->Param1;
    obj->Timer2 = interval;
    return interval;
}

/* battleObject_runLineSweepAttackTick_80BB710: sweeps the battle object's line of panels. The object address is preserved in R5. */
Next battleObject_runLineSweepAttackTick_80BB710(void) {
    u32 obj = R5;
    update_line_sweep(G(BattleObject, obj));
    R5 = obj;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimedAnimPhase_80BB772 ── */
enum {
    PHASE_COUNTING_battleObject_tickTimedAnimPhase_80BB772 = 4, /* CurPhase once the animation has been started */
    ANIM_WINDUP = 0x11,
    ANIM_PHASE_FRAMES_battleObject_tickTimedAnimPhase_80BB772 = 0xA,
    ACTION_AFTER_ANIM = 0x10
};

/* First call: start the animation and its timer. Later calls: count the timer down and,
 * when it runs out, move the object on to its next action. */
void run_timed_anim_phase(BattleObject *object) {
    u32 timer;

    if (object->CurPhase == 0) {
        object->CurPhase = PHASE_COUNTING_battleObject_tickTimedAnimPhase_80BB772;
        object->CurAnim = ANIM_WINDUP;
        object->TimerAndTimer2 = ANIM_PHASE_FRAMES_battleObject_tickTimedAnimPhase_80BB772;
        return;
    }

    timer = object->Timer;
    object->Timer = timer - 1;

    if (timer <= 1) {
        /* time is up: next action, starting again from phase 0 */
        object->CurAction = ACTION_AFTER_ANIM;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObject_tickTimedAnimPhase_80BB772(r5 = battle object) */
Next battleObject_tickTimedAnimPhase_80BB772(void) {
    run_timed_anim_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectPlayAnimDelayPhaseHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hit_forward_ray(BattleObject *self);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_objectPlayAnimDelayPhaseHandler;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_objectPlayAnimDelayPhaseHandler
call_PlaySoundEffect_battle_objectPlayAnimDelayPhaseHandler(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_objectPlayAnimDelayPhaseHandler){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum {
    PHASE_DELAY_WAITING = 4, /* CurPhase once the attack has been started */
    ANIM_DELAY_ATTACK = 0x12,
    SOUND_DELAY_ATTACK = 0xBA,
    DELAY_FRAMES_battle_objectPlayAnimDelayPhaseHandler = 0x3C,
    ACTION_AFTER_DELAY_battle_objectPlayAnimDelayPhaseHandler = 0x14
};

/* Bit patterns of 32-bit values used as comparison operands */
static const u32 INT32_MIN_BITS = 0x80000000u;
static const u32 INT32_MAX_BITS = 0x7FFFFFFFu;
static const u32 UINT32_ALL_ONES_BITS = 0xFFFFFFFFu;

static void set_compare_for_carry_overflow(AnimDelayResult *result, bool carry, bool overflow) {
    if (!overflow) {
        result->cmpLeft = 0;
        result->cmpRight = carry ? 0 : 1;
    } else if (carry) {
        result->cmpLeft = INT32_MIN_BITS;
        result->cmpRight = 1;
    } else {
        result->cmpLeft = INT32_MAX_BITS;
        result->cmpRight = UINT32_ALL_ONES_BITS;
    }
}

/* First call: play the attack animation and sound, hit along the forward ray and
 * start the delay. Later calls: count the delay down, then switch actions. */
AnimDelayResult play_anim_delay_phase(BattleObject *obj) {
    AnimDelayResult result;

    if (obj->CurPhase == 0) {
        obj->CurPhase = PHASE_DELAY_WAITING;
        obj->CurAnim = ANIM_DELAY_ATTACK;

        u32 ray_value = hit_forward_ray(obj);
        call_PlaySoundEffect_result_battle_objectPlayAnimDelayPhaseHandler sound =
            call_PlaySoundEffect_battle_objectPlayAnimDelayPhaseHandler(SOUND_DELAY_ATTACK, ray_value);

        obj->Timer = DELAY_FRAMES_battle_objectPlayAnimDelayPhaseHandler;
        result.resultValue = DELAY_FRAMES_battle_objectPlayAnimDelayPhaseHandler;
        set_compare_for_carry_overflow(&result, sound.c, sound.v);
        return result;
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    result.cmpLeft = timer;
    result.cmpRight = 1;
    result.resultValue = remaining;

    if ((s32)remaining <= 0) {
        obj->CurAction = ACTION_AFTER_DELAY_battle_objectPlayAnimDelayPhaseHandler;
        obj->CurPhaseAndPhaseInitialized = 0;
        result.resultValue = 0;
    }
    return result;
}

/* battle_objectPlayAnimDelayPhaseHandler(battle object in R5) */
Next battle_objectPlayAnimDelayPhaseHandler(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    AnimDelayResult result = play_anim_delay_phase(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectVanishUpdate ── */
enum { VANISH_PHASE_COUNTDOWN = 4, VANISH_ANIM = 4, VANISH_FRAMES = 3 };

/* Vanish state of a battle object: on the first frame start the vanish animation,
 * then count the timer down; when it runs out, disable the object's collision
 * and switch it to the destroy state. */
void update_vanish(BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = VANISH_PHASE_COUNTDOWN;
        object->CurAnim = VANISH_ANIM;
        object->TimerAndTimer2 = VANISH_FRAMES;
        return;
    }

    if (object->Timer-- == 0) {
        object->CollisionDataPtr->Enabled = 0;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_objectVanishUpdate(r5 = battle object) */
Next battle_objectVanishUpdate(void) {
    update_vanish(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildObject15OnPanel_80BB7F6 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { CHILD_OBJECT_INDEX_battleObject_spawnChildObject15OnPanel_80BB7F6 = 0x15 };

/* Spawn type-1 battle object 0x15 as a child of `parent`, place it on the given panel
 * and hand it its damage value and collision data. Returns the new object, or 0 if
 * none could be spawned. */
BattleObject *spawn_child_object_15(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *parent,
                                    u32 damage, CollisionData *collision) {
    SpawnedBattleObject spawned =
        spawn_type1(CHILD_OBJECT_INDEX_battleObject_spawnChildObject15OnPanel_80BB7F6, panel_y, element, z, params);

    if (spawned.object != NULL) {
        /* the spawner gives the new object's address as a plain number */
        BattleObject *child = spawned.object;

        child->PanelX = panel_x;
        child->PanelY = panel_y;
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->CollisionDataPtr = collision;
        collision->Enabled = 1;
    }
    return spawned.object;
}

/* battleObject_spawnChildObject15OnPanel_80BB7F6(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = params, r5 = parent,
 * r6 = damage, r7 = collision data) -> r0 = new object or 0 */
Next battleObject_spawnChildObject15OnPanel_80BB7F6(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_child_object_15(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_sweepLinePanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_sweepLinePanels(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_sweepLinePanels(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

void spawn_type4_object_on_panel(u32 panelX, u32 panelY, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4,
                                 BattleObject *parent);

#define SWEEP_PANEL_COUNT 5

/* Walk up to five columns ahead of the object, spawning a sweep object on each panel until one is off
 * the field. The object's extra word at 0x64 picks the pattern: a (column step, row step) byte pair, with
 * both offsets growing with the distance.
 * The result holds the last row value computed (the panel row after a spawn, the row offset when the
 * sweep leaves the field), followed by the caller's value, handed back unchanged. */
SweepResult_battle_sweepLinePanels sweep_line_panels(BattleObject *object, u32 caller_value) {
    u32 last_row_value;
    s32 distance;

    for (distance = 1; distance <= SWEEP_PANEL_COUNT; distance++) {
        u32 forward = call_object_getFrontDirection_battle_sweepLinePanels(object) * distance;
        const Rec_byte_80BB860 *pattern = &byte_80BB860[object->ExtraWord64];
        u32 column_offset = pattern->unk_00 * forward;
        u32 row_offset = pattern->unk_01 * distance;
        u32 panel_x = object->PanelX + column_offset;
        u32 panel_y = object->PanelY + row_offset;

        if (call_object_isValidPanel_battle_sweepLinePanels(panel_x, panel_y) == 0) {
            last_row_value = row_offset;
            break;
        }

        spawn_type4_object_on_panel(panel_x, panel_y, row_offset, 1, object->Param1, object);
        last_row_value = panel_y;
    }

    return (SweepResult_battle_sweepLinePanels){last_row_value, caller_value};
}

/* battle_sweepLinePanels(r5 = battle object) */
Next battle_sweepLinePanels(void) {
    u32 object = R5;
    SweepResult_battle_sweepLinePanels result = sweep_line_panels(G(BattleObject, object), R4);
    R2 = result.r2;
    R4 = result.r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_selectNextSweepPhase ── */
#define SWEEP_ROW_LENGTH 5    /* bytes per panel row in byte_80BB88C */
#define SWEEP_LIST_END   0xFF /* marks the end of a row's phase list */

/* The battle object's ExtraVars, layout as this function uses it. */
typedef struct {
    u32 ListPosition; /* position in the panel row's phase list */
    u32 Phase;        /* selected sweep phase */
} SweepVars;

/* Advance the object to the next sweep phase in the list for its panel row,
 * wrapping back to the first entry when the list ends. */
void select_next_sweep_phase(BattleObject *obj) {
    u32 row = obj->PanelY - 1; /* PanelY is 1-based */
    const u8 *phase_list = &byte_80BB88C[row * SWEEP_ROW_LENGTH];
    SweepVars *vars = (SweepVars *)obj->ExtraVars;
    u32 step = vars->ListPosition + 1;
    u32 phase = phase_list[step];

    if (phase == SWEEP_LIST_END) {
        step = 0;
        phase = *phase_list;
    }

    vars->Phase = phase;
    vars->ListPosition = step;
}

/* battle_selectNextSweepPhase(battle object in R5) */
Next battle_selectNextSweepPhase(void) {
    select_next_sweep_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_isTimeStopMirrorActive ── */
#define TIME_STOP_MIRROR_HELD_BIT 1

/* Check whether the related object's AI data has the time-stop mirror held. */
TimeStopMirrorState check_time_stop_mirror(BattleObject *battle_object) {
    TimeStopMirrorState state;
    BattleObject *related_object = battle_object->RelatedObject1Ptr;
    AIData *ai_data = related_object->AIDataPtr;

    state.held = ai_data->TimeStopMirrorHeld;
    state.mask = TIME_STOP_MIRROR_HELD_BIT;
    state.active = (state.held & state.mask) != 0;
    return state;
}

Next battle_isTimeStopMirrorActive(void) {
    TimeStopMirrorState state = check_time_stop_mirror(G(BattleObject, R5));
    R0 = state.active;
    RETURN_TO_CALLER();
}

/* ── battle_hitForwardRay ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_hitForwardRay(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_hitForwardRay(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

Type195Regs spawn_type195_object(u32 panelX, u32 panelY, u32 element, u32 arg3, u32 arg4, BattleObject *parent,
                                 u32 damage);

#define RAY_MAX_DISTANCE      5
#define RAY_SPAWN_PARAM_FLAGS (0x3C << 8)

/* Spawn a type 0x195 object on each panel of a ray going forward from the object,
 * up to 5 steps, stopping at the first panel that is not valid.
 * ExtraVars+4 selects the ray's step pattern: a (columns ahead, rows down) pair.
 * Returns the row offset of the off-grid panel, or else the second word left by the last spawn. */
u32 hit_forward_ray(BattleObject *self) {
    u32 leftover;
    s32 distance = 1;

    do {
        u32 forward = call_object_getFrontDirection_battle_hitForwardRay(self) * distance;
        const Rec_byte_80BB908 *step = &byte_80BB908 + self->ExtraWord64;
        u32 columnOffset = step->unk_00 * forward;
        u32 rowOffset = step->unk_01 * distance;
        u32 panelX = self->PanelX + columnOffset;
        u32 panelY = self->PanelY + rowOffset;

        if (call_object_isValidPanel_battle_hitForwardRay(panelX, panelY) == 0) {
            leftover = rowOffset;
            break;
        }

        u32 element = self->Element;
        u32 params = self->ExtraWord64 | RAY_SPAWN_PARAM_FLAGS;
        u32 damage = self->DamageAndStaminaDamageCounterDisabler;
        leftover = spawn_type195_object(panelX, panelY, element, 0, params, self, damage).panel_y_or_header_flags;

        distance++;
    } while (distance <= RAY_MAX_DISTANCE);

    return leftover;
}

Next battle_hitForwardRay(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6;
    u32 leftover = hit_forward_ray(G(BattleObject, R5));
    R2 = leftover;
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    RETURN_TO_CALLER();
}
