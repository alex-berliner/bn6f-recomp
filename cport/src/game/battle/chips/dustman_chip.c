/*
 * battle/chips/dustman_chip.c
 * The DustMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x18_80BBF0C ── */
u32 battle_init_object_sprite(BattleObject *obj, BattleObject *obj_addr);
void run_current_action_sub_80BBF6E(BattleObject *object, u32 sound_param, u32 effect_param_a, u32 effect_param_b,
                                    bool carry, bool overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of a battle object: run the handler for its current state
 * (init sprite, main behaviour or free), then update its sprite, respecting timestop.
 * The parameters after the object are passed through to the action handler. */
static void update_object_by_state_t1_0x18_80BBF0C(BattleObject *object, u32 sound_param, u32 effect_param_a,
                                                   u32 effect_param_b, bool carry, bool overflow) {
    ObjectHeader *header;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        battle_init_object_sprite(object, object);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_sub_80BBF6E(object, sound_param, effect_param_a, effect_param_b, carry, overflow);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        break; /* no state handler: out of domain */
    }

    header = (ObjectHeader *)object;
    update_sprite_timestop_object_updateSpriteTimestop(header, header, object);
}

/* t1_0x18_80BBF0C(r5 = battle object); r5 is kept, the other registers are those the callees leave */
Next t1_0x18_80BBF0C(void) {
    u32 object_address = R5;
    update_object_by_state_t1_0x18_80BBF0C(G(BattleObject, R5), R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object_address;
    RETURN_TO_CALLER();
}

/* ── battle_stateInitSprite ── */
/* generated prototype of the game function object_setCoordinatesFromPanels, called directly below */
void set_coordinates_from_panels(BattleObject *battleObject_addr);

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    SPRITE_LOAD_FLAGS_battle_stateInitSprite = 0x80,
    BATTLE_OBJECT_SPRITE_CATEGORY = 8,
    BATTLE_OBJECT_SPRITE_INDEX = 0xA,
};

/* Set up a battle object's sprite: place it on its panel, load sprite category 8,
 * index 0xA, start animation 0 with palette 0 and the object's facing, then move the
 * object to its update state. Returns the object's address. */
u32 battle_init_object_sprite(BattleObject *obj, BattleObject *obj_addr) {
    ObjectHeader *header = (ObjectHeader *)obj;

    set_coordinates_from_panels(obj);
    obj->Z16 = 0;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battle_stateInitSprite, BATTLE_OBJECT_SPRITE_CATEGORY,
                                   BATTLE_OBJECT_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* also resets the action, phase and phase-initialized bytes */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return (uintptr_t)obj_addr;
}

