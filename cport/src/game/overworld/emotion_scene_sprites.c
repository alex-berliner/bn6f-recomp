/*
 * overworld/emotion_scene_sprites.c
 * UNSURE: The sprites of the scene with the emotion windows.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── object_dispatchByStateByte08_811CC74 ── */
void init_variant_object_object_initVariant(S2008450 *object);
void run_object_state_object_runStateHandler(S2008450 *object);
u32 clear_scale_counter_and_unscalable(ObjectHeader *sprite_addr);

/* Byte offsets into the handler table, as held in the object's state byte. */
enum { STATE_INIT_VARIANT = 0, STATE_RUN_HANDLER = 4, STATE_CLEAR_SPRITE_SCALE = 8 };

/* Runs the handler for the object's current state. */
static void run_object_state_handler_sub_811CC74(S2008450 *object) {
    switch (object->CurState) {
    case STATE_INIT_VARIANT:
        init_variant_object_object_initVariant(object);
        break;
    case STATE_RUN_HANDLER:
        run_object_state_object_runStateHandler(object);
        break;
    case STATE_CLEAR_SPRITE_SCALE:
        clear_scale_counter_and_unscalable((ObjectHeader *)object);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

Next object_dispatchByStateByte08_811CC74(void) {
    u32 caller_lr = LR;
    run_object_state_handler_sub_811CC74(G(S2008450, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_initVariant ── */
SpriteFlipResult init_battle_sprite_sprite_initSidedVariantSprite_811D2F8(S2008450 *sprite, u32 sprite_addr);
SpriteVariantResult init_sprite_variant_initSpriteVariant(S2008450 *spr, u32 spr_addr);
GuiSpriteInitResult_sprite_initGuiSprite8E_811D410 init_sprite_object(S2008450 *object);
GuiSpriteRegisters set_up_gui_sprite(S2008450 *obj, u32 obj_addr, u32 sprite_block, bool carry, bool overflow);
VariantSpriteResult setup_variant_sprite(S2008450 *obj, u32 spriteAddress);
GuiSpriteVariantResult init_object_gui_sprite_variant(GuiSpriteObject *object);
GuiSpriteInitResult init_fixed_pos_gui_sprite(S2008450 *obj, u32 object_addr, u32 priority_mask, u32 sprite_block);
VariantSpriteResult_object_initIndexedVariantSprite_811D530 init_indexed_variant_sprite(S2008450 *obj);
IndexedSpriteResult init_indexed_sprite(S2008450 *sprite, u32 spriteBlock, bool carry, bool overflow);
SpawnEffectResult spawn_effect(u32 fallbackSprite, S2008450 *record);
void set_up_gui_sprite_variant(GuiSpriteVariant *gui);
GuiSpriteSetup_sub_811DB7C setup_gui_sprite(u32 initArg, ObjectHeader *sprite);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
void run_object_state_object_runStateHandler(S2008450 *object);

enum {
    SCREEN_SPRITE_STATE_RUN = 4, /* S2008450.CurState from the second frame on */
    SCREEN_SPRITE_START_X = -8,  /* left of the screen */
    SCREEN_SPRITE_START_Y = 0x80,
    SCREEN_SPRITE_FALLBACK = 1 /* sprite list entry for a sprite that is not loaded yet */
};

/* Selectors of off_811CCD0 (S2008450.Param1; the ROM words, in order: 0x0811d2f9, 0x0811d465, 0x0811d411, 0x0811d6f5, 0x0811d7d1, 0x0811d465, 0x0811d955, 0x0811d2f9, 0x0811da01, 0x0811d531, 0x0811d895, 0x0811da95, 0x0811daf1, 0x0811db7d) */
enum {
    SCREEN_SPRITE_SIDED = 0,
    SCREEN_SPRITE_VARIANT = 1,
    SCREEN_SPRITE_8E = 2,
    SCREEN_SPRITE_FROM_TABLES = 3,
    SCREEN_SPRITE_TWO_SIDES = 4,
    SCREEN_SPRITE_VARIANT_2 = 5,
    SCREEN_SPRITE_OBJECT_VARIANT = 6,
    SCREEN_SPRITE_SIDED_2 = 7,
    SCREEN_SPRITE_FIXED_PLACE = 8,
    SCREEN_SPRITE_INDEXED_VARIANT = 9,
    SCREEN_SPRITE_INDEXED = 10,
    SCREEN_SPRITE_EFFECT = 11,
    SCREEN_SPRITE_GUI_VARIANT = 12,
    SCREEN_SPRITE_1E = 13
};

/* Load the sprite of the object's kind. */
static void init_screen_sprite_kind(S2008450 *object) {
    switch (object->Param1) {
    case SCREEN_SPRITE_SIDED:
    case SCREEN_SPRITE_SIDED_2:
        init_battle_sprite_sprite_initSidedVariantSprite_811D2F8(object, (uintptr_t)object);
        break;
    case SCREEN_SPRITE_VARIANT:
    case SCREEN_SPRITE_VARIANT_2:
        init_sprite_variant_initSpriteVariant(object, (uintptr_t)object);
        break;
    case SCREEN_SPRITE_8E:
        init_sprite_object(object);
        break;
    case SCREEN_SPRITE_FROM_TABLES:
        set_up_gui_sprite(object, (uintptr_t)object, 0, false, false);
        break;
    case SCREEN_SPRITE_TWO_SIDES:
        setup_variant_sprite(object, 0);
        break;
    case SCREEN_SPRITE_OBJECT_VARIANT:
        init_object_gui_sprite_variant((GuiSpriteObject *)object);
        break;
    case SCREEN_SPRITE_FIXED_PLACE:
        init_fixed_pos_gui_sprite(object, (uintptr_t)object, 0, 0);
        break;
    case SCREEN_SPRITE_INDEXED_VARIANT:
        init_indexed_variant_sprite(object);
        break;
    case SCREEN_SPRITE_INDEXED:
        init_indexed_sprite(object, 0, false, false);
        break;
    case SCREEN_SPRITE_EFFECT:
        spawn_effect(SCREEN_SPRITE_FALLBACK, object);
        break;
    case SCREEN_SPRITE_GUI_VARIANT:
        set_up_gui_sprite_variant((GuiSpriteVariant *)object);
        break;
    case SCREEN_SPRITE_1E:
        setup_gui_sprite(SCREEN_SPRITE_FALLBACK, (ObjectHeader *)object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* First frame of a screen sprite object: place it, load the sprite of its kind, then run the first step of its state. */
void init_variant_object_object_initVariant(S2008450 *object) {
    object->Flags = OBJECT_FLAG_ACTIVE;
    object->CurState = SCREEN_SPRITE_STATE_RUN;
    set_sprite_coordinates(SCREEN_SPRITE_START_X, SCREEN_SPRITE_START_Y, (BattleObject *)object);
    object->Scale = 0;
    object->Animation = 0;
    init_screen_sprite_kind(object);
    run_object_state_object_runStateHandler(object);
}

Next object_initVariant(void) {
    u32 saved_r4 = R4, object = R5;
    init_variant_object_object_initVariant(G(S2008450, object));
    R4 = saved_r4, R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_runStateHandler ── */
BlinkResult update_blink_out_object_blinkThenSetState8_811CD60(BlinkOutObject *object, BlinkResult entry);
SubStateLeftovers run_sub_state_handler_object_runSubStateHandler_811CD94(S2008450 *object,
                                                                          BattleObject *object_address, u32 sound_param,
                                                                          u32 sprite_block);
void tick_countdown_object_countDownByte12ThenSetByte8To8_811CF94(S2008450 *obj);
void dispatch_behavior(S2008450 *object, u32 sound_arg, u32 *shader_dest);
void run_current_action_object_dispatchByByte9_811D0AC(u32 sound_param, S2008450 *object, u32 *sound_result,
                                                       u32 *priority_mask);
void run_object_state_handler_sub_811D124(Rec_run_object_state_handler_sub_811D124_object *object,
                                          Rec_reset_object_state_obj *obj, S2008450 *sprite_addr,
                                          Rec_tick_countdown_timer_obj_2 *obj_2);
void dispatch_object_state_objectDispatch(Rec_dispatch_object_state_objectDispatch_object *object,
                                          Rec_set_timer_from_table_obj *obj, ObjectHeader *object_2, S2008450 *obj_2);
void empty_leaf_routine(void);
SpriteUpdateResult object_countWaitTimer(S2008450 *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

/* What the object is: indices of off_811CD28 (object_blinkThenSetState8_811CD60, object_runSubStateHandler_811CD94,
 * object_countDownByte12ThenSetByte8To8_811CF94, object_runSubStateHandler_811CD94, object_blinkThenSetState8_811CD60,
 * object_runSubStateHandler_811CD94, object_behaviorDispatch, object_dispatchByByte9_811D0AC,
 * object_dispatchByState_811D124, objectDispatch twice, object_emptyStateHandler_811D2C4, object_waitTimerGotoState23,
 * objectDispatch) */
enum {
    OBJECT_BLINKS = 0,
    OBJECT_SUB_STATES = 1,
    OBJECT_COUNTS_DOWN = 2,
    OBJECT_SUB_STATES_2 = 3,
    OBJECT_BLINKS_2 = 4,
    OBJECT_SUB_STATES_3 = 5,
    OBJECT_BEHAVIOR = 6,
    OBJECT_ACTIONS = 7,
    OBJECT_STATES = 8,
    OBJECT_DISPATCH = 9,
    OBJECT_DISPATCH_2 = 10,
    OBJECT_STILL = 11,
    OBJECT_WAITS = 12,
    OBJECT_DISPATCH_3 = 13
};

/* Run what belongs to the object's kind. */
static void run_object_kind(S2008450 *object) {
    u32 sound_result, shader_or_mask;
    switch (object->Param1) {
    case OBJECT_BLINKS:
    case OBJECT_BLINKS_2:
        update_blink_out_object_blinkThenSetState8_811CD60((BlinkOutObject *)object, (BlinkResult){0});
        break;
    case OBJECT_SUB_STATES:
    case OBJECT_SUB_STATES_2:
    case OBJECT_SUB_STATES_3:
        run_sub_state_handler_object_runSubStateHandler_811CD94(object, (BattleObject *)object, 0, 0);
        break;
    case OBJECT_COUNTS_DOWN:
        tick_countdown_object_countDownByte12ThenSetByte8To8_811CF94(object);
        break;
    case OBJECT_BEHAVIOR:
        dispatch_behavior(object, 0, &shader_or_mask);
        break;
    case OBJECT_ACTIONS:
        run_current_action_object_dispatchByByte9_811D0AC(0, object, &sound_result, &shader_or_mask);
        break;
    case OBJECT_STATES:
        run_object_state_handler_sub_811D124((Rec_run_object_state_handler_sub_811D124_object *)object,
                                             (Rec_reset_object_state_obj *)object, object,
                                             (Rec_tick_countdown_timer_obj_2 *)object);
        break;
    case OBJECT_DISPATCH:
    case OBJECT_DISPATCH_2:
    case OBJECT_DISPATCH_3:
        dispatch_object_state_objectDispatch((Rec_dispatch_object_state_objectDispatch_object *)object,
                                             (Rec_set_timer_from_table_obj *)object, (ObjectHeader *)object, object);
        break;
    case OBJECT_STILL:
        empty_leaf_routine();
        break;
    case OBJECT_WAITS:
        object_countWaitTimer(object);
        break;
    default: /* no such kind in the table */
        break;
    }
}

/* One frame of an object: run what belongs to its kind, and update its sprite unless the object holds it. */
void run_object_state_object_runStateHandler(S2008450 *object) {
    run_object_kind(object);
    if (object->Param4 == 0) {
        sprite_update_frame((ObjectHeader *)object);
    }
}

Next object_runStateHandler(void) {
    run_object_state_object_runStateHandler(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_blinkThenSetState8_811CD60 ── */
#define BLINK_VISIBLE_BIT 0x02 /* toggled in the object's flags to flicker it */
#define BLINK_TIMER_PHASE 0x02 /* flicker only while this timer bit is clear */
#define BLINK_DONE_STATE  8

/* Flicker an object for a set number of frames, then move it to its next state.
 * `entry` is handed back unchanged, except for the value, while the blink has not started. */
BlinkResult update_blink_out_object_blinkThenSetState8_811CD60(BlinkOutObject *object, BlinkResult entry) {
    BlinkResult result = entry;

    result.value = 0;
    if (object->Action == 0) {
        /* Not blinking yet: start once a duration has been set. */
        if (object->Duration != 0) {
            object->Timer = object->Duration;
            result.value = 1;
            object->Action = result.value;
        }
        return result;
    }

    result.ticked = true;
    result.timer = object->Timer;
    result.toggle = (result.timer & BLINK_TIMER_PHASE) ? 0 : BLINK_VISIBLE_BIT;
    result.flags = object->Flags ^ result.toggle;
    object->Flags = result.flags;

    result.value = result.timer - 1;
    object->Timer = result.value;
    if (result.value == 0) {
        result.value = BLINK_DONE_STATE;
        object->State = result.value;
    }
    return result;
}

/* object_blinkThenSetState8_811CD60(r5 = object) -> r0, r1, r2, flags: C and V only change when the timer ticks */
Next object_blinkThenSetState8_811CD60(void) {
    BlinkResult blink = {.flags = R1, .toggle = R2};
    blink = update_blink_out_object_blinkThenSetState8_811CD60(G(BlinkOutObject, R5), blink);
    R0 = blink.value, R1 = blink.flags, R2 = blink.toggle;
    SET_FLAGS_CMP_IF(blink.ticked, blink.timer, 1);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_runSubStateHandler_811CD94 ── */
/* Table offsets of the eight sub-state handlers (table off_811CDA8), as stored in the object's byte at 0x09. */
enum {
    SUB_STATE_TIMER_CLEAR_SHADER = 0,
    SUB_STATE_TIMER_SFX = 0x04,
    SUB_STATE_EMOTION_UPDATE = 0x08,
    SUB_STATE_TIMER_BEEP = 0x0C,
    SUB_STATE_CYCLE_ANIMATION = 0x10,
    SUB_STATE_ANIM_SOUND = 0x14,
    SUB_STATE_COUNTDOWN = 0x18,
    SUB_STATE_FADE_COLOR = 0x1C
};

/* Mask for a handler value that must be handed back to the caller. */
#define WRITE_BACK 0xFFFFFFFF

u32 countdown_step(S2008450 *obj, u32 object_address, u32 sound_param, u32 unchanged);
void timer_sfx_tick(Rec_timer_sfx_tick_obj *obj, BattleObject *objectRef, u32 soundParam);
bool update_emotion_with_early_exit_value(S2008450 *state, u32 *early_exit_value, u32 *sprite_block);
BeepTick timer_beep_tick(S2008450 *object, u32 sound_r2);
CycleAnimationLeftovers cycle_animation_timer(S2008450 *obj, u32 palette_table, u32 sprite_block);
AnimSoundResult tick_anim_sound(ObjectHeader *object, u32 r1, u32 r2);
void countdown_tick_sub_811CF44(Rec_countdown_tick_obj *obj);
u32 fade_color_step(S2008450 *object);

/* Values a handler hands back to the caller. Each mask is all ones when the value must be
 * written, and 0 when whatever the handler's own calls left behind stays. */

/* Runs the handler selected by the object's sub-state byte (a byte offset into the handler table). */
SubStateLeftovers run_sub_state_handler_object_runSubStateHandler_811CD94(S2008450 *object,
                                                                          BattleObject *object_address, u32 sound_param,
                                                                          u32 sprite_block) {
    SubStateLeftovers leftovers = {sound_param, 0, sprite_block, 0};
    u32 sub_state = object->CurAction;

    switch (sub_state) {
    case SUB_STATE_TIMER_CLEAR_SHADER:
        leftovers.sprite_block = countdown_step(object, (uintptr_t)object_address, sound_param, sprite_block);
        leftovers.sprite_block_mask = WRITE_BACK;
        break;
    case SUB_STATE_TIMER_SFX:
        timer_sfx_tick((Rec_timer_sfx_tick_obj *)object, object_address, sound_param);
        break;
    case SUB_STATE_EMOTION_UPDATE:
        /* both values stay as they are while the emotion timer runs */
        update_emotion_with_early_exit_value(object, &leftovers.sound_param, &leftovers.sprite_block);
        leftovers.sound_param_mask = WRITE_BACK;
        leftovers.sprite_block_mask = WRITE_BACK;
        break;
    case SUB_STATE_TIMER_BEEP: {
        BeepTick beep = timer_beep_tick(object, sound_param);
        if (beep.remaining == 0) {
            leftovers.sprite_block = beep.sprite_address;
            leftovers.sprite_block_mask = WRITE_BACK;
        }
        break;
    }
    case SUB_STATE_CYCLE_ANIMATION: {
        CycleAnimationLeftovers animation = cycle_animation_timer(object, sound_param, sprite_block);
        leftovers.sound_param = animation.palette_table;
        leftovers.sound_param_mask = WRITE_BACK;
        leftovers.sprite_block = animation.sprite_block;
        leftovers.sprite_block_mask = WRITE_BACK;
        break;
    }
    case SUB_STATE_ANIM_SOUND: {
        AnimSoundResult anim_sound;
        anim_sound = tick_anim_sound((ObjectHeader *)object, sub_state, sound_param);
        leftovers.sound_param = anim_sound.sound_param;
        leftovers.sound_param_mask = WRITE_BACK;
        break;
    }
    case SUB_STATE_COUNTDOWN:
        countdown_tick_sub_811CF44((Rec_countdown_tick_obj *)object);
        break;
    case SUB_STATE_FADE_COLOR:
        leftovers.sprite_block = (uintptr_t)object_address + fade_color_step(object);
        leftovers.sprite_block_mask = WRITE_BACK;
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
    return leftovers;
}

/* object_runSubStateHandler_811CD94: 0811CD94-0811CDC8 THUMB, bn6f asm32.s:32415
 * Dispatches to the object's update handler, then returns to the original caller.
 * inputs:  nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 * outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 * clobbers: - ; preserved: - */
Next object_runSubStateHandler_811CD94(void) {
    u32 caller_lr = LR; /* the handler's calls overwrite LR, so keep the caller's return address */
    SubStateLeftovers leftovers =
        run_sub_state_handler_object_runSubStateHandler_811CD94(G(S2008450, R5), G(BattleObject, R5), R2, R3);
    R2 = (R2 & ~leftovers.sound_param_mask) | (leftovers.sound_param & leftovers.sound_param_mask);
    R3 = (R3 & ~leftovers.sprite_block_mask) | (leftovers.sprite_block & leftovers.sprite_block_mask);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_tickTimerThenClearColorShader_811CDC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_811CDC8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);

enum {
    COUNTDOWN_SOUND_TICK = 0xF,          /* timer value at which the sound plays */
    COUNTDOWN_SOUND_ID = 0x8D,           /* sound effect played during the countdown */
    COUNTDOWN_RELOAD_sub_811CDC8 = 0x20, /* timer value set after it runs out */
    /* action entered when the countdown ends; a countdown has just finished here,
     * so CUR_ACTION_WAIT_ANIM (paused on a timer) does not describe it */
    ACTION_COUNTDOWN_DONE = 4
};

/* One step of the object's countdown timer.
 * At the sound tick, the countdown sound plays first if the object's first parameter is 1.
 * When the timer reaches zero, the object moves to the next action, its
 * color shader is cleared, and the timer is reloaded.
 * Returns the sprite block address from clearing the shader, else `unchanged`. */
u32 countdown_step(S2008450 *obj, u32 object_address, u32 sound_param, u32 unchanged) {
    u32 counter = obj->Animation;
    u32 next = counter - 1;
    u32 result = unchanged;

    if (counter == COUNTDOWN_SOUND_TICK && obj->Param1 == 1) {
        call_PlaySoundEffect_sub_811CDC8(COUNTDOWN_SOUND_ID, sound_param);
    }

    obj->Animation = next;

    if (next == 0) {
        obj->CurAction = ACTION_COUNTDOWN_DONE;
        result = zero_color_shader_slot((ObjectHeader *)obj, object_address).sum;
        obj->Animation = COUNTDOWN_RELOAD_sub_811CDC8;
    }

    return result;
}

Next object_tickTimerThenClearColorShader_811CDC8(void) {
    R3 = countdown_step(G(S2008450, R5), R5, R2, R3);
    RETURN_TO_CALLER();
}

/* ── object_timerSfxTick ── */
void spawn_centered_sprite(BattleObject *objectRef);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    TIMER_SFX_PERIOD = 0xF,
    TIMER_SFX_COUNT = 8,
    TIMER_SFX_FIRST = 0x1CD,
    TIMER_SFX_SECOND = 0xF7,
    EXPIRY_MODE_SPAWN_SPRITE = 1,
    EXPIRY_CLEARED_FLAG = 0x2,
    EXPIRY_COUNTER_STEP = 5
};

/* Count down the object's timer. When it expires, either spawn a centered sprite or clear one of the
 * object's flags and advance its counter, then restart the timer and play two sound effects. */
void timer_sfx_tick(Rec_timer_sfx_tick_obj *obj, BattleObject *objectRef, u32 soundParam) {
    if (--obj->unk_0C != 0) {
        return;
    }

    if (obj->unk_04 == EXPIRY_MODE_SPAWN_SPRITE) {
        spawn_centered_sprite(objectRef);
    } else {
        obj->unk_00 &= ~EXPIRY_CLEARED_FLAG;
        obj->unk_05 += EXPIRY_COUNTER_STEP;
    }

    obj->unk_0C = TIMER_SFX_PERIOD;
    obj->unk_09 = TIMER_SFX_COUNT;

    play_sound_effect(TIMER_SFX_FIRST, soundParam);
    play_sound_effect(TIMER_SFX_SECOND, soundParam);
}

Next object_timerSfxTick(void) {
    timer_sfx_tick(G(Rec_timer_sfx_tick_obj, R5), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_emotionUpdate ── */
GuiSpriteRegisters set_up_gui_sprite(S2008450 *obj, u32 obj_addr, u32 sprite_block, bool carry, bool overflow);
u32 add_emotion_change_entry(S2008450 *block);

enum {
    EMOTION_TIMER_FRAMES = 16,
    EMOTION_KIND_RECORD = 1, /* this kind records an emotion change when the timer expires */
    EMOTION_STEP_DEFAULT = 0x0C,
    EMOTION_STEP_RECORD = 0x1C,
};

/* Tick the emotion timer; when it runs out, restart it and advance the emotion state,
 * either recording an emotion change or setting up the GUI sprite.
 * Returns true if the sprite setup ran and exited early.
 * early_exit_value is set by the last of these calls: init_gui_sprite_sub_811D6F4, record_emotion_change; it stays as it is when there is none.
 * sprite_block is set from the last set_up_gui_sprite call; it stays as it is when there is none. */
bool update_emotion_with_early_exit_value(S2008450 *state, u32 *early_exit_value, u32 *sprite_block) {
    if (--state->Animation != 0) { /* Animation: the emotion timer */
        return false;
    }

    state->Animation = EMOTION_TIMER_FRAMES;

    if (state->Param1 != EMOTION_KIND_RECORD) {
        state->CurAction = EMOTION_STEP_DEFAULT;
        GuiSpriteRegisters sprite_registers = set_up_gui_sprite(state, (uintptr_t)state, *sprite_block, false, false);
        *sprite_block = sprite_registers.sprite_block;
        *early_exit_value = sprite_registers.table_or_offset;
        GuiSpriteSetup sprite_setup = (GuiSpriteSetup){sprite_registers.early_exit, sprite_registers.nz_value};
        *early_exit_value =
            ((*early_exit_value) & ~(0u - sprite_setup.early_exit)) | (A_byte_811D7B0 & (0u - sprite_setup.early_exit));
        return sprite_setup.early_exit;
    }

    state->CurAction = EMOTION_STEP_RECORD;
    *early_exit_value = add_emotion_change_entry(state);
    state->Animation = EMOTION_TIMER_FRAMES;
    state->PaletteBase = 0; /* PaletteBase: the emotion change flag */
    return false;
}

/* The same for callers that do not need early_exit_value. */
bool update_emotion(S2008450 *state) {
    u32 sprite_block = 0;
    u32 early_exit_value = 0;
    return update_emotion_with_early_exit_value(state, &early_exit_value, &sprite_block);
}

/* battle_emotionUpdate(r5 = emotion state) */
Next battle_emotionUpdate(void) {
    bool setupSkipped = update_emotion_with_early_exit_value(G(S2008450, R5), &R2, &R3);
    u32 skippedMask = 0u - setupSkipped;
    /* an early exit of the sprite setup leaves its table address behind */
    R2 = (R2 & ~skippedMask) | (A_byte_811D7B0 & skippedMask);
    RETURN_TO_CALLER();
}

/* ── object_timerBeepTick ── */
ShaderSlot zero_color_shader_slot(ObjectHeader *header, u32 object_address);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { BEEP_EXPIRED_ACTION = 0x10, BEEP_TIMER_FRAMES = 20, BEEP_SOUND = 0x100 };

/* An object that beeps; layout as this function uses it. */
typedef struct {
    u8 pad_00[9];
    u8 Action;
    u8 pad_0A[2];
    u8 BeepTimer;
} BeepObject;

/* Count down the object's beep timer. When it reaches zero, move the object to its next
 * action, clear its sprite colour shader, restart the timer and play the beep.
 * */
BeepTick timer_beep_tick(S2008450 *object, u32 sound_param) {
    BeepObject *beeper = (BeepObject *)object;
    BeepTick tick = {beeper->BeepTimer - 1, 0};

    beeper->BeepTimer = tick.remaining;
    if (tick.remaining == 0) {
        beeper->Action = BEEP_EXPIRED_ACTION;
        tick.sprite_address = zero_color_shader_slot((ObjectHeader *)object, (uintptr_t)object).sum;
        beeper->BeepTimer = BEEP_TIMER_FRAMES;
        play_sound_effect(BEEP_SOUND, sound_param);
    }
    return tick;
}

/* object_timerBeepTick(r5 = object, r2 = handed on to the sound effect) -> r0 = frames left, r3 */
Next object_timerBeepTick(void) {
    BeepTick tick = timer_beep_tick(G(S2008450, R5), R2);
    R0 = tick.remaining;
    R3 = set_or_kept(tick.remaining == 0, tick.sprite_address, R3);
    SET_FLAGS_CMP(R0 + 1, 1);
    RETURN_TO_CALLER();
}

/* ── object_cycleAnimationTimer ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

/* object_cycleAnimationTimer: 0811CE88-0811CEC4 (bn6f). Counts down the object's animation timer.
 * When it reaches zero, the timer and the phase length are restarted. Unless the gate byte is set,
 * the animation mapped to the object's state is then started, its sprite data is loaded and its
 * shadow is turned off. */

enum {
    ANIM_PHASE_LEN_RESET = 20, /* phase length set when the timer expires */
    ANIM_TIMER_RESET = 10,     /* frames until the next expiry */
    ANIM_STATE_BASE = 5        /* object state of the first entry in the animation table */
};

/* What the sprite calls leave behind for the caller; the entry values when no animation is started. */

CycleAnimationLeftovers cycle_animation_timer(S2008450 *obj, u32 palette_table, u32 sprite_block) {
    CycleAnimationLeftovers leftovers = {palette_table, sprite_block};

    if (--obj->Animation != 0) { /* still counting down */
        return leftovers;
    }

    /* Phase finished: restart the timers. */
    obj->CurAction = ANIM_PHASE_LEN_RESET;
    obj->Animation = ANIM_TIMER_RESET;

    if (obj->Param4 != 0) { /* gate set: keep the current animation */
        return leftovers;
    }

    u8 animation = byte_811CEBC[obj->Param2 - ANIM_STATE_BASE];
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, animation);
    leftovers.palette_table = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj).sum;
    leftovers.sprite_block = (u32)set_sprite_no_shadow((ObjectHeader *)obj).sprite;
    return leftovers;
}

/* Entry point: r5 = object pointer. */
Next object_cycleAnimationTimer(void) {
    CycleAnimationLeftovers leftovers = cycle_animation_timer(G(S2008450, R5), R2, R3);
    R2 = leftovers.palette_table;
    R3 = leftovers.sprite_block;
    RETURN_TO_CALLER();
}

/* ── object_tickAnimSound ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_tickAnimSound(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    u32 sound_param;
    bool c;
    bool v;
} call_PlaySoundEffect_result_object_tickAnimSound;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_object_tickAnimSound call_PlaySoundEffect_object_tickAnimSound(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_object_tickAnimSound){
        sound_param, (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

enum {
    FIRST_KIND = 5,       /* object kind of the first table entry */
    STATE_WITH_SOUND = 5, /* sounds play only in this state */
    TICK_PERIOD = 0x28,   /* frames between ticks */
    TICK_ACTION = 0x18,   /* written to CurAction on every tick */
    SOUND_UNK_0B = 0x10,  /* written to offset 0x0B when sounds play */
    NO_SOUND = 0xFFFF,    /* the kind has no second sound */
    SECOND_SOUND_PARAM = 0xFF00
};

#define ADD_SIGN_BIT     0x80000000u
#define ADD_MAX_POSITIVE 0x7FFFFFFFu
#define ADD_ALL_ONES     0xFFFFFFFFu

/* layout as this function uses it: a byte in a gap of S2008450 */
typedef struct {
    u8 pad_00[0x0B];
    u8 unk_0B;
} AnimSoundExtra;

static void set_add_operands(AnimSoundResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->carryOverflowA = ADD_SIGN_BIT;
        result->carryOverflowB = ADD_SIGN_BIT;
    } else if (carry) {
        result->carryOverflowA = ADD_ALL_ONES;
        result->carryOverflowB = 1;
    } else if (overflow) {
        result->carryOverflowA = ADD_MAX_POSITIVE;
        result->carryOverflowB = 1;
    } else {
        result->carryOverflowA = 0;
        result->carryOverflowB = 0;
    }
}

/* Count down the object's animation timer. When it expires, start the animation
 * if needed, play the kind's sound effect(s), and restart the timer.
 * spriteAddress is replaced only when the animation is started. */
AnimSoundResult tick_anim_sound_and_sprite(ObjectHeader *object, u32 shadowResult, u32 soundParam, u32 *spriteAddress) {
    S2008450 *animObject = (S2008450 *)object;
    bool carry, overflow;

    /* the Animation byte is the frame countdown here */
    u32 oldTimer = animObject->Animation;
    u32 timer = oldTimer - 1;
    animObject->Animation = timer;
    if (timer != 0) {
        AnimSoundResult waiting = {timer, shadowResult, soundParam};
        set_add_operands(&waiting, oldTimer >= 1, false);
        return waiting;
    }

    /* Param4 is zero until the animation has been set up */
    if (animObject->Param4 == 0) {
        u32 kindIndex = animObject->Param2 - FIRST_KIND;
        call_sprite_setAnimation_object_tickAnimSound(byte_811CF3C[kindIndex], object);
        soundParam = load_sprite_animation_data_sprite_loadAnimationData(object).sum;
        SpriteNoShadowResult noShadow = set_sprite_no_shadow(object);
        shadowResult = noShadow.resultFlag;
        *spriteAddress = (u32)noShadow.sprite;
    }

    u32 state = animObject->Param1;
    carry = state >= STATE_WITH_SOUND;
    overflow = false;
    if (state == STATE_WITH_SOUND) {
        ((AnimSoundExtra *)animObject)->unk_0B = SOUND_UNK_0B;

        u32 tableOffset = (animObject->Param2 - FIRST_KIND) << 1;
        call_PlaySoundEffect_object_tickAnimSound(byte_811CF28[tableOffset / sizeof(*byte_811CF28)], soundParam);

        /* some kinds have a second sound */
        u32 secondSound = byte_811CF32[tableOffset / sizeof(*byte_811CF32)];
        shadowResult = NO_SOUND;
        soundParam = SECOND_SOUND_PARAM;
        carry = secondSound >= NO_SOUND;
        if (secondSound != NO_SOUND) {
            call_PlaySoundEffect_result_object_tickAnimSound played =
                call_PlaySoundEffect_object_tickAnimSound(secondSound, soundParam);
            soundParam = played.sound_param;
            carry = played.c;
            overflow = played.v;
        }
    }

    animObject->Animation = TICK_PERIOD;
    animObject->CurAction = TICK_ACTION;

    AnimSoundResult ticked = {TICK_ACTION, shadowResult, soundParam};
    set_add_operands(&ticked, carry, overflow);
    return ticked;
}

/* The same tick, for callers that do not need the sprite address. */
AnimSoundResult tick_anim_sound(ObjectHeader *object, u32 shadowResult, u32 soundParam) {
    u32 spriteAddress = 0;
    return tick_anim_sound_and_sprite(object, shadowResult, soundParam, &spriteAddress);
}

/* object_tickAnimSound(r5 = object) */
Next object_tickAnimSound(void) {
    u32 spriteAddress = R3;
    AnimSoundResult result = tick_anim_sound_and_sprite(G(ObjectHeader, R5), R1, R2, &spriteAddress);
    R2 = result.sound_param;
    R3 = spriteAddress;
    RETURN_TO_CALLER();
}

/* ── object_tickByteCThenSetByte8To8_811CF44 ── */
/* Battle object countdown: decrement the byte at +0xC. When it reaches zero, reload the byte at +8
 * with 8. */
#define COUNTDOWN_RELOAD 8

void countdown_tick_sub_811CF44(Rec_countdown_tick_obj *obj) {
    u32 old = obj->unk_0C;
    u32 remaining = old - 1;

    obj->unk_0C = remaining;
    if (remaining != 0) {
    } else {
        obj->unk_08 = COUNTDOWN_RELOAD;
    }
}

Next object_tickByteCThenSetByte8To8_811CF44(void) {
    countdown_tick_sub_811CF44(G(Rec_countdown_tick_obj, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_fadeColorStep ── */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);

enum {
    FADE_LEVEL_STEP = 2,
    FADE_LEVEL_MAX = 0x1F, /* brightest 5-bit colour channel value */
    FADE_STATE_DONE = 8    /* object state once the fade timer runs out */
};

/* Brighten the sprite's grey colour shader by one step and tick the fade timer.
 * In this routine PaletteBase holds the fade level and Animation the frames left.
 * Returns the sprite offset given by set_color_shader. */
u32 fade_color_step(S2008450 *object) {
    u32 level = object->PaletteBase + FADE_LEVEL_STEP;
    s32 timer;
    u32 grey_color;

    if (level >= FADE_LEVEL_MAX) {
        level = FADE_LEVEL_MAX;
    }
    object->PaletteBase = level;

    timer = object->Animation - 1;
    if (timer <= 0) {
        object->CurState = FADE_STATE_DONE;
        timer = 0;
    }
    object->Animation = timer;

    /* BGR555 grey: same intensity in red, green and blue */
    level = object->PaletteBase;
    grey_color = level | (level << 5) | (level << 10);

    return set_color_shader(grey_color, (ObjectHeader *)object);
}

Next sprite_fadeColorStep(void) {
    u32 sprite_offset = fade_color_step(G(S2008450, R5));
    R3 = R5 + sprite_offset;
    RETURN_TO_CALLER();
}

/* ── object_countDownByte12ThenSetByte8To8_811CF94 ── */
enum {
    /* State entered when the countdown runs out. The shared names for 8 belong to
     * battle objects and overworld NPCs, not to this struct. */
    STATE_COUNTDOWN_DONE = 8
};

/* Count down the byte timer (the Scale member); when it reaches zero, move
 * to the countdown-done state. */
void tick_countdown_object_countDownByte12ThenSetByte8To8_811CF94(S2008450 *obj) {
    if (--obj->Scale == 0) {
        obj->CurState = STATE_COUNTDOWN_DONE;
    }
}

Next object_countDownByte12ThenSetByte8To8_811CF94(void) {
    tick_countdown_object_countDownByte12ThenSetByte8To8_811CF94(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_behaviorDispatch ── */
/* object_behaviorDispatch (0811CFA4): run the behavior handler selected by the
 * object's current action byte. That byte is a byte offset into the handler
 * table at off_811CFB8, so it advances in steps of one table entry. */

void tick_countdown_sub_811CFD0(S2008450 *obj);
FlagOperands_object_advanceOnTimerExpired step_expiry_timer(S2008450 *object, u32 soundArg, u32 *timeLeft,
                                                            u32 *stateValue, u32 *spriteBlock);
u32 update_white_flash_sprite_updateWhiteFlash(S2008450 *sprite, u32 previous_shader_dest);
CycleStepResult object_anim_cycle_timer_step(ObjectHeader *obj);
AnimSwitchTimerResult tick_anim_switch_timer_battleObject_tickTimerThenSwitchAnim_811D080(ObjectHeader *object,
                                                                                          u32 paletteTable,
                                                                                          u32 spriteBlock);
void return_immediately_sub_811D0A8(void);

/* Byte offsets of the handlers in the behavior table. */
enum {
    BEHAVIOR_COUNTDOWN = 0x0,
    BEHAVIOR_ADVANCE_ON_TIMER = 0x4,
    BEHAVIOR_WHITE_FLASH = 0x8,
    BEHAVIOR_ANIM_CYCLE = 0xC,
    BEHAVIOR_TIMER_THEN_SWITCH_ANIM = 0x10,
    BEHAVIOR_NONE = 0x14
};

/* Look up the handler for this object's behavior and run it. */
void dispatch_behavior(S2008450 *object, u32 sound_arg, u32 *shader_dest) {
    u32 behavior = object->CurAction;
    u32 handler = off_811CFB8[behavior / sizeof(*off_811CFB8)];

    switch (behavior) {
    case BEHAVIOR_COUNTDOWN:
        tick_countdown_sub_811CFD0(object);
        break;
    case BEHAVIOR_ADVANCE_ON_TIMER: {
        /* the handler starts from its own address and the behavior byte */
        u32 time_left = handler;
        u32 state_value = behavior;
        step_expiry_timer(object, sound_arg, &time_left, &state_value, shader_dest);
        break;
    }
    case BEHAVIOR_WHITE_FLASH:
        *shader_dest = update_white_flash_sprite_updateWhiteFlash(object, *shader_dest);
        break;
    case BEHAVIOR_ANIM_CYCLE:
        object_anim_cycle_timer_step((ObjectHeader *)object);
        break;
    case BEHAVIOR_TIMER_THEN_SWITCH_ANIM:
        *shader_dest =
            tick_anim_switch_timer_battleObject_tickTimerThenSwitchAnim_811D080((ObjectHeader *)object, 0, *shader_dest)
                .spriteBlock;
        break;
    case BEHAVIOR_NONE:
        return_immediately_sub_811D0A8();
        break;
    default:
        /* past the end of the table: never happens in the game */
        break;
    }
}

/* object_behaviorDispatch(r5 = object) -> handler's results */
Next object_behaviorDispatch(void) {
    u32 caller_lr = LR;
    dispatch_behavior(G(S2008450, R5), R2, &R3);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_countdownThenSetState4_811CFD0 ── */
/* object_countdownThenSetState4_811CFD0 (0811CFD0): one tick of the object's countdown. When the timer reaches zero it
 * is reloaded and the object moves on to its next action. */

enum {
    RELOAD_TIMER_TICKS = 30,
    /* Action entered when the countdown ends. This is an S2008450 object, and the code does not
     * show that the action is a wait, so the BattleObject action names are not used. */
    ACTION_AFTER_COUNTDOWN = 4
};

void tick_countdown_sub_811CFD0(S2008450 *obj) {
    /* The timer is counted down as a byte and reloaded as a halfword. */
    if (--obj->Animation == 0) {
        obj->ItemCount = RELOAD_TIMER_TICKS;
        obj->CurAction = ACTION_AFTER_COUNTDOWN;
    }
}

Next object_countdownThenSetState4_811CFD0(void) {
    tick_countdown_sub_811CFD0(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_advanceOnTimerExpired ── */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool z;
    bool n;
    bool c;
    bool v;
} call_PlaySoundEffect_result_object_advanceOnTimerExpired;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_object_advanceOnTimerExpired
call_PlaySoundEffect_object_advanceOnTimerExpired(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_object_advanceOnTimerExpired){
        (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0,
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

#define SOUND_TIMER_EXPIRED  0x194
#define COLOR_SHADER_EXPIRED 0xFFFF

enum {
    EXPIRED_CHIP_INDEX = 0x1F,
    EXPIRED_FLAGS = 0x23,
    RELOADED_TIMER_FRAMES = 3,
    /* next action of this object; it is not a BattleObject, so the shared delay-wait name does not apply */
    ACTION_AFTER_EXPIRY = 8
};

/* Operands whose ADD reproduces a given set of N, Z, C, V flags. */

/* Indexed by N:Z:C:V. Combinations that arithmetic cannot produce are left as 0 + 0. */
static FlagOperands_object_advanceOnTimerExpired flag_operands_object_advanceOnTimerExpired(bool n, bool z, bool c,
                                                                                            bool v) {
    static const FlagOperands_object_advanceOnTimerExpired table[16] = {
        [0x0] = {1, 0},          [0x2] = {2, 0xFFFFFFFF},          [0x3] = {0x80000000, 0x80000001},
        [0x4] = {0, 0},          [0x6] = {1, 0xFFFFFFFF},          [0x7] = {0x80000000, 0x80000000},
        [0x8] = {0x80000000, 0}, [0x9] = {0x40000000, 0x40000000}, [0xA] = {0xFFFFFFFF, 0xFFFFFFFF},
    };
    return table[(n << 3) | (z << 2) | (c << 1) | (v << 0)];
}

/* Count down the object's timer. When it runs out, reset the sprite's color shader,
 * move the object on to its next state and play a sound effect.
 * timeLeft is written only while the timer is still running;
 * stateValue and spriteBlock (the address of the sprite block whose shader was reset)
 * are written only when it expires. */
FlagOperands_object_advanceOnTimerExpired step_expiry_timer(S2008450 *object, u32 soundArg, u32 *timeLeft,
                                                            u32 *stateValue, u32 *spriteBlock) {
    u32 timer = object->Animation;

    if (timer > 1) {
        object->Animation = timer - 1;
        *timeLeft = timer - 1;
        /* flags of the decrement: positive, nonzero, no borrow, no overflow */
        return flag_operands_object_advanceOnTimerExpired(false, false, true, false);
    }

    u32 spriteOffset = set_color_shader(COLOR_SHADER_EXPIRED, (ObjectHeader *)object);
    *spriteBlock = (uintptr_t)object + spriteOffset;
    object->ChipIndex = EXPIRED_CHIP_INDEX;
    *stateValue = EXPIRED_FLAGS;
    object->Flags = *stateValue;
    object->ItemCount = RELOADED_TIMER_FRAMES; /* restart the timer */
    object->CurAction = ACTION_AFTER_EXPIRY;

    call_PlaySoundEffect_result_object_advanceOnTimerExpired sound =
        call_PlaySoundEffect_object_advanceOnTimerExpired(SOUND_TIMER_EXPIRED, soundArg);
    return flag_operands_object_advanceOnTimerExpired(sound.n, sound.z, sound.c, sound.v);
}

/* The timer step for callers that do not need the sprite block's address. */
FlagOperands_object_advanceOnTimerExpired advance_on_timer_expired(S2008450 *object, u32 soundArg, u32 *timeLeft,
                                                                   u32 *stateValue) {
    u32 spriteBlock = 0;

    return step_expiry_timer(object, soundArg, timeLeft, stateValue, &spriteBlock);
}

/* object_advanceOnTimerExpired(r5 = object, r2 = passed on to PlaySoundEffect) */
Next object_advanceOnTimerExpired(void) {
    u32 spriteBlock = R3;
    step_expiry_timer(G(S2008450, R5), R2, &R0, &R1, &spriteBlock);
    R3 = spriteBlock;
    RETURN_TO_CALLER();
}

/* ── sprite_updateWhiteFlash ── */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);

enum {
    FLASH_STEP_FRAMES = 3,   /* frames each brightness level is shown */
    FLASH_END_FRAMES = 0x3C, /* timer of the state that follows the flash */
    FLASH_END_STATE = 0x0C,  /* action entered once the flash has faded out */
    SHADER_ENABLE = 0x8000,
    SHADER_GREEN_SHIFT = 5,
    SHADER_BLUE_SHIFT = 10
};

/* Advance the sprite's white flash by one frame. When the step timer expires,
 * dim the flash one level and apply it as a gray colour shader.
 * ItemCount is the step timer and ChipIndex the brightness level.
 * Returns the address the colour shader was stored through, or
 * previous_shader_dest unchanged if no step happened. */
u32 update_white_flash_sprite_updateWhiteFlash(S2008450 *sprite, u32 previous_shader_dest) {
    if (--sprite->ItemCount != 0) {
        return previous_shader_dest;
    }

    if (--sprite->ChipIndex == 0) {
        sprite->CurAction = FLASH_END_STATE;
        sprite->ItemCount = FLASH_END_FRAMES;
    } else {
        sprite->ItemCount = FLASH_STEP_FRAMES;
    }

    /* same intensity in all three 5-bit colour channels */
    u32 intensity = sprite->PaletteBase;
    u32 color = intensity | (intensity << SHADER_GREEN_SHIFT) | (intensity << SHADER_BLUE_SHIFT) | SHADER_ENABLE;
    u32 sprite_offset = set_color_shader(color, (ObjectHeader *)sprite);

    return (uintptr_t)sprite + sprite_offset;
}

/* sprite_updateWhiteFlash(r5 = sprite) -> r3 */
Next sprite_updateWhiteFlash(void) {
    R3 = update_white_flash_sprite_updateWhiteFlash(G(S2008450, R5), R3);
    RETURN_TO_CALLER();
}

/* ── object_animCycleTimerStep ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

/* object_animCycleTimerStep (0811D058): count down the object's animation cycle timer.
 * When the timer runs out, switch to the next animation (base index + 4), reload the
 * sprite data, clear the shadow, and restart the timer at 0xF with the phase byte at 0x10.
 * Otherwise only the timer is decremented. */

enum {
    NEXT_ANIM_OFFSET = 4, /* the next animation is the base index plus 4 */
    CYCLE_RELOAD_FRAMES = 0xF,
    CYCLE_PHASE_DONE = 0x10
};

/* An object with an animation cycle: layout as this function uses it. */
typedef struct {
    u8 pad_00[9];
    u8 CyclePhase; /* set when a cycle completes */
    u8 pad_0A[2];
    u16 CycleTimer; /* frames left in the current animation cycle */
    u8 pad_0E[2];
    u8 AnimBaseIndex;
} AnimCycleObject;

/* Returns the timer or phase value plus the operands of the compare that gives the final flags.
 * The palette table entry and sprite block are only replaced when a cycle completes. */
static CycleStepResult step_anim_cycle_timer(ObjectHeader *obj, u32 *paletteTableEntry, ObjectSprite **sprite) {
    AnimCycleObject *cycle = (AnimCycleObject *)obj;
    u32 timer = cycle->CycleTimer;
    u32 remaining = timer - 1;

    cycle->CycleTimer = remaining;

    /* Timer still running: the flags are those of timer - 1. */
    if (remaining != 0) {
        return (CycleStepResult){remaining, .cmp_lhs = timer, .cmp_rhs = 1};
    }

    /* Cycle complete: advance the animation and reload the sprite state. */
    set_sprite_animation_sprite_setAnimation(obj, NEXT_ANIM_OFFSET + cycle->AnimBaseIndex);
    *paletteTableEntry = load_sprite_animation_data_sprite_loadAnimationData(obj).sum;
    *sprite = set_sprite_no_shadow(obj).sprite;

    cycle->CycleTimer = CYCLE_RELOAD_FRAMES;
    cycle->CyclePhase = CYCLE_PHASE_DONE;

    return (CycleStepResult){CYCLE_PHASE_DONE, .cmp_lhs = 0, .cmp_rhs = -1};
}

CycleStepResult object_anim_cycle_timer_step(ObjectHeader *obj) {
    u32 paletteTableEntry = 0;
    ObjectSprite *sprite = NULL;

    return step_anim_cycle_timer(obj, &paletteTableEntry, &sprite);
}

Next object_animCycleTimerStep(void) {
    u32 paletteTableEntry = R2;
    ObjectSprite *sprite = G(ObjectSprite, R3);
    CycleStepResult res = step_anim_cycle_timer(G(ObjectHeader, R5), &paletteTableEntry, &sprite);
    R2 = paletteTableEntry;
    R3 = (u32)sprite;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimerThenSwitchAnim_811D080 ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

enum {
    SWITCH_ANIM_OFFSET = 5, /* new animation = base animation + this */
    ACTION_AFTER_ANIM_SWITCH = 0x14,
    ANIM_SWITCH_TIMER_FRAMES = 50
};

/* Count the object's timer down. When it runs out, switch the object to its
 * next animation, turn its shadow off and reload the timer.
 * The two values passed in are returned unchanged while the timer is running. */
AnimSwitchTimerResult tick_anim_switch_timer_battleObject_tickTimerThenSwitchAnim_811D080(ObjectHeader *object,
                                                                                          u32 paletteTable,
                                                                                          u32 spriteBlock) {
    S2008450 *timed = (S2008450 *)object;
    AnimSwitchTimerResult result = {paletteTable, spriteBlock};

    /* ItemCount holds the frames left before the switch */
    if (--timed->ItemCount != 0) {
        return result;
    }

    /* the base animation index is the low byte of the field */
    set_sprite_animation_sprite_setAnimation(object, SWITCH_ANIM_OFFSET + *(const u8 *)&timed->Unk_10);
    result.paletteTable = load_sprite_animation_data_sprite_loadAnimationData(object).sum;
    result.spriteBlock = (u32)set_sprite_no_shadow(object).sprite;

    timed->CurAction = ACTION_AFTER_ANIM_SWITCH;
    timed->ItemCount = ANIM_SWITCH_TIMER_FRAMES;
    return result;
}

void battleObject_tick_timer(ObjectHeader *object) {
    tick_anim_switch_timer_battleObject_tickTimerThenSwitchAnim_811D080(object, 0, 0);
}

Next battleObject_tickTimerThenSwitchAnim_811D080(void) {
    AnimSwitchTimerResult result =
        tick_anim_switch_timer_battleObject_tickTimerThenSwitchAnim_811D080(G(ObjectHeader, R5), R2, R3);
    R2 = result.paletteTable;
    R3 = result.spriteBlock;
    RETURN_TO_CALLER();
}

/* ── object_behaviorNoop_811D0A8 ── */
/* object_behaviorNoop_811D0A8: push {lr} / pop {pc}. The function does nothing but return to its
 * caller, so the typed body is empty. The saved-LR push/pop is not reproduced. */
void return_immediately_sub_811D0A8(void) {
}

Next object_behaviorNoop_811D0A8(void) {
    return_immediately_sub_811D0A8();
    RETURN_TO_CALLER();
}

/* ── object_dispatchByByte9_811D0AC ── */
u32 center_and_arm_timer(u32 sound_param, S2008450 *object);
SpriteCountdownResult tick_sprite_countdown(u32 fallbackSprite, S2008450 *sprite, u32 priorityMask,
                                            u32 subRecordAddress);
void return_to_caller(void);

/* CurAction values: byte offsets into the original's handler table. */
enum { ACTION_CENTER_AND_ARM = 0, ACTION_COUNTDOWN = 4, ACTION_IDLE = 8 };

/* Run the handler for the object's current action: center the object and arm its
 * timer, count the timer down to set up the GUI sprite, or do nothing.
 * sound_result is written only by the centering action; on the other actions it is
 * left as the handler leaves it.
 * priority_mask is set from the last sprite_countdown_tick call; it stays as it is when there is none. */
void run_current_action_object_dispatchByByte9_811D0AC(u32 sound_param, S2008450 *object, u32 *sound_result,
                                                       u32 *priority_mask) {
    u8 action = (object)->CurAction;

    switch (action) {
    case ACTION_CENTER_AND_ARM:
        *sound_result = center_and_arm_timer(sound_param, object);
        break;
    case ACTION_COUNTDOWN:
        *priority_mask = tick_sprite_countdown(action, object, *priority_mask, 0).priorityMask;
        break;
    case ACTION_IDLE:
        return_to_caller();
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

/* object_dispatchByByte9_811D0AC(r5 = object, r2 = sound parameter) */
Next object_dispatchByByte9_811D0AC(void) {
    run_current_action_object_dispatchByByte9_811D0AC(R2, G(S2008450, R5), &R3, &R2);
    RETURN_TO_CALLER();
}

/* ── object_centerAndArmTimer ── */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_centerAndArmTimer(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SPRITE_CENTER_X_object_centerAndArmTimer = 0x80,
    SPRITE_CENTER_Y_object_centerAndArmTimer = 0x80,
    LOG_OUT_TIMER_FRAMES = 16,
};

/* Centers the object's sprite on screen, arms its 16-frame timer, puts it in the waiting state and plays the
 * log-out sound. sound_param is passed through to the sound effect unchanged.
 * Returns the address of the sprite sub-block whose coordinates were set. */
u32 center_and_arm_timer(u32 sound_param, S2008450 *object) {
    SpriteBlock sprite_block = set_sprite_coordinates(SPRITE_CENTER_X_object_centerAndArmTimer,
                                                      SPRITE_CENTER_Y_object_centerAndArmTimer, (BattleObject *)object);
    object->ItemCount = LOG_OUT_TIMER_FRAMES; /* this field serves as the timer here */
    object->CurAction = CUR_ACTION_WAIT_ANIM;
    call_PlaySoundEffect_object_centerAndArmTimer(SOUND_LOG_OUT_76, sound_param);
    return sprite_block.block;
}

Next object_centerAndArmTimer(void) {
    R3 = center_and_arm_timer(R2, G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_delayThenInitGuiSprite_811D0EC ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_811D0EC(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);

/* The countdown byte is the record's Animation member; CurAction is its state byte. */
enum {
    GUI_SPRITE_ID = 0x8A,
    GUI_SPRITE_BYTE3_object_delayThenInitGuiSprite_811D0EC = 0x80,
    GUI_SPRITE_PRIORITY_object_delayThenInitGuiSprite_811D0EC = 2,
    GUI_SPRITE_SUB_RECORD_A = 3,
    COUNTDOWN_RELOAD_FRAMES = 0x1E,
    COUNTDOWN_END_STATE = 0x8,
};

/* Values the sprite setup leaves for the caller; unchanged while the countdown runs. */

/* Decrement the countdown. When it reaches zero, restart the GUI sprite, set up its
 * animation, shadow, priority and sub-record, then reload the countdown and set the end state. */
SpriteCountdownResult tick_sprite_countdown(u32 fallbackSprite, S2008450 *sprite, u32 priorityMask,
                                            u32 subRecordAddress) {
    SpriteCountdownResult result = {priorityMask, subRecordAddress};

    if (--sprite->Animation != 0) {
        return result;
    }

    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_ID, fallbackSprite, (uintptr_t)sprite,
                                          GUI_SPRITE_BYTE3_object_delayThenInitGuiSprite_811D0EC);
    call_sprite_setAnimation_sub_811D0EC(0, (ObjectHeader *)sprite);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
    set_sprite_no_shadow((ObjectHeader *)sprite);
    result.priorityMask = set_sprite_priority_sprite_setPriority_8002E14(
                              GUI_SPRITE_PRIORITY_object_delayThenInitGuiSprite_811D0EC, (ObjectHeader *)sprite)
                              .priorityMask;
    result.subRecordAddress =
        set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)sprite, GUI_SPRITE_SUB_RECORD_A) +
        (uintptr_t)sprite;

    sprite->Animation = COUNTDOWN_RELOAD_FRAMES;
    sprite->CurAction = COUNTDOWN_END_STATE;
    return result;
}

/* Entry for callers that only need the countdown and sprite setup. */
void sprite_countdown_tick(u32 fallbackSprite, S2008450 *sprite) {
    tick_sprite_countdown(fallbackSprite, sprite, 0, 0);
}

Next object_delayThenInitGuiSprite_811D0EC(void) {
    u32 object = R5;
    SpriteCountdownResult result = tick_sprite_countdown(R1, G(S2008450, R5), R2, R3);
    R2 = result.priorityMask;
    R3 = result.subRecordAddress;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_emptyHandler_811D120 ── */
/* object_emptyHandler_811D120: 0811D120-0811D124 THUMB. The original pushes LR and pops it into PC,
 * so it does nothing except return to its caller. The saved-register push/pop is
 * not reproduced; RETURN_TO_CALLER() performs the return. */
void return_to_caller(void) {
    /* Nothing to do: the function is an empty return stub. */
}

/* object_emptyHandler_811D120(lr = return address): no inputs used, no outputs. */
Next object_emptyHandler_811D120(void) {
    return_to_caller();
    RETURN_TO_CALLER();
}

/* ── object_dispatchByState_811D124 ── */
/* the handlers of off_811D138 (typed functions, called directly) */
u32 reset_object_state_sub_811D148(Rec_reset_object_state_obj *obj);
SpriteTimerTick sprite_timer_tick(S2008450 *sprite_addr);
TimerTickResult_sub_811D19C tick_countdown_timer_sub_811D19C(Rec_tick_countdown_timer_obj_2 *obj, u32 r1_in);
void return_without_effect_sub_811D1B4(void);

/* Selectors of off_811D138 (a byte offset; the ROM words, in order: 0x0811d149, 0x0811d15d, 0x0811d19d, 0x0811d1b5). */
enum {
    RUN_SUB_811D148 = 0,
    RUN_SUB_811D15C = 4,
    RUN_SUB_811D19C = 8,
    RUN_SUB_811D1B4 = 12,
};

/* Run the handler for the object's current sub-state. */
void run_object_state_handler_sub_811D124(Rec_run_object_state_handler_sub_811D124_object *object,
                                          Rec_reset_object_state_obj *obj, S2008450 *sprite_addr,
                                          Rec_tick_countdown_timer_obj_2 *obj_2) {
    u32 state = object->unk_09;

    switch (state) {
    case RUN_SUB_811D148:
        reset_object_state_sub_811D148(obj);
        break;
    case RUN_SUB_811D15C:
        sprite_timer_tick(sprite_addr);
        break;
    case RUN_SUB_811D19C:
        tick_countdown_timer_sub_811D19C(obj_2, state);
        break;
    case RUN_SUB_811D1B4:
        return_without_effect_sub_811D1B4();
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4803b500) */
        break;
    }
}

/* object_dispatchByState_811D124(r5 = object) -> whatever the state handler returns */
Next object_dispatchByState_811D124(void) {
    run_object_state_handler_sub_811D124(G(Rec_run_object_state_handler_sub_811D124_object, R5),
                                         G(Rec_reset_object_state_obj, R5), G(S2008450, R5),
                                         G(Rec_tick_countdown_timer_obj_2, R5));
    RETURN_TO_CALLER();
}

/* ── object_set0CToCFAndState4_811D148 ── */
/* Values written when the object's display state is reset. */
enum {
    RESET_STATE_09 = 4,      /* state byte (offset of CurAction) */
    RESET_HALFWORD_0C = 0xCF /* display halfword; meaning not shown by this code */
};

/* Reset an object's display-state fields: set the display halfword and state byte, and clear the phase byte. */
u32 reset_object_state_sub_811D148(Rec_reset_object_state_obj *obj) {
    obj->unk_0C = RESET_HALFWORD_0C;
    obj->unk_09 = RESET_STATE_09;
    obj->unk_0A = 0;
    return 0;
}

Next object_set0CToCFAndState4_811D148(void) {
    reset_object_state_sub_811D148(G(Rec_reset_object_state_obj, R5));
    RETURN_TO_CALLER();
}

/* ── object_startTableAnimOnTimerExpiry_811D15C ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Sprite animation timer. Each sprite has a countdown. When it runs out, the sprite takes the
 * animation step at its table offset (the table holds (animation id, next timer) halfword pairs),
 * reapplies the sprite setup without a shadow, plays the step sound unless the sprite mutes it,
 * and moves to a new action. */

enum {
    SFX_STEP_SOUND = 0x1C6,
    SPRITE_ACTION_AFTER_STEP = 8 /* action set once the step was applied */
};

/* Compare operands that reproduce a given carry/overflow pair. */
#define CMP_SIGN_BIT       0x80000000u
#define CMP_ABOVE_SIGN_BIT 0x80000001u

static void cmp_operands_for_cv(bool c, bool v, u32 *lhs, u32 *rhs) {
    if (c && !v) {
        *lhs = 1;
        *rhs = 0;
    } else if (!c && !v) {
        *lhs = 0;
        *rhs = CMP_ABOVE_SIGN_BIT;
    } else if (c && v) {
        *lhs = CMP_SIGN_BIT;
        *rhs = 1;
    } else {
        *lhs = 0;
        *rhs = CMP_ABOVE_SIGN_BIT; /* approximation for C=0,V=1 */
    }
}

typedef struct {
    SpriteTimerTick tick;
    u32 paletteTable; /* left by the animation load, else as passed in */
    u32 spriteBlock;  /* left by the shadow removal, else as passed in */
} SpriteTimerStep;

static SpriteTimerStep step_sprite_timer(S2008450 *sprite, u32 paletteTable, u32 spriteBlock) {
    /* Count the timer down; keep ticking while it is nonzero. */
    u32 timer = sprite->ItemCount;
    u32 remaining = timer - 1;
    sprite->ItemCount = remaining;
    if (remaining != 0) {
        return (SpriteTimerStep){{remaining, timer, 1}, paletteTable, spriteBlock};
    }

    /* Timer expired: read the next animation step from the table (the sprite holds a byte offset). */
    u32 step = sprite->CurPhase / sizeof(u16);
    u32 animationId = dword_811D198[step];
    sprite->ItemCount = dword_811D198[step + 1];

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)sprite, animationId);
    AnimLoadResult loaded = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)sprite);
    SpriteNoShadowResult noShadow = set_sprite_no_shadow((ObjectHeader *)sprite);

    u32 compareLhs;
    u32 compareRhs;
    u32 soundMuted = sprite->Param2;
    if (soundMuted != 0) {
        compareLhs = soundMuted;
        compareRhs = 0;
    } else {
        SoundQueueFlags sound = play_sound_effect(SFX_STEP_SOUND, loaded.sum);
        u32 total = sound.lhs + sound.rhs;
        bool carry = total < sound.lhs;
        bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ total)) >> 31) != 0;
        cmp_operands_for_cv(carry, overflow, &compareLhs, &compareRhs);
    }

    sprite->CurAction = SPRITE_ACTION_AFTER_STEP;
    return (SpriteTimerStep){{SPRITE_ACTION_AFTER_STEP, compareLhs, compareRhs}, loaded.sum, (u32)noShadow.sprite};
}

SpriteTimerTick sprite_timer_tick(S2008450 *sprite_addr) {
    return step_sprite_timer(sprite_addr, 0, 0).tick;
}

/* object_startTableAnimOnTimerExpiry_811D15C: r5 = sprite object. */
Next object_startTableAnimOnTimerExpiry_811D15C(void) {
    SpriteTimerStep step = step_sprite_timer(G(S2008450, R5), R2, R3);
    R2 = step.paletteTable;
    R3 = step.spriteBlock;
    RETURN_TO_CALLER();
}

/* ── object_tickTimerThenSetState0C_811D19C ── */
/* Tick the object's countdown timer. While it is still running, only the decremented value is stored.
 * When it runs out, the timer is left at 1 and the object moves on to its next state. */

enum { STATE_AFTER_COUNTDOWN = 0xC };

TimerTickResult_sub_811D19C tick_countdown_timer_sub_811D19C(Rec_tick_countdown_timer_obj_2 *obj, u32 caller_value) {
    u32 timer = obj->unk_0C;
    u32 remaining = timer - 1;
    obj->unk_0C = remaining;

    if (remaining != 0) {
        return (TimerTickResult_sub_811D19C){remaining, caller_value, timer, 1};
    }

    /* Timer expired: restart it at 1 and set the state bytes. */
    obj->unk_0C = 1;
    obj->unk_09 = STATE_AFTER_COUNTDOWN;
    obj->unk_0A = 1;
    return (TimerTickResult_sub_811D19C){1, STATE_AFTER_COUNTDOWN, STATE_AFTER_COUNTDOWN, 0};
}

Next object_tickTimerThenSetState0C_811D19C(void) {
    TimerTickResult_sub_811D19C res = tick_countdown_timer_sub_811D19C(G(Rec_tick_countdown_timer_obj_2, R5), R1);
    RETURN_TO_CALLER();
}

/* ── object_stateNoop_811D1B4 ── */
/* object_stateNoop_811D1B4: does nothing. The original pushes lr and pops it straight back into pc,
 * so control returns to the caller with every register and the stack unchanged.
 * The push/pop scratch write is not reproduced, as the conventions allow. */
void return_without_effect_sub_811D1B4(void) {
}

/* object_stateNoop_811D1B4(): no inputs, no outputs, no flags. */
Next object_stateNoop_811D1B4(void) {
    return_without_effect_sub_811D1B4();
    RETURN_TO_CALLER();
}

/* ── objectDispatch ── */
/* the handlers of off_811D1CC (typed functions, called directly) */
u32 set_timer_from_table(Rec_set_timer_from_table_obj *obj);
u32 tick_then_start_variant_animation(ObjectHeader *object, u32 r1);
CountdownExit countdown_finish_variant_anim(S2008450 *obj);
void return_to_saved_lr(void);
/* Dispatch table for object states: one Thumb handler address per state.
 * The state byte is used as a byte offset into the table, as in the original code. */

/* Selectors of off_811D1CC (a byte offset; the ROM words, in order: 0x0811d1dd, 0x0811d20d, 0x0811d249, 0x0811d2c1). */
enum {
    RUN_SUB_811D1DC = 0,
    RUN_SUB_811D20C = 4,
    RUN_OBJECT_COUNTDOWN_FINISH_VARIANT_ANIM = 8,
    RUN_SUB_811D2C0 = 12,
};

/* Read the object's state byte (object + 9), look up its handler and run it. */
void dispatch_object_state_objectDispatch(Rec_dispatch_object_state_objectDispatch_object *object,
                                          Rec_set_timer_from_table_obj *obj, ObjectHeader *object_2, S2008450 *obj_2) {
    u32 state = object->unk_09;
    switch (state) {
    case RUN_SUB_811D1DC:
        set_timer_from_table(obj);
        break;
    case RUN_SUB_811D20C:
        tick_then_start_variant_animation(object_2, state);
        break;
    case RUN_OBJECT_COUNTDOWN_FINISH_VARIANT_ANIM:
        countdown_finish_variant_anim(obj_2);
        break;
    case RUN_SUB_811D2C0:
        return_to_saved_lr();
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4804b500) */
        break;
    }
}

/* objectDispatch (0811D1B8): r5 = object. Runs the handler for the object's current state.
 * Returns to the caller through the saved LR. */
Next objectDispatch(void) {
    dispatch_object_state_objectDispatch(G(Rec_dispatch_object_state_objectDispatch_object, R5),
                                         G(Rec_set_timer_from_table_obj, R5), G(ObjectHeader, R5), G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_setHalfwordCByByte5AndSetState4_811D1DC ── */
enum {
    STATE_TIMER_SET = 4, /* dispatch state entered once the value is stored */
};

/* Look up the 4-byte table row selected by the object's selector byte, store its low halfword
 * in the object, and move the object to its next dispatch state.
 * Returns the byte offset of the row. */
u32 set_timer_from_table(Rec_set_timer_from_table_obj *obj) {
    u32 row_offset = obj->unk_05 << 2;
    u32 value = byte_811D1F4[row_offset / sizeof(*byte_811D1F4)];
    obj->unk_0C = value;
    obj->unk_09 = STATE_TIMER_SET;
    return row_offset;
}

/* V is never written, so only N, Z and C are set here. */
Next object_setHalfwordCByByte5AndSetState4_811D1DC(void) {
    set_timer_from_table(G(Rec_set_timer_from_table_obj, R5));
    cpu.c = 0;
    RETURN_TO_CALLER();
}

/* ── battleObject_waitThenSetAnim_811D20C ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

enum { TIMER_RELOAD_FRAMES = 10, NO_ANIMATION = 0xFF, FLAGS_WITH_SPRITE = 0x23, ACTION_AFTER_WAIT = 8 };

typedef struct {
    u32 value;           /* what tick_then_start_variant_animation returns */
    u32 paletteTableEnd; /* left by the animation load, else as passed in */
    u32 spriteBlock;     /* left by the shadow removal, else as passed in */
} VariantTimerResult;

/* Count down the object's timer. When it expires, reload it, start the animation chosen by the
 * object's variant (if it has one) and move to action 8. */
static VariantTimerResult tick_variant_timer(ObjectHeader *object, u32 value, u32 paletteTableEnd, u32 spriteBlock) {
    S2008450 *waiting = (S2008450 *)object;
    VariantTimerResult result = {value, paletteTableEnd, spriteBlock};

    /* the halfword at this member is the frame timer here */
    if (--waiting->ItemCount != 0) {
        return result;
    }

    waiting->ItemCount = TIMER_RELOAD_FRAMES;

    result.value = A_byte_811D240;
    u8 animation = variant_wait_anims[waiting->Param2];
    if (animation != NO_ANIMATION) {
        set_sprite_animation_sprite_setAnimation(object, animation);
        result.paletteTableEnd = load_sprite_animation_data_sprite_loadAnimationData(object).sum;
        result.spriteBlock = (uintptr_t)set_sprite_no_shadow(object).sprite;
        waiting->Flags = FLAGS_WITH_SPRITE;
        result.value = FLAGS_WITH_SPRITE;
    }

    waiting->CurAction = ACTION_AFTER_WAIT;
    return result;
}

u32 tick_then_start_variant_animation(ObjectHeader *object, u32 value) {
    return tick_variant_timer(object, value, 0, 0).value;
}

Next battleObject_waitThenSetAnim_811D20C(void) {
    VariantTimerResult res = tick_variant_timer(G(ObjectHeader, R5), R1, R2, R3);
    R2 = res.paletteTableEnd;
    R3 = res.spriteBlock;
    RETURN_TO_CALLER();
}

/* ── object_countdownFinishVariantAnim ── */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    COUNTDOWN_RUNNING_STEP = 1, /* frames taken off the timer per call */
    /* Value of CurAction once finished. The shared "wait timer" name belongs to battle objects,
     * and nothing here shows that this object waits. */
    FINISHED_CUR_ACTION = 0x0C,
    KIND_WITH_SOUNDS = 9,                                /* the only object kind that plays sounds */
    SILENT_VARIANT = 5,                                  /* variant of that kind that stays silent */
    NO_SOUND_object_countdownFinishVariantAnim = 0xFFFF, /* table entry: no second sound */
    SECOND_SOUND_PARAM_object_countdownFinishVariantAnim =
        0xFF00, /* sound parameter in place once the second table entry is checked */
};

/* object_countdownFinishVariantAnim: 0811D248-0811D2C0 THUMB, bn6f asm32.s:33158. Counts down the
 * object's timer. When it reaches zero the object switches to its finished state, picks an animation
 * from a per-variant table, and plays up to two sound effects from per-variant tables (the second one
 * unless it is the "no sound" entry).
 * sound_param and sprite_addr are left as passed in while the countdown is still running. */
static CountdownExit finish_variant_countdown(S2008450 *obj, u32 *sound_param, u32 *sprite_addr) {
    u32 old_timer = obj->ItemCount;
    u32 timer = old_timer - COUNTDOWN_RUNNING_STEP;
    obj->ItemCount = timer;
    if (timer != 0) {
        return (CountdownExit){timer, old_timer, COUNTDOWN_RUNNING_STEP};
    }

    /* Countdown finished: enter the finished state and set the animation. */
    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    u32 variant = obj->Param2;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, byte_811D2B8[variant]);

    AnimLoadResult anim = load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    SpriteNoShadowResult shadowless = set_sprite_no_shadow((ObjectHeader *)obj);
    *sound_param = anim.sum;
    *sprite_addr = (uintptr_t)shadowless.sprite;
    obj->CurAction = FINISHED_CUR_ACTION;

    u32 kind = obj->Param1;
    if (kind != KIND_WITH_SOUNDS) {
        return (CountdownExit){kind, kind, KIND_WITH_SOUNDS};
    }
    variant = obj->Param2;
    if (variant == SILENT_VARIANT) {
        return (CountdownExit){variant, variant, SILENT_VARIANT};
    }

    u32 first_sound = byte_811D2A4[variant];
    play_sound_effect(first_sound, *sound_param);

    /* Second sound plays unless its table entry says there is none. */
    u32 second_sound = byte_811D2AE[variant];
    *sound_param = SECOND_SOUND_PARAM_object_countdownFinishVariantAnim;
    if (second_sound != NO_SOUND_object_countdownFinishVariantAnim) {
        play_sound_effect(second_sound, *sound_param);
    }

    return (CountdownExit){second_sound, second_sound, NO_SOUND_object_countdownFinishVariantAnim};
}

CountdownExit countdown_finish_variant_anim(S2008450 *obj) {
    u32 sound_param = 0;
    u32 sprite_addr = 0;
    return finish_variant_countdown(obj, &sound_param, &sprite_addr);
}

Next object_countdownFinishVariantAnim(void) {
    u32 sound_param = R2;
    u32 sprite_addr = R3;
    finish_variant_countdown(G(S2008450, R5), &sound_param, &sprite_addr);
    R2 = sound_param;
    R3 = sprite_addr;
    RETURN_TO_CALLER();
}

/* ── object_noOpHandler_811D2C0 ── */
/* object_noOpHandler_811D2C0: push {lr} / pop {pc}. Saves LR and returns straight to it, so there is no
 * work to do beyond returning to the caller. The saved-register push and pop are not
 * reproduced. */
void return_to_saved_lr(void) {
}

/* object_noOpHandler_811D2C0(lr = return address): returns to the caller with no other effect. */
Next object_noOpHandler_811D2C0(void) {
    return_to_saved_lr();
    RETURN_TO_CALLER();
}

/* ── object_emptyStateHandler_811D2C4 ── */
/* object_emptyStateHandler_811D2C4: an empty leaf routine. The original pushes LR and pops it straight
 * into PC, which is a plain return to the caller. It changes no registers, flags,
 * or game state. */
void empty_leaf_routine(void) {
    /* Nothing to do: the return itself is made by the adapter. */
}

Next object_emptyStateHandler_811D2C4(void) {
    empty_leaf_routine();
    RETURN_TO_CALLER();
}

/* ── object_waitTimerGotoState23 ── */
/* object_waitTimerGotoState23: 0811D2C8-0811D2E0 THUMB, bn6f asm32.s:33231
 * Counts down the object's wait timer. When the timer is already zero, the object
 * switches to state 0x23. Then the object's sprite is updated, and the sprite update's
 * results are what the caller sees. */

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

enum {
    STATE_WAIT_TIMER_DONE = 0x23 /* state entered once the wait timer has run out */
};

SpriteUpdateResult object_countWaitTimer(S2008450 *object) {
    if (object->ItemCount == 0) {
        /* the object's first byte takes the new state */
        object->Flags = STATE_WAIT_TIMER_DONE;
    } else {
        object->ItemCount--;
    }

    return sprite_update_frame((ObjectHeader *)object);
}

Next object_waitTimerGotoState23(void) {
    SpriteUpdateResult sprite = object_countWaitTimer(G(S2008450, R5));
    R2 = sprite.palette_record;
    R3 = sprite.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleAndMakeUnscalable_811D2E0 ── */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);

/* Zero the sprite's scale counter and rebuild the sprite as unscalable.
 * Returns offset_or_mask, from clear_counter_and_unscale(). */
u32 clear_scale_counter_and_unscalable(ObjectHeader *sprite_addr) {
    return clear_counter_and_unscale(sprite_addr, 0).offset_or_mask;
}

/* sprite_clearScaleAndMakeUnscalable_811D2E0(r5 = sprite, lr = return address) */
Next sprite_clearScaleAndMakeUnscalable_811D2E0(void) {
    u32 return_addr = LR; /* keep the caller's return address across the call */
    R3 = clear_scale_counter_and_unscalable(G(ObjectHeader, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sprite_unscaleActiveEntry ── */
/*
 * sprite_unscaleActiveEntry: For a slot index in the 0x58-byte struct array at 2008450, clears the slot's
 * sprite scale state (making it unscalable) if the slot is active.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811D2E8-0811D2F8
 * THUMB, bn6f asm32.s:33261). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_unscaleActiveEntry_typed) */
static Next L_sprite_unscaleActiveEntry(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811D2E8: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 0811D2EA: bl getStructFrom2008450 */
    {
        SYNC_SNAP(R5) LR = (u32)0x811D2EE | 1u;
        CALL_LEAF(getStructFrom2008450, 0x811D2EE);
        SYNC_CHECK(0x811D2EE, R5);
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x811D2EE);
    }
    /* 0811D2EE: beq locret_811D2F6 */
    if (COND_EQ) {
        goto L_0811D2F6;
    }
    /* 0811D2F0: mov r5, r1 */
    r5 = r1;
    /* 0811D2F2: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    {
        R5 = r5;
        LR = (u32)0x811D2F6 | 1u;
        CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811D2F6);
        lr = LR;
        RET_ASSERT(0x811D2F6);
    }
L_0811D2F6:;
    /* 0811D2F6: pop {r5,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sprite_unscaleActiveEntry_typed(u32 index) {
    R0 = index;
    u32 return_address = LR;
    run(L_sprite_unscaleActiveEntry);
    LR = return_address;
}

/*
 * sprite_unscaleActiveEntry(r0 = index) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next sprite_unscaleActiveEntry(void) {
    sprite_unscaleActiveEntry_typed(R0);
    return DONE;
}

/* ── sprite_initSidedVariantSprite_811D2F8 ── */
/* Bit 31 of a sprite-source table entry marks an LZ77-compressed blob. */
#define SPRITE_SOURCE_LZ77_FLAG 0x80000000u

enum {
    LZ77_HEADER_BYTES = 4,                                         /* skipped at the start of the unpacked data */
    GUI_SPRITE_BYTE3_sprite_initSidedVariantSprite_811D2F8 = 0x80, /* byte +3 of the GUI sprite */
    SIDED_SPRITE_PALETTE = 0,
    SIDED_SPRITE_PRIORITY = 2,    /* OAM priority */
    SUB_RECORD_FIELD_A_VALUE = 3, /* field +0xA of the sprite's sub-record */
    SIDED_SPRITE_FLIP_MASK = 0x30 /* the sprite's flip bits */
};

void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
NudgeResult nudge_position_for_state(u32 position);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

/* Sets up one battle sprite. The kind (Param2) selects the source and GUI-id
 * entries, and the variant (Param3) selects the buffer, slot, palette and
 * position entries. Returns what the final flip call produced. */
SpriteFlipResult init_battle_sprite_sprite_initSidedVariantSprite_811D2F8(S2008450 *sprite, u32 sprite_addr) {
    ObjectHeader *header = (ObjectHeader *)sprite;

    sprite->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);

    u8 kind = sprite->Param2;
    u8 variant = sprite->Param3;
    u32 kind_off = kind << 2;       /* byte offset into the word tables, by kind */
    u32 variant_off = variant << 2; /* byte offset into the word tables, by variant */

    /* Decompress LZ77 sprite graphics if the source entry is flagged; the GUI
     * sprite then gets the data just past the header. Otherwise pass the
     * source table address. */
    u32 source = off_811D3C8[kind];
    u32 gui_source;
    if (source & SPRITE_SOURCE_LZ77_FLAG) {
        u32 dest = off_811D3BC[variant_off / sizeof(*off_811D3BC)];
        bios_lz77_unpack((const void *)(uintptr_t)(source & ~SPRITE_SOURCE_LZ77_FLAG), dest);
        gui_source = dest + LZ77_HEADER_BYTES;
    } else {
        gui_source = A_off_811D3C8;
    }

    init_gui_sprite_initGuiSprite_8002770(byte_811D39C[kind_off / sizeof(*byte_811D39C)], gui_source, sprite_addr,
                                          GUI_SPRITE_BYTE3_sprite_initSidedVariantSprite_811D2F8);
    set_sprite_animation_sprite_setAnimation(header, byte_811D404[variant]);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(SIDED_SPRITE_PALETTE, header);
    set_sprite_priority_sprite_setPriority_8002E14(SIDED_SPRITE_PRIORITY, header);
    slot_store_halfword_and_clear_field(byte_811D390[variant_off / sizeof(*byte_811D390)], sprite);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(byte_811D40B[variant], header, sprite_addr);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, SUB_RECORD_FIELD_A_VALUE);

    /* Position: x comes from the table, y is computed from the table's second halfword. */
    u32 pos_x = byte_811D3FC[variant_off / sizeof(*byte_811D3FC)];
    u32 pos_y = nudge_position_for_state(byte_811D3FC[variant_off / sizeof(*byte_811D3FC) + 1]).position;
    sprite->Radius = pos_x;          /* holds the x position here */
    sprite->RadiusStepAccel = pos_y; /* holds the y position here */
    set_sprite_coordinates(pos_x, pos_y, (BattleObject *)sprite);

    sprite->PosY = off_811D3F4[variant_off / sizeof(*off_811D3F4)];
    sprite->TargetPos = 0;

    /* Flip the sprite horizontally for the non-zero variant. */
    return set_sprite_flip_sprite_setFlip(variant != 0, sprite_addr);
}

Next sprite_initSidedVariantSprite_811D2F8(void) {
    /* The original pops r4-r7 back to their entry values on return. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    SpriteFlipResult flip = init_battle_sprite_sprite_initSidedVariantSprite_811D2F8(G(S2008450, R5), R5);
    R4 = entry_r4, R5 = entry_r5, R6 = entry_r6, R7 = entry_r7;
    R0 = SIDED_SPRITE_FLIP_MASK;
    R1 = flip.frame;
    R2 = flip.flip;
    R3 = flip.sprite;
    RETURN_TO_CALLER();
}

/* ── sprite_initGuiSprite8E_811D410 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
NudgeResult nudge_position_for_state(u32 position);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

enum {
    GUI_SPRITE_ID_sprite_initGuiSprite8E_811D410 = 0x8E,
    GUI_SPRITE_BYTE3_sprite_initGuiSprite8E_811D410 = 0x80, /* value initGuiSprite stores in the sprite's byte +3 */
    GUI_SPRITE_PRIORITY_sprite_initGuiSprite8E_811D410 = 2,
    GUI_SPRITE_SLOT_VALUE = 0x180, /* halfword stored in the sprite's slot-list entry */
    GUI_SPRITE_PALETTE_BANK_sprite_initGuiSprite8E_811D410 = 3,
    GUI_SPRITE_FIELD_A = 5, /* byte +0xA of the sprite's sub-record */
    GUI_SPRITE_X_sprite_initGuiSprite8E_811D410 = 0x78,
    GUI_SPRITE_Y_sprite_initGuiSprite8E_811D410 = 0x70, /* before the per-state vertical offset */
    GUI_SPRITE_SCALE = 0x15
};

/* Set up the object as GUI sprite 0x8E: animation 0, no shadow, palette 0, then its
 * priority, slot entry, palette bank, screen position and scale. */
GuiSpriteInitResult_sprite_initGuiSprite8E_811D410 init_sprite_object(S2008450 *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    object->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;
    /* the object's flag bits double as the fallback sprite argument */
    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_ID_sprite_initGuiSprite8E_811D410,
                                          OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20,
                                          (uintptr_t)object, GUI_SPRITE_BYTE3_sprite_initGuiSprite8E_811D410);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(0, header);
    set_sprite_priority_sprite_setPriority_8002E14(GUI_SPRITE_PRIORITY_sprite_initGuiSprite8E_811D410, header);
    slot_store_halfword_and_clear_field(GUI_SPRITE_SLOT_VALUE, object);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(
        GUI_SPRITE_PALETTE_BANK_sprite_initGuiSprite8E_811D410, header, (uintptr_t)header);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, GUI_SPRITE_FIELD_A);

    NudgeResult nudged = nudge_position_for_state(GUI_SPRITE_Y_sprite_initGuiSprite8E_811D410);
    SpriteBlock placed =
        set_sprite_coordinates(GUI_SPRITE_X_sprite_initGuiSprite8E_811D410, nudged.position, (BattleObject *)object);

    object->Scale = GUI_SPRITE_SCALE;
    return (GuiSpriteInitResult_sprite_initGuiSprite8E_811D410){GUI_SPRITE_SCALE, nudged, placed.block};
}

Next sprite_initGuiSprite8E_811D410(void) {
    GuiSpriteInitResult_sprite_initGuiSprite8E_811D410 result = init_sprite_object(G(S2008450, R5));
    R0 = result.scale;
    R1 = result.nudge.position;
    R2 = result.nudge.table_or_offset;
    R3 = result.spriteBlock;
    RETURN_TO_CALLER();
}

/* ── initSpriteVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_initSpriteVariant(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_initSpriteVariant(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_initSpriteVariant(u32 value, ObjectHeader *slot) {
    slot_store_halfword_and_clear_field((u16)value, ((S2008450 *)slot));
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
NudgeResult nudge_position_for_state(u32 position);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);

enum {
    KIND_FIRST_VARIANT = 1, /* Param1 value that selects the first of each pair of settings */
    SPRITE_OAM_PRIORITY_initSpriteVariant = 2,
    FIRST_VARIANT_SLOT_VALUE = 0x100,
    OTHER_VARIANT_SLOT_VALUE = 0x200,
    FIRST_VARIANT_PALETTE_BANK = 2,
    OTHER_VARIANT_PALETTE_BANK = 6,
    SPRITE_SUB_RECORD_FIELD_A = 4,
    SPRITE_X = 0x78,
    SPRITE_BASE_Y_initSpriteVariant = 0x80,
    FIRST_VARIANT_ANIMATION = 0x10,
    OTHER_VARIANT_ANIMATION = 0x11,
    COLOR_SHADER_WHITE = 0x7FFF
};

/* Set up the GUI sprite object for the variant stored in the object: load its graphics,
 * animation and palette from the per-variant tables (row Param2), apply the settings that
 * depend on the kind (Param1), place it and tint it with the white colour shader. */
SpriteVariantResult init_sprite_variant_initSpriteVariant(S2008450 *spr, u32 spr_addr) {
    ObjectHeader *header = (ObjectHeader *)spr;
    SpriteVariantResult result;

    spr->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    call_initGuiSprite_8002770_initSpriteVariant(byte_811D4E8[spr->Param2], A_byte_811D4E8, spr_addr);
    call_sprite_setAnimation_initSpriteVariant(byte_811D51C[spr->Param2], header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(byte_811D526[spr->Param2], header);
    set_sprite_priority_sprite_setPriority_8002E14(SPRITE_OAM_PRIORITY_initSpriteVariant, header);

    call_slotList_storeHalfwordAndClearField_800306C_initSpriteVariant(
        spr->Param1 == KIND_FIRST_VARIANT ? FIRST_VARIANT_SLOT_VALUE : OTHER_VARIANT_SLOT_VALUE, header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(
        spr->Param1 == KIND_FIRST_VARIANT ? FIRST_VARIANT_PALETTE_BANK : OTHER_VARIANT_PALETTE_BANK, header, spr_addr);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, SPRITE_SUB_RECORD_FIELD_A);

    /* The Y coordinate is adjusted for the current state before the sprite is placed. */
    NudgeResult nudge = nudge_position_for_state(SPRITE_BASE_Y_initSpriteVariant);
    set_sprite_coordinates(SPRITE_X, nudge.position, (BattleObject *)spr);

    result.kind = spr->Param1;
    spr->Animation = result.kind == KIND_FIRST_VARIANT ? FIRST_VARIANT_ANIMATION : OTHER_VARIANT_ANIMATION;

    result.color_shader = COLOR_SHADER_WHITE;
    result.sprite_offset = set_color_shader(result.color_shader, header);
    result.nudge_scratch = nudge.table_or_offset;
    result.object_addr = spr_addr;
    return result;
}

/* initSpriteVariant(r5 = object). r0 is the colour shader, r1 the kind byte, r2 the
 * position adjustment's scratch value, r3 and the flags come from the shader store.
 * r5 is put back because a callee can leave it changed. */
Next initSpriteVariant(void) {
    SpriteVariantResult result = init_sprite_variant_initSpriteVariant(G(S2008450, R5), R5);
    R5 = result.object_addr;
    R0 = result.color_shader;
    R1 = result.kind;
    R2 = result.nudge_scratch;
    R3 = R5 + result.sprite_offset;
    RETURN_TO_CALLER();
}

/* ── object_initIndexedVariantSprite_811D530 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_object_initIndexedVariantSprite_811D530(u32 spriteId, u32 fallbackSprite,
                                                                                      u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initIndexedVariantSprite_811D530(u32 animationIndex,
                                                                                    ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initIndexedVariantSprite_811D530(
    u32 value, S2008450 *slot) {
    slot_store_halfword_and_clear_field((u16)value, slot);
}

PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* object_initIndexedVariantSprite_811D530: 0811D530-0811D5F8 THUMB, bn6f asm32.s:33504.
 * Marks the object live, then sets up its sprite from the tables indexed by the
 * object's variant byte. The variant byte is re-read before each use, as the
 * original does, because the callees may change it. */

enum {
    SPRITE_OAM_PRIORITY = 3,
    COORDINATE_ENTRY_BYTES = 4 /* one (x, y) pair of halfwords in the position table */
};

/* Current variant of the object. */
static u32 variant_index(S2008450 *obj) {
    return obj->Param2;
}

/* Set up the sprite for the object's variant. */
VariantSpriteResult_object_initIndexedVariantSprite_811D530 init_indexed_variant_sprite(S2008450 *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    VariantSpriteResult_object_initIndexedVariantSprite_811D530 result;
    u32 variant;

    result.object_addr = (uintptr_t)obj;
    obj->Flags = OBJECT_FLAG_ACTIVE;

    variant = variant_index(obj);
    call_initGuiSprite_8002770_object_initIndexedVariantSprite_811D530(byte_811D5B0[variant], A_byte_811D5B0,
                                                                       (uintptr_t)obj);

    call_sprite_setAnimation_object_initIndexedVariantSprite_811D530(0, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    set_sprite_palette(byte_811D5F2[variant_index(obj)], header);
    set_sprite_priority_sprite_setPriority_8002E14(SPRITE_OAM_PRIORITY, (ObjectHeader *)obj);

    call_slotList_storeHalfwordAndClearField_800306C_object_initIndexedVariantSprite_811D530(
        byte_811D598[variant_index(obj)], obj);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(byte_811D5E8[variant_index(obj)], header,
                                                                     (uintptr_t)obj);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, byte_811D5ED[variant_index(obj)]);

    /* Position: the table holds an (x, y) pair of halfwords per variant. */
    variant = variant_index(obj);
    result.x = byte_811D5D4[variant].unk_00;
    result.y = byte_811D5D4[variant].unk_02;
    result.coordinate_offset = variant * COORDINATE_ENTRY_BYTES;
    result.sprite_block = set_sprite_coordinates(result.x, result.y, (BattleObject *)obj);

    return result;
}

/* Thin adapter. The object's address is kept for the caller. */
Next object_initIndexedVariantSprite_811D530(void) {
    VariantSpriteResult_object_initIndexedVariantSprite_811D530 result = init_indexed_variant_sprite(G(S2008450, R5));
    R0 = result.x;
    R1 = result.y;
    R2 = result.coordinate_offset;
    R3 = result.sprite_block.block;
    R5 = result.object_addr;
    RETURN_TO_CALLER();
}

/* ── object_spawnCenteredSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline u32 call_initGuiSprite_8002770_object_spawnCenteredSprite(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_spawnCenteredSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
NudgeResult nudge_position_for_state(u32 position);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

enum {
    CENTERED_GUI_SPRITE_ID = 0x8F,  /* GUI sprite set up by this function */
    SPRITE_ARCHIVE_DATA_OFFSET = 4, /* sprite data follows the unpacked buffer's header */
    FIRST_ANIMATION = 0,
    CENTERED_SPRITE_X = 0x80,
    CENTERED_SPRITE_Y = 0x80 /* before the state-dependent nudge */
};

typedef struct {
    u32 nudgeTableOrOffset; /* offset the nudge added, or its table */
    u32 spriteBlock;        /* address of the sprite sub-entry that was positioned */
} CenteredSpriteResult;

/* Decompresses the sprite graphics into unk_201AA00, initialises the GUI sprite,
 * plays its first animation without a shadow and places it on screen. */
static CenteredSpriteResult place_centered_sprite(BattleObject *obj) {
    const u32 spriteBuffer = A_unk_201AA00;
    CenteredSpriteResult result;

    /* Decompress the sprite graphics into the buffer. */
    bios_lz77_unpack((const void *)(uintptr_t)A_comp_82FCA14, spriteBuffer);

    /* Set up the GUI sprite. */
    call_initGuiSprite_8002770_object_spawnCenteredSprite(CENTERED_GUI_SPRITE_ID,
                                                          spriteBuffer + SPRITE_ARCHIVE_DATA_OFFSET, (uintptr_t)obj);

    /* Select the first animation and load its frame data. */
    call_sprite_setAnimation_object_spawnCenteredSprite(FIRST_ANIMATION, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);

    /* No shadow for this sprite. */
    set_sprite_no_shadow((ObjectHeader *)obj);

    /* Place the sprite, with its height adjusted for the current state. */
    NudgeResult nudged = nudge_position_for_state(CENTERED_SPRITE_Y);
    SpriteBlock block = set_sprite_coordinates(CENTERED_SPRITE_X, nudged.position, obj);

    result.nudgeTableOrOffset = nudged.table_or_offset;
    result.spriteBlock = block.block;
    return result;
}

void spawn_centered_sprite(BattleObject *obj) {
    place_centered_sprite(obj);
}

Next object_spawnCenteredSprite(void) {
    CenteredSpriteResult result = place_centered_sprite(G(BattleObject, R5));
    R2 = result.nudgeTableOrOffset;
    R3 = result.spriteBlock;
    RETURN_TO_CALLER();
}

/* ── object_updatePosition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u32 flagByte;
    BattleObject *address;
    u32 offset;
    bool z;
} call_getStructFrom2008450_result_object_updatePosition;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_object_updatePosition call_getStructFrom2008450_object_updatePosition(
    u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_object_updatePosition){result.flagByte, result.address, result.offset,
                                                                    result.flagByte == 0};
}

u32 object_move_by_velocity(MovingObject *obj);
/* generated wrapper: object_moveByVelocity calls its typed function object_move_by_velocity directly (C values, no guest registers) */
static inline u32 call_object_moveByVelocity(u32 obj) {
    return object_move_by_velocity(G(MovingObject, obj));
}

SyncedSpritePosition place_sprite_at_object(S2008450 *object);

/* Move one object of the struct array by its velocity and resync its sprite.
 * Nothing is changed if the entry is not in use; its flag byte, address and array
 * offset are then handed back. For an entry in use, only the result of the move is
 * stored (in offset_or_move); the other two words stay as the sprite sync leaves them. */
void update_object_by_index(u32 index, u32 *status, u32 *entry, u32 *offset_or_move) {
    call_getStructFrom2008450_result_object_updatePosition found =
        call_getStructFrom2008450_object_updatePosition(index);

    if (found.z) { /* entry not in use */
        *status = found.flagByte;
        *entry = (uintptr_t)found.address;
        *offset_or_move = found.offset;
        return;
    }

    u32 object = (uintptr_t)found.address;
    u32 move_result = call_object_moveByVelocity(object);
    SyncedSpritePosition sprite_position = place_sprite_at_object((S2008450 *)found.address);
    *entry = sprite_position.y;
    *status = sprite_position.x;
    *offset_or_move = move_result;
}

/* object_updatePosition(r2 = object index) -> r0 r1 r2 (r3 as the sprite sync leaves it); r5 is preserved */
Next object_updatePosition(void) {
    u32 caller_value = R5;
    update_object_by_index(R2, &R0, &R1, &R2);
    R5 = caller_value;
    RETURN_TO_CALLER();
}

/* ── object_setSignedHalfword14ByIndex_811D66C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u32 flagByte;
    Rec_getStructFrom2008450_result_sub_811D66C_address *address;
    bool z;
} call_getStructFrom2008450_result_sub_811D66C;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811D66C call_getStructFrom2008450_sub_811D66C(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811D66C){
        result.flagByte, G(Rec_getStructFrom2008450_result_sub_811D66C_address, result.address), result.flagByte == 0};
}

/* The original multiplies the value by 0x32 << 1 (= 100), then divides by that same 100 (BIOS Div). */
#define SCALE_FACTOR 100

/* Looks up entry `index` of the struct array. If it is in use, stores the scaled value into it
 * (negated when the index is nonzero) and returns the stored value, the division remainder
 * (-1 when negated) and the magnitude of the quotient.
 * If it is not in use, stores nothing and returns the flag byte and the entry address. */
ScaleStoreResult scale_and_store_value(s32 value, u32 index) {
    call_getStructFrom2008450_result_sub_811D66C entry = call_getStructFrom2008450_sub_811D66C(index);

    if (entry.z) {
        return (ScaleStoreResult){entry.flagByte, (uintptr_t)entry.address};
    }

    /* Division by the same factor gives back the value, unless the 32-bit product wrapped. */
    s32 scaled = (u32)value * SCALE_FACTOR;
    s32 quotient = scaled / SCALE_FACTOR;
    s32 remainder = scaled % SCALE_FACTOR;

    /* A nonzero index flips the sign of the stored value. */
    bool negate = (index != 0);
    u32 stored = negate ? (0u - quotient) : quotient;

    entry.address->unk_14 = stored;

    return (ScaleStoreResult){stored, negate ? -1 : remainder};
}

/* object_setSignedHalfword14ByIndex_811D66C(r0 = value, r1 = key) -> r0, r1 */
Next object_setSignedHalfword14ByIndex_811D66C(void) {
    ScaleStoreResult res = scale_and_store_value((s32)R0, R1);
    R0 = res.r0;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── e_setEntryField14Signed ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    u32 flagByte;
    Rec_getStructFrom2008450_result_sub_811D66C_address *address;
    bool z;
} call_getStructFrom2008450_result_e_setEntryField14Signed;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_e_setEntryField14Signed
call_getStructFrom2008450_e_setEntryField14Signed(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_e_setEntryField14Signed){
        result.flagByte, G(Rec_getStructFrom2008450_result_sub_811D66C_address, result.address), result.flagByte == 0};
}

enum { ENTRY_OFFSET_SCALE = 100 };

/* Store a signed offset in an active entry, reversing its sign for nonzero indices. */
SetEntryField14Result set_entry_field14_signed(u32 offset, u32 index, u32 previousMagnitude) {
    call_getStructFrom2008450_result_e_setEntryField14Signed lookup =
        call_getStructFrom2008450_e_setEntryField14Signed(index);

    /* Free entries leave the previous magnitude unchanged. */
    if (lookup.z) {
        return (SetEntryField14Result){lookup.flagByte, (uintptr_t)lookup.address, previousMagnitude};
    }

    /* Preserve the 32-bit wrapping multiply before signed division. */
    s32 numerator = offset * ENTRY_OFFSET_SCALE;
    s32 quotient = numerator / ENTRY_OFFSET_SCALE;
    s32 remainder = numerator % ENTRY_OFFSET_SCALE;
    u32 magnitude = quotient < 0 ? -quotient : quotient;

    if (index != 0) {
        quotient = -quotient;
        remainder = -1;
    }

    lookup.address->unk_14 = quotient;

    return (SetEntryField14Result){quotient, remainder, magnitude};
}

Next e_setEntryField14Signed(void) {
    SetEntryField14Result r = set_entry_field14_signed(R0, R1, R3);
    R0 = r.r0;
    R1 = r.r1;
    RETURN_TO_CALLER();
}

/* ── object_moveByVelocity ── */

enum {
    VEL_Y_FIELD_OFFSET = 0x16 /* offset of VelY, which the original hands back to its caller */
};

/* Move the object by its velocity: each signed velocity, shifted left by 8, is
 * added to the position on its axis. Returns the offset of the Y velocity. */
u32 object_move_by_velocity(MovingObject *obj) {

    MovingObject *object = obj;

    object->PosX += object->VelX << 8;
    object->PosY += object->VelY << 8;
    return VEL_Y_FIELD_OFFSET;
}

/* object_moveByVelocity: 0811D6CC-0811D6E8 THUMB
 * inputs: r5 (object), lr; outputs: r2 */
Next object_moveByVelocity(void) {
    R2 = object_move_by_velocity(G(MovingObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_syncSpritePosition ── */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Move the object's sprite to the object's stored position and return that position.
 * The header names the two halfwords Radius and RadiusStepAccel; here they are x and y. */
SyncedSpritePosition place_sprite_at_object(S2008450 *object) {
    SyncedSpritePosition position;

    position.x = object->Radius;
    position.y = object->RadiusStepAccel;
    set_sprite_coordinates(position.x, position.y, (BattleObject *)object);
    return position;
}

/* Copy an object's x/y position into its sprite's coordinates. */
void sync_sprite_position(S2008450 *object) {
    place_sprite_at_object(object);
}

/* object_syncSpritePosition: r5 = object -> r0 = x, r1 = y */
Next object_syncSpritePosition(void) {
    SyncedSpritePosition position = place_sprite_at_object(G(S2008450, R5));
    R0 = position.x;
    R1 = position.y;
    RETURN_TO_CALLER();
}

/* ── sprite_initGuiVariantFromTables_811D6F4 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_sub_811D6F4(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_811D6F4(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_811D6F4(u32 value, S2008450 *slot) {
    slot_store_halfword_and_clear_field((u16)value, slot);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
NudgeResult nudge_position_for_state(u32 position);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
u32 set_color_shader(u32 color_shader, ObjectHeader *header);

enum {
    GUI_SPRITE_PALETTE_BANK_sprite_initGuiVariantFromTables_811D6F4 = 4,
    GUI_SPRITE_SLOT_VALUE_sprite_initGuiVariantFromTables_811D6F4 = 0x1A0, /* halfword stored in the sprite's slot */
    GUI_SPRITE_PRIORITY_sprite_initGuiVariantFromTables_811D6F4 = 2,       /* OAM priority */
    GUI_SPRITE_BASE_X = 0x78, /* screen position before the per-kind offset */
    GUI_SPRITE_BASE_Y = 0x80,
    GUI_SPRITE_DEPTH = 0x10, /* draw depth, stored at +0xC */
    GUI_SPRITE_COLOR_SHADER = 0x7FFF
};

/* What the setup leaves behind for its caller. */

/* Set up the GUI sprite for the variant (Param2) of the object. A variant with
 * sprite id 0 is only marked as disabled. */
GuiSpriteRegisters set_up_gui_sprite(S2008450 *obj, u32 obj_addr, u32 sprite_block, bool carry, bool overflow) {
    obj->Flags = OBJECT_FLAG_ACTIVE;

    u32 sprite_id = byte_811D7B0[obj->Param2];
    if (sprite_id == 0) {
        obj->Param4 = 1;
        return (GuiSpriteRegisters){
            .early_exit = true,
            .last_value = 1,
            .y_or_flags = OBJECT_FLAG_ACTIVE,
            .table_or_offset = A_byte_811D7B0,
            .sprite_block = sprite_block,
            .nz_value = 1,
            .carry = carry,
            .overflow = overflow,
        };
    }

    call_initGuiSprite_8002770_sub_811D6F4(sprite_id, 1, obj_addr);
    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    ObjectHeader *header = (ObjectHeader *)obj;
    call_sprite_setAnimation_sub_811D6F4(0, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(
        GUI_SPRITE_PALETTE_BANK_sprite_initGuiVariantFromTables_811D6F4, header, obj_addr);
    set_sprite_palette(byte_811D7C4[obj->Param2], header);
    call_slotList_storeHalfwordAndClearField_800306C_sub_811D6F4(
        GUI_SPRITE_SLOT_VALUE_sprite_initGuiVariantFromTables_811D6F4, obj);
    set_sprite_priority_sprite_setPriority_8002E14(GUI_SPRITE_PRIORITY_sprite_initGuiVariantFromTables_811D6F4, header);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, byte_811D7BA[obj->Param2]);

    /* Screen position for this kind, from a table of signed halfword pairs. */
    u32 offset = obj->Param2 << 2;
    s32 x = byte_811D788[offset / sizeof(*byte_811D788)] + GUI_SPRITE_BASE_X;
    s32 y = byte_811D788[offset / sizeof(*byte_811D788) + 1] + GUI_SPRITE_BASE_Y;
    NudgeResult nudge = nudge_position_for_state(y);
    set_sprite_coordinates(x, nudge.position, (BattleObject *)obj);

    obj->Animation = GUI_SPRITE_DEPTH;

    u32 shader_offset = set_color_shader(GUI_SPRITE_COLOR_SHADER, header);

    /* The flags are those of adding the block offset to the object's address. */
    u32 block = shader_offset + obj_addr;
    return (GuiSpriteRegisters){
        .early_exit = false,
        .last_value = GUI_SPRITE_COLOR_SHADER,
        .y_or_flags = nudge.position,
        .table_or_offset = nudge.table_or_offset,
        .sprite_block = block,
        .nz_value = block,
        .carry = block < shader_offset,
        .overflow = ((~(shader_offset ^ obj_addr) & (shader_offset ^ block)) >> 31) != 0,
    };
}

/* Set up the GUI sprite for the object. Returns whether it exited early and
 * the value the N and Z flags reflect. */
GuiSpriteSetup init_gui_sprite_sub_811D6F4(S2008450 *obj) {
    GuiSpriteRegisters result = set_up_gui_sprite(obj, (uintptr_t)obj, 0, false, false);
    return (GuiSpriteSetup){result.early_exit, result.nz_value};
}

Next sprite_initGuiVariantFromTables_811D6F4(void) {
    GuiSpriteRegisters result = set_up_gui_sprite(G(S2008450, R5), R5, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.last_value;
    R1 = result.y_or_flags;
    R2 = result.table_or_offset;
    R3 = result.sprite_block;
    SET_FLAGS_NZ(result.nz_value);
    cpu.c = result.carry, cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── object_setupVariantSprite ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
NudgeResult nudge_position_for_state(u32 position);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

/* object_setupVariantSprite: 0811D7D0-0811D894 (THUMB) Builds a battle object's sprite for its
 * variant. A variant with no sprite (table entry 0) only marks the object as disabled. */

enum {
    FALLBACK_SPRITE = 1,                                   /* second argument of the GUI sprite setup */
    GUI_SPRITE_BYTE3_object_setupVariantSprite = 0x80,     /* sprite byte +3 set by the GUI sprite setup */
    VARIANT_PALETTE_BANK = 5,                              /* palette bank of the sprite's sub-entry */
    VARIANT_SPRITE_SLOT_HALFWORD = 0x1E0,                  /* halfword stored in the sprite's slot */
    VARIANT_SPRITE_PRIORITY_object_setupVariantSprite = 2, /* OAM priority */
    VARIANT_FLIP_MASK = 0x30                               /* sprite flip bits, reported after setting the flip */
};

VariantSpriteResult setup_variant_sprite(S2008450 *obj, u32 spriteAddress) {
    u32 variant;
    u32 spriteId;
    u32 pos;
    u32 x;
    u32 y;
    u32 coord;
    SpriteFlipResult flip;

    obj->Flags = OBJECT_FLAG_ACTIVE;
    variant = obj->Param2;
    spriteId = byte_811D884[variant];

    /* No sprite for this variant: mark disabled. */
    if (spriteId == 0) {
        obj->Param4 = 1;
        return (VariantSpriteResult){1, 1, A_byte_811D884, spriteAddress};
    }

    /* Create the sprite. */
    init_gui_sprite_initGuiSprite_8002770(spriteId, FALLBACK_SPRITE, (uintptr_t)obj,
                                          GUI_SPRITE_BYTE3_object_setupVariantSprite);
    obj->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(VARIANT_PALETTE_BANK, (ObjectHeader *)obj,
                                                                     (uintptr_t)obj);
    set_sprite_palette(byte_811D88E[obj->Param2], (ObjectHeader *)obj);
    slot_store_halfword_and_clear_field(VARIANT_SPRITE_SLOT_HALFWORD, obj);
    set_sprite_priority_sprite_setPriority_8002E14(VARIANT_SPRITE_PRIORITY_object_setupVariantSprite,
                                                   (ObjectHeader *)obj);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)obj, byte_811D889[obj->Param2]);

    /* Screen position: x from the table, y is adjusted for the current state. */
    pos = obj->Param3 << 2;
    x = byte_811D87C[pos / sizeof(*byte_811D87C)];
    y = byte_811D87C[pos / sizeof(*byte_811D87C) + 1];
    coord = nudge_position_for_state(y).position;
    obj->Radius = x;
    obj->RadiusStepAccel = coord;
    set_sprite_coordinates(x, coord, (BattleObject *)obj);

    /* Offset word from the table, then clear the target position. */
    pos = obj->Param3 << 2;
    obj->PosY = off_811D874[pos / sizeof(*off_811D874)];
    obj->TargetPos = 0;

    /* The sprite that comes in from the right is flipped. The original tests r6 here, which it never set
     * (docs/ORIGINAL_BUGS.md 100). */
    flip = set_sprite_flip_sprite_setFlip(obj->Param3 != 0, (uintptr_t)obj);
    return (VariantSpriteResult){VARIANT_FLIP_MASK, flip.frame, flip.flip, flip.sprite};
}

/* Thin adapter: R5 = object. */
Next object_setupVariantSprite(void) {
    u32 object = R5;
    VariantSpriteResult res = setup_variant_sprite(G(S2008450, object), R3);
    R0 = res.flipMask;
    R1 = res.frame;
    R2 = res.flipBits;
    R3 = res.sprite;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── gui_initIndexedSprite ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

enum {
    GUI_SPRITE_BYTE3 = 0x80, /* sprite byte 3 value that the GUI sprite setup is given */
    GUI_SPRITE_PRIORITY = 3, /* OAM priority of these sprites */
    POSITION_ENTRY_SIZE = 4, /* bytes per (x, y) halfword pair in byte_811D92C */
};

/* Load and configure the GUI sprite selected by the object's index:
 * graphics, palette, priority and screen position, all from per-index tables.
 * Param2 is the sprite index; Param4 is set when that index has no sprite. */
IndexedSpriteResult init_indexed_sprite(S2008450 *sprite, u32 spriteBlock, bool carry, bool overflow) {
    IndexedSpriteResult result;
    ObjectHeader *header = (ObjectHeader *)sprite;

    sprite->Flags = OBJECT_FLAG_ACTIVE;

    u32 spriteId = byte_811D940[sprite->Param2];
    if (spriteId == 0) {
        sprite->Param4 = 1;
        result.xOrNoneMark = 1;
        result.yOrActiveMark = 1;
        result.positionOffsetOrTable = A_byte_811D940;
        result.spriteBlock = spriteBlock;
        result.carry = carry;
        result.overflow = overflow;
        return result;
    }

    init_gui_sprite_initGuiSprite_8002770(spriteId, 1, (uintptr_t)sprite, GUI_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    u32 paletteBank = byte_811D945[sprite->Param2];
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(paletteBank, header, (uintptr_t)sprite);

    u32 palette = byte_811D94F[sprite->Param2];
    set_sprite_palette(palette, header);

    u32 slotValue = off_811D904[sprite->Param2];
    slot_store_halfword_and_clear_field(slotValue, sprite);

    set_sprite_priority_sprite_setPriority_8002E14(GUI_SPRITE_PRIORITY, (ObjectHeader *)sprite);

    u32 fieldA = byte_811D94A[sprite->Param2];
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, fieldA);

    /* byte_811D92C holds one (x, y) halfword pair per index */
    u32 positionOffset = sprite->Param2 * POSITION_ENTRY_SIZE;
    u32 x = byte_811D92C[positionOffset / sizeof(*byte_811D92C)];
    u32 y = byte_811D92C[positionOffset / sizeof(*byte_811D92C) + 1];
    SpriteBlock placed = set_sprite_coordinates(x, y, (BattleObject *)sprite);

    /* the final flags are those of adding the sub-block offset to the object's address */
    u32 address = (uintptr_t)sprite;
    u32 sum = placed.offset + address;

    result.xOrNoneMark = x;
    result.yOrActiveMark = y;
    result.positionOffsetOrTable = positionOffset;
    result.spriteBlock = placed.block;
    result.carry = sum < placed.offset;
    result.overflow = ((~(placed.offset ^ address) & (placed.offset ^ sum)) >> 31) != 0;
    return result;
}

/* gui_initIndexedSprite(r5 = GUI object) */
Next gui_initIndexedSprite(void) {
    /* some callees run register code that can leave these changed; the original keeps them */
    u32 kept4 = R4, object = R5, kept6 = R6;
    IndexedSpriteResult result = init_indexed_sprite(G(S2008450, object), R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = kept4, R5 = object, R6 = kept6;
    R0 = result.xOrNoneMark, R1 = result.yOrActiveMark;
    R2 = result.positionOffsetOrTable, R3 = result.spriteBlock;
    cpu.c = result.carry, cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── initObjectGuiSpriteVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_initObjectGuiSpriteVariant(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

enum {
    VARIANT_GUI_SPRITE_ID = 0x93,
    VARIANT_SPRITE_PRIORITY = 2,
    INITIAL_UNK_0C = 0x10,
    FALLBACK_SPRITE_DATA_OFFSET = 4
};

#define FALLBACK_SPRITE_DATA (A_unk_201AA00 + FALLBACK_SPRITE_DATA_OFFSET)

/* initObjectGuiSpriteVariant: 0811D954-0811DA00 THUMB, bn6f asm32.s:33991
 * Sets up a battle object's GUI sprite from its variant index. The variant
 * selects the animation, palette bank, slot list entry and sub-record field
 * from small tables; the start coordinates are the same for all variants. */
GuiSpriteVariantResult init_object_gui_sprite_variant(GuiSpriteObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;
    GuiSpriteVariantResult result;
    u32 animation, x, y;

    object->Flags = OBJECT_FLAG_ACTIVE;
    call_initGuiSprite_8002770_initObjectGuiSpriteVariant(VARIANT_GUI_SPRITE_ID, FALLBACK_SPRITE_DATA,
                                                          (uintptr_t)object);

    /* Animation id for this variant, kept in the object for later use. */
    animation = dword_811D9F4[object->Variant];
    object->Animation = animation;
    set_sprite_animation_sprite_setAnimation(header, animation);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    /* Palette bank for this variant; palette 0 is loaded. */
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(byte_811D9F8[object->Variant], header,
                                                                     (uintptr_t)object);
    set_sprite_palette(0, header);

    /* Slot list entry for this variant. */
    slot_store_halfword_and_clear_field(off_811D9BC[object->Variant], (S2008450 *)object);
    result.priorityMask = set_sprite_priority_sprite_setPriority_8002E14(VARIANT_SPRITE_PRIORITY, header).priorityMask;

    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, dword_811D9F0[object->Variant]);

    /* Fixed start coordinates. */
    x = word_811D9EC.unk_00;
    y = word_811D9EC.unk_02;
    object->X = x;
    object->Y = y;
    result.coordinates = set_sprite_coordinates(x, y, (BattleObject *)object);

    object->unk_0C = INITIAL_UNK_0C;
    result.value = INITIAL_UNK_0C;
    result.y = y;
    return result;
}

/* Thin adapter: the object pointer is held across the call because a callee can leave it advanced. */
Next initObjectGuiSpriteVariant(void) {
    u32 object = R5;
    GuiSpriteVariantResult result = init_object_gui_sprite_variant(G(GuiSpriteObject, object));
    R5 = object;
    R0 = result.value, R1 = result.y;
    R2 = result.priorityMask, R3 = result.coordinates.block;
    RETURN_TO_CALLER();
}

/* ── battle_fixedPosGuiSpriteInit_811DA00 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

enum {
    GUI_SPRITE_INIT_BYTE3_battle_fixedPosGuiSpriteInit_811DA00 =
        0x80, /* value the sprite setup stores in sprite byte +3 */
    GUI_SPRITE_PALETTE = 0,
    GUI_SPRITE_PRIORITY_battle_fixedPosGuiSpriteInit_811DA00 = 3,
    GUI_SPRITE_X = 0x80, /* fixed screen position of the sprite */
    GUI_SPRITE_Y = 0x90
};

/* Activate the object and, if its variant has a sprite, set that sprite up at a
 * fixed screen position. The priority mask and sprite block stay as passed in
 * when there is no sprite. */
GuiSpriteInitResult init_fixed_pos_gui_sprite(S2008450 *obj, u32 object_addr, u32 priority_mask, u32 sprite_block) {
    GuiSpriteInitResult result;
    u32 variant_offset;
    u32 sprite_id;

    result.priority_mask = priority_mask;
    result.sprite_block = sprite_block;

    obj->Flags = OBJECT_FLAG_ACTIVE;

    /* Param2 is the variant: it selects the entry in each of the tables */
    variant_offset = obj->Param2 << 2;
    sprite_id = byte_811DA74[variant_offset / sizeof(*byte_811DA74)];
    if (sprite_id == 0) {
        /* no sprite for this variant */
        result.x_or_sprite_id = sprite_id;
        result.y_or_table_offset = variant_offset;
        return result;
    }

    init_gui_sprite_initGuiSprite_8002770(sprite_id, variant_offset, object_addr,
                                          GUI_SPRITE_INIT_BYTE3_battle_fixedPosGuiSpriteInit_811DA00);
    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, dword_811DA90[obj->Param2]);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(((const u8 *)fixed_gui_slot_values)[obj->Param2],
                                                                     (ObjectHeader *)obj, object_addr);
    set_sprite_palette(GUI_SPRITE_PALETTE, (ObjectHeader *)obj);
    slot_store_halfword_and_clear_field(fixed_gui_slot_values[obj->Param2], obj);
    result.priority_mask = set_sprite_priority_sprite_setPriority_8002E14(
                               GUI_SPRITE_PRIORITY_battle_fixedPosGuiSpriteInit_811DA00, (ObjectHeader *)obj)
                               .priorityMask;
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060((ObjectHeader *)obj, byte_811DA8E[obj->Param2]);
    result.sprite_block = set_sprite_coordinates(GUI_SPRITE_X, GUI_SPRITE_Y, (BattleObject *)obj).block;

    result.x_or_sprite_id = GUI_SPRITE_X;
    result.y_or_table_offset = GUI_SPRITE_Y;
    return result;
}

/* battle_fixedPosGuiSpriteInit_811DA00(r5 = object) -> r0, r1, r2, r3 */
Next battle_fixedPosGuiSpriteInit_811DA00(void) {
    u32 object = R5;
    GuiSpriteInitResult result = init_fixed_pos_gui_sprite(G(S2008450, object), object, R2, R3);
    R0 = result.x_or_sprite_id;
    R1 = result.y_or_table_offset;
    R2 = result.priority_mask;
    R3 = result.sprite_block;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── sprite_spawnEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline S2008450 *call_initGuiSprite_8002770_sprite_spawnEffect(u32 spriteId, u32 fallbackSprite,
                                                                      S2008450 *object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, (u32)(uintptr_t)object, 0x80);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_spawnEffect(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_spawnEffect(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_spawnEffect(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sprite_spawnEffect(u32 value, S2008450 *slot) {
    slot_store_halfword_and_clear_field((u16)value, slot);
}

SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);

u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
/* generated wrapper: sprite_setSubRecordFieldA_8003060 calls its typed function set_sub_record_field_a_sprite_setSubRecordFieldA_8003060 directly (C values, no guest registers) */
static inline void call_sprite_setSubRecordFieldA_8003060_sprite_spawnEffect(u32 value, ObjectHeader *obj) {
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(obj, (u8)value);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* GUI sprite, sound ids and screen placement used by the effect spawner. */
enum {
    EFFECT_GUI_SPRITE_ID = 0x96,
    EFFECT_SPRITE_FLAGS = 0x23, /* first byte of the sprite record */
    EFFECT_PALETTE_BANK = 6,
    EFFECT_SLOT_VALUE = 0x320, /* halfword stored in the sprite's slot */
    EFFECT_PRIORITY = 2,
    EFFECT_FIRST_SOUND = 0x193,
    EFFECT_SECOND_SOUND = 0xF3,
    EFFECT_SCREEN_X = 0xC0,
    EFFECT_SCREEN_Y = 0x64
};

/* Sets up a new effect sprite in the given record and plays its two sounds.
 * The fallback sprite is passed through to initGuiSprite. */
SpawnEffectResult spawn_effect(u32 fallbackSprite, S2008450 *record) {
    SpawnEffectResult result;

    /* Initialise the GUI sprite. */
    S2008450 *effect = call_initGuiSprite_8002770_sprite_spawnEffect(EFFECT_GUI_SPRITE_ID, fallbackSprite, record);
    effect->Flags = EFFECT_SPRITE_FLAGS;

    /* Animation, shadow, palette and slot setup. */
    call_sprite_setAnimation_sprite_spawnEffect(0, (ObjectHeader *)effect);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)effect);
    call_sprite_noShadow_sprite_spawnEffect((ObjectHeader *)effect);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(EFFECT_PALETTE_BANK, (ObjectHeader *)effect,
                                                                     (uintptr_t)effect);
    call_sprite_setPalette_sprite_spawnEffect(0, (ObjectHeader *)effect);
    call_slotList_storeHalfwordAndClearField_800306C_sprite_spawnEffect(EFFECT_SLOT_VALUE, effect);
    SpritePriorityResult priority =
        set_sprite_priority_sprite_setPriority_8002E14(EFFECT_PRIORITY, (ObjectHeader *)effect);
    call_sprite_setSubRecordFieldA_8003060_sprite_spawnEffect(1, (ObjectHeader *)effect);

    /* The priority mask is what the sound calls receive as their parameter. */
    play_sound_effect(EFFECT_FIRST_SOUND, priority.priorityMask);
    play_sound_effect(EFFECT_SECOND_SOUND, priority.priorityMask);

    /* Place the sprite on screen; the final flags come from its address calculation. */
    SpriteBlock position = set_sprite_coordinates(EFFECT_SCREEN_X, EFFECT_SCREEN_Y, (BattleObject *)effect);

    result.x = EFFECT_SCREEN_X;
    result.y = EFFECT_SCREEN_Y;
    result.priorityMask = priority.priorityMask;
    result.block = position.block;
    result.recordAddress = (uintptr_t)effect;
    return result;
}

/* sprite_spawnEffect(r1 = fallback sprite, r5 = sprite record) -> r0, r1, r2, r3, r5 */
Next sprite_spawnEffect(void) {
    SpawnEffectResult res = spawn_effect(R1, G(S2008450, R5));
    R0 = res.x;
    R1 = res.y;
    R2 = res.priorityMask;
    R3 = res.block;
    R5 = res.recordAddress;
    RETURN_TO_CALLER();
}

/* ── object_setupGuiSpriteVariantA_811DAF0 ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* Where a variant stands, as steps from the middle of the screen. */
typedef struct {
    s16 x;
    s16 y;
} GuiSpriteOffset;

#define GUI_SPRITE_OFFSETS ((const GuiSpriteOffset *)(uintptr_t)A_byte_811DB58)
#define GUI_SPRITE_TIMES   ((const u8 *)(uintptr_t)A_off_811DB74)

enum {
    GUI_SPRITE_VARIANT = 0x97,
    GUI_SPRITE_VARIANT_FLAGS = 0x80,
    GUI_SPRITE_VARIANT_PALETTE_BANK = 6,
    GUI_SPRITE_VARIANT_TILE = 0x320,
    GUI_SPRITE_VARIANT_PRIORITY = 2,
    GUI_SPRITE_VARIANT_FIELD_A = 1,
    GUI_SPRITE_VARIANT_X = 0xB0,
    GUI_SPRITE_VARIANT_Y = 0x6C,
    GUI_SPRITE_VARIANT_RUNNING = 1,
};

/* Set the sprite up, and place it and set its time by its variant. */
void set_up_gui_sprite_variant(GuiSpriteVariant *gui) {
    ObjectHeader *object = (ObjectHeader *)gui;

    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_VARIANT, 0, (uintptr_t)gui, GUI_SPRITE_VARIANT_FLAGS);
    gui->state = GUI_SPRITE_VARIANT_RUNNING;
    set_sprite_animation_sprite_setAnimation(object, 0);
    load_sprite_animation_data_sprite_loadAnimationData(object);
    set_sprite_no_shadow(object);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(GUI_SPRITE_VARIANT_PALETTE_BANK, object,
                                                                     (uintptr_t)gui);
    set_sprite_palette(0, object);
    slot_store_halfword_and_clear_field(GUI_SPRITE_VARIANT_TILE, (S2008450 *)gui);
    set_sprite_priority_sprite_setPriority_8002E14(GUI_SPRITE_VARIANT_PRIORITY, object);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(object, GUI_SPRITE_VARIANT_FIELD_A);

    const GuiSpriteOffset *offset = &GUI_SPRITE_OFFSETS[gui->variant];
    set_sprite_coordinates(GUI_SPRITE_VARIANT_X + offset->x, GUI_SPRITE_VARIANT_Y + offset->y, (BattleObject *)gui);
    gui->time = GUI_SPRITE_TIMES[gui->variant];
}

/* object_setupGuiSpriteVariantA_811DAF0(r5 = GUI object) */
Next object_setupGuiSpriteVariantA_811DAF0(void) {
    u32 gui = R5;
    set_up_gui_sprite_variant(G(GuiSpriteVariant, gui));
    R5 = gui;
    RETURN_TO_CALLER();
}

/* ── sprite_initGuiSprite1E_811DB7C ── */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);

/* sprite_initGuiSprite1E_811DB7C: 0811DB7C-0811DBD0 THUMB, bn6f asm32.s:34233.
 * Sets up a GUI sprite at the given sprite record: stores the active flag byte,
 * then applies animation, palette, priority, and screen-position settings.
 * initArg is passed through to initGuiSprite. */
enum {
    GUI_SPRITE_INIT_TYPE = 0x1E,
    GUI_SPRITE_INIT_BYTE3 = 0x80,
    GUI_SPRITE_PALETTE_BANK = 0x0C,
    GUI_SPRITE_SLOT_LIST = 0x3A0,
    GUI_SPRITE_PRIORITY_sprite_initGuiSprite1E_811DB7C = 2,
    GUI_SPRITE_X_sub_811DB7C = 0x38,
    GUI_SPRITE_Y_sub_811DB7C = 0x8C,
};

GuiSpriteSetup_sub_811DB7C setup_gui_sprite(u32 initArg, ObjectHeader *sprite) {
    init_gui_sprite_initGuiSprite_8002770(GUI_SPRITE_INIT_TYPE, initArg, (uintptr_t)sprite, GUI_SPRITE_INIT_BYTE3);

    /* Mark the sprite record as active. */
    sprite->Flags = OBJECT_FLAG_ACTIVE;

    set_sprite_animation_sprite_setAnimation(sprite, 0);
    load_sprite_animation_data_sprite_loadAnimationData(sprite);
    set_sprite_no_shadow(sprite);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(GUI_SPRITE_PALETTE_BANK, sprite,
                                                                     (uintptr_t)sprite);
    set_sprite_palette(0, sprite);
    slot_store_halfword_and_clear_field(GUI_SPRITE_SLOT_LIST, (S2008450 *)sprite);
    SpritePriorityResult priority =
        set_sprite_priority_sprite_setPriority_8002E14(GUI_SPRITE_PRIORITY_sprite_initGuiSprite1E_811DB7C, sprite);
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(sprite, 1);
    SpriteBlock position =
        set_sprite_coordinates(GUI_SPRITE_X_sub_811DB7C, GUI_SPRITE_Y_sub_811DB7C, (BattleObject *)sprite);

    return (GuiSpriteSetup_sub_811DB7C){GUI_SPRITE_X_sub_811DB7C, GUI_SPRITE_Y_sub_811DB7C, priority.priorityMask,
                                        position.block};
}

/* sprite_initGuiSprite1E_811DB7C(r1 = init argument, r5 = sprite record) -> r0..r3 as left by the setup calls */
Next sprite_initGuiSprite1E_811DB7C(void) {
    u32 object = R5;
    GuiSpriteSetup_sub_811DB7C setup = setup_gui_sprite(R1, G(ObjectHeader, object));
    R0 = setup.screenX;
    R1 = setup.screenY;
    R2 = setup.priorityMask;
    R3 = setup.spriteBlock;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_recordEmotionChange ── */
EmotionEntryResult init_emotion_table_entry(u8 kind, u32 index, u32 value);

enum {
    EMOTION_COUNTER_STEP = 5, /* added to the block's counter on each change */
    EMOTION_CHANGE_PARAM = 5, /* low byte of the new entry's parameter word */
    EMOTION_CHANGE_ENTRY_KIND = 0x3A,
    EMOTION_CHANGE_ENTRY_SLOT = 6,
    EMOTION_CHANGE_ENTRY_ACTION = 0xC
};

/* Bump the block's emotion counter, then create the emotion-change entry. Its parameter word is the
 * block's parameter word with the low byte replaced. Returns that parameter word. */
u32 add_emotion_change_entry(S2008450 *block) {
    block->Param2 += EMOTION_COUNTER_STEP;

    u32 entry_params = (block->Params & ~0xFFu) | EMOTION_CHANGE_PARAM;
    EmotionEntryResult created =
        init_emotion_table_entry(EMOTION_CHANGE_ENTRY_KIND, EMOTION_CHANGE_ENTRY_SLOT, entry_params);
    /* the callee gives the new entry only as a guest address */
    created.entry->CurAction = EMOTION_CHANGE_ENTRY_ACTION;
    return entry_params;
}

/* Record a change of emotion in the given emotion block. */
void record_emotion_change(S2008450 *block) {
    add_emotion_change_entry(block);
}

Next battle_recordEmotionChange(void) {
    R2 = add_emotion_change_entry(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setStruct2008450ByteCIfInUse_811DBF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct {
    Rec_getStructFrom2008450_result_sub_811DBF0_address *address;
    bool z;
} call_getStructFrom2008450_result_sub_811DBF0;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811DBF0 call_getStructFrom2008450_sub_811DBF0(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811DBF0){
        G(Rec_getStructFrom2008450_result_sub_811DBF0_address, result.address), result.flagByte == 0};
}

enum {
    ENTRY_STATE_ON_REQUEST = 0x0C /* written to byte 0x0C of an in-use entry */
};

/* Looks up the entry of the eStructArr2008450 array at index `key`.
 * If the entry is not in use (Z set), does nothing; otherwise sets its byte at 0x0C. */
void set_struct_state_if_found(u32 key) {
    call_getStructFrom2008450_result_sub_811DBF0 found = call_getStructFrom2008450_sub_811DBF0(key);
    if (found.z) {
        return;
    }
    found.address->unk_0C = ENTRY_STATE_ON_REQUEST;
}

/* battle_setStruct2008450ByteCIfInUse_811DBF0(r0 = key) -> no results */
Next battle_setStruct2008450ByteCIfInUse_811DBF0(void) {
    set_struct_state_if_found(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_addStateOffsetToY_811DC00 ── */
/* sprite_addStateOffsetToY_811DC00: nudge a sprite's Y position by a table offset while the state code is
 * one of three particular values. Returns the (possibly adjusted) position, plus the
 * table address or, when the nudge applies, the loaded table entry. */

enum {
    /* state codes during which the position is nudged */
    NUDGE_STATE_FIRST = 4,
    NUDGE_STATE_SECOND = 8,
    NUDGE_STATE_THIRD = 0xC
};

NudgeResult nudge_position_for_state(u32 position) {
    NudgeResult out;
    s16 *table = byte_811DC28;
    u8 stateCode = byte_2011E42;

    out.position = position;
    out.table_or_offset = (uintptr_t)table;

    if (stateCode == NUDGE_STATE_FIRST || stateCode == NUDGE_STATE_SECOND || stateCode == NUDGE_STATE_THIRD) {
        /* The table holds signed halfword offsets. */
        u32 index = byte_2011E46;
        s32 delta = table[index];
        out.table_or_offset = delta;
        out.position = position + delta;
    }
    return out;
}

Next sprite_addStateOffsetToY_811DC00(void) {
    NudgeResult result = nudge_position_for_state(R1);
    R1 = result.position;
    R2 = result.table_or_offset;
    RETURN_TO_CALLER();
}
