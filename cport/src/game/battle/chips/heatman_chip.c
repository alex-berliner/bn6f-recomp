/*
 * battle/chips/heatman_chip.c
 * The HeatMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x7_80B9078 ── */
/* the handlers of off_80B9090 (typed functions, called directly) */
void init_object_sprite_battleObject_initSpriteAndShadow_80B909C(BattleObject *obj);
void run_current_action_phase(BattleObject *object, const u32 *phase_handlers, u32 sound_param, bool carry,
                              bool overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of the object: run the handler for its current state
 * (battleObject_initSpriteAndShadow_80B909C, battleObject_dispatchCurActionPhase_80B90E4 or object_freeMemory), then let the sprite react
 * to time stop. CurState is stored as a byte offset into the handler table.
 * phase_handlers is the table of action phase handlers for this kind of object. */
static void update_object_t1_0x7_80B9078(BattleObject *object, const u32 *phase_handlers, u32 palette_record,
                                         u32 last_value, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_battleObject_initSpriteAndShadow_80B909C(object);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_phase(object, phase_handlers, 0, false, false);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: the offset is past the handler table or not a multiple of an entry */
        break;
    }

    advance_sprite_timestop((ObjectHeader *)object, (ObjectHeader *)object, object, palette_record, last_value, carry,
                            overflow);
}

