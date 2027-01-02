/*
 * battle/chips/groundman_chip.c
 * The GroundMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x17_80BBB98 ── */
/* the handlers of off_80BBBB0 (typed functions, called directly) */
void init_battle_object_sub_80BBBBC(BattleObject *obj);
void run_object_action_battleObject_dispatchActionTable_80BBC04(BattleObject *object, u32 sound_param);
UnscalableResult release_battle_object_memory(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Object type 1, index 0x17: run the handler for the object's current state, then
 * update its sprite (which respects timestop). The palette record, last value,
 * carry and overflow are handed on to the sprite update. */
static void update_t1_object_0x17(BattleObject *object, u32 palette_record, u32 last_value, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_sub_80BBBBC(object);
        break;
    case CUR_STATE_UPDATE:
        run_object_action_battleObject_dispatchActionTable_80BBC04(object, 0);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: not an entry of the state handler table */
        break;
    }
    advance_sprite_timestop((ObjectHeader *)object, (ObjectHeader *)object, object, palette_record, last_value, carry,
                            overflow);
}

/* t1_0x17_80BBB98(battle object in R5) */
Next t1_0x17_80BBB98(void) {
    update_t1_object_0x17(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelSpriteAndState_80BBBBC ── */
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
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initPanelSpriteAndState_80BBBBC = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initPanelSpriteAndState_80BBBBC = 8,
    OBJECT_SPRITE_INDEX_battleObject_initPanelSpriteAndState_80BBBBC = 9,
    SPAWN_HELPER_GROUP = 2,
    SPAWN_HELPER_KIND = 9,
    SPAWN_HELPER_ARG = 1
};

/* Init state of a battle object: put it on its panel, set up its sprite (with shadow, animation 0,
 * palette 0, facing its side), run the common object setup and switch to the update state. */
void init_battle_object_sub_80BBBBC(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;

    /* load the object's sprite */
    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initPanelSpriteAndState_80BBBBC,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initPanelSpriteAndState_80BBBBC,
                                   OBJECT_SPRITE_INDEX_battleObject_initPanelSpriteAndState_80BBBBC, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* start on animation 0 */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_palette(0, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    dispatch_spawn_helper(SPAWN_HELPER_GROUP, SPAWN_HELPER_KIND, SPAWN_HELPER_ARG, obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initPanelSpriteAndState_80BBBBC(r5 = battle object) */
Next battleObject_initPanelSpriteAndState_80BBBBC(void) {
    u32 object = R5;
    init_battle_object_sub_80BBBBC(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchActionTable_80BBC04 ── */
HoverResult hover_phase(BattleObject *object, u32 soundParam);
void step_back(BattleObject *obj, u32 sound_param);
SlidePhaseResult slide_to_own_panel(BattleObject *obj);
EarthquakeResult earthquake_attack_step(BattleObject *battle_object, u32 r2_in);
void update_timed_self_destruct(BattleObject *object);

/* CurAction values: byte offsets into the handler table off_80BBC18. */
enum {
    ACTION_HOVER = 0x0,
    ACTION_STEP_BACK = 0x4,
    ACTION_SLIDE_TO_OWN_PANEL = 0x8,
    ACTION_EARTHQUAKE_ATTACK = 0xC,
    ACTION_TIMED_SELF_DESTRUCT_battleObject_dispatchActionTable_80BBC04 = 0x10
};

/* Run the object's current action: hover, step back, slide to own panel,
 * earthquake attack or timed self-destruct. */
void run_object_action_battleObject_dispatchActionTable_80BBC04(BattleObject *object, u32 sound_param) {
    u32 action = object->CurAction;

    switch (action) {
    case ACTION_HOVER:
        hover_phase(object, sound_param);
        break;
    case ACTION_STEP_BACK:
        step_back(object, sound_param);
        break;
    case ACTION_SLIDE_TO_OWN_PANEL:
        slide_to_own_panel(object);
        break;
    case ACTION_EARTHQUAKE_ATTACK:
        earthquake_attack_step(object, sound_param);
        break;
    case ACTION_TIMED_SELF_DESTRUCT_battleObject_dispatchActionTable_80BBC04:
        update_timed_self_destruct(object);
        break;
    default:
        /* past the end of the handler table: not a valid action */
        break;
    }
}

/* battleObject_dispatchActionTable_80BBC04(r5 = battle object, r2 = sound parameter);
 * results are whatever the handler leaves. */
Next battleObject_dispatchActionTable_80BBC04(void) {
    run_object_action_battleObject_dispatchActionTable_80BBC04(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── objectHoverPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_objectHoverPhase;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_objectHoverPhase call_PlaySoundEffect_objectHoverPhase(u32 sound_id,
                                                                                                 u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_objectHoverPhase){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_objectHoverPhase(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

#define HOVER_SOUND          0x94
#define HOVER_ANIM           3
#define HOVER_PHASE_ACTIVE   4
#define HOVER_FRAMES         9
#define HOVER_PANEL_FLAGS    0x10010
#define ACTION_ON_FULL_MATCH 4
#define ACTION_OTHERWISE     0x10

/* The two values the phase leaves behind, plus the carry and overflow the caller sees.
 * The negative and zero flags follow timerLeft. */

/* Hover in place for a few frames, then choose the next action from the panel below. */
HoverResult hover_phase(BattleObject *object, u32 soundParam) {
    HoverResult result;

    if (object->CurPhase == 0) {
        /* First frame: set up the animation, sound and hover timer. */
        object->CurPhase = HOVER_PHASE_ACTIVE;
        object->CurAnim = HOVER_ANIM;
        call_PlaySoundEffect_result_objectHoverPhase sound =
            call_PlaySoundEffect_objectHoverPhase(HOVER_SOUND, soundParam);
        object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;
        object->TimerAndTimer2 = HOVER_FRAMES;

        result.carry = sound.c;
        result.overflow = sound.v;
        return result;
    }

    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;

    if (timer > 1) {
        /* Still hovering. */
        result.carry = true;
        result.overflow = false;
        return result;
    }

    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 matched = call_object_getPanelParameters_objectHoverPhase(panelX, panelY) & HOVER_PANEL_FLAGS;

    if (matched == HOVER_PANEL_FLAGS) {
        object->CurAction = ACTION_ON_FULL_MATCH;
    } else {
        object->CurAction = ACTION_OTHERWISE;
    }
    object->CurPhaseAndPhaseInitialized = 0;

    result.carry = matched >= HOVER_PANEL_FLAGS;
    result.overflow = false;
    return result;
}

Next objectHoverPhase(void) {
    HoverResult result = hover_phase(G(BattleObject, R5), R2);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_objectStepBack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_objectStepBack(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* The step-back animation is a countdown of STEPBACK_FRAMES. The object only
 * slides while the timer is inside the move window. */
enum {
    STEPBACK_FRAMES = 0x28,
    STEPBACK_MOVE_FIRST = 0x19,
    STEPBACK_MOVE_LAST = 0x0A,
    STEPBACK_LAND_TIME = 0x19, /* time left when the landing pose and sound start */
    STEPBACK_SPEED = 0x8000,   /* X units per frame */
    STEPBACK_LAND_SOUND = 0xE6 /* sound effect played with the landing pose */
};

/* Make a battle object hop one step back, away from the direction it faces. */
void step_back(BattleObject *obj, u32 sound_param) {
    u16 time_left;
    s32 timer;

    if (obj->CurPhase == 0) {
        /* First frame: set the backwards velocity and start the countdown */
        u32 front_direction;

        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = 0;
        front_direction = call_object_getFrontDirection_battle_objectStepBack(obj);
        obj->XVelocity = (0u - front_direction) * STEPBACK_SPEED;
        obj->TimerAndTimer2 = STEPBACK_FRAMES;
        return;
    }

    time_left = obj->Timer;
    if (time_left <= STEPBACK_MOVE_FIRST && time_left >= STEPBACK_MOVE_LAST) {
        obj->XCoord += obj->XVelocity;
    }

    timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == STEPBACK_LAND_TIME) {
        obj->CurAnim = CUR_ANIM_STEP_BACK;
        play_sound_effect(STEPBACK_LAND_SOUND, sound_param);
    } else if (timer <= 0) {
        /* Countdown over: move on to the delay-wait action and reset the phase */
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_objectStepBack(r5 = battle object, r2 = passed on to the sound effect) */
Next battle_objectStepBack(void) {
    step_back(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_slideToOwnPanelPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 effect_x, effect_y, effect_z;
} call_battle_slideToOwnPanelSetup_result;
SlideSetup slide_to_own_panel_setup(BattleObject *obj);
/* generated wrapper: battle_slideToOwnPanelSetup calls its typed function slide_to_own_panel_setup directly (C values, no guest registers) */
static inline call_battle_slideToOwnPanelSetup_result call_battle_slideToOwnPanelSetup(u32 r5) {
    SlideSetup result = slide_to_own_panel_setup(G(BattleObject, r5));
    return (call_battle_slideToOwnPanelSetup_result){result.division_remainder, result.panel_width,
                                                     result.division_magnitude};
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
LinkedChildSpawn_80E7896 spawn_linked_child_80E7896(u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
u32 set_panels_from_object(BattleObject *obj);
void spawn_own_panel_attack_region(BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* Sound played when the slide starts */
#define SOUND_SLIDE_TO_OWN_PANEL (0xC1 + 0xFF)

/* CurAction values the slide hands over to */
enum {
    ACTION_AFTER_SLIDE_TIMEOUT = 0x0C, /* timer ran out while on a valid panel */
    ACTION_AFTER_SLIDE_BLOCKED = 0x10  /* current panel fails the side's check */
};

/* Parameter word of the effect object spawned when the slide starts */
enum { SLIDE_EFFECT_PARAMS = 1 };

/* Battle object phase that slides the object back toward its own side's panels. */
SlidePhaseResult slide_to_own_panel(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* First frame: set up the slide, play its sound and start the effect */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_PANEL_MOVE;

        call_battle_slideToOwnPanelSetup_result setup = call_battle_slideToOwnPanelSetup((uintptr_t)obj);
        play_sound_effect(SOUND_SLIDE_TO_OWN_PANEL, setup.effect_y);
        LinkedChildSpawn_80E7896 effect =
            spawn_linked_child_80E7896(setup.effect_x, setup.effect_y, setup.effect_z, SLIDE_EFFECT_PARAMS, obj);
        u32 effect_address = (uintptr_t)effect.spawned.object;
        obj->ExtraWord60 = effect_address;

        /* no caller reads the flags of this frame */
        return (SlidePhaseResult){effect_address, effect_address, 0, 0};
    }

    /* Move horizontally and update which panel the object is on */
    u32 old_panel_x = obj->PanelX;
    obj->XCoord = obj->XVelocity + obj->XCoord;
    set_panels_from_object(obj);

    /* Entering a new column spawns the attack region there */
    if (obj->PanelX != old_panel_x) {
        spawn_own_panel_attack_region(obj);
    }

    /* Check the current panel against this alliance's pair of panel flag masks */
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    const Rec_byte_80BBD50 *masks = &byte_80BBD50[obj->Alliance];
    PanelCheckResult_object_checkPanelParameters panel =
        check_panel_flags(panel_x, panel_y, masks->unk_00, masks->unk_04);

    if (panel.result == 0) {
        obj->CurAction = ACTION_AFTER_SLIDE_BLOCKED;
        obj->CurPhaseAndPhaseInitialized = 0;
        return (SlidePhaseResult){0, 0, panel.cmp_lhs, panel.cmp_rhs};
    }

    /* Count down the slide */
    u32 timer = obj->Timer;
    u32 time_left = timer - 1;
    obj->Timer = time_left;

    if ((s32)time_left > 0) {
        return (SlidePhaseResult){time_left, time_left, timer, 1};
    }

    obj->CurAction = ACTION_AFTER_SLIDE_TIMEOUT;
    obj->CurPhaseAndPhaseInitialized = 0;
    return (SlidePhaseResult){0, 0, timer, 1};
}

Next battle_slideToOwnPanelPhase(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    slide_to_own_panel(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_earthquakeAttackUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_earthquakeAttackUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_battle_earthquakeAttackUpdate(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

void relocate_to_random_filtered_panel(BattleObject *object);

/* battle_earthquakeAttackUpdate: 080BBD60-080BBDAC THUMB, bn6f asm31.s:9049
 *
 * Runs the earthquake attack of a battle object. The first frame (phase 0)
 * starts the attack: waiting phase, attack timer, quake sound and screen
 * shake. Each frame the timer counts down. When it runs out the attack ends.
 * Otherwise a second counter counts down, and when it runs out the object
 * relocates to a random filtered panel and the counter is reloaded. */

enum {
    EARTHQUAKE_FRAMES = 0x96,
    RELOCATE_INTERVAL_FRAMES = 0x19,
    EARTHQUAKE_SOUND = 0xE5,
    EARTHQUAKE_SHAKE_MAGNITUDE = 2,
    /* action taken when the quake is over; specific to this object's action table,
     * so the shared play-animation name is not assumed */
    ACTION_AFTER_EARTHQUAKE = 0x10
};

/* operand pairs whose sum produces the wanted carry and overflow */
#define ADDEND_CARRY_AND_OVERFLOW_battle_earthquakeAttackUpdate 0x80000000u
#define ADDEND_CARRY_ONLY                                       0xFFFFFFFFu
#define ADDEND_OVERFLOW_ONLY_battle_earthquakeAttackUpdate      0x40000000u

static void carry_overflow_operands_battle_earthquakeAttackUpdate(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry) {
        if (overflow) {
            *a = ADDEND_CARRY_AND_OVERFLOW_battle_earthquakeAttackUpdate;
            *b = ADDEND_CARRY_AND_OVERFLOW_battle_earthquakeAttackUpdate;
        } else {
            *a = ADDEND_CARRY_ONLY;
            *b = 1;
        }
    } else {
        if (overflow) {
            *a = ADDEND_OVERFLOW_ONLY_battle_earthquakeAttackUpdate;
            *b = ADDEND_OVERFLOW_ONLY_battle_earthquakeAttackUpdate;
        } else {
            *a = 0;
            *b = 0;
        }
    }
}

static EarthquakeResult earthquake_result(bool carry, bool overflow) {
    EarthquakeResult res;
    carry_overflow_operands_battle_earthquakeAttackUpdate(carry, overflow, &res.carry_a, &res.carry_b);
    return res;
}

EarthquakeResult earthquake_attack_step(BattleObject *battle_object, u32 sound_param) {
    u32 timer;
    u32 relocate_timer;

    /* First frame: start the attack. */
    if (battle_object->CurPhase == 0) {
        battle_object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        battle_object->Timer = EARTHQUAKE_FRAMES;
        battle_object->Timer2 = 0;
        battle_object->ExtraWord64 = 0;
        battle_object->ExtraWord68 = 0;
        call_PlaySoundEffect_battle_earthquakeAttackUpdate(EARTHQUAKE_SOUND, sound_param);
        call_camera_initShakeEffect_80302a8_battle_earthquakeAttackUpdate(EARTHQUAKE_SHAKE_MAGNITUDE,
                                                                          battle_object->Timer);
    }

    /* Count the main timer down. When it reaches zero, end the attack. */
    timer = battle_object->Timer;
    battle_object->Timer = timer - 1;
    if (timer <= 1) {
        battle_object->CurAction = ACTION_AFTER_EARTHQUAKE;
        battle_object->CurPhaseAndPhaseInitialized = 0;
        return earthquake_result(timer != 0, false);
    }

    /* Count the second timer down. While it is still positive, we are done. */
    relocate_timer = battle_object->Timer2;
    battle_object->Timer2 = relocate_timer - 1;
    if (relocate_timer > 1) {
        return earthquake_result(true, false);
    }

    /* Second timer ran out: move to a new panel and reload it. */
    relocate_to_random_filtered_panel(battle_object);
    battle_object->Timer2 = RELOCATE_INTERVAL_FRAMES;
    return earthquake_result(false, false);
}

/* Entry point: the battle object and the argument passed on to PlaySoundEffect. */
Next battle_earthquakeAttackUpdate(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    earthquake_attack_step(G(BattleObject, object), R2);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectTimedSelfDestructUpdate ── */
SetWordResult request_object_despawn(BattleObject *object, u32 previousValue);
void teardown_run(u32 kind, u32 slot, u32 entry_r5);

enum {
    SELF_DESTRUCT_PHASE_COUNTDOWN_battle_objectTimedSelfDestructUpdate = 4,
    SELF_DESTRUCT_ANIM_battle_objectTimedSelfDestructUpdate = 4,
    SELF_DESTRUCT_FRAMES = 4,
    SELF_DESTRUCT_TEARDOWN_KIND = 2,
    SELF_DESTRUCT_TEARDOWN_SLOT = 9
};

/* Update for an object that destroys itself when its timer runs out. The first tick starts the animation and the
 * countdown, and asks the object it holds, if any, to go too. */
void update_timed_self_destruct(BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = SELF_DESTRUCT_PHASE_COUNTDOWN_battle_objectTimedSelfDestructUpdate;
        object->CurAnim = SELF_DESTRUCT_ANIM_battle_objectTimedSelfDestructUpdate;
        object->TimerAndTimer2 = SELF_DESTRUCT_FRAMES;
        BattleObject *held = (BattleObject *)(uintptr_t)object->ExtraWord60; /* other kinds keep a number here */
        if (held != NULL) {
            request_object_despawn(held, 0);
        }
        return;
    }

    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left >= 0) {
        return;
    }

    teardown_run(SELF_DESTRUCT_TEARDOWN_KIND, SELF_DESTRUCT_TEARDOWN_SLOT, (uintptr_t)object);
    object->CollisionDataPtr->Enabled = 0;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_objectTimedSelfDestructUpdate(r5 = battle object) */
Next battle_objectTimedSelfDestructUpdate(void) {
    u32 object = R5;
    update_timed_self_destruct(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_setupSpawnedType17Object ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_INDEX_battle_setupSpawnedType17Object = 0x17 /* type-1 object that this function spawns */
};

/* Spawn type-1 object #0x17 and set it up at (panelX, panelY) as a child of `owner`,
 * with the given damage word and collision data. Returns the object, or 0 if the spawn failed. */
BattleObject *setup_spawned_type17_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *owner,
                                          u32 damage, CollisionData *collision) {
    SpawnedBattleObject spawn =
        spawn_type1(CHILD_OBJECT_INDEX_battle_setupSpawnedType17Object, panelY, element, z, params);

    if (spawn.object != NULL) {
        /* spawn_type1 returns the object's address as a number */
        BattleObject *object = spawn.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = owner;
        /* face the same way and fight on the same side as the owner */
        object->AllianceAndDirectionFlip = owner->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->CollisionDataPtr = collision;
        collision->Enabled = 1;
    }
    return spawn.object;
}

/* battle_setupSpawnedType17Object(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = params,
 *                                 r5 = owner, r6 = damage word, r7 = collision data)
 * -> r0 = object, or 0 if none */
Next battle_setupSpawnedType17Object(void) {
    u32 owner = R5;
    R0 = (u32)(uintptr_t)setup_spawned_type17_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(CollisionData, R7));
    R5 = owner;
    RETURN_TO_CALLER();
}

/* ── battle_slideToOwnPanelSetup ── */
FrontDirection front_direction_of(BattleObject *obj);

#define PANEL_WIDTH_FIXED (0x28 << 16) /* 40 pixels, 16.16 fixed point */
#define SLIDE_SPEED       0x80000      /* 8 pixels per frame, 16.16 fixed point */

enum {
    TARGET_COLUMN_ALLIANCE_0 = 6, /* panel column an alliance 0 object slides toward */
    TARGET_COLUMN_ALLIANCE_1 = 1  /* panel column for the other alliance */
};

/* What the setup leaves for its caller besides the object's fields. */

/* Start a slide toward the column at the far end of the opposing side: set the
 * X velocity in the facing direction and the timer to the number of frames the
 * trip takes. */
SlideSetup slide_to_own_panel_setup(BattleObject *obj) {
    u32 direction = front_direction_of(obj).facing_multiplier;
    obj->XVelocity = direction * SLIDE_SPEED;

    s32 targetX = TARGET_COLUMN_ALLIANCE_0;
    if (obj->Alliance != 0) {
        targetX = TARGET_COLUMN_ALLIANCE_1;
    }

    s32 columns = targetX - obj->PanelX;
    if (columns < 0) {
        columns = -columns;
    }

    u32 distance = columns * PANEL_WIDTH_FIXED;
    BiosDivision frames = bios_divide(distance, SLIDE_SPEED);
    obj->Timer = frames.quotient;

    return (SlideSetup){frames.remainder, PANEL_WIDTH_FIXED, frames.magnitude};
}

/* battle_slideToOwnPanelSetup(r5 = battle object) -> r1, r2, r3 (r1 and r3 as BIOS Div leaves them) */
Next battle_slideToOwnPanelSetup(void) {
    SlideSetup setup = slide_to_own_panel_setup(G(BattleObject, R5));
    R1 = setup.division_remainder;
    R2 = setup.panel_width;
    R3 = setup.division_magnitude;
    RETURN_TO_CALLER();
}

/* ── battle_spawnOwnPanelAttackRegion ── */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

/* Collision parameters for the region, passed through to the spawner */
#define OWN_PANEL_REGION_FLAGS 0x15050A01 /* meaning of the individual bytes not identified */
#define OWN_PANEL_REGION_PARAM 3          /* last argument of the spawner */

/* Spawn a dimming attack's collision region on the panel the object is standing on,
 * carrying the object's element and damage. */
void spawn_own_panel_attack_region(BattleObject *object) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;
    /* damage and stamina damage counter disabler, read as one word */
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    spawn_dimming_region(panel_x, panel_y, element, 0, OWN_PANEL_REGION_FLAGS, object, damage, OWN_PANEL_REGION_PARAM);
}

/* battle_spawnOwnPanelAttackRegion(r5 = battle object); r4, r5, r6, r7 preserved */
Next battle_spawnOwnPanelAttackRegion(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_own_panel_attack_region(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_relocateToRandomFilteredPanel ── */
PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG_battle_relocateToRandomFilteredPanel(void) {
    return step_positive_rng().value;
}

u32 get_other_panels_filtered(u32 required, u32 forbidden, BattleObject *object, u8 *panel_list);
AttackSpawnResult_object_spawnAttackObject spawn_attack_object_object_spawnAttackObject(u32 panelX, u32 panelY,
                                                                                        u32 element, u32 arg3, u32 arg4,
                                                                                        BattleObject *parent,
                                                                                        u32 damage);

/* battle_relocateToRandomFilteredPanel (0x080BBE58): the object moves to the panel stored in its
 * ExtraVars, the panels its alliance may use are collected, and if any exist its attack is spawned
 * on one of them chosen at random. The object's own panel is then put back. */

enum {
    PACKED_PANEL_X_MASK = 0x7,      /* panel list byte: column in the low bits */
    PACKED_PANEL_Y_SHIFT = 4,       /* panel list byte: row in the high nibble */
    SPAWNED_ATTACK_PARAMS = 0x1010A /* parameter word given to the spawned attack object */
};

/* Fills panel_list with the panels this object may move to. Tries the alliance's primary
 * table first, then its fallback table. Returns how many panels were found. */
static u32 collect_candidate_panels(BattleObject *object, u8 *panel_list) {
    u32 alliance = object->Alliance;

    const Rec_off_80BBEE0 *primary = &off_80BBEE0[alliance];
    u32 count = get_other_panels_filtered(primary->unk_00, primary->unk_04, object, panel_list);
    if (count != 0) {
        return count;
    }

    const Rec_byte_80BBEF4 *fallback = &byte_80BBEF4[alliance];
    return get_other_panels_filtered(fallback->unk_00, fallback->unk_04, object, panel_list);
}

/* Picks one panel from panel_list at random and spawns the attack there. */
static void spawn_attack_on_random_panel(BattleObject *object, u8 *panel_list, u32 panel_count) {
    s32 roll = call_GetPositiveSignedRNG_battle_relocateToRandomFilteredPanel();
    /* BIOS Div(roll, count): the remainder is the index into the list */
    u32 index = roll % (s32)panel_count;

    u8 packed = panel_list[index];
    u32 panel_x = packed & PACKED_PANEL_X_MASK;
    u32 panel_y = packed >> PACKED_PANEL_Y_SHIFT;
    object->ExtraWord64 = panel_x;
    object->ExtraWord68 = panel_y;

    spawn_attack_object_object_spawnAttackObject(panel_x, panel_y, object->Element, 0, SPAWNED_ATTACK_PARAMS, object,
                                                 object->DamageAndStaminaDamageCounterDisabler);
}

enum { PANEL_LIST_SIZE_battle_relocateToRandomFilteredPanel = 0x28 }; /* bytes the original keeps on the stack for it */

void relocate_to_random_filtered_panel(BattleObject *object) {
    _Alignas(u32) u8 panel_list[PANEL_LIST_SIZE_battle_relocateToRandomFilteredPanel];

    /* Remember the object's own panel so it can be put back afterwards */
    u8 saved_x = object->PanelX;
    u8 saved_y = object->PanelY;

    /* Move the object to the panel held in its ExtraVars */
    u32 target_x = object->ExtraWord64;
    u32 target_y = object->ExtraWord68;
    object->PanelX = target_x;
    object->PanelY = target_y;

    /* No candidate panel: nothing spawns */
    u32 count = collect_candidate_panels(object, panel_list);
    if (count != 0) {
        spawn_attack_on_random_panel(object, panel_list, count);
    }

    object->PanelX = saved_x;
    object->PanelY = saved_y;
}

/* battle_relocateToRandomFilteredPanel(r5 = object) */
Next battle_relocateToRandomFilteredPanel(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7; /* the callees leave these changed */
    relocate_to_random_filtered_panel(G(BattleObject, object));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}
