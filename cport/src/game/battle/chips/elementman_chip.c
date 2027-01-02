/*
 * battle/chips/elementman_chip.c
 * The ElementMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x10_80BAA8C ── */
/* the handlers of off_80BAAA4 (typed functions, called directly) */
void setup_sprite_and_enter_update(BattleObject *obj);
void run_battle_object_action(BattleObject *object, u32 objectAddr, u32 soundArg, u32 panelArg, u32 spawnArg,
                              bool carry, bool overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Selectors of off_80BAAA4 (a byte offset; the ROM words, in order: 0x080baab1, 0x080bab01, 0x08003459). */
/* Per-frame update of a battle object: run the handler for its current state
 * (set up sprite, update, or free), then advance its sprite, respecting timestop. */
static void update_object_t1_0x10_80BAA8C(BattleObject *object, u32 panelArg, u32 spawnArg, u32 palette_record,
                                          bool carry, bool overflow) {
    /* CurState is a byte offset into the handler table (0, 4 or 8) */
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        setup_sprite_and_enter_update(object);
        break;
    case CUR_STATE_UPDATE:
        run_battle_object_action(object, (uintptr_t)object, 0, panelArg, spawnArg, false, false);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf753b500) */
        break;
    }
    advance_sprite_timestop((ObjectHeader *)object, (ObjectHeader *)object, object, palette_record, panelArg, carry,
                            overflow);
}

