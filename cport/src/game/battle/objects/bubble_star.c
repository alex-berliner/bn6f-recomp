/*
 * battle/objects/bubble_star.c
 * The BblStar bubble.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x42_80CC5A8 ── */

/* the handlers of off_80CC5BC (typed functions, called directly) */
void init_drift_spawn(BattleObject *object);
void update_collision_hit_object(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of battle object type 3, index 0x42: run the handler for its
 * current state (drift spawn init, update, or generic destroy). */
static void drift_spawn_object_update(BattleObject *obj) {
    u32 state = obj->CurState; /* byte offset into the table */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_drift_spawn(obj);
        break;
    case CUR_STATE_UPDATE:
        update_collision_hit_object(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf741b510) */
        break;
    }
}

/* t3_0x42_80CC5A8(r5 = battle object) */
Next t3_0x42_80CC5A8(void) {
    u32 saved_r4 = R4;
    drift_spawn_object_update(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initDriftSpawn ── */
void set_coordinates_from_panels(BattleObject *battleObject);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
SpriteCollisionInit init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(u32 packed_anim,
                                                                                          u32 packed_collision,
                                                                                          BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
void update_collision_hit_object(BattleObject *obj);

enum {
    DRIFT_SPRITE_ID = 0x100040F,
    DRIFT_COLLISION_PARAMS = 0x4050000,
    DRIFT_FAIL_EFFECT = 0x14,
    DRIFT_FAIL_EFFECT_HEIGHT = 0x100000,
    DRIFT_PANEL_DISTANCE = 0x500000, /* divided by the velocity to time the drift */
    DRIFT_ONE = 0x10000,
    DRIFT_TIMER_START = 0x8000,
    DRIFT_HIT_EFFECT = 2,
    DRIFT_STATUS_EFFECT = 0x60
};

/* The object cannot be placed: show an effect above its position and free it. */
static void abort_drift_spawn(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    spawn_effect_object_0(x, y, z + DRIFT_FAIL_EFFECT_HEIGHT, DRIFT_FAIL_EFFECT);
    release_battle_object_memory(object);
}

/* Initialize a drifting battle object: sprite, collision, horizontal velocity and
 * timers, then run its first update. */
void init_drift_spawn(BattleObject *object) {
    set_coordinates_from_panels(object);
    if (check_current_panel(object).resultX == 0) {
        abort_drift_spawn(object);
        return;
    }

    if (init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(DRIFT_SPRITE_ID, DRIFT_COLLISION_PARAMS,
                                                                              object)
            .created == 0) {
        abort_drift_spawn(object);
        return;
    }

    object->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_palette(object->Param1, (ObjectHeader *)object);

    /* speed depends on the variant, direction on which way the object faces */
    u32 direction = front_direction_of(object).facing_multiplier;
    u32 speed = byte_80CC65C[object->Param1];
    u32 velocity = speed * direction;
    object->XVelocity = velocity;

    s32 duration = bios_divide(DRIFT_PANEL_DISTANCE, velocity).quotient;
    if (duration < 0) {
        duration = -duration;
    }
    object->ExtraWord68 = bios_divide(DRIFT_ONE, duration).quotient;
    object->Timer2 = DRIFT_TIMER_START;

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 lane_y = panel_to_screen_coords(panel_x, panel_y).y;
    object->ExtraWord6c = lane_y;

    set_collision_hit_effect(object, DRIFT_HIT_EFFECT);
    set_collision_status_effect(DRIFT_STATUS_EFFECT, object);
    present_collision_data(object);

    object->CurState = CUR_STATE_UPDATE;
    /* the first update works on the object's own collision data */
    update_collision_hit_object(object);
}

Next battleObject_initDriftSpawn(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r7 = R7;
    init_drift_spawn(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateDriftObject_80CC668 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_wave_flight(BattleObject *obj);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
highlight_result highlight_panel(u32 column, u32 row);
u32 present_collision_data(BattleObject *battle_object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

enum {
    WAVE_STOPPING_HITS = 0x800000, /* collision flag of a hit that destroys it */
    WAVE_HIT_SOUND = 0x12D,
    WAVE_OWN_REGION = 1,    /* region it claims again once it has left the panel of its last hit */
    WAVE_END_EFFECT = 0x14, /* effect parameter */
    WAVE_END_EFFECT_HEIGHT = 16 << 16,
};

/* Per-frame update of a wave: take its collision off the panels, advance it, highlight its panel and put
 * the collision back. After a hit it has no collision region until it has left the panel of that hit (kept
 * in ExtraWord60); a stopping hit destroys it with an effect. */
void update_collision_hit_object(BattleObject *wave) {
    remove_collision_data_object_removeCollisionData(wave);
    spawn_collision_effect(wave);

    u32 hit_flags = wave->CollisionDataPtr->FlagsFromCollision;
    if ((hit_flags & WAVE_STOPPING_HITS) != 0) {
        spawn_effect_object_0(wave->XCoord, wave->YCoord, wave->ZCoord + WAVE_END_EFFECT_HEIGHT, WAVE_END_EFFECT);
        clear_collision_region_object_clearCollisionRegion(wave);
        wave->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    if (hit_flags != 0) {
        wave->ExtraWord60 = wave->PanelXY;
        clear_collision_region_object_clearCollisionRegion(wave);
        play_sound_effect(WAVE_HIT_SOUND, 0);
    }

    if (wave->CurAction == 0) { /* the handler table has one entry */
        update_wave_flight(wave);
    }

    bool on_hit_panel = wave->CollisionDataPtr->Region == 0 && wave->PanelXY == wave->ExtraWord60;
    if (!on_hit_panel) {
        if (wave->CollisionDataPtr->Region == 0) {
            set_collision_region_object_setCollisionRegion(wave, WAVE_OWN_REGION);
        }
        highlight_panel(wave->PanelX, wave->PanelY);
    }
    update_object_sprite_object_updateSprite(wave);
    present_collision_data(wave);
}

/* battleObject_updateDriftObject_80CC668(r5 = battle object) */
Next battleObject_updateDriftObject_80CC668(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    update_collision_hit_object(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceWaveFlightFrame_80CC6E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_sub_80CC6E8(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_80CC6E8(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_sub_80CC6E8(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

void highlight_current_collision_panels(BattleObject *object);
/* generated wrapper: object_highlightCurrentCollisionPanels calls its typed function highlight_current_collision_panels directly (C values, no guest registers) */
static inline void call_object_highlightCurrentCollisionPanels_sub_80CC6E8(BattleObject *object) {
    highlight_current_collision_panels(object);
}

/* Panel columns of the battle field; outside them the object is off screen. */
#define FIRST_PANEL_COLUMN            1
#define LAST_PANEL_COLUMN_sub_80CC6E8 6
/* Height of the vertical wave, applied to the sine table value. */
#define WAVE_AMPLITUDE 0x18

/* Move a wave-flying battle object by one frame: it advances horizontally at its X velocity
 * while its Y position swings around a base line following a sine wave.
 * Once it leaves the field, its collision region is cleared and it is set to be destroyed. */
void update_wave_flight(BattleObject *obj) {
    u32 phaseStep = obj->ExtraWord68;
    obj->Timer2 = obj->Timer2 + phaseStep;

    obj->XCoord = obj->XCoord + obj->XVelocity;

    /* The high byte of the phase timer is the angle into the sine table. */
    u32 angle = obj->Timer2 >> 8;
    u32 sine = (s16)math_sinTable[angle];
    u32 baseY = obj->ExtraWord6c;
    obj->YCoord = ((sine * WAVE_AMPLITUDE) << 8) + baseY;

    call_object_setPanelsFromCoordinates_sub_80CC6E8(obj);
    call_object_updateCollisionPanels_sub_80CC6E8(obj);

    u32 panelX = obj->PanelX;
    if (panelX < FIRST_PANEL_COLUMN || panelX > LAST_PANEL_COLUMN_sub_80CC6E8) {
        call_object_clearCollisionRegion_sub_80CC6E8(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    /* r0-r3 and the flags returned to the caller are the ones this call leaves behind. */
    call_object_highlightCurrentCollisionPanels_sub_80CC6E8(obj);
}

/* battleObject_advanceWaveFlightFrame_80CC6E8(r5 = battle object); r4 and r6 are preserved across the panel routines. */
Next battleObject_advanceWaveFlightFrame_80CC6E8(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    update_wave_flight(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3Child_80CC73C ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize_sub_80CC73C(BattleObject *object, u32 panelX, u32 panelY,
                                                               u32 element, BattleObject *relatedObject,
                                                               u32 damageCounterDisabler) {
    return basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn index of the type 3 battle object created by this routine. */
#define SPAWNED_TYPE3_INDEX_sub_80CC73C 0x42

/* Spawn type 3 battle object #0x42 and, if a slot was free, initialize it
 * on behalf of the parent object.
 * spawn_extra and params are handed to the spawner as they came in. */
SpawnType3Object42Result spawn_type3_object_42(u32 x, u32 y, u32 z, u32 spawn_extra, u32 params, BattleObject *parent,
                                               u32 damage_counter_disabler) {
    SpawnType3Object42Result result = {x, y, z, (uintptr_t)parent};

    /* the spawner receives y, z and the extra argument along with the index */
    SpawnedBattleObject spawned = spawn_type3(SPAWNED_TYPE3_INDEX_sub_80CC73C, y, z, spawn_extra, params);

    /* object is the new object, or 0 when the spawn failed */
    if (spawned.object != 0) {

        BattleObject *new_object = spawned.object;

        /* the initializer takes x, y, z as its panel X, panel Y and element */
        result.first_result =
            call_BasicBattleObjectInitialize_sub_80CC73C(new_object, x, y, z, parent, damage_counter_disabler);
    }
    return result;
}

/* battleObject_spawnType3Child_80CC73C(r0 = x, r1 = y, r2 = z, r3, r4 = spawn params, r5 = parent object, r6) */
Next battleObject_spawnType3Child_80CC73C(void) {
    SpawnType3Object42Result result = spawn_type3_object_42(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = result.first_result;
    R2 = result.y;
    R3 = result.z;
    R5 = result.parent;
    RETURN_TO_CALLER();
}
