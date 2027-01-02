/*
 * overworld/jack_in_sprites.c
 * Sprites of the jack-in animation.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battleObject_dispatchModeHandler_811C9FC ── */
void install_object_state_handler(S2008450 *obj, ObjectHeader *obj_addr, u32 *palette_record, u32 *last_sub_frame);
SpriteUpdateResult run_state_machine_tick(S2008450 *obj);
void forward_to_clear_scale_counter(S2008450 *r5_arg, u32 *flag_word, u32 *offset_or_mask);

/* Per-frame update of a menu sprite with a state machine.
 * Returns what the sprite update leaves; an ending object only changes the last of it. */
static SpriteUpdateResult update_state_machine_sprite(BattleObject *object, SpriteUpdateResult update) {
    S2008450 *sprite = (S2008450 *)object;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        install_object_state_handler(sprite, (ObjectHeader *)object, &update.palette_record, &update.last_sub_frame);
        break;
    case CUR_STATE_UPDATE:
        update = run_state_machine_tick(sprite);
        break;
    case CUR_STATE_DESTROY:
        forward_to_clear_scale_counter(sprite, &update.palette_record, &update.last_sub_frame);
        break;
    default: /* past the handler table */
        break;
    }
    return update;
}

/* battleObject_dispatchModeHandler_811C9FC(r5 = object, r2, r3) -> r2, r3 */
Next battleObject_dispatchModeHandler_811C9FC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SpriteUpdateResult before = {.palette_record = R2, .last_sub_frame = R3};
    SpriteUpdateResult update = update_state_machine_sprite(G(BattleObject, R5), before);
    R2 = update.palette_record, R3 = update.last_sub_frame;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── install_object_state_handler_811CA1C ── */
/* Set up the sprite of a generic object and install its state handler. */

void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
ActorSlotResult sprite_make_scalable(ObjectHeader *object, u32 entry_word);
ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);
PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object,
                                                                                   u32 object_addr);
void slot_store_halfword_and_clear_field(u16 value, S2008450 *slot);
SpritePriorityResult set_sprite_priority_sprite_setPriority_8002E14(u32 priority, ObjectHeader *object);
u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
u32 object_set_state_handler(BattleObject *object);
SpriteUpdateResult run_state_machine_tick(S2008450 *obj);
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);

enum {
    OBJECT_SPRITE_ID = 0x89,
    /* Assumed value of sprite byte 3 for this setup entry point; the callee's interface does not give it. */
    OBJECT_SPRITE_BYTE3 = 0,
    SPRITE_INITIAL_SCALE = 0x80,
    /* The sprite slot halfword is SLOT_VALUE_BASE plus one stride per palette index. */
    SLOT_VALUE_BASE = 0x80,
    SLOT_VALUE_PALETTE_STRIDE = 0x30
};

/* Marks the object active and visible, builds its scalable sprite (palette chosen by Param1),
 * moves it to the update state and installs the state handler. If a handler was installed the
 * state machine runs one tick, else the scalable sprite setup is undone.
 * palette_record is set by the last of these calls: set_sprite_priority_sprite_setPriority_8002E14, update_battle_object_state_battleObject_runStateMachineTick_811CA94.
 * last_sub_frame is set by the last of these calls: set_sprite_coordinates, run_state_machine_tick. */
void install_object_state_handler(S2008450 *obj, ObjectHeader *obj_addr, u32 *palette_record, u32 *last_sub_frame) {
    ObjectHeader *header = (ObjectHeader *)obj;

    obj->Flags = OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20;

    init_gui_sprite_initGuiSprite_8002770(OBJECT_SPRITE_ID, A_unk_201BA04, (uintptr_t)obj_addr, OBJECT_SPRITE_BYTE3);
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    sprite_make_scalable(header, 0);
    apply_scale_parameters(0, SPRITE_INITIAL_SCALE, SPRITE_INITIAL_SCALE, header);
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(obj->Param1, header, (uintptr_t)obj_addr);
    slot_store_halfword_and_clear_field(obj->Param1 * SLOT_VALUE_PALETTE_STRIDE + SLOT_VALUE_BASE, obj);
    *palette_record = set_sprite_priority_sprite_setPriority_8002E14(0, header).priorityMask;
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(header, 0);
    *last_sub_frame = set_sprite_coordinates(0, 0, (BattleObject *)obj).block;

    obj->CurState = CUR_STATE_UPDATE;

    if (object_set_state_handler((BattleObject *)obj) != 0) {
        SpriteUpdateResult update_result = run_state_machine_tick(obj);
        *last_sub_frame = update_result.last_sub_frame;
        *palette_record = update_result.palette_record;
    } else {
        UnscalableResult unscalable_result = clear_counter_and_unscale(obj_addr, *palette_record);
        *last_sub_frame = unscalable_result.offset_or_mask;
        *palette_record = unscalable_result.flag_word;
    }
}

