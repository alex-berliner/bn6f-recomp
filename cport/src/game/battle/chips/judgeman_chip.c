/*
 * battle/chips/judgeman_chip.c
 * The JudgeMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0xf_80BA708 ── */
void load_object_sprite_battle_stateLoadObjectSprite(BattleObject *object);
void run_current_action_sub_80BA772(BattleObject *object, u32 passed_y, u32 passed_z);
UnscalableResult release_battle_object_memory(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of a battle object: run the handler for its current state
 * (load sprite, run the current action, or free the object), then update its sprite for timestop.
 * passedY and passedZ are handed on to the current action handler. */
static void update_battle_object_t1_0xf_80BA708(BattleObject *object, u32 passedY, u32 passedZ) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        load_object_sprite_battle_stateLoadObjectSprite(object);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_sub_80BA772(object, passedY, passedZ);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        break; /* past the table: out of domain */
    }
    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
}

/* t1_0xf_80BA708(r5 = battle object) */
Next t1_0xf_80BA708(void) {
    u32 object = R5;
    update_battle_object_t1_0xf_80BA708(G(BattleObject, object), R2, R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_stateLoadObjectSprite ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    OBJECT_SPRITE_CATEGORY_battle_stateLoadObjectSprite = 8,
    OBJECT_SPRITE_INDEX_battle_stateLoadObjectSprite = 0xF,
    OBJECT_SPRITE_LOAD_FLAGS_battle_stateLoadObjectSprite = 0x80,
};

/* Battle object init state: place the object on its panel, load its sprite (category 8, index 0xF)
 * with a shadow, start animation 0 with palette 0, face it the right way and switch to the update
 * state. */
void load_object_sprite_battle_stateLoadObjectSprite(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    set_coordinates_from_panels(object);
    object->Z16 = 0;

    /* The last three arguments are only handed back in results that are not used here. */
    sprite_decompress_temp(OBJECT_SPRITE_CATEGORY_battle_stateLoadObjectSprite,
                           OBJECT_SPRITE_INDEX_battle_stateLoadObjectSprite);
    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battle_stateLoadObjectSprite,
                                   OBJECT_SPRITE_CATEGORY_battle_stateLoadObjectSprite,
                                   OBJECT_SPRITE_INDEX_battle_stateLoadObjectSprite, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_palette(0, header);
    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_stateLoadObjectSprite(r5 = battle object) */
Next battle_stateLoadObjectSprite(void) {
    u32 object = R5;
    load_object_sprite_battle_stateLoadObjectSprite(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurActionHandler_80BA772 ── */
void check_panel_phase(BattleObject *object, u32 sound_param);
void wait_frames(BattleObject *obj);
void obj_phase4_anim6_wait15(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *obj);
struct open_panel_plan plan_open_panel_attack(BattleObject *object);
void timed_wait(BattleObject *obj);
void update_panel_claim_step(BattleObject *obj);
void anim4_then_destroy(BattleObject *obj);

/* Byte offsets into the action handler table, as stored in CurAction. */
enum {
    ACTION_CHECK_PANEL_battleObject_dispatchCurActionHandler_80BA772 = 0x0,
    ACTION_WAIT_FRAMES = 0x4,
    ACTION_PHASE4_ANIM6_WAIT = 0x8,
    ACTION_PLAN_OPEN_PANEL_ATTACK = 0xC,
    ACTION_TIMED_WAIT_battleObject_dispatchCurActionHandler_80BA772 = 0x10,
    ACTION_CLAIM_PANEL_STEP = 0x14,
    ACTION_ANIM4_THEN_DESTROY = 0x18
};

/* Run the current action of a battle object. CurAction is a byte offset into the
 * handler table, always a whole number of table entries. Some handlers also take
 * the handler's own address or the two values this function was entered with. */
void run_current_action_sub_80BA772(BattleObject *object, u32 passed_y, u32 passed_z) {
    u32 action = object->CurAction;
    u32 handler = off_80BA784[action / sizeof(off_80BA784[0])];

    switch (action) {
    case ACTION_CHECK_PANEL_battleObject_dispatchCurActionHandler_80BA772:
        check_panel_phase(object, passed_y);
        break;
    case ACTION_WAIT_FRAMES:
        wait_frames(object);
        break;
    case ACTION_PHASE4_ANIM6_WAIT:
        obj_phase4_anim6_wait15(handler, passed_y, passed_z, object);
        break;
    case ACTION_PLAN_OPEN_PANEL_ATTACK:
        plan_open_panel_attack(object);
        break;
    case ACTION_TIMED_WAIT_battleObject_dispatchCurActionHandler_80BA772:
        timed_wait(object);
        break;
    case ACTION_CLAIM_PANEL_STEP:
        update_panel_claim_step(object);
        break;
    case ACTION_ANIM4_THEN_DESTROY:
        anim4_then_destroy(object);
        break;
    default:
        break; /* past the end of the table: never happens */
    }
}

/* battleObject_dispatchCurActionHandler_80BA772(r5 = battle object); r5 is kept */
Next battleObject_dispatchCurActionHandler_80BA772(void) {
    u32 object = R5;
    run_current_action_sub_80BA772(G(BattleObject, object), R2, R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_phaseCheckPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_phaseCheckPanel;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_phaseCheckPanel call_PlaySoundEffect_battle_phaseCheckPanel(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_phaseCheckPanel){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_phaseCheckPanel(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

#define CHECK_PANEL_SOUND       0x94 /* sound effect played when the phase starts */
#define CHECK_PANEL_ANIM        3    /* animation shown while waiting */
#define CHECK_PANEL_WAIT_FRAMES 2
#define CHECK_PANEL_PHASE_WAIT  4
#define CHECK_PANEL_REQUIRED    0x10010 /* panel parameter bits that must all be set */
#define CHECK_PANEL_ACTION_PASS 4
#define CHECK_PANEL_ACTION_FAIL 0x18

/* Battle object phase: play a sound and wait briefly, then choose the next
 * action depending on the panel the object is on. */
void check_panel_phase(BattleObject *object, u32 sound_param) {
    u32 phase = object->CurPhase;
    s32 timer;
    u32 panel_flags, action;

    if (phase == 0) {
        /* First frame: set up the animation, sound and wait timer */
        object->CurPhase = CHECK_PANEL_PHASE_WAIT;
        object->CurAnim = CHECK_PANEL_ANIM;
        call_PlaySoundEffect_battle_phaseCheckPanel(CHECK_PANEL_SOUND, sound_param);
        object->Flags |= OBJECT_FLAG_VISIBLE;
        object->TimerAndTimer2 = CHECK_PANEL_WAIT_FRAMES;
        return;
    }

    /* Count down the wait */
    timer = object->Timer;
    object->Timer = timer - 1;
    if (timer > 1) {
        return;
    }

    /* Wait is over: check the panel under the object */
    panel_flags = call_object_getPanelParameters_battle_phaseCheckPanel(object->PanelX, object->PanelY);
    panel_flags &= CHECK_PANEL_REQUIRED;
    action = (panel_flags == CHECK_PANEL_REQUIRED) ? CHECK_PANEL_ACTION_PASS : CHECK_PANEL_ACTION_FAIL;
    object->CurAction = action;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* battle_phaseCheckPanel(r5 = battle object, r2 = passed to PlaySoundEffect) */
Next battle_phaseCheckPanel(void) {
    check_panel_phase(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_actionWaitFrames ── */
enum { WAIT_FRAMES_PHASE_COUNTING = 4, WAIT_FRAMES_DURATION = 30, WAIT_FRAMES_NEXT_ACTION = 8 };

/* Battle action: hold the object for 30 frames, then move on to action 8. */
void wait_frames(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* First frame: reset the animation and start the countdown. */
        obj->CurPhase = WAIT_FRAMES_PHASE_COUNTING;
        obj->CurAnim = 0;
        obj->TimerAndTimer2 = WAIT_FRAMES_DURATION;
        return;
    }

    u16 timer = obj->Timer;
    obj->Timer = timer - 1;

    if (timer <= 1) {
        /* Time is up: switch action and reset its phase. */
        obj->CurAction = WAIT_FRAMES_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_actionWaitFrames(r5 = battle object) */
Next battle_actionWaitFrames(void) {
    wait_frames(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objPhase4Anim6Wait15 ── */
spawn_related_regs spawn_related_type4_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *related);

enum {
    RELATED_OBJECT_SPAWN_PARAMS = 1,
};

/* Battle object phase 4, animation 6: spawn the related effect object, wait 15 frames, then switch to
 * action 0xC. */
void obj_phase4_anim6_wait15(u32 spawn_x, u32 spawn_y, u32 spawn_z, BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* first frame: start the animation and the wait timer */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;

        spawn_related_regs spawned =
            spawn_related_type4_object(spawn_x, spawn_y, spawn_z, RELATED_OBJECT_SPAWN_PARAMS, obj);
        obj->ExtraWord60 = spawned.object;
        obj->Timer = BATTLE_OBJECT_TIMER_FIFTEEN_FRAME_WAIT;
        return;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if (remaining > 0) {
        return;
    }

    /* wait is over: move on to the next action */
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next battle_objPhase4Anim6Wait15(void) {
    u32 object = R5;
    obj_phase4_anim6_wait15(R1, R2, R3, G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_planOpenPanelAttack ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_object_planOpenPanelAttack;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_object_planOpenPanelAttack call_PlaySoundEffect_object_planOpenPanelAttack(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_object_planOpenPanelAttack){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

u32 spawn_forward_dimming_regions(BattleObject *object);
u32 mark_object_destroyed_battle_markObjectDead_80E71B8(BattleObject *object, u32 unchanged_value);
OpenPanelList collect_open_panels(BattleObject *object);

enum {
    SOUND_OPEN_PANEL_WARNING = 0xBA,  /* played as the dimming regions appear */
    ACTION_ATTACK_OPEN_PANELS = 0x10, /* at least one open panel was found */
    ACTION_NO_OPEN_PANEL = 0x18       /* no open panel was found */
};

#define MOST_NEGATIVE_WORD 0x80000000u
#define MOST_POSITIVE_WORD 0x7FFFFFFFu

/* Build the result: a value plus a pair of operands whose subtraction gives the wanted carry and overflow. */
static struct open_panel_plan plan_result(u32 value, bool carry, bool overflow) {
    u32 minuend;
    u32 subtrahend;

    if (overflow) {
        minuend = carry ? MOST_NEGATIVE_WORD : MOST_POSITIVE_WORD;
        subtrahend = carry ? 1 : -1;
    } else {
        minuend = 0;
        subtrahend = carry ? 0 : 1;
    }
    struct open_panel_plan result = {value, minuend, subtrahend};
    return result;
}

/* Attack that targets open panels:
 * phase 0 shows the warning (dimming regions and sound) and starts a 30-frame timer;
 * when the timer runs out, collect the open panels and choose the next action. */
struct open_panel_plan plan_open_panel_attack(BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = CUR_ANIM_CHARGE_HOLD;

        u32 sound_param = spawn_forward_dimming_regions(object);
        call_PlaySoundEffect_result_object_planOpenPanelAttack sound =
            call_PlaySoundEffect_object_planOpenPanelAttack(SOUND_OPEN_PANEL_WARNING, sound_param);

        object->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        return plan_result(BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT, sound.c, sound.v);
    }

    u32 timer = object->Timer;
    u32 time_left = timer - 1;
    object->Timer = time_left;
    if ((s32)time_left > 0) {
        /* still waiting: flags are those of the decrement */
        struct open_panel_plan waiting = {time_left, timer, 1};
        return waiting;
    }

    BattleObject *dimming_object = object->ExtraObject60;
    if (dimming_object != 0) {
        mark_object_destroyed_battle_markObjectDead_80E71B8(dimming_object, 0);
    }

    OpenPanelList panels = collect_open_panels(object);
    object->ExtraWord64 = panels.count;

    object->CurAction = panels.count != 0 ? ACTION_ATTACK_OPEN_PANELS : ACTION_NO_OPEN_PANEL;
    object->CurPhaseAndPhaseInitialized = 0;
    return plan_result(0, false, false);
}

/* object_planOpenPanelAttack(r5 = battle object) */
Next object_planOpenPanelAttack(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    plan_open_panel_attack(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objTimedWaitHandler ── */
void spawn_on_listed_panels(BattleObject *obj);

enum {
    TIMED_WAIT_PHASE_RUNNING = 4,
    TIMED_WAIT_ANIM = 5,
    TIMED_WAIT_FRAMES = 30,
    TIMED_WAIT_EVENT_TIME = 15, /* frames left when the children are spawned */
    TIMED_WAIT_NEXT_ACTION = 0x14
};

/* Battle object action: play an animation for 30 frames, spawn a child on each listed panel halfway
 * through, then move on to the next action. */
void timed_wait(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = TIMED_WAIT_PHASE_RUNNING;
        obj->CurAnim = TIMED_WAIT_ANIM;
        obj->Timer = TIMED_WAIT_FRAMES;
        return;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining == TIMED_WAIT_EVENT_TIME) {
        spawn_on_listed_panels(obj);
    } else if (remaining <= 0) {
        obj->CurAction = TIMED_WAIT_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_objTimedWaitHandler(r5 = battle object) */
Next battle_objTimedWaitHandler(void) {
    timed_wait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_claimAlliancePanelStep_80BA8D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 claim_typed_panels_for_alliance(BattleObject *object);
typedef struct {
    u32 result;
    bool c;
    bool v;
} call_battle_claimTypedPanelForAlliance_result;
/* generated wrapper: battle_claimTypedPanelForAlliance calls its typed function claim_typed_panels_for_alliance directly (C values, no guest registers) */
static inline call_battle_claimTypedPanelForAlliance_result call_battle_claimTypedPanelForAlliance(
    BattleObject *object) {
    u32 result = claim_typed_panels_for_alliance(object);
    return (call_battle_claimTypedPanelForAlliance_result){
        result, (u32)4 >= (u32)(4 - 1), ((((u32)4 ^ (u32)(4 - 1)) & ((u32)4 ^ ((u32)4 - (u32)(4 - 1)))) >> 31) != 0};
}

static const u32 SIGNED_MIN_BITS_battleObject_claimAlliancePanelStep_80BA8D0 = 0x80000000u;
static const u32 SIGNED_MAX_BITS_battleObject_claimAlliancePanelStep_80BA8D0 = 0x7FFFFFFFu;
static const u32 SIGNED_NEGATIVE_ONE_BITS = 0xFFFFFFFFu;

/* Wait for the extra variables to match, then claim the panel and land. */
void update_panel_claim_step(BattleObject *obj) {
    /* Reset the animation when entering the waiting phase. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = 0;
    }

    u32 current = obj->ExtraWord74;
    u32 target = obj->ExtraWord64;

    if (current != target) {
    } else {
        call_battle_claimTypedPanelForAlliance(obj);

        obj->CurAction = CUR_ACTION_LANDING;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battleObject_claimAlliancePanelStep_80BA8D0(void) {
    update_panel_claim_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateAnim4ThenDestroy ── */
enum {
    ANIM4_PHASE_COUNTDOWN = 4, /* CurPhase once the animation has been started */
    ANIM4_ANIMATION = 4,       /* animation shown before the object goes away */
    ANIM4_FRAMES = 2           /* countdown length */
};

/* Battle object state: show animation 4 for two frames, then turn off the
 * object's collision and move it to the destroy state. */
void anim4_then_destroy(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* first frame: start the animation and the countdown */
        obj->CurPhase = ANIM4_PHASE_COUNTDOWN;
        obj->CurAnim = ANIM4_ANIMATION;
        obj->Timer = ANIM4_FRAMES;
        return;
    }

    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;
    if (timeLeft > 0) {
        return;
    }

    /* time is up: stop colliding and destroy the object */
    obj->CollisionDataPtr->Enabled = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_stateAnim4ThenDestroy(r5 = battle object) */
Next battle_stateAnim4ThenDestroy(void) {
    anim4_then_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawn_battleObjectF ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    BATTLE_OBJECT_F_INDEX = 0xF, /* type-1 battle object spawned here */
};

/* Spawn type-1 battle object F on a panel, linked to the parent object that
 * asked for it and sharing its alliance and facing. The spawner is given panelY
 * and element as its x and y, and z and params unchanged. The new object also
 * gets the damage word and the collision data, which is enabled. Returns the
 * new object, or 0 if none could be spawned. */
BattleObject *spawn_object_f(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent, u32 damage,
                             CollisionData *collision) {
    SpawnedBattleObject spawn = spawn_type1(BATTLE_OBJECT_F_INDEX, panelY, element, z, params);

    if (spawn.object != NULL) {

        BattleObject *object = spawn.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->CollisionDataPtr = collision;
        collision->Enabled = 1;
    }
    return spawn.object;
}

/* spawn_battleObjectF(r0 = panel X, r1 = panel Y, r2 = element, r3 = z,
 * r4 = params, r5 = parent object, r6 = damage, r7 = collision data) -> r0 = object */
Next spawn_battleObjectF(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_object_f(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── object_spawn3ForwardDimmingCollisionRegions ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_spawn3ForwardDimmingCollisionRegions(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);

/* Fixed settings passed to every region spawned here */
#define FORWARD_REGION_PARAMS 0x19050301
#define FORWARD_REGION_FLAGS  0x1101
#define FORWARD_REGION_COUNT  3

/* Spawn dimming collision regions on the three panels in front of the battle
 * object, in its row, using its element and damage word.
 * Returns the second auxiliary value of the last spawn. */
u32 spawn_forward_dimming_regions(BattleObject *object) {
    u32 last_spawn_aux = 0;

    for (u32 distance = 1; distance <= FORWARD_REGION_COUNT; distance++) {
        u32 offset_x = call_object_getFrontDirection_object_spawn3ForwardDimmingCollisionRegions(object) * distance;
        u32 panel_x = offset_x + object->PanelX;
        u32 panel_y = object->PanelY;
        u32 element = object->Element;
        u32 damage = object->DamageAndStaminaDamageCounterDisabler;

        DimmingRegionResult spawned = spawn_dimming_region(panel_x, panel_y, element, 0, FORWARD_REGION_PARAMS, object,
                                                           damage, FORWARD_REGION_FLAGS);
        last_spawn_aux = spawned.aux2;
    }
    return last_spawn_aux;
}

/* object_spawn3ForwardDimmingCollisionRegions(r5 = battle object) -> r2
 * r2 is left as the last spawn set it; r4, r6, r7 are restored. */
Next object_spawn3ForwardDimmingCollisionRegions(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R2 = spawn_forward_dimming_regions(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_collectOpenPanelOffsets ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelTypeCheck check_panel_type_matches_value(u32 panelX, u32 panelY, u32 wantedType);
/* generated wrapper: object_checkPanelTypeMatchesValue_800D618 calls its typed function check_panel_type_matches_value directly (C values, no guest registers) */
static inline u32 call_object_checkPanelTypeMatchesValue_800D618_object_collectOpenPanelOffsets(u32 panelX, u32 panelY,
                                                                                                u32 wantedType) {
    return check_panel_type_matches_value(panelX, panelY, wantedType).matches;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_collectOpenPanelOffsets(u32 object, u32 aux, u32 wanted_set,
                                                                                  u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

#define PANEL_COLUMNS_PER_SIDE                    4
#define PANEL_ROWS_object_collectOpenPanelOffsets 3

/* Scan the four columns listed for the object's alliance (all three rows) and record
 * every panel that passes both checks in the object's list of open panels, one packed
 * (y << 4 | x) byte each. */
OpenPanelList collect_open_panels(BattleObject *object) {
    OpenPanelList list = {0};
    u8 *open_panels = &object->ExtraByte68;

    for (u32 i = 0; i < PANEL_COLUMNS_PER_SIDE; i++) {
        for (u32 y = 1; y <= PANEL_ROWS_object_collectOpenPanelOffsets; y++) {
            u32 column_index = object->Alliance * PANEL_COLUMNS_PER_SIDE + i;
            u32 x = byte_80BA9F8[column_index];

            u32 alliance = object->Alliance;
            if (call_object_checkPanelTypeMatchesValue_800D618_object_collectOpenPanelOffsets(x, y, alliance) == 0) {
                continue;
            }

            /* required and forbidden panel flags */
            u32 required = dword_80BAA04;
            u32 forbidden = dword_80BAA08;
            if (call_object_checkPanelParameters_object_collectOpenPanelOffsets(x, y, required, forbidden) == 0) {
                continue;
            }

            open_panels[list.count] = x | (y << 4);
            list.count++;
        }
    }
    return list;
}

/* object_collectOpenPanelOffsets(battle object) -> number of panels listed */
Next object_collectOpenPanelOffsets(void) {
    OpenPanelList list = collect_open_panels(G(BattleObject, R5));
    R0 = list.count;
    RETURN_TO_CALLER();
}

/* ── sub_80BAA0C ── */
BattleObject *spawn_child_object_94(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damage, u32 *extraVars);

enum {
    PANEL_X_MASK_sub_80BAA0C = 7, /* panel list byte: X in the low 3 bits, Y in the high nibble */
    PANEL_Y_SHIFT_sub_80BAA0C = 4,
    SPAWN_INDEX_FLAG = 0x100,   /* OR'd into the list entry index given to the spawner */
    DAMAGE_FLAGS_MASK = 0xF000, /* top nibble of the damage halfword */
    CHILD_ELEMENT_NONE = 0
};

/* Spawn a child object on every panel in the object's panel list
 * (at least once; the count is re-read after each spawn). */
void spawn_on_listed_panels(BattleObject *obj) {
    s32 i = 0;

    do {
        u32 panel = (&obj->ExtraByte68)[i];
        u32 panelX = panel & PANEL_X_MASK_sub_80BAA0C;
        u32 panelY = panel >> PANEL_Y_SHIFT_sub_80BAA0C;
        u32 disabler = obj->StaminaDamageCounterDisabler;
        u32 param = obj->Param1;
        u32 damageFlags = obj->Damage & DAMAGE_FLAGS_MASK;
        u32 damage = param | (disabler << 16) | damageFlags;

        /* the spawner is also handed the damage flags as its Z argument */
        obj = spawn_child_object_94(panelX, panelY, CHILD_ELEMENT_NONE, damageFlags, i | SPAWN_INDEX_FLAG, obj, damage,
                                    &obj->ExtraWord74);
        i++;
    } while (i < (s32)obj->ExtraWord64);
}

Next sub_80BAA0C(void) {
    u32 savedR4 = R4, object = R5, savedR6 = R6, savedR7 = R7;
    spawn_on_listed_panels(G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_claimTypedPanelForAlliance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelTypeCheck check_panel_type_matches_value(u32 panelX, u32 panelY, u32 wantedType);
/* generated wrapper: object_checkPanelTypeMatchesValue_800D618 calls its typed function check_panel_type_matches_value directly (C values, no guest registers) */
static inline u32 call_object_checkPanelTypeMatchesValue_800D618(u32 panelX, u32 panelY, u32 wantedType) {
    return check_panel_type_matches_value(panelX, panelY, wantedType).matches;
}

u32 set_panel_alliance_timer_short(u32 alliance);
/* generated wrapper: object_setPanelAllianceTimerShort calls its typed function set_panel_alliance_timer_short directly (C values, no guest registers) */
static inline u32 call_object_setPanelAllianceTimerShort(u32 alliance) {
    return set_panel_alliance_timer_short(alliance);
}

#define CLAIM_COLUMNS    4 /* columns tried per alliance */
#define CLAIM_PANEL_ROWS 3 /* panel rows are 1..3 */

/* For each of the four columns listed for the object's alliance, look down the rows
 * for a panel whose type matches the alliance value. The first match in a column
 * claims that panel with a short alliance timer and moves the search to the next
 * column. Returns the last value the search produced: the timer setter's result
 * after a claim, otherwise the last row checked. */
u32 claim_typed_panels_for_alliance(BattleObject *object) {
    u32 search_result = 0;

    for (u32 column = 0; column < CLAIM_COLUMNS; column++) {
        for (u32 row = 1; row <= CLAIM_PANEL_ROWS; row++) {
            u32 alliance = object->Alliance;
            /* Column order table: 4 panel X positions per alliance. */
            u32 panel_x = off_80BAA84[alliance * CLAIM_COLUMNS + column];

            search_result = row;
            if (call_object_checkPanelTypeMatchesValue_800D618(panel_x, row, object->Alliance) != 0) {
                search_result = call_object_setPanelAllianceTimerShort(panel_x);
                break;
            }
        }
    }
    return search_result;
}

/* battle_claimTypedPanelForAlliance(r5 = battle object) */
Next battle_claimTypedPanelForAlliance(void) {
    claim_typed_panels_for_alliance(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
