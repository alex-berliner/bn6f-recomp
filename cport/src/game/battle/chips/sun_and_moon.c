/*
 * battle/chips/sun_and_moon.c
 * The SunMoon program advance.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x24_80BF260 ── */
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);
void init_battle_object_sub_80BF284(BattleObject *object);
void dispatch_object_action_update(BattleObject *object);
void clear_extra_flag_and_free(BattleObject *object);

/* Per-frame update of this battle object: run the handler for its current state
 * (initialise, action update, or free the object), then update its sprite. */
static void update_object_t1_0x24_80BF260(BattleObject *object, u32 palette_record, u32 frame_data,
                                          u32 carry_overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_sub_80BF284(object);
        break;
    case CUR_STATE_UPDATE:
        dispatch_object_action_update(object);
        break;
    case CUR_STATE_DESTROY:
        clear_extra_flag_and_free(object);
        break;
    default:
        break; /* no such state: outside the handler table */
    }
    update_object_sprite_frame(object, palette_record, frame_data, carry_overflow);
}

/* t1_0x24_80BF260(r5 = battle object) */
Next t1_0x24_80BF260(void) {
    u32 object = R5;
    update_object_t1_0x24_80BF260(G(BattleObject, R5), R2, R3,
                                  ((u32)CARRY_FLAG() << 31) | ((u32)(CARRY_FLAG() != OVERFLOW_FLAG()) << 30));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sub_80BF284 ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
void dispatch_object_action_update(BattleObject *object);

enum {
    SPRITE_CATEGORY = 0x0C,
    SPRITE_INDEX = 0x64,
    SPRITE_LOAD_FLAGS_sub_80BF284 = 0x80,
    SPAWN_Z = 0x400000, /* 64.0 in 16.16 fixed point */
};

/* First-frame setup of a battle object: load its sprite, face it the right way,
 * place it above its panel, then enter the update state and run it once.
 * The three caller values are only saved and restored by the temporary sprite load. */
void init_battle_object_sub_80BF284(BattleObject *self) {
    sprite_decompress_temp(SPRITE_CATEGORY, SPRITE_INDEX);
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_sub_80BF284, SPRITE_CATEGORY, SPRITE_INDEX, (ObjectHeader *)self);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)self);

    set_sprite_shadow_flags((ObjectHeader *)self);

    /* Start animation 0; the mismatched copy makes the animation get reloaded. */
    self->CurAnim = 0;
    self->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    u32 flipped = read_object_flip(self).flipped;
    set_sprite_flip_sprite_setFlip(flipped, (uintptr_t)self);
    set_coordinates_from_panels(self);

    self->ZCoord = SPAWN_Z;
    self->Flags |= OBJECT_FLAG_VISIBLE;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    dispatch_object_action_update(self);
}