/* t1_0x10_80BAA8C(r5 = battle object) */
Next t1_0x10_80BAA8C(void) {
    u32 object = R5;
    update_object_t1_0x10_80BAA8C(G(BattleObject, R5), R3, R7, R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_setupSpriteAndEnterUpdate ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 sprite_decompress_temp(u32 category, u32 index);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);

enum {
    SPRITE_CATEGORY_object_setupSpriteAndEnterUpdate = 8,
    SPRITE_INDEX_object_setupSpriteAndEnterUpdate = 0x10,
    SPRITE_LOAD_FLAGS_object_setupSpriteAndEnterUpdate = 0x80,
    START_ANIMATION_object_setupSpriteAndEnterUpdate = 0,
    START_PALETTE_object_setupSpriteAndEnterUpdate = 0,
    SPAWN_HELPER_GROUP_object_setupSpriteAndEnterUpdate = 2,
    SPAWN_HELPER_KIND_object_setupSpriteAndEnterUpdate = 0x10,
    SPAWN_HELPER_ARG_object_setupSpriteAndEnterUpdate = 1
};

/* Set up a battle object's sprite (position, graphics, animation, palette, facing), then move it to
 * its update state. The three held values are only handed on to the temporary sprite load. */
void setup_sprite_and_enter_update(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* Place the object on its panel, at ground height. */
    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;

    /* Load the sprite and give it a shadow. */
    sprite_decompress_temp(SPRITE_CATEGORY_object_setupSpriteAndEnterUpdate,
                           SPRITE_INDEX_object_setupSpriteAndEnterUpdate);
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_object_setupSpriteAndEnterUpdate,
                                   SPRITE_CATEGORY_object_setupSpriteAndEnterUpdate,
                                   SPRITE_INDEX_object_setupSpriteAndEnterUpdate, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* Start on the first animation with the first palette. */
    obj->CurAnim = START_ANIMATION_object_setupSpriteAndEnterUpdate;
    obj->CurAnimCopy = START_ANIMATION_object_setupSpriteAndEnterUpdate;
    set_sprite_animation_sprite_setAnimation(header, START_ANIMATION_object_setupSpriteAndEnterUpdate);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(START_PALETTE_object_setupSpriteAndEnterUpdate, header);

    /* Face the same way as the object. */
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    dispatch_spawn_helper(SPAWN_HELPER_GROUP_object_setupSpriteAndEnterUpdate,
                          SPAWN_HELPER_KIND_object_setupSpriteAndEnterUpdate,
                          SPAWN_HELPER_ARG_object_setupSpriteAndEnterUpdate, obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* object_setupSpriteAndEnterUpdate(r5 = battle object) */
Next object_setupSpriteAndEnterUpdate(void) {
    u32 object = R5;
    setup_sprite_and_enter_update(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurActionTick_80BAB00 ── */
void check_panel_void_phase(BattleObject *obj, u32 soundArg);
PhaseWaitResult_battle_objectPhaseWait10ThenAction8 phase_wait_10_then_action_8(BattleObject *object, bool carry,
                                                                                bool overflow);
void time_stop_flash_phase(u32 sound_param, BattleObject *obj);
PhaseTimerResult_battle_phaseTimerDispatch run_phase_timer(BattleObject *obj, u32 spawnArg);
void step_dispatch_panel_phase(BattleObject *object, u32 objectAddr, u32 panelArg, bool carry, bool overflow);
void run_timed_phase(BattleObject *obj, bool carry, bool overflow, u32 *cv_operand);
u32 brief_anim_then_destroy(BattleObject *obj, u32 *second);

/* Byte offsets of the handlers in the action table. */
enum {
    ACTION_CHECK_PANEL_VOID = 0x0,
    ACTION_WAIT_THEN_NEXT_battleObject_runCurActionTick_80BAB00 = 0x4,
    ACTION_TIME_STOP_FLASH = 0x8,
    ACTION_PHASE_TIMER = 0xC,
    ACTION_STEP_DISPATCH = 0x10,
    ACTION_TIMED_ANIM = 0x14,
    ACTION_BRIEF_ANIM_DESTROY = 0x18
};

/* Per-frame update of a battle object: run the handler for its current action.
 * CurAction is a byte offset into the handler table (0, 4, 8, ...), 4 bytes per entry. */
void run_battle_object_action(BattleObject *object, u32 objectAddr, u32 soundArg, u32 panelArg, u32 spawnArg,
                              bool carry, bool overflow) {
    u8 action = object->CurAction;

    switch (action) {
    case ACTION_CHECK_PANEL_VOID:
        check_panel_void_phase(object, soundArg);
        break;
    case ACTION_WAIT_THEN_NEXT_battleObject_runCurActionTick_80BAB00:
        phase_wait_10_then_action_8(object, carry, overflow);
        break;
    case ACTION_TIME_STOP_FLASH:
        time_stop_flash_phase(soundArg, object);
        break;
    case ACTION_PHASE_TIMER:
        run_phase_timer(object, spawnArg);
        break;
    case ACTION_STEP_DISPATCH:
        step_dispatch_panel_phase(object, objectAddr, panelArg, carry, overflow);
        break;
    case ACTION_TIMED_ANIM: {
        u32 cv_operand;

        run_timed_phase(object, carry, overflow, &cv_operand);
        break;
    }
    case ACTION_BRIEF_ANIM_DESTROY: {
        /* this handler also receives its own table entry */
        u32 handler = off_80BAB14[action / sizeof(u32)];

        brief_anim_then_destroy(object, &handler);
        break;
    }
    default:
        /* past the end of the table: never happens */
        break;
    }
}

/* battleObject_runCurActionTick_80BAB00(battle object); registers and flags come out as the handler leaves them */
Next battleObject_runCurActionTick_80BAB00(void) {
    run_battle_object_action(G(BattleObject, R5), R5, R2, R3, R7, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseCheckPanelVoid ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_objectPhaseCheckPanelVoid;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_objectPhaseCheckPanelVoid
call_PlaySoundEffect_battle_objectPhaseCheckPanelVoid(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_objectPhaseCheckPanelVoid){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_objectPhaseCheckPanelVoid(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Operands of a compare, used to describe the carry/overflow flags a path ends with. */

enum {
    PANEL_VOID_ANIM = 3,
    PANEL_VOID_SOUND = 0x94,
    PANEL_VOID_DURATION = 2,
    PANEL_VOID_SOLID_MASK = 0x10010,
    PANEL_VOID_ACTION_ON_SOLID = 4,
    PANEL_VOID_ACTION_ON_VOID = 0x18
};

/* Battle object phase: play the "fall into a hole" effect for a couple of frames, then pick the next
 * action based on the panel the object is on. soundArg is passed through to PlaySoundEffect. */
void check_panel_void_phase(BattleObject *obj, u32 soundArg) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = PANEL_VOID_ANIM;
        call_PlaySoundEffect_battle_objectPhaseCheckPanelVoid(PANEL_VOID_SOUND, soundArg);
        obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;
        obj->Timer = PANEL_VOID_DURATION;

        return;
    }

    /* count the timer down */
    u32 oldTimer = obj->Timer;
    u32 timer = oldTimer - 1;
    obj->Timer = timer;
    if ((s32)timer > 0) {
        return;
    }

    /* timer expired: check the panel under the object */
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 panelBits =
        call_object_getPanelParameters_battle_objectPhaseCheckPanelVoid(panelX, panelY) & PANEL_VOID_SOLID_MASK;

    if (panelBits == PANEL_VOID_SOLID_MASK) {
        obj->CurAction = PANEL_VOID_ACTION_ON_SOLID;
    } else {
        obj->CurAction = PANEL_VOID_ACTION_ON_VOID;
    }
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_objectPhaseCheckPanelVoid(r2 = sound argument, r5 = battle object) */
Next battle_objectPhaseCheckPanelVoid(void) {
    check_panel_void_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseWait10ThenAction8 ── */
enum {
    WAIT_FRAMES_battle_objectPhaseWait10ThenAction8 = 10,
    NEXT_ACTION_battle_objectPhaseWait10ThenAction8 = 8,
};

#define SIGN_BIT_U32_battle_objectPhaseWait10ThenAction8     0x80000000u
#define MAX_POSITIVE_S32_battle_objectPhaseWait10ThenAction8 0x7FFFFFFFu

static void operands_for_carry_overflow_battle_objectPhaseWait10ThenAction8(bool carry, bool overflow, u32 *left,
                                                                            u32 *right) {
    if (overflow) {
        *left = carry ? SIGN_BIT_U32_battle_objectPhaseWait10ThenAction8
                      : MAX_POSITIVE_S32_battle_objectPhaseWait10ThenAction8;
        *right = carry ? 1u : ~0u;
    } else {
        *left = carry ? 1u : 0u;
        *right = carry ? 0u : 1u;
    }
}

/* Battle object phase: wait 10 frames, then switch to action 8.
 * callerValue, carry and overflow are the caller's values, kept where the original leaves them alone. */
PhaseWaitResult_battle_objectPhaseWait10ThenAction8 phase_wait_10_then_action_8(BattleObject *object, bool carry,
                                                                                bool overflow) {
    PhaseWaitResult_battle_objectPhaseWait10ThenAction8 result;
    u32 timer;

    if (object->PhaseInitialized == 0) {
        /* first frame: reset the animation and start the countdown */
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->CurAnim = 0;
        object->Timer = WAIT_FRAMES_battle_objectPhaseWait10ThenAction8;

        operands_for_carry_overflow_battle_objectPhaseWait10ThenAction8(carry, overflow, &result.cmpLeft,
                                                                        &result.cmpRight);
        return result;
    }

    timer = object->Timer;
    object->Timer = timer - 1;

    result.cmpLeft = timer;
    result.cmpRight = 1;

    if (timer <= 1) {
        /* wait is over: change action and restart its phase state */
        object->CurAction = NEXT_ACTION_battle_objectPhaseWait10ThenAction8;
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return result;
}

Next battle_objectPhaseWait10ThenAction8(void) {
    PhaseWaitResult_battle_objectPhaseWait10ThenAction8 result =
        phase_wait_10_then_action_8(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_timeStopFlashPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
typedef struct {
    bool c;
    bool v;
} call_sprite_setPalette_result_battle_timeStopFlashPhase;
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline call_sprite_setPalette_result_battle_timeStopFlashPhase call_sprite_setPalette_battle_timeStopFlashPhase(
    u32 palette, ObjectHeader *header) {
    u32 result = set_sprite_palette(palette, header);
    return (call_sprite_setPalette_result_battle_timeStopFlashPhase){
        (u32)result + (u32)(u32)(uintptr_t)header < (u32)result,
        ((~((u32)result ^ (u32)(u32)(uintptr_t)header) & ((u32)result ^ ((u32)result + (u32)(u32)(uintptr_t)header))) >>
         31) != 0};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_timeStopFlashPhase;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_timeStopFlashPhase call_PlaySoundEffect_battle_timeStopFlashPhase(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_timeStopFlashPhase){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_battle_timeStopFlashPhase(void) {
    return step_positive_rng().value;
}

#define TIME_STOP_CANCEL_BUTTON 1 /* bit of oAIData_TimeStopMirrorHeld that ends the flashing */
#define TIME_STOP_NEXT_ACTION   0xC
#define SE_TIME_STOP_FLASH      0x134
#define SE_TIME_STOP_CANCEL     0x182
#define FLASH_PALETTE_COUNT     4
#define TICKS_PER_FLASH_UNIT    0x14

/* Time stop flash: cycle the object's sprite through four palettes until the
 * total duration runs out or the player presses the cancel button. */
void time_stop_flash_phase(u32 sound_param, BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        /* First frame: show the first palette and start both countdowns. */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->ExtraWord60 = 0; /* palette index */
        call_sprite_setPalette_battle_timeStopFlashPhase(dword_80BAC4C[0], (ObjectHeader *)obj);
        call_PlaySoundEffect_battle_timeStopFlashPhase(SE_TIME_STOP_FLASH, sound_param);

        u32 flash_frames = obj->Param1;
        obj->Timer = flash_frames;
        obj->Timer2 = flash_frames * TICKS_PER_FLASH_UNIT;
        return;
    }

    BattleObject *owner = obj->RelatedObject1Ptr;
    AIData *ai_data = owner->AIDataPtr;
    if (ai_data->TimeStopMirrorHeld & TIME_STOP_CANCEL_BUTTON) {
        /* The player picked the palette now shown. */
        call_PlaySoundEffect_battle_timeStopFlashPhase(SE_TIME_STOP_CANCEL, sound_param);
        obj->CurAction = TIME_STOP_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    /* Time for the next palette? */
    s32 flash_left = obj->Timer - 1;
    obj->Timer = flash_left;
    if (flash_left <= 0) {
        u32 index = (obj->ExtraWord60 + 1) % FLASH_PALETTE_COUNT;
        obj->ExtraWord60 = index;
        call_sprite_setPalette_battle_timeStopFlashPhase(dword_80BAC4C[index], (ObjectHeader *)obj);
        call_PlaySoundEffect_battle_timeStopFlashPhase(SE_TIME_STOP_FLASH, sound_param);
        obj->Timer = obj->Param1;
    }

    /* Still flashing? */
    s32 total_left = obj->Timer2 - 1;
    obj->Timer2 = total_left;
    if (total_left > 0) {
        return;
    }

    /* Finished: settle on a random palette and move on. */
    u32 index = call_GetPositiveSignedRNG_battle_timeStopFlashPhase() % FLASH_PALETTE_COUNT;
    obj->ExtraWord60 = index;
    call_sprite_setPalette_battle_timeStopFlashPhase(dword_80BAC4C[index], (ObjectHeader *)obj);
    obj->CurAction = TIME_STOP_NEXT_ACTION;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_timeStopFlashPhase(r2 = sound parameter, r5 = battle object) */
Next battle_timeStopFlashPhase(void) {
    time_stop_flash_phase(R2, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseTimerDispatch ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void change_all_solid_panels(void);

enum {
    CHARGE_HOLD_TIMER = 0x10, /* frames left when the animation changes */
    PHASE_START_SOUND = 0x11B /* sound played when the panel-changing variant starts */
};

/* addends whose sum sets a chosen carry / overflow combination */
#define ALL_BITS_battle_phaseTimerDispatch 0xFFFFFFFFu
#define SIGN_BIT_battle_phaseTimerDispatch 0x80000000u
#define LARGEST_POSITIVE                   0x7FFFFFFFu

static PhaseTimerResult_battle_phaseTimerDispatch phase_result(u32 value, u32 flagValue, bool carry, bool overflow) {
    u32 addA, addB;

    if (carry) {
        addA = overflow ? SIGN_BIT_battle_phaseTimerDispatch : ALL_BITS_battle_phaseTimerDispatch;
        addB = overflow ? SIGN_BIT_battle_phaseTimerDispatch : 1;
    } else {
        addA = overflow ? LARGEST_POSITIVE : 0;
        addB = overflow ? 1 : 0;
    }
    return (PhaseTimerResult_battle_phaseTimerDispatch){value, flagValue, addA, addB};
}

/* Timed action phase: show animation 5 for 0x23 frames, switch to animation 7
 * when 0x10 frames remain, then move on to action 0x10. ExtraVars selects the
 * variant; variant 3 also changes all solid panels and plays a sound when the phase starts. */
PhaseTimerResult_battle_phaseTimerDispatch run_phase_timer(BattleObject *obj, u32 spawnArg) {
    u32 timer, variant, nextPhase;

    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = CUR_ANIM_ATTACK_START;
        obj->Timer = BATTLE_OBJECT_TIMER_PHASE_START;

        variant = obj->ExtraWord60;
        if (variant == BATTLE_OBJ_EXTRA_TIMER_WAIT) {
            SoundQueueFlags sound;
            u32 addendA, addendB, sum, soundFlagValue;
            bool carry, overflow;

            change_all_solid_panels();
            sound = play_sound_effect(PHASE_START_SOUND, 0);

            /* the sound call reports its flags as the two operands of an addition */
            addendA = sound.lhs;
            addendB = sound.rhs;
            sum = addendA + addendB;
            soundFlagValue = (s32)sum < 0 ? SIGN_BIT_battle_phaseTimerDispatch : (sum == 0 ? 0 : 1);
            carry = sum < addendA;
            overflow = ((~(addendA ^ addendB) & (addendA ^ sum)) >> 31) != 0;
            return phase_result(PHASE_START_SOUND, soundFlagValue, carry, overflow);
        }
        /* flags of comparing the variant with the panel-changing one */
        return phase_result(
            variant, variant - BATTLE_OBJ_EXTRA_TIMER_WAIT, variant >= BATTLE_OBJ_EXTRA_TIMER_WAIT,
            (((variant ^ BATTLE_OBJ_EXTRA_TIMER_WAIT) & (variant ^ (variant - BATTLE_OBJ_EXTRA_TIMER_WAIT))) >> 31) !=
                0);
    }

    timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == CHARGE_HOLD_TIMER) {
        obj->CurAnim = CUR_ANIM_CHARGE_HOLD;
        return phase_result(CUR_ANIM_CHARGE_HOLD, CUR_ANIM_CHARGE_HOLD, true, false);
    }
    if ((s32)timer > 0) {
        return phase_result(timer, timer, true, false);
    }

    /* time is up: next action, starting at the phase chosen by the variant */
    obj->CurAction = CUR_ACTION_PLAY_ANIM_WAIT;
    variant = obj->ExtraWord60;
    nextPhase = variant << 2;
    obj->CurPhaseAndPhaseInitialized = nextPhase;
    return phase_result(nextPhase, nextPhase, (variant >> 30) & 1, false);
}

Next battle_phaseTimerDispatch(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    run_phase_timer(G(BattleObject, R5), R7);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_stepDispatchPanelPhase ── */
void process_collected_panels(BattleObject *obj, u32 panelChangeArg);
BreakPanelsWaitResult break_front_panels_wait(BattleObject *obj, u32 objAddr);
void update_three_step_delay(u32 spawnArg, BattleObject *obj);
StepPhaseResult update_step_phase(BattleObject *object, bool carry, bool overflow);

/* Steps of the panel phase; CurPhase holds them as byte offsets. */
enum {
    PANEL_PHASE_PROCESS_COLLECTED = 0,
    PANEL_PHASE_BREAK_FRONT = 4,
    PANEL_PHASE_THREE_STEP_DELAY = 8,
    PANEL_PHASE_REPEAT_SPAWN = 12
};

/* Run the current step of the panel phase for a battle object:
 * process collected panels, wait for front panels to break,
 * three-step delay, then repeatedly spawn on the panel ahead. */
void step_dispatch_panel_phase(BattleObject *object, u32 objectAddr, u32 panelArg, bool carry, bool overflow) {
    switch (object->CurPhase) {
    case PANEL_PHASE_PROCESS_COLLECTED:
        process_collected_panels(object, panelArg);
        break;
    case PANEL_PHASE_BREAK_FRONT:
        break_front_panels_wait(object, objectAddr);
        break;
    case PANEL_PHASE_THREE_STEP_DELAY:
        update_three_step_delay(panelArg, object);
        break;
    case PANEL_PHASE_REPEAT_SPAWN:
        update_step_phase(object, carry, overflow);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* battle_stepDispatchPanelPhase(object in R5) */
Next battle_stepDispatchPanelPhase(void) {
    step_dispatch_panel_phase(G(BattleObject, R5), R5, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_stepProcessCollectedPanels ── */
u32 collect_panels_by_alliance(BattleObject *object);
void apply_collected_panel_entry(u32 index, u32 r3_param, BattleObject *object);

/* Timing of the panel step (stored as the object's phase marker and frame delays). */
enum {
    PANEL_ENTRY_DELAY = 12, /* frames between two collected panels */
    PANEL_NEXT_ACTION = 0x14,
};

/* All collected panels are handled (or there were none): move to the next action. */
static void finish_panel_step(BattleObject *obj) {
    obj->CurAction = PANEL_NEXT_ACTION;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Collect the panels matching the alliance mask on the first frame, then apply
 * them one at a time with a delay between each. Param2 holds the number of
 * panels, Param3 the index of the next one. */
void process_collected_panels(BattleObject *obj, u32 panelChangeArg) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        u32 panelCount = collect_panels_by_alliance(obj);

        if (panelCount == 0) {
            finish_panel_step(obj);
        } else {
            obj->Param2 = panelCount;
            obj->Param3 = 0;
            obj->Timer = 0;
        }
        return;
    }

    /* Wait out the delay before the next panel. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    apply_collected_panel_entry(obj->Param3, panelChangeArg, obj);

    s32 nextIndex = obj->Param3 + 1;
    obj->Param3 = nextIndex;

    if (nextIndex >= obj->Param2) {
        finish_panel_step(obj);
    } else {
        obj->Timer = PANEL_ENTRY_DELAY;
    }
}

/* battle_stepProcessCollectedPanels(r5 = battle object, r3 passed on to the panel entry) */
Next battle_stepProcessCollectedPanels(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    process_collected_panels(G(BattleObject, R5), R3);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_breakFrontPanelsWaitPhase ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_breakFrontPanelsWaitPhase;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_breakFrontPanelsWaitPhase
call_PlaySoundEffect_battle_breakFrontPanelsWaitPhase(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_breakFrontPanelsWaitPhase){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

void break_front_panels(BattleObject *obj_addr, BattleObject *obj);

#define U32_SIGN_BIT             0x80000000u /* bit 31: negative as a signed value */
#define S32_MAX_VALUE            0x7FFFFFFFu /* largest positive signed 32-bit value */
#define U32_MINUS_ONE            0xFFFFFFFFu /* 0 - 1 as an unsigned 32-bit value */
#define BREAK_PANELS_WAIT_FRAMES 30          /* frames the object waits after breaking the panels */
#define SOUND_PANEL_BREAK        0x99        /* sound effect played as the panels break */

/* Express a carry/overflow pair as two operands whose comparison yields those flags. */
void flags_as_compare(bool c, bool v, BreakPanelsWaitResult *result) {
    if (v) {
        result->cmpLeft = c ? U32_SIGN_BIT : S32_MAX_VALUE;
        result->cmpRight = c ? 1u : U32_MINUS_ONE;
    } else {
        result->cmpLeft = 0;
        result->cmpRight = c ? 0u : 1u;
    }
}

/* On the first frame, break the front panels, play the sound and start a 30-frame wait.
 * After that, count the timer down and move on to action 0x14 when it runs out. */
BreakPanelsWaitResult break_front_panels_wait(BattleObject *obj, u32 objAddr) {
    BreakPanelsWaitResult result;

    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED; /* PhaseInitialized once the panels are broken */

        break_front_panels(obj, obj);
        /* the sound has no meaningful second argument here */
        call_PlaySoundEffect_result_battle_breakFrontPanelsWaitPhase sound =
            call_PlaySoundEffect_battle_breakFrontPanelsWaitPhase(SOUND_PANEL_BREAK, 0);

        obj->Timer = BREAK_PANELS_WAIT_FRAMES;
        result.resultValue = BREAK_PANELS_WAIT_FRAMES;
        flags_as_compare(sound.c, sound.v, &result); /* carry/overflow are left over from the sound call */
        return result;
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    /* carry/overflow come from the timer decrement */
    result.cmpLeft = timer;
    result.cmpRight = 1;
    result.resultValue = remaining;

    if (timer <= 1) {
        /* Wait is over: next action, with its phase state reset */
        obj->CurAction = CUR_ACTION_MOVE_FINISH;
        obj->CurPhaseAndPhaseInitialized = 0;
        result.resultValue = 0;
    }
    return result;
}

Next battle_breakFrontPanelsWaitPhase(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    break_front_panels_wait(G(BattleObject, R5), R5);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_repeatSpawnPanelAhead_80BAD34 ── */
u32 spawn_element_panel_ahead(u32 distance, BattleObject *object_addr, BattleObject *object);

enum {
    FLASH_STEP_COUNT = 5,   /* most steps the panel-ahead spawner is run for */
    FLASH_STEP_DELAY = 0xF, /* frames between steps */
    FLASH_NEXT_ACTION = 0x14
};

#define CMP_SIGNED_MIN 0x80000000u
#define CMP_SIGNED_MAX 0x7FFFFFFFu

/* Express an existing C/V flag pair as the operands of a comparison that produces it. */
static StepPhaseResult step_result_keeping_cv(u32 value, bool carry, bool overflow) {
    StepPhaseResult result;

    result.value = value;
    if (carry && overflow) {
        result.cmp_left = CMP_SIGNED_MIN;
        result.cmp_right = 1;
    } else if (carry) {
        result.cmp_left = 0;
        result.cmp_right = 0;
    } else if (overflow) {
        result.cmp_left = CMP_SIGNED_MAX;
        result.cmp_right = -1;
    } else {
        result.cmp_left = 0;
        result.cmp_right = 1;
    }
    return result;
}

/* Battle object phase: every 15 frames run the next step (spawn an element panel object, Param3 panels ahead).
 * After the fifth step, or when a step returns 0, move the object on to its next action. */
StepPhaseResult update_step_phase(BattleObject *object, bool carry, bool overflow) {
    StepPhaseResult result;
    u32 timer;

    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->Param3 = 0;
        object->Timer = 0;
        return step_result_keeping_cv(0, carry, overflow);
    }

    timer = object->Timer;
    object->Timer = timer - 1;
    if ((s32)(timer - 1) > 0) {
        /* still waiting for the next step */
        result.value = timer - 1;
        result.cmp_left = timer;
        result.cmp_right = 1;
        return result;
    }

    if (spawn_element_panel_ahead(object->Param3, object, object) != 0) {
        u32 next_step = object->Param3 + 1;
        object->Param3 = next_step;

        result.cmp_left = next_step;
        result.cmp_right = FLASH_STEP_COUNT;
        if (next_step < FLASH_STEP_COUNT) {
            object->Timer = FLASH_STEP_DELAY;
            result.value = FLASH_STEP_DELAY;
            return result;
        }
        result.value = 0;
    } else {
        result = step_result_keeping_cv(0, carry, overflow);
    }

    /* sequence finished */
    object->CurAction = FLASH_NEXT_ACTION;
    object->CurPhaseAndPhaseInitialized = 0;
    return result;
}

Next battle_repeatSpawnPanelAhead_80BAD34(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    StepPhaseResult result = update_step_phase(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectThreeStepDelayUpdate ── */
void spawn_step_effect(u32 effect, u32 stepIndex, BattleObject *object);

enum {
    STEP_COUNT = 3,           /* step effects spawned before the action ends */
    NEXT_STEP_DELAY = 0x10,   /* frames between step effects */
    ACTION_AFTER_STEPS = 0x14 /* CurAction once all step effects have spawned */
};

/* Spawn three step effects for the object, one each time its timer runs out, then switch the
 * object to its next action. spawnArg is forwarded to each spawn. */
void update_three_step_delay(u32 spawnArg, BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        /* The timer starts at 0, so the first effect spawns on the next update. */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->Param3 = 0; /* steps spawned so far */
        obj->Timer = 0;
        return;
    }

    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;
    if (timeLeft > 0) {
        return;
    }

    spawn_step_effect(obj->Param3, spawnArg, obj);

    s32 stepsSpawned = obj->Param3 + 1;
    obj->Param3 = stepsSpawned;

    if (stepsSpawned < STEP_COUNT) {
        obj->Timer = NEXT_STEP_DELAY;
    } else {
        obj->CurAction = ACTION_AFTER_STEPS;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battle_objectThreeStepDelayUpdate(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    update_three_step_delay(R3, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── sub_80BADB4 ── */
static u32 flag_operand(bool carry, bool overflow) {
    return (carry << 31) | ((carry ^ overflow) << 30);
}

/* Timed phase of a battle object's action: runs for 20 frames, changes the animation when 5 frames
 * remain, then moves on to action 0x18. */
void run_timed_phase(BattleObject *obj, bool carry, bool overflow, u32 *cv_operand) {
    enum { PHASE_FRAMES = 20, ANIM_CHANGE_TIME = 5, ENDING_ANIM = 8, NEXT_ACTION_sub_80BADB4 = 0x18 };

    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->Timer = PHASE_FRAMES;
        *cv_operand = flag_operand(carry, overflow);
        return;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    *cv_operand = flag_operand(true, false);

    if (timer == ANIM_CHANGE_TIME) {
        obj->CurAnim = ENDING_ANIM;
        return;
    }
    if (timer > 0) {
        return;
    }

    /* Time is up: switch action and reset its phase. */
    obj->CurAction = NEXT_ACTION_sub_80BADB4;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* sub_80BADB4: battle object -> result, flags */
Next sub_80BADB4(void) {
    u32 cv_operand;
    run_timed_phase(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG(), &cv_operand);
    RETURN_TO_CALLER();
}

/* ── battle_objStateBriefAnimThenDestroy ── */
void teardown_run(u32 kind, u32 slot, u32 entry_r5);

enum {
    TEARDOWN_KIND = 2,      /* selects the teardown handler sub-table */
    TEARDOWN_NAME_ID = 0x10 /* name ID whose teardown handler is run */
};

/* Object state: play animation 4 for two frames, then tear the object down and switch it
 * to the destroy state.
 * Returns the timer value while starting or counting down, and the destroy state on the
 * final tick. *extra changes only on the first frame (the phase marker) and on teardown
 * (the address of the collision data). */
u32 brief_anim_then_destroy(BattleObject *obj, u32 *extra) {
    if (obj->PhaseInitialized == 0) {
        /* first frame: start the animation and its timer */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = CUR_ANIM_DESPAWN;
        obj->Timer = BATTLE_OBJECT_TIMER_BRIEF_WAIT;
        *extra = BATTLE_OBJECT_PHASE_INITIALIZED;
        return BATTLE_OBJECT_TIMER_BRIEF_WAIT;
    }

    u32 old_timer = obj->Timer;
    u32 timer = old_timer - 1;
    obj->Timer = timer;
    if (old_timer > 1) {
        return timer; /* still animating */
    }

    /* time is up: run the name-specific teardown, disable collision, destroy */
    teardown_run(TEARDOWN_KIND, TEARDOWN_NAME_ID, (uintptr_t)obj);
    CollisionData *collision = obj->CollisionDataPtr;
    collision->Enabled = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    *extra = (uintptr_t)collision;
    return CUR_STATE_DESTROY;
}

/* battle_objStateBriefAnimThenDestroy(r5 = battle object) */
Next battle_objStateBriefAnimThenDestroy(void) {
    u32 second = R1;
    brief_anim_then_destroy(G(BattleObject, R5), &second);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildOnPanel_80BAE16 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object type 0x10 in the type 1 (battle object) pool. */
#define CHILD_OBJECT_INDEX_sub_80BAE16 0x10

/* Spawn a battle object belonging to `parent`, give it the panel, element,
 * alliance, facing and damage, and enable its collision data.
 * The spawner takes panel_y, element and z as its x, y and z arguments.
 * Returns the new object, or 0 if the pool had no free slot. */
BattleObject *spawn_child_object_sub_80BAE16(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params,
                                             BattleObject *parent, u32 damage, CollisionData *collision) {
    SpawnedBattleObject spawned = spawn_type1(CHILD_OBJECT_INDEX_sub_80BAE16, panel_y, element, z, params);

    if (spawned.object != NULL) {
        /* spawn_type1 returns the object as a u32 address: this cast stays until its result is typed BattleObject * */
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

/* battleObject_spawnChildOnPanel_80BAE16(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = params,
 *             r5 = parent object, r6 = damage, r7 = collision data) -> r0 = new object or 0 */
Next battleObject_spawnChildOnPanel_80BAE16(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_child_object_sub_80BAE16(R0, R1, R2, R3, R4, G(BattleObject, parent), R6,
                                                        G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_collectPanelsByAllianceMask ── */
u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);

/* Collect the panels matching the object's alliance mask, excluding the panel it
 * is currently on, into the object's panel list.  Returns how many were found. */
u32 collect_panels_by_alliance(BattleObject *object) {
    u32 required_flags = off_80BAE58[object->Alliance];
    u32 forbidden_flags = 0;
    u8 *panel_list = &object->ExtraByte64; /* the list starts in the object's extra data */

    return get_other_panels_filtered(required_flags, forbidden_flags, object, panel_list);
}

/* battle_collectPanelsByAllianceMask(r5 = battle object) -> r0 = number of panels collected */
Next battle_collectPanelsByAllianceMask(void) {
    R0 = collect_panels_by_alliance(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyCollectedPanelEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnObject8dResult spawn_object_8d(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *owner, u32 damage);
/* generated wrapper: battle_spawnObject8dAtPanelWithDamage calls its typed function spawn_object_8d directly (C values, no guest registers) */
static inline void call_battle_spawnObject8dAtPanelWithDamage(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                              u32 spawnParams, BattleObject *owner, u32 damage) {
    spawn_object_8d(panelX, panelY, element, spawnZ, spawnParams, owner, damage);
}

enum {
    PANEL_X_MASK_battle_applyCollectedPanelEntry =
        7 /* a collected-panel byte holds panel X in its low bits, panel Y in its high nibble */
};

/* Spawn an object8d, carrying this object's damage, on the panel stored at
 * position `index` of its collected-panel list. */
void apply_collected_panel_entry(u32 index, u32 spawn_z, BattleObject *object) {
    /* the list is one byte per panel, starting at the object's extra data */
    u32 panel = (&object->ExtraByte64)[index];
    u32 panel_x = panel & PANEL_X_MASK_battle_applyCollectedPanelEntry;
    u32 panel_y = panel >> 4;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    call_battle_spawnObject8dAtPanelWithDamage(panel_x, panel_y, 1, spawn_z, 1, object, damage);
}

/* battle_applyCollectedPanelEntry(r0 = list index, r3 = passed through to the spawn, r5 = object) */
Next battle_applyCollectedPanelEntry(void) {
    /* r4 and r6 double as arguments of the spawn call, but the caller's values must survive */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    apply_collected_panel_entry(R0, R3, G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_breakFrontPanels ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 object_panelSolidBits(u32 object, u32 position);
PanelBreakEffectRegs spawn_panel_break_effect(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                              BattleObject *parent, u32 damage);
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);

enum {
    PANEL_BREAK_EFFECT_ELEMENT = 2,
    PANEL_BREAK_EFFECT_SPAWN_ARG3 = 0x10000,
    PANEL_BREAK_EFFECT_SPAWN_ARG4 = 0x11E00,
    BROKEN_PANEL_TYPE = 7
};

/* Break the column of three panels directly in front of the battle object (rows PanelY-1 to PanelY+1).
 * The break effect is spawned for every row, but only solid panels change type. */
void break_front_panels(BattleObject *obj_addr, BattleObject *obj) {
    for (s32 row_offset = -1; row_offset <= 1; row_offset++) {
        u32 panel_x = front_direction_of(obj_addr).facing_multiplier + obj->PanelX;
        u32 panel_y = obj->PanelY + row_offset;

        spawn_panel_break_effect(panel_x, panel_y, PANEL_BREAK_EFFECT_ELEMENT, PANEL_BREAK_EFFECT_SPAWN_ARG3,
                                 PANEL_BREAK_EFFECT_SPAWN_ARG4, obj_addr, obj->DamageAndStaminaDamageCounterDisabler);

        if (object_panelSolidBits(panel_x, panel_y) != 0) {
            set_panel_type_object_setPanelType(panel_x, panel_y, BROKEN_PANEL_TYPE);
        }
    }
}

/* The callees can leave the preserved registers changed, so those are put back afterwards. */
Next battle_breakFrontPanels(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    break_front_panels(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectSpawnStepEffect ── */
/* Panels in one row of the battle field; a front direction (+1/-1) is scaled by this. */
#define PANEL_COLUMNS 3

/* Third argument battleObject_spawnType3ObjectB8_80DC4B8 receives for every step effect. The original passes the
 * literal 3 here; its exact meaning is not yet known. */
#define STEP_EFFECT_SPAWN_MODE 3

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_objectSpawnStepEffect(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* the values battleObject_spawnType3ObjectB8_80DC4B8 leaves in its return registers, in order; not read here */
void spawn_object_b8(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                     u32 damageWord);
/* generated wrapper: battleObject_spawnType3ObjectB8_80DC4B8 calls its typed function spawn_object_b8 directly (C values, no guest registers) */
static inline void call_sub_80DC4B8(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damageWord) {
    spawn_object_b8(panelX, panelY, element, spawnZ, spawnParams, parent, damageWord);
}

/* Spawn the effect an object leaves when it steps, via battleObject_spawnType3ObjectB8_80DC4B8.
 * effect: passed on as effect + 1 and as effect.
 * stepIndex: passed through to battleObject_spawnType3ObjectB8_80DC4B8 unchanged. */
void spawn_step_effect(u32 effect, u32 stepIndex, BattleObject *object) {
    /* the wrappers take the object's guest address as a number */
    BattleObject *objectAddr = object;
    u32 frontDirection = call_object_getFrontDirection_battle_objectSpawnStepEffect(objectAddr);

    /* front direction scaled to the panel columns, offset from the object's column */
    u32 position = frontDirection * PANEL_COLUMNS + object->PanelX;
    u32 damageWord = object->DamageAndStaminaDamageCounterDisabler;

    call_sub_80DC4B8(position, effect + 1, STEP_EFFECT_SPAWN_MODE, stepIndex, effect, objectAddr, damageWord);
}

/* battle_objectSpawnStepEffect(r0 = effect, r3 = step index, r5 = battle object)
 * r1, r2, r3 and r5 are left as battleObject_spawnType3ObjectB8_80DC4B8 returns them. */
Next battle_objectSpawnStepEffect(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    spawn_step_effect(R0, R3, G(BattleObject, R5));
    R4 = savedR4; /* the original preserves r4 and r6 across the call */
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelAheadIfSolid_80BAEDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80BAEDC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 object_panelSolidBits_with_checked_index(u32 object, u32 position, u32 *checked_index);

ElementPanelSpawn spawn_element_panel_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                             u32 parentAddr, BattleObject *parent, u32 damage);
/* generated wrapper: battle_spawnElementPanelObject calls its typed function spawn_element_panel_object directly (C values, no guest registers) */
static inline u32 call_battle_spawnElementPanelObject(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                                      BattleObject *r5, u32 damage) {
    return spawn_element_panel_object(panelX, panelY, element, spawnArg3, spawnArg4, (u32)(uintptr_t)r5, r5, damage)
        .object;
}

/* Element argument passed to the panel object spawned by battle_spawnPanelAheadIfSolid_80BAEDC */
#define SPAWNED_PANEL_ELEMENT 4

/* Spawn an element panel object (distance + 1) panels in front of the object,
 * but only if that panel is solid. Returns the spawned object, or 0.
 * object_addr is the object as passed on to the callees; object is the same
 * object, whose panel position and damage are read. */
u32 spawn_element_panel_ahead(u32 distance, BattleObject *object_addr, BattleObject *object) {
    u32 columns_ahead = distance + 1;
    u32 panel_x = call_object_getFrontDirection_sub_80BAEDC(object_addr) * columns_ahead + object->PanelX;
    u32 panel_y = object->PanelY;

    u32 checked_index = 0;
    u32 solid_bits = object_panelSolidBits_with_checked_index(panel_x, panel_y, &checked_index);
    if (solid_bits == 0) {
        return 0;
    }

    u32 damage = object->DamageAndStaminaDamageCounterDisabler;
    return call_battle_spawnElementPanelObject(panel_x, panel_y, SPAWNED_PANEL_ELEMENT, checked_index, columns_ahead,
                                               object_addr, damage);
}

/* Adapter: takes the distance minus one and the battle object, returns the spawned
 * object (or 0); the saved registers are restored as before. */
Next battle_spawnPanelAheadIfSolid_80BAEDC(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 result = spawn_element_panel_ahead(R0, G(BattleObject, R5), G(BattleObject, R5));
    R0 = result;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_changeAllSolidPanelsEffect_80BAF06 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_panelSolidBits(u32 object, u32 position);
/* generated wrapper: object_isPanelSolid calls its typed function object_panelSolidBits directly (C values, no guest registers) */
static inline u32 call_object_isPanelSolid_sub_80BAF06(u32 object, u32 position) {
    return object_panelSolidBits(object, position);
}

u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    FIRST_PANEL_X = 1,
    LAST_PANEL_X = 6,
    FIRST_PANEL_Y = 1,
    LAST_PANEL_Y = 3,
    NEW_PANEL_TYPE = 6,
    EFFECT_HEIGHT = 8,
    EFFECT_PARAMS = 0x00050002
};

/* Turn every solid panel of the field into panel type 6, with an effect on each one. */
void change_all_solid_panels(void) {
    for (s32 x = FIRST_PANEL_X; x <= LAST_PANEL_X; x++) {
        for (s32 y = FIRST_PANEL_Y; y <= LAST_PANEL_Y; y++) {
            if (call_object_isPanelSolid_sub_80BAF06(x, y) == 0) {
                continue;
            }

            set_panel_type_object_setPanelType(x, y, NEW_PANEL_TYPE);

            PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(x, y);
            spawn_effect_object_0(pos.x, pos.y, EFFECT_HEIGHT, EFFECT_PARAMS);
        }
    }
}

/* Adapter: the registers the callees may change internally are restored afterwards;
 * the third argument register is left as the callees leave it. */
Next battle_changeAllSolidPanelsEffect_80BAF06(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    change_all_solid_panels();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