Next install_object_state_handler_811CA1C(void) {
    install_object_state_handler(G(S2008450, R5), G(ObjectHeader, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_runStateMachineTick_811CA94 ── */
Rec_update_battle_object_state_record *battleObject_getUnk0cPtr(S2008450 *battleObject);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
FloatingAnimResult battle_object_run_floating_anim(S2008450 *obj);
u32 timer_countdown_step(S2008450 *obj);
u32 match_tracked_sprite_and_shrink(S2008450 *object);
u32 set_state_handler_and_return_one(BattleObject *object);
u32 battleObject_initSpriteAndStartAnimation(S2008450 *battleObject);
u32 set_status_bit1_and_add_counter(BattleObject *object, S2008450 *objectAddr);
u32 clear_status_bit_and_count(S2008450 *object);

/* battleObject_runStateMachineTick_811CA94 (0811CA94): run the object's state handlers until one returns zero,
 * then make the object visible or hidden from its timer, and refresh its sprite. */

enum {
    /* byte offsets of the state handlers in the table */
    STATE_FLOATING_ANIM = 0x00,
    STATE_TIMER_COUNTDOWN = 0x04,
    STATE_MATCH_TRACKED_SPRITE = 0x08,
    STATE_SET_STATE_HANDLER = 0x0C,
    STATE_START_ANIMATION = 0x10,
    STATE_SET_VISIBLE = 0x14,
    STATE_CLEAR_VISIBLE = 0x18,

    VISIBLE_TIMER_THRESHOLD = 0x1150 /* at or above this, the object is shown */
};

/* Runs one state handler; returns nonzero if the next state is to run right away. */
static u32 run_object_state(u32 state, S2008450 *obj) {
    u32 keep_going;

    switch (state) {
    case STATE_FLOATING_ANIM:
        keep_going = battle_object_run_floating_anim(obj).done;
        break;
    case STATE_TIMER_COUNTDOWN:
        keep_going = timer_countdown_step(obj);
        break;
    case STATE_MATCH_TRACKED_SPRITE:
        keep_going = match_tracked_sprite_and_shrink(obj);
        break;
    case STATE_SET_STATE_HANDLER:
        keep_going = set_state_handler_and_return_one((BattleObject *)obj);
        break;
    case STATE_START_ANIMATION:
        battleObject_initSpriteAndStartAnimation(obj);
        keep_going = 1;
        break;
    case STATE_SET_VISIBLE:
        set_status_bit1_and_add_counter((BattleObject *)obj, obj);
        keep_going = 1;
        break;
    case STATE_CLEAR_VISIBLE:
        keep_going = clear_status_bit_and_count(obj);
        break;
    default: /* outside the handler table: does not occur */
        keep_going = 0;
        break;
    }
    return keep_going;
}

/* Runs the states chosen by the object's current record, updates the visible flag from the timer
 * and refreshes the sprite. Returns the result of the sprite refresh. */
SpriteUpdateResult run_state_machine_tick(S2008450 *obj) {
    u32 keep_going;

    do {

        Rec_update_battle_object_state_record *record = battleObject_getUnk0cPtr(obj);
        keep_going = run_object_state(record->unk_00, obj);
    } while (keep_going != 0);

    /* Hide the object, then show it again if the timer has reached the threshold. */
    u8 flags = obj->Flags;
    flags &= ~OBJECT_FLAG_VISIBLE;
    if (obj->Radius >= VISIBLE_TIMER_THRESHOLD) { /* the halfword serves as a timer here */
        flags |= OBJECT_FLAG_VISIBLE;
    }
    obj->Flags = flags;

    return sprite_update_frame((ObjectHeader *)obj);
}

void update_battle_object_state_battleObject_runStateMachineTick_811CA94(S2008450 *obj) {
    run_state_machine_tick(obj);
}

Next battleObject_runStateMachineTick_811CA94(void) {
    SpriteUpdateResult update = run_state_machine_tick(G(S2008450, R5));
    R2 = update.palette_record;
    R3 = update.last_sub_frame;
    RETURN_TO_CALLER();
}

/* ── sprite_clearScalingHandler_811CAE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult clear_counter_and_unscale(ObjectHeader *sprite, u32 flag_word);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811CAE4(S2008450 *scale_counter_addr,
                                                                                      u32 *flag_word,
                                                                                      u32 *offset_or_mask) {
    UnscalableResult unscalable_result = clear_counter_and_unscale((ObjectHeader *)scale_counter_addr, *flag_word);
    *offset_or_mask = unscalable_result.offset_or_mask;
    *flag_word = unscalable_result.flag_word;
}

/* Tail-call trampoline: sprite_clearScalingHandler_811CAE4 forwards its arguments to
 * sprite_clearScaleCounterAndMakeUnscalable_804668A and returns from there.
 * The callee's results (r0-r7 and the flags) are left in place by the call.
 * flag_word is set from the last clear_scale_counter_and_make_unscalable call; it stays as it is when there is none.
 * offset_or_mask is set from the last clear_counter_and_unscale call. */
void forward_to_clear_scale_counter(S2008450 *r5_arg, u32 *flag_word, u32 *offset_or_mask) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811CAE4(r5_arg, flag_word, offset_or_mask);
}

/* sprite_clearScalingHandler_811CAE4(r5 = arg, lr = return address) -> callee results */
Next sprite_clearScalingHandler_811CAE4(void) {
    u32 return_addr = LR; /* caller's return address, saved before the bl overwrites LR */
    forward_to_clear_scale_counter(G(S2008450, R5), &R2, &R3);
    LR = return_addr; /* return straight to the caller, as push {lr} / pop {pc} does */
    RETURN_TO_CALLER();
}

/* ── battleObject_runFloatingAnim_811CAEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_update_battle_object_state_record *battleObject_getUnk0cPtr(S2008450 *battleObject);
/* generated wrapper: battleObject_getUnk_0cPtr_811CC68 calls its typed function battleObject_getUnk0cPtr directly (C values, no guest registers) */
static inline Rec_update_battle_object_state_record *
call_battleObject_getUnk_0cPtr_811CC68_battleObject_runFloatingAnim_811CAEC(S2008450 *battleObject) {
    return battleObject_getUnk0cPtr(battleObject);
}

ScaleParameters apply_scale_parameters(u32 affine_tag, u32 raw_x, u32 raw_y, ObjectHeader *object);

SpriteCoords sprite_get_coordinates(BattleObject *sprite);
typedef struct {
    u32 value;
    u32 value2;
} call_sprite_getCoordinates_result;
/* generated wrapper: sprite_getCoordinates calls its typed function sprite_get_coordinates directly (C values, no guest registers) */
static inline call_sprite_getCoordinates_result call_sprite_getCoordinates(BattleObject *sprite) {
    SpriteCoords result = sprite_get_coordinates(sprite);
    return (call_sprite_getCoordinates_result){(u32)result.x, (u32)result.y};
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_battleObject_runFloatingAnim_811CAEC(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60_battleObject_runFloatingAnim_811CAEC(u32 amount,
                                                                                             S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

/* battleObject_runFloatingAnim_811CAEC: one frame of a floating battle-object animation.
 * The first frame copies the animation setup from the object's config table.
 * Each frame then advances the phase, scales the sin/cos offsets by it, shrinks the
 * radius toward 0, moves the sprite, and counts the timer down. When the timer runs
 * out, the animation ends and a counter is bumped. */

enum {
    FLOAT_ANIM_END_COUNTER_VALUE = 0x0E /* added to the counter when the float ends */
};

/* First-frame setup: mark the animation started and load its timer, speed and radius step.
 * In this animation TargetPos holds the phase speed and SpeedStep its acceleration. */
static void float_anim_start(S2008450 *obj) {
    Rec_update_battle_object_state_record *cfg;

    obj->CurAction = 1;
    cfg = call_battleObject_getUnk_0cPtr_811CC68_battleObject_runFloatingAnim_811CAEC(obj);
    obj->FrameTimer = cfg->unk_02;
    obj->TargetPos = cfg->unk_06;
    obj->SpeedStep = cfg->unk_08;
    obj->RadiusStep = cfg->unk_0A;
    obj->RadiusStepAccel = cfg->unk_0C;
}

FloatingAnimResult battle_object_run_floating_anim(S2008450 *obj) {
    FloatingAnimResult result;
    call_sprite_getCoordinates_result coords;
    Rec_update_battle_object_state_record *cfg;
    u32 angle, phase, radius, scale;
    u32 sin_offset, cos_offset, x, y;
    u32 timer_before;
    s32 radius_diff;

    if (obj->CurAction == 0) {
        float_anim_start(obj);
    }

    /* Look up this frame's sin/cos for the configured angle. */
    cfg = call_battleObject_getUnk_0cPtr_811CC68_battleObject_runFloatingAnim_811CAEC(obj);
    angle = cfg->unk_04;
    sin_offset = (s16)math_sinTable[angle];
    cos_offset = math_cosTable[angle];

    /* Advance the phase (kept in PosY), then scale the offsets by it. */
    phase = (u16)obj->TargetPos + (u16)obj->PosY;
    obj->PosY = phase;
    sin_offset = (s32)(sin_offset * phase) >> 4;
    cos_offset = (s32)(cos_offset * phase) >> 4;

    /* Shrink the radius toward 0 and apply it as the sprite scale. */
    radius_diff = obj->Radius - obj->RadiusStep;
    if (radius_diff < 0) {
        radius_diff = 0;
    }
    radius = radius_diff;
    obj->Radius = radius;
    scale = radius >> 8;
    apply_scale_parameters(0, scale, scale, (ObjectHeader *)obj);

    /* Accelerate the phase speed and the radius step. */
    obj->TargetPos += obj->SpeedStep;
    obj->RadiusStep += obj->RadiusStepAccel;

    /* Place the sprite at its base position plus the swing offsets. */
    coords = call_sprite_getCoordinates((BattleObject *)obj);
    x = (s32)((coords.value << 16) + sin_offset) >> 16;
    y = (s32)((coords.value2 << 16) + cos_offset) >> 16;
    call_sprite_setCoordinates_battleObject_runFloatingAnim_811CAEC(x, y, (BattleObject *)obj);

    /* Count the timer down. The branch tests the value before the decrement. */
    timer_before = obj->FrameTimer;
    obj->FrameTimer = timer_before - 1;
    if ((s32)timer_before >= 1) {
        result.done = 0;
    } else {
        /* Timer expired: end the animation and notify the counter. */
        obj->CurAction = 0;
        obj->FrameTimer = 0;
        call_counter_addU32_r5Plus0C_811CC60_battleObject_runFloatingAnim_811CAEC(FLOAT_ANIM_END_COUNTER_VALUE, obj);
        result.done = 1;
    }
    result.obj = (uintptr_t)obj;
    return result;
}

Next battleObject_runFloatingAnim_811CAEC(void) {
    FloatingAnimResult res = battle_object_run_floating_anim(G(S2008450, R5));
    R5 = res.obj;
    SET_FLAGS_NZ(res.done);
    RETURN_TO_CALLER();
}

/* ── timerCountdown_step_811CBA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_update_battle_object_state_record *battleObject_getUnk0cPtr(S2008450 *battleObject);
/* generated wrapper: battleObject_getUnk_0cPtr_811CC68 calls its typed function battleObject_getUnk0cPtr directly (C values, no guest registers) */
static inline Rec_update_battle_object_state_record *call_battleObject_getUnk_0cPtr_811CC68_timerCountdown_step_811CBA0(
    S2008450 *battleObject) {
    return battleObject_getUnk0cPtr(battleObject);
}

void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60_timerCountdown_step_811CBA0(u32 amount, S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

/* Per-object countdown timer. Byte +9 is the "running" flag and word +0x10 is the
 * remaining count. On first use the count is loaded from a halfword in the object's
 * data (via battleObject_getUnk_0cPtr_811CC68). Each step decrements the count. When it
 * runs out, the flag and count are cleared and the counter is advanced by 4.
 * Returns 1 when the timer has expired this step, else 0. */
#define TIMER_EXPIRE_COUNTER_AMOUNT 4

u32 timer_countdown_step(S2008450 *obj) {
    /* First step after reset: start the timer from the object's configured value. */
    if (obj->CurAction == 0) {
        obj->CurAction = 1;
        Rec_update_battle_object_state_record *config =
            call_battleObject_getUnk_0cPtr_811CC68_timerCountdown_step_811CBA0(obj);
        obj->FrameTimer = config->unk_02;
    }

    /* Count down. The branch tests the value before the decrement: continue while it was >= 1. */
    s32 remaining = obj->FrameTimer;
    obj->FrameTimer = remaining - 1u;
    if (remaining >= 1) {
        return 0;
    }

    /* Expired: stop the timer, reset the count, and advance the counter. */
    obj->CurAction = 0;
    obj->FrameTimer = 0;
    call_counter_addU32_r5Plus0C_811CC60_timerCountdown_step_811CBA0(TIMER_EXPIRE_COUNTER_AMOUNT, obj);
    return 1;
}

/* timerCountdown_step_811CBA0: inputs r5 lr; outputs nz; clobbers c v r0 r1 lr; preserved - */
Next timerCountdown_step_811CBA0(void) {
    u32 expired = timer_countdown_step(G(S2008450, R5));
    SET_FLAGS_NZ(expired);
    RETURN_TO_CALLER();
}

/* ── battle_matchTrackedSpriteAndShrink_811CBD0 ── */
/* Length of the timer started once the sprite has been matched. */
enum { TRACK_TIMER_FRAMES = 10 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_update_battle_object_state_record *battleObject_getUnk0cPtr(S2008450 *battleObject);
/* generated wrapper: battleObject_getUnk_0cPtr_811CC68 calls its typed function battleObject_getUnk0cPtr directly (C values, no guest registers) */
static inline Rec_update_battle_object_state_record *
call_battleObject_getUnk_0cPtr_811CC68_battle_matchTrackedSpriteAndShrink_811CBD0(S2008450 *battleObject) {
    return battleObject_getUnk0cPtr(battleObject);
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_battle_matchTrackedSpriteAndShrink_811CBD0(u32 x, u32 y, u32 sprite) {
    set_sprite_coordinates(x, y, G(BattleObject, sprite));
}

u32 set_scale_parameters(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2, ObjectHeader *object);
/* generated wrapper: sprite_setScaleParameters calls its typed function set_scale_parameters directly (C values, no guest registers) */
static inline void call_sprite_setScaleParameters(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2,
                                                  ObjectHeader *object) {
    set_scale_parameters(affine_arg0, affine_arg1, affine_arg2, object);
}

void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60_battle_matchTrackedSpriteAndShrink_811CBD0(u32 amount,
                                                                                                   S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

/* Snap this object to the tracked battle object's position, copy the tracked
 * sprite's size into this object, then shrink the sprite by the high byte of
 * the second size halfword and start the timer. Returns 1. */
u32 match_tracked_sprite_and_shrink(S2008450 *object) {
    /* Position the sprite at the tracked object's signed x/y. */
    Rec_update_battle_object_state_record *tracked =
        call_battleObject_getUnk_0cPtr_811CC68_battle_matchTrackedSpriteAndShrink_811CBD0(object);
    u32 pos_x = (s16)tracked->unk_02;
    u32 pos_y = (s16)tracked->unk_04;
    call_sprite_setCoordinates_battle_matchTrackedSpriteAndShrink_811CBD0(pos_x, pos_y, (uintptr_t)object);

    /* Copy the tracked sprite's two size halfwords into this object. */
    tracked = call_battleObject_getUnk_0cPtr_811CC68_battle_matchTrackedSpriteAndShrink_811CBD0(object);
    u16 first_size = tracked->unk_06;
    u16 second_size = tracked->unk_08;
    object->PosY = first_size;
    object->Radius = second_size;

    /* Scale by the high byte of the second size halfword. */
    u32 scale = second_size >> 8;
    call_sprite_setScaleParameters(0, scale, scale, (ObjectHeader *)object);

    /* Start this object's timer. */
    call_counter_addU32_r5Plus0C_811CC60_battle_matchTrackedSpriteAndShrink_811CBD0(TRACK_TIMER_FRAMES, object);
    return 1;
}

/* battle_matchTrackedSpriteAndShrink_811CBD0: r5 = object -> nz set from r0 = 1 */
Next battle_matchTrackedSpriteAndShrink_811CBD0(void) {
    R0 = match_tracked_sprite_and_shrink(G(S2008450, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_setStateHandlerAndReturnOne_811CC02 ── */
/* Typed function the game's state-handler installer is built on. The callee is
 * the typed object_set_state_handler, called directly (no register wrapper). */
u32 object_set_state_handler(BattleObject *object);

/* Installs the object's state handler (object_SetStateHandler_811CC4E), then
 * returns 1. The object is passed in and not modified by this path. */
u32 set_state_handler_and_return_one(BattleObject *object) {
    object_set_state_handler(object);
    return 1;
}

/* object_setStateHandlerAndReturnOne_811CC02(object) -> 1, flags from that result.
 * The object value is left as it was on entry, so the adapter writes no R5. */
Next object_setStateHandlerAndReturnOne_811CC02(void) {
    R0 = set_state_handler_and_return_one(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initObjectSpriteAndStartAnimation_811CC0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_update_battle_object_state_record *battleObject_getUnk0cPtr(S2008450 *battleObject);
/* generated wrapper: battleObject_getUnk_0cPtr_811CC68 calls its typed function battleObject_getUnk0cPtr directly (C values, no guest registers) */
static inline Rec_update_battle_object_state_record *call_battleObject_getUnk_0cPtr_811CC68(S2008450 *battleObject) {
    return battleObject_getUnk0cPtr(battleObject);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initObjectSpriteAndStartAnimation_811CC0C(u32 animationIndex,
                                                                                             ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battle_initObjectSpriteAndStartAnimation_811CC0C(
    ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60(u32 amount, S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

enum {
    ANIMATION_ENTRY_SIZE = 4 /* bytes the pointer at +0x0C moves past one animation entry */
};

/* battle_initObjectSpriteAndStartAnimation_811CC0C: 0811CC0C-0811CC26 THUMB.
 * Starts the object's sprite animation (the animation ID is a halfword at
 * offset 2 of the entry the object's +0x0C pointer refers to), loads the
 * animation data, and advances that pointer past the entry. The object pointer
 * is returned unchanged. */
u32 battleObject_initSpriteAndStartAnimation(S2008450 *battleObject) {
    Rec_update_battle_object_state_record *animationEntry = call_battleObject_getUnk_0cPtr_811CC68(battleObject);
    u16 animationId = animationEntry->unk_02;

    call_sprite_setAnimation_battle_initObjectSpriteAndStartAnimation_811CC0C(animationId,
                                                                              (ObjectHeader *)battleObject);
    call_sprite_loadAnimationData_battle_initObjectSpriteAndStartAnimation_811CC0C((ObjectHeader *)battleObject);
    call_counter_addU32_r5Plus0C_811CC60(ANIMATION_ENTRY_SIZE, battleObject);

    return (uintptr_t)battleObject;
}

/* Entry point: takes the battle object and hands it back unchanged; flags are
 * set as the original's final "mov r0, #1" would set them (N = 0, Z = 0). */
Next battle_initObjectSpriteAndStartAnimation_811CC0C(void) {
    R5 = battleObject_initSpriteAndStartAnimation(G(S2008450, R5));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── battleObject_setVisibleAndAdd2ToCounter0C_811CC26 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60_sub_811CC26(u32 amount, S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

enum {
    COUNTER_INCREMENT = 2 /* amount added to the object's counter */
};

/* Sets bit 1 of the object's status byte, then adds to the object's counter.
 * Returns the object address unchanged, so the adapter can leave it in the
 * register the caller expects. The address is passed along with the typed
 * pointer because the counter helper takes the object as an address. */
u32 set_status_bit1_and_add_counter(BattleObject *object, S2008450 *objectAddr) {
    object->Flags |= OBJECT_FLAG_VISIBLE;
    call_counter_addU32_r5Plus0C_811CC60_sub_811CC26(COUNTER_INCREMENT, objectAddr);
    return (uintptr_t)objectAddr;
}

/* battleObject_setVisibleAndAdd2ToCounter0C_811CC26(r5 = object) -> r5 = object, flags from that result */
Next battleObject_setVisibleAndAdd2ToCounter0C_811CC26(void) {
    R5 = set_status_bit1_and_add_counter(G(BattleObject, R5), G(S2008450, R5));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── sub_811CC3A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60_sub_811CC3A(u32 amount, S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

enum {
    OBJECT_STATUS_COUNTED_FLAG = 2,   /* status bit cleared before the counter is bumped */
    COUNTER_INCREMENT_sub_811CC3A = 2 /* amount added to the object's counter */
};

/* Clear the counted bit in the object's status byte, then add to its counter.
 * Always returns 1 (success). */
u32 clear_status_bit_and_count(S2008450 *object) {
    /* the status byte is the first byte of the object header */
    (object)->Flags &= ~OBJECT_STATUS_COUNTED_FLAG;
    call_counter_addU32_r5Plus0C_811CC60_sub_811CC3A(COUNTER_INCREMENT_sub_811CC3A, object);
    return 1;
}

/* sub_811CC3A(r5 = object) -> r0 = 1, flags set from r0 */
Next sub_811CC3A(void) {
    R0 = clear_status_bit_and_count(G(S2008450, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_SetStateHandler_811CC4E ── */
/* Set an object's state handler from its state index.
 * The state byte Param1 indexes the handler table; the handler pointer is
 * stored as a whole word at offset 0xC of the object.
 * Returns the handler pointer. */
u32 object_set_state_handler(BattleObject *object) {
    u32 handler_ptr = off_811C9C0[object->Param1];
    /* BattleObject has only a byte at 0xC; S2008450 names the full word there. */
    ((S2008450 *)object)->AnimationWord = handler_ptr;
    return handler_ptr;
}

/* object_SetStateHandler_811CC4E(r5 = object) -> r0 = handler pointer */
Next object_SetStateHandler_811CC4E(void) {
    R0 = object_set_state_handler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── counter_addU32_r5Plus0C_811CC60 ── */
/* Adds amount to the 32-bit counter stored at offset 0x0C of an object.
 * The original also leaves the sum in r0 and the old counter in r1, but
 * the callers treat both as clobbered, so no result is returned. */
void add_to_counter_at_0C(u32 amount, S2008450 *object) {
    u32 counter = object->AnimationWord;
    object->AnimationWord = counter + amount;
}

/* counter_addU32_r5Plus0C_811CC60(r0 = amount, r5 = object) -> nothing */
Next counter_addU32_r5Plus0C_811CC60(void) {
    add_to_counter_at_0C(R0, G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_getUnk_0cPtr_811CC68 ── */

Rec_update_battle_object_state_record *battleObject_getUnk0cPtr(S2008450 *battleObject) {
    return battleObject->StateRecord;
}

/* battleObject_getUnk_0cPtr_811CC68(r5 = battle object) -> r0 */
Next battleObject_getUnk_0cPtr_811CC68(void) {
    R0 = (u32)(uintptr_t)battleObject_getUnk0cPtr(G(S2008450, R5));
    RETURN_TO_CALLER();
}