/* battle_stateInitSprite(battle object); the object's address is written back unchanged */
Next battle_stateInitSprite(void) {
    u32 result = battle_init_object_sprite(G(BattleObject, R5), G(BattleObject, R5));
    R5 = result;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchType18Action_80BBF6E ── */
void run_countdown_state(BattleObject *object, u32 sound_param);
void update_countdown_action(BattleObject *object);
Sub80BC024Result sub_80BC024_update(BattleObject *obj, bool carry, bool overflow);
void tick_repeating_effect(u32 r3, u32 r4, BattleObject *obj);
void update_linger_then_destroy(BattleObject *object);

/* CurAction is a byte offset into the action handler table. */
enum {
    ACTION_COUNTDOWN_THEN_CHOOSE = 0x0,
    ACTION_COUNTDOWN_COLLECT_OBJECTS = 0x4,
    ACTION_WAIT_TIMER = 0x8,
    ACTION_REPEATING_EFFECT = 0xC,
    ACTION_LINGER_THEN_DESTROY = 0x10
};

/* Run the battle object's handler for its current action.
 * The extra values are handed through to the handlers that use them. */
void run_current_action_sub_80BBF6E(BattleObject *object, u32 sound_param, u32 effect_param_a, u32 effect_param_b,
                                    bool carry, bool overflow) {
    switch (object->CurAction) {
    case ACTION_COUNTDOWN_THEN_CHOOSE:
        run_countdown_state(object, sound_param);
        break;
    case ACTION_COUNTDOWN_COLLECT_OBJECTS:
        update_countdown_action(object);
        break;
    case ACTION_WAIT_TIMER:
        sub_80BC024_update(object, carry, overflow);
        break;
    case ACTION_REPEATING_EFFECT:
        tick_repeating_effect(effect_param_a, effect_param_b, object);
        break;
    case ACTION_LINGER_THEN_DESTROY:
        update_linger_then_destroy(object);
        break;
    default:
        /* past the end of the handler table: not a valid action */
        break;
    }
}

/* battleObject_dispatchType18Action_80BBF6E(r5 = battle object) */
Next battleObject_dispatchType18Action_80BBF6E(void) {
    run_current_action_sub_80BBF6E(G(BattleObject, R5), R2, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_countdownThenChooseAction_80BBF94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_sub_80BBF94;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_sub_80BBF94 call_PlaySoundEffect_sub_80BBF94(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_sub_80BBF94){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_sub_80BBF94(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

#define PANEL_WALKABLE_MASK 0x10010

enum {
    SOUND_STATE_START = 0x94,
    ANIM_STARTUP = 3,
    PHASE_COUNTDOWN_sub_80BBF94 = 4,
    COUNTDOWN_FRAMES_sub_80BBF94 = 10,
    ACTION_PANEL_OK_sub_80BBF94 = 4,
    ACTION_PANEL_BAD_sub_80BBF94 = 0x10
};

/* Object state: on the first frame, play a sound and start a short countdown.
 * When the countdown ends, choose the next action from the panel under the object. */
void run_countdown_state(BattleObject *object, u32 sound_param) {
    if (object->CurPhase == 0) {
        object->CurPhase = PHASE_COUNTDOWN_sub_80BBF94;
        object->CurAnim = ANIM_STARTUP;
        call_PlaySoundEffect_sub_80BBF94(SOUND_STATE_START, sound_param);
        object->Flags |= OBJECT_FLAG_VISIBLE;
        object->TimerAndTimer2 = COUNTDOWN_FRAMES_sub_80BBF94;
        return;
    }

    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left > 0) {
        return;
    }

    u32 walkable_bits =
        call_object_getPanelParameters_sub_80BBF94(object->PanelX, object->PanelY) & PANEL_WALKABLE_MASK;
    object->CurAction =
        walkable_bits == PANEL_WALKABLE_MASK ? ACTION_PANEL_OK_sub_80BBF94 : ACTION_PANEL_BAD_sub_80BBF94;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_countdownThenChooseAction_80BBF94(r5 = battle object, r2 = passed on to PlaySoundEffect) */
Next battleObject_countdownThenChooseAction_80BBF94(void) {
    run_countdown_state(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_countdownCollectObjects_80BBFE8 ── */
u32 collect_standard_object_ids(BattleObject *collector);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    COLLECTOR_COUNTING = 4, /* CurPhase once the countdown runs */
    COLLECTOR_FRAMES = 20,
    COLLECTOR_LOOK_FRAME = 10, /* frames left when it looks for the objects */
    COLLECTOR_NEXT_ACTION = 8,
    COLLECTOR_FOUND_SOUND = 0xAD,
};

/* Counts 20 frames and goes on to the next action. Halfway it lists the standard objects of the battle, keeps
 * their number in Param1, and plays a sound if there are any. */
void update_countdown_action(BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = COLLECTOR_COUNTING;
        object->TimerAndTimer2 = COLLECTOR_FRAMES;
        return;
    }
    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left == COLLECTOR_LOOK_FRAME) {
        object->Param1 = collect_standard_object_ids(object);
        if (object->Param1 != 0) {
            play_sound_effect(COLLECTOR_FOUND_SOUND, 0);
        }
    } else if (frames_left <= 0) {
        object->CurAction = COLLECTOR_NEXT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObject_countdownCollectObjects_80BBFE8(r5 = battle object) */
Next battleObject_countdownCollectObjects_80BBFE8(void) {
    update_countdown_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80BC024 ── */
/* Frame counts of the wait timer. */
enum {
    WAIT_TIMER_FRAMES = 0x22,     /* length of the whole wait */
    STEP_BACK_AT_FRAMES_LEFT = 9, /* frames left when the step-back animation starts */
};

static const u32 sub_80BC024_flag_operands[2][2][2] = {
    {{0, 0}, {0x7FFFFFFF, 1}},
    {{0xFFFFFFFF, 1}, {0x80000000, 0x80000000}},
};

/* Timed animation state of a battle object: start the wait animation for WAIT_TIMER_FRAMES frames,
 * switch to the step-back animation when STEP_BACK_AT_FRAMES_LEFT frames remain, then change to the
 * wait-timer action. */
Sub80BC024Result sub_80BC024_update(BattleObject *obj, bool carry, bool overflow) {
    Sub80BC024Result result;

    result.carry = carry;
    result.overflow = overflow;

    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_WAIT_TIMER;
        obj->TimerAndTimer2 = WAIT_TIMER_FRAMES;
    } else {
        s32 timer = obj->Timer - 1;
        obj->Timer = timer;

        /* the timer comparisons never borrow or overflow */
        result.carry = true;
        result.overflow = false;

        if (timer == STEP_BACK_AT_FRAMES_LEFT) {
            obj->CurAnim = CUR_ANIM_STEP_BACK;
        } else if (timer > 0) {
        } else {
            obj->CurAction = CUR_ACTION_WAIT_TIMER;
            obj->CurPhaseAndPhaseInitialized = 0;
        }
    }

    return result;
}

Next sub_80BC024(void) {
    Sub80BC024Result result = sub_80BC024_update(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_objectTickRepeatingEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 build_kind51_desc(BattleObject *obj, u32 spawnArg);
/* generated wrapper: battle_buildKind51Desc calls its typed function build_kind51_desc directly (C values, no guest registers) */
static inline u32 call_battle_buildKind51Desc(u32 spawnArg, BattleObject *obj) {
    return build_kind51_desc(obj, spawnArg);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_objectTickRepeatingEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

b3_spawn_regs spawn_b3_from_param_slot(BattleObject *battle_obj, u32 r3, u32 r4, u32 entry_r6, u32 entry_r7);
/* generated wrapper: battle_spawnB3FromParamSlot calls its typed function spawn_b3_from_param_slot directly (C values, no guest registers) */
static inline u32 call_battle_spawnB3FromParamSlot(u32 r3, u32 r4, BattleObject *battle_obj) {
    return spawn_b3_from_param_slot(battle_obj, r3, r4, 0, 0).r2;
}

enum {
    REPEAT_INTERVAL = 0x14, /* frames between two repetitions, also the lifetime added per repetition */
    REPEAT_SOUND = 0xFF     /* sound requested with each appearance of the effect */
};

/* Per-frame tick of an object that repeats an effect (Param1 + 1) times, one every
 * REPEAT_INTERVAL frames. Timer counts the total lifetime, Timer2 the time to the next
 * repetition, and Param2 the repetitions spawned after the first phase. */
void tick_repeating_effect(u32 effect_param_a, u32 effect_param_b, BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* First frame: build the effect, play its sound and start both timers. */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        u32 sound_param = call_battle_buildKind51Desc(effect_param_a, obj);
        call_PlaySoundEffect_battle_objectTickRepeatingEffect(REPEAT_SOUND, sound_param);

        obj->Param2 = 0;
        obj->Timer = (obj->Param1 + 1) * REPEAT_INTERVAL;
        obj->Timer2 = REPEAT_INTERVAL;
        return;
    }

    s32 lifetime_left = obj->Timer - 1;
    obj->Timer = lifetime_left;
    if (lifetime_left <= 0) {
        /* Lifetime over: move on to the next action. */
        obj->CurAction = CUR_ACTION_PLAY_ANIM_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    s32 interval_left = obj->Timer2 - 1;
    obj->Timer2 = interval_left;
    if (interval_left > 0) {
        /* Still waiting for the next repetition. */
        return;
    }

    /* Spawn the next repetition and restart the interval. */
    u32 sound_param = call_battle_spawnB3FromParamSlot(effect_param_a, effect_param_b, obj);
    call_PlaySoundEffect_battle_objectTickRepeatingEffect(REPEAT_SOUND, sound_param);

    obj->Param2++;
    obj->Timer2 = REPEAT_INTERVAL;
}

Next battle_objectTickRepeatingEffect(void) {
    tick_repeating_effect(R3, R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80BC0B0 ── */
enum {
    PHASE_START = 0,  /* set up the lingering animation */
    PHASE_LINGER = 4, /* count the timer down, then destroy */
    LINGER_FRAMES = 4 /* frames the object stays in its animation before it is destroyed */
};

/* Battle object update: start a short animation, wait for it to run out,
 * then disable the object's collision and switch it to the destroy state. */
void update_linger_then_destroy(BattleObject *object) {
    if (object->CurPhase == PHASE_START) {
        /* first frame: set up the animation and its timer */
        object->CurPhase = PHASE_LINGER;
        object->CurAnim = CUR_ANIM_DESPAWN;
        object->TimerAndTimer2 = LINGER_FRAMES;
        return;
    }

    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left < 0) {
        object->CollisionDataPtr->Enabled = 0;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* sub_80BC0B0(r5 = battle object) */
Next sub_80BC0B0(void) {
    update_linger_then_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildOnPanel_80BC0DA ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object index of the type 1 battle object spawned here. */
#define SPAWNED_OBJ_INDEX 0x18

/* Spawn a battle object on the given panel as a child of `parent`, sharing its
 * alliance and facing, with the given damage word and collision data.
 * The spawner's position and params are passed straight on to it.
 * Returns the new object, or 0 if none was free. */
BattleObject *spawn_child_object_sub_80BC0DA(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *parent, u32 damage, CollisionData *collisionData) {
    SpawnedBattleObject spawned = spawn_type1(SPAWNED_OBJ_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawned.object != NULL) {

        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->CollisionDataPtr = collisionData;
        collisionData->Enabled = 1; /* mark the first byte of the collision data */
    }
    return spawned.object;
}

/* battleObject_spawnChildOnPanel_80BC0DA(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 *             r5 = parent object, r6 = damage, r7 = collision data) -> r0 = new object */
Next battleObject_spawnChildOnPanel_80BC0DA(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_child_object_sub_80BC0DA(R0, R1, R2, R3, R4, G(BattleObject, R5), R6,
                                                        G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_collectStandardObjectIds ── */
u32 battle_id_is_standard(u32 battle_id);
SetCollisionFlagResult set_collision_flag_8000(BattleObject *object, u32 collisionData, u32 flags2);

/* Write the name id of every standard object in the battle to the collector's extra variables, and flag the collision
 * data of each of them. Returns how many there are. */
u32 collect_standard_object_ids(BattleObject *collector) {
    u32 *ids = &collector->ExtraWord60; /* the list fills the extra variables from here on */
    const BattleObjectListState *battle = (const BattleObjectListState *)eToolkit.BattleStatePtr;
    u32 count = 0;
    for (u32 slot = 0; slot < sizeof(battle->Objects) / sizeof(battle->Objects[0]); slot++) {
        BattleObject *object = battle->Objects[slot];
        if (object != NULL && battle_id_is_standard(object->NameID) != 0) {
            ids[count++] = object->NameID;
            set_collision_flag_8000(object, 0, 0);
        }
    }
    return count;
}

/* battle_collectStandardObjectIds(r5 = battle object) -> r0 = number of ids */
Next battle_collectStandardObjectIds(void) {
    R0 = collect_standard_object_ids(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_buildKind51Desc ── */
LinkedCopyResult spawn_linked_copy(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                   BattleObject *parent, u32 damage);

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline void call_object_getFlip_battle_buildKind51Desc(BattleObject *obj) {
    read_object_flip(obj);
}

/* Spawn a linked copy of the object on its own panel, carrying over its element
 * and damage word, and return the object's Y coordinate.
 * spawnArg is passed through untouched to the spawn routine. */
u32 build_kind51_desc(BattleObject *obj, u32 spawnArg) {
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    spawn_linked_copy(panelX, panelY, element, spawnArg, 1, obj, damage);

    /* The facing is queried, but its value is not part of what is returned. */
    call_object_getFlip_battle_buildKind51Desc(obj);

    /* the whole 32-bit coordinate word that starts at the Y member */
    return *(u32 *)&obj->YFraction;
}

Next battle_buildKind51Desc(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    u32 position = build_kind51_desc(G(BattleObject, R5), R3);
    R2 = position;
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnB3FromParamSlot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_object_b3(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *related,
                    u32 damage_word, u32 extra_word);
typedef struct {
    u32 result;
    u32 spawn_params;
    u32 related;
} call_battle_spawnObjectB3_result;
/* generated wrapper: battle_spawnObjectB3 calls its typed function spawn_object_b3 directly (C values, no guest registers) */
static inline call_battle_spawnObjectB3_result call_battle_spawnObjectB3(u32 panel_x, u32 panel_y, u32 element,
                                                                         u32 spawn_z, u32 spawn_params,
                                                                         BattleObject *related, u32 damage_word,
                                                                         u32 extra_word) {
    u32 result = spawn_object_b3(panel_x, panel_y, element, spawn_z, spawn_params, related, damage_word, extra_word);
    return (call_battle_spawnObjectB3_result){result, spawn_params, (u32)(uintptr_t)related};
}

/* Values the adapter needs back from the typed function. */

/* Spawn a B3 object linked to this battle object, at its panel and with its element.
 * Param2 selects one of the words in the object's extra variables; that word is
 * handed to the new object as its extra word. The two caller values are returned
 * unchanged. */
b3_spawn_regs spawn_b3_from_param_slot(BattleObject *battle_obj, u32 spawn_z, u32 spawn_params, u32 kept_first,
                                       u32 kept_second) {
    u32 slot_word = (&battle_obj->ExtraWord60)[battle_obj->Param2];
    u32 panel_x = battle_obj->PanelX;
    u32 panel_y = battle_obj->PanelY;
    u32 element = battle_obj->Element;
    u32 damage_disabler = battle_obj->DamageAndStaminaDamageCounterDisabler;

    call_battle_spawnObjectB3_result res = call_battle_spawnObjectB3(panel_x, panel_y, element, spawn_z, spawn_params,
                                                                     battle_obj, damage_disabler, slot_word);

    b3_spawn_regs out = {res.result, res.spawn_params, res.related, kept_first, kept_second};
    return out;
}

Next battle_spawnB3FromParamSlot(void) {
    b3_spawn_regs out = spawn_b3_from_param_slot(G(BattleObject, R5), R3, R4, R6, R7);
    R2 = out.r2;
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    R7 = out.r7;
    RETURN_TO_CALLER();
}
