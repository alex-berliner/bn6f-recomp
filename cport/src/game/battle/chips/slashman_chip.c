/*
 * battle/chips/slashman_chip.c
 * The SlashMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0xd_80B9F44 ── */
/* the handlers of off_80B9F5C (typed functions, called directly) */
void init_object_sprite_sub_80B9F68(BattleObject *object);
void dispatch_cur_action_battle_objDispatchCurAction(BattleObject *object, u32 soundParam, bool carry, bool overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of a battle object: run the handler for its current state (set up the sprite on its
 * panel, dispatch the current action, or free the object), then advance its sprite animation,
 * respecting timestop. */
static void update_battle_object_t1_0xd_80B9F44(BattleObject *object, u32 palette_record, u32 last_value, bool carry,
                                                bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_sub_80B9F68(object);
        break;
    case CUR_STATE_UPDATE:
        dispatch_cur_action_battle_objDispatchCurAction(object, 0, false, false);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: the table has only these three handlers */
        break;
    }

    advance_sprite_timestop((ObjectHeader *)object, (ObjectHeader *)object, object, palette_record, last_value, carry,
                            overflow);
}

/* t1_0xd_80B9F44(r5 = battle object) */
Next t1_0xd_80B9F44(void) {
    update_battle_object_t1_0xd_80B9F44(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteOnPanel_80B9F68 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80B9F68(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline u32 call_sprite_load_sub_80B9F68(u32 flags2, u32 category, u32 index, ObjectHeader *r5) {
    load_object_sprite_sprite_load(flags2, category, index, (ObjectHeader *)(r5));
    return (u32)(uintptr_t)((ObjectHeader *)(r5));
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_sub_80B9F68(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_sub_80B9F68(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80B9F68(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80B9F68(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80B9F68(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80B9F68(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

enum {
    OBJECT_SPRITE_LOAD_FLAGS = 0x80, /* load flags this object passes to sprite_load */
    OBJECT_SPRITE_CATEGORY = 8,      /* sprite category of this object */
    OBJECT_SPRITE_INDEX = 3          /* sprite index within that category */
};

/* Initialise the battle object's sprite on its panel and move it to the update state. */
void init_object_sprite_sub_80B9F68(BattleObject *object) {
    call_object_setCoordinatesFromPanels_sub_80B9F68(object);
    object->ZCoord = 0;

    /* load the object's sprite and its animation data */
    call_sprite_load_sub_80B9F68(OBJECT_SPRITE_LOAD_FLAGS, OBJECT_SPRITE_CATEGORY, OBJECT_SPRITE_INDEX,
                                 (ObjectHeader *)object);
    call_sprite_loadAnimationData_sub_80B9F68((ObjectHeader *)object);
    call_sprite_hasShadow_sub_80B9F68(((ObjectHeader *)object));

    /* start on animation 0 */
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    call_sprite_setAnimation_sub_80B9F68(0, ((ObjectHeader *)object));
    call_sprite_loadAnimationData_sub_80B9F68((ObjectHeader *)object);

    /* default palette, facing the same way as the object */
    call_sprite_setPalette_sub_80B9F68(0, ((ObjectHeader *)object));
    u32 flip = call_object_getFlip_sub_80B9F68(object);
    call_sprite_setFlip_sub_80B9F68(flip, (uintptr_t)object);

    u32 state = CUR_STATE_UPDATE;
    object->CurStateActionPhaseAndPhaseInitialized = state;
}

/* battleObject_initSpriteOnPanel_80B9F68(r5 = battle object) */
Next battleObject_initSpriteOnPanel_80B9F68(void) {
    init_object_sprite_sub_80B9F68(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objDispatchCurAction ── */
void update_panel_wait(BattleObject *obj, u32 sound_param);
void run_countdown_action(BattleObject *obj);
void find_panel_and_wait(BattleObject *obj);
void step_advance_column(BattleObject *obj);
DelayStepResult delay_action_step(BattleObject *battleObject, u32 incomingPhaseResult, bool carry, bool overflow);
MovePhaseResult move_to_panel_phase(BattleObject *obj);
void update_dim_step(BattleObject *obj, u32 sound_arg);
DespawnResult tick_despawn_timer(BattleObject *obj, u32 secondArg);

/* CurAction values: byte offsets into the handler table off_80B9FB8 */
enum {
    ACTION_PANEL_WAIT = 0x0,
    ACTION_COUNTDOWN = 0x4,
    ACTION_FIND_PANEL_AND_WAIT = 0x8,
    ACTION_ADVANCE_COLUMN = 0xC,
    ACTION_DELAY = 0x10,
    ACTION_MOVE_TO_PANEL = 0x14,
    ACTION_DIM_FRONT_PANEL = 0x18,
    ACTION_DESPAWN_TIMER = 0x1C
};

/* Run the battle object's current action. CurAction is a byte offset into the
 * table of handlers, a multiple of 4 (one u32 entry per action). The delay and
 * despawn steps also receive their own handler address, as the original leaves
 * it for them. */
void dispatch_cur_action_battle_objDispatchCurAction(BattleObject *object, u32 soundParam, bool carry, bool overflow) {
    u32 actionOffset = object->CurAction;
    u32 handlerAddress = off_80B9FB8[actionOffset / sizeof(u32)];

    switch (actionOffset) {
    case ACTION_PANEL_WAIT:
        update_panel_wait(object, soundParam);
        break;
    case ACTION_COUNTDOWN:
        run_countdown_action(object);
        break;
    case ACTION_FIND_PANEL_AND_WAIT:
        find_panel_and_wait(object);
        break;
    case ACTION_ADVANCE_COLUMN:
        step_advance_column(object);
        break;
    case ACTION_DELAY:
        delay_action_step(object, handlerAddress, carry, overflow);
        break;
    case ACTION_MOVE_TO_PANEL:
        move_to_panel_phase(object);
        break;
    case ACTION_DIM_FRONT_PANEL:
        update_dim_step(object, soundParam);
        break;
    case ACTION_DESPAWN_TIMER:
        tick_despawn_timer(object, handlerAddress);
        break;
    default:
        /* past the end of the table: out of domain */
        break;
    }
}

/* battle_objDispatchCurAction(battle object, sound parameter for the handlers) */
Next battle_objDispatchCurAction(void) {
    u32 object = R5;
    dispatch_cur_action_battle_objDispatchCurAction(G(BattleObject, R5), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_panelWaitThenPickAction_80B9FD8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_sub_80B9FD8;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_sub_80B9FD8 call_PlaySoundEffect_sub_80B9FD8(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_sub_80B9FD8){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_sub_80B9FD8(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Panel-parameter bits tested when the wait ends; both must be set for action 4. */
#define PANEL_CHECK_MASK 0x10010

enum {
    PANEL_WAIT_SOUND = 0x94 /* sound effect played when the wait starts */
};

/* Phase 0: start the animation and sound, and arm a 3-frame timer. Later: count the timer down, then
 * choose the next action from the panel under the object. */
void update_panel_wait(BattleObject *obj, u32 sound_param) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        call_PlaySoundEffect_sub_80B9FD8(PANEL_WAIT_SOUND, sound_param);
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->TimerAndTimer2 = BATTLE_OBJECT_TIMER_WAIT;

        return;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining > 0) {
        return;
    }

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 panel_bits = call_object_getPanelParameters_sub_80B9FD8(panel_x, panel_y) & PANEL_CHECK_MASK;

    if (panel_bits == PANEL_CHECK_MASK) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
    } else {
        obj->CurAction = CUR_ACTION_ATTACK_END;
    }
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_panelWaitThenPickAction_80B9FD8(r5 = battle object, r2 = passed on to PlaySoundEffect) */
Next battleObject_panelWaitThenPickAction_80B9FD8(void) {
    update_panel_wait(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── sub_80BA02C ── */
enum {
    PHASE_COUNTDOWN_sub_80BA02C = 4, /* CurPhase value once the countdown is running */
    COUNTDOWN_FRAMES_sub_80BA02C = 0xA,
    ACTION_AFTER_COUNTDOWN_sub_80BA02C = 8
};

/* Battle object action step: on the first frame, reset the animation and start
 * a 10-frame timer. After that, count the timer down and move on to action 8
 * when it runs out. */
void run_countdown_action(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = PHASE_COUNTDOWN_sub_80BA02C;
        obj->CurAnim = 0;
        obj->TimerAndTimer2 = COUNTDOWN_FRAMES_sub_80BA02C;
        return;
    }

    /* signed, so a timer that was already 0 also counts as run out */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer <= 0) {
        obj->CurAction = ACTION_AFTER_COUNTDOWN_sub_80BA02C;
        /* also clears PhaseInitialized, so the next action starts fresh */
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* sub_80BA02C(r5 = battle object) */
Next sub_80BA02C(void) {
    run_countdown_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObjectFindPanelAndWait ── */
u32 find_nearest_column(BattleObject *object);

/* Attack phase of a battle object: first look for the nearest column in front.
 * If one is found, remember it, switch animation and wait 10 frames before moving
 * on to the next action. If none is found, go to the action without a target right away. */
void find_panel_and_wait(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        u32 column = find_nearest_column(obj);

        if (column != 0) {
            obj->Param2 = column;
            obj->CurAnim = CUR_ANIM_PANEL_WAIT;
            obj->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;
        } else {
            obj->CurAction = CUR_ACTION_PLAY_ANIM_WAIT;
            obj->CurPhaseAndPhaseInitialized = 0;
        }
        return;
    }

    /* waiting: count the timer down */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining <= 0) {
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObjectFindPanelAndWait: battle object in R5 */
Next battleObjectFindPanelAndWait(void) {
    find_panel_and_wait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepAdvanceColumn ── */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_stepAdvanceColumn(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void spawn_on_matching_panels_in_column(BattleObject *object, u32 panelX);

enum {
    PHASE_COUNTING_DOWN = 4,
    FRAMES_PER_COLUMN = 15,
    ACTION_AFTER_LAST_COLUMN = 0x10,
    FIRST_COLUMN = 1,
    LAST_COLUMN = 6
};

/* Every 15 frames, spawn on the matching panels of the object's target column
 * (Param2), then move that column one step against its front direction. The
 * action ends once the column reaches the object's own panel column or leaves
 * the field. */
void step_advance_column(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = PHASE_COUNTING_DOWN;
        obj->Timer = 0;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return;
    }

    spawn_on_matching_panels_in_column(obj, obj->Param2);

    u32 direction = call_object_getFrontDirection_battle_stepAdvanceColumn(obj);
    s32 column = obj->Param2 - direction;
    obj->Param2 = column;

    /* keep going only while the column is on the field and not our own */
    if (column != obj->PanelX && column >= FIRST_COLUMN && column <= LAST_COLUMN) {
        obj->Timer = FRAMES_PER_COLUMN;
        return;
    }

    obj->CurAction = ACTION_AFTER_LAST_COLUMN;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_stepAdvanceColumn(r5 = battle object) */
Next battle_stepAdvanceColumn(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    step_advance_column(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_objectDelayActionStep ── */
enum {
    DELAY_PHASE_COUNTING = 4,
    DELAY_FRAMES_battle_objectDelayActionStep = 0x3C,
    ACTION_AFTER_DELAY_battle_objectDelayActionStep = 0x14
};

/* Bit patterns used as compare operands: the most negative and most positive s32, and all bits set. */
#define S32_MIN_BITS_battle_objectDelayActionStep 0x80000000u
#define S32_MAX_BITS_battle_objectDelayActionStep 0x7FFFFFFFu
#define U32_ALL_BITS_SET                          0xFFFFFFFFu

static void keep_carry_overflow_battle_objectDelayActionStep(DelayStepResult *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmpLhs = carry ? S32_MIN_BITS_battle_objectDelayActionStep : S32_MAX_BITS_battle_objectDelayActionStep;
        result->cmpRhs = carry ? 1u : U32_ALL_BITS_SET;
    } else {
        result->cmpLhs = 0;
        result->cmpRhs = carry ? 0u : 1u;
    }
}

/* Wait DELAY_FRAMES_battle_objectDelayActionStep frames, then move the object on to its next action.
 * The phase result is the incoming value unless the object starts its countdown. */
DelayStepResult delay_action_step(BattleObject *battleObject, u32 incomingPhaseResult, bool carry, bool overflow) {
    DelayStepResult result;
    u32 phase = battleObject->CurPhase;
    u32 timer;

    result.phaseResult = incomingPhaseResult;

    if (phase == 0) {
        /* first frame: start the countdown */
        result.phaseResult = DELAY_PHASE_COUNTING;
        battleObject->CurPhase = DELAY_PHASE_COUNTING;
        battleObject->TimerAndTimer2 = DELAY_FRAMES_battle_objectDelayActionStep;
        result.remainingFrames = DELAY_FRAMES_battle_objectDelayActionStep;
        result.nzValue = DELAY_FRAMES_battle_objectDelayActionStep;
        keep_carry_overflow_battle_objectDelayActionStep(&result, carry, overflow);
        return result;
    }

    timer = battleObject->Timer;
    battleObject->Timer = timer - 1;
    result.remainingFrames = timer - 1;
    result.cmpLhs = timer;
    result.cmpRhs = 1;

    if (timer <= 1) {
        /* countdown over: switch action and restart its phases */
        battleObject->CurAction = ACTION_AFTER_DELAY_battle_objectDelayActionStep;
        battleObject->CurPhaseAndPhaseInitialized = 0;
        result.remainingFrames = 0;
    }

    result.nzValue = result.remainingFrames;
    return result;
}

/* battle_objectDelayActionStep: the battle object passed in is the input;
 * the remaining frames and the phase result are the outputs. */
Next battle_objectDelayActionStep(void) {
    DelayStepResult result = delay_action_step(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_objMoveToPanelPhase ── */
FrontPanelSearch_battle_checkFrontPanelLine check_front_panel_line(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);

#define MOVE_PHASE_STARTED      4    /* any nonzero phase means the move is under way */
#define MOVE_DURATION           0x10 /* total frames of the move */
#define MOVE_WARP_TIME          0xD  /* frames left when the object switches panels */
#define MOVE_ANIM_LEAVE         4
#define MOVE_ANIM_ARRIVE        3
#define ACTION_AFTER_MOVE       0x18
#define ACTION_NO_PANEL_TO_MOVE 0x1C

/* Addends whose sum produces a wanted combination of carry and overflow. */
#define ADDEND_SIGN_BIT_battle_objMoveToPanelPhase     0x80000000 /* twice: carry and overflow */
#define ADDEND_ALL_ONES_battle_objMoveToPanelPhase     0xFFFFFFFF /* plus one: carry only */
#define ADDEND_MAX_POSITIVE_battle_objMoveToPanelPhase 0x7FFFFFFF /* plus one: overflow only */

/* Pack the move step's value with the carry and overflow flags it ends with. */
static MovePhaseResult move_phase_result(u32 value, bool carry, bool overflow) {
    u32 first = 0;
    u32 second = 0;

    if (carry && overflow) {
        first = ADDEND_SIGN_BIT_battle_objMoveToPanelPhase;
        second = ADDEND_SIGN_BIT_battle_objMoveToPanelPhase;
    } else if (carry) {
        first = ADDEND_ALL_ONES_battle_objMoveToPanelPhase;
        second = 1;
    } else if (overflow) {
        first = ADDEND_MAX_POSITIVE_battle_objMoveToPanelPhase;
        second = 1;
    }

    MovePhaseResult result = {value, first, second};
    return result;
}

/* Switch to another action, restarting its phase counter. */
static void set_action(BattleObject *obj, u32 action) {
    obj->CurAction = action;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* First frame: pick the destination panel and start the leaving animation.
 * With no panel available, the object changes action instead. */
static MovePhaseResult start_panel_move(BattleObject *obj) {
    obj->CurPhase = MOVE_PHASE_STARTED;

    FrontPanelSearch_battle_checkFrontPanelLine destination = check_front_panel_line(obj);
    if (destination.column == 0) {
        set_action(obj, ACTION_NO_PANEL_TO_MOVE);
        return move_phase_result(0, false, false);
    }

    obj->FuturePanelX = destination.column;
    obj->FuturePanelY = destination.row;
    obj->CurAnim = MOVE_ANIM_LEAVE;
    obj->Timer = MOVE_DURATION;
    return move_phase_result(MOVE_DURATION, false, false);
}

/* Later frames: count down, warp to the destination partway through,
 * and change action when the timer runs out. */
static MovePhaseResult continue_panel_move(BattleObject *obj) {
    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;

    if (timeLeft == MOVE_WARP_TIME) {
        u32 panelX = obj->FuturePanelX;
        u32 panelY = obj->FuturePanelY;
        obj->PanelX = panelX;
        obj->PanelY = panelY;

        set_coordinates_from_panels(obj);
        obj->CurAnim = MOVE_ANIM_ARRIVE;
        return move_phase_result(MOVE_ANIM_ARRIVE, false, false);
    }

    if (timeLeft > 0) {
        return move_phase_result(timeLeft, true, false);
    }

    set_action(obj, ACTION_AFTER_MOVE);
    return move_phase_result(0, true, false);
}

/* One frame of an object's move to another panel. */
MovePhaseResult move_to_panel_phase(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        return start_panel_move(obj);
    }
    return continue_panel_move(obj);
}

Next battle_objMoveToPanelPhase(void) {
    u32 object = R5, saved_r7 = R7;
    MovePhaseResult result = move_to_panel_phase(G(BattleObject, R5));
    R5 = object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dimFrontPanelForTimer_80BA152 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void spawn_front_dim_region_and_flip_effect(BattleObject *obj, BattleObject *object_addr);

enum {
    PHASE_DIMMING = 4,
    ANIM_DIMMING = 0x10,
    SOUND_DIM_START = 0x59 + 0xFF,
    DIM_DURATION = 30, /* frames */
    ACTION_AFTER_DIM = 0x1C,
};

/* First frame: start the dimming animation, sound and effect, and arm the timer.
 * Later frames: count the timer down, then move on to the next action. */
void update_dim_step(BattleObject *obj, u32 sound_arg) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = PHASE_DIMMING;
        obj->CurAnim = ANIM_DIMMING;
        play_sound_effect(SOUND_DIM_START, sound_arg);
        spawn_front_dim_region_and_flip_effect(obj, obj);
        obj->Timer = DIM_DURATION;
        return;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining <= 0) {
        obj->CurAction = ACTION_AFTER_DIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObject_dimFrontPanelForTimer_80BA152(object, sound argument passed on to PlaySoundEffect) */
Next battleObject_dimFrontPanelForTimer_80BA152(void) {
    u32 kept_r5 = R5;
    u32 preserved_a = R4, preserved_b = R6, preserved_c = R7;
    update_dim_step(G(BattleObject, R5), R2);
    R4 = preserved_a;
    R6 = preserved_b;
    R7 = preserved_c;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── battle_objectDespawnTimerHandler ── */

/* Despawn state of a battle object. The first call starts the despawn animation
 * and a short timer. Later calls count the timer down, and when it runs out they
 * disable the object's collision and move it to the destroy state. */
DespawnResult tick_despawn_timer(BattleObject *obj, u32 secondArg) {
    DespawnResult result;
    result.auxValue = secondArg;
    result.countedDown = false;
    result.timerBefore = 0;

    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_DESPAWN;
        obj->TimerAndTimer2 = BATTLE_OBJECT_TIMER_WAIT; /* also clears Timer2 */
        result.timerAfter = BATTLE_OBJECT_TIMER_WAIT;
        result.auxValue = CUR_ANIM_DESPAWN;
        return result;
    }

    u32 timer = obj->Timer;
    result.countedDown = true;
    result.timerBefore = timer;
    result.timerAfter = timer - 1;
    obj->Timer = result.timerAfter;

    if ((s32)result.timerAfter < 0) {
        CollisionData *collision = obj->CollisionDataPtr;
        collision->Enabled = 0;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        result.timerAfter = CUR_STATE_DESTROY;
        result.auxValue = (uintptr_t)collision;
    }
    return result;
}

/* battle_objectDespawnTimerHandler(r5 = battle object) */
Next battle_objectDespawnTimerHandler(void) {
    tick_despawn_timer(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildOnPanel_80BA1B0 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { CHILD_OBJECT_INDEX_battleObject_spawnChildOnPanel_80BA1B0 = 0xD };

/* Spawn a type-1 battle object (index 0xD) as a child of `parent`.
 * The child takes the given panel and element, the parent's alliance/facing, and
 * the damage word and collision data this function was entered with.
 * The collision data is then enabled. Returns the child, or 0 if none could be spawned. */
BattleObject *spawn_child_object_sub_80BA1B0(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                             BattleObject *parent, u32 damage, CollisionData *collision) {
    SpawnedBattleObject spawned =
        spawn_type1(CHILD_OBJECT_INDEX_battleObject_spawnChildOnPanel_80BA1B0, panelY, element, z, params);

    if (spawned.object != NULL) {
        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->CollisionDataPtr = collision;
        collision->Enabled = 1;
    }
    return spawned.object;
}

/* battleObject_spawnChildOnPanel_80BA1B0(r0 = panelX, r1 = panelY, r2 = element, r3 = z, r4 = params,
 * r5 = parent, r6 = damage word, r7 = collision data) -> r0 = child object, or 0 */
Next battleObject_spawnChildOnPanel_80BA1B0(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_child_object_sub_80BA1B0(R0, R1, R2, R3, R4, G(BattleObject, R5), R6,
                                                        G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_findNearestColumnInFront ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);

enum { FIRST_FIELD_COLUMN = 1, LAST_FIELD_COLUMN = 6, FIELD_COLUMN_ROWS = 3 };

/* Scan columns one at a time, starting at the far edge of the field and moving
 * against the object's front direction, until reaching a column that has a panel
 * passing the alliance's filter. The object's own column ends the search.
 * Returns the column, or 0 if there is none. */
u32 find_nearest_column(BattleObject *object) {
    s32 step = -front_direction_of(object).facing_multiplier;
    s32 column = object->Alliance != 0 ? FIRST_FIELD_COLUMN : LAST_FIELD_COLUMN;

    while (column != object->PanelX) {
        u8 panels[FIELD_COLUMN_ROWS];
        const PanelParamArgs *filter = &nearest_column_filters[object->Alliance];

        if (scan_panel_column(column, panels, filter->first, filter->second).count != 0) {
            return column;
        }
        column += step;
        if (column < FIRST_FIELD_COLUMN || column > LAST_FIELD_COLUMN) {
            break;
        }
    }
    return 0;
}

/* battle_findNearestColumnInFront(r5 = battle object) -> r0 = column or 0 */
Next battle_findNearestColumnInFront(void) {
    R0 = find_nearest_column(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnOnMatchingPanels_80BA238 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_sub_80BA238(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

struct sub_80D0996_result spawn_linked_object_62(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                                 BattleObject *owner, u32 damage);
/* generated wrapper: battleObject_spawnType3Object62_80D0996 calls its typed function spawn_linked_object_62 directly (C values, no guest registers) */
static inline void call_sub_80D0996(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                    BattleObject *owner, u32 damage) {
    spawn_linked_object_62(panelX, panelY, element, spawnArg3, spawnArg4, owner, damage);
}

enum { FIRST_PANEL_ROW = 1, LAST_PANEL_ROW = 3 };

/* Check every row of one panel column. On each panel that passes the owner's
 * alliance-specific panel check, spawn the linked type 3 object there. */
void spawn_on_matching_panels_in_column(BattleObject *object, u32 panelX) {
    s32 panelY;

    for (panelY = FIRST_PANEL_ROW; panelY <= LAST_PANEL_ROW; panelY++) {
        /* Per-alliance pair of panel flag words (required, forbidden) */
        const Rec_byte_80BA284 *filter = &byte_80BA284[object->Alliance];
        u32 requiredFlags = filter->unk_00;
        u32 forbiddenFlags = filter->unk_04;

        if (call_object_checkPanelParameters_sub_80BA238(panelX, panelY, requiredFlags, forbiddenFlags) != 0) {
            u32 param = object->Param1;
            /* The damage modifier bits are passed along */
            u32 damageFlags =
                object->Damage & (DAMAGE_ERASECROSS_SKULL_HIT | DAMAGE_UNINSTALL | DAMAGE_PARALYZE | DAMAGE_DOUBLE);
            BattleObject *relatedObject = object->RelatedObject1Ptr;

            call_sub_80D0996(panelX, panelY, 0, damageFlags, 1, relatedObject, param | damageFlags);
        }
    }
}

/* battleObject_spawnOnMatchingPanels_80BA238(r0 = panel X, r5 = battle object); r4, r5 and r6 are preserved */
Next battleObject_spawnOnMatchingPanels_80BA238(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    spawn_on_matching_panels_in_column(G(BattleObject, R5), R0);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_checkFrontPanelLine ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelOnGrid panel_on_grid(u32 column, u32 row);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 wanted_set, u32 wanted_clear);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

enum {
    FRONT_LINE_MAX_DISTANCE = 6, /* columns 1..5 ahead are searched */
    FIELD_CHECK_ROW = 1,         /* row used to test whether a column is on the field (rows are 1-based) */
    PANEL_LIST_BYTES = 0x18,     /* room for the encoded IDs of a column's panels */
    PANEL_ID_COLUMN_MASK = 7,    /* encoded panel ID: column in the low bits */
    PANEL_ID_ROW_SHIFT = 4       /* encoded panel ID: row in the high nibble */
};

/* Facing step of the object: +1 or -1, from its alliance side and DirectionFlip flag. */
static u32 object_facing_step(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Column the given number of steps in front of the object. */
static u32 column_in_front(BattleObject *obj, u32 distance) {
    return object_facing_step(obj) * distance + obj->PanelX;
}

/* Whether the column is on the battle field. */
static bool column_is_on_field(u32 column) {
    return panel_on_grid(column, FIELD_CHECK_ROW).valid != 0;
}

/* Panel filter word for the object's alliance (one word per alliance in the table). */
static u32 alliance_panel_filter(BattleObject *obj) {
    return off_80BA308[obj->Alliance];
}

/* Column of an encoded panel ID. */
static u32 packed_panel_column(u32 packed) {
    return packed & PANEL_ID_COLUMN_MASK;
}

/* Row of an encoded panel ID. */
static u32 packed_panel_row(u32 packed) {
    return packed >> PANEL_ID_ROW_SHIFT;
}

/* Column one step back from the panel's column, against the object's facing direction. */
static u32 column_behind_panel(BattleObject *obj, u32 packed) {
    u32 back_step = 0 - object_facing_step(obj);
    return packed_panel_column(packed) + back_step;
}

/* Whether the panel at column/row has all required flags set and none of the forbidden ones. */
static bool panel_matches_requirements(u32 column, u32 row) {
    return check_panel_flags(column, row, dword_80BA314, dword_80BA318).result != 0;
}

/* Search the columns in front of the object for the first one holding a panel that matches
 * the alliance's filter, then step back one column from it.
 * The result is that column if its panel passes the second check or is the object's own panel,
 * else 0. */
FrontPanelSearch_battle_checkFrontPanelLine check_front_panel_line(BattleObject *obj) {
    FrontPanelSearch_battle_checkFrontPanelLine search = {0, 0};
    u8 panel_list[PANEL_LIST_BYTES];
    u32 distance;

    for (distance = 1; distance < FRONT_LINE_MAX_DISTANCE; distance++) {
        u32 column = column_in_front(obj, distance);
        PanelColumnScan scan;

        /* off the field: give up */
        if (!column_is_on_field(column)) {
            search.row = FIELD_CHECK_ROW;
            break;
        }

        scan = scan_panel_column(column, panel_list, alliance_panel_filter(obj), 0);
        search.row = scan.last_row_value;

        if (scan.count != 0) {
            /* first listed panel */
            u32 packed = panel_list[0];
            u32 row = packed_panel_row(packed);
            u32 prev_column = column_behind_panel(obj, packed);

            search.row = row;
            if (panel_matches_requirements(prev_column, row)) {
                search.column = prev_column;
            } else {
                /* otherwise only the object's own panel is accepted */
                u32 own_x = obj->PanelX;
                u32 own_y = obj->PanelY;

                if (prev_column == own_x && row == own_y) {
                    search.column = prev_column;
                }
            }
            break;
        }
    }

    return search;
}

/* battle_checkFrontPanelLine(r5 = battle object) -> r0 = panel column or 0, r1 = panel row examined last */
Next battle_checkFrontPanelLine(void) {
    u32 object = R5;
    u32 saved_r7 = R7;
    FrontPanelSearch_battle_checkFrontPanelLine search = check_front_panel_line(G(BattleObject, R5));
    R0 = search.column;
    R1 = search.row;
    R5 = object;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnFrontDimRegionAndFlipEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_spawnFrontDimRegionAndFlipEffect(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_spawnFrontDimRegionAndFlipEffect(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 screen_x;
    u32 screen_y;
} call_object_getCoordinatesForPanels_result_battle_spawnFrontDimRegionAndFlipEffect;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_spawnFrontDimRegionAndFlipEffect
call_object_getCoordinatesForPanels_battle_spawnFrontDimRegionAndFlipEffect(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_spawnFrontDimRegionAndFlipEffect){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

#define DIM_REGION_PARAMS  0x0700FF04 /* parameter word of the dimming collision region */
#define DIM_REGION_FLAGS   3          /* flags of the dimming collision region */
#define FLIP_EFFECT_ID     0x39       /* effect type, in the low byte of the effect params */
#define FLIP_EFFECT_HEIGHT 0x100000   /* Z position of the effect (16.0 in 16.16 fixed point) */

/* Place a dimming collision region on the panel in front of the object, then
 * spawn an effect over that panel, flipped to match the object.
 * object_addr is the same object as obj. */
void spawn_front_dim_region_and_flip_effect(BattleObject *obj, BattleObject *object_addr) {
    u32 front_x = call_object_getFrontDirection_battle_spawnFrontDimRegionAndFlipEffect(object_addr) + obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 element = obj->Element;
    u32 damage_counter_disabler = obj->DamageAndStaminaDamageCounterDisabler;

    spawn_dimming_region(front_x, panel_y, element, 0, DIM_REGION_PARAMS, object_addr, damage_counter_disabler,
                         DIM_REGION_FLAGS);

    /* The effect's params carry the object's flip in the second byte. */
    u32 effect_params =
        (call_object_getFlip_battle_spawnFrontDimRegionAndFlipEffect(object_addr) << 8) + FLIP_EFFECT_ID;

    /* The front panel is looked up again for the effect's world position. */
    front_x = call_object_getFrontDirection_battle_spawnFrontDimRegionAndFlipEffect(object_addr) + obj->PanelX;
    panel_y = obj->PanelY;
    call_object_getCoordinatesForPanels_result_battle_spawnFrontDimRegionAndFlipEffect pos =
        call_object_getCoordinatesForPanels_battle_spawnFrontDimRegionAndFlipEffect(front_x, panel_y);

    spawn_effect_object_0(pos.screen_x, pos.screen_y, FLIP_EFFECT_HEIGHT, effect_params);
}

/* battle_spawnFrontDimRegionAndFlipEffect: the battle object's address arrives in its input register.
 * The saved registers and the object register are kept across the spawns. */
Next battle_spawnFrontDimRegionAndFlipEffect(void) {
    u32 preserved_a = R4, object = R5, preserved_b = R6, preserved_c = R7;
    spawn_front_dim_region_and_flip_effect(G(BattleObject, R5), G(BattleObject, R5));
    R4 = preserved_a;
    R5 = object;
    R6 = preserved_b;
    R7 = preserved_c;
    RETURN_TO_CALLER();
}