/* t1_0x7_80B9078(r5 = object) */
Next t1_0x7_80B9078(void) {
    update_object_t1_0x7_80B9078(G(BattleObject, R5), G(u32, A_off_80B90F8), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndShadow_80B909C ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);

enum {
    OBJECT_SPRITE_LOAD_FLAGS_sub_80B909C = 0x80,
    OBJECT_SPRITE_CATEGORY_sub_80B909C = 8,
    OBJECT_SPRITE_INDEX_sub_80B909C = 1,
    OBJECT_SPAWN_HELPER_GROUP_sub_80B909C = 2,
    OBJECT_SPAWN_HELPER_KIND_sub_80B909C = 1
};

/* Object init: snap to its panel, set up the sprite and its shadow, then advance to the update state. */
void init_object_sprite_battleObject_initSpriteAndShadow_80B909C(BattleObject *obj) {
    set_coordinates_from_panels(obj);
    obj->Z16 = 0; /* on the ground */

    /* Load the sprite with its shadow */
    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_sub_80B909C, OBJECT_SPRITE_CATEGORY_sub_80B909C,
                                   OBJECT_SPRITE_INDEX_sub_80B909C, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);

    /* Start on animation 0, palette 0, flipped to match the object */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    dispatch_spawn_helper(OBJECT_SPAWN_HELPER_GROUP_sub_80B909C, OBJECT_SPAWN_HELPER_KIND_sub_80B909C, 1, obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initSpriteAndShadow_80B909C(void) {
    u32 object = R5;
    init_object_sprite_battleObject_initSpriteAndShadow_80B909C(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurActionPhase_80B90E4 ── */
void fall_if_panel_broken_phase(BattleObject *obj, u32 sound_param);
struct WaitResult_battle_waitPhaseThenSetCurAction wait_phase_then_set_action(BattleObject *object, u32 pass_through,
                                                                              bool carry, bool overflow);
void wait_timer_then_set_action(BattleObject *obj);
ConeAttackResult update_cone_attack_phase(BattleObject *obj);
void delay_then_destroy_battle_objectDelayThenDestroyState(BattleObject *object);

/* CurAction values: byte offsets into the action phase handler table. */
enum {
    PHASE_FALL_IF_PANEL_BROKEN = 0x0,
    PHASE_WAIT_THEN_SET_ACTION_battleObject_dispatchCurActionPhase_80B90E4 = 0x4,
    PHASE_WAIT_TIMER_THEN_SET_ACTION = 0x8,
    PHASE_CONE_ATTACK = 0xC,
    PHASE_DELAY_THEN_DESTROY_battleObject_dispatchCurActionPhase_80B90E4 = 0x10
};

/* Run the handler of the battle object's current action phase. */
void run_current_action_phase(BattleObject *object, const u32 *phase_handlers, u32 sound_param, bool carry,
                              bool overflow) {
    u32 action = object->CurAction;
    u32 handler = phase_handlers[action / sizeof(*phase_handlers)];

    switch (action) {
    case PHASE_FALL_IF_PANEL_BROKEN:
        fall_if_panel_broken_phase(object, sound_param);
        break;
    case PHASE_WAIT_THEN_SET_ACTION_battleObject_dispatchCurActionPhase_80B90E4:
        /* the wait step passes the handler address through */
        wait_phase_then_set_action(object, handler, carry, overflow);
        break;
    case PHASE_WAIT_TIMER_THEN_SET_ACTION:
        wait_timer_then_set_action(object);
        break;
    case PHASE_CONE_ATTACK:
        update_cone_attack_phase(object);
        break;
    case PHASE_DELAY_THEN_DESTROY_battleObject_dispatchCurActionPhase_80B90E4:
        delay_then_destroy_battle_objectDelayThenDestroyState(object);
        break;
    default: /* past the end of the table: never used by the game */
        break;
    }
}

Next battleObject_dispatchCurActionPhase_80B90E4(void) {
    run_current_action_phase(G(BattleObject, R5), G(u32, A_off_80B90F8), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── object_fallIfPanelBrokenPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_object_fallIfPanelBrokenPhase;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_object_fallIfPanelBrokenPhase
call_PlaySoundEffect_object_fallIfPanelBrokenPhase(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_object_fallIfPanelBrokenPhase){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_object_fallIfPanelBrokenPhase(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Panel parameter bits: the object waits on its animation only if both are set. */
#define PANEL_STANDABLE_MASK 0x10010

enum {
    PANEL_FALL_SOUND = 0x94 /* sound effect played when the wait starts */
};

/* Battle object phase for "the panel under me may be broken": on the first frame, set the
 * animation, play the sound and start a short timer. When it expires, check the panel and
 * pick the next action. */
void fall_if_panel_broken_phase(BattleObject *obj, u32 sound_param) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        call_PlaySoundEffect_object_fallIfPanelBrokenPhase(PANEL_FALL_SOUND, sound_param);
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->TimerAndTimer2 = BATTLE_OBJECT_TIMER_PANEL_FALL_WAIT;
        return;
    }

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left > 0) {
        return;
    }

    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 panel_bits =
        call_object_getPanelParameters_object_fallIfPanelBrokenPhase(panel_x, panel_y) & PANEL_STANDABLE_MASK;

    if (panel_bits == PANEL_STANDABLE_MASK) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
    } else {
        obj->CurAction = CUR_ACTION_PLAY_ANIM_WAIT;
    }
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* object_fallIfPanelBrokenPhase(r5 = battle object, r2 = passed to the sound call) */
Next object_fallIfPanelBrokenPhase(void) {
    fall_if_panel_broken_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_waitPhaseThenSetCurAction ── */
enum {
    PHASE_START_WAIT = 4,
    WAIT_FRAMES_battle_waitPhaseThenSetCurAction = 0x1E,
    ACTION_AFTER_WAIT_battle_waitPhaseThenSetCurAction = 8
};

#define U32_SIGN_BIT_battle_waitPhaseThenSetCurAction     0x80000000u
#define S32_MAX_AS_U32_battle_waitPhaseThenSetCurAction   0x7FFFFFFFu
#define U32_ALL_BITS_SET_battle_waitPhaseThenSetCurAction 0xFFFFFFFFu

static void keep_carry_overflow_battle_waitPhaseThenSetCurAction(
    struct WaitResult_battle_waitPhaseThenSetCurAction *result, bool carry, bool overflow) {
    if (overflow) {
        result->cmpLhs =
            carry ? U32_SIGN_BIT_battle_waitPhaseThenSetCurAction : S32_MAX_AS_U32_battle_waitPhaseThenSetCurAction;
        result->cmpRhs = carry ? 1u : U32_ALL_BITS_SET_battle_waitPhaseThenSetCurAction;
    } else {
        result->cmpLhs = 0;
        result->cmpRhs = carry ? 0u : 1u;
    }
}

/* On the first call, start a 30-frame wait. On later calls, count it down and
 * switch the object to its next action once the timer runs out. */
struct WaitResult_battle_waitPhaseThenSetCurAction wait_phase_then_set_action(BattleObject *object, u32 pass_through,
                                                                              bool carry, bool overflow) {
    struct WaitResult_battle_waitPhaseThenSetCurAction result;
    u32 timer;

    /* pass_through comes back unchanged unless the start branch runs */
    result.phaseOut = pass_through;

    if (object->CurPhase == 0) {
        object->CurPhase = PHASE_START_WAIT;
        object->CurAnim = 0;
        object->TimerAndTimer2 = WAIT_FRAMES_battle_waitPhaseThenSetCurAction;
        result.remainingTimer = WAIT_FRAMES_battle_waitPhaseThenSetCurAction;
        result.phaseOut = PHASE_START_WAIT;
        keep_carry_overflow_battle_waitPhaseThenSetCurAction(&result, carry, overflow);
        return result;
    }

    timer = object->Timer;
    object->Timer = timer - 1;
    result.remainingTimer = timer - 1;
    result.cmpLhs = timer;
    result.cmpRhs = 1;

    if (timer <= 1) {
        /* wait is over: change action and restart its phases */
        object->CurAction = ACTION_AFTER_WAIT_battle_waitPhaseThenSetCurAction;
        object->CurPhaseAndPhaseInitialized = 0;
        result.remainingTimer = 0;
    }
    return result;
}

Next battle_waitPhaseThenSetCurAction(void) {
    struct WaitResult_battle_waitPhaseThenSetCurAction result =
        wait_phase_then_set_action(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_objWaitTimerThenSetAction ── */
/* First call: start the wait animation and arm the wait timer.
 * Later calls: count the timer down, and when it runs out switch the object
 * to its next action with the phase reset. */
void wait_timer_then_set_action(BattleObject *obj) {
    s32 timer;

    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_WAIT_TIMER;
        obj->Timer = BATTLE_OBJECT_TIMER_ACTION_WAIT;
        return;
    }

    timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return;
    }

    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_objWaitTimerThenSetAction(r5 = battle object) */
Next battle_objWaitTimerThenSetAction(void) {
    wait_timer_then_set_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_coneAttackPhaseUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 for_each_cone_panel(BattleObject *obj);
typedef struct {
    bool c;
    bool v;
} call_battle_forEachConePanel_result;
/* generated wrapper: battle_forEachConePanel calls its typed function for_each_cone_panel directly (C values, no guest registers) */
static inline call_battle_forEachConePanel_result call_battle_forEachConePanel(BattleObject *obj) {
    u32 result = for_each_cone_panel(obj);
    return (call_battle_forEachConePanel_result){
        (u32)result >= (u32)5, ((((u32)result ^ (u32)5) & ((u32)result ^ ((u32)result - (u32)5))) >> 31) != 0};
}

enum {
    CONE_ATTACK_SETUP_PHASE = 4,
    CONE_ATTACK_WINDUP_ANIM = 0x15,
    CONE_ATTACK_RECOVER_ANIM = 0x10,
    CONE_ATTACK_DURATION = 0x3C,
    CONE_ATTACK_RECOVER_TIME = 0x34,
    CONE_ATTACK_NEXT_ACTION = 0x10
};

/* Cone attack: on the first frame, start the attack animation and process the
 * cone's panels. Afterwards count down, switch to the recovery animation near
 * the end, and move to the next action once the timer runs out. */
ConeAttackResult update_cone_attack_phase(BattleObject *obj) {
    ConeAttackResult result;
    u32 phase = obj->CurPhase;
    u32 timer;

    if (phase == 0) {
        obj->CurPhase = CONE_ATTACK_SETUP_PHASE;
        obj->CurAnim = CONE_ATTACK_WINDUP_ANIM;
        call_battle_forEachConePanel_result panels = call_battle_forEachConePanel(obj);
        obj->Timer = CONE_ATTACK_DURATION;

        result.carry = panels.c;
        result.overflow = panels.v;
        return result;
    }

    timer = obj->Timer - 1;
    obj->Timer = timer;

    /* the timer comparisons always leave C set and V clear */
    result.carry = true;
    result.overflow = false;

    if (timer == CONE_ATTACK_RECOVER_TIME) {
        obj->CurAnim = CONE_ATTACK_RECOVER_ANIM;
    } else if ((s32)timer < 0) {
        obj->CurAction = CONE_ATTACK_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return result;
}

/* battle_coneAttackPhaseUpdate(r5 = battle object) */
Next battle_coneAttackPhaseUpdate(void) {
    u32 kept_r4 = R4, kept_r6 = R6;
    ConeAttackResult result = update_cone_attack_phase(G(BattleObject, R5));
    cpu.c = result.carry;
    cpu.v = result.overflow;
    R4 = kept_r4;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectDelayThenDestroyState ── */
enum {
    TEARDOWN_KIND_DELAY_DESTROY = 2,   /* which teardown handler sub-table to use */
    TEARDOWN_NAME_ID_DELAY_DESTROY = 1 /* name ID of the handler within that sub-table */
};

void teardown_run(u32 kind, u32 slot, u32 entry_r5);

/* Object state: play the despawn animation, wait out a short timer, then tear the object down,
 * disable its collision and move it to the destroy state. */
void delay_then_destroy_battle_objectDelayThenDestroyState(BattleObject *object) {
    if (object->CurPhase == 0) {
        /* first tick: set up the animation and the delay */
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = CUR_ANIM_DESPAWN;
        object->TimerAndTimer2 = BATTLE_OBJECT_TIMER_DELAY_DESTROY;
        return;
    }

    /* still waiting until the timer counts down past zero */
    if (object->Timer-- != 0) {
        return;
    }

    /* delay over: run the object's teardown, then mark it for destruction */
    teardown_run(TEARDOWN_KIND_DELAY_DESTROY, TEARDOWN_NAME_ID_DELAY_DESTROY, (uintptr_t)object);
    object->CollisionDataPtr->Enabled = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_objectDelayThenDestroyState(r5 = battle object) */
Next battle_objectDelayThenDestroyState(void) {
    delay_then_destroy_battle_objectDelayThenDestroyState(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnType7BattleObject ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    OBJ_INDEX_SPAWNED = 7, /* object index handed to the type 1 spawner */
};

/* Spawn battle object #7 for `parent` on the given panel, on the parent's side,
 * with the given damage word and collision data.
 * Returns the new battle object, or 0 if none could be spawned. */
BattleObject *spawn_type7_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                 u32 damage, CollisionData *collision) {
    SpawnedBattleObject spawned = spawn_type1(OBJ_INDEX_SPAWNED, panelY, element, z, params);

    if (spawned.object != NULL) {

        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->CollisionDataPtr = collision;
        collision->Enabled = 1; /* mark the collision data as active */
    }

    return spawned.object;
}

/* spawnType7BattleObject(r0 = panel X, r1 = panel Y, r2 = element, r3 = z,
 *                        r4 = params, r5 = parent, r6 = damage word,
 *                        r7 = collision data) -> r0 = new object or 0 */
Next spawnType7BattleObject(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_type7_object(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_forEachConePanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_forEachConePanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 spawn_on_qualifying_panel(u32 panelX, u32 panelY, BattleObject *obj);

enum {
    CONE_MIDDLE_DISTANCE = 2,   /* columns ahead of the object */
    CONE_FAR_DISTANCE = 3,      /* columns ahead of the object */
    CONE_MIDDLE_HALF_WIDTH = 1, /* rows above and below the object's row */
    CONE_FAR_HALF_WIDTH = 2,    /* rows above and below the object's row */
    CONE_MIDDLE_PANELS = 3,     /* panels in the column two ahead */
    CONE_FAR_PANELS = 5         /* panels in the column three ahead */
};

/* Run battle_spawnEffectOnQualifyingPanel_80B9288 on every panel of the cone in front of the object:
 * 1 panel one column ahead, 3 panels two columns ahead, 5 panels three
 * columns ahead, each column centred on the object's row.
 * The object's position is re-read for every panel.
 * Returns the final row count of the far column. */
u32 for_each_cone_panel(BattleObject *obj) {
    /* column step towards the opponent's side */
    u32 front = call_object_getFrontDirection_battle_forEachConePanel(obj);
    u32 row;

    {
        u32 x = obj->PanelX + front;
        u32 y = obj->PanelY;
        spawn_on_qualifying_panel(x, y, obj);
    }

    for (row = 0; row < CONE_MIDDLE_PANELS; row++) {
        u32 x = obj->PanelX + CONE_MIDDLE_DISTANCE * front;
        u32 y = obj->PanelY - CONE_MIDDLE_HALF_WIDTH + row;
        spawn_on_qualifying_panel(x, y, obj);
    }

    for (row = 0; row < CONE_FAR_PANELS; row++) {
        u32 x = obj->PanelX + CONE_FAR_DISTANCE * front;
        u32 y = obj->PanelY - CONE_FAR_HALF_WIDTH + row;
        spawn_on_qualifying_panel(x, y, obj);
    }

    return row;
}

/* battle_forEachConePanel(r5 = battle object); r4 and r6 are kept as at entry */
Next battle_forEachConePanel(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    for_each_cone_panel(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectOnQualifyingPanel_80B9288 ── */
/* Typed object_getPanelParameters: returns the status flags word of the panel at the
 * given coordinates, or 0 if they are off the field. */
u32 get_panel_parameters(u32 object, u32 extra);

SpawnType3ChildResult spawn_type3_child(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                        BattleObject *parent, u32 damage);

/* Both of these panel-parameter bits must be set for the effect to spawn. */
#define PANEL_REQUIRED_FLAGS 0x10010

enum {
    SPAWN_PARAM_LOW = 4,       /* low byte of the spawn parameter word */
    SPAWN_PARAM_SECOND = 0x1E, /* second byte of the spawn parameter word */
    SPAWN_PARAMS = SPAWN_PARAM_LOW | (SPAWN_PARAM_SECOND << 8)
};

/* If the panel at (panelX, panelY) qualifies, spawn type 3 object 0x26 there, using the element and
 * damage of the battle object `obj`.
 * Always returns panelY; callers do not use the result. */
u32 spawn_on_qualifying_panel(u32 panelX, u32 panelY, BattleObject *obj) {
    u32 panelFlags = get_panel_parameters(panelX, panelY); /* the same object as `obj` */

    if ((panelFlags & PANEL_REQUIRED_FLAGS) == PANEL_REQUIRED_FLAGS) {
        u32 element = obj->Element;
        u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

        spawn_type3_child(panelX, panelY, element, 0, SPAWN_PARAMS, obj, damage);
    }

    return panelY;
}

/* battle_spawnEffectOnQualifyingPanel_80B9288(panel X, panel Y, battle object) */
Next battle_spawnEffectOnQualifyingPanel_80B9288(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    u32 savedR6 = R6;
    spawn_on_qualifying_panel(R0, R1, G(BattleObject, object));
    /* the caller keeps its own values, whatever the spawn code did with them */
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    RETURN_TO_CALLER();
}
