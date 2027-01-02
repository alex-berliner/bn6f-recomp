/*
 * battle/chips/diveman_chip.c
 * The DiveMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0xb_80B99C0 ── */
void init_object_sprite_sub_80B99E4(BattleObject *obj);
u32 diveman_dispatch_action_step(BattleObject *object, BattleObject *object_address, u32 sound_arg);
UnscalableResult release_battle_object_memory(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of a battle object: run the handler for its current state
 * (sprite setup, DiveMan action step or freeing the object), then update its
 * sprite with timestop taken into account. */
static void update_battle_object_t1_0xb_80B99C0(BattleObject *object, BattleObject *objectAddress, u32 soundArg) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_sub_80B99E4(object);
        break;
    case CUR_STATE_UPDATE:
        diveman_dispatch_action_step(object, objectAddress, soundArg);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }

    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (const ObjectHeader *)object, object);
}

/* t1_0xb_80B99C0(r5 = battle object, r2 = passed on to the state handler) */
Next t1_0xb_80B99C0(void) {
    u32 objectAddress = R5;
    update_battle_object_t1_0xb_80B99C0(G(BattleObject, objectAddress), G(BattleObject, objectAddress), R2);
    R5 = objectAddress;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndStartUpdate_80B99E4 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 sprite_decompress_temp(u32 category, u32 index);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void dispatch_spawn_helper(u32 group, u32 kind, u32 spawnArg, BattleObject *owner);

enum {
    OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndStartUpdate_80B99E4 = 8,
    OBJECT_SPRITE_INDEX_battleObject_initSpriteAndStartUpdate_80B99E4 = 0xD,
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndStartUpdate_80B99E4 = 0x80,
    START_ANIMATION = 0,
    START_PALETTE = 0,
    SPAWN_HELPER_GROUP_battleObject_initSpriteAndStartUpdate_80B99E4 = 2,
    SPAWN_HELPER_KIND_battleObject_initSpriteAndStartUpdate_80B99E4 = 0xD,
    SPAWN_HELPER_ARG_battleObject_initSpriteAndStartUpdate_80B99E4 = 1
};

/* Set up a battle object's sprite (category 8, index 0xD) on its panel,
 * then move the object on to its update state. */
void init_object_sprite_sub_80B99E4(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    set_coordinates_from_panels(obj);
    obj->Z16 = 0;

    /* Load the sprite. The trailing arguments of the decompression only come back
     * in its result, which is not used here. */
    sprite_decompress_temp(OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndStartUpdate_80B99E4,
                           OBJECT_SPRITE_INDEX_battleObject_initSpriteAndStartUpdate_80B99E4);
    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndStartUpdate_80B99E4,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndStartUpdate_80B99E4,
                                   OBJECT_SPRITE_INDEX_battleObject_initSpriteAndStartUpdate_80B99E4, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* Start on the first animation */
    obj->CurAnim = START_ANIMATION;
    obj->CurAnimCopy = START_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, START_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* First palette, flipped to match the object's facing */
    set_sprite_palette(START_PALETTE, header);
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    dispatch_spawn_helper(SPAWN_HELPER_GROUP_battleObject_initSpriteAndStartUpdate_80B99E4,
                          SPAWN_HELPER_KIND_battleObject_initSpriteAndStartUpdate_80B99E4,
                          SPAWN_HELPER_ARG_battleObject_initSpriteAndStartUpdate_80B99E4, obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initSpriteAndStartUpdate_80B99E4(r5 = battle object); r5 is kept, r8-r12 are left as the callees leave them */
Next battleObject_initSpriteAndStartUpdate_80B99E4(void) {
    u32 object = R5;
    init_object_sprite_sub_80B99E4(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_divemanDispatchActionStep ── */
void play_anim_and_end_action(BattleObject *obj, u32 sound_arg);
void phase4_delay_wait(BattleObject *obj);
void shake_screen_action_step(BattleObject *object);
u32 diveman_phase_wave_attack(BattleObject *obj);
void enter_vanish_then_clear(BattleObject *obj);
void start_object_destroy(BattleObject *object);

/* CurAction values: byte offsets of DiveMan's action handlers. */
enum {
    ACTION_PLAY_ANIM_AND_END = 0x00,
    ACTION_PHASE4_DELAY_WAIT = 0x04,
    ACTION_SHAKE_SCREEN = 0x08,
    ACTION_DIVING_WAVE = 0x0C,
    ACTION_VANISH_THEN_CLEAR = 0x10,
    ACTION_START_DESTROY = 0x14
};

/* Run DiveMan's current action step.
 * Returns the object address to carry on with: the Diving Wave step supplies its own,
 * every other step keeps the one passed in. */
u32 diveman_dispatch_action_step(BattleObject *object, BattleObject *object_address, u32 sound_arg) {
    switch (object->CurAction) {
    case ACTION_PLAY_ANIM_AND_END:
        play_anim_and_end_action(object, sound_arg);
        break;
    case ACTION_PHASE4_DELAY_WAIT:
        phase4_delay_wait(object);
        break;
    case ACTION_SHAKE_SCREEN:
        shake_screen_action_step(object);
        break;
    case ACTION_DIVING_WAVE:
        return diveman_phase_wave_attack(object);
    case ACTION_VANISH_THEN_CLEAR:
        enter_vanish_then_clear(object);
        break;
    case ACTION_START_DESTROY:
        start_object_destroy(object_address);
        break;
    default:
        break; /* past the handler table: out of domain */
    }
    return (uintptr_t)object_address;
}

/* battle_divemanDispatchActionStep(r5 = DiveMan battle object, r2 = sound argument) -> r5 */
Next battle_divemanDispatchActionStep(void) {
    R5 = diveman_dispatch_action_step(G(BattleObject, R5), G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objPlayAnimAndEndAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 work_a, work_b, work_c, work_d, work_e, work_f; /* sound engine's leftover working values, unused here */
    u32 toolkit;
    bool carry, overflow;
} call_PlaySoundEffect_result_battle_objPlayAnimAndEndAction;
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_objPlayAnimAndEndAction(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define SOUND_END_ACTION_ANIM 0xE1

enum {
    PHASE_START_ANIM = 0,
    PHASE_WAIT_ANIM = 4,
    END_ACTION_ANIM = 7,
    END_ACTION_ANIM_FRAMES = 0x13,
    NEXT_ACTION_battle_objPlayAnimAndEndAction = 4,
};

/* Start the object's closing animation (with its sound), wait for it to
 * play out, then move the object on to its next action.
 * sound_arg is only handed through to PlaySoundEffect. */
void play_anim_and_end_action(BattleObject *obj, u32 sound_arg) {
    if (obj->CurPhase == PHASE_START_ANIM) {
        obj->CurPhase = PHASE_WAIT_ANIM;
        obj->CurAnim = END_ACTION_ANIM;
        call_PlaySoundEffect_battle_objPlayAnimAndEndAction(SOUND_END_ACTION_ANIM, sound_arg);
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        /* word store: sets Timer and clears Timer2 */
        obj->TimerAndTimer2 = END_ACTION_ANIM_FRAMES;
        return;
    }

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;
    if (frames_left <= 0) {
        obj->CurAction = NEXT_ACTION_battle_objPlayAnimAndEndAction;
        /* clears both CurPhase and PhaseInitialized */
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_objPlayAnimAndEndAction(battle object, sound argument passed to PlaySoundEffect) */
Next battle_objPlayAnimAndEndAction(void) {
    play_anim_and_end_action(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_objectPhase4DelayWait ── */
/* Frames to hold in phase 4 before the object moves on. */
enum { DELAY_WAIT_FRAMES = 30 };

/* Phase 4 of an object's action: hold for DELAY_WAIT_FRAMES frames, then switch to action 8
 * (restarting its phase state). */
void phase4_delay_wait(BattleObject *obj) {
    /* First frame: mark the phase as started and arm the delay (clears Timer2). */
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->TimerAndTimer2 = DELAY_WAIT_FRAMES;
        return;
    }

    /* Count down; the timer is unsigned in memory, but a timer of 0 also expires. */
    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left > 0) {
        return;
    }

    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_objectPhase4DelayWait(r5 = battle object) */
Next battle_objectPhase4DelayWait(void) {
    phase4_delay_wait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectShakeScreenActionStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_battle_objectShakeScreenActionStep(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

enum {
    SHAKE_PHASE_STARTED = 4,
    SHAKE_ANIM = 4,
    SHAKE_DURATION = 0x1E, /* frames */
    SHAKE_NEXT_ACTION = 0xC
};

/* Battle object action step: shake the screen for SHAKE_DURATION frames,
 * then move the object on to its next action. */
void shake_screen_action_step(BattleObject *object) {
    if (object->CurPhase == 0) {
        /* First frame: set the animation and start the camera shake. */
        object->CurPhase = SHAKE_PHASE_STARTED;
        object->CurAnim = SHAKE_ANIM;
        object->Timer = SHAKE_DURATION;
        call_camera_initShakeEffect_80302a8_battle_objectShakeScreenActionStep(0, object->Timer);
        return;
    }

    /* Count down; the signed result decides when the shake is over. */
    s32 timeLeft = object->Timer - 1;
    object->Timer = timeLeft;
    if (timeLeft <= 0) {
        object->CurAction = SHAKE_NEXT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_objectShakeScreenActionStep(r5 = battle object) */
Next battle_objectShakeScreenActionStep(void) {
    shake_screen_action_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_divemanPhaseWaveAttack ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8_battle_divemanPhaseWaveAttack(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

void spawn_diveman_wave_attacks(BattleObject *self);

enum {
    DIVEMAN_WAVE_PHASE_ACTIVE = 4, /* any nonzero phase means the attack has started */
    DIVEMAN_ANIM_IDLE = 0,
    DIVEMAN_ANIM_WAVE_ATTACK = 5,
    DIVEMAN_WAVE_DURATION = 0x3C,     /* frames */
    DIVEMAN_WAVE_SHAKE_TIME = 0x1E,   /* timer value at which the camera shakes */
    DIVEMAN_WAVE_RECOVER_TIME = 0x14, /* timer value at which the attack pose ends */
    DIVEMAN_WAVE_SHAKE_MAGNITUDE = 2,
    DIVEMAN_WAVE_SHAKE_DURATION = 0x1E, /* frames */
    DIVEMAN_ACTION_AFTER_WAVE = 0x10
};

/* DiveMan's wave attack: spawn the waves, shake the screen partway through,
 * then move on to the next action when the timer runs out.
 * Returns the address of DiveMan's battle object. */
u32 diveman_phase_wave_attack(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = DIVEMAN_WAVE_PHASE_ACTIVE;
        obj->CurAnim = DIVEMAN_ANIM_WAVE_ATTACK;
        spawn_diveman_wave_attacks(obj);
        obj->Timer = DIVEMAN_WAVE_DURATION;
        return (uintptr_t)obj;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == DIVEMAN_WAVE_SHAKE_TIME) {
        call_camera_initShakeEffect_80302a8_battle_divemanPhaseWaveAttack(DIVEMAN_WAVE_SHAKE_MAGNITUDE,
                                                                          DIVEMAN_WAVE_SHAKE_DURATION);
    } else if (timer == DIVEMAN_WAVE_RECOVER_TIME) {
        obj->CurAnim = DIVEMAN_ANIM_IDLE;
    } else if (timer <= 0) {
        obj->CurAction = DIVEMAN_ACTION_AFTER_WAVE;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return (uintptr_t)obj;
}

/* battle_divemanPhaseWaveAttack(r5 = battle object) -> r5 */
Next battle_divemanPhaseWaveAttack(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R5 = diveman_phase_wave_attack(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_enterVanishThenClear ── */
enum {
    VANISH_PHASE_COUNTDOWN_object_enterVanishThenClear = 4, /* CurPhase once the vanish has started */
    VANISH_ANIM_object_enterVanishThenClear = 8,
    VANISH_DURATION = 14,     /* frames */
    VANISH_NEXT_ACTION = 0x14 /* action that follows the vanish */
};

/* Play the vanish animation for a fixed number of frames, then move the
 * battle object on to its next action with the phase state reset. */
void enter_vanish_then_clear(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* First frame: start the vanish animation and its countdown. */
        obj->CurPhase = VANISH_PHASE_COUNTDOWN_object_enterVanishThenClear;
        obj->CurAnim = VANISH_ANIM_object_enterVanishThenClear;
        obj->Timer = VANISH_DURATION;
        return;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return;
    }

    obj->CurAction = VANISH_NEXT_ACTION;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* object_enterVanishThenClear(r5 = battle object) */
Next object_enterVanishThenClear(void) {
    enter_vanish_then_clear(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectStartDestroy ── */
void teardown_run(u32 kind, u32 slot, u32 entry_r5);

enum {
    DESTROY_TEARDOWN_KIND = 2,  /* handler sub-table used when an object is destroyed */
    DESTROY_TEARDOWN_SLOT = 0xD /* handler index within that sub-table */
};

/* Begin destroying a battle object: run its teardown, switch off its collision
 * and move it to the destroy state. */
void start_object_destroy(BattleObject *object) {
    teardown_run(DESTROY_TEARDOWN_KIND, DESTROY_TEARDOWN_SLOT, (uintptr_t)object);

    /* The parameter is the object's address as a number, because that is the
     * interface the callers use; it needs a pointer type to drop this cast. */
    BattleObject *self = object;
    self->CollisionDataPtr->Enabled = 0;

    /* One word write: sets the state and zeroes action, phase and phase-initialized. */
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_objectStartDestroy(r5 = battle object) */
Next battle_objectStartDestroy(void) {
    start_object_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnAttachedObject_80B9B6E ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    ATTACHED_OBJECT_TYPE1_INDEX = 0xB, /* which type-1 battle object is spawned */
};

/* Spawn type-1 object #0xB on behalf of `parent` and set it up on a panel.
 * It takes the parent's alliance and facing, and the given element and damage.
 * Once it exists, the byte at `spawnedFlagPtr` is set to 1.
 * Does nothing more if no object slot is free.
 *
 * The spawner receives panelY, element and z unchanged as its
 * x, y and z arguments. */
void spawn_attached_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent, u32 damage,
                           CollisionData *spawnedFlagPtr) {
    SpawnedBattleObject spawned = spawn_type1(ATTACHED_OBJECT_TYPE1_INDEX, panelY, element, z, params);

    if (spawned.object == NULL) {
        return;
    }

    BattleObject *object = spawned.object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->CollisionDataPtr = spawnedFlagPtr;
    spawnedFlagPtr->Enabled = 1;
}

/* battleObject_spawnAttachedObject_80B9B6E(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = spawn params,
 *             r5 = parent object, r6 = damage word, r7 = spawned-flag pointer) */
Next battleObject_spawnAttachedObject_80B9B6E(void) {
    u32 parent = R5;
    spawn_attached_object(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(CollisionData, R7));
    R5 = parent; /* the caller keeps its own object */
    RETURN_TO_CALLER();
}

/* ── battle_divemanSpawnAttackWaves ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DivemanSpawnRegs spawn_diverman_wave_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                            BattleObject *source_obj, u32 counter_disabler);
/* generated wrapper: spawnDivemanWaveObject_80CB1E2 calls its typed function spawn_diverman_wave_object directly (C values, no guest registers) */
static inline void call_spawnDivemanWaveObject_80CB1E2(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                       u32 spawn_params, BattleObject *source_obj,
                                                       u32 counter_disabler) {
    spawn_diverman_wave_object(panel_x, panel_y, element, spawn_z, spawn_params, source_obj, counter_disabler);
}

PanelSearchWithCompare search_row_for_panel_object_getClosestPanelMatchingRowFiltered(u32 alliance, u32 row,
                                                                                      u32 wantedSet, u32 wantedClear,
                                                                                      u32 callerValueA,
                                                                                      BattleObject *callerValueB);
PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);

enum {
    FIRST_PANEL_ROW_battle_divemanSpawnAttackWaves = 1,
    LAST_PANEL_ROW_battle_divemanSpawnAttackWaves = 3,
    DIVEMAN_WAVE_SPAWN_PARAMS = 4
};

/* Dive Man's wave attack: for each of the three panel rows, find the closest
 * matching panel for the attacker's side and spawn a wave object on it. */
void spawn_diveman_wave_attacks(BattleObject *self) {
    for (u32 row = FIRST_PANEL_ROW_battle_divemanSpawnAttackWaves; row <= LAST_PANEL_ROW_battle_divemanSpawnAttackWaves;
         row++) {
        u32 alliance = self->Alliance;

        /* per-alliance pair of panel parameter masks used for the row search */
        const Rec_byte_80B9BF0 *search = &byte_80B9BF0[self->Alliance];
        PanelSearchWithCompare found = search_row_for_panel_object_getClosestPanelMatchingRowFiltered(
            alliance, row, search->unk_00, search->unk_04, row, self);
        u32 column = found.search.position;
        if (column == 0) {
            continue; /* no matching panel in this row */
        }

        /* The original also compares the column with the far edge (1 or 6)
         * here, but never uses the result. */
        const Rec_byte_80B9C04 *check = &byte_80B9C04[self->Alliance];
        u32 checked_index = check->unk_04;
        PanelTest test = test_panel_with_checked_index(column, row, check->unk_00, check->unk_04, &checked_index);
        if (test.check.result == 0) {
            continue;
        }

        /* the wave's spawn Z is the value the panel check leaves as its checked index */
        call_spawnDivemanWaveObject_80CB1E2(column, /* panel column */
                                            row,    /* panel row */
                                            self->Element, checked_index, DIVEMAN_WAVE_SPAWN_PARAMS, self,
                                            self->DamageAndStaminaDamageCounterDisabler);
    }
}

/* battle_divemanSpawnAttackWaves(r5 = attacking battle object) */
Next battle_divemanSpawnAttackWaves(void) {
    /* the spawn call takes arguments in r4 and r6, which callers expect back unchanged */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    spawn_diveman_wave_attacks(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
