/*
 * battle/chips/summon_black.c
 * The SumnBlk chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x32_80C1570 ── */
u32 reset_object_sprite_state(BattleObject *object);
u32 update_object_sprite_by_action(BattleObject *object, u32 objectAddr, u32 soundArg);
void despawn_and_free_object(BattleObject *object);

/* Run the object's handler for its current state. Returns the object address
 * the handler hands back; despawning leaves it as it was. */
static u32 run_object_state_t1_0x32_80C1570(BattleObject *object, u32 objectAddr, u32 soundArg) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        return reset_object_sprite_state(object);
    case CUR_STATE_UPDATE:
        return update_object_sprite_by_action(object, objectAddr, soundArg);
    case CUR_STATE_DESTROY:
        despawn_and_free_object(object);
        break;
    default:
        /* past the handler table: not a state of this object */
        break;
    }
    return objectAddr;
}

/* t1_0x32_80C1570(r5 = battle object, r2 = sound argument of the update state) -> r5 */
Next t1_0x32_80C1570(void) {
    u32 saved_r4 = R4;
    R5 = run_object_state_t1_0x32_80C1570(G(BattleObject, R5), R5, R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_resetObjectSpriteState ── */
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
void set_coordinates_from_panels(BattleObject *battleObject);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 update_object_sprite_by_action(BattleObject *object, u32 objectAddr, u32 soundArg);

#define RESET_SPRITE_CATEGORY  4
#define RESET_SPRITE_INDEX     0x1D
#define RESET_SPRITE_LOAD_MODE 0x80
#define PALETTES_PER_GROUP     3

/* Reload a battle object's sprite and put it back into its initial animation, position,
 * flip, palette and state, then run the sprite update for its current action.
 * The three caller values are only handed through the temporary sprite load.
 * Returns the object address that the sprite update leaves behind. */
u32 reset_object_sprite_state(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    sprite_decompress_temp(RESET_SPRITE_CATEGORY, RESET_SPRITE_INDEX);
    load_object_sprite_sprite_load(RESET_SPRITE_LOAD_MODE, RESET_SPRITE_CATEGORY, RESET_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* restart from animation 0 */
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* snap to its panel, on the ground */
    set_coordinates_from_panels(object);
    object->ZCoord = 0;

    ObjectFlip facing = read_object_flip(object);
    SpriteFlipResult flipped = set_sprite_flip_sprite_setFlip(facing.flipped, (uintptr_t)object);

    /* the object's extra byte selects its palette group */
    set_sprite_palette(object->ExtraByte64 * PALETTES_PER_GROUP, header);

    object->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* the sprite's flip bits are what the update receives as its sound argument */
    return update_object_sprite_by_action(object, (uintptr_t)object, flipped.flip);
}

Next battle_resetObjectSpriteState(void) {
    u32 saved_r4 = R4;
    R5 = reset_object_sprite_state(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_updateObjectSpriteByAction ── */
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
void run_current_phase_sub_80C1610(BattleObject *object, u32 sound_arg);
u32 run_cur_phase_handler(BattleObject *object, u32 objectAddr);
void hide_and_despawn_update(BattleObject *obj);

/* CurAction is a byte offset into the action handler table. */
enum { ACTION_RUN_PHASE_WITH_SOUND = 0, ACTION_RUN_PHASE = 4, ACTION_HIDE_AND_DESPAWN = 8 };

/* Per-frame update of a battle object: run the handler for its current action,
 * then update its sprite (respecting timestop).
 * Returns the object address that the action handler leaves behind. The sprite
 * update assumes that the handler keeps working on the same object. */
u32 update_object_sprite_by_action(BattleObject *object, u32 objectAddr, u32 soundArg) {
    switch (object->CurAction) {
    case ACTION_RUN_PHASE_WITH_SOUND:
        run_current_phase_sub_80C1610(object, soundArg);
        break;
    case ACTION_RUN_PHASE:
        objectAddr = run_cur_phase_handler(object, objectAddr);
        break;
    case ACTION_HIDE_AND_DESPAWN:
        hide_and_despawn_update(object);
        break;
    default: /* outside the handler table: out of domain */
        break;
    }

    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
    return objectAddr;
}

/* battle_updateObjectSpriteByAction(r5 = battle object, r2 = sound argument of the phase handler) -> r5 */
Next battle_updateObjectSpriteByAction(void) {
    u32 saved_r4 = R4;
    R5 = update_object_sprite_by_action(G(BattleObject, R5), R5, R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurPhaseHandler_80C1610 ── */
/* the handlers of off_80C1624 (typed functions, called directly) */
sub_80C1630_result sub_80C1630_update(BattleObject *obj, u32 sound_arg);
WaitFrameResult wait_flagged_frame_then_play_anim4(BattleObject *obj, u32 auxIn);
void choose_next_action(BattleObject *object);
/* Selectors of off_80C1624 (a byte offset; the ROM words, in order: 0x080c1631, 0x080c166b, 0x080c1699). */
enum {
    RUN_BATTLE_OBJECT_PLAY_SOUND_THEN_WAIT_PHASE_80C1630 = 0,
    RUN_BATTLE_WAIT_FLAGGED_FRAME_THEN_PLAY_ANIM4 = 4,
    RUN_BATTLE_OBJECT_CHOOSE_TARGET_PANEL_ACTION_80C1698 = 8,
};

/* Run the handler for the battle object's current phase:
 *   0: battleObject_playSoundThenWaitPhase_80C1630
 *   4: battle_waitFlaggedFrameThenPlayAnim4
 *   8: battleObject_chooseTargetPanelAction_80C1698
 * CurPhase is a byte offset into the table of handler pointers. */
void run_current_phase_sub_80C1610(BattleObject *object, u32 sound_arg) {
    u32 phase_offset = object->CurPhase;

    switch (phase_offset) {
    case RUN_BATTLE_OBJECT_PLAY_SOUND_THEN_WAIT_PHASE_80C1630:
        sub_80C1630_update(object, sound_arg);
        break;
    case RUN_BATTLE_WAIT_FLAGGED_FRAME_THEN_PLAY_ANIM4:
        wait_flagged_frame_then_play_anim4(object, 0);
        break;
    case RUN_BATTLE_OBJECT_CHOOSE_TARGET_PANEL_ACTION_80C1698:
        choose_next_action(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b5f0) */
        break;
    }
}

/* battleObject_runCurPhaseHandler_80C1610(r5 = battle object); registers and flags are those the phase handler leaves */
Next battleObject_runCurPhaseHandler_80C1610(void) {
    run_current_phase_sub_80C1610(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_playSoundThenWaitPhase_80C1630 ── */
/* battle object phase constants */
enum {
    SOUND_WAIT_FRAMES = 24,        /* frames to wait after the first sound */
    PHASE_WAIT_STARTED = 4,        /* nonzero phase-initialized mark set once the wait has begun */
    PHASE_AFTER_SOUND_WAIT = 4,    /* phase the object moves to after the sound wait */
    SOUND_ID_PHASE_START = 0x94,   /* sound effect played when the wait starts */
    SOUND_ID_PHASE_ATTACK = 0x143, /* sound effect played when the wait is over */
};
static const u32 SIGN_BIT_U32_battleObject_playSoundThenWaitPhase_80C1630 = 0x80000000u;
static const u32 SIGNED_MAX_U32_battleObject_playSoundThenWaitPhase_80C1630 = 0x7FFFFFFFu;
static const u32 ALL_BITS_U32_battleObject_playSoundThenWaitPhase_80C1630 = 0xFFFFFFFFu;

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

static void sub_80C1630_keep_carry_overflow(sub_80C1630_result *out, SoundQueueFlags sound) {
    u32 sum = sound.lhs + sound.rhs;
    bool carry = sum < sound.lhs;
    bool overflow = (~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31;

    if (carry) {
        out->cmp_a = overflow ? SIGN_BIT_U32_battleObject_playSoundThenWaitPhase_80C1630 : 0;
        out->cmp_b = overflow ? 1 : 0;
    } else {
        out->cmp_a = overflow ? SIGNED_MAX_U32_battleObject_playSoundThenWaitPhase_80C1630 : 0;
        out->cmp_b = overflow ? ALL_BITS_U32_battleObject_playSoundThenWaitPhase_80C1630 : 1;
    }
}

/* Battle object phase: play a sound and wait 24 frames, then switch to animation 5,
 * play a second sound and move on to phase 4. */
sub_80C1630_result sub_80C1630_update(BattleObject *obj, u32 sound_arg) {
    sub_80C1630_result out;

    if (obj->PhaseInitialized == 0) {
        /* First frame: start the wait */
        SoundQueueFlags sound = play_sound_effect(SOUND_ID_PHASE_START, sound_arg);
        obj->Timer = SOUND_WAIT_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;

        out.result = PHASE_WAIT_STARTED;
        out.flag_word = 0; /* no flag word on this path */
        sub_80C1630_keep_carry_overflow(&out, sound);
        return out;
    }

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    out.flag_word = OBJECT_FLAG_VISIBLE;

    u32 timer_before = obj->Timer;
    u32 remaining = timer_before - 1;
    obj->Timer = remaining;

    if (remaining != 0) {
        /* Still waiting: flags are those of the timer decrement */
        out.result = remaining;
        out.cmp_a = timer_before;
        out.cmp_b = 1;
        return out;
    }

    /* Wait is over */
    obj->CurAnim = CUR_ANIM_ATTACK_START;
    SoundQueueFlags sound = play_sound_effect(SOUND_ID_PHASE_ATTACK, sound_arg);
    obj->CurPhaseAndPhaseInitialized = PHASE_AFTER_SOUND_WAIT;

    out.result = PHASE_AFTER_SOUND_WAIT;
    sub_80C1630_keep_carry_overflow(&out, sound);
    return out;
}

Next battleObject_playSoundThenWaitPhase_80C1630(void) {
    sub_80C1630_result result = sub_80C1630_update(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_waitFlaggedFrameThenPlayAnim4 ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* What the adapter writes back: the return value, the second output word and the flags. */

enum {
    FRAME_PARAM_FLAG = 0x80, /* frame attribute bit that ends the wait */
    FOLLOWUP_ANIM = 4,
    FOLLOWUP_TIME = 0x1E, /* frames to hold the follow-up animation */
    WAIT_PHASE_PLAYING = 4,
    WAIT_PHASE_NEXT = 8
};

/* Wait for the current sprite frame to be flagged, then play animation 4 for 0x1E frames
 * and move on to the next phase once that time has run out. */
WaitFrameResult wait_flagged_frame_then_play_anim4(BattleObject *obj, u32 auxIn) {
    WaitFrameResult result;
    u32 phase = obj->PhaseInitialized;

    result.auxWord = auxIn;

    if (phase == 0) {
        /* Still waiting for the flagged frame. */
        struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);
        u32 attribute = frame.attr_flags;

        result.value = attribute;
        result.auxWord = FRAME_PARAM_FLAG;
        result.nzValue = attribute & FRAME_PARAM_FLAG;
        /* The frame read ends on a compare with zero (carry set, no overflow);
         * a zero-to-zero compare stands for the same carry and overflow. */
        result.cmpLhs = 0;
        result.cmpRhs = 0;

        if (attribute & FRAME_PARAM_FLAG) {
            obj->CurAnim = FOLLOWUP_ANIM;
            obj->Timer = FOLLOWUP_TIME;
            obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
            result.value = WAIT_PHASE_PLAYING;
            result.nzValue = WAIT_PHASE_PLAYING;
        }
    } else {
        /* Count down the follow-up animation. */
        u32 timer = obj->Timer;
        u32 remaining = timer - 1;
        u32 nextValue = remaining;

        result.cmpLhs = timer;
        result.cmpRhs = 1;
        obj->Timer = remaining;

        if (remaining == 0) {
            nextValue = WAIT_PHASE_NEXT;
            obj->CurPhaseAndPhaseInitialized = nextValue;
        }
        result.value = nextValue;
        result.nzValue = nextValue;
    }

    return result;
}

Next battle_waitFlaggedFrameThenPlayAnim4(void) {
    wait_flagged_frame_then_play_anim4(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_chooseTargetPanelAction_80C1698 ── */
struct target_result find_target_panel(BattleObject *self);

enum {
    ACTION_TARGET_FOUND = 4,
    ACTION_NO_TARGET_sub_80C1698 = 8,
};

/* Look for a panel to target. If there is one, remember it and switch the object to the
 * "target found" action; otherwise switch to the "no target" action. Either way the new
 * action starts at phase 0, uninitialized. */
void choose_next_action(BattleObject *object) {
    struct target_result target = find_target_panel(object);

    /* a panel X of 0 means nothing was found */
    if (target.x != 0) {
        object->ExtraByte65 = target.x;
        object->ExtraByte66 = target.y;
        object->CurAction = ACTION_TARGET_FOUND;
    } else {
        object->CurAction = ACTION_NO_TARGET_sub_80C1698;
    }
    object->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_chooseTargetPanelAction_80C1698(r5 = battle object) */
Next battleObject_chooseTargetPanelAction_80C1698(void) {
    u32 saved_r4 = R4, object = R5;
    choose_next_action(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_runPhaseHandlerByCurPhase ── */
void update_panel_warp(BattleObject *object);
void start_anim_and_enter_next_phase(BattleObject *object);
void wait_flag_frame_then_sfx(BattleObject *self, u32 selfAddr, u32 inFlags, FlagFramePhaseResult *result);
WaitFrameResult_battle_waitMarkedFrameThenAdvance wait_marked_frame_then_advance(BattleObject *object, u32 object_addr,
                                                                                 u32 pass_through_value);

/* Byte offsets into the phase handler table, as held in CurPhase. */
enum {
    PHASE_WARP_TO_PANEL = 0,
    PHASE_START_ANIM_battleObject_runPhaseHandlerByCurPhase = 4,
    PHASE_WAIT_FLAG_FRAME = 8,
    PHASE_WAIT_MARKED_FRAME = 12
};

/* Run the battle object's handler for its current phase.
 * Returns the object's address as the handler leaves it. */
u32 run_cur_phase_handler(BattleObject *object, u32 objectAddr) {
    u32 phase = object->CurPhase;
    /* The last two handlers also receive their own code address from the ROM table. */
    u32 handlerAddr = off_80C16D0[phase / sizeof(*off_80C16D0)];

    switch (phase) {
    case PHASE_WARP_TO_PANEL:
        update_panel_warp(object);
        break;
    case PHASE_START_ANIM_battleObject_runPhaseHandlerByCurPhase:
        start_anim_and_enter_next_phase(object);
        break;
    case PHASE_WAIT_FLAG_FRAME: {
        FlagFramePhaseResult result;

        wait_flag_frame_then_sfx(object, objectAddr, handlerAddr, &result);
        objectAddr = result.objectAddr;
        break;
    }
    case PHASE_WAIT_MARKED_FRAME:
        wait_marked_frame_then_advance(object, objectAddr, handlerAddr);
        break;
    default:
        break; /* past the end of the table: not a valid phase */
    }
    return objectAddr;
}

/* battleObject_runPhaseHandlerByCurPhase(r5 = the battle object) -> r5 = the object, as the handler leaves it */
Next battleObject_runPhaseHandlerByCurPhase(void) {
    u32 saved_r4 = R4;
    R5 = run_cur_phase_handler(G(BattleObject, R5), R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_warpToDestinationPanel_80C16E0 ── */
void spawn_panel_effect(u32 panelX, u32 panelY, u32 variant, BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);

enum {
    PANEL_EFFECT_ARRIVAL = 0,  /* effect variant on the panel being moved to */
    PANEL_EFFECT_DEPARTURE = 1 /* effect variant on the panel being left */
};

/* Move a battle object to its destination panel: on the first frame, hide it and
 * relocate it; two frames later, show it again and switch to phase 4. */
void update_panel_warp(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = 1;

        spawn_panel_effect(object->PanelX, object->PanelY, PANEL_EFFECT_DEPARTURE, object);

        u8 destPanelX = object->ExtraByte65;
        u8 destPanelY = object->ExtraByte66;
        object->PanelX = destPanelX;
        object->PanelY = destPanelY;
        set_coordinates_from_panels(object);

        spawn_panel_effect(object->PanelX, object->PanelY, PANEL_EFFECT_ARRIVAL, object);

        object->Timer = BATTLE_OBJECT_TIMER_BRIEF_WAIT;
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
        return;
    }

    /* count down while hidden */
    if (--object->Timer == 0) {
        object->Flags |= OBJECT_FLAG_VISIBLE;
        object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    }
}

Next battleObject_warpToDestinationPanel_80C16E0(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    update_panel_warp(G(BattleObject, object));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sub_80C1734 ── */
enum { SUB_80C1734_ANIM = 1, SUB_80C1734_NEXT_PHASE = 8 };

/* Mark this phase as started, switch to animation 1, then advance to phase 8. */
void start_anim_and_enter_next_phase(BattleObject *object) {
    u32 nextPhase = SUB_80C1734_NEXT_PHASE;

    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = 1;
    }

    object->CurAnim = SUB_80C1734_ANIM;

    /* Halfword write: sets the phase and clears its "initialized" byte. */
    object->CurPhaseAndPhaseInitialized = nextPhase;
}

Next sub_80C1734(void) {
    start_anim_and_enter_next_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_phaseWaitFlagFrameThenSfx ── */
/* Frames to wait after the flag frame before the sound effect and dimming region. */
#define FLAG_FRAME_DELAY   10
#define FRAME_FLAG_TRIGGER 0x80
#define SFX_FLAG_FRAME     (0xB + 0xFF)
/* Bit 31 of a 32-bit value, the largest positive s32 value, and all bits set. */
#define U32_SIGN_BIT_battle_phaseWaitFlagFrameThenSfx   0x80000000u
#define S32_MAX_AS_U32_battle_phaseWaitFlagFrameThenSfx 0x7FFFFFFFu
#define U32_ALL_ONES_battle_phaseWaitFlagFrameThenSfx   0xFFFFFFFFu

struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
void spawn_effect_at_front(BattleObject *object);
u32 spawn_dimming_region_in_front(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Pick compare operands that produce the given carry and overflow flags. */
static void set_carry_overflow_operands_battle_phaseWaitFlagFrameThenSfx(FlagFramePhaseResult *result, bool c, bool v) {
    if (v) {
        result->cmpLeft =
            c ? U32_SIGN_BIT_battle_phaseWaitFlagFrameThenSfx : S32_MAX_AS_U32_battle_phaseWaitFlagFrameThenSfx;
        result->cmpRight = c ? 1u : U32_ALL_ONES_battle_phaseWaitFlagFrameThenSfx;
    } else {
        result->cmpLeft = 0;
        result->cmpRight = c ? 0u : 1u;
    }
}

/* Battle object phase: wait for the animation's flag frame, count down, then switch
 * animation, spawn the effect and dimming region, play a sound and go to the next phase. */
void wait_flag_frame_then_sfx(BattleObject *self, u32 selfAddr, u32 inFlags, FlagFramePhaseResult *result) {
    result->outFlags = inFlags;
    result->objectAddr = selfAddr;

    if (self->PhaseInitialized == 0) {
        struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)self);

        result->outFlags = FRAME_FLAG_TRIGGER;
        if (!(frame.attr_flags & FRAME_FLAG_TRIGGER)) {
            /* Not on the flag frame yet; reading the frame leaves carry set and overflow clear. */
            result->returnValue = frame.attr_flags;
            result->nzValue = 0;
            set_carry_overflow_operands_battle_phaseWaitFlagFrameThenSfx(result, true, false);
            return;
        }
        self->PhaseInitialized = 1;
        self->Timer = FLAG_FRAME_DELAY;
    }

    u32 timer = self->Timer;
    u32 remaining = timer - 1;
    self->Timer = remaining;
    if (remaining != 0) {
        result->returnValue = remaining;
        result->nzValue = remaining;
        result->cmpLeft = timer;
        result->cmpRight = 1;
        return;
    }

    self->CurAnim = CUR_ANIM_SETTLE;
    spawn_effect_at_front(self);
    u32 element = spawn_dimming_region_in_front(self);
    SoundQueueFlags sound = play_sound_effect(SFX_FLAG_FRAME, element);

    /* Advance to the next phase (this also clears PhaseInitialized). */
    self->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;

    result->returnValue = BATTLE_OBJ_PHASE_ACTION;
    result->nzValue = BATTLE_OBJ_PHASE_ACTION;

    /* Carry and overflow are those of the addition the sound request ends on. */
    u32 sum = sound.lhs + sound.rhs;
    bool carry = sum < sound.lhs;
    bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
    set_carry_overflow_operands_battle_phaseWaitFlagFrameThenSfx(result, carry, overflow);
}

/* battle_phaseWaitFlagFrameThenSfx(battle object) */
Next battle_phaseWaitFlagFrameThenSfx(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    FlagFramePhaseResult result;
    wait_flag_frame_then_sfx(G(BattleObject, R5), R5, R1, &result);
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    R5 = result.objectAddr;
    RETURN_TO_CALLER();
}

/* ── battle_waitMarkedFrameThenAdvance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
typedef struct {
    u32 attribute;
    bool c;
    bool v;
} call_sprite_getFrameParameters_result_battle_waitMarkedFrameThenAdvance;
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline call_sprite_getFrameParameters_result_battle_waitMarkedFrameThenAdvance
call_sprite_getFrameParameters_battle_waitMarkedFrameThenAdvance(u32 object) {
    struct sprite_frame_params_sprite_getFrameParameters result = read_sprite_frame_params(G(ObjectHeader, object));
    return (call_sprite_getFrameParameters_result_battle_waitMarkedFrameThenAdvance){result.attr_flags, true, false};
}

#define FRAME_MARKED_BIT                               0x80 /* frame-parameter bit that starts the countdown */
#define MARKED_FRAME_DELAY                             0x10 /* frames to wait after the marked frame */
#define NEXT_ACTION_battle_waitMarkedFrameThenAdvance  8
#define SIGN_BIT_U32_battle_waitMarkedFrameThenAdvance 0x80000000u /* carry/overflow addend: sign bit alone */
#define INT32_MAX_U32                                  0x7FFFFFFFu /* carry/overflow addend: largest positive s32 */
#define ALL_BITS_U32                                   0xFFFFFFFFu /* carry/overflow addend: all bits set */

/* Choose addends whose sum produces the requested carry and overflow flags. */
static void set_carry_overflow_battle_waitMarkedFrameThenAdvance(
    WaitFrameResult_battle_waitMarkedFrameThenAdvance *result, bool carry, bool overflow) {
    if (overflow) {
        result->carryLhs = carry ? SIGN_BIT_U32_battle_waitMarkedFrameThenAdvance : INT32_MAX_U32;
        result->carryRhs = carry ? SIGN_BIT_U32_battle_waitMarkedFrameThenAdvance : 1;
    } else {
        result->carryLhs = carry ? ALL_BITS_U32 : 0;
        result->carryRhs = carry ? 1 : 0;
    }
}

/* Wait for the sprite to reach its marked animation frame, count down a short
 * delay, then switch the battle object to its next action. */
WaitFrameResult_battle_waitMarkedFrameThenAdvance wait_marked_frame_then_advance(BattleObject *object, u32 object_addr,
                                                                                 u32 pass_through_value) {
    WaitFrameResult_battle_waitMarkedFrameThenAdvance result;
    u32 timer;

    result.secondary = pass_through_value;

    if (object->PhaseInitialized == 0) {
        call_sprite_getFrameParameters_result_battle_waitMarkedFrameThenAdvance frame =
            call_sprite_getFrameParameters_battle_waitMarkedFrameThenAdvance(object_addr);

        result.secondary = FRAME_MARKED_BIT;
        if (!(frame.attribute & FRAME_MARKED_BIT)) {
            /* not there yet: carry and overflow stay as the sprite routine left them */
            result.value = frame.attribute;
            result.flagValue = 0;
            set_carry_overflow_battle_waitMarkedFrameThenAdvance(&result, frame.c, frame.v);
            return result;
        }

        object->PhaseInitialized = 1;
        object->Timer = MARKED_FRAME_DELAY;
    }

    timer = object->Timer;
    result.value = timer - 1;
    object->Timer = result.value;
    set_carry_overflow_battle_waitMarkedFrameThenAdvance(&result, timer >= 1, false);

    if (result.value == 0) {
        /* delay over: move on and reset the phase state */
        object->CurAction = NEXT_ACTION_battle_waitMarkedFrameThenAdvance;
        object->CurPhaseAndPhaseInitialized = 0;
    }

    result.flagValue = result.value;
    return result;
}

/* battle_waitMarkedFrameThenAdvance(r5 = battle object) */
Next battle_waitMarkedFrameThenAdvance(void) {
    WaitFrameResult_battle_waitMarkedFrameThenAdvance result =
        wait_marked_frame_then_advance(G(BattleObject, R5), R5, R1);
    RETURN_TO_CALLER();
}

/* ── battle_objectHideAndDespawnUpdate ── */
void spawn_panel_effect(u32 panelX, u32 panelY, u32 variant, BattleObject *object);

/* Header flag bit that makes the object get drawn */
/* Frames the hidden object lingers before it is destroyed */
#define HIDDEN_DESPAWN_DELAY 0x10

/* Keep a battle object hidden for a few frames, then switch it to the destroy state. */
void hide_and_despawn_update(BattleObject *obj) {
    s32 frames_left;

    /* First frame: drop the related object, start the countdown and spawn
     * a visual effect on the object's panel. */
    if (obj->CurPhase == 0) {
        obj->RelatedObject1Ptr = NULL;
        obj->Timer = HIDDEN_DESPAWN_DELAY;
        spawn_panel_effect(obj->PanelX, obj->PanelY, 1, obj);
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
    }

    /* Stay invisible while counting down */
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;

    /* Signed test: a timer that was already 0 also ends the wait */
    frames_left = obj->Timer - 1;
    obj->Timer = frames_left;

    if (frames_left <= 0) {
        /* also clears the action, phase and phase-initialized bytes */
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_objectHideAndDespawnUpdate(r5 = battle object) */
Next battle_objectHideAndDespawnUpdate(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    hide_and_despawn_update(G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_despawnFree ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_despawnFree(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Despawn a battle object: clear the first byte of its ExtraVars block,
 * then release the object's slot. */
void despawn_and_free_object(BattleObject *object) {
    u8 *extraVars = object->ExtraBytes60;

    *extraVars = 0;
    call_object_freeMemory_object_despawnFree(object); /* its registers and flags are this function's results */
}

/* object_despawnFree(battle object) */
Next object_despawnFree(void) {
    despawn_and_free_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedSubType32Object ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define LINKED_SUB_TYPE32_OBJ_IDX 0x32

/* Spawn a type-1 object (index 0x32) on a panel, linked to the parent object:
 * it takes the parent's alliance and facing, and sets *link_flag to 1.
 * Returns the parent's address. */
u32 spawn_linked_sub_type32(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *parent, u32 damage,
                            u32 *link_flag) {
    BattleObject *object = spawn_type1(LINKED_SUB_TYPE32_OBJ_IDX, panel_y, element, z, params).object;
    u32 result = (uintptr_t)parent;

    if (object == NULL) {
        return result;
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->RelatedObject1Ptr = parent;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ExtraByte64 = object->Param1;
    object->ExtraWord60 = (uintptr_t)link_flag;
    *link_flag = 1;

    return result;
}

/* battle_spawnLinkedSubType32Object(r0 = panel X, r1 = panel Y, r2 = element,
 * r3 = z, r4 = params, r5 = parent object, r6 = damage, r7 = link flag pointer) */
Next battle_spawnLinkedSubType32Object(void) {
    R5 = spawn_linked_sub_type32(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u32, R7));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelEffect_80C1820 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    MIRROR_SHIFT = 8, /* the mirror flag sits above the effect id in the effect parameter */
};

/* Spawn a visual effect on panel (panelX, panelY) for a battle object.
 * `variant` picks the effect from the table at byte_80C1854 (0x15, 0x14).
 * Bits 8 and up of the effect parameter mirror it to match the object's facing
 * (alliance XOR direction flip). */
void spawn_panel_effect(u32 panelX, u32 panelY, u32 variant, BattleObject *object) {
    u32 mirror = (object->Alliance ^ object->DirectionFlip) << MIRROR_SHIFT;

    PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(panelX, panelY);

    u32 effectParam = byte_80C1854[variant] | mirror;

    spawn_effect_object_0(pos.x, pos.y, 0, effectParam);
}

/* battleObject_spawnPanelEffect_80C1820(r0 = panel X, r1 = panel Y, r2 = effect variant, r5 = battle object) */
Next battleObject_spawnPanelEffect_80C1820(void) {
    u32 savedR4 = R4; /* the original keeps r4 and r5 across the spawn */
    u32 savedR5 = R5;
    spawn_panel_effect(R0, R1, R2, G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── spawnEffectAtFront ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_spawnEffectAtFront(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 pixelX;
    u32 pixelY;
} call_object_getCoordinatesForPanels_result_spawnEffectAtFront;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_spawnEffectAtFront
call_object_getCoordinatesForPanels_spawnEffectAtFront(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_spawnEffectAtFront){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Effect type and parameters; bits 8+ are OR'd with the object's facing. */
#define FRONT_EFFECT_PARAMS 0x60216

/* Spawn an effect object on the panel directly in front of `object`,
 * oriented by the object's alliance and direction flip. */
void spawn_effect_at_front(BattleObject *object) {
    u32 facing = object->Alliance ^ object->DirectionFlip;

    u32 front_panel_x = call_object_getFrontDirection_spawnEffectAtFront(object) + object->PanelX;
    u32 panel_y = object->PanelY;
    call_object_getCoordinatesForPanels_result_spawnEffectAtFront coords =
        call_object_getCoordinatesForPanels_spawnEffectAtFront(front_panel_x, panel_y);

    /* arguments: x, y, z = 0, effect parameters */
    spawn_effect_object_0(coords.pixelX, coords.pixelY, 0, FRONT_EFFECT_PARAMS | (facing << 8));
}

/* spawnEffectAtFront(r5 = battle object) */
Next spawnEffectAtFront(void) {
    u32 saved_r4 = R4;
    u32 object = R5; /* the spawner can leave r5 changed; this function preserves it */
    spawn_effect_at_front(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_spawnDimmingCollisionRegionInFront ── */
FrontDirection front_direction_of(BattleObject *obj);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

/* Fixed settings this spawner passes to the collision region. */
#define FRONT_DIMMING_REGION_FLAGS 0x705FF04
#define FRONT_DIMMING_REGION_MODE  3

/* Spawn a dimming collision region on the panel directly in front of the battle object,
 * carrying the object's element and damage.
 * Returns the second auxiliary value of the region spawn. */
u32 spawn_dimming_region_in_front(BattleObject *object) {
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;
    u32 front_direction = front_direction_of(object).facing_multiplier;
    u32 panel_x = front_direction + object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;

    DimmingRegionResult spawned = spawn_dimming_region(panel_x, panel_y, element, 0, FRONT_DIMMING_REGION_FLAGS, object,
                                                       damage, FRONT_DIMMING_REGION_MODE);
    return spawned.aux2;
}

/* object_spawnDimmingCollisionRegionInFront(battle object address in R5) -> R2
 * R2 is the value the region spawn leaves there. */
Next object_spawnDimmingCollisionRegionInFront(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R2 = spawn_dimming_region_in_front(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pickPanelAheadOfListedObject_80C18B0 ── */
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);
FrontDirection front_direction_of(BattleObject *obj);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);

enum {
    MAX_TARGETS = 4,
    /* arm position that makes an object aim two panels ahead instead of one */
    LONG_ARM_X = 8,
    LONG_ARM_Y = 0x14,
    LONG_ARM_REACH = 2,
    /* panel parameter bits that rule a candidate out */
    PANEL_BLOCKING_FLAGS = 0xF800000,
    /* a target must be at least this many panels ahead */
    MIN_FORWARD_DISTANCE = 2
};

/* The panel an object aims at. */
struct aim {
    u32 forward; /* signed X step from the object's panel */
    u32 column;  /* the object's own panel X */
    u32 row;     /* the object's panel Y */
};

/* One panel in front of the object, or two for the long-armed pose. */
static struct aim aim_panel(BattleObject *object) {
    struct aim aim;
    ArmPositionValues arm = lookup_arm_position(object->NameID, 0);
    u32 reach = (arm.x == LONG_ARM_X && arm.y == LONG_ARM_Y) ? LONG_ARM_REACH : 1;
    u32 direction = front_direction_of(object).facing_multiplier;

    aim.forward = direction * reach;
    aim.column = object->PanelX;
    aim.row = object->PanelY;
    return aim;
}

/* Pick which opposing object to aim at and return the panel to hit.
 * The BattleState is read from the toolkit. */
struct target_result find_target_panel(BattleObject *self) {
    struct target_result result = {0};
    BattleObject *objects[MAX_TARGETS];
    BattleObject *usable[MAX_TARGETS];
    BattleObject *nearest[MAX_TARGETS];
    u32 object_count = 0;
    u32 usable_count = 0;
    u32 nearest_count = 0;
    u8 best_distance = 0;
    /* the game's table gives where this alliance's object list sits in the BattleState */
    BattleObject **listed = (BattleObject **)((u8 *)eToolkit.BattleStatePtr + off_80C1A04[self->Alliance]);
    BattleObject *chosen;
    u32 i;
    struct aim aim;

    /* collect the objects listed for this alliance */
    for (i = 0; i < MAX_TARGETS; i++) {
        BattleObject *object = listed[i];
        if (object != NULL) {
            objects[object_count++] = object;
        }
    }
    if (object_count == 0) {
        result.x = 0;
        result.y = MAX_TARGETS;
        return result;
    }

    /* keep those whose aimed panel has none of the blocking flags */
    for (i = object_count; i != 0; i--) {
        BattleObject *object = objects[i - 1];

        aim = aim_panel(object);
        if ((find_panel_parameters(aim.forward + aim.column, aim.row).flags & PANEL_BLOCKING_FLAGS) == 0) {
            usable[usable_count++] = object;
        }
    }
    if (usable_count == 0) {
        result.x = 0;
        result.y = PANEL_BLOCKING_FLAGS;
        return result;
    }

    /* of those far enough ahead of the related object, keep each new closest one */
    for (i = usable_count; i != 0; i--) {
        BattleObject *object = usable[i - 1];
        BattleObject *related = self->RelatedObject1Ptr;
        u32 direction = front_direction_of(related).facing_multiplier;
        s32 distance = (object->PanelX - related->PanelX) * direction;

        if (distance < MIN_FORWARD_DISTANCE) {
            continue;
        }
        if (nearest_count == 0 || best_distance >= distance) {
            best_distance = distance;
            nearest[nearest_count++] = object;
        }
    }
    if (nearest_count == 0) {
        result.x = 0;
        result.y = (uintptr_t)usable[0];
        return result;
    }

    /* among the candidates, take the lowest row number (later entries win ties) */
    chosen = nearest[0];
    for (i = 1; i < nearest_count; i++) {
        if (nearest[i]->PanelY <= chosen->PanelY) {
            chosen = nearest[i];
        }
    }

    aim = aim_panel(chosen);
    result.x = aim.forward + aim.column;
    result.y = aim.row;
    result.add_left = aim.forward;
    result.add_right = aim.column;
    return result;
}

/* battle_pickPanelAheadOfListedObject_80C18B0(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_pickPanelAheadOfListedObject_80C18B0(void) {
    u32 saved_r4 = R4, self = R5;
    struct target_result result = find_target_panel(G(BattleObject, self));
    R0 = result.x, R1 = result.y;
    R4 = saved_r4, R5 = self;
    RETURN_TO_CALLER();
}
