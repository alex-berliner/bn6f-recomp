/*
 * battle/chips/circusman_chip.c
 * The CircusMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0xe_80BA364 ── */
/* the handlers of off_80BA37C (typed functions, called directly) */
void init_sprite_effect_object(BattleObject *object);
void dispatch_cur_action_battle_dispatchCurActionHandler(BattleObject *battleObject, BattleObject *objectAddr,
                                                         u32 soundParam, bool carry, bool overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of a battle sprite effect object: run its current state
 * (init, action or free), then update its sprite, respecting timestop.
 * objectAddress is the same object as obj, as a guest address for the action handler. */
static void update_sprite_effect_object(BattleObject *obj, BattleObject *objectAddress, u32 soundParam, bool carry,
                                        bool overflow) {
    /* CurState is a byte offset into the table of handlers. */
    u32 stateOffset = obj->CurState;

    switch (stateOffset) {
    case CUR_STATE_INITIALIZE:
        init_sprite_effect_object(obj);
        break;
    case CUR_STATE_UPDATE:
        dispatch_cur_action_battle_dispatchCurActionHandler(obj, objectAddress, soundParam, carry, overflow);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default: /* out of domain: the table has only these three entries */
        break;
    }
    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj);
}

/* t1_0xe_80BA364(r5 = battle object, r2 = sound parameter for the action handler) */
Next t1_0xe_80BA364(void) {
    u32 object = R5;
    update_sprite_effect_object(G(BattleObject, R5), G(BattleObject, R5), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initSpriteEffectObject ── */
u32 sprite_decompress_temp(u32 category, u32 index);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);

enum {
    EFFECT_SPRITE_CATEGORY_battle_initSpriteEffectObject = 8,
    EFFECT_SPRITE_INDEX_battle_initSpriteEffectObject = 0xE,
    EFFECT_SPRITE_LOAD_FLAGS_battle_initSpriteEffectObject = 0x80,
    EFFECT_START_ANIMATION = 0,
    EFFECT_PALETTE = 0,
    EFFECT_SPAWN_HELPER_GROUP = 2,
    EFFECT_SPAWN_HELPER_KIND = 0xE
};

/* Set up a newly spawned sprite effect object: place it on its panel at ground height, load its sprite
 * and first animation, apply palette and facing, then advance it to the update state. */
void init_sprite_effect_object(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    set_coordinates_from_panels(object);
    object->Z16 = 0;

    /* The last three arguments only come back as results, which are not used here */
    sprite_decompress_temp(EFFECT_SPRITE_CATEGORY_battle_initSpriteEffectObject,
                           EFFECT_SPRITE_INDEX_battle_initSpriteEffectObject);
    load_object_sprite_sprite_load(EFFECT_SPRITE_LOAD_FLAGS_battle_initSpriteEffectObject,
                                   EFFECT_SPRITE_CATEGORY_battle_initSpriteEffectObject,
                                   EFFECT_SPRITE_INDEX_battle_initSpriteEffectObject, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    object->CurAnim = EFFECT_START_ANIMATION;
    object->CurAnimCopy = EFFECT_START_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, EFFECT_START_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_palette(EFFECT_PALETTE, header);

    /* Face the same way as the object */
    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    dispatch_spawn_helper(EFFECT_SPAWN_HELPER_GROUP, EFFECT_SPAWN_HELPER_KIND, 1, object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initSpriteEffectObject(r5 = battle object) */
Next battle_initSpriteEffectObject(void) {
    u32 object = R5;
    init_sprite_effect_object(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchCurActionHandler ── */
void check_panel_action(BattleObject *object, u32 sound_param);
u32 wait_30_frames_then_start_action8(BattleObject *obj, bool carry, bool overflow);
WaitTimerResult_battle_phaseWaitTimerHandler wait_timer_phase(BattleObject *object, bool carry, bool overflow);
void leap_forward_phase(BattleObject *obj);
PhaseTimerFlags phase_timer_countdown(BattleObject *object, BattleObject *object_addr, u32 sound_arg,
                                      u32 *handler_result, u32 *shift_result);
u32 tick_panel_element_spawn(BattleObject *obj, BattleObject *obj_addr, u32 *durationBefore);
WaitAnimResult step_wait_anim_then_advance(BattleObject *obj, u32 caller_arg, bool carry, bool overflow);
void delay_then_next_action_80BA5D2(BattleObject *obj);
ExitRiseResult update_exit_rise(BattleObject *object, u32 r1, bool carry, bool overflow);
void run_death_anim_state(BattleObject *object);

/* Byte offsets into the action handler table, as CurAction holds them. */
enum {
    ACTION_CHECK_PANEL = 0x0,
    ACTION_WAIT_THEN_ACTION8 = 0x4,
    ACTION_WAIT_TIMER_battle_dispatchCurActionHandler = 0x8,
    ACTION_LEAP_FORWARD = 0xC,
    ACTION_TIMER_COUNTDOWN = 0x10,
    ACTION_SPAWN_PANEL_ELEMENTS = 0x14,
    ACTION_WAIT_ANIM = 0x18,
    ACTION_DELAY_THEN_NEXT = 0x1C,
    ACTION_RISE_AND_DESTROY = 0x20,
    ACTION_DEATH_ANIM = 0x24
};

/* Run the handler for the battle object's current action.
 * CurAction is already a byte offset into the handler table (a multiple of 4).
 * Some handlers also take the sound argument, the carry and overflow state or
 * the handler's own table address that are live when it is dispatched. */
void dispatch_cur_action_battle_dispatchCurActionHandler(BattleObject *battleObject, BattleObject *objectAddr,
                                                         u32 soundParam, bool carry, bool overflow) {
    u32 actionOffset = battleObject->CurAction;
    u32 handler = off_80BA3EC[actionOffset / sizeof(*off_80BA3EC)];

    switch (actionOffset) {
    case ACTION_CHECK_PANEL:
        check_panel_action(battleObject, soundParam);
        break;
    case ACTION_WAIT_THEN_ACTION8:
        wait_30_frames_then_start_action8(battleObject, carry, overflow);
        break;
    case ACTION_WAIT_TIMER_battle_dispatchCurActionHandler:
        wait_timer_phase(battleObject, carry, overflow);
        break;
    case ACTION_LEAP_FORWARD:
        leap_forward_phase(battleObject);
        break;
    case ACTION_TIMER_COUNTDOWN: {
        u32 handlerResult = actionOffset;
        u32 shiftResult = handler;

        phase_timer_countdown(battleObject, battleObject, soundParam, &handlerResult, &shiftResult);
        break;
    }
    case ACTION_SPAWN_PANEL_ELEMENTS: {
        u32 durationBefore;

        tick_panel_element_spawn(battleObject, objectAddr, &durationBefore);
        break;
    }
    case ACTION_WAIT_ANIM:
        step_wait_anim_then_advance(battleObject, handler, carry, overflow);
        break;
    case ACTION_DELAY_THEN_NEXT:
        delay_then_next_action_80BA5D2(battleObject);
        break;
    case ACTION_RISE_AND_DESTROY:
        update_exit_rise(battleObject, handler, carry, overflow);
        break;
    case ACTION_DEATH_ANIM:
        run_death_anim_state(battleObject);
        break;
    default:
        break; /* past the end of the table: not a valid action */
    }
}

/* battle_dispatchCurActionHandler(r5 = battle object) */
Next battle_dispatchCurActionHandler(void) {
    dispatch_cur_action_battle_dispatchCurActionHandler(G(BattleObject, R5), G(BattleObject, R5), R2, CARRY_FLAG(),
                                                        OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_checkPanelAction;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_checkPanelAction call_PlaySoundEffect_battle_checkPanelAction(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_checkPanelAction){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_checkPanelAction(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

enum {
    SOUND_PANEL_ACTION = 0x94,
    PANEL_ACTION_ANIM = 0x13,
    PANEL_ACTION_DELAY = 10,        /* frames before the panel is checked */
    PANEL_ACTION_PHASE = 4,         /* phase while the delay runs */
    PANEL_FLAGS_REQUIRED = 0x10010, /* panel status bits that must all be set */
    ACTION_PANEL_OK = 0x04,
    ACTION_PANEL_BAD = 0x24
};

/* First frame: start the animation, play the sound and arm a short timer.
 * Once the timer runs out, choose the next action from the flags of the panel
 * the object is on. */
void check_panel_action(BattleObject *object, u32 sound_param) {
    if (object->CurPhase == 0) {
        object->CurPhase = PANEL_ACTION_PHASE;
        object->CurAnim = PANEL_ACTION_ANIM;
        call_PlaySoundEffect_battle_checkPanelAction(SOUND_PANEL_ACTION, sound_param);
        object->Flags |= OBJECT_FLAG_VISIBLE;
        object->TimerAndTimer2 = PANEL_ACTION_DELAY;
        return;
    }

    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    u32 panel_flags = call_object_getPanelParameters_battle_checkPanelAction(object->PanelX, object->PanelY);

    if ((panel_flags & PANEL_FLAGS_REQUIRED) == PANEL_FLAGS_REQUIRED) {
        object->CurAction = ACTION_PANEL_OK;
    } else {
        object->CurAction = ACTION_PANEL_BAD;
    }
    object->CurPhaseAndPhaseInitialized = 0;
}

/* battle_checkPanelAction(r5 = battle object, r2 = passed on to the sound call) */
Next battle_checkPanelAction(void) {
    check_panel_action(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_wait30FramesThenStartAction8 ── */
#define WAIT_FRAMES_battle_wait30FramesThenStartAction8       0x1E
#define PHASE_WAITING_battle_wait30FramesThenStartAction8     4
#define ACTION_AFTER_WAIT_battle_wait30FramesThenStartAction8 8
#define S32_MAX_VALUE_battle_wait30FramesThenStartAction8     0x7FFFFFFF
#define U32_SIGN_BIT_battle_wait30FramesThenStartAction8      0x80000000

/* First call: stand in animation 0 and start a 30-frame timer.
 * Later calls: count the timer down, then switch the object to action 8. */
u32 wait_30_frames_then_start_action8(BattleObject *obj, bool carry, bool overflow) {
    /* compare operands that reproduce a given C/V pair, indexed by [carry][overflow] */
    static const u32 keepLeft[2][2] = {{0, S32_MAX_VALUE_battle_wait30FramesThenStartAction8},
                                       {0, U32_SIGN_BIT_battle_wait30FramesThenStartAction8}};
    static const u32 keepRight[2][2] = {{1, 0xFFFFFFFF}, {0, 1}};
    u32 result;

    if (obj->CurPhase == 0) {
        obj->CurPhase = PHASE_WAITING_battle_wait30FramesThenStartAction8;
        obj->CurAnim = 0;
        obj->TimerAndTimer2 = WAIT_FRAMES_battle_wait30FramesThenStartAction8;

        result = WAIT_FRAMES_battle_wait30FramesThenStartAction8;
    } else {
        u32 timer = obj->Timer;
        u32 remaining = timer - 1;

        obj->Timer = remaining;
        result = remaining;

        if ((s32)remaining <= 0) {
            obj->CurAction = ACTION_AFTER_WAIT_battle_wait30FramesThenStartAction8;
            obj->CurPhaseAndPhaseInitialized = 0;
            result = 0;
        }
    }
    return result;
}

Next battle_wait30FramesThenStartAction8(void) {
    u32 result = wait_30_frames_then_start_action8(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_phaseWaitTimerHandler ── */
enum {
    WAIT_PHASE_COUNTING_battle_phaseWaitTimerHandler = 4,
    WAIT_ANIM = 0xD,
    WAIT_FRAMES_battle_phaseWaitTimerHandler = 0x13,
    ACTION_AFTER_WAIT_battle_phaseWaitTimerHandler = 0xC,
};

static const u32 ADD_OPERAND_SIGN_BIT_battle_phaseWaitTimerHandler = 0x80000000u; /* carry and overflow */
static const u32 ADD_OPERAND_ALL_ONES_battle_phaseWaitTimerHandler = 0xFFFFFFFFu; /* carry only: wraps to 0 */
static const u32 ADD_OPERAND_MAX_POSITIVE = 0x7FFFFFFFu; /* overflow only: largest positive plus 1 */

static void encode_carry_overflow_battle_phaseWaitTimerHandler(WaitTimerResult_battle_phaseWaitTimerHandler *result,
                                                               bool carry, bool overflow) {
    if (carry && overflow) {
        result->flagLhs = ADD_OPERAND_SIGN_BIT_battle_phaseWaitTimerHandler;
        result->flagRhs = ADD_OPERAND_SIGN_BIT_battle_phaseWaitTimerHandler;
    } else if (carry) {
        result->flagLhs = ADD_OPERAND_ALL_ONES_battle_phaseWaitTimerHandler;
        result->flagRhs = 1;
    } else if (overflow) {
        result->flagLhs = ADD_OPERAND_MAX_POSITIVE;
        result->flagRhs = 1;
    } else {
        result->flagLhs = 0;
        result->flagRhs = 0;
    }
}

/* Battle phase that holds an animation for a few frames, then moves the object to its next action.
 * The first call only starts the wait, and leaves carry and overflow as they were. */
WaitTimerResult_battle_phaseWaitTimerHandler wait_timer_phase(BattleObject *object, bool carry, bool overflow) {
    WaitTimerResult_battle_phaseWaitTimerHandler result;

    if (object->CurPhase == 0) {
        object->CurPhase = WAIT_PHASE_COUNTING_battle_phaseWaitTimerHandler;
        object->CurAnim = WAIT_ANIM;
        object->Timer = WAIT_FRAMES_battle_phaseWaitTimerHandler;
        result.framesLeft = WAIT_FRAMES_battle_phaseWaitTimerHandler;
    } else {
        u32 timer = object->Timer;
        u32 remaining = timer - 1;

        object->Timer = remaining;
        /* carry and overflow come from the countdown subtraction */
        carry = timer >= 1;
        overflow = false;

        if ((s32)remaining > 0) {
            result.framesLeft = remaining;
        } else {
            object->CurAction = ACTION_AFTER_WAIT_battle_phaseWaitTimerHandler;
            object->CurPhaseAndPhaseInitialized = 0;
            result.framesLeft = 0;
        }
    }

    encode_carry_overflow_battle_phaseWaitTimerHandler(&result, carry, overflow);
    return result;
}

Next battle_phaseWaitTimerHandler(void) {
    WaitTimerResult_battle_phaseWaitTimerHandler result =
        wait_timer_phase(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_leapForwardPhaseHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_leapForwardPhaseHandler(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void set_coordinates_from_panels(BattleObject *battleObject);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);

#define LEAP_TILES                     3    /* panels covered by the leap, in the facing direction */
#define LEAP_HEIGHT                    0x1E /* starting height above the floor */
#define LEAP_FALL_SPEED                6    /* height lost per frame */
#define LEAP_ANIM                      0xE
#define LEAP_FRAMES                    5
#define ACTION_LANDED_ON_FLAGGED_PANEL 0x10
#define ACTION_LANDED_ELSEWHERE        0x1C

/* Battle object leaps three panels forward. The first frame moves it to the target
 * panel and raises it; later frames lower it until the timer runs out, then the
 * next action depends on the panel it landed on. */
void leap_forward_phase(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

        u32 direction = call_object_getFrontDirection_battle_leapForwardPhaseHandler(obj);
        obj->PanelX = direction * LEAP_TILES + obj->PanelX;

        set_coordinates_from_panels(obj);
        obj->Z16 = LEAP_HEIGHT;
        obj->CurAnim = LEAP_ANIM;
        obj->TimerAndTimer2 = LEAP_FRAMES;
        return;
    }

    /* Fall towards the floor. */
    obj->Z16 -= LEAP_FALL_SPEED;

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    /* Landed: test the panel's flags against the mask for this object's side. */
    u32 panel_flags = find_panel_parameters(obj->PanelX, obj->PanelY).flags;
    u32 side_mask = off_80BA520[obj->Alliance];

    if (panel_flags & side_mask) {
        obj->CurAction = ACTION_LANDED_ON_FLAGGED_PANEL;
    } else {
        obj->CurAction = ACTION_LANDED_ELSEWHERE;
    }
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_leapForwardPhaseHandler(r5 = battle object) */
Next battle_leapForwardPhaseHandler(void) {
    leap_forward_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseTimerCountdownHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* battle_shiftY16Z16ByOne: shifts the object's Y16/Z16 position by one step. */
u32 shift_y16_z16_by_one(BattleObject *object);
/* generated wrapper: battle_shiftY16Z16ByOne calls its typed function shift_y16_z16_by_one directly (C values, no guest registers) */
static inline u32 call_battle_shiftY16Z16ByOne(BattleObject *object) {
    return shift_y16_z16_by_one(object);
}

/* generated wrapper of the game function PlaySoundEffect (tools/abi/gen.py).
 * It has no typed C interface yet: the registers it leaves behind are not
 * modelled, so only the flags are read. */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool z;
    bool n;
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_phaseTimerCountdownHandler;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_phaseTimerCountdownHandler
call_PlaySoundEffect_battle_phaseTimerCountdownHandler(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_phaseTimerCountdownHandler){
        (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0,
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum {
    PHASE_START_ACTION = 0,
    PHASE_COUNTDOWN_battle_phaseTimerCountdownHandler = 4,
    ANIM_COUNTDOWN = 0xF,
    COUNTDOWN_FRAMES = 0x2E,
    COUNTDOWN_SOUND_FRAME = 0x15,
    ACTION_AFTER_COUNTDOWN = 0x14,
    SFX_COUNTDOWN_START = 0xAB + 0xFF,
    SFX_COUNTDOWN_WARNING = 0x15 + 0xFF
};

static const u32 SIGN_BIT = 0x80000000u;
/* Carry-only pair: 0xFFFFFFFF + 1 wraps to 0 and sets C. */
static const u32 ALL_BITS_SET = 0xFFFFFFFFu;
/* Overflow-only pair: 0x7FFFFFFF + 1 gives 0x80000000 and sets V. */
static const u32 MAX_POSITIVE_S32 = 0x7FFFFFFFu;

static PhaseTimerFlags phase_timer_flags(u32 nz_value, bool carry, bool overflow) {
    PhaseTimerFlags flags;

    flags.nz_value = nz_value;
    if (carry && overflow) {
        flags.add_a = SIGN_BIT;
        flags.add_b = SIGN_BIT;
    } else if (carry) {
        flags.add_a = ALL_BITS_SET;
        flags.add_b = 1;
    } else if (overflow) {
        flags.add_a = MAX_POSITIVE_S32;
        flags.add_b = 1;
    } else {
        flags.add_a = 0;
        flags.add_b = 0;
    }
    return flags;
}

/* Battle object phase: on the first frame, start the countdown animation, shift
 * the object one step, and start the timer. Afterwards count down, play a warning
 * sound partway through, and move to the next action when the timer runs out.
 * *handler_result receives the value the handler returns. *shift_result receives
 * the shifted position on the first frame; a later sound call may overwrite it,
 * as it does in the original. */
PhaseTimerFlags phase_timer_countdown(BattleObject *object, BattleObject *object_addr, u32 sound_arg,
                                      u32 *handler_result, u32 *shift_result) {
    if (object->CurPhase == PHASE_START_ACTION) {
        object->CurPhase = PHASE_COUNTDOWN_battle_phaseTimerCountdownHandler;
        object->CurAnim = ANIM_COUNTDOWN;
        *shift_result = call_battle_shiftY16Z16ByOne(object_addr);
        call_PlaySoundEffect_result_battle_phaseTimerCountdownHandler sound =
            call_PlaySoundEffect_battle_phaseTimerCountdownHandler(SFX_COUNTDOWN_START, sound_arg);

        object->Timer = COUNTDOWN_FRAMES;
        *handler_result = COUNTDOWN_FRAMES;
        return phase_timer_flags(COUNTDOWN_FRAMES, sound.c, sound.v);
    }

    u32 timer = object->Timer - 1;
    object->Timer = timer;

    if (timer == COUNTDOWN_SOUND_FRAME) {
        call_PlaySoundEffect_result_battle_phaseTimerCountdownHandler sound =
            call_PlaySoundEffect_battle_phaseTimerCountdownHandler(SFX_COUNTDOWN_WARNING, sound_arg);
        u32 nz_value = 1;

        if (sound.z) {
            nz_value = 0;
        } else if (sound.n) {
            nz_value = SIGN_BIT;
        }
        return phase_timer_flags(nz_value, sound.c, sound.v);
    }

    if ((s32)timer > 0) {
        /* still counting: flags of comparing the timer with 0 */
        *handler_result = timer;
        return phase_timer_flags(timer, true, false);
    }

    /* time is up: next action, starting from its first phase */
    object->CurAction = ACTION_AFTER_COUNTDOWN;
    object->CurPhaseAndPhaseInitialized = 0;
    *handler_result = 0;
    return phase_timer_flags(0, true, false);
}

/* battle_phaseTimerCountdownHandler(object = battle object, sound_arg = passed to the sound call) */
Next battle_phaseTimerCountdownHandler(void) {
    PhaseTimerFlags flags = phase_timer_countdown(G(BattleObject, R5), G(BattleObject, R5), R2, &R0, &R1);
    RETURN_TO_CALLER();
}

/* ── battle_actionPanelElementSpawnTick ── */
void spawn_panel_element_collision_region(BattleObject *object, BattleObject *object_addr);
void spawn_effect_over_object_panel(BattleObject *object);

enum {
    SPAWN_PHASE_RUNNING = 4,
    SPAWN_ANIM = 0x10,
    SPAWN_DURATION = 0x48, /* total frames the action lasts */
    SPAWN_INTERVAL = 0xC,  /* frames between element spawns */
    SPAWN_NEXT_ACTION = 0x18
};

/* One frame of the panel-element spawning action: every SPAWN_INTERVAL frames
 * spawn a panel element hit region and an effect, until the duration runs out.
 * obj is the battle object and obj_addr its guest address (the hit region spawner takes both).
 * Stores the duration timer's value from before this tick in *durationBefore.
 * Returns the remaining duration, or 0 once the action ends. */
u32 tick_panel_element_spawn(BattleObject *obj, BattleObject *obj_addr, u32 *durationBefore) {
    u32 intervalBefore;
    u32 duration;

    if (obj->CurPhase == 0) {
        obj->CurPhase = SPAWN_PHASE_RUNNING;
        obj->CurAnim = SPAWN_ANIM;
        obj->Timer = SPAWN_DURATION;
        obj->Timer2 = 0; /* spawn on the first frame */
    }

    intervalBefore = obj->Timer2;
    obj->Timer2 = intervalBefore - 1;
    if (intervalBefore <= 1) {
        spawn_panel_element_collision_region(obj, obj_addr);
        obj->Timer2 = SPAWN_INTERVAL;
        spawn_effect_over_object_panel(obj);
    }

    *durationBefore = obj->Timer;
    duration = *durationBefore - 1;
    obj->Timer = duration;
    if (*durationBefore > 1) {
        return duration;
    }

    /* Time is up: move on to the next action, resetting the phase. */
    obj->CurAction = SPAWN_NEXT_ACTION;
    obj->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

/* battle_actionPanelElementSpawnTick(the battle object in R5) */
Next battle_actionPanelElementSpawnTick(void) {
    u32 kept_r5 = R5;
    /* the spawners can change these internally; this action preserves them */
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, durationBefore;

    tick_panel_element_spawn(G(BattleObject, R5), G(BattleObject, R5), &durationBefore);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    R5 = kept_r5;
    RETURN_TO_CALLER();
}

/* ── battle_stepWaitAnimThenAdvance ── */
/* Battle object state while the wait animation runs, and the values it sets. */
enum {
    WAIT_ANIM_PHASE_WAITING = 4,
    WAIT_ANIM_ID = 0x11,
    WAIT_ANIM_FRAMES = 7,
    WAIT_ANIM_NEXT_ACTION = 0x20,
};

/* Operand values for a compare that sets the carry and overflow flags. */
#define OPERAND_SIGN_BIT                                0x80000000u
#define OPERAND_MAX_POSITIVE                            0x7FFFFFFFu
#define OPERAND_ALL_ONES_battle_stepWaitAnimThenAdvance 0xFFFFFFFFu

static void operands_keeping_cv(WaitAnimResult *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmp_a = carry ? OPERAND_SIGN_BIT : OPERAND_MAX_POSITIVE;
        result->cmp_b = carry ? 1u : OPERAND_ALL_ONES_battle_stepWaitAnimThenAdvance;
    } else {
        result->cmp_a = 0;
        result->cmp_b = carry ? 0u : 1u;
    }
}

/* Battle step: play an animation, wait for it, then move on to the next action. */
WaitAnimResult step_wait_anim_then_advance(BattleObject *obj, u32 caller_arg, bool carry, bool overflow) {
    WaitAnimResult result;
    result.phase_or_arg = caller_arg;

    if (obj->CurPhase == 0) {
        /* first frame: start the animation and its wait timer */
        obj->CurPhase = WAIT_ANIM_PHASE_WAITING;
        obj->CurAnim = WAIT_ANIM_ID;
        obj->Timer = WAIT_ANIM_FRAMES;

        result.timer_now = WAIT_ANIM_FRAMES;
        result.phase_or_arg = WAIT_ANIM_PHASE_WAITING;
        result.nz_value = WAIT_ANIM_FRAMES;
        operands_keeping_cv(&result, carry, overflow);
        return result;
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    result.cmp_a = timer;
    result.cmp_b = 1;

    if ((s32)remaining > 0) {
        result.timer_now = remaining;
    } else {
        /* wait is over: switch action and reset its phase */
        obj->CurAction = WAIT_ANIM_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
        result.timer_now = 0;
    }
    result.nz_value = result.timer_now;
    return result;
}

Next battle_stepWaitAnimThenAdvance(void) {
    WaitAnimResult result = step_wait_anim_then_advance(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_delayThenNextAction_80BA5D2 ── */
enum {
    DELAY_PHASE_COUNTING_battleObject_delayThenNextAction_80BA5D2 = 4,
    DELAY_FRAMES_80BA5D2 = 0x14,
    DELAY_NEXT_ACTION_80BA5D2 = 0x20
};

/* Wait 20 frames, then move the battle object on to its next action. */
void delay_then_next_action_80BA5D2(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* First tick: start the countdown. */
        obj->CurPhase = DELAY_PHASE_COUNTING_battleObject_delayThenNextAction_80BA5D2;
        obj->Timer = DELAY_FRAMES_80BA5D2;
        return;
    }

    /* Signed result: a timer of 0 or 1 counts as expired. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining <= 0) {
        /* Time is up: switch action and reset its phase state. */
        obj->CurAction = DELAY_NEXT_ACTION_80BA5D2;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObject_delayThenNextAction_80BA5D2(r5 = battle object) */
Next battleObject_delayThenNextAction_80BA5D2(void) {
    delay_then_next_action_80BA5D2(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_riseAndDestroyStep_80BA5F6 ── */
void teardown_run(u32 kind, u32 slot, u32 entry_r5);

#define EXIT_ANIM        0x12 /* animation: object exit */
#define EXIT_RISE_FRAMES 5
#define EXIT_RISE_SPEED  6

/* which teardown handler the expired object runs */
#define EXIT_TEARDOWN_KIND 2
#define EXIT_TEARDOWN_SLOT 0xE

/* compare operands (left - right) that give a signed overflow, with and without carry */
#define OVERFLOW_CARRY_LEFT   0x80000000u
#define OVERFLOW_CARRY_RIGHT  1u
#define OVERFLOW_BORROW_LEFT  0x7FFFFFFFu
#define OVERFLOW_BORROW_RIGHT 0xFFFFFFFFu

/* Build the result, encoding the wanted carry/overflow as operands of a compare. */
static ExitRiseResult exit_rise_result(u32 value, u32 extra, bool carry, bool overflow) {
    ExitRiseResult result = {value, extra};

    if (overflow) {
        result.cmpLeft = carry ? OVERFLOW_CARRY_LEFT : OVERFLOW_BORROW_LEFT;
        result.cmpRight = carry ? OVERFLOW_CARRY_RIGHT : OVERFLOW_BORROW_RIGHT;
    } else {
        result.cmpLeft = carry ? 1 : 0;
        result.cmpRight = carry ? 0 : 1;
    }
    return result;
}

/* Object exit: start the exit animation, float upward for a few frames,
 * then tear the object down, turn off its collision and destroy it. */
ExitRiseResult update_exit_rise(BattleObject *object, u32 passThrough, bool carry, bool overflow) {
    u32 oldTimer, timer;
    CollisionData *collision;

    if (object->CurPhase == 0) {
        /* first frame: set up the animation and timer */
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = EXIT_ANIM;
        object->Timer = EXIT_RISE_FRAMES;
        return exit_rise_result(EXIT_RISE_FRAMES, BATTLE_OBJECT_PHASE_WAIT, carry, overflow);
    }

    object->Z16 += EXIT_RISE_SPEED;

    oldTimer = object->Timer;
    timer = oldTimer - 1;
    object->Timer = timer;
    if ((s32)timer > 0) {
        /* still rising: carry and overflow come from the timer decrement */
        return exit_rise_result(timer, passThrough, oldTimer >= 1, false);
    }

    teardown_run(EXIT_TEARDOWN_KIND, EXIT_TEARDOWN_SLOT, (uintptr_t)object);

    collision = object->CollisionDataPtr;
    collision->Enabled = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return exit_rise_result(CUR_STATE_DESTROY, (uintptr_t)collision, carry, overflow);
}

/* battleObject_riseAndDestroyStep_80BA5F6(r5 = battle object) */
Next battleObject_riseAndDestroyStep_80BA5F6(void) {
    u32 object = R5;
    ExitRiseResult result = update_exit_rise(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_deathAnimStateHandler ── */
void teardown_run(u32 kind, u32 slot, u32 entry_r5);

enum {
    DEATH_ANIM_FRAMES = 0x13, /* how long the animation is shown before the object is torn down */
    DEATH_ANIM_ID = 0xD,
    DEATH_ANIM_PHASE_RUNNING = 4,
    DEATH_TEARDOWN_KIND = 2,
    DEATH_TEARDOWN_SLOT = 0xE
};

/* Show the death animation for its time, then tear the object down and destroy it. */
void run_death_anim_state(BattleObject *object) {
    if (object->CurPhase == 0) { /* first frame: start the animation and its countdown */
        object->CurPhase = DEATH_ANIM_PHASE_RUNNING;
        object->CurAnim = DEATH_ANIM_ID;
        object->Timer = DEATH_ANIM_FRAMES;
        return;
    }

    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    teardown_run(DEATH_TEARDOWN_KIND, DEATH_TEARDOWN_SLOT, (uintptr_t)object);
    object->CollisionDataPtr->Enabled = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_deathAnimStateHandler(r5 = battle object) */
Next battle_deathAnimStateHandler(void) {
    u32 object = R5;
    run_death_anim_state(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType14Object ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 params;
    BattleObject *object;
} call_object_spawnType1_result_battle_spawnType14Object;
/* generated wrapper: object_spawnType1 calls its typed function spawn_type1 directly (C values, no guest registers) */
static inline call_object_spawnType1_result_battle_spawnType14Object call_object_spawnType1_battle_spawnType14Object(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    SpawnedBattleObject out = spawn_type1(r0, r1, r2, r3, r4);
    return (call_object_spawnType1_result_battle_spawnType14Object){r4, (BattleObject *)out.object};
}

#define TYPE14_OBJECT_INDEX 0xE

/* Spawn battle object 0xE for `parent` and, if there was a free slot, place it on
 * the panel, give it the parent's alliance and facing, its damage word and its
 * collision data. x, y, z and params go straight to the object spawner. */
Type14Spawn spawn_type14_object(u32 panelX, u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 damage,
                                u8 *collisionData) {
    /* The spawner's x and y arguments double as the object's panel Y and element. */
    Type14Spawn result = {NULL, x, y, parent};

    result.object = call_object_spawnType1_battle_spawnType14Object(TYPE14_OBJECT_INDEX, x, y, z, params).object;
    if (result.object == NULL) {
        return result;
    }

    result.object->PanelX = panelX;
    result.object->PanelY = result.panelY;
    result.object->Element = result.element;
    result.object->RelatedObject1Ptr = parent;
    result.object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    result.object->DamageAndStaminaDamageCounterDisabler = damage;
    result.object->CollisionDataPtr = (CollisionData *)collisionData;
    *collisionData = 1; /* first byte of the collision data */

    return result;
}

/* battle_spawnType14Object(r0 = panel X, r1 = x / panel Y, r2 = y / element, r3 = z,
 * r4 = params, r5 = parent, r6 = damage, r7 = collision data) -> r0 = object */
Next battle_spawnType14Object(void) {
    Type14Spawn spawn = spawn_type14_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u8, R7));
    R0 = (u32)(uintptr_t)spawn.object;
    R5 = (u32)(uintptr_t)spawn.parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelElementCollisionRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline void call_object_spawnDimmingCollisionRegion_battle_spawnPanelElementCollisionRegion(
    u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4, BattleObject *spawn_arg5,
    u32 spawn_arg6, u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
}

/* Collision parameters handed to the region spawner in r4 and r7 */
#define PANEL_ELEMENT_REGION_PARAMS 0x1605FF01
#define PANEL_ELEMENT_REGION_FLAGS  0x3

/* Spawn a dimming-attack collision region on the object's panel, carrying the
 * object's element and damage. The object's address is passed on as the
 * region's owner. */
void spawn_panel_element_collision_region(BattleObject *object, BattleObject *object_addr) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;
    /* damage and the stamina damage counter disabler, copied as one word */
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    call_object_spawnDimmingCollisionRegion_battle_spawnPanelElementCollisionRegion(
        panel_x, panel_y, element, 0, PANEL_ELEMENT_REGION_PARAMS, object_addr, damage, PANEL_ELEMENT_REGION_FLAGS);
}

/* battle_spawnPanelElementCollisionRegion(r5 = battle object) */
Next battle_spawnPanelElementCollisionRegion(void) {
    /* r4, r6 and r7 carry arguments to the callee but are preserved for our caller */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_panel_element_collision_region(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_shiftY16Z16ByOne ── */
/* Nudge a battle object one unit along both Y and Z (integer parts of the positions). */
u32 shift_y16_z16_by_one(BattleObject *object) {
    object->Y16++;

    u32 new_z = object->Z16 + 1;
    object->Z16 = new_z;
    return new_z;
}

Next battle_shiftY16Z16ByOne(void) {
    shift_y16_z16_by_one(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawn_effectAtObjectPanelWithRandomOffset ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
PositiveRngResult step_positive_rng(void);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

#define PANEL_EFFECT_PARAMS      0x21     /* battle effect object ID passed to the spawn */
#define PANEL_EFFECT_Y_OFFSET    0x100000 /* 16.0 in 16.16 fixed point */
#define PANEL_EFFECT_HEIGHT      0x240000 /* base height 36.0 (20.0 + 16.0) */
#define PANEL_JITTER_X_MASK      0x1F     /* sideways jitter: up to 31 pixels */
#define PANEL_JITTER_HEIGHT_MASK 0xF      /* height jitter: up to 15 pixels */

/* Random whole-pixel offset (16.16) with magnitude up to `mask`.
 * The low bit of the same random number picks the sign: odd is positive. */
static u32 random_signed_offset(u32 mask) {
    u32 rng = step_positive_rng().value;
    u32 offset = (rng & mask) << 16;

    if (!(rng & 1)) {
        offset = 0 - offset;
    }
    return offset;
}

/* Spawn an effect over the object's current panel, jittered by up to 31 pixels sideways and 15 pixels
 * in height. */
static void spawn_jittered_panel_effect(BattleObject *object) {
    PanelPos_object_getCoordinatesForPanels panel = panel_to_screen_coords(object->PanelX, object->PanelY);

    /* the X roll comes before the height roll */
    u32 effectX = panel.x + random_signed_offset(PANEL_JITTER_X_MASK);
    u32 effectHeight = PANEL_EFFECT_HEIGHT + random_signed_offset(PANEL_JITTER_HEIGHT_MASK);
    u32 effectY = panel.y + PANEL_EFFECT_Y_OFFSET;

    spawn_effect_object_0(effectX, effectY, effectHeight, PANEL_EFFECT_PARAMS);
}

void spawn_effect_over_object_panel(BattleObject *object) {
    spawn_jittered_panel_effect(object);
}

/* Entry point: the caller passes the battle object's address. */
Next spawn_effectAtObjectPanelWithRandomOffset(void) {
    u32 savedSpawnArg = R4; /* the callers' values survive the spawn */
    u32 object = R5;
    spawn_jittered_panel_effect(G(BattleObject, R5));
    R4 = savedSpawnArg;
    R5 = object;
    RETURN_TO_CALLER();
}