/* sub_80BF284(r5 = battle object); r4 to r7 are preserved. */
Next sub_80BF284(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    init_battle_object_sub_80BF284(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectActionUpdate ── */
/* the handlers of off_80BF2E4 (typed functions, called directly) */
SfxWaitResult play_sfx_and_wait(BattleObject *object, u32 sound_argument);
void run_current_phase_sub_80BF324(BattleObject *object);
void run_object_phase_sub_80BF3B0(BattleObject *obj, u32 soundContext);
void run_current_phase_sub_80BF44A(BattleObject *object);
void run_current_phase_battle_objectRunPhaseHandler(u32 sound_param, BattleObject *object);
void run_object_phase_sub_80BF56A(BattleObject *object);
/* Selectors of off_80BF2E4 (a byte offset; the ROM words, in order: 0x080bf2fd, 0x080bf325, 0x080bf3b1, 0x080bf44b, 0x080bf4d1, 0x080bf56b). */
enum {
    RUN_OBJECT_PLAY_SFX_AND_WAIT = 0,
    RUN_BATTLE_OBJECT_RUN_TWO_ENTRY_PHASE_HANDLER_80BF324 = 4,
    RUN_BATTLE_OBJECT_DISPATCH_PHASE3_TO4_HANDLER_80BF3B0 = 8,
    RUN_BATTLE_OBJECT_RUN_CURRENT_PHASE_HANDLER_80BF44A = 12,
    RUN_BATTLE_OBJECT_RUN_PHASE_HANDLER = 16,
    RUN_BATTLE_OBJECT_DISPATCH_PHASE_HANDLER_80BF56A = 20,
};

/* Run this frame's update for the battle object's current action. */
void dispatch_object_action_update(BattleObject *object) {
    /* CurAction is stored as a byte offset into the handler table (0, 4, 8, ...). */
    u32 action = object->CurAction;

    switch (action) {
    case RUN_OBJECT_PLAY_SFX_AND_WAIT:
        play_sfx_and_wait(object, 0);
        break;
    case RUN_BATTLE_OBJECT_RUN_TWO_ENTRY_PHASE_HANDLER_80BF324:
        run_current_phase_sub_80BF324(object);
        break;
    case RUN_BATTLE_OBJECT_DISPATCH_PHASE3_TO4_HANDLER_80BF3B0:
        run_object_phase_sub_80BF3B0(object, 0);
        break;
    case RUN_BATTLE_OBJECT_RUN_CURRENT_PHASE_HANDLER_80BF44A:
        run_current_phase_sub_80BF44A(object);
        break;
    case RUN_BATTLE_OBJECT_RUN_PHASE_HANDLER:
        run_current_phase_battle_objectRunPhaseHandler(0, object);
        break;
    case RUN_BATTLE_OBJECT_DISPATCH_PHASE_HANDLER_80BF56A:
        run_object_phase_sub_80BF56A(object);
        break;
    default: /* out of domain: byte offset 24 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battle_dispatchObjectActionUpdate(r5 = battle object) */
Next battle_dispatchObjectActionUpdate(void) {
    dispatch_object_action_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_playSfxAndWait ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_playSfxAndWait(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum { SFX_WAIT_START = 0x94 };

/* Play the sound once, then wait one second before switching actions. */
SfxWaitResult play_sfx_and_wait(BattleObject *object, u32 sound_argument) {
    SfxWaitResult result;

    if (object->PhaseInitialized == 0) {
        call_PlaySoundEffect_object_playSfxAndWait(SFX_WAIT_START, sound_argument);
        object->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.old_timer = object->Timer;
    result.frames_left = result.old_timer - 1;
    object->Timer = result.frames_left;

    /* Reset the phase when the wait ends. */
    if ((s32)result.frames_left <= 0) {
        object->CurAction = CUR_ACTION_WAIT_ANIM;
        object->CurPhaseAndPhaseInitialized = 0;
        result.frames_left = 0;
    }

    return result;
}

Next object_playSfxAndWait(void) {
    SfxWaitResult result = play_sfx_and_wait(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_runTwoEntryPhaseHandler_80BF324 ── */
/* the handlers of off_80BF338 (typed functions, called directly) */
PanelEffectTick update_repeating_panel_effect(BattleObject *obj);
TimedWaitResult_battle_objTimedWait tick_timed_wait(BattleObject *obj);
/* Selectors of off_80BF338 (a byte offset; the ROM words, in order: 0x080bf341, 0x080bf38b). */
enum {
    RUN_BATTLE_OBJECT_TICK_REPEATING_PANEL_EFFECT_80BF340 = 0,
    RUN_BATTLE_OBJ_TIMED_WAIT = 4,
};

/* Run the handler for the battle object's current phase.
 * CurPhase is a byte offset into the two-entry handler table (0 or 4). */
void run_current_phase_sub_80BF324(BattleObject *object) {
    u32 phase = object->CurPhase;

    switch (phase) {
    case RUN_BATTLE_OBJECT_TICK_REPEATING_PANEL_EFFECT_80BF340:
        update_repeating_panel_effect(object);
        break;
    case RUN_BATTLE_OBJ_TIMED_WAIT:
        tick_timed_wait(object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battleObject_runTwoEntryPhaseHandler_80BF324(r5 = battle object); registers and flags are left as the handler sets them */
Next battleObject_runTwoEntryPhaseHandler_80BF324(void) {
    run_current_phase_sub_80BF324(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickRepeatingPanelEffect_80BF340 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void spawn_child_object_sub_80DC0C0(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    const BattleObject *parent, u32 damage);
/* generated wrapper: battleObject_spawnType3ChildAtPanel_80DC0C0 calls its typed function spawn_child_object_sub_80DC0C0 directly (C values, no guest registers) */
static inline void call_sub_80DC0C0(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damage) {
    spawn_child_object_sub_80DC0C0(panelX, panelY, element, spawnZ, spawnParams, parent, damage);
}

enum {
    PANEL_EFFECT_BASE_DAMAGE = 50 /* damage of each spawned effect, before the parent's damage flags */
};

/* Battle object phase: every 15 frames (starting on the first), spawn a child effect on the object's panel.
 * When the repeat count runs out, move on to the teardown phase. */
PanelEffectTick update_repeating_panel_effect(BattleObject *obj) {
    u32 timer;
    u32 repeatsLeft;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = CUR_ANIM_SETTLE;
        obj->Timer = 0;
        obj->Timer2 = BATTLE_OBJ_TIMER2_PANEL_EFFECT_REPEAT; /* number of repeats */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* wait for the delay between repeats */
    timer = obj->Timer;
    obj->Timer = timer - 1;
    if ((s32)(timer - 1) > 0) {
        PanelEffectTick waiting = {timer - 1, timer};
        return waiting;
    }
    obj->Timer = BATTLE_OBJECT_TIMER_FIFTEEN_FRAME_WAIT;

    {
        u32 panelX = obj->PanelX;
        u32 panelY = obj->PanelY;
        /* the child keeps the damage flags of this object */
        u32 damage = PANEL_EFFECT_BASE_DAMAGE +
                     (obj->Damage & (DAMAGE_ERASECROSS_SKULL_HIT | DAMAGE_UNINSTALL | DAMAGE_PARALYZE | DAMAGE_DOUBLE));
        u32 z = obj->ZCoord;

        call_sub_80DC0C0(panelX, panelY, 1, z, 0, obj, damage);
    }

    repeatsLeft = obj->Timer2;
    obj->Timer2 = repeatsLeft - 1;
    if ((s32)(repeatsLeft - 1) <= 0) {
        /* all repeats done: teardown phase, not yet initialized */
        PanelEffectTick finished = {BATTLE_OBJ_PHASE_TEARDOWN, repeatsLeft};
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
        return finished;
    }
    {
        PanelEffectTick repeating = {repeatsLeft - 1, repeatsLeft};
        return repeating;
    }
}

/* battleObject_tickRepeatingPanelEffect_80BF340(r5 = battle object) */
Next battleObject_tickRepeatingPanelEffect_80BF340(void) {
    update_repeating_panel_effect(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objTimedWait ── */
/* Wait length in frames, and the values this routine stores in the object. */
enum {
    TIMED_WAIT_FRAMES_battle_objTimedWait = 0x1E,
    TIMED_WAIT_ANIM_battle_objTimedWait = 1,
    TIMED_WAIT_NEXT_ACTION_battle_objTimedWait = 8
};

/* Battle object action: hold an animation for a fixed number of frames, then
 * switch to the next action with its phase state reset. */
TimedWaitResult_battle_objTimedWait tick_timed_wait(BattleObject *obj) {
    TimedWaitResult_battle_objTimedWait result;
    u32 framesLeft;

    /* first frame: start the animation and the countdown */
    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = TIMED_WAIT_ANIM_battle_objTimedWait;
        obj->Timer = TIMED_WAIT_FRAMES_battle_objTimedWait;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.timerBefore = obj->Timer;
    framesLeft = result.timerBefore - 1;
    obj->Timer = framesLeft;

    if ((s32)framesLeft > 0) {
        result.framesRemaining = framesLeft;
    } else {
        obj->CurAction = TIMED_WAIT_NEXT_ACTION_battle_objTimedWait;
        obj->CurPhaseAndPhaseInitialized = 0;
        result.framesRemaining = 0;
    }
    return result;
}

/* battle object (battle object pointer) -> result register, flags */
Next battle_objTimedWait(void) {
    TimedWaitResult_battle_objTimedWait wait = tick_timed_wait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhase3To4Handler_80BF3B0 ── */
/* the handlers of off_80BF3C4 (typed functions, called directly) */
void update_phase3_to_4_transition(ObjectHeader *objAddr, BattleObject *obj, u32 soundContext);
void tick_wait_then_change_action_sub_80BF428(BattleObject *object, u32 *timerBeforeTick);
/* Selectors of off_80BF3C4 (a byte offset; the ROM words, in order: 0x080bf3cd, 0x080bf429). */
enum {
    RUN_BATTLE_OBJ_PHASE3_TO4_TRANSITION = 0,
    RUN_SUB_80BF428 = 4,
};

/* Run the handler for the battle object's current phase.
 * CurPhase is a byte offset into the pointer table:
 *   0: battle_objPhase3To4Transition
 *   4: sub_80BF428 */
void run_object_phase_sub_80BF3B0(BattleObject *obj, u32 soundContext) {
    u32 phase = obj->CurPhase;

    switch (phase) {
    case RUN_BATTLE_OBJ_PHASE3_TO4_TRANSITION:
        update_phase3_to_4_transition((ObjectHeader *)obj, obj, soundContext);
        break;
    case RUN_SUB_80BF428: {
        u32 timerBeforeTick;
        tick_wait_then_change_action_sub_80BF428(obj, &timerBeforeTick);
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battleObject_dispatchPhase3To4Handler_80BF3B0(r5 = battle object) */
Next battleObject_dispatchPhase3To4Handler_80BF3B0(void) {
    run_object_phase_sub_80BF3B0(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objPhase3To4Transition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_objPhase3To4Transition(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

BlinkState set_blink_palette(s32 timer, ObjectHeader *sprite);
/* generated wrapper: sprite_setBlinkPalette calls its typed function set_blink_palette directly (C values, no guest registers) */
static inline void call_sprite_setBlinkPalette(u32 r0, ObjectHeader *sprite) {
    set_blink_palette((s32)r0, sprite);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
typedef struct {
    bool c;
    bool v;
} call_sprite_setPalette_result_battle_objPhase3To4Transition;
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline call_sprite_setPalette_result_battle_objPhase3To4Transition
call_sprite_setPalette_battle_objPhase3To4Transition(u32 palette, ObjectHeader *header) {
    u32 result = set_sprite_palette(palette, header);
    return (call_sprite_setPalette_result_battle_objPhase3To4Transition){
        (u32)result + (u32)(u32)(uintptr_t)header < (u32)result,
        ((~((u32)result ^ (u32)(u32)(uintptr_t)header) & ((u32)result ^ ((u32)result + (u32)(u32)(uintptr_t)header))) >>
         31) != 0};
}

enum {
    TRANSITION_ANIM = 1,
    TRANSITION_FRAMES = 30,
    TRANSITION_SOUND = 0x110,
    TRANSITION_PALETTE = 4,
    NEXT_PHASE_AND_UNINITIALIZED = 4,
};

static const u32 sCmpLhsForCV[4] = {0, 0, 0x7FFFFFFF, 0x80000000};
static const u32 sCmpRhsForCV[4] = {1, 0, 0xFFFFFFFF, 1};

/* Blink the object for 30 frames, then give it palette 4 and advance to phase 4.
 * objAddr is the object's guest address (needed by the sprite calls); obj is the same object. */
void update_phase3_to_4_transition(ObjectHeader *objAddr, BattleObject *obj, u32 soundContext) {
    s32 framesLeft;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = TRANSITION_ANIM;
        obj->Timer = TRANSITION_FRAMES;
        call_PlaySoundEffect_battle_objPhase3To4Transition(TRANSITION_SOUND, soundContext);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    call_sprite_setBlinkPalette(obj->Timer, objAddr);

    framesLeft = obj->Timer - 1;
    obj->Timer = framesLeft;

    if (framesLeft > 0) {
    } else {
        call_sprite_setPalette_battle_objPhase3To4Transition(TRANSITION_PALETTE, objAddr);

        obj->CurPhaseAndPhaseInitialized = NEXT_PHASE_AND_UNINITIALIZED;
    }
}

/* battle_objPhase3To4Transition: the battle object and the sound context come in as arguments. */
Next battle_objPhase3To4Transition(void) {
    update_phase3_to_4_transition(G(ObjectHeader, R5), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── sprite_setBlinkPalette ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_setBlinkPalette(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

/* Palette selected during the "on" phase of the blink (0 is the normal one). */
#define BLINK_PALETTE 4

/* Blink timing: above this timer value the blink runs on the slower bit. */
enum {
    BLINK_TIMER_SLOW_LIMIT = 20,
    BLINK_MASK_TWO_TICKS = 2, /* timer bit that toggles every 2 ticks */
    BLINK_MASK_FOUR_TICKS = 4 /* timer bit that toggles every 4 ticks */
};

/* Blink a sprite's palette according to a timer: it alternates between the
 * normal and blink palettes every 2 ticks while more than 20 ticks are on the
 * timer, and every 4 ticks from 20 downwards.
 * (The original also tests for timer <= 10, but only on the > 20 path, so that
 * case never happens.) */
BlinkState set_blink_palette(s32 timer, ObjectHeader *sprite) {
    BlinkState state;

    state.blinkMask = (timer > BLINK_TIMER_SLOW_LIMIT) ? BLINK_MASK_TWO_TICKS : BLINK_MASK_FOUR_TICKS;
    state.palette = (timer & state.blinkMask) ? BLINK_PALETTE : 0;
    call_sprite_setPalette_sprite_setBlinkPalette(state.palette, sprite);
    return state;
}

Next sprite_setBlinkPalette(void) {
    BlinkState state = set_blink_palette((s32)R0, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80BF428 ── */
/* Count down a 30-frame wait. The first call arms the timer; when it runs out, the object switches to
 * action 0xC with its phase state reset. *timerBeforeTick receives the timer value this frame's tick
 * started from. */
void tick_wait_then_change_action_sub_80BF428(BattleObject *object, u32 *timerBeforeTick) {
    u32 timer;
    s32 remaining;

    if (object->PhaseInitialized == 0) {
        object->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    timer = object->Timer;
    *timerBeforeTick = timer;
    remaining = timer - 1;
    object->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    object->CurAction = CUR_ACTION_WAIT_TIMER;
    object->CurPhaseAndPhaseInitialized = 0;
}

Next sub_80BF428(void) {
    u32 timerBeforeTick;

    tick_wait_then_change_action_sub_80BF428(G(BattleObject, R5), &timerBeforeTick);
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurrentPhaseHandler_80BF44A ── */
/* the handlers of off_80BF45C (typed functions, called directly) */
SpawnT3b6PhaseResult tick_spawn_t3b6_phase(ObjectHeader *header, BattleObject *obj);
IntroDelayTick tick_intro_delay(BattleObject *obj, ObjectHeader *objAddr);
/* Selectors of off_80BF45C (a byte offset; the ROM words, in order: 0x080bf465, 0x080bf4a5). */
enum {
    RUN_OBJECT_PHASE100_SPAWN_T3B6 = 0,
    RUN_BATTLE_PHASE_INTRO_DELAY = 4,
};

/* Run the battle object's current phase: spawn (object_phase100SpawnT3b6) or
 * intro delay (battle_phaseIntroDelay). CurPhase is a byte offset into the handler table. */
void run_current_phase_sub_80BF44A(BattleObject *object) {
    u32 phase = object->CurPhase;

    switch (phase) {
    case RUN_OBJECT_PHASE100_SPAWN_T3B6:
        tick_spawn_t3b6_phase((ObjectHeader *)object, object);
        break;
    case RUN_BATTLE_PHASE_INTRO_DELAY:
        tick_intro_delay(object, (ObjectHeader *)object);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battleObject_runCurrentPhaseHandler_80BF44A(r5 = battle object); registers and flags are left as the phase handler sets them */
Next battleObject_runCurrentPhaseHandler_80BF44A(void) {
    u32 saved_r5 = R5;
    run_current_phase_sub_80BF44A(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_phase100SpawnT3b6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_object_phase100SpawnT3b6(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

u32 spawn_object_0xb6(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *parent, u32 damage);

/* Result of one tick of the spawn phase, as the callers see it. */

/* Spawn-phase constants. */
enum {
    SPAWN_T3B6_PARAM_BASE = 2, /* base damage value of the spawned object; the damage nibble is added to it */
    SPAWN_T3B6_NEXT_PHASE = 4  /* phase the object moves to when the wait timer runs out */
};

/* The new object's damage: the base value plus the top nibble of this object's damage. */
static u32 spawned_object_damage(const BattleObject *obj) {
    return SPAWN_T3B6_PARAM_BASE +
           (obj->Damage & (DAMAGE_ERASECROSS_SKULL_HIT | DAMAGE_UNINSTALL | DAMAGE_PARALYZE | DAMAGE_DOUBLE));
}

/* Phase 0x100 of a battle object: on the first tick, set up the pose and spawn the
 * type-3 0xB6 object on the object's panel; then wait 100 frames and move to the next phase. */
SpawnT3b6PhaseResult tick_spawn_t3b6_phase(ObjectHeader *header, BattleObject *obj) {
    SpawnT3b6PhaseResult result;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = BATTLE_OBJECT_TIMER_HUNDRED_FRAME_WAIT;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        call_sprite_setPalette_object_phase100SpawnT3b6(0, header);

        spawn_object_0xb6(obj->PanelX, obj->PanelY, 0, 0, 0, obj, spawned_object_damage(obj));

        /* PhaseInitialized value once the pose is set and the object spawned */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.timerBefore = obj->Timer;
    result.timerOrPhase = result.timerBefore - 1;
    obj->Timer = result.timerOrPhase;

    if ((s32)result.timerOrPhase <= 0) {
        /* Time is up: move to the next phase and clear its initialized flag. */
        result.timerOrPhase = SPAWN_T3B6_NEXT_PHASE;
        obj->CurPhaseAndPhaseInitialized = result.timerOrPhase;
    }
    return result;
}

/* object_phase100SpawnT3b6(battle object in R5) */
Next object_phase100SpawnT3b6(void) {
    u32 object = R5;
    /* The spawn routine also takes the new object's damage in R6, which its C prototype
     * does not carry: the base value plus the top nibble of this object's damage. */
    R6 = SPAWN_T3B6_PARAM_BASE + (G(BattleObject, object)->Damage &
                                  (DAMAGE_ERASECROSS_SKULL_HIT | DAMAGE_UNINSTALL | DAMAGE_PARALYZE | DAMAGE_DOUBLE));
    tick_spawn_t3b6_phase(G(ObjectHeader, object), G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_phaseIntroDelay ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_phaseIntroDelay(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

#define INTRO_DELAY_FRAMES       0x1e
#define INTRO_DELAY_ANIM         1
#define INTRO_DELAY_PALETTE      4
#define ACTION_AFTER_INTRO_DELAY 0x10

/* Intro delay phase of a battle object: on the first frame, start a 30-frame timer and set
 * the animation and palette. Then count down, and switch to the next action when it runs out. */
IntroDelayTick tick_intro_delay(BattleObject *obj, ObjectHeader *objAddr) {
    IntroDelayTick tick;

    if (obj->PhaseInitialized == 0) {
        obj->Timer = INTRO_DELAY_FRAMES;
        obj->CurAnim = INTRO_DELAY_ANIM;
        call_sprite_setPalette_battle_phaseIntroDelay(INTRO_DELAY_PALETTE, objAddr);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    tick.timerBefore = obj->Timer;
    tick.result = tick.timerBefore - 1;
    obj->Timer = tick.result;

    if (tick.timerBefore <= 1) {
        /* Delay over: change action and reset the phase state */
        obj->CurAction = ACTION_AFTER_INTRO_DELAY;
        tick.result = 0;
        obj->CurPhaseAndPhaseInitialized = tick.result;
    }
    return tick;
}

Next battle_phaseIntroDelay(void) {
    IntroDelayTick tick = tick_intro_delay(G(BattleObject, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectRunPhaseHandler ── */
FlashPhaseResult update_flash_phase(u32 soundParam, ObjectHeader *objectAddr, BattleObject *object);
void wait_phase_battle_waitPhase(BattleObject *obj, u32 *timerBefore);

/* CurPhase is a byte offset into the phase handler table. */
enum { PHASE_FLASH = 0, PHASE_WAIT_battle_objectRunPhaseHandler = 4 };

/* Run the handler for the battle object's current phase: flash the sprite, then wait. */
void run_current_phase_battle_objectRunPhaseHandler(u32 sound_param, BattleObject *object) {
    u32 timer_before; /* reported by the wait phase, not needed here */

    switch (object->CurPhase) {
    case PHASE_FLASH:
        update_flash_phase(sound_param, (ObjectHeader *)object, object);
        break;
    case PHASE_WAIT_battle_objectRunPhaseHandler:
        wait_phase_battle_waitPhase(object, &timer_before);
        break;
    default:
        break; /* past the two-entry table: out of domain */
    }
}

/* battle_objectRunPhaseHandler(r2 = sound parameter for the flash phase, r5 = battle object) */
Next battle_objectRunPhaseHandler(void) {
    run_current_phase_battle_objectRunPhaseHandler(R2, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runFlashPhase_80BF4EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* engine state the sound engine preserves; the caller ignores it */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80BF4EC(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* scratch values left by sprite_setFlashPalette; the caller ignores them */
FlashPaletteState set_flash_palette(s32 timer, ObjectHeader *object);
/* generated wrapper: sprite_setFlashPalette calls its typed function set_flash_palette directly (C values, no guest registers) */
static inline void call_sprite_setFlashPalette(u32 r0, ObjectHeader *object) {
    set_flash_palette((s32)r0, object);
}

/* storedPalette: the value sprite_setPalette returns (palette index it stored) */
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
typedef struct {
    bool c;
    bool v;
} call_sprite_setPalette_result_sub_80BF4EC;
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline call_sprite_setPalette_result_sub_80BF4EC call_sprite_setPalette_sub_80BF4EC(u32 palette,
                                                                                           ObjectHeader *header) {
    u32 result = set_sprite_palette(palette, header);
    return (call_sprite_setPalette_result_sub_80BF4EC){
        (u32)result + (u32)(u32)(uintptr_t)header < (u32)result,
        ((~((u32)result ^ (u32)(u32)(uintptr_t)header) & ((u32)result ^ ((u32)result + (u32)(u32)(uintptr_t)header))) >>
         31) != 0};
}

#define SOUND_FLASH_START      0x110 /* 0x11 + 0xFF */
#define FLASH_FRAMES           30
#define NEXT_PHASE_sub_80BF4EC 4
#define SIGNED_MIN_BITS        0x80000000u /* the s32 minimum, as unsigned bits */
#define SIGNED_MAX_BITS        0x7FFFFFFFu /* the s32 maximum, as unsigned bits */
#define NEG_ONE_BITS           0xFFFFFFFFu /* -1 as unsigned bits */

static void operands_for_carry_overflow_sub_80BF4EC(bool carry, bool overflow, FlashPhaseResult *result) {
    if (!overflow) {
        result->cmpLeft = carry ? 1 : 0;
        result->cmpRight = carry ? 0 : 1;
    } else if (carry) {
        result->cmpLeft = SIGNED_MIN_BITS;
        result->cmpRight = 1;
    } else {
        result->cmpLeft = SIGNED_MAX_BITS;
        result->cmpRight = NEG_ONE_BITS;
    }
}

/* Battle object phase: flash the sprite for 30 frames, then restore its normal
 * palette and advance to the next phase.
 * soundParam is passed through to PlaySoundEffect; objectAddr is the object's
 * guest address for the sprite calls; object is the same object's struct. */
FlashPhaseResult update_flash_phase(u32 soundParam, ObjectHeader *objectAddr, BattleObject *object) {
    FlashPhaseResult result;

    if (object->PhaseInitialized == 0) {
        object->CurAnim = 1;
        object->Timer = FLASH_FRAMES;
        call_PlaySoundEffect_sub_80BF4EC(SOUND_FLASH_START, soundParam);
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* the timer value doubles as the flash palette */
    call_sprite_setFlashPalette(object->Timer, objectAddr);

    u32 timer = object->Timer;
    s32 remaining = timer - 1;
    object->Timer = remaining;

    if (remaining > 0) {
        /* still flashing: flags are those of the countdown (timer - 1) */
        result.returnValue = remaining;
        result.cmpLeft = timer;
        result.cmpRight = 1;
        return result;
    }

    call_sprite_setPalette_result_sub_80BF4EC palette = call_sprite_setPalette_sub_80BF4EC(0, objectAddr);
    object->CurPhaseAndPhaseInitialized = NEXT_PHASE_sub_80BF4EC;

    result.returnValue = NEXT_PHASE_sub_80BF4EC;
    operands_for_carry_overflow_sub_80BF4EC(palette.c, palette.v, &result);
    return result;
}

Next battleObject_runFlashPhase_80BF4EC(void) {
    FlashPhaseResult result = update_flash_phase(R2, G(ObjectHeader, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_setFlashPalette ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_setFlashPalette(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

/* Flash timer thresholds, blink bits and the alternate palette. */
enum {
    FLASH_LATE_TIMER_MAX = 20, /* timer at or below this blinks on the late bit */
    FLASH_MID_TIMER_MAX = 10,  /* timer above this (and above the late limit) blinks on the mid bit */
    FLASH_LATE_BLINK_MASK = 4, /* blink bit for the late phase */
    FLASH_MID_BLINK_MASK = 2,  /* blink bit for the mid phase */
    FLASH_ALT_PALETTE = 4,     /* palette shown when the blink bit is clear */
};

/* Flash the sprite by switching between palette 4 and palette 0 based on the
 * flash timer: it toggles on bit 2 at 20 or below, and on bit 1 above 20. */
FlashPaletteState set_flash_palette(s32 timer, ObjectHeader *object) {
    FlashPaletteState state;

    if (timer <= FLASH_LATE_TIMER_MAX) {
        state.blinkMask = FLASH_LATE_BLINK_MASK;
    } else if (timer > FLASH_MID_TIMER_MAX) {
        state.blinkMask = FLASH_MID_BLINK_MASK;
    } else {
        state.blinkMask = 1; /* never reached; present in the original */
    }

    state.palette = (timer & state.blinkMask) ? 0 : FLASH_ALT_PALETTE;
    call_sprite_setPalette_sprite_setFlashPalette(state.palette, object);
    return state;
}

Next sprite_setFlashPalette(void) {
    FlashPaletteState state = set_flash_palette((s32)R0, G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitPhase ── */
enum { WAIT_PHASE_FRAMES = 0x1E, WAIT_PHASE_NEXT_ACTION = 0x14 };

/* Battle object wait phase: idle for 30 frames, then switch to the next action. *timerBefore receives
 * the timer value before this frame's tick (for the flags). */
void wait_phase_battle_waitPhase(BattleObject *obj, u32 *timerBefore) {
    u32 framesLeft;

    /* First frame: start the countdown */
    if (obj->PhaseInitialized == 0) {
        obj->Timer = WAIT_PHASE_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    *timerBefore = obj->Timer;
    framesLeft = *timerBefore - 1;
    obj->Timer = framesLeft;

    if ((s32)framesLeft > 0) {
        return;
    }

    /* Wait over: change action and reset the phase state */
    obj->CurAction = WAIT_PHASE_NEXT_ACTION;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next battle_waitPhase(void) {
    u32 timerBefore;

    wait_phase_battle_waitPhase(G(BattleObject, R5), &timerBefore);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhaseHandler_80BF56A ── */
/* the handlers of off_80BF57C (typed functions, called directly) */
ChaseResult chase_toward_enemy_panel(BattleObject *obj);
FallingImpactResult falling_impact_update(BattleObject *obj);
Wait60Result wait_60_then_destroy(BattleObject *object);
/* Selectors of off_80BF57C (a byte offset; the ROM words, in order: 0x080bf589, 0x080bf5e1, 0x080bf67f). */
enum {
    RUN_BATTLE_CHASE_TOWARD_ENEMY_PANEL_PHASE = 0,
    RUN_BATTLE_FALLING_IMPACT_OBJECT_UPDATE = 4,
    RUN_OBJECT_WAIT60_THEN_DESTROY = 8,
};

/* Run this battle object's current phase:
 * chase toward the enemy panel, falling impact, then wait 60 frames and destroy.
 * CurPhase is a byte offset into the handler table (0, 4, 8). */
void run_object_phase_sub_80BF56A(BattleObject *object) {
    u32 phase = object->CurPhase;

    switch (phase) {
    case RUN_BATTLE_CHASE_TOWARD_ENEMY_PANEL_PHASE:
        chase_toward_enemy_panel(object);
        break;
    case RUN_BATTLE_FALLING_IMPACT_OBJECT_UPDATE:
        falling_impact_update(object);
        break;
    case RUN_OBJECT_WAIT60_THEN_DESTROY:
        wait_60_then_destroy(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b500) */
        break;
    }
}

/* battleObject_dispatchPhaseHandler_80BF56A(R5 = battle object); results are whatever the phase handler leaves */
Next battleObject_dispatchPhaseHandler_80BF56A(void) {
    u32 saved_r4 = R4;
    run_object_phase_sub_80BF56A(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_chaseTowardEnemyPanelPhase ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    CHASE_SHAKE_MAGNITUDE = 1,
    CHASE_SHAKE_FRAMES = 0xA,
    CHASE_WARNING_FRAMES = 0xA, /* delay before the dash */
    CHASE_STEP_FRAMES = 0x10,   /* frames taken to reach the target panel */
    CHASE_COLUMNS_AHEAD = 3,
    CHASE_SOUND = 0x17F,
    CHASE_NEXT_PHASE = 4
};

/* Compare operands used to express a given carry and signed overflow. */
#define MOST_NEGATIVE_S32 0x80000000u
#define MOST_POSITIVE_S32 0x7FFFFFFFu
#define SMALL_MINUEND     2

/* Signed numerator / denominator, by the BIOS service. */
static u32 quotient_of(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* Pick compare operands that produce the given carry and overflow flags. */
static void operands_for_carry_overflow_battle_chaseTowardEnemyPanelPhase(bool carry, bool overflow, ChaseResult *out) {
    if (carry) {
        out->flagLhs = overflow ? MOST_NEGATIVE_S32 : SMALL_MINUEND;
        out->flagRhs = 1;
    } else {
        out->flagLhs = overflow ? MOST_POSITIVE_S32 : 0;
        out->flagRhs = -1;
    }
}

/* Chase phase: shake the camera as a warning, wait, then launch the object toward
 * the panel three columns ahead (toward the enemy) in its row, landing in 16 frames. */
ChaseResult chase_toward_enemy_panel(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        camera_initShakeEffect(CHASE_SHAKE_MAGNITUDE, CHASE_SHAKE_FRAMES);
        obj->Timer = CHASE_WARNING_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 timer = obj->Timer;
    u32 timeLeft = timer - 1;
    obj->Timer = timeLeft;
    if ((s32)timeLeft > 0) {
        /* still winding up: the result value is the time left */
        ChaseResult waiting = {timeLeft};
        waiting.flagLhs = timer;
        waiting.flagRhs = 1;
        return waiting;
    }

    obj->Timer = CHASE_STEP_FRAMES;

    u32 columnOffset = get_alliance_direction_object_getEnemyDirection(obj).direction * CHASE_COLUMNS_AHEAD;
    u32 targetColumn = columnOffset + obj->PanelX;
    u32 targetRow = obj->PanelY;
    u32 targetX = panel_to_screen_coords(targetColumn, targetRow).x;

    u32 currentX = obj->XCoord;
    obj->XVelocity = quotient_of(targetX - currentX, CHASE_STEP_FRAMES);

    u32 height = obj->ZCoord;
    obj->ZVelocity = quotient_of(0 - height, CHASE_STEP_FRAMES);

    /* the current X position goes along as the sound parameter */
    SoundQueueFlags sound = play_sound_effect(CHASE_SOUND, currentX);
    u32 addend = sound.lhs;
    u32 other = sound.rhs;
    u32 sum = addend + other;
    bool carry = sum < addend;
    bool overflow = ((~(addend ^ other) & (addend ^ sum)) >> 31) != 0;

    obj->CurPhaseAndPhaseInitialized = CHASE_NEXT_PHASE;

    /* dash launched: the result value is the next phase */
    ChaseResult launched = {CHASE_NEXT_PHASE};
    operands_for_carry_overflow_battle_chaseTowardEnemyPanelPhase(carry, overflow, &launched);
    return launched;
}

Next battle_chaseTowardEnemyPanelPhase(void) {
    u32 object = R5;
    ChaseResult result = chase_toward_enemy_panel(G(BattleObject, object));
    R5 = object;
    R0 = result.r0;
    SET_FLAGS_CMP(result.flagLhs, result.flagRhs); /* C and V */
    SET_FLAGS_NZ(result.r0);                       /* N and Z */
    RETURN_TO_CALLER();
}

/* ── battle_fallingImpactObjectUpdate ── */
void set_coordinates_from_panels(BattleObject *battleObject);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
void crack_panels_with_offset_pattern(u32 panelX, u32 panelY, u32 patternIndex);
void spawn_panel_effects(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg,
                         PanelEffectsResult *result);
SpawnExtraOutcome spawn_with_extra_vars(u32 x, u32 y, u32 z, u32 params, u32 extra_vars);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    PANEL_PARAM_IMPACT_MASK = 0xF800010, /* panel status bits that call for a heavy impact */
    LANDING_HIDDEN_FLAG = 0x02,          /* object header flag cleared on landing */
    PHASE_LANDED = 8,

    LANDING_EFFECT_HEIGHT = 0x10 << 16, /* small effect is raised this far above the object */
    LANDING_EFFECT_PARAMS_battle_fallingImpactObjectUpdate = 0x12,

    IMPACT_SOUND = 0xC3,
    IMPACT_SOUND_PARAM = 0,
    IMPACT_SHAKE_MAGNITUDE_battle_fallingImpactObjectUpdate = 3,
    IMPACT_SHAKE_FRAMES_battle_fallingImpactObjectUpdate = 30,

    IMPACT_REGION_SPEC = 0xA05FF0F,
    IMPACT_REGION_ARG = 3, /* also handed on to the panel effects and extra-vars object */
    IMPACT_CRACK_PATTERN = 0xF,
    IMPACT_PANEL_EFFECT = 5,
    IMPACT_PANEL_EFFECT_SPEC_battle_fallingImpactObjectUpdate = 0xF,
    IMPACT_EXTRA_OBJECT_PARAMS = 0x11E00
};

/* Per-frame update of a falling object (e.g. a dropped block): move it each frame,
 * and when the timer runs out, land it. If the panel is "impact" type, play a thud,
 * shake the camera, crack the panels and spawn effects; otherwise spawn a small effect. */
FallingImpactResult falling_impact_update(BattleObject *obj) {
    if (--obj->Timer != 0) {
        /* Still falling: advance position and refresh panel data. */
        obj->XCoord += obj->XVelocity;
        obj->ZCoord += obj->ZVelocity;
        set_panels_from_object(obj);
        CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(obj);
        /* direction, vertical step, and the value the flags follow */
        return (FallingImpactResult){collision.direction, collision.delta_y, collision.direction};
    }

    /* Landed. */
    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;

    PanelLookup_object_getPanelParameters panel = find_panel_parameters(obj->PanelX, obj->PanelY);

    if ((panel.flags & PANEL_PARAM_IMPACT_MASK) == 0) {
        /* Ordinary panel: small effect at the object's position, raised a bit. */
        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord + LANDING_EFFECT_HEIGHT,
                              LANDING_EFFECT_PARAMS_battle_fallingImpactObjectUpdate);
    } else {
        play_sound_effect(IMPACT_SOUND, IMPACT_SOUND_PARAM);
        camera_initShakeEffect(IMPACT_SHAKE_MAGNITUDE_battle_fallingImpactObjectUpdate,
                               IMPACT_SHAKE_FRAMES_battle_fallingImpactObjectUpdate);

        spawn_dimming_region(obj->PanelX, obj->PanelY, 0, 0, IMPACT_REGION_SPEC, obj,
                             obj->DamageAndStaminaDamageCounterDisabler, IMPACT_REGION_ARG);

        crack_panels_with_offset_pattern(obj->PanelX, obj->PanelY, IMPACT_CRACK_PATTERN);

        PanelEffectsResult effects;
        spawn_panel_effects(obj->PanelX, obj->PanelY, IMPACT_PANEL_EFFECT,
                            IMPACT_PANEL_EFFECT_SPEC_battle_fallingImpactObjectUpdate, obj->Alliance, IMPACT_REGION_ARG,
                            &effects);

        /* The extra-vars object takes its position from what the panel effects call hands back. */
        spawn_with_extra_vars(effects.panelY, effects.effectOrRequired, effects.specOrForbidden,
                              IMPACT_EXTRA_OBJECT_PARAMS, IMPACT_REGION_ARG);
    }

    /* Switch to the landed phase and clear the header flag. */
    obj->CurPhaseAndPhaseInitialized = PHASE_LANDED;
    u32 flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;
    obj->Flags = flags;

    /* new header flags, the cleared bit, and the value the flags follow */
    return (FallingImpactResult){flags, LANDING_HIDDEN_FLAG, flags};
}

/* battle_fallingImpactObjectUpdate(r5 = object)
 * The original saves and restores r4, r6, r7 and keeps r5, so the adapter does the same. */
Next battle_fallingImpactObjectUpdate(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    FallingImpactResult res = falling_impact_update(G(BattleObject, R5));
    R0 = res.r0, R1 = res.r1;
    SET_FLAGS_NZ(res.flags_nz);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_wait60ThenDestroy ── */
/* Result of one countdown tick, with what the caller's flags depend on. */

/* Wait 60 frames, then switch the battle object to its destroy state. */
Wait60Result wait_60_then_destroy(BattleObject *object) {
    Wait60Result result;

    if (object->PhaseInitialized == 0) {
        object->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.timerBefore = object->Timer;
    result.framesLeftOrState = result.timerBefore - 1;
    object->Timer = result.framesLeftOrState;

    if ((s32)result.framesLeftOrState <= 0) {
        /* Time is up: this also resets the action, phase and phase-initialized bytes. */
        result.framesLeftOrState = CUR_STATE_DESTROY;
        object->CurStateActionPhaseAndPhaseInitialized = result.framesLeftOrState;
    }
    return result;
}

Next object_wait60ThenDestroy(void) {
    Wait60Result result = wait_60_then_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_clearExtraFlagAndFree ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_clearExtraFlagAndFree(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Despawn a battle object: if it has an extra-variables block, clear the flag
 * in its first byte, then release the object's memory slot. */
void clear_extra_flag_and_free(BattleObject *object) {
    u8 *extra_vars = object->ExtraBytes60;

    if (extra_vars != NULL) {
        *extra_vars = 0;
    }

    call_object_freeMemory_object_clearExtraFlagAndFree(object);
}

/* object_clearExtraFlagAndFree(r5 = battle object) */
Next object_clearExtraFlagAndFree(void) {
    clear_extra_flag_and_free(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnType1Object_0x24_80BF6AE ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWNED_OBJECT_INDEX_spawnType1Object_0x24_80BF6AE 0x24

/* Spawn type 1 object 0x24 on a panel, linked to its parent object.
 * It takes the parent's alliance and facing. If extraVars is non-null,
 * the byte it points to is set to 1 once the object exists.
 * Returns the new object, or 0 if there was no free slot. */
BattleObject *spawn_type1_object_24(u32 panelX, u32 panelY, u32 element, u32 z, u32 spawnParams, BattleObject *parent,
                                    u32 damage, u8 *extraVars) {
    SpawnedBattleObject spawned =
        spawn_type1(SPAWNED_OBJECT_INDEX_spawnType1Object_0x24_80BF6AE, panelY, element, z, spawnParams);

    if (spawned.object == NULL) {
        return spawned.object;
    }

    /* pointer field SpawnedBattleObject.object is still u32 */
    BattleObject *object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->RelatedObject1Ptr = parent;
    object->ExtraWord60 = (uintptr_t)extraVars;
    if (extraVars != 0) {
        *extraVars = 1;
    }

    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return spawned.object;
}

/* spawnType1Object_0x24_80BF6AE(r0 = panel X, r1 = panel Y, r2 = element, r3 = z,
 *     r4 = spawn params, r5 = parent, r6 = damage, r7 = extra vars) -> r0 = new object */
Next spawnType1Object_0x24_80BF6AE(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_type1_object_24(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(u8, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}
