/*
 * battle/objects/panel_hit_child.c
 * UNSURE: A hit on one panel that another attack places.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xc2_80DD764 ── */
void init_battle_object_sub_80DD784(BattleObject *object);
void object_per_frame_update(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Run the object's current state: init, per-frame update or destroy.
 * The values besides the object are the caller's, passed through to the handlers. */
static void run_object_state_t3_0xc2_80DD764(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_sub_80DD784(obj);
        break;
    case CUR_STATE_UPDATE:
        object_per_frame_update(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        /* past the end of the handler table: never happens */
        break;
    }
}

/* t3_0xc2_80DD764(r5 = battle object) */
Next t3_0xc2_80DD764(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    run_object_state_t3_0xc2_80DD764(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_initOnPanelState_80DD784 ── */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_sub_80DD784(void) {
    return check_battle_over().result;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80DD784;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80DD784 call_object_getCoordinatesForPanels_sub_80DD784(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80DD784){result.x, result.y};
}

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void object_per_frame_update(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initOnPanelState_80DD784 = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initOnPanelState_80DD784 = 0xC,
    OBJECT_SPRITE_INDEX_battleObject_initOnPanelState_80DD784 = 0x2F,
    COLLISION_SELF_TYPE_battleObject_initOnPanelState_80DD784 = 0x1C,
    COLLISION_TARGET_TYPE_battleObject_initOnPanelState_80DD784 = 5,
};

/* Set up the battle object's sprite and collision data and run its first update.
 * The object is freed instead if the battle is over, its panel is invalid, or no
 * collision data is available. The forwarded and caller values are only handed on
 * to the first update, which also receives the new collision data. */
static void set_up_object_on_panel(BattleObject *object) {
    if (call_battle_isBattleOver_sub_80DD784() != 0) {
        release_battle_object_memory(object);
        return;
    }

    if (check_current_panel(object).resultX == 0) {
        release_battle_object_memory(object);
        return;
    }

    /* load the sprite, with no shadow */
    ObjectHeader *header = (ObjectHeader *)object;
    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initOnPanelState_80DD784,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initOnPanelState_80DD784,
                                   OBJECT_SPRITE_INDEX_battleObject_initOnPanelState_80DD784, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    object->CurAnim = 0;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    /* remember two coordinates of the related object, then our own height and panel position */
    BattleObject *related = object->RelatedObject1Ptr;
    u32 related_x = related->XCoord;
    u32 related_y = related->YCoord;
    object->ExtraWord60 = related_x;
    object->ExtraWord64 = related_y;
    object->ExtraWord68 = object->ZCoord;

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    call_object_getCoordinatesForPanels_result_sub_80DD784 position =
        call_object_getCoordinatesForPanels_sub_80DD784(panel_x, panel_y);
    object->ExtraWord6c = position.x;
    object->ExtraWord70 = position.y;

    u32 flipped = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flipped, (uintptr_t)object);

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }

    u32 hit_modifier = object->Param1;
    u32 frozen_self_flags = COLLISION_TARGET_TYPE_battleObject_initOnPanelState_80DD784;
    setup_collision_data_reporting_frozen_flags(
        collision, object, object, COLLISION_SELF_TYPE_battleObject_initOnPanelState_80DD784,
        COLLISION_TARGET_TYPE_battleObject_initOnPanelState_80DD784, hit_modifier, &frozen_self_flags);
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    object_per_frame_update(object);
}

/* Entry for other object code, which has no further values to forward to the first update.
 * The caller's collision data is replaced by the object's own before that update. */
void init_battle_object_sub_80DD784(BattleObject *object) {
    set_up_object_on_panel(object);
}

Next battleObject_initOnPanelState_80DD784(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    set_up_object_on_panel(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── objectPerFrameUpdate ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
BattleOverResult check_battle_over(void);
void arrive_and_spawn_effect(BattleObject *object);
u32 update_curve_flight(BattleObject *obj);
ActionTickRecord_sub_80DD8D2 tick_action_and_collision_sub_80DD8D2(BattleObject *object, u32 collision_value);
u32 blink_countdown_update(BattleObject *obj, u32 caller_arg);
u32 present_collision_data(BattleObject *battle_object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* CurAction values (byte offsets into the handler table) */
enum { SWOOP_ARRIVE = 0, SWOOP_CURVE_FLIGHT = 4, SWOOP_COUNTDOWN = 8, SWOOP_BLINK_AWAY = 0xC };

/* Per-frame update of an object that flies onto its panel in a curve: take its collision off the panels, run
 * its current action, advance its sprite and put the collision back. A hit takes its collision region away;
 * the end of the battle destroys it. */
void object_per_frame_update(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }
    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurState = CUR_STATE_DESTROY;
        return;
    }

    switch (object->CurAction) {
    case SWOOP_ARRIVE:
        arrive_and_spawn_effect(object);
        break;
    case SWOOP_CURVE_FLIGHT:
        update_curve_flight(object);
        break;
    case SWOOP_COUNTDOWN:
        tick_action_and_collision_sub_80DD8D2(object, 0);
        break;
    case SWOOP_BLINK_AWAY:
        blink_countdown_update(object, 0);
        break;
    default: /* past the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
    present_collision_data(object);
}

/* objectPerFrameUpdate(r5 = battle object) */
Next objectPerFrameUpdate(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    object_per_frame_update(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectShowAndSpawnEffect_80DD848 ── */
LerpedPos lerp_pos(u32 startX, u32 startY, u32 endX, u32 endY, u32 step, u32 totalSteps);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum { ARRIVAL_LERP_STEP = 0, ARRIVAL_LERP_TOTAL_STEPS = 15, ARRIVAL_EFFECT_PARAMS = 2 };

/* Move the object to its target point, spawn an effect there, and advance to action 4. */
void arrive_and_spawn_effect(BattleObject *object) {
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->Timer = 0;

    /* Position from the movement parameters kept in ExtraVars (step 0 of 15). */
    u32 start_x = object->ExtraWord60;
    u32 start_z = object->ExtraWord68;
    u32 target_x = object->ExtraWord6c;
    LerpedPos position = lerp_pos(start_x, start_z, target_x, 0, ARRIVAL_LERP_STEP, ARRIVAL_LERP_TOTAL_STEPS);
    object->XCoord = position.x;
    object->ZCoord = position.y;

    /* Spawn the effect object at the object's X/Y/Z. */
    spawn_effect_object_0(object->XCoord, object->YCoord, object->ZCoord, ARRIVAL_EFFECT_PARAMS);

    object->CurAction = CUR_ACTION_WAIT_ANIM;
}

/* battle_objectShowAndSpawnEffect_80DD848(r5 = battle object) */
Next battle_objectShowAndSpawnEffect_80DD848(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    arrive_and_spawn_effect(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_curveFlightUpdate ── */
highlight_result highlight_panel(u32 panel, u32 arg1);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
LerpedPos lerp_pos(u32 startX, u32 startY, u32 endX, u32 endY, u32 step, u32 totalSteps);

enum {
    CURVE_FLIGHT_FRAMES = 15,
    LANDED_ANIMATION = 1,
    LANDED_COLLISION_REGION_object_curveFlightUpdate = 1,
    LANDED_ACTION = 8,
    LANDED_ACTION_FRAMES = 30,
    LANDING_SOUND = 0x97
};

/* Advance an object's curved flight by one frame, highlighting the panel it is over.
 * While in flight, X/Z and Y are interpolated along the curve stored in ExtraVars.
 * After the last frame, the object switches to its landed animation and action. */
u32 update_curve_flight(BattleObject *obj) {
    highlight_result highlight = highlight_panel(obj->PanelX, obj->PanelY);

    u32 frame = obj->Timer + 1;
    obj->Timer = frame;

    if (frame > CURVE_FLIGHT_FRAMES) {
        /* Enable collision, play the landing sound and start the next action. */
        obj->CurAnim = LANDED_ANIMATION;
        u32 collision_data =
            set_collision_region_object_setCollisionRegion(obj, LANDED_COLLISION_REGION_object_curveFlightUpdate);
        play_sound_effect(LANDING_SOUND, highlight.nzSource);
        obj->CurAction = LANDED_ACTION;
        obj->Timer = LANDED_ACTION_FRAMES;
        return collision_data;
    }

    /* Horizontal position and height. */
    LerpedPos horizontal =
        lerp_pos(obj->ExtraWord60, obj->ExtraWord68, obj->ExtraWord6c, 0, obj->Timer, CURVE_FLIGHT_FRAMES);
    obj->XCoord = horizontal.x;
    obj->ZCoord = horizontal.y;

    /* Depth position. */
    LerpedPos depth =
        lerp_pos(obj->ExtraWord64, obj->ExtraWord68, obj->ExtraWord70, 0, obj->Timer, CURVE_FLIGHT_FRAMES);
    obj->YCoord = depth.x;
    return depth.y;
}

Next object_curveFlightUpdate(void) {
    u32 savedR6 = R6, savedR7 = R7;
    update_curve_flight(G(BattleObject, R5));
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimerAndAdvanceAction_80DD8D2 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    CLEAR_COLLISION_AT_TIMER = 0x1C, /* timer value at which the hitbox is removed */
    NEXT_ACTION_sub_80DD8D2 = 0xC,
    NEXT_ACTION_TIMERS = 0x14 /* Timer = 0x14, Timer2 = 0 */
};

/* Count down the object's current action. The collision region is cleared when
 * the timer reads 0x1C; when it runs out, the object moves on to action 0xC. */
ActionTickRecord_sub_80DD8D2 tick_action_and_collision_sub_80DD8D2(BattleObject *object, u32 collision_value) {
    ActionTickRecord_sub_80DD8D2 result;

    if (object->Timer == CLEAR_COLLISION_AT_TIMER) {
        clear_collision_region_object_clearCollisionRegion(object);
        collision_value = 0;
    }
    result.collision_value = collision_value;

    result.countdown.timer_before = object->Timer;
    result.countdown.value = result.countdown.timer_before - 1;
    object->Timer = result.countdown.value;

    if (result.countdown.value == 0) {
        object->TimerAndTimer2 = NEXT_ACTION_TIMERS;
        result.countdown.value = NEXT_ACTION_sub_80DD8D2;
        object->CurAction = result.countdown.value;
    }
    return result;
}

Next battleObject_tickTimerAndAdvanceAction_80DD8D2(void) {
    ActionTickRecord_sub_80DD8D2 result = tick_action_and_collision_sub_80DD8D2(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── object_blinkCountdownUpdate ── */
/* Bit of the object header flags that makes the sprite visible. */
#define BLINK_VISIBLE_FLAG 2

/* Tick a blinking object's timer. When it runs out, switch the object to its
 * destroy state; until then, show or hide it according to bit 1 of the timer,
 * so it flickers every two frames. */
u32 blink_countdown_update(BattleObject *obj, u32 caller_arg) {
    u32 result;
    u32 timer_before = obj->Timer;
    u32 timer = timer_before - 1;

    obj->Timer = timer;

    if (timer == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        result = caller_arg;
        return result;
    }

    u32 flags = obj->Flags;
    if (timer & BLINK_VISIBLE_FLAG) {
        flags |= BLINK_VISIBLE_FLAG;
    } else {
        flags &= ~BLINK_VISIBLE_FLAG;
    }
    obj->Flags = flags;

    result = BLINK_VISIBLE_FLAG;
    return result;
}

Next object_blinkCountdownUpdate(void) {
    u32 result = blink_countdown_update(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnBaseInitialized_80DD91A ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object ID of the type-3 battle object spawned here. */
#define SPAWNED_OBJECT_ID_sub_80DD91A 0xC2

/* Spawn type-3 object 0xC2 and, if a slot was free, run the basic battle-object
 * setup on it, with the caller's current object as the related object. */
struct spawn_c2_result spawn_object_c2(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                       BattleObject *caller_object, u32 damage_counter_disabler) {
    /* The spawn takes its position and parameters from the second argument on. */
    SpawnedBattleObject spawned = spawn_type3(SPAWNED_OBJECT_ID_sub_80DD91A, panel_y, element, spawn_z, spawn_params);
    struct spawn_c2_result result;

    result.object = spawned.object;
    result.init_result = panel_x;
    result.third_arg = element;
    result.caller_object = (uintptr_t)caller_object;

    if (result.object != 0) {
        result.init_result = basic_battle_object_initialize(result.object, panel_x, panel_y, element, caller_object,
                                                            damage_counter_disabler);
    }
    return result;
}

/* battleObject_spawnBaseInitialized_80DD91A: the spawn arguments and the caller's object in;
 * new object, initializer result, element and caller's object out. */
Next battleObject_spawnBaseInitialized_80DD91A(void) {
    struct spawn_c2_result result = spawn_object_c2(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R0 = (u32)(uintptr_t)result.object;
    R1 = result.init_result;
    R3 = result.third_arg;
    R5 = result.caller_object;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnBaseInitializedAndSetFlag10_80DD930 ── */
/*
 * battleObject_spawnBaseInitializedAndSetFlag10_80DD930: Proposed name: battleObject_spawnAndSetFlagBit10_80DD930. Spawns a base-initialized battle
 * object and sets bit 0x10 in its header flags.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080DD930-080DD940 THUMB, bn6f asm31.s:88096). Contract: inputs r0 r1 r2 r3 r4 r5 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80DD930_typed) */
static Next L_battleObject_spawnBaseInitializedAndSetFlag10_80DD930(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 080DD930: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080DD932: bl battleObject_spawnBaseInitialized_80DD91A */
    {
        LR = (u32)0x80DD936 | 1u;
        CALL_LEAF(battleObject_spawnBaseInitialized_80DD91A, 0x80DD936);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80DD936);
    }
    /* 080DD936: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080DD938: mov r2, #0x10 */
    r2 = 0x10;
    /* 080DD93A: orr r1, r2 */
    r1 = r1 | r2;
    /* 080DD93C: strb r1, [r0] */
    ST8(r0, r1);
    /* 080DD93E: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80DD930_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    u32 return_address = LR;
    run(L_battleObject_spawnBaseInitializedAndSetFlag10_80DD930);
    LR = return_address;
}

/*
 * battleObject_spawnBaseInitializedAndSetFlag10_80DD930(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6) -> nothing. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_spawnBaseInitializedAndSetFlag10_80DD930(void) {
    sub_80DD930_typed(R0, R1, R2, R3, R4, R5, R6);
    return DONE;
}
