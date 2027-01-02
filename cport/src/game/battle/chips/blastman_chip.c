/*
 * battle/chips/blastman_chip.c
 * The BlastMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x6_80B8EA0 ── */
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
void init_battle_object_sprite_battleObject_initPanelSpriteState_80B8EC4(BattleObject *obj);
void run_cur_action_handler(BattleObject *object, u32 soundParam, bool carry, bool overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Per-frame update of this battle object: run the handler for its current state
 * (init, run current action, free), then update its sprite, respecting time stop.
 * The sound parameter, carry and overflow are handed on to the action handler. */
static void update_battle_object_t1_0x6_80B8EA0(BattleObject *object, u32 soundParam, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_sprite_battleObject_initPanelSpriteState_80B8EC4(object);
        break;
    case CUR_STATE_UPDATE:
        run_cur_action_handler(object, soundParam, carry, overflow);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        /* no handler past the end of the table */
        break;
    }
    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
}

/* t1_0x6_80B8EA0(r5 = battle object) */
Next t1_0x6_80B8EA0(void) {
    u32 object = R5;
    update_battle_object_t1_0x6_80B8EA0(G(BattleObject, R5), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelSpriteState_80B8EC4 ── */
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
    PANEL_OBJECT_SPRITE_CATEGORY = 8,
    PANEL_OBJECT_SPRITE_INDEX = 0xC,
    PANEL_OBJECT_SPRITE_LOAD_FLAGS = 0x80,
};

/* Init state of a battle object: place it on its panel at ground level, load its sprite (category 8,
 * index 0xC) with animation 0, palette 0 and the object's facing, then move on to the update state. */
void init_battle_object_sprite_battleObject_initPanelSpriteState_80B8EC4(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;

    /* The last three arguments only come back as unused results of the decompression. */
    sprite_decompress_temp(PANEL_OBJECT_SPRITE_CATEGORY, PANEL_OBJECT_SPRITE_INDEX);
    load_object_sprite_sprite_load(PANEL_OBJECT_SPRITE_LOAD_FLAGS, PANEL_OBJECT_SPRITE_CATEGORY,
                                   PANEL_OBJECT_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* Start on animation 0. */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    /* Face the way the object is facing. */
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* This write also resets the action, phase and phase-initialized bytes. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initPanelSpriteState_80B8EC4(void) {
    u32 object = R5;
    init_battle_object_sprite_battleObject_initPanelSpriteState_80B8EC4(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objectRunCurActionHandler ── */
void update_timed_anim_action(BattleObject *object, u32 soundParam);
void wait_then_next_action(BattleObject *obj, bool carry, bool overflow);
DelayStepResult_battle_objectDelayStep delay_step(BattleObject *object, bool carry, bool overflow);
AnimWaitResult play_anim_and_wait_action10(BattleObject *obj);
void timed_self_destruct(BattleObject *obj);

/* CurAction values: byte offsets of the handlers, one word per action */
enum {
    ACTION_TIMED_WAIT_battle_objectRunCurActionHandler = 0x0,
    ACTION_WAIT_THEN_NEXT_battle_objectRunCurActionHandler = 0x4,
    ACTION_DELAY_STEP = 0x8,
    ACTION_PLAY_ANIM_AND_WAIT = 0xC,
    ACTION_TIMED_SELF_DESTRUCT = 0x10
};

/* Run the handler for the battle object's current action.
 * The sound parameter and the carry/overflow state are handed on to the handlers that use them. */
void run_cur_action_handler(BattleObject *object, u32 soundParam, bool carry, bool overflow) {
    switch (object->CurAction) {
    case ACTION_TIMED_WAIT_battle_objectRunCurActionHandler:
        update_timed_anim_action(object, soundParam);
        break;
    case ACTION_WAIT_THEN_NEXT_battle_objectRunCurActionHandler:
        wait_then_next_action(object, carry, overflow);
        break;
    case ACTION_DELAY_STEP:
        delay_step(object, carry, overflow);
        break;
    case ACTION_PLAY_ANIM_AND_WAIT:
        play_anim_and_wait_action10(object);
        break;
    case ACTION_TIMED_SELF_DESTRUCT:
        timed_self_destruct(object);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
}

/* battle_objectRunCurActionHandler(r5 = battle object, r2 = sound parameter, c, v) */
Next battle_objectRunCurActionHandler(void) {
    run_cur_action_handler(G(BattleObject, R5), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_runTimedWaitAction_80B8F30 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

#define SFX_OBJECT_ACTION 0x94

/* Battle object action: on the first frame, start the wait animation with its sound and
 * timer; afterwards count the timer down and move on to the next action when it ends. */
void update_timed_anim_action(BattleObject *object, u32 soundParam) {
    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = CUR_ANIM_ANIM_WAIT;
        play_sound_effect(SFX_OBJECT_ACTION, soundParam);
        object->Flags |= OBJECT_FLAG_VISIBLE;
        object->TimerAndTimer2 = BATTLE_OBJECT_TIMER_WAIT;
        return;
    }

    s32 remaining = object->Timer - 1;
    object->Timer = remaining;

    if (remaining <= 0) {
        object->CurAction = CUR_ACTION_WAIT_ANIM;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* Battle object action (battleObject_runTimedWaitAction_80B8F30): takes the battle object and the
 * sound argument passed on to PlaySoundEffect. */
Next battleObject_runTimedWaitAction_80B8F30(void) {
    update_timed_anim_action(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitThenNextAction ── */
#define WAIT_FRAMES_battle_objectWaitThenNextAction   30
#define PHASE_WAITING_battle_objectWaitThenNextAction 4
#define NEXT_ACTION_battle_objectWaitThenNextAction   8

/* First call: stop on animation 0 and start a 30-frame wait.
 * Later calls: count the timer down, then move on to the next action.
 * The first call leaves carry and overflow as they were, so they are passed in. */
void wait_then_next_action(BattleObject *obj, bool carry, bool overflow) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = PHASE_WAITING_battle_objectWaitThenNextAction;
        obj->CurAnim = 0;
        obj->TimerAndTimer2 = WAIT_FRAMES_battle_objectWaitThenNextAction;

        /* Pick a comparison that reproduces the incoming carry and overflow. */
        return;
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;
    obj->Timer = remaining;

    if ((s32)remaining <= 0) {
        /* Wait is over: next action, starting again from phase 0. */
        obj->CurAction = NEXT_ACTION_battle_objectWaitThenNextAction;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_objectWaitThenNextAction(battle object) -> timer value, phase, flags */
Next battle_objectWaitThenNextAction(void) {
    wait_then_next_action(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_objectDelayStep ── */

static const u32 INT32_MIN_OPERAND = 0x80000000u;
static const u32 INT32_MAX_OPERAND = 0x7FFFFFFFu;
static const u32 UINT32_ALL_ONES = 0xFFFFFFFFu;

/* Frames the attack delay lasts; the first step returns this count. */
enum { ATTACK_DELAY_FRAMES = 20 };

static void keep_carry_overflow_battle_objectDelayStep(DelayStepResult_battle_objectDelayStep *result, bool carry,
                                                       bool overflow) {
    if (overflow) {
        result->cmpLhs = carry ? INT32_MIN_OPERAND : INT32_MAX_OPERAND;
        result->cmpRhs = carry ? 1 : UINT32_ALL_ONES;
    } else {
        result->cmpLhs = 0;
        result->cmpRhs = carry ? 0 : 1;
    }
}

/* Battle object action step: hold animation 0xA for 20 frames, then switch to action 0xC. */
DelayStepResult_battle_objectDelayStep delay_step(BattleObject *object, bool carry, bool overflow) {
    DelayStepResult_battle_objectDelayStep result;

    if (object->CurPhase == 0) {
        /* first frame: start the animation and the countdown */
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = CUR_ANIM_DELAY;
        object->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
        result.value = ATTACK_DELAY_FRAMES;
        keep_carry_overflow_battle_objectDelayStep(&result, carry, overflow);
        return result;
    }

    u32 timer = object->Timer;
    u32 remaining = timer - 1;
    object->Timer = remaining;
    result.value = remaining;
    result.cmpLhs = timer;
    result.cmpRhs = 1;

    if ((s32)remaining <= 0) {
        /* delay over: move to the next action and reset its phase */
        object->CurAction = CUR_ACTION_WAIT_TIMER;
        object->CurPhaseAndPhaseInitialized = 0;
        result.value = 0;
    }
    return result;
}

Next battle_objectDelayStep(void) {
    DelayStepResult_battle_objectDelayStep result = delay_step(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battle_objectPlayAnimAndWaitAction10 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 damage_object_column(BattleObject *object, u32 spawnInfo);

enum {
    COLUMN_ATTACK_SOUND_battle_objectPlayAnimAndWaitAction10 = 0x17F, /* sound effect played with the column attack */
    COLUMN_ATTACK_WAIT_FRAMES = 60,
    NO_SPAWN_INFO = 0 /* for callers that have no spawn info to hand on */
};

/* On the first frame, start the hold animation, damage the object's column and
 * play a sound; then wait out the timer and switch to the next action. */
static void run_column_attack_and_wait(BattleObject *obj, u32 spawn_info) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_WAIT;

        /* The spawn info the column attack leaves behind goes on to the sound call. */
        u32 column_spawn_info = damage_object_column(obj, spawn_info);
        play_sound_effect(COLUMN_ATTACK_SOUND_battle_objectPlayAnimAndWaitAction10, column_spawn_info);

        obj->Timer = COLUMN_ATTACK_WAIT_FRAMES;
        return;
    }

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;

    if (frames_left < 0) {
        /* Wait is over: move on to the next action, restarting at phase 0. */
        obj->CurAction = CUR_ACTION_PLAY_ANIM_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* Battle object action step, as called by the action handler table.
 * Callers do not use the returned value. */
AnimWaitResult play_anim_and_wait_action10(BattleObject *obj) {
    AnimWaitResult unused = {0};

    run_column_attack_and_wait(obj, NO_SPAWN_INFO);
    return unused;
}

Next battle_objectPlayAnimAndWaitAction10(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R6 = G(BattleObject, object)->DamageAndStaminaDamageCounterDisabler;
    run_column_attack_and_wait(G(BattleObject, object), R2);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectTimedSelfDestruct ── */
enum {
    SELF_DESTRUCT_PHASE_COUNTING = 4,
    SELF_DESTRUCT_ANIM = 4,
    SELF_DESTRUCT_DELAY = 3,
};

/* Timed self-destruct for a battle object: the first call starts the animation
 * and a short timer; later calls count it down. When the timer underflows, the
 * object's collision is disabled and it switches to the destroy state. */
void timed_self_destruct(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = SELF_DESTRUCT_PHASE_COUNTING;
        obj->CurAnim = SELF_DESTRUCT_ANIM;
        /* word write: sets Timer and clears Timer2 */
        obj->TimerAndTimer2 = SELF_DESTRUCT_DELAY;
        return;
    }

    /* the timer underflows when it was already zero */
    if (obj->Timer-- == 0) {
        obj->CollisionDataPtr->Enabled = 0;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_objectTimedSelfDestruct(r5 = battle object) */
Next battle_objectTimedSelfDestruct(void) {
    timed_self_destruct(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType6Object ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

#define TYPE6_OBJECT_INDEX 6

/* Spawn a type 6 battle object and link it to its parent.
 * The new object takes the given panel and element, copies the parent's
 * alliance and facing, and receives the given damage word and collision data.
 * The collision data is then enabled.
 * panelY, element, spawnZ and params are also handed to the spawner.
 * Returns the new object, or 0 if none could be spawned. */
BattleObject *spawn_type6_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 params, BattleObject *parent,
                                 u32 damage, CollisionData *collision) {
    SpawnedBattleObject spawned = spawn_type1(TYPE6_OBJECT_INDEX, panelY, element, spawnZ, params);

    if (spawned.object != NULL) {
        /* the spawner returns the object's address as a number */
        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->CollisionDataPtr = collision;
        collision->Enabled = 1;
    }
    return spawned.object;
}

/* battle_spawnType6Object(r0 = panel X, r1 = panel Y, r2 = element, r3 = z,
 * r4 = params, r5 = parent, r6 = damage word, r7 = collision data)
 * -> r0 = new object or 0 */
Next battle_spawnType6Object(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_type6_object(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_damageObjectColumn ── */
/* A battle column is three panels: the row above the object, its own row and the row below. */
enum {
    COLUMN_ROWS = 3,
    SPAWN_COLUMN_LEFT_EDGE = 0,  /* just off the grid's left side, for an alliance 0 attacker */
    SPAWN_COLUMN_RIGHT_EDGE = 7, /* just off the grid's right side, for the other alliance */
    SPAWN_MODE_ARG = 4,          /* fourth spawn argument: spawn mode */
    SPAWN_MODE_LOW_BITS = 4,     /* low bits of the fifth spawn argument: spawn mode */
    SPAWN_VARIANT_SHIFT = 8,     /* the variant sits above the spawn mode bits */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_damageObjectColumn(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

SpawnObject21Result spawn_object21(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                   BattleObject *parent, u32 damage);

/* Spawn a battle object of type 0x21 for each valid panel of the 3-panel column centred on `object`
 * (the row above it, its own row and the row below), starting at the attacker's edge of the grid.
 * Returns the last spawn's second result, or `spawnInfo` unchanged if nothing was spawned. */
u32 damage_object_column(BattleObject *object, u32 spawnInfo) {
    for (s32 row = 0; row < COLUMN_ROWS; row++) {
        u32 panelX = object->PanelX;
        u32 panelY = object->PanelY - 1 + row;

        if (call_object_isValidPanel_battle_damageObjectColumn(panelX, panelY) == 0) {
            continue;
        }

        /* The spawn's parameters depend on which side the attacker is on. */
        u32 spawnColumn = SPAWN_COLUMN_LEFT_EDGE;
        u32 variant = 1;
        if (object->Alliance != 0) {
            spawnColumn = SPAWN_COLUMN_RIGHT_EDGE;
            variant = 0;
        }

        SpawnObject21Result spawned = spawn_object21(spawnColumn, panelY, object->Element, SPAWN_MODE_ARG,
                                                     (variant << SPAWN_VARIANT_SHIFT) | SPAWN_MODE_LOW_BITS, object,
                                                     object->DamageAndStaminaDamageCounterDisabler);
        spawnInfo = spawned.panelYOrFlags;
    }
    return spawnInfo;
}

/* battle_damageObjectColumn(R5 = battle object address) */
Next battle_damageObjectColumn(void) {
    u32 savedR4 = R4, objectAddress = R5, savedR6 = R6, savedR7 = R7;
    R6 = G(BattleObject, objectAddress)
             ->DamageAndStaminaDamageCounterDisabler; /* the spawn takes the attack's damage from here */
    R2 = damage_object_column(G(BattleObject, objectAddress), R2);
    R4 = savedR4;
    R5 = objectAddress;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}
