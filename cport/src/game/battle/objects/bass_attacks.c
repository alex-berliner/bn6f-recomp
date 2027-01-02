/*
 * battle/objects/bass_attacks.c
 * Attack objects of Bass and of the BassAnly program advance.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xba_80DC5F8 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_facing_sprite_entry_state(BattleObject *object);
void wait_for_related_action_battle_waitForRelatedObjectAction(BattleObject *object);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Run the handler for the object's current state, then refresh its sprite.
 * The other arguments are values the dispatcher only hands on to the handlers. */
static void update_object_by_state_t3_0xba_80DC5F8(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_facing_sprite_entry_state(object);
        break;
    case CUR_STATE_UPDATE:
        wait_for_related_action_battle_waitForRelatedObjectAction(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        break; /* no handler: outside the state table */
    }
    update_object_sprite_object_updateSprite(object);
}

Next t3_0xba_80DC5F8(void) {
    update_object_by_state_t3_0xba_80DC5F8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initFacingSpriteEntryState ── */
SpriteCollisionInit init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(u32 packed_anim,
                                                                                          u32 packed_collision,
                                                                                          BattleObject *object);

UnscalableResult release_battle_object_memory(BattleObject *obj);

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_initFacingSpriteEntryState(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_initFacingSpriteEntryState(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

void set_coordinates_from_panels(BattleObject *battleObject);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_initFacingSpriteEntryState(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_initFacingSpriteEntryState(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

void wait_for_related_action_battle_waitForRelatedObjectAction(BattleObject *object);

enum {
    ENTRY_SPRITE_ANIM = 0x1044,         /* packed sprite/animation of the entry object */
    ENTRY_COLLISION_SETUP = 0x56050300, /* packed collision data of the entry object */
    ENTRY_X_OFFSET = 0x280000,          /* shift along the facing direction */
    ENTRY_COLLISION_REGION = 0x28,
    ENTRY_SOUND = 0xF3
};

/* battle_initFacingSpriteEntryState (080DC61C): brings a battle object onto the field
 * as a facing sprite entry. If sprite/collision setup fails, the object's memory is
 * freed and nothing else happens. Otherwise the object is flagged, its flip and panel
 * position are synced, its X is shifted by the facing direction, its collision region
 * is set, the entry sound plays, and the object moves into the update state and waits
 * on its related action. */
void init_facing_sprite_entry_state(BattleObject *object) {
    SpriteCollisionInit init = init_sprite_and_collision_battleObject_initSpriteAndCollision_8011504(
        ENTRY_SPRITE_ANIM, ENTRY_COLLISION_SETUP, object);

    if (init.created == 0) {
        release_battle_object_memory(object);
        return;
    }

    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Copy the flip state onto the sprite and snap the object to its panel. */
    u32 flip = call_object_getFlip_battle_initFacingSpriteEntryState(object);
    call_sprite_setFlip_battle_initFacingSpriteEntryState(flip, (uintptr_t)object);
    set_coordinates_from_panels(object);

    /* Nudge X by the facing direction. */
    u32 front_direction = call_object_getFrontDirection_battle_initFacingSpriteEntryState(object);
    object->XCoord += front_direction * ENTRY_X_OFFSET;

    call_object_setCollisionRegion_battle_initFacingSpriteEntryState(ENTRY_COLLISION_REGION, object);

    /* Play the entry sound, then switch the object to its update state.
     * The sound's second argument is given as 0: its returned flags are not read here. */
    play_sound_effect(ENTRY_SOUND, 0);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    wait_for_related_action_battle_waitForRelatedObjectAction(object);
}

/* battle_initFacingSpriteEntryState: inputs r5 (object), r6, r7, r8.
 * r4 and lr are held across the call, which runs register code further down. */
Next battle_initFacingSpriteEntryState(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_facing_sprite_entry_state(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_waitForRelatedObjectAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_waitForRelatedObjectAction(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

void remove_collision_data_object_removeCollisionData(BattleObject *object);
u32 highlight_front_area_panels(BattleObject *battleObject);
u32 present_collision_data(BattleObject *battle_object);

/* Per-frame update for a battle object waiting on its related object's action.
 * Initializes the phase on first entry, keeps waiting while the related object
 * is on the expected action and the timer has not run out, otherwise clears the
 * collision region and moves the object to CUR_STATE_DESTROY. Then highlights
 * the front-area panels and presents the collision data. */
void wait_for_related_action_battle_waitForRelatedObjectAction(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);

    /* First frame of this phase: reset the timer and mark the phase as started. */
    if (object->PhaseInitialized == 0) {
        object->Timer = 0;
        /* Stored in PhaseInitialized once the timer has been reset */
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Keep waiting while the related object is on the expected action and the
     * timer (incremented each frame) has not passed the limit in Param3. */
    bool stillWaiting = false;
    BattleObject *relatedObject = object->RelatedObject1Ptr;
    u8 relatedAction = relatedObject->CurAction;
    if (relatedAction == object->Param2) {
        CollisionData *collisionData = object->CollisionDataPtr;
        if (collisionData->FlagsFromCollision != 0) {
            call_object_clearCollisionRegion_battle_waitForRelatedObjectAction(object);
        }

        /* The timer is compared before it is truncated to 16 bits. */
        s32 timer = object->Timer + 1;
        object->Timer = timer;
        stillWaiting = timer <= object->Param3;
    }

    if (!stillWaiting) {
        call_object_clearCollisionRegion_battle_waitForRelatedObjectAction(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    highlight_front_area_panels(object);
    present_collision_data(object);
}

/* battle_waitForRelatedObjectAction: the object pointer and the caller's
 * context values come in; the saved value and return address are kept across
 * the calls. */
Next battle_waitForRelatedObjectAction(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    wait_for_related_action_battle_waitForRelatedObjectAction(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectBA ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_ATTACK_OBJECT_INDEX_battle_spawnObjectBA = 0xBA /* type 3 battle object that this helper spawns */
};

/* Spawn the attack object (type 3) and, if a slot was free, initialize it at
 * the given panel with the given element, on behalf of the owner object. */
SpawnObjectBAResult spawn_object_ba(u32 x, u32 y, u32 z, u32 spawnArg, u32 params, BattleObject *owner, u32 damage) {
    SpawnObjectBAResult result = {z, owner};

    /* the spawner receives the panel row, element and spawn argument as they came in */
    SpawnedBattleObject spawned = spawn_type3(PANEL_ATTACK_OBJECT_INDEX_battle_spawnObjectBA, y, z, spawnArg, params);

    if (spawned.object != NULL) {
        BattleObject *object = spawned.object;

        basic_battle_object_initialize(object, x, y, z, owner, damage);
    }

    return result;
}

Next battle_spawnObjectBA(void) {
    SpawnObjectBAResult result = spawn_object_ba(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = (u32)(uintptr_t)result.owner;
    RETURN_TO_CALLER();
}

/* ── battle_highlightFrontAreaPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
typedef struct {
    u32 facing_multiplier;
    u32 direction_flip;
} call_object_getFrontDirection_result_battle_highlightFrontAreaPanels;
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline call_object_getFrontDirection_result_battle_highlightFrontAreaPanels
call_object_getFrontDirection_battle_highlightFrontAreaPanels(BattleObject *obj) {
    FrontDirection result = front_direction_of(obj);
    return (call_object_getFrontDirection_result_battle_highlightFrontAreaPanels){result.facing_multiplier,
                                                                                  result.direction_flip};
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_battle_highlightFrontAreaPanels(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

/* Front-area offset table at A_byte_80DC6FC: (dx, dy) signed byte pairs, ended by dx == 0x7F.
 * dx is scaled by the object's facing direction; dy is not. */
#define FRONT_AREA_TABLE_END 0x7F

/* Highlight every panel in the front area of a battle object.
 * Returns the r1 result of the last highlight call. */
u32 highlight_front_area_panels(BattleObject *battleObject) {
    call_object_getFrontDirection_result_battle_highlightFrontAreaPanels facing =
        call_object_getFrontDirection_battle_highlightFrontAreaPanels(battleObject);
    u32 direction = facing.facing_multiplier;
    u32 lastR1 = facing.direction_flip; /* kept in case the table is empty; it never is in practice */

    const Rec_byte_80DC6FC *entry = byte_80DC6FC;
    for (;;) {
        s32 dx = entry->unk_00;
        if (dx == FRONT_AREA_TABLE_END) {
            break;
        }
        s32 dy = entry->unk_01;

        u32 panelX = dx * direction + battleObject->PanelX;
        u32 panelY = dy + battleObject->PanelY;
        lastR1 = call_object_highlightPanel_battle_highlightFrontAreaPanels(panelX, panelY);

        entry += 1;
    }
    return lastR1;
}

/* battle_highlightFrontAreaPanels(r5 = battle object) -> r1
 * r4 and r6 are saved and restored by the original, so they are left untouched here. */
Next battle_highlightFrontAreaPanels(void) {
    R1 = highlight_front_area_panels(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0xbb_80DC70C ── */
void init_fly_in_enemy(BattleObject *object);
void enemy_step_collision_timers(BattleObject *enemy);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Runs the handler for the state of battle object type 3, index 0xBB, then advances its sprite. */
static void run_object_state_t3_0xbb(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_fly_in_enemy(object);
        break;
    case CUR_STATE_UPDATE:
        enemy_step_collision_timers(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0xbb_80DC70C(r5 = battle object) */
Next t3_0xbb_80DC70C(void) {
    u32 saved_r7 = R7;
    run_object_state_t3_0xbb(G(BattleObject, R5));
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initFlyAwayState ── */
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
u32 battle_object_init_body(u32 packed_anim, u32 packed_collision, BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void enemy_step_collision_timers(BattleObject *enemy);

enum {
    FLY_IN_START_DISTANCE = 80 << 16,   /* behind its panel, 16.16 */
    FLY_IN_START_HEIGHT = 160 << 16,    /* above its panel, 16.16 */
    FLY_IN_PACKED_SPRITE = 0x100D,      /* animation, category and index for battle_object_init_body() */
    FLY_IN_PACKED_COLLISION = 0x4050300 /* collision types and hit modifier for it */
};

/* Sets up an enemy that flies in: it starts behind and above its panel, without a collision region. Then
 * runs its first update. */
void init_fly_in_enemy(BattleObject *object) {
    object->FuturePanelX = object->PanelX;
    object->FuturePanelY = object->PanelY;
    set_coordinates_from_panels(object);
    object->XCoord -= front_direction_of(object).facing_multiplier * FLY_IN_START_DISTANCE;
    object->ZCoord = FLY_IN_START_HEIGHT;

    battle_object_init_body(FLY_IN_PACKED_SPRITE, FLY_IN_PACKED_COLLISION, object);
    object->Flags |= OBJECT_FLAG_VISIBLE;
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    enemy_step_collision_timers(object);
}

/* battle_initFlyAwayState(r5 = battle object) */
Next battle_initFlyAwayState(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    init_fly_in_enemy(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_enemyStepCollisionTimers ── */
void fly_in_descend_update(BattleObject *obj, u32 sound_arg);
void move_along_path_phase(BattleObject *obj);
void update_moving_object_sub_80DC92C(BattleObject *obj);
void tick_battle_object_phase(BattleObject *obj);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
highlight_result highlight_panel(u32 column, u32 row);
u32 present_collision_data(BattleObject *battle_object);

enum { FLYING_ENEMY_REGION = 1, FLYING_ENEMY_HIT_FRAMES = 8 };

/* CurAction values (byte offsets into the handler table) */
enum {
    FLYING_ENEMY_DESCEND = 0,
    FLYING_ENEMY_FOLLOW_PATH = 4,
    FLYING_ENEMY_CHECK_PANEL = 8,
    FLYING_ENEMY_VANISH = 0xC
};

static void run_flying_enemy_action(BattleObject *enemy) {
    switch (enemy->CurAction) {
    case FLYING_ENEMY_DESCEND:
        fly_in_descend_update(enemy, 0);
        break;
    case FLYING_ENEMY_FOLLOW_PATH:
        move_along_path_phase(enemy);
        break;
    case FLYING_ENEMY_CHECK_PANEL:
        update_moving_object_sub_80DC92C(enemy);
        break;
    case FLYING_ENEMY_VANISH:
        tick_battle_object_phase(enemy);
        break;
    default: /* past the handler table */
        break;
    }
}

/* Per-frame update of an enemy that flies in. A hit takes its collision region away for 8 frames
 * (ExtraWord74 counts them, ExtraWord70 counts the hits on this panel); it also gets the region back when
 * it reaches another panel. Then its panel is highlighted and its collision put back on the panels. */
void enemy_step_collision_timers(BattleObject *enemy) {
    CollisionData *collision = enemy->CollisionDataPtr;
    remove_collision_data_object_removeCollisionData(enemy);

    if (collision->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(enemy);
        enemy->ExtraWord70++;
        enemy->ExtraWord74 = FLYING_ENEMY_HIT_FRAMES;
    }

    if (enemy->CurAction != FLYING_ENEMY_DESCEND && enemy->CurAction != FLYING_ENEMY_VANISH && collision->Region == 0) {
        s32 frames_left = enemy->ExtraWord74;
        enemy->ExtraWord74 = frames_left - 1;
        if (frames_left <= 1) {
            set_collision_region_object_setCollisionRegion(enemy, FLYING_ENEMY_REGION);
        }
    }

    u16 panel_before = collision->PanelXY;
    run_flying_enemy_action(enemy);
    collision = enemy->CollisionDataPtr;
    if (collision->PanelXY != panel_before) {
        enemy->ExtraWord70 = 0;
        if (enemy->CurAction != FLYING_ENEMY_VANISH) {
            set_collision_region_object_setCollisionRegion(enemy, FLYING_ENEMY_REGION);
        }
    }

    highlight_panel(collision->PanelX, collision->PanelY);
    present_collision_data(enemy);
}

/* battle_enemyStepCollisionTimers(r5 = battle object) */
Next battle_enemyStepCollisionTimers(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    enemy_step_collision_timers(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_flyInDescendPhaseUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_flyInDescendPhaseUpdate(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_flyInDescendPhaseUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_battle_flyInDescendPhaseUpdate(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

u32 object_checkMoveTargetReached(void);
/* generated wrapper: object_checkMoveTargetReached_80DC9EC calls its typed function object_checkMoveTargetReached directly (C values, no guest registers) */
static inline u32 call_object_checkMoveTargetReached_80DC9EC(void) {
    return object_checkMoveTargetReached();
}

/* battle_flyInDescendPhaseUpdate (080DC7FC): flying object drops onto its target panel.
 * Frame 1 of the phase: pick the launch velocities.
 * Then count down the timer, playing a sound at 10 frames left. While the timer
 * runs, the object moves by its velocities. When it expires, the object lands
 * and picks the next action from whether it reached its target. */

#define FLY_IN_START_TIMER        0x14
#define FLY_IN_SOUND_TIMER        0x0A
#define FLY_IN_SOUND_ID           0x140       /* 0x41 + 0xFF */
#define FLY_IN_X_SPEED_SCALE      0x40000     /* multiplied by the front direction */
#define FLY_IN_Z_LAUNCH_VELOCITY  0xFFF80000u /* upward launch */
#define FLY_IN_ACTION_NOT_REACHED 4
#define FLY_IN_ACTION_REACHED     8

void fly_in_descend_update(BattleObject *obj, u32 sound_arg) {
    /* First frame of the phase: set the launch velocities. */
    if (obj->PhaseInitialized == 0) {
        u32 front = call_object_getFrontDirection_battle_flyInDescendPhaseUpdate(obj);
        obj->XVelocity = front * FLY_IN_X_SPEED_SCALE;
        obj->ZVelocity = FLY_IN_Z_LAUNCH_VELOCITY;
        obj->Timer = FLY_IN_START_TIMER;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Play the descent sound when the timer reaches the cue point. */
    if (obj->Timer == FLY_IN_SOUND_TIMER) {
        call_PlaySoundEffect_battle_flyInDescendPhaseUpdate(FLY_IN_SOUND_ID, sound_arg);
    }

    /* Count down. The original branches on the signed 32-bit result
     * (timer - 1 > 0), so the descent continues while that is positive. */
    {
        s32 remaining = obj->Timer - 1;
        obj->Timer = remaining;

        if (remaining > 0) {
            /* Still airborne: integrate position and height. */
            obj->XCoord = obj->XCoord + obj->XVelocity;
            obj->ZCoord = obj->ZCoord + obj->ZVelocity;
            return;
        }
    }

    /* Landed: snap to the ground and restore the collision region. */
    obj->ZCoord = 0;
    call_object_setCollisionRegion_battle_flyInDescendPhaseUpdate(1, obj);

    /* Remember the panel the object landed on. */
    obj->ExtraWord68 = obj->PanelX;
    obj->ExtraWord6c = obj->PanelY;
    obj->ExtraWord78 = 0;
    obj->ExtraWord7c = 0;

    /* Choose the next action from whether the target was reached.
     * NOTE: the original passes PanelX in r0 and PanelY in r1 to this call,
     * but the generated wrapper declares no parameters. Confirm the tool
     * supplies those two values, or the result will differ. */
    {
        u32 reached = call_object_checkMoveTargetReached_80DC9EC();
        if (reached != 0) {
            obj->CurAction = FLY_IN_ACTION_REACHED;
        } else {
            obj->CurAction = FLY_IN_ACTION_NOT_REACHED;
        }
    }

    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Thin adapter: r5 = battle object, r2 = argument passed through to PlaySoundEffect. */
Next battle_flyInDescendPhaseUpdate(void) {
    fly_in_descend_update(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_moveAlongPathPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_panelSolidBits(u32 object, u32 position);
/* generated wrapper: object_isPanelSolid calls its typed function object_panelSolidBits directly (C values, no guest registers) */
static inline bool call_object_isPanelSolid_object_moveAlongPathPhase(u32 object, u32 position) {
    u32 result = object_panelSolidBits(object, position);
    return result == 0;
}

FacingPanelResult find_facing_panel(BattleObject *obj);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 column;
    u32 row;
} call_convertXYToPanelXY_800E258_result_object_moveAlongPathPhase;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result_object_moveAlongPathPhase
call_convertXYToPanelXY_800E258_object_moveAlongPathPhase(u32 r0, u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result_object_moveAlongPathPhase){result.column, result.row};
}

u32 object_checkMoveTargetReached(void);
/* generated wrapper: object_checkMoveTargetReached_80DC9EC calls its typed function object_checkMoveTargetReached directly (C values, no guest registers) */
static inline u32 call_object_checkMoveTargetReached_80DC9EC_object_moveAlongPathPhase(void) {
    return object_checkMoveTargetReached();
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_moveAlongPathPhase(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_object_moveAlongPathPhase;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_object_moveAlongPathPhase
call_object_getCoordinatesForPanels_object_moveAlongPathPhase(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_object_moveAlongPathPhase){result.x, result.y};
}

LerpedPoint lerp_coordinates(u32 x0, u32 y0, u32 x1, u32 y1, u32 elapsed, u32 total);
typedef struct {
    u32 x;
    u32 y;
} call_object_getLerpedCoordinates_result;
/* generated wrapper: object_getLerpedCoordinates calls its typed function lerp_coordinates directly (C values, no guest registers) */
static inline call_object_getLerpedCoordinates_result call_object_getLerpedCoordinates(u32 x0, u32 y0, u32 x1, u32 y1,
                                                                                       u32 elapsed, u32 total) {
    LerpedPoint result = lerp_coordinates(x0, y0, x1, y1, elapsed, total);
    return (call_object_getLerpedCoordinates_result){result.x, result.y};
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_object_moveAlongPathPhase(BattleObject *obj) {
    set_panels_from_object(obj);
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline bool call_object_isValidPanel_object_moveAlongPathPhase(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return result.valid == 0;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_moveAlongPathPhase(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Give up the move: release the collision region and go to the idle action (0x0C). */
static void abort_path_move(BattleObject *obj) {
    call_object_clearCollisionRegion_object_moveAlongPathPhase(obj);
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Capture the next path panel and facing, then refresh the collision panels. */
static void snapshot_path_state(BattleObject *obj) {
    FacingPanelResult next = find_facing_panel(obj);
    obj->ExtraWord78 = next.facing;
    obj->ExtraWord7c = next.row_step;
    obj->ExtraWord60 = next.x;
    obj->ExtraWord64 = next.y;
    update_collision_panels_object_updateCollisionPanels(obj);
}

/* One frame of the path-following movement phase. */
void move_along_path_phase(BattleObject *obj) {
    CollisionData *coll = obj->CollisionDataPtr;

    /* Not a solid panel: the move cannot continue. */
    if (call_object_isPanelSolid_object_moveAlongPathPhase(coll->PanelX, coll->PanelY)) {
        abort_path_move(obj);
        return;
    }

    /* First frame of the phase: capture the path state. */
    if (obj->PhaseInitialized == 0) {
        snapshot_path_state(obj);
        obj->Timer = 0;
        /* PhaseInitialized value once the path state has been captured */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Advance the timer; Param4 is the total duration in frames. */
    u32 duration = obj->Param4;
    u32 timer = obj->Timer + 1;
    obj->Timer = timer;

    /* Halfway: the panel the object is on is recomputed from its coordinates. */
    if (timer == (duration >> 1)) {
        call_convertXYToPanelXY_800E258_result_object_moveAlongPathPhase panel =
            call_convertXYToPanelXY_800E258_object_moveAlongPathPhase(obj->ExtraWord60, obj->ExtraWord64);
        coll = obj->CollisionDataPtr;
        coll->PanelX = panel.column;
        coll->PanelY = panel.row;
    }

    /* Timer finished: adopt the current panel as the new origin and check arrival. */
    if (timer == duration) {
        obj->ExtraWord68 = obj->PanelX;
        obj->ExtraWord6c = obj->PanelY;
        snapshot_path_state(obj);
        obj->Timer = 0;

        /* The arrival check takes no inputs. */
        if (call_object_checkMoveTargetReached_80DC9EC_object_moveAlongPathPhase() != 0) {
            call_object_setCoordinatesFromPanels_object_moveAlongPathPhase(obj);
            obj->CurAction = CUR_ACTION_DELAY_WAIT;
            obj->CurPhaseAndPhaseInitialized = 0;
            return;
        }
    }

    /* Interpolate the object's position between the path endpoints. */
    call_object_getCoordinatesForPanels_result_object_moveAlongPathPhase origin =
        call_object_getCoordinatesForPanels_object_moveAlongPathPhase(obj->ExtraWord68, obj->ExtraWord6c);
    call_object_getLerpedCoordinates_result pos =
        call_object_getLerpedCoordinates(origin.x, origin.y, obj->ExtraWord60, obj->ExtraWord64, obj->Timer, duration);
    obj->XCoord = pos.x;
    obj->YCoord = pos.y;
    call_object_setPanelsFromCoordinates_object_moveAlongPathPhase(obj);

    /* If the panel under the object is no longer valid, abandon the move. */
    coll = obj->CollisionDataPtr;
    if (call_object_isValidPanel_object_moveAlongPathPhase(coll->PanelX, coll->PanelY)) {
        abort_path_move(obj);
    }
}

/* object_moveAlongPathPhase: r5 = object -> r4; r4 and r7 are restored as on entry. */
Next object_moveAlongPathPhase(void) {
    u32 return_addr = LR, entry_r4 = R4, entry_r7 = R7;
    move_along_path_phase(G(BattleObject, R5));
    R4 = entry_r4;
    R7 = entry_r7;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_enemyCheckPanelAndSetAction_80DC92C ── */
u32 object_panelSolidBits(u32 object, u32 position);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_sub_80DC92C(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

u32 object_checkMoveTargetReached(void);
/* generated wrapper: object_checkMoveTargetReached_80DC9EC calls its typed function object_checkMoveTargetReached directly (C values, no guest registers) */
static inline u32 call_object_checkMoveTargetReached_80DC9EC_sub_80DC92C(void) {
    return object_checkMoveTargetReached();
}

enum {
    PANEL_ACTION_END_MOVE = 0x4,   /* target not reached, or the move count is at its limit */
    PANEL_ACTION_PANEL_LOST = 0xC, /* the panel underneath is no longer solid */
    MOVE_COUNT_LIMIT = 3
};

static void set_action(BattleObject *obj, u32 action) {
    obj->CurAction = action;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Per-frame check of a moving battle object: switch action if the panel under its
 * collision region stops being solid, or once its movement is over. */
void update_moving_object_sub_80DC92C(BattleObject *obj) {
    CollisionData *collision = obj->CollisionDataPtr;

    if (object_panelSolidBits(collision->PanelX, collision->PanelY) == 0) {
        call_object_clearCollisionRegion_sub_80DC92C(obj);
        set_action(obj, PANEL_ACTION_PANEL_LOST);
        return;
    }

    /* A reached target keeps the current action while the move count is below the limit. */
    if (call_object_checkMoveTargetReached_80DC9EC_sub_80DC92C() != 0 && (s32)obj->ExtraWord70 < MOVE_COUNT_LIMIT) {
        return;
    }
    set_action(obj, PANEL_ACTION_END_MOVE);
}

Next battle_enemyCheckPanelAndSetAction_80DC92C(void) {
    update_moving_object_sub_80DC92C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_enemyActionTimedDestroy_80DC964 ── */
/* Battle-object phase tick. On the first call of a phase (PhaseInitialized == 0),
 * start the animation, set a 5-tick timer and mark the phase as initialized.
 * Each call counts the timer down; when it reaches zero or below, switch the
 * object's state to DESTROY. */
void tick_battle_object_phase(BattleObject *obj) {
    s32 remaining;

    if (obj->PhaseInitialized == 0) {
        obj->CurAnim = 1;
        obj->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* The timer is a u16; the decrement is compared as a signed 32-bit value. */
    remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_enemyActionTimedDestroy_80DC964(r5 = battle object) -> nothing; flags and r0 are clobbered. */
Next battle_enemyActionTimedDestroy_80DC964(void) {
    tick_battle_object_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectBBAndInit ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize_battle_spawnObjectBBAndInit(BattleObject *object, u32 panelX,
                                                                               u32 panelY, u32 element,
                                                                               BattleObject *relatedObject,
                                                                               u32 damageCounterDisabler) {
    return basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_ATTACK_OBJECT_INDEX = 0xBB /* type-3 object that this function spawns */
};

/* battle_spawnObjectBBAndInit: 080DC986-080DC99C THUMB.
 * Spawns the type-3 attack object and, if a slot was free, initializes it as a
 * basic battle object. Hands back the init result (or the panel column when
 * nothing spawned), the element and the related object. */
SpawnObjectBBResult spawn_object_bb_and_init(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler) {
    /* The spawner takes the panel row and element as its first two coordinates. */
    SpawnedBattleObject spawn = spawn_type3(SPAWNED_ATTACK_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);
    u32 initValue = panelX;

    if (spawn.object != NULL) {
        initValue = call_BasicBattleObjectInitialize_battle_spawnObjectBBAndInit(spawn.object, panelX, panelY, element,
                                                                                 relatedObject, damageCounterDisabler);
    }

    return (SpawnObjectBBResult){initValue, element, (uintptr_t)relatedObject};
}

/* Thin adapter. The spawner leaves the other output registers as they were. */
Next battle_spawnObjectBBAndInit(void) {
    SpawnObjectBBResult res = spawn_object_bb_and_init(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R3 = res.r3;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectBBOnFilteredFrontPanel ── */
/*
 * battle_spawnObjectBBOnFilteredFrontPanel: Looks up the first panel in front of the battle object matching a
 * type filter, and if found spawns battle object #0xBB there with forwarded arguments.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080DC99C-080DC9EC
 * THUMB, bn6f asm31.s:85823). Contract: inputs r0 r1 r2 r4 r5 r6 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_spawnObjectBBOnFilteredFrontPanel_typed) */
static Next L_battle_spawnObjectBBOnFilteredFrontPanel(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, lr = LR;
    /* 080DC99C: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080DC99E: sub sp, sp, #0x14 */
    SP = SP - 0x14;
    /* 080DC9A0: str r0, [sp] */
    ST32(SP, r0);
    /* 080DC9A2: str r1, [sp,#4] */
    ST32(SP + 4, r1);
    /* 080DC9A4: str r2, [sp,#8] */
    ST32(SP + 8, r2);
    /* 080DC9A6: str r4, [sp,#0xc] */
    ST32(SP + 0xC, r4);
    /* 080DC9A8: str r6, [sp,#0x10] */
    ST32(SP + 0x10, r6);
    /* 080DC9AA: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6) LR = (u32)0x80DC9AE | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80DC9AE, R2, R3, R4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80DC9AE);
    }
    /* 080DC9AE: mov r4, r0 */
    r4 = r0;
    /* 080DC9B0: ldr r0, [sp] */
    r0 = LD32(SP);
    /* 080DC9B2: ldr r1, [sp,#4] */
    r1 = LD32(SP + 4);
    /* 080DC9B4: ldrb r3, [r5,#0x16] */
    r3 = LD8(r5 + 0x16);
    /* 080DC9B6: lsl r3, r3, #3 */
    r3 = (r3 << 3);
    /* 080DC9B8: ldr r2, off_80DC9D8 // =byte_80DC9DC */
    r2 = A_byte_80DC9DC;
    /* 080DC9BA: add r3, r3, r2 */
    r3 = r3 + r2;
    /* 080DC9BC: ldr r2, [r3] */
    r2 = LD32(r3);
    /* 080DC9BE: ldr r3, [r3,#4] */
    r3 = LD32(r3 + 4);
    /* 080DC9C0: bl object_getFirstPanelInDirectionFiltered */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6) LR = (u32)0x80DC9C4 | 1u;
        CALL_LEAF(object_getFirstPanelInDirectionFiltered, 0x80DC9C4);
        SYNC_CHECK(0x80DC9C4, R5, R6);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80DC9C4);
    }
    /* 080DC9C4: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080DC9D2;
    }
    /* 080DC9C6: beq loc_80DC9D2 */
    /* 080DC9C8: ldr r2, [sp,#8] */
    r2 = LD32(SP + 8);
    /* 080DC9CA: ldr r4, [sp,#0xc] */
    r4 = LD32(SP + 0xC);
    /* 080DC9CC: ldr r6, [sp,#0x10] */
    r6 = LD32(SP + 0x10);
    /* 080DC9CE: bl battle_spawnObjectBBAndInit */
    {
        R2 = r2;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5) LR = (u32)0x80DC9D2 | 1u;
        CALL_LEAF(battle_spawnObjectBBAndInit, 0x80DC9D2);
        SYNC_CHECK(0x80DC9D2, R5);
        lr = LR;
        RET_ASSERT(0x80DC9D2);
    }
L_080DC9D2:;
    /* 080DC9D2: add sp, sp, #0x14 */
    SP = SP + 0x14;
    /* 080DC9D4: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r4, r5, r6, and LR is kept as GUEST_CALL keeps it
 */
static void battle_spawnObjectBBOnFilteredFrontPanel_typed(u32 a0, u32 a1, u32 a2, u32 a4, u32 battle_object, u32 a6) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R4 = a4;
    R5 = battle_object;
    R6 = a6;
    u32 return_address = LR;
    run(L_battle_spawnObjectBBOnFilteredFrontPanel);
    LR = return_address;
}

/*
 * battle_spawnObjectBBOnFilteredFrontPanel(r0 = a0, r1 = a1, r2 = a2, r4 = a4, r5 = battle_object, r6 = a6) ->
 * nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnObjectBBOnFilteredFrontPanel(void) {
    battle_spawnObjectBBOnFilteredFrontPanel_typed(R0, R1, R2, R4, R5, R6);
    return DONE;
}

/* ── object_checkMoveTargetReached_80DC9EC ── */
/* object_checkMoveTargetReached_80DC9EC: always reports "not reached" (returns 0). */
u32 object_checkMoveTargetReached(void) {
    return 0;
}

/* object_checkMoveTargetReached_80DC9EC(lr) -> r0 */
Next object_checkMoveTargetReached_80DC9EC(void) {
    R0 = object_checkMoveTargetReached();
    RETURN_TO_CALLER();
}

/* ── battle_panelHasTargetableObject ── */
/*
 * battle_panelHasTargetableObject: Returns 1 only if a panel of one of two specific status types at (x,y)
 * carries an object of the opposite panel-side key whose collision flags lack bits 1-2.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080DC9F0-080DCA38
 * THUMB, bn6f asm31.s:85872). Contract: inputs r0 r1 r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_panelHasTargetableObject_typed) */
static Next L_battle_panelHasTargetableObject(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080DC9F0: push {r5-r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080DC9F2: mov r6, r0 */
    r6 = r0;
    /* 080DC9F4: mov r7, r1 */
    r7 = r1;
    /* 080DC9F6: bl object_getPanelParameters */
    {
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80DC9FA | 1u;
        CALL_LEAF(object_getPanelParameters, 0x80DC9FA);
        SYNC_CHECK(0x80DC9FA, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80DC9FA);
    }
    /* 080DC9FA: ldrb r1, [r5,#0x16] */
    r1 = LD8(r5 + 0x16);
    /* 080DC9FC: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 080DC9FE: ldr r2, off_80DCA2C // =byte_80DCA30 */
    r2 = A_byte_80DCA30;
    /* 080DCA00: ldr r1, [r2,r1] */
    r1 = LD32(r2 + r1);
    /* 080DCA02: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_080DCA26;
    }
    /* 080DCA04: beq loc_80DCA26 */
    /* 080DCA06: mov r0, r6 */
    r0 = r6;
    /* 080DCA08: mov r1, r7 */
    r1 = r7;
    /* 080DCA0A: ldrb r2, [r5,#0x16] */
    r2 = LD8(r5 + 0x16);
    /* 080DCA0C: mov r3, #1 */
    r3 = 1;
    /* 080DCA0E: eor r2, r3 */
    r2 = r2 ^ r3;
    /* 080DCA10: bl battle_findStateEntryByTagBytes_800AE54 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80DCA14 | 1u;
        CALL_LEAF(battle_findStateEntryByTagBytes_800AE54, 0x80DCA14);
        SYNC_CHECK(0x80DCA14, R5);
        r0 = R0;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80DCA14);
    }
    /* 080DCA14: mov r5, r0 */
    r5 = ADDS(r0, 0);
    nz = r5;
    /* 080DCA16: beq loc_80DCA26 */
    if (COND_EQ) {
        goto L_080DCA26;
    }
    /* 080DCA18: bl object_getFlag // () -> int */
    {
        R5 = r5;
        SYNC_SNAP(R2, R3, R6, R7) LR = (u32)0x80DCA1C | 1u;
        CALL_LEAF(object_getFlag, 0x80DCA1C);
        SYNC_CHECK(0x80DCA1C, R2, R3, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80DCA1C);
    }
    /* 080DCA1C: mov r1, #6 */
    r1 = 6;
    /* 080DCA1E: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_080DCA26;
    }
    /* 080DCA20: bne loc_80DCA26 */
    /* 080DCA22: mov r0, #1 */
    r0 = 1;
    /* 080DCA24: pop {r5-r7,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
L_080DCA26:;
    /* 080DCA26: mov r0, #0 */
    r0 = 0;
    /* 080DCA28: pop {r5-r7,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void battle_panelHasTargetableObject_typed(u32 tile_x, u32 tile_y, u32 a5) {
    R0 = tile_x;
    R1 = tile_y;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_panelHasTargetableObject);
    LR = return_address;
}

/*
 * battle_panelHasTargetableObject(r0 = tile_x, r1 = tile_y, r5 = a5) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_panelHasTargetableObject(void) {
    battle_panelHasTargetableObject_typed(R0, R1, R5);
    return DONE;
}

/* ── object_getNextPanelCoordsTowardDiagonalPlayer_80DCA38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FindPlayerResult find_player_actor(u32 alliance);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_sub_80DCA38(u32 alliance) {
    u32 actor = (u32)(uintptr_t)find_player_actor(alliance).actor;
    return actor ? G(BattleObject, actor) : NULL;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80DCA38(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80DCA38;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80DCA38 call_object_getCoordinatesForPanels_sub_80DCA38(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80DCA38){result.x, result.y};
}

/* Screen coordinates of the target panel, the facing direction and the
 * vertical step toward the opposing player (0, 1 or -1). */

s32 abs_s32(s32 v) {
    return v < 0 ? -v : v;
}

/* Finds the panel in front of obj. If the nearest opposing player stands on a
 * diagonal of equal distance in the facing direction, the target is also one
 * step toward that player.
 * FIXED BUG (docs/ORIGINAL_BUGS.md, 5): without a player it is the panel straight ahead. The original then uses a stack
 * word it never set as the column step. */
FacingPanelResult find_facing_panel(BattleObject *obj) {
    FacingPanelResult out;
    u32 dir = call_object_getFrontDirection_sub_80DCA38(obj);
    s32 step_y = 0;
    u32 target_x, target_y;
    BattleObject *player = call_battle_findPlayer_sub_80DCA38(obj->Alliance ^ 1);

    if (player != NULL) {
        s32 player_x = player->PanelX;
        s32 player_y = player->PanelY;
        s32 dx, dy, front_product;

        dx = player_x - obj->PanelX;
        dy = player_y - obj->PanelY;

        /* Player must lie in front of us (dir * dx > 0), on an equal-distance
         * diagonal, and not in the same row. */
        front_product = dir * dx;
        if (front_product > 0 && abs_s32(dx) == abs_s32(dy) && dy != 0) {
            step_y = (dy > 0) ? 1 : -1;
        }
    }

    /* The panel in front of obj, shifted one row toward the player when found. */
    target_x = obj->PanelX + dir;
    target_y = obj->PanelY + step_y;

    {
        call_object_getCoordinatesForPanels_result_sub_80DCA38 coords =
            call_object_getCoordinatesForPanels_sub_80DCA38(target_x, target_y);
        out.x = coords.x;
        out.y = coords.y;
    }
    out.facing = call_object_getFrontDirection_sub_80DCA38(obj);
    out.row_step = step_y;
    return out;
}

/* object_getNextPanelCoordsTowardDiagonalPlayer_80DCA38(r5 = battle object) -> r0..r3 */
Next object_getNextPanelCoordsTowardDiagonalPlayer_80DCA38(void) {
    FacingPanelResult result = find_facing_panel(G(BattleObject, R5));
    R0 = result.x;
    R1 = result.y;
    R2 = result.facing;
    R3 = result.row_step;
    RETURN_TO_CALLER();
}

/* ── object_getLerpedCoordinates ── */
/* Div via the GBA BIOS (SWI 6): signed quotient, truncated toward zero.
 * The remainder and abs-quotient outputs are unused by the caller, so only R0 is returned. */
static s32 bios_div_object_getLerpedCoordinates(s32 numerator, s32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* Moves (x0, y0) toward (x1, y1) by elapsed/total of the way.
 * Each axis is offset by (delta * elapsed) / total, with the BIOS division
 * truncating toward zero. All arithmetic wraps at 32 bits, as the original does. */
LerpedPoint lerp_coordinates(u32 x0, u32 y0, u32 x1, u32 y1, u32 elapsed, u32 total) {
    s32 dx = x1 - x0;
    s32 dy = y1 - y0;
    LerpedPoint p;

    p.x = x0 + bios_div_object_getLerpedCoordinates(dx * elapsed, total);
    p.y = y0 + bios_div_object_getLerpedCoordinates(dy * elapsed, total);
    return p;
}

/* object_getLerpedCoordinates: r0 = x0, r1 = y0, r2 = x1, r3 = y1, r6 = elapsed, r7 = total -> r0 = x, r1 = y */
Next object_getLerpedCoordinates(void) {
    LerpedPoint p = lerp_coordinates(R0, R1, R2, R3, R6, R7);
    R0 = p.x;
    R1 = p.y;
    RETURN_TO_CALLER();
}

/* ── object_getCoordinatesForPanelsWithOffset ── */
/*
 * object_getCoordinatesForPanelsWithOffset: Converts a panel column/row plus an object-local offset (fields
 * 0x12/0x13) into 16.16 fixed-point screen pixel coordinates.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080DCAFA-080DCB1C
 * THUMB, bn6f asm31.s:86023). Contract: inputs r0 r1 r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_getCoordinatesForPanelsWithOffset_typed) */
static Next L_object_getCoordinatesForPanelsWithOffset(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR;
    /* 080DCAFA: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080DCAFC: ldrb r2, [r5,#0x12] */
    r2 = LD8(r5 + 0x12);
    /* 080DCAFE: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 080DCB00: ldrb r2, [r5,#0x13] */
    r2 = LD8(r5 + 0x13);
    /* 080DCB02: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 080DCB04: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80DCB08 | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x80DCB08);
        SYNC_CHECK(0x80DCB08, R5);
        lr = LR;
        RET_ASSERT(0x80DCB08);
    }
    /* 080DCB08: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r5, and LR is kept as GUEST_CALL keeps it
 */
static void object_getCoordinatesForPanelsWithOffset_typed(u32 column, u32 row, u32 object_struct) {
    R0 = column;
    R1 = row;
    R5 = object_struct;
    u32 return_address = LR;
    run(L_object_getCoordinatesForPanelsWithOffset);
    LR = return_address;
}

/*
 * object_getCoordinatesForPanelsWithOffset(r0 = column, r1 = row, r5 = object_struct) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next object_getCoordinatesForPanelsWithOffset(void) {
    object_getCoordinatesForPanelsWithOffset_typed(R0, R1, R5);
    return DONE;
}

/* ── t3_0xc1_80DD34C ── */
/* the handlers of off_80DD364 (typed functions, called directly) */
void init_launched_object_sub_80DD382(BattleObject *obj);
void update_collision_and_dispatch(BattleObject *object);
void destroy_on_frame_flag(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of a battle object: run the handler for its current state
 * (battle_initMovingAttackObject_80DD382, collision and dispatch, or destroy), then update its sprite. */
static void update_object_by_state_t3_0xc1_80DD34C(BattleObject *obj) {
    /* CurState is a byte offset into the table of handler pointers */
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_launched_object_sub_80DD382(obj);
        break;
    case CUR_STATE_UPDATE:
        update_collision_and_dispatch(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_on_frame_flag(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf725b500) */
        break;
    }
    update_object_sprite_object_updateSprite(obj);
}

/* t3_0xc1_80DD34C(r5 = battle object); r5 still holds the object on return */
Next t3_0xc1_80DD34C(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_object_by_state_t3_0xc1_80DD34C(G(BattleObject, object));
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_destroyOnFrameFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_object_destroyOnFrameFlag(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Animation frame flag that marks the object's last frame. */
#define FRAME_FLAG_DESTROY 0x80

/* Destroy the object once its current sprite frame carries the destroy flag. */
void destroy_on_frame_flag(BattleObject *object) {
    u32 frame_flags = call_sprite_getFrameParameters_object_destroyOnFrameFlag((ObjectHeader *)object);

    if (frame_flags & FRAME_FLAG_DESTROY) {
        release_battle_object_object_genericDestroy(object);
    }
}

/* object_destroyOnFrameFlag(r5 = object) */
Next object_destroyOnFrameFlag(void) {
    destroy_on_frame_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initMovingAttackObject_80DD382 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80DD382(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80DD382(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80DD382(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80DD382(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80DD382(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80DD382(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80DD382(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);

UnscalableResult release_battle_object_memory(BattleObject *obj);

CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_sub_80DD382(u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80DD382(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    PANEL_START_OFFSET_X = 0x18,
    SPEED_X = 0x38000,
    SPEED_Y = 0xC000,
    PARAM1_FAST_VARIANT = 3,
    LAUNCH_SPRITE_LOAD_FLAGS = 0x80,
    LAUNCH_SPRITE_CATEGORY = 0x10,
    LAUNCH_SPRITE_INDEX = 0xD,
    COLLISION_SELF_TYPE_battle_initMovingAttackObject_80DD382 = 0xA,
    COLLISION_TARGET_TYPE_battle_initMovingAttackObject_80DD382 = 5,
    COLLISION_HIT_MODIFIER_battle_initMovingAttackObject_80DD382 = 3,
    LAUNCH_HIT_EFFECT_battle_initMovingAttackObject_80DD382 = 0xFF,
    LIFETIME_FRAMES_battle_initMovingAttackObject_80DD382 = 0x20,
    TIMER2_BASE_FRAMES = 0x1C,
    SFX_LAUNCH = 0x140
};

/* Init state of a battle object that flies off from its panel: set position and velocity,
 * load its sprite, create its collision, start its timers and play the launch sound.
 * If no collision data can be allocated, the object is freed instead. */
void init_launched_object_sub_80DD382(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_sub_80DD382(obj);
    u32 front = call_object_getFrontDirection_sub_80DD382(obj);

    /* start slightly ahead of the panel centre, with X velocity opposite to the front direction */
    obj->X16 = obj->X16 + PANEL_START_OFFSET_X * front;
    obj->XVelocity = 0u - SPEED_X * front;

    /* Param2 is a signed Y direction */
    s32 directionY = (s8)obj->Param2;
    u32 velocityY = SPEED_Y * directionY;
    if (obj->Param1 == PARAM1_FAST_VARIANT) {
        velocityY <<= 1;
    }
    obj->YVelocity = velocityY;

    load_object_sprite_sprite_load(LAUNCH_SPRITE_LOAD_FLAGS, LAUNCH_SPRITE_CATEGORY, LAUNCH_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    call_sprite_noShadow_sub_80DD382((ObjectHeader *)obj);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_sub_80DD382(0, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    call_sprite_setPalette_sub_80DD382(0, (ObjectHeader *)obj);
    call_sprite_setFlip_sub_80DD382(call_object_getFlip_sub_80DD382(obj), (uintptr_t)obj);

    CollisionData *collisionData = create_collision_data(obj).data;
    if (collisionData == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    u32 frozenSelfFlags = COLLISION_TARGET_TYPE_battle_initMovingAttackObject_80DD382;
    setup_collision_data_reporting_frozen_flags(
        collisionData, obj, obj, COLLISION_SELF_TYPE_battle_initMovingAttackObject_80DD382,
        COLLISION_TARGET_TYPE_battle_initMovingAttackObject_80DD382,
        COLLISION_HIT_MODIFIER_battle_initMovingAttackObject_80DD382, &frozenSelfFlags);
    call_object_setCollisionHitEffect_sub_80DD382(LAUNCH_HIT_EFFECT_battle_initMovingAttackObject_80DD382, obj);
    present_collision_data(obj);

    obj->ExtraWord64 = obj->Param3;

    /* the fast variant (double Y speed) lasts half as long */
    u32 param1 = obj->Param1;
    u32 timer = LIFETIME_FRAMES_battle_initMovingAttackObject_80DD382;
    if (param1 == PARAM1_FAST_VARIANT) {
        timer >>= 1;
    }
    obj->Timer = timer;
    u32 param1Times2 = param1 << 1;
    obj->Timer2 = TIMER2_BASE_FRAMES + param1Times2;

    /* the launch sound needs no extra parameter */
    call_PlaySoundEffect_sub_80DD382(SFX_LAUNCH, 0);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initMovingAttackObject_80DD382(r5 = battle object, r8) */
Next battle_initMovingAttackObject_80DD382(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 saved_lr = LR;
    init_launched_object_sub_80DD382(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionAndDispatch ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 battle_time_stop_flag(void);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 present_collision_data(BattleObject *battle_object);
void start_destroy_state_object_startDestroyState(BattleObject *object, BattleObject *object_addr);
void update_moving_object(BattleObject *obj_addr);
StepMoveXResult step_move_x(BattleObject *object, BattleObject *object_addr);
void step_velocity_and_panels(BattleObject *obj);

/* Collision flags that make the object give up its collision region and remember
 * the panel it was hit on. */
#define COLLISION_FLAGS_DROP_REGION 0x1E800000

enum {
    /* CurAction values: byte offsets of the action handlers */
    ACTION_LAUNCHED_FLIGHT = 0,
    ACTION_MOVE_X = 4,
    ACTION_VELOCITY_AND_PANELS = 8,
    ACTION_START_DESTROY = 0xC,

};

/* Per-frame update of a colliding battle object: refresh its collision data, run its
 * current action, then either present the collision for its panel or start destroying it.
 * Outside of time stop, a nonzero battle-over check also starts destroying it. */
void update_collision_and_dispatch(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    /* The battle-over check is skipped during time stop. */
    if (battle_time_stop_flag() == 0 && check_battle_over().result != 0) {
        start_destroy_state_object_startDestroyState(object, object);
        return;
    }

    if (object->CollisionDataPtr->FlagsFromCollision & COLLISION_FLAGS_DROP_REGION) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->ExtraWord60 = object->PanelXY;
    }

    switch (object->CurAction) {
    case ACTION_LAUNCHED_FLIGHT:
        update_moving_object(object);
        break;
    case ACTION_MOVE_X:
        step_move_x(object, object);
        break;
    case ACTION_VELOCITY_AND_PANELS:
        step_velocity_and_panels(object);
        break;
    case ACTION_START_DESTROY:
        start_destroy_state_object_startDestroyState(object, object);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    /* Restore a cleared region once the object has moved off the remembered panel. */
    if (object->CurState != CUR_STATE_DESTROY && object->CollisionDataPtr->Region == 0 &&
        object->PanelXY != object->ExtraWord60) {
        set_collision_region_object_setCollisionRegion(object, 1);
    }

    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(object);
    if (panel.resultX != 0) {
        present_collision_data(object);
    } else {
        start_destroy_state_object_startDestroyState(object, object);
    }
}

/* object_updateCollisionAndDispatch(r5 = battle object). The object register is held
 * across the update, as some callees run code that can change it. */
Next object_updateCollisionAndDispatch(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_collision_and_dispatch(G(BattleObject, R5));
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_stepLaunchedFlight_80DD4B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 step_spawn_afterimage(BattleObject *object);
/* generated wrapper: object_stepSpawnAfterimage calls its typed function step_spawn_afterimage directly (C values, no guest registers) */
static inline void call_object_stepSpawnAfterimage_sub_80DD4B0(BattleObject *object) {
    step_spawn_afterimage(object);
}

void step_accel_x_while_timer(BattleObject *obj);
/* generated wrapper: object_stepAccelXWhileTimer calls its typed function step_accel_x_while_timer directly (C values, no guest registers) */
static inline void call_object_stepAccelXWhileTimer_sub_80DD4B0(BattleObject *obj) {
    step_accel_x_while_timer(obj);
}

ObjectPanelUpdate update_object_panels(BattleObject *obj);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_80DD4B0(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

u32 check_panel_under_object(BattleObject *object);
/* generated wrapper: battleObject_checkPanelUnderObject_80DD5C8 calls its typed function check_panel_under_object directly (C values, no guest registers) */
static inline void call_sub_80DD5C8_sub_80DD4B0(BattleObject *object) {
    check_panel_under_object(object);
}

enum { ACTION_AFTER_TIMER_EXPIRES = 4 };

/* One frame of a launched battle object: leave an afterimage, move by its velocity
 * and accelerate, refresh its panel position and collision, and count down its timer.
 * When the timer runs out, switch to action 4. Finally check the panel under it. */
void update_moving_object(BattleObject *obj) {
    call_object_stepSpawnAfterimage_sub_80DD4B0(obj);

    obj->XCoord += obj->XVelocity;
    obj->YCoord += obj->YVelocity;
    call_object_stepAccelXWhileTimer_sub_80DD4B0(obj);

    update_object_panels(obj);
    call_object_updateCollisionPanels_sub_80DD4B0(obj);

    if (--obj->Timer == 0) {
        obj->CurAction = ACTION_AFTER_TIMER_EXPIRES;
        obj->CurPhaseAndPhaseInitialized = 0;
    }

    call_sub_80DD5C8_sub_80DD4B0(obj);
}

/* battleObject_stepLaunchedFlight_80DD4B0(r5 = battle object) */
Next battleObject_stepLaunchedFlight_80DD4B0(void) {
    /* The callees can overwrite r4, r5 and r6, which this function preserves for its caller. */
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 saved_r6 = R6;
    update_moving_object(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_stepMoveX ── */
u32 step_spawn_afterimage(BattleObject *object);
void step_accel_x_while_timer(BattleObject *obj_addr);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
u32 is_value_in_range(s32 value, s32 bound_a, s32 bound_b);
u32 check_panel_under_object(BattleObject *object);
JumpTickResult battle_jump_launch_tick(BattleObject *obj, BattleObject *objAddr, u32 spare1, u32 spare2, u32 spare3,
                                       u32 untouched);

/* The action entered when a moving object reaches its stop point with Param4 set */
#define ACTION_AFTER_MOVE_X 8

#define ADD_OPERAND_SIGN_BIT     0x80000000u /* most negative 32-bit value */
#define ADD_OPERAND_MAX_POSITIVE 0x7FFFFFFFu /* most positive 32-bit value */
#define ADD_OPERAND_ALL_ONES     0xFFFFFFFFu /* -1 */

void flags_as_addition(StepMoveXResult *result, bool z, bool n, bool c, bool v) {
    u32 lhs, rhs;

    if (z) {
        if (v) {
            lhs = ADD_OPERAND_SIGN_BIT;
            rhs = ADD_OPERAND_SIGN_BIT;
        } else if (c) {
            lhs = 1;
            rhs = ADD_OPERAND_ALL_ONES;
        } else {
            lhs = 0;
            rhs = 0;
        }
    } else if (n) {
        if (v) {
            lhs = ADD_OPERAND_MAX_POSITIVE;
            rhs = 1;
        } else if (c) {
            lhs = ADD_OPERAND_ALL_ONES;
            rhs = ADD_OPERAND_ALL_ONES;
        } else {
            lhs = ADD_OPERAND_SIGN_BIT;
            rhs = 0;
        }
    } else {
        if (v) {
            lhs = ADD_OPERAND_SIGN_BIT;
            rhs = ADD_OPERAND_SIGN_BIT | 1;
        } else if (c) {
            lhs = 1 + 1;
            rhs = ADD_OPERAND_ALL_ONES;
        } else {
            lhs = 1;
            rhs = 0;
        }
    }

    result->flagsLhs = lhs;
    result->flagsRhs = rhs;
}

/* Move the object horizontally for one frame. Once it passes its panel's centre with Param4
 * set, change to the follow-up action; otherwise keep ticking the jump/launch movement.
 * object_addr is the same object as object. */
StepMoveXResult step_move_x(BattleObject *object, BattleObject *object_addr) {
    StepMoveXResult result;
    /* the X coordinate is a full 32-bit fixed-point value */
    u32 *positionX = (u32 *)&object->X;

    step_spawn_afterimage(object_addr);

    u32 velocity = object->XVelocity;
    *positionX += velocity;
    step_accel_x_while_timer(object_addr);
    update_object_panels(object_addr);
    update_collision_panels_object_updateCollisionPanels(object_addr);

    /* Did this frame's movement cross the centre of the current panel? */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 centerX = panel_to_screen_coords(panelX, panelY).x;
    u32 previousX = *positionX - object->XVelocity;
    u32 currentX = *positionX;

    if (is_value_in_range(centerX, currentX, previousX) != 0) {
        u32 stopTimer = object->Param4;
        if (stopTimer != 0) {
            object->Timer = stopTimer;
            object->CurAction = ACTION_AFTER_MOVE_X;
            object->CurPhaseAndPhaseInitialized = 0;
            result.status = 0;
            result.objectAddr = (uintptr_t)object_addr;
            flags_as_addition(&result, true, false, true, false);
            return result;
        }
    }

    check_panel_under_object(object_addr);
    /* the tick's spare and pass-through values are not used by this function's callers */
    JumpTickResult tick = battle_jump_launch_tick(object_addr, object_addr, 0, 0, 0, 0);
    result.status = tick.result;
    result.objectAddr = (uintptr_t)object_addr;
    result.flagsLhs = tick.flagLhs;
    result.flagsRhs = tick.flagRhs;
    return result;
}

Next object_stepMoveX(void) {
    u32 savedR4 = R4, savedR6 = R6;
    StepMoveXResult result = step_move_x(G(BattleObject, R5), G(BattleObject, R5));
    R5 = result.objectAddr;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── object_stepVelocityAndPanels ── */
u32 step_spawn_afterimage(BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 check_panel_under_object(BattleObject *object);

enum {
    PANEL_STEP_TIMER_BASE = 10, /* frames per panel step before the Param1 speed-up */
};

/* Called once per timer expiry: advance the object one panel in its facing
 * direction (columns) and one panel vertically (rows, by velocity sign), refresh
 * the panels under it, then rearm the timer from Param1. */
static void advance_panel_position(BattleObject *obj) {
    s32 column_step = front_direction_of(obj).facing_multiplier;
    obj->PanelX += column_step;

    /* Negative Y velocity moves one row up, otherwise one row down. */
    s32 row_step = ((s32)obj->YVelocity < 0) ? -1 : 1;
    obj->PanelY += row_step;

    update_collision_panels_object_updateCollisionPanels(obj);

    /* Rearm the timer: each point of Param1 shortens the step by two frames. */
    u8 speed_level = obj->Param1;
    obj->Timer = PANEL_STEP_TIMER_BASE - speed_level - speed_level;
}

void step_velocity_and_panels(BattleObject *obj) {
    step_spawn_afterimage(obj);

    /* Move by the current velocity; each position is updated as a full 32-bit word. */
    *(u32 *)&obj->X += obj->XVelocity;
    *(u32 *)&obj->YFraction += obj->YVelocity;

    /* Count the timer down; when it hits zero, step to the next panel. */
    if (--obj->Timer == 0) {
        advance_panel_position(obj);
    }

    check_panel_under_object(obj);
}

Next object_stepVelocityAndPanels(void) {
    u32 object = R5, caller_r4 = R4, caller_r6 = R6, caller_r7 = R7, return_addr = LR;
    step_velocity_and_panels(G(BattleObject, R5));
    R4 = caller_r4;
    R5 = object;
    R6 = caller_r6;
    R7 = caller_r7;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_startDestroyState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_startDestroyState(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Put a battle object into its destroy state: drop its collision region, switch to animation 1 and
 * reset state/action/phase to "destroy". object is the object's memory; object_addr is the same
 * object's guest address, which the collision-region routine takes. */
void start_destroy_state_object_startDestroyState(BattleObject *object, BattleObject *object_addr) {
    u32 state = CUR_STATE_DESTROY;

    call_object_clearCollisionRegion_object_startDestroyState(object_addr);
    object->CurAnim = 1;
    /* one word write: sets the state and clears action, phase and phase-initialized */
    object->CurStateActionPhaseAndPhaseInitialized = state;
}

Next object_startDestroyState(void) {
    start_destroy_state_object_startDestroyState(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectC1 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_TYPE3_INDEX_battle_spawnObjectC1 = 0xC1 /* which type 3 battle object is spawned */
};

/* What battle_spawnObjectC1 leaves in its output registers. */

/* Spawn battle object 0xC1 on a panel, as a child of `parent`.
 * The child takes the parent's alliance and facing direction.
 * spawnZ and spawnParams are passed straight through to object_spawnType3. */
SpawnObjectC1Result spawn_object_c1(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damageWord) {
    SpawnObjectC1Result result;
    SpawnedBattleObject spawned =
        spawn_type3(CHILD_OBJECT_TYPE3_INDEX_battle_spawnObjectC1, panelY, element, spawnZ, spawnParams);

    result.object = (ObjectHeader *)spawned.object;
    result.parent = (uintptr_t)parent;

    if (spawned.object != NULL) {
        /* The cast stays: spawn_type3 gives the new object's address only as a number.
         * Removing it needs that result field to be typed BattleObject *. */
        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->DamageAndStaminaDamageCounterDisabler = damageWord;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->RelatedObject1Ptr = parent;
    }
    return result;
}

/* battle_spawnObjectC1(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawn arguments,
 * r5 = parent object, r6 = damage word) -> r0 = new object or 0 */
Next battle_spawnObjectC1(void) {
    SpawnObjectC1Result result = spawn_object_c1(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R0 = (u32)(uintptr_t)result.object;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_setObjectFlag10AtPanel ── */
SpawnObjectC1Result spawn_object_c1(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damageWord);

/* Object header flag set on the newly spawned object (named only by its bit value). */

/* Spawn a C1 battle object (the arguments are passed straight to the spawner)
 * and, if one was created, set flag 0x10 in its header. */
ObjectHeader *spawn_object_with_flag10(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg, u32 spawn_params,
                                       BattleObject *related_object, u32 damage_and_stamina) {
    /* pointer parameter related_object is still u32: it is the spawner's parent battle object */
    SpawnObjectC1Result spawn =
        spawn_object_c1(panel_x, panel_y, element, spawn_arg, spawn_params, related_object, damage_and_stamina);
    ObjectHeader *object = spawn.object;

    if (object != NULL) {
        object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return object;
}

/* battle_setObjectFlag10AtPanel(r0-r6 = battle_spawnObjectC1 arguments) -> r0 = object;
 * r5 (the related object) is kept. */
Next battle_setObjectFlag10AtPanel(void) {
    u32 related_object = R5;
    ObjectHeader *object = spawn_object_with_flag10(R0, R1, R2, R3, R4, G(BattleObject, related_object), R6);
    R0 = (u32)(uintptr_t)object;
    R5 = related_object;
    RETURN_TO_CALLER();
}

/* ── battleObject_checkPanelUnderObject_80DD5C8 ── */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);

/* Bit of the panel parameters: while the object's panel has it, the current action carries on. */
#define PANEL_PARAM_KEEPS_ACTION 0x10

enum { ACTION_OFF_PANEL = 0x0C };

/* If the panel under the battle object lacks the bit that keeps the current action, switch the
 * object to the off-panel action and restart its phase. Returns the panel parameters if the bit
 * is set, else 0. */
u32 check_panel_under_object(BattleObject *object) {
    u32 panel_params = find_panel_parameters(object->PanelX, object->PanelY).flags;

    if (panel_params & PANEL_PARAM_KEEPS_ACTION) {
        return panel_params;
    }

    object->CurAction = ACTION_OFF_PANEL;
    object->CurPhaseAndPhaseInitialized = 0;
    return 0;
}

Next battleObject_checkPanelUnderObject_80DD5C8(void) {
    check_panel_under_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_jumpLaunchTick ── */
BattleOverResult check_battle_over(void);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
PanelParamArgs get_alliance_panel_params(const PanelParamArgs *table, BattleObject *object);
typedef struct {
    u32 argA;
    u32 argB;
} call_GetAllianceDependentPanelParamArgs2_result;
/* generated wrapper: GetAllianceDependentPanelParamArgs2 calls its typed function get_alliance_panel_params directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs2_result call_GetAllianceDependentPanelParamArgs2(
    PanelParamArgs *table, BattleObject *object) {
    PanelParamArgs result = get_alliance_panel_params(table, object);
    return (call_GetAllianceDependentPanelParamArgs2_result){result.first, result.second};
}
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);
EnemyPanelResult get_enemy_player_panels(BattleObject *battle_obj);
FrontDirection front_direction_of(BattleObject *obj);

/* oBattleObject_Param3: what this tick does */
enum {
    JUMP_IDLE = 0,         /* nothing to do */
    JUMP_AIM_AT_PLAYER = 1 /* wait for an enemy player on a diagonal; other values: panel pattern check */
};

enum {
    PANEL_ALLIANCE_BIT = 0x20,               /* panel parameter bit: which side owns the panel */
    JUMP_PATTERN_UPWARD = 1,                 /* Param2: use the offset list that leads to lower row numbers */
    TOP_PANEL_ROW_battle_jumpLaunchTick = 1, /* from this row the aimed jump goes down the field */
    JUMP_AIRBORNE_TIMER = 5                  /* value written to Param4 on launch */
};

/* Take off: set both velocities (X toward the front), start the next phase and stop ticking. */
static void jump_launch(BattleObject *obj, u32 yVelocity) {
    u32 front;

    obj->YVelocity = yVelocity;
    front = front_direction_of(obj).facing_multiplier;
    obj->XVelocity = byte_80DD6D0[obj->Param1] * front; /* Horizontal speed table */
    obj->Param4 = JUMP_AIRBORNE_TIMER;
    obj->Param3 = JUMP_IDLE;
}

/* Launch only once an enemy player is diagonal to the jumper (not behind its column).
 * A player in the same row cancels the wait. */
static void jump_aim_at_player(BattleObject *obj) {
    EnemyPanelResult enemy;
    s32 enemyColumn, enemyRow, column, row, columnDistance, rowDistance;
    u32 yVelocity;

    if (find_panel_parameters(obj->PanelX, obj->PanelY).flags & PANEL_ALLIANCE_BIT) {
        return;
    }

    enemy = get_enemy_player_panels(obj);
    enemyColumn = enemy.panelX;
    enemyRow = enemy.panelY;
    column = obj->PanelX;
    row = obj->PanelY;
    if (enemyColumn > column) {
        return;
    }
    if (enemyRow == row) {
        obj->Param3 = JUMP_IDLE;
        return;
    }

    columnDistance = column - enemyColumn;
    rowDistance = enemyRow - row;
    if (rowDistance < 0) {
        rowDistance = -rowDistance;
    }
    if (columnDistance != rowDistance) {
        return;
    }

    /* jump toward the other rows: downward from the top row, upward otherwise */
    yVelocity = byte_80DD6A8[obj->Param1]; /* Vertical speed table */
    if (obj->PanelY != TOP_PANEL_ROW_battle_jumpLaunchTick) {
        yVelocity = -yVelocity;
    }
    jump_launch(obj, yVelocity);
}

/* Check whether the jump should start now. While the battle is still running, the jumper must
 * stand off its own side's panels; otherwise the panel pattern selected by Param2 must match. */
static void jump_check_panels(BattleObject *obj, BattleObject *objAddr) {
    u32 yVelocity;

    if (check_battle_over().result != 0) {
        u32 owner = find_panel_parameters(obj->PanelX, obj->PanelY).flags & PANEL_ALLIANCE_BIT;

        if (owner == obj->Alliance * PANEL_ALLIANCE_BIT) {
            return;
        }
    } else {
        s8 *offsets;
        u32 column, row;
        call_GetAllianceDependentPanelParamArgs2_result args;

        offsets = obj->Param2 == JUMP_PATTERN_UPWARD ? byte_80DD6E8 : byte_80DD6ED;
        column = obj->PanelX;
        row = obj->PanelY;
        args = call_GetAllianceDependentPanelParamArgs2(off_80DD6BC, objAddr);
        /* the panel offset lists are ROM data, known by address */
        if (panel_flag_check(column, row, args.argA, args.argB, offsets, obj).resultBits == 0) {
            return;
        }
    }

    /* vertical speed from the table, signed by -Param2 */
    yVelocity = byte_80DD6A8[obj->Param1]; /* Vertical speed table */
    yVelocity *= -(s8)obj->Param2;
    jump_launch(obj, yVelocity);
}

/* One tick of waiting to launch a jump. The spare and untouched values are passed through. */
JumpTickResult battle_jump_launch_tick(BattleObject *obj, BattleObject *objAddr, u32 spare1, u32 spare2, u32 spare3,
                                       u32 untouched) {
    JumpTickResult res;
    u32 state = obj->Param3;

    res.result = state;
    res.aux1 = spare1;
    res.aux2 = spare2;
    res.aux3 = spare3;
    res.untouched = untouched;
    res.flagLhs = 0;
    res.flagRhs = 0;
    if (state == JUMP_AIM_AT_PLAYER) {
        jump_aim_at_player(obj);
    } else if (state != JUMP_IDLE) {
        jump_check_panels(obj, objAddr);
    }
    return res;
}

/* battle_jumpLaunchTick(r5 = battle object) */
Next battle_jumpLaunchTick(void) {
    JumpTickResult res = battle_jump_launch_tick(G(BattleObject, R5), G(BattleObject, R5), R1, R2, R3, R4);
    R4 = res.untouched;
    RETURN_TO_CALLER();
}

/* ── object_stepSpawnAfterimage ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
illusion_spawn_result spawn_illusion_object(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent, u32 extra0,
                                            u32 extra1);
/* generated wrapper: spawnIllusionObject_80E33FA calls its typed function spawn_illusion_object directly (C values, no guest registers) */
static inline BattleObject *call_spawnIllusionObject_80E33FA_object_stepSpawnAfterimage(u32 r1, u32 r2, u32 r3, u32 r4,
                                                                                        BattleObject *parent,
                                                                                        u32 extra0, u32 extra1) {
    return spawn_illusion_object(r1, r2, r3, r4, parent, extra0, extra1).parent;
}

enum {
    AFTERIMAGE_STATE_ACTIVE = 2, /* ExtraVars+4 value while afterimages are being left */
    AFTERIMAGE_INTERVAL = 6,     /* frames between two afterimages */
    AFTERIMAGE_SPAWN_TYPE = 0x0D,
    AFTERIMAGE_SPAWN_LOW = 0x10,
    AFTERIMAGE_SPAWN_R6 = 0xA94A,
    AFTERIMAGE_SPAWN_R7 = 0xC
};

/* Count frames for a battle object and, every sixth one, leave an illusion copy
 * of it at its current position. Returns the object pointer as left in r5. */
u32 step_spawn_afterimage(BattleObject *object) {
    if (object->ExtraWord64 != AFTERIMAGE_STATE_ACTIVE) {
        return (uintptr_t)object;
    }

    u32 timer = object->ExtraWord68 + 1;

    if ((s32)timer >= AFTERIMAGE_INTERVAL) {
        /* Packed, high byte to low: facing (alliance ^ flip), current animation, 0x0D, 0x10 */
        u32 facing = object->Alliance ^ object->DirectionFlip;
        u32 anim = object->CurAnim;
        u32 params = (((((facing << 8) + anim) << 8) + AFTERIMAGE_SPAWN_TYPE) << 8) + AFTERIMAGE_SPAWN_LOW;

        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z = object->ZCoord;

        object = call_spawnIllusionObject_80E33FA_object_stepSpawnAfterimage(x, y, z, params, object,
                                                                             AFTERIMAGE_SPAWN_R6, AFTERIMAGE_SPAWN_R7);
        timer = 0;
    }

    object->ExtraWord68 = timer;
    return (uintptr_t)object;
}

/* object_stepSpawnAfterimage(r5 = battle object) -> r5, r7 */
Next object_stepSpawnAfterimage(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = step_spawn_afterimage(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_stepAccelXWhileTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_stepAccelXWhileTimer(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum { FORWARD_X_ACCEL_PER_FRAME = 0x4000 };

/* Accelerate forward each frame while Timer2 counts down. */
void step_accel_x_while_timer(BattleObject *obj) {
    if (obj->Timer2 == 0) {
        return;
    }
    --obj->Timer2;

    u32 direction = call_object_getFrontDirection_object_stepAccelXWhileTimer(obj);
    u32 accel = FORWARD_X_ACCEL_PER_FRAME;

    /* Traps accelerate twice as fast. */
    if (obj->Param1 == BATTLE_OBJECT_PARAM1_TRAP) {
        accel <<= 1;
    }

    obj->XVelocity += accel * direction;
}

/* object_stepAccelXWhileTimer(r5 = battle object) */
Next object_stepAccelXWhileTimer(void) {
    step_accel_x_while_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
